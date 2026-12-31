// Part of GodPlanets. First version translated from vpa64/src/vpa/vcs.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include "VCS.h"
#include "AuxF.h"
#include "Building.h"
#include "ccFileUtil.h"
#include "Config.h"
#include "ConfigIO.h"
#include "Details.h"
#include "Dos.h"
#include "ExtFeat.h"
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
namespace uVCS {
struct VRec;
constexpr int VRSize = 48;
constexpr int RY = 200;
constexpr int RX = 20;
constexpr int RFBase = 23;
constexpr int INISize = 103;
constexpr int VCStPos = 96;
constexpr int VCSpPos = 99;
using CArr20 = rt::Arr<Char,1,20>;
#pragma pack(push,1)
struct VRec {
  i16 shpw;
  uVCS::CArr20 name;
  i16 dam, crew;
  i16 w0;
  u16 owner;
  u16 pic;
  i16 Wl, weaps, bays, Tl, TFn, launs;
  i16 shld;
  u8 El;
  u8 hull;
};
#pragma pack(pop)
static_assert(sizeof(VRec)==48);
#pragma pack(push,1)
struct PV {
  rt::Arr<rt::Arr<Char,1,6>,1,10> WName;
  Bool SimFOn;
  void* SimFA;
  void* SimFB;
  void* SimFPl;
  void* SimFBs;
  i16 SimFN;
  i16 SimFRes;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  rt::Arr<i16,0,1> SX = {{16, 304}};
  rt::Arr<rt::Arr<Char,1,6>,1,5> RName = {{rt::tochars<rt::Arr<Char,1,6>>(rt::lit("Fed")), rt::tochars<rt::Arr<Char,1,6>>(rt::lit("Lizard")), rt::tochars<rt::Arr<Char,1,6>>(rt::lit("Usual")), 
        rt::tochars<rt::Arr<Char,1,6>>(rt::lit("Fasc.")), rt::tochars<rt::Arr<Char,1,6>>(rt::lit("Privat"))}};
  uVCS::CArr20 PBName1 = rt::tochars<uVCS::CArr20>(rt::lit("PLANET WITH BASE    "));
  uVCS::CArr20 PBName2 = rt::tochars<uVCS::CArr20>(rt::lit("PLANET WITHOUT BASE "));
  rt::Arr<u8,1,12> RFPlan = {{1, 2, 3, 4, 24, 25, 26, 39, 40, 41, 42, 43}};
  u8 RR = 1;
  rt::Arr<u8,0,1> halpha = {{0, 0}};
  rt::Arr<Char,1,12> VPAVCR = rt::tochars<rt::Arr<Char,1,12>>(rt::lit("VPA64VCR.INI"));
  rt::Arr<Char,1,5> WNSkipChars = rt::tochars<rt::Arr<Char,1,5>>(rt::lit("aeiou"));
  u8 VCNum = 2;
  Bool VCQuiet = false;
  rt::Arr<u8,0,1> CombatSimulation_PhSimLvl = {{0, 0}};
  i16 CombatSimulation_PhPlnTT = 1;
  i32 CombatSimulation_PhPlnBTC = 0;
  i16 CombatSimulation_PhTorpT = 0;
  i16 CombatSimulation_PhTorps0 = 0;
  i16 CombatSimulation_PhTorps1 = 0;
  Bool CombatSimulation_NuSimRad = uAuxF::No;
  rt::Arr<u8,0,1> CombatSimulation_NuSimSSG = {{0, 0}};
  // 1.0.31: ship or base at its own colony in neutrino radiation: 50 % more shield
  rt::Arr<Bool,0,1> NeutrinoSide = {{uAuxF::No, uAuxF::No}};
  rt::Arr<i16,1,9> CombatSimulation_SsgMass = {{1, 1, 2, 2, 13, 27, 85, 100, 150}};
  u16 CombatSimulation_PvSeed = 0;
  rt::Arr<Char,0,1> NuRules_side = {{'L', 'R'}};
  rt::Arr<i16,1,22> Frigate_fh = {{4, 10, 11, 33, 41, 64, 75, 89, 90, 1004, 1011, 1025, 1033, 1038, 1062, 1064, 2004, 2011, 2025, 3004, 3025, 3033}};
};
#pragma pack(pop)
static PC pc;

void InitVCR() {
  rt::File f;
  u8 i;
  rt::PStr<18> s;
  uVCS::pc.RR = rt::random32(118) + 1;
  if (uVPAData::OpenRW(f, rt::PStr<24>(rt::sv(uVCS::pc.VPAVCR)), uAuxF::No)) {
    if (rt::filesize(f) != uVCS::INISize) {
      uVPAData::CloseData(f);
      rt::erase(f);
    } else {
      rt::seek(f, uVCS::VCStPos);
      rt::blockread(f, &uVPAData::c.VCSet, 1);
      rt::seek(f, uVCS::VCSpPos);
      rt::blockread(f, &uVPAData::c.VCSpeed, 1);
      if (!rt::in(uVPAData::c.VCSpeed, {{1,9}})) {
        uVPAData::c.VCSpeed = 5;
      }
      uVPAData::CloseData(f);
    }
  }
  uVPAData::c.VCSpeed = 7;
  // 4.1.30: start with speed 7 and without sound
  uVPAData::c.VCSet = uVPAData::c.VCSet & -9;
  uVPAData::c.VCSet = uVPAData::c.VCSet | 2;
  // 4.1.56: and without animation - the result at once (V shows the fight)
  for (rt::Up f1(i, 1, 10); f1.go; f1.next()) {
    rt::sassign(s, rt::sv(uVPAData::v.Beams[i].name));
    uStrF::StrSubst(rt::as<rt::PStr<255>>(s), rt::PStr<20>(rt::lit("Heavy ")), rt::PStr<20>(rt::lit("H.")));
    if (rt::as<u8>(s) > 6 && rt::pos(rt::chs(s[6]), rt::sv(uVCS::pc.WNSkipChars)) != 0 && s[7] != ' ' && rt::pos(rt::chs(s[7]), rt::sv(uVCS::pc.WNSkipChars)) == 0) {
      rt::del(s, 6, 1);
    }
    // ('Laser ','X-Ray ','Plasma','Blastr','Positr','Disrup','H.Blas','Phaser','H.Disr','H.Phas');
    rt::move(&s[1], &uVCS::pv.WName[i][1], 6);
  }
}

struct CombatSimulation_F {
  rt::Arr<uVCS::VRec,0,1> v_;
  u8 sett;
  u8 wl0;
  u8 tl0;
  u8 el0;
  u8 rhull0;
  uVPAData::VCRData d;
  Bool result;
  i16 bfn;
  i16 alw_rnd;
  rt::PStr<79> nunote;
  i16 mx;
  i16 my;
  static constexpr int HeadX = 168;
  static constexpr int StartX = 200;
  static constexpr int StartY = 248;
  static constexpr int VersusX = 208;
  static constexpr int VersusY = 56;
  static constexpr int PromptY = 460;
  static constexpr int SettX = 496;
  static constexpr int SettY = 230;
  static constexpr int ResultX = 208;
  static constexpr int ResultY = 308;
  static constexpr int ResY = 320;
  static constexpr int ResGX = 15;
  static constexpr int ResGY = 330;
  static constexpr int ViewX = 216;
  static constexpr int ViewY = 272;
  // 4.0.29
  void InitVCS() {
    rt::File f;
    u8 sp0;
    u8 snd0;
    u8 anim0;
    snd0 = uVPAData::c.VCSet & 8;
    anim0 = uVPAData::c.VCSet & 2;
    // 4.1.56: animation stays as set in this run
    rt::fill(&v_, 96, (int)0);
    v_[uVPAData::Left].name[20] = ' ';
    v_[uVPAData::Right].name[20] = ' ';
    el0 = 0;
    alw_rnd = rt::random32(1000);
    if (uVPAData::OpenRW(f, rt::PStr<24>(rt::sv(uVCS::pc.VPAVCR)), uAuxF::No)) {
      rt::blockread(f, &v_, 96);
      rt::blockread(f, &uVPAData::c.VCSet, 1);
      uVPAData::c.VCSet = uVPAData::c.VCSet & -9 | snd0;
      uVPAData::c.VCSet = uVPAData::c.VCSet & -3 | anim0;
      // 4.1.56
      uVPAData::c.VCSet = uVPAData::c.VCSet & 254 | (u8)!uVPAData::c.FedCrew & 1;
      if (uVPAData::c.PHOST) {
        uVPAData::c.VCSet = uVPAData::c.VCSet | 4;
      }
      rt::blockread(f, &wl0, 1);
      if (!rt::in(wl0, {{1,10}})) {
        wl0 = 10;
      }
      rt::blockread(f, &tl0, 1);
      if (!rt::in(tl0, {{1,11}}) || (tl0 == 11 && !uVPAData::v.Addon.NU)) {
        tl0 = 10;
      }
      // 4.0.29
      rt::blockread(f, &sp0, 1);
      // 4.1.30: speed and sound stay as set in this run
      rt::blockread(f, &uVCS::pc.halpha, 2);
      if (!rt::in(uVCS::pc.halpha[uVPAData::Right], {{1,uVPAData::NUM_HULLS}})) {
        uVCS::pc.halpha[uVPAData::Left] = 1;
        uVCS::pc.halpha[uVPAData::Right] = 1;
      }
      rt::blockread(f, &rhull0, 1);
      if (!rt::in(rhull0, {{1,uVPAData::NUM_HULLS}})) {
        rhull0 = 1;
      }
      uVPAData::CloseData(f);
    }
  }
  // and after it
  Bool PhOn() {
    Bool PhOn_r;
    PhOn_r = uVPAData::c.PHOST && !uVPAData::v.Addon.NU;
    return PhOn_r;
  }
  i32 PhRound(double x) {
    i32 PhRound_r;
    if (x < 0.0) {
      PhRound_r = -rt::trunc_(-x + 0.5);
    } else {
      PhRound_r = rt::trunc_(x + 0.5);
    }
    return PhRound_r;
  }
  struct PhPl_F {
    CombatSimulation_F& up;
    uVPAData::LRtype lr;
    i16 p;
    i16 rc;
    i16 PhPl_r;
    i16 RC0(i16 p) {
      i16 RC0_r;
      if (rt::in(uVPAData::c.Race[p], {{1,1}, {2,2}, {5,5}})) {
        RC0_r = uVPAData::c.Race[p];
      } else {
        RC0_r = 3;
      }
      return RC0_r;
    }
    i16 run() {
      rc = up.v_[lr].owner;
      if (!rt::in(rc, {{1,1}, {2,2}, {5,5}})) {
        rc = 3;
      }
      if (uTCombat::c.PvcrSimPlayer[lr] >= 1 && uTCombat::c.PvcrSimPlayer[lr] <= 11 && RC0(uTCombat::c.PvcrSimPlayer[lr]) == rc) {
        PhPl_r = uTCombat::c.PvcrSimPlayer[lr];
        return PhPl_r;
      }
      PhPl_r = 1;
      for (rt::Down f2(p, 11, 1); f2.go; f2.next()) {
        if (RC0(p) == rc) {
          PhPl_r = p;
        }
      }
      return PhPl_r;
    }
  };
  i16 PhPl(uVPAData::LRtype lr) {
    PhPl_F f_{*this, lr};
    return f_.run();
  }
  Bool PhLvlOn() {
    Bool PhLvlOn_r;
    PhLvlOn_r = PhOn() && uVPAData::c.NumExperienceLevels > 0 && rt::cmp(rt::sv(uVPAData::v.PHOSTver), rt::lit("4")) >= 0;
    return PhLvlOn_r;
  }
  i16 PhLvl(uVPAData::LRtype lr) {
    i16 PhLvl_r;
    if (PhLvlOn()) {
      PhLvl_r = uAuxF::Min(uVCS::pc.CombatSimulation_PhSimLvl[lr], uAuxF::Min(uVPAData::c.NumExperienceLevels, 10));
    } else {
      PhLvl_r = 0;
    }
    return PhLvl_r;
  }
  i16 PhEMod(const uVPAData::IArr11& a, i16 lvl) {
    i16 PhEMod_r;
    if (lvl >= 1 && lvl <= 10) {
      PhEMod_r = a[lvl];
    } else {
      PhEMod_r = 0;
    }
    return PhEMod_r;
  }
  i32 PhESB(uVPAData::LRtype lr, Bool pln) {
    i32 b;
    i32 PhESB_r;
    b = 0;
    if (uVPAData::c.IsESBonus && (!pln || uVPAData::c.AllowESBonusAgainstPlanets)) {
      b = uVPAData::c.pESBonus[PhPl(lr)];
    }
    PhESB_r = (i64)b + PhEMod(uVPAData::c.EModEngineShieldBonusRate, PhLvl(lr));
    return PhESB_r;
  }
  i16 PhDamTech(i16 tech, i16 dmg) {
    i16 m;
    i16 PhDamTech_r;
    m = (100 - dmg) / 10;
    if (tech > m) {
      tech = m;
    }
    if (tech <= 0) {
      tech = 1;
    }
    PhDamTech_r = tech;
    return PhDamTech_r;
  }
  i16 PhPlnTorpType() {
    i32 ed;
    i32 t;
    i16 PhPlnTorpType_r;
    ed = (i32)v_[uVPAData::Right].shpw * (100 - uAuxF::Max(0, uAuxF::Min(v_[uVPAData::Right].dam, 100))) / 100;
    t = PhRound((double)rt::sqrt_((float)ed / 2.0f));
    if (v_[uVPAData::Right].crew != 0 && PhDamTech(uVCS::pc.CombatSimulation_PhPlnTT, v_[uVPAData::Right].Tl) > t) {
      t = PhDamTech(uVCS::pc.CombatSimulation_PhPlnTT, v_[uVPAData::Right].Tl);
    }
    if (t > 10) {
      t = 10;
    }
    if (t < 0) {
      t = 0;
    }
    PhPlnTorpType_r = t;
    return PhPlnTorpType_r;
  }
  // the units of d as PHost sets them up (after the THost setup of StartCombat
  // and DoSimFights, which this replaces)
  void PhUnits(Bool pln) {
    uVPAData::LRtype lr;
    i16 pl;
    i16 lvl;
    i16 lim;
    i16 bonus;
    i16 h;
    i16 dm;
    i16 bdef;
    i16 bftr;
    i16 tt;
    i16 tubes;
    i32 ed;
    i32 ebd;
    i32 t;
    i32 n;
    Bool armed;
    Bool fed;
    Bool base;
    for (rt::Up f3(lr, uVPAData::Left, uVPAData::Right); f3.go; f3.next()) {
      if (!(pln && lr == uVPAData::Right)) {
        {
          auto& w1 = d.dd[lr];
          pl = PhPl(lr);
          lvl = PhLvl(lr);
          h = v_[lr].hull;
          armed = (v_[lr].weaps > 0 || v_[lr].bays > 0) || v_[lr].launs > 0;
          fed = w1.race == 1 && (uVPAData::c.VCSet & 1) == 0;
          w1.dam = v_[lr].dam;
          w1.crew = v_[lr].crew;
          w1.wl = v_[lr].Wl;
          w1.weaps = v_[lr].weaps;
          w1.bays = v_[lr].bays;
          w1.tl = v_[lr].Tl;
          w1.launs = v_[lr].launs;
          w1.tfn = v_[lr].TFn;
          d.shpw[lr] = v_[lr].shpw;
          // engine shield bonus
          t = PhESB(lr, pln);
          if (t != 0 && rt::in(v_[lr].El, {{1,9}})) {
            d.shpw[lr] += (i64)t * uVPAData::v.Engines[v_[lr].El].cost / 100;
          }
          if (fed) {
            d.shpw[lr] += 50;
          }
          // Fed: +50 kt, shields +25 after the fight
          d.shld[lr] = uAuxF::Max(0, uAuxF::Min(v_[lr].shld, 100 - w1.dam));
          if (!armed) {
            d.shld[lr] = 0;
          }
          // freighters have no shields
          bonus = uVPAData::c.ExtraFighterBays[pl] + PhEMod(uVPAData::c.EModExtraFighterBays, lvl);
          if (h >= 1 && uVPAData::v.Addon.NU && rt::pos(rt::lit("Emork"), rt::sv(uNuGame::NuHullSpecial(h))) > 0) {
            bonus += uVPA2::HomeworldsOf(v_[lr].owner);   // 1.0.35: one bay more for each homeworld
          }
          if (w1.bays != 0) {
            w1.bays += bonus;
          }
          if (!fed) {
            // damage limits, Lizards 150 %
            lim = uAuxF::IIF(w1.race == 2, 150, 100);
            w1.launs = uAuxF::Min(w1.launs, uVPAData::v.Hulls[h].launchers - rt::idiv((i32)uVPAData::v.Hulls[h].launchers * w1.dam, lim));
            w1.bays = uAuxF::Min(w1.bays, uVPAData::v.Hulls[h].bays + bonus - rt::idiv((i64)(i32)(uVPAData::v.Hulls[h].bays + bonus) * w1.dam, lim));
            w1.weaps = uAuxF::Min(w1.weaps, uVPAData::v.Hulls[h].weapons - rt::idiv((i32)uVPAData::v.Hulls[h].weapons * w1.dam, lim));
          }
          w1.weaps = uAuxF::Max(0, w1.weaps);
          w1.bays = uAuxF::Max(0, w1.bays);
          w1.launs = uAuxF::Max(0, w1.launs);
          if (w1.launs == 0) {
            w1.tl = 0;
          }
          if (w1.launs == 0 && w1.bays == 0) {
            w1.tfn = 0;
          }
          if (w1.weaps == 0) {
            w1.wl = 0;
          }
          if (lvl > 0) {
            w1.weaps = w1.weaps | rt::shls(lvl, 8);
          }
        }
      }
    }
    if (pln) {
      {
        auto& w2 = d.dd[uVPAData::Right];
        pl = PhPl(uVPAData::Right);
        lvl = PhLvl(uVPAData::Right);
        dm = uAuxF::Max(0, uAuxF::Min(v_[uVPAData::Right].dam, 100));
        // planet damage
        base = v_[uVPAData::Right].crew != 0;
        if (base) {
          bdef = v_[uVPAData::Right].launs;
          bftr = v_[uVPAData::Right].TFn;
        } else {
          bdef = 0;
          bftr = 0;
        }
        ed = (i32)v_[uVPAData::Right].shpw * (100 - dm) / 100;
        ebd = (i64)((i32)v_[uVPAData::Right].shpw + bdef) * (100 - dm) / 100;
        w2.id = 0;
        w2.crew = 0;
        w2.dam = dm;
        w2.tfn = (i64)PhRound(rt::sqrt_((double)ed)) + bftr;
        w2.wl = PhRound((double)rt::sqrt_((float)ed / 2.0f));
        if (base && PhDamTech(v_[uVPAData::Right].Wl, v_[uVPAData::Right].Tl) > w2.wl) {
          w2.wl = PhDamTech(v_[uVPAData::Right].Wl, v_[uVPAData::Right].Tl);
        }
        if (w2.wl < 1) {
          w2.wl = 1;
        }
        if (w2.wl > 10) {
          w2.wl = 10;
        }
        t = PhRound((double)rt::sqrt_((float)ebd / 3.0f));
        if (t > uAuxF::IIF(uVPAData::c.AllowAlternativeCombat, 20, 10)) {
          t = uAuxF::IIF(uVPAData::c.AllowAlternativeCombat, 20, 10);
        }
        w2.weaps = t | rt::shls(lvl, 8);
        w2.bays = w2.tfn - bftr;
        if (base) {
          w2.bays += 5;
        }
        w2.tl = 0;
        w2.launs = 0;
        d.shpw[uVPAData::Right] = 100 + (i64)ed + (i32)bdef * (100 - dm) / 100;
        d.shld[uVPAData::Right] = v_[uVPAData::Right].shld;
        uVCS::pc.CombatSimulation_PhTorpT = 0;
        uVCS::pc.CombatSimulation_PhTorps0 = 0;
        uVCS::pc.CombatSimulation_PhTorps1 = 0;
        if (uPVCRALG::v.CombatCfg.PlanetsHaveTubes) {
          tt = PhPlnTorpType();
          tubes = uAuxF::Min(PhRound((double)rt::sqrt_((float)ebd / 4.0f)), 20);
          n = (i64)(i32)(uVPAData::c.PlanetaryTorpsPerTube[pl] + PhEMod(uVPAData::c.EModPlanetaryTorpsPerTube, lvl)) * tubes;
          if (uVPAData::c.UseBaseTorpsInCombat[pl] != 0 && tt > 0 && uVPAData::v.Torps[tt].cost > 0) {
            n += rt::idiv(uVCS::pc.CombatSimulation_PhPlnBTC, uVPAData::v.Torps[tt].cost);
          }
          if (n > 255) {
            n = 255;
          }
          if (n < 0) {
            n = 0;
          }
          if (tt > 0 && tubes > 0) {
            w2.tl = tt;
            w2.launs = (i16)(u16)(tubes | rt::shls(n, 8));
            // PVCRALG: tubes low byte, torpedoes high byte
            uVCS::pc.CombatSimulation_PhTorpT = tt;
            uVCS::pc.CombatSimulation_PhTorps0 = n;
            uVCS::pc.CombatSimulation_PhTorps1 = n;
          }
        }
        bfn = w2.tfn;
      }
    }
  }
  // after the fight: the Fed shield bonus (PHost: +25 % after each fight), the
  // torpedoes the planet has left
  void PhAfterFight(Bool pln) {
    uVPAData::LRtype lr;
    if (pln && uVCS::pc.CombatSimulation_PhTorps0 > 0) {
      uVCS::pc.CombatSimulation_PhTorps1 = uPVCRALG::VcrObjInfo(uPVCRALG::vsRight).numTorps;
    }
    if ((uVPAData::c.VCSet & 1) == 0) {
      for (rt::Up f4(lr, uVPAData::Left, uVPAData::Right); f4.go; f4.next()) {
        if ((lr == uVPAData::Left || !pln) && d.dd[lr].race == 1 && d.dd[lr].crew > 0 && d.dd[lr].dam < 100 && !rt::in(d.dd[lr].pic, {{uTCombat::ExplPic,uTCombat::ExplPic}, {uTCombat::SurrPic,uTCombat::SurrPic}})) {
          d.shld[lr] = uAuxF::Min(d.shld[lr] + 25, uAuxF::Max(0, 100 - d.dd[lr].dam));
        }
      }
    }
  }
  // R (take the result) for a PHost planet: unpackPlanet of PCC2ng
  void PhPlanetResult() {
    i32 nb;
    v_[uVPAData::Right].dam = uAuxF::Max(0, uAuxF::Min(d.dd[uVPAData::Right].dam, 100));
    if (v_[uVPAData::Right].crew != 0) {
      nb = (i32)v_[uVPAData::Right].TFn - (bfn - d.dd[uVPAData::Right].tfn);
      // fighters lost: first those of the base
      if (nb < 0) {
        v_[uVPAData::Right].shpw = uAuxF::Max(0, (i64)v_[uVPAData::Right].shpw + nb);
        v_[uVPAData::Right].TFn = 0;
      } else {
        v_[uVPAData::Right].TFn = nb;
      }
      if (uVCS::pc.CombatSimulation_PhTorpT > 0 && uVCS::pc.CombatSimulation_PhTorps1 < uVCS::pc.CombatSimulation_PhTorps0 && uVPAData::c.UseBaseTorpsInCombat[PhPl(uVPAData::Right)] != 0) {
        uVCS::pc.CombatSimulation_PhPlnBTC = uAuxF::Max(0, (i64)uVCS::pc.CombatSimulation_PhPlnBTC - (i32)(uVCS::pc.CombatSimulation_PhTorps0 - uVCS::pc.CombatSimulation_PhTorps1) * uVPAData::v.Torps[uVCS::pc.CombatSimulation_PhTorpT].cost);
      }
    }
  }
  // the result lines of a PHost planet
  void PhWritePlanet() {
    i32 nb;
    i32 df;
    nb = (i32)v_[uVPAData::Right].TFn - (bfn - d.dd[uVPAData::Right].tfn);
    df = v_[uVPAData::Right].shpw;
    if (v_[uVPAData::Right].crew != 0 && nb < 0) {
      df = uAuxF::Max(0, (i64)df + nb);
    }
    uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 344, rt::cat(rt::lit("Defense     : "), rt::sv(uStrF::NStr0(df))));
    if (v_[uVPAData::Right].crew != 0) {
      uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 356, rt::cat(rt::lit("Fighters    : "), rt::sv(uStrF::NStr0(uAuxF::Max(nb, 0)))));
    }
    if (uVCS::pc.CombatSimulation_PhTorps0 > 0) {
      uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 368, rt::cat(rt::lit("Torpedoes   : "), rt::sv(uStrF::NStr0(uVCS::pc.CombatSimulation_PhTorps1))));
    }
  }
  // the experience level and the engine shield bonus beside the unit
  void PhDrawExtra(uVPAData::LRtype lr) {
    i32 t;
    uScreen::Clear(uVCS::pc.SX[lr] + 168, 192, uVCS::pc.SX[lr] + 208 - 1, 199);
    if (PhLvlOn()) {
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(uVCS::pc.SX[lr] + 168, 192, rt::cat(rt::lit("Lvl "), rt::sv(uStrF::NStr0(PhLvl(lr)))));
    }
    if (PhOn() && v_[lr].hull != 0) {
      uScreen::Clear(uVCS::pc.SX[lr] + 128, 120, uVCS::pc.SX[lr] + 192 - 1, 127);
      t = PhESB(lr, v_[uVPAData::Right].hull == 0);
      uptcgraph::SetColor(uptcgraph::LightGray);
      if (t != 0) {
        uptcgraph::OutTextXY(uVCS::pc.SX[lr] + 128, 120, rt::cat(rt::lit("ESB "), rt::sv(uStrF::NStr0(t)), rt::lit("%")));
      }
    }
  }
  // the PHost lines of the planet: damage, torpedo tech and torpedoes of the base
  void PhDrawPln() {
    i16 tt;
    uScreen::Clear(uVCS::pc.SX[uVPAData::Right], 156, uVCS::pc.SX[uVPAData::Right] + 192 - 1, 187);
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 156, rt::cat(rt::lit("Damage      : "), rt::sv(uStrF::NStr0(uAuxF::Max(0, uAuxF::Min(v_[uVPAData::Right].dam, 100)))), rt::lit("%")));
    if (v_[uVPAData::Right].crew != 0 && uPVCRALG::v.CombatCfg.PlanetsHaveTubes) {
      uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 168, rt::cat(rt::lit(" Torp. tech : "), rt::sv(uStrF::NStr0(uVCS::pc.CombatSimulation_PhPlnTT))));
      tt = PhPlnTorpType();
      if (uVPAData::c.UseBaseTorpsInCombat[PhPl(uVPAData::Right)] != 0 && tt > 0 && uVPAData::v.Torps[tt].cost > 0) {
        uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 180, rt::cat(rt::lit(" Base torps : "), rt::sv(uStrF::NStr0(rt::idiv(uVCS::pc.CombatSimulation_PhPlnBTC, uVPAData::v.Torps[tt].cost))), rt::lit(" "), rt::sv(uVPAData::v.Torps[tt].name)));
      }
    }
  }
  // 4.1.73: ids of real objects for the experience level
  i16 PhShipId(uVPAData::SRec* p) {
    i16 i;
    i16 PhShipId_r;
    PhShipId_r = 0;
    if (p == nullptr) {
      return PhShipId_r;
    }
    for (rt::Up f5(i, 1, uVPAData::NUM_SHIPS); f5.go; f5.next()) {
      if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i] == p) {
        PhShipId_r = i;
        return PhShipId_r;
      }
    }
    return PhShipId_r;
  }
  i16 PhBaseId(uVPAData::BRec* p) {
    i16 i;
    i16 PhBaseId_r;
    PhBaseId_r = 0;
    if (p == nullptr) {
      return PhBaseId_r;
    }
    for (rt::Up f6(i, 1, uVPAData::NUM_PLANETS); f6.go; f6.next()) {
      if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[i] == p) {
        PhBaseId_r = i;
        return PhBaseId_r;
      }
    }
    return PhBaseId_r;
  }
  // a real planet/base: the base torpedoes as their value, no damage, level from util.dat
  void PhFromBase(uVPAData::BRec* b) {
    i16 i;
    v_[uVPAData::Right].dam = 0;
    uVCS::pc.CombatSimulation_PhSimLvl[uVPAData::Right] = uUtilExt::GetPlanetExpLevel(PhBaseId(b));
    // 4.1.73: experience level of the planet
    uVCS::pc.CombatSimulation_PhPlnBTC = 0;
    if (b == nullptr) {
      return;
    }
    uVCS::pc.CombatSimulation_PhPlnTT = uAuxF::Max(1, rt::nn(b)->Tl);
    for (rt::Up f7(i, 1, 10); f7.go; f7.next()) {
      if (rt::nn(b)->TT[i] > 0) {
        uVCS::pc.CombatSimulation_PhPlnBTC += (i32)rt::nn(b)->TT[i] * uVPAData::v.Torps[i].cost;
      }
    }
  }
  void WriteAtt() {
    rt::PStr<38> s;
    uptcgraph::SetColor(uTCombat::_Yellow);
    uptcgraph::OutTextXY(HeadX, 0, rt::PStr<255>(rt::lit("COMBAT SIMULATOR")));
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::Line(HeadX, 12, 295, 12);
    uptcgraph::OutTextXY(StartX, StartY, rt::PStr<255>(rt::lit("S")));
    uptcgraph::OutTextXY(48, PromptY, rt::PStr<255>(rt::lit("Enter  +     -                       Tab")));
    if (uVPAData::v.Addon.NU) {                            // fixed at planets.nu: no key
      uptcgraph::SetColor(uptcgraph::White);
    }
    uptcgraph::OutTextXY(504, 242, rt::PStr<255>(rt::lit("E")));
    uptcgraph::SetColor(uTCombat::_Yellow);
    uptcgraph::OutTextXY(504, 254, rt::PStr<255>(rt::lit("F")));
    uptcgraph::OutTextXY(544, 266, rt::PStr<255>(rt::lit("L")));
    uptcgraph::OutTextXY(512, 278, rt::PStr<255>(rt::lit("o")));
    uptcgraph::OutTextXY(504, 290, rt::PStr<255>(rt::lit("A")));
    uptcgraph::OutTextXY(560, 302, rt::PStr<255>(rt::lit("1 9")));
    uptcgraph::OutTextXY(504, 314, rt::PStr<255>(rt::lit("N")));
    // 4.1.64
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(VersusX, VersusY, rt::PStr<255>(rt::lit("versus")));
    uptcgraph::OutTextXY(SettX, SettY, rt::PStr<255>(rt::lit("Settings:")));
    uScreen::Clear(608, 242, 639, 309);
    if (uVPAData::c.ESBonus == 0) {
      rt::sassign(s, rt::lit("OFF"));
    } else {
      rt::sassign(s, rt::cat(rt::sv(uStrF::NStr(uVPAData::c.ESBonus)), rt::lit("%")));
    }
    if (PhOn()) {
      // 4.1.73: per player - the values of the two units
      if (PhESB(uVPAData::Left, v_[uVPAData::Right].hull == 0) != PhESB(uVPAData::Right, uAuxF::No)) {
        rt::sassign(s, rt::lit("L/R"));
      } else if (PhESB(uVPAData::Left, v_[uVPAData::Right].hull == 0) == 0) {
        rt::sassign(s, rt::lit("OFF"));
      } else {
        rt::sassign(s, rt::cat(rt::sv(uStrF::NStr(PhESB(uVPAData::Left, v_[uVPAData::Right].hull == 0))), rt::lit("%")));
      }
    }
    uptcgraph::OutTextXY(512, 242, rt::cat(rt::lit("ngine bonus "), rt::sv(s)));
    if ((uVPAData::c.VCSet & 1) == 0) {
      rt::sassign(s, rt::lit("ON"));
    } else {
      rt::sassign(s, rt::lit("OFF"));
    }
    uptcgraph::OutTextXY(512, 254, rt::cat(rt::lit("ed bonus    "), rt::sv(s)));
    if ((uVPAData::c.VCSet & 4) == 0) {
      rt::sassign(s, rt::lit("ON"));
    } else {
      rt::sassign(s, rt::lit("OFF"));
    }
    uptcgraph::OutTextXY(504, 266, rt::cat(rt::lit("Anti- eftWin "), rt::sv(s)));
    if ((uVPAData::c.VCSet & 8) == 0) {
      rt::sassign(s, rt::lit("OFF"));
    } else {
      rt::sassign(s, rt::lit("ON"));
    }
    uptcgraph::OutTextXY(504, 278, rt::cat(rt::lit("S und        "), rt::sv(s)));
    if ((uVPAData::c.VCSet & 2) == 0) {
      rt::sassign(s, rt::lit("ON"));
    } else {
      rt::sassign(s, rt::lit("OFF"));
    }
    uptcgraph::OutTextXY(512, 290, rt::cat(rt::lit("nimation    "), rt::sv(s)));
    uptcgraph::OutTextXY(504, 302, rt::cat(rt::lit("Speed ( - )  "), rt::chs((Char)(uVPAData::c.VCSpeed + 48))));
    uScreen::Clear(608, 314, uScreen::SRX, 321);
    switch (uVCS::pc.VCNum) {
    case 0: {
      rt::sassign(s, rt::lit("1"));
      break;
    }
    case 1: {
      rt::sassign(s, rt::lit("10"));
      break;
    }
    case 2: {
      rt::sassign(s, rt::lit("100"));
      break;
    }
    case 3: {
      rt::sassign(s, rt::lit("1000"));
      break;
    }
    default: {
      rt::sassign(s, rt::lit("10000"));
      break;
    }
    }
    uptcgraph::OutTextXY(512, 314, rt::cat(rt::lit("o. fights   "), rt::sv(s)));
    // 4.1.64: without animation
    uptcgraph::OutTextXY(208, StartY, rt::PStr<255>(rt::lit("IMULATE")));
    uptcgraph::OutTextXY(0, PromptY, rt::PStr<255>(rt::lit("Press      ,   and   to modify parameters,     to swap ships")));
    uptcgraph::OutTextXY(48, 472, rt::PStr<255>(rt::lit("Space to accept")));
    rt::sassign(s, rt::lit("locked known ship/planet (if any)"));
    if (uVPAData::c.ltype == uVPAData::LockP || uVPAData::c.ltype == uVPAData::LockS) {
      if (uVPAData::c.ltype == uVPAData::LockP) {
        if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[uVPAData::c.lock & uVPAData::LockLo] != nullptr) {
          rt::sassign(s, rt::cat(rt::lit("planet "), rt::sv((*rt::nn(uVPAData::v.PlanName))[uVPAData::c.lock & uVPAData::LockLo])));
        }
      } else if (uVPAData::v.lship != nullptr && rt::nn(uVPAData::v.lship)->hull > 0) {
        rt::sassign(s, rt::sv(uVPAData::v.Hulls[rt::nn(uVPAData::v.lship)->hull].name));
        uStrF::Trim(rt::as<rt::PStr<255>>(s));
        if (rt::nn(uVPAData::v.lship)->name[1] != ' ') {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" \""), rt::sv(rt::nn(uVPAData::v.lship)->name)));
          uStrF::RTrim(rt::as<rt::PStr<255>>(s));
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit("\"")));
        }
      }
      uptcgraph::SetColor(uTCombat::_Yellow);
      uptcgraph::OutTextXY(48, 472, rt::PStr<255>(rt::lit("Space")));
    }
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(176, 472, rt::PStr<255>(rt::sv(s)));
  }
  void ClearResult() {
    if (result) {
      uScreen::Clear(0, ResultY, 479, 375);
      uScreen::Clear(ViewX, ViewY, 247, 279);
      result = uAuxF::Off;
    }
  }
  void ClearStats() {
    uScreen::Clear(0, 380, uScreen::SRX, 399);
  }
  void WriteResult() {
    rt::PStr<4> s;
    uVPAData::LRtype lr;
    i16 x;
    ClearResult();
    uptcgraph::SetColor(uTCombat::_Yellow);
    uptcgraph::OutTextXY(ResultX, ResultY, rt::PStr<255>(rt::lit("R")));
    uptcgraph::OutTextXY(ViewX, ViewY, rt::PStr<255>(rt::lit("V")));
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(216, ResultY, rt::PStr<255>(rt::lit("esult")));
    uptcgraph::OutTextXY(224, ViewY, rt::PStr<255>(rt::lit("iew")));
    for (rt::Up f8(lr, uVPAData::Left, uVPAData::Right); f8.go; f8.next()) {
      {
        auto& w3 = d.dd[lr];
        uptcgraph::SetColor(uptcgraph::White);
        rt::str(rt::fi(d.shld[lr]), s);
        uptcgraph::OutTextXY(uVCS::pc.SX[lr], ResY, rt::cat(rt::lit("Shield      : "), rt::sv(s), rt::lit("%")));
        rt::str(rt::fi(w3.dam), s);
        uptcgraph::OutTextXY(uVCS::pc.SX[lr], 332, rt::cat(rt::lit("Damage      : "), rt::sv(s), rt::lit("%")));
        if (lr == uVPAData::Left || d.planet == 0) {
          rt::str(rt::fi(w3.crew), s);
          uptcgraph::OutTextXY(uVCS::pc.SX[lr], 344, rt::cat(rt::lit("Crew        : "), rt::sv(s)));
          rt::str(rt::fi(w3.tfn), s);
          if (v_[lr].bays > 0) {
            uptcgraph::OutTextXY(uVCS::pc.SX[lr], 356, rt::cat(rt::lit("Fighters    : "), rt::sv(s)));
          } else if (v_[lr].launs > 0) {
            uptcgraph::OutTextXY(uVCS::pc.SX[lr], 356, rt::cat(rt::lit("Torpedoes   : "), rt::sv(s)));
          }
        } else if (PhOn()) {
          PhWritePlanet();
        } else {
          rt::str(rt::fi(uAuxF::Max(v_[uVPAData::Right].shpw - rt::round_((double)(v_[uVPAData::Right].shpw * w3.dam) / 100.0) - uAuxF::Max(bfn - w3.tfn - v_[uVPAData::Right].TFn, 0), 0)), s);
          uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 344, rt::cat(rt::lit("Defense     : "), rt::sv(s)));
          if (v_[uVPAData::Right].crew != 0) {
            rt::str(rt::fi(uAuxF::Max(v_[uVPAData::Right].TFn - (bfn - w3.tfn), 0)), s);
            uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 356, rt::cat(rt::lit("Fighters    : "), rt::sv(s)));
            rt::str(rt::fi(w3.dam + v_[uVPAData::Right].Tl), s);
            uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 368, rt::cat(rt::lit("Base damage : "), rt::sv(s), rt::lit("%")));
          }
        }
        x = ResultX + uAuxF::IIF(lr == uVPAData::Left, -39, 61);
        if (w3.pic == uTCombat::ExplPic) {
          uptcgraph::SetColor(uTCombat::_Red);
          uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::ThickWidth);
          uptcgraph::Line(x, ResGY, x + 25, 355);
          uptcgraph::Line(x, 355, x + 25, ResGY);
          uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
        } else if (w3.pic == uTCombat::SurrPic) {
          uptcgraph::SetFillStyle(1, uptcgraph::White);
          uptcgraph::Bar(x, ResGY, x + 25, 340);
          uptcgraph::Line(x, 341, x, 355);
        }
      }
    }
    result = uAuxF::On;
  }
  void LoadPicture(uVPAData::LRtype lr) {
    u8 pic;
    uScreen::Clear(uVCS::pc.SX[lr] + uVCS::RX, uVCS::RY, uVCS::pc.SX[lr] + uVCS::RX + 103, 303);
    pic = v_[lr].pic;
    if (pic <= 0 || pic > 151) {
      pic = 111;
    }
    uTCombat::LoadPic(lr, pic, uTCombat::c.RotPic.has(pic), (lr == uVPAData::Right) != uTCombat::c.FliPic.has(pic), uAuxF::Yes, uAuxF::Yes, v_[lr].hull, uAuxF::Yes, v_[lr].hull == 0 ? (pic == uVCS::RFBase ? -2 : -1) : 0);
    uTCombat::SetPal();
  }
  void DrawPicture(uVPAData::LRtype lr) {
    if (uVPAData::c.useSVGA) {
      uTCombat::convertImage((void*)(uTCombat::v.img[lr]), rt::open(uTCombat::v.img256));
      uScreen::PortPutPic(uVCS::pc.SX[lr] + uVCS::RX + (104 - (*rt::nn(uTCombat::v.img[lr]))[1]) / 2, uVCS::RY + (104 - (*rt::nn(uTCombat::v.img[lr]))[2]) / 2, (void*)&uTCombat::v.img256, uptcgraph::NormalPut);
    } else {
      uScreen::PortPutPic(uVCS::pc.SX[lr] + uVCS::RX + (104 - (*rt::nn(uTCombat::v.img[lr]))[1]) / 2, uVCS::RY + (104 - (*rt::nn(uTCombat::v.img[lr]))[2]) / 2, (void*)(uTCombat::v.img[lr]), uptcgraph::NormalPut);
    }
  }
  void FillShip(uVPAData::LRtype lr, u16 hull) {
    uVCS::pc.NeutrinoSide[lr] = false;
    if (v_[lr].weaps > 0) {
      wl0 = v_[lr].Wl;
    }
    if (v_[lr].launs > 0) {
      tl0 = v_[lr].Tl;
    }
    el0 = v_[lr].El;
    if (!rt::in(el0, {{1,9}})) {
      el0 = 9;
    }
    rt::fill(&v_[lr], uVCS::VRSize, (int)0);
    {
      auto& w4 = uVPAData::v.Hulls[hull];
      v_[lr].hull = hull;
      v_[lr].shpw = w4.mass;
      rt::fill(&v_[lr].name, 20, ' ');
      rt::move(&w4.name[1], &v_[lr].name, 18);
      v_[lr].dam = 0;
      v_[lr].crew = w4.crew;
      v_[lr].w0 = 0;
      v_[lr].owner = uAuxF::IIF(rt::in(hull, {{1,13}, {19,19}, {20,20}}), 1, uAuxF::IIF(rt::in(hull, {{21,25}, {49,49}}), 2, uAuxF::IIF(rt::in(hull, {{42,46}, {50,50}}), 5, 3)));
      v_[lr].pic = w4.pic;
      LoadPicture(lr);
      v_[lr].weaps = w4.weapons;
      if (w4.weapons > 0) {
        v_[lr].Wl = uAuxF::IIF(rt::in(wl0, {{1,10}}), wl0, 10);
      }
      v_[lr].bays = w4.bays;
      v_[lr].launs = w4.launchers;
      if (w4.launchers > 0) {
        v_[lr].Tl = uAuxF::IIF(tl0 >= 1 && tl0 <= uAuxF::IIF(uVPAData::v.Addon.NU, 11, 10), tl0, 10);
      }
      // 4.0.29
      if ((w4.bays | w4.launchers) != 0) {
        v_[lr].TFn = w4.cargo;
      }
      if ((w4.weapons | w4.bays | w4.launchers) != 0) {
        v_[lr].shld = 100;
      }
      v_[lr].El = el0;
    }
  }
  static Bool ColonyInNeutrino(i16 x, i16 y, i16 owner) {
    const i16 p = uNuGame::NuInNeutrino(x, y) ? uVPAData::PSearchXY(x, y) : 0;
    return p > 0 && uVPAData::v.TTurn->data->planet[p] != nullptr && uVPAData::v.TTurn->data->planet[p]->owner == owner;
  }
  Bool NeutrinoOn(uVPAData::LRtype lr) {
    return uVPAData::v.Addon.NU && uVCS::pc.NeutrinoSide[lr] && v_[lr].dam <= 0;
  }
  // 4.1.19: Shield Generators (Saber) with this ship, 0..2
  // 4.1.19: highest shield of the ship: 100 less the damage; an undamaged ship
  // with Shield Generator support 25 more for each generator
  i16 NuShieldMax(uVPAData::LRtype lr) {
    i16 m;
    i16 NuShieldMax_r;
    m = 100 - uAuxF::IIF(v_[lr].owner == 2 && !(uVPAData::c.PHOST && !uVPAData::v.Addon.NU), uAuxF::Max(v_[lr].dam - 50, 0), v_[lr].dam);
    // 4.1.73: PHost: 100-damage
    if (uVPAData::v.Addon.NU && uVCS::pc.CombatSimulation_NuSimSSG[lr] > 0 && v_[lr].hull != 0 && v_[lr].dam <= 0) {
      m = 100 + 25 * uVCS::pc.CombatSimulation_NuSimSSG[lr];
    }
    if (NeutrinoOn(lr)) {
      m = uAuxF::Max(m, (i16)150);
    }
    NuShieldMax_r = uAuxF::Max(0, m);
    return NuShieldMax_r;
  }
  void DrawPln() {
    rt::PStr<6> s;
    uptcgraph::SetColor(uptcgraph::White);
    {
      auto& w5 = v_[uVPAData::Right];
      rt::str(rt::fi(w5.shpw), s);
      uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 72, rt::cat(rt::lit("Defense     : "), rt::sv(s)));
      rt::str(rt::fi(w5.shld, 3), s);
      uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 84, rt::cat(rt::lit("Shield      : "), rt::sv(s), rt::lit("%")));
      uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 96, rt::cat(rt::lit("Base        : "), rt::chs((Char)uAuxF::IIF(w5.crew == 0, 78, uAuxF::IIF(uVPAData::v.Addon.NU && uVCS::pc.CombatSimulation_NuSimRad, 82, 89)))));
      if (w5.crew != 0) {
        rt::str(rt::fi(w5.launs), s);
        uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 108, rt::cat(rt::lit(" Defense    : "), rt::sv(s)));
        rt::str(rt::fi(w5.Tl, 3), s);
        uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 120, rt::cat(rt::lit(" Damage     : "), rt::sv(s), rt::lit("%")));
        rt::str(rt::fi(w5.Wl), s);
        uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 132, rt::cat(rt::lit(" Weapon lvl : "), rt::sv(s)));
        rt::str(rt::fi(w5.TFn), s);
        uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 144, rt::cat(rt::lit(" Fighters   : "), rt::sv(s)));
      } else {
        uScreen::Clear(uVCS::pc.SX[uVPAData::Right], 108, uVCS::pc.SX[uVPAData::Right] + 160 - 1, 151);
      }
      uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 192, rt::cat(rt::lit("Owning race : "), rt::sv(uVCS::pc.RName[w5.owner])));
      if (PhOn()) {
        PhDrawPln();
        PhDrawExtra(uVPAData::Right);
      }
      // 4.1.73
      if (w5.crew == 0) {
        w5.pic = uVCS::pc.RFPlan[rt::random32(12) + 1];
      } else {
        w5.pic = uVCS::RFBase;
      }
      LoadPicture(uVPAData::Right);
      DrawPicture(uVPAData::Right);
    }
    uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 44, rt::PStr<255>(rt::lit("Planet")));
  }
  void DrawShip(uVPAData::LRtype lr) {
    rt::PStr<4> s;
    {
      auto& w6 = v_[lr];
      uScreen::Clear(uVCS::pc.SX[lr] - 8, 44, uVCS::pc.SX[lr] + 160 - 1, 199);
      uptcgraph::SetColor(uTCombat::_Yellow);
      if (w6.name[1] == 0x00) {
        uptcgraph::OutTextXY(uVCS::pc.SX[lr], 56, rt::PStr<255>(rt::lit("<None>")));
        return;
      }
      uptcgraph::OutTextXY(uVCS::pc.SX[lr], 56, rt::PStr<255>(rt::sv(w6.name)));
      if (w6.hull == 0) {
        DrawPln();
        return;
      }
      uptcgraph::SetColor(uptcgraph::White);
      rt::str(rt::fi(w6.shpw), s);
      uptcgraph::OutTextXY(uVCS::pc.SX[lr], 72, rt::cat(rt::lit("Shield power: "), rt::sv(s)));
      if ((w6.weaps | w6.bays | w6.launs) != 0) {
        rt::str(rt::fi(w6.shld, 3), s);
        uptcgraph::OutTextXY(uVCS::pc.SX[lr], 84, rt::cat(rt::lit("Shield      : "), rt::sv(s), rt::lit("%")));
        if (uVPAData::v.Addon.NU && uVCS::pc.CombatSimulation_NuSimSSG[lr] > 0) {
          // 4.1.19
          uptcgraph::SetColor(uptcgraph::Yellow);
          uptcgraph::OutTextXY(uVCS::pc.SX[lr] + 152, 84, rt::cat(rt::lit("+"), rt::chs((Char)(48 + uVCS::pc.CombatSimulation_NuSimSSG[lr])), rt::lit("G")));
          uptcgraph::SetColor(uptcgraph::White);
        }
      }
      rt::str(rt::fi(w6.dam, 3), s);
      uptcgraph::OutTextXY(uVCS::pc.SX[lr], 96, rt::cat(rt::lit("Damage      : "), rt::sv(s), rt::lit("%")));
      rt::str(rt::fi(w6.crew), s);
      uptcgraph::OutTextXY(uVCS::pc.SX[lr], 108, rt::cat(rt::lit("Crew        : "), rt::sv(s)));
      rt::str(rt::fi(w6.El), s);
      uptcgraph::OutTextXY(uVCS::pc.SX[lr], 120, rt::cat(rt::lit("Engine level: "), rt::sv(s)));
      if (w6.Wl > 0) {
        uptcgraph::OutTextXY(uVCS::pc.SX[lr], 132, rt::cat(rt::lit("Weapon level: "), rt::sv(uVCS::pv.WName[w6.Wl])));
        rt::str(rt::fi(w6.weaps), s);
        uptcgraph::OutTextXY(uVCS::pc.SX[lr], 144, rt::cat(rt::lit("Weapons     : "), rt::sv(s)));
      }
      if (w6.Tl > 0) {
        uptcgraph::OutTextXY(uVCS::pc.SX[lr], 156, rt::cat(rt::lit("Torp. level : "), rt::sv(uVPAData::v.Torps[w6.Tl].name)));
        rt::str(rt::fi(w6.launs), s);
        uptcgraph::OutTextXY(uVCS::pc.SX[lr], 168, rt::cat(rt::lit("T-Launchers : "), rt::sv(s)));
        rt::str(rt::fi(w6.TFn), s);
        uptcgraph::OutTextXY(uVCS::pc.SX[lr], 180, rt::cat(rt::lit("Torpedoes   : "), rt::sv(s)));
      }
      if (w6.bays > 0) {
        rt::str(rt::fi(w6.bays), s);
        uptcgraph::OutTextXY(uVCS::pc.SX[lr], 168, rt::cat(rt::lit("Fighter bays: "), rt::sv(s)));
        rt::str(rt::fi(w6.TFn), s);
        uptcgraph::OutTextXY(uVCS::pc.SX[lr], 180, rt::cat(rt::lit("Fighters    : "), rt::sv(s)));
      }
      uptcgraph::OutTextXY(uVCS::pc.SX[lr], 192, rt::cat(rt::lit("Owning race : "), rt::sv(uVCS::pc.RName[w6.owner])));
      PhDrawExtra(lr);
      // 4.1.73
      DrawPicture(lr);
    }
    if (lr == uVPAData::Right) {
      uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 44, rt::PStr<255>(rt::lit("Ship")));
    }
  }
  void GetResult() {
    uVPAData::LRtype lr;
    for (rt::Up f9(lr, uVPAData::Left, uVPAData::Right); f9.go; f9.next()) {
      {
        auto& w7 = d.dd[lr];
        if (!rt::in(w7.pic, {{uTCombat::ExplPic,uTCombat::ExplPic}, {uTCombat::SurrPic,uTCombat::SurrPic}})) {
          v_[lr].shld = d.shld[lr];
          if (lr == uVPAData::Left || d.planet == 0) {
            v_[lr].dam = w7.dam;
            v_[lr].crew = w7.crew;
            v_[lr].TFn = w7.tfn;
          } else if (PhOn()) {
            PhPlanetResult();
          } else {
            v_[uVPAData::Right].shpw = uAuxF::Max(v_[uVPAData::Right].shpw - rt::round_((double)(v_[uVPAData::Right].shpw * w7.dam) / 100.0) - uAuxF::Max(bfn - w7.tfn - v_[uVPAData::Right].TFn, 0), 0);
            if (v_[uVPAData::Right].crew != 0) {
              v_[uVPAData::Right].launs = uAuxF::Max(v_[uVPAData::Right].launs - rt::round_((double)(v_[uVPAData::Right].launs * w7.dam) / 100.0), 0);
              v_[uVPAData::Right].Wl = uAuxF::Max(v_[uVPAData::Right].Wl - rt::round_((double)(v_[uVPAData::Right].Wl * w7.dam) / 100.0), 1);
              v_[uVPAData::Right].TFn = uAuxF::Max(v_[uVPAData::Right].TFn - (bfn - w7.tfn), 0);
              v_[uVPAData::Right].Tl += w7.dam;
              if (v_[uVPAData::Right].Tl > 99) {
                v_[uVPAData::Right].crew = 0;
                v_[uVPAData::Right].name = uVCS::pc.PBName2;
                v_[uVPAData::Right].launs = 0;
                v_[uVPAData::Right].Tl = 0;
                v_[uVPAData::Right].dam = 0;
                v_[uVPAData::Right].TFn = 0;
              }
            }
          }
          DrawShip(lr);
        }
      }
    }
  }
  struct ModShip_F {
    CombatSimulation_F& up;
    uVPAData::LRtype lr;
    u8 n;
    rt::PStr<20> s;
    i16 a;
    u16 i;
    u16 k;
    i16 x1;
    i16 x2;
    i16 y;
    uVPAData::LRtype nlr;
    i16 EnterRace(i16 x, i16 y, i16 ha0, Bool restore) {
      constexpr int xsize = 8;
      constexpr int lines = 4;
      constexpr int cI = uptcgraph::White;
      constexpr int cH = uptcgraph::Yellow;
      constexpr int cB = uptcgraph::White;
      i16 i;
      i16 EnterRace_r;
      uScreen::NewMenu();
      for (rt::Up f10(i, 1, 5); f10.go; f10.next()) {
        if (i != 4) {
          uScreen::AddMenuItem(rt::PStr<50>(rt::sv(uVCS::pc.RName[i])), cI, uAuxF::Yes);
        }
      }
      uScreen::ChooseMenu(x, y, x, x + 64, lines, cB, cH, ha0, uAuxF::No, restore, -1);
      if (uScreen::v.MenuKey == 13 && uScreen::v.MenuValue > 0 && uScreen::v.MenuValue <= 4) {
        for (rt::Up f11(i, 1, 5); f11.go; f11.next()) {
          if (rt::cmp(rt::sv(uVCS::pc.RName[i]), rt::sv(uScreen::v.MenuString)) == 0) {
            EnterRace_r = i;
            break;
          }
        }
      } else {
        EnterRace_r = ha0;
      }
      uScreen::NewMenu();
      return EnterRace_r;
    }
    void run() {
      nlr = (uVPAData::LRtype)((u8)lr ^ 1);
      switch (n) {
      case 0: {
        // ship/planet
        up.rhull0 = up.v_[uVPAData::Right].hull;
        up.v_[uVPAData::Right].hull = 0;
        uVCS::pc.NeutrinoSide[uVPAData::Right] = false;
        up.v_[uVPAData::Right].name = uVCS::pc.PBName1;
        up.v_[uVPAData::Right].shpw = 100;
        up.v_[uVPAData::Right].shld = 100;
        up.v_[uVPAData::Right].crew = 100;
        up.v_[uVPAData::Right].launs = 10;
        up.v_[uVPAData::Right].Tl = 0;
        up.v_[uVPAData::Right].Wl = 1;
        up.v_[uVPAData::Right].TFn = 20;
        if (!rt::in(up.v_[uVPAData::Right].owner, {{1,1}, {2,2}, {3,3}, {5,5}})) {
          up.v_[uVPAData::Right].owner = 3;
        }
        up.DrawShip(uVPAData::Right);
        break;
      }
      case 1: {
        // hull
        x1 = uVCS::pc.SX[lr];
        x2 = x1 + 160 - 1;
        y = 56;
        uScreen::c.MenuHiliteColor = uTCombat::_Gray;
        k = uScreen::EnterHullSim(x1, y, up.v_[lr].hull, uAuxF::No);
        // 4.1.78: hulls of this game, by number
        uScreen::c.MenuHiliteColor = uScreen::DefaultHilite;
        if (uScreen::v.MenuKey == 13 && rt::in(k, {{1,uVPAData::NUM_HULLS}})) {
          up.FillShip(lr, k);
          uVCS::pc.halpha[lr] = uScreen::v.MenuValue;
        }
        up.DrawShip(lr);
        break;
      }
      case 3: {
        if (uVPAData::v.Addon.NU && (uScreen::c.ch == 43 || uScreen::c.ch == 45)) {
          // 4.1.19: +/- = Shield Generators with the ship
          if ((up.v_[lr].weaps | up.v_[lr].bays | up.v_[lr].launs) != 0) {
            if (uScreen::c.ch == 43) {
              uVCS::pc.CombatSimulation_NuSimSSG[lr] = (uVCS::pc.CombatSimulation_NuSimSSG[lr] + 1) % 3;
            } else {
              uVCS::pc.CombatSimulation_NuSimSSG[lr] = (uVCS::pc.CombatSimulation_NuSimSSG[lr] + 2) % 3;
            }
            up.v_[lr].shld = up.NuShieldMax(lr);
            uScreen::Clear(uVCS::pc.SX[lr] + 112, 84, uVCS::pc.SX[lr] + 176 - 1, 91);
            up.DrawShip(lr);
          }
        } else if ((up.v_[lr].weaps | up.v_[lr].bays | up.v_[lr].launs) != 0) {
          // shield
          x1 = uVCS::pc.SX[lr] + 112;
          x2 = x1 + 24 - 1;
          y = 84;
          uScreen::Clear(x1, y, x2, y + 7);
          rt::sassign(s, rt::sv(uScreen::GetStr(x1, y, 3)));
          rt::val(rt::sv(s), k, a);
          if (k > 0 || (k == 0 && s[1] == '0')) {
            up.v_[lr].shld = k;
          }
          up.v_[lr].shld = uAuxF::Max(0, uAuxF::Min(up.v_[lr].shld, up.NuShieldMax(lr)));
          // 4.1.19
          uScreen::Clear(x1, y, x2, y + 7);
          rt::str(rt::fi(up.v_[lr].shld, 3), s);
          uptcgraph::SetColor(uptcgraph::White);
          uptcgraph::OutTextXY(x1, y, rt::PStr<255>(rt::sv(s)));
        }
        break;
      }
      case 4: {
        // damage
        x1 = uVCS::pc.SX[lr] + 112;
        x2 = x1 + 24 - 1;
        y = 96;
        uScreen::Clear(x1, y, x2, y + 7);
        rt::sassign(s, rt::sv(uScreen::GetStr(x1, y, 3)));
        rt::val(rt::sv(s), k, a);
        if (k > 0 || (k == 0 && s[1] == '0')) {
          up.v_[lr].dam = uAuxF::Min(k, uAuxF::IIF(up.v_[lr].owner == 2, 150, 99));
        }
        up.v_[lr].shld = uAuxF::Max(0, uAuxF::Min(up.v_[lr].shld, up.NuShieldMax(lr)));
        // 4.1.19
        up.DrawShip(lr);
        break;
      }
      case 5: {
        // crew
        x1 = uVCS::pc.SX[lr] + 112;
        x2 = x1 + 32 - 1;
        y = 108;
        uScreen::Clear(x1, y, x2, y + 7);
        rt::sassign(s, rt::sv(uScreen::GetStr(x1, y, 4)));
        rt::val(rt::sv(s), k, a);
        if (k > 0) {
          up.v_[lr].crew = uAuxF::Min(k, uAuxF::Max(uVPAData::v.Hulls[up.v_[lr].hull].crew, 10));
        }
        uScreen::Clear(x1, y, x2, y + 7);
        rt::str(rt::fi(up.v_[lr].crew), s);
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(x1, y, rt::PStr<255>(rt::sv(s)));
        break;
      }
      case 6: {
        // El
        x1 = uVCS::pc.SX[lr] + 112;
        x2 = x1 + 8 - 1;
        y = 120;
        switch (uScreen::c.ch) {
        case 45: {
          if (up.v_[lr].El > 1) {
            --up.v_[lr].El;
          }
          break;
        }
        case 43: {
          if (up.v_[lr].El < 9) {
            ++up.v_[lr].El;
          }
          break;
        }
        case 13: {
          uScreen::c.MenuHiliteColor = uTCombat::_Gray;
          k = uScreen::EnterEngine(x1, y, up.v_[lr].El, uAuxF::Yes);
          uScreen::c.MenuHiliteColor = uScreen::DefaultHilite;
          if (uScreen::v.MenuKey == 13 && uScreen::v.MenuValue != up.v_[lr].El && rt::in(k, {{1,9}})) {
            up.v_[lr].El = uScreen::v.MenuValue;
          }
          break;
        }
        }
        uScreen::Clear(x1, y, x2, y + 7);
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(x1, y, rt::PStr<255>(rt::chs((Char)(48 + up.v_[lr].El))));
        break;
      }
      case 7: {
        if (up.v_[lr].weaps > 0) {
          // Wl
          x1 = uVCS::pc.SX[lr] + 112;
          x2 = x1 + 48 - 1;
          y = 132;
          switch (uScreen::c.ch) {
          case 45: {
            if (up.v_[lr].Wl > 1) {
              --up.v_[lr].Wl;
            }
            break;
          }
          case 43: {
            if (up.v_[lr].Wl < 10) {
              ++up.v_[lr].Wl;
            }
            break;
          }
          case 13: {
            uScreen::c.MenuHiliteColor = uTCombat::_Gray;
            k = uScreen::EnterBeam(x1, y, up.v_[lr].Wl, uAuxF::Yes);
            uScreen::c.MenuHiliteColor = uScreen::DefaultHilite;
            if (uScreen::v.MenuKey == 13 && uScreen::v.MenuValue != up.v_[lr].Wl && rt::in(k, {{1,10}})) {
              up.v_[lr].Wl = uScreen::v.MenuValue;
            }
            break;
          }
          }
          uScreen::Clear(x1, y, x2, y + 7);
          uptcgraph::SetColor(uptcgraph::White);
          uptcgraph::OutTextXY(x1, y, rt::PStr<255>(rt::sv(uVCS::pv.WName[up.v_[lr].Wl])));
        }
        break;
      }
      case 8: {
        if (up.v_[lr].weaps >= 0 && ((uScreen::c.ch == 45 && up.v_[lr].weaps > 0) || (uScreen::c.ch == 43 && up.v_[lr].weaps < uVPAData::v.Hulls[up.v_[lr].hull].weapons))) {
          x1 = uVCS::pc.SX[lr] + 112;
          x2 = x1 + 16 - 1;
          y = 144;
          if (uScreen::c.ch == 45) {
            --up.v_[lr].weaps;
          } else {
            ++up.v_[lr].weaps;
          }
          uScreen::Clear(x1, y, x2, y + 7);
          uptcgraph::SetColor(uptcgraph::White);
          rt::str(rt::fi(up.v_[lr].weaps), s);
          uptcgraph::OutTextXY(x1, y, rt::PStr<255>(rt::sv(s)));
        }
        break;
      }
      case 9: {
        if (up.v_[lr].launs > 0) {
          // Tl
          x1 = uVCS::pc.SX[lr] + 112;
          x2 = x1 + 48 - 1;
          y = 156;
          switch (uScreen::c.ch) {
          case 45: {
            if (up.v_[lr].Tl > 1) {
              --up.v_[lr].Tl;
            }
            break;
          }
          case 43: {
            if (up.v_[lr].Tl < uAuxF::IIF(uVPAData::v.Addon.NU, 11, 10)) {
              ++up.v_[lr].Tl;
            }
            break;
          }
          // 4.0.29
          case 13: {
            uScreen::c.MenuHiliteColor = uTCombat::_Gray;
            k = uScreen::EnterTorp(x1, y, up.v_[lr].Tl, uAuxF::Yes);
            uScreen::c.MenuHiliteColor = uScreen::DefaultHilite;
            if (uScreen::v.MenuKey == 13 && uScreen::v.MenuValue != up.v_[lr].Tl && rt::in(k, {{1,11}})) {
              up.v_[lr].Tl = uScreen::v.MenuValue;
            }
            break;
          }
          }
          uScreen::Clear(x1, y, x2, y + 7);
          uptcgraph::SetColor(uptcgraph::White);
          uptcgraph::OutTextXY(x1, y, rt::PStr<255>(rt::sv(uVPAData::v.Torps[up.v_[lr].Tl].name)));
        }
        break;
      }
      case 10: {
        if (up.v_[lr].launs >= 0) {
          // launs
          if ((uScreen::c.ch == 45 && up.v_[lr].launs > 0) || (uScreen::c.ch == 43 && up.v_[lr].launs < uVPAData::v.Hulls[up.v_[lr].hull].launchers)) {
            x1 = uVCS::pc.SX[lr] + 112;
            x2 = x1 + 16 - 1;
            y = 168;
            if (uScreen::c.ch == 45) {
              --up.v_[lr].launs;
            } else {
              ++up.v_[lr].launs;
            }
            uScreen::Clear(x1, y, x2, y + 7);
            uptcgraph::SetColor(uptcgraph::White);
            rt::str(rt::fi(up.v_[lr].launs), s);
            uptcgraph::OutTextXY(x1, y, rt::PStr<255>(rt::sv(s)));
          }
        }
        break;
      }
      case 11: {
        if (up.v_[lr].launs > 0 || up.v_[lr].bays > 0) {
          // t/f
          x1 = uVCS::pc.SX[lr] + 112;
          x2 = x1 + 24 - 1;
          y = 180;
          uScreen::Clear(x1, y, x2, y + 7);
          rt::sassign(s, rt::sv(uScreen::GetStr(x1, y, 3)));
          rt::val(rt::sv(s), k, a);
          if (k > 0 || (k == 0 && s[1] == '0')) {
            up.v_[lr].TFn = uAuxF::Min(k, uVPAData::v.Hulls[up.v_[lr].hull].cargo);
          }
          uScreen::Clear(x1, y, x2, y + 7);
          rt::str(rt::fi(up.v_[lr].TFn), s);
          uptcgraph::SetColor(uptcgraph::White);
          uptcgraph::OutTextXY(x1, y, rt::PStr<255>(rt::sv(s)));
        }
        break;
      }
      case 12: {
        // owner
        x1 = uVCS::pc.SX[lr] + 112;
        x2 = x1 + 48 - 1;
        y = up.v_[lr].owner;
        if (uScreen::c.ch == 13) {
          y = uAuxF::IIF(y == 5, 3, uAuxF::IIF(y == 3, 4, y));
          uScreen::c.MenuHiliteColor = uTCombat::_Gray;
          y = EnterRace(x1, 192, y, uAuxF::Yes);
          uScreen::c.MenuHiliteColor = uScreen::DefaultHilite;
          if (uScreen::v.MenuKey == 27) {
            y = up.v_[lr].owner;
          }
        } else {
          do {
            if (uScreen::c.ch == 45) {
              --y;
            } else {
              ++y;
            }
          } while (!(y != 4 || uVPAData::v.Addon.NU));
        }
        // 4.1.15
        up.v_[lr].owner = uAuxF::IIF(y == 0, 5, uAuxF::IIF(y == 6, 1, y));
        y = 192;
        uScreen::Clear(x1, y, x2, y + 7);
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(x1, y, rt::PStr<255>(rt::sv(uVCS::pc.RName[up.v_[lr].owner])));
        break;
      }
      }
    }
  };
  void ModShip(uVPAData::LRtype lr, u8 n) {
    ModShip_F f_{*this, lr, n};
    f_.run();
  }
  void PhModPln(u8 n) {
    rt::PStr<20> s;
    i16 a;
    i16 k;
    i16 tt;
    i16 x1;
    i16 y;
    x1 = uVCS::pc.SX[uVPAData::Right] + 112;
    switch (n) {
    case 9: {
      y = 156;
      uScreen::Clear(x1, y, x1 + 32 - 1, y + 7);
      rt::sassign(s, rt::sv(uScreen::GetStr(x1, y, 3)));
      rt::val(rt::sv(s), k, a);
      if (k > 0 || (k == 0 && s[1] == '0')) {
        v_[uVPAData::Right].dam = uAuxF::Max(0, uAuxF::Min(k, 100));
      }
      break;
    }
    case 10: {
      if (v_[uVPAData::Right].crew != 0 && uPVCRALG::v.CombatCfg.PlanetsHaveTubes) {
        if (uScreen::c.ch == 45 && uVCS::pc.CombatSimulation_PhPlnTT > 1) {
          --uVCS::pc.CombatSimulation_PhPlnTT;
        } else if (uScreen::c.ch == 43 && uVCS::pc.CombatSimulation_PhPlnTT < 10) {
          ++uVCS::pc.CombatSimulation_PhPlnTT;
        }
      }
      break;
    }
    case 11: {
      if (v_[uVPAData::Right].crew != 0 && uPVCRALG::v.CombatCfg.PlanetsHaveTubes) {
        tt = PhPlnTorpType();
        y = 180;
        uScreen::Clear(x1, y, x1 + 80 - 1, y + 7);
        rt::sassign(s, rt::sv(uScreen::GetStr(x1, y, 4)));
        rt::val(rt::sv(s), k, a);
        if ((k > 0 || (k == 0 && s[1] == '0')) && tt > 0) {
          uVCS::pc.CombatSimulation_PhPlnBTC = (i32)uAuxF::Max(0, k) * uVPAData::v.Torps[tt].cost;
        }
      }
      break;
    }
    }
    DrawPln();
  }
  void ModPln(u8 n) {
    rt::PStr<20> s;
    i16 a;
    i16 i;
    i16 k;
    i16 x1;
    i16 x2;
    i16 y;
    if (PhOn() && rt::in(n, {{9,11}})) {
      PhModPln(n);
      return;
    }
    // 4.1.73
    switch (n) {
    case 0: {
      FillShip(uVPAData::Right, rhull0);
      DrawShip(uVPAData::Right);
      break;
    }
    case 1: {
      if (v_[uVPAData::Right].crew == 0) {
        DrawShip(uVPAData::Right);
      }
      break;
    }
    case 2: {
      // planetary defense
      x1 = uVCS::pc.SX[uVPAData::Right] + 112;
      x2 = x1 + 24 - 1;
      y = 72;
      uScreen::Clear(x1, y, x2, y + 7);
      rt::sassign(s, rt::sv(uScreen::GetStr(x1, y, 3)));
      rt::val(rt::sv(s), k, a);
      if (k > 0 || (k == 0 && s[1] == '0')) {
        v_[uVPAData::Right].shpw = k;
      }
      uScreen::Clear(x1, y, x2, y + 7);
      rt::str(rt::fi(v_[uVPAData::Right].shpw), s);
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(x1, y, rt::PStr<255>(rt::sv(s)));
      break;
    }
    case 3: {
      // shield
      x1 = uVCS::pc.SX[uVPAData::Right] + 112;
      x2 = x1 + 24 - 1;
      y = 84;
      uScreen::Clear(x1, y, x2, y + 7);
      rt::sassign(s, rt::sv(uScreen::GetStr(x1, y, 3)));
      rt::val(rt::sv(s), k, a);
      if (k > 0 || (k == 0 && s[1] == '0')) {
        v_[uVPAData::Right].shld = uAuxF::Min(k, NuShieldMax(uVPAData::Right));
      }
      uScreen::Clear(x1, y, x2, y + 7);
      rt::str(rt::fi(v_[uVPAData::Right].shld, 3), s);
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(x1, y, rt::PStr<255>(rt::sv(s)));
      break;
    }
    case 4: {
      if (uVPAData::v.Addon.NU && uScreen::c.ch == 43 && v_[uVPAData::Right].crew != 0) {
        // 4.1.14: Y <-> R
        uVCS::pc.CombatSimulation_NuSimRad = !uVCS::pc.CombatSimulation_NuSimRad;
        if (!uVCS::pc.CombatSimulation_NuSimRad) {
          v_[uVPAData::Right].launs = uAuxF::Min(v_[uVPAData::Right].launs, uVPAData::GetMaxDefenseOnBase(v_[uVPAData::Right].owner));
          v_[uVPAData::Right].TFn = uAuxF::Min(v_[uVPAData::Right].TFn, uVPAData::GetMaxFightersOnBase(v_[uVPAData::Right].owner));
        }
        uScreen::Clear(uVCS::pc.SX[uVPAData::Right] + 112, 96, uVCS::pc.SX[uVPAData::Right] + 120 - 1, 103);
        DrawPln();
      } else if ((uScreen::c.ch == 45 && v_[uVPAData::Right].crew != 0) || (uScreen::c.ch == 43 && v_[uVPAData::Right].crew == 0)) {
        uVCS::pc.CombatSimulation_NuSimRad = uAuxF::No;
        x1 = uVCS::pc.SX[uVPAData::Right] + 112;
        x2 = x1 + 8 - 1;
        y = 96;
        v_[uVPAData::Right].crew = uAuxF::IIF(uScreen::c.ch == 45, 0, 100);
        if (v_[uVPAData::Right].crew != 0) {
          v_[uVPAData::Right].name = uVCS::pc.PBName1;
        } else {
          v_[uVPAData::Right].name = uVCS::pc.PBName2;
          v_[uVPAData::Right].launs = 0;
          v_[uVPAData::Right].Tl = 0;
          v_[uVPAData::Right].dam = 0;
          v_[uVPAData::Right].TFn = 0;
        }
        uScreen::Clear(x1, y, x2, y + 7);
        DrawPln();
        uptcgraph::SetColor(uTCombat::_Yellow);
        uScreen::Clear(uVCS::pc.SX[uVPAData::Right], 56, uVCS::pc.SX[uVPAData::Right] + 152 - 1, 63);
        uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 56, rt::PStr<255>(rt::sv(v_[uVPAData::Right].name)));
      }
      break;
    }
    case 5: {
      if (v_[uVPAData::Right].crew != 0) {
        // base defense
        x1 = uVCS::pc.SX[uVPAData::Right] + 112;
        x2 = x1 + 24 - 1;
        y = 108;
        uScreen::Clear(x1, y, x2, y + 7);
        rt::sassign(s, rt::sv(uScreen::GetStr(x1, y, 3)));
        rt::val(rt::sv(s), k, a);
        if (k > 0 || (k == 0 && s[1] == '0')) {
          v_[uVPAData::Right].launs = uAuxF::Min(k, uAuxF::IIF(uVPAData::v.Addon.NU && uVCS::pc.CombatSimulation_NuSimRad, 250, uVPAData::GetMaxDefenseOnBase(v_[uVPAData::Right].owner)));
        }
        uScreen::Clear(x1, y, x2, y + 7);
        rt::str(rt::fi(v_[uVPAData::Right].launs), s);
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(x1, y, rt::PStr<255>(rt::sv(s)));
      }
      break;
    }
    case 6: {
      if (v_[uVPAData::Right].crew != 0) {
        // base damage
        x1 = uVCS::pc.SX[uVPAData::Right] + 112;
        x2 = x1 + 24 - 1;
        y = 120;
        uScreen::Clear(x1, y, x2, y + 7);
        rt::sassign(s, rt::sv(uScreen::GetStr(x1, y, 3)));
        rt::val(rt::sv(s), k, a);
        if (k > 0 || (k == 0 && s[1] == '0')) {
          v_[uVPAData::Right].Tl = uAuxF::Min(k, 99);
        }
        uScreen::Clear(x1, y, x2, y + 7);
        rt::str(rt::fi(v_[uVPAData::Right].Tl), s);
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(x1, y, rt::PStr<255>(rt::sv(s)));
      }
      break;
    }
    case 7: {
      if (v_[uVPAData::Right].crew != 0 && ((uScreen::c.ch == 45 && v_[uVPAData::Right].Wl > 1) || (uScreen::c.ch == 43 && v_[uVPAData::Right].Wl < 10))) {
        x1 = uVCS::pc.SX[uVPAData::Right] + 112;
        x2 = x1 + 16 - 1;
        y = 132;
        if (uScreen::c.ch == 45) {
          --v_[uVPAData::Right].Wl;
        } else {
          ++v_[uVPAData::Right].Wl;
        }
        uScreen::Clear(x1, y, x2, y + 7);
        rt::str(rt::fi(v_[uVPAData::Right].Wl), s);
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(x1, y, rt::PStr<255>(rt::sv(s)));
      }
      break;
    }
    case 8: {
      if (v_[uVPAData::Right].crew != 0) {
        // base fighters
        x1 = uVCS::pc.SX[uVPAData::Right] + 112;
        x2 = x1 + 16 - 1;
        y = 144;
        uScreen::Clear(x1, y, x2, y + 7);
        rt::sassign(s, rt::sv(uScreen::GetStr(x1, y, 2)));
        rt::val(rt::sv(s), k, a);
        if (k > 0 || (k == 0 && s[1] == '0')) {
          v_[uVPAData::Right].TFn = uAuxF::Min(k, uAuxF::IIF(uVPAData::v.Addon.NU && uVCS::pc.CombatSimulation_NuSimRad, 80, uVPAData::GetMaxFightersOnBase(v_[uVPAData::Right].owner)));
        }
        uScreen::Clear(x1, y, x2, y + 7);
        rt::str(rt::fi(v_[uVPAData::Right].TFn), s);
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(x1, y, rt::PStr<255>(rt::sv(s)));
      }
      break;
    }
    case 12: {
      // owner
      x1 = uVCS::pc.SX[uVPAData::Right] + 112;
      x2 = x1 + 48 - 1;
      y = v_[uVPAData::Right].owner;
      do {
        if (uScreen::c.ch == 45) {
          --y;
        } else {
          ++y;
        }
      } while (!(y != 4 || uVPAData::v.Addon.NU));
      // 4.1.15
      v_[uVPAData::Right].owner = uAuxF::IIF(y == 0, 5, uAuxF::IIF(y == 6, 1, y));
      y = 192;
      uScreen::Clear(x1, y, x2, y + 7);
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(x1, y, rt::PStr<255>(rt::sv(uVCS::pc.RName[v_[uVPAData::Right].owner])));
      break;
    }
    }
  }
  void AcceptShip(uVPAData::LRtype lr) {
    {
      auto& w8 = (*rt::nn(uVPAData::v.lship));
      FillShip(lr, w8.hull);
      if (w8.name[1] != 0xFF) {
        rt::move(&w8.name, &v_[lr].name, 20);
      }
      if (w8.damage != -1) {
        v_[lr].dam = w8.damage;
      }
      if (w8.crew != -1) {
        v_[lr].crew = w8.crew;
      }
      v_[lr].owner = uAuxF::IIF(rt::in(uVPAData::c.Race[w8.owner], {{1,1}, {2,2}, {3,3}, {5,5}}), uVPAData::c.Race[w8.owner], uAuxF::IIF(uVPAData::v.Addon.NU && uVPAData::c.Race[w8.owner] == 4, 4, 3));
      // 4.1.15: Fascist beams
      uTCombat::c.PvcrSimPlayer[lr] = w8.owner;
      // 4.1.71
      if (uVPAData::c.ltype == uVPAData::LockS) {
        uVCS::pc.CombatSimulation_PhSimLvl[lr] = uUtilExt::GetShipExpLevel(uVPAData::c.lock & uVPAData::LockLo);
      } else {
        uVCS::pc.CombatSimulation_PhSimLvl[lr] = 0;
      }
      // 4.1.73: experience level
      if (w8.Wl != -1 && w8.weapons != -1) {
        v_[lr].weaps = w8.weapons;
        v_[lr].Wl = w8.Wl;
      }
      if (w8.Tl != -1 && w8.launchers != -1) {
        v_[lr].Tl = w8.Tl;
        v_[lr].launs = w8.launchers;
      }
      if (w8.TFnum != -1) {
        v_[lr].TFn = w8.TFnum;
      } else if (w8.mass != -1) {
        v_[lr].TFn = uAuxF::Min(w8.mass - uVPAData::v.Hulls[w8.hull].mass, v_[lr].TFn);
      }
      if (w8.damage != -1 && ((w8.weapons > 0 || w8.bays > 0) || w8.launchers > 0)) {
        v_[lr].shld = 100 - uAuxF::IIF(uVPAData::c.Race[w8.owner] == 2, uAuxF::Max(w8.damage - 50, 0), w8.damage);
      }
      if (w8.El != -1) {
        v_[lr].El = w8.El;
      }
      uVCS::pc.NeutrinoSide[lr] = v_[lr].shld > 0 && ColonyInNeutrino(w8.x, w8.y, w8.owner);
      if (NeutrinoOn(lr)) {
        v_[lr].shld = 150;
      }
    }
  }
  void NeutrinoBase(i16 planet) {                          // 0 = no base
    uVCS::pc.NeutrinoSide[uVPAData::Right] = planet > 0 && uNuGame::NuInNeutrino(uVPAData::v.TTurn->data->xyplan[planet][1], uVPAData::v.TTurn->data->xyplan[planet][2]);
    if (NeutrinoOn(uVPAData::Right)) {
      v_[uVPAData::Right].shld = 150;
    }
  }
  void AcceptPln() {
    uVPAData::PRec* p;
    uVPAData::BRec* b;
    p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[uVPAData::c.lock & uVPAData::LockLo];
    if (p == nullptr) {
      return;
    }
    {
      auto& w9 = v_[uVPAData::Right];
      v_[uVPAData::Right].hull = 0;
      rt::fill(&w9.name, 20, ' ');
      rt::move(&(*rt::nn(uVPAData::v.PlanName))[uVPAData::c.lock & uVPAData::LockLo], &w9.name, 20);
      w9.owner = uAuxF::IIF(rt::in(uVPAData::c.Race[rt::nn(p)->owner], {{1,1}, {2,2}, {3,3}, {5,5}}), uVPAData::c.Race[rt::nn(p)->owner], uAuxF::IIF(uVPAData::v.Addon.NU && uVPAData::c.Race[rt::nn(p)->owner] == 4, 4, 3));
      // 4.1.15
      uTCombat::c.PvcrSimPlayer[uVPAData::Right] = rt::nn(p)->owner;
      // 4.1.71
      if (rt::nn(p)->defense != -1) {
        w9.shpw = rt::nn(p)->defense;
      } else if (rt::nn(p)->colonists > 50) {
        w9.shpw = 50 + rt::round_(rt::sqrt_((double)((i64)rt::nn(p)->colonists - 50)));
      } else if (rt::nn(p)->colonists > 0) {
        w9.shpw = rt::nn(p)->colonists;
      } else {
        w9.shpw = 0;
      }
      w9.shld = 100;
      b = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[uVPAData::c.lock & uVPAData::LockLo];
      if (b == nullptr) {
        w9.crew = 0;
        w9.launs = 0;
        w9.Tl = 0;
        w9.TFn = 0;
        w9.Wl = 1;
      } else {
        w9.crew = 100;
        w9.launs = rt::nn(b)->defense;
        w9.Tl = rt::nn(b)->damage;
        w9.TFn = rt::nn(b)->fighters;
        w9.Wl = rt::nn(b)->Wl;
      }
    }
    NeutrinoBase(b != nullptr ? uVPAData::c.lock & uVPAData::LockLo : 0);
    PhFromBase(b);
    // 4.1.73
    DrawShip(uVPAData::Right);
  }
  // 4.1.19: half the price of one engine
  struct NuRules_F {
    CombatSimulation_F& up;
    Bool pln;
    uVPAData::LRtype lr;
    uVPAData::LRtype nlr;
    i16 m;
    i16 k;
    i16 fd;
    Bool Frigate(uVPAData::LRtype lr) {
      i16 i;
      i16 h;
      Bool Frigate_r;
      Frigate_r = uAuxF::No;
      h = uNuGame::NuHullOf(up.v_[lr].hull);
      for (rt::Up f12(i, 1, 22); f12.go; f12.next()) {
        if (uVCS::pc.Frigate_fh[i] == h) {
          Frigate_r = uAuxF::Yes;
        }
      }
      return Frigate_r;
    }
    void Note(const rt::PStr<255>& t) {
      if (up.nunote.len + t.len + 2 <= 79) {
        if (!rt::empty(up.nunote)) {
          rt::sassign(up.nunote, rt::cat(rt::sv(up.nunote), rt::lit(", ")));
        }
        rt::sassign(up.nunote, rt::cat(rt::sv(up.nunote), rt::sv(t)));
      }
    }
    void run() {
      for (rt::Up f13(lr, uVPAData::Left, uVPAData::Right); f13.go; f13.next()) {
        if (!(pln && lr == uVPAData::Right)) {
          nlr = (uVPAData::LRtype)((u8)lr ^ 1);
          if (up.v_[lr].launs > 0 && up.v_[lr].Tl >= 1 && up.v_[lr].Tl <= 11) {
            // torpedoes fired by lr
            uTCombat::c.NuTorpDist[lr] = uNuGame::v.NuTorpRange[up.v_[lr].Tl];
            if (!(pln && nlr == uVPAData::Right)) {
              m = uTCombat::c.NuTorpMiss[lr];
              if (uNuGame::NuHullElusive(up.v_[nlr].hull)) {
                k = uNuGame::NuSetInt(rt::AStr(rt::lit("torpedomissrateforsinglegunboats")));
                if (k <= 0) {
                  k = 90;
                }
                if (k > m) {
                  m = k;
                }
              }
              if (up.v_[lr].Tl == 11 && uNuGame::NuHullGravitonic(up.v_[nlr].hull)) {
                k = uNuGame::NuSetInt(rt::AStr(rt::lit("quantumtorpedomissrateforgravitonics")));
                if (k > 0 && k > m) {
                  m = k;
                }
              }
              if (m > 101) {
                m = 101;
              }
              uTCombat::c.NuTorpMiss[lr] = m;
            }
            if (uTCombat::c.NuTorpMiss[lr] != 35) {
              Note(rt::cat(rt::chs(uVCS::pc.NuRules_side[lr]), rt::lit(" torps miss "), rt::sv(uStrF::NStr0(uTCombat::c.NuTorpMiss[lr])), rt::lit("%")));
            }
            if (uTCombat::c.NuTorpDist[lr] != 300) {
              Note(rt::cat(rt::chs(uVCS::pc.NuRules_side[lr]), rt::lit(" torp range "), rt::sv(uStrF::NStr0(uTCombat::c.NuTorpDist[lr]))));
            }
          }
          fd = 0;
          // fighters shooting at lr
          if (uNuGame::NuHullElusive(up.v_[lr].hull)) {
            fd = uNuGame::NuSetInt(rt::AStr(rt::lit("elusivefighterdefense")));
          }
          if (up.v_[lr].owner == 1 && (uVPAData::c.VCSet & 1) == 0 && Frigate(lr)) {
            k = uNuGame::NuSetInt(rt::AStr(rt::lit("fedfrigatefighterdefense")));
            if (k > fd) {
              fd = k;
            }
          }
          if (fd > 100) {
            fd = 100;
          }
          uTCombat::c.NuFtrDef[lr] = fd;
          if (fd > 0 && up.v_[nlr].bays > 0) {
            Note(rt::cat(rt::lit("fighters miss "), rt::chs(uVCS::pc.NuRules_side[lr]), rt::lit(" "), rt::sv(uStrF::NStr0(fd)), rt::lit("%")));
          }
        }
      }
      if (pln && uVCS::pc.CombatSimulation_NuSimRad && up.v_[uVPAData::Right].crew != 0) {
        Note(rt::PStr<255>(rt::lit("radiation base +200 kt")));
      }
      // 4.1.14
      // 4.1.15: Fascist beams charge twice as fast (own hulls only where the game
      // says so - known only for the own race), squadrons lose no crew
      for (rt::Up f14(lr, uVPAData::Left, uVPAData::Right); f14.go; f14.next()) {
        if (up.v_[lr].owner == 4 && uNuGame::NuSetOn(rt::AStr(rt::lit("fascistdoublebeams")))) {
          if ((((pln && lr == uVPAData::Right) || !uNuGame::NuSetOn(rt::AStr(rt::lit("racehullsonlyfascistdoublebeams")))) || uVPAData::c.Race[uVPAData::v.player] != 4) || uNuGame::NuIsRaceHull(uNuGame::NuHullOf(up.v_[lr].hull))) {
            uTCombat::c.NuBeamRate[lr] = 2;
            Note(rt::cat(rt::chs(uVCS::pc.NuRules_side[lr]), rt::lit(" beams x2")));
          }
        }
        if (!(pln && lr == uVPAData::Right)) {
          k = uNuGame::NuHullOf(up.v_[lr].hull);
          if (((k == 1065 || k == 1071) || k == 2065) || k == 2071) {
            uTCombat::c.NuCrewDef[lr] = 100;
            uTCombat::c.NuSquad[lr] = uAuxF::Yes;
            // 4.1.19
            Note(rt::cat(rt::chs(uVCS::pc.NuRules_side[lr]), rt::lit(" squadron")));
          }
          if (uVCS::pc.CombatSimulation_NuSimSSG[lr] > 0 && rt::in(up.v_[lr].El, {{1,9}})) {
            // 4.1.19
            uTCombat::c.NuShMax[lr] = 100 + 25 * uVCS::pc.CombatSimulation_NuSimSSG[lr];
            Note(rt::cat(rt::chs(uVCS::pc.NuRules_side[lr]), rt::lit(" shield gen +"), rt::sv(uStrF::NStr0(uVCS::pc.CombatSimulation_SsgMass[up.v_[lr].El] * uVCS::pc.CombatSimulation_NuSimSSG[lr])), rt::lit(" kt")));
          }
        }
      }
      for (int s = 0; s < 2; s++) {                         // 1.0.31
        const uVPAData::LRtype side = (uVPAData::LRtype)s;
        if (up.NeutrinoOn(side) && uTCombat::c.NuShMax[side] < 150) {
          uTCombat::c.NuShMax[side] = 150;
          Note(rt::cat(rt::chs(uVCS::pc.NuRules_side[side]), rt::lit(" neutrino shield +50%")));
        }
      }
      for (rt::Up f15(lr, uVPAData::Left, uVPAData::Right); f15.go; f15.next()) {
        // GP 1.0.1: was only the planet's bays
        nlr = (uVPAData::LRtype)((u8)lr ^ 1);
        if (!(pln && nlr == uVPAData::Right)) {
          if (uNuGame::NuHullOf(up.v_[nlr].hull) == 2050 && uVPAData::NuR(up.v_[lr].owner) != 1) {
            uTCombat::c.NuDisrupt[lr] = uAuxF::Yes;
            up.d.dd[lr].bays = uAuxF::Max(0, up.d.dd[lr].bays - 2);
            Note(rt::cat(rt::chs(uVCS::pc.NuRules_side[lr]), rt::lit(" uncharged, bays -2")));
          }
        }
      }
      if (!pln && uNuGame::NuSetOn(rt::AStr(rt::lit("galacticpower"))) && uNuGame::NuHullOf(up.v_[uVPAData::Right].hull) == 70 && uNuGame::NuHullOf(up.v_[uVPAData::Left].hull) != 70) {
        Note(rt::PStr<255>(rt::lit("Gorbie fights from the left: swap")));
      }
    }
  };
  void NuRules(Bool pln) {
    NuRules_F f_{*this, pln};
    f_.run();
  }
  void WriteNuNote() {
    uScreen::Clear(0, 446, uScreen::SRX, 453);
    if (rt::empty(nunote)) {
      return;
    }
    uptcgraph::SetColor(uptcgraph::Yellow);
    uptcgraph::OutTextXY(0, 446, rt::copy(rt::cat(rt::lit("NU: "), rt::sv(nunote)), 1, 79));
  }
  Bool PvcrOn() {
    Bool PvcrOn_r;
    PvcrOn_r = uVPAData::c.PHOST && !uVPAData::v.Addon.NU;
    return PvcrOn_r;
  }
  u16 PvcrCaps() {
    u16 PvcrCaps_r;
    if (uPVCRALG::v.VcrFileCaps != 0) {
      PvcrCaps_r = uPVCRALG::v.VcrFileCaps;
    } else if (rt::cmp(rt::sv(uVPAData::v.PHOSTver), rt::lit("4")) >= 0) {
      PvcrCaps_r = 7;
    } else {
      PvcrCaps_r = 0;
    }
    return PvcrCaps_r;
  }
  void PvcrFight(Bool Show) {
    if (uVCS::pc.CombatSimulation_PvSeed != 0) {
      d.K0 = (i16)uVCS::pc.CombatSimulation_PvSeed;
    }
    if (Show) {
      uTCombat::CombatPHost(d, Show, uVPAData::c.VCSpeed, (uVPAData::c.VCSet & 8) != 0, uAuxF::No, PvcrCaps(), rt::cmp(rt::sv(uVPAData::v.PHOSTver), rt::lit("3")) >= 0, uAuxF::Yes);
    } else {
      uTCombat::CombatPHost(d, uAuxF::No, 0, uAuxF::No, uAuxF::No, PvcrCaps(), rt::cmp(rt::sv(uVPAData::v.PHOSTver), rt::lit("3")) >= 0, uAuxF::Yes);
    }
  }
  void StartCombat(u8 RND, Bool Show) {
    rt::File f;
    Bool pln;
    i16 i;
    i16 k;
    u8 mw;
    u8 mb;
    u8 ml;
    uVPAData::LRtype lr;
    if (v_[uVPAData::Left].name[1] == 0x00 || v_[uVPAData::Right].name[1] == 0x00) {
      return;
    }
    pln = v_[uVPAData::Right].hull == 0;
    if (RND > 119) {
      RND = 1;
    } else if (RND == 0) {
      RND = 119;
    }
    uVCS::pc.RR = RND;
    d.K0 = uVCS::pc.RR;
    d.int0 = 0;
    if (!pln) {
      d.plnpic = 0;
      d.planet = 0;
      d.shpw[uVPAData::Left] = v_[uVPAData::Left].shpw + uVPAData::v.Engines[v_[uVPAData::Left].El].cost * uVPAData::c.ESBonus / 100;
      d.shpw[uVPAData::Right] = v_[uVPAData::Right].shpw + uVPAData::v.Engines[v_[uVPAData::Right].El].cost * uVPAData::c.ESBonus / 100;
    } else {
      d.plnpic = rt::random32(49) + 1;
      d.planet = 1;
      d.shpw[uVPAData::Left] = v_[uVPAData::Left].shpw;
      d.shpw[uVPAData::Right] = v_[uVPAData::Right].shpw + 100 + uAuxF::IIF(v_[uVPAData::Right].crew == 0, 0, v_[uVPAData::Right].launs) + uAuxF::IIF(uVPAData::v.Addon.NU && uVCS::pc.CombatSimulation_NuSimRad && v_[uVPAData::Right].crew != 0, 200, 0);
      // 4.1.14
      if (!PhOn()) {
        v_[uVPAData::Right].dam = 0;
      }
    }
    rt::move(&v_[uVPAData::Left].name, &d.dd[uVPAData::Left].name, 42);
    rt::move(&v_[uVPAData::Right].name, &d.dd[uVPAData::Right].name, 22);
    if (!pln) {
      rt::move(&v_[uVPAData::Right].crew, &d.dd[uVPAData::Right].crew, 20);
    } else {
      {
        auto& w10 = d.dd[uVPAData::Right];
        w10.id = 0;
        w10.race = v_[uVPAData::Right].owner;
        // race
        w10.pic = v_[uVPAData::Right].pic;
        // pic
        w10.wl = uAuxF::Max(1, uAuxF::Max(uAuxF::Min(rt::round_(rt::sqrt_((double)v_[uVPAData::Right].shpw / 2.0)), 10), uAuxF::IIF(v_[uVPAData::Right].crew != 0, v_[uVPAData::Right].Wl, 0)));
        // Wl
        w10.weaps = uAuxF::Min(rt::round_(rt::sqrt_((double)(d.shpw[uVPAData::Right] - 100) / 3.0)), 10);
        // weaps
        w10.bays = rt::round_(rt::sqrt_((double)v_[uVPAData::Right].shpw));
        // bays
        w10.tfn = w10.bays + v_[uVPAData::Right].TFn;
        // TFn
        if (uVPAData::v.Addon.NU) {
          // 4.0a13: planets.nu: fewer bays than fighters
          w10.bays = rt::trunc_(rt::sqrt_((double)v_[uVPAData::Right].shpw));
          w10.tfn = rt::round_((double)rt::sqrt_((float)uAuxF::Max(v_[uVPAData::Right].shpw, 1) - 0.75f)) + v_[uVPAData::Right].TFn;
          if (v_[uVPAData::Right].shpw < 1) {
            w10.tfn = v_[uVPAData::Right].TFn;
          }
        }
        w10.crew = w10.tfn;
        // crew
        if (v_[uVPAData::Right].crew != 0) {
          w10.bays += 5;
        }
        // base: +5 bays
        w10.tl = 0;
        w10.launs = 0;
        // Tl,launs
        bfn = w10.tfn;
      }
    }
    for (rt::Up f16(lr, uVPAData::Left, uVPAData::Right); f16.go; f16.next()) {
      d.shld[lr] = v_[lr].shld;
      if (lr == uVPAData::Right && pln) {
        break;
      }
      if (uVPAData::v.Addon.NU && uNuGame::v.NuInfo && uVCS::pc.CombatSimulation_NuSimSSG[lr] > 0 && rt::in(v_[lr].El, {{1,9}})) {
        // 4.1.19: combat mass of the Shield Generator
        d.shpw[lr] += uVCS::pc.CombatSimulation_SsgMass[v_[lr].El] * uVCS::pc.CombatSimulation_NuSimSSG[lr];
      }
      if (d.dd[lr].race == 1 && (uVPAData::c.VCSet & 1) == 0) {
        // VCSet and 1=0 -> Fed ON
        d.shpw[lr] += 50;
        if (!uVPAData::v.Addon.NU) {
          // 4.0a13: planets.nu recharges the Fed shields after the fight
          d.shld[lr] = uAuxF::Min(d.shld[lr] + 25, 100 - d.dd[lr].dam);
        }
        if (d.dd[lr].bays > 0) {
          d.dd[lr].bays += 3;
        }
      } else {
        k = uAuxF::IIF(d.dd[lr].race == 2, uAuxF::Max(d.dd[lr].dam - 50, 0), d.dd[lr].dam);
        if (uVPAData::c.PHOST) {
          {
            auto& w11 = uVPAData::v.Hulls[v_[lr].hull];
            mw = w11.weapons - w11.weapons * k / 100;
            mb = w11.bays - w11.bays * k / 100;
            ml = w11.launchers - w11.launchers * k / 100;
          }
        } else {
          mw = 10 - k / 10;
          mb = mw;
          ml = mb;
        }
        d.dd[lr].weaps = uAuxF::Max(0, uAuxF::Min(d.dd[lr].weaps, mw));
        d.dd[lr].bays = uAuxF::Max(0, uAuxF::Min(d.dd[lr].bays, mb));
        d.dd[lr].launs = uAuxF::Max(0, uAuxF::Min(d.dd[lr].launs, ml));
      }
    }
    if ((uVPAData::c.VCSet & 4) == 0 && !pln && alw_rnd >= 400 && (d.shpw[uVPAData::Right] > 140 || (uVPAData::v.Addon.NU && d.shpw[uVPAData::Right] == 140)) && v_[uVPAData::Left].bays > 0) {
      // 4.1.3
      d.shpw[uVPAData::Right] += 360;
    }
    // Anti-LeftWin
    if (!Show && !uVCS::pc.VCQuiet) {
      uScreen::Clear(176, StartY, 287, 255);
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(176, StartY, rt::PStr<255>(rt::lit("SIMULATING....")));
    }
    pics::fight_hull[0] = v_[uVPAData::Left].hull;
    pics::fight_hull[1] = v_[uVPAData::Right].hull;
    uTCombat::NuCombatDefaults();
    // 4.0.29
    nunote.len = 0;
    if (PhOn()) {
      PhUnits(pln);
    }
    // 4.1.73: the PHost units
    if (uVPAData::v.Addon.NU && uNuGame::v.NuInfo) {
      NuRules(pln);
    }
    if (PvcrOn()) {
      PvcrFight(Show);
    } else {
      // 4.1.71
      uTCombat::Combat(d, Show, uVPAData::c.VCSpeed, (uVPAData::c.VCSet & 8) != 0, uAuxF::No);
    }
    uTCombat::NuCombatDefaults();
    if (PhOn()) {
      PhAfterFight(pln);
    }
    // 4.1.73
    if (uVPAData::v.Addon.NU && (uVPAData::c.VCSet & 1) == 0) {
      // 4.0a13: Fed shields +25% after the fight
      for (rt::Up f17(lr, uVPAData::Left, uVPAData::Right); f17.go; f17.next()) {
        if ((lr == uVPAData::Left || !pln) && d.dd[lr].race == 1 && d.dd[lr].crew > 0 && d.dd[lr].dam < 100) {
          d.shld[lr] = uAuxF::Min(d.shld[lr] + 25, 100 - d.dd[lr].dam);
        }
      }
    }
    if (uVPAData::v.Addon.NU && uNuGame::v.NuInfo) {
      // 4.1.19: Shield Generator: +25% for each after the fight
      for (rt::Up f18(lr, uVPAData::Left, uVPAData::Right); f18.go; f18.next()) {
        if ((lr == uVPAData::Left || !pln) && uVCS::pc.CombatSimulation_NuSimSSG[lr] > 0 && d.dd[lr].crew > 0 && d.dd[lr].dam < 100 && !rt::in(d.dd[lr].pic, {{uTCombat::ExplPic,uTCombat::ExplPic}, {uTCombat::SurrPic,uTCombat::SurrPic}})) {
          d.shld[lr] = uAuxF::Min(d.shld[lr] + 25 * uVCS::pc.CombatSimulation_NuSimSSG[lr], uAuxF::IIF(d.dd[lr].dam <= 0, 100 + 25 * uVCS::pc.CombatSimulation_NuSimSSG[lr], uAuxF::Max(0, 100 - d.dd[lr].dam)));
        }
      }
    }
    if (uVCS::pc.VCQuiet) {
      return;
    }
    // 4.1.64: many fights, the averages afterwards
    if (!Show) {
      uScreen::Clear(176, StartY, 287, 255);
    }
    WriteAtt();
    WriteResult();
    WriteNuNote();
    // 4.0.29
    if (Show) {
      for (rt::Up f19(lr, uVPAData::Left, uVPAData::Right); f19.go; f19.next()) {
        if (d.dd[lr].pic == uTCombat::ExplPic) {
          LoadPicture(lr);
        }
        DrawShip(lr);
      }
    }
  }
  // 4.1.48: the future simulation - in how many of SimFN fights (in %) the
  // own ship SimFA is lost against the ship SimFB, or against the planet
  // SimFPl with its base SimFBs (SimFB=nil). Nothing is drawn.
  struct DoSimFights_F {
    CombatSimulation_F& up;
    Bool pln;
    i16 i;
    i16 k;
    i16 lost;
    u8 mw;
    u8 mb;
    u8 ml;
    uVPAData::LRtype lr;
    u8 RND;
    uVPAData::SRec* a;
    uVPAData::SRec* b;
    i16 DoSimFights_r;
    void FromShip(uVPAData::LRtype lr, uVPAData::SRec* s) {
      rt::fill(&up.v_[lr], uVCS::VRSize, (int)0);
      {
        auto& w12 = uVPAData::v.Hulls[rt::nn(s)->hull];
        up.v_[lr].hull = rt::nn(s)->hull;
        up.v_[lr].shpw = w12.mass;
        rt::fill(&up.v_[lr].name, 20, ' ');
        rt::move(&w12.name[1], &up.v_[lr].name, 18);
        up.v_[lr].crew = w12.crew;
        up.v_[lr].pic = w12.pic;
        up.v_[lr].weaps = w12.weapons;
        if (w12.weapons > 0) {
          up.v_[lr].Wl = 10;
        }
        up.v_[lr].bays = w12.bays;
        up.v_[lr].launs = w12.launchers;
        if (w12.launchers > 0) {
          up.v_[lr].Tl = 10;
        }
        if ((w12.bays | w12.launchers) != 0) {
          up.v_[lr].TFn = w12.cargo;
        }
        if ((w12.weapons | w12.bays | w12.launchers) != 0) {
          up.v_[lr].shld = 100;
        }
        up.v_[lr].El = 9;
      }
      {
        auto& w13 = (*rt::nn(s));
        if (w13.damage > 0) {
          up.v_[lr].dam = w13.damage;
        }
        if (w13.crew > 0) {
          up.v_[lr].crew = w13.crew;
        }
        up.v_[lr].owner = uAuxF::IIF(rt::in(uVPAData::c.Race[w13.owner], {{1,1}, {2,2}, {3,3}, {5,5}}), uVPAData::c.Race[w13.owner], uAuxF::IIF(uVPAData::v.Addon.NU && uVPAData::c.Race[w13.owner] == 4, 4, 3));
        uTCombat::c.PvcrSimPlayer[lr] = w13.owner;
        // 4.1.71
        uVCS::pc.CombatSimulation_PhSimLvl[lr] = uUtilExt::GetShipExpLevel(up.PhShipId(s));
        // 4.1.73: experience level
        if (w13.Wl > 0 && w13.weapons >= 0) {
          up.v_[lr].weaps = w13.weapons;
          up.v_[lr].Wl = w13.Wl;
        }
        if (w13.Tl > 0 && w13.launchers >= 0) {
          up.v_[lr].Tl = w13.Tl;
          up.v_[lr].launs = w13.launchers;
        }
        if (w13.TFnum >= 0) {
          up.v_[lr].TFn = w13.TFnum;
        } else if (w13.mass > 0) {
          up.v_[lr].TFn = uAuxF::Max(0, uAuxF::Min(w13.mass - uVPAData::v.Hulls[w13.hull].mass, up.v_[lr].TFn));
        }
        if (w13.damage >= 0 && ((up.v_[lr].weaps > 0 || up.v_[lr].bays > 0) || up.v_[lr].launs > 0)) {
          up.v_[lr].shld = 100 - uAuxF::IIF(uVPAData::c.Race[w13.owner] == 2, uAuxF::Max(w13.damage - 50, 0), w13.damage);
        }
        if (w13.El >= 1 && w13.El <= 9) {
          up.v_[lr].El = w13.El;
        }
        uVCS::pc.NeutrinoSide[lr] = up.v_[lr].shld > 0 && ColonyInNeutrino(w13.x, w13.y, w13.owner);
        if (up.NeutrinoOn(lr)) {
          up.v_[lr].shld = 150;
        }
      }
    }
    void FromPlanet(uVPAData::PRec* p, uVPAData::BRec* bb) {
      rt::fill(&up.v_[uVPAData::Right], uVCS::VRSize, (int)0);
      {
        auto& w14 = up.v_[uVPAData::Right];
        w14.hull = 0;
        if (bb != nullptr) {
          w14.name = uVCS::pc.PBName1;
        } else {
          w14.name = uVCS::pc.PBName2;
        }
        w14.owner = uAuxF::IIF(rt::in(uVPAData::c.Race[rt::nn(p)->owner], {{1,1}, {2,2}, {3,3}, {5,5}}), uVPAData::c.Race[rt::nn(p)->owner], uAuxF::IIF(uVPAData::v.Addon.NU && uVPAData::c.Race[rt::nn(p)->owner] == 4, 4, 3));
        uTCombat::c.PvcrSimPlayer[uVPAData::Right] = rt::nn(p)->owner;
        // 4.1.71
        if (rt::nn(p)->defense >= 0) {
          w14.shpw = rt::nn(p)->defense;
        } else if (rt::nn(p)->colonists > 50) {
          w14.shpw = 50 + rt::round_(rt::sqrt_((double)((i64)rt::nn(p)->colonists - 50)));
        } else if (rt::nn(p)->colonists > 0) {
          w14.shpw = rt::nn(p)->colonists;
        } else {
          w14.shpw = 0;
        }
        w14.shld = 100;
        if (bb == nullptr) {
          w14.crew = 0;
          w14.launs = 0;
          w14.Tl = 0;
          w14.TFn = 0;
          w14.Wl = 1;
        } else {
          w14.crew = 100;
          w14.launs = uAuxF::Max(0, rt::nn(bb)->defense);
          w14.Tl = uAuxF::Max(0, rt::nn(bb)->damage);
          w14.TFn = uAuxF::Max(0, rt::nn(bb)->fighters);
          w14.Wl = uAuxF::Max(1, rt::nn(bb)->Wl);
        }
      }
      up.PhFromBase(bb);
    }
    i16 run() {
      DoSimFights_r = 0;
      a = (uVPAData::SRec*)uVCS::pv.SimFA;
      b = (uVPAData::SRec*)uVCS::pv.SimFB;
      if ((a == nullptr || (b == nullptr && uVCS::pv.SimFPl == nullptr)) || uVCS::pv.SimFN < 1) {
        return DoSimFights_r;
      }
      if (rt::nn(a)->hull < 1 || rt::nn(a)->hull > uVPAData::NUM_HULLS) {
        return DoSimFights_r;
      }
      if (b != nullptr && (rt::nn(b)->hull < 1 || rt::nn(b)->hull > uVPAData::NUM_HULLS)) {
        return DoSimFights_r;
      }
      up.alw_rnd = 0;
      uVPAData::c.VCSet = uVPAData::c.VCSet & 246 | (u8)!uVPAData::c.FedCrew & 1;
      if (uVPAData::c.PHOST) {
        uVPAData::c.VCSet = uVPAData::c.VCSet | 4;
      }
      lost = 0;
      for (rt::Up f20(i, 1, uVCS::pv.SimFN); f20.go; f20.next()) {
        FromShip(uVPAData::Left, a);
        if (b != nullptr) {
          FromShip(uVPAData::Right, b);
          if (uNuRules::HarmonicFight(*a, *b)) {
            up.v_[uVPAData::Right].shld = 0;               // 1.0.22
          }
        } else {
          FromPlanet((uVPAData::PRec*)uVCS::pv.SimFPl, (uVPAData::BRec*)uVCS::pv.SimFBs);
          up.NeutrinoBase(uVCS::pv.SimFBs != nullptr ? uVPAData::PlanetIdOf((uVPAData::PRec*)uVCS::pv.SimFPl) : 0);
        }
        RND = 1 + rt::idiv((i - 1) * 119, uVCS::pv.SimFN);
        pln = up.v_[uVPAData::Right].hull == 0;
        if (RND > 119) {
          RND = 1;
        } else if (RND == 0) {
          RND = 119;
        }
        uVCS::pc.RR = RND;
        up.d.K0 = uVCS::pc.RR;
        up.d.int0 = 0;
        if (!pln) {
          up.d.plnpic = 0;
          up.d.planet = 0;
          up.d.shpw[uVPAData::Left] = up.v_[uVPAData::Left].shpw + uVPAData::v.Engines[up.v_[uVPAData::Left].El].cost * uVPAData::c.ESBonus / 100;
          up.d.shpw[uVPAData::Right] = up.v_[uVPAData::Right].shpw + uVPAData::v.Engines[up.v_[uVPAData::Right].El].cost * uVPAData::c.ESBonus / 100;
        } else {
          up.d.plnpic = rt::random32(49) + 1;
          up.d.planet = 1;
          up.d.shpw[uVPAData::Left] = up.v_[uVPAData::Left].shpw;
          up.d.shpw[uVPAData::Right] = up.v_[uVPAData::Right].shpw + 100 + uAuxF::IIF(up.v_[uVPAData::Right].crew == 0, 0, up.v_[uVPAData::Right].launs) + uAuxF::IIF(uVPAData::v.Addon.NU && uVCS::pc.CombatSimulation_NuSimRad && up.v_[uVPAData::Right].crew != 0, 200, 0);
          // 4.1.14
          if (!up.PhOn()) {
            up.v_[uVPAData::Right].dam = 0;
          }
        }
        rt::move(&up.v_[uVPAData::Left].name, &up.d.dd[uVPAData::Left].name, 42);
        rt::move(&up.v_[uVPAData::Right].name, &up.d.dd[uVPAData::Right].name, 22);
        if (!pln) {
          rt::move(&up.v_[uVPAData::Right].crew, &up.d.dd[uVPAData::Right].crew, 20);
        } else {
          {
            auto& w15 = up.d.dd[uVPAData::Right];
            w15.id = 0;
            w15.race = up.v_[uVPAData::Right].owner;
            // race
            w15.pic = up.v_[uVPAData::Right].pic;
            // pic
            w15.wl = uAuxF::Max(1, uAuxF::Max(uAuxF::Min(rt::round_(rt::sqrt_((double)up.v_[uVPAData::Right].shpw / 2.0)), 10), uAuxF::IIF(up.v_[uVPAData::Right].crew != 0, up.v_[uVPAData::Right].Wl, 0)));
            // Wl
            w15.weaps = uAuxF::Min(rt::round_(rt::sqrt_((double)(up.d.shpw[uVPAData::Right] - 100) / 3.0)), 10);
            // weaps
            w15.bays = rt::round_(rt::sqrt_((double)up.v_[uVPAData::Right].shpw));
            // bays
            w15.tfn = w15.bays + up.v_[uVPAData::Right].TFn;
            // TFn
            if (uVPAData::v.Addon.NU) {
              // 4.0a13: planets.nu: fewer bays than fighters
              w15.bays = rt::trunc_(rt::sqrt_((double)up.v_[uVPAData::Right].shpw));
              w15.tfn = rt::round_((double)rt::sqrt_((float)uAuxF::Max(up.v_[uVPAData::Right].shpw, 1) - 0.75f)) + up.v_[uVPAData::Right].TFn;
              if (up.v_[uVPAData::Right].shpw < 1) {
                w15.tfn = up.v_[uVPAData::Right].TFn;
              }
            }
            w15.crew = w15.tfn;
            // crew
            if (up.v_[uVPAData::Right].crew != 0) {
              w15.bays += 5;
            }
            // base: +5 bays
            w15.tl = 0;
            w15.launs = 0;
            // Tl,launs
            up.bfn = w15.tfn;
          }
        }
        for (rt::Up f21(lr, uVPAData::Left, uVPAData::Right); f21.go; f21.next()) {
          up.d.shld[lr] = up.v_[lr].shld;
          if (lr == uVPAData::Right && pln) {
            break;
          }
          if (uVPAData::v.Addon.NU && uNuGame::v.NuInfo && uVCS::pc.CombatSimulation_NuSimSSG[lr] > 0 && rt::in(up.v_[lr].El, {{1,9}})) {
            // 4.1.19: combat mass of the Shield Generator
            up.d.shpw[lr] += uVCS::pc.CombatSimulation_SsgMass[up.v_[lr].El] * uVCS::pc.CombatSimulation_NuSimSSG[lr];
          }
          if (up.d.dd[lr].race == 1 && (uVPAData::c.VCSet & 1) == 0) {
            // VCSet and 1=0 -> Fed ON
            up.d.shpw[lr] += 50;
            if (!uVPAData::v.Addon.NU) {
              // 4.0a13: planets.nu recharges the Fed shields after the fight
              up.d.shld[lr] = uAuxF::Min(up.d.shld[lr] + 25, 100 - up.d.dd[lr].dam);
            }
            if (up.d.dd[lr].bays > 0) {
              up.d.dd[lr].bays += 3;
            }
          } else {
            k = uAuxF::IIF(up.d.dd[lr].race == 2, uAuxF::Max(up.d.dd[lr].dam - 50, 0), up.d.dd[lr].dam);
            if (uVPAData::c.PHOST) {
              {
                auto& w16 = uVPAData::v.Hulls[up.v_[lr].hull];
                mw = w16.weapons - w16.weapons * k / 100;
                mb = w16.bays - w16.bays * k / 100;
                ml = w16.launchers - w16.launchers * k / 100;
              }
            } else {
              mw = 10 - k / 10;
              mb = mw;
              ml = mb;
            }
            up.d.dd[lr].weaps = uAuxF::Max(0, uAuxF::Min(up.d.dd[lr].weaps, mw));
            up.d.dd[lr].bays = uAuxF::Max(0, uAuxF::Min(up.d.dd[lr].bays, mb));
            up.d.dd[lr].launs = uAuxF::Max(0, uAuxF::Min(up.d.dd[lr].launs, ml));
          }
        }
        if ((uVPAData::c.VCSet & 4) == 0 && !pln && up.alw_rnd >= 400 && (up.d.shpw[uVPAData::Right] > 140 || (uVPAData::v.Addon.NU && up.d.shpw[uVPAData::Right] == 140)) && up.v_[uVPAData::Left].bays > 0) {
          // 4.1.3
          up.d.shpw[uVPAData::Right] += 360;
        }
        // Anti-LeftWin
        uTCombat::NuCombatDefaults();
        up.nunote.len = 0;
        if (up.PhOn()) {
          up.PhUnits(pln);
        }
        // 4.1.73: the PHost units
        if (uVPAData::v.Addon.NU && uNuGame::v.NuInfo) {
          up.NuRules(pln);
        }
        if (up.PvcrOn()) {
          // 4.1.71: PHost: the fights spread over the PHost seeds
          uVCS::pc.CombatSimulation_PvSeed = 1 + rt::idiv((i - 1) * 65534, uVCS::pv.SimFN);
          up.PvcrFight(uAuxF::No);
          uVCS::pc.CombatSimulation_PvSeed = 0;
        } else {
          uTCombat::Combat(up.d, uAuxF::No, 0, uAuxF::No, uAuxF::No);
        }
        uTCombat::NuCombatDefaults();
        if (rt::in(up.d.dd[uVPAData::Left].pic, {{uTCombat::ExplPic,uTCombat::ExplPic}, {uTCombat::SurrPic,uTCombat::SurrPic}})) {
          ++lost;
        }
      }
      DoSimFights_r = rt::round_((double)rt::fdiv((float)lost * 100.0f, (float)uVCS::pv.SimFN));
      return DoSimFights_r;
    }
  };
  i16 DoSimFights() {
    DoSimFights_F f_{*this};
    return f_.run();
  }
  // 4.1.84: after many fights: what happens to a ship in more than 74.9 % of them is shown
  struct ShowEnd_F {
    CombatSimulation_F& up;
    i32 des1;
    i32 cap1;
    i32 des2;
    i32 cap2;
    i32 n;
    void One(uVPAData::LRtype lr, i32 des, i32 cap) {
      if (n <= 0 || uKeyboard::KeyPressed()) {
        return;
      }
      if (1000.0f * (float)des > 749.0f * (float)n) {
        uTCombat::EndShow(lr, uAuxF::Yes, (uVPAData::c.VCSet & 8) != 0, uVCS::pc.SX[uVPAData::Left] + uVCS::RX, uVCS::RY, uVCS::pc.SX[uVPAData::Right] + uVCS::RX, uVCS::RY);
        up.LoadPicture(lr);
        up.DrawPicture(lr);
      } else if (1000.0f * (float)cap > 749.0f * (float)n) {
        uTCombat::EndShow(lr, uAuxF::No, (uVPAData::c.VCSet & 8) != 0, uVCS::pc.SX[uVPAData::Left] + uVCS::RX, uVCS::RY, uVCS::pc.SX[uVPAData::Right] + uVCS::RX, uVCS::RY);
      }
    }
    void run() {
      One(uVPAData::Left, des1, cap1);
      if (up.d.planet == 0) {
        One(uVPAData::Right, des2, cap2);
      } else {
        One(uVPAData::Right, 0, (i64)des2 + cap2);
      }
    }
  };
  void ShowEnd(i32 des1, i32 cap1, i32 des2, i32 cap2, i32 n) {
    ShowEnd_F f_{*this, des1, cap1, des2, cap2, n};
    f_.run();
  }
  struct FindWorstCase_F {
    CombatSimulation_F& up;
    uVPAData::LRtype lr;
    i16 i;
    i16 j;
    uVPAData::LRtype other;
    i16 maxDam;
    i16 minDam;
    i16 maxSh;
    i16 minSh;
    u8 idx;
    rt::Arr<i16,0,1> limit;
    rt::Arr<i16,0,1> destr;
    rt::Arr<i16,0,1> captu;
    void CountStats(uVPAData::LRtype lr) {
      if (up.d.dd[lr].dam > limit[lr]) {
        destr[lr] = destr[lr] + 1;
      } else if (lr == uVPAData::Left || up.d.planet == 0) {
        if (up.d.dd[lr].crew <= 0) {
          captu[lr] = captu[lr] + 1;
        }
      }
    }
    void WriteStats() {
      double f;
      rt::PStr<255> s;
      up.ClearStats();
      uptcgraph::SetColor(uptcgraph::LightGray);
      f = (double)destr[uVPAData::Left];
      f = f / 119.0;
      rt::str(rt::fr(f * 100.0, 5, 1), s);
      uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Left], 380, rt::cat(rt::lit("Killed      : "), rt::sv(uStrF::NStr0(destr[uVPAData::Left])), rt::lit(" ("), rt::sv(s), rt::lit("%)")));
      f = (double)captu[uVPAData::Left];
      f = f / 119.0;
      rt::str(rt::fr(f * 100.0, 5, 1), s);
      uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Left], 392, rt::cat(rt::lit("Captured    : "), rt::sv(uStrF::NStr0(captu[uVPAData::Left])), rt::lit(" ("), rt::sv(s), rt::lit("%)")));
      if (up.d.planet == 0) {
        f = (double)destr[uVPAData::Right];
        f = f / 119.0;
        rt::str(rt::fr(f * 100.0, 5, 1), s);
        uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 380, rt::cat(rt::lit("Killed      : "), rt::sv(uStrF::NStr0(destr[uVPAData::Right])), rt::lit(" ("), rt::sv(s), rt::lit("%)")));
        f = (double)captu[uVPAData::Right];
        f = f / 119.0;
        rt::str(rt::fr(f * 100.0, 5, 1), s);
        uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 392, rt::cat(rt::lit("Captured    : "), rt::sv(uStrF::NStr0(captu[uVPAData::Right])), rt::lit(" ("), rt::sv(s), rt::lit("%)")));
      } else {
        f = (double)destr[uVPAData::Right];
        f = f / 119.0;
        rt::str(rt::fr(f * 100.0, 5, 1), s);
        uptcgraph::OutTextXY(uVCS::pc.SX[uVPAData::Right], 392, rt::cat(rt::lit("Captured    : "), rt::sv(uStrF::NStr0(destr[uVPAData::Right])), rt::lit(" ("), rt::sv(s), rt::lit("%)")));
      }
    }
    void UpdateExtrema() {
      maxDam = uAuxF::Max(up.d.dd[lr].dam, maxDam);
      minSh = uAuxF::Min(up.d.shld[lr], minSh);
      minDam = uAuxF::Min(up.d.dd[other].dam, minDam);
      maxSh = uAuxF::Max(up.d.shld[other], maxSh);
    }
    void run() {
      if (lr == uVPAData::Left) {
        other = uVPAData::Right;
      } else {
        other = uVPAData::Left;
      }
      if (up.v_[uVPAData::Left].name[1] == 0x00 || up.v_[uVPAData::Right].name[1] == 0x00) {
        return;
      }
      // 4.1.84: without both there is no fight
      maxDam = 0;
      minDam = 9999;
      maxSh = 0;
      minSh = 100;
      limit[uVPAData::Left] = uAuxF::IIF(up.v_[uVPAData::Left].owner == 2, 150, 99);
      limit[uVPAData::Right] = uAuxF::IIF(up.v_[uVPAData::Right].owner == 2 && up.d.planet == 0, 150, 99);
      destr[uVPAData::Left] = 0;
      destr[uVPAData::Right] = 0;
      captu[uVPAData::Left] = 0;
      captu[uVPAData::Right] = 0;
      j = 0;
      for (rt::Up f22(i, 1, 119); f22.go; f22.next()) {
        up.alw_rnd = rt::random32(1000);
        up.StartCombat(i, false);
        // count losses and captures
        CountStats(uVPAData::Left);
        CountStats(uVPAData::Right);
        // remember worst case
        if (up.d.dd[lr].dam > maxDam && maxDam <= limit[lr]) {
          UpdateExtrema();
          idx = i;
        } else if (up.d.dd[lr].dam == maxDam || up.d.dd[lr].dam > limit[lr]) {
          if (up.d.shld[lr] < minSh) {
            UpdateExtrema();
            idx = i;
          } else {
            // OutTextXY(j*40,ResY+6*12, NStr0(maxSh)); inc(j);
            if (up.d.dd[other].dam < minDam) {
              UpdateExtrema();
              idx = i;
            } else if (up.d.shld[other] > maxSh) {
              UpdateExtrema();
              idx = i;
            }
          }
        }
      }
      up.alw_rnd = rt::random32(1000);
      up.StartCombat(idx, false);
      WriteStats();
      up.ShowEnd(destr[uVPAData::Left], captu[uVPAData::Left], destr[uVPAData::Right], captu[uVPAData::Right], 119);
    }
  };
  void FindWorstCase(uVPAData::LRtype lr) {
    FindWorstCase_F f_{*this, lr};
    f_.run();
  }
  // 4.1.64: without animation S fights N times (each with the next of the
  // 119 random seeds of the host, and a new Anti-LeftWin draw) and shows
  // the averages (sign: a diameter) and how often each side was destroyed
  // or captured
  struct ManyFights_F {
    CombatSimulation_F& up;
    i16 step;
    i32 n;
    i32 k;
    i32 rnd0;
    uVPAData::LRtype lr;
    rt::Arr<double,0,1> sh;
    rt::Arr<double,0,1> dm;
    rt::Arr<double,0,1> cr;
    rt::Arr<double,0,1> tf;
    rt::Arr<i32,0,1> des;
    rt::Arr<i32,0,1> cap;
    rt::PStr<255> s;
    rt::PStr<255> t;
    static constexpr rt::SV AVG = rt::lit("\355");
    rt::PStr<255> F1(double v_) {
      rt::PStr<255> r;
      rt::PStr<255> F1_r;
      rt::str(rt::fr(v_, 0, 1), r);
      rt::sassign(F1_r, rt::sv(r));
      return F1_r;
    }
    void run() {
      switch (uVCS::pc.VCNum) {
      case 0: {
        n = 1;
        break;
      }
      case 1: {
        n = 10;
        break;
      }
      case 2: {
        n = 100;
        break;
      }
      case 3: {
        n = 1000;
        break;
      }
      default: {
        n = 10000;
        break;
      }
      }
      if (up.v_[uVPAData::Left].name[1] == 0x00 || up.v_[uVPAData::Right].name[1] == 0x00) {
        return;
      }
      if (n == 1) {
        up.alw_rnd = rt::random32(1000);
        up.StartCombat(uVCS::pc.RR + step, uAuxF::No);
        return;
      }
      for (rt::Up f23(lr, uVPAData::Left, uVPAData::Right); f23.go; f23.next()) {
        sh[lr] = 0.0;
        dm[lr] = 0.0;
        cr[lr] = 0.0;
        tf[lr] = 0.0;
        des[lr] = 0;
        cap[lr] = 0;
      }
      uScreen::Clear(176, StartY, 287, 255);
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(176, StartY, rt::PStr<255>(rt::lit("SIMULATING....")));
      rnd0 = uVCS::pc.RR;
      uVCS::pc.VCQuiet = true;
      for (rt::Up f24(k, 0, (i64)n - 1); f24.go; f24.next()) {
        up.alw_rnd = rt::random32(1000);
        if (up.PvcrOn()) {
          uVCS::pc.CombatSimulation_PvSeed = 1 + rt::random32(65535);
        }
        // 4.1.71: PHost: any of its 65535 seeds
        up.StartCombat(((rnd0 + step * ((i64)k + 1) - 1) % 119 + 119) % 119 + 1, uAuxF::No);
        uVCS::pc.CombatSimulation_PvSeed = 0;
        for (rt::Up f25(lr, uVPAData::Left, uVPAData::Right); f25.go; f25.next()) {
          {
            auto& w17 = up.d.dd[lr];
            sh[lr] = sh[lr] + (double)up.d.shld[lr];
            dm[lr] = dm[lr] + (double)w17.dam;
            cr[lr] = cr[lr] + (double)w17.crew;
            tf[lr] = tf[lr] + (double)w17.tfn;
            if (w17.pic == uTCombat::ExplPic) {
              ++des[lr];
            } else if (w17.pic == uTCombat::SurrPic) {
              ++cap[lr];
            }
          }
        }
        if ((k & 255) == 255) {
          if (uKeyboard::KeyPressed() && uKeyboard::ReadKey() == 27) {
            n = (i64)k + 1;
            break;
          }
        }
      }
      uVCS::pc.VCQuiet = false;
      uScreen::Clear(176, StartY, 287, 255);
      up.WriteAtt();
      up.ClearResult();
      up.ClearStats();
      uptcgraph::SetColor(uTCombat::_Yellow);
      uptcgraph::OutTextXY(200, ResultY, rt::cat(rt::lit("\355 of "), rt::sv(uStrF::NStr0(n))));
      for (rt::Up f26(lr, uVPAData::Left, uVPAData::Right); f26.go; f26.next()) {
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(uVCS::pc.SX[lr], ResY, rt::cat(rt::lit("Shield    \355 : "), rt::sv(F1(rt::fdiv(sh[lr], (double)n))), rt::lit("%")));
        uptcgraph::OutTextXY(uVCS::pc.SX[lr], 332, rt::cat(rt::lit("Damage    \355 : "), rt::sv(F1(rt::fdiv(dm[lr], (double)n))), rt::lit("%")));
        if (lr == uVPAData::Left || up.d.planet == 0) {
          uptcgraph::OutTextXY(uVCS::pc.SX[lr], 344, rt::cat(rt::lit("Crew      \355 : "), rt::sv(F1(rt::fdiv(cr[lr], (double)n)))));
          if (up.v_[lr].bays > 0) {
            uptcgraph::OutTextXY(uVCS::pc.SX[lr], 356, rt::cat(rt::lit("Fighters  \355 : "), rt::sv(F1(rt::fdiv(tf[lr], (double)n)))));
          } else if (up.v_[lr].launs > 0) {
            uptcgraph::OutTextXY(uVCS::pc.SX[lr], 356, rt::cat(rt::lit("Torpedoes \355 : "), rt::sv(F1(rt::fdiv(tf[lr], (double)n)))));
          }
        }
        uptcgraph::SetColor(uptcgraph::LightGray);
        rt::str(rt::frs(rt::fdiv(100.0f * (float)des[lr], (float)n), 5, 1), s);
        rt::str(rt::frs(rt::fdiv(100.0f * (float)cap[lr], (float)n), 5, 1), t);
        if (lr == uVPAData::Right && up.d.planet != 0) {
          uptcgraph::OutTextXY(uVCS::pc.SX[lr], 392, rt::cat(rt::lit("Captured    : "), rt::sv(uStrF::NStr0((i64)des[lr] + cap[lr])), rt::lit(" ("), rt::sv(F1((double)rt::fdiv(100.0f * (float)((i64)des[lr] + cap[lr]), (float)n))), rt::lit("%)")));
        } else {
          uptcgraph::OutTextXY(uVCS::pc.SX[lr], 380, rt::cat(rt::lit("Destroyed   : "), rt::sv(uStrF::NStr0(des[lr])), rt::lit(" ("), rt::sv(s), rt::lit("%)")));
          uptcgraph::OutTextXY(uVCS::pc.SX[lr], 392, rt::cat(rt::lit("Captured    : "), rt::sv(uStrF::NStr0(cap[lr])), rt::lit(" ("), rt::sv(t), rt::lit("%)")));
        }
      }
      up.result = uAuxF::On;
      up.ShowEnd(des[uVPAData::Left], cap[uVPAData::Left], des[uVPAData::Right], cap[uVPAData::Right], n);
    }
  };
  void ManyFights(i16 step) {
    ManyFights_F f_{*this, step};
    f_.run();
  }
  void CombatSimulator() {
    rt::File f;
    u8 pp;
    uVPAData::LRtype pn;
    rt::PStr<3> s;
    i16 a;
    uVCS::VRec v0;
    uVPAData::UnLockReservedMemory(uVPAData::ReservedMemory);
    uTCombat::TCombatInit(uAuxF::Yes);
    WriteAtt();
    LoadPicture(uVPAData::Left);
    DrawShip(uVPAData::Left);
    LoadPicture(uVPAData::Right);
    DrawShip(uVPAData::Right);
    result = uAuxF::Off;
    pn = uVPAData::Left;
    pp = 1;
    do {
      uptcgraph::SetColor(uTCombat::_Yellow);
      uptcgraph::OutTextXY(uVCS::pc.SX[pn] - 16, 48 + pp * 12 - uAuxF::IIF(pp <= 1, 4, 0), rt::PStr<255>(rt::lit("\007")));
      uScreen::c.ch = uKeyboard::ReadKey();
      uptcgraph::SetColor(uptcgraph::Black);
      uptcgraph::OutTextXY(uVCS::pc.SX[pn] - 16, 48 + pp * 12 - uAuxF::IIF(pp <= 1, 4, 0), rt::PStr<255>(rt::lit("\007")));
      switch (uScreen::c.ch) {
      case 18432: {
        if (v_[pn].name[1] != 0x00) {
          if (pp == uAuxF::IIF(pn == uVPAData::Right, 0, 1)) {
            pp = 12;
          } else {
            --pp;
          }
        } else {
          pp = 1;
        }
        break;
      }
      case 20480: {
        if (v_[pn].name[1] != 0x00) {
          if (pp == 12) {
            pp = uAuxF::IIF(pn == uVPAData::Right, 0, 1);
          } else {
            ++pp;
          }
        } else {
          pp = 1;
        }
        break;
      }
      case 19200: {
        pn = uVPAData::Left;
        if (pp == 0) {
          pp = 1;
        }
        break;
      }
      case 19712: {
        pn = uVPAData::Right;
        break;
      }
      case 13: {
        if (rt::in(pp, {{0,0}, {1,1}, {3,3}, {4,4}, {5,5}, {6,6}, {7,7}, {9,9}, {11,11}, {12,12}}) && v_[pn].hull != 0) {
          ModShip(pn, pp);
          ClearResult();
          ClearStats();
        } else if (pp == 1 && v_[pn].name[1] == 0x00) {
          ModShip(pn, 1);
          ClearResult();
          ClearStats();
        } else if ((rt::in(pp, {{0,0}, {1,1}, {2,2}, {3,3}, {5,5}, {6,6}, {8,8}, {12,12}}) || (PhOn() && rt::in(pp, {{9,9}, {11,11}}))) && v_[pn].hull == 0) {
          // 4.1.73
          ModPln(pp);
          ClearResult();
          ClearStats();
        }
        break;
      }
      case 43: case 45: {
        if ((rt::in(pp, {{0,0}, {6,6}, {7,7}, {8,8}, {9,9}, {10,10}, {12,12}}) || (uVPAData::v.Addon.NU && pp == 3)) && v_[pn].hull != 0) {
          // 4.1.19: +/- on Shield
          ModShip(pn, pp);
          ClearResult();
          ClearStats();
        } else if ((rt::in(pp, {{0,0}, {4,4}, {7,7}, {12,12}}) || (PhOn() && pp == 10)) && v_[pn].hull == 0) {
          // 4.1.73
          ModPln(pp);
          ClearResult();
          ClearStats();
        }
        break;
      }
      case 32: {
        if (uVPAData::c.ltype == uVPAData::LockS && rt::nn(uVPAData::v.lship)->hull > 0) {
          AcceptShip(pn);
          ClearResult();
          ClearStats();
          DrawShip(pn);
        } else if (pn == uVPAData::Right && uVPAData::c.ltype == uVPAData::LockP) {
          AcceptPln();
        }
        break;
      }
      case 9: {
        if (v_[uVPAData::Right].hull != 0) {
          v0 = v_[uVPAData::Left];
          v_[uVPAData::Left] = v_[uVPAData::Right];
          v_[uVPAData::Right] = v0;
          ClearResult();
          ClearStats();
          LoadPicture(uVPAData::Left);
          LoadPicture(uVPAData::Right);
          DrawShip(uVPAData::Left);
          DrawShip(uVPAData::Right);
        }
        break;
      }
      case 102: {
        uVPAData::c.VCSet = uVPAData::c.VCSet ^ 1;
        uVPAData::c.FedCrew = !uVPAData::c.FedCrew;
        ClearResult();
        ClearStats();
        WriteAtt();
        break;
      }
      case 108: {
        uVPAData::c.VCSet = uVPAData::c.VCSet ^ 4;
        ClearResult();
        ClearStats();
        WriteAtt();
        break;
      }
      case 97: {
        uVPAData::c.VCSet = uVPAData::c.VCSet ^ 2;
        WriteAtt();
        break;
      }
      case 111: {
        uVPAData::c.VCSet = uVPAData::c.VCSet ^ 8;
        WriteAtt();
        break;
      }
      case 115: {
        if ((uVPAData::c.VCSet & 2) != 0) {
          ManyFights(1);
        } else {
          alw_rnd = rt::random32(1000);
          StartCombat(uVCS::pc.RR + 1, (uVPAData::c.VCSet & 2) == 0);
        }
        break;
      }
      case 83: {
        if ((uVPAData::c.VCSet & 2) != 0) {
          ManyFights(-1);
        } else {
          alw_rnd = rt::random32(1000);
          StartCombat(uVCS::pc.RR - 1, (uVPAData::c.VCSet & 2) == 0);
        }
        break;
      }
      case 110: case 78: {
        uVCS::pc.VCNum = (uVCS::pc.VCNum + 1) % 5;
        WriteAtt();
        break;
      }
      // 4.1.64
      case 119: {
        FindWorstCase(uVPAData::Left);
        break;
      }
      case 87: {
        FindWorstCase(uVPAData::Right);
        break;
      }
      case 118: {
        if (result) {
          StartCombat(uVCS::pc.RR, uAuxF::Yes);
        }
        break;
      }
      case 101: {
        if (uVPAData::v.Addon.NU) {                        // no engine shield bonus at planets.nu
          break;
        }
        uScreen::Clear(608, 242, 639, 249);
        rt::sassign(s, rt::sv(uScreen::GetStr(608, 242, 3)));
        if (rt::as<u8>(s) > 0 && s[rt::as<u8>(s)] == '%') {
          --rt::as<u8>(s);
        }
        if (rt::as<u8>(s) == 0) {                          // Enter or Esc alone: the value stays
          WriteAtt();
          break;
        }
        i32 nb;
        rt::val(rt::sv(s), nb, a);
        if (a != 0) {                                      // not a number: the value stays
          WriteAtt();
          break;
        }
        uVPAData::c.ESBonus = uAuxF::Max(0, uAuxF::Min(nb, 100));
        if (PhOn()) {
          for (rt::Up f27(a, 1, 11); f27.go; f27.next()) {
            uVPAData::c.pESBonus[a] = uVPAData::c.ESBonus;
          }
          uVPAData::c.IsESBonus = uAuxF::Yes;
          DrawShip(uVPAData::Left);
          DrawShip(uVPAData::Right);
        }
        // 4.1.73
        ClearResult();
        ClearStats();
        WriteAtt();
        break;
      }
      case 49 ... 57: {
        uVPAData::c.VCSpeed = uScreen::c.ch - 48;
        WriteAtt();
        break;
      }
      case 120: case 88: {
        if (PhLvlOn() && v_[pn].name[1] != 0x00) {
          // 4.1.73: experience level of the unit
          if (uScreen::c.ch == 120) {
            uVCS::pc.CombatSimulation_PhSimLvl[pn] = rt::imod(uVCS::pc.CombatSimulation_PhSimLvl[pn] + 1, uAuxF::Min(uVPAData::c.NumExperienceLevels, 10) + 1);
          } else {
            uVCS::pc.CombatSimulation_PhSimLvl[pn] = rt::imod(uVCS::pc.CombatSimulation_PhSimLvl[pn] + uAuxF::Min(uVPAData::c.NumExperienceLevels, 10), uAuxF::Min(uVPAData::c.NumExperienceLevels, 10) + 1);
          }
          ClearResult();
          ClearStats();
          DrawShip(pn);
        }
        break;
      }
      case 114: {
        if (result) {
          GetResult();
          ClearResult();
          ClearStats();
        }
        break;
      }
      case 15104: {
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
        uScreen::Help();
        uptcgraph::ClearDevice();
        WriteAtt();
        uTCombat::SetPal();
        DrawShip(uVPAData::Left);
        DrawShip(uVPAData::Right);
        break;
      }
      }
    } while (!(uScreen::c.ch == 27));
    rt::assign(f, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uTPCompat::V64(rt::PStr<255>(rt::sv(uVPAData::c.addir)), rt::PStr<255>(rt::lit("VPAVCR.INI"))))));
    // 4.0a5
    rt::rewrite(f, 1);
    if (rt::ioresult() == 0) {
      rt::blockwrite(f, &v_, 96);
      rt::blockwrite(f, &uVPAData::c.VCSet, 1);
      rt::blockwrite(f, &wl0, 1);
      rt::blockwrite(f, &tl0, 1);
      rt::blockwrite(f, &uVPAData::c.VCSpeed, 1);
      rt::blockwrite(f, &uVCS::pc.halpha, 2);
      rt::blockwrite(f, &rhull0, 1);
      rt::close(f);
      if (rt::ioresult() != 0) {
        ;
      }
    }
    uTCombat::TCombatFinish();
    uVPAData::LockReservedMemory();
  }
  void run() {
    if (uVCS::pv.SimFOn) {
      uVCS::pv.SimFRes = DoSimFights();
      return;
    }
    // 4.1.48
    uScreen::MouseOff();
    uMouse::c.MouseDisabled = true;
    mx = uMouse::v.MouseX;
    my = uMouse::v.MouseY;
    uptcgraph::ClearDevice();
    InitVCS();
    uScreen::c.helpscr = 4;
    CombatSimulator();
    uScreen::c.helpscr = 0;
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
    uScreen::DrawRightScreen();
    uScreen::MoveMouseTo(mx, my);
    uMouse::c.MouseDisabled = false;
    uScreen::MouseOn();
    uScreen::ResetMouse();
    if (uVPAData::c.lock != 0) {
      uVPAData::c.force = uVPAData::c.lock;
      uScreen::c.ForceKey = 13;
    }
    uScreen::c.ch = 2;
  }
};
void CombatSimulation() {
  CombatSimulation_F f_{};
  f_.run();
}

// 4.1.48: the future simulation: % of fights the own ship a loses against
// the ship b or the planet pl with its base bs (b=nil)
i16 SimLossPct(void* a, void* b, void* pl, void* bs, i16 n) {
  i16 SimLossPct_r;
  uVCS::pv.SimFA = a;
  uVCS::pv.SimFB = b;
  uVCS::pv.SimFPl = pl;
  uVCS::pv.SimFBs = bs;
  uVCS::pv.SimFN = n;
  uVCS::pv.SimFRes = 0;
  uVCS::pv.SimFOn = true;
  uVCS::CombatSimulation();
  uVCS::pv.SimFOn = false;
  SimLossPct_r = uVCS::pv.SimFRes;
  return SimLossPct_r;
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
