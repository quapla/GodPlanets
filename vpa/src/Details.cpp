// Part of GodPlanets. First version translated from vpa64/src/vpa/details.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include "Details.h"
#include "AuxF.h"
#include "Building.h"
#include "ccFileUtil.h"
#include "Config.h"
#include "ConfigIO.h"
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
namespace uDetails {
void ExplainPlanet();
void ExplainShip();
void ExplainMines();
void ExplainIons();
void ExplainWormhole();
#pragma pack(push,1)
struct PV {
  i16 number;
};
#pragma pack(pop)
static PV pv;

void ExplainPlanet() {
  uVPAData::PRec* p;
  uVPAData::EPln ep;
  u8 newpln;
  rt::PStr<40> s;
  rt::PStr<40> s1;
  rt::PStr<3> iswas;
  i16 i;
  i16 k;
  i16 t0;
  uptcgraph::OutTextXY(0, 20, rt::cat(rt::lit("Planet "), rt::sv(uStrF::NStr(uDetails::pv.number)), rt::lit(" - "), rt::sv((*rt::nn(uVPAData::v.PlanName))[uDetails::pv.number])));
  {
    auto& w1 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    p = w1.planet[uDetails::pv.number];
    ep = w1.eplan[uDetails::pv.number];
    newpln = w1.newplan[uDetails::pv.number];
  }
  uptcgraph::SetColor(uptcgraph::LightGray);
  if (p == nullptr && ep.activity == 0) {
    uptcgraph::OutTextXY(0, 40, rt::PStr<255>(rt::lit("We know absolutely nothing about this planet")));
    return;
  }
  if (p == nullptr) {
    if (ep.owner != 0) {
      if (ep.when == uVPAData::v.turn) {
        rt::sassign(iswas, rt::lit("is"));
      } else {
        rt::sassign(iswas, rt::lit("was"));
      }
      rt::sassign(s, rt::sv(uVPAData::v.RaceFull[ep.owner]));
      uStrF::RTrim(rt::as<rt::PStr<255>>(s));
      if (ep.when == uVPAData::v.turn) {
        rt::sassign(s1, rt::lit("now"));
      } else {
        rt::sassign(s1, rt::cat(rt::sv(uStrF::NStr(uVPAData::v.turn - ep.when)), rt::sv(uStrF::Proper(uVPAData::v.turn - ep.when, rt::PStr<20>(rt::lit(" turn")))), rt::lit(" ago")));
      }
      uptcgraph::OutTextXY(0, 40, rt::cat(rt::lit("All we know about this planet is that it "), rt::sv(iswas)));
      uptcgraph::OutTextXY(0, 48, rt::cat(rt::lit("owned by "), rt::sv(s), rt::lit(" "), rt::sv(s1)));
      k = ep.activity & 7;
      if (k > 0) {
        if (k > 5) {
          k = 0;
        }
        uptcgraph::OutTextXY(0, 56, rt::cat(rt::lit("and there "), rt::sv(iswas), rt::lit(" "), rt::sv(uVPAData::c.Industry[k]), rt::lit(" industrial activity there")));
      }
    }
  } else {
    {
      auto& w2 = (*rt::nn(p));
      i = uAuxF::Max(w2.when, ep.when);
      k = w2.when0;
      if (ep.when != 0 && ep.when < w2.when0) {
        k = ep.when;
      }
      if (i == uVPAData::v.turn) {
        uptcgraph::OutTextXY(0, 40, rt::PStr<255>(rt::lit("Our information about this planet had been gathered ")));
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
    }
  }
}

struct ExplainShip_F {
  uVPAData::SRec* h;
  i16 lv;
  i16 g;
  i16 k;
  i16 n;
  i16 yy;
  i32 p;
  rt::PStr<255> t;
  void L(u8 c_, const rt::PStr<255>& tx) {
    uptcgraph::SetColor(c_);
    uptcgraph::OutTextXY(0, yy, tx);
    yy += 10;
  }
  void run() {
    yy = 20;
    h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[uDetails::pv.number];
    t.len = 0;
    if (h != nullptr && rt::nn(h)->name[1] != 0xFF) {
      rt::sassign(t, rt::sv(rt::nn(h)->name));
      uStrF::Trim(t);
      rt::sassign(t, rt::cat(rt::lit(" - "), rt::sv(t)));
    }
    L(uptcgraph::White, rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(uDetails::pv.number)), rt::sv(t)));
    yy += 10;
    if (uVPAData::c.NumExperienceLevels <= 0) {
      L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Experience levels are not used in this game")));
      L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("(NumExperienceLevels = 0 in PCONFIG.SRC).")));
      return;
    }
    lv = uUtilExt::ShipExpLevelX(uDetails::pv.number);
    p = uUtilExt::ShipExpPoints(uDetails::pv.number);
    if (lv < 0 && p < 0) {
      L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("The experience of this ship is not known.")));
      L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("PHost reports it in UTIL.DAT for own and allied ships.")));
      return;
    }
    L(uptcgraph::LightGray, rt::cat(rt::lit("Experience level: "), rt::sv(uStrF::NStr0(lv)), rt::lit(" ("), rt::sv(uUtilExt::ExpLevelName(lv)), rt::lit(")")));
    if (p >= 0) {
      L(uptcgraph::LightGray, rt::cat(rt::lit("Experience points: "), rt::sv(uStrF::NStr0(p))));
    } else {
      L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Experience points: not reported")));
    }
    if (uUtilExt::v.ShipExpGrowthId == uDetails::pv.number) {
      g = uUtilExt::v.ShipExpGrowth;
    } else {
      g = uVPAData::c.EPShipAging;
    }
    L(uptcgraph::LightGray, rt::cat(rt::lit("Expected gain: about "), rt::sv(uStrF::NStr0(g)), rt::lit(" points per turn")));
    L(uptcgraph::DarkGray, rt::PStr<255>(rt::lit("(aging, movement, training, alchemy, building; no combat)")));
    yy += 10;
    L(uptcgraph::White, rt::PStr<255>(rt::lit("Level  Name                 From points  Reached")));
    for (rt::Up f1(k, 0, uAuxF::Min(uVPAData::c.NumExperienceLevels, uUtilExt::MaxExpLevels)); f1.go; f1.next()) {
      rt::sassign(t, rt::sv(uStrF::NStr0(k)));
      uStrF::RPad(t, 7);
      rt::sassign(t, rt::cat(rt::sv(t), rt::sv(uUtilExt::ExpLevelName(k))));
      uStrF::RPad(t, 28);
      if (k == 0) {
        rt::sassign(t, rt::cat(rt::sv(t), rt::lit("          0")));
      } else {
        rt::sassign(t, rt::cat(rt::sv(t), rt::sv(uStrF::NStr0Pad(uUtilExt::v.ExpLevelPts[k], 11))));
      }
      if (k <= lv) {
        rt::sassign(t, rt::cat(rt::sv(t), rt::lit("  yes")));
      } else if (p >= 0) {
        n = uUtilExt::ExpTurnsUntil(uUtilExt::v.ExpLevelPts[k], p, g);
        if (n > 0) {
          rt::sassign(t, rt::cat(rt::sv(t), rt::lit("  in ~"), rt::sv(uStrF::NStr0(n)), rt::sv(uStrF::Proper(n, rt::PStr<20>(rt::lit(" turn"))))));
        }
      }
      L(uAuxF::IIF(k == lv, uptcgraph::Yellow, uptcgraph::LightGray), t);
    }
    yy += 10;
    L(uptcgraph::DarkGray, rt::cat(rt::lit("ExperienceLimit: "), rt::sv(uStrF::NStr0(uUtilExt::v.ExperienceLimit)), rt::lit(" points")));
  }
};
void ExplainShip() {
  ExplainShip_F f_{};
  f_.run();
}

void ExplainMines() {
}

void ExplainIons() {
}

struct ExplainWormhole_F {
  uVPAData::WRec* w;
  uVPAData::WRec* ww;
  i16 yy;
  i16 k;
  i32 d;
  i32 dx;
  i32 dy;
  rt::PStr<255> t;
  void L(u8 c_, const rt::PStr<255>& tx) {
    uptcgraph::SetColor(c_);
    uptcgraph::OutTextXY(0, yy, tx);
    yy += 10;
  }
  void run() {
    yy = 20;
    if (uDetails::pv.number < 0 || uDetails::pv.number > 199) {
      return;
    }
    w = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->worm[uDetails::pv.number];
    L(uptcgraph::White, rt::cat(rt::lit("Wormhole "), rt::sv(uStrF::NStr0(uDetails::pv.number))));
    yy += 10;
    if (w == nullptr) {
      L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("We know nothing about this wormhole.")));
      return;
    }
    {
      auto& w3 = (*rt::nn(w));
      if (w3.when == uVPAData::v.turn) {
        rt::sassign(t, rt::lit("this turn"));
      } else {
        rt::sassign(t, rt::cat(rt::sv(uStrF::NStr(uVPAData::v.turn - w3.when)), rt::sv(uStrF::Proper(uVPAData::v.turn - w3.when, rt::PStr<20>(rt::lit(" turn")))), rt::lit(" ago")));
      }
      L(uptcgraph::LightGray, rt::cat(rt::lit("Seen "), rt::sv(t), rt::lit(" at ("), rt::sv(uStrF::NStr0(w3.x)), rt::lit(","), rt::sv(uStrF::NStr0(w3.y)), rt::lit(")")));
      L(uptcgraph::LightGray, rt::cat(rt::lit("Mass: "), rt::sv(uStrF::NStr0(w3.mass)), rt::lit(" kt, radius "), rt::sv(uStrF::NStr0(rt::round_(rt::exp_(rt::ln_((double)uAuxF::Max(w3.mass, 1)) * (double)uVPAData::c.WormPower / 100.0) / 2.0))), rt::lit(" ly")));
      if (w3.stable >= 1 && w3.stable <= 6) {
        L(uptcgraph::LightGray, rt::cat(rt::lit("Stability: "), rt::sv(uVPAData::c.Stability[w3.stable]), rt::lit(" "), rt::sv(uVPAData::c.Stability2[w3.stable]), rt::lit(" instability")));
      } else {
        L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Stability: unknown")));
      }
      yy += 6;
      L(uptcgraph::DarkGray, rt::PStr<255>(rt::lit("PHost stability bands (instability):")));
      for (rt::Up f2(k, 1, 6); f2.go; f2.next()) {
        if (k == 6) {
          L(uAuxF::IIF(k == w3.stable, uptcgraph::Yellow, uptcgraph::DarkGray), rt::cat(rt::lit("  Completely unstable "), rt::sv(uVPAData::c.Stability2[k])));
        } else {
          L(uAuxF::IIF(k == w3.stable, uptcgraph::Yellow, uptcgraph::DarkGray), rt::cat(rt::lit("  "), rt::sv(uVPAData::c.Stability[k]), rt::lit(" "), rt::sv(uVPAData::c.Stability2[k])));
        }
      }
      yy += 6;
      if (w3.when == uVPAData::c.today && uVPAData::v.turn == uVPAData::c.today && uUtilExt::v.WormBidir[uDetails::pv.number] >= 0) {
        L(uptcgraph::LightGray, uUtilExt::StrIf(uUtilExt::v.WormBidir[uDetails::pv.number] == 1, rt::PStr<255>(rt::lit("Bidirectional: ships can travel both ways")), rt::PStr<255>(rt::lit("One-way wormhole (not bidirectional)"))));
      }
      if (w3.when == uVPAData::c.today && uVPAData::v.turn == uVPAData::c.today && uUtilExt::v.WormUfo[uDetails::pv.number] > 0) {
        L(uptcgraph::LightGray, rt::cat(rt::lit("Shown by the host as Ufo #"), rt::sv(uStrF::NStr0(uUtilExt::v.WormUfo[uDetails::pv.number]))));
      }
      k = uDetails::pv.number ^ 1;
      ww = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->worm[k];
      if (ww == nullptr) {
        L(uptcgraph::LightGray, rt::cat(rt::lit("Other end: wormhole "), rt::sv(uStrF::NStr0(k)), rt::lit(" (not seen)")));
      } else {
        dx = rt::abs64((i32)w3.x - rt::nn(ww)->x);
        dy = rt::abs64((i32)w3.y - rt::nn(ww)->y);
        if (uScreen::c.MapWrap) {
          if (dx > uScreen::c.MapSize / 2) {
            dx = (i64)uScreen::c.MapSize - dx;
          }
          if (dy > uScreen::c.MapSize / 2) {
            dy = (i64)uScreen::c.MapSize - dy;
          }
        }
        d = rt::round_(rt::sqrt_((double)((i64)dx * dx + (i64)dy * dy)));
        L(uptcgraph::LightGray, rt::cat(rt::lit("Other end: wormhole "), rt::sv(uStrF::NStr0(k)), rt::lit(" at ("), rt::sv(uStrF::NStr0(rt::nn(ww)->x)), rt::lit(","), rt::sv(uStrF::NStr0(rt::nn(ww)->y)), rt::lit("), "), rt::sv(uStrF::NStr0(d)), rt::lit(" ly away")));
        if (uVPAData::c.PHOST && uVPAData::c.WrmTravelDistDivisor > 0) {
          L(uptcgraph::LightGray, rt::cat(rt::lit("Travel equals "), rt::sv(uStrF::NStr0(rt::round_(rt::fdiv((double)d, (double)uVPAData::c.WrmTravelDistDivisor)))), rt::lit(" ly at warp "), rt::sv(uStrF::NStr0(uVPAData::c.WrmTravelWarpSpeed))));
        }
      }
      if (uVPAData::c.PHOST) {
        L(uptcgraph::LightGray, uUtilExt::StrIf(uVPAData::c.WrmTravelCloaked, rt::PStr<255>(rt::lit("Cloaked ships stay cloaked in the wormhole")), rt::PStr<255>(rt::lit("Cloaked ships decloak in the wormhole"))));
      }
    }
  }
};
void ExplainWormhole() {
  ExplainWormhole_F f_{};
  f_.run();
}

void DetailedInfo() {
  i16 mx;
  i16 my;
  if (uVPAData::c.lock == 0 || uVPAData::c.ltype == uVPAData::LockA) {
    return;
  }
  uScreen::MouseOff();
  uMouse::c.MouseDisabled = true;
  mx = uMouse::v.MouseX;
  my = uMouse::v.MouseY;
  uScreen::HalfPage();
  uptcgraph::SetColor(uptcgraph::White);
  uptcgraph::OutTextXY(0, 0, rt::PStr<255>(rt::lit("DETAILED EXPLANATION")));
  uptcgraph::Line(0, 10, 159, 10);
  uDetails::pv.number = uVPAData::c.lock & uVPAData::LockLo;
  switch (uVPAData::c.ltype) {
  case uVPAData::LockP: {
    uDetails::ExplainPlanet();
    break;
  }
  case uVPAData::LockS: {
    uDetails::ExplainShip();
    break;
  }
  case uVPAData::LockM: {
    uDetails::ExplainMines();
    break;
  }
  case uVPAData::LockI: {
    uDetails::ExplainIons();
    break;
  }
  case uVPAData::LockW: {
    uDetails::ExplainWormhole();
    break;
  }
  }
  uKeyboard::ReadKey();
  uScreen::MoveMouseTo(mx, my);
  uMouse::c.MouseDisabled = false;
  uScreen::MouseOn();
  uScreen::c.ch = 2;
}

void init_() {
}

void fini_() {
}
void reset_() {
  rt::reinit(pv);
}
}}
