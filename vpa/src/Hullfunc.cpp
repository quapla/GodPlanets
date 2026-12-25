// Part of GodPlanets. First version translated from vpa64/src/cc/hullfunc.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// ---------------------------------------------------------------------------
// P l a n e t s   C o m m a n d   C e n t e r
// 2005,2006 by Streu
// ---------------------------------------------------------------------------
// Hull Function Management
// ---------------------------------------------------------------------------
// This manages the following information:
// - association of hull functions to hulls
// . whether function is associated to hull or newly-built ships
// . race restrictions
// - ship-specific functions
// - definition of modified functions
// . basic function + level restriction
// . the number under which PHost refers to the function
// Memory usage:
// - Tim's ship list:  10k
// - PList 3:          13.5k
// Of that, 8k is for the "per-ship functions" array and can potentially
// be saved.
// TODO:
// - Tow, PlanetImmunity specials
// - synthesize specials like 'Tow' depending on host config
#include "Hullfunc.h"
#include "AuxF.h"
#include "Building.h"
#include "ccFileUtil.h"
#include "Config.h"
#include "ConfigIO.h"
#include "Details.h"
#include "Dos.h"
#include "ExtFeat.h"
#include "GPHost.h"
#include "HullHelp.h"
#include "Ini.h"
#include "Keyboard.h"
#include "Manager.h"
#include "Messages.h"
#include "Mouse.h"
#include "MsgRead.h"
#include "MsgWin.h"
#include "NuGame.h"
#include "PcSpk.h"
#include "PHDiplo.h"
#include "PHostM.h"
#include "Plansim.h"
#include "PortWin.h"
#include "ptcgraph.h"
#include "PVCRALG.h"
#include "Report.h"
#include "RST_TRN.h"
#include "Scores.h"
#include "Screen.h"
#include "ScrSaver.h"
#include "Simul.h"
#include "StrF.h"
#include "SVGA.h"
#include "SysUtils.h"
#include "TCombat.h"
#include "TPCompat.h"
#include "UtilExt.h"
#include "UtilFmt.h"
#include "VCS.h"
#include "VHLP.h"
#include "VPA.h"
#include "VPA2.h"
#include "VPA3.h"
#include "VPA4.h"
#include "VPACC.h"
#include "VPAData.h"
#include "VPAExit.h"
#include "VPAInit.h"
namespace GodPlanet {
namespace uHullfunc {
struct THullAssignData;
struct THullAssignEntry;
struct TShipFunctionEntry;
constexpr int NUM_FUNCTIONS = 40;
#pragma pack(push,1)
struct THullAssignData {
  i16 Id;
  i16 RaceMask;
  uHullfunc::THullFunctionAssignment AssignedTo;
};
#pragma pack(pop)
static_assert(sizeof(THullAssignData)==5);
using THullAssignList = rt::Arr<uHullfunc::THullAssignData,1,1000>;
using PHullAssignList = uHullfunc::THullAssignList*;
#pragma pack(push,1)
struct THullAssignEntry {
  uHullfunc::THullAssignList* p;
  i16 count, alloc;
};
#pragma pack(pop)
static_assert(sizeof(THullAssignEntry)==12);
using PHullAssignEntry = uHullfunc::THullAssignEntry*;
using THullAssignArray = rt::Arr<uHullfunc::THullAssignEntry,0,255>;
using PHullAssignArray = uHullfunc::THullAssignArray*;
using TShipFunctionList = rt::Arr<i16,1,1000>;
using PShipFunctionList = uHullfunc::TShipFunctionList*;
#pragma pack(push,1)
struct TShipFunctionEntry {
  uHullfunc::TShipFunctionList* p;
  i16 count, alloc;
};
#pragma pack(pop)
static_assert(sizeof(TShipFunctionEntry)==12);
using PShipFunctionEntry = uHullfunc::TShipFunctionEntry*;
using TShipFunctionArray = rt::Arr<uHullfunc::TShipFunctionEntry,1,2047>;
using PShipFunctionArray = uHullfunc::TShipFunctionArray*;
void MemoryFailure();
i16 GetShipExperience(i16 sid);
i16 GetPossibleExperienceLevels();
Bool IsFunctionExistOnThisHost(i16 f);
rt::PStr<255> Upstr(rt::PStr<255> s);
void Split(rt::PStr<255> S, rt::PStr<255> Divider, rt::PStr<255>& Li, rt::PStr<255>& Re);
void Strip(rt::PStr<255>& s);
i16 GetFunctionId(const uHullfunc::THullFunction& hf);
void GetFunctionDef(i16 id, uHullfunc::THullFunction& hf);
i16 GetFunctionFromHostId(i16 hostid);
void AddFunctionToHull(i16 hull, i16 id, i16 addraces, i16 remraces, uHullfunc::THullFunctionAssignment asgn);
void FindRacialAbilities();
void AddFunctionToShip(i16 sid, i16 hostid);
void LoadDefaultHullfuncs();
void LoadBlankHullfuncs();
Bool LoadHullfuncPart(const rt::PStr<255>& fn, Bool in_sec);
void NuAdvancedCloak();
Bool CompareLevelMask(i16 a, i16 b);
#pragma pack(push,1)
struct PV {
  i16 synth_num;
  i16 synth_alloc;
  uHullfunc::THullFunctionArray* synth_ptr;
  uHullfunc::THullAssignArray* hull_funcs;
  uHullfunc::TShipFunctionArray* ship_funcs;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  rt::Arr<rt::PStr<21>,0,40> HullfuncNames = {{rt::PStr<21>(rt::lit("Alchemy")), rt::PStr<21>(rt::lit("Refinery")), rt::PStr<21>(rt::lit("AdvancedRefinery")), rt::PStr<21>(rt::lit("HeatsTo50")), 
        rt::PStr<21>(rt::lit("CoolsTo50")), rt::PStr<21>(rt::lit("HeatsTo100")), rt::PStr<21>(rt::lit("Hyperdrive")), rt::PStr<21>(rt::lit("Gravitonic")), 
        rt::PStr<21>(rt::lit("ScansAllWormholes")), rt::PStr<21>(rt::lit("Gambling")), rt::PStr<21>(rt::lit("AntiCloak")), 
        rt::PStr<21>(rt::lit("ImperialAssault")), rt::PStr<21>(rt::lit("Chunneling")), rt::PStr<21>(rt::lit("Ramscoop")), rt::PStr<21>(rt::lit("FullBioscan")), 
        rt::PStr<21>(rt::lit("AdvancedCloak")), rt::PStr<21>(rt::lit("Cloak")), rt::PStr<21>(rt::lit("Bioscan")), 
        rt::PStr<21>(rt::lit("GloryDeviceLowDamage")), rt::PStr<21>(rt::lit("GloryDeviceHighDamage")), rt::PStr<21>(rt::lit("Unclonable")), 
        rt::PStr<21>(rt::lit("CloneOnce")), rt::PStr<21>(rt::lit("Ungiveable")), rt::PStr<21>(rt::lit("GiveOnce")), rt::PStr<21>(rt::lit("Level2Tow")), 
        rt::PStr<21>(rt::lit("Tow")), rt::PStr<21>(rt::lit("ChunnelSelf")), rt::PStr<21>(rt::lit("ChunnelOthers")), rt::PStr<21>(rt::lit("ChunnelTarget")), 
        rt::PStr<21>(rt::lit("PlanetImmunity")), rt::PStr<21>(rt::lit("OreCondenser")), rt::PStr<21>(rt::lit("Boarding")), 
        rt::PStr<21>(rt::lit("AntiCloakImmunity")), rt::PStr<21>(rt::lit("Academy")), rt::PStr<21>(rt::lit("Repairs")), rt::PStr<21>(rt::lit("FullWeaponry")), 
        rt::PStr<21>(rt::lit("HardenedEngines")), rt::PStr<21>(rt::lit("Commander")), rt::PStr<21>(rt::lit("IonShield")), 
        rt::PStr<21>(rt::lit("HardenedCloak")), rt::PStr<21>(rt::lit("AdvancedAntiCloak"))}};
  rt::Arr<u8,1,15> LoadDefaultHullfuncs_cloakers = {{21, 22, 25, 26, 27, 28, 32, 33, 36, 38, 43, 44, 45, 46, 47}};
  rt::PStr<44> GetBasicFunctionTitle___HullfuncNames_0 = rt::PStr<44>(rt::lit("Alchemy: 9 Supplies -> 1 Tri + 1 Dur + 1 Mol"));
  rt::PStr<39> GetBasicFunctionTitle___HullfuncNames_1 = rt::PStr<39>(rt::lit("Alchemy: 1 Mineral + 1 Supply -> 1 Fuel"));
  rt::PStr<28> GetBasicFunctionTitle___HullfuncNames_2 = rt::PStr<28>(rt::lit("Alchemy: 1 Mineral -> 1 Fuel"));
  rt::PStr<21> GetBasicFunctionTitle___HullfuncNames_3 = rt::PStr<21>(rt::lit("Heats planets to 50\370F"));
  rt::PStr<21> GetBasicFunctionTitle___HullfuncNames_4 = rt::PStr<21>(rt::lit("Cools planets to 50\370F"));
  rt::PStr<22> GetBasicFunctionTitle___HullfuncNames_5 = rt::PStr<22>(rt::lit("Heats planets to 100\370F"));
  rt::PStr<23> GetBasicFunctionTitle___HullfuncNames_6 = rt::PStr<23>(rt::lit("Experimental Hyperdrive"));
  rt::PStr<23> GetBasicFunctionTitle___HullfuncNames_7 = rt::PStr<23>(rt::lit("Gravitonic Accelerators"));
  rt::PStr<28> GetBasicFunctionTitle___HullfuncNames_8 = rt::PStr<28>(rt::lit("Scans all wormholes in range"));
  rt::PStr<8> GetBasicFunctionTitle___HullfuncNames_9 = rt::PStr<8>(rt::lit("Gambling"));
  rt::PStr<25> GetBasicFunctionTitle___HullfuncNames_10 = rt::PStr<25>(rt::lit("De-cloaking Tachyon field"));
  rt::PStr<16> GetBasicFunctionTitle___HullfuncNames_11 = rt::PStr<16>(rt::lit("Imperial Assault"));
  rt::PStr<10> GetBasicFunctionTitle___HullfuncNames_12 = rt::PStr<10>(rt::lit("Chunneling"));
  rt::PStr<8> GetBasicFunctionTitle___HullfuncNames_13 = rt::PStr<8>(rt::lit("Ramscoop"));
  rt::PStr<24> GetBasicFunctionTitle___HullfuncNames_14 = rt::PStr<24>(rt::lit("Bioscanner (100% chance)"));
  rt::PStr<24> GetBasicFunctionTitle___HullfuncNames_15 = rt::PStr<24>(rt::lit("Advanced Cloaking Device"));
  rt::PStr<15> GetBasicFunctionTitle___HullfuncNames_16 = rt::PStr<15>(rt::lit("Cloaking Device"));
  rt::PStr<23> GetBasicFunctionTitle___HullfuncNames_17 = rt::PStr<23>(rt::lit("Bioscanner (20% chance)"));
  rt::PStr<31> GetBasicFunctionTitle___HullfuncNames_18 = rt::PStr<31>(rt::lit("Glory Device (10% to own units)"));
  rt::PStr<31> GetBasicFunctionTitle___HullfuncNames_19 = rt::PStr<31>(rt::lit("Glory Device (20% to own units)"));
  rt::PStr<10> GetBasicFunctionTitle___HullfuncNames_20 = rt::PStr<10>(rt::lit("Unclonable"));
  rt::PStr<13> GetBasicFunctionTitle___HullfuncNames_21 = rt::PStr<13>(rt::lit("Clonable once"));
  rt::PStr<10> GetBasicFunctionTitle___HullfuncNames_22 = rt::PStr<10>(rt::lit("Ungiveable"));
  rt::PStr<13> GetBasicFunctionTitle___HullfuncNames_23 = rt::PStr<13>(rt::lit("Giveable once"));
  rt::PStr<20> GetBasicFunctionTitle___HullfuncNames_24 = rt::PStr<20>(rt::lit("Level 2 Tractor Beam"));
  rt::PStr<12> GetBasicFunctionTitle___HullfuncNames_25 = rt::PStr<12>(rt::lit("Tractor Beam"));
  rt::PStr<27> GetBasicFunctionTitle___HullfuncNames_26 = rt::PStr<27>(rt::lit("Chunneling: chunnels itself"));
  rt::PStr<27> GetBasicFunctionTitle___HullfuncNames_27 = rt::PStr<27>(rt::lit("Chunneling: chunnels others"));
  rt::PStr<26> GetBasicFunctionTitle___HullfuncNames_28 = rt::PStr<26>(rt::lit("Chunneling: chunnel target"));
  rt::PStr<27> GetBasicFunctionTitle___HullfuncNames_29 = rt::PStr<27>(rt::lit("Immune to attacking planets"));
  rt::PStr<13> GetBasicFunctionTitle___HullfuncNames_30 = rt::PStr<13>(rt::lit("Ore condenser"));
  rt::PStr<8> GetBasicFunctionTitle___HullfuncNames_31 = rt::PStr<8>(rt::lit("Boarding"));
  rt::PStr<26> GetBasicFunctionTitle___HullfuncNames_32 = rt::PStr<26>(rt::lit("Immune to Anti-Cloak ships"));
  rt::PStr<12> GetBasicFunctionTitle___HullfuncNames_33 = rt::PStr<12>(rt::lit("Crew Academy"));
  rt::PStr<22> GetBasicFunctionTitle___HullfuncNames_34 = rt::PStr<22>(rt::lit("Can repair other ships"));
  rt::PStr<29> GetBasicFunctionTitle___HullfuncNames_35 = rt::PStr<29>(rt::lit("Full weaponry even if damaged"));
  rt::PStr<16> GetBasicFunctionTitle___HullfuncNames_36 = rt::PStr<16>(rt::lit("Hardened engines"));
  rt::PStr<9> GetBasicFunctionTitle___HullfuncNames_37 = rt::PStr<9>(rt::lit("Commander"));
  rt::PStr<10> GetBasicFunctionTitle___HullfuncNames_38 = rt::PStr<10>(rt::lit("Ion shield"));
  rt::PStr<24> GetBasicFunctionTitle___HullfuncNames_39 = rt::PStr<24>(rt::lit("Hardened cloaking device"));
  rt::PStr<34> GetBasicFunctionTitle___HullfuncNames_40 = rt::PStr<34>(rt::lit("Advanced de-cloaking Tachyon field"));
  rt::Arr<void*,1,41> GetBasicFunctionTitle_HullfuncNames = {{(void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_0, (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_1, 
        (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_2, (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_3, 
        (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_4, (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_5, 
        (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_6, (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_7, 
        (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_8, (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_9, 
        (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_10, (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_11, 
        (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_12, (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_13, 
        (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_14, (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_15, 
        (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_16, (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_17, 
        (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_18, (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_19, 
        (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_20, (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_21, 
        (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_22, (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_23, 
        (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_24, (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_25, 
        (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_26, (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_27, 
        (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_28, (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_29, 
        (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_30, (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_31, 
        (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_32, (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_33, 
        (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_34, (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_35, 
        (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_36, (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_37, 
        (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_38, (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_39, 
        (void*)(i64)(i64)&GetBasicFunctionTitle___HullfuncNames_40}};
};
#pragma pack(pop)
static PC pc;

// 4.1.75: NuGame for planets.nu hull ids
void MemoryFailure() {
  rt::writeln(rt::Output, {rt::fs(rt::lit("\015\012Out of memory."))});
  rt::halt(0);
}

// MemoryFailure
i16 GetShipExperience(i16 sid) {
  i16 GetShipExperience_r;
  GetShipExperience_r = uVPAData::ShipExperience(sid);
  return GetShipExperience_r;
}

// GetShipExperience
i16 GetPossibleExperienceLevels() {
  i16 GetPossibleExperienceLevels_r;
  if (uVPAData::c.PHOST) {
    GetPossibleExperienceLevels_r = 2 * (i64)rt::shls(1, uVPAData::c.NumExperienceLevels) - 1;
  } else {
    GetPossibleExperienceLevels_r = 1;
  }
  return GetPossibleExperienceLevels_r;
}

Bool IsFunctionExistOnThisHost(i16 f) {
  Bool IsFunctionExistOnThisHost_r;
  switch (f) {
  case uHullfunc::SPC_Tow ... uHullfunc::SPC_HardenedEngines: {
    IsFunctionExistOnThisHost_r = uVPAData::c.PHOST && rt::cmp(rt::sv(uVPAData::v.PHOSTver), rt::lit("4.0i")) >= 0;
    break;
  }
  case uHullfunc::SPC_Commander ... uHullfunc::SPC_HardenedCloak: {
    IsFunctionExistOnThisHost_r = uVPAData::c.PHOST && rt::cmp(rt::sv(uVPAData::v.PHOSTver), rt::lit("4.0j")) >= 0;
    break;
  }
  case uHullfunc::SPC_Unclonable ... uHullfunc::SPC_Level2Tow: {
    IsFunctionExistOnThisHost_r = uVPAData::c.PHOST && rt::cmp(rt::sv(uVPAData::v.PHOSTver), rt::lit("4.0")) >= 0;
    break;
  }
  case uHullfunc::SPC_ScansAllWormholes: {
    IsFunctionExistOnThisHost_r = uVPAData::c.PHOST;
    break;
  }
  default: {
    IsFunctionExistOnThisHost_r = true;
    break;
  }
  }
  return IsFunctionExistOnThisHost_r;
}

// IsFunctionExistOnThisHost
rt::PStr<255> Upstr(rt::PStr<255> s) {
  rt::PStr<255> Upstr_r;
  uStrF::Upper(s);
  rt::sassign(Upstr_r, rt::sv(s));
  return Upstr_r;
}

// Upstr
// Split string S at Divider. Returns left/right part in LI/RE.
void Split(rt::PStr<255> S, rt::PStr<255> Divider, rt::PStr<255>& Li, rt::PStr<255>& Re) {
  i16 i;
  Li.len = 0;
  Re.len = 0;
  i = rt::pos(rt::sv(Divider), rt::sv(S));
  if (i == 0) {
    rt::sassign(Li, rt::sv(S));
  } else {
    rt::sassign(Li, rt::sv(rt::copy(rt::sv(S), 1, i - 1)));
    rt::sassign(Re, rt::sv(rt::copy(rt::sv(S), i + Divider.len, 255)));
  }
}

// Split
void Strip(rt::PStr<255>& s) {
  uStrF::Trim(s);
}

// Given a function name (from hullfunc.txt), get its Id.
// Returns -1 on error
i16 GetBasicFunctionByName(const rt::PStr<255>& s) {
  i16 i;
  i16 j;
  i16 GetBasicFunctionByName_r;
  rt::val(rt::sv(s), i, j);
  if (j > 1) {
    rt::val(rt::sv(rt::copy(rt::sv(s), 1, j - 1)), i, j);
  }
  if (j == 0) {
    if (i >= 0 && i <= uHullfunc::NUM_FUNCTIONS) {
      GetBasicFunctionByName_r = i;
    } else {
      GetBasicFunctionByName_r = -1;
    }
  } else {
    for (rt::Up f1(i, 0, uHullfunc::NUM_FUNCTIONS); f1.go; f1.next()) {
      if (uHullfunc::pc.HullfuncNames[i].len >= s.len && rt::cmp(rt::sv(uHullfunc::Upstr(s)), rt::sv(uHullfunc::Upstr(rt::copy(rt::sv(uHullfunc::pc.HullfuncNames[i]), 1, s.len)))) == 0) {
        GetBasicFunctionByName_r = i;
        return GetBasicFunctionByName_r;
      }
    }
    GetBasicFunctionByName_r = -1;
  }
  return GetBasicFunctionByName_r;
}

// Given a complete hull function spec, return an integer handle we use to
// refer to that function.
// Returns -1 for unknown functions.
i16 GetFunctionId(const uHullfunc::THullFunction& hf) {
  i16 lm;
  i16 i;
  uHullfunc::THullFunctionArray* p;
  i16 GetFunctionId_r;
  lm = uHullfunc::ALL_LEVELS;
  // do we know the basic function?
  if (hf.BasicFunction < 0 || hf.BasicFunction > uHullfunc::NUM_FUNCTIONS) {
    GetFunctionId_r = -1;
    return GetFunctionId_r;
  }
  // is it a basic function that needs no definition?
  if ((hf.LevelMask & lm) == lm && hf.HostId < 0) {
    GetFunctionId_r = hf.BasicFunction;
    return GetFunctionId_r;
  }
  // figure out whether we know it
  for (rt::Up f2(i, 1, uHullfunc::pv.synth_num); f2.go; f2.next()) {
    if ((*rt::nn(uHullfunc::pv.synth_ptr))[i].BasicFunction == hf.BasicFunction && (*rt::nn(uHullfunc::pv.synth_ptr))[i].LevelMask == (hf.LevelMask & lm)) {
      if ((*rt::nn(uHullfunc::pv.synth_ptr))[i].HostId < 0) {
        (*rt::nn(uHullfunc::pv.synth_ptr))[i].HostId = hf.HostId;
      }
      GetFunctionId_r = uHullfunc::FIRST_SYNTH + i;
      return GetFunctionId_r;
    }
  }
  // we do not know it, create it
  if (uHullfunc::pv.synth_num >= uHullfunc::pv.synth_alloc) {
    i = 2 * uHullfunc::pv.synth_alloc;
    if (i < 16) {
      i = 16;
    }
    p = (uHullfunc::THullFunctionArray*)uVPACC::Realloc(i * (int)sizeof(uHullfunc::THullFunction), uHullfunc::pv.synth_ptr, uHullfunc::pv.synth_alloc * (int)sizeof(uHullfunc::THullFunction));
    if (p == nullptr) {
      uHullfunc::MemoryFailure();
    }
    uHullfunc::pv.synth_ptr = p;
    uHullfunc::pv.synth_alloc = i;
  }
  ++uHullfunc::pv.synth_num;
  (*rt::nn(uHullfunc::pv.synth_ptr))[uHullfunc::pv.synth_num] = hf;
  (*rt::nn(uHullfunc::pv.synth_ptr))[uHullfunc::pv.synth_num].LevelMask = (*rt::nn(uHullfunc::pv.synth_ptr))[uHullfunc::pv.synth_num].LevelMask & lm;
  GetFunctionId_r = uHullfunc::FIRST_SYNTH + uHullfunc::pv.synth_num;
  return GetFunctionId_r;
}

// GetFunctionId
// Get definition of a hull function.
// Initializes hf.BasicFunction, .LevelMask, .HostId.
void GetFunctionDef(i16 id, uHullfunc::THullFunction& hf) {
  if (id >= 0 && id <= uHullfunc::NUM_FUNCTIONS) {
    hf.BasicFunction = id;
    hf.LevelMask = uHullfunc::ALL_LEVELS;
    hf.HostId = id;
  } else if (id > uHullfunc::FIRST_SYNTH && id <= uHullfunc::FIRST_SYNTH + uHullfunc::pv.synth_num) {
    hf = (*rt::nn(uHullfunc::pv.synth_ptr))[id - uHullfunc::FIRST_SYNTH];
  } else {
    rt::fill(&hf, (int)sizeof(uHullfunc::THullFunction), (int)0);
  }
}

// GetFunctionDef
// Get our Id for the hull function with the given HostId.
// Returns -1 if there is no such function.
i16 GetFunctionFromHostId(i16 hostid) {
  i16 i;
  i16 GetFunctionFromHostId_r;
  GetFunctionFromHostId_r = -1;
  if (hostid >= 0 && hostid <= uHullfunc::NUM_FUNCTIONS) {
    GetFunctionFromHostId_r = hostid;
  } else if (hostid > 0) {
    for (rt::Up f3(i, 1, uHullfunc::pv.synth_num); f3.go; f3.next()) {
      if ((*rt::nn(uHullfunc::pv.synth_ptr))[i].HostId == hostid) {
        GetFunctionFromHostId_r = i + uHullfunc::FIRST_SYNTH;
        break;
      }
    }
  }
  return GetFunctionFromHostId_r;
}

// Modify a ship's functions
// hull      hull number
// id        our function Id
// addraces  add these races
// remraces  and remove these races
// asgn      type of assignment (asNewShips or asHull)
void AddFunctionToHull(i16 hull, i16 id, i16 addraces, i16 remraces, uHullfunc::THullFunctionAssignment asgn) {
  uHullfunc::THullAssignEntry* phae;
  i16 i;
  if (hull < 0 || hull > uVPACC::HullCnt) {
    return;
  }
  phae = &(*rt::nn(uHullfunc::pv.hull_funcs))[hull];
  for (rt::Up f4(i, 1, rt::nn(phae)->count); f4.go; f4.next()) {
    if ((*rt::nn(rt::nn(phae)->p))[i].Id == id && (*rt::nn(rt::nn(phae)->p))[i].AssignedTo == asgn) {
      (*rt::nn(rt::nn(phae)->p))[i].RaceMask = ((*rt::nn(rt::nn(phae)->p))[i].RaceMask | addraces) & (i16)~remraces;
      return;
    }
  }
  if ((addraces & (i16)~remraces) == 0) {
    return;
  }
  // add new entry
  if (rt::nn(phae)->count >= rt::nn(phae)->alloc) {
    i = 2 * rt::nn(phae)->alloc;
    if (i < 8) {
      i = 8;
    }
    rt::nn(phae)->p = (uHullfunc::THullAssignList*)uVPACC::Realloc((int)sizeof(uHullfunc::THullAssignData) * i, rt::nn(phae)->p, (int)sizeof(uHullfunc::THullAssignData) * rt::nn(phae)->alloc);
    if (rt::nn(phae)->p == nullptr) {
      uHullfunc::MemoryFailure();
    }
    rt::nn(phae)->alloc = i;
  }
  ++rt::nn(phae)->count;
  (*rt::nn(rt::nn(phae)->p))[rt::nn(phae)->count].Id = id;
  (*rt::nn(rt::nn(phae)->p))[rt::nn(phae)->count].RaceMask = addraces & (i16)~remraces;
  (*rt::nn(rt::nn(phae)->p))[rt::nn(phae)->count].AssignedTo = asgn;
}

// Enumerate functions associated with a hull
// hull       hull number
// ptr        pointer to enumeration, or nil
// index      current position into array
// racemask   list only items available to these races
// levelmask  list only items available to any of these levels
// flags      options
// hf_NoNewShips
// exclude items assigned to ships when they're built
// Returns updated index.
i16 EnumHullfuncsForHull(i16 hull, uHullfunc::THullFunctionArray* ptr, i16 index, i16 racemask, i16 levelmask, i16 flags) {
  i16 i;
  uHullfunc::THullAssignData* phad;
  uHullfunc::THullFunction hf;
  i16 EnumHullfuncsForHull_r;
  racemask = racemask & uHullfunc::ALL_PLAYERS;
  levelmask = levelmask & uHullfunc::GetPossibleExperienceLevels();
  if (hull > 0 && hull <= uVPACC::HullCnt) {
    L_again:;
    for (rt::Up f5(i, 1, (*rt::nn(uHullfunc::pv.hull_funcs))[hull].count); f5.go; f5.next()) {
      phad = &(*rt::nn((*rt::nn(uHullfunc::pv.hull_funcs))[hull].p))[i];
      if ((rt::nn(phad)->RaceMask & racemask) != 0 && (rt::nn(phad)->AssignedTo != uHullfunc::asNewShips || (flags & uHullfunc::hf_NoNewShips) == 0)) {
        uHullfunc::GetFunctionDef(rt::nn(phad)->Id, hf);
        if ((hf.LevelMask & levelmask) != 0 && uHullfunc::IsFunctionExistOnThisHost(hf.BasicFunction)) {
          ++index;
          if (ptr != nullptr) {
            hf.AssignedTo = rt::nn(phad)->AssignedTo;
            hf.RaceMask = rt::nn(phad)->RaceMask;
            (*rt::nn(ptr))[index] = hf;
          }
        }
      }
    }
    if (hull != 0 && (flags & uHullfunc::hf_NoRacialAbilities) == 0) {
      hull = 0;
      goto L_again;
    }
  }
  EnumHullfuncsForHull_r = index;
  return EnumHullfuncsForHull_r;
}

// EnumHullfuncsForHull
// Check whether a hull does one of a set of functions
// hull        hull number
// f1, f2, f3  check these functions
// ownermask, levelmask, flags
// see EnumHullfuncsForHull
Bool HullDoes(i16 hull, i16 f1, i16 f2, i16 f3, i16 ownermask, i16 levelmask, i16 flags) {
  i16 i;
  i16 n;
  uHullfunc::THullAssignData* phad;
  uHullfunc::THullFunction hf;
  Bool HullDoes_r;
  if (hull <= 0 || hull > uVPACC::HullCnt) {
    HullDoes_r = false;
    return HullDoes_r;
  }
  L_again:;
  for (rt::Up f6(i, 1, (*rt::nn(uHullfunc::pv.hull_funcs))[hull].count); f6.go; f6.next()) {
    phad = &(*rt::nn((*rt::nn(uHullfunc::pv.hull_funcs))[hull].p))[i];
    if ((rt::nn(phad)->RaceMask & ownermask) != 0 && (rt::nn(phad)->AssignedTo != uHullfunc::asNewShips || (flags & uHullfunc::hf_NoNewShips) == 0)) {
      uHullfunc::GetFunctionDef(rt::nn(phad)->Id, hf);
      if ((hf.BasicFunction == f1 || hf.BasicFunction == f2) || hf.BasicFunction == f3) {
        if ((hf.LevelMask & levelmask) != 0 && uHullfunc::IsFunctionExistOnThisHost(hf.BasicFunction)) {
          HullDoes_r = true;
          return HullDoes_r;
        }
      }
    }
  }
  if (hull != 0 && (flags & uHullfunc::hf_NoRacialAbilities) == 0) {
    hull = 0;
    goto L_again;
  }
  HullDoes_r = false;
  return HullDoes_r;
}

// HullDoes
// Find racial abilities. A racial ability is a function which is
// assigned to all ship classes of a race.
void FindRacialAbilities() {
  i16 fun_idx;
  i16 hid;
  i16 fid;
  uHullfunc::THullAssignData thad;
  uHullfunc::THullAssignData* phad;
  i16 mask;
  Bool found;
  for (rt::Up f7(fun_idx, 1, (*rt::nn(uHullfunc::pv.hull_funcs))[1].count); f7.go; f7.next()) {
    thad = (*rt::nn((*rt::nn(uHullfunc::pv.hull_funcs))[1].p))[fun_idx];
    if (thad.AssignedTo == uHullfunc::asHull) {
      mask = thad.RaceMask & uHullfunc::ALL_PLAYERS;
      for (rt::Up f8(hid, 2, uVPACC::HullCnt); f8.go; f8.next()) {
        found = false;
        for (rt::Up f9(fid, 1, (*rt::nn(uHullfunc::pv.hull_funcs))[hid].count); f9.go; f9.next()) {
          phad = &(*rt::nn((*rt::nn(uHullfunc::pv.hull_funcs))[hid].p))[fid];
          if (rt::nn(phad)->Id == thad.Id && rt::nn(phad)->AssignedTo == uHullfunc::asHull) {
            mask = mask & rt::nn(phad)->RaceMask;
            found = true;
            break;
          }
        }
        if (!found || mask == 0) {
          mask = 0;
          break;
        }
      }
      if (mask != 0) {
        uHullfunc::AddFunctionToHull(0, thad.Id, mask, 0, uHullfunc::asRace);
        for (rt::Up f10(hid, 1, uVPACC::HullCnt); f10.go; f10.next()) {
          for (rt::Up f11(fid, 1, (*rt::nn(uHullfunc::pv.hull_funcs))[hid].count); f11.go; f11.next()) {
            phad = &(*rt::nn((*rt::nn(uHullfunc::pv.hull_funcs))[hid].p))[fid];
            if (rt::nn(phad)->Id == thad.Id && rt::nn(phad)->AssignedTo == uHullfunc::asHull && rt::nn(phad)->RaceMask == mask) {
              rt::nn(phad)->RaceMask = 0;
            }
          }
        }
      }
    }
  }
}

// Add a function to a ship
void AddFunctionToShip(i16 sid, i16 hostid) {
  uHullfunc::TShipFunctionEntry* psfe;
  i16 i;
  if (sid <= 0 || sid > uVPACC::NUM_SHIPS) {
    return;
  }
  psfe = &(*rt::nn(uHullfunc::pv.ship_funcs))[sid];
  for (rt::Up f12(i, 1, rt::nn(psfe)->count); f12.go; f12.next()) {
    if ((*rt::nn(rt::nn(psfe)->p))[i] == hostid) {
      return;
    }
  }
  // it's not yet there, add it
  if (rt::nn(psfe)->count >= rt::nn(psfe)->alloc) {
    i = 2 * rt::nn(psfe)->alloc;
    if (i < 8) {
      i = 8;
    }
    rt::nn(psfe)->p = (uHullfunc::TShipFunctionList*)uVPACC::Realloc(2 * i, rt::nn(psfe)->p, 2 * rt::nn(psfe)->alloc);
    if (rt::nn(psfe)->p == nullptr) {
      uHullfunc::MemoryFailure();
    }
    rt::nn(psfe)->alloc = i;
  }
  ++rt::nn(psfe)->count;
  (*rt::nn(rt::nn(psfe)->p))[rt::nn(psfe)->count] = hostid;
}

// Enumerate functions for a ship
// ship    Ship Id
// ptr     Array of THullFunction of sufficient size, can be 0
// index   First available index in array /ptr/
// flags   currently unused
// Returns updated index. To figure out the "sufficient size" for
// the array, first call this function with ptr=0.
i16 EnumHullfuncsForShip(i16 ship, uHullfunc::THullFunctionArray* ptr, i16 index, i16 flags) {
  i16 i;
  i16 n;
  i16 lm;
  uHullfunc::THullFunction hf;
  i16 EnumHullfuncsForShip_r;
  lm = uHullfunc::GetPossibleExperienceLevels();
  if (ship > 0 && ship <= uVPACC::NUM_SHIPS) {
    for (rt::Up f13(i, 1, (*rt::nn(uHullfunc::pv.ship_funcs))[ship].count); f13.go; f13.next()) {
      n = uHullfunc::GetFunctionFromHostId((*rt::nn((*rt::nn(uHullfunc::pv.ship_funcs))[ship].p))[i]);
      if (n >= 0) {
        uHullfunc::GetFunctionDef(n, hf);
        if ((hf.LevelMask & lm) != 0 && uHullfunc::IsFunctionExistOnThisHost(hf.BasicFunction)) {
          ++index;
          if (ptr != nullptr) {
            hf.RaceMask = -1;
            hf.AssignedTo = uHullfunc::asShip;
            (*rt::nn(ptr))[index] = hf;
          }
        }
      }
    }
  }
  EnumHullfuncsForShip_r = index;
  return EnumHullfuncsForShip_r;
}

// EnumHullfuncsForShip
// Check whether ship does any of the three functions
Bool ShipDoes(i16 sid, i16 f1, i16 f2, i16 f3) {
  i16 i;
  i16 n;
  uHullfunc::THullFunction hf;
  i16 lm;
  Bool ShipDoes_r;
  if (sid <= 0 || sid > uVPACC::NUM_SHIPS) {
    ShipDoes_r = false;
    return ShipDoes_r;
  }
  lm = uHullfunc::ALL_LEVELS;
  for (rt::Up f14(i, 1, (*rt::nn(uHullfunc::pv.ship_funcs))[sid].count); f14.go; f14.next()) {
    n = uHullfunc::GetFunctionFromHostId((*rt::nn((*rt::nn(uHullfunc::pv.ship_funcs))[sid].p))[i]);
    if (n >= 0) {
      uHullfunc::GetFunctionDef(n, hf);
      if ((hf.BasicFunction == f1 || hf.BasicFunction == f2) || hf.BasicFunction == f3) {
        n = uHullfunc::GetShipExperience(sid);
        if ((hf.LevelMask == lm || (n >= 0 && (hf.LevelMask & rt::shls(1, n)) != 0)) && uHullfunc::IsFunctionExistOnThisHost(hf.BasicFunction)) {
          ShipDoes_r = true;
          return ShipDoes_r;
        }
      }
    }
  }
  ShipDoes_r = false;
  return ShipDoes_r;
}

// ShipDoes
i16 EnumHullfuncs(const uHullfunc::THullFuncSelection& select, uHullfunc::THullFunctionArray* ptr, i16 index, i16 more_flags) {
  i16 EnumHullfuncs_r;
  if (select.ship_id > 0) {
    index = uHullfunc::EnumHullfuncsForHull(select.hull_id, ptr, index, select.filter_owner_mask, select.filter_level_mask, uHullfunc::hf_NoNewShips | more_flags);
    index = uHullfunc::EnumHullfuncsForShip(select.ship_id, ptr, index, more_flags);
  } else {
    index = uHullfunc::EnumHullfuncsForHull(select.hull_id, ptr, index, select.filter_owner_mask, select.filter_level_mask, more_flags);
  }
  EnumHullfuncs_r = index;
  return EnumHullfuncs_r;
}

// **************************** Hullfunc File ****************************
// Initialize defaults.
// This should load the same defaults for all hosts. Host version handling
// is done at the time we're reading out the lists. Rationale: we do not
// necessarily know the host version when we're loading this. Maybe players
// even change the config on-the-fly.
void LoadDefaultHullfuncs() {
  constexpr int num_cloakers = 15;
  i16 i;
  // Bohemian
  uHullfunc::AddFunctionToHull(3, uHullfunc::SPC_HeatsTo50, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  uHullfunc::AddFunctionToHull(3, uHullfunc::SPC_ScansAllWormholes, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  // Loki
  uHullfunc::AddFunctionToHull(7, uHullfunc::SPC_AntiCloak, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  // Eros
  uHullfunc::AddFunctionToHull(8, uHullfunc::SPC_CoolsTo50, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  // Brynhild
  uHullfunc::AddFunctionToHull(9, uHullfunc::SPC_Bioscan, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  // Darkwing
  uHullfunc::AddFunctionToHull(29, uHullfunc::SPC_AdvancedCloak, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  // Resolute
  uHullfunc::AddFunctionToHull(31, uHullfunc::SPC_AdvancedCloak, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  // D19b
  uHullfunc::AddFunctionToHull(39, uHullfunc::SPC_GloryDeviceHigh, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  // Saber
  uHullfunc::AddFunctionToHull(41, uHullfunc::SPC_GloryDeviceLow, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  // Lady Royale
  uHullfunc::AddFunctionToHull(42, uHullfunc::SPC_Gambling, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  // BR4, BR5, MBR
  for (rt::Up f15(i, 44, 46); f15.go; f15.next()) {
    uHullfunc::AddFunctionToHull(i, uHullfunc::SPC_Gravitonic, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  }
  // B200
  uHullfunc::AddFunctionToHull(51, uHullfunc::SPC_Hyperdrive, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  // Firecloud
  uHullfunc::AddFunctionToHull(56, uHullfunc::SPC_Chunneling, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  // Onyx
  uHullfunc::AddFunctionToHull(64, uHullfunc::SPC_HeatsTo100, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  // SSD
  uHullfunc::AddFunctionToHull(69, uHullfunc::SPC_ImperialAssault, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  // PL21
  uHullfunc::AddFunctionToHull(77, uHullfunc::SPC_Hyperdrive, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  // Pawn
  uHullfunc::AddFunctionToHull(84, uHullfunc::SPC_FullBioscan, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  // Falcon
  uHullfunc::AddFunctionToHull(87, uHullfunc::SPC_Hyperdrive, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  // Cobol
  uHullfunc::AddFunctionToHull(96, uHullfunc::SPC_Ramscoop, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  uHullfunc::AddFunctionToHull(96, uHullfunc::SPC_Bioscan, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  // Aries
  uHullfunc::AddFunctionToHull(97, uHullfunc::SPC_AdvancedRefinery, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  // NRS
  uHullfunc::AddFunctionToHull(104, uHullfunc::SPC_Refinery, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  // Merlin
  uHullfunc::AddFunctionToHull(105, uHullfunc::SPC_Alchemy, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  for (rt::Up f16(i, 1, num_cloakers); f16.go; f16.next()) {
    uHullfunc::AddFunctionToHull(uHullfunc::pc.LoadDefaultHullfuncs_cloakers[i], uHullfunc::SPC_Cloak, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
  }
}

// LoadDefaultHullfuncs
// Clear everything. Same as 'Initialize=Clear'.
void LoadBlankHullfuncs() {
  i16 i;
  for (rt::Up f17(i, 0, uVPACC::HullCnt); f17.go; f17.next()) {
    (*rt::nn(uHullfunc::pv.hull_funcs))[i].count = 0;
  }
}

// Parse hullfunc.txt file.
// fn      file name
// in_sec  whether we already are in the correct section
struct LoadHullfuncPart_F {
  const rt::PStr<255>& fn;
  Bool in_sec;
  uccFileUtil::TBuf buf;
  rt::PStr<255> s;
  rt::PStr<255> s1;
  rt::PStr<255> s2;
  i16 i;
  i16 j;
  i16 k;
  i16 l;
  rt::Set<0,32> Hull;
  uHullfunc::THullFunctionAssignment AssignTo;
  i16 Level;
  i16 Func;
  Bool LoadHullfuncPart_r;
  // 4.1.75: a hull number of the file.  planets.nu (c2nu.pl): the number is a planets.nu
  // hull id (1..3999), the places come from [HULLS] of VPA64NU.INI; else a VPA hull place.
  void IncludeHullNum(i32 k) {
    i16 p;
    if (uVPAData::v.Addon.NU) {
      for (rt::Up f18(p, 1, uVPACC::HullCnt); f18.go; f18.next()) {
        if (uNuGame::NuHullOf(p) == k) {
          rt::incl(Hull, p);
        }
      }
      return;
    }
    if (k > 0 && k <= uVPACC::HullCnt) {
      rt::incl(Hull, k);
    }
  }
  void ParseAllowed(rt::PStr<255>& s, rt::PStr<255>& tmp, Bool race) {
    i16 Add;
    i16 Rem;
    i16 v_;
    i16 i;
    i16 j;
    Bool neg;
    uHullfunc::THullFunction hf;
    // Bail out early if we have a problem
    if (Func < 0) {
      return;
    }
    // Figure out what to add and remove
    Add = 0;
    Rem = 0;
    while (!rt::empty(s)) {
      uHullfunc::Split(s, rt::PStr<255>(rt::lit(" ")), tmp, s);
      if (!rt::empty(tmp)) {
        if (rt::cmp(rt::sv(tmp), rt::lit("*")) == 0 || rt::cmp(rt::sv(tmp), rt::lit("+")) == 0) {
          Add = uHullfunc::ALL_PLAYERS;
          Rem = 0;
        } else if (rt::cmp(rt::sv(tmp), rt::lit("-")) == 0) {
          Add = 0;
          Rem = uHullfunc::ALL_PLAYERS;
        } else {
          if (tmp[1] == '-') {
            neg = true;
            rt::del(tmp, 1, 1);
          } else {
            neg = false;
          }
          rt::val(rt::sv(tmp), i, j);
          if (j == 0) {
            v_ = 0;
            if (race) {
              for (rt::Up f19(j, 1, 11); f19.go; f19.next()) {
                if (rt::as<rt::Arr<i16,1,11>>(uVPAData::c.Race)[j] == i) {
                  v_ += rt::shls(1, j);
                }
              }
            } else {
              if (i > 0 && i <= 11) {
                v_ = rt::shls(1, i);
              }
            }
            if (neg) {
              Add = Add & (i16)~v_;
              Rem = Rem | v_;
            } else {
              Add = Add | v_;
              Rem = Rem & (i16)~v_;
            }
          }
        }
      }
    }
    // Now do it
    hf.LevelMask = Level;
    hf.BasicFunction = Func;
    hf.HostId = -1;
    j = uHullfunc::GetFunctionId(hf);
    if (j >= 0) {
      for (rt::Up f20(i, 1, uVPACC::HullCnt); f20.go; f20.next()) {
        if (Hull.has(i)) {
          uHullfunc::AddFunctionToHull(i, j, Add, Rem, AssignTo);
        }
      }
    }
  }
  Bool run() {
    uVPACC::OpenFile(rt::PStr<15>(rt::sv(fn)), 0);
    if (uVPACC::v.ofStream == nullptr) {
      LoadHullfuncPart_r = false;
      return LoadHullfuncPart_r;
    }
    uHullfunc::LoadBlankHullfuncs();
    uccFileUtil::InitBuf(uVPACC::v.ofStream, buf);
    Hull = rt::Set<0,32>(rt::mkset({}));
    AssignTo = uHullfunc::asHull;
    Level = uHullfunc::ALL_LEVELS;
    Func = -1;
    while (uccFileUtil::c.FileError == 0) {
      uccFileUtil::ReadStr(uVPACC::v.ofStream, s, buf);
      i = rt::pos(rt::lit("#"), rt::sv(s));
      if (i != 0) {
        s[0] = (Char)(i - 1);
      }
      for (rt::Up f21(i, 1, s.len); f21.go; f21.next()) {
        if (s[i] == 0x09) {
          s[i] = ' ';
        }
      }
      uVPACC::Strip1(s);
      if (rt::empty(s)) {
      } else if (s[1] == '%') {
        rt::del(s, 1, 1);
        uVPACC::Strip1(s);
        in_sec = rt::cmp(rt::sv(uHullfunc::Upstr(s)), rt::lit("HULLFUNC")) == 0;
      } else if (in_sec) {
        i = rt::pos(rt::lit("="), rt::sv(s));
        if (i != 0) {
          rt::sassign(s1, rt::sv(rt::copy(rt::sv(s), 1, i - 1)));
          rt::del(s, 1, i);
          uVPACC::Strip1(s1);
          uVPACC::Strip1(s);
          if (uPHostM::PMatch(rt::PStr<15>(rt::lit("AssignTo")), rt::PStr<15>(rt::sv(s1)))) {
            if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Ship")), rt::PStr<15>(rt::sv(s)))) {
              AssignTo = uHullfunc::asNewShips;
            } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Hull")), rt::PStr<15>(rt::sv(s)))) {
              AssignTo = uHullfunc::asHull;
            }
          } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Hull")), rt::PStr<15>(rt::sv(s1)))) {
            Hull = rt::Set<0,32>(rt::mkset({}));
            while (!rt::empty(s)) {
              uHullfunc::Split(s, rt::PStr<255>(rt::lit(",")), s1, s);
              if (s1[1] >= '0' && s1[1] <= '9') {
                // numeric
                uHullfunc::Split(s1, rt::PStr<255>(rt::lit("-")), s1, s2);
                uVPACC::Strip1(s1);
                uVPACC::Strip1(s2);
                rt::val(rt::sv(s1), k, j);
                if (j > 1) {
                  rt::val(rt::sv(rt::copy(rt::sv(s1), 1, j - 1)), k, j);
                }
                if (j == 0 && k > 0 && (k <= uVPACC::HullCnt || uVPAData::v.Addon.NU)) {
                  // 4.1.75: planets.nu ids
                  if (rt::empty(s2)) {
                    IncludeHullNum(k);
                  } else {
                    rt::val(rt::sv(s2), l, j);
                    if (j > 1) {
                      rt::val(rt::sv(rt::copy(rt::sv(s), 1, j - 1)), l, j);
                    }
                    if (j == 0 && (l <= uVPACC::HullCnt || (uVPAData::v.Addon.NU && l < 4000))) {
                      while (k <= l) {
                        IncludeHullNum(k);
                        // 4.1.75: was Include(Hull, k)
                        ++k;
                      }
                    }
                  }
                }
              } else {
                // name or '*'
                uVPACC::Strip1(s1);
                if (rt::cmp(rt::sv(s1), rt::lit("*")) == 0) {
                  Hull = rt::Set<0,32>(rt::mkset({{1,uVPACC::HullCnt}}));
                } else {
                  rt::sassign(s1, rt::sv(uHullfunc::Upstr(s1)));
                  for (rt::Up f22(i, 1, uVPACC::HullCnt); f22.go; f22.next()) {
                    rt::sassign(s2, rt::sv(uVPAData::v.Hulls[i].name));
                    uStrF::Upper(s2);
                    if (s1.len <= s2.len && rt::cmp(rt::sv(rt::copy(rt::sv(s2), 1, s1.len)), rt::sv(s1)) == 0) {
                      rt::incl(Hull, i);
                      break;
                    }
                  }
                }
              }
            }
          } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Function")), rt::PStr<15>(rt::sv(s1)))) {
            Func = uHullfunc::GetBasicFunctionByName(s);
          } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("RacesAllowed")), rt::PStr<15>(rt::sv(s1)))) {
            ParseAllowed(s, s1, true);
            Level = uHullfunc::ALL_LEVELS;
          } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("PlayersAllowed")), rt::PStr<15>(rt::sv(s1)))) {
            ParseAllowed(s, s1, false);
            Level = uHullfunc::ALL_LEVELS;
          } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Initialize")), rt::PStr<15>(rt::sv(s1)))) {
            if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Clear")), rt::PStr<15>(rt::sv(s)))) {
              uHullfunc::LoadBlankHullfuncs();
            } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Default")), rt::PStr<15>(rt::sv(s)))) {
              uHullfunc::LoadDefaultHullfuncs();
            }
          } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Level")), rt::PStr<15>(rt::sv(s1)))) {
            uHullfunc::Split(s, rt::PStr<255>(rt::lit("-")), s1, s2);
            uHullfunc::Strip(s1);
            uHullfunc::Strip(s2);
            rt::val(rt::sv(s1), k, j);
            if (j == 0 && k >= 0 && k <= 10) {
              if (rt::empty(s2)) {
                l = 10;
              } else {
                rt::val(rt::sv(s2), l, j);
                if (j != 0) {
                  l = 10;
                }
              }
              Level = 0;
              while (k <= l) {
                Level += rt::shls(1, k);
                ++k;
              }
              Level = Level & uHullfunc::ALL_LEVELS;
            }
          }
        }
      }
    }
    uVPACC::CloseFile();
    LoadHullfuncPart_r = true;
    return LoadHullfuncPart_r;
  }
};
Bool LoadHullfuncPart(const rt::PStr<255>& fn, Bool in_sec) {
  LoadHullfuncPart_F f_{fn, in_sec};
  return f_.run();
}

// *************************** Public Interface **************************
// Get name of a basic function
rt::PStr<255> GetBasicFunctionName(i16 f) {
  rt::PStr<7> s;
  rt::PStr<255> GetBasicFunctionName_r;
  if (f >= 0 && f <= uHullfunc::NUM_FUNCTIONS) {
    rt::sassign(GetBasicFunctionName_r, rt::sv(uHullfunc::pc.HullfuncNames[f]));
  } else {
    rt::str(rt::fi(f), s);
    rt::sassign(GetBasicFunctionName_r, rt::cat(rt::lit("<"), rt::sv(s), rt::lit(">")));
  }
  return GetBasicFunctionName_r;
}

// GetBasicFunctionName
rt::PStr<255> GetBasicFunctionTitle(i16 f) {
  constexpr int NumHullfuncNames = 41;
  rt::PStr<255> GetBasicFunctionTitle_r;
  if (f >= 0 && f <= uHullfunc::NUM_FUNCTIONS) {
    rt::sassign(GetBasicFunctionTitle_r, rt::sv((*(rt::PStr<255>*)uHullfunc::pc.GetBasicFunctionTitle_HullfuncNames[f + 1])));
  } else {
    rt::sassign(GetBasicFunctionTitle_r, rt::sv(uHullfunc::GetBasicFunctionName(f)));
  }
  return GetBasicFunctionTitle_r;
}

// Add definition of ship function from util.dat
void AddSpecialDef(const uUtilFmt::Util57SpecialDef& sd) {
  uHullfunc::THullFunction hf;
  hf.BasicFunction = sd.func;
  hf.LevelMask = sd.levelmask & uHullfunc::ALL_LEVELS;
  hf.HostId = sd.id;
  uHullfunc::GetFunctionId(hf);
}

// Add ship functions from util.dat
void AddShipFunctions(void* data, i16 size) {
  i16 i;
  for (rt::Up f23(i, 1, size / 2 - 1); f23.go; f23.next()) {
    uHullfunc::AddFunctionToShip((*(rt::Arr<i16,0,1000>*)data)[0], (*(rt::Arr<i16,0,1000>*)data)[i]);
  }
}

// AddShipFunctions
// Initialize hull function management
void InitHullfunc() {
  uHullfunc::pv.ship_funcs = (uHullfunc::TShipFunctionArray*)uVPACC::Malloc((int)sizeof(uHullfunc::TShipFunctionArray));
  if (uHullfunc::pv.ship_funcs == nullptr) {
    uHullfunc::MemoryFailure();
  }
  uHullfunc::pv.hull_funcs = (uHullfunc::THullAssignArray*)uVPACC::Malloc(3072);
  if (uHullfunc::pv.hull_funcs == nullptr) {
    uHullfunc::MemoryFailure();
  }
  uHullfunc::pv.synth_num = 0;
  uHullfunc::pv.synth_alloc = 0;
  uHullfunc::pv.synth_ptr = nullptr;
}

// InitHullfunc
// Shut down hull function management
void DoneHullfunc() {
  i16 i;
  rt::freemem((void*)uHullfunc::pv.synth_ptr);
  uHullfunc::pv.synth_num = 0;
  uHullfunc::pv.synth_alloc = 0;
  uHullfunc::pv.synth_ptr = nullptr;
  for (rt::Up f24(i, 1, uVPACC::NUM_SHIPS); f24.go; f24.next()) {
    if ((*rt::nn(uHullfunc::pv.ship_funcs))[i].alloc != 0) {
      rt::freemem((void*)(*rt::nn(uHullfunc::pv.ship_funcs))[i].p);
    }
  }
  rt::freemem((void*)uHullfunc::pv.ship_funcs);
  uHullfunc::pv.ship_funcs = nullptr;
  for (rt::Up f25(i, 0, uVPACC::HullCnt); f25.go; f25.next()) {
    if ((*rt::nn(uHullfunc::pv.hull_funcs))[i].alloc != 0) {
      rt::freemem((void*)(*rt::nn(uHullfunc::pv.hull_funcs))[i].p);
    }
  }
  rt::freemem((void*)uHullfunc::pv.hull_funcs);
  uHullfunc::pv.hull_funcs = nullptr;
}

// DoneHullfunc
// 4.1.75: planets.nu advanced cloak hulls (client: advancedCloakHulls = 29, 31, 3033, 1047)
// burn no cloak fuel; c2nu.pl's HULLFUNC.TXT lists them as Cloak only.
void NuAdvancedCloak() {
  i16 p;
  i32 h;
  for (rt::Up f26(p, 1, uVPACC::HullCnt); f26.go; f26.next()) {
    h = uNuGame::NuHullOf(p);
    if (((h == 29 || h == 31) || h == 3033) || h == 1047) {
      uHullfunc::AddFunctionToHull(p, uHullfunc::SPC_AdvancedCloak, uHullfunc::ALL_PLAYERS, 0, uHullfunc::asHull);
    }
  }
}

void LoadHullfuncFile() {
  if (!(uHullfunc::LoadHullfuncPart(rt::PStr<255>(rt::lit("shiplist.txt")), false) || uHullfunc::LoadHullfuncPart(rt::PStr<255>(rt::lit("hullfunc.txt")), true))) {
    uHullfunc::LoadDefaultHullfuncs();
  }
  if (uVPAData::v.Addon.NU) {
    uHullfunc::NuAdvancedCloak();
  }
  // 4.1.75
  uHullfunc::FindRacialAbilities();
}

// LoadHullfuncFile
// ******************************* Sorting *******************************
// Sort an array of hull functions
void SortHullfuncArray(uHullfunc::THullFunctionArray* ptr, i16 len, uHullfunc::TProcAnon sf, i16 arg) {
  uHullfunc::THullFunction tmp;
  i16 i;
  i = 2;
  while (i <= len) {
    if (sf((*rt::nn(ptr))[i], (*rt::nn(ptr))[i - 1], arg)) {
      tmp = (*rt::nn(ptr))[i - 1];
      (*rt::nn(ptr))[i - 1] = (*rt::nn(ptr))[i];
      (*rt::nn(ptr))[i] = tmp;
      if (i > 2) {
        --i;
      }
    } else {
      ++i;
    }
  }
}

// SortHullfuncArray
Bool CompareLevelMask(i16 a, i16 b) {
  i16 la;
  i16 lb;
  Bool CompareLevelMask_r;
  la = 0;
  while ((a & rt::shls(1, la)) == 0 && la < 16) {
    ++la;
  }
  lb = 0;
  while ((b & rt::shls(1, lb)) == 0 && lb < 16) {
    ++lb;
  }
  if (la != lb) {
    CompareLevelMask_r = la < lb;
  } else {
    CompareLevelMask_r = a > b;
  }
  return CompareLevelMask_r;
}

// Sort by function Id, then by level, then by player, then by assigned status.
// Arg is player mask.
Bool SortForNewShip(const uHullfunc::THullFunction& a, const uHullfunc::THullFunction& b, i16 arg) {
  Bool SortForNewShip_r;
  if ((a.AssignedTo == uHullfunc::asRace) != (b.AssignedTo == uHullfunc::asRace)) {
    SortForNewShip_r = (a.AssignedTo == uHullfunc::asRace) < (b.AssignedTo == uHullfunc::asRace);
  } else if (((a.RaceMask & arg) == 0) != ((b.RaceMask & arg) == 0)) {
    SortForNewShip_r = ((a.RaceMask & arg) == 0) < ((b.RaceMask & arg) == 0);
  } else if (a.LevelMask != b.LevelMask) {
    SortForNewShip_r = uHullfunc::CompareLevelMask(a.LevelMask, b.LevelMask);
  } else if (a.BasicFunction != b.BasicFunction) {
    SortForNewShip_r = a.BasicFunction < b.BasicFunction;
  } else if (a.RaceMask != b.RaceMask) {
    SortForNewShip_r = a.RaceMask > b.RaceMask;
  } else {
    SortForNewShip_r = a.AssignedTo < b.AssignedTo;
  }
  return SortForNewShip_r;
}

// ****************************** Formatting *****************************
rt::PStr<255> FormatLevelMask(i16 lm) {
  i16 am;
  i16 i;
  rt::PStr<63> s;
  rt::PStr<255> FormatLevelMask_r;
  am = uHullfunc::GetPossibleExperienceLevels();
  lm = lm & am;
  if (lm == am) {
    FormatLevelMask_r.len = 0;
  } else if (lm == 0) {
    rt::sassign(FormatLevelMask_r, rt::lit("no level"));
  } else if ((lm & lm - 1) == 0) {
    // one level
    i = 0;
    while ((lm & rt::shls(1, i)) == 0) {
      ++i;
    }
    rt::sassign(FormatLevelMask_r, rt::cat(rt::lit("level "), rt::sv(uVPACC::itoa(i))));
  } else {
    i = 0;
    while ((lm & rt::shls(1, i)) == 0) {
      ++i;
    }
    // now, i is the minimum level.
    if ((lm | (i64)rt::shls(1, i) - 1) == am) {
      // valid from level i onwards
      rt::sassign(FormatLevelMask_r, rt::cat(rt::lit("level "), rt::sv(uVPACC::itoa(i)), rt::lit("+")));
    } else {
      // mixed bag
      s.len = 0;
      while (i <= 10) {
        if ((lm & rt::shls(1, i)) != 0) {
          if (!rt::empty(s)) {
            uVPACC::CatChar(rt::as<rt::PStr<255>>(s), ',');
          }
          rt::sassign(s, rt::cat(rt::sv(s), rt::sv(uVPACC::itoa(i))));
        }
        ++i;
      }
      rt::sassign(FormatLevelMask_r, rt::cat(rt::lit("levels "), rt::sv(s)));
    }
  }
  return FormatLevelMask_r;
}

// FormatLevelMask
rt::PStr<255> FormatRaceMask(i16 rm) {
  i16 n;
  i16 i;
  rt::PStr<63> s;
  rt::PStr<255> FormatRaceMask_r;
  rm = rm & uHullfunc::ALL_PLAYERS;
  if (rm == uHullfunc::ALL_PLAYERS) {
    FormatRaceMask_r.len = 0;
  } else if (rm == 0) {
    rt::sassign(FormatRaceMask_r, rt::lit("nobody"));
  } else if ((rm & rm - 1) == 0) {
    // one race
    i = 1;
    while ((rm & rt::shls(1, i)) == 0 && i < 12) {
      ++i;
    }
    rt::sassign(FormatRaceMask_r, rt::cat(rt::lit("player "), rt::sv(uVPACC::itoa(i))));
  } else {
    n = (i16)~rm & uHullfunc::ALL_PLAYERS;
    if ((n & n - 1) == 0) {
      // all but one race
      i = 1;
      while ((n & rt::shls(1, i)) == 0 && i < 12) {
        ++i;
      }
      rt::sassign(FormatRaceMask_r, rt::cat(rt::lit("all but player "), rt::sv(uVPACC::itoa(i))));
    } else {
      // mixed bag
      s.len = 0;
      for (rt::Up f27(i, 1, 11); f27.go; f27.next()) {
        if ((rm & rt::shls(1, i)) != 0) {
          if (!rt::empty(s)) {
            uVPACC::CatChar(rt::as<rt::PStr<255>>(s), ',');
          }
          rt::sassign(s, rt::cat(rt::sv(s), rt::sv(uVPACC::itoa(i))));
        }
      }
      rt::sassign(FormatRaceMask_r, rt::cat(rt::lit("players "), rt::sv(s)));
    }
  }
  return FormatRaceMask_r;
}

// FormatRaceMask
// All-in-one test
Bool ShipOrHullDoes(i16 sid, i16 f1, i16 f2, i16 f3) {
  i16 n;
  Bool ShipOrHullDoes_r;
  if (uHullfunc::ShipDoes(sid, f1, f2, f3)) {
    ShipOrHullDoes_r = true;
  } else {
    n = uHullfunc::GetShipExperience(sid);
    if (n >= 0) {
      n = rt::shls(1, n);
    }
    ShipOrHullDoes_r = uHullfunc::HullDoes(rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[sid])->hull, f1, f2, f3, rt::shls(1, uVPAData::RealShipOwner(sid)), n, uHullfunc::hf_NoNewShips);
  }
  return ShipOrHullDoes_r;
}

// ShipOrHullDoes
// Check whether ship has any hullfunc assigned to the ship
// (and not to the class)
Bool ShipHasAnySpecificHullfunc(i16 sid) {
  Bool ShipHasAnySpecificHullfunc_r;
  ShipHasAnySpecificHullfunc_r = sid > 0 && sid <= uVPACC::NUM_SHIPS && (*rt::nn(uHullfunc::pv.ship_funcs))[sid].count != 0;
  return ShipHasAnySpecificHullfunc_r;
}

// ShipHasAnySpecificHullfunc
Bool HaveAnyRacialAbilities() {
  Bool HaveAnyRacialAbilities_r;
  HaveAnyRacialAbilities_r = (*rt::nn(uHullfunc::pv.hull_funcs))[0].count != 0;
  return HaveAnyRacialAbilities_r;
}

void init_() {
}

void fini_() {
}
void reset_() {
  rt::reinit(pv);
  rt::reinit(pc);
}
}}
