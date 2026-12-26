// Part of GodPlanets. First version translated from vpa64/src/vpa/building.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// *******************************************************************
// * Building.PAS - Main Part Base Building
// *
// * $Id: building.pas,v 1.50 2016/07/16 07:55:40 sfplanets Exp $
// *
// *******************************************************************
#include <string>
#include <vector>
#include "Building.h"
#include "AuxF.h"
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
namespace uBuilding {
V_ v;
C_ c;
enum bldType : u8 { bldH, bldE, bldW, bldT };
using str26 = rt::PStr<26>;
using str7 = rt::PStr<7>;
Bool ViewFull(i16 r);
void ViewSort(i16 r);
void ViewLoad(i16 r, i16 off);
void ViewRestore();
i16 ViewFind(i16 r, i16 h);
void UpDownBlink(i16 x, i16 y);
rt::PStr<255> RaceShortById(i16 r);
Bool CanTow(uVPAData::SRec* h);
Bool AllyShips(i16 o, i16 t);
Bool Cooperates(uVPAData::SRec* h, uVPAData::SRec* e);
void showPlanetorNot(i16 xx, i16 yy, i16 x, i16 y, i16 turn_);
#pragma pack(push,1)
struct PV {
  u8 ForceRace;
  i16 ViewOff;
  rt::Arr<rt::Arr<u16,1,255>,1,12> RHSave;
  Bool AltBView;
  Bool RHSaved;
  i16 BBDepth;
  i32 ud0;
  u8 udt;
  u8 udc;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  rt::Arr<u8,0,3> bldN = {{1, 9, 1, 1}};
  Bool ShowAviableRes = uAuxF::Yes;
  Bool ShowUpgradeCosts = uAuxF::Yes;
  rt::Arr<rt::PStr<10>,1,12> RaceShortById_n = {{rt::PStr<10>(rt::lit("Feds")), rt::PStr<10>(rt::lit("Lizards")), rt::PStr<10>(rt::lit("Bird Men")), rt::PStr<10>(rt::lit("Fascists")), 
        rt::PStr<10>(rt::lit("Privateers")), rt::PStr<10>(rt::lit("Cyborg")), rt::PStr<10>(rt::lit("Crystals")), rt::PStr<10>(rt::lit("Empire")), 
        rt::PStr<10>(rt::lit("Robots")), rt::PStr<10>(rt::lit("Rebels")), rt::PStr<10>(rt::lit("Colonies")), rt::PStr<10>(rt::lit("Horwasp"))}};
};
#pragma pack(pop)
static PC pc;

// 4.1.33: planets.nu - all hulls a race may build (c2nu 0.4.30), shown 20 at a
// time in the rows of RaceHull while Alt-B shows them
Bool ViewFull(i16 r) {
  Bool ViewFull_r;
  ViewFull_r = uVPAData::v.Addon.NU && r >= 1 && r <= 12 && uNuGame::v.NuRaceHullN[r] > 0;
  return ViewFull_r;
}

void ViewSort(i16 r) {
  i16 i;
  i16 k;
  u16 h;
  if (!uBuilding::ViewFull(r)) {
    return;
  }
  for (rt::Up f1(i, 2, uNuGame::v.NuRaceHullN[r]); f1.go; f1.next()) {
    h = uNuGame::v.NuRaceHull[r][i];
    k = i - 1;
    while (k >= 1 && uVPAData::v.Hulls[uNuGame::v.NuRaceHull[r][k]].tech > uVPAData::v.Hulls[h].tech) {
      uNuGame::v.NuRaceHull[r][k + 1] = uNuGame::v.NuRaceHull[r][k];
      --k;
    }
    uNuGame::v.NuRaceHull[r][k + 1] = h;
  }
}

void ViewLoad(i16 r, i16 off) {
  i16 i;
  i16 k;
  if (!uBuilding::ViewFull(r)) {
    return;
  }
  uBuilding::ViewSort(r);
  if (!uBuilding::pv.RHSaved) {
    rt::move(&uVPAData::v.RaceHull, &uBuilding::pv.RHSave, 6120);
    uBuilding::pv.RHSaved = true;
  }
  for (rt::Up f2(i, 1, uVPAData::MAX_RH); f2.go; f2.next()) {
    // 4.1.74: the view has 20 places, the rest stays empty
    k = off + i;
    if (i <= 20 && k <= uNuGame::v.NuRaceHullN[r]) {
      uVPAData::v.RaceHull[r][i] = uNuGame::v.NuRaceHull[r][k];
    } else {
      uVPAData::v.RaceHull[r][i] = 0;
    }
  }
}

void ViewRestore() {
  if (uBuilding::pv.RHSaved) {
    rt::move(&uBuilding::pv.RHSave, &uVPAData::v.RaceHull, 6120);
    uBuilding::pv.RHSaved = false;
  }
}

// place of a hull in the list of a race (1..), 0 = not there
i16 ViewFind(i16 r, i16 h) {
  i16 i;
  i16 ViewFind_r;
  ViewFind_r = 0;
  if ((r < 1 || r > 12) || h <= 0) {
    return ViewFind_r;
  }
  if (uBuilding::ViewFull(r)) {
    uBuilding::ViewSort(r);
    for (rt::Up f3(i, 1, uNuGame::v.NuRaceHullN[r]); f3.go; f3.next()) {
      if (uNuGame::v.NuRaceHull[r][i] == h) {
        ViewFind_r = i;
        return ViewFind_r;
      }
    }
  } else {
    for (rt::Up f4(i, 1, 20); f4.go; f4.next()) {
      if (uVPAData::v.RaceHull[r][i] == h) {
        ViewFind_r = i;
        return ViewFind_r;
      }
    }
  }
  return ViewFind_r;
}

// blinking arrows up and down, as ArrowBlink does left and right
void UpDownBlink(i16 x, i16 y) {
  if (uAuxF::Timer() != uBuilding::pv.ud0) {
    if (uBuilding::pv.udt > 0) {
      --uBuilding::pv.udt;
    }
    if (uBuilding::pv.udt == 0) {
      uBuilding::pv.udt = 7;
      if (uBuilding::pv.udc == 0) {
        uBuilding::pv.udc = uptcgraph::Yellow;
      } else {
        uBuilding::pv.udc = 0;
      }
      uptcgraph::SetColor(uBuilding::pv.udc);
      uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::lit("\030")));
      uptcgraph::OutTextXY(x + 8, y, rt::PStr<255>(rt::lit("\031")));
    }
    uBuilding::pv.ud0 = uAuxF::Timer();
  }
}

rt::PStr<255> RaceShortById(i16 r) {
  rt::PStr<255> RaceShortById_r;
  if (r >= 1 && r <= 12) {
    rt::sassign(RaceShortById_r, rt::sv(uBuilding::pc.RaceShortById_n[r]));
  } else {
    rt::sassign(RaceShortById_r, rt::cat(rt::lit("Race "), rt::sv(uStrF::NStr0(r))));
  }
  if (uVPAData::v.Addon.NU && r == 4) {
    rt::sassign(RaceShortById_r, rt::lit("Fury"));
  }
  return RaceShortById_r;
}

struct BaseBuild_F {
  i32 ttt;
  i32 ddd;
  i32 mmm;
  i32 ccc;
  i16 maxH;
  i16 mx;
  i16 my;
  i16 ii;
  i16 jj;
  i16 kk;
  rt::Arr<Bool,1,255> ha;
  i16 HOff;
  i16 nn;
  rt::Arr<Bool,1,9> ea;
  rt::Arr<Bool,1,10> wa;
  rt::Arr<Bool,1,11> ta;
  u16 chh;
  uBuilding::bldType j;
  u8 blW;
  u8 blT;
  rt::Arr<Bool,0,3> bldA;
  Bool can;
  Bool build;
  Bool RWM;
  i16 baseid;
  Bool clone;
  uVPAData::SRec* clship;
  u8 myrace;
  u8 ownrace;
  u8 ownH;
  Bool RWM0;
  Bool hsel;
  i32 needcash;
  i16 currhull;
  i16 last;
  uVPAData::BRec b0;
  Bool keyOK;
  i16 mylock;
  i16 FnN;
  rt::Arr<rt::PStr<60>,1,16> FnName;
  rt::Arr<Char,1,16> FnKey;
  i16 FnHull;
  static constexpr int RX = 57;
  static constexpr int RY = 0;
  static constexpr int LX = 43;
  static constexpr int LY = 0;
  static constexpr int PY = 7;
  static constexpr int HX = 0;
  static constexpr int EX = 24;
  static constexpr int WX = 47;
  static constexpr int TX = 69;
  static constexpr int SX = 0;
  static constexpr int SY = 0;
  static constexpr int ShX = 112;
  static constexpr int ShY = 0;
  static constexpr int CostX = 24;
  static constexpr int CostY = 20;
  static constexpr int StX = 54;
  static constexpr int StY = 29;
  static constexpr int CX = 192;
  static constexpr int CY = 352;
  static constexpr int BX = 25;
  static constexpr int BY = 22;
  static constexpr int IX1 = 0;
  static constexpr int IX2 = 335;
  static constexpr int IY1 = 0;
  static constexpr int IY2 = 100;
  static constexpr int FnMax = 16;
  i32 UpgradeCost(u8 l1, u8 l2) {
    i32 c_;
    i32 UpgradeCost_r;
    c_ = 0;
    while (l1 < l2) {
      c_ += l1 * 100;
      ++l1;
    }
    UpgradeCost_r = c_;
    return UpgradeCost_r;
  }
  void WriteTechs() {
    uScreen::c.TextAttr = uptcgraph::White;
    if (uBuilding::pv.AltBView) {
      // GP 1.0.1: what the chosen parts need
      uScreen::WriteXY(LX, LY, rt::PStr<255>(rt::lit("Tech needed:")));
      uScreen::WriteXY(LX, 2, rt::cat(rt::lit("Engine:  "), rt::sv(uStrF::NStr(uVPAData::v.Engines[uBuilding::pc.bldN[uBuilding::bldE]].tech)), rt::lit(" ")));
      uScreen::WriteXY(LX, 3, rt::cat(rt::lit("Hull:    "), rt::sv(uStrF::NStr(uVPAData::v.Hulls[currhull].tech)), rt::lit(" ")));
      if (blW > 0) {
        uScreen::WriteXY(LX, 4, rt::cat(rt::lit("Beam:    "), rt::sv(uStrF::NStr(uVPAData::v.Beams[uBuilding::pc.bldN[uBuilding::bldW]].tech)), rt::lit(" ")));
      } else {
        uScreen::WriteXY(LX, 4, rt::PStr<255>(rt::lit("Beam:    -  ")));
      }
      if (blT > 0) {
        uScreen::WriteXY(LX, 5, rt::cat(rt::lit("Torpedo: "), rt::sv(uStrF::NStr(uVPAData::v.Torps[uBuilding::pc.bldN[uBuilding::bldT]].tech)), rt::lit(" ")));
      } else {
        uScreen::WriteXY(LX, 5, rt::PStr<255>(rt::lit("Torpedo: -  ")));
      }
      return;
    }
    {
      auto& w1 = (*rt::nn(uVPAData::v.lbase));
      uScreen::WriteXY(LX, LY, rt::PStr<255>(rt::lit("Tech levels:")));
      uScreen::WriteXY(LX, 2, rt::cat(rt::lit("Engine:  "), rt::sv(uStrF::NStr(w1.El))));
      uScreen::WriteXY(LX, 3, rt::cat(rt::lit("Hull:    "), rt::sv(uStrF::NStr(w1.Hl))));
      uScreen::WriteXY(LX, 4, rt::cat(rt::lit("Beam:    "), rt::sv(uStrF::NStr(w1.Wl))));
      uScreen::WriteXY(LX, 5, rt::cat(rt::lit("Torpedo: "), rt::sv(uStrF::NStr(w1.Tl))));
    }
  }
  void WriteResources() {
    {
      auto& w2 = (*rt::nn(uVPAData::v.lplan));
      ttt = w2.T;
      ddd = w2.D;
      mmm = w2.M;
      ccc = (i64)w2.funds + w2.supplies;
    }
    uScreen::Clear(456, 0, uScreen::SRX, 95);
    if (uBuilding::pc.ShowAviableRes) {
      uScreen::c.TextAttr = uptcgraph::White;
      if (uVPAData::v.turn == uVPAData::c.today + 1) {
        uScreen::WriteXY(RX, RY, rt::PStr<255>(rt::lit("NEXT TURN RESOURCES:")));
      } else {
        uScreen::WriteXY(RX, RY, rt::PStr<255>(rt::lit("AVAILABLE RESOURCES:")));
      }
      uScreen::WriteXY(RX, 2, rt::cat(rt::lit("Tritanium:      "), rt::sv(uStrF::NStr(ttt))));
      uScreen::WriteXY(RX, 3, rt::cat(rt::lit("Duranium:       "), rt::sv(uStrF::NStr(ddd))));
      uScreen::WriteXY(RX, 4, rt::cat(rt::lit("Molybdenum:     "), rt::sv(uStrF::NStr(mmm))));
      uScreen::WriteXY(RX, 5, rt::cat(rt::lit("Cash+supplies:  "), rt::sv(uStrF::NStr(ccc))));
    }
  }
  void FnMarks(i16 x, i16 y, const rt::PStr<255>& s, i16 hull) {
    i16 st;
    i16 p;
    i16 k;
    i16 q;
    rt::PStr<255> part;
    rt::Set<0,32> taken;
    Char c_;
    i16 x0;
    FnN = 0;
    FnHull = hull;
    taken = rt::Set<0,32>(rt::mkset({{'b','b'}, {'t','t'}, {'n','n'}, {'s','s'}, {'u','u'}, {'q','q'}, {'f','f'}}));
    // keys of the build screen
    st = 1;
    while (st <= s.len) {
      p = st;
      while (p <= s.len && s[p] != ',') {
        ++p;
      }
      rt::sassign(part, rt::sv(rt::copy(rt::sv(s), st, p - st)));
      k = 1;
      while (k <= part.len && part[k] == ' ') {
        ++k;
      }
      if (k <= part.len && FnN < FnMax) {
        ++FnN;
        rt::sassign(FnName[FnN], rt::sv(rt::copy(rt::sv(part), k, 60)));
        FnKey[FnN] = 0x00;
        for (rt::Up f5(q, k, part.len); f5.go; f5.next()) {
          c_ = part[q];
          if (rt::in(c_, {{'A','Z'}})) {
            c_ = (Char)(c_ + 32);
          }
          if (rt::in(c_, {{'a','z'}}) && !taken.has(c_)) {
            FnKey[FnN] = c_;
            taken = rt::Set<0,32>(rt::su(taken, rt::mkset({{c_,c_}})));
            x0 = x + uptcgraph::TextWidth(rt::copy(rt::sv(s), 1, st + q - 2));
            uptcgraph::SetColor(uptcgraph::LightGreen);
            // 4.1.53: like the other keys of the build screen
            uptcgraph::OutTextXY(x0, y, rt::PStr<255>(rt::chs(part[q])));
            break;
          }
        }
      }
      st = p + 1;
    }
  }
  // a key of the build screen: the help of one ability; Yes if shown
  struct FnHelpKey_F {
    BaseBuild_F& up;
    u16 k;
    i16 i;
    i16 y;
    i16 p;
    rt::PStr<255> s;
    Char c_;
    Bool FnHelpKey_r;
    void Wrapped(u8 col, rt::PStr<255> t) {
      uptcgraph::SetColor(col);
      while (!rt::empty(t)) {
        p = t.len;
        if (p > 76) {
          p = 76;
          while (p > 1 && t[p + 1] != ' ') {
            --p;
          }
        }
        uptcgraph::OutTextXY(12, y, rt::copy(rt::sv(t), 1, p));
        rt::del(t, 1, p);
        while (!rt::empty(t) && t[1] == ' ') {
          rt::del(t, 1, 1);
        }
        y += 10;
      }
    }
    Bool run() {
      FnHelpKey_r = uAuxF::No;
      if (k > 255) {
        return FnHelpKey_r;
      }
      c_ = (Char)k;
      if (rt::in(c_, {{'A','Z'}})) {
        c_ = (Char)(c_ + 32);
      }
      for (rt::Up f6(i, 1, up.FnN); f6.go; f6.next()) {
        if (up.FnKey[i] == c_) {
          FnHelpKey_r = uAuxF::Yes;
          uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
          uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
          uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Black);
          uptcgraph::Bar(0, 330, uScreen::SRX, 479);
          uptcgraph::SetColor(uptcgraph::LightBlue);
          uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
          uptcgraph::Rectangle(2, 332, 637, 477);
          uptcgraph::SetColor(uptcgraph::Yellow);
          uptcgraph::OutTextXY(12, 340, rt::PStr<255>(rt::sv(up.FnName[i])));
          y = 356;
          rt::sassign(s, rt::sv(uHullHelp::HullFnText(rt::PStr<255>(rt::sv(up.FnName[i])))));
          if (rt::empty(s)) {
            rt::sassign(s, rt::lit("No description known here."));
          }
          Wrapped(uptcgraph::LightGray, s);
          if (uVPAData::v.Addon.NU && rt::cmp(rt::sv(uNuGame::NuHullText(up.FnHull)), rt::lit("")) != 0) {
            y += 4;
            uptcgraph::SetColor(uptcgraph::DarkGray);
            uptcgraph::OutTextXY(12, y, rt::PStr<255>(rt::lit("planets.nu about this hull:")));
            y += 10;
            Wrapped(uptcgraph::LightCyan, rt::PStr<255>(rt::sv(uNuGame::NuHullText(up.FnHull))));
          }
          uptcgraph::SetColor(uptcgraph::DarkGray);
          uptcgraph::OutTextXY(12, 466, rt::PStr<255>(rt::lit("Any key ...")));
          uKeyboard::ReadKey();
          return FnHelpKey_r;
        }
      }
      return FnHelpKey_r;
    }
  };
  Bool FnHelpKey(u16 k) {
    FnHelpKey_F f_{*this, k};
    return f_.run();
  }
  void DrawShip() {
    rt::PStr<115> s;
    rt::PStr<115> s1;
    i16 i;
    u8 j;
    i16 hf;
    uVPAData::THullFuncQueryResult qr;
    uHullfunc::THullFunction* phf;
    uScreen::Clear(IX1, IY1, IX2, 107);
    if (uVPAData::c.useSVGA) {
      uTCombat::convertImage((void*)(uTCombat::v.img[uVPAData::Left]), rt::open(uTCombat::v.img256));
      uScreen::PortPutPic(SX + (104 - (*rt::nn(uTCombat::v.img[uVPAData::Left]))[1]) / 2, SY + (93 - (*rt::nn(uTCombat::v.img[uVPAData::Left]))[2]) / 2, (void*)&uTCombat::v.img256, uptcgraph::NormalPut);
    } else {
      uScreen::PortPutPic(SX + (104 - (*rt::nn(uTCombat::v.img[uVPAData::Left]))[1]) / 2, SY + (93 - (*rt::nn(uTCombat::v.img[uVPAData::Left]))[2]) / 2, (void*)(uTCombat::v.img[uVPAData::Left]), uptcgraph::NormalPut);
    }
    uptcgraph::SetColor(uptcgraph::Yellow);
    {
      auto& w3 = uVPAData::v.Hulls[currhull];
      rt::sassign(s1, rt::sv(uVPAData::v.HullName30[currhull]));
      // 4.1.75: full name (was name, 18 characters)
      if (rt::as<u8>(s1) == 0) {
        rt::sassign(s1, rt::sv(w3.name));
      }
      if (uptcgraph::TextWidth(rt::PStr<255>(rt::sv(s1))) <= 224) {
        uptcgraph::OutTextXY(ShX, ShY, rt::PStr<255>(rt::sv(s1)));
      } else {
        // 4.1.75: up to the "Tech levels" line in the small font
        uptcgraph::SetTextStyle(uptcgraph::SmallFont, uptcgraph::HorizDir, 4);
        uptcgraph::OutTextXY(ShX, -2, rt::PStr<255>(rt::sv(s1)));
        uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
      }
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(ShX, 10, rt::cat(rt::lit("Tech level:    "), rt::sv(uStrF::NStr(w3.tech))));
      uptcgraph::OutTextXY(ShX, 20, rt::cat(rt::lit("Engines:       "), rt::sv(uStrF::NStr(w3.engines))));
      if (blW > 0) {
        uptcgraph::OutTextXY(ShX, 30, rt::cat(rt::lit("Beam weapons:  "), rt::sv(uStrF::NStr(blW))));
      }
      if (w3.bays > 0) {
        uptcgraph::OutTextXY(ShX, 40, rt::cat(rt::lit("Fighter bays:  "), rt::sv(uStrF::NStr(w3.bays))));
      }
      if (blT > 0) {
        uptcgraph::OutTextXY(ShX, 40, rt::cat(rt::lit("Torpedo tubes: "), rt::sv(uStrF::NStr(blT))));
      }
      uptcgraph::OutTextXY(ShX, 50, rt::cat(rt::lit("Hull mass:     "), rt::sv(uStrF::NStr0(w3.mass)), rt::lit(" kt")));
      uptcgraph::OutTextXY(ShX, 60, rt::cat(rt::lit("Crew:          "), rt::sv(uStrF::NStr0(w3.crew))));
      uptcgraph::OutTextXY(ShX, 70, rt::cat(rt::lit("Fuel tank:     "), rt::sv(uStrF::NStr0(w3.fuel)), rt::lit(" kt")));
      uptcgraph::OutTextXY(ShX, 80, rt::cat(rt::lit("Cargo space:   "), rt::sv(uStrF::NStr0(w3.cargo)), rt::lit(" kt")));
      if (!clone) {
        uptcgraph::SetColor(uptcgraph::LightGreen);
        if (w3.weapons > 0) {
          uptcgraph::OutTextXY(ShX, 30, rt::PStr<255>(rt::lit("B")));
        }
        if (w3.launchers > 0) {
          uptcgraph::OutTextXY(ShX, 40, rt::PStr<255>(rt::lit("T")));
        }
      }
    }
    rt::as<u8>(s) = 0;
    uVPAData::EnumNewShipFunctions(qr, currhull);
    for (rt::Up f7(i, 1, qr.count); f7.go; f7.next()) {
      phf = &(*rt::nn((uHullfunc::THullFunctionArray*)qr.data))[i];
      if (rt::in(rt::nn(phf)->BasicFunction, {{uHullfunc::SPC_Alchemy,uHullfunc::SPC_Alchemy}, {uHullfunc::SPC_Refinery,uHullfunc::SPC_Refinery}}) && !uVPAData::c.Alchemy) {
        continue;
      }
      if (rt::in(rt::nn(phf)->BasicFunction, {{uHullfunc::SPC_HeatsTo50,uHullfunc::SPC_HeatsTo100}}) && !uVPAData::c.Terraformers) {
        continue;
      }
      if (rt::nn(phf)->BasicFunction == uHullfunc::SPC_Hyperdrive && !uVPAData::c.HyperDrive) {
        continue;
      }
      if (rt::in(rt::nn(phf)->BasicFunction, {{uHullfunc::SPC_Chunneling,uHullfunc::SPC_Chunneling}, {uHullfunc::SPC_ChunnelSelf,uHullfunc::SPC_ChunnelSelf}, {uHullfunc::SPC_ChunnelTarget,uHullfunc::SPC_ChunnelTarget}, {uHullfunc::SPC_ChunnelOthers,uHullfunc::SPC_ChunnelOthers}}) && !uVPAData::c.Chunnel) {
        continue;
      }
      if (rt::in(rt::nn(phf)->BasicFunction, {{uHullfunc::SPC_GloryDeviceLow,uHullfunc::SPC_GloryDeviceLow}, {uHullfunc::SPC_GloryDeviceHigh,uHullfunc::SPC_GloryDeviceHigh}}) && !uVPAData::c.GloryDevice) {
        continue;
      }
      if (rt::nn(phf)->BasicFunction == uHullfunc::SPC_AntiCloak && !uVPAData::c.AntiCloak) {
        continue;
      }
      if (rt::nn(phf)->BasicFunction == uHullfunc::SPC_ImperialAssault && !uVPAData::c.ImperialAssault) {
        continue;
      }
      if (rt::nn(phf)->BasicFunction == uHullfunc::SPC_AdvancedRefinery && !uVPAData::c.AdvancedRefinery) {
        continue;
      }
      if (rt::in(rt::nn(phf)->BasicFunction, {{uHullfunc::SPC_Bioscan,uHullfunc::SPC_Bioscan}, {uHullfunc::SPC_FullBioscan,uHullfunc::SPC_FullBioscan}}) && !uVPAData::c.BioScanners) {
        continue;
      }
      if (rt::nn(phf)->BasicFunction == uHullfunc::SPC_ScansAllWormholes && !uVPAData::c.Wormholes) {
        continue;
      }
      if (rt::nn(phf)->BasicFunction == uHullfunc::SPC_Gambling && !uVPAData::c.Gambling) {
        continue;
      }
      if (rt::nn(phf)->BasicFunction == uHullfunc::SPC_Ramscoop && uVPAData::c.RamScoop == 0) {
        continue;
      }
      rt::sassign(s1, rt::sv(uHullfunc::GetBasicFunctionTitle(rt::nn(phf)->BasicFunction)));
      if (rt::as<u8>(s) > 0) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit(", ")));
      }
      if (rt::pos(rt::lit("Chunneling:"), rt::sv(s1)) > 0) {
        rt::del(s1, 1, 12);
      }
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      for (rt::Up f8(j, 0, uVPAData::c.NumExperienceLevels); f8.go; f8.next()) {
        if ((rt::nn(phf)->LevelMask & rt::shls(1, j)) > 0) {
          if (j > 0) {
            rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" (L"), rt::sv(uStrF::NStr(j)), rt::lit(")")));
          }
          break;
        }
      }
    }
    uVPAData::FreeShipFuncQueryResult(qr);
    if (uVPAData::v.Addon.NU && rt::cmp(rt::sv(uNuGame::NuHullSpecial(currhull)), rt::lit("")) != 0) {
      rt::sassign(s, rt::sv(uNuGame::NuHullSpecial(currhull)));
    }
    // 4.1.30
    uScreen::Clear(336, 94, 632, 102);
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    // 4.1.32: the lines always
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::Line(447, 93, 447, 104);
    uptcgraph::Line(336, 93, 336, 104);
    // -8! for DrawTorps
    if (rt::as<u8>(s) > 27) {
      uptcgraph::SetTextStyle(uptcgraph::SmallFont, uptcgraph::HorizDir, 4);
    }
    uptcgraph::SetColor(uptcgraph::LightBlue);
    uptcgraph::OutTextXY(ShX, 92, rt::PStr<255>(rt::sv(s)));
    FnMarks(ShX, 92, rt::PStr<255>(rt::sv(s)), currhull);
    // 4.1.52
    uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
  }
  void Draw1Eng(u8 i) {
    rt::PStr<37> s;
    rt::PStr<4> s1;
    u8 j;
    u8 b;
    {
      auto& w4 = uVPAData::v.Engines[i];
      rt::sassign(s, rt::cat(rt::lit(" "), rt::chs((Char)(i + 48)), rt::lit(" ")));
      rt::str(rt::fi(w4.tech, 3), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(w4.T, 3), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(w4.D, 3), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(w4.M, 3), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(w4.cost, 4), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      for (rt::Up f9(j, 1, 9); f9.go; f9.next()) {
        b = rt::round_(rt::fdiv((double)w4.burn[j], (double)(j * j * 100)));
        rt::str(rt::fi(b, 2), s1);
        rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      }
    }
    uptcgraph::OutTextXY(0, 20 + (i - 1) * 8, rt::PStr<255>(rt::sv(s)));
  }
  void DrawClear() {
    if (uVPAData::v.Addon.NU) {
      uScreen::Clear(IX1, IY1, IX2, 110);
    } else {
      uScreen::Clear(IX1, IY1, IX2, 107);
    }
    uScreen::Clear(336, 94, 632, 102);
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::Line(447, 93, 447, 104);
    uptcgraph::Line(336, 93, 336, 104);
    // -8! for DrawTorps
    uptcgraph::SetColor(uptcgraph::White);
  }
  void DrawEng() {
    u8 i;
    DrawClear();
    uptcgraph::OutTextXY(0, 0, rt::PStr<255>(rt::lit("           Cost     Fuel burn by warp")));
    uptcgraph::OutTextXY(0, 8, rt::PStr<255>(rt::lit("Eng Lv Tr Du Mo  mc 1 2 3 4 5 6 7 8 9")));
    uptcgraph::Line(0, 17, 294, 17);
    uptcgraph::Line(27, 0, 27, 91);
    uptcgraph::Line(52, 0, 52, 91);
    uptcgraph::Line(156, 0, 156, 91);
    for (rt::Up f10(i, 1, 9); f10.go; f10.next()) {
      Draw1Eng(i);
    }
  }
  void Draw1Beam(u8 i) {
    rt::PStr<59> s;
    rt::PStr<6> s1;
    {
      auto& w5 = uVPAData::v.Beams[i];
      rt::str(rt::fi(i, 2), s);
      rt::str(rt::fi(w5.tech, 4), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(w5.T, 3), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(w5.D, 3), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(w5.M, 3), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(w5.cost, 3), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(w5.mass, 4), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(w5.kill, 5), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(w5.expl, 4), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(uVPAData::c.SweepRate * i * i, 6), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(uVPAData::c.WebSweepRate * i * i, 4), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
    }
    uptcgraph::OutTextXY(0, 20 + (i - 1) * 8, rt::PStr<255>(rt::sv(s)));
  }
  void DrawBeams() {
    u8 i;
    DrawClear();
    uptcgraph::OutTextXY(0, 0, rt::PStr<255>(rt::lit("           Cost                    Sweep")));
    uptcgraph::OutTextXY(0, 8, rt::PStr<255>(rt::lit("No. Lv Tr Du Mo mc Mass Kill Exp Mine Web")));
    uptcgraph::Line(0, 17, 326, 17);
    uptcgraph::Line(27, 0, 27, 99);
    uptcgraph::Line(51, 0, 51, 99);
    uptcgraph::Line(147, 0, 147, 99);
    uptcgraph::Line(187, 0, 187, 99);
    uptcgraph::Line(259, 0, 259, 99);
    for (rt::Up f11(i, 1, 10); f11.go; f11.next()) {
      Draw1Beam(i);
    }
  }
  void Draw1Torp(u8 i) {
    rt::PStr<59> s;
    rt::PStr<6> s1;
    {
      auto& w6 = uVPAData::v.Torps[i];
      rt::str(rt::fi(i, 2), s);
      rt::str(rt::fi(w6.tech, 4), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(w6.T, 3), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(w6.D, 3), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(w6.M, 3), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(w6.tcost, 4), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(w6.mass, 3), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(w6.cost, 4), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(w6.kill, 4), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(w6.expl, 5), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
      rt::str(rt::fi(uAuxF::IIF(myrace == 9, 4, 1) * i * i, 6), s1);
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1)));
    }
    uptcgraph::OutTextXY(0, 20 + (i - 1) * 8, rt::PStr<255>(rt::sv(s)));
  }
  void DrawTorps() {
    u8 i;
    const i16 low = uVPAData::NuQuantumShown(uVPAData::v.lbase) ? 107 : 99;
    DrawClear();
    uptcgraph::OutTextXY(0, 0, rt::PStr<255>(rt::lit("            Tube             Torpedo")));
    uptcgraph::OutTextXY(0, 8, rt::PStr<255>(rt::lit("No. Lv Tr Du Mo  mc kt  mc Kill Expl Mines")));
    uptcgraph::Line(0, 17, 334, 17);
    uptcgraph::Line(27, 0, 27, low);
    uptcgraph::Line(52, 0, 52, low);
    uptcgraph::Line(180, 0, 180, low);
    for (rt::Up f12(i, 1, 11); f12.go; f12.next()) {
      if (i == 11 && !uVPAData::NuQuantumShown(uVPAData::v.lbase)) {
        break;
      }
      // 4.1.11
      Draw1Torp(i);
    }
  }
  void WriteHull(i16 n, Bool highlight, u8 hlc, Bool draw) {
    rt::PStr<4> s;
    i16 k;
    if (n <= HOff || n > HOff + 20) {
      return;
    }
    // 4.1.74: not in the visible part of the list
    k = rt::nn(uVPAData::v.lbase)->HH[n];
    if (k != 0) {
      rt::sassign(s, rt::cat(rt::lit("("), rt::sv(uStrF::NStrMax(rt::nn(uVPAData::v.lbase)->HH[n], 1, '+')), rt::lit(")")));
    } else {
      rt::sassign(s, rt::lit("   "));
    }
    uScreen::c.TextAttr = uAuxF::IIF(highlight, hlc, uAuxF::IIF(ha[n], uptcgraph::White, uTCombat::__Gray));
    uScreen::WriteXY(HX, 8 + n - HOff, rt::cat(rt::sv(uVPAData::v.Hulls[uVPAData::v.RaceHull[myrace][n]].name), rt::lit(" "), rt::sv(s)));
    if (draw) {
      DrawShip();
    }
  }
  void WriteEng(i16 n, Bool highlight, u8 hlc, Bool draw) {
    rt::PStr<4> s;
    i16 k;
    k = rt::nn(uVPAData::v.lbase)->EE[n];
    if (k != 0) {
      rt::sassign(s, rt::cat(rt::lit("("), rt::sv(uStrF::NStrMax(rt::nn(uVPAData::v.lbase)->EE[n], 1, '+')), rt::lit(")")));
    } else {
      rt::sassign(s, rt::lit("   "));
    }
    uScreen::c.TextAttr = uAuxF::IIF(highlight, hlc, uAuxF::IIF(ea[n], uptcgraph::White, uTCombat::__Gray));
    uScreen::WriteXY(EX, 8 + n, rt::cat(rt::sv(rt::copy(rt::sv(uVPAData::v.Engines[n].name), 1, 17)), rt::lit(" "), rt::sv(s)));
    if (draw && n == uBuilding::pc.bldN[uBuilding::bldE]) {
      uptcgraph::SetColor(uAuxF::IIF(highlight, uptcgraph::Yellow, uptcgraph::White));
      Draw1Eng(n);
    }
  }
  void WriteBeam(i16 n, Bool highlight, u8 hlc, Bool draw) {
    rt::PStr<4> s;
    i16 k;
    k = rt::nn(uVPAData::v.lbase)->WW[n];
    if (k != 0) {
      rt::sassign(s, rt::cat(rt::lit("("), rt::sv(uStrF::NStrMax(rt::nn(uVPAData::v.lbase)->WW[n], 2, '+')), rt::lit(")")));
    } else {
      rt::sassign(s, rt::lit("    "));
    }
    uScreen::c.TextAttr = uAuxF::IIF(highlight, hlc, uAuxF::IIF(wa[n], uptcgraph::White, uTCombat::__Gray));
    uScreen::WriteXY(WX, 8 + n, rt::cat(rt::sv(rt::copy(rt::sv(uVPAData::v.Beams[n].name), 1, 15)), rt::lit(" "), rt::sv(s)));
    if (draw && n == uBuilding::pc.bldN[uBuilding::bldW]) {
      uptcgraph::SetColor(uAuxF::IIF(highlight, uptcgraph::Yellow, uptcgraph::White));
      Draw1Beam(n);
    }
  }
  void WriteTorp(i16 n, Bool highlight, u8 hlc, Bool draw) {
    rt::PStr<4> s;
    i16 k;
    k = rt::nn(uVPAData::v.lbase)->LL[n];
    if (k != 0) {
      rt::sassign(s, rt::cat(rt::lit("("), rt::sv(uStrF::NStrMax(rt::nn(uVPAData::v.lbase)->LL[n], 2, '+')), rt::lit(")")));
    } else {
      rt::sassign(s, rt::lit("    "));
    }
    uScreen::c.TextAttr = uAuxF::IIF(highlight, hlc, uAuxF::IIF(ta[n], uptcgraph::White, uTCombat::__Gray));
    uScreen::WriteXY(TX, 8 + n, rt::cat(rt::sv(uVPAData::v.Torps[n].name), rt::sv(s)));
    if (draw && n == uBuilding::pc.bldN[uBuilding::bldT]) {
      uptcgraph::SetColor(uAuxF::IIF(highlight, uptcgraph::Yellow, uptcgraph::White));
      Draw1Torp(n);
    }
  }
  void WriteCur(uBuilding::bldType j, Bool highlight, u8 hlc, Bool draw) {
    switch (j) {
    case uBuilding::bldH: {
      WriteHull(uBuilding::pc.bldN[uBuilding::bldH], highlight, hlc, draw);
      break;
    }
    case uBuilding::bldE: {
      WriteEng(uBuilding::pc.bldN[uBuilding::bldE], highlight, hlc, draw);
      break;
    }
    case uBuilding::bldW: {
      if (bldA[uBuilding::bldW]) {
        WriteBeam(uBuilding::pc.bldN[uBuilding::bldW], highlight, hlc, draw);
      }
      break;
    }
    case uBuilding::bldT: {
      if (bldA[uBuilding::bldT]) {
        WriteTorp(uBuilding::pc.bldN[uBuilding::bldT], highlight, hlc, draw);
      }
      break;
    }
    }
  }
  void WriteAll() {
    i16 i;
    i16 n;
    uBuilding::bldType j;
    WriteResources();
    for (rt::Up f13(i, 1, maxH); f13.go; f13.next()) {
      n = 1 - rt::nn(uVPAData::v.lbase)->HH[i];
      {
        auto& w7 = uVPAData::v.Hulls[uVPAData::v.RaceHull[myrace][i]];
        ha[i] = n <= 0 || (ttt >= w7.T * n && ddd >= w7.D * n && mmm >= w7.M * n && rt::nn(uVPAData::v.lbase)->Hl >= w7.tech);
      }
      WriteHull(i, uAuxF::No, 0, uAuxF::No);
    }
    for (rt::Up f14(i, 1, 9); f14.go; f14.next()) {
      n = rt::nn(uVPAData::v.lbase)->EE[i];
      {
        auto& w8 = uVPAData::v.Engines[i];
        ea[i] = n > 0 || (ttt >= w8.T * n && ddd >= w8.D * n && mmm >= w8.M * n && rt::nn(uVPAData::v.lbase)->El >= w8.tech);
      }
      WriteEng(i, uAuxF::No, 0, uAuxF::No);
    }
    for (rt::Up f15(i, 1, 10); f15.go; f15.next()) {
      n = rt::nn(uVPAData::v.lbase)->WW[i];
      {
        auto& w9 = uVPAData::v.Beams[i];
        wa[i] = n > 0 || (ttt >= w9.T * n && ddd >= w9.D * n && mmm >= w9.M * n && rt::nn(uVPAData::v.lbase)->Wl >= w9.tech);
      }
      if (bldA[uBuilding::bldW]) {
        WriteBeam(i, uAuxF::No, 0, uAuxF::No);
      }
    }
    for (rt::Up f16(i, 1, 11); f16.go; f16.next()) {
      if (i == 11 && !uVPAData::NuQuantumShown(uVPAData::v.lbase)) {
        break;
      }
      // 4.1.11
      n = rt::nn(uVPAData::v.lbase)->LL[i];
      {
        auto& w10 = uVPAData::v.Torps[i];
        ta[i] = n > 0 || (ttt >= w10.T * n && ddd >= w10.D * n && mmm >= w10.M * n && rt::nn(uVPAData::v.lbase)->Tl >= w10.tech);
      }
      if (bldA[uBuilding::bldT]) {
        WriteTorp(i, uAuxF::No, 0, uAuxF::No);
      }
    }
    for (rt::Up f17(j, uBuilding::bldH, uBuilding::bldT); f17.go; f17.next()) {
      WriteCur(j, uAuxF::Yes, uptcgraph::Yellow, uAuxF::No);
    }
  }
  void WriteClone() {
    i16 n;
    uScreen::c.TextAttr = uptcgraph::Yellow;
    uScreen::WriteXY(HX, 9, rt::PStr<255>(rt::sv(uVPAData::v.Hulls[rt::nn(clship)->hull].name)));
    n = rt::nn(clship)->El;
    uScreen::WriteXY(EX, 8 + n, rt::copy(rt::sv(uVPAData::v.Engines[n].name), 1, 17));
    n = rt::nn(clship)->Wl;
    if (n != 0) {
      uScreen::WriteXY(WX, 8 + n, rt::copy(rt::sv(uVPAData::v.Beams[n].name), 1, 15));
    }
    n = rt::nn(clship)->Tl;
    if (n != 0) {
      uScreen::WriteXY(TX, 8 + n, rt::PStr<255>(rt::sv(uVPAData::v.Torps[n].name)));
    }
  }
  void WriteCost() {
    rt::PStr<56> s;
    rt::PStr<4> s1;
    i16 tt;
    i16 dd;
    i16 mm;
    i16 cc;
    switch (j) {
    case uBuilding::bldH: {
      {
        auto& w11 = uVPAData::v.Hulls[uVPAData::v.RaceHull[myrace][uBuilding::pc.bldN[uBuilding::bldH]]];
        rt::sassign(s, rt::sv(w11.name));
        tt = w11.T;
        dd = w11.D;
        mm = w11.M;
        cc = w11.cost;
      }
      break;
    }
    case uBuilding::bldE: {
      {
        auto& w12 = uVPAData::v.Engines[uBuilding::pc.bldN[uBuilding::bldE]];
        rt::sassign(s, rt::sv(w12.name));
        tt = w12.T;
        dd = w12.D;
        mm = w12.M;
        cc = w12.cost;
      }
      break;
    }
    case uBuilding::bldW: {
      {
        auto& w13 = uVPAData::v.Beams[uBuilding::pc.bldN[uBuilding::bldW]];
        rt::sassign(s, rt::sv(w13.name));
        tt = w13.T;
        dd = w13.D;
        mm = w13.M;
        cc = w13.cost;
      }
      break;
    }
    case uBuilding::bldT: {
      {
        auto& w14 = uVPAData::v.Torps[uBuilding::pc.bldN[uBuilding::bldT]];
        rt::sassign(s, rt::cat(rt::sv(uVPAData::TorpName(uBuilding::pc.bldN[uBuilding::bldT])), rt::lit(" tube")));
        tt = w14.T;
        dd = w14.D;
        mm = w14.M;
        cc = w14.tcost;
      }
      break;
    }
    }
    uScreen::Clear(192, 320, uScreen::SRX, 335);
    uScreen::c.TextAttr = uptcgraph::Yellow;
    uScreen::WriteXY(CostX, CostY, rt::cat(rt::lit("1 "), rt::sv(s), rt::lit(" =")));
    if (tt > 0) {
      rt::str(rt::fi(tt, 4), s1);
      uScreen::WriteXY(46, CostY, rt::cat(rt::sv(s1), rt::lit(" Tr +")));
    }
    if (dd > 0) {
      rt::str(rt::fi(dd, 4), s1);
      uScreen::WriteXY(55, CostY, rt::cat(rt::sv(s1), rt::lit(" Du +")));
    }
    if (mm > 0) {
      rt::str(rt::fi(mm, 4), s1);
      uScreen::WriteXY(64, CostY, rt::cat(rt::sv(s1), rt::lit(" Mo +")));
    }
    rt::str(rt::fi(cc, 4), s1);
    uScreen::WriteXY(73, CostY, rt::cat(rt::sv(s1), rt::lit(" mc")));
  }
  void ClearBeams() {
    uScreen::Clear(376, 144, 535, 303);
  }
  void ClearTorps() {
    if (uVPAData::NuQuantumShown(uVPAData::v.lbase)) {
      uScreen::Clear(552, 144, 639, 319);
    } else {
      uScreen::Clear(552, 144, 639, 303);
    }
  }
  void GetShip() {
    i16 h;
    i16 n;
    if (clone) {
      h = rt::nn(clship)->hull;
    } else {
      if (uKeyboard::FastKeyPressed()) {
        n = uKeyboard::PreviewKey();
        if (n == 18432 || n == 20480) {
          return;
        }
      }
      h = uVPAData::v.RaceHull[myrace][uBuilding::pc.bldN[uBuilding::bldH]];
    }
    currhull = h;
    {
      auto& w15 = uVPAData::v.Hulls[h];
      // Clear(SX,ShY,ShX+22*8-1,ShY+9*10+7);
      uTCombat::LoadPic(uVPAData::Left, w15.pic, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, h);
      uTCombat::SetPal();
      if (clone) {
        blW = rt::nn(clship)->weapons;
      } else {
        blW = w15.weapons;
      }
      if (blW > 0) {
        if (!clone) {
          for (rt::Up f18(n, 1, 10); f18.go; f18.next()) {
            WriteBeam(n, n == uBuilding::pc.bldN[uBuilding::bldW], uptcgraph::Yellow, uAuxF::No);
          }
        }
      } else {
        ClearBeams();
      }
      if (clone) {
        blT = rt::nn(clship)->launchers;
      } else {
        blT = w15.launchers;
      }
      if (blT > 0) {
        if (!clone) {
          for (rt::Up f19(n, 1, 11); f19.go; f19.next()) {
            if (n == 11 && !uVPAData::NuQuantumShown(uVPAData::v.lbase)) {
              break;
            }
            // 4.1.11
            WriteTorp(n, n == uBuilding::pc.bldN[uBuilding::bldT], uptcgraph::Yellow, uAuxF::No);
          }
        }
      } else {
        ClearTorps();
      }
      bldA[uBuilding::bldH] = uAuxF::Yes;
      bldA[uBuilding::bldE] = uAuxF::Yes;
      bldA[uBuilding::bldW] = blW > 0;
      bldA[uBuilding::bldT] = blT > 0;
    }
  }
  u8 GetBldVal(u8 v0, u8 v2, i16 x, i16 y) {
    u16 ch;
    u8 v_;
    rt::PStr<2> s;
    u8 GetBldVal_r;
    v_ = v0;
    do {
      uScreen::Clear(x, y, x + 16 - 1, y + 7);
      uptcgraph::SetColor(uptcgraph::White);
      rt::str(rt::fi(v_), s);
      uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::sv(s)));
      do {
        uScreen::ArrowBlink(x + 24, y);
      } while (!uKeyboard::KeyPressed());
      ch = uKeyboard::ReadKey();
      switch (ch) {
      case 19200: {
        if (v_ > 0) {
          --v_;
        }
        break;
      }
      case 19712: {
        if (v_ < v2) {
          ++v_;
        }
        break;
      }
      }
    } while (!(ch == 13 || ch == 27));
    uScreen::Clear(x + 24, y, x + 40 - 1, y + 7);
    // if ch=27 then v:=v0;
    GetBldVal_r = v_;
    return GetBldVal_r;
  }
  // 4.1.64: planets.nu with a ship limit per player (shiplimittype<>0):
  // limit = max(plsminships, own planets*plsshipsperplanet + plsextraships);
  // the host builds nothing while the own ships reach it
  void PlsLimitNote() {
    i32 i;
    i32 ns;
    i32 np;
    i32 lim;
    if (uNuGame::NuSetInt(rt::AStr(rt::lit("shiplimittype"))) == 0) {
      return;
    }
    ns = 0;
    np = 0;
    {
      auto& w16 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      for (rt::Up f20(i, 1, uVPAData::NUM_SHIPS); f20.go; f20.next()) {
        if (w16.ship[i] != nullptr && rt::nn(w16.ship[i])->owner == uVPAData::v.player && rt::nn(w16.ship[i])->when == uVPAData::v.turn) {
          ++ns;
        }
      }
      for (rt::Up f21(i, 1, uVPAData::NUM_PLANETS); f21.go; f21.next()) {
        if (w16.planet[i] != nullptr && rt::nn(w16.planet[i])->owner == uVPAData::v.player && rt::nn(w16.planet[i])->when == uVPAData::v.turn) {
          ++np;
        }
      }
    }
    lim = (i64)np * uNuGame::NuSetInt(rt::AStr(rt::lit("plsshipsperplanet"))) + uNuGame::NuSetInt(rt::AStr(rt::lit("plsextraships")));
    if (lim < uNuGame::NuSetInt(rt::AStr(rt::lit("plsminships")))) {
      lim = uNuGame::NuSetInt(rt::AStr(rt::lit("plsminships")));
    }
    if (ns < lim) {
      return;
    }
    uScreen::c.TextAttr = uptcgraph::LightRed;
    uScreen::WriteXY(24, StY, rt::cat(rt::lit("Ships "), rt::sv(uStrF::NStr0(ns)), rt::lit(", limit "), rt::sv(uStrF::NStr0(lim)), rt::lit(": no build")));
  }
  struct WriteCalculation_F {
    BaseBuild_F& up;
    i16& last;
    i16 l;
    i16 n;
    i16 e;
    i32 ts;
    i32 ds;
    i32 ms;
    i32 cs;
    i32 cs1;
    i32 cs2;
    u8 Hn;
    u8 En;
    u8 Wn;
    u8 Tn;
    Bool navail;
    rt::PStr<5> s;
    static constexpr int limit = 471;
    static constexpr int step = 9;
    rt::PStr<7> NumStr(i32 a) {
      rt::PStr<7> s;
      rt::PStr<7> NumStr_r;
      if (a == 0) {
        rt::sassign(s, rt::lit("       "));
      } else {
        rt::str(rt::fi(a, 7), s);
      }
      rt::sassign(NumStr_r, rt::sv(s));
      return NumStr_r;
    }
    void WriteCalcStr(rt::PStr<26> nm, i32 t, i32 d, i32 m, i32 c_, Bool add) {
      if (add) {
        ts += t;
        ds += d;
        ms += m;
        cs += c_;
      }
      if (l == 462) {
        uScreen::Clear(CX, l, uScreen::SRX, 479);
      }
      uStrF::RPad(rt::as<rt::PStr<255>>(nm), 26);
      uptcgraph::OutTextXY(CX, l, rt::cat(rt::lit("  "), rt::sv(nm), rt::sv(NumStr(t)), rt::sv(NumStr(d)), rt::sv(NumStr(m)), rt::sv(NumStr(c_))));
      l += step;
    }
    void run() {
      if (up.clone) {
        Hn = rt::nn(up.clship)->hull;
        En = rt::nn(up.clship)->El;
        Wn = rt::nn(up.clship)->Wl;
        Tn = rt::nn(up.clship)->Tl;
      } else {
        Hn = uVPAData::v.RaceHull[up.myrace][uBuilding::pc.bldN[uBuilding::bldH]];
        En = uBuilding::pc.bldN[uBuilding::bldE];
        Wn = uBuilding::pc.bldN[uBuilding::bldW];
        Tn = uBuilding::pc.bldN[uBuilding::bldT];
      }
      navail = uAuxF::No;
      ts = 0;
      ds = 0;
      ms = 0;
      cs = 0;
      cs1 = 0;
      // tech upgrade expenses
      uScreen::Clear(CX, CY, uScreen::SRX, uAuxF::IIF(up.build, 463, 479));
      uptcgraph::SetColor(uptcgraph::Yellow);
      if (up.clone) {
        rt::sassign(s, rt::lit("clone"));
      } else {
        rt::sassign(s, rt::lit("build"));
      }
      uptcgraph::OutTextXY(CX, CY, rt::cat(rt::lit("Resources to "), rt::sv(s), rt::lit(" this ship:    Tr     Du     Mo     mc")));
      l = 367;
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::Line(448, l - 4, uScreen::SRX, l - 4);
      {
        auto& w17 = uVPAData::v.Hulls[Hn];
        n = 1 - uAuxF::IIF(up.clone, 0, rt::nn(uVPAData::v.lbase)->HH[uBuilding::pc.bldN[uBuilding::bldH]] - uAuxF::IIF(rt::nn(uVPAData::v.lbase)->cHl == uBuilding::pc.bldN[uBuilding::bldH], 1, 0));
        if (n > 0) {
          if (uVPAData::c.SWPlan && w17.tech > 6 && w17.tech > rt::nn(uVPAData::v.lbase)->Hl && rt::nn(uVPAData::v.lplan)->Nrace != 1) {
            navail = uAuxF::Yes;
            uptcgraph::SetColor(uptcgraph::LightRed);
          }
          if (uBuilding::pc.ShowUpgradeCosts) {
            if (w17.tech - rt::nn(uVPAData::v.lbase)->Hl > 0) {
              WriteCalcStr(rt::PStr<26>(rt::cat(rt::lit("Upgrade to hull tech "), rt::sv(uStrF::NStr(w17.tech)))), 0, 0, 0, up.UpgradeCost(rt::nn(uVPAData::v.lbase)->Hl, w17.tech), uAuxF::Yes);
            }
            cs1 += up.UpgradeCost(rt::nn(uVPAData::v.lbase)->Hl, w17.tech);
          }
          WriteCalcStr(rt::PStr<26>(rt::cat(rt::sv(uStrF::NStr(n)), rt::lit(" "), rt::sv(uStrF::Proper(n, rt::PStr<20>(rt::sv(w17.name)))))), n * w17.T, n * w17.D, n * w17.M, n * w17.cost, uAuxF::Yes);
        }
        e = w17.engines;
      }
      {
        auto& w18 = uVPAData::v.Engines[En];
        uptcgraph::SetColor(uptcgraph::White);
        n = e - uAuxF::IIF(up.clone, 0, rt::nn(uVPAData::v.lbase)->EE[uBuilding::pc.bldN[uBuilding::bldE]] - uAuxF::IIF(rt::nn(uVPAData::v.lbase)->cEl == uBuilding::pc.bldN[uBuilding::bldE], uVPAData::v.Hulls[uVPAData::v.RaceHull[up.myrace][rt::nn(uVPAData::v.lbase)->cHl]].engines, 0));
        if (n > 0) {
          if (uVPAData::c.SWPlan && w18.tech > 6 && w18.tech > rt::nn(uVPAData::v.lbase)->El && rt::nn(uVPAData::v.lplan)->Nrace != 8) {
            navail = uAuxF::Yes;
            uptcgraph::SetColor(uptcgraph::LightRed);
          }
          if (uBuilding::pc.ShowUpgradeCosts) {
            if (w18.tech - rt::nn(uVPAData::v.lbase)->El > 0) {
              WriteCalcStr(rt::PStr<26>(rt::cat(rt::lit("Upgrade to engine tech "), rt::sv(uStrF::NStr(w18.tech)))), 0, 0, 0, up.UpgradeCost(rt::nn(uVPAData::v.lbase)->El, w18.tech), uAuxF::Yes);
            }
            cs1 += up.UpgradeCost(rt::nn(uVPAData::v.lbase)->El, w18.tech);
          }
          WriteCalcStr(rt::PStr<26>(rt::cat(rt::sv(uStrF::NStr(n)), rt::lit(" "), rt::sv(uStrF::Proper(n, rt::PStr<20>(rt::sv(w18.name)))))), n * w18.T, n * w18.D, n * w18.M, n * w18.cost, uAuxF::Yes);
        }
      }
      if (up.bldA[uBuilding::bldW] && up.blW > 0) {
        {
          auto& w19 = uVPAData::v.Beams[Wn];
          uptcgraph::SetColor(uptcgraph::White);
          n = up.blW - uAuxF::IIF(up.clone, 0, rt::nn(uVPAData::v.lbase)->WW[uBuilding::pc.bldN[uBuilding::bldW]] - uAuxF::IIF(rt::nn(uVPAData::v.lbase)->cWl == uBuilding::pc.bldN[uBuilding::bldW], rt::nn(uVPAData::v.lbase)->cWn, 0));
          if (n > 0) {
            if (uVPAData::c.SWPlan && w19.tech > 6 && w19.tech > rt::nn(uVPAData::v.lbase)->Wl && rt::nn(uVPAData::v.lplan)->Nrace != 7) {
              navail = uAuxF::Yes;
              uptcgraph::SetColor(uptcgraph::LightRed);
            }
            if (uBuilding::pc.ShowUpgradeCosts) {
              if (w19.tech - rt::nn(uVPAData::v.lbase)->Wl > 0) {
                WriteCalcStr(rt::PStr<26>(rt::cat(rt::lit("Upgrade to beam tech "), rt::sv(uStrF::NStr(w19.tech)))), 0, 0, 0, up.UpgradeCost(rt::nn(uVPAData::v.lbase)->Wl, w19.tech), uAuxF::Yes);
              }
              cs1 += up.UpgradeCost(rt::nn(uVPAData::v.lbase)->Wl, w19.tech);
            }
            WriteCalcStr(rt::PStr<26>(rt::cat(rt::sv(uStrF::NStr(n)), rt::lit(" "), rt::sv(uStrF::Proper(n, rt::PStr<20>(rt::sv(w19.name)))))), n * w19.T, n * w19.D, n * w19.M, n * w19.cost, uAuxF::Yes);
          }
        }
      }
      if (up.bldA[uBuilding::bldT] && up.blT > 0) {
        {
          auto& w20 = uVPAData::v.Torps[Tn];
          uptcgraph::SetColor(uptcgraph::White);
          n = up.blT - uAuxF::IIF(up.clone, 0, rt::nn(uVPAData::v.lbase)->LL[uBuilding::pc.bldN[uBuilding::bldT]] - uAuxF::IIF(rt::nn(uVPAData::v.lbase)->cTl == uBuilding::pc.bldN[uBuilding::bldT], rt::nn(uVPAData::v.lbase)->cTn, 0));
          if (n > 0) {
            if (uVPAData::c.SWPlan && w20.tech > 6 && w20.tech > rt::nn(uVPAData::v.lbase)->Tl && rt::nn(uVPAData::v.lplan)->Nrace != 9) {
              navail = uAuxF::Yes;
              uptcgraph::SetColor(uptcgraph::LightRed);
            }
            if (uBuilding::pc.ShowUpgradeCosts) {
              if (w20.tech - rt::nn(uVPAData::v.lbase)->Tl > 0) {
                WriteCalcStr(rt::PStr<26>(rt::cat(rt::lit("Upgrade to torpedo tech "), rt::sv(uStrF::NStr(w20.tech)))), 0, 0, 0, up.UpgradeCost(rt::nn(uVPAData::v.lbase)->Tl, w20.tech), uAuxF::Yes);
              }
              cs1 += up.UpgradeCost(rt::nn(uVPAData::v.lbase)->Tl, w20.tech);
            }
            WriteCalcStr(rt::PStr<26>(rt::cat(rt::sv(uStrF::NStr(n)), rt::lit(" "), rt::sv(uStrF::Proper(n, rt::PStr<20>(rt::cat(rt::sv(uVPAData::TorpName(Tn)), rt::lit(" tube"))))))), n * w20.T, n * w20.D, n * w20.M, n * w20.tcost, uAuxF::Yes);
          }
        }
      }
      if (up.clone) {
        WriteCalcStr(rt::PStr<26>(rt::lit("Cloning expenses")), 0, 0, 0, ((i64)cs - cs1) * (uVPAData::c.CloneCost[uVPAData::v.player] - 100) / 100, uAuxF::Yes);
      }
      if (navail) {
        uptcgraph::SetColor(uptcgraph::LightRed);
        uptcgraph::OutTextXY(CX, l, rt::PStr<255>(rt::lit("  REGISTER YOUR COPY OF PLANETS TO BUILD HIGH TECH PARTS")));
        up.can = uAuxF::No;
        return;
      }
      up.needcash = cs;
      if ((i64)ts + ds + ms + cs == 0) {
        uScreen::Clear(CX, CY, uScreen::SRX, 367);
        uptcgraph::SetColor(uptcgraph::Yellow);
        uptcgraph::OutTextXY(CX, CY, rt::PStr<255>(rt::lit("This ship can be built for FREE!")));
        up.can = uAuxF::Yes;
      } else {
        uptcgraph::Line(448, l, uScreen::SRX, l);
        l += 5;
        uptcgraph::SetColor(uptcgraph::Yellow);
        WriteCalcStr(rt::PStr<26>(rt::lit("Total")), ts, ds, ms, cs, uAuxF::No);
        up.can = up.ttt >= ts && up.ddd >= ds && up.mmm >= ms && up.ccc >= cs;
        uptcgraph::SetColor(uptcgraph::White);
        if (l <= 472 - uAuxF::IIF(up.can, 17, 0)) {
          if (uBuilding::pc.ShowAviableRes) {
            WriteCalcStr(rt::PStr<26>(rt::lit("Available resources")), up.ttt, up.ddd, up.mmm, up.ccc, uAuxF::No);
          }
        }
        if (l <= 472 - uAuxF::IIF(up.can, 17, 0) && !uBuilding::pc.ShowUpgradeCosts) {
          cs2 = up.UpgradeCost(rt::nn(uVPAData::v.lbase)->Tl, uVPAData::v.Torps[Tn].tech);
          cs2 = (i64)cs2 + up.UpgradeCost(rt::nn(uVPAData::v.lbase)->Wl, uVPAData::v.Beams[Wn].tech);
          cs2 = (i64)cs2 + up.UpgradeCost(rt::nn(uVPAData::v.lbase)->El, uVPAData::v.Engines[En].tech);
          cs2 = (i64)cs2 + up.UpgradeCost(rt::nn(uVPAData::v.lbase)->Hl, uVPAData::v.Hulls[Hn].tech);
          if (cs2 > 0) {
            WriteCalcStr(rt::PStr<26>(rt::lit("Total upgrade costs")), 0, 0, 0, cs2, uAuxF::Yes);
          }
          up.can = up.ttt >= ts && up.ddd >= ds && up.mmm >= ms && up.ccc >= (i64)cs + cs2;
        }
        if (up.can) {
          if (l <= 472 - uAuxF::IIF(up.can, 17, 0) && uVPAData::c.RWMode) {
            if (uBuilding::pc.ShowAviableRes) {
              WriteCalcStr(rt::PStr<26>(rt::lit("Remaining resources")), (i64)up.ttt - ts, (i64)up.ddd - ds, (i64)up.mmm - ms, (i64)up.ccc - cs, uAuxF::No);
            }
          }
        } else {
          uptcgraph::SetColor(uptcgraph::LightRed);
          if (l <= 472 - uAuxF::IIF(up.can, 17, 0)) {
            if (uBuilding::pc.ShowAviableRes) {
              WriteCalcStr(rt::PStr<26>(rt::lit("MORE RESOURCES NEEDED")), uAuxF::MaxL((i64)ts - up.ttt, 0), uAuxF::MaxL((i64)ds - up.ddd, 0), uAuxF::MaxL((i64)ms - up.mmm, 0), uAuxF::MaxL((i64)cs - up.ccc, 0), uAuxF::No);
            }
          }
        }
      }
      if (l < limit && last >= limit) {
        uScreen::Clear(CX, l, uScreen::SRX, 479);
        if (up.RWM && up.build) {
          uScreen::c.TextAttr = uptcgraph::White;
          uScreen::WriteXY(55, StY, rt::PStr<255>(rt::lit("STOP CONSTRUCTION")));
          uScreen::c.TextAttr = uptcgraph::LightGreen;
          uScreen::WriteXY(55, StY, rt::PStr<255>(rt::lit("S")));
        }
      }
      last = l;
      if (uVPAData::v.Addon.NU) {
        up.PlsLimitNote();
      }
      // 4.1.64
      uExtFeat::ExtFeatBuildingWriteCalcHook(Hn, En, up.blW, Wn, up.blT, Tn);
      if (up.build) {
        return;
      }
      // begin
      // TextAttr:=Yellow;
      // WriteXY(BX,StY,'Building:');
      // TextAttr:=White;
      // WriteXY(BX+10,StY,Hulls[RaceHull[myrace,lbase^.cHl]].name);
      // end
      // else
      if (up.RWM && up.can && uBuilding::pc.ShowUpgradeCosts) {
        uScreen::c.TextAttr = uptcgraph::White;
        if (up.clone) {
          uScreen::WriteXY(59, StY, rt::PStr<255>(rt::lit("START CLONING")));
        } else {
          uScreen::WriteXY(StX, StY, rt::PStr<255>(rt::lit("START CONSTRUCTION")));
        }
        uScreen::c.TextAttr = uptcgraph::LightGreen;
        uScreen::WriteXY(StX + uAuxF::IIF(up.clone, 5, 0), StY, rt::PStr<255>(rt::lit("S")));
      }
    }
  };
  void WriteCalculation(i16& last) {
    WriteCalculation_F f_{*this, last};
    f_.run();
  }
  void WriteBuild() {
    u8 e;
    uScreen::Clear(CX, CY, uScreen::SRX, 479);
    {
      auto& w21 = (*rt::nn(uVPAData::v.lbase));
      build = w21.cHl != 0;
      if (!build) {
        return;
      }
      uScreen::c.TextAttr = uptcgraph::Yellow;
      uScreen::WriteXY(BX, BY, rt::PStr<255>(rt::lit("Currently building:")));
      uScreen::c.TextAttr = uptcgraph::White;
      {
        auto& w22 = uVPAData::v.Hulls[uVPAData::v.RaceHull[myrace][w21.cHl]];
        uScreen::WriteXY(27, 24, rt::PStr<255>(rt::sv(w22.name)));
        e = w22.engines;
      }
      uScreen::WriteXY(27, 25, rt::cat(rt::sv(uStrF::NStr(e)), rt::lit(" "), rt::sv(uStrF::Proper(e, rt::PStr<20>(rt::sv(uVPAData::v.Engines[w21.cEl].name))))));
      if (w21.cWn > 0) {
        uScreen::WriteXY(27, 26, rt::cat(rt::sv(uStrF::NStr(w21.cWn)), rt::lit(" "), rt::sv(uStrF::Proper(w21.cWn, rt::PStr<20>(rt::sv(uVPAData::v.Beams[w21.cWl].name))))));
      }
      if (w21.cTn > 0) {
        uScreen::WriteXY(27, 27, rt::cat(rt::sv(uStrF::NStr(w21.cTn)), rt::lit(" "), rt::sv(uVPAData::TorpName(w21.cTl)), rt::lit(" "), rt::sv(uStrF::Proper(w21.cTn, rt::PStr<20>(rt::lit("tube"))))));
      }
    }
    if (RWM) {
      uScreen::WriteXY(55, StY, rt::PStr<255>(rt::lit("STOP CONSTRUCTION")));
      uScreen::c.TextAttr = uptcgraph::LightGreen;
      uScreen::WriteXY(55, StY, rt::PStr<255>(rt::lit("S")));
    }
  }
  Bool SpendResources(i32 tr, i32 du, i32 mo, i32 cash) {
    i32 c_;
    Bool SpendResources_r;
    if (ttt >= tr && ddd >= du && mmm >= mo && ccc >= cash) {
      {
        auto& w23 = (*rt::nn(uVPAData::v.lplan));
        w23.T -= tr;
        w23.D -= du;
        w23.M -= mo;
        c_ = uAuxF::MinL(cash, w23.funds);
        w23.funds -= c_;
        w23.supplies -= (i64)cash - c_;
      }
      uVPAData::ChangeData(uVPAData::Pl, baseid);
      ttt -= tr;
      ddd -= du;
      mmm -= mo;
      ccc -= cash;
      needcash -= cash;
      SpendResources_r = uAuxF::Yes;
    } else {
      SpendResources_r = uAuxF::No;
    }
    return SpendResources_r;
  }
  Bool BuildPart(i16 n) {
    u8 k;
    i16 need;
    Bool BuildPart_r;
    BuildPart_r = uAuxF::No;
    k = uBuilding::pc.bldN[j];
    need = 0;
    {
      auto& w24 = (*rt::nn(uVPAData::v.lbase));
      if (w24.cHl >= 1 && w24.cHl <= uVPAData::MAX_RH && uVPAData::v.RaceHull[myrace][w24.cHl] >= 1) {
        // 4.1.74: was 20
        switch (j) {
        case uBuilding::bldH: {
          if (k == w24.cHl) {
            need = 1;
          }
          break;
        }
        case uBuilding::bldE: {
          if (k == w24.cEl) {
            need = uVPAData::v.Hulls[uVPAData::v.RaceHull[myrace][w24.cHl]].engines;
          }
          break;
        }
        case uBuilding::bldW: {
          if (k == w24.cWl) {
            need = w24.cWn;
          }
          break;
        }
        case uBuilding::bldT: {
          if (k == w24.cTl) {
            need = w24.cTn;
          }
          break;
        }
        }
      }
    }
    {
      auto& w25 = (*rt::nn(uVPAData::v.lbase));
      switch (j) {
      case uBuilding::bldH: {
        n = uAuxF::Max(n, b0.HH[k] - w25.HH[k]);
        if (n < 0) {
          n = uAuxF::Min(0, uAuxF::Max(n, need - w25.HH[k]));
        }
        if (n == 0) {
          return BuildPart_r;
        }
        {
          auto& w26 = uVPAData::v.Hulls[uVPAData::v.RaceHull[myrace][k]];
          if (w26.tech > w25.Hl || !SpendResources(n * w26.T, n * w26.D, n * w26.M, n * w26.cost)) {
            return BuildPart_r;
          } else {
            w25.HH[k] += n;
          }
        }
        break;
      }
      case uBuilding::bldE: {
        n = uAuxF::Max(n, b0.EE[k] - w25.EE[k]);
        if (n < 0) {
          n = uAuxF::Min(0, uAuxF::Max(n, need - w25.EE[k]));
        }
        if (n == 0) {
          return BuildPart_r;
        }
        {
          auto& w27 = uVPAData::v.Engines[k];
          if (w27.tech > w25.El || !SpendResources(n * w27.T, n * w27.D, n * w27.M, n * w27.cost)) {
            return BuildPart_r;
          } else {
            w25.EE[k] += n;
          }
        }
        break;
      }
      case uBuilding::bldW: {
        n = uAuxF::Max(n, b0.WW[k] - w25.WW[k]);
        if (n < 0) {
          n = uAuxF::Min(0, uAuxF::Max(n, need - w25.WW[k]));
        }
        if (n == 0) {
          return BuildPart_r;
        }
        {
          auto& w28 = uVPAData::v.Beams[k];
          if (w28.tech > w25.Wl || !SpendResources(n * w28.T, n * w28.D, n * w28.M, n * w28.cost)) {
            return BuildPart_r;
          } else {
            w25.WW[k] += n;
          }
        }
        break;
      }
      case uBuilding::bldT: {
        n = uAuxF::Max(n, b0.LL[k] - w25.LL[k]);
        if (n < 0) {
          n = uAuxF::Min(0, uAuxF::Max(n, need - w25.LL[k]));
        }
        if (n == 0) {
          return BuildPart_r;
        }
        {
          auto& w29 = uVPAData::v.Torps[k];
          if (w29.tech > w25.Tl || !SpendResources(n * w29.T, n * w29.D, n * w29.M, n * w29.tcost)) {
            return BuildPart_r;
          } else {
            w25.LL[k] += n;
          }
        }
        break;
      }
      }
    }
    uVPAData::ChangeData(uVPAData::Ba, baseid);
    BuildPart_r = uAuxF::Yes;
    return BuildPart_r;
  }
  Bool ConfirmBuild() {
    u16 ch;
    Bool ConfirmBuild_r;
    uScreen::c.TextAttr = uptcgraph::White;
    uScreen::WriteXY(72, StY, rt::PStr<255>(rt::lit("\? (Y/N)")));
    uScreen::c.TextAttr = uptcgraph::LightGreen;
    uScreen::WriteXY(75, StY, rt::PStr<255>(rt::lit("Y")));
    uScreen::WriteXY(77, StY, rt::PStr<255>(rt::lit("N")));
    ch = uKeyboard::ReadKey();
    ConfirmBuild_r = rt::in(ch, {{121,121}, {89,89}});
    uScreen::Clear(576, 464, uScreen::SRX, 479);
    return ConfirmBuild_r;
  }
  Bool BuildShip() {
    uBuilding::bldType j0;
    u8 ht;
    u8 et;
    u8 wt;
    u8 lt;
    i16 nh;
    i16 ne;
    i16 nw;
    i16 nt;
    i16 k;
    i16 x;
    i16 y;
    uVPAData::SRec* h;
    Bool BuildShip_r;
    BuildShip_r = uAuxF::No;
    if (!clone) {
      WriteCur(j, uAuxF::Yes, uptcgraph::Yellow, uAuxF::No);
    }
    if (!ConfirmBuild()) {
      return BuildShip_r;
    }
    if (clone) {
      ht = uVPAData::v.Hulls[rt::nn(clship)->hull].tech;
      et = uVPAData::v.Engines[rt::nn(clship)->El].tech;
      wt = uAuxF::IIF(blW > 0, uVPAData::v.Beams[rt::nn(clship)->Wl].tech, 1);
      lt = uAuxF::IIF(blT > 0, uVPAData::v.Torps[rt::nn(clship)->Tl].tech, 1);
    } else {
      nh = 1 - rt::nn(uVPAData::v.lbase)->HH[uBuilding::pc.bldN[uBuilding::bldH]];
      ne = uVPAData::v.Hulls[uVPAData::v.RaceHull[myrace][uBuilding::pc.bldN[uBuilding::bldH]]].engines - rt::nn(uVPAData::v.lbase)->EE[uBuilding::pc.bldN[uBuilding::bldE]];
      nw = blW - rt::nn(uVPAData::v.lbase)->WW[uBuilding::pc.bldN[uBuilding::bldW]];
      nt = blT - rt::nn(uVPAData::v.lbase)->LL[uBuilding::pc.bldN[uBuilding::bldT]];
      ht = uAuxF::IIF(nh > 0, uVPAData::v.Hulls[uVPAData::v.RaceHull[myrace][uBuilding::pc.bldN[uBuilding::bldH]]].tech, 1);
      et = uAuxF::IIF(ne > 0, uVPAData::v.Engines[uBuilding::pc.bldN[uBuilding::bldE]].tech, 1);
      wt = uAuxF::IIF(bldA[uBuilding::bldW] && nw > 0, uVPAData::v.Beams[uBuilding::pc.bldN[uBuilding::bldW]].tech, 1);
      lt = uAuxF::IIF(bldA[uBuilding::bldT] && nt > 0, uVPAData::v.Torps[uBuilding::pc.bldN[uBuilding::bldT]].tech, 1);
    }
    {
      auto& w30 = (*rt::nn(uVPAData::v.lbase));
      if (w30.Hl < ht && SpendResources(0, 0, 0, UpgradeCost(w30.Hl, ht))) {
        w30.Hl = ht;
      }
      if (w30.El < et && SpendResources(0, 0, 0, UpgradeCost(w30.El, et))) {
        w30.El = et;
      }
      if (w30.Wl < wt && SpendResources(0, 0, 0, UpgradeCost(w30.Wl, wt))) {
        w30.Wl = wt;
      }
      if (w30.Tl < lt && SpendResources(0, 0, 0, UpgradeCost(w30.Tl, lt))) {
        w30.Tl = lt;
      }
    }
    uVPAData::ChangeData(uVPAData::Ba, baseid);
    if (clone) {
      needcash -= rt::nn(uVPAData::v.lplan)->funds;
      if (needcash > 0) {
        rt::nn(uVPAData::v.lplan)->funds += needcash;
        rt::nn(uVPAData::v.lplan)->supplies -= needcash;
        uVPAData::ChangeData(uVPAData::Pl, baseid);
      }
      {
        auto& w31 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
        x = w31.xyplan[baseid][1];
        y = w31.xyplan[baseid][2];
      }
      for (rt::Up f22(k, 1, uVPAData::NUM_SHIPS); f22.go; f22.next()) {
        if (uVPAData::ShipIsHere(k, x, y)) {
          h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[k];
          if (rt::nn(h)->owner == uVPAData::v.player && (k == uVPAData::v.cloneID || uVPAData::FCEq(rt::nn(h)->fcode, rt::lit("cln")))) {
            if (k == uVPAData::v.cloneID) {
              rt::cassign(rt::nn(h)->fcode, rt::lit("cln"));
            } else {
              uVPAData::RandomFCode(rt::nn(h)->fcode);
            }
            uVPAData::ChangeData(uVPAData::Sh, k);
          }
        }
      }
      // lock:=cloneID or LockS;
      chh = 27;
      return BuildShip_r;
    }
    WriteTechs();
    j0 = j;
    if (nh > 0) {
      j = uBuilding::bldH;
      BuildPart(nh);
    }
    if (ne > 0) {
      j = uBuilding::bldE;
      BuildPart(ne);
    }
    if (bldA[uBuilding::bldW] && nw > 0) {
      j = uBuilding::bldW;
      BuildPart(nw);
    }
    if (bldA[uBuilding::bldT] && nt > 0) {
      j = uBuilding::bldT;
      BuildPart(nt);
    }
    j = j0;
    {
      auto& w32 = (*rt::nn(uVPAData::v.lbase));
      w32.cHl = uBuilding::pc.bldN[uBuilding::bldH];
      w32.cEl = uBuilding::pc.bldN[uBuilding::bldE];
      w32.cWl = uAuxF::IIF(bldA[uBuilding::bldW], uBuilding::pc.bldN[uBuilding::bldW], 0);
      w32.cWn = blW;
      w32.cTl = uAuxF::IIF(bldA[uBuilding::bldT], uBuilding::pc.bldN[uBuilding::bldT], 0);
      w32.cTn = blT;
    }
    uVPAData::ChangeData(uVPAData::Ba, baseid);
    WriteBuild();
    BuildShip_r = uAuxF::Yes;
    return BuildShip_r;
  }
  void CancelBuild() {
    rt::Arr<u8,0,3> bldN0;
    uBuilding::bldType j0;
    u8 oH;
    u8 oE;
    u8 oW;
    u8 oWn;
    u8 oT;
    u8 oTn;
    if (ConfirmBuild() && build) {
      rt::move(&uBuilding::pc.bldN, &bldN0, 4);
      j0 = j;
      {
        auto& w33 = (*rt::nn(uVPAData::v.lbase));
        // 4.1.79: first the order, then its parts (BuildPart keeps the parts of an order)
        oH = w33.cHl;
        oE = w33.cEl;
        oW = w33.cWl;
        oWn = w33.cWn;
        oT = w33.cTl;
        oTn = w33.cTn;
        w33.cHl = 0;
        w33.cEl = 0;
        w33.cWl = 0;
        w33.cWn = 0;
        w33.cTl = 0;
        w33.cTn = 0;
      }
      uBuilding::pc.bldN[uBuilding::bldH] = oH;
      j = uBuilding::bldH;
      BuildPart(-1);
      if (oE != 0) {
        uBuilding::pc.bldN[uBuilding::bldE] = oE;
        j = uBuilding::bldE;
        BuildPart(-uVPAData::v.Hulls[uVPAData::v.RaceHull[myrace][oH]].engines);
      }
      if (oW != 0) {
        uBuilding::pc.bldN[uBuilding::bldW] = oW;
        j = uBuilding::bldW;
        BuildPart(-oWn);
      }
      if (oT != 0) {
        uBuilding::pc.bldN[uBuilding::bldT] = oT;
        j = uBuilding::bldT;
        BuildPart(-oTn);
      }
      uVPAData::ChangeData(uVPAData::Ba, baseid);
      rt::move(&bldN0, &uBuilding::pc.bldN, 4);
      j = j0;
      build = uAuxF::No;
      WriteAll();
    }
    WriteCalculation(last);
  }
  void DrawHdr() {
    if (!uBuilding::pv.AltBView) {
      // 4.1.74: was player<=20 - "n" (read only) sets player>20 too
      uScreen::Clear(0, 112, 182, 127);
      uScreen::c.TextAttr = uptcgraph::White;
      uScreen::WriteXY(HX, PY, rt::PStr<255>(rt::lit("Hulls:")));
      if (maxH > 20) {
        // 4.1.74: planets.nu, more than 20 hulls
        uScreen::c.TextAttr = uptcgraph::Yellow;
        uScreen::WriteXY(7, PY, rt::cat(rt::sv(uStrF::NStr0(HOff + 1)), rt::lit("-"), rt::sv(uStrF::NStr0(uAuxF::Min(HOff + 20, maxH))), rt::lit(" of "), rt::sv(uStrF::NStr0(maxH))));
        if (uVPAData::v.NuHullsCut > 0 && maxH >= uVPAData::MAX_RH) {
          // planets.nu lists more: cut off (see the start)
          uScreen::c.TextAttr = uptcgraph::LightRed;
          uScreen::WriteXY(7 + rt::length(rt::cat(rt::sv(uStrF::NStr0(HOff + 1)), rt::lit("-"), rt::sv(uStrF::NStr0(uAuxF::Min(HOff + 20, maxH))), rt::lit(" of "), rt::sv(uStrF::NStr0(maxH)))) + 1, PY, rt::cat(rt::lit("+"), rt::sv(uStrF::NStr0(uVPAData::v.NuHullsCut))));
        }
        uScreen::c.TextAttr = uptcgraph::White;
      }
      return;
    }
    uScreen::c.TextAttr = uAuxF::IIF(hsel, uptcgraph::LightGreen, uptcgraph::Yellow);
    uScreen::WriteXY(HX, PY, rt::copy(rt::cat(rt::sv(uBuilding::RaceShortById(myrace)), rt::lit("                    ")), 1, 20));
    uScreen::c.TextAttr = uptcgraph::White;
    uBuilding::pv.udt = 1;
    uBuilding::pv.udc = uptcgraph::Yellow;
  }
  void DrawFirst() {
    uptcgraph::ClearDevice();
    uTCombat::SetPal();
    if (!uBuilding::pv.AltBView) {
      WriteTechs();
    }
    // GP 1.0.1: Alt-B - below, when the hull is known
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::Line(0, 104, uScreen::SRX, 104);
    if (uVPAData::NuQuantumShown(uVPAData::v.lbase)) {
      uptcgraph::Line(183, 311, 543, 311);
    } else {
      uptcgraph::Line(183, 311, uScreen::SRX, 311);
    }
    uptcgraph::Line(183, 104, 183, 479);
    uptcgraph::Line(367, 104, 367, 311);
    uptcgraph::Line(543, 104, 543, 311);
    uptcgraph::Line(447, 0, 447, 104);
    uptcgraph::Line(336, 0, 336, 104);
    // -8! for DrawTorps
    uptcgraph::Line(183, 343, uScreen::SRX, 343);
    DrawHdr();
    // 4.1.33
    if (uBuilding::pv.AltBView) {
      // 4.1.74: was player>20
      uScreen::c.TextAttr = uptcgraph::Yellow;
      uScreen::WriteXY(StX, StY, rt::PStr<255>(rt::lit("View only")));
      uScreen::c.TextAttr = uptcgraph::White;
    } else if (uVPAData::v.player > 20) {
      // 4.1.74: "n" - the next turn, read only
      uScreen::c.TextAttr = uptcgraph::Yellow;
      uScreen::WriteXY(StX, StY, rt::PStr<255>(rt::lit("Next turn: view only")));
      uScreen::c.TextAttr = uptcgraph::White;
    }
    uScreen::WriteXY(EX, PY, rt::PStr<255>(rt::lit("Engines:")));
    uScreen::WriteXY(WX, PY, rt::PStr<255>(rt::lit("Beams:")));
    uScreen::WriteXY(TX, PY, rt::PStr<255>(rt::lit("Tubes:")));
    GetShip();
    if (uBuilding::pv.AltBView) {
      WriteTechs();
    }
    // GP 1.0.1
    if (clone) {
      WriteResources();
      WriteClone();
      DrawShip();
      build = uAuxF::No;
      WriteCalculation(last);
    } else {
      WriteAll();
      build = rt::nn(uVPAData::v.lbase)->cHl != 0 && myrace == ownrace;
      if (build) {
        WriteBuild();
      } else {
        WriteCalculation(last);
      }
    }
    switch (j) {
    case uBuilding::bldH: {
      DrawShip();
      break;
    }
    case uBuilding::bldE: {
      DrawEng();
      break;
    }
    case uBuilding::bldW: {
      DrawBeams();
      break;
    }
    case uBuilding::bldT: {
      DrawTorps();
      break;
    }
    }
  }
  // 4.1.74: the hull list scrolls when the race has more than 20 hulls (planets.nu)
  void HSee() {
    i16 o;
    if (uBuilding::pv.AltBView) {
      return;
    }
    o = HOff;
    if (uBuilding::pc.bldN[uBuilding::bldH] <= o) {
      o = uBuilding::pc.bldN[uBuilding::bldH] - 1;
    }
    if (uBuilding::pc.bldN[uBuilding::bldH] > o + 20) {
      o = uBuilding::pc.bldN[uBuilding::bldH] - 20;
    }
    if (o > maxH - 20) {
      o = maxH - 20;
    }
    if (o < 0) {
      o = 0;
    }
    if (o == HOff) {
      return;
    }
    HOff = o;
    uScreen::Clear(0, 144, 182, 463);
    DrawHdr();
    WriteAll();
  }
  void ShowAllHullfuncs(i16 hull) {
    uVPAData::THullFuncQueryResult qr;
    uVPAData::EnumNewShipFunctions(qr, hull);
    if (qr.count != 0) {
      uScreen::DisplayHullfuncs(qr, true, rt::nn(uVPAData::v.lbase)->owner, -1);
      uVPAData::FreeShipFuncQueryResult(qr);
      DrawFirst();
    }
  }
  // 4.1.33: Alt-B - one step through the hulls, stops at the ends
  void ViewMove(i16 d) {
    i16 n;
    i16 p;
    i16 o;
    if (uBuilding::ViewFull(myrace)) {
      n = uNuGame::v.NuRaceHullN[myrace];
    } else {
      n = maxH;
    }
    p = uBuilding::pv.ViewOff + uBuilding::pc.bldN[uBuilding::bldH] + d;
    if (p > n) {
      p = n;
    }
    if (p < 1) {
      p = 1;
    }
    o = uBuilding::pv.ViewOff;
    if (p <= o) {
      o = p - 1;
    }
    if (p > o + 20) {
      o = p - 20;
    }
    if (o != uBuilding::pv.ViewOff) {
      uBuilding::pv.ViewOff = o;
      uBuilding::ViewLoad(myrace, o);
      uBuilding::pc.bldN[uBuilding::bldH] = p - o;
      GetShip();
      WriteAll();
    } else {
      uBuilding::pc.bldN[uBuilding::bldH] = p - o;
      GetShip();
    }
  }
  // 4.1.33: keys of Alt-B (race at the top, scrolling) and Alt-B itself
  Bool HdrKey(u16 k) {
    i16 ii;
    Bool HdrKey_r;
    HdrKey_r = false;
    if (k == 12288 && uVPAData::v.player <= 20 && !uBuilding::pv.AltBView && !clone) {
      // Alt-B in the build screen
      HdrKey_r = true;
      uBuilding::PretendBuild();
      DrawFirst();
      keyOK = uAuxF::No;
      // DrawFirst shows the construction or the calculation
      return HdrKey_r;
    }
    if (!uBuilding::pv.AltBView || j != uBuilding::bldH) {
      return HdrKey_r;
    }
    // 4.1.74: was player<=20
    if (hsel) {
      HdrKey_r = true;
      switch (k) {
      case 19200: case 19712: {
        ii = 0;
        do {
          if (k == 19712) {
            if (myrace >= 12) {
              myrace = 1;
            } else {
              ++myrace;
            }
          } else {
            if (myrace <= 1) {
              myrace = 12;
            } else {
              --myrace;
            }
          }
          ++ii;
        } while (!((uVPAData::v.RaceHull[myrace][1] != 0 || uBuilding::ViewFull(myrace)) || ii > 12));
        uBuilding::pv.ViewOff = 0;
        uBuilding::ViewLoad(myrace, 0);
        maxH = 0;
        while (maxH < 20 && uVPAData::v.RaceHull[myrace][maxH + 1] != 0) {
          ++maxH;
        }
        uBuilding::pc.bldN[uBuilding::bldH] = 1;
        DrawFirst();
        break;
      }
      case 20480: case 13: {
        hsel = uAuxF::No;
        DrawHdr();
        break;
      }
      case 18432: {
        ;
        break;
      }
      default: {
        HdrKey_r = false;
        break;
      }
      }
      return HdrKey_r;
    }
    switch (k) {
    case 18432: {
      HdrKey_r = true;
      if (uBuilding::pv.ViewOff + uBuilding::pc.bldN[uBuilding::bldH] <= 1) {
        hsel = uAuxF::Yes;
        DrawHdr();
      } else {
        ViewMove(-1);
      }
      break;
    }
    case 20480: {
      HdrKey_r = true;
      ViewMove(1);
      break;
    }
    case 18688: {
      HdrKey_r = true;
      ViewMove(-5);
      break;
    }
    case 20736: {
      HdrKey_r = true;
      ViewMove(5);
      break;
    }
    }
    return HdrKey_r;
  }
  void run() {
    if ((uVPAData::v.turn < uVPAData::c.today || uVPAData::c.ltype != uVPAData::LockP) || uVPAData::v.lplan == nullptr) {
      return;
    }
    if (uVPAData::NuPlanetoid(uVPAData::c.lock & uVPAData::LockLo)) {
      return;
    }
    // 4.1.1: a mining station has no dock and no tech levels
    if (uVPAData::v.lbase == nullptr) {
      // N pressed -> New Base Simulation
      mylock = uVPAData::c.lock & uVPAData::LockLo;
      b0.owner = uVPAData::v.player;
      b0.El = 1;
      b0.Hl = 1;
      b0.Wl = 1;
      b0.Tl = 1;
      b0.fighters = 0;
      b0.defense = 0;
      b0.damage = 0;
      b0.fShip = 0;
      b0.fOp = 0;
      b0.order = 0;
      b0.cHl = 0;
      b0.cEl = 0;
      b0.cWl = 0;
      b0.cWn = 0;
      b0.cTl = 0;
      b0.cTn = 0;
      b0.cBn = 0;
      switch (rt::nn(uVPAData::v.lplan)->Nrace) {
      case 1: {
        b0.Hl = 10;
        break;
      }
      case 7: {
        b0.Wl = 10;
        break;
      }
      case 8: {
        b0.El = 10;
        break;
      }
      case 9: {
        b0.Tl = 10;
        break;
      }
      }
      for (rt::Up f23(ii, 1, 9); f23.go; f23.next()) {
        b0.EE[ii] = 0;
      }
      for (rt::Up f24(ii, 1, uVPAData::MAX_RH); f24.go; f24.next()) {
        b0.HH[ii] = 0;
      }
      // 4.1.74: was 20
      for (rt::Up f25(ii, 1, 10); f25.go; f25.next()) {
        b0.WW[ii] = 0;
        b0.LL[ii] = 0;
        b0.TT[ii] = 0;
      }
      b0.LL[11] = 0;
      b0.TT[11] = 0;
      // 4.1.0
      rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[mylock] = &b0;
      uVPAData::v.lbase = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[mylock];
    } else {
      mylock = 0;
    }
    if (uVPAData::c.TrueHullByRace) {
      myrace = uVPAData::c.Race[rt::nn(uVPAData::v.lbase)->owner];
    } else {
      myrace = rt::nn(uVPAData::v.lbase)->owner;
    }
    if (rt::in(uBuilding::pv.ForceRace, {{1,12}})) {
      myrace = uBuilding::pv.ForceRace;
    }
    // 4.1.30
    hsel = uBuilding::pv.AltBView;
    // 4.1.33: Alt-B starts at the race; 4.1.74: was player>20
    if (uBuilding::pv.AltBView) {
      uBuilding::ViewLoad(myrace, uBuilding::pv.ViewOff);
    } else {
      uBuilding::pv.ViewOff = 0;
    }
    RWM = uVPAData::c.RWMode && rt::nn(uVPAData::v.lbase)->owner == uVPAData::v.player;
    RWM0 = RWM;
    ownrace = myrace;
    ownH = 1;
    baseid = uVPAData::c.lock & uVPAData::LockLo;
    if (mylock == 0) {
      if (RWM) {
        uVPAData::LoadBDis(baseid, b0);
      }
    }
    clone = uScreen::c.ch == 99 && uVPAData::v.cloneID != 0;
    if (clone) {
      clship = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[uVPAData::v.cloneID];
    }
    bldA[uBuilding::bldW] = uAuxF::Yes;
    bldA[uBuilding::bldT] = uAuxF::Yes;
    maxH = 0;
    while (maxH < uAuxF::IIF(uBuilding::pv.AltBView, 20, uVPAData::MAX_RH) && uVPAData::v.RaceHull[myrace][maxH + 1] != 0) {
      ++maxH;
    }
    // 4.1.74: up to MAX_RH
    if (uBuilding::pc.bldN[uBuilding::bldH] > maxH) {
      uBuilding::pc.bldN[uBuilding::bldH] = 1;
    }
    HOff = 0;
    // 4.1.74
    if (!uBuilding::pv.AltBView && uBuilding::pc.bldN[uBuilding::bldH] > 20) {
      HOff = uBuilding::pc.bldN[uBuilding::bldH] - 20;
    }
    ++uBuilding::pv.BBDepth;
    // 4.1.33
    if (uVPAData::v.turn <= uVPAData::c.today && uBuilding::pv.BBDepth == 1) {
      uVPAData::UnLockReservedMemory(uVPAData::ReservedMemory);
      uTCombat::TCombatInit(uAuxF::No);
      uScreen::MouseOff();
    }
    uMouse::c.MouseDisabled = true;
    mx = uMouse::v.MouseX;
    my = uMouse::v.MouseY;
    uScreen::c.helpscr = 3;
    j = uBuilding::bldH;
    if (mylock > 0) {
      // Pretend Base
      uBuilding::PretendHost();
      rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[mylock] = nullptr;
      uVPAData::v.lbase = nullptr;
      uVPAData::c.force = mylock | uVPAData::LockP;
      uScreen::c.ForceKey = 13;
      uVPAData::c.lock = 0;
    } else {
      // Build Base
      DrawFirst();
      do {
        if (!clone) {
          WriteCur(j, uAuxF::Yes, uAuxF::IIF(hsel && j == uBuilding::bldH, uptcgraph::White, uptcgraph::LightGreen), uAuxF::Yes);
          // 4.1.33
          WriteCost();
        }
        if (uBuilding::pv.AltBView) {
          // 4.1.33: Alt-B - blinking arrows at the top; 4.1.74: was player>20
          do {
            if (hsel) {
              uScreen::ArrowBlink(0 + (rt::length(uBuilding::RaceShortById(myrace)) + 1) * 8, 116);
            } else {
              uBuilding::UpDownBlink(136, 116);
            }
          } while (!uKeyboard::KeyPressed());
        }
        chh = uKeyboard::ReadKey();
        if (!clone) {
          WriteCur(j, uAuxF::No, 0, j != uBuilding::bldH);
          keyOK = uAuxF::Yes;
          if (HdrKey(chh)) {
            // 4.1.33
            ;
          } else {
            switch (chh) {
            // up,dn
            case 18432: case 20480: case 18688: case 20736: {
              // pgup,pgdn
              if (uVPAData::v.Addon.NU) {
                ii = uAuxF::IIF(j == uBuilding::bldH, maxH, uAuxF::IIF(j == uBuilding::bldE, 9, uAuxF::IIF(j == uBuilding::bldT, uAuxF::IIF(uVPAData::NuQuantumShown(uVPAData::v.lbase), 11, 10), 10)));
              } else {
                ii = uAuxF::IIF(j == uBuilding::bldH, maxH, uAuxF::IIF(j == uBuilding::bldE, 9, 10));
              }
              kk = uAuxF::IIF(chh < 20480, -1, 1);
              jj = uAuxF::IIF(((u8)(chh >> 8) & 1) == 0, 1, 5) * kk;
              nn = uBuilding::pc.bldN[j] + jj;
              // 4.1.75: in int, bldN is a byte (up to 255 hulls)
              if (nn <= 0 || nn > ii) {
                nn -= ii * kk;
              }
              if (nn < 1 || nn > ii) {
                nn = uAuxF::IIF(kk < 0, ii, 1);
              }
              uBuilding::pc.bldN[j] = nn;
              if (j == uBuilding::bldH) {
                HSee();
                GetShip();
              }
              break;
            }
            // lt,rt
            case 19200: case 19712: {
              WriteCur(j, uAuxF::Yes, uptcgraph::Yellow, uAuxF::No);
              do {
                if (chh == 19200) {
                  j = (uBuilding::bldType)uAuxF::IIF(j == uBuilding::bldH, 3, (u8)(uBuilding::bldType)(j - 1));
                } else {
                  j = (uBuilding::bldType)uAuxF::IIF(j == uBuilding::bldT, 0, (u8)(uBuilding::bldType)(j + 1));
                }
              } while (!bldA[j]);
              switch (j) {
              case uBuilding::bldH: {
                DrawShip();
                break;
              }
              case uBuilding::bldE: {
                DrawEng();
                break;
              }
              case uBuilding::bldW: {
                DrawBeams();
                break;
              }
              case uBuilding::bldT: {
                DrawTorps();
                break;
              }
              }
              break;
            }
            case 98: {
              if (j == uBuilding::bldH && bldA[uBuilding::bldW]) {
                blW = GetBldVal(blW, uVPAData::v.Hulls[uVPAData::v.RaceHull[myrace][uBuilding::pc.bldN[uBuilding::bldH]]].weapons, 232, 30);
              }
              break;
            }
            case 116: {
              if (j == uBuilding::bldH && bldA[uBuilding::bldT]) {
                blT = GetBldVal(blT, uVPAData::v.Hulls[uVPAData::v.RaceHull[myrace][uBuilding::pc.bldN[uBuilding::bldH]]].launchers, 232, 40);
              }
              break;
            }
            case 43: {
              if (RWM && BuildPart(1)) {
                WriteAll();
              }
              break;
            }
            case 45: {
              if (RWM && BuildPart(-1)) {
                WriteAll();
              }
              break;
            }
            // F1
            case 15104: {
              if (uScreen::c.BadVideoOrMouse) {
                uScreen::PortRestoreCrtMode();
              }
              if (uVPAData::c.customBGI) {
                uScreen::PortSetGraphMode(uVPAData::v.bgiMode);
              } else {
                uScreen::PortSetGraphMode(uptcgraph::VGAHi);
              }
              uScreen::Help();
              DrawFirst();
              break;
            }
            // _u
            case 85: {
              uBuilding::pc.ShowUpgradeCosts = !uBuilding::pc.ShowUpgradeCosts;
              WriteAll();
              break;
            }
            // n
            case 110: {
              if (uVPAData::v.turn == uVPAData::c.today && !uBuilding::pv.AltBView) {
                // 4.1.74: not in the Alt-B view
                uBuilding::PretendHost();
                DrawFirst();
              }
              break;
            }
            // _q
            case 81: case 70: {
              ShowAllHullfuncs(uVPAData::v.RaceHull[myrace][uBuilding::pc.bldN[uBuilding::bldH]]);
              break;
            }
            default: {
              {
                keyOK = uAuxF::No;
                if (FnHelpKey(chh)) {
                  DrawFirst();
                }
              }
              break;
            }
            }
          }
          if (keyOK) {
            WriteCalculation(last);
            if (uBuilding::pv.AltBView) {
              WriteTechs();
            }
          }
        }
        if (RWM && chh == 115 && uBuilding::pc.ShowUpgradeCosts) {
          if (build) {
            CancelBuild();
          } else if (can && BuildShip()) {
            WriteAll();
          }
        }
      } while (!(chh == 27));
    }
    uBuilding::ViewRestore();
    // 4.1.31
    --uBuilding::pv.BBDepth;
    // 4.1.33
    // valid for Build and Pretend Build
    if (uVPAData::v.turn <= uVPAData::c.today && uBuilding::pv.BBDepth == 0) {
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
      uScreen::DrawRightScreen();
      uScreen::c.helpscr = 0;
      uScreen::MoveMouseTo(mx, my);
      uMouse::c.MouseDisabled = false;
      uScreen::MouseOn();
      uScreen::ResetMouse();
      if (uVPAData::c.lock != 0 && mylock == 0) {
        uVPAData::c.force = uVPAData::c.lock;
        uScreen::c.ForceKey = 13;
      }
      if (mylock == 0) {
        uScreen::c.ch = 2;
      } else {
        uScreen::c.ch = 3;
      }
    }
  }
};
void BaseBuild() {
  uVPAData::CloneKeep keep(!(uScreen::c.ch == 99 && uVPAData::v.cloneID != 0));       // the clone screen itself sees all
  BaseBuild_F f_{};
  f_.run();
}

void PretendBase() {
  uBuilding::BaseBuild();
}

struct PretendBuild_F {
  uVPAData::PRec TempPlanet;
  uVPAData::BRec TempBase;
  uVPAData::PRec* templplan;
  uVPAData::BRec* templbase;
  i16 templtype;
  i16 tempturn;
  i16 tempCloneID;
  i16 tempplayer;
  rt::Arr<u8,0,3> tempbldN;
  Bool tempShowUpgradeCosts;
  Bool tempSWPlan;
  i16 maxH;
  Bool HullFound;
  i16 HullRace;
  i16 i;
  i16 jj;
  i16 tempplayer0;
  Bool tempAltB;
  // 4.1.74
  rt::PStr<255> RaceLine(i16 r) {
    i16 p;
    rt::PStr<255> t;
    rt::PStr<255> RaceLine_r;
    t.len = 0;
    for (rt::Up f26(p, 1, 11); f26.go; f26.next()) {
      if (uVPAData::c.Race[p] == r) {
        if (!rt::empty(t)) {
          rt::sassign(t, rt::cat(rt::sv(t), rt::lit(", ")));
        }
        rt::sassign(t, rt::cat(rt::sv(t), rt::sv(uStrF::NStr0(p))));
      }
    }
    rt::sassign(t, rt::cat(rt::sv(uBuilding::RaceShortById(r)), rt::lit("            ")));
    rt::sassign(t, rt::sv(rt::copy(rt::sv(t), 1, 12)));
    for (rt::Up f27(p, 1, 11); f27.go; f27.next()) {
      if (uVPAData::c.Race[p] == r) {
        if (rt::pos(rt::lit("pl."), rt::sv(t)) == 0) {
          rt::sassign(t, rt::cat(rt::sv(t), rt::lit("- pl. ")));
        } else {
          rt::sassign(t, rt::cat(rt::sv(t), rt::lit(", ")));
        }
        rt::sassign(t, rt::cat(rt::sv(t), rt::sv(uStrF::NStr0(p))));
      }
    }
    rt::sassign(RaceLine_r, rt::sv(rt::copy(rt::cat(rt::sv(t), rt::lit("                              ")), 1, 30)));
    return RaceLine_r;
  }
  i16 ChooseOneRace() {
    constexpr int MsgX = 1;
    constexpr int MsgY = 6;
    constexpr int KeyY = 426;
    u8 i;
    u8 i0;
    u8 im;
    u16 ch;
    i16 ChooseOneRace_r;
    uScreen::HalfPage();
    // Clear(MsgX*8,MsgY*16,(MsgX+40)*8-1,(MsgY+20)*16-1);
    // Clear(MsgX*8,KeyY,(MsgX+40)*8-1,KeyY+8+7);
    uScreen::c.TextAttr = uScreen::c.cMsg;
    uScreen::WriteXY(5, MsgY, rt::PStr<255>(rt::lit("Select race to show ships:")));
    uScreen::WriteXY(5, 23, rt::PStr<255>(rt::lit("    Enter to finish selection")));
    uScreen::WriteXY(5, 24, rt::PStr<255>(rt::lit("    Esc to cancel")));
    uScreen::c.TextAttr = uptcgraph::White;
    uScreen::WriteXY(9, 23, rt::PStr<255>(rt::lit("Enter")));
    uScreen::WriteXY(9, 24, rt::PStr<255>(rt::lit("Esc")));
    im = 11;
    if (uVPAData::v.RaceHull[12][1] != 0) {
      im = 12;
    }
    // 4.1.30: races, not player slots
    for (rt::Up f28(i, 1, im); f28.go; f28.next()) {
      uScreen::c.TextAttr = uAuxF::IIF(uAuxF::No, uptcgraph::Yellow, uptcgraph::DarkGray);
      uScreen::WriteXY(7, 7 + i, RaceLine(i));
    }
    i = 1;
    ChooseOneRace_r = i;
    do {
      uScreen::c.TextAttr = uAuxF::IIF(uAuxF::Yes, uptcgraph::Yellow, uptcgraph::DarkGray);
      uScreen::WriteXY(7, 7 + i, RaceLine(i));
      ch = uKeyboard::ReadKey();
      uScreen::c.TextAttr = uAuxF::IIF(uAuxF::No, uptcgraph::Yellow, uptcgraph::DarkGray);
      uScreen::WriteXY(7, 7 + i, RaceLine(i));
      switch (ch) {
      case 18432: {
        i = uAuxF::IIF(i == 1, im, i - 1);
        break;
      }
      case 20480: {
        i = uAuxF::IIF(i == im, 1, i + 1);
        break;
      }
      case 13: {
        ChooseOneRace_r = i;
        break;
      }
      case 27: {
        ChooseOneRace_r = 0;
        break;
      }
      }
    } while (!rt::in(ch, {{13,13}, {27,27}}));
    return ChooseOneRace_r;
  }
  void run() {
    tempbldN[uBuilding::bldH] = uBuilding::pc.bldN[uBuilding::bldH];
    tempbldN[uBuilding::bldE] = uBuilding::pc.bldN[uBuilding::bldE];
    tempbldN[uBuilding::bldW] = uBuilding::pc.bldN[uBuilding::bldW];
    tempbldN[uBuilding::bldT] = uBuilding::pc.bldN[uBuilding::bldT];
    tempplayer0 = uAuxF::IIF(uVPAData::v.player > 20, uVPAData::v.player - 20, uVPAData::v.player);
    // 4.1.33
    // find owner
    HullFound = false;
    if (uVPAData::c.ltype == uVPAData::LockS) {
      if (rt::nn(uVPAData::v.lship)->hull != -1) {
        // find if this hull belongs to player
        maxH = 0;
        HullFound = false;
        jj = uAuxF::IIF(uVPAData::c.TrueHullByRace && rt::in(rt::nn(uVPAData::v.lship)->owner, {{1,11}}), uVPAData::c.Race[rt::nn(uVPAData::v.lship)->owner], rt::nn(uVPAData::v.lship)->owner);
        // 4.1.30
        i = uBuilding::ViewFind(jj, rt::nn(uVPAData::v.lship)->hull);
        // 4.1.33: all hulls of the race
        if (i > 0) {
          uBuilding::pv.ViewOff = 0;
          if (uBuilding::ViewFull(jj) && i > 20) {
            uBuilding::pv.ViewOff = i - 20;
          }
          i = i - uBuilding::pv.ViewOff;
          HullFound = true;
          HullRace = jj;
          uBuilding::pc.bldN[uBuilding::bldH] = i;
          if (rt::nn(uVPAData::v.lship)->El >= 1 && rt::nn(uVPAData::v.lship)->El <= 9) {
            uBuilding::pc.bldN[uBuilding::bldE] = rt::nn(uVPAData::v.lship)->El;
          } else {
            uBuilding::pc.bldN[uBuilding::bldE] = 1;
          }
          if (rt::nn(uVPAData::v.lship)->Wl >= 1 && rt::nn(uVPAData::v.lship)->Wl <= 10) {
            uBuilding::pc.bldN[uBuilding::bldW] = rt::nn(uVPAData::v.lship)->Wl;
          } else {
            uBuilding::pc.bldN[uBuilding::bldW] = 1;
          }
          if (rt::nn(uVPAData::v.lship)->Tl >= 1 && rt::nn(uVPAData::v.lship)->Tl <= uAuxF::IIF(uVPAData::v.Addon.NU, 11, 10)) {
            uBuilding::pc.bldN[uBuilding::bldT] = rt::nn(uVPAData::v.lship)->Tl;
          } else {
            uBuilding::pc.bldN[uBuilding::bldT] = 1;
          }
        }
      }
      if (HullFound == false) {
        for (rt::Up f29(jj, 1, 12); f29.go; f29.next()) {
          if (!HullFound) {
            i = uBuilding::ViewFind(jj, rt::nn(uVPAData::v.lship)->hull);
            // 4.1.33
            if (i > 0) {
              uBuilding::pv.ViewOff = 0;
              if (uBuilding::ViewFull(jj) && i > 20) {
                uBuilding::pv.ViewOff = i - 20;
              }
              i = i - uBuilding::pv.ViewOff;
              HullFound = true;
              HullRace = jj;
              uBuilding::pc.bldN[uBuilding::bldH] = i;
              if (rt::nn(uVPAData::v.lship)->El >= 1 && rt::nn(uVPAData::v.lship)->El <= 9) {
                uBuilding::pc.bldN[uBuilding::bldE] = rt::nn(uVPAData::v.lship)->El;
              } else {
                uBuilding::pc.bldN[uBuilding::bldE] = 1;
              }
              if (rt::nn(uVPAData::v.lship)->Wl >= 1 && rt::nn(uVPAData::v.lship)->Wl <= 10) {
                uBuilding::pc.bldN[uBuilding::bldW] = rt::nn(uVPAData::v.lship)->Wl;
              } else {
                uBuilding::pc.bldN[uBuilding::bldW] = 1;
              }
              if (rt::nn(uVPAData::v.lship)->Tl >= 1 && rt::nn(uVPAData::v.lship)->Tl <= uAuxF::IIF(uVPAData::v.Addon.NU, 11, 10)) {
                uBuilding::pc.bldN[uBuilding::bldT] = rt::nn(uVPAData::v.lship)->Tl;
              } else {
                uBuilding::pc.bldN[uBuilding::bldT] = 1;
              }
            }
          }
        }
      }
    }
    // choose race
    if (!HullFound) {
      // 4.1.33: no race list - the own race, changed at the top
      HullRace = uAuxF::IIF(uVPAData::c.TrueHullByRace && rt::in(tempplayer0, {{1,11}}), uVPAData::c.Race[tempplayer0], tempplayer0);
      uBuilding::pv.ViewOff = 0;
      HullFound = true;
      uBuilding::pc.bldN[uBuilding::bldH] = 1;
      uBuilding::pc.bldN[uBuilding::bldE] = 9;
      uBuilding::pc.bldN[uBuilding::bldW] = 1;
      uBuilding::pc.bldN[uBuilding::bldT] = 1;
    }
    // store values
    templtype = uVPAData::c.ltype;
    tempturn = uVPAData::v.turn;
    tempplayer = uVPAData::v.player;
    tempCloneID = uVPAData::v.cloneID;
    templplan = uVPAData::v.lplan;
    templbase = uVPAData::v.lbase;
    tempShowUpgradeCosts = uBuilding::pc.ShowUpgradeCosts;
    tempSWPlan = uVPAData::c.SWPlan;
    // make proxy planet
    uBuilding::pc.ShowUpgradeCosts = uAuxF::No;
    uVPAData::c.ltype = uVPAData::LockP;
    uVPAData::v.turn = uVPAData::c.today;
    uVPAData::v.cloneID = 0;
    // no cloning
    uVPAData::v.player = uVPAData::v.player + 20;
    // make read only mode, Changed by Quapla: was := 20
    uVPAData::v.lplan = &TempPlanet;
    uVPAData::v.lbase = &TempBase;
    rt::nn(uVPAData::v.lbase)->owner = HullRace;
    rt::nn(uVPAData::v.lbase)->El = 1;
    rt::nn(uVPAData::v.lbase)->Hl = 1;
    rt::nn(uVPAData::v.lbase)->Wl = 1;
    rt::nn(uVPAData::v.lbase)->Tl = 1;
    for (rt::Up f30(i, 1, 9); f30.go; f30.next()) {
      rt::nn(uVPAData::v.lbase)->EE[i] = 0;
    }
    for (rt::Up f31(i, 1, uVPAData::MAX_RH); f31.go; f31.next()) {
      rt::nn(uVPAData::v.lbase)->HH[i] = 0;
    }
    // 4.1.74: was 20
    for (rt::Up f32(i, 1, 10); f32.go; f32.next()) {
      rt::nn(uVPAData::v.lbase)->WW[i] = 0;
    }
    for (rt::Up f33(i, 1, 11); f33.go; f33.next()) {
      rt::nn(uVPAData::v.lbase)->LL[i] = 0;
    }
    // 4.1.0
    for (rt::Up f34(i, 1, 11); f34.go; f34.next()) {
      rt::nn(uVPAData::v.lbase)->TT[i] = 0;
    }
    rt::nn(uVPAData::v.lbase)->cHl = 0;
    rt::nn(uVPAData::v.lbase)->cEl = 0;
    rt::nn(uVPAData::v.lbase)->cWl = 0;
    rt::nn(uVPAData::v.lbase)->cWn = 0;
    rt::nn(uVPAData::v.lbase)->cTl = 0;
    rt::nn(uVPAData::v.lbase)->cTn = 0;
    rt::nn(uVPAData::v.lbase)->cBn = 0;
    rt::nn(uVPAData::v.lplan)->T = 100000;
    rt::nn(uVPAData::v.lplan)->D = 100000;
    rt::nn(uVPAData::v.lplan)->M = 100000;
    rt::nn(uVPAData::v.lplan)->funds = 1000000;
    rt::nn(uVPAData::v.lplan)->supplies = 0;
    // proxy build
    uVPAData::c.SWPlan = uAuxF::No;
    uBuilding::pc.ShowAviableRes = uAuxF::No;
    uBuilding::pv.ForceRace = HullRace;
    // 4.1.30: HullRace is a race now
    tempAltB = uBuilding::pv.AltBView;
    uBuilding::pv.AltBView = uAuxF::Yes;
    // 4.1.74
    if (HullFound) {
      uBuilding::BaseBuild();
    }
    uBuilding::pv.AltBView = tempAltB;
    uBuilding::pv.ForceRace = 0;
    uScreen::c.ch = 0;
    // 4.1.31: BaseBuild leaves 2 (redraw) - that is Ctrl-B, the Borgculator
    uBuilding::pc.ShowAviableRes = uAuxF::Yes;
    uVPAData::c.SWPlan = tempSWPlan;
    // restore old values
    uVPAData::c.ltype = templtype;
    uVPAData::v.turn = tempturn;
    uVPAData::v.player = tempplayer;
    uVPAData::v.cloneID = tempCloneID;
    uVPAData::v.lplan = templplan;
    uVPAData::v.lbase = templbase;
    uBuilding::pc.ShowUpgradeCosts = tempShowUpgradeCosts;
    uBuilding::pc.bldN[uBuilding::bldH] = tempbldN[uBuilding::bldH];
    uBuilding::pc.bldN[uBuilding::bldE] = tempbldN[uBuilding::bldE];
    uBuilding::pc.bldN[uBuilding::bldW] = tempbldN[uBuilding::bldW];
    uBuilding::pc.bldN[uBuilding::bldT] = tempbldN[uBuilding::bldT];
  }
};
void PretendBuild() {
  PretendBuild_F f_{};
  f_.run();
}

// 4.1.82: was inside of TowPhase
Bool CanTow(uVPAData::SRec* h) {
  Bool CanTow_r;
  CanTow_r = uAuxF::No;
  if (rt::nn(h)->hull < 1 || rt::nn(h)->hull > uVPAData::NUM_HULLS) {
    return CanTow_r;
  }
  if (uVPAData::v.Hulls[rt::nn(h)->hull].engines > 1) {
    CanTow_r = uAuxF::Yes;
  } else if (!uVPAData::v.Addon.NU) {
    CanTow_r = uVPAData::c.OneEngineTow || (uVPAData::c.PHOST && uVPAData::IsShipFunc3((*rt::nn(h)), uHullfunc::SPC_Tow, -1, -1));
  }
  return CanTow_r;
}

Bool AllyShips(i16 o, i16 t) {
  Bool AllyShips_r;
  AllyShips_r = uAuxF::No;
  if (((o < 1 || o > uVPAData::NUM_RACES) || t < 1) || t > uVPAData::NUM_RACES) {
    return AllyShips_r;
  }
  AllyShips_r = (o == t || uVPAData::v.alliance[0][o][t] >= 2) || (uVPAData::v.alliance[0][o][t] == 1 && uVPAData::v.alliance[0][t][o] > 0);
  return AllyShips_r;
}

// PHost: the ship e does not resist the tower h, whatever its data are
Bool Cooperates(uVPAData::SRec* h, uVPAData::SRec* e) {
  i16 n;
  Bool Cooperates_r;
  Cooperates_r = uAuxF::No;
  if (!uVPAData::c.PHOST || uVPAData::v.Addon.NU) {
    return Cooperates_r;
  }
  n = uVPAData::c.TowedShipsCooperate;
  if (n == 255) {
    if (rt::empty(uVPAData::v.PHOSTver) || rt::cmp(rt::sv(uVPAData::v.PHOSTver), rt::lit("4.0e")) >= 0) {
      n = 1;
    } else {
      n = 0;
    }
  }
  Cooperates_r = (n >= 1 && rt::nn(h)->owner == rt::nn(e)->owner) || (n == 2 && uBuilding::AllyShips(rt::nn(e)->owner, rt::nn(h)->owner));
  return Cooperates_r;
}

Bool ShipDataKnown(uVPAData::SRec* h) {
  Bool ShipDataKnown_r;
  {
    auto& w34 = (*rt::nn(h));
    ShipDataKnown_r = w34.hull != -1 && w34.mission != -1 && w34.fuel != -1 && w34.mass != -1 && w34.warp != -1 && w34.El != -1 && w34.Wl != -1 && w34.Tl != -1 && w34.T != -1 && w34.D != -1 && w34.M != -1;
  }
  return ShipDataKnown_r;
}

Bool TowAssumed(uVPAData::SRec* h, uVPAData::SRec* e) {
  Bool TowAssumed_r;
  TowAssumed_r = uAuxF::No;
  if (h == nullptr || e == nullptr) {
    return TowAssumed_r;
  }
  if (uBuilding::ShipDataKnown(e) || uBuilding::Cooperates(h, e)) {
    return TowAssumed_r;
  }
  TowAssumed_r = uAuxF::Yes;
  if (uVPAData::c.PHOST && !uVPAData::v.Addon.NU && uVPAData::c.AllowAlternativeTowing) {
    return TowAssumed_r;
  }
  if (rt::nn(e)->hull >= 1 && rt::nn(e)->hull <= uVPAData::NUM_HULLS) {
    TowAssumed_r = uBuilding::CanTow(e);
  }
  return TowAssumed_r;
}

// Below procedure is for forecasting next turn     minerals on given base/planet.
// A lot of host actions have to be done.
Bool NextOwnCargo = uAuxF::No;
struct RunHost_F {
  u16 number;
  uBuilding::shipTable* TempShipsPtr;
  uBuilding::shipTable TempShips;
  uBuilding::GoodShipsTable* GoodShips;
  uBuilding::TowedByTable* TowedBy;
  u8 c_;
  i16 maxH;
  Bool HullFound_;
  i16 HullRace;
  i16 k;
  i16 i;
  i16 jj;
  i16 mkt;
  i32 Rt;
  i32 Rd;
  i32 Rm;
  i32 Rcash;
  i32 RSup;
  u16 targetfighters;
  u16 x;
  u16 y;
  u16 hn;
  double CloneCost_;
  i32 supprod;
  i32 HissHChange;
  i32 alch;
  i32 alch_rest;
  i16 rE;
  i16 rW;
  i16 rL;
  uVPAData::SRec* h;
  i16 xx;
  i16 yy;
  i16 fc;
  i16 fa;
  uVPAData::SRec* fh1;
  uVPAData::TFullPrice cost;
  // DONE as listed by Donovan: (THOST)
  // 0. -> DONE Auxhost1 - Addon Teleport
  // 1. -> DONE Lady Royale generates MCs
  // - Rob (only for ships)
  // 1b -> DONE -Hiss
  // 3. -> DONE -Build fighters (incl. 'lfm')
  // 2. -> DONE -Repair Self (Borg)
  // 4. -> DONE Cargo drop (ship - planet)
  // 4a. -> DONE Transfers (ship to foreign ship) (only for ships)
  // 4b. to be DONE Beam transfer fcodes (by ID) (only for ships)
  // - including give ships (gsX) (only for ships)
  // Planets beam up money ("bum") (need to do)
  // 4d. Gather missions
  // 5. -> DONE Alchemy
  // 6. -> DONE Lay mines
  // -> DONE Lay web mines
  // Mine sweep/scoop (only for ships, scoop to be done)
  // - Web drain (only for ships)
  // 6a. -> DONE Starbases fix or recycle ships
  // 7. -> Clone ships
  // - Super refit (only for ships)
  // - Force a surrender at starbase (only for ships)
  // 7aa -> DONE Mass check, repair & mkt
  // 7a. -> DONE Towing ships move
  // Cobol Ramscoop makes fuel(only for ships, maybe to be done for towing/moving)
  // 7a. -> DONE Most ships move (Incl. HYP)
  // Cobol Ramscoop makes fuel (only for ships see above)
  // DONE? Intercepting ships move
  // Cobol Ramscoop makes fuel (only for ships see above)
  // 7.  -> DONE later Glory device ships detonate
  // 7a -> DONE Firecloud chunnel
  // 8. --> Done Starbase Primary Orders
  // 8a. -> Done Starbases build 'free' fighters
  // 9. -> DONE Starbases dump parts (dmp)
  // 11. -> DONE Mass check, repair & mkt
  // - New natives appear (cant simulate that *g)
  // 12. -> DONE Colonise ships
  // 12a. -> DONE Glory device ships detonate
  // 12  -> DONE before Mass check, repair & mkt
  // - Ship vs. ship combat (only for ships)
  // - Borg gather debris (only for ships)
  // 12b -> DONE Terraforming  (all formulas only valid for THost not for PHost)
  // 13. -> DONE Structure decay
  // 13a. ->DONE Fascists Pillage planets
  // 13a. ->DONE Rebel Ground Attack
  // 14. -> DONE Happiness change computed
  // -> Unity-Addon: DA? can add Supps  (Quapla)
  // 15. -> Done Supplies produced (inc Bovinoids)
  // 16. -> Done Taxes produce MCs (if HP > 30)
  // 17. -> DONE Borg assimilate natives
  // 17. -> DONE Population growth (if HP > 69)
  // 17. -> DONE Overpopulation dies/eats supplies
  // 17. -> DONE Amorphous worms eat clans
  // 17. -> DONE Riots
  // 17. -> DONE Civil wars
  // 18. -> DONE Mines produce minerals
  // Trans-uranium mutation (need to do?)
  // (extract from Donovan's VGA Planets Helppages)
  // INFO:
  // fighters and torpedos are not converted into
  // materials when colonize or recycle.
  // NOT DONE :
  // Give ship (Need to be done?)
  // Fed Super Refit (What does this change?)
  // mine scoop
  // PHost formulas
  // Implement universal usage
  // Here are all the stages of phase 2, in order of execution, with links to their descriptions:
  // (PHOST)
  // 1    TransferOwner
  // 2    LargeMeteors
  // 3    MeteorShowers
  // 4    AntiCloak_1
  // 5    DeluxeSuperSpy
  // 6    NewNativesAppear
  // 7    RobMission
  // 8    GamblingShips
  // 9    CargoDump
  // 10    CargoTransfer
  // 11    TrimShipCargo
  // 12    CrewExchange
  // 13    Training
  // 14    BeamTransfers
  // 15    GatherMission
  // 16    BeamUpCredits
  // 17    MinefieldDecay
  // 18    MineLaying
  // 19    MinesDestroyMines
  // 20    MineSweeping
  // 21    MinefieldScan
  // 22    Old position of WormholeScan (until v4.0d)
  // 23    WebDraining
  // 24    MoveIonStorms
  // 25    IonStormEffects
  // 26    NewIonStorms
  // 27    IonStormReports
  // 28    SpecialMissions_1 (Super Refit, Hiss, Self Repair)
  // 29    BuildFighters
  // 30    BuildTorpedoes
  // 31    Alchemy
  // 32    ShipBuildOrders
  // 33    ShipBuilding_1
  // 34    DumpOldBaseParts
  // 35    BaseMissions_1 (Fix/Recycle, Maximize Defense, Load Torps, Force Surrender)
  // 36    SupplyRepair_1
  // 37    BoardingParties
  // 38    FreeFighters
  // 39    TowResolution
  // 40    Movement
  // 41    GloryDevices
  // 42    Chunneling
  // 43    AntiCloak_2
  // 44    ColonizeMission
  // 45    SupplyRepair_2
  // 46    BaseMissions_2 (Refuel, Repair base, Unload)
  // 47    Combat
  // 48    SupplyRepair_3
  // 49    Terraforming
  // 50    WormholeScan
  // 51    SensorSweep
  // 52    SpecialMissions_2 (Pillage, RGA, Dark Sense)
  // 53    PlanetaryProduction
  // 54    PlanetaryHappiness
  // 55    PlanetaryTaxation
  // 56    PlanetaryGrowth
  // 57    PlanetaryLosses (Overpopulation dies, riots, structure decay)
  // 58    ShipBuilding_2
  // 59    Assimilation
  // 60    SuperSpyMission
  // 61    ShipExploration
  // 62    Experience
  // taken from vpa2.pas
  i16 _UnderTow(i16 id) {
    i16 i;
    uVPAData::SRec* h1;
    i16 _UnderTow_r;
    _UnderTow_r = 0;
    for (rt::Up f35(i, 1, uVPAData::NUM_SHIPS); f35.go; f35.next()) {
      h1 = TempShips[i];
      if (h1 != nullptr && rt::nn(h1)->when == uVPAData::v.turn && rt::nn(h1)->mission == 7 && rt::nn(h1)->tow_ship == id) {
        _UnderTow_r = i;
        return _UnderTow_r;
      }
    }
    return _UnderTow_r;
  }
  // 4.1.79: the intercept phase: after all other ships, each to the place where its target is now.
  // PHost and planets.nu with chainedintercept: the target moves first; planets.nu without it: by
  // ship number.  A ring of interceptors keeps the waypoints it has.
  // The chain order is derived from PCC2ng game/map/movementpredictor.cpp
  // (C) Stefan Reuther & contributors, PCC II License Terms (LICENSE-PCC2.txt)
  void SimIntercept() {
    i16 i;
    i16 j;
    i16 q;
    Bool chain;
    rt::Arr<Bool,1,2047> wait;
    if (uVPAData::v.Addon.NU) {
      chain = uNuGame::NuSetOn(rt::AStr(rt::lit("chainedintercept")));
    } else {
      chain = uVPAData::c.PHOST;
    }
    for (rt::Up f36(i, 1, uVPAData::NUM_SHIPS); f36.go; f36.next()) {
      wait[i] = uBuilding::v.SimInt[i] > 0 && (*rt::nn(GoodShips))[i] && (*rt::nn(TowedBy))[i] == 0;
    }
    do {
      q = 0;
      for (rt::Up f37(i, 1, uVPAData::NUM_SHIPS); f37.go; f37.next()) {
        if (wait[i]) {
          j = uBuilding::v.SimInt[i];
          if (uBuilding::v.SimAim[i] || (*rt::nn(TowedBy))[j] != 0) {
            // 4.1.81: a towed target, foreign too, is at the tower's place
            if (chain && wait[j]) {
              continue;
            }
            rt::nn(TempShips[i])->wx = rt::nn(TempShips[j])->x - rt::nn(TempShips[i])->x;
            rt::nn(TempShips[i])->wy = rt::nn(TempShips[j])->y - rt::nn(TempShips[i])->y;
          }
          uVPAData::CalcMove((*rt::nn(TempShips[i])), nullptr, uAuxF::Yes);
          wait[i] = uAuxF::No;
          ++q;
        }
      }
    } while (!(q == 0));
    for (rt::Up f38(i, 1, uVPAData::NUM_SHIPS); f38.go; f38.next()) {
      if (wait[i]) {
        uVPAData::CalcMove((*rt::nn(TempShips[i])), nullptr, uAuxF::Yes);
      }
    }
  }
  // 4.1.81: the tow phase.  Before: every tow of a ship with all data known held, the foreign ones never.
  // planets.nu and THost: the towers one after the other by ship number.  PHost: conflicts first (broken
  // tows, several towers, chains and rings), then the moves.  A tower that fails moves on alone, without
  // the foreign mass.  The place of the ship to tow is enough; what is not known of it: the tow holds.
  struct TowPhase_F {
    RunHost_F& up;
    i16 i;
    i16 j;
    i16 k;
    i16 c_;
    Bool nufree;
    rt::Arr<Bool,1,2047> act;
    rt::Arr<Bool,1,2047> done;
    rt::Arr<double,1,2047> str_;
    Bool found;
    uVPAData::SRec fm;
    i16 Grav(uVPAData::SRec* h) {
      i16 Grav_r;
      if (uVPAData::IsShipFunc((*rt::nn(h)), uVPAData::hfGravitonic)) {
        Grav_r = 2;
      } else {
        Grav_r = 1;
      }
      return Grav_r;
    }
    double Way(i16 dx, i16 dy) {
      double Way_r;
      Way_r = (double)rt::sqrt_(rt::fsqr(1.0f * (float)dx) + rt::fsqr(1.0f * (float)dy));
      return Way_r;
    }
    // the ship to tow for the mass: of a partly known one only what is seen, no alchemy and the like
    uVPAData::SRec* Load(i16 j) {
      uVPAData::SRec* Load_r;
      Load_r = up.TempShips[j];
      if ((*rt::nn(up.GoodShips))[j]) {
        return Load_r;
      }
      fm = (*rt::nn(up.TempShips[j]));
      rt::cassign(fm.fcode, rt::lit("NAL"));
      fm.mission = 0;
      fm.T = 0;
      fm.D = 0;
      fm.M = 0;
      fm.Sup = 0;
      fm.damage = 0;
      fm.launchers = 0;
      fm.bays = 0;
      Load_r = &fm;
      return Load_r;
    }
    // PHost: strength of tower h with the mass of the towed ship e, or (e=nil) resistance of h
    double Strength(uVPAData::SRec* h, uVPAData::SRec* e) {
      uVPAData::SRec c_;
      double d;
      i16 n;
      i16 o;
      double Strength_r;
      Strength_r = 0.0;
      if ((((rt::nn(h)->fuel <= 0 || rt::nn(h)->El < 1) || rt::nn(h)->El > 9) || rt::nn(h)->hull < 1) || rt::nn(h)->hull > uVPAData::NUM_HULLS) {
        return Strength_r;
      }
      c_ = (*rt::nn(h));
      if (e == nullptr) {
        if (c_.mission == 7) {
          c_.tow_ship = 0;
        }
      }
      uVPAData::CalcMove(c_, e, uAuxF::Yes);
      // waypoint, warp and fuel limit the way
      if (uVPAData::FCEq(rt::nn(h)->fcode, rt::lit("HYP")) && rt::cmp(rt::sv(c_.fcode), uVPAData::HypDone()) == 0) {
        d = 350.0;
      } else {
        d = Way(rt::nn(h)->wx - c_.wx, rt::nn(h)->wy - c_.wy);
      }
      n = uVPAData::v.Hulls[rt::nn(h)->hull].engines * Grav(h);
      if (uVPAData::IsShipFunc3((*rt::nn(h)), uHullfunc::SPC_Level2Tow, -1, -1)) {
        n += 2;
      }
      o = uAuxF::Min(uAuxF::Max(rt::nn(h)->owner, 1), 11);
      Strength_r = (double)(rt::fsqr(1.0f * (float)uVPAData::v.Engines[rt::nn(h)->El].tech) * (float)n * (float)rt::nn(h)->warp * (float)uVPAData::c.TowStrengthEngineScale[o]) + d * (double)uVPAData::c.TowStrengthDistanceScale[o];
      return Strength_r;
    }
    // does the ship e resist the tower h: trHold, trAssume, trWarp, trStrong
    i16 Resist(i16 id, i16 ie, Bool both) {
      uVPAData::SRec* h;
      uVPAData::SRec* e;
      i16 w;
      double r;
      double d;
      i16 Resist_r;
      Resist_r = uBuilding::trHold;
      h = up.TempShips[id];
      e = up.TempShips[ie];
      if (uBuilding::Cooperates(h, e)) {
        return Resist_r;
      }
      // 4.1.82
      if (!(*rt::nn(up.GoodShips))[ie]) {
        if (uBuilding::TowAssumed(h, e)) {
          Resist_r = uBuilding::trAssume;
        }
        return Resist_r;
      }
      if (uVPAData::c.PHOST && !uVPAData::v.Addon.NU) {
        if (uVPAData::c.AllowAlternativeTowing) {
          r = Strength(e, nullptr);
          if (r < str_[id] - 0.001) {
            return Resist_r;
          }
          if (r <= str_[id] + 0.001) {
            // equal: experience, since 4.0j
            if ((!rt::empty(uVPAData::v.PHOSTver) && rt::cmp(rt::sv(uVPAData::v.PHOSTver), rt::lit("4.0j")) < 0) || uVPAData::ShipExperience(id) > uVPAData::ShipExperience(ie)) {
              return Resist_r;
            }
          }
          Resist_r = uBuilding::trStrong;
          return Resist_r;
        }
      }
      if (rt::nn(e)->hull >= 1 && rt::nn(e)->hull <= uVPAData::NUM_HULLS) {
        if (!uBuilding::CanTow(e)) {
          return Resist_r;
        }
      }
      w = rt::nn(h)->warp;
      if (!(both && id > ie)) {
        w = w * Grav(h);
      }
      // PHost: both tow each other: only the lower number
      d = Way(rt::nn(e)->wx, rt::nn(e)->wy);
      if (uBuilding::v.SimRun && uBuilding::v.SimInt[ie] > 0) {
        d = Way(uBuilding::v.SimWx[ie], uBuilding::v.SimWy[ie]);
      }
      if (rt::nn(e)->warp >= w && d > (double)((i32)rt::nn(e)->warp * rt::nn(e)->warp) && (rt::nn(e)->fuel >= 25 || nufree)) {
        Resist_r = uBuilding::trWarp;
      }
      return Resist_r;
    }
    // can the tower i try at all: trHold or why not
    i16 Try_(i16 i, i16 j) {
      uVPAData::SRec* h;
      uVPAData::SRec* e;
      i16 n;
      i16 Try__r;
      h = up.TempShips[i];
      e = up.TempShips[j];
      Try__r = uBuilding::trHold;
      if (rt::nn(h)->fuel <= 0 && !nufree) {
        Try__r = uBuilding::trFuel;
      } else if (!uBuilding::CanTow(h)) {
        Try__r = uBuilding::trEngine;
      } else if ((*rt::nn(up.TowedBy))[i] != 0) {
        Try__r = uBuilding::trSelf;
      } else if ((rt::nn(e)->when != uVPAData::v.turn || rt::nn(e)->x != rt::nn(h)->x) || rt::nn(e)->y != rt::nn(h)->y) {
        Try__r = uAuxF::IIF((*rt::nn(up.TowedBy))[j] != 0, uBuilding::trLost, uBuilding::trHere);
      } else if (uVPAData::v.Addon.NU) {
        n = uNuGame::NuHullOf(uAuxF::Max(rt::nn(e)->hull, 0));
        if ((n == 108 || n == 205) || (n == 115 && rt::nn(e)->mass >= 5000)) {
          Try__r = uBuilding::trHull;
        }
      } else {
        if (uVPAData::c.HyperDrive && uVPAData::FCEq(rt::nn(h)->fcode, rt::lit("HYP")) && rt::nn(h)->fuel >= 50 && rt::nn(h)->warp > 0 && Way(rt::nn(h)->wx, rt::nn(h)->wy) > 0.0 && uVPAData::IsShipFunc((*rt::nn(h)), uVPAData::hfHyperDrive)) {
          Try__r = uBuilding::trHyp;
        }
        if (uVPAData::c.PHOST && !uVPAData::c.AllowTowCloakedShips && (*rt::nn(up.GoodShips))[j] && !uBuilding::AllyShips(rt::nn(e)->owner, rt::nn(h)->owner)) {
          if (uVPAData::ShipIsCloaking(rt::nn(e)->owner, rt::nn(e)->mission) && uVPAData::IsShipFunc3((*rt::nn(e)), uHullfunc::SPC_Cloak, uHullfunc::SPC_HardenedCloak, -1)) {
            Try__r = uBuilding::trCloak;
          }
        }
      }
      return Try__r;
    }
    // planets.nu: a tow stops one step before a debris disk or a star cluster (client MoveShip)
    void NuStop(i16 id, i16 x0, i16 y0, i16 wx0, i16 wy0) {
      uVPAData::SRec* h;
      i16 dx;
      i16 dy;
      i16 ma;
      i16 mi;
      i16 n;
      i16 m;
      i16 k;
      i16 p;
      i16 q;
      i16 px;
      i16 py;
      i16 lx;
      i16 ly;
      i16 wh;
      Bool xmaj;
      h = up.TempShips[id];
      dx = wx0 - rt::nn(h)->wx;
      dy = wy0 - rt::nn(h)->wy;
      // the move without the gravity well
      if (dx == 0 && dy == 0) {
        return;
      }
      xmaj = rt::abs32(dx) > rt::abs32(dy);
      ma = uAuxF::Max(rt::abs32(dx), rt::abs32(dy));
      mi = uAuxF::Min(rt::abs32(dx), rt::abs32(dy));
      lx = 0;
      ly = 0;
      for (rt::Up f39(n, 1, ma); f39.go; f39.next()) {
        m = rt::trunc_((double)n * rt::fdiv((double)mi, (double)ma) + 0.5);
        if (xmaj) {
          p = n;
          q = m;
        } else {
          p = m;
          q = n;
        }
        if (dx < 0) {
          p = -p;
        }
        if (dy < 0) {
          q = -q;
        }
        px = x0 + p;
        py = y0 + q;
        wh = 0;
        for (rt::Up f40(k, 1, uAuxF::Min(uVPAData::NUM_PLANETS, uNuGame::NuMaxPlan)); f40.go; f40.next()) {
          if (uNuGame::v.NuDebris[k] > 1) {
            if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[k][1] > 0 && Way(px - rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[k][1], py - rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[k][2]) <= (double)uNuGame::v.NuDebris[k]) {
              wh = 1;
              break;
            }
          }
        }
        if (wh == 0) {
          for (rt::Up f41(k, 1, uNuGame::v.NuStN); f41.go; f41.next()) {
            if (uNuGame::v.NuSt[k].kind == uNuGame::stStar) {
              if (Way((i64)px - uNuGame::v.NuSt[k].x, (i64)py - uNuGame::v.NuSt[k].y) <= (double)uNuGame::v.NuSt[k].r1) {
                wh = 2;
                break;
              }
            }
          }
        }
        if (wh != 0) {
          uBuilding::v.TowStop[id] = wh;
          rt::nn(h)->x = x0 + lx;
          rt::nn(h)->y = y0 + ly;
          rt::nn(h)->wx = wx0 - lx;
          rt::nn(h)->wy = wy0 - ly;
          if (rt::nn(h)->warp > 1 && (lx != 0 || ly != 0)) {
            uVPAData::Location(rt::nn(h)->x, rt::nn(h)->y);
            rt::nn(h)->x = uVPAData::v.LocationX;
            rt::nn(h)->y = uVPAData::v.LocationY;
          }
          return;
        }
        lx = p;
        ly = q;
      }
    }
    // the tower i moves with j
    void TowThem(i16 i, i16 j, i16 c_) {
      uVPAData::SRec* h;
      uVPAData::SRec* e;
      i16 x0;
      i16 y0;
      i16 wx0;
      i16 wy0;
      i16 ex;
      i16 ey;
      i16 n;
      uVPAData::fcstr fc;
      double d;
      double m;
      h = up.TempShips[i];
      e = up.TempShips[j];
      x0 = rt::nn(h)->x;
      y0 = rt::nn(h)->y;
      wx0 = rt::nn(h)->wx;
      wy0 = rt::nn(h)->wy;
      fc = rt::nn(h)->fcode;
      if (uVPAData::v.Addon.NU) {
        if (uVPAData::FCEq(rt::nn(h)->fcode, rt::lit("HYP"))) {
          rt::cassign(rt::nn(h)->fcode, uVPAData::HypDone());
        }
        // the client tows, it does not jump
        n = uNuGame::NuHullOf(uAuxF::Max(rt::nn(e)->hull, 0));
        if (n >= 171 && n <= 173 && rt::nn(h)->warp > 3) {
          rt::nn(h)->warp = 3;
        }
      }
      uVPAData::CalcMove((*rt::nn(h)), Load(j), uAuxF::Yes);
      rt::nn(h)->fcode = fc;
      if (uVPAData::v.Addon.NU) {
        NuStop(i, x0, y0, wx0, wy0);
      }
      (*rt::nn(up.TowedBy))[j] = i;
      uBuilding::v.TowRes[i] = c_;
      ex = rt::nn(e)->x + rt::nn(e)->wx;
      ey = rt::nn(e)->y + rt::nn(e)->wy;
      rt::nn(e)->x = rt::nn(h)->x;
      rt::nn(e)->y = rt::nn(h)->y;
      if (rt::nn(e)->mission == 7) {
        rt::nn(e)->tow_ship = 0;
      }
      if (uVPAData::c.PHOST && !uVPAData::v.Addon.NU && uVPAData::c.TowedShipsBreakFree && (*rt::nn(up.GoodShips))[j] && rt::nn(h)->fuel <= 0 && (rt::nn(h)->wx != 0 || rt::nn(h)->wy != 0) && rt::nn(e)->warp > 0 && (rt::nn(e)->wx != 0 || rt::nn(e)->wy != 0)) {
        // PHost: the tower has no fuel left: the other one flies the rest of the turn
        m = (double)uAuxF::Min((i64)((i32)rt::nn(h)->warp * rt::nn(h)->warp) * Grav(h), rt::trunc_(Way(wx0, wy0)));
        d = Way(wx0 - rt::nn(h)->wx, wy0 - rt::nn(h)->wy);
        if (m >= 1.0) {
          d = 1.0 - rt::fdiv(d, m);
        } else {
          d = 0.0;
        }
        // the part left
        rt::nn(e)->wx = ex - rt::nn(e)->x;
        rt::nn(e)->wy = ey - rt::nn(e)->y;
        m = Way(rt::nn(e)->wx, rt::nn(e)->wy);
        d = d * (double)uAuxF::Min((i64)((i32)rt::nn(e)->warp * rt::nn(e)->warp) * Grav(e), rt::trunc_(m));
        if (d >= 1.0) {
          uBuilding::v.TowRes[i] = uBuilding::trFree;
          rt::nn(e)->wx = rt::round_(rt::fdiv((double)rt::nn(e)->wx * d, m));
          rt::nn(e)->wy = rt::round_(rt::fdiv((double)rt::nn(e)->wy * d, m));
          uVPAData::CalcMove((*rt::nn(e)), nullptr, uAuxF::Yes);
          rt::nn(e)->wx = ex - rt::nn(e)->x;
          rt::nn(e)->wy = ey - rt::nn(e)->y;
          return;
        }
      }
      rt::nn(e)->warp = 0;
      // all hosts: speed 0, waypoint = place
      if (rt::nn(e)->mission != -1 || (*rt::nn(up.GoodShips))[j]) {
        rt::nn(e)->wx = 0;
        rt::nn(e)->wy = 0;
      }
      if (uVPAData::v.Addon.NU && (*rt::nn(up.GoodShips))[j] && (rt::nn(e)->mission == 8 || rt::nn(e)->mission == 21)) {
        rt::nn(e)->intr_ship = 0;
      }
    }
    Bool Better(i16 a, i16 b) {
      Bool la;
      Bool lb;
      Bool Better_r;
      if (uVPAData::c.AllowAlternativeTowing) {
        if (rt::fabs_(str_[a] - str_[b]) > 0.001) {
          Better_r = str_[a] > str_[b];
          return Better_r;
        }
      } else {
        la = uVPAData::IsShipFunc3((*rt::nn(up.TempShips[a])), uHullfunc::SPC_Level2Tow, -1, -1);
        lb = uVPAData::IsShipFunc3((*rt::nn(up.TempShips[b])), uHullfunc::SPC_Level2Tow, -1, -1);
        if (la != lb) {
          Better_r = la;
          return Better_r;
        }
      }
      Better_r = a < b;
      return Better_r;
    }
    void run() {
      nufree = uVPAData::v.Addon.NU && uNuGame::NuSetOn(rt::AStr(rt::lit("unlimitedfuel")));
      for (rt::Up f42(i, 1, uVPAData::NUM_SHIPS); f42.go; f42.next()) {
        (*rt::nn(up.TowedBy))[i] = 0;
        uBuilding::v.TowRes[i] = uBuilding::trNone;
        uBuilding::v.TowTgt[i] = 0;
        uBuilding::v.TowStop[i] = 0;
        act[i] = uAuxF::No;
        done[i] = uAuxF::No;
        str_[i] = 0.0;
        if ((*rt::nn(up.GoodShips))[i]) {
          {
            auto& w35 = (*rt::nn(up.TempShips[i]));
            if (w35.mission == 7) {
              if ((w35.tow_ship < 1 || w35.tow_ship > uVPAData::NUM_SHIPS) || w35.tow_ship == i) {
                w35.tow_ship = 0;
              } else if (up.TempShips[w35.tow_ship] == nullptr) {
                uBuilding::v.TowTgt[i] = w35.tow_ship;
                uBuilding::v.TowRes[i] = uBuilding::trHere;
                w35.tow_ship = 0;
              } else {
                uBuilding::v.TowTgt[i] = w35.tow_ship;
              }
            }
          }
        }
      }
      if (!uVPAData::c.PHOST || uVPAData::v.Addon.NU) {
        for (rt::Up f43(i, 1, uVPAData::NUM_SHIPS); f43.go; f43.next()) {
          if (uBuilding::v.TowTgt[i] != 0 && uBuilding::v.TowRes[i] == uBuilding::trNone) {
            j = uBuilding::v.TowTgt[i];
            c_ = Try_(i, j);
            if (c_ == uBuilding::trHold) {
              c_ = Resist(i, j, uAuxF::No);
            }
            if (c_ <= uBuilding::trAssume) {
              TowThem(i, j, c_);
            } else {
              uBuilding::v.TowRes[i] = c_;
              rt::nn(up.TempShips[i])->tow_ship = 0;
            }
          }
        }
        return;
      }
      // PHost
      for (rt::Up f44(i, 1, uVPAData::NUM_SHIPS); f44.go; f44.next()) {
        if (uBuilding::v.TowTgt[i] != 0 && uBuilding::v.TowRes[i] == uBuilding::trNone) {
          j = uBuilding::v.TowTgt[i];
          uBuilding::v.TowRes[i] = Try_(i, j);
          act[i] = uBuilding::v.TowRes[i] == uBuilding::trHold;
          if (act[i] && uVPAData::c.AllowAlternativeTowing) {
            str_[i] = Strength(up.TempShips[i], Load(j));
          }
        }
      }
      for (rt::Up f45(i, 1, uVPAData::NUM_SHIPS); f45.go; f45.next()) {
        // broken tows
        if (act[i]) {
          done[i] = uBuilding::v.TowTgt[uBuilding::v.TowTgt[i]] == i && act[uBuilding::v.TowTgt[i]];
        }
      }
      for (rt::Up f46(i, 1, uVPAData::NUM_SHIPS); f46.go; f46.next()) {
        if (act[i]) {
          uBuilding::v.TowRes[i] = Resist(i, uBuilding::v.TowTgt[i], done[i]);
          act[i] = uBuilding::v.TowRes[i] <= uBuilding::trAssume;
          done[i] = uAuxF::No;
        }
      }
      for (rt::Up f47(i, 1, uVPAData::NUM_SHIPS); f47.go; f47.next()) {
        // several towers; TowedBy = the best one
        if (act[i]) {
          j = uBuilding::v.TowTgt[i];
          k = (*rt::nn(up.TowedBy))[j];
          if (k == 0) {
            (*rt::nn(up.TowedBy))[j] = i;
          } else if (Better(i, k)) {
            act[k] = uAuxF::No;
            uBuilding::v.TowRes[k] = uBuilding::trLost;
            (*rt::nn(up.TowedBy))[j] = i;
          } else {
            act[i] = uAuxF::No;
            uBuilding::v.TowRes[i] = uBuilding::trLost;
          }
        }
      }
      do {
        // chains from their first ship on, then rings
        found = uAuxF::No;
        k = 0;
        for (rt::Up f48(i, 1, uVPAData::NUM_SHIPS); f48.go; f48.next()) {
          if (act[i] && !done[i]) {
            if ((*rt::nn(up.TowedBy))[i] == 0) {
              done[i] = uAuxF::Yes;
              found = uAuxF::Yes;
              j = uBuilding::v.TowTgt[i];
              if (act[j]) {
                act[j] = uAuxF::No;
                uBuilding::v.TowRes[j] = uBuilding::trSelf;
                (*rt::nn(up.TowedBy))[uBuilding::v.TowTgt[j]] = 0;
              }
            } else if (k == 0) {
              k = i;
            } else if (Better(i, k)) {
              k = i;
            }
          }
        }
        if (!found && k != 0) {
          found = uAuxF::Yes;
          j = (*rt::nn(up.TowedBy))[k];
          // its own tower fails
          act[j] = uAuxF::No;
          uBuilding::v.TowRes[j] = uBuilding::trLoop;
          (*rt::nn(up.TowedBy))[k] = 0;
        }
      } while (!!found);
      for (rt::Up f49(i, 1, uVPAData::NUM_SHIPS); f49.go; f49.next()) {
        (*rt::nn(up.TowedBy))[i] = 0;
      }
      for (rt::Up f50(i, 1, uVPAData::NUM_SHIPS); f50.go; f50.next()) {
        if (uBuilding::v.TowTgt[i] != 0 && !act[i]) {
          rt::nn(up.TempShips[i])->tow_ship = 0;
        }
      }
      for (rt::Up f51(i, 1, uVPAData::NUM_SHIPS); f51.go; f51.next()) {
        if (act[i]) {
          TowThem(i, uBuilding::v.TowTgt[i], uBuilding::v.TowRes[i]);
        }
      }
    }
  };
  void TowPhase() {
    TowPhase_F f_{*this};
    f_.run();
  }
  void run() {
    uVPAData::CheckMem((int)sizeof(uBuilding::GoodShipsTable));
    rt::getmem(GoodShips, (int)sizeof(uBuilding::GoodShipsTable));
    uVPAData::CheckMem((int)sizeof(uBuilding::TowedByTable));
    rt::getmem(TowedBy, (int)sizeof(uBuilding::TowedByTable));
    TempShips = (*rt::nn(TempShipsPtr));
    // Find all ships with full information
    for (rt::Up f52(i, 1, uVPAData::NUM_SHIPS); f52.go; f52.next()) {
      if (TempShips[i] != nullptr) {
        {
          auto& w36 = (*rt::nn(TempShips[i]));
          if (w36.hull != -1 && w36.mission != -1 && w36.fuel != -1 && w36.mass != -1 && w36.warp != -1 && w36.El != -1 && w36.Wl != -1 && w36.Tl != -1 && w36.T != -1 && w36.D != -1 && w36.M != -1 && w36.when == uVPAData::c.today + 1) {
            (*rt::nn(GoodShips))[i] = true;
          } else {
            (*rt::nn(GoodShips))[i] = false;
          }
        }
      } else {
        (*rt::nn(GoodShips))[i] = false;
      }
    }
    // Pretend some host actions
    // 0. AuxHost1 Addons, like Teleport
    if (uVPAData::v.Addon.Teleport && uVPAData::v.lplan != nullptr) {
      k = number;
      mkt = 0;
      Rt = 0;
      jj = uVPA4::GetTeleportDataTX(k, c_, mkt);
      if (jj > 0) {
        Rt = -mkt;
      } else if (jj == 0) {
        jj = uVPA4::GetTeleportDataRX(k, c_, mkt);
        if (jj > 0) {
          Rt = mkt;
        }
      }
      if (Rt != 0) {
        switch (c_) {
        case 1: {
          rt::nn(uVPAData::v.lplan)->colonists += Rt;
          break;
        }
        case 2: {
          rt::nn(uVPAData::v.lplan)->N += Rt;
          break;
        }
        case 3: {
          rt::nn(uVPAData::v.lplan)->T += Rt;
          break;
        }
        case 4: {
          rt::nn(uVPAData::v.lplan)->D += Rt;
          break;
        }
        case 5: {
          rt::nn(uVPAData::v.lplan)->M += Rt;
          break;
        }
        case 6: {
          rt::nn(uVPAData::v.lplan)->supplies += Rt;
          break;
        }
        case 7: {
          rt::nn(uVPAData::v.lplan)->funds += Rt;
          break;
        }
        }
      }
    }
    // 1. Gambling ships
    for (rt::Up f53(i, 1, uVPAData::NUM_SHIPS); f53.go; f53.next()) {
      if (TempShips[i] != nullptr) {
        {
          auto& w37 = (*rt::nn(TempShips[i]));
          if ((*rt::nn(GoodShips))[i]) {
            if (uVPAData::IsShipFunc((*rt::nn(TempShips[i])), uVPAData::hfGambling)) {
              w37.credits += w37.colonists;
            }
          }
        }
      }
    }
    // 1b. change happy due to hisss
    if (uVPAData::v.lplan != nullptr) {
      HissHChange = 0;
      if (uVPAData::c.HissEffect != 0) {
        hn = 0;
        {
          auto& w38 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
          x = w38.xyplan[number][1];
          y = w38.xyplan[number][2];
          for (rt::Up f54(k, 1, uVPAData::NUM_SHIPS); f54.go; f54.next()) {
            h = TempShips[k];
            if (h != nullptr && (*rt::nn(GoodShips))[k] && uVPAData::c.Race[rt::nn(h)->owner] == 2 && rt::nn(h)->when == uVPAData::v.turn && rt::nn(h)->x == x && rt::nn(h)->y == y && rt::in(rt::nn(h)->mission, {{9,9}, {uVPAData::c.ExtMissionsStartAt + 11,uVPAData::c.ExtMissionsStartAt + 11}}) && rt::nn(h)->weapons > 0 && rt::nn(h)->fuel > 0 && (((!uVPAData::v.Addon.NU || uVPAData::c.Race[uVPAData::v.player] != 2) || !uNuGame::NuSetOn(rt::AStr(rt::lit("racehullsonlyhiss")))) || uNuGame::NuIsRaceHull(uNuGame::NuHullOf(rt::nn(h)->hull)))) {
              ++hn;
            }
          }
        }
        HissHChange = uAuxF::Min(hn, uNuRules::MaxHiss()) * uVPAData::c.HissEffect;
      }
    }
    // 2. Try Borg selfrepair mission
    for (rt::Up f55(i, 1, uVPAData::NUM_SHIPS); f55.go; f55.next()) {
      if (TempShips[i] != nullptr && (*rt::nn(GoodShips))[i]) {
        {
          auto& w39 = (*rt::nn(TempShips[i]));
          if (uVPAData::c.Race[w39.owner] == 6 && rt::in(w39.mission, {{9,9}, {uVPAData::c.ExtMissionsStartAt + 11,uVPAData::c.ExtMissionsStartAt + 11}}) && w39.fuel > 0) {
            w39.damage = w39.damage - uAuxF::Min(w39.damage, 10);
            // no move is allowed
            w39.warp = 0;
            w39.wx = 0;
            w39.wy = 0;
          }
        }
      }
    }
    // 2a. 1.0.22: Campaign: clans from supplies and minerals, clans called to a hive
    if (uNuRules::Game()) {
      for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
        if (TempShips[k] != nullptr && (*rt::nn(GoodShips))[k]) {
          uNuRules::BuildClans(*TempShips[k]);
          TempShips[k]->colonists += uNuRules::HiveGain(k);
        }
      }
    }
    // 3. Building fighters by ships
    // NO 'lfm' actions and mission 32 actions
    for (rt::Up f56(i, 1, uVPAData::NUM_SHIPS); f56.go; f56.next()) {
      if (TempShips[i] != nullptr) {
        {
          auto& w40 = (*rt::nn(TempShips[i]));
          if ((*rt::nn(GoodShips))[i]) {
            // Robot/Colo need Mission or lfm
            if (uVPAData::v.Addon.Unity && uVPAData::c.Race[w40.owner] == 4 && w40.bays > 0 && w40.fuel > 0 && w40.hull == 30) {
              // 30=Vaillant
              HullFound_ = true;
            } else {
              HullFound_ = false;
            }
            if ((rt::in(uVPAData::c.Race[w40.owner], {{9,11}}) && w40.bays > 0 && w40.fuel > 0 && uVPAData::MayBuildFighters(w40.owner)) || HullFound_) {
              uVPAData::GetShipFighterCost(w40.owner, cost);
              const Bool m32 = uVPAData::c.PHOST && !uVPAData::v.Addon.NU && w40.mission == uVPAData::c.ExtMissionsStartAt + 12;
              if (m32 && uVPAData::v.lplan != nullptr && w40.x == uVPAData::v.TTurn->data->xyplan[number][1] && w40.y == uVPAData::v.TTurn->data->xyplan[number][2]) {
                const i32 n = uVPAData::GatherBuild(w40, uVPAData::v.lplan);        // 1.0.31
                uVPAData::v.lplan->T -= n * cost.Tri;
                uVPAData::v.lplan->M -= n * cost.Mol;
                uVPAData::v.lplan->supplies -= n * cost.Supplies;
                w40.T += n * cost.Tri;
                w40.M += n * cost.Mol;
                w40.Sup += n * cost.Supplies;
              } else if (uVPAData::FCEq(w40.fcode, rt::lit("lfm")) && uVPAData::v.lplan != nullptr && w40.x == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][1] && w40.y == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][2]) {
                mkt = 0;
                if (cost.Tri != 0 && cost.Mol != 0) {
                  mkt = uAuxF::Min(rt::idiv(rt::nn(uVPAData::v.lplan)->T, cost.Tri), rt::idiv(rt::nn(uVPAData::v.lplan)->M, cost.Mol));
                }
                if (cost.Supplies != 0) {
                  mkt = uAuxF::Min(mkt, rt::idiv(rt::nn(uVPAData::v.lplan)->supplies, cost.Supplies));
                }
                if (cost.MC != 0) {
                  mkt = uAuxF::MinL(mkt, uVPAData::v.lplan->funds / cost.MC);
                }
                mkt = uAuxF::Min(mkt, rt::idiv(uVPAData::v.Hulls[w40.hull].cargo - (w40.TT + w40.TD + w40.TM + w40.TS + w40.TC + w40.T + w40.D + w40.M + w40.Sup + w40.colonists + w40.TFnum), cost.Tri + cost.Mol + cost.Supplies));
                if (mkt > 0) {
                  rt::nn(uVPAData::v.lplan)->T -= mkt * cost.Tri;
                  rt::nn(uVPAData::v.lplan)->M -= mkt * cost.Mol;
                  rt::nn(uVPAData::v.lplan)->supplies -= mkt * cost.Supplies;
                  uVPAData::v.lplan->funds -= mkt * cost.MC;
                  w40.credits += mkt * cost.MC;
                  w40.T += mkt * cost.Tri;
                  w40.M += mkt * cost.Mol;
                  w40.Sup += mkt * cost.Supplies;
                }
              }
              mkt = 0;
              if (((w40.mission == 9 && rt::in(uVPAData::c.Race[w40.owner], {{9,9}, {11,11}})) || uVPAData::FCEq(w40.fcode, rt::lit("lfm"))) || HullFound_ || m32 || uVPAData::c.Race[w40.owner] == 10) {      // 1.0.31: the Rebels need no order
                // handle ShipFighterCost, uses Standard 3-2-5
                if (cost.Tri != 0 && cost.Mol != 0) {
                  mkt = uAuxF::Min(rt::idiv(w40.T, cost.Tri), rt::idiv(w40.M, cost.Mol));
                }
                if (cost.Supplies != 0) {
                  mkt = uAuxF::Min(mkt, rt::idiv(w40.Sup, cost.Supplies));
                }
                if (cost.MC != 0) {
                  mkt = uAuxF::Min(mkt, rt::idiv(w40.credits, cost.MC));
                }
                if (mkt > 0) {
                  w40.T -= mkt * cost.Tri;
                  w40.M -= mkt * cost.Mol;
                  w40.Sup -= mkt * cost.Supplies;
                  w40.credits -= mkt * cost.MC;
                  w40.TFnum += mkt;
                }
              }
            }
          }
        }
      }
    }
    // 3a. 1.0.31, PHost mission 24: torpedoes, all from the planet
    if (uVPAData::v.lplan != nullptr) {
      for (i16 k24 = 1; k24 <= uVPAData::NUM_SHIPS; k24++) {
        uVPAData::SRec* t24 = TempShips[k24];
        if (t24 != nullptr && (*rt::nn(GoodShips))[k24] && t24->mission == uVPAData::c.ExtMissionsStartAt + 4 && t24->x == uVPAData::v.TTurn->data->xyplan[number][1] && t24->y == uVPAData::v.TTurn->data->xyplan[number][2]) {
          const i32 n = uVPAData::GatherBuild(*t24, uVPAData::v.lplan);
          uVPAData::v.lplan->T -= n;
          uVPAData::v.lplan->D -= n;
          uVPAData::v.lplan->M -= n;
          uVPAData::v.lplan->funds -= n * uVPAData::v.Torps[t24->Tl].cost;
          t24->TFnum += n;
        }
      }
    }
    struct Gathered { Bool old = uVPAData::GatherDone; ~Gathered() { uVPAData::GatherDone = old; } } gathered;     // for CalcMove below
    uVPAData::GatherDone = true;
    // 4. cargo dump and bdm or mission=25
    if (uVPAData::v.lplan != nullptr) {
      for (rt::Up f57(i, 1, uVPAData::NUM_SHIPS); f57.go; f57.next()) {
        if (TempShips[i] != nullptr && (*rt::nn(GoodShips))[i]) {
          {
            auto& w41 = (*rt::nn(TempShips[i]));
            // Cargo dump
            if (w41.x == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][1] && w41.y == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][2]) {
              if ((((w41.CN > 0 || w41.CT > 0) || w41.CD > 0) || w41.CM > 0) || w41.CS > 0) {
                if (w41.CPl == number) {
                  rt::nn(uVPAData::v.lplan)->N += w41.CN;
                  rt::nn(uVPAData::v.lplan)->T += w41.CT;
                  rt::nn(uVPAData::v.lplan)->D += w41.CD;
                  rt::nn(uVPAData::v.lplan)->M += w41.CM;
                  rt::nn(uVPAData::v.lplan)->supplies += w41.CS;
                  w41.CN = 0;
                  // dump cargo
                  w41.CT = 0;
                  w41.CD = 0;
                  w41.CM = 0;
                  w41.CS = 0;
                }
              }
              if (w41.CC > 0 && w41.CPl == number) {
                if (rt::nn(uVPAData::v.lplan)->owner == 0 || rt::nn(uVPAData::v.lplan)->owner == w41.owner) {
                  // 4.1.50: own planet - no ground combat
                  rt::nn(uVPAData::v.lplan)->owner = w41.owner;
                  rt::nn(uVPAData::v.lplan)->colonists += w41.CC;
                } else {
                  Rt = rt::trunc_(rt::fdiv((double)(w41.CC * uNuRules::GroundKill(w41.owner) - (i64)rt::nn(uVPAData::v.lplan)->colonists * uNuRules::GroundDef(rt::nn(uVPAData::v.lplan)->owner)), (double)uNuRules::GroundKill(w41.owner)));
                  if (Rt > 0) {
                    rt::nn(uVPAData::v.lplan)->colonists = Rt;
                    rt::nn(uVPAData::v.lplan)->owner = w41.owner;
                  } else if (Rt == 0) {
                    rt::nn(uVPAData::v.lplan)->colonists = 0;
                    rt::nn(uVPAData::v.lplan)->owner = 0;
                  } else {
                    rt::nn(uVPAData::v.lplan)->colonists += w41.CC;
                  }
                }
                w41.CC = 0;
              }
              // bdm code and mission 25
              Rt = 0;
              if (uVPAData::FCEq(w41.fcode, rt::lit("bdm")) || w41.mission == uVPAData::c.ExtMissionsStartAt + 5) {
                Rt = w41.credits;
              }
              if (w41.mission == uVPAData::c.ExtMissionsStartAt + 5 && w41.intr_ship > 0) {
                Rt = uAuxF::MinL(w41.credits, w41.intr_ship);
              }
              if (uVPAData::v.Addon.Unity && uVPAData::FCEq(w41.fcode, rt::lit("bdh"))) {
                Rt = w41.credits / 2;
              }
              if (uVPAData::v.Addon.Unity && uVPAData::FCPre(w41.fcode, 'b', 'd') && rt::in(w41.fcode[3], {{'1','1'}, {'2','2'}, {'3','3'}, {'4','4'}, {'5','5'}, {'6','6'}, {'7','7'}, {'8','8'}, {'9','9'}})) {
                Rt = uAuxF::Min((w41.fcode[3] - 48) * 100, w41.credits);
              }
              if (uVPAData::v.Addon.NU && rt::cmp(rt::sv(rt::upcases(rt::sv(rt::copy(rt::sv(w41.fcode), 1, 2)))), rt::lit("BD")) == 0 && rt::in(w41.fcode[3], {{'0','9'}, {'h','h'}, {'H','H'}, {'q','q'}, {'Q','Q'}}) && uNuGame::NuSetOn(rt::AStr(rt::lit("fcodesbdx")))) {
                // 4.1.78: planets.nu client bdxAmount
                switch (w41.fcode[3]) {
                case 'h': case 'H': {
                  Rt = w41.credits / 2;
                  break;
                }
                case 'q': case 'Q': {
                  Rt = w41.credits / 4;
                  break;
                }
                case '0': {
                  Rt = uAuxF::MinL(100, w41.credits);
                  break;
                }
                default: {
                  Rt = uAuxF::MinL((w41.fcode[3] - 48) * 10, w41.credits);
                  break;
                }
                }
              }
              rt::nn(uVPAData::v.lplan)->funds += Rt;
              w41.credits -= Rt;
            }
          }
        }
      }
    }
    // 4a. Tranfer Cargo
    // k := 0; No Output anymore...
    HullFound_ = false;
    // no Transfer
    for (rt::Up f58(i, 1, uVPAData::NUM_SHIPS); f58.go; f58.next()) {
      if (TempShips[i] != nullptr) {
        {
          auto& w42 = (*rt::nn(TempShips[i]));
          if ((*rt::nn(GoodShips))[i] && w42.TSh >= 1 && w42.TSh <= uVPAData::NUM_SHIPS && TempShips[w42.TSh] != nullptr) {
            if (((((w42.TN > 0 || w42.TT > 0) || w42.TD > 0) || w42.TM > 0) || w42.TS > 0) || w42.TC > 0) {
              if (w42.x == rt::nn(TempShips[w42.TSh])->x && w42.y == rt::nn(TempShips[w42.TSh])->y) {
                // inc(k,1);
                // OutTextXY(170,24+k*8,'TN: '+NStr0(TN)+' TT: '+NStr0(TT)+' TD: '+NStr0(TD)+
                // ' TM: '+NStr0(TM)+' TS: '+NStr0(TS)+' TC: '+NStr0(TC));
                if (w42.fuel == 0) {
                  // OutTextXY(5,24+k*8,'No Fuel, transit fails');
                  w42.TN = 0;
                  w42.TT = 0;
                  w42.TD = 0;
                  w42.TM = 0;
                  w42.TS = 0;
                  w42.TC = 0;
                } else if (uVPAData::ShipIsCloaking(rt::nn(TempShips[w42.TSh])->owner, rt::nn(TempShips[w42.TSh])->mission)) {
                  if (!uVPAData::c.VPAExtra) {
                    // VPAExtra off -> no transfer to cloaked
                    // OutTextXY(5,24+k*8,'No Transfer Dest Cloaked');
                    w42.fuel += w42.TN;
                    w42.T += w42.TT;
                    w42.D += w42.TD;
                    w42.M += w42.TM;
                    w42.Sup += w42.TS;
                    w42.colonists += w42.TC;
                  } else {
                    HullFound_ = true;
                  }
                } else if (w42.TT + w42.TD + w42.TM + w42.TS + w42.TC + w42.T + w42.D + w42.M + w42.Sup + w42.colonists + w42.TFnum > uVPAData::v.Hulls[w42.hull].cargo) {
                  if (!uVPAData::c.VPAExtra) {
                    // VPA Extra off -> with overload will be returned
                    // inc(k,1);
                    // OutTextXY(5,24+k*8,'Check VPA Feature, transit dropped');
                    w42.TN = 0;
                    w42.TT = 0;
                    w42.TD = 0;
                    w42.TM = 0;
                    w42.TS = 0;
                    w42.TC = 0;
                  } else {
                    HullFound_ = true;
                  }
                } else {
                  HullFound_ = true;
                }
                // Transfer
                if (HullFound_ && rt::nn(TempShips[w42.TSh])->hull < 1) {
                  // 4.1.80: hull not known - no limits, no cargo to add to
                  w42.TN = 0;
                  w42.TT = 0;
                  w42.TD = 0;
                  w42.TM = 0;
                  w42.TS = 0;
                  w42.TC = 0;
                  HullFound_ = false;
                }
                if (HullFound_) {
                  // inc(k,1);
                  // OutTextXY(5,24+k*8,'Transfer '+NStr(i)+' to '+NStr(Tsh));
                  // OutTextXY(170,24+k*8,'TN:     TT:     TD:     TM:     TS:     TC:    ');
                  Rt = uAuxF::Min(w42.TN, uVPAData::v.Hulls[rt::nn(TempShips[w42.TSh])->hull].fuel - rt::nn(TempShips[w42.TSh])->fuel);
                  rt::nn(TempShips[w42.TSh])->fuel += Rt;
                  w42.TN -= Rt;
                  w42.fuel += w42.TN;
                  w42.TN = 0;
                  // OutTextXY(170+4*8,24+k*8,NStr0(Rt));
                  Rt = uAuxF::Min(w42.TT, uVPAData::v.Hulls[rt::nn(TempShips[w42.TSh])->hull].cargo - rt::nn(TempShips[w42.TSh])->T - rt::nn(TempShips[w42.TSh])->D - rt::nn(TempShips[w42.TSh])->M - rt::nn(TempShips[w42.TSh])->Sup - rt::nn(TempShips[w42.TSh])->colonists - rt::nn(TempShips[w42.TSh])->TFnum);
                  rt::nn(TempShips[w42.TSh])->T += Rt;
                  w42.TT -= Rt;
                  w42.T += w42.TT;
                  w42.TT = 0;
                  // OutTextXY(170+12*8,24+k*8,NStr0(Rt));
                  Rt = uAuxF::Min(w42.TD, uVPAData::v.Hulls[rt::nn(TempShips[w42.TSh])->hull].cargo - rt::nn(TempShips[w42.TSh])->T - rt::nn(TempShips[w42.TSh])->D - rt::nn(TempShips[w42.TSh])->M - rt::nn(TempShips[w42.TSh])->Sup - rt::nn(TempShips[w42.TSh])->colonists - rt::nn(TempShips[w42.TSh])->TFnum);
                  rt::nn(TempShips[w42.TSh])->D += Rt;
                  w42.TD -= Rt;
                  w42.D += w42.TD;
                  w42.TD = 0;
                  // OutTextXY(170+20*8,24+k*8,NStr0(Rt));
                  Rt = uAuxF::Min(w42.TM, uVPAData::v.Hulls[rt::nn(TempShips[w42.TSh])->hull].cargo - rt::nn(TempShips[w42.TSh])->T - rt::nn(TempShips[w42.TSh])->D - rt::nn(TempShips[w42.TSh])->M - rt::nn(TempShips[w42.TSh])->Sup - rt::nn(TempShips[w42.TSh])->colonists - rt::nn(TempShips[w42.TSh])->TFnum);
                  rt::nn(TempShips[w42.TSh])->M += Rt;
                  w42.TM -= Rt;
                  w42.M += w42.TM;
                  w42.TM = 0;
                  // OutTextXY(170+28*8,24+k*8,NStr0(Rt));
                  Rt = uAuxF::Min(w42.TS, uVPAData::v.Hulls[rt::nn(TempShips[w42.TSh])->hull].cargo - rt::nn(TempShips[w42.TSh])->T - rt::nn(TempShips[w42.TSh])->D - rt::nn(TempShips[w42.TSh])->M - rt::nn(TempShips[w42.TSh])->Sup - rt::nn(TempShips[w42.TSh])->colonists - rt::nn(TempShips[w42.TSh])->TFnum);
                  rt::nn(TempShips[w42.TSh])->Sup += Rt;
                  w42.TS -= Rt;
                  w42.Sup += w42.TS;
                  w42.TS = 0;
                  // OutTextXY(170+36*8,24+k*8,NStr0(Rt));
                  Rt = uAuxF::Min(w42.TC, uVPAData::v.Hulls[rt::nn(TempShips[w42.TSh])->hull].cargo - rt::nn(TempShips[w42.TSh])->T - rt::nn(TempShips[w42.TSh])->D - rt::nn(TempShips[w42.TSh])->M - rt::nn(TempShips[w42.TSh])->Sup - rt::nn(TempShips[w42.TSh])->colonists - rt::nn(TempShips[w42.TSh])->TFnum);
                  rt::nn(TempShips[w42.TSh])->colonists += Rt;
                  w42.TC -= Rt;
                  w42.colonists += w42.TC;
                  w42.TC = 0;
                }
              }
            }
          }
        }
      }
    }
    // 4b. Transfercodes + Give Ship + 'bum'
    // 4c. PHOST - Training
    if (uVPAData::c.PHOST && uVPAData::v.lplan != nullptr) {
      for (rt::Up f59(i, 1, uVPAData::NUM_SHIPS); f59.go; f59.next()) {
        if (TempShips[i] != nullptr) {
          if ((*rt::nn(GoodShips))[i]) {
            {
              auto& w43 = (*rt::nn(TempShips[i]));
              if (w43.x == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][1] && w43.y == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][2]) {
                // on that Planet
                if (w43.mission == uVPAData::c.ExtMissionsStartAt + 18 && w43.fuel > 0 && uVPAData::FriendlyPlanet(w43, uVPAData::v.lplan)) {      // 1.0.31: also the same friendly code
                  Rd = uAuxF::Min(w43.intr_ship, rt::nn(uVPAData::v.lplan)->supplies);
                  // Use Supps for Training
                  rt::nn(uVPAData::v.lplan)->supplies -= Rd;
                  w43.warp = 0;
                }
              }
            }
          }
        }
      }
    }
    // 4d. Gather Mission
    if (uVPAData::v.lplan != nullptr) {
      for (rt::Up f60(i, 1, uVPAData::NUM_SHIPS); f60.go; f60.next()) {
        if (TempShips[i] != nullptr) {
          if ((*rt::nn(GoodShips))[i]) {
            {
              auto& w44 = (*rt::nn(TempShips[i]));
              if (w44.x == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][1] && w44.y == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][2]) {
                // on that Planet
                if ((w44.owner == rt::nn(uVPAData::v.lplan)->owner || rt::cmp(rt::sv(w44.fcode), rt::sv(rt::nn(uVPAData::v.lplan)->fcode)) == 0) || rt::nn(uVPAData::v.lplan)->owner == 0) {
                  switch (w44.mission) {
                  // fuel
                  case 11: {
                    Rd = uAuxF::Min(uVPAData::v.Hulls[w44.hull].fuel - w44.fuel, rt::nn(uVPAData::v.lplan)->N);
                    // fill cargo with
                    w44.fuel += Rd;
                    // up to max
                    rt::nn(uVPAData::v.lplan)->N -= Rd;
                    break;
                  }
                  // dura
                  case 12: {
                    Rd = uAuxF::Min(uVPAData::v.Hulls[w44.hull].cargo - w44.T - w44.D - w44.M - w44.Sup - w44.colonists - w44.TFnum, rt::nn(uVPAData::v.lplan)->D);
                    // fill cargo with
                    w44.D += Rd;
                    // up to max
                    rt::nn(uVPAData::v.lplan)->D -= Rd;
                    break;
                  }
                  // trit
                  case 13: {
                    Rd = uAuxF::Min(uVPAData::v.Hulls[w44.hull].cargo - w44.T - w44.D - w44.M - w44.Sup - w44.colonists - w44.TFnum, rt::nn(uVPAData::v.lplan)->T);
                    // fill cargo with
                    w44.T += Rd;
                    // up to max
                    rt::nn(uVPAData::v.lplan)->T -= Rd;
                    break;
                  }
                  // moly
                  case 14: {
                    Rd = uAuxF::Min(uVPAData::v.Hulls[w44.hull].cargo - w44.T - w44.D - w44.M - w44.Sup - w44.colonists - w44.TFnum, rt::nn(uVPAData::v.lplan)->M);
                    // fill cargo with
                    w44.M += Rd;
                    // up to max
                    rt::nn(uVPAData::v.lplan)->M -= Rd;
                    break;
                  }
                  // Sups
                  case 15: {
                    Rd = uAuxF::Min(uVPAData::v.Hulls[w44.hull].cargo - w44.T - w44.D - w44.M - w44.Sup - w44.colonists - w44.TFnum, rt::nn(uVPAData::v.lplan)->supplies);
                    // fill cargo with
                    w44.Sup += Rd;
                    // up to max
                    rt::nn(uVPAData::v.lplan)->supplies -= Rd;
                    break;
                  }
                  }
                }
              }
            }
          }
        }
      }
    }
    // 5. Alchemy & Rafinery
    for (rt::Up f61(i, 1, uVPAData::NUM_SHIPS); f61.go; f61.next()) {
      if (TempShips[i] != nullptr) {
        {
          auto& w45 = (*rt::nn(TempShips[i]));
          if ((*rt::nn(GoodShips))[i]) {
            // Alchemy
            if (uVPAData::NuExtraAlchemy(w45.fcode) && uVPAData::IsShipFunc((*rt::nn(TempShips[i])), uVPAData::hfAlchemy)) {
              // 4.1.78: planets.nu, 6 supplies -> 1 of each of the other two
              alch = w45.Sup / 6;
              w45.Sup -= (i64)alch * 6;
              if (rt::upcase(w45.fcode[3]) != 'T') {
                w45.T = (i64)w45.T + alch;
              }
              if (rt::upcase(w45.fcode[3]) != 'D') {
                w45.D = (i64)w45.D + alch;
              }
              if (rt::upcase(w45.fcode[3]) != 'M') {
                w45.M = (i64)w45.M + alch;
              }
            } else if (uVPAData::v.Addon.NU && uVPAData::IsShipFunc((*rt::nn(TempShips[i])), uVPAData::hfAlchemy)) {
              // 4.1.79: planets.nu client Alchemy: 9 supplies -> 3 minerals
              if (rt::cmp(rt::sv(rt::upcases(rt::sv(w45.fcode))), rt::lit("NAL")) != 0) {
                alch = w45.Sup / 9;
                w45.Sup -= (i64)alch * 9;
                if (rt::cmp(rt::sv(rt::upcases(rt::sv(w45.fcode))), rt::lit("ALT")) == 0) {
                  w45.T = w45.T + 3 * (i64)alch;
                } else if (rt::cmp(rt::sv(rt::upcases(rt::sv(w45.fcode))), rt::lit("ALD")) == 0) {
                  w45.D = w45.D + 3 * (i64)alch;
                } else if (rt::cmp(rt::sv(rt::upcases(rt::sv(w45.fcode))), rt::lit("ALM")) == 0) {
                  w45.M = w45.M + 3 * (i64)alch;
                } else {
                  w45.T = (i64)w45.T + alch;
                  w45.D = (i64)w45.D + alch;
                  w45.M = (i64)w45.M + alch;
                }
              }
            } else if (uVPAData::IsShipFunc((*rt::nn(TempShips[i])), uVPAData::hfAlchemy) && !uVPAData::FCEq(w45.fcode, rt::lit("NAL"))) {
              alch = w45.Sup / 3;
              alch_rest = w45.Sup % 3;
              w45.Sup = alch_rest;
              if (uVPAData::FCEq(w45.fcode, rt::lit("alt"))) {
                w45.T = (i64)w45.T + alch;
              } else if (uVPAData::FCEq(w45.fcode, rt::lit("ald"))) {
                w45.D = (i64)w45.D + alch;
              } else if (uVPAData::FCEq(w45.fcode, rt::lit("alm"))) {
                w45.M = (i64)w45.M + alch;
              } else if (uVPAData::v.Addon.Unity && uVPAData::FCEq(w45.fcode, rt::lit("ABT"))) {      // 1.0.31: else normal alchemy
                {
                  w45.D = w45.D + alch / 2 + alch % 2;
                  w45.M = w45.M + alch / 2;
                }
              } else if (uVPAData::v.Addon.Unity && uVPAData::FCEq(w45.fcode, rt::lit("ABD"))) {      // 1.0.31: else normal alchemy
                {
                  w45.T = w45.T + alch / 2 + alch % 2;
                  w45.M = w45.M + alch / 2;
                }
              } else if (uVPAData::v.Addon.Unity && uVPAData::FCEq(w45.fcode, rt::lit("ABM"))) {      // 1.0.31: else normal alchemy
                {
                  w45.T = w45.T + alch / 2 + alch % 2;
                  w45.D = w45.D + alch / 2;
                }
              } else if (uVPAData::c.PHOST && !uVPAData::v.Addon.NU && uVPAData::FCEq(w45.fcode, rt::lit("nat"))) {      // 1.0.31: other hosts: normal alchemy
                {
                  w45.D = w45.D + alch / 2 + alch % 2;
                  w45.M = w45.M + alch / 2;
                }
              } else if (uVPAData::c.PHOST && !uVPAData::v.Addon.NU && uVPAData::FCEq(w45.fcode, rt::lit("nad"))) {      // 1.0.31: other hosts: normal alchemy
                {
                  w45.T = w45.T + alch / 2 + alch % 2;
                  w45.M = w45.M + alch / 2;
                }
              } else if (uVPAData::c.PHOST && !uVPAData::v.Addon.NU && uVPAData::FCEq(w45.fcode, rt::lit("nam"))) {      // 1.0.31: other hosts: normal alchemy
                {
                  w45.T = w45.T + alch / 2 + alch % 2;
                  w45.D = w45.D + alch / 2;
                }
              } else {
                w45.T = w45.T + alch / 3 + uAuxF::IIF(alch % 3 > 0, 1, 0);
                w45.D = w45.D + alch / 3 + uAuxF::IIF(alch % 3 > 1, 1, 0);
                w45.M = w45.M + alch / 3;
              }
            }
            // Alchemy
            // Rafinery
            if (uVPAData::IsShipFunc((*rt::nn(TempShips[i])), uVPAData::hfRefinery) && !uVPAData::FCEq(w45.fcode, rt::lit("NAL")) && !(uVPAData::v.Addon.NU && rt::cmp(rt::sv(rt::upcases(rt::sv(w45.fcode))), rt::lit("NAL")) == 0)) {
              // 4.1.79
              alch = uAuxF::Min(w45.Sup, uAuxF::Min(w45.M + w45.D + w45.T, uVPAData::v.Hulls[w45.hull].fuel - w45.fuel));
              w45.Sup = (i64)w45.Sup - alch;
              w45.fuel = (i64)w45.fuel + alch;
              if (uVPAData::v.Addon.NU) {
                // 4.1.79: planets.nu takes Dur, Mol, then Tri
                k = uAuxF::MinL(alch, w45.D);
                w45.D -= k;
                alch -= k;
                k = uAuxF::MinL(alch, w45.M);
                w45.M -= k;
                alch -= k;
              }
              if (alch > w45.T) {
                alch -= w45.T;
                w45.T = 0;
              } else {
                w45.T = (i64)w45.T - alch;
                alch = 0;
              }
              if (alch > w45.D) {
                alch -= w45.D;
                w45.D = 0;
              } else {
                w45.D = (i64)w45.D - alch;
                alch = 0;
              }
              if (alch > w45.M) {
                alch -= w45.M;
                w45.M = 0;
              } else {
                w45.M = (i64)w45.M - alch;
                alch = 0;
              }
            }
            // Rafinery
            // AdvancedRafinery - THost Phost diff accorging to Donovan's info
            if (uVPAData::IsShipFunc((*rt::nn(TempShips[i])), uVPAData::hfAdvRefinery) && (!uVPAData::FCEq(w45.fcode, rt::lit("NAL")) || !uVPAData::c.PHOST) && !(uVPAData::v.Addon.NU && rt::cmp(rt::sv(rt::upcases(rt::sv(w45.fcode))), rt::lit("NAL")) == 0)) {
              // 4.1.79: NAL stops the Aries too
              alch = uAuxF::Min(w45.M + w45.D + w45.T, uVPAData::v.Hulls[w45.hull].fuel - w45.fuel);
              w45.fuel = (i64)w45.fuel + alch;
              if (uVPAData::v.Addon.NU) {
                // 4.1.79: planets.nu takes Dur, Mol, then Tri
                k = uAuxF::MinL(alch, w45.D);
                w45.D -= k;
                alch -= k;
                k = uAuxF::MinL(alch, w45.M);
                w45.M -= k;
                alch -= k;
              }
              if (alch > w45.T) {
                alch -= w45.T;
                w45.T = 0;
              } else {
                w45.T = (i64)w45.T - alch;
                alch = 0;
              }
              if (alch > w45.D) {
                alch -= w45.D;
                w45.D = 0;
              } else {
                w45.D = (i64)w45.D - alch;
                alch = 0;
              }
              if (alch > w45.M) {
                alch -= w45.M;
                w45.M = 0;
              } else {
                w45.M = (i64)w45.M - alch;
                alch = 0;
              }
            }
          }
        }
      }
    }
    // TODO: PHOST Decay - or use Minesim?
    if (!uBuilding::v.SimRun) {
      uBuilding::MineSim(-1, TempShipsPtr);
    }
    // -1 -> alle schiffe; 4.1.50 the simulation lays its own
    // {6. minefield laying}
    // for i:=1 to NUM_SHIPS do
    // if GoodShips^[i] then
    // with TempShips[i]^ do
    // if ((mission in [3,ExtMissionsStartAt+1,ExtMissionsStartAt+16])OR
    // ((Race[owner]=7)and(mission in [9,ExtMissionsStartAt+2,ExtMissionsStartAt+11,ExtMissionsStartAt+17])))AND
    // (launchers>0)and(fuel>0)and(TFnum>0) then
    // begin
    // k :=0;
    // if (mission in [3,9,ExtMissionsStartAt+11]) then
    // begin
    // k :=TFnum;
    // if (fcode='mdq') then k := TFnum div 4;
    // if (fcode='mdh') then k := TFnum div 2;
    // if (fcode[1]='m')AND(fcode[2]='d')AND
    // (fcode[3] in ['1','2','3','4','5','6','7','8','9' ]) then
    // k:=min( (ord(fcode[3])-ord('0'))*10, TFnum);
    // if (fcode='md0') then k := min(100,TFnum);
    // end;
    // if (mission in [ExtMissionsStartAt+1,ExtMissionsStartAt+2,ExtMissionsStartAt+16,ExtMissionsStartAt+17]) then
    // begin
    // if (intr_ship=0) then k := TFnum
    // else                  k := min(intr_ship,TFnum);
    // end;
    // dec(TFnum,k);
    // end;
    // 7a. base fix or recycle
    if (uVPAData::v.lplan != nullptr && uVPAData::v.lbase != nullptr) {
      if (rt::nn(uVPAData::v.lbase)->fOp != 0) {
        // base is fixing or recycling
        if (TempShips[rt::nn(uVPAData::v.lbase)->fShip] != nullptr && (*rt::nn(GoodShips))[rt::nn(uVPAData::v.lbase)->fShip]) {
          if (rt::nn(TempShips[rt::nn(uVPAData::v.lbase)->fShip])->x == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][1] && rt::nn(TempShips[rt::nn(uVPAData::v.lbase)->fShip])->y == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][2]) {
            // ship exist and is orbiting planet
            if (rt::nn(uVPAData::v.lbase)->fOp == 1) {
              rt::nn(TempShips[rt::nn(uVPAData::v.lbase)->fShip])->damage = 0;
            }
            // fix
            if (rt::nn(uVPAData::v.lbase)->fOp == 2) {
              // recycle
              // dump cargo
              rt::nn(uVPAData::v.lplan)->T += rt::nn(TempShips[rt::nn(uVPAData::v.lbase)->fShip])->T;
              rt::nn(uVPAData::v.lplan)->D += rt::nn(TempShips[rt::nn(uVPAData::v.lbase)->fShip])->D;
              rt::nn(uVPAData::v.lplan)->M += rt::nn(TempShips[rt::nn(uVPAData::v.lbase)->fShip])->M;
              rt::nn(uVPAData::v.lplan)->supplies += rt::nn(TempShips[rt::nn(uVPAData::v.lbase)->fShip])->Sup;
              rt::nn(uVPAData::v.lplan)->funds += rt::nn(TempShips[rt::nn(uVPAData::v.lbase)->fShip])->credits;
              rt::nn(uVPAData::v.lplan)->colonists += rt::nn(TempShips[rt::nn(uVPAData::v.lbase)->fShip])->colonists;
              // move equipment
              if (rt::nn(TempShips[rt::nn(uVPAData::v.lbase)->fShip])->weapons > 0) {
                rt::nn(uVPAData::v.lbase)->WW[rt::nn(TempShips[rt::nn(uVPAData::v.lbase)->fShip])->Wl] += rt::nn(TempShips[rt::nn(uVPAData::v.lbase)->fShip])->weapons;
              }
              if (rt::nn(TempShips[rt::nn(uVPAData::v.lbase)->fShip])->launchers > 0) {
                rt::nn(uVPAData::v.lbase)->LL[rt::nn(TempShips[rt::nn(uVPAData::v.lbase)->fShip])->Tl] += rt::nn(TempShips[rt::nn(uVPAData::v.lbase)->fShip])->launchers;
              }
              rt::nn(uVPAData::v.lbase)->EE[rt::nn(TempShips[rt::nn(uVPAData::v.lbase)->fShip])->El] += uVPAData::v.Hulls[rt::nn(TempShips[rt::nn(uVPAData::v.lbase)->fShip])->hull].engines;
              // recycle hull minerals
              rt::nn(uVPAData::v.lplan)->T += (i32)uVPAData::v.Hulls[rt::nn(TempShips[rt::nn(uVPAData::v.lbase)->fShip])->hull].T * uVPAData::c.RecycleRate / 100;
              rt::nn(uVPAData::v.lplan)->D += (i32)uVPAData::v.Hulls[rt::nn(TempShips[rt::nn(uVPAData::v.lbase)->fShip])->hull].D * uVPAData::c.RecycleRate / 100;
              rt::nn(uVPAData::v.lplan)->M += (i32)uVPAData::v.Hulls[rt::nn(TempShips[rt::nn(uVPAData::v.lbase)->fShip])->hull].M * uVPAData::c.RecycleRate / 100;
              // delete ship
              (*rt::nn(GoodShips))[rt::nn(uVPAData::v.lbase)->fShip] = false;
            }
          }
        }
      }
    }
    // 7. ship cloning
    if (uVPAData::v.lplan != nullptr && uVPAData::v.lbase != nullptr && (uBuilding::v.SimRun ? uBuilding::SimClone : !uVPAData::v.SimActive) && !uVPAData::CloneKept(number)) {
      // 4.1.50: no clone in the simulation; 1.0.18: its cost in the first turn
      for (rt::Up f62(i, 1, uVPAData::NUM_SHIPS); f62.go; f62.next()) {
        if (TempShips[i] != nullptr) {
          {
            auto& w46 = (*rt::nn(TempShips[i]));
            if ((*rt::nn(GoodShips))[i]) {
              if (w46.x == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][1] && w46.y == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][2] && !uVPAData::OwnShipDesign(rt::nn(uVPAData::v.lplan)->owner, w46.hull) && uVPAData::FCEq(w46.fcode, rt::lit("cln"))) {
                // check if cloning is possible
                Rt = 0;
                Rd = 0;
                Rm = 0;
                Rcash = 0;
                if (rt::nn(TempShips[i])->weapons > 0) {
                  Rt += rt::nn(TempShips[i])->weapons * uVPAData::v.Beams[rt::nn(TempShips[i])->Wl].T;
                  Rd += rt::nn(TempShips[i])->weapons * uVPAData::v.Beams[rt::nn(TempShips[i])->Wl].D;
                  Rm += rt::nn(TempShips[i])->weapons * uVPAData::v.Beams[rt::nn(TempShips[i])->Wl].M;
                  Rcash += rt::nn(TempShips[i])->weapons * uVPAData::v.Beams[rt::nn(TempShips[i])->Wl].cost;
                }
                if (rt::nn(TempShips[i])->launchers > 0) {
                  Rt += rt::nn(TempShips[i])->launchers * uVPAData::v.Torps[rt::nn(TempShips[i])->Tl].T;
                  Rd += rt::nn(TempShips[i])->launchers * uVPAData::v.Torps[rt::nn(TempShips[i])->Tl].D;
                  Rm += rt::nn(TempShips[i])->launchers * uVPAData::v.Torps[rt::nn(TempShips[i])->Tl].M;
                  Rcash += rt::nn(TempShips[i])->launchers * uVPAData::v.Torps[rt::nn(TempShips[i])->Tl].tcost;
                }
                // engines minerals
                Rt += uVPAData::v.Hulls[rt::nn(TempShips[i])->hull].engines * uVPAData::v.Engines[rt::nn(TempShips[i])->El].T;
                Rd += uVPAData::v.Hulls[rt::nn(TempShips[i])->hull].engines * uVPAData::v.Engines[rt::nn(TempShips[i])->El].D;
                Rm += uVPAData::v.Hulls[rt::nn(TempShips[i])->hull].engines * uVPAData::v.Engines[rt::nn(TempShips[i])->El].M;
                Rcash += uVPAData::v.Hulls[rt::nn(TempShips[i])->hull].engines * uVPAData::v.Engines[rt::nn(TempShips[i])->El].cost;
                // hull minerals
                Rt += uVPAData::v.Hulls[rt::nn(TempShips[i])->hull].T;
                Rd += uVPAData::v.Hulls[rt::nn(TempShips[i])->hull].D;
                Rm += uVPAData::v.Hulls[rt::nn(TempShips[i])->hull].M;
                Rcash += uVPAData::v.Hulls[rt::nn(TempShips[i])->hull].cost;
                CloneCost_ = (double)((float)uVPAData::c.CloneCost[rt::nn(uVPAData::v.lplan)->owner] / 100.0f);
                Rcash = rt::round_(CloneCost_ * (double)Rcash);
                // check tech levels
                if (uVPAData::v.Hulls[rt::nn(TempShips[i])->hull].tech <= rt::nn(uVPAData::v.lbase)->Hl && uVPAData::v.Engines[rt::nn(TempShips[i])->El].tech <= rt::nn(uVPAData::v.lbase)->El) {
                  if (uVPAData::v.Torps[rt::nn(TempShips[i])->Tl].tech <= rt::nn(uVPAData::v.lbase)->Tl || rt::nn(TempShips[i])->launchers == 0) {
                    if (uVPAData::v.Beams[rt::nn(TempShips[i])->Wl].tech <= rt::nn(uVPAData::v.lbase)->Wl || rt::nn(TempShips[i])->weapons == 0) {
                      {
                        auto& w47 = (*rt::nn(uVPAData::v.lplan));
                        if (w47.T >= Rt && w47.D >= Rd && w47.M >= Rm && w47.funds >= Rcash) {
                          // cloning
                          w47.T -= Rt;
                          w47.D -= Rd;
                          w47.M -= Rm;
                          w47.funds -= Rcash;
                          // only 1 ship can clone, the lowest id wins
                          break;
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    // 7aaa. Super Refit
    if (uVPAData::v.lplan != nullptr && uVPAData::v.lbase != nullptr) {
      // 4.1.56: a ship built at the same base takes its engines, beams and
      // tubes from the storage first; the super refit gets only the rest.
      // Given back after the refit, so that the building of the ship (and
      // the simulation's) still finds them.
      rE = 0;
      rW = 0;
      rL = 0;
      {
        auto& w48 = (*rt::nn(uVPAData::v.lbase));
        if (w48.cHl >= 1 && w48.cHl <= uVPAData::MAX_RH && uVPAData::v.RaceHull[w48.owner][w48.cHl] > 0) {
          // 4.1.74: was 20
          if (w48.cEl >= 1 && w48.cEl <= 9) {
            rE = uAuxF::Min(w48.EE[w48.cEl], uVPAData::v.Hulls[uVPAData::v.RaceHull[w48.owner][w48.cHl]].engines);
            w48.EE[w48.cEl] -= rE;
          }
          if (w48.cWl >= 1 && w48.cWl <= 10 && w48.cWn > 0) {
            rW = uAuxF::Min(w48.WW[w48.cWl], w48.cWn);
            w48.WW[w48.cWl] -= rW;
          }
          if (w48.cTl >= 1 && w48.cTl <= 11 && w48.cTn > 0) {
            rL = uAuxF::Min(w48.LL[w48.cTl], w48.cTn);
            w48.LL[w48.cTl] -= rL;
          }
        }
      }
      for (rt::Up f63(i, 1, uVPAData::NUM_SHIPS); f63.go; f63.next()) {
        if (TempShips[i] != nullptr) {
          {
            auto& w49 = (*rt::nn(TempShips[i]));
            if ((*rt::nn(GoodShips))[i]) {
              if (w49.x == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][1] && w49.y == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][2] && uVPAData::c.Race[uVPAData::RealShipOwner(i)] == 1 && w49.fuel > 0 && w49.mission == 9) {
                // Refit Conditions true
                if (w49.weapons > 0) {
                  rt::nn(uVPAData::v.lbase)->WW[w49.Wl] += w49.weapons;
                  w49.weapons = 0;
                }
                if (w49.launchers > 0) {
                  rt::nn(uVPAData::v.lbase)->LL[w49.Tl] += w49.launchers;
                  w49.launchers = 0;
                }
                rt::nn(uVPAData::v.lbase)->EE[w49.El] += uVPAData::v.Hulls[w49.hull].engines;
                for (rt::Down f64(k, 9, 1); f64.go; f64.next()) {
                  if (rt::nn(uVPAData::v.lbase)->EE[k] >= uVPAData::v.Hulls[w49.hull].engines) {
                    rt::nn(uVPAData::v.lbase)->EE[k] -= uVPAData::v.Hulls[w49.hull].engines;
                    if (w49.El != k) {
                      w49.El = k;
                      if (!uBuilding::v.SimRun) {
                        w49.name[20] = '!';
                      }
                    }
                    break;
                  }
                }
                for (rt::Down f65(k, 10, 1); f65.go; f65.next()) {
                  if (rt::nn(uVPAData::v.lbase)->WW[k] >= uVPAData::v.Hulls[w49.hull].weapons) {
                    rt::nn(uVPAData::v.lbase)->WW[k] -= uVPAData::v.Hulls[w49.hull].weapons;
                    if (w49.Wl != k) {
                      w49.Wl = k;
                      if (!uBuilding::v.SimRun) {
                        w49.name[20] = '!';
                      }
                    }
                    if (w49.weapons != uVPAData::v.Hulls[w49.hull].weapons) {
                      w49.weapons = uVPAData::v.Hulls[w49.hull].weapons;
                      if (!uBuilding::v.SimRun) {
                        w49.name[20] = '!';
                      }
                    }
                    break;
                  }
                }
                for (rt::Down f66(k, 11, 1); f66.go; f66.next()) {
                  // 4.1.68: 11 = Quantum (planets.nu)
                  if (rt::nn(uVPAData::v.lbase)->LL[k] >= uVPAData::v.Hulls[w49.hull].launchers) {
                    rt::nn(uVPAData::v.lbase)->LL[k] -= uVPAData::v.Hulls[w49.hull].launchers;
                    if (w49.Tl != k) {
                      w49.Tl = k;
                      if (!uBuilding::v.SimRun) {
                        w49.name[20] = '!';
                      }
                    }
                    if (w49.launchers != uVPAData::v.Hulls[w49.hull].launchers) {
                      w49.launchers = uVPAData::v.Hulls[w49.hull].launchers;
                      if (!uBuilding::v.SimRun) {
                        w49.name[20] = '!';
                      }
                    }
                    Rt = uAuxF::Min(rt::nn(uVPAData::v.lbase)->TT[k], uVPAData::v.Hulls[w49.hull].cargo - w49.T - w49.D - w49.M - w49.Sup - w49.TFnum - w49.colonists);
                    // 4.1.50: taken from the base
                    if (Rt > 0) {
                      w49.TFnum += Rt;
                      rt::nn(uVPAData::v.lbase)->TT[k] -= Rt;
                    }
                    break;
                  }
                }
              }
            }
          }
        }
      }
      {
        auto& w50 = (*rt::nn(uVPAData::v.lbase));
        // 4.1.56: the new ship's parts back
        if (rE > 0) {
          w50.EE[w50.cEl] += rE;
        }
        if (rW > 0) {
          w50.WW[w50.cWl] += rW;
        }
        if (rL > 0) {
          w50.LL[w50.cTl] += rL;
        }
      }
    }
    // 7aa. recalculate mass
    for (rt::Up f67(i, 1, uVPAData::NUM_SHIPS); f67.go; f67.next()) {
      if (TempShips[i] != nullptr) {
        {
          auto& w51 = (*rt::nn(TempShips[i]));
          if ((*rt::nn(GoodShips))[i]) {
            uVPAData::SetShipMass((*rt::nn(TempShips[i])));
          }
        }
      }
    }
    // 7aa. repair using supp
    for (rt::Up f68(i, 1, uVPAData::NUM_SHIPS); f68.go; f68.next()) {
      if (TempShips[i] != nullptr) {
        {
          auto& w52 = (*rt::nn(TempShips[i]));
          if ((*rt::nn(GoodShips))[i] && w52.damage != 0) {
            targetfighters = w52.damage;
            targetfighters = uAuxF::Min(targetfighters, w52.Sup / 5);
            w52.damage = w52.damage - targetfighters;
            w52.Sup = w52.Sup - targetfighters * 5;
          }
        }
      }
    }
    // { 7aa. torpedo building using 'mkt' code + Ext. Mis. =20
    // NO mission 24 actions  }
    // for i:=1 to NUM_SHIPS do
    // if (TempShips[i]<>nil) then
    // begin
    // with TempShips[i]^ do
    // begin
    // if GoodShips^[i] then
    // begin
    // if ((fcode='mkt')or(mission=ExtMissionsStartAt) )and(launchers>0)AND(fuel>0) then
    // begin
    // mkt := Min(T,D);
    // mkt := Min(mkt,M);
    // mkt := Min(mkt,credits div Torps[Tl].cost);
    // if (mkt>0) then
    // begin
    // dec(T,mkt);
    // dec(D,mkt);
    // dec(M,mkt);
    // dec(credits, mkt * Torps[Tl].cost);
    // inc(TFnum,mkt);
    // end;
    // end;
    // end;
    // end; {with TempShips[i]^ do}
    // end;
    // 7a. ship movement
    TowPhase();
    // 4.1.81: was: every known tow holds, lowest Id
    // 7a. normal, HYP
    for (rt::Up f69(i, 1, uVPAData::NUM_SHIPS); f69.go; f69.next()) {
      if (TempShips[i] != nullptr) {
        {
          auto& w53 = (*rt::nn(TempShips[i]));
          if ((*rt::nn(GoodShips))[i] && !(uBuilding::v.SimRun && uBuilding::v.SimInt[i] > 0 && (*rt::nn(TowedBy))[i] == 0)) {
            // 4.1.79
            if (!rt::in(uBuilding::v.TowRes[i], {{uBuilding::trHold,uBuilding::trFree}}) && ((*rt::nn(TowedBy))[i] == 0 || w53.warp == 0)) {
              if (uVPAData::v.Addon.NU && uBuilding::v.TowRes[i] == uBuilding::trFuel) {
                // client: the mass of the other ship still counts
                w53.tow_ship = uBuilding::v.TowTgt[i];
                uVPAData::CalcMove((*rt::nn(TempShips[i])), TempShips[uBuilding::v.TowTgt[i]], uAuxF::Yes);
                w53.tow_ship = 0;
              } else {
                uVPAData::CalcMove((*rt::nn(TempShips[i])), nullptr, uAuxF::Yes);
              }
            }
          }
        }
      }
    }
    if (uBuilding::v.SimRun) {
      SimIntercept();
    }
    // 4.1.79
    // 7a. Chunnel
    if (uVPAData::c.Chunnel && uVPAData::v.chuns) {
      for (rt::Up f70(i, 1, uVPAData::NUM_SHIPS); f70.go; f70.next()) {
        if (TempShips[i] != nullptr) {
          {
            auto& w54 = (*rt::nn(TempShips[i]));
            if ((*rt::nn(GoodShips))[i]) {
              if (uVPAData::IsShipFunc3((*rt::nn(TempShips[i])), uHullfunc::SPC_Chunneling, uHullfunc::SPC_ChunnelOthers, uAuxF::IIF(i == rt::nn(TempShips[i])->ship_id, uHullfunc::SPC_ChunnelSelf, -1)) && w54.mission != uVPAData::c.ExtMissionsStartAt + 18) {
                // ship can do chunnel
                if ((uNuRules::ChunnelStable(w54, w54.x, w54.y) || (w54.warp == 0 && _UnderTow(i) == 0)) && w54.fuel >= uVPAData::ChunnelMinFuel() && w54.damage < uVPAData::c.DamageLevelForChunnelFail) {
                  // ship can chunnel
                  xx = w54.x;
                  yy = w54.y;
                  rt::val(rt::sv(w54.fcode), fc, fa);
                  if (fa == 0 && fc > 0 && fc <= uVPAData::NUM_SHIPS) {
                    // we search for ship with this FC
                    fh1 = TempShips[fc];
                    if ((*rt::nn(GoodShips))[fc]) {
                      {
                        auto& w55 = (*rt::nn(fh1));
                        if (fh1 != nullptr && w55.when == uVPAData::v.turn && w55.warp == 0 && uVPAData::ChunnelOwnerOK(rt::nn(TempShips[i])->owner, w55.owner) && (w55.fuel > 0 || uVPAData::v.Addon.NU) && w55.damage < uVPAData::c.DamageLevelForChunnelFail && uVPAData::IsShipFunc3((*rt::nn(fh1)), uHullfunc::SPC_Chunneling, uHullfunc::SPC_ChunnelTarget, -1) && _UnderTow(fc) == 0 && uVPAData::ChunnelDistOK(uVPAData::Distance2Wrap(xx, yy, w55.x, w55.y), TempShips[i])) {
                          // Ship 'i' will be moved here x,y
                          // move chunnel ship
                          rt::nn(TempShips[i])->x = w55.x;
                          rt::nn(TempShips[i])->y = w55.y;
                          // Try all ships at position xx,yy
                          for (rt::Up f71(k, 1, uVPAData::NUM_SHIPS); f71.go; f71.next()) {
                            if (TempShips[k] != nullptr) {
                              {
                                auto& w56 = (*rt::nn(TempShips[k]));
                                if ((*rt::nn(GoodShips))[k] && !uNuRules::HiveStays(*TempShips[k]) && uVPAData::IsShipFunc3((*rt::nn(TempShips[i])), uHullfunc::SPC_Chunneling, uHullfunc::SPC_ChunnelOthers, -1)) {
                                  HullFound_ = ((w56.warp == 0 || uVPAData::ShipIsCloaking(w56.owner, w56.mission)) || w56.fuel == 0) || (uVPAData::c.PHOST && uVPAData::c.AllowAlliedChunneling);
                                  if (w56.x == xx && w56.y == yy && w56.warp == 0 && w56.when == uVPAData::v.turn && ((w56.owner == rt::nn(TempShips[i])->owner || rt::cmp(rt::sv(w56.fcode), rt::sv(rt::nn(TempShips[i])->fcode)) == 0) || HullFound_)) {
                                    // 4.1.50: with the chunneling ship
                                    // move this ship too
                                    rt::nn(TempShips[k])->x = rt::nn(TempShips[i])->x;
                                    rt::nn(TempShips[k])->y = rt::nn(TempShips[i])->y;
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    // 8. base Max Defence mission
    if (uVPAData::v.lplan != nullptr && uVPAData::v.lbase != nullptr) {
      if (rt::nn(uVPAData::v.lbase)->order == 2) {
        // base got Max Defence mission
        {
          auto& w57 = (*rt::nn(uVPAData::v.lplan));
          mkt = uAuxF::Min(w57.D, w57.funds / 10);
          mkt = uAuxF::Min(uVPAData::NuMaxBaseDef(uVPAData::PlanetIdOf(uVPAData::v.lplan), rt::nn(uVPAData::v.lbase)->owner) - rt::nn(uVPAData::v.lbase)->defense, mkt);
          if (mkt > 0) {
            w57.D -= mkt;
            w57.funds -= mkt * 10;
            rt::nn(uVPAData::v.lbase)->defense += mkt;
          }
        }
      }
    }
    // 8. ship unload; without OwnCargo the cargo of all own ships here is counted to the planet
    const Bool OwnCargo = uBuilding::v.SimRun || uBuilding::NextOwnCargo;
    i32 shipMC = 0, shipSup = 0;                           // 1.0.24: how much of the planet's total is on board of ships (VPA-Linux ac813f3)
    std::vector<bool> unloaded(uVPAData::NUM_SHIPS + 1, false);
    if (uVPAData::v.lplan != nullptr) {
      for (rt::Up f72(i, 1, uVPAData::NUM_SHIPS); f72.go; f72.next()) {
        if (TempShips[i] != nullptr) {
          {
            auto& w58 = (*rt::nn(TempShips[i]));
            if ((*rt::nn(GoodShips))[i]) {
              if (rt::nn(TempShips[i])->x == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][1] && rt::nn(TempShips[i])->y == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][2] && (rt::nn(uVPAData::v.lplan)->owner == rt::nn(TempShips[i])->owner || (uVPAData::v.lbase != nullptr && rt::nn(uVPAData::v.lbase)->order == 4)) && (!OwnCargo || (uVPAData::v.lbase != nullptr && rt::nn(uVPAData::v.lbase)->order == 4 && rt::nn(uVPAData::v.lplan)->owner == rt::nn(TempShips[i])->owner && rt::nn(TempShips[i])->weapons + rt::nn(TempShips[i])->launchers + rt::nn(TempShips[i])->bays == 0))) {
                {
                  auto& w59 = (*rt::nn(uVPAData::v.lplan));
                  // unload ships ??
                  if (!OwnCargo) {
                    w59.N += rt::nn(TempShips[i])->fuel;
                  }
                  w59.T += rt::nn(TempShips[i])->T;
                  w59.D += rt::nn(TempShips[i])->D;
                  w59.M += rt::nn(TempShips[i])->M;
                  w59.funds += rt::nn(TempShips[i])->credits;
                  w59.supplies += rt::nn(TempShips[i])->Sup;
                  shipMC += rt::nn(TempShips[i])->credits;
                  shipSup += rt::nn(TempShips[i])->Sup;
                  unloaded[i] = !OwnCargo;
                }
                if (OwnCargo) {
                  {
                    auto& w60 = (*rt::nn(TempShips[i]));
                    // 4.1.50: unloaded
                    w60.T = 0;
                    w60.D = 0;
                    w60.M = 0;
                    w60.credits = 0;
                    w60.Sup = 0;
                  }
                }
              }
            }
          }
        }
      }
    }
    // 1.0.21: planets.nu, mission 35: a Valiant Wind builds up to 3 fighters, each Red Wind there 2 more in its own hold
    // (minerals of the own planet as for the free fighters of a starbase)
    if (uVPAData::v.lplan != nullptr && uVPAData::v.Addon.NU && uVPAData::v.lplan->owner > 0 && uNuGame::NuSetOn(rt::AStr(rt::lit("fighterfactoryshipset")))) {
      uVPAData::PRec& pl = *uVPAData::v.lplan;
      Bool factory = uAuxF::No;
      for (int pass = 0; pass < 2; pass++) {
        for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
          uVPAData::SRec* h = TempShips[k];
          if (h == nullptr || !(*rt::nn(GoodShips))[k] || h->owner != pl.owner || h->hull < 1 || h->hull > uNuGame::NuMaxHull || h->x != rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][1] || h->y != rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][2]) {
            continue;
          }
          const i32 nu = uNuGame::v.NuHullId[h->hull];
          if (pass == 0 ? nu != 30 || h->mission != 35 || h->fuel <= 0 : nu != 47 || !factory) {
            continue;
          }
          factory = uAuxF::Yes;
          uVPAData::GetFreeFighterCost(pl.owner, cost);
          const i32 room = uVPAData::v.Hulls[h->hull].cargo - (h->TT + h->TD + h->TM + h->TS + h->TC + h->T + h->D + h->M + h->Sup + h->colonists + h->TFnum);
          i32 m = uAuxF::Max(0, uAuxF::Min(pass == 0 ? 3 : 2, room));
          if (cost.Tri > 0) {
            m = uAuxF::Min(m, uAuxF::Max(0, pl.T) / cost.Tri);
          }
          if (cost.Mol > 0) {
            m = uAuxF::Min(m, uAuxF::Max(0, pl.M) / cost.Mol);
          }
          pl.T -= m * cost.Tri;
          pl.M -= m * cost.Mol;
          h->TFnum += m;
        }
      }
    }
    // 1.0.22: Campaign: Send / Receive Megacredits, Energy Defense Field, Call to Hive
    if (uVPAData::v.lplan != nullptr && uNuRules::Game()) {
      if (!uBuilding::v.SimRun) {                          // the simulation does it for all bases together
        uVPAData::v.lplan->funds += uNuRules::MoneyMove(number, uVPAData::v.lplan->funds);
      }
      if (!uBuilding::v.SimRun && uVPAData::v.lbase != nullptr) {
        uNuRules::BaseLayStore(number, *uVPAData::v.lbase);
      }
      if (uNuRules::EdfOn(number)) {
        uVPAData::v.lplan->N = uAuxF::MaxL(0, uVPAData::v.lplan->N - 25);
      }
      if (uVPAData::v.lplan->owner == uVPAData::v.player % 20) {
        uVPAData::v.lplan->colonists -= uNuRules::HiveCall(number, uVPAData::v.lplan->colonists);
      }
    }
    // 8a. Free Fighters for starbases - MSGREAD Fixed Quapla
    if (uVPAData::v.lplan != nullptr && uVPAData::v.lbase != nullptr) {
      {
        auto& w61 = (*rt::nn(uVPAData::v.lplan));
        if (uNuRules::FreeFighters(w61.owner) != 0) {
          if (rt::nn(uVPAData::v.lbase)->fighters < uVPAData::NuMaxBaseFig(uVPAData::PlanetIdOf(uVPAData::v.lplan), w61.owner)) {
            uVPAData::GetFreeFighterCost(w61.owner, cost);
            targetfighters = uAuxF::Min(uVPAData::NuMaxBaseFig(uVPAData::PlanetIdOf(uVPAData::v.lplan), w61.owner) - rt::nn(uVPAData::v.lbase)->fighters, uNuRules::FreeFighters(w61.owner));
            if (cost.Tri > 0) {
              targetfighters = uAuxF::Min(targetfighters, rt::idiv(w61.T, cost.Tri));
            }
            if (cost.Dur > 0) {
              targetfighters = uAuxF::Min(targetfighters, rt::idiv(w61.D, cost.Dur));
            }
            if (cost.Mol > 0) {
              targetfighters = uAuxF::Min(targetfighters, rt::idiv(w61.M, cost.Mol));
            }
            if (cost.Supplies > 0) {
              targetfighters = uAuxF::Min(targetfighters, rt::idiv(w61.supplies, cost.Supplies));
            }
            if (cost.MC > 0) {
              targetfighters = uAuxF::Min(targetfighters, rt::idiv((i64)w61.supplies + w61.funds, cost.MC + cost.Supplies));
            }
            rt::nn(uVPAData::v.lbase)->fighters += targetfighters;
            w61.T -= cost.Tri * targetfighters;
            w61.D -= cost.Dur * targetfighters;
            w61.M -= cost.Mol * targetfighters;
            w61.supplies -= cost.Supplies * targetfighters;
            w61.funds -= cost.MC * targetfighters;
            if (w61.funds < 0) {
              w61.supplies += w61.funds;
              w61.funds = 0;
            }
          }
        }
      }
    }
    // 9. base 'dmp' FC
    if (uVPAData::v.lplan != nullptr && uVPAData::v.lbase != nullptr) {
      if (uVPAData::FCEq(rt::nn(uVPAData::v.lplan)->fcode, rt::lit("dmp"))) {
        Rt = 0;
        Rd = 0;
        Rm = 0;
        // recycle hulls
        {
          auto& w62 = (*rt::nn(uVPAData::v.lbase));
          for (rt::Up f73(i, 1, uVPAData::MAX_RH); f73.go; f73.next()) {
            // 4.1.74: was 20
            if (!uVPAData::v.Addon.NU && w62.HH[i] - uAuxF::IIF(w62.cHl == i, 1, 0) > 0) {      // 1.0.22: planets.nu keeps the hulls
              fc = w62.HH[i] - uAuxF::IIF(w62.cHl == i, 1, 0);
              Rt += fc * uVPAData::v.Hulls[uVPAData::v.RaceHull[w62.owner][i]].T;
              Rd += fc * uVPAData::v.Hulls[uVPAData::v.RaceHull[w62.owner][i]].D;
              Rm += fc * uVPAData::v.Hulls[uVPAData::v.RaceHull[w62.owner][i]].M;
              w62.HH[i] -= fc;
            }
          }
          // recycle hulls
          // recycle engines
          for (rt::Up f74(i, 1, 9); f74.go; f74.next()) {
            fc = w62.EE[i];
            if (w62.cEl == i) {
              fc -= uVPAData::v.Hulls[uVPAData::v.RaceHull[w62.owner][w62.cHl]].engines;
            }
            Rt += fc * uVPAData::v.Engines[i].T;
            Rd += fc * uVPAData::v.Engines[i].D;
            Rm += fc * uVPAData::v.Engines[i].M;
            w62.EE[i] -= fc;
          }
          // recycle engines
          // recycle beams
          for (rt::Up f75(i, 1, 10); f75.go; f75.next()) {
            fc = w62.WW[i];
            if (w62.cWl == i) {
              fc -= w62.cWn;
            }
            Rt += fc * uVPAData::v.Beams[i].T;
            Rd += fc * uVPAData::v.Beams[i].D;
            Rm += fc * uVPAData::v.Beams[i].M;
            w62.WW[i] -= fc;
          }
          // recycle engines
          // recycle lunchers
          for (rt::Up f76(i, 1, 11); f76.go; f76.next()) {
            // 4.1.0
            fc = w62.LL[i];
            if (w62.cTl == i) {
              fc -= w62.cTn;
            }
            Rt += fc * uVPAData::v.Torps[i].T;
            Rd += fc * uVPAData::v.Torps[i].D;
            Rm += fc * uVPAData::v.Torps[i].M;
            w62.LL[i] -= fc;
            if (uVPAData::v.Addon.NU && uNuGame::NuSetOn(rt::AStr(rt::lit("dumppartsdumpstorps"))) && w62.TT[i] > 0) {
              Rt += w62.TT[i];                                   // 1 kt of each mineral in a torpedo
              Rd += w62.TT[i];
              Rm += w62.TT[i];
              w62.TT[i] = 0;
            }
          }
        }
        // with ^lbase do
        // planets.nu gives back all of the minerals
        const i16 rr = uVPAData::v.Addon.NU ? 100 : uVPAData::c.RecycleRate;
        rt::nn(uVPAData::v.lplan)->T += (i64)Rt * rr / 100;
        rt::nn(uVPAData::v.lplan)->D += (i64)Rd * rr / 100;
        rt::nn(uVPAData::v.lplan)->M += (i64)Rm * rr / 100;
      }
    }
    // 11. recalculate mass
    for (rt::Up f77(i, 1, uVPAData::NUM_SHIPS); f77.go; f77.next()) {
      if (TempShips[i] != nullptr) {
        {
          auto& w63 = (*rt::nn(TempShips[i]));
          if ((*rt::nn(GoodShips))[i]) {
            uVPAData::SetShipMass((*rt::nn(TempShips[i])));
          }
        }
      }
    }
    // 11. repair using supp
    // FIXME: Trim Masses
    for (rt::Up f78(i, 1, uVPAData::NUM_SHIPS); f78.go; f78.next()) {
      if (TempShips[i] != nullptr) {
        {
          auto& w64 = (*rt::nn(TempShips[i]));
          if ((*rt::nn(GoodShips))[i] && w64.damage != 0) {
            targetfighters = w64.damage;
            targetfighters = uAuxF::Min(targetfighters, w64.Sup / 5);
            w64.damage = w64.damage - targetfighters;
            w64.Sup = w64.Sup - targetfighters * 5;
          }
        }
      }
    }
    // 11. torpedo building using 'mkt' code + Ext. Mis. =20
    for (rt::Up f79(i, 1, uVPAData::NUM_SHIPS); f79.go; f79.next()) {
      if (TempShips[i] != nullptr) {
        {
          auto& w65 = (*rt::nn(TempShips[i]));
          if ((*rt::nn(GoodShips))[i]) {
            if ((uVPAData::FCEq(w65.fcode, rt::lit("mkt")) || w65.mission == uVPAData::c.ExtMissionsStartAt) && w65.launchers > 0 && w65.fuel > 0) {
              mkt = uAuxF::Min(w65.T, w65.D);
              mkt = uAuxF::Min(mkt, w65.M);
              mkt = uAuxF::Min(mkt, rt::idiv(w65.credits, uVPAData::v.Torps[w65.Tl].cost));
              if (mkt > 0) {
                w65.T -= mkt;
                w65.D -= mkt;
                w65.M -= mkt;
                w65.credits -= mkt * uVPAData::v.Torps[w65.Tl].cost;
                w65.TFnum += mkt;
              }
            }
          }
        }
      }
    }
    // 12. colonize mission+Terraforming
    if (uVPAData::v.lplan != nullptr) {
      for (rt::Up f80(i, 1, uVPAData::NUM_SHIPS); f80.go; f80.next()) {
        if (TempShips[i] != nullptr && (*rt::nn(GoodShips))[i]) {
          if (rt::nn(TempShips[i])->x == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][1] && rt::nn(TempShips[i])->y == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][2]) {
            // Ship Over Panet
            if (rt::nn(TempShips[i])->mission == 6 && !(uBuilding::v.SimRun && rt::nn(uVPAData::v.lplan)->owner != 0 && rt::nn(uVPAData::v.lplan)->owner != rt::nn(TempShips[i])->owner)) {
              // colonize mission ship will colonize on planet
              {
                auto& w66 = (*rt::nn(uVPAData::v.lplan));
                if (uBuilding::v.SimRun && w66.owner == 0 && rt::nn(TempShips[i])->colonists > 0) {
                  w66.owner = rt::nn(TempShips[i])->owner;
                }
                // 4.1.50
                // dump cargo ?
                rt::nn(uVPAData::v.lplan)->T += rt::nn(TempShips[i])->T;
                rt::nn(uVPAData::v.lplan)->D += rt::nn(TempShips[i])->D;
                rt::nn(uVPAData::v.lplan)->M += rt::nn(TempShips[i])->M;
                rt::nn(uVPAData::v.lplan)->supplies += rt::nn(TempShips[i])->Sup;
                rt::nn(uVPAData::v.lplan)->funds += rt::nn(TempShips[i])->credits;
                rt::nn(uVPAData::v.lplan)->colonists += rt::nn(TempShips[i])->colonists;
                // recycle ship
                Rt = 0;
                Rd = 0;
                Rm = 0;
                if (rt::nn(TempShips[i])->weapons > 0) {
                  Rt += rt::nn(TempShips[i])->weapons * uVPAData::v.Beams[rt::nn(TempShips[i])->Wl].T;
                  Rd += rt::nn(TempShips[i])->weapons * uVPAData::v.Beams[rt::nn(TempShips[i])->Wl].D;
                  Rm += rt::nn(TempShips[i])->weapons * uVPAData::v.Beams[rt::nn(TempShips[i])->Wl].M;
                }
                if (rt::nn(TempShips[i])->launchers > 0) {
                  Rt += rt::nn(TempShips[i])->launchers * uVPAData::v.Torps[rt::nn(TempShips[i])->Tl].T;
                  Rd += rt::nn(TempShips[i])->launchers * uVPAData::v.Torps[rt::nn(TempShips[i])->Tl].D;
                  Rm += rt::nn(TempShips[i])->launchers * uVPAData::v.Torps[rt::nn(TempShips[i])->Tl].M;
                }
                // recycle engines minerals
                Rt += uVPAData::v.Hulls[rt::nn(TempShips[i])->hull].engines * uVPAData::v.Engines[rt::nn(TempShips[i])->El].T;
                Rd += uVPAData::v.Hulls[rt::nn(TempShips[i])->hull].engines * uVPAData::v.Engines[rt::nn(TempShips[i])->El].D;
                Rm += uVPAData::v.Hulls[rt::nn(TempShips[i])->hull].engines * uVPAData::v.Engines[rt::nn(TempShips[i])->El].M;
                // recycle hull minerals
                Rt += uVPAData::v.Hulls[rt::nn(TempShips[i])->hull].T;
                Rd += uVPAData::v.Hulls[rt::nn(TempShips[i])->hull].D;
                Rm += uVPAData::v.Hulls[rt::nn(TempShips[i])->hull].M;
                rt::nn(uVPAData::v.lplan)->T += (i64)Rt * uVPAData::c.RecycleRate / 100;
                rt::nn(uVPAData::v.lplan)->D += (i64)Rd * uVPAData::c.RecycleRate / 100;
                rt::nn(uVPAData::v.lplan)->M += (i64)Rm * uVPAData::c.RecycleRate / 100;
              }
              if ((uVPAData::IsShipFunc((*rt::nn(TempShips[i])), uVPAData::hfGloryDeviceH) || (uVPAData::IsShipFunc((*rt::nn(TempShips[i])), uVPAData::hfGloryDeviceL) && uVPAData::FCEq(rt::nn(TempShips[i])->fcode, rt::lit("pop")))) && !uVPAData::c.GloryDevice) {
                // Glory Device
                {
                  auto& w67 = (*rt::nn(uVPAData::v.lplan));
                  if (!(w67.owner == rt::nn(TempShips[i])->owner)) {
                    // Glory Device over foreign Planet -> Damage
                    w67.mines = uExtFeat::TRound((double)((float)w67.mines * 0.75f));
                    w67.factories = uExtFeat::TRound((double)((float)w67.factories * 0.75f));
                    if (!(uVPAData::NuR(w67.owner) == 2 || uVPAData::NuR(w67.owner) == 7)) {
                      w67.colonists = uExtFeat::TRound((double)w67.colonists * 0.6);
                    }
                    // Not for LIZ and CRYS
                    if (!((w67.Nrace == 2 || w67.Nrace == 3) || w67.Nrace == 9)) {
                      w67.natives = uExtFeat::TRound((double)w67.natives * 0.6);
                    }
                  }
                  if (w67.Nrace == 5) {
                    w67.supplies = (i64)w67.supplies + w67.natives;
                    w67.natives = 0;
                    w67.Nrace = 0;
                  }
                }
              }
            }
            // 12a. Terraforming: ships in orbit with fuel, no mission needed; climate = 100 - temperature
            // 1.0.22: was only for ships that land, and in the wrong direction
            if (rt::nn(TempShips[i])->fuel > 0) {
              auto& cl = rt::nn(uVPAData::v.lplan)->climate;
              if (cl > 0 && uVPAData::IsShipFunc((*rt::nn(TempShips[i])), uVPAData::hfHeat100)) {
                cl -= 1;
              }
              if (cl > 50 && uVPAData::IsShipFunc((*rt::nn(TempShips[i])), uVPAData::hfHeat50)) {
                cl -= 1;
              }
              if (cl >= 0 && cl < 50 && uVPAData::IsShipFunc((*rt::nn(TempShips[i])), uVPAData::hfCool50)) {
                cl += 1;
              }
            }
          }
        }
      }
    }
    // 1.0.22: Sunburst (Campaign)
    if (uVPAData::v.lplan != nullptr && uVPAData::v.lplan->climate >= 0) {
      uVPAData::v.lplan->climate = uAuxF::Max(0, uVPAData::v.lplan->climate - uNuRules::SunHeat(number));
    }
    // planetary production
    // 13. structure decay
    if (uVPAData::v.lplan != nullptr) {
      uExtFeat::ReCalcDecay(uVPAData::v.lplan, uVPAData::v.lplan);
    }
    {
      auto& w68 = (*rt::nn(uVPAData::v.lplan));
      // 13a. Pillage
      if (uVPAData::v.lplan != nullptr && !uBuilding::v.SimRun) {
        // 4.1.50: not in the simulation
        k = 0;
        // No Pillage
        for (rt::Up f81(i, 1, uVPAData::NUM_SHIPS); f81.go; f81.next()) {
          if (TempShips[i] != nullptr && (*rt::nn(GoodShips))[i]) {
            if (rt::nn(TempShips[i])->x == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][1] && rt::nn(TempShips[i])->y == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][2]) {
              // Over Planet?
              if (rt::in(rt::nn(TempShips[i])->mission, {{9,9}, {uVPAData::c.ExtMissionsStartAt + 11,uVPAData::c.ExtMissionsStartAt + 11}}) && rt::nn(TempShips[i])->weapons > 0 && rt::nn(TempShips[i])->fuel > 0) {
                if (uVPAData::c.Race[uVPAData::RealShipOwner(i)] == 4 && w68.colonists > 0) {
                  // Klingon Pillage Ship Over populated planet
                  // before('after ID: ',i,'$: ',funds,'S: ',supplies);
                  const double more = TempShips[i]->owner == uVPAData::v.player % 20 && uNuRules::Adv(35) ? 2.5 : 1.0;
                  w68.funds = w68.funds + rt::trunc_((double)((i64)w68.natives + w68.colonists) / 100.0 * more);
                  // Inc Planet funds+sup
                  w68.supplies = w68.supplies + rt::trunc_((double)((i64)w68.natives + w68.colonists) / 100.0 * more);
                  // writeln('after ID: ',i,'$: ',funds,'S: ',supplies);
                  // Done later in Population Growth
                  w68.natives = w68.natives - rt::trunc_((double)w68.natives * 0.2 + 120.9);
                  w68.colonists = w68.colonists - rt::trunc_((double)w68.colonists * 0.2 + 20.9);
                  if (w68.natives < 0) {
                    w68.natives = 0;
                    w68.Nrace = 0;
                  }
                  if (w68.colonists < 0) {
                    w68.colonists = 0;
                  }
                  w68.Cstat = w68.Cstat - 10;
                  w68.Nstat = w68.Nstat - 10;
                  k = 1;
                  // Pillage done
                  break;
                }
              }
            }
          }
        }
        if (k == 1) {
          // Lowest ID Klingon-Ship gets first; 1.0.24: only what lies on the planet, not the cargo of the ships counted to it
          i32 plMC = uAuxF::MaxL(0, (i64)w68.funds - shipMC), plSup = uAuxF::MaxL(0, (i64)w68.supplies - shipSup);
          for (rt::Up f82(i, 1, uVPAData::NUM_SHIPS); f82.go; f82.next()) {
            if (TempShips[i] != nullptr && (*rt::nn(GoodShips))[i]) {
              if (rt::nn(TempShips[i])->x == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][1] && rt::nn(TempShips[i])->y == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][2] && uVPAData::c.Race[uVPAData::RealShipOwner(i)] == 4) {
                auto& w69 = (*rt::nn(TempShips[i]));
                // supplies until the hold is full, the rest is sold
                RSup = uAuxF::MaxL(0, uAuxF::MinL((i64)uVPAData::v.Hulls[w69.hull].cargo - w69.T - w69.D - w69.M - w69.Sup - w69.colonists - w69.TFnum, plSup));
                w69.Sup += RSup;
                plSup -= RSup;
                plMC += plSup;
                w68.funds += plSup;
                w68.supplies -= plSup;
                plSup = 0;
                // money, up to 10000 on a ship
                Rcash = uAuxF::MaxL(0, uAuxF::MinL((i64)10000 - w69.credits, plMC));
                w69.credits += Rcash;
                plMC -= Rcash;
                if (!unloaded[i]) {                        // its cargo is not in the planet's total
                  w68.supplies -= RSup;
                  w68.funds -= Rcash;
                }
              }
            }
          }
        }
        // 13b.  RGA only Happy Change
        for (rt::Up f83(i, 1, uVPAData::NUM_SHIPS); f83.go; f83.next()) {
          if (TempShips[i] != nullptr && (*rt::nn(GoodShips))[i]) {
            if (rt::nn(TempShips[i])->x == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][1] && rt::nn(TempShips[i])->y == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][2]) {
              // Over Planet?
              if (rt::in(rt::nn(TempShips[i])->mission, {{9,9}, {uVPAData::c.ExtMissionsStartAt + 11,uVPAData::c.ExtMissionsStartAt + 11}}) && rt::nn(TempShips[i])->weapons > 0 && rt::nn(TempShips[i])->fuel > 0) {
                if (uVPAData::c.Race[uVPAData::RealShipOwner(i)] == 10) {
                  // Rebel RGA Ship Over Planet
                  w68.funds = rt::trunc_(0.7 * (double)w68.funds);
                  w68.supplies = rt::trunc_(0.6 * (double)w68.supplies);
                  // colonists := trunc (0.8 * colonists); Done later in Population Growth
                  w68.mines = rt::trunc_(0.4 * (double)w68.mines);
                  w68.factories = rt::trunc_(0.7 * (double)w68.factories);
                  w68.defense = rt::trunc_(0.8 * (double)w68.defense);
                  w68.Cstat = w68.Cstat - 60;
                  w68.Nstat = uAuxF::Min(w68.Nstat + (uVPAData::c.PHOST && !uVPAData::v.Addon.NU ? 40 : 30), 100);   // 1.0.24: PHost 40
                  break;
                }
              }
            }
          }
        }
      }
      // 14. happiness
      // 15. produce supplies
      // 16. produce taxes
      // 17. population growth+Overpop+Amorph+Riots+Civil war
      if (uVPAData::v.lplan != nullptr) {
        // 1.0.20: educator ships, before the taxes
        uVPAData::NatEduForecast = 0;
        if (uVPAData::v.Addon.NU && uNuGame::v.NuEduHull) {
          for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
            const uVPAData::SRec* h = TempShips[k];
            if (h != nullptr && (*rt::nn(GoodShips))[k] && h->fuel > 0 && uVPAData::IsEducator(*h) && h->x == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][1] && h->y == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][2]) {
              ++uVPAData::NatEduForecast;
            }
          }
        }
        uExtFeat::c.CGPlanId = number;
        uExtFeat::ReCalcPlanet(uVPAData::v.lplan, uVPAData::v.lplan);
        uExtFeat::c.CGPlanId = 0;
        if (w68.Nrace > 0 && w68.Ngovt > 0) {
          uBuilding::NextPct = uVPAData::NatPctNext(number, w68.Ngovt);
          w68.Ngovt = uAuxF::Max(w68.Ngovt, uBuilding::NextPct / 20);
        }
        uVPAData::NatEduForecast = -1;
      }
      // 4.1.80
      // 18. Produce Mines
      if (uVPAData::v.lplan != nullptr) {
        if (w68.colonists > 0) {
          // 4.1.48: what is mined leaves the core
          if (w68.Nc > 0) {
            Rt = uAuxF::MinL(w68.Nc, uVPAData::MiningRate(uVPAData::v.lplan, w68.Nc, w68.Nm, nullptr));
            w68.N += Rt;
            w68.Nc -= Rt;
          }
          if (w68.Tc > 0) {
            Rt = uAuxF::MinL(w68.Tc, uVPAData::MiningRate(uVPAData::v.lplan, w68.Tc, w68.Tm, nullptr));
            w68.T += Rt;
            w68.Tc -= Rt;
          }
          if (w68.Dc > 0) {
            Rt = uAuxF::MinL(w68.Dc, uVPAData::MiningRate(uVPAData::v.lplan, w68.Dc, w68.Dm, nullptr));
            w68.D += Rt;
            w68.Dc -= Rt;
          }
          if (w68.Mc > 0) {
            Rt = uAuxF::MinL(w68.Mc, uVPAData::MiningRate(uVPAData::v.lplan, w68.Mc, w68.Mm, nullptr));
            w68.M += Rt;
            w68.Mc -= Rt;
          }
        }
      }
    }
    rt::freemem((void*)GoodShips);
    rt::freemem((void*)TowedBy);
  }
};
void RunHost(u16 number, uBuilding::shipTable* TempShipsPtr) {
  RunHost_F f_{number, TempShipsPtr};
  f_.run();
}

void PretendHost() {
  uBuilding::shipTable* Ships;
  uVPAData::PRec TempPlanet;
  uVPAData::BRec TempBase;
  uVPAData::PRec* templplan;
  uVPAData::BRec* templbase;
  i16 templtype;
  i16 i;
  i16 templock;
  i16 tempturn;
  i16 tempCloneID;
  i16 tempplayer;
  rt::Arr<u8,0,3> tempbldN;
  Bool tempShowUpgradeCosts;
  Bool tempSWPlan;
  u16 number;
  uVPAData::SRec* h1;
  Bool tempAltB;
  if (((uVPAData::v.turn != uVPAData::c.today || uVPAData::c.ltype != uVPAData::LockP) || uVPAData::v.lplan == nullptr) || uVPAData::v.lbase == nullptr) {
    return;
  }
  number = uVPAData::c.lock & uVPAData::LockLo;
  if (number == 0 || number > uVPAData::NUM_PLANETS) {
    return;
  }
  tempbldN[uBuilding::bldH] = uBuilding::pc.bldN[uBuilding::bldH];
  tempbldN[uBuilding::bldE] = uBuilding::pc.bldN[uBuilding::bldE];
  tempbldN[uBuilding::bldW] = uBuilding::pc.bldN[uBuilding::bldW];
  tempbldN[uBuilding::bldT] = uBuilding::pc.bldN[uBuilding::bldT];
  // store values
  templtype = uVPAData::c.ltype;
  templock = uVPAData::c.lock;
  tempturn = uVPAData::v.turn;
  tempplayer = uVPAData::v.player;
  tempCloneID = uVPAData::v.cloneID;
  templplan = uVPAData::v.lplan;
  templbase = uVPAData::v.lbase;
  tempShowUpgradeCosts = uBuilding::pc.ShowUpgradeCosts;
  tempSWPlan = uVPAData::c.SWPlan;
  // make proxy planet
  uVPAData::c.ltype = uVPAData::LockP;
  uVPAData::v.turn = uVPAData::c.today + 1;
  uVPAData::v.cloneID = 0;
  // no cloning
  uVPAData::v.player = uVPAData::v.player + 20;
  // make read only mode, Changed by Quapla: was := 20
  // copy current planet
  TempPlanet = (*rt::nn(uVPAData::v.lplan));
  TempBase = (*rt::nn(uVPAData::v.lbase));
  uVPAData::v.lplan = &TempPlanet;
  uVPAData::v.lbase = &TempBase;
  // alocate and copy all ships
  uVPAData::CheckMem((int)sizeof(uBuilding::shipTable));
  rt::getmem(Ships, (int)sizeof(uBuilding::shipTable));
  for (rt::Up f84(i, 1, uVPAData::NUM_SHIPS); f84.go; f84.next()) {
    h1 = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
    if (h1 != nullptr) {
      rt::new_((*rt::nn(Ships))[i]);
      (*rt::nn((*rt::nn(Ships))[i])) = (*rt::nn(h1));
      if (rt::nn((*rt::nn(Ships))[i])->owner == uVPAData::v.player && rt::nn((*rt::nn(Ships))[i])->mission >= 900) {
        // 4.0.27: the real mission; the megacredits are off the ship already
        rt::nn((*rt::nn(Ships))[i])->mission -= 900;
        rt::nn((*rt::nn(Ships))[i])->tow_ship = 0;
      }
      if (rt::nn((*rt::nn(Ships))[i])->when == uVPAData::c.today) {
        rt::nn((*rt::nn(Ships))[i])->when = uVPAData::c.today + 1;
      }
    } else {
      (*rt::nn(Ships))[i] = nullptr;
    }
  }
  uBuilding::RunHost(number, Ships);
  // proxy build
  uVPAData::c.SWPlan = uAuxF::No;
  tempAltB = uBuilding::pv.AltBView;
  uBuilding::pv.AltBView = uAuxF::No;
  // 4.1.74: "n" shows the own hulls of the next turn, not the Alt-B view
  // ***********************
  uBuilding::BaseBuild();
  // ***********************
  uBuilding::pv.AltBView = tempAltB;
  uVPAData::c.SWPlan = tempSWPlan;
  // dealocate ships
  for (rt::Up f85(i, 1, uVPAData::NUM_SHIPS); f85.go; f85.next()) {
    if ((*rt::nn(Ships))[i] != nullptr) {
      rt::freemem((void*)(*rt::nn(Ships))[i]);
    }
  }
  rt::freemem((void*)Ships);
  // restore old values
  uVPAData::c.ltype = templtype;
  uVPAData::c.lock = templock;
  uVPAData::v.turn = tempturn;
  uVPAData::v.player = tempplayer;
  uVPAData::v.cloneID = tempCloneID;
  uVPAData::v.lplan = templplan;
  uVPAData::v.lbase = templbase;
  uBuilding::pc.ShowUpgradeCosts = tempShowUpgradeCosts;
  uBuilding::pc.bldN[uBuilding::bldH] = tempbldN[uBuilding::bldH];
  uBuilding::pc.bldN[uBuilding::bldE] = tempbldN[uBuilding::bldE];
  uBuilding::pc.bldN[uBuilding::bldW] = tempbldN[uBuilding::bldW];
  uBuilding::pc.bldN[uBuilding::bldT] = tempbldN[uBuilding::bldT];
}

void showPlanetorNot(i16 xx, i16 yy, i16 x, i16 y, i16 turn_) {
  i16 i;
  i16 p;
  rt::PStr<20> s;
  uptcgraph::SetColor(uptcgraph::White);
  p = uVPAData::PSearchXY(x, y);
  rt::sassign(s, rt::sv(uVPAData::Location(x, y)));
  uptcgraph::OutTextXY(xx, yy + 8, rt::PStr<255>(rt::sv(s)));
  if (p != 0) {
    uptcgraph::OutTextXY(xx, yy, rt::cat(rt::lit("Planet "), rt::sv(uStrF::NStr0(p))));
  } else if (s[1] == 0xF7) {
    uptcgraph::OutTextXY(xx, yy, rt::PStr<255>(rt::lit("Gravity well")));
  } else {
    uptcgraph::OutTextXY(xx, yy, rt::PStr<255>(rt::lit("Deep Space")));
  }
  uptcgraph::SetColor(uptcgraph::LightGray);
  if (turn_ == uVPAData::c.today + 1) {
    uptcgraph::OutTextXY(xx, yy + 16, rt::PStr<255>(rt::lit("(next turn)")));
  } else if (turn_ == uVPAData::c.today) {
    uptcgraph::OutTextXY(xx, yy + 16, rt::PStr<255>(rt::lit("(now)")));
  } else {
    uptcgraph::OutTextXY(xx, yy + 16, rt::cat(rt::lit("Turn : "), rt::sv(uStrF::NStr0(turn_))));
  }
}

struct NextShip { std::string id, name; u8 col; bool operator==(const NextShip&) const = default; };
static std::vector<NextShip> NextShips;                 // of the next turn at this place, from ShowShips
static void NextLine(const std::vector<NextShip>& a);

// layer F: the ships that will be here, below on the map.  The line covers only its own text; an old one goes with a
// new drawing of the map
void ShowForecast() {
  static std::vector<NextShip> shown;
  static u32 map = 0;
  NextShips.clear();
  uBuilding::PretendHostAnywhere(true, 0);
  if (map != uVPA2::MapSerial) {
    shown.clear();                                      // the map was drawn since
  }
  if (NextShips != shown) {
    if (!shown.empty()) {
      uVPA2::DrawMap(uAuxF::Yes);
    }
    NextLine(NextShips);
    shown = NextShips;
  }
  map = uVPA2::MapSerial;
}

void ShowPlanetNextTurn() {
  uBuilding::PretendHostAnywhere(false, 0);
}

// the ship after the next host run (ship screen); what = a word for the head of the column; No = not known
static uVPAData::SRec* ShipOut = nullptr;
static const char* ShipWord = "";
Bool ShipNext(i16 id, uVPAData::SRec& out, const char*& what) {
  const uVPAData::SRec* h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[id];
  if (h == nullptr || uVPAData::v.turn != uVPAData::c.today || h->when != uVPAData::c.today) {
    return uAuxF::No;
  }
  out = *h;
  ShipOut = &out;
  ShipWord = "F'cast";
  NextOwnCargo = uAuxF::Yes;
  PretendHostAnywhere(true, id);
  NextOwnCargo = uAuxF::No;
  ShipOut = nullptr;
  what = ShipWord;
  return uAuxF::Yes;
}


// the planet lplan after the next host run (planet screen); No = not known
static uVPAData::PRec* NextOut = nullptr;
static uVPAData::BRec* NextBaseOut = nullptr;
Bool PlanetNext(uVPAData::PRec& out, uVPAData::BRec* base) {
  const uVPAData::PRec* p = uVPAData::v.lplan;
  if (p == nullptr || uVPAData::c.ltype != uVPAData::LockP || uVPAData::v.turn != uVPAData::c.today || p->when != uVPAData::c.today) {
    return uAuxF::No;
  }
  if ((p->owner != uVPAData::v.player && p->owner != 0) || (p->N | p->T | p->D | p->M) < 0) {
    return uAuxF::No;
  }
  // without colonists the scan does not tell all: supplies, money and the like are not known (see KnownAsNone)
  if (p->owner == uVPAData::v.player && ((p->Nc | p->Tc | p->Dc | p->Mc) < 0 || p->supplies < 0 || p->funds < 0 || p->colonists < 0)) {
    return uAuxF::No;
  }
  NextOut = &out;
  NextBaseOut = base;
  PretendHostAnywhere(false, 0);
  NextOut = nullptr;
  NextBaseOut = nullptr;
  return uAuxF::Yes;
}

// 1.0.19: what is not known of a planet without colonists counts as nothing
static void KnownAsNone(uVPAData::PRec& p) {
  auto z = [](auto& a) {
    if (a < 0) {
      a = 0;
    }
  };
  z(p.Nc); z(p.Tc); z(p.Dc); z(p.Mc); z(p.Nm); z(p.Tm); z(p.Dm); z(p.Mm);
  z(p.supplies); z(p.funds); z(p.colonists); z(p.mines); z(p.factories); z(p.defense); z(p.natives);
}

void PretendHostAnywhere(Bool showF_, i16 ShpNum) {
  uBuilding::shipTable* Ships;
  uVPAData::PRec TempPlanet;
  uVPAData::BRec TempBase;
  uVPAData::PRec* templplan;
  uVPAData::BRec* templbase = uVPAData::v.lbase;
  i16 templtype;
  i16 i;
  i16 templock;
  i16 tempturn;
  i16 tempCloneID;
  i16 tempplayer;
  rt::Arr<u8,0,3> tempbldN;
  Bool tempShowUpgradeCosts;
  Bool tempSWPlan;
  Bool forceBase;
  Bool forcePlanet;
  u16 number;
  uVPAData::SRec* h1;
  i16 x_;
  i16 y_;
  i32 N_;
  i32 T_;
  i32 D_;
  i32 M_;
  i32 supplies;
  i32 funds;
  i32 colonists_;
  i32 natives;
  i16 Cstat;
  i16 Nstat;
  i16 Nrace;
  rt::Arr<i16,0,12> tr;
  rt::PStr<255> s;
  uVPAData::CheckMem((int)sizeof(uBuilding::shipTable));
  rt::getmem(Ships, (int)sizeof(uBuilding::shipTable));
  // store values
  tempbldN[uBuilding::bldH] = uBuilding::pc.bldN[uBuilding::bldH];
  tempbldN[uBuilding::bldE] = uBuilding::pc.bldN[uBuilding::bldE];
  tempbldN[uBuilding::bldW] = uBuilding::pc.bldN[uBuilding::bldW];
  tempbldN[uBuilding::bldT] = uBuilding::pc.bldN[uBuilding::bldT];
  templtype = uVPAData::c.ltype;
  tempturn = uVPAData::v.turn;
  tempplayer = uVPAData::v.player;
  tempCloneID = uVPAData::v.cloneID;
  templplan = uVPAData::v.lplan;
  tempShowUpgradeCosts = uBuilding::pc.ShowUpgradeCosts;
  tempSWPlan = uVPAData::c.SWPlan;
  // FIXME check mine laying/scooping done in RunHost
  if (uVPAData::v.turn != uVPAData::c.today) {
    return;
  }
  forceBase = false;
  forcePlanet = false;
  x_ = uScreen::v.mmx;
  y_ = uScreen::v.mmy;
  // 4.0a23: the forecast for a ship is made where the ship is
  if (ShpNum > 0 && ShpNum <= uVPAData::NUM_SHIPS) {
    if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[ShpNum] != nullptr) {
      x_ = rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[ShpNum])->x;
      y_ = rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[ShpNum])->y;
    }
  }
  templock = uVPAData::c.lock;
  uVPAData::v.turn = uVPAData::c.today + 1;
  // CloneID   := 0;            cloning allowed
  // player    := player+20;
  // make read only mode. no need just show
  // copy current planet
  if (uVPAData::v.lplan != nullptr && uVPAData::c.ltype == uVPAData::LockP) {
    // ltype      := LockP;
    templplan = uVPAData::v.lplan;
    TempPlanet = (*rt::nn(uVPAData::v.lplan));
    if (NextOut != nullptr && TempPlanet.owner == 0) {
      KnownAsNone(TempPlanet);
    }
    uVPAData::v.lplan = &TempPlanet;
    number = uVPAData::c.lock & uVPAData::LockLo;
    // if (lplan^.colonists<=0) then begin
    // lplan^.owner  :=player;
    // lplan^.colonists:=0;
    // lplan^.Ctax :=0;
    // lplan^.Cstat  :=80;
    // lplan^.supplies :=0;
    // lplan^.funds  :=0;
    // end;
    if (uVPAData::v.lbase != nullptr) {
      templbase = uVPAData::v.lbase;
      TempBase = (*rt::nn(uVPAData::v.lbase));
      uVPAData::v.lbase = &TempBase;
    } else if (NextOut != nullptr && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[number] != nullptr) {
      TempBase = *rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[number];
      templbase = nullptr;
      uVPAData::v.lbase = &TempBase;
      forceBase = true;
    }
  } else {
    // make proxy planet
    number = uVPAData::PSearchXY(x_, y_);
    if (number > 0 && number < 2048) {
      if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[number] != nullptr) {
        if (uVPAData::v.lplan == nullptr) {
          forcePlanet = true;
        }
        // ltype      := LockP;
        TempPlanet = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[number]));
        uVPAData::v.lplan = &TempPlanet;
        // lock := number;
        // check for base
        if (uVPAData::v.lbase == nullptr) {
          if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[number] != nullptr) {
            TempBase = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[number]));
            uVPAData::v.lbase = &TempBase;
            forceBase = true;
          }
        }
        if ((rt::nn(uVPAData::v.lplan)->Nc == -1 || rt::nn(uVPAData::v.lplan)->N == -1) || rt::nn(uVPAData::v.lplan)->Nm == -1) {
          if (ShpNum > 0) {
            // 4.0a23: partly known planet - what is unknown counts as nothing
            if (rt::nn(uVPAData::v.lplan)->N < 0) {
              rt::nn(uVPAData::v.lplan)->N = 0;
            }
            if (rt::nn(uVPAData::v.lplan)->T < 0) {
              rt::nn(uVPAData::v.lplan)->T = 0;
            }
            if (rt::nn(uVPAData::v.lplan)->D < 0) {
              rt::nn(uVPAData::v.lplan)->D = 0;
            }
            if (rt::nn(uVPAData::v.lplan)->M < 0) {
              rt::nn(uVPAData::v.lplan)->M = 0;
            }
            if (rt::nn(uVPAData::v.lplan)->supplies < 0) {
              rt::nn(uVPAData::v.lplan)->supplies = 0;
            }
            if (rt::nn(uVPAData::v.lplan)->funds < 0) {
              rt::nn(uVPAData::v.lplan)->funds = 0;
            }
          } else {
            uVPAData::v.lplan = nullptr;
          }
        }
      } else {
        uVPAData::v.lplan = nullptr;
      }
    } else {
      uVPAData::v.lplan = nullptr;
    }
  }
  // alocate and copy all ships
  for (rt::Up f86(i, 1, uVPAData::NUM_SHIPS); f86.go; f86.next()) {
    h1 = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
    if (h1 != nullptr) {
      rt::new_((*rt::nn(Ships))[i]);
      (*rt::nn((*rt::nn(Ships))[i])) = (*rt::nn(h1));
      if (rt::nn((*rt::nn(Ships))[i])->owner == uVPAData::v.player && rt::nn((*rt::nn(Ships))[i])->mission >= 900) {
        // 4.0.27: the real mission; the megacredits are off the ship already
        rt::nn((*rt::nn(Ships))[i])->mission -= 900;
        rt::nn((*rt::nn(Ships))[i])->tow_ship = 0;
      }
      if (rt::nn((*rt::nn(Ships))[i])->when == uVPAData::c.today) {
        rt::nn((*rt::nn(Ships))[i])->when = uVPAData::c.today + 1;
      }
    } else {
      (*rt::nn(Ships))[i] = nullptr;
    }
  }
  uBuilding::RunHost(number, Ships);
  if (NextOut != nullptr && uVPAData::v.lplan != nullptr) {
    *NextOut = *uVPAData::v.lplan;
    if (NextBaseOut != nullptr && uVPAData::v.lbase != nullptr) {
      *NextBaseOut = *uVPAData::v.lbase;
    }
  }
  // Calculate results
  N_ = 0;
  T_ = 0;
  D_ = 0;
  M_ = 0;
  supplies = 0;
  funds = 0;
  colonists_ = 0;
  natives = 0;
  Nstat = 0;
  Nrace = 0;
  Cstat = 0;
  for (rt::Up f87(i, 0, 12); f87.go; f87.next()) {
    tr[i] = 0;
  }
  // 4.1.80: was 11 - 12 = fighters
  if (uVPAData::v.lplan != nullptr) {
    N_ = rt::nn(uVPAData::v.lplan)->N;
    T_ = rt::nn(uVPAData::v.lplan)->T;
    D_ = rt::nn(uVPAData::v.lplan)->D;
    M_ = rt::nn(uVPAData::v.lplan)->M;
    supplies = rt::nn(uVPAData::v.lplan)->supplies;
    funds = rt::nn(uVPAData::v.lplan)->funds;
    colonists_ = rt::nn(uVPAData::v.lplan)->colonists;
    natives = rt::nn(uVPAData::v.lplan)->natives;
    Nstat = rt::nn(uVPAData::v.lplan)->Nstat;
    Nrace = rt::nn(uVPAData::v.lplan)->Nrace;
    Cstat = rt::nn(uVPAData::v.lplan)->Cstat;
  } else {
    for (rt::Up f88(i, 1, uVPAData::NUM_SHIPS); f88.go; f88.next()) {
      if ((*rt::nn(Ships))[i] != nullptr) {
        {
          auto& w70 = (*rt::nn((*rt::nn(Ships))[i]));
          if (w70.hull != -1 && w70.mission != -1 && w70.fuel != -1 && w70.mass != -1 && w70.warp != -1 && w70.El != -1 && w70.Wl != -1 && w70.Tl != -1 && w70.T != -1 && w70.D != -1 && w70.M != -1 && w70.owner == uVPAData::v.player) {
            if (w70.x == x_ && w70.y == y_) {
              // writeln('Total-ID: ',i,' $: ',credits,'/',funds,' S: ',sup,'/',supplies);
              N_ += w70.fuel;
              T_ += w70.T;
              D_ += w70.D;
              M_ += w70.M;
              colonists_ += w70.colonists;
              funds += w70.credits;
              supplies += w70.Sup;
              if (w70.launchers > 0) {
                tr[w70.Tl] += w70.TFnum;
                tr[0] += w70.TFnum;
              }
              if (w70.bays > 0) {
                tr[12] += w70.TFnum;
              }
            }
          }
        }
      }
    }
  }
  if (uVPAData::v.lbase != nullptr) {
    for (rt::Up f89(i, 1, 11); f89.go; f89.next()) {
      // 4.1.0
      tr[i] += rt::nn(uVPAData::v.lbase)->TT[i];
      tr[0] += rt::nn(uVPAData::v.lbase)->TT[i];
    }
    tr[12] += rt::nn(uVPAData::v.lbase)->fighters;
  }
  // show results
  if (NextOut != nullptr) {
    // only the numbers for the planet screen
  } else if (ShpNum > 0 && showF_) {
    // ShipNext, from ShipInfo
    if (ShipOut != nullptr && (*rt::nn(Ships))[ShpNum] != nullptr) {
      *ShipOut = *(*rt::nn(Ships))[ShpNum];
    }
    {
      auto& w71 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[ShpNum]));
      // Original Ship Data
      if (w71.credits < rt::nn((*rt::nn(Ships))[ShpNum])->credits) {
                // 4.1.28: was the line above Cargo
        uptcgraph::SetColor(uptcgraph::LightGreen);
        ShipWord = "Pillag";
      } else {
        // if (T+D+M+Sup <> TempShips[ShpNum]^.Sup+TempShips[ShpNum]^.M+
        // TempShips[ShpNum]^.D+TempShips[ShpNum]^.T)
        if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][1] == x_ && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][2] == y_) {
          // was over planet
          if (rt::in(rt::nn((*rt::nn(Ships))[ShpNum])->mission, {{11,15}})) {
            // Gathered?
                        // 4.1.28
            uptcgraph::SetColor(uptcgraph::LightGreen);
            ShipWord = "Beam'd";
          } else if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][1] == x_ && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][2] == y_) {
            // was over planet, {Refit?
            if (w71.mission == 9 && uVPAData::c.Race[uVPAData::RealShipOwner(ShpNum)] == 1 && w71.fuel > 0 && rt::nn((*rt::nn(Ships))[ShpNum])->name[20] == '!') {
                            // 4.1.28
              uptcgraph::SetColor(uptcgraph::LightGreen);
              ShipWord = " Refit";
              {
                auto& w72 = (*rt::nn((*rt::nn(Ships))[ShpNum]));
                uScreen::Clear(uScreen::MX0, 215, uScreen::SRX, 247);
                uptcgraph::OutTextXY(uScreen::MX0, 215, rt::PStr<255>(rt::lit("New Equipment:")));
                if (w72.El != -1) {
                  s.len = 0;
                  rt::str(rt::fi(uVPAData::v.Hulls[w72.hull].engines), s);
                  rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" ")));
                  uptcgraph::OutTextXY(uScreen::MX0, 224, rt::cat(rt::lit(" "), rt::sv(s), rt::sv(uStrF::Proper(uVPAData::v.Hulls[w72.hull].engines, rt::PStr<20>(rt::sv(uVPAData::v.Engines[w72.El].name))))));
                }
                if (w72.Wl != -1 && w72.weapons != -1) {
                  if (w72.weapons == 0) {
                    uptcgraph::OutTextXY(uScreen::MX0, 232, rt::PStr<255>(rt::lit(" No main weapons")));
                  } else {
                    uptcgraph::OutTextXY(uScreen::MX0, 232, rt::cat(rt::lit(" "), rt::sv(uStrF::NStr(w72.weapons)), rt::lit(" "), rt::sv(uStrF::Proper(w72.weapons, rt::PStr<20>(rt::sv(uVPAData::v.Beams[w72.Wl].name))))));
                  }
                }
                if ((w72.bays | w72.launchers) == 0) {
                  uptcgraph::OutTextXY(uScreen::MX0, 240, rt::PStr<255>(rt::lit(" No bays/launchers")));
                } else {
                  if (w72.bays > 0) {
                    uptcgraph::OutTextXY(uScreen::MX0, 240, rt::cat(rt::lit(" "), rt::sv(uStrF::NStr(w72.bays)), rt::sv(uStrF::Proper(w72.bays, rt::PStr<20>(rt::lit(" Fighter bay"))))));
                  } else if (w72.launchers > 0) {
                    uptcgraph::OutTextXY(uScreen::MX0, 240, rt::cat(rt::lit(" "), rt::sv(uStrF::NStr(w72.launchers)), rt::sv(uStrF::Proper(w72.launchers, rt::PStr<20>(rt::cat(rt::lit(" "), rt::sv(uVPAData::TorpName(w72.Tl)), rt::lit(" tube")))))));
                  }
                }
              }
            }
          }
        }
      }
    }
  } else if (ShpNum == 0 && showF_) {
    // the numbers stand in the columns of planets and ships, the map has only the ships of the next turn
    uBuilding::ShowShips(uVPAData::c.today + 1, 292, showF_, Ships);
  } else if (ShpNum == 0 && !showF_) {
    // _F1
    uScreen::Clear(uScreen::MX0, 70, uScreen::SRX, 358);
    uBuilding::showPlanetorNot(uScreen::MX0, 72, x_, y_, uVPAData::v.turn);
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(uScreen::MX0, 108, rt::cat(rt::lit("Neut : "), rt::sv(uStrF::NStr0(N_))));
    uptcgraph::OutTextXY(uScreen::MX0, 116, rt::cat(rt::lit("Trit : "), rt::sv(uStrF::NStr0(T_))));
    uptcgraph::OutTextXY(uScreen::MX0, 124, rt::cat(rt::lit("Dura : "), rt::sv(uStrF::NStr0(D_))));
    uptcgraph::OutTextXY(uScreen::MX0, 132, rt::cat(rt::lit("Moly : "), rt::sv(uStrF::NStr0(M_))));
    uptcgraph::OutTextXY(uScreen::MX0, 140, rt::cat(rt::lit("Colo : "), rt::sv(uStrF::NStr0(colonists_)), rt::lit(" "), rt::sv(uStrF::NStr0(Cstat)), rt::lit("%")));
    if (natives > 0) {
      uptcgraph::OutTextXY(uScreen::MX0, 148, rt::cat(rt::sv(rt::copy(rt::sv(uVPAData::c.NatRace[Nrace]), 1, 4)), rt::lit(" : "), rt::sv(uStrF::NStr0(natives)), rt::lit(" "), rt::sv(uStrF::NStr0(Nstat)), rt::lit("%")));
    }
    uptcgraph::OutTextXY(uScreen::MX0, 156, rt::cat(rt::lit("Fund : "), rt::sv(uStrF::NStr0(funds))));
    uptcgraph::OutTextXY(uScreen::MX0, 164, rt::cat(rt::lit("Supp : "), rt::sv(uStrF::NStr0(supplies))));
    uptcgraph::OutTextXY(uScreen::MX0, 172, rt::cat(rt::lit("Mins : "), rt::sv(uStrF::NStr0((i64)T_ + D_ + M_))));
    uptcgraph::OutTextXY(uScreen::MX0, 180, rt::cat(rt::lit("S.+F.: "), rt::sv(uStrF::NStr0((i64)funds + supplies))));
    // Show torpedos
    for (rt::Up f90(i, 1, uAuxF::IIF(uVPAData::v.Addon.NU, 11, 10)); f90.go; f90.next()) {
      uptcgraph::OutTextXY(uScreen::MX0, 188 + i * 8, rt::cat(rt::sv(uVPAData::TorpName(i)), rt::lit("  : "), rt::sv(uStrF::NStr0(tr[i]))));
    }
    uptcgraph::OutTextXY(uScreen::MX0, 188 + (uAuxF::IIF(uVPAData::v.Addon.NU, 11, 10) + 1) * 8, rt::cat(rt::lit("Fighters : "), rt::sv(uStrF::NStr0(tr[12]))));
    // Ships Here
    uptcgraph::OutTextXY(uScreen::MX0, 300, rt::PStr<255>(rt::lit("Ships at Position:")));
    uBuilding::ShowShips(uVPAData::c.today + 1, 292, showF_, Ships);
  }
  // dealocate ships
  for (rt::Up f91(i, 1, uVPAData::NUM_SHIPS); f91.go; f91.next()) {
    if ((*rt::nn(Ships))[i] != nullptr) {
      rt::freemem((void*)(*rt::nn(Ships))[i]);
    }
  }
  rt::freemem((void*)Ships);
  // restore old values
  uVPAData::c.ltype = templtype;
  uVPAData::v.turn = tempturn;
  uVPAData::v.player = tempplayer;
  uVPAData::v.cloneID = tempCloneID;
  if (uVPAData::v.lplan != nullptr) {
    uVPAData::v.lplan = templplan;
    if (uVPAData::v.lbase != nullptr) {
      uVPAData::v.lbase = templbase;
    }
  }
  if (forceBase) {
    uVPAData::v.lbase = nullptr;
  }
  if (forcePlanet) {
    uVPAData::v.lplan = nullptr;
  }
  uBuilding::pc.ShowUpgradeCosts = tempShowUpgradeCosts;
  uBuilding::pc.bldN[uBuilding::bldH] = tempbldN[uBuilding::bldH];
  uBuilding::pc.bldN[uBuilding::bldE] = tempbldN[uBuilding::bldE];
  uBuilding::pc.bldN[uBuilding::bldW] = tempbldN[uBuilding::bldW];
  uBuilding::pc.bldN[uBuilding::bldT] = tempbldN[uBuilding::bldT];
  uVPAData::c.lock = templock;
}

// the ships of the next turn at the bottom of the map, each in the colour of its owner: with whole names where
// there is room, else with 8 letters, else in the small font
static void NextLine(const std::vector<NextShip>& a) {
  for (int mode = 0; mode < 3; mode++) {
    const Bool small = mode == 2;
    if (small) {
      uptcgraph::SetTextStyle(uptcgraph::SmallFont, uptcgraph::HorizDir, 4);
    }
    auto str = [](const std::string& t) { return rt::PStr<255>(rt::SV(t.data(), (i32)t.size())); };
    auto text = [&](const NextShip& s) { return s.id + s.name.substr(0, mode == 0 ? 30 : 8); };
    const i16 gap = small ? 10 : 16;
    int lines = 1, x = 4;
    for (const auto& s : a) {
      const int w = uptcgraph::TextWidth(str(text(s)));
      if (x > 4 && x + w > uScreen::SMX - 2) {
        lines++;
        x = 4;
      }
      x += w + gap;
    }
    if (lines <= 2 || small) {
      i16 y = lines == 1 ? 468 : 460;
      x = 4;
      for (const auto& s : a) {
        const int w = uptcgraph::TextWidth(str(text(s)));
        if (x > 4 && x + w > uScreen::SMX - 2) {
          y += 8;
          x = 4;
          if (y > 468) {
            break;
          }
        }
        uScreen::Clear(uAuxF::Max(x - 2, 0), lines > 1 && y == 468 ? y : y - 1, x + w, y + 8);
        uptcgraph::SetColor(s.col);
        uptcgraph::OutTextXY(x, y, str(text(s)));
        x += w + gap;
      }
      break;
    }
  }
  uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
}

struct ShowShips_F {
  i16 turn__;
  i16 ly_;
  Bool showF_;
  uBuilding::shipTable* TempShipsPtr;
  uBuilding::shipTable TempShips;
  uVPAData::ShipSortArray* ShipSortTablePtr;
  u16 ShipSortTableIndex;
  Bool ShipSortTableLock;
  i16 x;
  i16 y;
  i16 i;
  i16 j;
  i16 k;
  i16 l;
  i16 n;
  rt::PStr<8> s;
  rt::PStr<255> ss;
  uVPAData::SRec* h;
  uVPAData::PRec* p;
  i16 fa;
  i16 fc;
  uVPAData::ShipSortRecord swap;
  i16 towed;
  i16 ObjN;
  void DrawMark(i16 x, i16 y, u8 c_, uVPAData::MarkType t) {
    if (t == uVPAData::mrkDLine) {
      uptcgraph::SetLineStyle(uptcgraph::UserBitLn, 23387, uptcgraph::NormWidth);
    } else {
      uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    }
    uptcgraph::SetWriteMode(uptcgraph::NormalPut);
    uptcgraph::SetColor(c_);
    switch (t) {
    case uVPAData::mrkFlag: {
      uptcgraph::Line(x, y, x, y - 7);
      uptcgraph::Line(x, y - 6, x + 3, y - 5);
      uptcgraph::Line(x + 3, y - 5, x, y - 4);
      break;
    }
    case uVPAData::mrkCircle: {
      uptcgraph::Circle(x, y, 2);
      break;
    }
    // not DrawCircle! they can be on the right screen
    case uVPAData::mrkCross: {
      uptcgraph::Line(x - 2, y - 2, x + 2, y + 2);
      uptcgraph::Line(x - 2, y + 2, x + 2, y - 2);
      break;
    }
    case uVPAData::mrkSquare: {
      uptcgraph::Rectangle(x - 2, y - 2, x + 2, y + 2);
      break;
    }
    case uVPAData::mrkRhombe: {
      uptcgraph::Line(x - 2, y, x, y - 2);
      uptcgraph::Line(x, y - 2, x + 2, y);
      uptcgraph::Line(x + 2, y, x, y + 2);
      uptcgraph::Line(x, y + 2, x - 2, y);
      break;
    }
    case uVPAData::mrkPoint: {
      uptcgraph::PutPixel(x, y, c_);
      break;
    }
    case uVPAData::mrkRCircle: {
      uptcgraph::Circle(x, y, 3);
      break;
    }
    // not DrawCircle! they can be on the right screen
    case uVPAData::mrkLine: case uVPAData::mrkDLine: {
      uptcgraph::Line(x - 3, y - 3, x + 3, y + 3);
      break;
    }
    case uVPAData::mrkGrave: {
      uptcgraph::Line(x, y, x, y - 6);
      uptcgraph::Line(x - 2, y - 5, x + 2, y - 5);
      uptcgraph::Line(x - 1, y - 1, x + 1, y - 2);
      break;
    }
    case uVPAData::mrkCactus: {
      uptcgraph::Line(x, y, x, y - 6);
      uptcgraph::Line(x - 2, y - 4, x - 2, y - 5);
      uptcgraph::Line(x - 1, y - 3, x + 1, y - 2);
      uptcgraph::Line(x + 2, y - 3, x + 2, y - 5);
      break;
    }
    }
  }
  i16 MarkOffsetY(uVPAData::MarkType t) {
    i16 MarkOffsetY_r;
    MarkOffsetY_r = 0;
    if ((t == uVPAData::mrkFlag || t == uVPAData::mrkGrave) || t == uVPAData::mrkCactus) {
      MarkOffsetY_r = 3;
    }
    return MarkOffsetY_r;
  }
  Bool ShipIsHere2(i16 i, i16 x, i16 y, i16 turn_) {
    uVPAData::SRec* h;
    Bool ShipIsHere2_r;
    h = TempShips[i];
    ShipIsHere2_r = h != nullptr && rt::nn(h)->when == turn_ && rt::nn(h)->x == x && rt::nn(h)->y == y;
    return ShipIsHere2_r;
  }
  i16 UnderTow(i16 id, i16 turn_) {
    i16 i;
    uVPAData::SRec* h1;
    i16 UnderTow_r;
    UnderTow_r = 0;
    for (rt::Up f92(i, 1, uVPAData::NUM_SHIPS); f92.go; f92.next()) {
      h1 = TempShips[i];
      if (h1 != nullptr && rt::nn(h1)->when == turn_ && rt::nn(h1)->mission == 7 && rt::nn(h1)->tow_ship == id) {
        UnderTow_r = i;
        return UnderTow_r;
      }
    }
    return UnderTow_r;
  }
  i16 GoToShipXYSorted(uVPAData::SRec*& h, i16 x, i16 y, i16 k) {
    i16 i;
    i16 GoToShipXYSorted_r;
    if (k > 0 && ShipSortTableIndex > 0 && k <= ShipSortTableIndex) {
      h = TempShips[(*rt::nn(ShipSortTablePtr))[k].Id];
      GoToShipXYSorted_r = (*rt::nn(ShipSortTablePtr))[k].Id | uVPAData::LockS;
      return GoToShipXYSorted_r;
    }
    h = nullptr;
    GoToShipXYSorted_r = 0;
    return GoToShipXYSorted_r;
  }
  void run() {
    // Clear(MX0,72,SRX,358);
    if (!showF_) {
      if (ly_ == 72) {
        uScreen::Clear(uScreen::MX0, ly_, uScreen::SRX, 430);
      } else {
        uScreen::Clear(uScreen::MX0, ly_ + 24, uScreen::SRX, 430);
      }
    }
    // _F1 or _F2
    TempShips = (*rt::nn(TempShipsPtr));
    ObjN = 0;
    ShipSortTableIndex = 0;
    k = 0;
    x = uScreen::v.mmx;
    y = uScreen::v.mmy;
    rt::new_(ShipSortTablePtr);
    rt::fill(ShipSortTablePtr, (int)sizeof(uVPAData::ShipSortArray), (int)0);
    for (rt::Up f93(i, 1, uVPAData::NUM_SHIPS); f93.go; f93.next()) {
      if (ShipIsHere2(i, x, y, turn__)) {
        ++ShipSortTableIndex;
        (*rt::nn(ShipSortTablePtr))[ShipSortTableIndex].Id = i;
        (*rt::nn(ShipSortTablePtr))[ShipSortTableIndex].Key = 0;
        (*rt::nn(ShipSortTablePtr))[ShipSortTableIndex].Key2 = 0;
        (*rt::nn(ShipSortTablePtr))[ShipSortTableIndex].Icon = uVPAData::mrkNone;
        (*rt::nn(ShipSortTablePtr))[ShipSortTableIndex].Color = uVPAData::NO_COLOR;
        ++ObjN;
      }
    }
    // Sort by battle order
    if (uVPAData::v.ShipSortTableType > 0) {
      // Prepare key for battle order
      if (uVPAData::v.ShipSortTableType == 1 && !uVPAData::v.Addon.NU) {
        // 4.1.73: battle order of PHost / THost
        for (rt::Up f94(i, 1, ShipSortTableIndex); f94.go; f94.next()) {
          uVPAData::BattleOrderSortKey(TempShips[(*rt::nn(ShipSortTablePtr))[i].Id], (*rt::nn(ShipSortTablePtr))[i], uVPAData::PlanetBattleOrderAt(x, y));
        }
      } else if (uVPAData::v.ShipSortTableType == 1) {
        for (rt::Up f95(i, 1, ShipSortTableIndex); f95.go; f95.next()) {
          {
            auto& w73 = (*rt::nn(TempShips[(*rt::nn(ShipSortTablePtr))[i].Id]));
            if (w73.fuel != -1 && w73.mission != -1 && w73.enemy != -1 && rt::cmp(rt::sv(w73.fcode), rt::lit("\377\377\377")) != 0) {
              if (w73.fuel > 0) {
                if ((w73.weapons > 1 || w73.bays > 0) || w73.launchers > 0) {
                  if (w73.mission == 4 || w73.enemy != 0) {
                    // KILL mission
                    rt::val(rt::sv(w73.fcode), fc, fa);
                    if (fa == 0 && fc >= -99 && fc <= 999) {
                      (*rt::nn(ShipSortTablePtr))[i].Key = fc + 1000;
                      // agressive ships
                      if (fc < 0) {
                        (*rt::nn(ShipSortTablePtr))[i].Icon = uVPAData::mrkCircle;
                        (*rt::nn(ShipSortTablePtr))[i].Color = uVPAData::COLOR_SHIP_BEFORE_PLANET;
                      } else {
                        (*rt::nn(ShipSortTablePtr))[i].Icon = uVPAData::mrkCircle;
                        (*rt::nn(ShipSortTablePtr))[i].Color = uVPAData::COLOR_SHIP_AFTER_PLANET;
                      }
                    } else {
                      // (fa=0) and (fc >= -99) and (fc <= 999) FALSE
                      (*rt::nn(ShipSortTablePtr))[i].Key = (*rt::nn(ShipSortTablePtr))[i].Id + 2000;
                      // agressive but FC not set
                      (*rt::nn(ShipSortTablePtr))[i].Icon = uVPAData::mrkCircle;
                      (*rt::nn(ShipSortTablePtr))[i].Color = uVPAData::COLOR_SHIP_NO_FC;
                    }
                  } else {
                    // (mission = 4) or (enemy <> 0) FALSE
                    (*rt::nn(ShipSortTablePtr))[i].Key = (*rt::nn(ShipSortTablePtr))[i].Id + 3000;
                    // can fight but not willing
                    (*rt::nn(ShipSortTablePtr))[i].Icon = uVPAData::mrkRhombe;
                    (*rt::nn(ShipSortTablePtr))[i].Color = uVPAData::COLOR_SHIP_NO_FIGHT;
                  }
                } else {
                  // (weapons>1) or (bays>0) or (launchers>0) FALSE
                  (*rt::nn(ShipSortTablePtr))[i].Key = (*rt::nn(ShipSortTablePtr))[i].Id + 4000;
                  // cannot fight
                  (*rt::nn(ShipSortTablePtr))[i].Icon = uVPAData::mrkRhombe;
                  (*rt::nn(ShipSortTablePtr))[i].Color = uVPAData::COLOR_SHIP_PASSIVE;
                }
              } else {
                // (fuel > 0) FALSE
                (*rt::nn(ShipSortTablePtr))[i].Key = (*rt::nn(ShipSortTablePtr))[i].Id + 5000;
                // ships without fuel
                (*rt::nn(ShipSortTablePtr))[i].Icon = uVPAData::mrkCross;
                (*rt::nn(ShipSortTablePtr))[i].Color = uVPAData::COLOR_SHIP_NO_FUEL;
              }
            } else {
              // (fuel <>-1) and (mission <> -1) and (enemy <> -1) and (fcode <>#$FF#$FF#$FF) FALSE
              (*rt::nn(ShipSortTablePtr))[i].Key = (*rt::nn(ShipSortTablePtr))[i].Id + 6000;
            }
          }
        }
      }
      // enemy ships
      // Prepare key for hull id
      if (uVPAData::v.ShipSortTableType == 2) {
        for (rt::Up f96(i, 1, ShipSortTableIndex); f96.go; f96.next()) {
          {
            auto& w74 = (*rt::nn(TempShips[(*rt::nn(ShipSortTablePtr))[i].Id]));
            if (w74.hull != -1 && w74.owner != -1) {
              (*rt::nn(ShipSortTablePtr))[i].Key = w74.hull;
              (*rt::nn(ShipSortTablePtr))[i].Key2 = (*rt::nn(ShipSortTablePtr))[i].Id;
              if (uVPAData::OwnShipDesign(uVPAData::v.player, w74.hull)) {
                (*rt::nn(ShipSortTablePtr))[i].Icon = uVPAData::mrkSquare;
                (*rt::nn(ShipSortTablePtr))[i].Color = uVPAData::COLOR_SHIP_OWN_DESIGN;
              }
            } else {
              // unknown hull
              (*rt::nn(ShipSortTablePtr))[i].Key = 200;
              (*rt::nn(ShipSortTablePtr))[i].Key2 = (*rt::nn(ShipSortTablePtr))[i].Id;
            }
          }
        }
      }
      // Prepare key for tow
      if (uVPAData::v.ShipSortTableType == 3) {
        for (rt::Up f97(i, 1, ShipSortTableIndex); f97.go; f97.next()) {
          {
            auto& w75 = (*rt::nn(TempShips[(*rt::nn(ShipSortTablePtr))[i].Id]));
            if (w75.mission != -1 && w75.tow_ship != -1) {
              if ((*rt::nn(ShipSortTablePtr))[i].Key == 0) {
                (*rt::nn(ShipSortTablePtr))[i].Key = (*rt::nn(ShipSortTablePtr))[i].Id + 2000;
              }
              // default key
              if (w75.mission == 7 && w75.tow_ship > 0) {
                // mission tow
                (*rt::nn(ShipSortTablePtr))[i].Key = (*rt::nn(ShipSortTablePtr))[i].Id * 2;
                (*rt::nn(ShipSortTablePtr))[i].Icon = uVPAData::mrkSquare;
                (*rt::nn(ShipSortTablePtr))[i].Color = uVPAData::COLOR_SHIP_TOWING;
                towed = 0;
                for (rt::Up f98(j, 1, ShipSortTableIndex); f98.go; f98.next()) {
                  if ((*rt::nn(ShipSortTablePtr))[j].Id == w75.tow_ship) {
                    towed = j;
                  }
                }
                if (towed > 0) {
                  if ((*rt::nn(ShipSortTablePtr))[towed].Key > 2000 || (*rt::nn(ShipSortTablePtr))[towed].Key == 0) {
                    (*rt::nn(ShipSortTablePtr))[towed].Key = (*rt::nn(ShipSortTablePtr))[i].Id * 2 + 1;
                  }
                  if ((*rt::nn(ShipSortTablePtr))[towed].Icon == uVPAData::mrkNone) {
                    (*rt::nn(ShipSortTablePtr))[towed].Color = uVPAData::COLOR_SHIP_TOWED;
                  } else {
                    (*rt::nn(ShipSortTablePtr))[towed].Color = uVPAData::COLOR_SHIP_TOWED_BY_TWO_SHIPS;
                  }
                  if (rt::nn(TempShips[(*rt::nn(ShipSortTablePtr))[towed].Id])->warp > 0 && (*rt::nn(ShipSortTablePtr))[towed].Color == uVPAData::COLOR_SHIP_TOWED) {
                    (*rt::nn(ShipSortTablePtr))[towed].Color = uVPAData::COLOR_SHIP_TOWED_HAS_WARP;
                  }
                  if ((*rt::nn(ShipSortTablePtr))[towed].Icon == uVPAData::mrkNone) {
                    (*rt::nn(ShipSortTablePtr))[towed].Icon = uVPAData::mrkCross;
                  }
                }
              }
            } else {
              // (mission <> -1)and(tow_ship <> -1) FALSE
              if (UnderTow((*rt::nn(ShipSortTablePtr))[i].Id, turn__) > 0) {
                (*rt::nn(ShipSortTablePtr))[i].Key = (*rt::nn(ShipSortTablePtr))[i].Id + 5000;
              }
            }
          }
        }
      }
      // Sort
      if (ShipSortTableIndex > 1) {
        for (rt::Up f99(i, 1, ShipSortTableIndex - 1); f99.go; f99.next()) {
          for (rt::Up f100(j, i + 1, ShipSortTableIndex); f100.go; f100.next()) {
            if ((*rt::nn(ShipSortTablePtr))[j].Key < (*rt::nn(ShipSortTablePtr))[i].Key) {
              swap = (*rt::nn(ShipSortTablePtr))[j];
              (*rt::nn(ShipSortTablePtr))[j] = (*rt::nn(ShipSortTablePtr))[i];
              (*rt::nn(ShipSortTablePtr))[i] = swap;
            } else if ((*rt::nn(ShipSortTablePtr))[j].Key == (*rt::nn(ShipSortTablePtr))[i].Key) {
              if ((*rt::nn(ShipSortTablePtr))[j].Key2 < (*rt::nn(ShipSortTablePtr))[i].Key2) {
                swap = (*rt::nn(ShipSortTablePtr))[j];
                (*rt::nn(ShipSortTablePtr))[j] = (*rt::nn(ShipSortTablePtr))[i];
                (*rt::nn(ShipSortTablePtr))[i] = swap;
              }
            }
          }
        }
      }
    }
    // if ShipSortTableType>1
    // show ships
    if (!showF_) {
      if (ly_ == 72) {
        uBuilding::showPlanetorNot(uScreen::MX0, 72, x, y, uVPAData::v.turn);
      }
    }
    // Shift F2, Else Shift F1
    l = ly_ + 24;
    std::vector<NextShip> next;
    auto add = [&](const rt::PStr<255>& name) {
      std::string a((const char*)&name.s[0], name.len);
      while (!a.empty() && a.back() == ' ') a.pop_back();
      next.push_back({std::to_string(n & uVPAData::LockLo) + " ", a, uScreen::v.RaceColor[rt::nn(h)->owner][uScreen::_S_]});
    };
    while (k <= ObjN && k <= 28) {
      // why 28?
      n = GoToShipXYSorted(h, uScreen::v.lx, uScreen::v.ly, k);
      if (h != nullptr) {
        uptcgraph::SetColor(uScreen::v.RaceColor[rt::nn(h)->owner][uScreen::_S_]);
        {
          auto& w76 = (*rt::nn(h));
          if (w76.hull != -1) {
            if (w76.owner == uVPAData::v.player) {
              if (showF_) {
                add(uVPA2::FullName(w76, n & uVPAData::LockLo));
              } else {
                uptcgraph::OutTextXY(uScreen::MX0 + 8, l, rt::PStr<255>(rt::sv(uStrF::NStr(n & uVPAData::LockLo))));
                uptcgraph::OutTextXY(uScreen::MX0 + 40, l, rt::PStr<255>(rt::sv(w76.name)));
              }
            } else if (showF_) {
              add(rt::PStr<255>(rt::sv(uVPAData::v.HullName30[w76.hull])));
            } else {
              uptcgraph::OutTextXY(uScreen::MX0 + 8, l, rt::PStr<255>(rt::sv(uStrF::NStr(n & uVPAData::LockLo))));
              uptcgraph::OutTextXY(uScreen::MX0 + 40, l, rt::PStr<255>(rt::sv(uVPAData::v.Hulls[w76.hull].name)));
            }
          } else {
            if (w76.mass == -1) {
              s.len = 0;
            } else {
              rt::sassign(s, rt::cat(rt::lit(" ("), rt::sv(uStrF::NStr0(w76.mass)), rt::lit("kt)")));
            }
            if (showF_) {
              add(rt::PStr<255>(rt::cat(rt::lit("Ship"), rt::sv(s))));
            } else {
              uptcgraph::OutTextXY(uScreen::MX0 + 8, l, rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(n & uVPAData::LockLo)), rt::sv(s)));
            }
          }
          if ((*rt::nn(ShipSortTablePtr))[k].Icon != uVPAData::mrkNone && !showF_) {
            uptcgraph::SetColor((*rt::nn(ShipSortTablePtr))[k].Color);
            DrawMark(uScreen::MX0 + 0 - 5 + 8, l + 4 + MarkOffsetY((*rt::nn(ShipSortTablePtr))[k].Icon), (*rt::nn(ShipSortTablePtr))[k].Color, (*rt::nn(ShipSortTablePtr))[k].Icon);
          }
        }
      }
      l += 8;
      ++k;
    }
    if (showF_) {
      NextShips = next;
    }
    rt::freemem((void*)ShipSortTablePtr);
  }
};
void ShowShips(i16 turn__, i16 ly_, Bool showF_, uBuilding::shipTable* TempShipsPtr) {
  ShowShips_F f_{turn__, ly_, showF_, TempShipsPtr};
  f_.run();
}

void ShowShipsNextTurn() {
  uBuilding::shipTable* Ships;
  uVPAData::PRec TempPlanet;
  uVPAData::BRec TempBase;
  uVPAData::PRec* templplan;
  uVPAData::BRec* templbase = uVPAData::v.lbase;
  i16 templtype;
  i16 i;
  i16 tempturn;
  i16 tempCloneID;
  i16 tempplayer;
  rt::Arr<u8,0,3> tempbldN;
  Bool tempShowUpgradeCosts;
  Bool tempSWPlan;
  Bool forceBase;
  u16 number;
  uVPAData::SRec* h1;
  i16 x;
  i16 y;
  i32 N;
  i32 T;
  i32 D;
  i32 M;
  i32 supplies;
  i32 funds;
  i32 colonists;
  x = uScreen::v.mmx;
  y = uScreen::v.mmy;
  if (uVPAData::v.turn != uVPAData::c.today) {
    return;
  }
  if (uVPAData::v.lplan == nullptr) {
    number = uVPAData::PSearchXY(x, y);
    if (number != 0) {
      if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[number] != nullptr) {
        uVPAData::v.lplan = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[number];
        uVPAData::c.lock = number;
      }
    }
  }
  if (uVPAData::v.lplan != nullptr) {
    if (uVPAData::c.ltype == uVPAData::LockP) {
      number = uVPAData::c.lock & uVPAData::LockLo;
    } else {
      number = uVPAData::PSearchXY(x, y);
    }
    if (number == 0 || number > uVPAData::NUM_PLANETS) {
      return;
    }
    // check for base
    if (uVPAData::v.lbase == nullptr) {
      if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[number] != nullptr) {
        uVPAData::v.lbase = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[number];
        forceBase = true;
      }
    }
  }
  // store values
  templtype = uVPAData::c.ltype;
  tempturn = uVPAData::v.turn;
  tempplayer = uVPAData::v.player;
  tempCloneID = uVPAData::v.cloneID;
  tempShowUpgradeCosts = uBuilding::pc.ShowUpgradeCosts;
  tempSWPlan = uVPAData::c.SWPlan;
  // make proxy planet
  uVPAData::v.turn = uVPAData::c.today + 1;
  uVPAData::v.cloneID = 0;
  // no cloning
  // player    := 20;
  // make read only mode
  // copy current planet
  if (uVPAData::v.lplan != nullptr) {
    uVPAData::c.ltype = uVPAData::LockP;
    templplan = uVPAData::v.lplan;
    TempPlanet = (*rt::nn(uVPAData::v.lplan));
    uVPAData::v.lplan = &TempPlanet;
    if (rt::nn(uVPAData::v.lplan)->colonists <= 0) {
      rt::nn(uVPAData::v.lplan)->owner = uVPAData::v.player;
      rt::nn(uVPAData::v.lplan)->colonists = 0;
      rt::nn(uVPAData::v.lplan)->Ctax = 0;
      rt::nn(uVPAData::v.lplan)->Cstat = 80;
      rt::nn(uVPAData::v.lplan)->supplies = 0;
      rt::nn(uVPAData::v.lplan)->funds = 0;
    }
    if (uVPAData::v.lbase != nullptr) {
      templbase = uVPAData::v.lbase;
      TempBase = (*rt::nn(uVPAData::v.lbase));
      uVPAData::v.lbase = &TempBase;
    }
  }
  // alocate and copy all ships
  uVPAData::CheckMem((int)sizeof(uBuilding::shipTable));
  rt::getmem(Ships, (int)sizeof(uBuilding::shipTable));
  for (rt::Up f101(i, 1, uVPAData::NUM_SHIPS); f101.go; f101.next()) {
    h1 = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
    if (h1 != nullptr) {
      rt::new_((*rt::nn(Ships))[i]);
      (*rt::nn((*rt::nn(Ships))[i])) = (*rt::nn(h1));
      if (rt::nn((*rt::nn(Ships))[i])->owner == uVPAData::v.player && rt::nn((*rt::nn(Ships))[i])->mission >= 900) {
        // 4.0.27: the real mission; the megacredits are off the ship already
        rt::nn((*rt::nn(Ships))[i])->mission -= 900;
        rt::nn((*rt::nn(Ships))[i])->tow_ship = 0;
      }
      if (rt::nn((*rt::nn(Ships))[i])->when == uVPAData::c.today) {
        rt::nn((*rt::nn(Ships))[i])->when = uVPAData::c.today + 1;
      }
    } else {
      (*rt::nn(Ships))[i] = nullptr;
    }
  }
  uBuilding::RunHost(number, Ships);
  uBuilding::ShowShips(uVPAData::c.today + 1, 72, false, Ships);
  // dealocate ships
  for (rt::Up f102(i, 1, uVPAData::NUM_SHIPS); f102.go; f102.next()) {
    if ((*rt::nn(Ships))[i] != nullptr) {
      rt::freemem((void*)(*rt::nn(Ships))[i]);
    }
  }
  rt::freemem((void*)Ships);
  // restore old values
  uVPAData::c.ltype = templtype;
  uVPAData::v.turn = tempturn;
  // player := tempplayer;
  uVPAData::v.cloneID = tempCloneID;
  if (uVPAData::v.lplan != nullptr) {
    uVPAData::v.lplan = templplan;
    if (uVPAData::v.lbase != nullptr) {
      uVPAData::v.lbase = templbase;
    }
  }
  if (forceBase) {
    uVPAData::v.lbase = nullptr;
  }
  uBuilding::pc.ShowUpgradeCosts = tempShowUpgradeCosts;
}

struct MineSim_F {
  i16 ship;
  uBuilding::shipTable* TempShipsPtr;
  i16 i;
  i16 j;
  i16 field;
  i16 free;
  i16 return_;
  uVPAData::MRec* m;
  uVPAData::MRec* m1;
  uVPAData::SRec* s;
  uBuilding::MineTable* mine2;
  rt::Arr<i16,1,2047> scooped;
  rt::Arr<Bool,1,2047> shipok;
  i16 xx;
  i16 yy;
  i16 xx1;
  i16 yy1;
  i16 sweep1;
  i16 cfree;
  i16 TargetField;
  i16 trace;
  i16 tweb;
  i16 anz;
  double r1;
  double r2;
  double d;
  double a;
  double UnitsPerTorp;
  // 1.0.24: who sweeps field i, and is it shut by a storm
  std::vector<std::vector<i16>> by = std::vector<std::vector<i16>>(uVPAData::NUM_MINES + 1);
  std::vector<bool> stormy = std::vector<bool>(uVPAData::NUM_MINES + 1, false);
  i16 MineSim_r;
  void MineSimDecay() {
    i16 i;
    for (rt::Up f103(i, 1, uVPAData::NUM_MINES); f103.go; f103.next()) {
      m = (*rt::nn(mine2))[i];
      if (m != nullptr) {
        // 4.0a19: was the PHost formula for every host; DecayMineUnits is the
        // same for PHost and takes the THost formula for THost and planets.nu
        rt::nn(m)->units = uAuxF::MaxL(uExtFeat::DecayMineUnits(rt::nn(m)->units, (rt::nn(m)->web & 1) == 1, m->x, m->y), 0);
      }
    }
  }
  i16 run() {
    if (ship == uBuilding::c.MyMineSim[1]) {
      MineSim_r = uBuilding::c.MyMineSim[2];
      return MineSim_r;
    } else {
      uBuilding::c.MyMineSim[1] = ship;
    }
    return_ = 0;
    if (ship == 0) {
      // Nur fⁿr Minesim-Anzeige n÷tig
      uVPA2::MouseMove();
      uMouse::c.MouseDisabled = true;
      uScreen::MouseOff();
      uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
    }
    for (rt::Up f104(i, 1, uVPAData::NUM_SHIPS); f104.go; f104.next()) {
      scooped[i] = 0;
      shipok[i] = true;
      s = (*rt::nn(TempShipsPtr))[i];
      if (s != nullptr) {
        if ((rt::nn(s)->mission == 2 && uVPAData::FCEq(rt::nn(s)->fcode, rt::lit("msc"))) || rt::nn(s)->mission == uVPAData::c.ExtMissionsStartAt + 3) {
          shipok[i] = false;
        }
      }
    }
    uVPAData::CheckMem((int)sizeof(uBuilding::MineTable));
    rt::getmem(mine2, (int)sizeof(uBuilding::MineTable));
    for (rt::Up f105(i, 1, uVPAData::NUM_MINES); f105.go; f105.next()) {
      m = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[i];
      if (m != nullptr && rt::nn(m)->units > 0) {
        rt::new_((*rt::nn(mine2))[i]);
        (*rt::nn((*rt::nn(mine2))[i])) = (*rt::nn(m));
      } else {
        (*rt::nn(mine2))[i] = nullptr;
      }
    }
    // Phase 0: Guess Mine-Alliances
    for (rt::Up f106(j, 1, uVPAData::NUM_MINES); f106.go; f106.next()) {
      m1 = (*rt::nn(mine2))[j];
      if (m1 != nullptr) {
        if (rt::nn(m1)->when == uVPAData::c.today && rt::nn(m1)->owner == uVPAData::v.player) {
          // was <>, fixed
          r1 = rt::sqrt_((double)rt::nn(m1)->units);
          for (rt::Up f107(i, 1, uVPAData::NUM_MINES); f107.go; f107.next()) {
            m = (*rt::nn(mine2))[i];
            if (m != nullptr) {
              if (rt::nn(m)->owner != uVPAData::v.player && !uVPAData::IsAllied(2, rt::nn(m1)->owner, rt::nn(m)->owner) && rt::nn(m1)->web == rt::nn(m)->web && rt::nn(m)->when == uVPAData::c.today) {
                d = rt::sqrt_((double)uVPAData::Distance2(rt::nn(m1)->x, rt::nn(m1)->y, rt::nn(m)->x, rt::nn(m)->y));
                r2 = rt::sqrt_((double)rt::nn(m)->units);
                if (d < r1 + r2) {
                  // was (d<=r1+r2-2) why?
                  uVPAData::v.alliance[2][rt::nn(m1)->owner][rt::nn(m)->owner] = 3;
                  uVPAData::v.alliance[2][rt::nn(m)->owner][rt::nn(m1)->owner] = 3;
                }
              }
            }
          }
        }
      }
    }
    // Phase 1b: Decay is after Lay/Sweep, see Donovans, PHOST before
    if (uVPAData::c.PHOST) {
      MineSimDecay();
    }
    // Phase 2: lay
    for (rt::Up f108(j, 1, uVPAData::NUM_SHIPS); f108.go; f108.next()) {
      s = (*rt::nn(TempShipsPtr))[j];
      if (s != nullptr) {
        if (rt::nn(s)->when > uVPAData::v.turn - 1 && rt::nn(s)->launchers > 0 && rt::nn(s)->fuel > 0) {
          anz = rt::nn(s)->TFnum;
          tweb = 0;
          TargetField = -1;
          // No mine lay
          trace = uVPAData::RealShipOwner(j);
          const Bool hidden = rt::nn(s)->mission == 29 && trace == uVPAData::v.player && uNuRules::Adv(85);      // 1.0.22: half the mines
          if (hidden || rt::nn(s)->mission == 3 || (uVPAData::c.Race[uVPAData::RealShipOwner(j)] == 7 && rt::in(rt::nn(s)->mission, {{9,9}, {uVPAData::c.ExtMissionsStartAt + 11,uVPAData::c.ExtMissionsStartAt + 11}}))) {
            if (hidden || rt::nn(s)->mission == 3) {
              tweb = 0;
            } else {
              tweb = 1;
            }
            // FC codes
            if (uVPAData::FCEq(rt::nn(s)->fcode, rt::lit("mdq"))) {
              anz = rt::nn(s)->TFnum / 4;
            }
            if (uVPAData::FCEq(rt::nn(s)->fcode, rt::lit("mdh"))) {
              anz = rt::nn(s)->TFnum / 2;
            }
            if (uVPAData::FCPre(rt::nn(s)->fcode, 'm', 'd') && rt::in(rt::nn(s)->fcode[3], {{'1','1'}, {'2','2'}, {'3','3'}, {'4','4'}, {'5','5'}, {'6','6'}, {'7','7'}, {'8','8'}, {'9','9'}})) {
              anz = uAuxF::MinL((rt::nn(s)->fcode[3] - 48) * 10, rt::nn(s)->TFnum);
            }
            if (uVPAData::FCEq(rt::nn(s)->fcode, rt::lit("md0"))) {
              anz = uAuxF::MinL(100, rt::nn(s)->TFnum);
            }
            TargetField = 0;
          }
          if (rt::in(rt::nn(s)->mission - uVPAData::c.ExtMissionsStartAt, {{1,1}, {2,2}})) {
            if (rt::nn(s)->mission == uVPAData::c.ExtMissionsStartAt + 1) {
              tweb = 0;
            } else {
              tweb = 1;
            }
            if (rt::nn(s)->intr_ship > 0) {
              anz = uAuxF::MinL(anz, rt::nn(s)->intr_ship);
            }
            if (rt::nn(s)->tow_ship > 0) {
              trace = rt::nn(s)->tow_ship;
            }
            TargetField = 0;
          }
          if (rt::in(rt::nn(s)->mission - uVPAData::c.ExtMissionsStartAt, {{16,16}, {17,17}})) {
            if (rt::nn(s)->mission == uVPAData::c.ExtMissionsStartAt + 16) {
              tweb = 0;
            } else {
              tweb = 1;
            }
            if (rt::nn(s)->intr_ship > 0) {
              anz = uAuxF::MinL(anz, rt::nn(s)->intr_ship);
            }
            TargetField = rt::nn(s)->tow_ship;
            shipok[j] = false;
          }
          if (tweb > 0 && uVPAData::c.Race[uVPAData::RealShipOwner(j)] != 7) {
            shipok[j] = false;
            continue;
          }
          if (ship == j) {
            return_ = -anz;
            // genau dieses Schiff suche ich
            break;
          }
          if (TargetField < 0) {
            continue;
          }
          // kein Minenlegen, next ship
          field = 0;
          free = 0;
          for (rt::Up f109(i, 1, uVPAData::NUM_MINES); f109.go; f109.next()) {
            m = (*rt::nn(mine2))[i];
            if (m != nullptr && rt::nn(m)->units > 0) {
              r1 = (double)uVPAData::Distance(rt::nn(s)->x, rt::nn(s)->y, rt::nn(m)->x, rt::nn(m)->y);
              // writeln('i:',i,' m-unit:',Trunc(sqrt(m^.units)),' Distance:',distance(s^.x,s^.y,m^.x,m^.y),
              // ' MX:',m^.x,' MY:',m^.y,' Ship: ',s^.ship_id,' SX:',s^.x,' SY:',s^.y,' Inside:',(sqrt(m^.units)>=r1)=TRUE);
              // if (sqrt(m^.units)>=r1) then
              // writeln('in Minefied:', i,' C-F B4:',field,' Lay for:',TargetField,' TWeb: ',tweb,'=',m^.web and 1,
              // ' Dist: ',int(round(r1)),' Owner: ',trace,'=',m^.owner,' Ship:',s^.ship_id);
              if (rt::sqrt_((double)rt::nn(m)->units) >= r1 && tweb == (rt::nn(m)->web & 1) && trace == rt::nn(m)->owner && (TargetField == i || TargetField == 0)) {
                if (field == 0) {
                  field = i;
                  r2 = r1;
                } else if (r1 < r2) {
                  field = i;
                  r2 = r1;
                }
              }
            } else if (free == 0) {
              free = i;
            }
          }
          if (field == 0 && TargetField == 0) {
            field = free;
            if ((*rt::nn(mine2))[free] == nullptr) {
              rt::new_((*rt::nn(mine2))[free]);
            }
            m = (*rt::nn(mine2))[free];
            rt::nn(m)->units = 0;
            // to be filled later
            rt::nn(m)->x = rt::nn(s)->x;
            rt::nn(m)->y = rt::nn(s)->y;
            rt::nn(m)->owner = trace;
            rt::nn(m)->web = tweb;
          }
          if (field == TargetField || (field > 0 && TargetField == 0)) {
            // writeln('Field: ',field,' TF: ',TargetField,' TWeb: ',tweb,' Dist: ',int(round(r2)),
            // ' Units B4: ',Trunc(sqrt(m^.units)),' Anz: ',(anz),' Ship: ',j);
            m = (*rt::nn(mine2))[field];
            UnitsPerTorp = (double)((float)uAuxF::MinL(uVPAData::c.UnitsPerTorpRate[uVPAData::RealShipOwner(j)], uVPAData::c.UnitsPerTorpRate[trace]) / 100.0f) * (hidden ? 0.5 : 1.0);
            rt::nn(m)->units = rt::nn(m)->units + anz * rt::round_(UnitsPerTorp * (double)rt::nn(s)->Tl * (double)rt::nn(s)->Tl);
          }
          if (rt::nn(s)->when > rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[j])->when) {
            rt::nn(s)->TFnum -= anz;
          }
          // Torpedos vermindern fⁿr Temp-Schiffe
          if (field > 0 && (*rt::nn(mine2))[field] != nullptr) {
            shipok[j] = true;
            m1 = (*rt::nn(mine2))[field];
            r1 = rt::sqrt_((double)rt::nn(m1)->units);
            for (rt::Up f110(i, 1, uVPAData::NUM_MINES); f110.go; f110.next()) {
              m = (*rt::nn(mine2))[i];
              if (m != nullptr && !uVPAData::IsAllied(2, rt::nn(m1)->owner, rt::nn(m)->owner) && rt::nn(m1)->web == rt::nn(m)->web) {
                d = rt::sqrt_((double)uVPAData::Distance2(rt::nn(m1)->x, rt::nn(m1)->y, rt::nn(m)->x, rt::nn(m)->y));
                r2 = rt::sqrt_((double)rt::nn(m)->units);
                if (d <= r1 + r2) {
                  anz = 0;
                  if (d < 0.1) {
                    if (r1 < r2) {
                      anz = rt::nn(m1)->units;
                    } else {
                      anz = rt::nn(m)->units;
                    }
                  } else {
                    a = rt::fdiv(r1 * r1 - r2 * r2 + d * d, 2.0 * d);
                    if (a < 0.0) {
                      anz = rt::nn(m1)->units;
                    } else if (a > d) {
                      anz = rt::nn(m)->units;
                    } else {
                      anz = rt::trunc_(r1 * r1 - a * a);
                    }
                  }
                  if (anz > 0) {
                    // Writeln('EX: ',field,' ',i,' ',anz);
                    rt::nn(m1)->units = (i64)rt::nn(m1)->units - anz;
                    rt::nn(m)->units = (i64)rt::nn(m)->units - anz;
                    r1 = rt::sqrt_((double)rt::nn(m1)->units);
                    uScreen::Abs2Scr(rt::nn(m1)->x, rt::nn(m1)->y, xx1, yy1);
                    uScreen::Abs2Scr(rt::nn(m)->x, rt::nn(m)->y, xx, yy);
                    if (ship == 0) {
                      // nur fⁿr Minesim
                      uptcgraph::SetColor(uptcgraph::DarkGray);
                      uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
                      uVPA2::DrawWLine(xx, yy, xx1, yy1, true);
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    if (ship == 0) {                                       // 1.0.22: Campaign: bases lay mines
      uNuRules::BaseLay(*mine2, uAuxF::No);
    }
    // Phase 3: sweep+scoop
    for (rt::Up f111(j, 1, uVPAData::NUM_SHIPS); f111.go; f111.next()) {
      s = (*rt::nn(TempShipsPtr))[j];
      if (s != nullptr) {
        if (rt::nn(s)->when > uVPAData::v.turn - 1 && (rt::nn(s)->fuel > 0 || rt::nn(s)->intr_ship != -1)) {
          if (rt::nn(s)->fuel > 0) {
            if (rt::in(rt::nn(s)->mission, {{2,2}, {uVPAData::c.ExtMissionsStartAt + 3,uVPAData::c.ExtMissionsStartAt + 3}})) {
              sweep1 = (i64)(rt::nn(s)->weapons * rt::nn(s)->Wl) * rt::nn(s)->Wl;
            } else {
              sweep1 = 0;
            }
          } else if (rt::nn(s)->mission < 0) {
            // enemy ship -1 -> no try sweep
            if (rt::nn(s)->hull < 1) {
              sweep1 = 0;
            } else if (rt::nn(s)->Wl < 0) {
              sweep1 = (i64)(uVPAData::v.Hulls[rt::nn(s)->hull].weapons * (rt::nn(s)->intr_ship + 1)) * (rt::nn(s)->intr_ship + 1);
            } else {
              sweep1 = (i64)(uVPAData::v.Hulls[rt::nn(s)->hull].weapons * rt::nn(s)->Wl) * rt::nn(s)->Wl;
            }
          }
          // 1.0.24: planets.nu: carriers of the Colonies sweep with their fighters, with or without beams
          const i16 so = uVPAData::RealShipOwner(j);
          const Bool ftrs = s->fuel > 0 && s->bays > 0 && s->TFnum > 0 && so >= 1 && so <= 11 && uVPAData::c.FighterSweepRate[so] > 0 && (s->mission == 2 || s->mission == uVPAData::c.ExtMissionsStartAt + 3) && (uVPAData::v.Addon.NU || s->weapons > 0);
          if (sweep1 == 0 && !ftrs) {
            continue;
          }
          // no sweep, next ship
          // writeln('ID:',s^.ship_id,' Sweep:',sweep1,' intr:',s^.intr_ship);
          r2 = 0.0;
          // not in ion storm
          for (rt::Up f112(i, 1, 50); f112.go; f112.next()) {
            if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ion[i] != nullptr) {
              {
                auto& w77 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ion[i]));
                r1 = (double)((i64)uVPAData::Distance(rt::nn(s)->x, rt::nn(s)->y, w77.x + rt::round_(rt::sin_((double)w77.heading * 3.141592653589793 / 180.0) * (double)(i32)(w77.warp * w77.warp)), w77.y + rt::round_(rt::cos_((double)w77.heading * 3.141592653589793 / 180.0) * (double)(i32)(w77.warp * w77.warp))) - w77.radius);
              }
              if (r1 < 0.0) {
                r2 = r1;
              }
            }
          }
          i16 px = s->x, py = s->y;                        // 1.0.25: a ship in a storm is dragged first
          uNuRules::SweepFrom(j, px, py);
          for (rt::Up f113(i, 1, uVPAData::NUM_MINES); f113.go; f113.next()) {
            m = (*rt::nn(mine2))[i];
            if (m != nullptr) {
              if (rt::nn(m)->units > 0) {
                r1 = (double)rt::trunc_((double)uVPAData::Distance(px, py, rt::nn(m)->x, rt::nn(m)->y) - rt::sqrt_((double)rt::nn(m)->units));
                // sweep
                // 1.0.22: planets.nu: a storm over the centre of the field stops the beams, not the fighters
                const Bool shut = uNuRules::SweepShut(*m, uAuxF::No);     // 1.0.24: the rule of each host
                const i32 before = m->units;
                {
                  // sweep, not inside ionstorm
                  if (!uVPAData::IsAllied(2, rt::nn(m)->owner, uVPAData::RealShipOwner(j)) && (sweep1 > 0 || ftrs)) {
                    if (shut || sweep1 == 0) {
                    } else if ((rt::nn(m)->web & 1) == 0 && uNuRules::BeamsReach(px, py, *m, m->units, uVPAData::RealShipOwner(j))) {   // 1.0.24: per host
                      // Mines?
                      // 4.1.73: per player
                      rt::nn(m)->units = uAuxF::MaxL(0, rt::nn(m)->units - (i64)sweep1 * uVPAData::PlCfg(uVPAData::c.pSweepRate, uVPAData::c.SweepRate, uVPAData::RealShipOwner(j)));
                      shipok[j] = true;
                    } else if ((m->web & 1) == 1 && uNuRules::BeamsReach(px, py, *m, m->units, uVPAData::RealShipOwner(j))) {
                      // WEBS?
                      // 4.1.73: per player
                      rt::nn(m)->units = uAuxF::MaxL(0, (i64)rt::nn(m)->units - (i32)((i64)sweep1 * uVPAData::PlCfg(uVPAData::c.pWebSweepRate, uVPAData::c.WebSweepRate, uVPAData::RealShipOwner(j))));
                      shipok[j] = true;
                    }
                    if (shut && m->units > 0 && uNuRules::BeamsReach(px, py, *m, m->units, so)) {
                      stormy[i] = true;
                    }
                    if (rt::nn(s)->bays > 0 && uVPAData::c.FighterSweepRate[uVPAData::RealShipOwner(j)] > 0 && !uVPAData::HardenedMines(rt::nn(m)->owner) && !uNuRules::SweepShut(*m, uAuxF::Yes)) {
                      // 4.1.29
                      if ((rt::nn(m)->web & 1) == 0 && r1 <= (double)uVPAData::c.FighterSweepRange[uVPAData::RealShipOwner(j)]) {
                        rt::nn(m)->units = uAuxF::MaxL(0, (i64)rt::nn(m)->units - rt::nn(s)->TFnum * uVPAData::c.FighterSweepRate[uVPAData::RealShipOwner(j)]);
                        shipok[j] = true;
                      }
                      if (uVPAData::c.AllowColoniesSweepWebs && (rt::nn(m)->web & 1) == 1 && r1 <= (double)uVPAData::c.FighterSweepRange[uVPAData::RealShipOwner(j)]) {
                        rt::nn(m)->units = uAuxF::MaxL(0, (i64)rt::nn(m)->units - rt::nn(s)->TFnum * uVPAData::c.FighterSweepRate[uVPAData::RealShipOwner(j)]);
                        shipok[j] = true;
                      }
                    }
                  }
                }
                // scoop
                anz = 0;
                if (m->units < before) {
                  by[i].push_back(j);
                }
                if (uVPAData::IsAllied(2, uVPAData::RealShipOwner(j), rt::nn(m)->owner) && rt::nn(s)->launchers > 0 && r1 <= 0.0 && rt::nn(s)->weapons > 0) {
                  cfree = uVPAData::v.Hulls[rt::nn(s)->hull].cargo - rt::nn(s)->T - rt::nn(s)->D - rt::nn(s)->M - rt::nn(s)->Sup - rt::nn(s)->colonists - rt::nn(s)->TFnum - scooped[j];
                  if (rt::nn(s)->mission == uVPAData::c.ExtMissionsStartAt + 3 && (rt::nn(s)->tow_ship == i || rt::nn(s)->tow_ship == 0)) {
                    if (rt::nn(s)->intr_ship > 0) {
                      anz = uAuxF::MinL(cfree, rt::nn(s)->intr_ship);
                    } else {
                      anz = cfree;
                    }
                  }
                  if (rt::nn(s)->mission == 2 && uVPAData::FCEq(rt::nn(s)->fcode, rt::lit("msc"))) {
                    anz = cfree;
                  }
                  UnitsPerTorp = (double)((float)uAuxF::MinL(uVPAData::c.UnitsPerTorpRate[uVPAData::RealShipOwner(j)], uVPAData::c.UnitsPerTorpRate[rt::nn(m)->owner]) / 100.0f);
                  if (anz > 0) {
                    // writeln('Scoop ',j,' ',i,' ',anz,' ');
                    if ((double)((i64)(anz * rt::nn(s)->Tl) * rt::nn(s)->Tl) * UnitsPerTorp > (double)rt::nn(m)->units) {
                      anz = rt::idiv(rt::nn(m)->units, rt::round_((double)(rt::nn(s)->Tl * rt::nn(s)->Tl) * UnitsPerTorp));
                      rt::nn(m)->units = 0;
                    } else {
                      rt::nn(m)->units = rt::nn(m)->units - anz * rt::round_((double)(rt::nn(s)->Tl * rt::nn(s)->Tl) * UnitsPerTorp);
                    }
                    if (anz > 0) {
                      // writeln('Scoop ',j,' ',i,' ',anz,' ');
                      scooped[j] = scooped[j] + anz;
                      shipok[j] = true;
                      if (rt::nn(s)->when > rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[j])->when) {
                        rt::nn(s)->TFnum += anz;
                      }
                      // Torpedos erh÷hen fⁿr Temp-Schiffe
                      if (ship == j) {
                        return_ += anz;
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    if (ship == 0) {                                       // 1.0.22: Campaign: bases sweep
      uNuRules::BaseSweep(*mine2);
    }
    // Phase 4: Decay is after Lay/Sweep, see Donovans, PHOST before
    if (ship == 0) {
      // nicht mehr fⁿr Scoop-Amount n÷tig, nur noch MineSim Anzeige
      if (!uVPAData::c.PHOST) {
        MineSimDecay();
      }
      // Phase 5: Explosion
      for (rt::Up f114(i, 1, 2046); f114.go; f114.next()) {
        m = (*rt::nn(mine2))[i];
        if (m != nullptr) {
          if ((rt::nn(m)->web & 1) == 0) {
            for (rt::Up f115(j, i + 1, uVPAData::NUM_MINES); f115.go; f115.next()) {
              m1 = (*rt::nn(mine2))[j];
              // 1.0.27: a field that is gone already explodes no more (was -1 units, error 207)
              if (m != nullptr && m->units > 0 && m1 != nullptr && m1->units > 0 && (rt::nn(m1)->web & 1) == 0) {
                if (!uVPAData::IsAllied(2, rt::nn(m)->owner, rt::nn(m1)->owner) && rt::sqrt_((double)rt::nn(m)->units) + rt::sqrt_((double)rt::nn(m1)->units) > (double)uVPAData::Distance(rt::nn(m1)->x, rt::nn(m1)->y, rt::nn(m)->x, rt::nn(m)->y)) {
                  while (m != nullptr && m1 != nullptr) {
                    rt::nn(m)->units -= 1;
                    rt::nn(m1)->units -= 1;
                    if (rt::nn(m)->units <= 0) {
                      m = nullptr;
                    }
                    // Exploded
                    if (rt::nn(m1)->units <= 0) {
                      m1 = nullptr;
                    }
                  }
                }
              }
            }
          }
        }
      }
      for (rt::Up f116(i, 1, uVPAData::NUM_MINES); f116.go; f116.next()) {
        m = (*rt::nn(mine2))[i];
        // Simulated Data
        m1 = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[i];
        // Original Data
        if (m != nullptr) {
          const i32 left = m->units;
          uScreen::Abs2Scr(rt::nn(m)->x, rt::nn(m)->y, xx, yy);
          // SetColor(IIF(showM,RaceColor[owner,_M_],Black));
          uptcgraph::SetColor(uptcgraph::DarkGray);
          uptcgraph::SetTextJustify(uptcgraph::CenterText, uptcgraph::TopText);
          if (uScreen::c.UseSmallFont) {
            uptcgraph::SetTextStyle(uptcgraph::SmallFont, uptcgraph::HorizDir, 4);
          }
          if (rt::nn(m)->units > 0) {
            // 1.0.25: no second decay for PHost any more; phase 1b has it already (both came with VPA 3.73, 17.12.17)
            uVPA2::DrawWCircle(xx, yy, rt::round_(rt::fdiv(rt::sqrt_((double)uAuxF::MaxL(rt::nn(m)->units, 0)) * (double)uScreen::v.ratio2, (double)uScreen::v.ratio1)));
            if (uVPAData::IsAllied(2, uVPAData::v.player, rt::nn(m)->owner)) {
              uVPA2::DrawMark(xx, yy, uptcgraph::DarkGray, uVPAData::mrkPoint);
            } else {
              uVPA2::DrawMark(xx, yy, uptcgraph::DarkGray, uVPAData::mrkSkull);
            }
            uptcgraph::OutTextXY(xx, yy, rt::cat(rt::lit("R: "), rt::sv(uStrF::NStr0(rt::round_(rt::sqrt_((double)uAuxF::MaxL(rt::nn(m)->units, 0)))))));
          } else {
            uVPA2::DrawMark(xx, yy, uptcgraph::DarkGray, uVPAData::mrkCactus);
            uptcgraph::OutTextXY(xx, yy, rt::PStr<255>(rt::lit("Swept Out")));
          }
          if (!by[i].empty() || stormy[i]) {               // 1.0.24: units left and the ships that sweep, in their order
            std::string a = left > 0 ? std::to_string(left) + " units" : "";
            for (size_t k = 0; k < by[i].size(); k++) {
              if (k == 5) {
                a += " +" + std::to_string(by[i].size() - k);
                break;
              }
              a += (a.empty() ? "S" : k == 0 ? ": S" : " S") + std::to_string(by[i][k]);
            }
            if (stormy[i]) {
              a += a.empty() ? "storm" : ", storm";
            }
            uptcgraph::SetColor(uptcgraph::LightGray);
            uptcgraph::OutTextXY(xx, yy + 9, rt::PStr<255>(rt::SV(a.data(), (i32)a.size())));
          }
          // if (i=39) or (i=105) then write(i,' ',TTurn^.data^.mines[i]^.units,' ',m^.units,' ',m^.web,
          // ' ',m^.web and 1,' // '); Quapla
          uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
          if (uScreen::c.UseSmallFont) {
            uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
          }
          uptcgraph::SetColor(uptcgraph::Black);
          if (m1 != nullptr) {
            // Clear old Minefiled Data on Sceen
            if ((rt::nn(m)->web & 1) == 0) {
              rt::nn(m)->units = rt::trunc_((double)((float)rt::nn(m1)->units * (100.0f - (float)uVPAData::PlCfg(uVPAData::c.pMineDecayRate, uVPAData::c.MineDecayRate, rt::nn(m)->owner)) / 100.0f));
            } else {
              rt::nn(m)->units = rt::trunc_((double)((float)rt::nn(m1)->units * (100.0f - (float)uVPAData::PlCfg(uVPAData::c.pWebMineDecayRate, uVPAData::c.WebMineDecayRate, rt::nn(m)->owner)) / 100.0f));
            }
            uVPA2::DrawWCircle(xx, yy, rt::round_(rt::fdiv(rt::sqrt_((double)uAuxF::MaxL(rt::nn(m)->units, 0)) * (double)uScreen::v.ratio2, (double)uScreen::v.ratio1)));
          }
        }
      }
      for (rt::Up f117(i, 1, uVPAData::NUM_SHIPS); f117.go; f117.next()) {
        if (!shipok[i]) {
          s = (*rt::nn(TempShipsPtr))[i];
          uScreen::Abs2Scr(rt::nn(s)->x, rt::nn(s)->y, xx, yy);
          uVPA2::DrawMark(xx, yy, uptcgraph::DarkGray, uVPAData::mrkFlag);
        }
      }
      uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
      uVPA2::DrawMap(uAuxF::No);
      uMouse::c.MouseDisabled = false;
      uScreen::MouseOn();
    }
    // End Ship=0
    for (rt::Up f118(i, 1, uVPAData::NUM_MINES); f118.go; f118.next()) {
      if ((*rt::nn(mine2))[i] != nullptr) {
        rt::freemem((void*)(*rt::nn(mine2))[i]);
      }
    }
    rt::freemem((void*)mine2);
    // writeln('Ship ',j,' Scooped: ',scooped[j],' Return: ',return,' ');
    uBuilding::c.MyMineSim[2] = return_;
    MineSim_r = return_;
    return MineSim_r;
  }
};
i16 MineSim(i16 ship, uBuilding::shipTable* TempShipsPtr) {
  MineSim_F f_{ship, TempShipsPtr};
  return f_.run();
}

i16 ShowMinesim(i16 ship) {
  uBuilding::shipTable* Ships;
  i16 i;
  uVPAData::SRec* h1;
  i16 ShowMinesim_r;
  // alocate and copy all ships
  uVPAData::CheckMem((int)sizeof(uBuilding::shipTable));
  rt::getmem(Ships, (int)sizeof(uBuilding::shipTable));
  for (rt::Up f119(i, 1, uVPAData::NUM_SHIPS); f119.go; f119.next()) {
    h1 = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
    if (h1 != nullptr) {
      rt::new_((*rt::nn(Ships))[i]);
      (*rt::nn((*rt::nn(Ships))[i])) = (*rt::nn(h1));
      if (rt::nn((*rt::nn(Ships))[i])->owner == uVPAData::v.player && rt::nn((*rt::nn(Ships))[i])->mission >= 900) {
        // 4.0.27: the real mission; the megacredits are off the ship already
        rt::nn((*rt::nn(Ships))[i])->mission -= 900;
        rt::nn((*rt::nn(Ships))[i])->tow_ship = 0;
      }
      if (rt::nn((*rt::nn(Ships))[i])->when == uVPAData::c.today) {
        rt::nn((*rt::nn(Ships))[i])->when = uVPAData::c.today + 1;
      }
    } else {
      (*rt::nn(Ships))[i] = nullptr;
    }
  }
  ShowMinesim_r = uBuilding::MineSim(ship, Ships);
  // dealocate ships
  for (rt::Up f120(i, 1, uVPAData::NUM_SHIPS); f120.go; f120.next()) {
    if ((*rt::nn(Ships))[i] != nullptr) {
      rt::freemem((void*)(*rt::nn(Ships))[i]);
    }
  }
  rt::freemem((void*)Ships);
  return ShowMinesim_r;
}

void init_() {
}

void fini_() {
}
void reset_() {
  rt::reinit(v);
  rt::reinit(c);
  rt::reinit(pv);
  rt::reinit(pc);
}
}}
