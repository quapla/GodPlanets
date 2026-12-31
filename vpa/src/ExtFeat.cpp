// Part of GodPlanets. First version translated from vpa64/src/vpa/extfeat.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// *******************************************************************
// * Extended Features for VPA
// *  2004 by Christian Graefe
// * based on 'CGExtensions to VPA' version 0.38 for VPA 3.61e
// * (c) 2003 by Christian Graefe <cg@graefe.net>
// * (c) 2013 by VPA-Team
// *
// * $Id: extfeat.pas,v 1.30 2016/07/16 07:55:40 sfplanets Exp $
// *
// * The features implemented here originate from an extension to VPA
// * formerly known to only a few people as 'CGExt'. They have been
// * merged with the main source tree and will no longer be maintained.
// * separately.
// *
// *******************************************************************
#include <cmath>
#include <cstdio>
#include <cstring>
#include "ExtFeat.h"
#include "AuxF.h"
#include "Building.h"
#include "ccFileUtil.h"
#include "Config.h"
#include "ConfigIO.h"
#include "Details.h"
#include "Dos.h"
#include "GPHost.h"
#include "Hullfunc.h"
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
#include "NuRules.h"
#include "VPA3.h"
#include "VPA4.h"
#include "VPACC.h"
#include "VPAData.h"
#include "VPAExit.h"
#include "VPAInit.h"
namespace GodPlanet {
namespace uExtFeat {
C_ c;
struct ResStatRec;
struct BCLine;
struct Note;
struct ItemNotes;
struct PConn;
struct IonFcCenters;
constexpr int qaDisplayN = 14;
constexpr int qaHeight = 27;
constexpr int StatListMax = 10;
constexpr int StatMaskValue = 255;
constexpr int StatMaskVariant = 65280;
constexpr rt::SV TransmissionMarker = rt::lit("<<< VPA Data Transmission >>>");
constexpr int MaxOSize = 400;
constexpr int BCStrategiesN = 5;
constexpr int NoteX = 63;
constexpr int NoteY = 12;
constexpr int NoteCols = 16;
constexpr int NoteLines = 20;
constexpr int NoteLineHeight = 10;
constexpr int NoteKeyY = 340;
constexpr int MAX_NEIGHBORS = 60;
constexpr int FPlanet = 1;
constexpr int FBase = 2;
constexpr int FShip = 4;
constexpr int FTeleport = 8;
constexpr int FIs = 16;
constexpr int FNoIs = 239;
constexpr int NoteBody = 343;
constexpr int StatBody = 100;
constexpr int IonFcMax = 3969;
using DataMsgBuf = rt::Arr<u16,0,239>;
using DataMsgPtr = uExtFeat::DataMsgBuf*;
using ResStatPtr = uExtFeat::ResStatRec*;
#pragma pack(push,1)
struct ResStatRec {
  uExtFeat::ResStatRec* prev, *next;
  i16 race, turn;
  i32 colonists0, colonists1;
  i32 natives0, natives1;
  i16 mines0;
  i16 factories0;
  i16 defenses0;
  i32 supplies0, supplies1;
  i32 funds0, funds1;
  i32 N0, N1, N2, T0, T1, T2, D0, D1, D2, M0, M1, M2;
  i16 planets0;
  i16 bases0, bases1;
  i16 ships0, ships1;
};
#pragma pack(pop)
static_assert(sizeof(ResStatRec)==116);
using BCLinePtr = uExtFeat::BCLine*;
#pragma pack(push,1)
struct BCLine {
  uExtFeat::BCLine* prev, *next;
  i16 turn;
  i16 pid;
  uVPAData::PRec* p;
};
#pragma pack(pop)
static_assert(sizeof(BCLine)==28);
using NotePtr = uExtFeat::Note*;
#pragma pack(push,1)
struct Note {
  uExtFeat::Note* next;
  i16 item;
  u8 lines;
  rt::Arr<rt::PStr<16>,1,20> text;
};
#pragma pack(pop)
static_assert(sizeof(Note)==351);
using ItemNotesPtr = uExtFeat::ItemNotes*;
#pragma pack(push,1)
struct ItemNotes {
  uExtFeat::ItemNotes* prev, *next;
  i16 turn;
  uExtFeat::Note* root;
};
#pragma pack(pop)
static_assert(sizeof(ItemNotes)==26);
using FleetReportArr = rt::Arr<i16,1,2047>;
using FleetReportPtr = uExtFeat::FleetReportArr*;
enum CGExtDXCSec : u8 { dxcsPlanets, dxcsUnknown };
enum ScoringMethodKey : u8 { smAutoScore, smPTScore, smUnknown };
enum CGExtCfgKey : u8 { extCConnection, extConnectionDist, extShowMapBorder, extAutoDisapprove, extShowColonistPrediction, extScoringMethod, extShowCheckMark, extShowScoreValue, extConfirmNotes, extStickyMouseRange, extNuCloakFuelModel, extVcrResultFirst, extShipNames, kUnknown };
using PConnPtr = uExtFeat::PConn*;
#pragma pack(push,1)
struct PConn {
  i16 id;
  rt::Arr<i16,1,60> neighbor;
};
#pragma pack(pop)
static_assert(sizeof(PConn)==122);
using PConnArr = rt::Arr<uExtFeat::PConn*,1,2047>;
using PConnArrPtr = uExtFeat::PConnArr*;
using NoteImage = uExtFeat::Note;
using GroupImage = uExtFeat::ItemNotes;
#pragma pack(push,1)
struct IonFcCenters {
  i16 n;
  rt::Arr<i16,1,3969> x, y;
};
#pragma pack(pop)
static_assert(sizeof(IonFcCenters)==15878);
void TestSound();
void TestChar();
i16 CheckClone(uVPAData::TRec* t, i16 baseId);
void DrawCredits();
void InitWarning(rt::PStr<255> msg);
i16 CGExtCHappyChange(uVPAData::PRec* p);
i16 CGExtNHappyChange(uVPAData::PRec* p);
i32 ExtFeatPlanetIncome(uVPAData::PRec* p);
void DrawCommonItem(i16 offs);
void DrawPlanetItem(i16 number, i16 offs);
void DrawTeleportItem(i16 number, i16 offs);
void DrawBaseItem(i16 number, i16 offs);
void DrawShipItem(i16 number, i16 offs);
void DrawItem(i16 item, i16 offs);
void DrawCursor(i16 offs, u8 color);
void ClearArea();
i16 ItemCount(u8& filter);
void DrawChoice(u8 filter);
void DrawItems(u8& filter);
i16 ItemAt(i16 offs, u8& filter);
void SetActList(i16 obj, Bool approved);
void ResRecClear(uExtFeat::ResStatRec* rec);
void DisposeStats();
uExtFeat::ResStatRec* GetStat(i16 turn);
uExtFeat::ResStatRec* GetPrevStat(i16 turn);
uExtFeat::ResStatRec* GetClosestStat(i16 turn);
void AddStat(uExtFeat::ResStatRec* rec);
i32 NPopulationLimit(uVPAData::PRec* p);
i32 CPopulationLimit(uVPAData::PRec* p);
void CountResources(uVPAData::TRec* trec, uExtFeat::ResStatRec* rec);
void InitOwnStatData();
Bool NotesFit(rt::File& g, i32 w);
Bool StatsFit(rt::File& g, i32 w);
i32 PtrWidth(rt::File& g, Bool notes);
Bool PtrFileDamaged(rt::PStr<255> name, Bool notes);
Bool KeepDamaged(rt::PStr<255> name, Bool notes);
void SelectStatData(i16 race);
void SaveStatData();
void ClearStatList();
void ToggleStatValue(i16 listItem);
void DrawHistory(i16 turnDisplayed);
void WriteResourceStats();
Bool CheckSender(u8 sender);
void ExtFeatParseData(u8 sender, uMessages::Msg m, u8 offs);
void ChooseReceivers();
void ExtFeatTransmitDataEncoded(rt::PStr<20> name, uExtFeat::DataMsgBuf* buf, u16 size);
void ExtFeatTransmitData(rt::PStr<20> name, void* obj, u16 size);
void TransmitObjectTo(i16 lock, i16 recipient);
Bool OpenText(rt::Text& f, rt::PStr<24> name, Bool mustbe);
void CloseText(rt::Text& f);
void HandleDXCSubscriptions();
void DisposeBC();
uExtFeat::BCLine* GetLastBCLine();
void InitBC();
void RecalcBC(uExtFeat::BCLine* start);
void AppendBCLine(uExtFeat::BCLine* parent);
void BCChangeOwner(i16 owner);
void BCAcceptPln();
void BCDump(rt::Text& t);
void BCFile();
void BCStratToolStructures(uVPAData::PRec* p, i16 mineralThh, i16 miningThh, i16 maxMines);
void BCStratToolTax(uVPAData::PRec* p, i16 minHap, Bool nat);
i32 CGColGrow(uExtFeat::BCLine* l);
void BCStratBorgGrowthOptimized(u8 maxLines);
void BCStratBorgConstantTax(u8 maxLines);
void BCStratGrowthOptimized(u8 maxLines);
void BCStratConstantTax(u8 maxLines);
void Borgculator();
void ClearNote(uExtFeat::Note* n);
void CopyNote(uExtFeat::Note n1, uExtFeat::Note& n2);
uExtFeat::Note* CreateNote(i16 item);
uExtFeat::ItemNotes* GetItemNotesRoot();
void DisposeNotes();
uExtFeat::ItemNotes* GetItemNotes(i16 turn);
uExtFeat::Note* GetNote(i16 item, i16 turn);
void SetNote(uExtFeat::Note* note, i16 turn);
void SaveNotes();
void LoadNotes();
void DrawNoteScreen();
void ClearKeyArea();
void ClearNoteArea();
void WriteLine(u8 y, rt::PStr<40> s);
Bool AskYN(Char ykey, Char nkey);
Bool EditNote(uExtFeat::Note* note);
void NoteHeaderPlanet(i16 item);
void NoteHeaderShip(i16 item);
void DrawNote(uExtFeat::Note* note);
void ShowNote(i16 item);
void IonFcMove(i16 x, i16 y, i16 heading, i16 warp, i16& nx, i16& ny);
void IonFcGetCenters(uVPAData::IRec* ion, i16 turns, uExtFeat::IonFcCenters& c_);
void IonFcDraw(uVPAData::IRec* ion, i16 turns, u8 col);
void IonForecastHost();
void SetIonStormColors();
void EscapeShip();
void IonFixShip();
void IonStormWayPoint();
void CalcShipCosts(i16 hull, i16 engine, i16 nBeam, i16 beam, i16 nTorp, i16 torp, i32& t, i32& d, i32& m, i32& c_);
uExtFeat::ScoringMethodKey GetScoringMethod();
i32 GetShipScoreEmpty(i16 hull, i16 engine, i16 nBeam, i16 beam, i16 nTorp, i16 torp);
i32 GetShipScoreCargo(i16 hull, i16 torp);
i32 GetShipScoreTotal(i16 hull, i16 engine, i16 nBeam, i16 beam, i16 nTorp, i16 torp);
void InitFleetReport();
void SortFleet();
void DrawPic(uVPAData::LRtype lr, i16 x, i16 y);
void ShowFleetReport();
void ResetDummyShip(uVPAData::SRec* s);
void InitConnectionData();
void DisposeConnectionData();
Bool IsNeighbor(i16 p1, i16 p2, i16 dist, Bool dist_is_warp);
void DrawTerritory();
void CGExtOpenGraphHook();
void VictoryFromMessage(const uMessages::Msg& m);
#pragma pack(push,1)
struct PV {
  i16 qaCursor;
  i16 qaOffset;
  i16 qaItemCount;
  i16 currentStatRace;
  uExtFeat::ResStatRec* statOwnRoot;
  uExtFeat::ResStatRec* statRoot;
  rt::Arr<i16,1,10> statList;
  uExtFeat::BCLine* bcRoot;
  rt::PStr<64> bcFilename;
  u8 bcStrat;
  uExtFeat::ItemNotes* itemNotesRoot;
  uExtFeat::FleetReportArr* fleetReport;
  uExtFeat::PConnArr* pCon;
  i16 pConDist;
  Bool pConDistIsWarp;
  i16 pConTurn;
  uVPAData::SRec* dummyShip;
  rt::Arr<u8,0,107> stImg;
  rt::Arr<u8,1,2047> EscWas;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  i16 ConnectionDist = 9;
  u8 cConn = uptcgraph::DarkGray;
  Bool qaDataChg = uAuxF::No;
  i16 dist0 = 9;
  i16 tmpConnDist = -1;
  rt::Arr<rt::PStr<20>,1,5> BCStrategies = {{rt::PStr<20>(rt::lit("none")), rt::PStr<20>(rt::lit("Borg Growth Opt.")), rt::PStr<20>(rt::lit("Borg Constant Tax")), 
        rt::PStr<20>(rt::lit("Growth Optimized")), rt::PStr<20>(rt::lit("Constant Tax"))}};
  Bool NoteDataChg = uAuxF::No;
  rt::Arr<Char,1,6> DXC_PREFIX = rt::tochars<rt::Arr<Char,1,6>>(rt::lit("VPADXC"));
  rt::Arr<Char,1,4> DXC_POSTFIX = rt::tochars<rt::Arr<Char,1,4>>(rt::lit(".INI"));
  rt::Arr<Char,1,11> DXC_RACE_CHAR = rt::tochars<rt::Arr<Char,1,11>>(rt::lit("123456789ab"));
  rt::Arr<Char,1,10> CGExtDXCSecNames = rt::tochars<rt::Arr<Char,1,10>>(rt::lit("PLANETS  "));
  Bool PlayerRSTUnpacked = false;
  rt::Arr<Char,1,20> ScoringMethodNames = rt::tochars<rt::Arr<Char,1,20>>(rt::lit("AUTOSCORE PTSCORE   "));
  rt::Arr<rt::PStr<8>,0,2> ScoringMethodLabels = {{rt::PStr<8>(rt::lit("AScore")), rt::PStr<8>(rt::lit("PTScore")), rt::PStr<8>(rt::lit("unknown"))}};
  rt::Arr<rt::PStr<20>,0,2> ScoringMethodLongLabels = {{rt::PStr<20>(rt::lit("AutoScore")), rt::PStr<20>(rt::lit("PTScore")), rt::PStr<20>(rt::lit("unknown"))}};
  rt::Arr<u8,1,10> StatColor = {{uptcgraph::LightBlue, uptcgraph::LightGreen, uptcgraph::LightRed, uptcgraph::Yellow, uptcgraph::LightCyan, uptcgraph::LightMagenta, uptcgraph::White, 
        uptcgraph::LightGray, uptcgraph::Brown, uptcgraph::Green}};
  rt::Arr<Char,1,194> CGExtKeyNames = rt::tochars<rt::Arr<Char,1,194>>(rt::lit("CONNECTION CONNECTIONDIST SHOWMAPBORDER AUTODISAPPROVE SHOWCOLONISTPREDICTION SCORINGMETHOD SHOWCHECKMARK SHOWSCOREVALUE CONFIRMNOTES STICKYMOUSERANGE NUCLOAKFUELMODEL VCRRESULTFIRST SHIPNAMES  "));
  rt::Arr<u16,1,13> DrawTerritory_RaceColor = {{uptcgraph::White, uptcgraph::Yellow, uptcgraph::LightGreen, uptcgraph::Brown, uptcgraph::Cyan, uptcgraph::LightMagenta, uptcgraph::LightGray, 
        uptcgraph::LightRed, uptcgraph::Magenta, uptcgraph::LightBlue, uptcgraph::LightCyan, uptcgraph::Green, uptcgraph::DarkGray}};
};
#pragma pack(pop)
static PC pc;

// *****************************************************************************
// ** common **
void TestSound() {
  i16 i;
  for (rt::Up f1(i, 1, 50); f1.go; f1.next()) {
    uAuxF::Sound(100 + rt::random32(500));
    uAuxF::Delay(5);
  }
  uAuxF::NoSound();
}

void TestChar() {
  i16 i;
  i16 j;
  for (rt::Up f2(i, 0, 15); f2.go; f2.next()) {
    for (rt::Up f3(j, 0, 15); f3.go; f3.next()) {
      uptcgraph::OutTextXY(i * 8, j * 8, rt::PStr<255>(rt::chs((Char)(j * 16 + i))));
    }
  }
}

i16 CheckClone(uVPAData::TRec* t, i16 baseId) {
  i16 i;
  i16 x;
  i16 y;
  uVPAData::SRec* h;
  i16 CheckClone_r;
  if (t == nullptr || rt::nn(t)->data == nullptr) {
    return CheckClone_r;
  }
  CheckClone_r = -1;
  if (!uVPAData::c.Cloning || uVPAData::c.CloneCost[uVPAData::v.player] == 32767) {
    return CheckClone_r;
  }
  {
    auto& w1 = (*rt::nn(rt::nn(t)->data));
    x = w1.xyplan[baseId][1];
    y = w1.xyplan[baseId][2];
  }
  for (rt::Up f4(i, 1, uVPAData::NUM_SHIPS); f4.go; f4.next()) {
    h = rt::nn(rt::nn(t)->data)->ship[i];
    if (h != nullptr && h->x == x && h->y == y && rt::nn(h)->when == uVPAData::v.turn && rt::nn(h)->owner == uVPAData::v.player && !uVPAData::OwnShipDesign(uVPAData::v.player, rt::nn(h)->hull)) {
      if (!uVPAData::FCEq(rt::nn(h)->fcode, rt::lit("cln"))) {
        CheckClone_r = 0;
      } else {
        CheckClone_r = i;
        return CheckClone_r;
      }
    }
  }
  return CheckClone_r;
}

void DrawCredits() {
  uScreen::Clear(uScreen::MX0, uScreen::SRX, 463, 479);
  uptcgraph::SetColor(uptcgraph::DarkGray);
}

void InitWarning(rt::PStr<255> msg) {
  rt::writeln(rt::Output);
  rt::writeln(rt::Output, {rt::fs(rt::cat(rt::lit("WARNING: "), rt::sv(msg)))});
  uVPAData::c.GPause = uAuxF::Yes;
}

// Alternative happyness calculation for Borgculator. Hiss-Mission is ignored
// but this function works on planet record *only*
i16 CGExtCHappyChange(uVPAData::PRec* p) {
  i16 i;
  i16 tempCtax;
  i16 CGExtCHappyChange_r;
  i = 0;
  if (p != nullptr) {
    {
      auto& w2 = (*rt::nn(p));
      tempCtax = w2.Ctax;
      if (w2.Cstat < 31) {
        tempCtax = 0;
      }
      // No taxation below happy=31 -> corrected
      if (w2.colonists > 0 && w2.owner != -1 && tempCtax != -1 && w2.climate != -1 && w2.mines != -1 && w2.factories != -1) {
        i = rt::round_(1000.0 - rt::sqrt_((double)w2.colonists) - (double)(tempCtax * 80) - (double)(rt::abs64(w2.climate - uAuxF::IIF(uVPAData::c.Race[w2.owner] == 7, 0, 50)) * 3) - (double)((w2.mines + w2.factories) / 3)) / 100;
      }
    }
  }
  CGExtCHappyChange_r = i;
  return CGExtCHappyChange_r;
}

// Special round function used in THost.
i32 TRound(double d) {
  i32 TRound_r;
  if (rt::fabs_(d) - (double)rt::trunc_(rt::fabs_(d)) == 0.5) {
    if (rt::trunc_(d) % 2 == 0) {
      TRound_r = rt::trunc_(d);
    } else if (d > 0.0) {
      TRound_r = rt::trunc_(d) + 1;
    } else {
      TRound_r = rt::trunc_(d) - 1;
    }
  } else {
    TRound_r = rt::round_(d);
  }
  return TRound_r;
}

// Calculate one turn of mine decay and return resulting units.
i32 DecayMineUnits(i32 units, Bool web, i16 x, i16 y) {
  i32 DecayMineUnits_r;
  if (uVPAData::c.PHOST) {
    if (web) {
      DecayMineUnits_r = rt::trunc_((double)((100.0f - (float)uVPAData::c.WebMineDecayRate) / 100.0f * (float)units));
    } else {
      DecayMineUnits_r = rt::trunc_((double)((100.0f - (float)uVPAData::c.MineDecayRate) / 100.0f * (float)units));
    }
  } else if (uVPAData::v.Addon.NU && uNuGame::NuFieldInNebula(x, y, units)) {      // 1.0.30: 15 instead of 5 %
    DecayMineUnits_r = (i64)units - uExtFeat::TRound((double)(3.0f * (float)(web ? uVPAData::c.WebMineDecayRate : uVPAData::c.MineDecayRate) / 100.0f * (float)units)) - 1;
  } else if (web) {
    DecayMineUnits_r = (i64)units - uExtFeat::TRound((double)((float)uVPAData::c.WebMineDecayRate / 100.0f * (float)units)) - 1;
  } else {
    DecayMineUnits_r = (i64)units - uExtFeat::TRound((double)((float)uVPAData::c.MineDecayRate / 100.0f * (float)units) * uNuRules::MineDensity(units, web)) - 1;
  }
  return DecayMineUnits_r;
}

// 4.0a19: size today of a mine field that was last seen in turn 'when'.
// The stored units are those of that turn (bit 2 of web: without that turn's
// decay); one decay is added for every turn since.  An estimate: sweeping,
// laying and explosions in between are unknown.
i32 AgedMineUnits(i32 units, u8 web, i16 when, i16 x, i16 y) {
  i16 n;
  i32 AgedMineUnits_r;
  if ((web & 4) == 4) {
    units = uExtFeat::DecayMineUnits(units, (web & 1) == 1, x, y);
  }
  n = uVPAData::v.turn - when;
  while (n > 0 && units > 0) {
    units = uExtFeat::DecayMineUnits(units, (web & 1) == 1, x, y);
    --n;
  }
  AgedMineUnits_r = uAuxF::MaxL(units, 0);
  return AgedMineUnits_r;
}

i16 MineRadius(i32 units) {
  i16 MineRadius_r;
  if (uVPAData::v.Addon.NU) {
    // 4.0a19: planets.nu cuts off
    MineRadius_r = rt::trunc_(rt::sqrt_((double)uAuxF::MaxL(units, 0) / uNuRules::MineDensity(units, uAuxF::No)));
  } else if (uVPAData::c.PHOST) {
    MineRadius_r = rt::round_(rt::sqrt_((double)uAuxF::MaxL(units, 0)));
  } else {
    MineRadius_r = uExtFeat::TRound(rt::sqrt_((double)uAuxF::MaxL(units, 0)));
  }
  return MineRadius_r;
}

// Alternative happyness calculation for Borgculator. Hiss-Mission is ignored
// but this function works on planet record *only*
i16 CGExtNHappyChange(uVPAData::PRec* p) {
  i16 i;
  i16 tempNtax;
  i16 CGExtNHappyChange_r;
  i = 0;
  if (p != nullptr) {
    {
      auto& w3 = (*rt::nn(p));
      tempNtax = w3.Ntax;
      if (w3.Nstat < 31) {
        tempNtax = 0;
      }
      // No taxation below happy=31 -> corrected
      if (w3.Nrace > 0 && w3.natives > 0 && w3.Ntax != -1 && w3.Ngovt != -1 && w3.mines != -1 && w3.factories != -1) {
        i = rt::round_(500.0 - rt::sqrt_((double)w3.natives) - (double)(tempNtax * 85) - (double)((w3.mines + w3.factories) / 2) + (double)(w3.Ngovt * 50)) / 100 + uAuxF::IIF(w3.Nrace == 4, 10, 0);
      }
    }
  }
  CGExtNHappyChange_r = i;
  return CGExtNHappyChange_r;
}

// PlanetIncome function using alternative happiness functions.
i32 ExtFeatPlanetIncome(uVPAData::PRec* p) {
  i32 l;
  i32 c_;
  i16 nt;
  i32 ExtFeatPlanetIncome_r;
  l = 0;
  if (p != nullptr) {
    {
      auto& w4 = (*rt::nn(p));
      if (w4.colonists > 0 && w4.Ctax != -1 && w4.Nrace != -1 && w4.natives != -1 && w4.Ntax != -1 && w4.Ngovt != -1 && w4.owner > 0) {
        const i16 gpct = uExtFeat::c.CGPlanId > 0 ? uVPAData::NatPctNext(uExtFeat::c.CGPlanId, w4.Ngovt) : (i16)(w4.Ngovt * 20);
        if (w4.colonists != 0) {
          l = 0;
          if (w4.Nrace != 5) {
            l = rt::round_(uVPAData::NatTaxMC(w4.natives, w4.Ntax, gpct));
          }
          if (w4.colonists < l) {
            l = w4.colonists;
          }
          if (w4.Nrace == 6) {
            l = (i64)l * 2;
          }
          if (w4.Nstat + uExtFeat::CGExtNHappyChange(p) < 31) {
            l = 0;
          }
          // No tax cash when happy < 31
          if (w4.Cstat + uExtFeat::CGExtCHappyChange(p) < 31) {
            c_ = 0;
          } else {
            c_ = w4.colonists;
          }
          // Correct native tax calculation for Cyborg: Natives will never pay more than 20%!
          if (w4.Ntax > uVPAData::c.TaxNBound[w4.owner]) {
            nt = uVPAData::c.TaxNBound[w4.owner];
            l = 0;
            if (w4.Nrace != 5) {
              l = rt::round_(uVPAData::NatTaxMC(w4.natives, nt, gpct));
            }
            if (w4.colonists < l) {
              l = w4.colonists;
            }
            if (w4.Nrace == 6) {
              l = (i64)l * 2;
            }
          }
          if (uVPAData::v.PHOSTver[1] > '2') {
            // char(50) = '2'
            l = (i64)l * uVPAData::c.TaxNRate[w4.owner] / 100 + rt::round_((double)((i64)c_ * w4.Ctax) / 1000.0) * uVPAData::c.TaxCRate[w4.owner] / 100;
          } else {
            l = (i64)l * uVPAData::c.TaxRate[w4.owner] / 100 + rt::round_((double)((i64)c_ * w4.Ctax) / 1000.0) * uVPAData::c.TaxRate[w4.owner] / 100;
          }
          if (l > uVPAData::c.MaxIncome) {
            l = uVPAData::c.MaxIncome;
          }
        }
      }
    }
  }
  ExtFeatPlanetIncome_r = l;
  return ExtFeatPlanetIncome_r;
}

// Object is not Teleport, to call GetTransport
void DrawCheckMark(i16 x, i16 y, u8 c_) {
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
  uptcgraph::SetWriteMode(uptcgraph::NormalPut);
  uptcgraph::SetColor(c_);
  uptcgraph::Line(x + 1, y + 3, x + 3, y + 5);
  uptcgraph::Line(x + 3, y + 5, x + 3, y);
  uptcgraph::Line(x + 3, y, x + 4, y);
}

void DrawCommonItem(i16 offs) {
  uptcgraph::SetColor(uptcgraph::DarkGray);
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
  uptcgraph::Line(uScreen::MX0 + 1, 72 + offs * uExtFeat::qaHeight - 1, uScreen::SRX - 1, 72 + offs * uExtFeat::qaHeight - 1);
  uptcgraph::Line(uScreen::MX0 + 1, 72 + (offs + 1) * uExtFeat::qaHeight - 3, uScreen::SRX - 1, 72 + (offs + 1) * uExtFeat::qaHeight - 3);
}

void DrawPlanetItem(i16 number, i16 offs) {
  rt::PStr<100> s;
  uVPAData::PRec* p;
  uVPAData::EPln ep;
  u8 col;
  Bool note;
  uExtFeat::DrawCommonItem(offs);
  if (number < 1 || number > uVPAData::NUM_PLANETS) {
    return;
  }
  {
    auto& w5 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    p = w5.planet[number];
    ep = w5.eplan[number];
  }
  if (p == nullptr) {
    return;
  }
  note = uExtFeat::HasNote(number | uVPAData::LockP);
  col = uAuxF::IIF((uVPAData::v.actlist[number] & uVPAData::LockP) == uVPAData::LockP, uptcgraph::DarkGray, uScreen::c.cPInfo);
  rt::sassign(s, rt::sv(uStrF::NStr(number)));
  if (s.len < 3) {
    uStrF::LPad(rt::as<rt::PStr<255>>(s), 3);
  }
  uptcgraph::SetColor(col);
  uptcgraph::OutTextXY(uScreen::MX0, 72 + offs * uExtFeat::qaHeight, rt::cat(rt::lit("[P"), rt::sv(s), rt::lit("] ")));
  uptcgraph::OutTextXY(uScreen::MX0 + (7 + uAuxF::IIF(note, 1, 0)) * 8, 72 + offs * uExtFeat::qaHeight, rt::PStr<255>(rt::sv((*rt::nn(uVPAData::v.PlanName))[number])));
  // friendly code
  if (rt::cmp(rt::sv(rt::nn(p)->fcode), rt::lit("\377\377\377")) != 0) {
    uScreen::WriteFCode(uScreen::MX0 + 4 + 0, 72 + offs * uExtFeat::qaHeight + 8, col, rt::nn(p)->fcode);
  }
  // colonist tax
  if (rt::nn(p)->Ctax == 0) {
    s.len = 0;
  } else {
    rt::sassign(s, rt::cat(rt::lit("C"), rt::sv(uStrF::NStr(rt::nn(p)->Ctax)), rt::lit("%")));
  }
  if (s.len < 5) {
    uStrF::LPad(rt::as<rt::PStr<255>>(s), 5);
  }
  uptcgraph::SetColor(col);
  uptcgraph::OutTextXY(uScreen::MX0 + 4 + 32, 72 + offs * uExtFeat::qaHeight + 8, rt::PStr<255>(rt::sv(s)));
  // native tax
  if (rt::nn(p)->Nrace != 0) {
    if (rt::nn(p)->Ntax == 0) {
      s.len = 0;
    } else {
      rt::sassign(s, rt::cat(rt::lit("N"), rt::sv(uStrF::NStr(rt::nn(p)->Ntax)), rt::lit("%")));
    }
    if (s.len < 5) {
      uStrF::LPad(rt::as<rt::PStr<255>>(s), 5);
    }
    uptcgraph::SetColor(col);
    uptcgraph::OutTextXY(uScreen::MX0 + 4 + 72, 72 + offs * uExtFeat::qaHeight + 8, rt::PStr<255>(rt::sv(s)));
  }
  // funds
  if (rt::nn(p)->funds != -1) {
    if (rt::nn(p)->funds == 0) {
      s.len = 0;
    } else {
      rt::sassign(s, rt::cat(rt::lit("$"), rt::sv(uStrF::NStr(rt::nn(p)->funds))));
    }
    if (s.len < 6) {
      uStrF::LPad(rt::as<rt::PStr<255>>(s), 6);
    }
    uptcgraph::SetColor(col);
    uptcgraph::OutTextXY(uScreen::MX0 + 4 + 0, 72 + offs * uExtFeat::qaHeight + 16, rt::PStr<255>(rt::sv(s)));
  }
  // supplies
  if (rt::nn(p)->supplies != -1) {
    if (rt::nn(p)->supplies == 0) {
      s.len = 0;
    } else {
      rt::sassign(s, rt::cat(rt::lit("Sp"), rt::sv(uStrF::NStr(rt::nn(p)->supplies))));
    }
    if (s.len < 7) {
      uStrF::LPad(rt::as<rt::PStr<255>>(s), 7);
    }
    uptcgraph::SetColor(col);
    uptcgraph::OutTextXY(uScreen::MX0 + 4 + 56, 72 + offs * uExtFeat::qaHeight + 16, rt::PStr<255>(rt::sv(s)));
  }
  // note icon
  if (note) {
    uExtFeat::DrawNoteIcon(uScreen::MX0 + 56, 72 + offs * uExtFeat::qaHeight, uAuxF::IIF(uExtFeat::GetActList(number | uVPAData::LockP), uExtFeat::NoteIconColorInactive, uExtFeat::NoteIconColor));
  }
}

void DrawTeleportItem(i16 number, i16 offs) {
  rt::PStr<100> s;
  u8 col;
  u8 c_;
  i16 pla;
  i16 amount;
  uExtFeat::DrawCommonItem(offs);
  if (number < 1 || number > uVPAData::NUM_PLANETS) {
    return;
  }
  if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[number] == nullptr) {
    return;
  }
  {
    auto& w6 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[number]));
    // s:=NStr(number);
    // if length(s) < 3 then LPad(s,3);
    // Get TX-Transfer
    pla = uVPA4::GetTeleportDataTX(number, c_, amount);
    if (pla == -1) {
      rt::sassign(s, rt::cat(rt::lit(" -> No RX"), rt::chs(uVPAData::c.TPFCode[c_])));
      col = uptcgraph::LightMagenta;
    } else if (pla > 0) {
      rt::sassign(s, rt::cat(rt::lit("-> #"), rt::sv(rt::copy(rt::cat(rt::lit("  "), rt::sv(uStrF::NStr(pla))), rt::length(uStrF::NStr(pla)), 3)), rt::lit(":")));
      col = uptcgraph::Magenta;
      if (amount > 9999) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit(">10"), rt::lit("'")));
      } else {
        rt::sassign(s, rt::cat(rt::sv(s), rt::sv(rt::copy(rt::cat(rt::lit("   "), rt::sv(uStrF::NStr0(amount))), rt::length(uStrF::NStr0(amount)), 4))));
      }
      rt::sassign(s, rt::cat(rt::sv(s), rt::chs(uVPAData::c.TPFCode[c_])));
    } else {
      // No TX-Code check RX-Code
      pla = uVPA4::GetTeleportDataRX(number, c_, amount);
      col = uptcgraph::LightGreen;
      if (pla == -1) {
        rt::sassign(s, rt::cat(rt::lit(" <- No TX"), rt::chs(uVPAData::c.TPFCode[c_])));
      } else if (pla == -2) {
        rt::sassign(s, rt::lit(" <- ID too high"));
      } else if (pla > 0) {
        rt::sassign(s, rt::cat(rt::lit("<- "), rt::sv(rt::copy(rt::cat(rt::lit("  "), rt::sv(uStrF::NStr(pla))), rt::length(uStrF::NStr(pla)), 3)), rt::lit("^ :")));
        col = uptcgraph::Green;
        if (amount > 9999) {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit(">10"), rt::lit("'")));
        } else {
          rt::sassign(s, rt::cat(rt::sv(s), rt::sv(rt::copy(rt::cat(rt::lit("   "), rt::sv(uStrF::NStr0(amount))), rt::length(uStrF::NStr0(amount)), 4))));
        }
        rt::sassign(s, rt::cat(rt::sv(s), rt::chs(uVPAData::c.TPFCode[c_])));
      } else {
        rt::sassign(s, rt::lit("No RX/TX Code"));
        if (uVPAData::FCPre(w6.fcode, 'P', 'B') && rt::in(w6.fcode[3], {{'1','1'}, {'2','2'}, {'3','3'}, {'4','4'}, {'5','5'}, {'6','6'}, {'7','7'}, {'8','8'}, {'9','9'}})) {
          col = uptcgraph::Yellow;
        } else {
          col = uptcgraph::LightGray;
        }
      }
    }
    uptcgraph::SetColor(col);
    if (rt::cmp(rt::sv(w6.fcode), rt::lit("\377\377\377")) != 0) {
      uScreen::WriteFCode(uScreen::MX0 + 4, 72 + offs * uExtFeat::qaHeight, col, w6.fcode);
    }
    uptcgraph::OutTextXY(uScreen::MX0 + 4 + 32, 72 + offs * uExtFeat::qaHeight, rt::PStr<255>(rt::sv(s)));
    // Show Ressources
    if (w6.colonists > 9999) {
      rt::sassign(s, rt::lit(">10'"));
    } else {
      rt::sassign(s, rt::sv(rt::copy(rt::cat(rt::lit("   "), rt::sv(uStrF::NStr0(w6.colonists))), rt::length(uStrF::NStr0(w6.colonists)), 4)));
    }
    rt::sassign(s, rt::cat(rt::sv(s), rt::lit("C ")));
    if (w6.N > 9999) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit(">10"), rt::lit("'")));
    } else {
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(rt::copy(rt::cat(rt::lit("   "), rt::sv(uStrF::NStr0(w6.N))), rt::length(uStrF::NStr0(w6.N)), 4))));
    }
    rt::sassign(s, rt::cat(rt::sv(s), rt::lit("N ")));
    if (w6.T > 9999) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit(">10"), rt::lit("'")));
    } else {
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(rt::copy(rt::cat(rt::lit("   "), rt::sv(uStrF::NStr0(w6.T))), rt::length(uStrF::NStr0(w6.T)), 4))));
    }
    rt::sassign(s, rt::cat(rt::sv(s), rt::lit("T ")));
    uptcgraph::OutTextXY(uScreen::MX0 + 4, 80 + offs * uExtFeat::qaHeight, rt::PStr<255>(rt::sv(s)));
    if (w6.D > 9999) {
      rt::sassign(s, rt::lit(">10'"));
    } else {
      rt::sassign(s, rt::sv(rt::copy(rt::cat(rt::lit("   "), rt::sv(uStrF::NStr0(w6.D))), rt::length(uStrF::NStr0(w6.D)), 4)));
    }
    rt::sassign(s, rt::cat(rt::sv(s), rt::lit("D ")));
    if (w6.M > 9999) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit(">10"), rt::lit("'")));
    } else {
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(rt::copy(rt::cat(rt::lit("   "), rt::sv(uStrF::NStr0(w6.M))), rt::length(uStrF::NStr0(w6.M)), 4))));
    }
    rt::sassign(s, rt::cat(rt::sv(s), rt::lit("M ")));
    if ((i64)w6.supplies + w6.funds > 9999) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit(">10"), rt::lit("'")));
    } else {
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(rt::copy(rt::cat(rt::lit("   "), rt::sv(uStrF::NStr0((i64)w6.supplies + w6.funds))), rt::length(uStrF::NStr0((i64)w6.supplies + w6.funds)), 4))));
    }
    rt::sassign(s, rt::cat(rt::sv(s), rt::lit("$ ")));
    uptcgraph::OutTextXY(uScreen::MX0 + 4, 88 + offs * uExtFeat::qaHeight, rt::PStr<255>(rt::sv(s)));
  }
}

void DrawBaseItem(i16 number, i16 offs) {
  rt::PStr<100> s;
  uVPAData::BRec* b;
  u8 col;
  i16 myrace;
  i16 clone;
  uVPAData::SRec* sh;
  uExtFeat::DrawCommonItem(offs);
  if (number < 1 || number > uVPAData::NUM_PLANETS) {
    return;
  }
  b = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[number];
  if (b == nullptr) {
    return;
  }
  col = uAuxF::IIF((uVPAData::v.actlist[number] & uVPAData::LockB) == uVPAData::LockB, uptcgraph::DarkGray, uScreen::c.cBInfo);
  rt::sassign(s, rt::sv(uStrF::NStr(number)));
  if (s.len < 3) {
    uStrF::LPad(rt::as<rt::PStr<255>>(s), 3);
  }
  uptcgraph::SetColor(col);
  uptcgraph::OutTextXY(uScreen::MX0, 72 + offs * uExtFeat::qaHeight, rt::cat(rt::lit("[B"), rt::sv(s), rt::lit("] "), rt::sv((*rt::nn(uVPAData::v.PlanName))[number])));
  {
    auto& w7 = (*rt::nn(b));
    if (uVPAData::c.TrueHullByRace) {
      myrace = uVPAData::c.Race[w7.owner];
    } else {
      myrace = w7.owner;
    }
    clone = uExtFeat::CheckClone(uVPAData::v.TTurn, number);
    if (w7.cHl != 0) {
      rt::sassign(s, rt::sv(uVPAData::v.Hulls[uVPAData::v.RaceHull[myrace][w7.cHl]].name));
      uptcgraph::OutTextXY(uScreen::MX0 + 4 + 0, 72 + offs * uExtFeat::qaHeight + 8, rt::cat(rt::lit("B\032"), rt::sv(s)));
    } else if (clone > 0) {
      sh = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[clone];
      rt::sassign(s, rt::sv(uVPAData::v.Hulls[rt::nn(sh)->hull].name));
      uptcgraph::OutTextXY(uScreen::MX0 + 4 + 0, 72 + offs * uExtFeat::qaHeight + 8, rt::cat(rt::lit("C\032"), rt::sv(s)));
    }
    s.len = 0;
    if (w7.Hl > 0) {
      if (w7.Hl < 10) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("H:"), rt::sv(uStrF::NStr(w7.Hl))));
      } else {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("H10")));
      }
    }
    if (w7.El > 0) {
      if (w7.El < 10) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" E:"), rt::sv(uStrF::NStr(w7.El))));
      } else {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" E10")));
      }
    }
    if (w7.Wl > 0) {
      if (w7.Wl < 10) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" W:"), rt::sv(uStrF::NStr(w7.Wl))));
      } else {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" W10")));
      }
    }
    if (w7.Tl > 0) {
      if (w7.Tl < 10) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" T:"), rt::sv(uStrF::NStr(w7.Tl))));
      } else {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" T10")));
      }
    }
    uptcgraph::OutTextXY(uScreen::MX0 + 4, 72 + offs * uExtFeat::qaHeight + 16, rt::PStr<255>(rt::sv(s)));
  }
}

void DrawShipItem(i16 number, i16 offs) {
  rt::PStr<100> s;
  uVPAData::SRec* sh;
  u8 col;
  Bool note;
  uExtFeat::DrawCommonItem(offs);
  if (number < 1 || number > uVPAData::NUM_SHIPS) {
    return;
  }
  sh = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[number];
  if (sh == nullptr) {
    return;
  }
  note = uExtFeat::HasNote(number | uVPAData::LockS);
  col = uAuxF::IIF((uVPAData::v.actlist[number] & uVPAData::LockS) == uVPAData::LockS, uptcgraph::DarkGray, uScreen::c.cSInfo);
  rt::sassign(s, rt::sv(uStrF::NStr(number)));
  if (s.len < 3) {
    uStrF::LPad(rt::as<rt::PStr<255>>(s), 3);
  }
  uptcgraph::SetColor(col);
  uptcgraph::OutTextXY(uScreen::MX0, 72 + offs * uExtFeat::qaHeight, rt::cat(rt::lit("[S"), rt::sv(s), rt::lit("] ")));
  uptcgraph::OutTextXY(uScreen::MX0 + (7 + uAuxF::IIF(note, 1, 0)) * 8, 72 + offs * uExtFeat::qaHeight, rt::PStr<255>(rt::sv(rt::nn(sh)->name)));
  if (rt::cmp(rt::sv(rt::nn(sh)->fcode), rt::lit("\377\377\377")) != 0) {
    uScreen::WriteFCode(uScreen::MX0 + 4 + 0, 72 + offs * uExtFeat::qaHeight + 8, col, rt::nn(sh)->fcode);
  }
  rt::sassign(s, rt::cat(rt::lit("W"), rt::sv(uStrF::NStr0(rt::nn(sh)->warp))));
  uptcgraph::SetColor(col);
  uptcgraph::OutTextXY(uScreen::MX0 + 4 + 32, 72 + offs * uExtFeat::qaHeight + 8, rt::PStr<255>(rt::sv(s)));
  rt::sassign(s, rt::sv(uStrF::NStr0(rt::nn(sh)->fuel)));
  if (s.len < 3) {
    uStrF::LPad(rt::as<rt::PStr<255>>(s), 3);
  }
  uptcgraph::SetColor(col);
  uptcgraph::OutTextXY(uScreen::MX0 + 4 + 56, 72 + offs * uExtFeat::qaHeight + 8, rt::PStr<255>(rt::sv(s)));
  // note icon
  if (note) {
    uExtFeat::DrawNoteIcon(uScreen::MX0 + 56, 72 + offs * uExtFeat::qaHeight, uAuxF::IIF(uExtFeat::GetActList(number | uVPAData::LockS), uExtFeat::NoteIconColorInactive, uExtFeat::NoteIconColor));
  }
}

void DrawItem(i16 item, i16 offs) {
  switch (item & uVPAData::LockHi) {
  case uVPAData::LockP: {
    uExtFeat::DrawPlanetItem(item & uVPAData::LockLo, offs);
    break;
  }
  case uVPAData::LockB: {
    uExtFeat::DrawBaseItem(item & uVPAData::LockLo, offs);
    break;
  }
  case uVPAData::LockS: {
    uExtFeat::DrawShipItem(item & uVPAData::LockLo, offs);
    break;
  }
  }
}

void DrawCursor(i16 offs, u8 color) {
  uptcgraph::SetColor(color);
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
  uptcgraph::Line(uScreen::MX0, 72 + offs * uExtFeat::qaHeight - 2, uScreen::SRX, 72 + offs * uExtFeat::qaHeight - 2);
  uptcgraph::Line(uScreen::MX0, 72 + (offs + 1) * uExtFeat::qaHeight - 2, uScreen::SRX, 72 + (offs + 1) * uExtFeat::qaHeight - 2);
  uptcgraph::Line(uScreen::MX0, 72 + offs * uExtFeat::qaHeight - 2, uScreen::MX0, 72 + (offs + 1) * uExtFeat::qaHeight - 2);
  uptcgraph::Line(uScreen::SRX, 72 + offs * uExtFeat::qaHeight - 2, uScreen::SRX, 72 + (offs + 1) * uExtFeat::qaHeight - 2);
}

void ClearArea() {
  uScreen::Clear(uScreen::MX0, 64, uScreen::SRX, 479);
}

i16 ItemCount(u8& filter) {
  i16 count;
  uVPAData::PRec* plan;
  uVPAData::SRec* ship;
  uVPAData::BRec* base;
  i16 i;
  i16 ItemCount_r;
  count = 0;
  for (rt::Up f5(i, 1, uVPAData::NUM_PLANETS); f5.go; f5.next()) {
    plan = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[i];
    if (plan != nullptr && rt::nn(plan)->owner == uVPAData::v.player && rt::nn(plan)->when == uVPAData::v.turn) {
      base = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[i];
      if ((filter & uExtFeat::FPlanet) > 0 && (((filter & uExtFeat::FTeleport) > 0 && base != nullptr) || (filter & uExtFeat::FTeleport) == 0)) {
        ++count;
      }
      if (base != nullptr) {
        if ((filter & uExtFeat::FBase) > 0) {
          ++count;
        }
      }
      if ((base == nullptr && rt::nn(plan)->build == 1) || base != nullptr) {
        if ((filter & uExtFeat::FTeleport) > 0) {
          ++count;
        }
      }
    }
  }
  for (rt::Up f6(i, 1, uVPAData::NUM_SHIPS); f6.go; f6.next()) {
    ship = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
    if (ship != nullptr && rt::nn(ship)->owner == uVPAData::v.player && (filter & uExtFeat::FShip) > 0) {
      ++count;
    }
  }
  ItemCount_r = count;
  return ItemCount_r;
}

void DrawChoice(u8 filter) {
  if ((filter & uExtFeat::FPlanet) > 0) {
    uptcgraph::SetColor(uptcgraph::White);
  } else {
    uptcgraph::SetColor(uptcgraph::DarkGray);
  }
  uptcgraph::OutTextXY(uScreen::MX0 + 4, 450, rt::PStr<255>(rt::lit("P")));
  if ((filter & uExtFeat::FBase) > 0) {
    uptcgraph::SetColor(uptcgraph::White);
  } else {
    uptcgraph::SetColor(uptcgraph::DarkGray);
  }
  uptcgraph::OutTextXY(uScreen::MX0 + 8 + 4, 450, rt::PStr<255>(rt::lit("B")));
  if ((filter & uExtFeat::FShip) > 0) {
    uptcgraph::SetColor(uptcgraph::White);
  } else {
    uptcgraph::SetColor(uptcgraph::DarkGray);
  }
  uptcgraph::OutTextXY(uScreen::MX0 + 16 + 4, 450, rt::PStr<255>(rt::lit("S")));
  if ((filter & uExtFeat::FTeleport) > 0) {
    uptcgraph::SetColor(uptcgraph::White);
  } else {
    uptcgraph::SetColor(uptcgraph::DarkGray);
  }
  uptcgraph::OutTextXY(uScreen::MX0 + 24 + 4, 450, rt::PStr<255>(rt::lit("V")));
  uScreen::DrawHelpPrompt();
}

void DrawItems(u8& filter) {
  uVPAData::PRec* plan;
  uVPAData::SRec* ship;
  uVPAData::BRec* base;
  i16 count;
  i16 i;
  uExtFeat::ClearArea();
  uExtFeat::DrawCredits();
  uExtFeat::DrawChoice(filter);
  count = 0;
  for (rt::Up f7(i, 1, uVPAData::NUM_PLANETS); f7.go; f7.next()) {
    plan = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[i];
    if (plan != nullptr && rt::nn(plan)->owner == uVPAData::v.player && rt::nn(plan)->when == uVPAData::v.turn) {
      base = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[i];
      if ((filter & uExtFeat::FPlanet) > 0 && (((filter & uExtFeat::FTeleport) > 0 && base != nullptr) || (filter & uExtFeat::FTeleport) == 0)) {
        if (count >= uExtFeat::pv.qaOffset) {
          uExtFeat::DrawItem(i | uVPAData::LockP, count - uExtFeat::pv.qaOffset);
        }
        ++count;
        if (count - uExtFeat::pv.qaOffset >= uExtFeat::qaDisplayN) {
          break;
        }
      }
      if (base != nullptr) {
        if ((filter & uExtFeat::FBase) > 0) {
          if (count >= uExtFeat::pv.qaOffset) {
            uExtFeat::DrawItem(i | uVPAData::LockB, count - uExtFeat::pv.qaOffset);
          }
          ++count;
          if (count - uExtFeat::pv.qaOffset >= uExtFeat::qaDisplayN) {
            break;
          }
        }
      }
      if ((base == nullptr && rt::nn(plan)->build == 1) || base != nullptr) {
        if ((filter & uExtFeat::FTeleport) > 0) {
          if (count >= uExtFeat::pv.qaOffset) {
            uExtFeat::DrawTeleportItem(i, count - uExtFeat::pv.qaOffset);
          }
          ++count;
          if (count - uExtFeat::pv.qaOffset >= uExtFeat::qaDisplayN) {
            break;
          }
        }
      }
    }
  }
  if (count - uExtFeat::pv.qaOffset < uExtFeat::qaDisplayN) {
    for (rt::Up f8(i, 1, uVPAData::NUM_SHIPS); f8.go; f8.next()) {
      ship = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
      if (ship != nullptr && rt::nn(ship)->owner == uVPAData::v.player && (filter & uExtFeat::FShip) > 0) {
        if (count >= uExtFeat::pv.qaOffset) {
          uExtFeat::DrawItem(i | uVPAData::LockS, count - uExtFeat::pv.qaOffset);
        }
        ++count;
        if (count - uExtFeat::pv.qaOffset >= uExtFeat::qaDisplayN) {
          break;
        }
      }
    }
  }
  uptcgraph::SetColor(uptcgraph::LightGray);
  if (uExtFeat::pv.qaOffset > 0) {
    uptcgraph::OutTextXY(uScreen::SRX - 8, 64, rt::PStr<255>(rt::chs(0x18)));
  }
  if (uExtFeat::pv.qaOffset + uExtFeat::qaDisplayN < uExtFeat::pv.qaItemCount) {
    uptcgraph::OutTextXY(uScreen::SRX - 8, 450, rt::PStr<255>(rt::chs(0x19)));
  }
}

i16 ItemAt(i16 offs, u8& filter) {
  uVPAData::PRec* plan;
  uVPAData::SRec* ship;
  uVPAData::BRec* base;
  i16 i;
  i16 count;
  i16 ItemAt_r;
  count = 0;
  for (rt::Up f9(i, 1, uVPAData::NUM_PLANETS); f9.go; f9.next()) {
    plan = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[i];
    if (plan != nullptr && rt::nn(plan)->owner == uVPAData::v.player && rt::nn(plan)->when == uVPAData::v.turn) {
      base = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[i];
      if ((filter & uExtFeat::FPlanet) > 0 && (((filter & uExtFeat::FTeleport) > 0 && base != nullptr) || (filter & uExtFeat::FTeleport) == 0)) {
        if (count == offs) {
          ItemAt_r = i | uVPAData::LockP;
          return ItemAt_r;
        }
        ++count;
      }
      if (base != nullptr) {
        if ((filter & uExtFeat::FBase) > 0) {
          if (count == offs) {
            ItemAt_r = i | uVPAData::LockB;
            return ItemAt_r;
          }
          ++count;
        }
      }
      if ((base == nullptr && rt::nn(plan)->build == 1) || base != nullptr) {
        if ((filter & uExtFeat::FTeleport) > 0) {
          if (count == offs) {
            ItemAt_r = i | uVPAData::LockW;
            // Wormhole GetTeleport
            return ItemAt_r;
          }
          ++count;
        }
      }
    }
  }
  for (rt::Up f10(i, 1, uVPAData::NUM_SHIPS); f10.go; f10.next()) {
    ship = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
    if (ship != nullptr && rt::nn(ship)->owner == uVPAData::v.player && (filter & uExtFeat::FShip) > 0) {
      if (count == offs) {
        ItemAt_r = i | uVPAData::LockS;
        return ItemAt_r;
      }
      ++count;
    }
  }
  return ItemAt_r;
}

void SetActList(i16 obj, Bool approved) {
  i16 n;
  i16 f;
  n = obj & uVPAData::LockLo;
  f = obj & uVPAData::LockHi;
  if (n < 1 || n > uVPAData::NUM_SHIPS) {
    return;
  }
  if (approved) {
    uVPAData::v.actlist[n] = uVPAData::v.actlist[n] | f;
  } else {
    uVPAData::v.actlist[n] = uVPAData::v.actlist[n] & (i16)~f;
  }
}

Bool GetActList(i16 obj) {
  i16 n;
  i16 f;
  Bool GetActList_r;
  GetActList_r = false;
  n = obj & uVPAData::LockLo;
  f = obj & uVPAData::LockHi;
  if (n < 1 || n > uVPAData::NUM_SHIPS) {
    return GetActList_r;
  }
  GetActList_r = (uVPAData::v.actlist[n] & f) == f;
  return GetActList_r;
}

void ShowQAOverview(u8 Filter) {
  i16 offs;
  i16 obj;
  i16 item;
  i16 item0;
  Bool focus;
  i16 x;
  i16 y;
  i16 sx;
  i16 sy;
  uMouse::c.MouseDisabled = true;
  uExtFeat::pv.qaItemCount = uExtFeat::ItemCount(Filter);
  uExtFeat::DrawItems(Filter);
  item = 0;
  do {
    item0 = uExtFeat::ItemAt(uExtFeat::pv.qaCursor, Filter);
    if (item0 != item) {
      item = item0;
      switch (item & uVPAData::LockHi) {
      case uVPAData::LockP: {
        obj = item;
        focus = true;
        uVPAData::v.lbase = nullptr;
        Filter = Filter & uExtFeat::FNoIs;
        break;
      }
      case uVPAData::LockW: {
        obj = item & uVPAData::LockLo | uVPAData::LockP;
        focus = true;
        uVPAData::v.lbase = nullptr;
        Filter = Filter | uExtFeat::FIs;
        break;
      }
      // UFO for Transport
      case uVPAData::LockB: {
        obj = item & uVPAData::LockLo | uVPAData::LockP;
        focus = true;
        Filter = Filter & uExtFeat::FNoIs;
        uVPAData::v.lbase = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[item & uVPAData::LockLo];
        break;
      }
      case uVPAData::LockS: {
        obj = item;
        focus = true;
        uVPAData::v.lbase = nullptr;
        Filter = Filter & uExtFeat::FNoIs;
        break;
      }
      }
    }
    if (focus) {
      focus = false;
      uVPA2::GetObjectCoord(obj, x, y);
      uVPA2::CenterMap(x, y, uAuxF::No);
      uScreen::Abs2Scr(x, y, sx, sy);
      uScreen::MoveMouseTo(sx, sy);
      uScreen::WriteCoord();
      if (uScreen::c.showF && (item & uVPAData::LockHi) == 18432) {
        uBuilding::ShowForecast();
      }
    }
    uExtFeat::DrawCursor(uExtFeat::pv.qaCursor - uExtFeat::pv.qaOffset, uptcgraph::White);
    uScreen::c.ch = uKeyboard::ReadKey();
    uExtFeat::DrawCursor(uExtFeat::pv.qaCursor - uExtFeat::pv.qaOffset, uptcgraph::Black);
    switch (uScreen::c.ch) {
    // up
    case 18432: {
      if (uExtFeat::pv.qaCursor > 0) {
        uExtFeat::pv.qaCursor = uExtFeat::pv.qaCursor - 1;
        if (uExtFeat::pv.qaCursor - uExtFeat::pv.qaOffset < 0) {
          uExtFeat::pv.qaOffset = uExtFeat::pv.qaOffset - 1;
          uExtFeat::DrawItems(Filter);
        }
      }
      break;
    }
    // down
    case 20480: {
      if (uExtFeat::pv.qaCursor + 1 < uExtFeat::pv.qaItemCount) {
        uExtFeat::pv.qaCursor = uExtFeat::pv.qaCursor + 1;
        if (uExtFeat::pv.qaCursor - uExtFeat::pv.qaOffset >= uExtFeat::qaDisplayN) {
          uExtFeat::pv.qaOffset = uExtFeat::pv.qaOffset + 1;
          uExtFeat::DrawItems(Filter);
        }
      }
      break;
    }
    // Pup
    case 18688: {
      uExtFeat::pv.qaCursor = uExtFeat::pv.qaCursor - uExtFeat::qaDisplayN;
      if (uExtFeat::pv.qaCursor < 0) {
        uExtFeat::pv.qaCursor = 0;
      }
      if (uExtFeat::pv.qaCursor - uExtFeat::pv.qaOffset < 0) {
        uExtFeat::pv.qaOffset = uExtFeat::pv.qaCursor;
        uExtFeat::DrawItems(Filter);
      }
      break;
    }
    // Pdown
    case 20736: {
      uExtFeat::pv.qaCursor = uExtFeat::pv.qaCursor + uExtFeat::qaDisplayN;
      if (uExtFeat::pv.qaCursor >= uExtFeat::pv.qaItemCount) {
        uExtFeat::pv.qaCursor = uExtFeat::pv.qaItemCount - 1;
      }
      if (uExtFeat::pv.qaCursor - uExtFeat::pv.qaOffset >= uExtFeat::qaDisplayN) {
        uExtFeat::pv.qaOffset = uExtFeat::pv.qaCursor - uExtFeat::qaDisplayN + 1;
        if (uExtFeat::pv.qaOffset < 0) {
          uExtFeat::pv.qaOffset = 0;
        }
        uExtFeat::DrawItems(Filter);
      }
      break;
    }
    // home
    case 18176: {
      uExtFeat::pv.qaCursor = 0;
      uExtFeat::pv.qaOffset = 0;
      uExtFeat::DrawItems(Filter);
      break;
    }
    // end
    case 20224: {
      uExtFeat::pv.qaCursor = uExtFeat::pv.qaItemCount - 1;
      uExtFeat::pv.qaOffset = uExtFeat::pv.qaCursor - uExtFeat::qaDisplayN + 1;
      if (uExtFeat::pv.qaOffset < 0) {
        uExtFeat::pv.qaOffset = 0;
      }
      uExtFeat::DrawItems(Filter);
      break;
    }
    // ^a
    case 1: {
      if (uVPAData::v.turn == uVPAData::c.today) {
        uExtFeat::SetActList(item, true);
        uExtFeat::DrawItems(Filter);
      }
      break;
    }
    // ^d
    case 4: {
      if (uVPAData::v.turn == uVPAData::c.today) {
        uExtFeat::SetActList(item, false);
        uExtFeat::DrawItems(Filter);
      }
      break;
    }
    // z
    case 122: {
      uVPA2::CenterMap(x, y, uAuxF::Yes);
      break;
    }
    // /
    case 47: {
      if (uVPAData::v.turn == uVPAData::c.today) {
        uExtFeat::SetActList(item, !uExtFeat::GetActList(item));
        uExtFeat::DrawItems(Filter);
      }
      break;
    }
    // _P
    case 80: {
      if ((Filter & uExtFeat::FPlanet) > 0) {
        Filter -= uExtFeat::FPlanet;
      } else {
        Filter += uExtFeat::FPlanet;
      }
      uExtFeat::pv.qaItemCount = uExtFeat::ItemCount(Filter);
      uExtFeat::DrawItems(Filter);
      item = 0;
      break;
    }
    // _S
    case 83: {
      if ((Filter & uExtFeat::FShip) > 0) {
        Filter -= uExtFeat::FShip;
      } else {
        Filter += uExtFeat::FShip;
      }
      uExtFeat::pv.qaItemCount = uExtFeat::ItemCount(Filter);
      uExtFeat::DrawItems(Filter);
      item = 0;
      break;
    }
    // _B
    case 66: {
      if ((Filter & uExtFeat::FBase) > 0) {
        Filter -= uExtFeat::FBase;
      } else {
        Filter += uExtFeat::FBase;
      }
      uExtFeat::pv.qaItemCount = uExtFeat::ItemCount(Filter);
      uExtFeat::DrawItems(Filter);
      item = 0;
      break;
    }
    // _V
    case 86: {
      if (uVPAData::v.Addon.Teleport) {
        if ((Filter & uExtFeat::FTeleport) > 0) {
          Filter -= uExtFeat::FTeleport;
        } else {
          Filter += uExtFeat::FTeleport;
        }
        uExtFeat::pv.qaItemCount = uExtFeat::ItemCount(Filter);
        uExtFeat::DrawItems(Filter);
        item = 0;
      }
      break;
    }
    // F1
    case 15104: {
      uScreen::c.helpscr = 15;
      uScreen::Help();
      uScreen::c.helpscr = 0;
      uVPA2::DrawMap(uAuxF::Yes);
      break;
    }
    // RET
    case 13: {
      if ((Filter & uExtFeat::FIs) > 0) {
        uScreen::c.ch = 0;
        uVPA4::GetTeleport(obj & uVPAData::LockLo);
        uExtFeat::DrawItems(Filter);
      }
      break;
    }
    }
  } while (!(uScreen::c.ch == 13 || uScreen::c.ch == 27));
  uExtFeat::ClearArea();
  if (uScreen::c.ch == 13) {
    uVPAData::c.force = obj;
  }
  uScreen::c.ForceKey = 13;
  uMouse::c.MouseDisabled = false;
}

// *****************************************************************************
// ** planet connections feature **
void ShowConnections() {
  rt::PStr<20> s;
  i16 d;
  i16 a;
  i16 i;
  i16 j;
  i16 x1;
  i16 y1;
  i16 x2;
  i16 y2;
  uVPA2::MouseMove();
  uMouse::c.MouseDisabled = true;
  // ClearInfo;
  uExtFeat::ClearArea();
  uExtFeat::DrawCredits();
  uptcgraph::SetColor(uptcgraph::White);
  uptcgraph::OutTextXY(uScreen::MX0, 72, rt::PStr<255>(rt::lit("Max. Distance :")));
  uptcgraph::OutTextXY(uScreen::MX0, 80, rt::PStr<255>(rt::lit(" [warp or lys]")));
  uptcgraph::SetColor(uptcgraph::LightGray);
  uptcgraph::OutTextXY(uScreen::MX0, 96, rt::PStr<255>(rt::sv(uStrF::NStr(uExtFeat::pc.dist0))));
  rt::sassign(s, rt::sv(uScreen::GetStr(uScreen::MX0, 96, 18)));
  uScreen::MouseOff();
  uScreen::Clear(uScreen::MX0, 70, uScreen::SRX, 111);
  rt::val(rt::sv(s), d, a);
  if (a == 0) {
    uExtFeat::pc.tmpConnDist = d;
  } else {
    uExtFeat::pc.tmpConnDist = 0;
  }
  // successful distance d if a=0
  uVPA2::DrawMap(uAuxF::Yes);
  uMouse::c.MouseDisabled = false;
  uScreen::MouseOn();
}

// new version using pre-built connection data
void DrawConnections(i16 dist, u8 color, Bool dist_is_warp) {
  i16 i;
  i16 j;
  i16 n;
  i16 x1;
  i16 y1;
  i16 x2;
  i16 y2;
  Bool os1;
  Bool os2;
  i16 tx1;
  i16 ty1;
  i16 tx2;
  i16 ty2;
  i32 dx;
  i32 dy;
  i32 dist2;
  i32 scdist;
  i32 smapsz;
  i16 xw;
  i16 yw;
  if (dist >= 0) {
    if (((dist != uExtFeat::pv.pConDist || (dist_is_warp && !uExtFeat::pv.pConDistIsWarp)) || (!dist_is_warp && uExtFeat::pv.pConDistIsWarp)) || rt::nn(uVPAData::v.TTurn)->turn != uExtFeat::pv.pConTurn) {
      uExtFeat::BuildConnectionData(dist, dist_is_warp);
    }
    uptcgraph::SetColor(color);
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    // calculate screen sizes needed for MapWrap
    if (uScreen::c.MapWrap) {
      scdist = dist + 150;
      // hack!
      scdist = (i64)scdist * uScreen::v.ratio2;
      scdist = rt::idiv(scdist, uScreen::v.ratio1);
      smapsz = uScreen::c.MapSize;
      smapsz = (i64)smapsz * uScreen::v.ratio2;
      smapsz = rt::idiv(smapsz, uScreen::v.ratio1);
    }
    {
      auto& w8 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      for (rt::Up f11(i, 1, uVPAData::NUM_PLANETS); f11.go; f11.next()) {
        if ((*rt::nn(uExtFeat::pv.pCon))[i] != nullptr) {
          for (rt::Up f12(n, 1, uExtFeat::MAX_NEIGHBORS); f12.go; f12.next()) {
            j = rt::nn((*rt::nn(uExtFeat::pv.pCon))[i])->neighbor[n];
            if (j < 0) {
              break;
            }
            os1 = uScreen::Abs2Scr(w8.xyplan[i][1], w8.xyplan[i][2], x1, y1);
            os2 = uScreen::Abs2Scr(w8.xyplan[j][1], w8.xyplan[j][2], x2, y2);
            if (os1 || os2) {
              if (uScreen::c.MapWrap) {
                dx = rt::abs64(x1 - x2);
                dy = rt::abs64(y1 - y2);
                dist2 = (i64)dx * dx + (i64)dy * dy;
                if (dist2 <= (i64)scdist * scdist) {
                  // standard connection
                  uVPA2::DrawWLine(x1, y1, x2, y2, uAuxF::No);
                } else {
                  // wraped connection, draw twice from planet to off-screen area
                  if (os2) {
                    xw = x1;
                    yw = y1;
                    if (dx > scdist) {
                      if (x1 > x2) {
                        xw = (i64)x1 - smapsz;
                      } else {
                        xw = (i64)x1 + smapsz;
                      }
                    }
                    if (dy > scdist) {
                      if (y1 > y2) {
                        yw = (i64)y1 - smapsz;
                      } else {
                        yw = (i64)y1 + smapsz;
                      }
                    }
                    uVPA2::DrawWLine(xw, yw, x2, y2, uAuxF::No);
                  }
                  if (os1) {
                    xw = x2;
                    yw = y2;
                    if (dx > scdist) {
                      if (x1 > x2) {
                        xw = (i64)x2 + smapsz;
                      } else {
                        xw = (i64)x2 - smapsz;
                      }
                    }
                    if (dy > scdist) {
                      if (y1 > y2) {
                        yw = (i64)y2 + smapsz;
                      } else {
                        yw = (i64)y2 - smapsz;
                      }
                    }
                    uVPA2::DrawWLine(x1, y1, xw, yw, uAuxF::No);
                  }
                }
              } else {
                uVPA2::DrawWLine(x1, y1, x2, y2, uAuxF::No);
              }
            }
          }
        }
      }
    }
  }
}

// *****************************************************************************
// ** resource stats **
void ResRecClear(uExtFeat::ResStatRec* rec) {
  i16 i;
  {
    auto& w9 = (*rt::nn(rec));
    w9.prev = nullptr;
    w9.next = nullptr;
    w9.turn = -1;
    w9.race = -1;
    w9.colonists0 = 0;
    w9.colonists1 = 0;
    w9.natives0 = 0;
    w9.natives1 = 0;
    w9.mines0 = 0;
    w9.factories0 = 0;
    w9.defenses0 = 0;
    w9.supplies0 = 0;
    w9.supplies1 = 0;
    w9.funds0 = 0;
    w9.funds1 = 0;
    w9.N0 = 0;
    w9.N1 = 0;
    w9.N2 = 0;
    w9.T0 = 0;
    w9.T1 = 0;
    w9.T2 = 0;
    w9.D0 = 0;
    w9.D1 = 0;
    w9.D2 = 0;
    w9.M0 = 0;
    w9.M1 = 0;
    w9.M2 = 0;
    w9.planets0 = 0;
    w9.bases0 = 0;
    w9.bases1 = 0;
    w9.ships0 = 0;
    w9.ships1 = 0;
  }
}

void DisposeStats() {
  uExtFeat::ResStatRec* item;
  item = uExtFeat::pv.statRoot;
  while (item != nullptr && rt::nn(item)->next != nullptr) {
    item = rt::nn(item)->next;
    rt::freemem((void*)rt::nn(item)->prev);
  }
  if (item != nullptr) {
    rt::freemem((void*)item);
  }
  uExtFeat::pv.statRoot = nullptr;
}

uExtFeat::ResStatRec* GetStat(i16 turn) {
  uExtFeat::ResStatRec* item;
  uExtFeat::ResStatRec* GetStat_r;
  item = uExtFeat::pv.statRoot;
  while (item != nullptr && rt::nn(item)->turn != turn) {
    item = rt::nn(item)->next;
  }
  GetStat_r = item;
  return GetStat_r;
}

uExtFeat::ResStatRec* GetPrevStat(i16 turn) {
  uExtFeat::ResStatRec* item;
  uExtFeat::ResStatRec* GetPrevStat_r;
  item = uExtFeat::pv.statRoot;
  GetPrevStat_r = nullptr;
  while (item != nullptr && rt::nn(item)->turn < turn) {
    GetPrevStat_r = item;
    item = rt::nn(item)->next;
  }
  return GetPrevStat_r;
}

uExtFeat::ResStatRec* GetClosestStat(i16 turn) {
  uExtFeat::ResStatRec* item;
  i16 diff;
  uExtFeat::ResStatRec* GetClosestStat_r;
  diff = 9999;
  item = uExtFeat::pv.statRoot;
  GetClosestStat_r = nullptr;
  while (item != nullptr && rt::abs64(rt::nn(item)->turn - turn) < diff) {
    GetClosestStat_r = item;
    diff = rt::abs64(rt::nn(item)->turn - turn);
    item = rt::nn(item)->next;
  }
  return GetClosestStat_r;
}

void AddStat(uExtFeat::ResStatRec* rec) {
  uExtFeat::ResStatRec* item;
  if (rec == nullptr || rt::nn(rec)->turn <= 0) {
    return;
  }
  rt::nn(rec)->prev = nullptr;
  rt::nn(rec)->next = nullptr;
  item = uExtFeat::GetStat(rt::nn(rec)->turn);
  if (item == nullptr) {
    item = uExtFeat::GetPrevStat(rt::nn(rec)->turn);
    if (item == nullptr) {
      if (uExtFeat::pv.statRoot != nullptr) {
        // insert before root item
        rt::nn(rec)->next = uExtFeat::pv.statRoot;
        rt::nn(uExtFeat::pv.statRoot)->prev = rec;
      }
      uExtFeat::pv.statRoot = rec;
    } else {
      // insert item
      if (rt::nn(item)->next != nullptr) {
        rt::nn(rt::nn(item)->next)->prev = rec;
        rt::nn(rec)->next = rt::nn(item)->next;
      }
      rt::nn(rec)->prev = item;
      rt::nn(item)->next = rec;
    }
  } else {
    // replace item
    rt::nn(rec)->next = rt::nn(item)->next;
    rt::nn(rec)->prev = rt::nn(item)->prev;
    if (rt::nn(item)->prev != nullptr) {
      rt::nn(rt::nn(item)->prev)->next = rec;
    }
    if (rt::nn(item)->next != nullptr) {
      rt::nn(rt::nn(item)->next)->prev = rec;
    }
  }
}

i32 SupplyProduction(uVPAData::PRec* p) {
  i32 prod;
  i32 tmp;
  i32 SupplyProduction_r;
  prod = 0;
  if (p != nullptr) {
    {
      auto& w10 = (*rt::nn(p));
      if (uVPAData::v.Addon.Unity) {
        prod = uVPAData::Unity_Disassemble(p);
      }
      // Adds DA? Supps Quapla
      if (w10.factories > 0) {
        prod = (i64)prod + w10.factories;
      }
      // supplies produced by Bovinoids
      if (w10.Nrace == 2 && w10.natives > 0) {
        tmp = w10.natives / 100;
        if (tmp > w10.colonists) {
          tmp = w10.colonists;
        }
        prod = (i64)prod + tmp;
      }
    }
  }
  SupplyProduction_r = prod;
  return SupplyProduction_r;
}

i32 NPopulationLimit(uVPAData::PRec* p) {
  i32 l;
  double g;
  i16 temp;
  i32 NPopulationLimit_r;
  l = uExtFeat::MaxPopulation;
  if (p != nullptr) {
    {
      auto& w11 = (*rt::nn(p));
      temp = 100 - w11.climate;
      if (rt::nn(p)->Nrace == 9) {
        // exception for siliconoids
        l = temp;
        // cast
        l = (i64)l * 1000;
      } else {
        l = rt::round_(rt::sin_(3.14 * ((double)(100 - temp) / 100.0)) * 150000.0);
      }
    }
  }
  NPopulationLimit_r = l;
  return NPopulationLimit_r;
}

i32 NativeGrowth(uVPAData::PRec* p, i16 num) {
  double g;
  i32 current;
  i32 limit;
  i32 tmp;
  i16 temp;
  i16 CstatCh;
  i16 NstatCh;
  i32 NativeGrowth_r;
  NativeGrowth_r = 0;
  g = 0.0;
  if (p != nullptr && rt::nn(p)->owner > 0) {
    // Natives won't grow without owner
    {
      auto& w12 = (*rt::nn(p));
      if (w12.Nrace <= 0 || w12.natives <= 0) {
        return NativeGrowth_r;
      }
      limit = uExtFeat::NPopulationLimit(p);
      current = w12.natives;
      temp = 100 - w12.climate;
      if (num > 0) {
        CstatCh = uVPAData::CHappyChange(num, true);
        NstatCh = uVPAData::NHappyChange(num, true);
      } else {
        CstatCh = uExtFeat::CGExtCHappyChange(p);
        NstatCh = uExtFeat::CGExtNHappyChange(p);
      }
      // cyborg assimilates natives first
      if (uVPAData::NuR(w12.owner) == 6 && w12.natives > 0 && w12.Nrace != 5) {
        tmp = (i64)w12.colonists * uVPAData::c.AssimilationRate / 100;
        if (w12.natives <= tmp) {
          current = 0;
        } else {
          current = (i64)current - tmp;
        }
      }
      // normal growth rate
      if (w12.natives < limit && w12.Nstat + NstatCh >= 70) {
        if (w12.Nrace == 9) {
          g = (double)temp / 100.0 * ((double)current / 25.0) * rt::fdiv(5.0, (double)(w12.Ntax + 5));
        } else {
          g = rt::sin_(3.14 * ((double)(100 - temp) / 100.0)) * ((double)current / 25.0) * rt::fdiv(5.0, (double)(w12.Ntax + 5));
        }
        if (current > 66000 && (uVPAData::v.Addon.NU || !uVPAData::c.PHOST)) {
          g = g / 2.0;                                     // 1.0.37: as for the clans and as the line below Happy says; a real turn showed it
        }
        current = current + rt::round_(g);
      }
      // civil war
      if ((w12.Nstat + NstatCh < 0 || w12.Cstat + CstatCh < 0) && w12.Nrace != 5) {
        tmp = rt::trunc_((double)current * 0.3) + 100;
        current = (i64)current - tmp;
      }
      if (current < 0) {
        current = 0;
      }
      NativeGrowth_r = (i64)current - w12.natives;
    }
  }
  return NativeGrowth_r;
}

i32 CPopulationLimit(uVPAData::PRec* p) {
  i32 l;
  double g;
  i16 temp;
  i32 CPopulationLimit_r;
  l = uExtFeat::MaxPopulation;
  if (p != nullptr && uVPAData::c.ClimateLimitsPopulation) {
    {
      auto& w13 = (*rt::nn(p));
      temp = uNuRules::ColTemp(w13.owner, w13.climate);
      if (uVPAData::NuR(rt::nn(p)->owner) == 7 && uVPAData::c.CrystalsLikeDesert) {
        l = temp;
        // cast
        l = (i64)l * 1000;
      } else if (temp >= 15 && temp <= 84) {
        l = rt::round_(rt::sin_(3.14 * ((double)(100 - temp) / 100.0)) * 100000.0);
      } else {
        if (temp < 15) {
          l = rt::trunc_(rt::fdiv(299.9 + (double)(200 * temp), (double)uVPAData::c.ClimateDeathRate));
        } else {
          l = rt::trunc_(rt::fdiv(20099.9 - (double)(200 * temp), (double)uVPAData::c.ClimateDeathRate));
        }
        // fascist,robot,rebel,colonies -> is this correct??
        if (temp > 80 && rt::in(uVPAData::NuR(w13.owner), {{4,4}, {9,9}, {10,10}, {11,11}})) {
          if (l < 60) {
            l = 60;
          }
        }
      }
      // rebel; 4.1.81: also from 15 to 19 degrees, was only below 15
      if (temp < 20 && uVPAData::NuR(w13.owner) == 10) {
        l = uAuxF::MaxL(l, 90000);
      }
      if (uVPAData::Botanical(w13)) {
        l = (i64)l * 3 / 2;
      }
    }
  }
  CPopulationLimit_r = l;
  return CPopulationLimit_r;
}

i32 ColonistGrowth(uVPAData::PRec* p, i16 num, i32& supplEaten) {
  double g;
  i32 current;
  i32 limit;
  i32 tmp;
  i16 temp;
  i32 suppl;
  i32 newSuppl;
  i32 currMaxPop;
  i16 CstatCh;
  i16 NstatCh;
  i16 pid;
  i32 ColonistGrowth_r;
  ColonistGrowth_r = 0;
  supplEaten = 0;
  g = 0.0;
  if (p != nullptr) {
    {
      auto& w14 = (*rt::nn(p));
      limit = uExtFeat::CPopulationLimit(p);
      current = w14.colonists;
      temp = uNuRules::ColTemp(w14.owner, w14.climate);
      if (num > 0) {
        CstatCh = uVPAData::CHappyChange(num, true);
        NstatCh = uVPAData::NHappyChange(num, true);
      } else {
        // CG Kalkulation num=-1
        CstatCh = uExtFeat::CGExtCHappyChange(p);
        NstatCh = uExtFeat::CGExtNHappyChange(p);
      }
      // Add-On Unity -> Planet-Code DA? -> 100*? Borg Clans will be disassembled into 50% Supplys Quapla
      if (uVPAData::v.Addon.Unity && w14.owner == 6 && uVPAData::FCPre(w14.fcode, 'D', 'A') && rt::in(w14.fcode[3], {{'1','1'}, {'2','2'}, {'3','3'}, {'4','4'}, {'5','5'}, {'6','6'}, {'7','7'}, {'8','8'}, {'9','9'}})) {
        tmp = -((w14.fcode[3] - 48) * 100);
        // Quick hack -> DA5 -> assim := -500
        if (-(i64)tmp > w14.colonists) {
          tmp = -(i64)w14.colonists;
        }
        // all Clans disassembled
        current = (i64)current + tmp;
      }
      // {Pillage/RGA Colonists}
      // if (GetShipsOverPlanet (PlanetID(p), 4)>0) then current := current - TRound ((current*0.2)+20);
      // if (GetShipsOverPlanet (PlanetID(p), 10)>0) then current := trunc (current * 0.8);
      // cyborg assimilates natives first
      if (uVPAData::NuR(w14.owner) == 6 && w14.natives > 0 && w14.Nrace != 5) {
        tmp = (i64)current * uVPAData::c.AssimilationRate / 100;
        if (w14.natives <= tmp) {
          current = (i64)current + w14.natives;
        } else {
          current = (i64)current + tmp;
        }
      }
      // 4.1.9: planets.nu - planetoids and the overpopulation rule of planets.nu
      pid = uAuxF::IIF(num > 0, num, uExtFeat::c.CGPlanId);
      // 4.1.80: also in the growth tables and the simulation
      if (uVPAData::v.Addon.NU && uVPAData::NuPlanetoid(pid)) {
        limit = uVPAData::NuPlanetoidMaxFor(pid, uAuxF::IIF(w14.owner >= 1 && w14.owner <= uVPAData::NUM_RACES, uVPAData::c.Race[w14.owner], uVPAData::c.Race[uVPAData::v.player]));
      }
      if (uVPAData::v.Addon.NU && (current > limit || uVPAData::NuPlanetoid(pid))) {
        if (current > limit) {
          suppl = w14.supplies;
          if (!uExtFeat::c.CGSuppDone) {
            suppl = (i64)suppl + uExtFeat::SupplyProduction(p);
          }
          uVPAData::NuOverpop(current, limit, suppl, tmp, supplEaten);
          // 4.1.80
          current = (i64)current - tmp;
        }
      } else {
        // normal growth and death rate
        if (temp >= 15 && temp <= 84) {
          if (w14.Cstat + CstatCh >= 70 && current < limit) {
            if (uVPAData::NuR(w14.owner) == 7 && uVPAData::c.CrystalsLikeDesert) {
              g = (double)current / 20.0;
              g = (double)temp / 100.0 * ((double)current / 20.0) * rt::fdiv(5.0, (double)(w14.Ctax + 5));
              if (uVPAData::NuAdvOn(47)) {
                g = (double)temp * ((double)temp / 4000.0) * ((double)current / 20.0) * rt::fdiv(5.0, (double)(w14.Ctax + 5));
              }
            } else {
              g = rt::sin_(3.14 * ((double)(100 - temp) / 100.0)) * ((double)current / 20.0) * rt::fdiv(5.0, (double)(w14.Ctax + 5));
            }
            if (current > 66000) {
              g = g / 2.0;
            }
            current = current + rt::round_(uVPAData::Botanical(w14) ? g * 2 : g);
          }
          if (current > limit) {
            current = limit;
          }
        } else if (current > limit) {
          if (temp < 15) {
            limit = current - rt::trunc_((double)((i64)uVPAData::c.ClimateDeathRate * current) / 100.0) + 2 * (temp + 1);
          } else {
            limit = current - rt::trunc_((double)((i64)uVPAData::c.ClimateDeathRate * current) / 100.0) + 2 * (100 - temp);
          }
          suppl = (i64)w14.supplies + uExtFeat::SupplyProduction(p);
          if (uVPAData::c.OverpopulationEatsSupplies && suppl > 0) {
            // calculate current max population
            newSuppl = (i64)suppl - 1 - ((i64)w14.colonists - limit) / 40;
            currMaxPop = (i64)limit + newSuppl / 40;
            supplEaten = (i64)suppl - newSuppl;
          } else {
            currMaxPop = limit;
          }
          if (current > currMaxPop) {
            current = currMaxPop;
          }
        } else {
          // should happen for Crystals *only*
          if (uVPAData::NuR(w14.owner) == 7 && uVPAData::c.CrystalsLikeDesert && w14.Cstat + CstatCh >= 70) {
            g = (double)temp / 100.0 * ((double)current / 20.0) * rt::fdiv(5.0, (double)(w14.Ctax + 5));
            if (uVPAData::NuAdvOn(47)) {
              g = (double)temp * ((double)temp / 4000.0) * ((double)current / 20.0) * rt::fdiv(5.0, (double)(w14.Ctax + 5));
            }
            // 4.1.11
            if (current > 66000) {
              g = g / 2.0;
            }
            current = current + rt::round_(uVPAData::Botanical(w14) ? g * 2 : g);
            if (current > limit) {
              current = limit;
            }
          }
        }
      }
      // amorphous worms eat clans
      if (w14.Nrace == 5) {
        tmp = uAuxF::IIF(uVPAData::v.Addon.NU, 100, 95) - (w14.Nstat + NstatCh);
        // 4.1.11
        if (tmp < 5) {
          tmp = 5;
        }
        current = (i64)current - tmp;
      }
      // civil war
      if (w14.Nstat + NstatCh < 0 || w14.Cstat + CstatCh < 0) {
        tmp = rt::trunc_((double)current * 0.3) + 100;
        current = (i64)current - tmp;
      }
      if (current < 0) {
        current = 0;
      }
      ColonistGrowth_r = (i64)current - w14.colonists;
    }
  }
  return ColonistGrowth_r;
}

struct CountResources_F {
  uVPAData::TRec* trec;
  uExtFeat::ResStatRec* rec;
  i16 i;
  i16 j;
  uVPAData::PRec* p;
  uVPAData::SRec* sh;
  uVPAData::BRec* b;
  i32 tmp;
  i32 supplEaten;
  i16 n1;
  i16 n2;
  i32 CalcMining(i32 mines, i32 rate, i32 core) {
    i32 tmp;
    i32 CalcMining_r;
    tmp = rt::round_((double)((i64)mines * rate) / 100.0);
    if (tmp > core) {
      tmp = core;
    }
    CalcMining_r = tmp;
    return CalcMining_r;
  }
  void run() {
    // if (rec=nil) then rec := New( ResStatPtr ); too dagerous
    uExtFeat::ResRecClear(rec);
    {
      auto& w15 = (*rt::nn(rec));
      w15.race = uVPAData::v.player;
      w15.turn = rt::nn(trec)->turn;
      w15.N1 = 0;
      w15.N2 = 0;
      for (rt::Up f13(i, 1, uVPAData::NUM_PLANETS); f13.go; f13.next()) {
        p = rt::nn(rt::nn(trec)->data)->planet[i];
        b = rt::nn(rt::nn(trec)->data)->base[i];
        if (p != nullptr && rt::nn(p)->owner == uVPAData::v.player && rt::nn(p)->when == rt::nn(rec)->turn) {
          // *** resources currently available ***
          ++w15.planets0;
          if (rt::nn(p)->colonists >= 0) {
            w15.colonists0 = (i64)w15.colonists0 + rt::nn(p)->colonists;
          }
          if (rt::nn(p)->natives >= 0) {
            w15.natives0 = (i64)w15.natives0 + rt::nn(p)->natives;
          }
          if (rt::nn(p)->mines >= 0) {
            w15.mines0 = w15.mines0 + rt::nn(p)->mines;
          }
          if (rt::nn(p)->factories >= 0) {
            w15.factories0 = w15.factories0 + rt::nn(p)->factories;
          }
          if (rt::nn(p)->defense >= 0) {
            w15.defenses0 = w15.defenses0 + rt::nn(p)->defense;
          }
          if (rt::nn(p)->supplies >= 0) {
            w15.supplies0 = (i64)w15.supplies0 + rt::nn(p)->supplies;
          }
          if (rt::nn(p)->funds >= 0) {
            w15.funds0 = (i64)w15.funds0 + rt::nn(p)->funds;
          }
          if (rt::nn(p)->N >= 0) {
            w15.N0 = (i64)w15.N0 + rt::nn(p)->N;
          }
          if (rt::nn(p)->T >= 0) {
            w15.T0 = (i64)w15.T0 + rt::nn(p)->T;
          }
          if (rt::nn(p)->D >= 0) {
            w15.D0 = (i64)w15.D0 + rt::nn(p)->D;
          }
          if (rt::nn(p)->M >= 0) {
            w15.M0 = (i64)w15.M0 + rt::nn(p)->M;
          }
          if (b != nullptr) {
            ++w15.bases0;
          }
          // *** production per turn ***
          w15.colonists1 = (i64)w15.colonists1 + uExtFeat::ColonistGrowth(p, i, supplEaten);
          w15.natives1 = (i64)w15.natives1 + uExtFeat::NativeGrowth(p, i);
          w15.supplies1 = (i64)w15.supplies1 + uExtFeat::SupplyProduction(p) - supplEaten;
          tmp = uVPAData::PlanetIncome(p, i, true);
          if (tmp > 0) {
            w15.funds1 = (i64)w15.funds1 + tmp;
          }
          if (rt::nn(p)->mines > 0 && rt::nn(p)->Nm >= 0) {
            w15.N1 = (i64)w15.N1 + CalcMining(rt::nn(p)->mines, rt::nn(p)->Nm, rt::nn(p)->Nc);
          }
          if (rt::nn(p)->mines > 0 && rt::nn(p)->Tm >= 0) {
            w15.T1 = (i64)w15.T1 + CalcMining(rt::nn(p)->mines, rt::nn(p)->Tm, rt::nn(p)->Tc);
          }
          if (rt::nn(p)->mines > 0 && rt::nn(p)->Dm >= 0) {
            w15.D1 = (i64)w15.D1 + CalcMining(rt::nn(p)->mines, rt::nn(p)->Dm, rt::nn(p)->Dc);
          }
          if (rt::nn(p)->mines > 0 && rt::nn(p)->Mm >= 0) {
            w15.M1 = (i64)w15.M1 + CalcMining(rt::nn(p)->mines, rt::nn(p)->Mm, rt::nn(p)->Mc);
          }
          if (rt::nn(p)->build == 1) {
            ++w15.bases1;
          }
          if (b != nullptr) {
            if (rt::nn(b)->cHl != 0 || uExtFeat::CheckClone(trec, i) > 0) {
              ++w15.ships1;
            }
          }
          // *** reserves ***
          if (rt::nn(p)->Nc >= 0) {
            w15.N2 = (i64)w15.N2 + rt::nn(p)->Nc;
          }
          if (rt::nn(p)->Tc >= 0) {
            w15.T2 = (i64)w15.T2 + rt::nn(p)->Tc;
          }
          if (rt::nn(p)->Dc >= 0) {
            w15.D2 = (i64)w15.D2 + rt::nn(p)->Dc;
          }
          if (rt::nn(p)->Mc >= 0) {
            w15.M2 = (i64)w15.M2 + rt::nn(p)->Mc;
          }
        }
      }
      // if (turn = today) then repeat until keypressed;
      for (rt::Up f14(i, 1, uVPAData::NUM_SHIPS); f14.go; f14.next()) {
        sh = rt::nn(rt::nn(trec)->data)->ship[i];
        if (sh != nullptr && rt::nn(sh)->owner == uVPAData::v.player) {
          // ship
          ++w15.ships0;
          if (rt::nn(sh)->colonists >= 0) {
            w15.colonists0 = (i64)w15.colonists0 + rt::nn(sh)->colonists;
          }
          if (rt::nn(sh)->Sup >= 0) {
            w15.supplies0 = (i64)w15.supplies0 + rt::nn(sh)->Sup;
          }
          if (rt::nn(sh)->credits >= 0) {
            w15.funds0 = (i64)w15.funds0 + rt::nn(sh)->credits;
          }
          if (rt::nn(sh)->fuel >= 0) {
            w15.N0 = (i64)w15.N0 + rt::nn(sh)->fuel;
          }
          if (rt::nn(sh)->T >= 0) {
            w15.T0 = (i64)w15.T0 + rt::nn(sh)->T;
          }
          if (rt::nn(sh)->D >= 0) {
            w15.D0 = (i64)w15.D0 + rt::nn(sh)->D;
          }
          if (rt::nn(sh)->M >= 0) {
            w15.M0 = (i64)w15.M0 + rt::nn(sh)->M;
          }
        }
      }
    }
  }
};
void CountResources(uVPAData::TRec* trec, uExtFeat::ResStatRec* rec) {
  CountResources_F f_{trec, rec};
  f_.run();
}

void InitOwnStatData() {
  uVPAData::TRec* t;
  uExtFeat::ResStatRec* rec;
  uExtFeat::DisposeStats();
  uExtFeat::pv.statRoot = uExtFeat::pv.statOwnRoot;
  uExtFeat::DisposeStats();
  // DisposeTurnData(TTurn);
  t = uVPAData::c.TRoot;
  if (t == nullptr) {
    uExtFeat::TestSound();
    return;
  }
  // oops
  do {
    // WriteFreeMem; Clear(0,0,100,10); OutTextXY(0,0,'A '+NStr0(t^.turn)); repeat until keypressed; readkey;
    rec = rt::newp<uExtFeat::ResStatRec>();
    if (rt::nn(t)->data != nullptr || (uVPAData::LoadTurnData(t) && rt::nn(t)->data != nullptr)) {
      uExtFeat::CountResources(t, rec);
      uExtFeat::AddStat(rec);
    }
    t = rt::nn(t)->next;
  } while (!(t == nullptr));
  if (rt::nn(uVPAData::v.TTurn)->data == nullptr) {
    uVPAData::LoadTurnData(uVPAData::v.TTurn);
  }
  uExtFeat::pv.currentStatRace = uVPAData::v.player;
  uExtFeat::pv.statOwnRoot = uExtFeat::pv.statRoot;
}

Bool NotesFit(rt::File& g, i32 w) {
  i64 fs;
  i64 p;
  i16 t;
  i16 c_;
  i16 i;
  i16 j;
  uExtFeat::Note buf;
  Bool NotesFit_r;
  NotesFit_r = uAuxF::No;
  fs = rt::filesize(g);
  p = 0;
  while (p < fs) {
    if (p + 3 * (i64)w + 4 > fs) {
      return NotesFit_r;
    }
    rt::seek(g, p + 2 * (i64)w);
    rt::blockread(g, &t, 2);
    rt::seek(g, p + 3 * (i64)w + 2);
    rt::blockread(g, &c_, 2);
    if ((rt::ioresult() != 0 || t < 0) || c_ < 1) {
      return NotesFit_r;
    }
    p = p + 3 * (i64)w + 4;
    if (p + (i64)c_ * ((i64)w + uExtFeat::NoteBody) > fs) {
      return NotesFit_r;
    }
    for (rt::Up f15(i, 1, c_); f15.go; f15.next()) {
      rt::seek(g, (i64)p + w);
      rt::blockread(g, &buf.item, uExtFeat::NoteBody);
      if (rt::ioresult() != 0 || buf.lines > 20) {
        return NotesFit_r;
      }
      for (rt::Up f16(j, 1, 20); f16.go; f16.next()) {
        if (buf.text[j].len > 16) {
          return NotesFit_r;
        }
      }
      p = (i64)p + w + uExtFeat::NoteBody;
    }
  }
  NotesFit_r = uAuxF::Yes;
  return NotesFit_r;
}

Bool StatsFit(rt::File& g, i32 w) {
  i64 fs;
  i64 p;
  i16 last;
  uExtFeat::ResStatRec buf;
  Bool StatsFit_r;
  StatsFit_r = uAuxF::No;
  fs = rt::filesize(g);
  if (rt::imod(fs, 2 * (i64)w + uExtFeat::StatBody) != 0) {
    return StatsFit_r;
  }
  p = 0;
  last = 0;
  while (p < fs) {
    rt::seek(g, p + 2 * (i64)w);
    rt::blockread(g, &buf.race, uExtFeat::StatBody);
    if (rt::ioresult() != 0 || buf.turn <= last) {
      return StatsFit_r;
    }
    last = buf.turn;
    p = p + 2 * (i64)w + uExtFeat::StatBody;
  }
  StatsFit_r = uAuxF::Yes;
  return StatsFit_r;
}

// width of the pointers in an open file: 8, 4 or 0 = damaged; file position 0
i32 PtrWidth(rt::File& g, Bool notes) {
  i32 w;
  i32 PtrWidth_r;
  if (notes) {
    if (uExtFeat::NotesFit(g, 8)) {
      w = 8;
    } else if (uExtFeat::NotesFit(g, 4)) {
      w = 4;
    } else {
      w = 0;
    }
  } else {
    if (uExtFeat::StatsFit(g, 8)) {
      w = 8;
    } else if (uExtFeat::StatsFit(g, 4)) {
      w = 4;
    } else {
      w = 0;
    }
  }
  if (rt::ioresult() != 0) {
    ;
  }
  rt::seek(g, 0);
  PtrWidth_r = w;
  return PtrWidth_r;
}

// is there such a file in the game directory, and is it damaged?
Bool PtrFileDamaged(rt::PStr<255> name, Bool notes) {
  rt::File g;
  Bool PtrFileDamaged_r;
  PtrFileDamaged_r = uAuxF::No;
  if (rt::ioresult() != 0) {
    ;
  }
  rt::filemode = 64;
  rt::assign(g, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uTPCompat::V64(rt::PStr<255>(rt::sv(uVPAData::c.addir)), name))));
  rt::reset(g, 1);
  if (rt::ioresult() != 0) {
    return PtrFileDamaged_r;
  }
  if (rt::filesize(g) > 0) {
    PtrFileDamaged_r = uExtFeat::PtrWidth(g, notes) == 0;
  }
  uVPAData::CloseData(g);
  return PtrFileDamaged_r;
}

// a damaged file is never written over: it is renamed to .BAD (.BA2 .. .BA9); No if that fails
Bool KeepDamaged(rt::PStr<255> name, Bool notes) {
  rt::File g;
  rt::PStr<255> s;
  i16 i;
  Bool KeepDamaged_r;
  KeepDamaged_r = uAuxF::Yes;
  if (!uExtFeat::PtrFileDamaged(name, notes)) {
    return KeepDamaged_r;
  }
  KeepDamaged_r = uAuxF::No;
  rt::sassign(name, rt::sv(uTPCompat::V64(rt::PStr<255>(rt::sv(uVPAData::c.addir)), name)));
  for (rt::Up f17(i, 1, 9); f17.go; f17.next()) {
    rt::sassign(s, rt::cat(rt::sv(rt::copy(rt::sv(name), 1, name.len - 3)), rt::lit("BA"), rt::chs((Char)uAuxF::IIF(i == 1, 68, 48 + i))));
    if (!uTPCompat::FileExistsDos(rt::cat(rt::sv(uVPAData::c.addir), rt::sv(s)))) {
      rt::assign(g, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(name)));
      rt::rename(g, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(s)));
      if (rt::ioresult() == 0) {
        rt::writeln(rt::Output, {rt::fs(rt::lit("The damaged file ")), rt::fs(rt::sv(name)), rt::fs(rt::lit(" is kept as ")), rt::fs(rt::sv(s))});
        KeepDamaged_r = uAuxF::Yes;
        return KeepDamaged_r;
      }
    }
  }
  uExtFeat::InitWarning(rt::cat(rt::lit("The damaged file "), rt::sv(name), rt::lit(" could not be renamed, the new data are NOT saved")));
  return KeepDamaged_r;
}

void SelectStatData(i16 race) {
  rt::File f;
  uExtFeat::ResStatRec* rec;
  i32 w;
  if (uExtFeat::pv.statRoot != uExtFeat::pv.statOwnRoot) {
    uExtFeat::DisposeStats();
  }
  uExtFeat::pv.statRoot = nullptr;
  uExtFeat::pv.currentStatRace = race;
  if (race == uVPAData::v.player) {
    uExtFeat::pv.statRoot = uExtFeat::pv.statOwnRoot;
    return;
  }
  if (uVPAData::OpenData(f, rt::PStr<24>(rt::cat(rt::lit("VPA64STA"), rt::sv(uStrF::NStr0(race)), rt::lit(".DAT"))), uAuxF::No)) {
    w = uExtFeat::PtrWidth(f, uAuxF::No);
    // 4.1.80: also files of the DOS versions, no endless loop
    while (w != 0 && !rt::eof(f)) {
      rec = rt::newp<uExtFeat::ResStatRec>();
      rt::seek(f, rt::filepos(f) + 2 * (i64)w);
      rt::blockread(f, &rt::nn(rec)->race, uExtFeat::StatBody);
      if (rt::ioresult() != 0) {
        rt::freemem((void*)rec);
        break;
      }
      uExtFeat::AddStat(rec);
    }
    uVPAData::CloseData(f);
  }
}

void SaveStatData() {
  rt::File f;
  uExtFeat::ResStatRec* rec;
  uExtFeat::ResStatRec buf;
  if (uVPAData::v.SimActive) {
    return;
  }
  // 4.1.48
  if (uExtFeat::pv.statRoot == nullptr) {
    return;
  }
  if (uExtFeat::pv.currentStatRace == uVPAData::v.player) {
    return;
  }
  if (!uExtFeat::KeepDamaged(rt::cat(rt::lit("VPA64STA"), rt::sv(uStrF::NStr0(uExtFeat::pv.currentStatRace)), rt::lit(".DAT")), uAuxF::No)) {
    return;
  }
  // 4.1.80
  uVPAData::OpenW(f, rt::PStr<24>(rt::cat(rt::lit("VPA64STA"), rt::sv(uStrF::NStr0(uExtFeat::pv.currentStatRace)), rt::lit(".DAT"))), uAuxF::Yes);
  rec = uExtFeat::pv.statRoot;
  while (rec != nullptr) {
    buf = (*rt::nn(rec));
    buf.prev = nullptr;
    buf.next = nullptr;
    // 4.1.80: no pointers in the file
    rt::blockwrite(f, &buf, (int)sizeof(uExtFeat::ResStatRec));
    rec = rt::nn(rec)->next;
  }
  uVPAData::CloseData(f);
}

void ClearStatList() {
  i16 i;
  for (rt::Up f18(i, 1, uExtFeat::StatListMax); f18.go; f18.next()) {
    uExtFeat::pv.statList[i] = 0;
  }
}

void ToggleStatValue(i16 listItem) {
  i16 i;
  for (rt::Up f19(i, 1, uExtFeat::StatListMax); f19.go; f19.next()) {
    if (uExtFeat::pv.statList[i] == listItem) {
      uExtFeat::pv.statList[i] = 0;
      return;
    }
  }
  for (rt::Up f20(i, 1, uExtFeat::StatListMax); f20.go; f20.next()) {
    if (uExtFeat::pv.statList[i] == 0) {
      uExtFeat::pv.statList[i] = listItem;
      return;
    }
  }
}

struct DrawHistory_F {
  i16 turnDisplayed;
  uExtFeat::ResStatRec* rec;
  i32 k;
  i32 i;
  i32 sc;
  i32 m1;
  i32 m2;
  i16 t0;
  i16 dx;
  double dy;
  i16 nx;
  i16 ny;
  static constexpr int XSize = 550;
  static constexpr int YSize = 200;
  static constexpr int X0 = 54;
  static constexpr int Y0 = 465;
  static constexpr int Yn = 10;
  i32 GetValue(uExtFeat::ResStatRec* rec, i16 listItem) {
    i16 value;
    i16 variant;
    i32 GetValue_r;
    // value := listItem and StatMaskValue;
    // variant := (listItem and StatMaskVariant) shr 8;
    GetValue_r = 0;
    switch (listItem) {
    case 1: {
      GetValue_r = rt::nn(rec)->colonists0 / 10;
      break;
    }
    case 257: {
      GetValue_r = rt::nn(rec)->colonists1 / 10;
      break;
    }
    case 2: {
      GetValue_r = rt::nn(rec)->natives0 / 10;
      break;
    }
    case 258: {
      GetValue_r = rt::nn(rec)->natives1 / 10;
      break;
    }
    case 3: {
      GetValue_r = rt::nn(rec)->mines0;
      break;
    }
    case 4: {
      GetValue_r = rt::nn(rec)->factories0;
      break;
    }
    case 5: {
      GetValue_r = rt::nn(rec)->defenses0;
      break;
    }
    case 6: {
      GetValue_r = rt::nn(rec)->supplies0;
      break;
    }
    case 262: {
      GetValue_r = rt::nn(rec)->supplies1;
      break;
    }
    case 7: {
      GetValue_r = rt::nn(rec)->funds0;
      break;
    }
    case 263: {
      GetValue_r = rt::nn(rec)->funds1;
      break;
    }
    case 8: {
      GetValue_r = rt::nn(rec)->N0;
      break;
    }
    case 264: {
      GetValue_r = rt::nn(rec)->N1;
      break;
    }
    case 520: {
      GetValue_r = rt::nn(rec)->N2;
      break;
    }
    case 9: {
      GetValue_r = rt::nn(rec)->T0;
      break;
    }
    case 265: {
      GetValue_r = rt::nn(rec)->T1;
      break;
    }
    case 521: {
      GetValue_r = rt::nn(rec)->T2;
      break;
    }
    case 10: {
      GetValue_r = rt::nn(rec)->D0;
      break;
    }
    case 266: {
      GetValue_r = rt::nn(rec)->D1;
      break;
    }
    case 522: {
      GetValue_r = rt::nn(rec)->D2;
      break;
    }
    case 11: {
      GetValue_r = rt::nn(rec)->M0;
      break;
    }
    case 267: {
      GetValue_r = rt::nn(rec)->M1;
      break;
    }
    case 523: {
      GetValue_r = rt::nn(rec)->M2;
      break;
    }
    case 12: {
      GetValue_r = rt::nn(rec)->planets0;
      break;
    }
    case 13: {
      GetValue_r = rt::nn(rec)->bases0;
      break;
    }
    case 269: {
      GetValue_r = rt::nn(rec)->bases1;
      break;
    }
    case 14: {
      GetValue_r = rt::nn(rec)->ships0;
      break;
    }
    case 270: {
      GetValue_r = rt::nn(rec)->ships1;
      break;
    }
    }
    return GetValue_r;
  }
  rt::PStr<20> GetValueName(i16 listItem) {
    rt::PStr<20> GetValueName_r;
    rt::sassign(GetValueName_r, rt::lit("\?\?\?\?\?"));
    switch (listItem) {
    case 1: {
      rt::sassign(GetValueName_r, rt::lit("Clans/10"));
      break;
    }
    case 2: {
      rt::sassign(GetValueName_r, rt::lit("Natives/10"));
      break;
    }
    case 3: {
      rt::sassign(GetValueName_r, rt::lit("Mines"));
      break;
    }
    case 4: {
      rt::sassign(GetValueName_r, rt::lit("Factories"));
      break;
    }
    case 5: {
      rt::sassign(GetValueName_r, rt::lit("Defenses"));
      break;
    }
    case 6: {
      rt::sassign(GetValueName_r, rt::lit("Supplies"));
      break;
    }
    case 7: {
      rt::sassign(GetValueName_r, rt::lit("Funds"));
      break;
    }
    case 8: {
      rt::sassign(GetValueName_r, rt::lit("Ne"));
      break;
    }
    case 9: {
      rt::sassign(GetValueName_r, rt::lit("Tr"));
      break;
    }
    case 10: {
      rt::sassign(GetValueName_r, rt::lit("Du"));
      break;
    }
    case 11: {
      rt::sassign(GetValueName_r, rt::lit("Mo"));
      break;
    }
    case 12: {
      rt::sassign(GetValueName_r, rt::lit("Planets"));
      break;
    }
    case 13: {
      rt::sassign(GetValueName_r, rt::lit("Bases"));
      break;
    }
    case 14: {
      rt::sassign(GetValueName_r, rt::lit("Ships"));
      break;
    }
    case 257: {
      rt::sassign(GetValueName_r, rt::lit("Clans/10(P)"));
      break;
    }
    case 258: {
      rt::sassign(GetValueName_r, rt::lit("Natives/10(P)"));
      break;
    }
    case 262: {
      rt::sassign(GetValueName_r, rt::lit("Supplies(P)"));
      break;
    }
    case 263: {
      rt::sassign(GetValueName_r, rt::lit("Funds(P)"));
      break;
    }
    case 264: {
      rt::sassign(GetValueName_r, rt::lit("Ne(P)"));
      break;
    }
    case 265: {
      rt::sassign(GetValueName_r, rt::lit("Tr(P)"));
      break;
    }
    case 266: {
      rt::sassign(GetValueName_r, rt::lit("Du(P)"));
      break;
    }
    case 267: {
      rt::sassign(GetValueName_r, rt::lit("Mo(P)"));
      break;
    }
    case 269: {
      rt::sassign(GetValueName_r, rt::lit("Bases(P)"));
      break;
    }
    case 270: {
      rt::sassign(GetValueName_r, rt::lit("Ships(P)"));
      break;
    }
    case 520: {
      rt::sassign(GetValueName_r, rt::lit("Ne(R)"));
      break;
    }
    case 521: {
      rt::sassign(GetValueName_r, rt::lit("Tr(R)"));
      break;
    }
    case 522: {
      rt::sassign(GetValueName_r, rt::lit("Du(R)"));
      break;
    }
    case 523: {
      rt::sassign(GetValueName_r, rt::lit("Mo(R)"));
      break;
    }
    }
    return GetValueName_r;
  }
  void run() {
    if (uExtFeat::pv.statRoot == nullptr || rt::nn(uExtFeat::pv.statRoot)->next == nullptr) {
      return;
    }
    uScreen::Clear(0, 233, uScreen::SRX, 479);
    uptcgraph::SetColor(uptcgraph::DarkGray);
    uptcgraph::Rectangle(53, 466, 604, 265);
    rec = uExtFeat::pv.statRoot;
    m1 = 2000000;
    m2 = 0;
    t0 = rt::nn(rec)->turn;
    while (rec != nullptr) {
      for (rt::Up f21(i, 1, uExtFeat::StatListMax); f21.go; f21.next()) {
        if (uExtFeat::pv.statList[i] > 0) {
          k = GetValue(rec, uExtFeat::pv.statList[i]);
          // if k>=0 then begin
          m1 = uAuxF::MinL(m1, k);
          m2 = uAuxF::MaxL(m2, k);
        }
      }
      rec = rt::nn(rec)->next;
    }
    if (m1 == m2) {
      m2 = (i64)m1 + 1;
    }
    dx = uAuxF::MaxL(rt::idiv(XSize, uVPAData::c.today - t0), 1);
    // pixels per turn
    dy = (double)((i64)m2 - m1) / 200.0;
    // units per pixel
    nx = 0;
    ny = 241;
    for (rt::Up f22(i, 1, uExtFeat::StatListMax); f22.go; f22.next()) {
      if (uExtFeat::pv.statList[i] > 0) {
        uptcgraph::SetColor(uExtFeat::pc.StatColor[i]);
        // 4.1.71
        // legend
        if (nx + rt::length(GetValueName(uExtFeat::pv.statList[i])) * 8 > uScreen::SRX) {
          nx = 0;
          ny = ny + 8;
        }
        uptcgraph::OutTextXY(nx, ny, rt::PStr<255>(rt::sv(GetValueName(uExtFeat::pv.statList[i]))));
        nx = nx + (rt::length(GetValueName(uExtFeat::pv.statList[i])) + 1) * 8;
        // graph
        uptcgraph::MoveTo(X0 + (rt::nn(uExtFeat::pv.statRoot)->turn - t0) * dx, rt::round_(465.0 - rt::fdiv((double)((i64)GetValue(uExtFeat::pv.statRoot, uExtFeat::pv.statList[i]) - m1), dy)));
        rec = rt::nn(uExtFeat::pv.statRoot)->next;
        while (rec != nullptr) {
          sc = GetValue(rec, uExtFeat::pv.statList[i]);
          // if sc>0 then LineTo(X0+(rec^.turn-t0)*dx,Round(Y0-(sc-m1) / dy))
          // else MoveTo(X0+(rec^.turn-t0)*dx,Round(Y0-(sc-m1) / dy));
          uptcgraph::LineTo(X0 + (rt::nn(rec)->turn - t0) * dx, rt::round_(465.0 - rt::fdiv((double)((i64)sc - m1), dy)));
          rec = rt::nn(rec)->next;
        }
      }
    }
    // SetTextJustify(CenterText,TopText);
    // SetColor(White);
    // OutTextXY(X0+XSize div 2,Y0-YSize+16,'POWER GRAPH');
    uptcgraph::SetColor(uptcgraph::DarkGray);
    rec = uExtFeat::pv.statRoot;
    i = 0;
    while (rec != nullptr) {
      k = X0 + (rt::nn(rec)->turn - t0) * dx;
      uptcgraph::MoveTo(k, 466);
      if ((i64)k - i < 32) {
        uptcgraph::LineRel(0, 2);
      } else {
        if (turnDisplayed != uVPAData::v.turn && turnDisplayed == rt::nn(rec)->turn) {
          uptcgraph::Line(k, Y0, k, 265);
        }
        uptcgraph::LineRel(0, 3);
        uptcgraph::OutTextXY(k, 472, rt::PStr<255>(rt::sv(uStrF::NStr(rt::nn(rec)->turn))));
        i = k;
      }
      rec = rt::nn(rec)->next;
    }
    uptcgraph::SetTextJustify(uptcgraph::RightText, uptcgraph::CenterText);
    dx = uAuxF::MaxL(((i64)m2 - m1) / Yn / 5 * 5, 10);
    i = m1 / 5 * 5;
    while ((double)i < (double)m1 + 200.0 * dy) {
      k = rt::round_(465.0 - rt::fdiv((double)((i64)i - m1), dy));
      uptcgraph::MoveTo(53, k);
      uptcgraph::LineRel(-3, 0);
      uptcgraph::OutTextXY(49, k, rt::PStr<255>(rt::sv(uStrF::NStr(i))));
      i += dx;
    }
    uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
    uptcgraph::OutTextXY(0, 472, rt::PStr<255>(rt::lit("turn:")));
  }
};
void DrawHistory(i16 turnDisplayed) {
  DrawHistory_F f_{turnDisplayed};
  f_.run();
}

// 4.1.81
struct WriteResourceStats_F {
  i16 i;
  i16 tmpRace;
  rt::PStr<20> s;
  rt::PStr<20> s1;
  rt::PStr<20> s2;
  rt::PStr<20> s3;
  rt::PStr<20> s4;
  rt::PStr<20> s5;
  rt::PStr<20> s6;
  rt::File f;
  i16 mx;
  i16 my;
  u16 chh;
  uExtFeat::ResStatRec* rec;
  uExtFeat::ResStatRec* tmp;
  static constexpr int CX1 = 116;
  static constexpr int CX2 = 404;
  static constexpr int CX3 = 564;
  static constexpr int lheight = 10;
  static constexpr int lines = 14;
  void Clr() {
    i16 yy;
    yy = 211;
    uScreen::Clear(1, 50, 115, yy);
    uScreen::Clear(117, 50, 403, yy);
    uScreen::Clear(565, 50, 638, yy);
  }
  void DrawFirst() {
    uptcgraph::ClearDevice();
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(uScreen::SRX + 1 - 160, 0, rt::PStr<255>(rt::lit("RESOURCE STATISTICS")));
    uptcgraph::Line(uScreen::SRX + 1 - 160, 9, uScreen::SRX, 9);
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(4, 32, rt::PStr<255>(rt::lit(" Resource      Available    Production  Reserve    ")));
    uptcgraph::Line(0, 24, CX2, 24);
    uptcgraph::Line(0, 47, CX2, 47);
    uptcgraph::Line(0, 24, 0, 55);
    uptcgraph::Line(CX1, 24, CX1, 55);
    uptcgraph::Line(CX2, 24, CX2, 55);
    uExtFeat::DrawHistory(uVPAData::v.turn);
  }
  void DrawStatLine(i16 i, u8 k, rt::PStr<20> s, rt::PStr<20> s1, rt::PStr<20> s2, rt::PStr<20> s3) {
    rt::PStr<20> s0;
    i16 j;
    uStrF::Trim(rt::as<rt::PStr<255>>(s));
    rt::sassign(s0, rt::sv(s));
    uStrF::LPad(rt::as<rt::PStr<255>>(s0), 11);
    uptcgraph::SetColor(uptcgraph::LightGray);
    // OutTextXY(0+4, 40+i*lheight, Chr(Ord('a')+i-1)+')'+s0+'   '+s1+'   '+s2+'   '+s3);
    uptcgraph::OutTextXY(4, 40 + i * lheight, rt::cat(rt::lit("  "), rt::sv(s0), rt::lit("   "), rt::sv(s1), rt::lit("   "), rt::sv(s2), rt::lit("   "), rt::sv(s3)));
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(4 + k * 8 - 8 + (13 - rt::as<u8>(s)) * 8, 40 + i * lheight, rt::PStr<255>(rt::chs(s[k])));
    for (rt::Up f23(j, 1, uExtFeat::StatListMax); f23.go; f23.next()) {
      if ((uExtFeat::pv.statList[j] & uExtFeat::StatMaskValue) == i) {
        uptcgraph::SetColor(uExtFeat::pc.StatColor[j]);
        // 4.1.71
        switch (rt::shr64(uExtFeat::pv.statList[j] & uExtFeat::StatMaskVariant, 8)) {
        case 0: {
          uptcgraph::OutTextXY(4 + (rt::as<u8>(s0) + 5) * 8, 40 + i * lheight, rt::PStr<255>(rt::sv(s1)));
          break;
        }
        case 1: {
          uptcgraph::OutTextXY(4 + (rt::as<u8>(s0) + 5) * 8 + (rt::as<u8>(s1) + 3) * 8, 40 + i * lheight, rt::PStr<255>(rt::sv(s2)));
          break;
        }
        case 2: {
          uptcgraph::OutTextXY(4 + (rt::as<u8>(s0) + 5) * 8 + (rt::as<u8>(s1) + 3) * 8 + (rt::as<u8>(s2) + 3) * 8, 40 + i * lheight, rt::PStr<255>(rt::sv(s3)));
          break;
        }
        }
      }
    }
  }
  void run() {
    uScreen::MouseOff();
    uMouse::c.MouseDisabled = true;
    mx = uMouse::v.MouseX;
    my = uMouse::v.MouseY;
    uExtFeat::InitOwnStatData();
    DrawFirst();
    rec = uExtFeat::GetStat(uVPAData::v.turn);
    chh = 27;
    do {
      rt::sassign(s, rt::sv(uStrF::NStr(rt::nn(rec)->turn)));
      uScreen::Clear(40, 0, 231, 7);
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(0, 0, rt::cat(rt::lit("Turn "), rt::sv(s)));
      uptcgraph::OutTextXY(72, 0, rt::cat(rt::lit("-  "), rt::sv(uVPAData::v.RaceName[rt::nn(rec)->race])));
      {
        auto& w16 = (*rt::nn(rec));
        DrawStatLine(1, 1, rt::PStr<20>(rt::lit("Colonists")), uStrF::NStrMax((i64)w16.colonists0 * 100, 9, '+'), uStrF::NStrMax((i64)w16.colonists1 * 100, 9, '+'), rt::PStr<20>(rt::lit("")));
        DrawStatLine(2, 1, rt::PStr<20>(rt::lit("Natives")), uStrF::NStrMax((i64)w16.natives0 * 100, 9, '+'), uStrF::NStrMax((i64)w16.natives1 * 100, 9, '+'), rt::PStr<20>(rt::lit("")));
        DrawStatLine(3, 1, rt::PStr<20>(rt::lit("Mines")), uStrF::NStrMax(w16.mines0, 9, '+'), rt::PStr<20>(rt::lit("")), rt::PStr<20>(rt::lit("")));
        DrawStatLine(4, 2, rt::PStr<20>(rt::lit("Factories")), uStrF::NStrMax(w16.factories0, 9, '+'), rt::PStr<20>(rt::lit("")), rt::PStr<20>(rt::lit("")));
        DrawStatLine(5, 1, rt::PStr<20>(rt::lit("Defenses")), uStrF::NStrMax(w16.defenses0, 9, '+'), rt::PStr<20>(rt::lit("")), rt::PStr<20>(rt::lit("")));
        DrawStatLine(6, 1, rt::PStr<20>(rt::lit("Supplies")), uStrF::NStrMax(w16.supplies0, 9, '+'), uStrF::NStrMax(w16.supplies1, 9, '+'), rt::PStr<20>(rt::lit("")));
        DrawStatLine(7, 1, rt::PStr<20>(rt::lit("Funds")), uStrF::NStrMax(w16.funds0, 9, '+'), uStrF::NStrMax(w16.funds1, 9, '+'), rt::PStr<20>(rt::lit("")));
        // if (NOT ADDON.NUUF) then DrawStatLine(8,2, 'Ne', NStrMax(N0,9,'+'), NStrMax(N1,9,'+'), NStrMax(N2,9,'+'))
        // else DrawStatLine(8,2, 'Ne', '', '', '');	  {Dont't show fuel when its not used} NOT YET
        DrawStatLine(8, 2, rt::PStr<20>(rt::lit("Ne")), uStrF::NStrMax(w16.N0, 9, '+'), uStrF::NStrMax(w16.N1, 9, '+'), uStrF::NStrMax(w16.N2, 9, '+'));
        DrawStatLine(9, 2, rt::PStr<20>(rt::lit("Tr")), uStrF::NStrMax(w16.T0, 9, '+'), uStrF::NStrMax(w16.T1, 9, '+'), uStrF::NStrMax(w16.T2, 9, '+'));
        DrawStatLine(10, 2, rt::PStr<20>(rt::lit("Du")), uStrF::NStrMax(w16.D0, 9, '+'), uStrF::NStrMax(w16.D1, 9, '+'), uStrF::NStrMax(w16.D2, 9, '+'));
        DrawStatLine(11, 2, rt::PStr<20>(rt::lit("Mo")), uStrF::NStrMax(w16.M0, 9, '+'), uStrF::NStrMax(w16.M1, 9, '+'), uStrF::NStrMax(w16.M2, 9, '+'));
        DrawStatLine(12, 1, rt::PStr<20>(rt::lit("Planets")), uStrF::NStrMax(w16.planets0, 9, '+'), rt::PStr<20>(rt::lit("")), rt::PStr<20>(rt::lit("")));
        DrawStatLine(13, 1, rt::PStr<20>(rt::lit("Bases")), uStrF::NStrMax(w16.bases0, 9, '+'), uStrF::NStrMax(w16.bases1, 9, '+'), rt::PStr<20>(rt::lit("")));
        DrawStatLine(14, 2, rt::PStr<20>(rt::lit("Ships")), uStrF::NStrMax(w16.ships0, 9, '+'), uStrF::NStrMax(w16.ships1, 9, '+'), rt::PStr<20>(rt::lit("")));
      }
      // finish table border
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::Line(0, 56, 0, 196);
      uptcgraph::Line(CX1, 56, CX1, 196);
      uptcgraph::Line(CX2, 56, CX2, 196);
      uptcgraph::Line(0, 196, CX2, 196);
      chh = uKeyboard::ReadKey();
      switch (chh) {
      case 45: {
        if (rt::nn(rec)->prev != nullptr) {
          rec = rt::nn(rec)->prev;
          Clr();
          uExtFeat::DrawHistory(rt::nn(rec)->turn);
        }
        break;
      }
      case 43: {
        if (rt::nn(rec)->next != nullptr) {
          rec = rt::nn(rec)->next;
          Clr();
          uExtFeat::DrawHistory(rt::nn(rec)->turn);
        }
        break;
      }
      case 99: {
        uExtFeat::ToggleStatValue(1);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 110: {
        uExtFeat::ToggleStatValue(2);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 109: {
        uExtFeat::ToggleStatValue(3);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 97: {
        uExtFeat::ToggleStatValue(4);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 100: {
        uExtFeat::ToggleStatValue(5);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 115: {
        uExtFeat::ToggleStatValue(6);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 102: {
        uExtFeat::ToggleStatValue(7);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 101: {
        uExtFeat::ToggleStatValue(8);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 114: {
        uExtFeat::ToggleStatValue(9);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 117: {
        uExtFeat::ToggleStatValue(10);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 111: {
        uExtFeat::ToggleStatValue(11);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 112: {
        uExtFeat::ToggleStatValue(12);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 98: {
        uExtFeat::ToggleStatValue(13);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 104: {
        uExtFeat::ToggleStatValue(14);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 67: {
        uExtFeat::ToggleStatValue(257);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 78: {
        uExtFeat::ToggleStatValue(258);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      // ord('M'): begin ToggleStatValue($0103); DrawHistory(rec^.turn); end;
      // ord('A'): begin ToggleStatValue($0104); DrawHistory(rec^.turn); end;
      // ord('D'): begin ToggleStatValue($0105); DrawHistory(rec^.turn); end;
      case 83: {
        uExtFeat::ToggleStatValue(262);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 70: {
        uExtFeat::ToggleStatValue(263);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 69: {
        uExtFeat::ToggleStatValue(264);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 82: {
        uExtFeat::ToggleStatValue(265);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 85: {
        uExtFeat::ToggleStatValue(266);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 79: {
        uExtFeat::ToggleStatValue(267);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      // ord('P'): begin ToggleStatValue($010c); DrawHistory(rec^.turn); end;
      case 66: {
        uExtFeat::ToggleStatValue(269);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 72: {
        uExtFeat::ToggleStatValue(270);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      // 3      : begin ToggleStatValue($0201); DrawHistory(rec^.turn); end;
      // 14      : begin ToggleStatValue($0202); DrawHistory(rec^.turn); end;
      // 13      : begin ToggleStatValue($0203); DrawHistory(rec^.turn); end;
      // 1      : begin ToggleStatValue($0204); DrawHistory(rec^.turn); end;
      // 4      : begin ToggleStatValue($0205); DrawHistory(rec^.turn); end;
      // 19      : begin ToggleStatValue($0206); DrawHistory(rec^.turn); end;
      // 6      : begin ToggleStatValue($0207); DrawHistory(rec^.turn); end;
      case 5: {
        uExtFeat::ToggleStatValue(520);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 18: {
        uExtFeat::ToggleStatValue(521);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 21: {
        uExtFeat::ToggleStatValue(522);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      case 15: {
        uExtFeat::ToggleStatValue(523);
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      // 16      : begin ToggleStatValue($020c); DrawHistory(rec^.turn); end;
      // 2      : begin ToggleStatValue($020d); DrawHistory(rec^.turn); end;
      // 8      : begin ToggleStatValue($020e); DrawHistory(rec^.turn); end;
      // ~c
      case 11776: {
        uExtFeat::ClearStatList();
        uExtFeat::DrawHistory(rt::nn(rec)->turn);
        break;
      }
      // f1
      case 15104: {
        uptcgraph::ClearDevice();
        uScreen::c.helpscr = 11;
        uScreen::Help();
        DrawFirst();
        break;
      }
      // _f3
      case 22016: {
        rt::fill(&uExtFeat::pv.stImg, 108, (int)0);
        // 4.1.81: the record of the DOS versions, for all versions of VPA
        rt::move(&rt::nn(rec)->race, &uExtFeat::pv.stImg[8], uExtFeat::StatBody);
        uExtFeat::ExtFeatTransmitDataChoose(rt::PStr<20>(rt::cat(rt::lit("Statistic T"), rt::sv(uStrF::NStr0(rt::nn(rec)->turn)))), &uExtFeat::pv.stImg, 108);
        DrawFirst();
        break;
      }
      // ^f3
      case 24576: {
        break;
      }
      // left
      case 19200: {
        if (uExtFeat::pv.currentStatRace > 1) {
          i = rt::nn(rec)->turn;
          tmpRace = uExtFeat::pv.currentStatRace;
          --uExtFeat::pv.currentStatRace;
          uExtFeat::SelectStatData(uExtFeat::pv.currentStatRace);
          while (uExtFeat::pv.currentStatRace > 1 && uExtFeat::pv.statRoot == nullptr) {
            --uExtFeat::pv.currentStatRace;
            uExtFeat::SelectStatData(uExtFeat::pv.currentStatRace);
          }
          if (uExtFeat::pv.statRoot == nullptr) {
            uExtFeat::pv.currentStatRace = tmpRace;
            uExtFeat::SelectStatData(uExtFeat::pv.currentStatRace);
          } else {
            rec = uExtFeat::GetClosestStat(i);
          }
          DrawFirst();
        }
        break;
      }
      // right
      case 19712: {
        if (uExtFeat::pv.currentStatRace < 11) {
          i = rt::nn(rec)->turn;
          tmpRace = uExtFeat::pv.currentStatRace;
          ++uExtFeat::pv.currentStatRace;
          uExtFeat::SelectStatData(uExtFeat::pv.currentStatRace);
          while (uExtFeat::pv.currentStatRace < 11 && uExtFeat::pv.statRoot == nullptr) {
            ++uExtFeat::pv.currentStatRace;
            uExtFeat::SelectStatData(uExtFeat::pv.currentStatRace);
          }
          if (uExtFeat::pv.statRoot == nullptr) {
            uExtFeat::pv.currentStatRace = tmpRace;
            uExtFeat::SelectStatData(uExtFeat::pv.currentStatRace);
          } else {
            rec = uExtFeat::GetClosestStat(i);
          }
          DrawFirst();
        }
        break;
      }
      }
    } while (!(chh == 27));
    // free memory
    if (uExtFeat::pv.statRoot == uExtFeat::pv.statOwnRoot) {
      uExtFeat::pv.statOwnRoot = nullptr;
    } else {
      uExtFeat::DisposeStats();
      uExtFeat::pv.statRoot = uExtFeat::pv.statOwnRoot;
      uExtFeat::pv.statOwnRoot = nullptr;
    }
    uExtFeat::DisposeStats();
    uScreen::c.helpscr = 0;
    uScreen::DrawRightScreen();
    uScreen::MoveMouseTo(mx, my);
    uMouse::c.MouseDisabled = false;
    uScreen::MouseOn();
    uScreen::ResetMouse();
    if (uVPAData::c.lock != 0) {
      uVPAData::c.force = uVPAData::c.lock;
      uScreen::c.ForceKey = 13;
    }
    // ch:=2;
    // redraw map
    uVPA2::DrawMap(true);
  }
};
void WriteResourceStats() {
  WriteResourceStats_F f_{};
  f_.run();
}

// *****************************************************************************
// ** data transmission **
// Note: Most of the code in this section originates from the Message unit. But
// here we are able to send arbitrary data without tideous modifications to the
// original code and provide a more flexible interface. Maybe I will manage to
// integrate this into the Message unit later.
Bool CheckSender(u8 sender) {
  rt::PStr<20> rs;
  Bool CheckSender_r;
  CheckSender_r = true;
  if (!rt::in(sender, {{1,11}})) {
    uExtFeat::InitWarning(rt::PStr<255>(rt::lit("Data sender is unknown")));
  }
  if (!uMessages::c.AcceptData[sender]) {
    if (sender == 0) {
      rt::sassign(rs, rt::lit("unknown senders"));
    } else {
      rt::sassign(rs, rt::cat(rt::lit("race "), rt::sv(uStrF::NStr(sender))));
    }
    uExtFeat::InitWarning(rt::cat(rt::lit("Data rejected: transmissions from "), rt::sv(rs), rt::lit(" are disabled in "), rt::sv(uConfig::v.VPADATA_INI)));
    CheckSender_r = false;
  }
  return CheckSender_r;
}

struct ExtFeatParseData_F {
  u8 sender;
  uMessages::Msg m;
  u8 offs;
  rt::Arr<u16,1,2> dl;
  u16 crc;
  rt::Arr<u16,0,399> buf;
  i16 i;
  uExtFeat::ResStatRec* rec;
  rt::Arr<u8,0,115> img;
  // 4.1.81
  i32 GetNumber(rt::PStr<255> s, u8 offs) {
    i32 l;
    i16 a;
    i32 GetNumber_r;
    rt::del(s, 1, offs);
    uStrF::LTrim(s);
    a = 1;
    while (a <= rt::as<u8>(s) && rt::in(s[a], {{'+','+'}, {'-','-'}, {'0','9'}})) {
      ++a;
    }
    rt::as<u8>(s) = a - 1;
    rt::val(rt::sv(s), l, a);
    if (a != 0) {
      uExtFeat::InitWarning(rt::cat(rt::lit("Actual field value ("), rt::sv(s), rt::lit(") is invalid")));
    }
    GetNumber_r = l;
    return GetNumber_r;
  }
  void run() {
    if (uExtFeat::CheckSender(sender)) {
      // if True then begin
      crc = 0;
      rt::as<i32>(dl) = GetNumber(rt::PStr<255>(rt::sv(m.text[offs + 3])), 6);
      if (rt::as<i32>(dl) == 0) {
        crc = 1;
      }
      dl[1] = uAuxF::Max(uAuxF::Min(dl[1], 200), 0);
      if (dl[1] > 800) {
        uExtFeat::InitWarning(rt::PStr<255>(rt::lit("Data rejected: transmission error 1")));
        return;
      }
      for (rt::Up f24(i, 1, (dl[1] - 1) / 20 + 1); f24.go; f24.next()) {
        rt::move(&m.text[offs + 3 + i][1], &buf[(i - 1) * 20], 40);
      }
      for (rt::Up f25(i, 1, dl[1]); f25.go; f25.next()) {
        crc = (i64)(crc << 1) + buf[i - 1];
      }
      if (crc != dl[2]) {
        uExtFeat::InitWarning(rt::PStr<255>(rt::lit("Data rejected: transmission error 2")));
        return;
      }
      if (rt::pos(rt::lit("OBJECT: Statistic"), rt::sv(m.text[offs + 2])) > 0) {
        // 4.1.81: the record is 8 + 100 bytes from the DOS versions of VPA (pointers of 4 bytes) and
        // from VPA64 since 4.1.81, 16 + 100 bytes from older versions of VPA64.  The two pointers
        // are never used from the message
        if (dl[1] != 108 && dl[1] != 116) {
          uExtFeat::InitWarning(rt::PStr<255>(rt::lit("Data rejected: statistics of an unknown version")));
          return;
        }
        uMsgRead::DecodeObject((void*)&buf, (void*)&img, dl[1]);
        rec = rt::newp<uExtFeat::ResStatRec>();
        rt::nn(rec)->prev = nullptr;
        rt::nn(rec)->next = nullptr;
        rt::move(&img[dl[1] - uExtFeat::StatBody], &rt::nn(rec)->race, uExtFeat::StatBody);
        uExtFeat::SelectStatData(sender);
        uExtFeat::AddStat(rec);
        uExtFeat::SaveStatData();
      }
    }
  }
};
void ExtFeatParseData(u8 sender, uMessages::Msg m, u8 offs) {
  ExtFeatParseData_F f_{sender, m, offs};
  f_.run();
}

void ChooseReceivers() {
  if (!uVPAData::c.RWMode) {
    return;
  }
  uScreen::Clear(0, 0, uScreen::SRX, 479);
  uMessages::DrawMsgRectangle();
  uMessages::ChooseRaces(uMessages::c.msgr, rt::PStr<8>(rt::lit("transmit")));
}

void ExtFeatTransmitDataEncoded(rt::PStr<20> name, uExtFeat::DataMsgBuf* buf, u16 size) {
  i16 i;
  i16 n;
  uMessages::Msg m;
  rt::Arr<u16,1,2> dl;
  if (buf == nullptr) {
    return;
  }
  i = 1;
  while (i <= 11 && uMessages::c.msgr[i] == uAuxF::No) {
    ++i;
  }
  while (i <= 11) {
    // while, not if
    rt::sassign(m.text[1], uExtFeat::TransmissionMarker);
    m.text[2].len = 0;
    rt::sassign(m.text[3], rt::cat(rt::lit("OBJECT: "), rt::sv(name)));
    m.lines = (size - 1) / 20 + 1 + 4;
    for (rt::Up f26(i, 1, m.lines - 4); f26.go; f26.next()) {
      rt::move(&(*rt::nn(buf))[(i - 1) * 20], &m.text[i + 4][1], 40);
      m.text[i + 4][0] = '(';
    }
    m.text[m.lines][0] = (Char)((size * 2 - 1) % 40 + 1);
    dl[1] = size;
    dl[2] = 0;
    for (rt::Up f27(i, 1, dl[1]); f27.go; f27.next()) {
      dl[2] = (i64)(dl[2] << 1) + (*rt::nn(buf))[i - 1];
    }
    rt::sassign(m.text[4], rt::cat(rt::lit("DATA: "), rt::sv(uStrF::NStr0(rt::as<i32>(dl)))));
    n = uVPAData::v.turn;
    uVPAData::v.turn = uVPAData::c.today;
    uMessages::c.msgt = uMessages::m_Out;
    uMessages::Find1stOMsg();
    for (rt::Up f28(i, 1, 11); f28.go; f28.next()) {
      if (uMessages::c.msgr[i]) {
        uMessages::AddMessage(i, m);
      }
    }
    uMessages::CloseMessageFile();
    uVPAData::v.turn = n;
    break;
  }
}

void ExtFeatTransmitData(rt::PStr<20> name, void* obj, u16 size) {
  uExtFeat::DataMsgBuf buf;
  uMessages::EncodeObject((void*)obj, (void*)&buf, size);
  uExtFeat::ExtFeatTransmitDataEncoded(name, &buf, size);
}

void ExtFeatTransmitDataChoose(rt::PStr<20> name, void* obj, u16 size) {
  if (!uVPAData::c.RWMode) {
    return;
  }
  uExtFeat::ChooseReceivers();
  uExtFeat::ExtFeatTransmitData(name, obj, size);
}

void TransmitObjectTo(i16 lock, i16 recipient) {
  i16 i;
  i16 n;
  uMessages::ObjType o;
  u16 size;
  void* op;
  rt::Arr<u16,0,399> buf;
  uVPAData::MapMark a;
  rt::PStr<255> s;
  rt::PStr<20> name;
  i16 ltype;
  if (!uVPAData::c.RWMode || lock == 0) {
    return;
  }
  ltype = lock & uVPAData::LockHi;
  o = uMessages::oPlanet;
  while (o <= uMessages::oMark && ltype != uMessages::c.ObjLock[o]) {
    rt::inc(o, 1);
  }
  if (o > uMessages::oMark) {
    return;
  }
  size = uMessages::c.ObjSize[o];
  n = lock & uVPAData::LockLo;
  // set recipient
  for (rt::Up f29(i, 1, 12); f29.go; f29.next()) {
    uMessages::c.msgr[i] = uAuxF::No;
  }
  uMessages::c.msgr[recipient] = uAuxF::Yes;
  // set object name
  rt::sassign(name, rt::sv(uMessages::c.ObjName[o]));
  if (o != uMessages::oMark) {
    rt::sassign(name, rt::cat(rt::sv(name), rt::lit(" "), rt::sv(uStrF::NStr0(n))));
  }
  // prepare data
  {
    auto& w17 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    switch (o) {
    case uMessages::oPlanet: {
      op = w17.planet[n];
      break;
    }
    // oBase    : op:=base[n];
    // oShip   : op:=ship[n];
    case uMessages::oMines: {
      op = w17.mines[n];
      break;
    }
    case uMessages::oMark: {
      a = (*rt::nn(w17.mark))[n];
      op = &a;
      break;
    }
    }
    if (op != nullptr) {
      uMessages::EncodeObject((void*)op, (void*)&buf, size);
    } else if (o == uMessages::oPlanet && w17.eplan[n].owner != 0) {
      rt::fill(&buf, 174, 'P');
    } else {
      return;
    }
    if (o == uMessages::oPlanet) {
      uMessages::EncodeObject((void*)&w17.eplan[n], (void*)&buf[(int)sizeof(uVPAData::PRec)], (int)sizeof(uVPAData::EPln));
    }
    if (o == uMessages::oMark) {
      rt::sassign(s, rt::sv(uVPAData::GetMarkText(n)));
      uMessages::EncodeObject((void*)&s, (void*)&buf[(int)sizeof(uVPAData::MapMark)], rt::as<u8>(s) + 1);
      size += rt::as<u8>(s) + 1;
    }
  }
  uExtFeat::ExtFeatTransmitDataEncoded(name, (uExtFeat::DataMsgBuf*)&buf, size);
}

// *****************************************************************************
// ** data exchange subscriptions **
// Create a file names VPADXCxy.INI in your game directory where x is the id of
// your own race (1..B) and y the id of the receiving race (e.g. VPADXC9A.INI if
// you are the Robot and want data to be sent to the Rebel). Create a section
// within the file and add object ids to subscribe to:
// [planets]
// 237
// 483
// 102
// This will create messages to the receiver (y, see above) containing the data
// for planets 237, 483, and 102 every time you unpack your new RST file.
Bool OpenText(rt::Text& f, rt::PStr<24> name, Bool mustbe) {
  Bool OpenText_r;
  OpenText_r = uAuxF::No;
  rt::filemode = 64;
  // PORT: allow shared open
  rt::assign(f, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(name)));
  rt::reset(f);
  if (rt::ioresult() != 0 || rt::eof(f)) {
    rt::assign(f, rt::sv(uTPCompat::FindShared(rt::PStr<255>(rt::sv(name)))));
    // 4.0a16
    rt::reset(f);
    if (rt::ioresult() != 0 || rt::eof(f)) {
      if (mustbe) {
        rt::writeln(rt::Output, {rt::fs(rt::lit("\015\012Can't read file ")), rt::fs(rt::sv(name))});
        rt::halt(0);
      } else {
        return OpenText_r;
      }
    }
  }
  OpenText_r = uAuxF::Yes;
  return OpenText_r;
}

void CloseText(rt::Text& f) {
  rt::close(f);
  if (rt::ioresult() == 0) {
    ;
  }
}

struct HandleDXCSubscriptions_F {
  u8 m;
  struct HandleFile_F {
    HandleDXCSubscriptions_F& up;
    rt::PStr<24> fnm;
    u8 receiver;
    rt::Text f;
    rt::PStr<255> s;
    uExtFeat::CGExtDXCSec sec;
    i16 id;
    i16 GetId(rt::PStr<255> s) {
      i16 id;
      i16 err;
      i16 GetId_r;
      uStrF::Trim(s);
      rt::val(rt::sv(s), id, err);
      if (err != 0) {
        id = -1;
      }
      GetId_r = id;
      return GetId_r;
    }
    void run() {
      if (!uExtFeat::OpenText(f, fnm, false)) {
        return;
      }
      rt::writeln(rt::Output, {rt::fs(rt::lit("Reading ")), rt::fs(rt::sv(fnm)), rt::fs(rt::lit("..."))});
      while (!rt::eof(f)) {
        rt::rd(f, s); rt::readln(f);
        if (rt::pos(rt::lit("\012"), rt::sv(s)) != 0) {
          rt::writeln(rt::Output, {rt::fs(rt::lit("\015\012\007!!! Attention !!!\015\012")), rt::fs(rt::lit("The file ")), rt::fs(rt::sv(fnm)), rt::fs(rt::lit(" is a UNIX-style text file!\015\012")), rt::fs(rt::lit("Its format is not readable for most non-UNIX programs, including VPA.\015\012")), rt::fs(rt::lit("The contents of this file are ignored.\015\012")), rt::fs(rt::lit("Please provide a DOS-style version of this file.\015\012"))});
          uVPAData::c.GPause = uAuxF::Yes;
          uExtFeat::CloseText(f);
          return;
        }
        uStrF::Trim(s);
        if (rt::as<u8>(s) == 0 || rt::in(s[1], {{';',';'}, {'#','#'}})) {
          continue;
        }
        // skip comments
        // section
        if ((s[1] == '[' && s[rt::as<u8>(s)] == ']') || s[1] == '%') {
          if (s[1] != '%') {
            --rt::as<u8>(s);
          }
          rt::del(s, 1, 1);
          uStrF::Trim(s);
          uStrF::Upper(s);
          sec = (uExtFeat::CGExtDXCSec)uStrF::ItemPos(s, (void*)&uExtFeat::pc.CGExtDXCSecNames);
        } else if (sec < uExtFeat::dxcsUnknown) {
          if (sec == uExtFeat::dxcsPlanets) {
            id = GetId(s);
            if (id > 0 && id <= uVPAData::NUM_PLANETS) {
              uExtFeat::TransmitObjectTo(id | uVPAData::LockP, receiver);
            }
          }
        }
      }
      uExtFeat::CloseText(f);
    }
  };
  void HandleFile(rt::PStr<24> fnm, u8 receiver) {
    HandleFile_F f_{*this, fnm, receiver};
    f_.run();
  }
  void run() {
    for (rt::Up f30(m, 1, 11); f30.go; f30.next()) {
      if (uVPAData::v.player != m) {
        HandleFile(rt::PStr<24>(rt::cat(rt::sv(uExtFeat::pc.DXC_PREFIX), rt::chs(uExtFeat::pc.DXC_RACE_CHAR[uVPAData::v.player]), rt::chs(uExtFeat::pc.DXC_RACE_CHAR[m]), rt::sv(uExtFeat::pc.DXC_POSTFIX))), m);
      }
    }
  }
};
void HandleDXCSubscriptions() {
  HandleDXCSubscriptions_F f_{};
  f_.run();
}

// *****************************************************************************
// ** borgculator **
void DisposeBC() {
  uExtFeat::BCLine* line;
  uExtFeat::BCLine* tmp;
  line = uExtFeat::pv.bcRoot;
  do {
    if (line != nullptr) {
      if (rt::nn(line)->p != nullptr) {
        rt::freemem((void*)rt::nn(line)->p);
      }
      tmp = line;
      line = rt::nn(line)->next;
      rt::freemem((void*)tmp);
    }
  } while (!(line == nullptr));
  uExtFeat::pv.bcRoot = nullptr;
}

uExtFeat::BCLine* GetLastBCLine() {
  uExtFeat::BCLine* line;
  uExtFeat::BCLine* GetLastBCLine_r;
  line = uExtFeat::pv.bcRoot;
  while (line != nullptr && rt::nn(line)->next != nullptr) {
    line = rt::nn(line)->next;
  }
  GetLastBCLine_r = line;
  return GetLastBCLine_r;
}

void InitBC() {
  uVPAData::PRec* planet;
  if (uExtFeat::pv.bcRoot != nullptr) {
    uExtFeat::DisposeBC();
  }
  uExtFeat::pv.bcStrat = 1;
  planet = rt::newp<uVPAData::PRec>();
  uExtFeat::pv.bcRoot = rt::newp<uExtFeat::BCLine>();
  rt::nn(uExtFeat::pv.bcRoot)->prev = nullptr;
  rt::nn(uExtFeat::pv.bcRoot)->next = nullptr;
  rt::nn(uExtFeat::pv.bcRoot)->turn = 1;
  rt::nn(uExtFeat::pv.bcRoot)->pid = 0;
  rt::nn(uExtFeat::pv.bcRoot)->p = planet;
}

void ReCalcDecay(uVPAData::PRec* new_, uVPAData::PRec* old) {
  // structure decay
  if (rt::nn(new_)->factories > uVPAData::MaxPlanetStruct(new_, 100)) {
    rt::nn(new_)->factories = uAuxF::Max(uVPAData::MaxPlanetStruct(new_, 100), rt::nn(new_)->factories - uVPAData::c.StructureDecay);
  }
  if (rt::nn(new_)->mines > uVPAData::MaxPlanetStruct(new_, 200)) {
    rt::nn(new_)->mines = uAuxF::Max(uVPAData::MaxPlanetStruct(new_, 200), rt::nn(new_)->mines - uVPAData::c.StructureDecay);
  }
}

void ReCalcPlanet(uVPAData::PRec* new_, uVPAData::PRec* old) {
  i32 tmp;
  // GodPlanets 1.0.4: income and growth below reckon with the change of the happiness themselves; it was counted twice
  const i16 cch = uExtFeat::CGExtCHappyChange(new_);
  const i16 nch = uExtFeat::CGExtNHappyChange(new_);
  // produce supplies
  rt::nn(new_)->supplies = (i64)rt::nn(new_)->supplies + uExtFeat::SupplyProduction(new_);
  // produce taxes
  rt::nn(new_)->funds = (i64)rt::nn(new_)->funds + uExtFeat::ExtFeatPlanetIncome(new_);
  // population growth+Overpop+Amorph+Civil War
  uExtFeat::c.CGSuppDone = uVPAData::v.Addon.NU;
  rt::nn(new_)->colonists = (i64)rt::nn(new_)->colonists + uExtFeat::ColonistGrowth(new_, -1, tmp);
  uExtFeat::c.CGSuppDone = uAuxF::No;
  if (uVPAData::v.Addon.NU) {
    rt::nn(new_)->supplies = uAuxF::MaxL((i64)rt::nn(new_)->supplies - tmp, 0);
  }
  // 4.1.80: eaten by too many clans
  rt::nn(new_)->natives = (i64)rt::nn(new_)->natives + uExtFeat::NativeGrowth(new_, -1);
  // happiness
  rt::nn(new_)->Cstat = rt::nn(new_)->Cstat + cch;
  if (rt::nn(new_)->Cstat > 100) {
    rt::nn(new_)->Cstat = 100;
  } else if (rt::nn(new_)->Cstat < -300) {
    rt::nn(new_)->Cstat = -300;
  }
  rt::nn(new_)->Nstat = rt::nn(new_)->Nstat + nch;
  if (rt::nn(new_)->Nstat > 100) {
    rt::nn(new_)->Nstat = 100;
  } else if (rt::nn(new_)->Nstat < -300) {
    rt::nn(new_)->Nstat = -300;
  }
  // Riots
  if (rt::nn(new_)->Cstat < 40) {
    rt::nn(new_)->factories = uAuxF::Max(rt::nn(new_)->factories - 8, 0);
    rt::nn(new_)->mines = uAuxF::Max(rt::nn(new_)->mines - 10, 0);
  }
  if (rt::nn(new_)->Nrace > 0 && rt::nn(new_)->natives > 0 && rt::nn(new_)->Nstat < 40) {
    rt::nn(new_)->factories = uAuxF::Max(rt::nn(new_)->factories - 3, 0);
    rt::nn(new_)->mines = uAuxF::Max(rt::nn(new_)->mines - 5, 0);
  }
  // Civil War
  if (rt::nn(new_)->Cstat < 0) {
    rt::nn(new_)->factories = uAuxF::Max(rt::nn(new_)->factories - 8, 0);
    rt::nn(new_)->mines = uAuxF::Max(rt::nn(new_)->mines - 10, 0);
  }
  if (rt::nn(new_)->Nrace > 0 && rt::nn(new_)->natives > 0 && rt::nn(new_)->Nstat < 0) {
    rt::nn(new_)->factories = uAuxF::Max(rt::nn(new_)->factories - 8, 0);
    rt::nn(new_)->mines = uAuxF::Max(rt::nn(new_)->mines - 10, 0);
  }
}

void RecalcBC(uExtFeat::BCLine* start) {
  uExtFeat::BCLine* line;
  i32 tmp;
  if (start == nullptr) {
    return;
  }
  line = start;
  while (line != nullptr) {
    if (rt::nn(line)->prev != nullptr) {
      if (rt::nn(line)->p == nullptr) {
        rt::nn(line)->turn = rt::nn(rt::nn(line)->prev)->turn + 1;
        rt::nn(line)->pid = rt::nn(rt::nn(line)->prev)->pid;
        rt::nn(line)->p = rt::newp<uVPAData::PRec>();
        (*rt::nn(rt::nn(line)->p)) = (*rt::nn(rt::nn(rt::nn(line)->prev)->p));
      }
      // calc changes
      uExtFeat::ReCalcDecay(rt::nn(line)->p, rt::nn(rt::nn(line)->prev)->p);
      uExtFeat::c.CGPlanId = rt::nn(line)->pid;
      uVPAData::NatEduForecast = 0;
      // 4.1.80
      uExtFeat::ReCalcPlanet(rt::nn(line)->p, rt::nn(rt::nn(line)->prev)->p);
      uExtFeat::c.CGPlanId = 0;
      uVPAData::NatEduForecast = -1;
    }
    line = rt::nn(line)->next;
  }
}

void AppendBCLine(uExtFeat::BCLine* parent) {
  uExtFeat::BCLine* line;
  // if (parent^.p^.owner<=0) then Exit;
  line = rt::newp<uExtFeat::BCLine>();
  rt::nn(line)->prev = parent;
  if (rt::nn(parent)->next != nullptr) {
    rt::nn(rt::nn(parent)->next)->prev = line;
    rt::nn(line)->next = rt::nn(parent)->next;
  } else {
    rt::nn(line)->next = nullptr;
  }
  rt::nn(parent)->next = line;
  // line^.p      := planet;
  rt::nn(line)->p = nullptr;
  uExtFeat::RecalcBC(line);
}

void BCChangeOwner(i16 owner) {
  uExtFeat::BCLine* line;
  line = uExtFeat::pv.bcRoot;
  while (line != nullptr) {
    rt::nn(rt::nn(line)->p)->owner = owner;
    line = rt::nn(line)->next;
  }
  uExtFeat::RecalcBC(uExtFeat::pv.bcRoot);
}

void BCAcceptPln() {
  uVPAData::PRec* planet;
  i16 id;
  if (uExtFeat::pv.bcRoot == nullptr) {
    return;
  }
  id = uVPAData::c.lock & uVPAData::LockLo;
  planet = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[id];
  if (planet == nullptr) {
    return;
  }
  rt::nn(uExtFeat::pv.bcRoot)->turn = uVPAData::v.turn;
  rt::nn(uExtFeat::pv.bcRoot)->pid = id;
  (*rt::nn(rt::nn(uExtFeat::pv.bcRoot)->p)) = (*rt::nn(planet));
}

void BCDump(rt::Text& t) {
  uExtFeat::BCLine* l;
  u8 i;
  u8 j;
  rt::PStr<20> s;
  rt::writeln(t, {rt::fs(rt::lit("BORGCULATOR REPORT"))});
  rt::writeln(t, {rt::fs(rt::lit("------------------"))});
  rt::writeln(t);
  rt::writeln(t, {rt::fs(rt::cat(rt::lit("Planet          : "), rt::sv((*rt::nn(uVPAData::v.PlanName))[rt::nn(uExtFeat::pv.bcRoot)->pid])))});
  rt::writeln(t, {rt::fs(rt::cat(rt::lit("Number          : "), rt::sv(uStrF::NStr0(rt::nn(uExtFeat::pv.bcRoot)->pid))))});
  rt::writeln(t, {rt::fs(rt::cat(rt::lit("Owner           : "), rt::sv(uVPAData::v.RaceName[rt::nn(rt::nn(uExtFeat::pv.bcRoot)->p)->owner])))});
  rt::writeln(t, {rt::fs(rt::cat(rt::lit("Preset Strategy :  "), rt::sv(uExtFeat::pc.BCStrategies[uExtFeat::pv.bcStrat])))});
  rt::writeln(t);
  rt::writeln(t, {rt::fs(rt::lit("Trn Temp NatClan Hap. Tax  Funds  Mine Fact Def  Suppl ColClan Hap. Tax  Income"))});
  rt::writeln(t, {rt::fs(rt::lit("-------------------------------------------------------------------------------"))});
  l = uExtFeat::pv.bcRoot;
  i = 0;
  while (l != nullptr) {
    uptcgraph::SetColor(uptcgraph::LightGray);
    if (rt::nn(l)->p == nullptr) {
      continue;
    }
    {
      auto& w18 = (*rt::nn(l));
      rt::sassign(s, rt::sv(uStrF::NStr0(w18.turn)));
      uStrF::LPad(rt::as<rt::PStr<255>>(s), 3);
      rt::write(t, {rt::fs(rt::sv(s))});
      rt::sassign(s, rt::sv(uStrF::NStr0(100 - rt::nn(w18.p)->climate)));
      uStrF::LPad(rt::as<rt::PStr<255>>(s), 5);
      rt::write(t, {rt::fs(rt::sv(s))});
      rt::sassign(s, rt::sv(uStrF::NStr0(rt::nn(w18.p)->natives)));
      uStrF::LPad(rt::as<rt::PStr<255>>(s), 8);
      rt::write(t, {rt::fs(rt::sv(s))});
      rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(rt::nn(w18.p)->Nstat)), rt::lit("%")));
      uStrF::LPad(rt::as<rt::PStr<255>>(s), 5);
      rt::write(t, {rt::fs(rt::sv(s))});
      rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(rt::nn(w18.p)->Ntax)), rt::lit("%")));
      uStrF::LPad(rt::as<rt::PStr<255>>(s), 5);
      rt::write(t, {rt::fs(rt::sv(s))});
      // funds
      rt::sassign(s, rt::sv(uStrF::NStr0(rt::nn(w18.p)->funds)));
      uStrF::LPad(rt::as<rt::PStr<255>>(s), 7);
      rt::write(t, {rt::fs(rt::sv(s))});
      rt::sassign(s, rt::sv(uStrF::NStr0(rt::nn(w18.p)->mines)));
      uStrF::LPad(rt::as<rt::PStr<255>>(s), 5);
      rt::write(t, {rt::fs(rt::sv(s))});
      rt::sassign(s, rt::sv(uStrF::NStr0(rt::nn(w18.p)->factories)));
      uStrF::LPad(rt::as<rt::PStr<255>>(s), 5);
      rt::write(t, {rt::fs(rt::sv(s))});
      rt::sassign(s, rt::sv(uStrF::NStr0(rt::nn(w18.p)->defense)));
      uStrF::LPad(rt::as<rt::PStr<255>>(s), 5);
      rt::write(t, {rt::fs(rt::sv(s))});
      rt::sassign(s, rt::sv(uStrF::NStr0(rt::nn(w18.p)->supplies)));
      uStrF::LPad(rt::as<rt::PStr<255>>(s), 6);
      rt::write(t, {rt::fs(rt::sv(s))});
      rt::sassign(s, rt::sv(uStrF::NStr0(rt::nn(w18.p)->colonists)));
      uStrF::LPad(rt::as<rt::PStr<255>>(s), 8);
      rt::write(t, {rt::fs(rt::sv(s))});
      rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(rt::nn(w18.p)->Cstat)), rt::lit("%")));
      uStrF::LPad(rt::as<rt::PStr<255>>(s), 5);
      rt::write(t, {rt::fs(rt::sv(s))});
      rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(rt::nn(w18.p)->Ctax)), rt::lit("%")));
      uStrF::LPad(rt::as<rt::PStr<255>>(s), 5);
      rt::write(t, {rt::fs(rt::sv(s))});
      if (rt::nn(l)->prev != nullptr) {
        rt::sassign(s, rt::sv(uStrF::NStr0((i64)rt::nn(w18.p)->funds - rt::nn(rt::nn(rt::nn(l)->prev)->p)->funds)));
        uStrF::LPad(rt::as<rt::PStr<255>>(s), 7);
        rt::write(t, {rt::fs(rt::sv(s))});
      }
      rt::writeln(t);
    }
    ++i;
    l = rt::nn(l)->next;
  }
  rt::writeln(t, {rt::fs(rt::lit("-------------------------------------------------------------------------------"))});
  rt::writeln(t);
}

struct BCFile_F {
  rt::PStr<40> s;
  rt::Text t;
  Bool over;
  u8 i;
  u16 ynkey;
  void ClearKeyArea() {
    uScreen::Clear(0, 464, uScreen::SRX, 479);
  }
  void WriteFName() {
    ClearKeyArea();
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(0, 472, rt::PStr<255>(rt::sv(uExtFeat::pv.bcFilename)));
  }
  Bool AskYN(Char ykey, Char nkey) {
    Bool AskYN_r;
    do {
      ynkey = uKeyboard::ReadKey();
    } while (!rt::in(ynkey, {{13,13}, {27,27}, {(u8)ykey,(u8)ykey}, {(u8)nkey,(u8)nkey}}));
    AskYN_r = rt::in(ynkey, {{13,13}, {(u8)ykey,(u8)ykey}});
    return AskYN_r;
  }
  void run() {
    WriteFName();
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(0, 464, rt::PStr<255>(rt::lit("Enter file name to save message to:")));
    rt::sassign(s, rt::sv(uScreen::GetStr(0, 472, 40)));
    if (uScreen::v.GetStrKey == 27) {
      return;
    }
    if (rt::as<u8>(s) == 0 && uScreen::v.GetStrKey == 13) {
      rt::sassign(s, rt::sv(uExtFeat::pv.bcFilename));
    } else {
      rt::sassign(uExtFeat::pv.bcFilename, rt::sv(s));
    }
    if (uExtFeat::pv.bcFilename[0] == 0x00) {
      return;
    }
    over = uAuxF::No;
    rt::assign(t, rt::sv(uExtFeat::pv.bcFilename));
    rt::reset(t);
    if (rt::ioresult() == 0) {
      rt::close(t);
      WriteFName();
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(0, 464, rt::PStr<255>(rt::lit("File already exists.Append or Overwrite\?")));
      uptcgraph::SetColor(uptcgraph::Yellow);
      uptcgraph::OutTextXY(160, 464, rt::PStr<255>(rt::lit("A         O")));
      if (AskYN('a', 'o')) {
        rt::append(t);
      } else {
        if (ynkey == 27) {
          return;
        }
        over = uAuxF::Yes;
      }
    } else {
      over = uAuxF::Yes;
    }
    if (over) {
      rt::rewrite(t);
      if (rt::ioresult() != 0) {
        WriteFName();
        uptcgraph::SetColor(uptcgraph::LightRed);
        uptcgraph::OutTextXY(0, 464, rt::PStr<255>(rt::lit("Can't write file. Press any key...")));
        uKeyboard::ReadKey();
        return;
      }
    }
    uExtFeat::BCDump(t);
    rt::close(t);
    if (rt::ioresult() == 0) {
      ;
    }
    WriteFName();
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(0, 464, rt::PStr<255>(rt::lit("Report has been saved. Press any key...")));
    uKeyboard::ReadKey();
    ClearKeyArea();
  }
};
void BCFile() {
  BCFile_F f_{};
  f_.run();
}

void BCStratToolStructures(uVPAData::PRec* p, i16 mineralThh, i16 miningThh, i16 maxMines) {
  uVPAData::CloneKeep keep;
  i16 gMines;
  i16 gFact;
  i16 gDef;
  i32 i;
  i32 j;
  if (p == nullptr) {
    return;
  }
  {
    auto& w19 = (*rt::nn(p));
    // Determine goals for planetary structures.
    gDef = uAuxF::Min(uAuxF::IIF(w19.natives > w19.colonists, 20, 15), uVPAData::MaxPlanetStruct(p, 50));
    gFact = uVPAData::MaxPlanetStruct(p, 100) - 5;
    if (((w19.Nc > mineralThh && w19.Nm > miningThh) || (w19.Nc > mineralThh && w19.Nm > miningThh)) || (w19.Nc > mineralThh && w19.Nm > miningThh)) {
      gMines = uAuxF::Min(maxMines, uVPAData::MaxPlanetStruct(p, 200));
    } else {
      gMines = 20;
    }
    // Build up to 14 factories w/o defense.
    if (w19.factories < 14 && w19.factories < gFact) {
      i = uAuxF::Min(14 - w19.factories, uAuxF::Min(w19.funds / 3, w19.supplies));
      if (i > 0) {
        w19.factories += i;
        w19.funds -= (i64)i * 3;
        w19.supplies -= i;
      }
    }
    // Build defenses to protect from sensor sweeps.
    if (w19.factories >= 14) {
      i = uAuxF::Min(gDef - w19.defense, uAuxF::Min(w19.funds / 10, w19.supplies));
      if (i > 0) {
        w19.defense += i;
        w19.funds -= (i64)i * 10;
        w19.supplies -= i;
      }
    }
    // Build more structures if enough defenses present.
    if (w19.defense >= gDef) {
      if (w19.factories < gFact) {
        i = uAuxF::Min(gFact - w19.factories, uAuxF::Min(w19.funds / 3, w19.supplies));
        if (i > 0) {
          w19.factories += i;
          w19.funds -= (i64)i * 3;
          w19.supplies -= i;
        }
      }
      if (w19.mines < gMines) {
        i = uAuxF::Min(gMines - w19.mines, uAuxF::Min(w19.funds / 4, w19.supplies));
        if (i > 0) {
          w19.mines += i;
          w19.funds -= (i64)i * 4;
          w19.supplies -= i;
        }
      }
    }
  }
}

void BCStratToolTax(uVPAData::PRec* p, i16 minHap, Bool nat) {
  i32 i;
  i32 j;
  if (minHap >= 0 && p != nullptr) {
    {
      auto& w20 = (*rt::nn(p));
      if (nat) {
        i = uExtFeat::ExtFeatPlanetIncome(p);
        while (w20.Ntax > 0 && ((uExtFeat::ExtFeatPlanetIncome(p) == i || uExtFeat::ExtFeatPlanetIncome(p) > uVPAData::c.MaxIncome) || w20.Nstat + uExtFeat::CGExtNHappyChange(p) < minHap)) {
          i = uExtFeat::ExtFeatPlanetIncome(p);
          j = w20.Nstat + uExtFeat::CGExtNHappyChange(p);
          --w20.Ntax;
        }
        // TODO: implement threshold based on income-steps?
        if (uExtFeat::ExtFeatPlanetIncome(p) < i && j >= minHap) {
          ++w20.Ntax;
        }
      } else {
        i = uExtFeat::ExtFeatPlanetIncome(p);
        while (w20.Ctax > 0 && ((uExtFeat::ExtFeatPlanetIncome(p) == i || uExtFeat::ExtFeatPlanetIncome(p) > uVPAData::c.MaxIncome) || w20.Cstat + uExtFeat::CGExtCHappyChange(p) < minHap)) {
          i = uExtFeat::ExtFeatPlanetIncome(p);
          j = w20.Cstat + uExtFeat::CGExtCHappyChange(p);
          --w20.Ctax;
        }
        // TODO: implement threshold based on income-steps?
        if (uExtFeat::ExtFeatPlanetIncome(p) < i && j >= minHap) {
          ++w20.Ctax;
        }
      }
    }
  }
}

i32 CGColGrow(uExtFeat::BCLine* l) {
  i32 t;
  i32 CGColGrow_r;
  uExtFeat::c.CGPlanId = rt::nn(l)->pid;
  CGColGrow_r = uExtFeat::ColonistGrowth(rt::nn(l)->p, -1, t);
  uExtFeat::c.CGPlanId = 0;
  return CGColGrow_r;
}

void BCStratBorgGrowthOptimized(u8 maxLines) {
  constexpr int mineralThh = 1500;
  constexpr int miningThh = 50;
  uExtFeat::BCLine* l;
  uExtFeat::BCLine* ltmp;
  u8 n;
  i16 minHap;
  i16 gMines;
  i16 gFact;
  i16 gDef;
  i32 i;
  i32 j;
  i32 tmp;
  Bool term;
  if (uExtFeat::pv.bcRoot == nullptr) {
    return;
  }
  l = uExtFeat::pv.bcRoot;
  term = false;
  n = 0;
  while (l != nullptr && n < maxLines && !term) {
    uExtFeat::BCStratToolStructures(rt::nn(l)->p, mineralThh, miningThh, 200);
    {
      auto& w21 = (*rt::nn(rt::nn(l)->p));
      // Tax natives for as much money as we can collect but don't let then
      // slip below happy=40 or happy=31 if they will be assimilated completely.
      if (w21.natives > 0 && w21.Nrace != 5) {
        minHap = uAuxF::IIF(w21.natives < w21.colonists && uVPAData::NuR(w21.owner) == 6, 31, 40);
        w21.Ntax = 20;
        uExtFeat::BCStratToolTax(rt::nn(l)->p, minHap, true);
      } else {
        w21.Ntax = 0;
      }
      // Determine Ctax.
      w21.Ctax = 0;
      if (uExtFeat::CGColGrow(l) <= 0) {
        // 4.1.80
        // Tax clans down to happy=40 if they are not growing any more.
        minHap = 40;
      } else {
        if (w21.natives > 0 && w21.Nrace != 5) {
          // Keep clans at happy=100 during assimilation process.
          minHap = 100;
        } else {
          ltmp = l;
          i = 0;
          w21.Ctax = 0;
          while (ltmp != nullptr && rt::nn(rt::nn(ltmp)->p)->Ctax == 0) {
            ++i;
            ltmp = rt::nn(ltmp)->prev;
          }
          if ((i > 2 || l == uExtFeat::pv.bcRoot) || w21.Cstat > 92) {
            // Tax clans down to happy=70 every 3 turns.
            minHap = 70;
          } else {
            minHap = -1;
          }
        }
      }
      if (minHap > 0) {
        w21.Ctax = 100;
        uExtFeat::BCStratToolTax(rt::nn(l)->p, minHap, false);
      }
    }
    if (rt::nn(l)->next == nullptr) {
      if (n < maxLines - 1) {
        uExtFeat::AppendBCLine(l);
      } else {
        uExtFeat::RecalcBC(rt::nn(l)->next);
      }
    }
    l = rt::nn(l)->next;
    ++n;
  }
}

void BCStratBorgConstantTax(u8 maxLines) {
  constexpr int mineralThh = 1500;
  constexpr int miningThh = 50;
  uExtFeat::BCLine* l;
  uExtFeat::BCLine* ltmp;
  u8 n;
  i16 minHap;
  i16 gMines;
  i16 gFact;
  i16 gDef;
  i32 i;
  i32 j;
  i32 tmp;
  Bool term;
  if (uExtFeat::pv.bcRoot == nullptr) {
    return;
  }
  l = uExtFeat::pv.bcRoot;
  term = false;
  n = 0;
  while (l != nullptr && n < maxLines && !term) {
    uExtFeat::BCStratToolStructures(rt::nn(l)->p, mineralThh, miningThh, 200);
    {
      auto& w22 = (*rt::nn(rt::nn(l)->p));
      // Tax natives for as much money as we can collect but don't let then
      // slip below happy=40 or happy=31 if they will be assimilated completely.
      if (w22.natives > 0 && w22.Nrace != 5) {
        minHap = uAuxF::IIF(w22.natives < w22.colonists && uVPAData::NuR(w22.owner) == 6, 31, 40);
        w22.Ntax = 20;
        uExtFeat::BCStratToolTax(rt::nn(l)->p, minHap, true);
      } else {
        w22.Ntax = 0;
      }
      // Determine Ctax.
      if (uExtFeat::CGColGrow(l) <= 0) {
        // 4.1.80
        // Tax clans down to happy=40 if PopLimit is reached.
        minHap = 40;
      } else {
        if (w22.natives > 0 && w22.Nrace != 5) {
          // Keep clans at happy=100 during assimilation process.
          minHap = 100;
        } else {
          // Always tax clans down to happy=70.
          minHap = 70;
        }
      }
      if (minHap > 0) {
        w22.Ctax = 100;
        uExtFeat::BCStratToolTax(rt::nn(l)->p, minHap, false);
      }
    }
    if (rt::nn(l)->next == nullptr) {
      if (n < maxLines - 1) {
        uExtFeat::AppendBCLine(l);
      } else {
        uExtFeat::RecalcBC(rt::nn(l)->next);
      }
    }
    l = rt::nn(l)->next;
    ++n;
  }
}

void BCStratGrowthOptimized(u8 maxLines) {
  constexpr int mineralThh = 1500;
  constexpr int miningThh = 50;
  uExtFeat::BCLine* l;
  uExtFeat::BCLine* ltmp;
  u8 n;
  i16 minHap;
  i32 i;
  i32 j;
  i32 tmp;
  Bool term;
  if (uExtFeat::pv.bcRoot == nullptr) {
    return;
  }
  l = uExtFeat::pv.bcRoot;
  term = false;
  n = 0;
  while (l != nullptr && n < maxLines && !term) {
    uExtFeat::BCStratToolStructures(rt::nn(l)->p, mineralThh, miningThh, 200);
    {
      auto& w23 = (*rt::nn(rt::nn(l)->p));
      // Determine Ntax.
      w23.Ntax = 0;
      if (w23.natives > 0 && w23.Nrace != 5) {
        if (w23.natives >= uExtFeat::NPopulationLimit(rt::nn(l)->p)) {
          // Tax natives down to happy=40 if PopLimit is reached.
          minHap = 40;
        } else {
          ltmp = l;
          i = 0;
          while (ltmp != nullptr && rt::nn(rt::nn(ltmp)->p)->Ntax == 0) {
            ++i;
            ltmp = rt::nn(ltmp)->prev;
          }
          if ((i > 2 || l == uExtFeat::pv.bcRoot) || w23.Nstat > 92) {
            // Tax clans down to happy=70 every 3 turns.
            minHap = 70;
          } else {
            minHap = -1;
          }
        }
        if (minHap > 0) {
          w23.Ntax = 100;
          uExtFeat::BCStratToolTax(rt::nn(l)->p, minHap, true);
        }
      }
      // Determine Ctax.
      w23.Ctax = 0;
      if (uExtFeat::CGColGrow(l) <= 0) {
        // 4.1.80
        // Tax clans down to happy=40 if PopLimit is reached.
        minHap = 40;
      } else {
        // Tax clans down to happy=70 every 3 turns.
        ltmp = l;
        i = 0;
        while (ltmp != nullptr && rt::nn(rt::nn(ltmp)->p)->Ctax == 0) {
          ++i;
          ltmp = rt::nn(ltmp)->prev;
        }
        if ((i > 2 || l == uExtFeat::pv.bcRoot) || w23.Cstat > 92) {
          minHap = 70;
        } else {
          minHap = -1;
        }
      }
      if (minHap > 0) {
        w23.Ctax = 100;
        uExtFeat::BCStratToolTax(rt::nn(l)->p, minHap, false);
      }
    }
    if (rt::nn(l)->next == nullptr) {
      if (n < maxLines - 1) {
        uExtFeat::AppendBCLine(l);
      } else {
        uExtFeat::RecalcBC(rt::nn(l)->next);
      }
    }
    l = rt::nn(l)->next;
    ++n;
  }
}

void BCStratConstantTax(u8 maxLines) {
  constexpr int mineralThh = 1500;
  constexpr int miningThh = 50;
  uExtFeat::BCLine* l;
  uExtFeat::BCLine* ltmp;
  u8 n;
  i16 minHap;
  i32 i;
  i32 j;
  i32 tmp;
  Bool term;
  if (uExtFeat::pv.bcRoot == nullptr) {
    return;
  }
  l = uExtFeat::pv.bcRoot;
  term = false;
  n = 0;
  while (l != nullptr && n < maxLines && !term) {
    uExtFeat::BCStratToolStructures(rt::nn(l)->p, mineralThh, miningThh, 200);
    {
      auto& w24 = (*rt::nn(rt::nn(l)->p));
      // Determine Ntax.
      w24.Ntax = 0;
      if (w24.natives > 0 && w24.Nrace != 5) {
        if (w24.natives >= uExtFeat::NPopulationLimit(rt::nn(l)->p)) {
          // Tax natives down to happy=40 if PopLimit is reached.
          minHap = 40;
        } else {
          // Always tax clans down to happy=70.
          minHap = 70;
        }
        if (minHap > 0) {
          w24.Ntax = 100;
          uExtFeat::BCStratToolTax(rt::nn(l)->p, minHap, true);
        }
      }
      // Determine Ctax.
      w24.Ctax = 0;
      if (uExtFeat::CGColGrow(l) <= 0) {
        // 4.1.80
        // Tax clans down to happy=40 if PopLimit is reached.
        minHap = 40;
      } else {
        // Always tax clans down to happy=70.
        minHap = 70;
      }
      if (minHap > 0) {
        w24.Ctax = 100;
        uExtFeat::BCStratToolTax(rt::nn(l)->p, minHap, false);
      }
    }
    if (rt::nn(l)->next == nullptr) {
      if (n < maxLines - 1) {
        uExtFeat::AppendBCLine(l);
      } else {
        uExtFeat::RecalcBC(rt::nn(l)->next);
      }
    }
    l = rt::nn(l)->next;
    ++n;
  }
}

struct Borgculator_F {
  i16 i;
  i16 mx;
  i16 my;
  u16 chh;
  uExtFeat::BCLine* tmpline;
  uExtFeat::BCLine* cursor;
  i16 cursPos;
  static constexpr int CX0 = 4;
  static constexpr int CX1 = 116;
  static constexpr int CX3 = 640;
  static constexpr int CY0 = 120;
  static constexpr int CY1 = 134;
  static constexpr int lheight = 12;
  static constexpr int lines = 25;
  void SetOwner() {
    i16 x;
    i16 y;
    i16 owner;
    u16 ch;
    rt::PStr<20> s;
    if (uExtFeat::pv.bcRoot == nullptr) {
      return;
    }
    x = 144;
    y = 56;
    uScreen::Clear(x, y, x + 160, y + 7);
    owner = rt::nn(rt::nn(uExtFeat::pv.bcRoot)->p)->owner;
    do {
      uScreen::Clear(x, y, x + 160, y + 7);
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(x, y, rt::cat(rt::lit("  "), rt::sv(uVPAData::v.RaceName[owner])));
      do {
        uScreen::ArrowBlink(x, y);
      } while (!uKeyboard::KeyPressed());
      ch = uKeyboard::ReadKey();
      switch (ch) {
      case 19200: {
        --owner;
        if (owner < 1) {
          owner = 11;
        }
        break;
      }
      case 19712: {
        ++owner;
        if (owner > 11) {
          owner = 1;
        }
        break;
      }
      }
    } while (!(ch == 13 || ch == 27));
    if (ch == 13) {
      uExtFeat::BCChangeOwner(owner);
    }
    uScreen::Clear(x, y, x + 160, y + 7);
  }
  void SetStrategy() {
    i16 x;
    i16 y;
    u8 strat;
    u16 ch;
    rt::PStr<20> s;
    if (uExtFeat::pv.bcRoot == nullptr) {
      return;
    }
    x = 144;
    y = 68;
    uScreen::Clear(x, y, x + 160, y + 7);
    strat = uExtFeat::pv.bcStrat;
    do {
      uScreen::Clear(x, y, x + 160, y + 7);
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(x, y, rt::cat(rt::lit("  "), rt::sv(uExtFeat::pc.BCStrategies[strat])));
      do {
        uScreen::ArrowBlink(x, y);
      } while (!uKeyboard::KeyPressed());
      ch = uKeyboard::ReadKey();
      switch (ch) {
      case 19200: {
        --strat;
        if (strat < 1) {
          strat = 1;
        }
        break;
      }
      case 19712: {
        ++strat;
        if (strat > uExtFeat::BCStrategiesN) {
          strat = uExtFeat::BCStrategiesN;
        }
        break;
      }
      }
    } while (!(ch == 13 || ch == 27));
    if (ch == 13) {
      uExtFeat::pv.bcStrat = strat;
    }
    uScreen::Clear(x, y, x + 160, y + 7);
  }
  void SetPercent(u8 xc, i16& perc) {
    i16 x;
    i16 y;
    i16 perc0;
    u16 ch;
    rt::PStr<20> s;
    if (cursor == nullptr) {
      return;
    }
    x = CX0 + xc * 8;
    y = CY1 + lheight * cursPos;
    uScreen::Clear(x, y, x + 40, y + 7);
    perc0 = perc;
    do {
      uScreen::Clear(x, y, x + 40, y + 7);
      uptcgraph::SetColor(uptcgraph::White);
      rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(perc)), rt::lit("%")));
      uStrF::LPad(rt::as<rt::PStr<255>>(s), 5);
      uptcgraph::OutTextXY(x, CY1 + lheight * cursPos, rt::PStr<255>(rt::sv(s)));
      do {
        uScreen::ArrowBlink(x, y);
      } while (!uKeyboard::KeyPressed());
      ch = uKeyboard::ReadKey();
      switch (ch) {
      case 19200: {
        if (perc > 0) {
          if ((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0) {
            --perc;
          } else {
            perc = 0;
          }
        }
        break;
      }
      case 19712: {
        if (perc < 100) {
          if ((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0) {
            ++perc;
          } else {
            perc = 100;
          }
        }
        break;
      }
      case 29440: {
        if (perc >= 10) {
          perc -= 10;
        }
        break;
      }
      case 29696: {
        if (perc <= 90) {
          perc += 10;
        }
        break;
      }
      }
    } while (!(ch == 13 || ch == 27));
    if (ch == 27) {
      perc = perc0;
    }
    uScreen::Clear(x, y, x + 40, y + 7);
  }
  void SetValue(u8 xc, u8 l, i32 maxv, i32& v_) {
    i16 x;
    i16 y;
    i16 v0;
    u16 ch;
    rt::PStr<20> s;
    i32 k;
    if (cursor == nullptr) {
      return;
    }
    x = CX0 + xc * 8;
    y = CY1 + lheight * cursPos;
    uScreen::Clear(x, y, x + l * 8 + 8, y + 7);
    v0 = v_;
    do {
      uScreen::Clear(x, y, x + l * 8 + 8, y + 7);
      uptcgraph::SetColor(uptcgraph::White);
      rt::sassign(s, rt::cat(rt::lit("  "), rt::sv(uStrF::NStr0(v_))));
      uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::sv(s)));
      // SetColor(Yellow); Line(x,y+7,x+47,y+7);
      do {
        uScreen::ArrowBlink(x, y);
      } while (!uKeyboard::KeyPressed());
      // SetColor(Black); Line(x,y+7,x+47,y+7);
      ch = uKeyboard::ReadKey();
      switch (ch) {
      case 19200: {
        if ((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0) {
          if (v_ > 0) {
            --v_;
          } else {
            v_ = 0;
          }
        }
        break;
      }
      case 19712: {
        if ((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0) {
          if (v_ < maxv) {
            ++v_;
          } else {
            v_ = maxv;
          }
        }
        break;
      }
      case 29440: {
        if (v_ > 10) {
          v_ -= 10;
        }
        break;
      }
      case 29696: {
        if (v_ < (i64)maxv - 10) {
          v_ += 10;
        }
        break;
      }
      case 39680: {
        if (v_ > 100) {
          v_ -= 100;
        }
        break;
      }
      case 40192: {
        if (v_ < (i64)maxv - 100) {
          v_ += 100;
        }
        break;
      }
      case 48 ... 57: {
        uScreen::c.GetStr1stKey = ch;
        rt::sassign(s, rt::sv(uScreen::GetStr(x + 16, y, 6)));
        if (uScreen::v.GetStrKey == 13) {
          v_ = uAuxF::MinL(maxv, uAuxF::MaxL(uStrF::Value(s), 0));
        }
        break;
      }
      }
    } while (!(ch == 13 || ch == 27));
    if (ch == 27) {
      v_ = v0;
    }
    uScreen::Clear(x, y, x + l * 8 + 8, y + 7);
  }
  void SetIntValue(u8 xc, u8 l, i16 maxv, i16& v_) {
    i32 v0;
    v0 = v_;
    SetValue(xc, l, maxv, v0);
    if (v0 > maxv) {
      v_ = maxv;
    } else {
      v_ = v0;
    }
  }
  void Clr() {
    i16 yy;
    yy = 434;
    uScreen::Clear(2, 132, 642, yy + 1);
  }
  void DrawFirst() {
    uptcgraph::ClearDevice();
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(276, 0, rt::PStr<255>(rt::lit("BORGCULATOR")));
    uptcgraph::Line(276, 9, 364, 9);
    if (uExtFeat::pv.bcRoot != nullptr) {
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::OutTextXY(0, 32, rt::cat(rt::lit(" Planet          :  "), rt::sv((*rt::nn(uVPAData::v.PlanName))[rt::nn(uExtFeat::pv.bcRoot)->pid])));
      uptcgraph::OutTextXY(0, 44, rt::cat(rt::lit(" Number          :  "), rt::sv(uStrF::NStr0(rt::nn(uExtFeat::pv.bcRoot)->pid))));
      uptcgraph::OutTextXY(0, 56, rt::cat(rt::lit(" Owner           :  "), rt::sv(uVPAData::v.RaceName[rt::nn(rt::nn(uExtFeat::pv.bcRoot)->p)->owner])));
      uptcgraph::OutTextXY(0, 68, rt::cat(rt::lit(" Preset Strategy :  "), rt::sv(uExtFeat::pc.BCStrategies[uExtFeat::pv.bcStrat])));
    }
    uptcgraph::OutTextXY(400, 32, rt::PStr<255>(rt::lit("R     - Report to File")));
    uptcgraph::OutTextXY(400, 40, rt::PStr<255>(rt::lit("<SPC> - Import locked Planet")));
    uptcgraph::OutTextXY(400, 48, rt::PStr<255>(rt::lit("Del   - Remove last line")));
    uptcgraph::OutTextXY(400, 56, rt::PStr<255>(rt::lit("Alt-C - Reset Borgculator")));
    uptcgraph::OutTextXY(400, 64, rt::PStr<255>(rt::lit("F1    - Help")));
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(CX0, CY0, rt::PStr<255>(rt::lit("Trn Temp NatClan Hap. Tax  Funds  Mine Fact Def  Suppl ColClan Hap. Tax  Income")));
    uptcgraph::Line(CX0, 118, 639, 118);
    uptcgraph::Line(CX0, 129, 639, 129);
    uptcgraph::Line(CX0, 436, 639, 436);
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(8, 56, rt::PStr<255>(rt::lit("O")));
    uptcgraph::OutTextXY(112, 68, rt::PStr<255>(rt::lit("g")));
    uptcgraph::OutTextXY(44, CY0, rt::PStr<255>(rt::lit("e")));
    uptcgraph::OutTextXY(76, CY0, rt::PStr<255>(rt::lit("N")));
    uptcgraph::OutTextXY(140, CY0, rt::PStr<255>(rt::lit("H")));
    uptcgraph::OutTextXY(180, CY0, rt::PStr<255>(rt::lit("T")));
    uptcgraph::OutTextXY(228, CY0, rt::PStr<255>(rt::lit("u")));
    uptcgraph::OutTextXY(276, CY0, rt::PStr<255>(rt::lit("M")));
    uptcgraph::OutTextXY(324, CY0, rt::PStr<255>(rt::lit("a")));
    uptcgraph::OutTextXY(356, CY0, rt::PStr<255>(rt::lit("D")));
    uptcgraph::OutTextXY(396, CY0, rt::PStr<255>(rt::lit("S")));
    uptcgraph::OutTextXY(444, CY0, rt::PStr<255>(rt::lit("C")));
    uptcgraph::OutTextXY(524, CY0, rt::PStr<255>(rt::lit("p")));
    uptcgraph::OutTextXY(564, CY0, rt::PStr<255>(rt::lit("x")));
  }
  void DrawBCLines() {
    uExtFeat::BCLine* l;
    u8 i;
    u8 j;
    rt::PStr<20> s;
    Clr();
    l = uExtFeat::pv.bcRoot;
    i = 0;
    while (l != nullptr) {
      uptcgraph::SetColor(uptcgraph::LightGray);
      if (rt::nn(l)->p == nullptr) {
        continue;
      }
      {
        auto& w25 = (*rt::nn(l));
        rt::sassign(s, rt::sv(uStrF::NStr0(w25.turn)));
        uStrF::LPad(rt::as<rt::PStr<255>>(s), 3);
        uptcgraph::OutTextXY(CX0, CY1 + i * lheight, rt::PStr<255>(rt::sv(s)));
        rt::sassign(s, rt::sv(uStrF::NStr0(100 - rt::nn(w25.p)->climate)));
        uStrF::LPad(rt::as<rt::PStr<255>>(s), 5);
        uptcgraph::OutTextXY(28, CY1 + i * lheight, rt::PStr<255>(rt::sv(s)));
        rt::sassign(s, rt::sv(uStrF::NStr0(rt::nn(w25.p)->natives)));
        uStrF::LPad(rt::as<rt::PStr<255>>(s), 8);
        uptcgraph::OutTextXY(68, CY1 + i * lheight, rt::PStr<255>(rt::sv(s)));
        rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(rt::nn(w25.p)->Nstat)), rt::lit("%")));
        uStrF::LPad(rt::as<rt::PStr<255>>(s), 5);
        uptcgraph::OutTextXY(132, CY1 + i * lheight, rt::PStr<255>(rt::sv(s)));
        rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(rt::nn(w25.p)->Ntax)), rt::lit("%")));
        uStrF::LPad(rt::as<rt::PStr<255>>(s), 5);
        uptcgraph::OutTextXY(172, CY1 + i * lheight, rt::PStr<255>(rt::sv(s)));
        // funds
        rt::sassign(s, rt::sv(uStrF::NStr0(rt::nn(w25.p)->funds)));
        uStrF::LPad(rt::as<rt::PStr<255>>(s), 7);
        uptcgraph::OutTextXY(212, CY1 + i * lheight, rt::PStr<255>(rt::sv(s)));
        rt::sassign(s, rt::sv(uStrF::NStr0(rt::nn(w25.p)->mines)));
        uStrF::LPad(rt::as<rt::PStr<255>>(s), 5);
        uptcgraph::OutTextXY(268, CY1 + i * lheight, rt::PStr<255>(rt::sv(s)));
        rt::sassign(s, rt::sv(uStrF::NStr0(rt::nn(w25.p)->factories)));
        uStrF::LPad(rt::as<rt::PStr<255>>(s), 5);
        uptcgraph::OutTextXY(308, CY1 + i * lheight, rt::PStr<255>(rt::sv(s)));
        rt::sassign(s, rt::sv(uStrF::NStr0(rt::nn(w25.p)->defense)));
        uStrF::LPad(rt::as<rt::PStr<255>>(s), 5);
        uptcgraph::OutTextXY(348, CY1 + i * lheight, rt::PStr<255>(rt::sv(s)));
        rt::sassign(s, rt::sv(uStrF::NStr0(rt::nn(w25.p)->supplies)));
        uStrF::LPad(rt::as<rt::PStr<255>>(s), 6);
        uptcgraph::OutTextXY(388, CY1 + i * lheight, rt::PStr<255>(rt::sv(s)));
        rt::sassign(s, rt::sv(uStrF::NStr0(rt::nn(w25.p)->colonists)));
        uStrF::LPad(rt::as<rt::PStr<255>>(s), 8);
        uptcgraph::OutTextXY(436, CY1 + i * lheight, rt::PStr<255>(rt::sv(s)));
        rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(rt::nn(w25.p)->Cstat)), rt::lit("%")));
        uStrF::LPad(rt::as<rt::PStr<255>>(s), 5);
        uptcgraph::OutTextXY(500, CY1 + i * lheight, rt::PStr<255>(rt::sv(s)));
        rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(rt::nn(w25.p)->Ctax)), rt::lit("%")));
        uStrF::LPad(rt::as<rt::PStr<255>>(s), 5);
        uptcgraph::OutTextXY(540, CY1 + i * lheight, rt::PStr<255>(rt::sv(s)));
        if (rt::nn(l)->prev != nullptr) {
          rt::sassign(s, rt::sv(uStrF::NStr0((i64)rt::nn(w25.p)->funds - rt::nn(rt::nn(rt::nn(l)->prev)->p)->funds)));
          uStrF::LPad(rt::as<rt::PStr<255>>(s), 7);
          uptcgraph::OutTextXY(580, CY1 + i * lheight, rt::PStr<255>(rt::sv(s)));
        }
      }
      if (l == cursor) {
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::Line(2, CY1 + i * lheight - 2, 2, CY1 + i * lheight + 9);
        uptcgraph::Line(638, CY1 + i * lheight - 2, 638, CY1 + i * lheight + 9);
        uptcgraph::Line(2, CY1 + i * lheight - 2, 638, CY1 + i * lheight - 2);
        uptcgraph::Line(2, CY1 + i * lheight + 9, 638, CY1 + i * lheight + 9);
      }
      ++i;
      l = rt::nn(l)->next;
    }
  }
  void run() {
    if (uVPAData::c.lock == 0 || rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[uVPAData::c.lock & uVPAData::LockLo] == nullptr) {
      return;
    }
    uScreen::MouseOff();
    uMouse::c.MouseDisabled = true;
    mx = uMouse::v.MouseX;
    my = uMouse::v.MouseY;
    if (uExtFeat::pv.bcRoot == nullptr) {
      uExtFeat::InitBC();
      uExtFeat::BCAcceptPln();
    }
    cursor = uExtFeat::pv.bcRoot;
    cursPos = 0;
    DrawFirst();
    chh = 27;
    do {
      DrawBCLines();
      chh = uKeyboard::ReadKey();
      switch (chh) {
      // f1
      case 15104: {
        uptcgraph::ClearDevice();
        uScreen::c.helpscr = 12;
        uScreen::Help();
        DrawFirst();
        break;
      }
      case 32: {
        if (uVPAData::c.ltype == uVPAData::LockP) {
          uExtFeat::BCAcceptPln();
          DrawFirst();
        }
        break;
      }
      // ~c
      case 11776: {
        uExtFeat::DisposeBC();
        uExtFeat::InitBC();
        uExtFeat::BCAcceptPln();
        cursor = uExtFeat::pv.bcRoot;
        cursPos = 0;
        DrawFirst();
        break;
      }
      // up
      case 18432: {
        if (cursor != uExtFeat::pv.bcRoot) {
          cursor = rt::nn(cursor)->prev;
          --cursPos;
        }
        break;
      }
      // down
      case 20480: {
        if (rt::nn(cursor)->turn - rt::nn(uExtFeat::pv.bcRoot)->turn < 24) {
          if (rt::nn(cursor)->next != nullptr) {
            cursor = rt::nn(cursor)->next;
            ++cursPos;
          } else {
            uExtFeat::AppendBCLine(cursor);
            if (rt::nn(cursor)->next != nullptr) {
              cursor = rt::nn(cursor)->next;
              ++cursPos;
            }
          }
        }
        break;
      }
      // del
      case 21248: {
        if (rt::nn(uExtFeat::pv.bcRoot)->next != nullptr) {
          tmpline = uExtFeat::GetLastBCLine();
          if (cursor == tmpline) {
            cursor = rt::nn(cursor)->prev;
            --cursPos;
          }
          rt::nn(rt::nn(tmpline)->prev)->next = nullptr;
          rt::freemem((void*)tmpline);
        }
        break;
      }
      case 101: {
        i = 100 - rt::nn(rt::nn(cursor)->p)->climate;
        SetIntValue(3, 5, 100, i);
        rt::nn(rt::nn(cursor)->p)->climate = 100 - i;
        uExtFeat::RecalcBC(rt::nn(cursor)->next);
        break;
      }
      case 111: {
        SetOwner();
        DrawFirst();
        break;
      }
      case 103: {
        i = uExtFeat::pv.bcStrat;
        SetStrategy();
        if (i != uExtFeat::pv.bcStrat) {
          switch (uExtFeat::pv.bcStrat) {
          case 2: {
            uExtFeat::BCStratBorgGrowthOptimized(lines);
            break;
          }
          case 3: {
            uExtFeat::BCStratBorgConstantTax(lines);
            break;
          }
          case 4: {
            uExtFeat::BCStratGrowthOptimized(lines);
            break;
          }
          case 5: {
            uExtFeat::BCStratConstantTax(lines);
            break;
          }
          }
        }
        DrawFirst();
        break;
      }
      case 110: {
        SetValue(8, 8, 160000, rt::nn(rt::nn(cursor)->p)->natives);
        uExtFeat::RecalcBC(rt::nn(cursor)->next);
        break;
      }
      case 104: {
        SetPercent(16, rt::nn(rt::nn(cursor)->p)->Nstat);
        uExtFeat::RecalcBC(rt::nn(cursor)->next);
        break;
      }
      case 116: {
        SetPercent(21, rt::nn(rt::nn(cursor)->p)->Ntax);
        uExtFeat::RecalcBC(rt::nn(cursor)->next);
        break;
      }
      case 117: {
        SetValue(26, 7, 99999, rt::nn(rt::nn(cursor)->p)->funds);
        uExtFeat::RecalcBC(rt::nn(cursor)->next);
        break;
      }
      case 109: {
        i = rt::nn(rt::nn(cursor)->p)->mines;
        SetIntValue(33, 5, 9999, rt::nn(rt::nn(cursor)->p)->mines);
        if (rt::nn(rt::nn(cursor)->p)->mines > uVPAData::MaxPlanetStruct(rt::nn(cursor)->p, 200)) {
          rt::nn(rt::nn(cursor)->p)->mines = uVPAData::MaxPlanetStruct(rt::nn(cursor)->p, 200);
        }
        rt::nn(rt::nn(cursor)->p)->funds = (i64)rt::nn(rt::nn(cursor)->p)->funds - (rt::nn(rt::nn(cursor)->p)->mines - i) * 4;
        rt::nn(rt::nn(cursor)->p)->supplies = (i64)rt::nn(rt::nn(cursor)->p)->supplies - (rt::nn(rt::nn(cursor)->p)->mines - i);
        uExtFeat::RecalcBC(rt::nn(cursor)->next);
        break;
      }
      case 97: {
        i = rt::nn(rt::nn(cursor)->p)->factories;
        SetIntValue(38, 5, 9999, rt::nn(rt::nn(cursor)->p)->factories);
        if (rt::nn(rt::nn(cursor)->p)->factories > uVPAData::MaxPlanetStruct(rt::nn(cursor)->p, 100)) {
          rt::nn(rt::nn(cursor)->p)->factories = uVPAData::MaxPlanetStruct(rt::nn(cursor)->p, 100);
        }
        rt::nn(rt::nn(cursor)->p)->funds = (i64)rt::nn(rt::nn(cursor)->p)->funds - (rt::nn(rt::nn(cursor)->p)->factories - i) * 3;
        rt::nn(rt::nn(cursor)->p)->supplies = (i64)rt::nn(rt::nn(cursor)->p)->supplies - (rt::nn(rt::nn(cursor)->p)->factories - i);
        uExtFeat::RecalcBC(rt::nn(cursor)->next);
        break;
      }
      case 100: {
        i = rt::nn(rt::nn(cursor)->p)->defense;
        SetIntValue(43, 5, 9999, rt::nn(rt::nn(cursor)->p)->defense);
        if (rt::nn(rt::nn(cursor)->p)->defense > uVPAData::MaxPlanetStruct(rt::nn(cursor)->p, 50)) {
          rt::nn(rt::nn(cursor)->p)->defense = uVPAData::MaxPlanetStruct(rt::nn(cursor)->p, 50);
        }
        rt::nn(rt::nn(cursor)->p)->funds = (i64)rt::nn(rt::nn(cursor)->p)->funds - (rt::nn(rt::nn(cursor)->p)->defense - i) * 10;
        rt::nn(rt::nn(cursor)->p)->supplies = (i64)rt::nn(rt::nn(cursor)->p)->supplies - (rt::nn(rt::nn(cursor)->p)->defense - i);
        uExtFeat::RecalcBC(rt::nn(cursor)->next);
        break;
      }
      case 115: {
        SetValue(48, 6, 99999, rt::nn(rt::nn(cursor)->p)->supplies);
        uExtFeat::RecalcBC(rt::nn(cursor)->next);
        break;
      }
      case 99: {
        SetValue(54, 8, 100000, rt::nn(rt::nn(cursor)->p)->colonists);
        uExtFeat::RecalcBC(rt::nn(cursor)->next);
        break;
      }
      case 112: {
        SetPercent(62, rt::nn(rt::nn(cursor)->p)->Cstat);
        uExtFeat::RecalcBC(rt::nn(cursor)->next);
        break;
      }
      case 120: {
        SetPercent(67, rt::nn(rt::nn(cursor)->p)->Ctax);
        uExtFeat::RecalcBC(rt::nn(cursor)->next);
        break;
      }
      case 114: {
        uExtFeat::BCFile();
        break;
      }
      }
    } while (!(chh == 27));
    // free memory
    // DisposeBC;
    uScreen::c.helpscr = 0;
    uScreen::DrawRightScreen();
    uScreen::MoveMouseTo(mx, my);
    uMouse::c.MouseDisabled = false;
    uScreen::MouseOn();
    uScreen::ResetMouse();
    if (uVPAData::c.lock != 0) {
      uVPAData::c.force = uVPAData::c.lock;
      uScreen::c.ForceKey = 13;
    }
    // ch:=2;
    // redraw map
    uVPA2::DrawMap(true);
  }
};
void Borgculator() {
  uVPAData::CloneKeep keep;
  Borgculator_F f_{};
  f_.run();
}

// *****************************************************************************
// ** item notes **
void ClearNote(uExtFeat::Note* n) {
  i16 i;
  if (n == nullptr) {
    return;
  }
  for (rt::Up f31(i, 1, uExtFeat::NoteLines); f31.go; f31.next()) {
    rt::nn(n)->text[i].len = 0;
  }
  rt::nn(n)->lines = uExtFeat::NoteLines;
}

void CopyNote(uExtFeat::Note n1, uExtFeat::Note& n2) {
  i16 i;
  for (rt::Up f32(i, 1, uExtFeat::NoteLines); f32.go; f32.next()) {
    rt::sassign(n2.text[i], rt::sv(n1.text[i]));
  }
  n2.lines = n1.lines;
  n2.item = n1.item;
}

uExtFeat::Note* CreateNote(i16 item) {
  uExtFeat::Note* note;
  uExtFeat::Note* CreateNote_r;
  rt::new_(note);
  uExtFeat::ClearNote(note);
  rt::nn(note)->next = nullptr;
  rt::nn(note)->item = item;
  CreateNote_r = note;
  return CreateNote_r;
}

uExtFeat::ItemNotes* GetItemNotesRoot() {
  uExtFeat::ItemNotes* GetItemNotesRoot_r;
  if (uExtFeat::pv.itemNotesRoot == nullptr) {
    rt::new_(uExtFeat::pv.itemNotesRoot);
    rt::nn(uExtFeat::pv.itemNotesRoot)->turn = uVPAData::v.turn;
    rt::nn(uExtFeat::pv.itemNotesRoot)->root = nullptr;
    rt::nn(uExtFeat::pv.itemNotesRoot)->next = nullptr;
    rt::nn(uExtFeat::pv.itemNotesRoot)->prev = nullptr;
    uExtFeat::pc.NoteDataChg = uAuxF::Yes;
  }
  GetItemNotesRoot_r = uExtFeat::pv.itemNotesRoot;
  return GetItemNotesRoot_r;
}

void DisposeNotes() {
  uExtFeat::Note* note;
  uExtFeat::Note* tmpNote;
  uExtFeat::ItemNotes* itemNotes;
  uExtFeat::ItemNotes* tmpItemNotes;
  itemNotes = uExtFeat::GetItemNotesRoot();
  while (itemNotes != nullptr) {
    note = rt::nn(itemNotes)->root;
    while (note != nullptr) {
      tmpNote = rt::nn(note)->next;
      rt::freemem((void*)note);
      note = tmpNote;
    }
    tmpItemNotes = rt::nn(itemNotes)->next;
    rt::freemem((void*)itemNotes);
    itemNotes = tmpItemNotes;
  }
}

uExtFeat::ItemNotes* GetItemNotes(i16 turn) {
  uExtFeat::ItemNotes* itemNotes;
  uExtFeat::ItemNotes* tmp;
  uExtFeat::ItemNotes* GetItemNotes_r;
  itemNotes = uExtFeat::GetItemNotesRoot();
  while (rt::nn(itemNotes)->next != nullptr && rt::nn(rt::nn(itemNotes)->next)->turn <= turn) {
    itemNotes = rt::nn(itemNotes)->next;
  }
  if (rt::nn(itemNotes)->turn != turn) {
    tmp = itemNotes;
    rt::new_(itemNotes);
    rt::nn(itemNotes)->turn = turn;
    rt::nn(itemNotes)->root = nullptr;
    if (rt::nn(tmp)->turn < turn) {
      rt::nn(itemNotes)->next = rt::nn(tmp)->next;
      rt::nn(itemNotes)->prev = tmp;
      rt::nn(tmp)->next = itemNotes;
    } else {
      rt::nn(itemNotes)->prev = rt::nn(tmp)->prev;
      rt::nn(itemNotes)->next = tmp;
      rt::nn(tmp)->prev = itemNotes;
    }
  }
  GetItemNotes_r = itemNotes;
  return GetItemNotes_r;
}

uExtFeat::Note* GetNote(i16 item, i16 turn) {
  uExtFeat::ItemNotes* itemNotes;
  uExtFeat::Note* note;
  uExtFeat::Note* GetNote_r;
  itemNotes = uExtFeat::GetItemNotes(turn);
  note = nullptr;
  while (itemNotes != nullptr && note == nullptr) {
    note = rt::nn(itemNotes)->root;
    while (note != nullptr && rt::nn(note)->item != item) {
      note = rt::nn(note)->next;
    }
    itemNotes = rt::nn(itemNotes)->prev;
  }
  GetNote_r = note;
  return GetNote_r;
}

void SetNote(uExtFeat::Note* note, i16 turn) {
  uExtFeat::ItemNotes* itemNotes;
  uExtFeat::Note* tmp;
  itemNotes = uExtFeat::GetItemNotes(turn);
  tmp = rt::nn(itemNotes)->root;
  if (tmp == nullptr) {
    rt::nn(itemNotes)->root = note;
  } else if (rt::nn(tmp)->item == rt::nn(note)->item) {
    rt::nn(itemNotes)->root = note;
    rt::nn(note)->next = rt::nn(tmp)->next;
  } else {
    while (rt::nn(tmp)->next != nullptr && rt::nn(rt::nn(tmp)->next)->item != rt::nn(note)->item) {
      tmp = rt::nn(tmp)->next;
    }
    if (rt::nn(tmp)->next != nullptr) {
      rt::nn(note)->next = rt::nn(rt::nn(tmp)->next)->next;
      rt::freemem((void*)rt::nn(tmp)->next);
    }
    rt::nn(tmp)->next = note;
  }
  uExtFeat::pc.NoteDataChg = uAuxF::Yes;
}

void SaveNotes() {
  rt::File g;
  uExtFeat::Note* note;
  uExtFeat::ItemNotes* itemNotes;
  i16 c_;
  uExtFeat::Note nbuf;
  uExtFeat::ItemNotes ibuf;
  itemNotes = uExtFeat::GetItemNotesRoot();
  if (itemNotes == nullptr) {
    return;
  }
  if (uExtFeat::PtrFileDamaged(rt::cat(rt::lit("VPA64NOT"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT")), uAuxF::Yes)) {
    // 4.1.80: never write over it silently
    while (itemNotes != nullptr && rt::nn(itemNotes)->root == nullptr) {
      itemNotes = rt::nn(itemNotes)->next;
    }
    if (itemNotes == nullptr) {
      return;
    }
    // nothing to save
    if (!uExtFeat::KeepDamaged(rt::cat(rt::lit("VPA64NOT"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT")), uAuxF::Yes)) {
      return;
    }
    itemNotes = uExtFeat::GetItemNotesRoot();
  }
  uVPAData::OpenW(g, rt::PStr<24>(rt::cat(rt::lit("VPA64NOT"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::Yes);
  while (itemNotes != nullptr) {
    // count
    c_ = 0;
    note = rt::nn(itemNotes)->root;
    while (note != nullptr) {
      c_ = c_ + 1;
      note = rt::nn(note)->next;
    }
    if (c_ > 0) {
      // save
      ibuf = (*rt::nn(itemNotes));
      ibuf.prev = nullptr;
      ibuf.next = nullptr;
      ibuf.root = nullptr;
      // 4.1.80: no pointers in the file
      rt::blockwrite(g, &ibuf, (int)sizeof(uExtFeat::ItemNotes));
      rt::blockwrite(g, &c_, 2);
      note = rt::nn(itemNotes)->root;
      while (note != nullptr) {
        nbuf = (*rt::nn(note));
        nbuf.next = nullptr;
        // 4.1.80
        rt::blockwrite(g, &nbuf, (int)sizeof(uExtFeat::Note));
        note = rt::nn(note)->next;
      }
    }
    itemNotes = rt::nn(itemNotes)->next;
  }
  uExtFeat::pc.NoteDataChg = uAuxF::No;
  uVPAData::CloseData(g);
}

void LoadNotes() {
  rt::File g;
  uExtFeat::Note* note;
  uExtFeat::Note* lastNote;
  uExtFeat::ItemNotes* itemNotes;
  uExtFeat::ItemNotes* lastItemNotes;
  i16 c_;
  i16 i;
  i32 w;
  lastItemNotes = nullptr;
  if (uVPAData::OpenData(g, rt::PStr<24>(rt::cat(rt::lit("VPA64NOT"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::No)) {
    w = uExtFeat::PtrWidth(g, uAuxF::Yes);
    if (w == 0) {
      // 4.1.80: was an endless loop
      uVPAData::CloseData(g);
      uExtFeat::InitWarning(rt::cat(rt::lit("Notes file VPA64NOT"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT is damaged: not read, left as it is")));
      return;
    }
    uExtFeat::DisposeNotes();
    while (!rt::eof(g)) {
      rt::new_(itemNotes);
      rt::seek(g, rt::filepos(g) + 2 * (i64)w);
      // 4.1.80: the pointers are skipped
      rt::blockread(g, &rt::nn(itemNotes)->turn, 2);
      rt::seek(g, rt::filepos(g) + w);
      rt::nn(itemNotes)->prev = nullptr;
      rt::nn(itemNotes)->next = nullptr;
      rt::nn(itemNotes)->root = nullptr;
      rt::blockread(g, &c_, 2);
      lastNote = nullptr;
      for (rt::Up f33(i, 1, c_); f33.go; f33.next()) {
        rt::new_(note);
        rt::seek(g, rt::filepos(g) + w);
        rt::blockread(g, &rt::nn(note)->item, uExtFeat::NoteBody);
        // 4.1.80
        rt::nn(note)->next = nullptr;
        if (lastNote == nullptr) {
          rt::nn(itemNotes)->root = note;
        } else {
          rt::nn(lastNote)->next = note;
        }
        lastNote = note;
      }
      if (lastItemNotes == nullptr) {
        uExtFeat::pv.itemNotesRoot = itemNotes;
      } else {
        rt::nn(lastItemNotes)->next = itemNotes;
        rt::nn(itemNotes)->prev = lastItemNotes;
      }
      lastItemNotes = itemNotes;
    }
    uExtFeat::pc.NoteDataChg = uAuxF::No;
    uVPAData::CloseData(g);
  }
}

Bool HasNote(i16 item) {
  i16 i;
  i16 j;
  uExtFeat::Note* note;
  Bool HasNote_r;
  HasNote_r = false;
  note = uExtFeat::GetNote(item, uVPAData::v.turn);
  if (note != nullptr && rt::nn(note)->lines > 0) {
    for (rt::Up f34(i, 1, rt::nn(note)->lines); f34.go; f34.next()) {
      for (rt::Up f35(j, 1, rt::nn(note)->text[i].len); f35.go; f35.next()) {
        if (rt::nn(note)->text[i][j] != ' ') {
          HasNote_r = true;
          return HasNote_r;
        }
      }
    }
  }
  return HasNote_r;
}

// 1.0.36: the notes of the AI stand at the bottom of a note under a line of their own.  They belong to one turn: later turns
// see the note without them.  Own lines are never touched.
static constexpr rt::SV AiLine = rt::lit("------ AI ------");
static i16 AiStart(const uExtFeat::Note* n) {
  for (i16 i = 1; n != nullptr && i <= n->lines && i <= uExtFeat::NoteLines; i++) {
    if (rt::cmp(rt::sv(n->text[i]), AiLine) == 0) {
      return i;
    }
  }
  return 0;
}
static uExtFeat::Note* OwnPart(i16 item) {                 // a new note with the own lines
  const uExtFeat::Note* o = uExtFeat::GetNote(item, uVPAData::c.today);
  uExtFeat::Note* n = uExtFeat::CreateNote(item);
  const i16 a = AiStart(o);
  for (i16 i = 1; o != nullptr && i <= o->lines && i <= uExtFeat::NoteLines && (a == 0 || i < a); i++) {
    rt::sassign(n->text[i], rt::sv(o->text[i]));
  }
  return n;
}
void DropAiNotes() {
  for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
    for (const i16 item : {(i16)(k | uVPAData::LockS), (i16)(k | uVPAData::LockP)}) {
      if ((item == (i16)(k | uVPAData::LockS) || k <= uVPAData::NUM_PLANETS) && AiStart(uExtFeat::GetNote(item, uVPAData::c.today)) != 0) {
        uExtFeat::SetNote(OwnPart(item), uVPAData::c.today);
      }
    }
  }
}
void SetAiNote(i16 item, const std::string& text) {
  std::vector<std::string> l;
  std::string cur;
  for (size_t i = 0; i < text.size();) {
    size_t e = text.find(' ', i);
    e = e == std::string::npos ? text.size() : e;
    std::string w = text.substr(i, e - i);
    i = e + 1;
    while (!w.empty()) {
      if (cur.size() + (cur.empty() ? 0 : 1) + w.size() <= (size_t)uExtFeat::NoteCols) {
        cur += (cur.empty() ? "" : " ") + w;
        w.clear();
      } else if (cur.empty()) {
        l.push_back(w.substr(0, uExtFeat::NoteCols));
        w = w.substr(uExtFeat::NoteCols);
      } else {
        l.push_back(cur);
        cur.clear();
      }
    }
  }
  if (!cur.empty()) {
    l.push_back(cur);
  }
  uExtFeat::Note* n = OwnPart(item);
  i16 own = uExtFeat::NoteLines;
  while (own > 0 && uStrF::RLen(rt::PStr<255>(rt::sv(n->text[own]))) == 0) {
    --own;
  }
  const i16 room = uExtFeat::NoteLines - own - 1;
  if (room < 1 || l.empty()) {
    rt::freemem((void*)n);
    return;
  }
  if ((i16)l.size() > room) {
    l.resize(room);
    l.back() = l.back().substr(0, uExtFeat::NoteCols - 2) + "..";
  }
  i16 y = uExtFeat::NoteLines - (i16)l.size();
  rt::sassign(n->text[y], AiLine);
  for (const std::string& s : l) {
    const std::string r = std::string(uExtFeat::NoteCols - s.size(), ' ') + s;
    rt::sassign(n->text[++y], rt::SV(r.data(), (i32)r.size()));
  }
  uExtFeat::SetNote(n, uVPAData::c.today);
}

void DrawNoteIcon(i16 x, i16 y, u8 c_) {
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
  uptcgraph::SetWriteMode(uptcgraph::NormalPut);
  uptcgraph::SetColor(c_);
  uptcgraph::Line(x, y, x + 6, y);
  uptcgraph::Line(x, y, x, y + 7);
  uptcgraph::Line(x + 6, y + 7, x, y + 7);
  uptcgraph::Line(x + 6, y + 7, x + 6, y);
  uptcgraph::Line(x + 2, y + 2, x + 4, y + 2);
  uptcgraph::Line(x + 2, y + 4, x + 4, y + 4);
}

void DrawNoteScreen() {
  uScreen::Clear(uScreen::MX0, 114, uScreen::SRX, 479);
  uExtFeat::DrawCredits();
  uptcgraph::SetColor(uptcgraph::DarkGray);
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
  uptcgraph::Rectangle(uScreen::MX0 + 4, 116, uScreen::MX0 + 139, 323);
}

void ClearKeyArea() {
  uScreen::Clear(uScreen::MX0 + 8, uExtFeat::NoteKeyY, uScreen::MX0 + 135, 355);
}

void ClearNoteArea() {
  uScreen::Clear(uScreen::MX0 + 8, 120, uScreen::MX0 + 135, 319);
  uExtFeat::ClearKeyArea();
}

void WriteLine(u8 y, rt::PStr<40> s) {
  u16 sx;
  u16 sy;
  sx = uScreen::MX0 + 8;                                   // 1.0.36: was 504, beside the frame on a wide screen
  sy = (uExtFeat::NoteY + y - 1) * uExtFeat::NoteLineHeight;
  uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Black);
  uptcgraph::Bar(sx, sy, sx + 128 - 1, sy + uExtFeat::NoteLineHeight - 1);
  uptcgraph::SetColor(uptcgraph::LightGray);
  uptcgraph::OutTextXY(sx, sy, rt::PStr<255>(rt::sv(s)));
}

Bool AskYN(Char ykey, Char nkey) {
  u16 ynkey;
  Bool AskYN_r;
  do {
    ynkey = uKeyboard::ReadKey();
  } while (!rt::in(ynkey, {{13,13}, {27,27}, {(u8)ykey,(u8)ykey}, {(u8)nkey,(u8)nkey}}));
  AskYN_r = rt::in(ynkey, {{13,13}, {(u8)ykey,(u8)ykey}});
  return AskYN_r;
}

struct EditNote_F {
  uExtFeat::Note* note;
  i16 i;
  u8 x;
  u8 y;
  u8 x1;
  u8 y1;
  Bool cur;
  i32 t0;
  u16 ch;
  Char c_;
  i16 msize;
  Bool EditNote_r;
  void DrawCursor() {
    if (uVPAData::SimBlock()) {
      EditNote_r = uAuxF::No;
      return;
    }
    // 4.1.48
    uptcgraph::SetWriteMode(uptcgraph::XORPut);
    uptcgraph::SetColor(uScreen::c.cMsg);
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::Rectangle(uScreen::MX0 + x * 8, (uExtFeat::NoteY + y) * uExtFeat::NoteLineHeight - 2, uScreen::MX0 + x * 8 + 7, (uExtFeat::NoteY + y) * uExtFeat::NoteLineHeight - 1);
    uptcgraph::SetWriteMode(uptcgraph::NormalPut);
    cur = !cur;
  }
  void WrLine(u8 y) {
    uExtFeat::WriteLine(y, rt::PStr<40>(rt::sv(rt::nn(note)->text[y])));
  }
  void CutLine() {
    u8 i;
    if (y < uExtFeat::NoteLines) {
      {
        auto& w26 = (*rt::nn(note));
        for (rt::Down f36(i, uExtFeat::NoteLines, y + 2); f36.go; f36.next()) {
          rt::sassign(w26.text[i], rt::sv(w26.text[i - 1]));
          WrLine(i);
        }
        rt::sassign(w26.text[y + 1], rt::sv(rt::copy(rt::sv(w26.text[y]), x, uExtFeat::NoteCols)));
        uStrF::LTrim(rt::as<rt::PStr<255>>(w26.text[y + 1]));
        uStrF::RPad(rt::as<rt::PStr<255>>(w26.text[y + 1]), uExtFeat::NoteCols);
        w26.text[y][0] = (Char)(x - 1);
        uStrF::RPad(rt::as<rt::PStr<255>>(w26.text[y]), uExtFeat::NoteCols);
        WrLine(y);
        ++y;
        x = 1;
      }
    }
  }
  void DeleteLine() {
    u8 i;
    {
      auto& w27 = (*rt::nn(note));
      for (rt::Up f37(i, y, uExtFeat::NoteLines); f37.go; f37.next()) {
        rt::sassign(w27.text[i], rt::sv(w27.text[i + 1]));
      }
      w27.text[uExtFeat::NoteLines][0] = 0x00;
      uStrF::RPad(rt::as<rt::PStr<255>>(w27.text[uExtFeat::NoteLines]), uExtFeat::NoteCols);
    }
    for (rt::Up f38(i, y, uExtFeat::NoteLines); f38.go; f38.next()) {
      WrLine(i);
    }
  }
  Bool run() {
    if (note == nullptr) {
      EditNote_r = false;
      return EditNote_r;
    }
    // ClearNoteArea;
    uExtFeat::DrawNoteScreen();
    uptcgraph::SetColor(uScreen::c.cMsg);
    uptcgraph::OutTextXY(uScreen::MX0 + 8, uExtFeat::NoteKeyY, rt::PStr<255>(rt::lit("Edit the note.")));
    uptcgraph::OutTextXY(uScreen::MX0 + 8, 348, rt::PStr<255>(rt::lit("Esc when done.")));
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(uScreen::MX0 + 8, 348, rt::PStr<255>(rt::lit("Esc")));
    {
      auto& w28 = (*rt::nn(note));
      for (rt::Up f39(i, 1, uExtFeat::NoteLines); f39.go; f39.next()) {
        if (i > w28.lines) {
          w28.text[i][0] = 0x00;
        }
        uStrF::RPad(rt::as<rt::PStr<255>>(w28.text[i]), uExtFeat::NoteCols);
        WrLine(i);
      }
      x = 1;
      y = uAuxF::IIF(rt::pos(rt::lit("<<<"), rt::sv(w28.text[1])) == 0, 1, 2);
      cur = uAuxF::Off;
      t0 = uAuxF::Timer();
      do {
        msize = -2;
        // last CR/LF may be omitted
        if (uMessages::c.WPMess) {
          i = uExtFeat::NoteLines;
          while (i > 0 && uStrF::RLen(rt::PStr<255>(rt::sv(w28.text[i]))) == 0) {
            --i;
          }
          while (i > 0) {
            msize += uStrF::RLen(rt::PStr<255>(rt::sv(w28.text[i]))) + 2;
            --i;
          }
        }
        while (!uKeyboard::KeyPressed()) {
          if (uAuxF::Timer() > (i64)t0 + 1) {
            DrawCursor();
            t0 = uAuxF::Timer();
          }
        }
        if (cur) {
          DrawCursor();
        }
        ch = uKeyboard::ReadKey();
        switch (ch) {
        // Left
        case 19200: {
          if (x > 1) {
            --x;
          }
          break;
        }
        // Right
        case 19712: {
          if (x < 17) {
            ++x;
          }
          break;
        }
        // Up
        case 18432: {
          if (y > 1) {
            --y;
          }
          break;
        }
        // Down
        case 20480: {
          if (y < uExtFeat::NoteLines) {
            ++y;
          }
          break;
        }
        // Home
        case 18176: {
          x = 1;
          break;
        }
        // End
        case 20224: {
          x = uStrF::RLen(rt::PStr<255>(rt::sv(w28.text[y]))) + 1;
          break;
        }
        // PgUp
        case 18688: {
          y = 1;
          break;
        }
        // PgDn
        case 20736: {
          y = uExtFeat::NoteLines;
          break;
        }
        // Del
        case 21248: {
          y1 = uStrF::RLen(rt::PStr<255>(rt::sv(w28.text[y])));
          if (x <= y1) {
            rt::del(w28.text[y], x, 1);
            rt::sassign(w28.text[y], rt::cat(rt::sv(w28.text[y]), rt::lit(" ")));
          } else if (y < uExtFeat::NoteLines) {
            x1 = uExtFeat::NoteCols - y1 - 1 + 1;
            while (x1 > 0 && w28.text[y + 1][x1] != ' ') {
              --x1;
            }
            rt::sassign(w28.text[y], rt::cat(rt::sv(rt::copy(rt::sv(w28.text[y]), 1, y1)), rt::lit(" "), rt::sv(rt::copy(rt::sv(w28.text[y + 1]), 1, x1))));
            uStrF::RPad(rt::as<rt::PStr<255>>(w28.text[y]), uExtFeat::NoteCols);
            rt::del(w28.text[y + 1], 1, x1);
            uStrF::RPad(rt::as<rt::PStr<255>>(w28.text[y + 1]), uExtFeat::NoteCols);
            if (uStrF::RLen(rt::PStr<255>(rt::sv(w28.text[y + 1]))) == 0) {
              ++y;
              DeleteLine();
              --y;
            } else {
              WrLine(y + 1);
            }
          }
          break;
        }
        // BkSp
        case 8: {
          if (x > 1) {
            rt::del(w28.text[y], x - 1, 1);
            rt::sassign(w28.text[y], rt::cat(rt::sv(w28.text[y]), rt::lit(" ")));
            --x;
          }
          break;
        }
        // chars
        case 32 ... 254: {
          // if msize<WPMax then
          // WinPlan...
          x1 = x;
          y1 = y;
          if (x == 17 || w28.text[y][uExtFeat::NoteCols] != ' ') {
            x = uExtFeat::NoteCols;
            if (x1 == 17 && ch == 32) {
              ch = 0;
            } else {
              while (x > 0 && w28.text[y][x] != ' ') {
                --x;
              }
            }
            if (x < x1) {
              x1 = x1 - x;
              if (y1 < uExtFeat::NoteLines) {
                ++y1;
              }
            }
            ++x;
            if (x == 1) {
              x = 17;
              x1 = 1;
            }
            CutLine();
            x = x1;
            if (y != y1) {
              WrLine(y);
              y = y1;
            }
          }
          if (ch != 0) {
            rt::ins(rt::chs((Char)ch), w28.text[y], x);
            ++x;
          }
          break;
        }
        // Enter
        case 13: {
          CutLine();
          break;
        }
        // ^Y
        case 25: {
          DeleteLine();
          break;
        }
        }
        WrLine(y);
      } while (!((ch == 27 || ch == 15360) || ch == 17408));
      for (rt::Up f40(i, 1, uExtFeat::NoteLines); f40.go; f40.next()) {
        uStrF::RTrim(rt::as<rt::PStr<255>>(w28.text[i]));
      }
      i = uExtFeat::NoteLines;
      while (i > 0 && w28.text[i][0] == 0x00) {
        --i;
      }
      w28.lines = i;
    }
    if (uExtFeat::c.ConfirmNotes) {
      uExtFeat::ClearKeyArea();
      uptcgraph::SetColor(uScreen::c.cMsg);
      uptcgraph::OutTextXY(uScreen::MX0 + 8, uExtFeat::NoteKeyY, rt::PStr<255>(rt::lit("Save\? Y/N")));
      uptcgraph::SetColor(uptcgraph::Yellow);
      uptcgraph::OutTextXY(uScreen::MX0 + 56, uExtFeat::NoteKeyY, rt::PStr<255>(rt::lit("Y N")));
      EditNote_r = uExtFeat::AskYN('y', 'n');
    } else {
      EditNote_r = true;
    }
    return EditNote_r;
  }
};
Bool EditNote(uExtFeat::Note* note) {
  EditNote_F f_{note};
  return f_.run();
}

void NoteHeaderPlanet(i16 item) {
  u16 number;
  uVPAData::PRec* p;
  uVPAData::EPln ep;
  u8 newpln;
  rt::PStr<18> s;
  i16 i;
  i16 t0;
  number = item & uVPAData::LockLo;
  if (number == 0 || number > uVPAData::NUM_PLANETS) {
    return;
  }
  uScreen::Clear(uScreen::MX0, 70, uScreen::SRX, 113);
  uptcgraph::SetColor(uptcgraph::White);
  uptcgraph::OutTextXY(uScreen::MX0, 72, rt::cat(rt::lit("Planet "), rt::sv(uStrF::NStr(number))));
  uptcgraph::OutTextXY(uScreen::MX0, 80, rt::PStr<255>(rt::sv((*rt::nn(uVPAData::v.PlanName))[number])));
  {
    auto& w29 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    p = w29.planet[number];
    ep = w29.eplan[number];
    newpln = w29.newplan[number];
  }
  uptcgraph::SetColor(uptcgraph::LightGray);
  if (p == nullptr && ep.activity == 0) {
    uptcgraph::OutTextXY(uScreen::MX0, 104, rt::PStr<255>(rt::lit("(No data)")));
  } else if (p == nullptr) {
    if (ep.when == uVPAData::v.turn) {
      rt::sassign(s, rt::lit("now"));
    } else {
      rt::sassign(s, rt::cat(rt::sv(uStrF::NStr(uVPAData::v.turn - ep.when)), rt::sv(uStrF::Proper(uVPAData::v.turn - ep.when, rt::PStr<20>(rt::lit(" turn")))), rt::lit(" ago")));
    }
    uptcgraph::OutTextXY(uScreen::MX0, 88, rt::cat(rt::lit("("), rt::sv(s), rt::lit(")")));
    uptcgraph::SetColor(uAuxF::IIF(ep.when == uVPAData::v.turn, uScreen::c.cPInfo, uScreen::c.cOPInfo));
    if (ep.owner != 0) {
      uptcgraph::OutTextXY(uScreen::MX0, 104, rt::cat(rt::lit("Race: "), rt::sv(uVPAData::v.RaceName[ep.owner])));
    }
  } else {
    {
      auto& w30 = (*rt::nn(p));
      i = uAuxF::Max(w30.when, ep.when);
      t0 = w30.when0;
      if (ep.when != 0 && ep.when < w30.when0) {
        t0 = ep.when;
      }
      if (i == uVPAData::v.turn) {
        rt::sassign(s, rt::lit("now"));
      } else {
        rt::sassign(s, rt::sv(uStrF::NStr(uVPAData::v.turn - i)));
      }
      rt::sassign(s, rt::cat(rt::lit("("), rt::sv(s)));
      if (t0 != i) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" - "), rt::sv(uStrF::NStr(uVPAData::v.turn - t0)), rt::lit(" trn ago")));
      } else if (t0 != uVPAData::v.turn) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::sv(uStrF::Proper(uVPAData::v.turn - t0, rt::PStr<20>(rt::lit(" turn")))), rt::lit(" ago")));
      }
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit(")")));
      uptcgraph::OutTextXY(uScreen::MX0, 88, rt::PStr<255>(rt::sv(s)));
      if (w30.owner != -1) {
        uptcgraph::SetColor(uAuxF::IIF((newpln & uVPAData::NP_Owner) == 0, uScreen::c.cOPInfo, uScreen::c.cPInfo));
        uptcgraph::OutTextXY(uScreen::MX0, 104, rt::cat(rt::lit("Race: "), rt::sv(uVPAData::v.RaceName[uAuxF::IIF(ep.owner != 0, ep.owner, w30.owner)])));
      }
    }
  }
  // indicate note on this object
  if (uExtFeat::HasNote(item)) {
    uExtFeat::DrawNoteIcon(uScreen::SRX - 24, 72, uAuxF::IIF(uExtFeat::GetActList(uVPAData::c.lock), uExtFeat::NoteIconColorInactive, uExtFeat::NoteIconColor));
  }
}

void NoteHeaderShip(i16 item) {
  u16 number;
  uVPAData::SRec* h;
  uVPAData::BRec* b;
  number = item & uVPAData::LockLo;
  if (number == 0 || number > uVPAData::NUM_SHIPS) {
    return;
  }
  uScreen::Clear(uScreen::MX0, 70, uScreen::SRX, 113);
  h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[number];
  if (h == nullptr || rt::nn(h)->when != uVPAData::v.turn) {
    return;
  }
  if (uVPA2::v.PlanN != 0) {
    b = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[uVPA2::v.PlanN];
  } else {
    b = nullptr;
  }
  {
    auto& w31 = (*rt::nn(h));
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(uScreen::MX0, 72, rt::cat(rt::lit("Ship: "), rt::sv(uStrF::NStr(number))));
    uptcgraph::OutTextXY(uScreen::MX0, 80, rt::cat(rt::lit("Race: "), rt::sv(uVPAData::v.RaceName[w31.owner])));
    uptcgraph::SetColor(uScreen::c.cSInfo);
    // OutTextXY(MX0,112,'at '+Location(x,y));
    if (w31.name[1] != 0xFF) {
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::OutTextXY(uScreen::MX0, 96, rt::PStr<255>(rt::sv(w31.name)));
    }
    uptcgraph::SetColor(uptcgraph::White);
    if (w31.hull != -1) {
      uptcgraph::OutTextXY(uScreen::MX0, 88, rt::PStr<255>(rt::sv(uVPAData::v.Hulls[w31.hull].name)));
    }
  }
  // indicate note on this object
  if (uExtFeat::HasNote(item)) {
    uExtFeat::DrawNoteIcon(uScreen::SRX - 24, 72, uAuxF::IIF(uExtFeat::GetActList(uVPAData::c.lock), uExtFeat::NoteIconColorInactive, uExtFeat::NoteIconColor));
  }
}

void DrawNote(uExtFeat::Note* note) {
  i16 i;
  i16 ltype;
  i16 x;
  i16 y;
  i16 sx;
  i16 sy;
  uExtFeat::DrawNoteScreen();
  uptcgraph::SetColor(uScreen::c.cMsg);
  for (rt::Up f41(i, 1, uExtFeat::NoteLines); f41.go; f41.next()) {
    if (i > rt::nn(note)->lines) {
      rt::nn(note)->text[i][0] = 0x00;
    }
    uStrF::RPad(rt::as<rt::PStr<255>>(rt::nn(note)->text[i]), uExtFeat::NoteCols);
    uExtFeat::WriteLine(i, rt::PStr<40>(rt::sv(rt::nn(note)->text[i])));
  }
  // draw header based on standard info screen
  if (rt::nn(note)->item > 0) {
    ltype = rt::nn(note)->item & uVPAData::LockHi;
    switch (ltype) {
    case uVPAData::LockP: {
      uExtFeat::NoteHeaderPlanet(rt::nn(note)->item);
      break;
    }
    case uVPAData::LockS: {
      uExtFeat::NoteHeaderShip(rt::nn(note)->item);
      break;
    }
    }
    uVPA2::GetObjectCoord(rt::nn(note)->item, x, y);
    uVPA2::CenterMap(x, y, uAuxF::No);
    uScreen::Abs2Scr(x, y, sx, sy);
    uScreen::MoveMouseTo(sx, sy);
    uScreen::WriteCoord();
  }
}

void ShowNote(i16 item) {
  i16 x;
  i16 y;
  i16 i;
  uExtFeat::Note* tmpNote;
  uExtFeat::Note* note;
  Bool isTmp;
  Bool reload;
  Bool clear;
  isTmp = false;
  reload = true;
  do {
    if (reload) {
      if (isTmp) {
        rt::freemem((void*)note);
      }
      isTmp = false;
      note = uExtFeat::GetNote(item, uVPAData::v.turn);
      if (note == nullptr) {
        note = uExtFeat::CreateNote(item);
        isTmp = true;
      }
      reload = false;
    }
    uExtFeat::DrawNote(note);
    // menu
    uExtFeat::ClearKeyArea();
    if (uVPAData::v.turn == uVPAData::c.today) {
      uptcgraph::SetColor(uScreen::c.cMsg);
      uptcgraph::OutTextXY(uScreen::MX0 + 8, uExtFeat::NoteKeyY, rt::PStr<255>(rt::lit("Edit")));
      uptcgraph::OutTextXY(uScreen::MX0 + 8, 348, rt::PStr<255>(rt::lit("Clear")));
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(uScreen::MX0 + 8, uExtFeat::NoteKeyY, rt::PStr<255>(rt::lit("E")));
      uptcgraph::OutTextXY(uScreen::MX0 + 8, 348, rt::PStr<255>(rt::lit("C")));
    }
    uScreen::c.ch = uKeyboard::ReadKey();
    switch (uScreen::c.ch) {
    // -
    case 45: {
      uVPA3::TimeShift(-1);
      reload = true;
      break;
    }
    // +
    case 43: {
      uVPA3::TimeShift(1);
      reload = true;
      break;
    }
    // e
    case 101: {
      if (uVPAData::v.turn == uVPAData::c.today) {
        tmpNote = uExtFeat::CreateNote(rt::nn(note)->item);
        uExtFeat::CopyNote((*rt::nn(note)), (*rt::nn(tmpNote)));
        if (uExtFeat::EditNote(tmpNote)) {
          uExtFeat::SetNote(tmpNote, uVPAData::v.turn);
          if (isTmp) {
            rt::freemem((void*)note);
          }
          note = tmpNote;
          isTmp = false;
        } else {
          rt::freemem((void*)tmpNote);
        }
        uScreen::c.ch = 27;
      }
      break;
    }
    // c
    case 99: {
      if (uVPAData::v.turn == uVPAData::c.today) {
        if (uExtFeat::c.ConfirmNotes) {
          uExtFeat::ClearKeyArea();
          uptcgraph::SetColor(uScreen::c.cMsg);
          uptcgraph::OutTextXY(uScreen::MX0 + 8, uExtFeat::NoteKeyY, rt::PStr<255>(rt::lit("Clear note\? Y/N")));
          uptcgraph::SetColor(uptcgraph::Yellow);
          uptcgraph::OutTextXY(uScreen::MX0 + 104, uExtFeat::NoteKeyY, rt::PStr<255>(rt::lit("Y N")));
          clear = uExtFeat::AskYN('y', 'n');
        } else {
          clear = true;
        }
        if (clear) {
          if (isTmp) {
            uExtFeat::ClearNote(note);
          } else {
            note = uExtFeat::CreateNote(rt::nn(note)->item);
            uExtFeat::SetNote(note, uVPAData::v.turn);
          }
        }
        uScreen::c.ch = 27;
      }
      break;
    }
    }
  } while (!(uScreen::c.ch == 13 || uScreen::c.ch == 27));
  uExtFeat::ClearArea();
  // if (ch=13) then
  uVPAData::c.force = rt::nn(note)->item;
  uScreen::c.ForceKey = 13;
  if (isTmp) {
    rt::freemem((void*)note);
  }
}

// *****************************************************************************
// ** ion storm navigation **
Bool InStorm(uVPAData::IRec* ion, i16 sx, i16 sy) {
  i32 r;
  double h;
  i16 ix;
  i16 iy;
  Bool InStorm_r;
  {
    auto& w32 = (*rt::nn(ion));
    r = w32.radius;
    ix = w32.x + rt::round_(rt::sin_((double)w32.heading * 3.141592653589793 / 180.0) * (double)(i32)(w32.warp * w32.warp));
    iy = w32.y + rt::round_(rt::cos_((double)w32.heading * 3.141592653589793 / 180.0) * (double)(i32)(w32.warp * w32.warp));
    if (uVPAData::Distance2(ix, iy, sx, sy) <= (i64)r * r) {
      InStorm_r = true;
    } else {
      InStorm_r = false;
    }
  }
  return InStorm_r;
}

void IonFcMove(i16 x, i16 y, i16 heading, i16 warp, i16& nx, i16& ny) {
  double d;
  d = (double)(1.0f * (float)warp * (float)warp);
  nx = x + rt::round_(rt::sin_((double)heading * 3.141592653589793 / 180.0) * d);
  ny = y + rt::round_(rt::cos_((double)heading * 3.141592653589793 / 180.0) * d);
}

void IonFcGetCenters(uVPAData::IRec* ion, i16 turns, uExtFeat::IonFcCenters& c_) {
  i16 w1;
  i16 w2;
  i16 i;
  i16 j;
  i16 a;
  i16 a1;
  i16 amax;
  i16 x1;
  i16 y1;
  c_.n = 0;
  uVPAData::IonWarpRange(ion, w1, w2);
  if (uVPAData::c.PHOST) {
    amax = 10;
  } else {
    amax = 0;
  }
  for (rt::Up f42(i, w1, w2); f42.go; f42.next()) {
    for (rt::Up f43(a1, -amax, amax); f43.go; f43.next()) {
      uExtFeat::IonFcMove(rt::nn(ion)->x, rt::nn(ion)->y, rt::nn(ion)->heading + a1, i, x1, y1);
      if (turns < 2) {
        ++c_.n;
        c_.x[c_.n] = x1;
        c_.y[c_.n] = y1;
      } else {
        for (rt::Up f44(j, w1, w2); f44.go; f44.next()) {
          for (rt::Up f45(a, -10, 10); f45.go; f45.next()) {
            ++c_.n;
            uExtFeat::IonFcMove(x1, y1, rt::nn(ion)->heading + a1 + a, j, c_.x[c_.n], c_.y[c_.n]);
          }
        }
      }
    }
  }
}

void IonFcDraw(uVPAData::IRec* ion, i16 turns, u8 col) {
  uExtFeat::IonFcCenters c_;
  i16 i;
  i16 j;
  i16 na;
  i16 fx;
  i16 fy;
  i16 sx;
  i16 sy;
  i32 rs;
  double r;
  double th;
  double ux;
  double uy;
  double dx;
  double dy;
  double b;
  double q;
  double rho;
  uExtFeat::IonFcGetCenters(ion, turns, c_);
  uVPAData::IonNextPos(ion, turns, fx, fy);
  r = (double)rt::nn(ion)->radius;
  rs = rt::idiv((i32)rt::nn(ion)->radius * uScreen::v.ratio2, uScreen::v.ratio1);
  na = rt::round_(rt::fdiv(6.283185307179586 * (double)rs, (double)(4 * turns)));
  // a dot every 4 (8) pixels
  if (na < 16) {
    na = 16;
  }
  if (na > 720) {
    na = 720;
  }
  for (rt::Up f46(j, 0, na - 1); f46.go; f46.next()) {
    th = rt::fdiv(6.283185307179586 * (double)j, (double)na);
    ux = rt::sin_(th);
    uy = rt::cos_(th);
    if (uScreen::Abs2Scr(fx + rt::round_(r * ux), fy + rt::round_(r * uy), sx, sy)) {
      uptcgraph::PutPixel(sx, sy, col);
    }
    if (!((j & 1) != 0)) {
      rho = r;
      // the farthest circle in this direction
      for (rt::Up f47(i, 1, c_.n); f47.go; f47.next()) {
        dx = (double)(c_.x[i] - fx);
        dy = (double)(c_.y[i] - fy);
        b = dx * ux + dy * uy;
        q = b * b - dx * dx - dy * dy + r * r;
        if (q >= 0.0 && b + rt::sqrt_(q) > rho) {
          rho = b + rt::sqrt_(q);
        }
      }
      if (rho > r + 1.5 && uScreen::Abs2Scr(fx + rt::round_(rho * ux), fy + rt::round_(rho * uy), sx, sy)) {
        uptcgraph::PutPixel(sx, sy, col);
      }
    }
  }
  if (uScreen::Abs2Scr(fx, fy, sx, sy)) {
    uptcgraph::SetColor(uAuxF::IIF(turns < 2, uptcgraph::White, uptcgraph::DarkGray));
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::Line(sx - 3, sy, sx + 3, sy);
    uptcgraph::Line(sx, sy - 3, sx, sy + 3);
  }
}

void IonForecastHost() {
  i16 k;
  uVPA2::DrawMap(uAuxF::Yes);
  uScreen::MouseOff();
  uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
  {
    auto& w33 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    for (rt::Up f48(k, 1, 50); f48.go; f48.next()) {
      if (w33.ion[k] != nullptr && rt::nn(w33.ion[k])->voltage > 0 && rt::nn(w33.ion[k])->radius > 0) {
        uExtFeat::IonFcDraw(w33.ion[k], 2, uptcgraph::DarkGray);
      }
    }
    for (rt::Up f49(k, 1, 50); f49.go; f49.next()) {
      if (w33.ion[k] != nullptr && rt::nn(w33.ion[k])->voltage > 0 && rt::nn(w33.ion[k])->radius > 0) {
        {
          auto& w34 = (*rt::nn(w33.ion[k]));
          uExtFeat::IonFcDraw(w33.ion[k], 1, uAuxF::IIF(w34.voltage < 50, uScreen::c.cmIWeak, uAuxF::IIF(w34.voltage < 150, uScreen::c.cmIMod, uScreen::c.cmIDang)));
        }
      }
    }
  }
  uptcgraph::SetViewPort(0, 0, uptcgraph::GetMaxX(), uptcgraph::GetMaxY(), uptcgraph::ClipOn);
  uScreen::Clear(0, 0, uScreen::SMX, 24);
  uptcgraph::SetColor(uptcgraph::Yellow);
  if (uVPAData::c.PHOST) {
    uptcgraph::OutTextXY(0, 4, rt::PStr<255>(rt::lit("Ion forecast PHost: dots +1 turn, grey +2")));
  } else {
    uptcgraph::OutTextXY(0, 4, rt::PStr<255>(rt::lit("Ion forecast HOST: dots +1 turn, grey +2")));
  }
  uScreen::MouseOn();
}

void SetIonStormColors() {
  i16 x1;
  i16 y1;
  i16 x2;
  i16 y2;
  i16 x3;
  i16 y3;
  i16 x4;
  i16 y4;
  i16 x5;
  i16 y5;
  i16 r2;
  i16 k;
  i16 k2;
  i16 xa;
  i16 xb;
  i16 ya;
  i16 yb;
  i16 color;
  i16 sumvolt;
  i32 dist;
  rt::Arr<uVPAData::IRec*,1,50> MyIon;
  if (!uVPAData::v.Addon.NU) {
    uExtFeat::IonForecastHost();
    return;
  }
  // 4.1.71: THost/PHost
  k2 = 0;
  xa = 479;
  xb = 0;
  // Umgekehrte Anfangswerte für die Begrenzungen
  ya = 479;
  yb = 0;
  // Umgekehrte Anfangswerte für die Begrenzungen
  for (rt::Up f50(k, 1, 50); f50.go; f50.next()) {
    if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ion[k] != nullptr) {
      {
        auto& w35 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ion[k]));
        x3 = w35.x + rt::round_(rt::sin_((double)w35.heading * 3.141592653589793 / 180.0) * (double)(i32)(w35.warp * w35.warp));
        y3 = w35.y + rt::round_(rt::cos_((double)w35.heading * 3.141592653589793 / 180.0) * (double)(i32)(w35.warp * w35.warp));
        uScreen::Abs2Scr(x3, y3, x2, y2);
        uScreen::Abs2Scr(x3 + w35.radius, y3 + w35.radius, x4, y4);
        uScreen::Abs2Scr(x3 - w35.radius, y3 - w35.radius, x5, y5);
        if (((x4 < 0 || x5 > 479) || y5 < 0) || y4 > 479) {
          continue;
        }
        // completely outside
        ++k2;
        rt::new_(MyIon[k2]);
        (*rt::nn(MyIon[k2])) = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ion[k]));
        rt::nn(MyIon[k2])->x = x3;
        rt::nn(MyIon[k2])->y = y3;
        xa = uAuxF::Min(xa, x5);
        // Neuen Minimumwert festlegen
        xb = uAuxF::Max(xb, x4);
        // Neuen Maximumwert festlegen
        ya = uAuxF::Min(ya, y4);
        // Neuen Minimumwert festlegen
        yb = uAuxF::Max(yb, y5);
        // Neuen Maximumwert festlegen
        xa = uAuxF::Max(0, xa);
        ya = uAuxF::Max(0, ya);
        xb = uAuxF::Min(479, xb);
        yb = uAuxF::Min(479, yb);
      }
    }
  }
  if (k2 < 1) {
    return;
  }
  // no Ion Clouds on Screen
  for (rt::Up f51(x1, xa, xb); f51.go; f51.next()) {
    for (rt::Up f52(y1, ya, yb); f52.go; f52.next()) {
      sumvolt = 0;
      for (rt::Up f53(k, 1, k2); f53.go; f53.next()) {
        if (MyIon[k] != nullptr) {
          {
            auto& w36 = (*rt::nn(MyIon[k]));
            uScreen::Scr2Abs(x1, y1, x2, y2);
            dist = uVPAData::Distance(w36.x, w36.y, x2, y2);
            // dist := round(Sqrt(Sqr(x2 - x3) + Sqr(y2 - y3)));
            if (dist < w36.radius) {
              // sumvolt := sumvolt + Round(voltage * (radius - dist) / radius);
              if (uVPAData::v.Addon.NUION) {
                sumvolt = sumvolt + rt::round_((1.0 - rt::fdiv((double)dist, (double)w36.radius)) * (double)w36.voltage);
              } else {
                sumvolt = uAuxF::Max(sumvolt, w36.voltage);
              }
            }
          }
        }
      }
      if (sumvolt > 0) {
        if (sumvolt < 150) {
          color = uptcgraph::Green;
        } else if (sumvolt < 200) {
          color = uptcgraph::Yellow;
        } else {
          color = uptcgraph::Red;
        }
        uptcgraph::PutPixel(x1, y1, color);
      }
    }
  }
  for (rt::Up f54(k, 1, k2); f54.go; f54.next()) {
    rt::freemem((void*)MyIon[k]);
  }
  uVPA2::DrawMap(uAuxF::No);
}

// 4.1.84: warp before Alt-Shift-E, plus 1
struct EscapeShip_F {
  i16 n;
  i16 ox;
  i16 oy;
  i16 w;
  i16 k;
  i16 i;
  i16 sx;
  i16 sy;
  i16 x2;
  i16 y2;
  uVPAData::SRec* hs;
  rt::PStr<79> m;
  u16 kk;
  double a0;
  double a;
  double best;
  i16 ax;
  i16 ay;
  i16 j;
  double bd;
  double dd;
  void Say(const rt::PStr<255>& s1, const rt::PStr<255>& s2) {
    uScreen::Clear(0, 454, uScreen::SMX, 479);
    uptcgraph::SetColor(uptcgraph::Yellow);
    uptcgraph::OutTextXY(2, 458, s1);
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(2, 469, s2);
  }
  void run() {
    if ((uVPAData::c.ltype != uVPAData::LockS || uVPAData::v.turn != uVPAData::c.today) || !uVPAData::c.RWMode) {
      return;
    }
    n = uVPAData::c.lock & uVPAData::LockLo;
    hs = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n];
    if ((hs == nullptr || rt::nn(hs)->owner != uVPAData::v.player) || rt::nn(hs)->when != uVPAData::v.turn) {
      return;
    }
    if (uVPAData::IonFixed(n + 10000, ox, oy)) {
      // set before: the old waypoint comes back
      rt::nn(hs)->wx = ox;
      rt::nn(hs)->wy = oy;
      if (uExtFeat::pv.EscWas[n] > 0) {
        rt::nn(hs)->warp = uExtFeat::pv.EscWas[n] - 1;
        uExtFeat::pv.EscWas[n] = 0;
      }
      // 4.1.84
      uVPAData::IonFixSet(n + 10000, 0, 0, uAuxF::No);
      uNuRules::IonAimSet(n, uVPAData::IonFixed(n + 30000, ox, oy));
      uVPAData::IonFixSet(n + 30000, 0, 0, uAuxF::No);
      uVPAData::ChangeData(uVPAData::Sh, n);
      if (uScreen::c.showT) {
        uVPA2::DrawMap(uAuxF::Yes);
      }
      Say(rt::PStr<255>(rt::lit("Escape: old waypoint back")), rt::PStr<255>(rt::lit("Alt-E again shows the escape points")));
      uVPAData::c.force = n | uVPAData::LockS;
      uScreen::c.ForceKey = 13;
      return;
    }
    if (uVPAData::c.PHOST) {
      Say(rt::PStr<255>(rt::lit("Escape points: only THost and planets.nu")), rt::PStr<255>(rt::lit("")));
      return;
    }
    // 1.0.25: a ship in a storm is dragged first, the points lie round that place
    uVPAData::TIonDrag drag;
    const Bool dragged = uNuRules::DragOf(n, hs->x, hs->y, drag);
    uVPAData::EscDX = dragged ? drag.dx : 0;
    uVPAData::EscDY = dragged ? drag.dy : 0;
    const i16 bx = hs->x + uVPAData::EscDX, by = hs->y + uVPAData::EscDY;
    // 4.1.46: all escape points around the ship for its warp (warp 0: 9)
    w = 9;                                                 // 1.0.34: an interceptor would come with warp 9, too
    uVPAData::EscAll(n);
    if (uVPAData::v.EscN == 0) {
      Say(rt::cat(rt::lit("Escape: no escape point at warp "), rt::sv(uStrF::NStr0(w))), rt::PStr<255>(rt::lit("")));
      return;
    }
    k = 1;
    if (uVPAData::EscInfo(1).kind == 0 && (rt::nn(hs)->wx != 0 || rt::nn(hs)->wy != 0)) {
      // start: the first green or red one, else the one in the direction set now
      a0 = uVPAData::EscAngle(rt::nn(hs)->wx, rt::nn(hs)->wy);
      best = 99.0;
      for (rt::Up f55(i, 1, uVPAData::v.EscN); f55.go; f55.next()) {
        a = rt::fabs_(uVPAData::EscAngle(uVPAData::v.EscX[i], uVPAData::v.EscY[i]) - a0);
        if (a > 3.141592653589793) {
          a = 6.283185307179586 - a;
        }
        if (a < best) {
          best = a;
          k = i;
        }
      }
    }
    do {
      uVPA2::DrawMap(uAuxF::Yes);
      uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
      uScreen::Abs2Scr(bx, by, sx, sy);
      for (i = uVPAData::v.EscN; i >= 1; i--) {            // 1.0.34: green over red over yellow
        if (uScreen::Abs2Scr(bx + uVPAData::v.EscX[i], by + uVPAData::v.EscY[i], x2, y2)) {
          const i16 kd = uVPAData::EscInfo(i).kind;
          uptcgraph::SetWriteMode(0);
          uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
          uptcgraph::SetColor(kd == 1 ? uptcgraph::LightGreen : kd == 2 ? uptcgraph::LightRed : uptcgraph::Yellow);
          const i16 z = kd > 0 ? 4 : 2;                    // the few good ones are larger
          uptcgraph::Line(x2 - z, y2, x2 + z, y2);
          uptcgraph::Line(x2, y2 - z, x2, y2 + z);
        }
      }
      uScreen::Abs2Scr(bx + uVPAData::v.EscX[k], by + uVPAData::v.EscY[k], x2, y2);
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::SetLineStyle(uptcgraph::DottedLn, 0, uptcgraph::NormWidth);
      uptcgraph::Line(sx, sy, x2, y2);
      const uVPAData::EscMore& em = uVPAData::EscInfo(k);
      if (em.kind > 0) {
        // 4.1.84: the way of the next turn
        {
          auto& w37 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
          if (w37.planet[uVPAData::v.EscPl[k]] == nullptr) {
            uptcgraph::SetColor(uptcgraph::White);
          } else if (rt::nn(w37.planet[uVPAData::v.EscPl[k]])->owner == uVPAData::v.player) {
            uptcgraph::SetColor(uptcgraph::LightGreen);
          } else if (rt::nn(w37.planet[uVPAData::v.EscPl[k]])->owner > 0) {
            uptcgraph::SetColor(uptcgraph::LightRed);
          } else {
            uptcgraph::SetColor(uptcgraph::White);
          }
          uScreen::Abs2Scr(w37.xyplan[uVPAData::v.EscPl[k]][1], w37.xyplan[uVPAData::v.EscPl[k]][2], ax, ay);
        }
        uptcgraph::Line(x2, y2, ax, ay);
        uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
        uptcgraph::Circle(ax, ay, 6);
        uptcgraph::SetColor(uptcgraph::White);
      }
      uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
      uptcgraph::Circle(x2, y2, 4);
      uptcgraph::SetViewPort(0, 0, uptcgraph::GetMaxX(), uptcgraph::GetMaxY(), uptcgraph::ClipOn);
      {
        char t[120];
        snprintf(t, sizeof t, "Escape %d/%d: ends %d,%d (%.1f ly)", (int)k, (int)uVPAData::v.EscN, bx + uVPAData::v.EscX[k], by + uVPAData::v.EscY[k], std::hypot((double)uVPAData::v.EscX[k], (double)uVPAData::v.EscY[k]));
        rt::sassign(m, rt::SV(t, (i32)strlen(t)));
      }
      if (em.kind > 0) {                                   // 1.0.34
        const double d = std::hypot((double)uVPAData::v.EscX[k], (double)uVPAData::v.EscY[k]);
        char t[200], pn[40];
        const rt::PStr<255> name(rt::sv(rt::copy(rt::sv(uVPAData::PlName(em.planet, uAuxF::Yes)), 1, 24)));
        snprintf(pn, sizeof pn, "%.*s", (int)name.len, (const char*)&name.s[0]);
        if (em.kind == 1) {
          snprintf(t, sizeof t, "Escape %d/%d: %s in this turn, %.1f ly", (int)k, (int)uVPAData::v.EscN, pn, d);
        } else {
          snprintf(t, sizeof t, "Escape %d/%d: %d,%d, next turn to %d,%d %.1f ly %s", (int)k, (int)uVPAData::v.EscN, bx + uVPAData::v.EscX[k], by + uVPAData::v.EscY[k], (int)em.nx, (int)em.ny, em.nd, pn);
        }
        rt::sassign(m, rt::SV(t, (i32)strlen(t)));
      }
      if (em.kind != 2 && (rt::nn(hs)->fuel < 25 || uVPAData::v.Hulls[rt::nn(hs)->hull].engines < 2)) {
        rt::sassign(m, rt::cat(rt::sv(m), rt::lit(" no tow break")));
      }
      {
        uVPAData::SRec c = *hs;                            // 1.0.34: enough fuel for the first jump?
        c.warp = 9;
        c.wx = uVPAData::v.EscWX[k];
        c.wy = uVPAData::v.EscWY[k];
        uVPAData::CalcMove(c, uVPAData::StdTowPtr(c), uAuxF::No);
        if (c.fuel < 0) {
          rt::sassign(m, rt::cat(rt::sv(m), rt::lit(" NO FUEL")));
        }
      }
      if (dragged) {
        rt::sassign(m, rt::cat(rt::sv(m), rt::lit(", ion "), rt::sv(uStrF::NStr0(drag.prob)), rt::lit("%")));
      }
      Say(rt::PStr<255>(rt::sv(m)), rt::PStr<255>(rt::lit("Green: planet now, red: next turn. <- -> choose, Ctrl-Enter set, Esc")));
      uMouse::c.ClickKeys = uAuxF::Yes;
      // 4.1.72: zoom and clicks as in the sweep chooser
      uMouse::c.WheelZoom = uAuxF::Yes;
      kk = uVPA2::ChooserKey();                            // 1.0.34: zoom and move the map as always
      uMouse::c.WheelZoom = uAuxF::No;
      uMouse::c.ClickKeys = uAuxF::No;
      if (kk == 64768) {
        // a click: the nearest escape point
        uScreen::Scr2Abs(uMouse::v.MouseX, uMouse::v.MouseY, ax, ay);
        j = k;
        bd = 1e+18;
        for (rt::Up f57(i, 1, uVPAData::v.EscN); f57.go; f57.next()) {
          dd = (double)(rt::fsqr(1.0f * (float)bx + (float)uVPAData::v.EscX[i] - (float)ax) + rt::fsqr(1.0f * (float)by + (float)uVPAData::v.EscY[i] - (float)ay));
          if (dd < bd) {
            bd = dd;
            j = i;
          }
        }
        k = j;
      }
      if ((((kk == 9 || kk == 3840) || kk == 37888) || kk == 64256) || kk == 64512) {
        if (uScreen::Abs2Scr(bx + uVPAData::v.EscX[k], by + uVPAData::v.EscY[k], x2, y2)) {
          uMouse::v.MouseX = x2;
          uMouse::v.MouseY = y2;
        }
      }
      // zoom around the point
      switch (kk) {
      case 19200: case 18432: {
        if (k > 1) {
          --k;
        } else {
          k = uVPAData::v.EscN;
        }
        break;
      }
      case 19712: case 20480: {
        if (k < uVPAData::v.EscN) {
          ++k;
        } else {
          k = 1;
        }
        break;
      }
      case 9: case 64256: {
        if (uScreen::c.ratioN < uScreen::NRatios) {
          uVPA2::Zoom(1);
        }
        break;
      }
      case 3840: case 64512: {
        if (uScreen::c.ratioN > 1) {
          uVPA2::Zoom(255);
        }
        break;
      }
      case 37888: {
        uVPA2::Zoom(0);
        break;
      }
      }
    } while (!((kk == 13 || kk == 10) || kk == 27));
    uVPA2::ChooserEnd();
    if (kk == 13 || kk == 10) {
      if (uVPAData::c.distlock != 0) {
        uVPAData::c.distlock = 0;
        uScreen::Clear(uScreen::SMX + 4, uVPAData::c.dll - 1, uScreen::SRX, 479);
      }
      // 4.1.63: the distance mode ends
      if (uVPAData::TIonDrag was; uNuRules::IonAimed(n, was)) {
        uVPAData::IonFixSet(n + 30000, 1, 0, uAuxF::Yes);  // 1.0.25: the old waypoint was aimed against the drag
      }
      uVPAData::IonFixSet(n + 10000, rt::nn(hs)->wx, rt::nn(hs)->wy, uAuxF::Yes);
      // the old waypoint is kept for Alt-E
      rt::nn(hs)->wx = uVPAData::v.EscWX[k];
      rt::nn(hs)->wy = uVPAData::v.EscWY[k];
      if (rt::nn(hs)->warp != 9) {
        uExtFeat::pv.EscWas[n] = rt::nn(hs)->warp + 1;
        rt::nn(hs)->warp = 9;
      }
      // 4.1.84
      if (rt::nn(hs)->warp == 0) {
        rt::nn(hs)->warp = w;
      }
      uVPAData::InterdictMoves(*hs);
      uNuRules::IonAimSet(n, dragged);
      uVPAData::ChangeData(uVPAData::Sh, n);
    }
    uVPA2::DrawMap(uAuxF::Yes);
    uScreen::Clear(0, 454, uScreen::SMX, 479);
    uVPAData::c.force = n | uVPAData::LockS;
    uScreen::c.ForceKey = 13;
  }
};
void EscapeShip() {
  EscapeShip_F f_{};
  f_.run();
}

void IonFixShip() {
  i16 n;
  uVPAData::SRec* hs;
  uVPAData::TIonDrag d;
  if ((uVPAData::c.ltype != uVPAData::LockS || uVPAData::v.turn != uVPAData::c.today) || !uVPAData::c.RWMode) {
    return;
  }
  n = uVPAData::c.lock & uVPAData::LockLo;
  hs = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n];
  if ((hs == nullptr || rt::nn(hs)->owner != uVPAData::v.player) || rt::nn(hs)->when != uVPAData::v.turn) {
    return;
  }
  // 1.0.25: the map and the ship screen say it all, no text at the top
  if (uNuRules::IonAimed(n, d)) {
    hs->wx += d.dx;
    hs->wy += d.dy;
    uNuRules::IonAimSet(n, uAuxF::No);
    uVPAData::ChangeData(uVPAData::Sh, n);
  } else if (uNuRules::DragOf(n, hs->x, hs->y, d)) {
    hs->wx -= d.dx;
    hs->wy -= d.dy;
    uNuRules::IonAimSet(n, uAuxF::Yes);
    uVPAData::ChangeData(uVPAData::Sh, n);
  } else {
    uScreen::Clear(0, 0, uScreen::SMX, 24);
    uptcgraph::SetColor(uptcgraph::Yellow);
    uptcgraph::OutTextXY(0, 4, rt::PStr<255>(rt::lit("Ion storm: this ship is not dragged next turn")));
    return;
  }
  uVPA2::DrawMap(uAuxF::Yes);
  uVPAData::c.force = n | uVPAData::LockS;
  uScreen::c.ForceKey = 13;
}

struct IonStormWayPoint_F {
  uVPAData::IRec* ion;
  i16 i;
  i16 j;
  i16 mx;
  i16 my;
  i16 sx;
  i16 sy;
  i16 px;
  i16 py;
  i16 xx;
  i16 yy;
  i16 nuvolt;
  i16 nuion;
  double dist;
  double dist2;
  i16 dstr;
  uVPAData::TRec* PrTurn;
  Bool inside;
  uVPAData::TIonDrag idr;
  // 4.1.71
  void CompensateDrag(i16& mx, i16& my, i16 heading, i16 dist) {
    mx -= rt::round_(rt::sin_((double)heading * 3.141592653589793 / 180.0) * (double)dist);
    my -= rt::round_(rt::cos_((double)heading * 3.141592653589793 / 180.0) * (double)dist);
  }
  void Drag(i16& mx, i16& my, i16 heading, i16 dist) {
    mx += rt::round_(rt::sin_((double)heading * 3.141592653589793 / 180.0) * (double)dist);
    my += rt::round_(rt::cos_((double)heading * 3.141592653589793 / 180.0) * (double)dist);
  }
  void HandleStorm(i16& mx, i16& my, uVPAData::IRec* ion) {
    constexpr int MaxChange = 20;
    constexpr int Change1 = 15;
    constexpr int Change2 = 10;
    constexpr int Change3 = 5;
    i32 d;
    i16 x;
    i16 y;
    i16 x0;
    i16 y0;
    i16 x1;
    i16 y1;
    i16 px;
    i16 py;
    i16 i;
    i16 color;
    i16 w;
    i16 w1;
    i16 w2;
    i16 wl;
    // storms drag for 75% of own movement
    d = rt::round_((double)((float)(i32)(rt::nn(ion)->warp * rt::nn(ion)->warp) * 0.75f));
    if (!uVPAData::v.Addon.NU) {
      // 4.1.71: THost/PHost: likely warp, heading +-10, all possible warps
      wl = uVPAData::IonWarpRange(ion, w1, w2);
      d = rt::round_((double)(0.75f * (float)wl * (float)wl));
      CompensateDrag(mx, my, rt::nn(ion)->heading, d);
      uScreen::Abs2Scr(mx, my, px, py);
      uScreen::MoveMouseTo(px, py);
      uScreen::WriteCoord();
      uVPA2::LockDistTarget(mx, my);
      for (rt::Up f58(w, w1, w2); f58.go; f58.next()) {
        for (rt::Up f59(i, -10, 10); f59.go; f59.next()) {
          if (w != wl) {
            color = uptcgraph::DarkGray;
          } else if (rt::abs32(i) > 5) {
            color = uptcgraph::LightGreen;
          } else {
            color = uptcgraph::White;
          }
          x = mx;
          y = my;
          Drag(x, y, rt::nn(ion)->heading + i, rt::round_((double)(0.75f * (float)w * (float)w)));
          if (uScreen::Abs2Scr(x, y, x1, y1)) {
            uptcgraph::PutPixel(x1, y1, color);
          }
        }
      }
      return;
    }
    // assume unchanged heading for default location
    CompensateDrag(mx, my, rt::nn(ion)->heading, d);
    uScreen::Abs2Scr(mx, my, px, py);
    uScreen::MoveMouseTo(px, py);
    uScreen::WriteCoord();
    uVPA2::LockDistTarget(mx, my);
    // show possible locations after drag
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    x0 = -1;
    y0 = -1;
    for (rt::Up f60(i, -20, MaxChange); f60.go; f60.next()) {
      if (rt::abs32(i) > Change1) {
        color = uptcgraph::DarkGray;
      } else if (rt::abs32(i) > Change2) {
        color = uptcgraph::Green;
      } else if (rt::abs32(i) > Change3) {
        color = uptcgraph::LightGreen;
      } else {
        color = uptcgraph::White;
      }
      uptcgraph::SetColor(color);
      x = mx;
      y = my;
      Drag(x, y, rt::nn(ion)->heading + i, d);
      uScreen::Abs2Scr(x, y, x1, y1);
      // draw connection between possible locations
      // if (x0>0) and (y0>0) then
      // Line(x0,y0,x1,y1);
      uptcgraph::PutPixel(x1, y1, color);
      x0 = x1;
      y0 = y1;
    }
  }
  void run() {
    // if (turn<>today) or (distlock=0) then Exit;
    if (uVPAData::c.distlock == 0) {
      uExtFeat::IonFixShip();
      return;
    }
    // 4.1.27
    uVPA2::MouseMove();
    uScreen::Scr2Abs(uMouse::v.MouseX, uMouse::v.MouseY, mx, my);
    sx = uVPA2::v.dlx;
    sy = uVPA2::v.dly;
    if (!uVPAData::v.Addon.NU) {
      // 4.1.71: THost/PHost: the same test as IonDragAt (S-Drag, map, simulation)
      uScreen::Clear(0, 0, uScreen::SMX, 24);
      uptcgraph::SetColor(uptcgraph::Yellow);
      if (uVPAData::IonDragAt(sx, sy, 1, idr)) {
        uptcgraph::OutTextXY(0, 4, rt::cat(rt::lit("inside Ion Storm "), rt::sv(uStrF::NStr0(idr.ion)), rt::lit(" - "), rt::sv(uStrF::NStr0(rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ion[idr.ion])->voltage)), rt::lit(" MeV, drag "), rt::sv(uStrF::NStr0(idr.dist)), rt::lit(" ly, "), rt::sv(uStrF::NStr0(idr.prob)), rt::lit("% sure")));
        HandleStorm(mx, my, rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ion[idr.ion]);
      } else {
        uptcgraph::OutTextXY(0, 4, rt::PStr<255>(rt::lit("Not inside any Ion Storms (dragging next turn)")));
      }
      return;
    }
    uScreen::Clear(0, 0, 400, 24);
    inside = false;
    dist2 = 9999.0;
    nuvolt = 0;
    {
      auto& w38 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      for (rt::Up f61(i, 1, 50); f61.go; f61.next()) {
        if (w38.ion[i] != nullptr) {
          // TODO: when exactly do ion storms increase/decrease in strength?
          if (uExtFeat::InStorm(w38.ion[i], sx, sy)) {
            if (uVPAData::v.Addon.NUION) {
              xx = rt::nn(w38.ion[i])->x + rt::round_(rt::sin_((double)rt::nn(w38.ion[i])->heading * 3.141592653589793 / 180.0) * (double)(i32)(rt::nn(w38.ion[i])->warp * rt::nn(w38.ion[i])->warp));
              yy = rt::nn(w38.ion[i])->y + rt::round_(rt::cos_((double)rt::nn(w38.ion[i])->heading * 3.141592653589793 / 180.0) * (double)(i32)(rt::nn(w38.ion[i])->warp * rt::nn(w38.ion[i])->warp));
              // dist := Distance2(x,y,xx,yy );
              dist = rt::sqrt_((double)(rt::sqr64(sx - xx) + rt::sqr64(sy - yy)));
              nuvolt = nuvolt + rt::round_((1.0 - rt::fdiv(dist, (double)rt::nn(w38.ion[i])->radius)) * (double)rt::nn(w38.ion[i])->voltage);
              if (dist < dist2) {
                nuion = i;
                dist2 = dist;
              }
            } else {
              dstr = 0;
              PrTurn = uVPAData::TSearch(rt::nn(uVPAData::v.TTurn)->turn - 1);
              if (rt::nn(PrTurn)->turn == rt::nn(uVPAData::v.TTurn)->turn - 1) {
                if (rt::nn(PrTurn)->data == nullptr) {
                  uVPAData::LoadTurnData(PrTurn);
                }
                if (rt::nn(PrTurn)->data != nullptr && rt::nn(rt::nn(PrTurn)->data)->ion[i] != nullptr) {
                  dstr = rt::nn(w38.ion[i])->voltage - rt::nn(rt::nn(rt::nn(PrTurn)->data)->ion[i])->voltage;
                }
              }
              if (rt::nn(w38.ion[i])->voltage >= 150) {
                nuvolt = uAuxF::Min(150, rt::nn(w38.ion[i])->voltage);
                nuion = i;
              }
            }
          }
        }
      }
      if (nuvolt >= 150) {
        // and ion[i]^.grow
        uptcgraph::OutTextXY(0, 4, rt::cat(rt::lit("inside Ion Storm "), rt::sv(uStrF::NStr0(nuion)), rt::lit(" - voltage at ship: "), rt::sv(uStrF::NStr0(nuvolt)), rt::lit(" meV")));
        HandleStorm(mx, my, w38.ion[nuion]);
      } else {
        uptcgraph::OutTextXY(0, 4, rt::PStr<255>(rt::lit("Not inside any Ion Storms")));
      }
    }
  }
};
void IonStormWayPoint() {
  IonStormWayPoint_F f_{};
  f_.run();
}

// *****************************************************************************
// ** score value of ships **
// Calculate costs of a ship, cloning not considered. Costs will be *added* to t,d,m, and c.
void CalcShipCosts(i16 hull, i16 engine, i16 nBeam, i16 beam, i16 nTorp, i16 torp, i32& t, i32& d, i32& m, i32& c_) {
  i16 e;
  // hull
  t += uVPAData::v.Hulls[hull].T;
  d += uVPAData::v.Hulls[hull].D;
  m += uVPAData::v.Hulls[hull].M;
  c_ += uVPAData::v.Hulls[hull].cost;
  // engines
  e = uVPAData::v.Hulls[hull].engines;
  t += e * uVPAData::v.Engines[engine].T;
  d += e * uVPAData::v.Engines[engine].D;
  m += e * uVPAData::v.Engines[engine].M;
  c_ += e * uVPAData::v.Engines[engine].cost;
  // beams
  t += nBeam * uVPAData::v.Beams[beam].T;
  d += nBeam * uVPAData::v.Beams[beam].D;
  m += nBeam * uVPAData::v.Beams[beam].M;
  c_ += nBeam * uVPAData::v.Beams[beam].cost;
  // torps
  t += nTorp * uVPAData::v.Torps[torp].T;
  d += nTorp * uVPAData::v.Torps[torp].D;
  m += nTorp * uVPAData::v.Torps[torp].M;
  c_ += nTorp * uVPAData::v.Torps[torp].tcost;
}

uExtFeat::ScoringMethodKey GetScoringMethod() {
  rt::PStr<20> s;
  uExtFeat::ScoringMethodKey GetScoringMethod_r;
  rt::sassign(s, rt::sv(uExtFeat::c.ScoringMethod));
  uStrF::Upper(rt::as<rt::PStr<255>>(s));
  GetScoringMethod_r = (uExtFeat::ScoringMethodKey)uStrF::ItemPos(rt::as<rt::PStr<255>>(s), (void*)&uExtFeat::pc.ScoringMethodNames);
  return GetScoringMethod_r;
}

i32 GetShipScoreEmpty(i16 hull, i16 engine, i16 nBeam, i16 beam, i16 nTorp, i16 torp) {
  i32 t;
  i32 d;
  i32 m;
  i32 c_;
  rt::PStr<255> s;
  i32 GetShipScoreEmpty_r;
  GetShipScoreEmpty_r = 0;
  switch (uExtFeat::GetScoringMethod()) {
  case uExtFeat::smAutoScore: {
    // Score for warships only.
    if ((uVPAData::v.Hulls[hull].bays > 0 || uVPAData::v.Hulls[hull].launchers > 0) || uVPAData::v.Hulls[hull].weapons > 0) {
      t = 0;
      d = 0;
      m = 0;
      c_ = 0;
      uExtFeat::CalcShipCosts(hull, engine, nBeam, beam, nTorp, torp, t, d, m, c_);
      GetShipScoreEmpty_r = ((i64)t + d + m) * 5 + c_;
    }
    break;
  }
  case uExtFeat::smPTScore: {
    t = 0;
    d = 0;
    m = 0;
    c_ = 0;
    uExtFeat::CalcShipCosts(hull, engine, nBeam, beam, nTorp, torp, t, d, m, c_);
    GetShipScoreEmpty_r = ((i64)t + d + m) * 3 + c_;
    break;
  }
  }
  return GetShipScoreEmpty_r;
}

i32 GetShipScoreCargo(i16 hull, i16 torp) {
  i32 score;
  i32 GetShipScoreCargo_r;
  score = 0;
  switch (uExtFeat::GetScoringMethod()) {
  case uExtFeat::smAutoScore: {
    // cargo may be either fighters or torpedos
    if (uVPAData::v.Hulls[hull].bays > 0) {
      score = uVPAData::v.Hulls[hull].cargo;
      score = (i64)score * 125;
    } else if (uVPAData::v.Hulls[hull].launchers > 0) {
      score = uVPAData::v.Hulls[hull].cargo;
      score = (i64)score * (15 + uVPAData::v.Torps[torp].cost);
    }
    break;
  }
  case uExtFeat::smPTScore: {
    // cargo may be either fighters or torpedos
    if (uVPAData::v.Hulls[hull].bays > 0) {
      score = uVPAData::v.Hulls[hull].cargo;
      score = (i64)score * 20;
    } else if (uVPAData::v.Hulls[hull].launchers > 0) {
      score = uVPAData::v.Hulls[hull].cargo;
      score = (i64)score * (9 + uVPAData::v.Torps[torp].cost);
    }
    break;
  }
  }
  GetShipScoreCargo_r = score;
  return GetShipScoreCargo_r;
}

i32 GetShipScoreTotal(i16 hull, i16 engine, i16 nBeam, i16 beam, i16 nTorp, i16 torp) {
  i32 GetShipScoreTotal_r;
  GetShipScoreTotal_r = 0;
  switch (uExtFeat::GetScoringMethod()) {
  case uExtFeat::smAutoScore: {
    // Score for warships only.
    if ((uVPAData::v.Hulls[hull].bays > 0 || uVPAData::v.Hulls[hull].launchers > 0) || uVPAData::v.Hulls[hull].weapons > 0) {
      GetShipScoreTotal_r = (i64)uExtFeat::GetShipScoreEmpty(hull, engine, nBeam, beam, nTorp, torp) + uExtFeat::GetShipScoreCargo(hull, torp);
    }
    break;
  }
  case uExtFeat::smPTScore: {
    GetShipScoreTotal_r = (i64)uExtFeat::GetShipScoreEmpty(hull, engine, nBeam, beam, nTorp, torp) + uExtFeat::GetShipScoreCargo(hull, torp);
    break;
  }
  }
  return GetShipScoreTotal_r;
}

i32 GetShipScoreCurrent(uVPAData::SRec* ship) {
  i32 score;
  i32 tmp;
  i32 GetShipScoreCurrent_r;
  score = 0;
  switch (uExtFeat::GetScoringMethod()) {
  case uExtFeat::smAutoScore: {
    {
      auto& w39 = (*rt::nn(ship));
      score = uExtFeat::GetShipScoreEmpty(w39.hull, w39.El, w39.weapons, w39.Wl, w39.launchers, w39.Tl);
      tmp = w39.TFnum;
      if (uVPAData::v.Hulls[w39.hull].bays > 0) {
        score = score + (i64)tmp * 125;
      } else if (uVPAData::v.Hulls[w39.hull].launchers > 0) {
        score = score + (i64)tmp * (15 + uVPAData::v.Torps[w39.Tl].cost);
      }
    }
    break;
  }
  case uExtFeat::smPTScore: {
    {
      auto& w40 = (*rt::nn(ship));
      score = uExtFeat::GetShipScoreEmpty(w40.hull, w40.El, w40.weapons, w40.Wl, w40.launchers, w40.Tl);
      tmp = w40.TFnum;
      if (uVPAData::v.Hulls[w40.hull].bays > 0) {
        score = score + (i64)tmp * 20;
      } else if (uVPAData::v.Hulls[w40.hull].launchers > 0) {
        score = score + (i64)tmp * (9 + uVPAData::v.Torps[w40.Tl].cost);
      }
    }
    break;
  }
  }
  GetShipScoreCurrent_r = score;
  return GetShipScoreCurrent_r;
}

// *****************************************************************************
// ** fleet report **
void InitFleetReport() {
  i16 i;
  i16 j;
  rt::new_(uExtFeat::pv.fleetReport);
  j = 0;
  {
    auto& w41 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    for (rt::Up f62(i, 1, uVPAData::NUM_SHIPS); f62.go; f62.next()) {
      if (w41.ship[i] != nullptr && rt::nn(w41.ship[i])->owner == uVPAData::v.player) {
        ++j;
        (*rt::nn(uExtFeat::pv.fleetReport))[j] = i;
      }
    }
  }
  for (rt::Up f63(i, j + 1, uVPAData::NUM_SHIPS); f63.go; f63.next()) {
    (*rt::nn(uExtFeat::pv.fleetReport))[i] = -1;
  }
}

void SortFleet() {
  Bool done;
  i16 i;
  i16 j;
  // bubble-sort by beams
  do {
    done = true;
    for (rt::Up f64(i, 1, 998); f64.go; f64.next()) {
      if ((*rt::nn(uExtFeat::pv.fleetReport))[i] > 0 && (*rt::nn(uExtFeat::pv.fleetReport))[i + 1] > 0) {
        {
          auto& w42 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
          if (w42.ship[(*rt::nn(uExtFeat::pv.fleetReport))[i]] != nullptr && w42.ship[(*rt::nn(uExtFeat::pv.fleetReport))[i + 1]] != nullptr) {
            if (rt::nn(w42.ship[(*rt::nn(uExtFeat::pv.fleetReport))[i]])->Wl > rt::nn(w42.ship[(*rt::nn(uExtFeat::pv.fleetReport))[i + 1]])->Wl) {
              j = (*rt::nn(uExtFeat::pv.fleetReport))[i];
              (*rt::nn(uExtFeat::pv.fleetReport))[i] = (*rt::nn(uExtFeat::pv.fleetReport))[i + 1];
              (*rt::nn(uExtFeat::pv.fleetReport))[i + 1] = j;
              done = false;
            }
          }
        }
      }
    }
  } while (!done);
  // bubble-sort by torps
  do {
    done = true;
    for (rt::Up f65(i, 1, 998); f65.go; f65.next()) {
      if ((*rt::nn(uExtFeat::pv.fleetReport))[i] > 0 && (*rt::nn(uExtFeat::pv.fleetReport))[i + 1] > 0) {
        {
          auto& w43 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
          if (w43.ship[(*rt::nn(uExtFeat::pv.fleetReport))[i]] != nullptr && w43.ship[(*rt::nn(uExtFeat::pv.fleetReport))[i + 1]] != nullptr) {
            if (rt::nn(w43.ship[(*rt::nn(uExtFeat::pv.fleetReport))[i]])->Tl > rt::nn(w43.ship[(*rt::nn(uExtFeat::pv.fleetReport))[i + 1]])->Tl) {
              j = (*rt::nn(uExtFeat::pv.fleetReport))[i];
              (*rt::nn(uExtFeat::pv.fleetReport))[i] = (*rt::nn(uExtFeat::pv.fleetReport))[i + 1];
              (*rt::nn(uExtFeat::pv.fleetReport))[i + 1] = j;
              done = false;
            }
          }
        }
      }
    }
  } while (!done);
  // bubble-sort by engine
  do {
    done = true;
    for (rt::Up f66(i, 1, 998); f66.go; f66.next()) {
      if ((*rt::nn(uExtFeat::pv.fleetReport))[i] > 0 && (*rt::nn(uExtFeat::pv.fleetReport))[i + 1] > 0) {
        {
          auto& w44 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
          if (w44.ship[(*rt::nn(uExtFeat::pv.fleetReport))[i]] != nullptr && w44.ship[(*rt::nn(uExtFeat::pv.fleetReport))[i + 1]] != nullptr) {
            if (rt::nn(w44.ship[(*rt::nn(uExtFeat::pv.fleetReport))[i]])->El > rt::nn(w44.ship[(*rt::nn(uExtFeat::pv.fleetReport))[i + 1]])->El) {
              j = (*rt::nn(uExtFeat::pv.fleetReport))[i];
              (*rt::nn(uExtFeat::pv.fleetReport))[i] = (*rt::nn(uExtFeat::pv.fleetReport))[i + 1];
              (*rt::nn(uExtFeat::pv.fleetReport))[i + 1] = j;
              done = false;
            }
          }
        }
      }
    }
  } while (!done);
  // bubble-sort by hull
  do {
    done = true;
    for (rt::Up f67(i, 1, 998); f67.go; f67.next()) {
      if ((*rt::nn(uExtFeat::pv.fleetReport))[i] > 0 && (*rt::nn(uExtFeat::pv.fleetReport))[i + 1] > 0) {
        {
          auto& w45 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
          if (w45.ship[(*rt::nn(uExtFeat::pv.fleetReport))[i]] != nullptr && w45.ship[(*rt::nn(uExtFeat::pv.fleetReport))[i + 1]] != nullptr) {
            if (rt::nn(w45.ship[(*rt::nn(uExtFeat::pv.fleetReport))[i]])->hull > rt::nn(w45.ship[(*rt::nn(uExtFeat::pv.fleetReport))[i + 1]])->hull) {
              j = (*rt::nn(uExtFeat::pv.fleetReport))[i];
              (*rt::nn(uExtFeat::pv.fleetReport))[i] = (*rt::nn(uExtFeat::pv.fleetReport))[i + 1];
              (*rt::nn(uExtFeat::pv.fleetReport))[i + 1] = j;
              done = false;
            }
          }
        }
      }
    }
  } while (!done);
}

void DrawPic(uVPAData::LRtype lr, i16 x, i16 y) {
  if (uVPAData::c.useSVGA) {
    uTCombat::convertImage((void*)(uTCombat::v.img[lr]), rt::open(uTCombat::v.img256));
    uScreen::PortPutPic(x + (104 - (*rt::nn(uTCombat::v.img[lr]))[1]) / 2, y + (104 - (*rt::nn(uTCombat::v.img[lr]))[2]) / 2, (void*)&uTCombat::v.img256, uptcgraph::NormalPut);
  } else {
    uScreen::PortPutPic(x + (104 - (*rt::nn(uTCombat::v.img[lr]))[1]) / 2, y + (104 - (*rt::nn(uTCombat::v.img[lr]))[2]) / 2, (void*)(uTCombat::v.img[lr]), uptcgraph::NormalPut);
  }
}

struct ShowFleetReport_F {
  i16 i;
  i16 j;
  u16 chh;
  i16 mx;
  i16 my;
  i16 cursor;
  i16 offset;
  uptcgraph::ViewPortType vp;
  i16 shpscr;
  static constexpr int vpx1 = 0;
  static constexpr int vpy1 = 32;
  static constexpr int vpx2 = 639;
  static constexpr int vpy2 = 479;
  static constexpr int sheight = 18;
  void DrawFirst() {
    uptcgraph::ClearDevice();
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(272, 0, rt::PStr<255>(rt::lit("FLEET REPORT")));
    uptcgraph::Line(272, 9, 368, 9);
  }
  void DrawShipXY(i16 dx, i16 dy, i16 idx) {
    uVPAData::SRec* ship;
    rt::PStr<255> s;
    rt::PStr<20> s1;
    rt::PStr<20> s2;
    if ((idx < 1 || idx > uVPAData::NUM_SHIPS) || (*rt::nn(uExtFeat::pv.fleetReport))[idx] < 0) {
      return;
    }
    ship = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[(*rt::nn(uExtFeat::pv.fleetReport))[idx]];
    if (ship == nullptr) {
      return;
    }
    {
      auto& w46 = (*rt::nn(ship));
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::SetLineStyle(uptcgraph::DottedLn, 0, uptcgraph::NormWidth);
      uptcgraph::Line(dx, dy, 639, dy);
      uptcgraph::Line(dx, dy + sheight, 639, dy + sheight);
      uptcgraph::SetColor(uptcgraph::White);
      rt::sassign(s1, rt::sv(uStrF::NStr0(idx)));
      uStrF::LPad(rt::as<rt::PStr<255>>(s1), 3);
      rt::sassign(s2, rt::sv(uStrF::NStr0((*rt::nn(uExtFeat::pv.fleetReport))[idx])));
      uStrF::LPad(rt::as<rt::PStr<255>>(s2), 3);
      uptcgraph::OutTextXY(dx + 2, dy + 2, rt::cat(rt::sv(s1), rt::lit(" "), rt::sv(s2), rt::lit(" "), rt::sv(w46.name)));
      uptcgraph::SetColor(uptcgraph::White);
      if (w46.hull != -1) {
        if (uVPAData::ShipExperience((*rt::nn(uExtFeat::pv.fleetReport))[idx]) > 0) {
          uptcgraph::OutTextXY(dx + 224, dy + 2, rt::cat(rt::sv(uVPAData::v.Hulls[w46.hull].name), rt::lit(" (L: "), rt::sv(uStrF::NStr0(uVPAData::ShipExperience((*rt::nn(uExtFeat::pv.fleetReport))[idx]))), rt::lit(")")));
        } else {
          uptcgraph::OutTextXY(dx + 224, dy + 2, rt::PStr<255>(rt::sv(uVPAData::v.Hulls[w46.hull].name)));
        }
        uptcgraph::OutTextXY(dx + 432, dy + 2, rt::cat(rt::lit("Score: "), rt::sv(uStrF::NStr0(uExtFeat::GetShipScoreCurrent(ship)))));
        s.len = 0;
        if (w46.bays > 0) {
          rt::sassign(s, rt::cat(rt::sv(s), rt::sv(uStrF::NStr(w46.bays)), rt::sv(uStrF::Proper(w46.bays, rt::PStr<20>(rt::lit(" Fighter bay"))))));
        }
        if (w46.launchers > 0) {
          if (s.len > 0) {
            rt::sassign(s, rt::cat(rt::sv(s), rt::lit(", ")));
          }
          rt::sassign(s, rt::cat(rt::sv(s), rt::sv(uStrF::NStr(w46.launchers)), rt::sv(uStrF::Proper(w46.launchers, rt::PStr<20>(rt::cat(rt::lit(" "), rt::sv(uVPAData::TorpName(w46.Tl)), rt::lit(" tube")))))));
        }
        if (w46.weapons > 0) {
          if (s.len > 0) {
            rt::sassign(s, rt::cat(rt::sv(s), rt::lit(", ")));
          }
          rt::sassign(s, rt::cat(rt::sv(s), rt::sv(uStrF::NStr(w46.weapons)), rt::sv(uStrF::Proper(w46.weapons, rt::PStr<20>(rt::cat(rt::lit(" "), rt::sv(uVPAData::v.Beams[w46.Wl].name)))))));
        }
        uptcgraph::OutTextXY(dx + 240, dy + 10, s);
      }
    }
  }
  void DrawFleet() {
    constexpr int picHeight = 104;
    i16 i;
    i16 j;
    i16 k;
    uVPAData::SRec* ship;
    i16 lastHull;
    i16 hullCount;
    i16 hullStart;
    i16 space;
    i16 tmp;
    i32 score;
    Bool fixed;
    uptcgraph::GetViewSettings(vp);
    // picture does not respect viewport
    uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOff);
    uScreen::Clear(1, 1, 104, 104);
    uptcgraph::SetViewPort(vpx1, vpy1, vpx2, vpy2, uptcgraph::ClipOn);
    uScreen::Clear(0, 0, 639, 447);
    space = 0;
    tmp = 0;
    lastHull = -1;
    hullStart = -1;
    hullCount = 0;
    i = 1 + offset;
    k = 0;
    fixed = false;
    while (i <= uVPAData::NUM_SHIPS && (*rt::nn(uExtFeat::pv.fleetReport))[i] > 0 && sheight * (i - offset) + space < 447) {
      ship = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[(*rt::nn(uExtFeat::pv.fleetReport))[i]];
      if (rt::nn(ship)->hull != lastHull) {
        if (tmp > 0) {
          space += tmp;
        }
        lastHull = rt::nn(ship)->hull;
        if (hullStart > 0) {
          hullStart = i;
        } else {
          j = i;
          while (j > 1 && rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[(*rt::nn(uExtFeat::pv.fleetReport))[j - 1]])->hull == rt::nn(ship)->hull) {
            --j;
          }
          hullStart = j;
        }
        if (k == 3) {
          uptcgraph::SetViewPort(vp.x1, vp.y1, vp.x2, vp.y2, vp.Clip);
          return;
        }
        // 4.1.71: VPA-Linux 2136b9f
        if (k == 2) {
          uTCombat::LoadPic(uVPAData::Right, uVPAData::v.Hulls[rt::nn(ship)->hull].pic, uAuxF::No, uAuxF::No, uAuxF::Yes, uAuxF::Yes, rt::nn(ship)->hull);
          uExtFeat::DrawPic(uVPAData::Right, 0, sheight * (hullStart - offset - 1) + space);
          ++k;
        }
        if (k == 1) {
          uTCombat::LoadPic(uVPAData::Right, uVPAData::v.Hulls[rt::nn(ship)->hull].pic, uAuxF::No, uAuxF::No, uAuxF::Yes, uAuxF::Yes, rt::nn(ship)->hull);
          uExtFeat::DrawPic(uVPAData::Right, 0, sheight * (hullStart - offset - 1) + space);
          uTCombat::SetPal();
          ++k;
        }
        if (k == 0) {
          if (sheight * (hullStart - offset - 1) + space >= -36) {
            uTCombat::LoadPic(uVPAData::Left, uVPAData::v.Hulls[rt::nn(ship)->hull].pic, uAuxF::No, uAuxF::No, uAuxF::Yes, uAuxF::Yes, rt::nn(ship)->hull);
            uExtFeat::DrawPic(uVPAData::Left, 0, sheight * (hullStart - offset - 1) + space);
            uTCombat::SetPal();
            ++k;
          } else {
            tmp = 0;
            j = hullStart + 1;
            while (j <= uVPAData::NUM_SHIPS && (*rt::nn(uExtFeat::pv.fleetReport))[j] > 0 && rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[(*rt::nn(uExtFeat::pv.fleetReport))[j]])->hull == rt::nn(ship)->hull) {
              ++tmp;
              ++j;
            }
            if (i + 4 < hullStart + tmp) {
              uTCombat::LoadPic(uVPAData::Left, uVPAData::v.Hulls[rt::nn(ship)->hull].pic, uAuxF::No, uAuxF::No, uAuxF::Yes, uAuxF::Yes, rt::nn(ship)->hull);
              uExtFeat::DrawPic(uVPAData::Left, 0, -36);
              uTCombat::SetPal();
              ++k;
              fixed = true;
            }
          }
        }
        // count number of ships with current hull and collect some data
        j = hullStart;
        score = 0;
        while (j <= uVPAData::NUM_SHIPS && (*rt::nn(uExtFeat::pv.fleetReport))[j] > 0 && rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[(*rt::nn(uExtFeat::pv.fleetReport))[j]])->hull == rt::nn(ship)->hull) {
          score = (i64)score + uExtFeat::GetShipScoreCurrent(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[(*rt::nn(uExtFeat::pv.fleetReport))[j]]);
          ++j;
        }
        hullCount = j - hullStart;
        uptcgraph::SetColor(uptcgraph::Yellow);
        if (fixed) {
          uptcgraph::OutTextXY(8, 72, rt::cat(rt::lit("Count: "), rt::sv(uStrF::NStr0(hullCount))));
          uptcgraph::OutTextXY(8, 84, rt::cat(rt::sv(uExtFeat::pc.ScoringMethodLongLabels[uExtFeat::GetScoringMethod()]), rt::lit(": ")));
          uptcgraph::OutTextXY(8, 92, rt::cat(rt::lit(" "), rt::sv(uStrF::NStr0(score))));
          fixed = false;
        } else {
          uptcgraph::OutTextXY(8, sheight * (hullStart - offset - 1) + space + picHeight + 4, rt::cat(rt::lit("Count: "), rt::sv(uStrF::NStr0(hullCount))));
          uptcgraph::OutTextXY(8, sheight * (hullStart - offset - 1) + space + picHeight + 16, rt::cat(rt::sv(uExtFeat::pc.ScoringMethodLongLabels[uExtFeat::GetScoringMethod()]), rt::lit(": ")));
          uptcgraph::OutTextXY(8, sheight * (hullStart - offset - 1) + space + picHeight + 24, rt::cat(rt::lit(" "), rt::sv(uStrF::NStr0(score))));
        }
        // make room for the picture if there are too few ships of this kind
        tmp = 122;
        j = hullStart + 1;
        while (tmp > 0 && j <= uVPAData::NUM_SHIPS && (*rt::nn(uExtFeat::pv.fleetReport))[j] > 0 && rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[(*rt::nn(uExtFeat::pv.fleetReport))[j]])->hull == rt::nn(ship)->hull) {
          tmp -= sheight;
          ++j;
        }
        if (i == hullStart) {
          uptcgraph::SetColor(uptcgraph::White);
          uptcgraph::SetLineStyle(uptcgraph::DottedLn, 0, uptcgraph::NormWidth);
          uptcgraph::Line(0, sheight * (i - offset - 1) + space, 639, sheight * (i - offset - 1) + space);
        }
      }
      DrawShipXY(100, sheight * (i - offset - 1) + space, i);
      ++i;
    }
    // SetPal;
    uptcgraph::SetViewPort(vp.x1, vp.y1, vp.x2, vp.y2, vp.Clip);
  }
  void run() {
    uScreen::MouseOff();
    uMouse::c.MouseDisabled = true;
    mx = uMouse::v.MouseX;
    my = uMouse::v.MouseY;
    // TCombat unit for pictures
    uVPAData::UnLockReservedMemory(uVPAData::ReservedMemory);
    uTCombat::TCombatInit(uAuxF::Yes);
    // init fleet report
    uExtFeat::InitFleetReport();
    uExtFeat::SortFleet();
    cursor = 1;
    offset = 0;
    shpscr = 24;
    DrawFirst();
    chh = 27;
    do {
      DrawFleet();
      chh = uKeyboard::ReadKey();
      switch (chh) {
      // up
      case 18432: {
        if (offset > 0) {
          --offset;
        }
        break;
      }
      // down
      case 20480: {
        if (offset < uVPAData::NUM_SHIPS && (*rt::nn(uExtFeat::pv.fleetReport))[offset + 1 + 1] > 0) {
          ++offset;
        }
        break;
      }
      // Pup
      case 18688: {
        offset -= shpscr;
        if (offset < 0) {
          offset = 0;
        }
        break;
      }
      // Pdown
      case 20736: {
        offset += shpscr;
        if (offset > uVPAData::NUM_SHIPS) {
          offset = uVPAData::NUM_SHIPS;
        }
        while ((*rt::nn(uExtFeat::pv.fleetReport))[offset + 1] < 0 && offset > 0) {
          --offset;
        }
        break;
      }
      // home
      case 18176: {
        offset = 0;
        break;
      }
      // end
      case 20224: {
        offset = uVPAData::NUM_SHIPS - shpscr;
        while ((*rt::nn(uExtFeat::pv.fleetReport))[offset + shpscr] < 0 && offset > 0) {
          --offset;
        }
        break;
      }
      }
    } while (!(chh == 27));
    // TCombat unit for pictures
    uTCombat::TCombatFinish();
    uVPAData::LockReservedMemory();
    if (uScreen::c.BadVideoOrMouse) {
      uScreen::PortRestoreCrtMode();
    }
    if (!uVPAData::c.useSVGA) {
      if (uVPAData::c.customBGI) {
        uScreen::PortSetGraphMode(uVPAData::v.bgiMode);
      } else {
        uScreen::PortSetGraphMode(uptcgraph::VGAHi);
      }
    }
    uScreen::c.helpscr = 0;
    uScreen::DrawRightScreen();
    uScreen::MoveMouseTo(mx, my);
    uMouse::c.MouseDisabled = false;
    uScreen::MouseOn();
    uScreen::ResetMouse();
    rt::freemem((void*)uExtFeat::pv.fleetReport);
    if (uVPAData::c.lock != 0) {
      uVPAData::c.force = uVPAData::c.lock;
      uScreen::c.ForceKey = 13;
    }
    uVPA2::DrawMap(true);
  }
};
void ShowFleetReport() {
  ShowFleetReport_F f_{};
  f_.run();
}

// *****************************************************************************
// ** territory **
void ResetDummyShip(uVPAData::SRec* s) {
  if ((s == nullptr || rt::nn(s)->hull < 1) || rt::nn(s)->hull > uVPAData::NUM_HULLS) {
    return;
  }
  // set all but hull which must be set priot to this
  {
    auto& w47 = (*rt::nn(s));
    w47.when = uVPAData::v.turn;
    w47.owner = uVPAData::v.player;
    rt::cassign(w47.fcode, rt::lit("aaa"));
    w47.warp = 9;
    w47.wx = 0;
    w47.wy = 0;
    w47.x = 1500;
    w47.y = 1500;
    w47.El = 9;
    w47.Wl = 9;
    w47.Tl = 9;
    w47.TFnum = 0;
    w47.weapons = uVPAData::v.Hulls[w47.hull].weapons;
    w47.bays = uVPAData::v.Hulls[w47.hull].bays;
    w47.launchers = uVPAData::v.Hulls[w47.hull].launchers;
    w47.mission = 5;
    w47.enemy = 0;
    w47.tow_ship = 0;
    w47.damage = 0;
    w47.crew = uVPAData::v.Hulls[w47.hull].crew;
    w47.colonists = 0;
    rt::cassign(w47.name, rt::lit("                    "));
    w47.fuel = uVPAData::v.Hulls[w47.hull].fuel;
    w47.T = 0;
    w47.D = 0;
    w47.M = 0;
    w47.Sup = 0;
    w47.CN = 0;
    w47.CT = 0;
    w47.CD = 0;
    w47.CM = 0;
    w47.CC = 0;
    w47.CS = 0;
    w47.CPl = 0;
    w47.TN = 0;
    w47.TT = 0;
    w47.TD = 0;
    w47.TN = 0;
    w47.TC = 0;
    w47.TS = 0;
    w47.TSh = 0;
    w47.intr_ship = 0;
    w47.credits = 0;
  }
}

void InitConnectionData() {
  i16 i;
  // Create a dummy ship. Any one which can fly 81ly without grav. will do.
  rt::new_(uExtFeat::pv.dummyShip);
  for (rt::Up f68(i, 1, uVPAData::NUM_HULLS); f68.go; f68.next()) {
    rt::nn(uExtFeat::pv.dummyShip)->hull = i;
    rt::nn(uExtFeat::pv.dummyShip)->owner = uVPAData::v.player;
    if (!uVPAData::IsShipFunc((*rt::nn(uExtFeat::pv.dummyShip)), uVPAData::hfGravitonic) && uVPAData::v.Hulls[i].mass < 300 && uVPAData::v.Hulls[i].fuel > 200) {
      break;
    }
  }
  uExtFeat::ResetDummyShip(uExtFeat::pv.dummyShip);
  // Init connection data structure.
  rt::new_(uExtFeat::pv.pCon);
  for (rt::Up f69(i, 1, uVPAData::NUM_PLANETS); f69.go; f69.next()) {
    (*rt::nn(uExtFeat::pv.pCon))[i] = nullptr;
  }
  uExtFeat::pv.pConDist = -1;
  uExtFeat::pv.pConDistIsWarp = false;
  uExtFeat::pv.pConTurn = -1;
}

void DisposeConnectionData() {
  i16 i;
  for (rt::Up f70(i, 1, uVPAData::NUM_PLANETS); f70.go; f70.next()) {
    if ((*rt::nn(uExtFeat::pv.pCon))[i] != nullptr) {
      rt::freemem((void*)(*rt::nn(uExtFeat::pv.pCon))[i]);
    }
    (*rt::nn(uExtFeat::pv.pCon))[i] = nullptr;
  }
  rt::freemem((void*)uExtFeat::pv.pCon);
}

struct BuildConnectionData_F {
  i32 dist;
  Bool dist_is_warp;
  i16 i;
  i16 j;
  i16 n;
  void AddNeighbor(i16 p1, i16 p2) {
    i16 n;
    if ((*rt::nn(uExtFeat::pv.pCon))[p1] == nullptr || (*rt::nn(uExtFeat::pv.pCon))[p2] == nullptr) {
      return;
    }
    for (rt::Up f71(n, 1, uExtFeat::MAX_NEIGHBORS); f71.go; f71.next()) {
      if (rt::nn((*rt::nn(uExtFeat::pv.pCon))[p1])->neighbor[n] == -1) {
        rt::nn((*rt::nn(uExtFeat::pv.pCon))[p1])->neighbor[n] = p2;
        break;
      }
    }
    for (rt::Up f72(n, 1, uExtFeat::MAX_NEIGHBORS); f72.go; f72.next()) {
      if (rt::nn((*rt::nn(uExtFeat::pv.pCon))[p2])->neighbor[n] == -1) {
        rt::nn((*rt::nn(uExtFeat::pv.pCon))[p2])->neighbor[n] = p1;
        break;
      }
    }
  }
  i16 TimeToTravel(i16 x1, i16 y1, i16 x2, i16 y2, i16 speed) {
    i16 burn;
    i16 time;
    i16 dx;
    i16 dy;
    i16 TimeToTravel_r;
    dx = x2 - x1;
    dy = y2 - y1;
    if (uScreen::c.MapWrap) {
      while (2 * dx > uScreen::c.MapSize) {
        dx = dx - uScreen::c.MapSize;
      }
      while (2 * dx < -uScreen::c.MapSize) {
        dx = dx + uScreen::c.MapSize;
      }
      while (2 * dy > uScreen::c.MapSize) {
        dy = dy - uScreen::c.MapSize;
      }
      while (2 * dy < -uScreen::c.MapSize) {
        dy = dy + uScreen::c.MapSize;
      }
    }
    uExtFeat::ResetDummyShip(uExtFeat::pv.dummyShip);
    {
      auto& w48 = (*rt::nn(uExtFeat::pv.dummyShip));
      w48.x = x1;
      w48.y = y1;
      w48.wx = dx;
      w48.wy = dy;
      w48.warp = speed;
    }
    uVPAData::CalcMovement(uExtFeat::pv.dummyShip, nullptr, burn, time);
    TimeToTravel_r = time;
    return TimeToTravel_r;
  }
  Bool IsConnected(i16 x1, i16 y1, i16 x2, i16 y2, i16 d, Bool dist_is_warp, Bool Gravity) {
    i16 i;
    i16 j;
    i16 dist;
    i16 d1;
    Bool IsConnected_r;
    IsConnected_r = false;
    if (dist_is_warp) {
      dist = d * d;
    } else {
      dist = d;
    }
    d1 = rt::round_(rt::sqrt_((double)uVPAData::Distance2(x1, y1, x2, y2)));
    if (d1 <= dist) {
      IsConnected_r = true;
    } else if (!Gravity && d1 - 1 <= dist && dist_is_warp) {
      IsConnected_r = TimeToTravel(x1, y1, x2, y2, d) <= 1;
    } else if (Gravity && d1 - uVPAData::c.GravityRange - 1 <= dist) {
      // trial-and-error through warp well
      for (rt::Up f73(i, -uVPAData::c.GravityRange, uVPAData::c.GravityRange); f73.go; f73.next()) {
        for (rt::Up f74(j, -uVPAData::c.GravityRange, uVPAData::c.GravityRange); f74.go; f74.next()) {
          if (i != 0 || j != 0) {
            if ((uVPAData::c.RoundWells && (i64)(i * i) + j * j <= uVPAData::c.GravityRange * uVPAData::c.GravityRange) || (!uVPAData::c.RoundWells && rt::abs32(i) <= uVPAData::c.GravityRange && rt::abs32(j) <= uVPAData::c.GravityRange)) {
              if (IsConnected(x1, y1, x2 + i, y2 + j, d, dist_is_warp, false)) {
                IsConnected_r = true;
                return IsConnected_r;
              }
            }
          }
        }
      }
    }
    return IsConnected_r;
  }
  void run() {
    {
      auto& w49 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      // clear data
      for (rt::Up f75(i, 1, uVPAData::NUM_PLANETS); f75.go; f75.next()) {
        if ((*rt::nn(uExtFeat::pv.pCon))[i] != nullptr) {
          rt::freemem((void*)(*rt::nn(uExtFeat::pv.pCon))[i]);
        }
        if (w49.xyplan[i][1] == -1) {
          (*rt::nn(uExtFeat::pv.pCon))[i] = nullptr;
        } else {
          rt::new_((*rt::nn(uExtFeat::pv.pCon))[i]);
          rt::nn((*rt::nn(uExtFeat::pv.pCon))[i])->id = i;
          for (rt::Up f76(n, 1, uExtFeat::MAX_NEIGHBORS); f76.go; f76.next()) {
            rt::nn((*rt::nn(uExtFeat::pv.pCon))[i])->neighbor[n] = -1;
          }
        }
      }
      // build data
      for (rt::Up f77(i, 1, uVPAData::NUM_PLANETS); f77.go; f77.next()) {
        for (rt::Up f78(j, i + 1, uVPAData::NUM_PLANETS); f78.go; f78.next()) {
          if ((*rt::nn(uExtFeat::pv.pCon))[i] != nullptr && (*rt::nn(uExtFeat::pv.pCon))[j] != nullptr) {
            if (IsConnected(w49.xyplan[i][1], w49.xyplan[i][2], w49.xyplan[j][1], w49.xyplan[j][2], dist, dist_is_warp, uVPAData::c.Gravity)) {
              AddNeighbor(i, j);
            }
          }
        }
      }
    }
    uExtFeat::pv.pConDist = dist;
    uExtFeat::pv.pConDistIsWarp = dist_is_warp;
    uExtFeat::pv.pConTurn = rt::nn(uVPAData::v.TTurn)->turn;
  }
};
void BuildConnectionData(i32 dist, Bool dist_is_warp) {
  BuildConnectionData_F f_{dist, dist_is_warp};
  f_.run();
}

Bool IsNeighbor(i16 p1, i16 p2, i16 dist, Bool dist_is_warp) {
  i16 n;
  Bool IsNeighbor_r;
  if (((dist != uExtFeat::pv.pConDist || (dist_is_warp && !uExtFeat::pv.pConDistIsWarp)) || (!dist_is_warp && uExtFeat::pv.pConDistIsWarp)) || rt::nn(uVPAData::v.TTurn)->turn != uExtFeat::pv.pConTurn) {
    uExtFeat::BuildConnectionData(dist, dist_is_warp);
  }
  IsNeighbor_r = false;
  if ((*rt::nn(uExtFeat::pv.pCon))[p1] != nullptr && (*rt::nn(uExtFeat::pv.pCon))[p2] != nullptr) {
    for (rt::Up f79(n, 1, uExtFeat::MAX_NEIGHBORS); f79.go; f79.next()) {
      if (rt::nn((*rt::nn(uExtFeat::pv.pCon))[p1])->neighbor[n] == p2) {
        IsNeighbor_r = true;
        break;
      }
    }
  }
  return IsNeighbor_r;
}

struct DrawTerritory_F {
  i16 i;
  static constexpr int radius = 84;
  i32 DistAbs2Scr(i32 dist) {
    i32 DistAbs2Scr_r;
    DistAbs2Scr_r = rt::idiv((i64)dist * uScreen::v.ratio2, uScreen::v.ratio1);
    return DistAbs2Scr_r;
  }
  i32 DistScr2Abs(i32 dist) {
    i32 DistScr2Abs_r;
    DistScr2Abs_r = rt::idiv((i64)dist * uScreen::v.ratio1, uScreen::v.ratio2);
    return DistScr2Abs_r;
  }
  i32 PlanetDist2(i16 x, i16 y, i16 p) {
    i32 PlanetDist2_r;
    {
      auto& w50 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      PlanetDist2_r = uVPAData::Distance2(x, y, w50.xyplan[p][1], w50.xyplan[p][2]);
    }
    return PlanetDist2_r;
  }
  void DrawPlanet(i16 p) {
    i16 xp;
    i16 yp;
    i16 x1;
    i16 y1;
    i16 x2;
    i16 y2;
    i16 xr;
    i16 yr;
    i16 i;
    i16 j;
    i16 n;
    Bool put;
    i32 pdist2;
    {
      auto& w51 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      // ignore planets without owner info
      if (w51.planet[p] == nullptr || rt::nn(w51.planet[p])->owner < 1) {
        return;
      }
      // ignore old information about own planets
      if (uVPAData::v.turn != rt::nn(w51.planet[p])->when && rt::nn(w51.planet[p])->owner == uVPAData::v.player) {
        return;
      }
      uScreen::Abs2Scr(w51.xyplan[p][1], w51.xyplan[p][2], xp, yp);
      x1 = xp - radius;
      y1 = yp - radius;
      x2 = xp + radius;
      y2 = yp + radius;
      if ((((x1 >= 0 && x1 < uScreen::SMX + 1 && y1 >= 0 && y1 < 480) || (x2 >= 0 && x2 < uScreen::SMX + 1 && y2 >= 0 && y2 < 480)) || (x2 >= 0 && x2 < uScreen::SMX + 1 && y1 >= 0 && y1 < 480)) || (x1 >= 0 && x1 < uScreen::SMX + 1 && y2 >= 0 && y2 < 480)) {
        // at least part of this planet's territory will be on screen
        for (rt::Up f80(i, x1, x2); f80.go; f80.next()) {
          for (rt::Up f81(j, y1, y2); f81.go; f81.next()) {
            // if ((i+j) mod 2 = 0) then begin
            uScreen::Scr2Abs(i, j, xr, yr);
            pdist2 = PlanetDist2(xr, yr, p);
            if (pdist2 <= 7056) {
              put = true;
              for (rt::Up f82(n, 1, uExtFeat::MAX_NEIGHBORS); f82.go; f82.next()) {
                if (rt::nn((*rt::nn(uExtFeat::pv.pCon))[p])->neighbor[n] > 0 && w51.planet[rt::nn((*rt::nn(uExtFeat::pv.pCon))[p])->neighbor[n]] != nullptr && rt::nn(w51.planet[rt::nn((*rt::nn(uExtFeat::pv.pCon))[p])->neighbor[n]])->owner > 0 && (rt::nn(w51.planet[rt::nn((*rt::nn(uExtFeat::pv.pCon))[p])->neighbor[n]])->when == uVPAData::v.turn || rt::nn(w51.planet[rt::nn((*rt::nn(uExtFeat::pv.pCon))[p])->neighbor[n]])->owner != uVPAData::v.player) && PlanetDist2(xr, yr, rt::nn((*rt::nn(uExtFeat::pv.pCon))[p])->neighbor[n]) < pdist2) {
                  put = false;
                  break;
                }
              }
              if (put) {
                uptcgraph::PutPixel(i, j, uExtFeat::pc.DrawTerritory_RaceColor[rt::nn(w51.planet[p])->owner]);
              }
            }
          }
        }
      }
    }
  }
  void run() {
    if ((168 != uExtFeat::pv.pConDist || uExtFeat::pv.pConDistIsWarp) || rt::nn(uVPAData::v.TTurn)->turn != uExtFeat::pv.pConTurn) {
      uExtFeat::BuildConnectionData(168, false);
    }
    uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
    uScreen::MouseOff();
    for (rt::Up f83(i, 1, uVPAData::NUM_PLANETS); f83.go; f83.next()) {
      if ((*rt::nn(uExtFeat::pv.pCon))[i] != nullptr) {
        DrawPlanet(i);
      }
    }
    uScreen::MouseOn();
  }
};
void DrawTerritory() {
  DrawTerritory_F f_{};
  f_.run();
}

// *****************************************************************************
// ** hooks **
void ExtFeatKeyHook(u16 ch) {
  i16 i;
  i16 j;
  uExtFeat::Note* tmpNote;
  Bool isTmp;
  // OutTextXY(MX0,48,NStr(ch));
  switch (ch) {
  // #
  case 35: {
    if (uVPAData::v.turn == uVPAData::c.today) {
      uVPA2::MouseMove();
      uExtFeat::ShowQAOverview(7);
    }
    break;
  }
  // ~v
  case 12032: {
    if (uVPAData::v.turn == uVPAData::c.today) {
      uVPA2::MouseMove();
      uExtFeat::ShowQAOverview(8);
    }
    break;
  }
  // ^a
  case 1: {
    if (uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today) {
      if (uVPAData::c.ltype == uVPAData::LockS && uScreen::c.showS && rt::nn(uVPAData::v.lship)->owner == uVPAData::v.player) {
        uExtFeat::SetActList(uVPAData::c.lock, true);
      } else if (uVPAData::v.lplan != nullptr) {
        if (uVPAData::c.ltype == uVPAData::LockP && rt::nn(uVPAData::v.lplan)->owner == uVPAData::v.player && rt::nn(uVPAData::v.lplan)->when == uVPAData::v.turn) {
          if (uVPAData::v.lbase == nullptr) {
            uExtFeat::SetActList(uVPAData::c.lock, true);
          } else {
            uExtFeat::SetActList(uVPAData::c.lock & uVPAData::LockLo | uVPAData::LockB, true);
          }
        }
      }
      uVPAData::c.force = uVPAData::c.lock;
      uScreen::c.ForceKey = 13;
    }
    break;
  }
  // ^d
  case 4: {
    if (uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today) {
      if (uVPAData::c.ltype == uVPAData::LockS && uScreen::c.showS && rt::nn(uVPAData::v.lship)->owner == uVPAData::v.player) {
        uExtFeat::SetActList(uVPAData::c.lock, false);
      } else if (uVPAData::v.lplan != nullptr) {
        if (uVPAData::c.ltype == uVPAData::LockP && rt::nn(uVPAData::v.lplan)->owner == uVPAData::v.player && rt::nn(uVPAData::v.lplan)->when == uVPAData::v.turn) {
          if (uVPAData::v.lbase == nullptr) {
            uExtFeat::SetActList(uVPAData::c.lock, false);
          } else {
            uExtFeat::SetActList(uVPAData::c.lock & uVPAData::LockLo | uVPAData::LockB, false);
          }
        }
      }
      uVPAData::c.force = uVPAData::c.lock;
      uScreen::c.ForceKey = 13;
    }
    break;
  }
  // _j
  case 74: {
    if (uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr && uVPAData::v.lbase == nullptr) {
      if (uScreen::c.ShowMaxPop) {
        uExtFeat::c.ShowColonistPrediction = false;
        uScreen::c.ShowMaxPop = false;
      } else if (uExtFeat::c.ShowColonistPrediction) {
        uScreen::c.ShowMaxPop = true;
        uExtFeat::c.ShowColonistPrediction = false;
      } else {
        uExtFeat::c.ShowColonistPrediction = true;
      }
      uVPAData::c.force = uVPAData::c.lock;
      uScreen::c.ForceKey = 13;
    }
    break;
  }
  // _l
  case 76: {
    uScreen::c.showL = !uScreen::c.showL;
    uScreen::WriteShows();
    uVPA2::MouseMove();
    uVPA2::DrawMap(uAuxF::Yes);
    break;
  }
  // ^l
  case 12: {
    uExtFeat::ShowConnections();
    break;
  }
  // 4.1.73: A6 - on layer B, too (the homeworld is Ctrl-J now)
  // ^b
  case 2: {
    if (uVPAData::c.ltype == uVPAData::LockP) {
      uExtFeat::Borgculator();
    }
    break;
  }
  // ^c
  case 3: {
    uVPA2::DrawMap(uAuxF::No);
    break;
  }
  // ^n
  case 14: {
    if (uVPAData::c.lock > 0 && (uVPAData::c.ltype == uVPAData::LockP || uVPAData::c.ltype == uVPAData::LockS)) {
      uExtFeat::ShowNote(uVPAData::c.lock);
    }
    break;
  }
  // ^f10
  case 26368: {
    uExtFeat::WriteResourceStats();
    break;
  }
  // ^f11
  case 35072: {
    uExtFeat::ShowFleetReport();
    break;
  }
  // ~i
  case 5888: {
    uExtFeat::IonStormWayPoint();
    break;
  }
  // 1.0.34: Alt-Shift-E is gone, its points are red ones of Alt-E
  // ~e
  case 4608: {
    if (!uVPA2::WebAltE()) {
      uExtFeat::EscapeShip();
    }
    break;
  }
  // 4.1.29; 4.1.57: in a web/mine field by the pointer
  // ~o
  case 6144: {
    uExtFeat::SetIonStormColors();
    break;
  }
  // ^e
  case 5: {
    uExtFeat::DrawTerritory();
    uVPA2::DrawMap(false);
    break;
  }
  }
}

void ExtFeatInfoDisplayHook() {
  uVPAData::PRec* p;
  uVPAData::SRec* sh;
  i16 number;
  i32 tmp;
  i32 tmp2;
  u8 b;
  number = uVPAData::c.lock & uVPAData::LockLo;
  if (number == 0 || number > uVPAData::NUM_PLANETS) {
    return;
  }
  if (uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lbase != nullptr) {
  } else if (uVPAData::c.ltype == uVPAData::LockP) {
    // display estimated colonists for next turn
    // Quapla DA-Code
    if (uExtFeat::c.ShowColonistPrediction) {
      p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[number];
      if (p != nullptr && rt::nn(p)->owner == uVPAData::v.player) {
        uScreen::Clear(uScreen::MX0, 216, uScreen::SRX, 223);
        tmp2 = (i64)rt::nn(p)->colonists + uExtFeat::ColonistGrowth(p, number, tmp);
        if (tmp2 > 0) {
          uptcgraph::SetColor(uptcgraph::Green);
        } else {
          uptcgraph::SetColor(uptcgraph::LightRed);
        }
        uptcgraph::OutTextXY(uScreen::MX0, 216, rt::cat(rt::lit(" Next : "), rt::sv(uStrF::NStr0(tmp2))));
      }
    }
    // indicate note on this object
    if (uExtFeat::HasNote(uVPAData::c.lock)) {
      uExtFeat::DrawNoteIcon(uScreen::SRX - 24, 72, uAuxF::IIF(uExtFeat::GetActList(uVPAData::c.lock), uExtFeat::NoteIconColorInactive, uExtFeat::NoteIconColor));
    }
  } else if (uVPAData::c.ltype == uVPAData::LockS) {
    if (uExtFeat::c.ShowScoreValue) {
      sh = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[number];
      if (sh != nullptr && rt::nn(sh)->owner == uVPAData::v.player && rt::nn(sh)->when == uVPAData::v.turn) {
        uScreen::Clear(uScreen::MX0, 248, uScreen::SRX, 255);
        uptcgraph::SetColor(uptcgraph::DarkGray);
        uptcgraph::OutTextXY(uScreen::MX0, 248, rt::cat(rt::sv(uExtFeat::pc.ScoringMethodLabels[uExtFeat::GetScoringMethod()]), rt::lit(": "), rt::sv(uStrF::NStr0(uExtFeat::GetShipScoreCurrent(sh)))));
      }
    }
    // indicate note on this object
    if (uExtFeat::HasNote(uVPAData::c.lock)) {
      uExtFeat::DrawNoteIcon(uScreen::SRX - 24, 72, uAuxF::IIF(uExtFeat::GetActList(uVPAData::c.lock), uExtFeat::NoteIconColorInactive, uExtFeat::NoteIconColor));
    }
  }
}

void ExtFeatChangeDataHook(uVPAData::xtype xt, i16 n) {
  if (uExtFeat::c.AutoDisapprove) {
    switch (xt) {
    case uVPAData::Sh: {
      uExtFeat::SetActList(uVPAData::LockS | n, false);
      break;
    }
    case uVPAData::Pl: {
      uExtFeat::SetActList(uVPAData::LockP | n, false);
      break;
    }
    case uVPAData::Ba: {
      uExtFeat::SetActList(uVPAData::LockB | n, false);
      break;
    }
    }
  }
}

void ExtFeatStartVPAHook() {
  // init array for planet connections
  uExtFeat::InitConnectionData();
  // handle DXC subscriptions
  if (uExtFeat::pc.PlayerRSTUnpacked) {
    uExtFeat::HandleDXCSubscriptions();
  }
}

void ExtFeatQuitVPAHook() {
  // dispoe array for planet connections
  uExtFeat::DisposeConnectionData();
}

void ExtFeatDrawMapBeginHook() {
  i16 xx;
  i16 yy;
  if (uScreen::c.showL) {
    if (uExtFeat::pc.tmpConnDist > 0) {
      // SetViewPort(0,0,SMX,479,ClipOn);
      if (uExtFeat::pc.tmpConnDist < 10) {
        uExtFeat::DrawConnections(uExtFeat::pc.tmpConnDist, uExtFeat::pc.cConn, true);
      } else {
        uExtFeat::DrawConnections(uExtFeat::pc.tmpConnDist, uExtFeat::pc.cConn, false);
      }
    } else {
      // DrawTerritory;
      if (uExtFeat::pc.ConnectionDist < 10) {
        uExtFeat::DrawConnections(uExtFeat::pc.ConnectionDist, uExtFeat::pc.cConn, true);
      } else {
        uExtFeat::DrawConnections(uExtFeat::pc.ConnectionDist, uExtFeat::pc.cConn, false);
      }
    }
  }
}

void ExtFeatDrawMapEndHook() {
}

void CGExtOpenGraphHook() {
  rt::PStr<255> s;
  i16 i;
  rt::sassign(s, rt::lit("CGExt 0.38"));
  i = (17 - s.len) / 2;
  uptcgraph::SetColor(uptcgraph::LightMagenta);
  uptcgraph::OutTextXY(uScreen::MX0 + i * 8, 256, s);
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
  uptcgraph::Line(uScreen::MX0 + i * 8, 264, uScreen::MX0 + i * 8 + s.len * 8, 264);
  uptcgraph::SetColor(uptcgraph::Cyan);
  uptcgraph::OutTextXY(uScreen::MX0, 272, rt::PStr<255>(rt::lit("Copyright (c) 2003")));
  uptcgraph::OutTextXY(uScreen::MX0, 284, rt::PStr<255>(rt::lit("   by C. Graefe   ")));
}

void ExtFeatSaveAllHook() {
  if (uExtFeat::pc.NoteDataChg) {
    uExtFeat::SaveNotes();
  }
}

// return true if line was handled here
struct ExtFeatReadConfigFileHook_F {
  rt::PStr<255> s;
  uConfig::cfgSec sec;
  u8 i;
  u8 j;
  uExtFeat::CGExtCfgKey key;
  rt::PStr<255> s1;
  Bool r;
  Bool ExtFeatReadConfigFileHook_r;
  Bool YesNo() {
    Bool YesNo_r;
    uStrF::Trim(s);
    uStrF::Upper(s);
    YesNo_r = (rt::cmp(rt::sv(s), rt::lit("YES")) == 0 || rt::cmp(rt::sv(s), rt::lit("ON")) == 0) || rt::cmp(rt::sv(s), rt::lit("RULEZ")) == 0;
    return YesNo_r;
  }
  Bool run() {
    ExtFeatReadConfigFileHook_r = false;
    r = false;
    if ((s[1] == '[' && s[rt::as<u8>(s)] == ']') || s[1] == '%') {
    } else if (sec < uConfig::sUnknown) {
      i = rt::pos(rt::lit("="), rt::sv(s));
      if (i == 0) {
        return ExtFeatReadConfigFileHook_r;
      }
      rt::sassign(s1, rt::sv(rt::copy(rt::sv(s), 1, i - 1)));
      uStrF::Trim(s1);
      uStrF::Upper(s1);
      rt::del(s, 1, i);
      uStrF::LTrim(s);
      key = (uExtFeat::CGExtCfgKey)uStrF::ItemPos(s1, (void*)&uExtFeat::pc.CGExtKeyNames);
      if (key < uExtFeat::kUnknown) {
        switch (sec) {
        case uConfig::sColor: {
          switch (key) {
          case uExtFeat::extCConnection: {
            uExtFeat::pc.cConn = uStrF::Value(rt::PStr<20>(rt::sv(s)));
            r = true;
            break;
          }
          }
          break;
        }
        case uConfig::sInterface: {
          switch (key) {
          case uExtFeat::extConnectionDist: {
            uExtFeat::pc.ConnectionDist = uStrF::Value(rt::PStr<20>(rt::sv(s)));
            r = true;
            break;
          }
          case uExtFeat::extShowMapBorder: {
            uExtFeat::c.ShowMapBorder = YesNo();
            r = true;
            break;
          }
          case uExtFeat::extShowColonistPrediction: {
            uExtFeat::c.ShowColonistPrediction = YesNo();
            r = true;
            if (uScreen::c.ShowMaxPop) {
              uExtFeat::c.ShowColonistPrediction = false;
            }
            break;
          }
          case uExtFeat::extShowCheckMark: {
            uExtFeat::c.ShowCheckMark = YesNo();
            r = true;
            break;
          }
          case uExtFeat::extShowScoreValue: {
            uExtFeat::c.ShowScoreValue = YesNo();
            r = true;
            break;
          }
          case uExtFeat::extAutoDisapprove: {
            uExtFeat::c.AutoDisapprove = YesNo();
            r = true;
            break;
          }
          case uExtFeat::extScoringMethod: {
            rt::sassign(uExtFeat::c.ScoringMethod, rt::sv(s));
            r = true;
            break;
          }
          case uExtFeat::extConfirmNotes: {
            uExtFeat::c.ConfirmNotes = YesNo();
            r = true;
            break;
          }
          case uExtFeat::extShipNames: {                     // 1.0.52
            uStrF::Trim(s);
            rt::sassign(uExtFeat::c.ShipNames, rt::sv(s));
            r = true;
            break;
          }
          case uExtFeat::extVcrResultFirst: {                // 1.0.51
            uTCombat::c.ResultFirst = YesNo();
            r = true;
            break;
          }
          case uExtFeat::extStickyMouseRange: {
            uScreen::c.StickyMouseRange = uStrF::Value(rt::PStr<20>(rt::sv(s)));
            // 4.1.71: VPA-Linux f25c5ad
            if (uScreen::c.StickyMouseRange < 0) {
              uScreen::c.StickyMouseRange = 0;
            }
            if (uScreen::c.StickyMouseRange > 100) {
              uScreen::c.StickyMouseRange = 100;
            }
            r = true;
            break;
          }
          case uExtFeat::extNuCloakFuelModel: {
            uStrF::Trim(s);
            uStrF::Upper(s);
            // 4.1.76: Client (default) or Host
            uVPAData::c.NuCloakFuelHost = rt::cmp(rt::sv(s), rt::lit("HOST")) == 0;
            r = true;
            break;
          }
          }
          break;
        }
        }
      }
    }
    ExtFeatReadConfigFileHook_r = r;
    return ExtFeatReadConfigFileHook_r;
  }
};
Bool ExtFeatReadConfigFileHook(rt::PStr<255> s, uConfig::cfgSec sec) {
  ExtFeatReadConfigFileHook_F f_{s, sec};
  return f_.run();
}

// return true if message was handled here
// 4.1.36: planets.nu - the victory countdown from the host message
void VictoryFromMessage(const uMessages::Msg& m) {
  rt::PStr<255> all;
  i16 l;
  i16 p;
  i16 n;
  i16 code;
  rt::Text t;
  Bool mine;
  if (!uVPAData::v.Addon.NU) {
    return;
  }
  all.len = 0;
  for (rt::Up f84(l, 1, m.lines); f84.go; f84.next()) {
    if (all.len < 200) {
      rt::sassign(all, rt::cat(rt::sv(all), rt::lit(" "), rt::sv(m.text[l])));
    }
  }
  p = rt::pos(rt::lit(" more turn"), rt::sv(all));
  if (p == 0 || (rt::pos(rt::lit("win"), rt::sv(all)) == 0 && rt::pos(rt::lit("victor"), rt::sv(all)) == 0)) {
    return;
  }
  l = p - 1;
  while (l > 0 && rt::in(all[l], {{'0','9'}})) {
    --l;
  }
  rt::val(rt::sv(rt::copy(rt::sv(all), l + 1, p - l - 1)), n, code);
  if (code != 0 || n < 1) {
    return;
  }
  mine = rt::pos(rt::lit("You currently control"), rt::sv(all)) > 0;
  if (rt::ioresult() != 0) {
    ;
  }
  rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64WIN"), rt::sv(uStrF::NStr(uVPAData::v.player)), rt::lit(".INI")));
  rt::rewrite(t);
  if (rt::ioresult() != 0) {
    return;
  }
  rt::writeln(t, {rt::fs(rt::lit("; planets.nu victory countdown, from the host message - written by VPA64"))});
  rt::iochk();
  rt::writeln(t, {rt::fs(rt::lit("Turn=")), rt::fi(uVPAData::c.today)});
  rt::iochk();
  rt::writeln(t, {rt::fs(rt::lit("Turns=")), rt::fi(n)});
  rt::iochk();
  rt::writeln(t, {rt::fs(rt::lit("Mine=")), rt::fi(uAuxF::IIF(mine, 1, 0))});
  rt::iochk();
  rt::close(t);
  rt::iochk();
}

Bool ExtFeatReadMessagesHook(u8 sender, uMessages::Msg m) {
  i16 i;
  u8 l;
  rt::PStr<40> s;
  Bool ExtFeatReadMessagesHook_r;
  ExtFeatReadMessagesHook_r = false;
  uExtFeat::VictoryFromMessage(m);
  // 4.1.36
  // writeln('-->'+m.text[5]);
  for (rt::Up f85(l, 1, m.lines); f85.go; f85.next()) {
    rt::sassign(s, rt::sv(m.text[l]));
    uStrF::Trim(rt::as<rt::PStr<255>>(s));
    if (uStrF::StrCmp(s, rt::PStr<40>(uExtFeat::TransmissionMarker), uStrF::RLen(rt::PStr<255>(uExtFeat::TransmissionMarker))) && l <= m.lines - 2 && uStrF::StrCmp(m.text[l + 2], rt::PStr<40>(rt::lit("OBJECT: Statistic T")), 19)) {
      uExtFeat::ExtFeatParseData(sender, m, l);
      ExtFeatReadMessagesHook_r = true;
      return ExtFeatReadMessagesHook_r;
    }
  }
  return ExtFeatReadMessagesHook_r;
}

void ExtFeatReadDataHook() {
  i16 r;
  uExtFeat::LoadNotes();
  for (rt::Up f86(r, 1, 11); f86.go; f86.next()) {
    if (uExtFeat::PtrFileDamaged(rt::cat(rt::lit("VPA64STA"), rt::sv(uStrF::NStr0(r)), rt::lit(".DAT")), uAuxF::No)) {
      uExtFeat::InitWarning(rt::cat(rt::lit("Statistics file VPA64STA"), rt::sv(uStrF::NStr0(r)), rt::lit(".DAT is damaged: not read, left as it is")));
    }
  }
}

void ExtFeatBuildingWriteCalcHook(i16 Hn, i16 En, i16 blW, i16 Wn, i16 blT, i16 Tn) {
  uExtFeat::ScoringMethodKey sm;
  if (uVPAData::v.Addon.NU) {                              // 1.0.50: no AScore there: the priority points of the chosen hull
    if (i16 kill = 0, build = 0; uNuRules::HullPoints(Hn, kill, build)) {
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
      uptcgraph::SetWriteMode(uptcgraph::NormalPut);
      uptcgraph::Line(0, 469, 183, 469);
      uScreen::Clear(0, 472, 182, 479);
      uptcgraph::OutTextXY(0, 472, rt::cat(rt::lit("PP: kill "), rt::sv(uStrF::NStr0(kill)), rt::lit(", build "), rt::sv(uStrF::NStr0(build))));
    }
    return;
  }
  sm = uExtFeat::GetScoringMethod();
  if (sm < uExtFeat::smUnknown) {
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::SetWriteMode(uptcgraph::NormalPut);
    uptcgraph::Line(0, 469, 183, 469);
    uScreen::Clear(0, 472, 182, 479);
    uptcgraph::OutTextXY(0, 472, rt::cat(rt::sv(uExtFeat::pc.ScoringMethodLabels[sm]), rt::lit(": "), rt::sv(uStrF::NStr0(uExtFeat::GetShipScoreEmpty(Hn, En, blW, Wn, blT, Tn))), rt::lit(" ("), rt::sv(uStrF::NStr0(uExtFeat::GetShipScoreTotal(Hn, En, blW, Wn, blT, Tn))), rt::lit(")")));
  }
}

void ExtFeatUnpackRSTEndHook(i16 race) {
  i16 i;
  if (race == uVPAData::v.player) {
    uExtFeat::pc.PlayerRSTUnpacked = true;
  }
}

int NamesMode() {
  rt::PStr<30> t = uExtFeat::c.ShipNames;
  uStrF::Upper(rt::as<rt::PStr<255>>(t));
  return t.len == 0 || rt::cmp(rt::sv(t), rt::lit("OWN")) == 0 ? 0 : rt::cmp(rt::sv(t), rt::lit("CLEAR")) == 0 ? 1 : rt::cmp(rt::sv(t), rt::lit("RANDOM")) == 0 ? 2 : 3;
}

// 1.0.52: own ships that are still called like their hull get no name, a random one or the text.  Names given by the player stay
void HideNames() {
  const int mode = NamesMode();
  uVPAData::TRec* t = uVPAData::v.TTurn;
  if (mode == 0 || !uVPAData::c.RWMode || !uVPAData::c.DFiles || t == nullptr || t != uVPAData::c.TEnd || t->data == nullptr || uVPAData::v.turn != uVPAData::c.today) {
    return;
  }
  for (i16 i = 1; i <= uVPAData::NUM_SHIPS; i++) {
    uVPAData::SRec* h = t->data->ship[i];
    if (h == nullptr || h->owner != uVPAData::v.player || h->when != uVPAData::c.today || h->hull < 1 || h->hull > uVPAData::NUM_HULLS) {
      continue;
    }
    rt::PStr<255> name(rt::sv(h->name)), hull(uVPA2::HullTitle(h->hull)), full(uVPA2::FullName(*h, i));
    while (name.len > 0 && name[name.len] == ' ') {
      name.len--;
    }
    uStrF::Upper(name);
    uStrF::Upper(hull);
    uStrF::Upper(full);
    const Bool plain = name.len > 0 && (rt::cmp(rt::sv(full), rt::sv(hull)) == 0 || (name.len >= 19 && full.len <= 20 && rt::cmp(rt::sv(rt::copy(rt::sv(hull), 1, name.len)), rt::sv(name)) == 0));
    const Bool serial = rt::pos(rt::lit("SERIAL #"), rt::sv(name)) == 1;
    if (!plain && !(name.len == 0 && mode != 1) && !(serial && mode != 2)) {
      continue;
    }
    rt::PStr<255> n;
    if (mode == 2) {
      rt::sassign(n, rt::lit("Serial #"));
      for (int k = 0; k < 12; k++) {
        rt::sassign(n, rt::cat(rt::sv(n), rt::chs(uVPAData::c.FCChar[rt::random32(36)])));
      }
    } else if (mode == 3) {
      rt::sassign(n, rt::sv(uExtFeat::c.ShipNames));
    }
    if (uVPAData::v.Addon.NU) {
      uNuGame::SetShipName(i, n);
    }
    for (int k = 1; k <= 20; k++) {
      h->name[k] = k <= n.len ? n[k] : ' ';
    }
    uVPAData::ChangeData(uVPAData::Sh, i);
  }
}
void init_() {
}

void fini_() {
}
void reset_() {
  rt::reinit(c);
  rt::reinit(pv);
  rt::reinit(pc);
}
}}
