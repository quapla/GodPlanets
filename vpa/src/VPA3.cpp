// Part of GodPlanets. First version translated from vpa64/src/vpa/vpa3.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// *******************************************************************
// * VPA3.PAS - Main Part Actions
// *
// * $Id: vpa3.pas,v 1.60 2016/06/25 05:20:07 sfplanets Exp $
// *
// *******************************************************************
#include <vector>
#include <functional>
#include "VPA3.h"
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
#include "VCS.h"
#include "VHLP.h"
#include "VPA.h"
#include "VPA2.h"
#include "NuRules.h"
#include "VPA4.h"
#include "VPACC.h"
#include "VPAData.h"
#include "VPAExit.h"
#include "VPAInit.h"
namespace GodPlanet {
namespace uVPA3 {
C_ c;
constexpr int showW19 = 1;
constexpr int showWgrav = 2;
constexpr int showWmax = 4;
constexpr int showWmaxG = 8;
constexpr int showWallP = 16;
constexpr int showWallS = 32;
constexpr int showWon = 128;
constexpr int showYN = 1;
constexpr int showYT = 2;
constexpr int showYD = 4;
constexpr int showYM = 8;
constexpr int showYS = 16;
constexpr int showYC = 32;
constexpr int showYSC = 64;
constexpr int showYNAT = 128;
constexpr int showYAll = 255;
constexpr rt::SV Sshow = rt::lit("Add    ");
constexpr rt::SV Srem = rt::lit("Remove ");
constexpr rt::SV SonP = rt::lit(" on Planet");
constexpr rt::SV SN = rt::lit("Neutronium");
constexpr rt::SV ST = rt::lit("Tritanium");
constexpr rt::SV SD = rt::lit("Duranium");
constexpr rt::SV SM = rt::lit("Molybdenum");
constexpr rt::SV SS = rt::lit("Supplies");
constexpr rt::SV SC = rt::lit("Money");
using SArray = rt::Arr<rt::Arr<i16,1,12>,1,3>;
using MFDarr = rt::Arr<i16,0,2>;
using TLarr = rt::Arr<i16,0,3>;
i16 SelectShip(i16 x, i16 y, Bool myonly, Bool forclone, Bool ask = false);   // ask: the list for a single ship, too
void MoreInfoOnMinefield(i32 Y0, i32 units);
Bool NuBaseHere();
Bool NuMissionOK(i16 m, uVPAData::SRec* sh, i16 race, Bool atplanet, Bool othership);
void ChgSupplies(i32 amt);
void ChgFunds(i32 amt);
void SellSupplies(i32 amt);
i32 SoldSupp(i16 id);
Bool NuTradeStationNear(i16 pid);
Bool NuOrderOK(i16 o, i16 pid);
rt::PStr<255> BaseOrdText(i16 o);
void BaseOrdHelp();
i16 TFBuilt(i16 id, u8 tlv);
void BuyTF(i16 y0, u8 c_, u8 tlv, i16 limit, i16& TFn, uVPAData::xtype xt, u16 xn);
i16 Min20(i32 l);
void Shipment(uVPA3::SArray& a, i16 x1, i16 x2, i16 xa, i16 y, u8 c2, u8 lr, uVPAData::xtype xt, Bool chgburn, Bool showpop);
Bool SameOwner(i16 r1, i16 r2);
#pragma pack(push,1)
struct PV {
  rt::Arr<i16,1,30> BOrd;
  i16 BOrdN;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  rt::Arr<rt::PStr<10>,0,3> BaseOrdText_Res = {{rt::PStr<10>(rt::lit("duranium")), rt::PStr<10>(rt::lit("tritanium")), rt::PStr<10>(rt::lit("molybdenum")), rt::PStr<10>(rt::lit("supplies"))}};
};
#pragma pack(pop)
static PC pc;

void CalcTaxes() {
  uVPAData::PRec* p;
  void* ip;
  i32 is;
  rt::PStr<7> s;
  rt::PStr<7> s1;
  i16 tax;
  i16 gv;
  i32 l;
  i32 nt;
  i32 cl;
  i16 kr;
  i16 a;
  i16 tr;
  double hc;
  p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[uVPAData::c.lock & uVPAData::LockLo];
  if ((((p == nullptr || rt::nn(p)->Nrace == -1) || rt::nn(p)->natives == -1) || rt::nn(p)->Ngovt == -1) || rt::nn(p)->Nrace == 0) {
    return;
  }
  // MouseOff;
  uMouse::c.MouseDisabled = true;
  is = uptcgraph::ImageSize(uScreen::MX0, 168, uScreen::SRX, 183);
  uVPAData::UnLockReservedMemory(is);
  rt::getmem(ip, is);
  uptcgraph::GetImage(uScreen::MX0, 168, uScreen::SRX, 183, (void*)ip);
  uScreen::Clear(uScreen::MX0, 168, uScreen::SRX, 183);
  uptcgraph::SetColor(uptcgraph::LightGray);
  uptcgraph::OutTextXY(uScreen::MX0, 168, rt::PStr<255>(rt::lit(" Taxes   :")));
  uptcgraph::OutTextXY(uScreen::MX0, 176, rt::PStr<255>(rt::lit(" Money   :")));
  {
    auto& w1 = (*rt::nn(p));
    nt = w1.natives;
    gv = w1.Ngovt;
    hc = (500.0 - rt::sqrt_((double)nt) - (double)((w1.factories + w1.mines) / 2) + (double)(50 * gv)) / 100.0;
    tax = uAuxF::IIF(w1.Ntax > 0, w1.Ntax, uVPAData::Ceil((float)(((double)(30 + rt::trunc_(hc)) + hc) / 0.85)));
    cl = w1.colonists;
    if (cl == -1) {
      cl = 0;
    }
    kr = uAuxF::IIF(w1.Nrace == 5, 0, uAuxF::IIF(w1.Nrace == 6, 2, 1));
    tr = uVPAData::c.TaxRate[uAuxF::IIF(rt::nn(p)->owner <= 0, uVPAData::v.player, rt::nn(p)->owner)];
  }
  do {
    uScreen::Clear(uScreen::MX0 + uScreen::PVal, 168, uScreen::SRX, 183);
    uptcgraph::SetColor(uptcgraph::LightGray);
    rt::str(rt::fi(tax, 3), s);
    uptcgraph::OutTextXY(uScreen::MX0 + uScreen::PVal, 168, rt::cat(rt::sv(s), rt::lit("% >")));
    l = rt::round_(uVPAData::NatTaxMC(nt, tax, uVPAData::NatPctNext(uVPAData::c.lock & uVPAData::LockLo, gv)));
    rt::str(rt::fi((i64)l * tr / 100 * kr), s);
    s1.len = 0;
    if (l > cl) {
      rt::str(rt::fi((i64)cl * tr / 100 * kr), s1);
      rt::sassign(s1, rt::cat(rt::lit("("), rt::sv(s1), rt::lit(")")));
    }
    uptcgraph::OutTextXY(uScreen::MX0 + uScreen::PVal, 176, rt::cat(rt::sv(s), rt::lit(" "), rt::sv(s1)));
    rt::sassign(s, rt::sv(uScreen::GetStr(uScreen::MX0 + uScreen::PVal + 48, 168, 3)));
    if (rt::as<u8>(s) > 0) {
      rt::val(rt::sv(s), tax, a);
    }
  } while (!(rt::as<u8>(s) == 0));
  uptcgraph::PutImage(uScreen::MX0, 168, (void*)ip, uptcgraph::NormalPut);
  rt::freemem((void*)ip);
  uVPAData::LockReservedMemory();
  uMouse::c.MouseDisabled = false;
}

i16 SelectShip(i16 x, i16 y, Bool myonly, Bool forclone, Bool ask) {
  uVPAData::SRec* h;
  i16 i;
  i16 k;
  i16 k0;
  i16 n;
  rt::PStr<4> ns;
  rt::PStr<45> s;
  i16 first = 1;
  i16 sh;
  i16 SelectShip_r;
  uScreen::NewMenu();
  uVPAData::UnLockReservedMemory(uScreen::MenuSize(uScreen::MX0, 378, uScreen::SRX - 8, 10, uAuxF::Yes));
  sh = 0;
  k = 0;
  k0 = 0;
  n = 0;
  for (rt::Up f1(i, 1, uVPAData::NUM_SHIPS); f1.go; f1.next()) {
    if (uVPAData::ShipIsHere(i, x, y)) {
      h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
      ++k;
      if ((h == uVPAData::v.lship || (myonly && rt::nn(h)->owner != uVPAData::v.player)) || (forclone && (rt::nn(h)->owner != uVPAData::v.player || uVPAData::OwnShipDesign(uVPAData::v.player, rt::nn(h)->hull)))) {
        uScreen::AddMenuItem(rt::PStr<50>(rt::lit("    ---")), uScreen::c.cSInfo, uAuxF::No);
      } else {
        if (rt::nn(h)->hull != -1) {
          if (rt::nn(h)->owner == uVPAData::v.player) {
            rt::sassign(s, rt::sv(uVPA2::ListName(*h, i)));
          } else {
            rt::sassign(s, uVPAData::v.HullName30[rt::nn(h)->hull].len > 0 ? rt::sv(uVPAData::v.HullName30[rt::nn(h)->hull]) : rt::sv(uVPAData::v.Hulls[rt::nn(h)->hull].name));
          }
        } else if (rt::nn(h)->mass != -1) {
          rt::sassign(s, rt::cat(rt::lit("\?\?\? ("), rt::sv(uStrF::NStr0(rt::nn(h)->mass)), rt::lit("kt)")));
        } else {
          rt::sassign(s, rt::lit("\?\?\?"));
        }
        rt::sassign(ns, rt::cat(rt::sv(uStrF::NStr(i)), rt::lit("   ")));
        uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::sv(ns), rt::sv(s))), uScreen::v.RaceColor[rt::nn(h)->owner][uScreen::_S_], uAuxF::No);
        k0 = k;
        if (n == 0) {
          first = k;
        }
        ++n;
      }
    }
  }
  if (n == 0 || (n < 2 && !ask)) {
    sh = k0;
  } else {
    uScreen::ChooseMenu(uScreen::MX0, 378, uScreen::MX0, uScreen::SRX - 8, 10, uScreen::c.cSInfo, uptcgraph::Yellow, first, uAuxF::No, uAuxF::Yes, -1);
    if (uScreen::v.MenuKey != 27 && rt::cmp(rt::sv(uScreen::v.MenuString), rt::lit("    ---")) != 0) {
      sh = uScreen::v.MenuValue;
    }
  }
  uScreen::NewMenu();
  uVPAData::LockReservedMemory();
  if (sh != 0) {
    sh = uVPA2::GoToShipXY(h, x, y, sh) & uVPAData::LockLo;
  }
  SelectShip_r = sh;
  return SelectShip_r;
}

void FindPlanet() {
  rt::PStr<20> s;
  u16 i;
  i16 a;
  uVPA2::MouseMove();
  // MouseOff;
  uMouse::c.MouseDisabled = true;
  uScreen::ClearInfo();
  uptcgraph::SetColor(uptcgraph::White);
  uptcgraph::OutTextXY(uScreen::MX0, 72, rt::PStr<255>(rt::lit("Find which planet:")));
  rt::sassign(s, rt::sv(uScreen::GetStr(uScreen::MX0, 88, 18)));
  uMouse::c.MouseDisabled = false;
  // MouseOn;
  if (rt::empty(s)) {
    uScreen::Clear(uScreen::MX0, 70, uScreen::SRX, 111);
  } else {
    if (rt::in(s[1], {{'0','9'}})) {
      rt::val(rt::sv(s), i, a);
    } else {
      i = uVPAData::PSearchNm(s);
    }
    if ((i <= 0 || i > uVPAData::NUM_PLANETS) || rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][1] == -1) {
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::OutTextXY(uScreen::MX0, 104, rt::PStr<255>(rt::lit("Planet not found")));
    } else {
      // CenterMap(Planets[i].x,Planets[i].y,No);
      uVPAData::c.force = i | uVPAData::LockP;
      uScreen::c.ForceKey = 13;
    }
  }
}

void FindShip() {
  rt::PStr<20> s;
  uVPAData::SRec* h;
  i16 a;
  i16 i;
  uVPA2::MouseMove();
  // MouseOff;
  uMouse::c.MouseDisabled = true;
  uScreen::ClearInfo();
  uptcgraph::SetColor(uptcgraph::White);
  uptcgraph::OutTextXY(uScreen::MX0, 72, rt::PStr<255>(rt::lit("Find which ship:")));
  rt::sassign(s, rt::sv(uScreen::GetStr(uScreen::MX0, 88, 18)));
  uMouse::c.MouseDisabled = false;
  // MouseOn;
  h = nullptr;
  if (rt::empty(s)) {
    uScreen::Clear(uScreen::MX0, 70, uScreen::SRX, 111);
  } else {
    if (rt::in(s[1], {{'0','9'}})) {
      rt::val(rt::sv(s), i, a);
      if (i >= 1 && i <= uVPAData::NUM_SHIPS) {
        h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
      }
    } else {
      for (rt::Up f2(i, 1, uVPAData::NUM_SHIPS); f2.go; f2.next()) {
        h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
        if (h != nullptr && rt::nn(h)->when == uVPAData::v.turn && uStrF::StrCmp(rt::PStr<40>(rt::sv(rt::nn(h)->name)), rt::PStr<40>(rt::sv(s)), rt::as<u8>(s))) {
          break;
        } else {
          h = nullptr;
        }
      }
    }
    if (h == nullptr) {
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::OutTextXY(uScreen::MX0, 104, rt::PStr<255>(rt::lit("Ship not found")));
    } else {
      // CenterMap(h^.x,h^.y,No);
      uVPAData::c.force = i | uVPAData::LockS;
      uScreen::c.ForceKey = 13;
    }
  }
}

void GoTurn() {
  rt::PStr<20> s;
  i16 a;
  i16 n_turn;
  uVPA2::MouseMove();
  // MouseOff;
  uMouse::c.MouseDisabled = true;
  uScreen::ClearInfo();
  uptcgraph::SetColor(uptcgraph::White);
  uptcgraph::OutTextXY(uScreen::MX0, 72, rt::cat(rt::lit("Goto turn:["), rt::sv(uStrF::NStr0(rt::nn(uVPAData::c.TRoot)->turn)), rt::lit("-"), rt::sv(uStrF::NStr0(uVPAData::c.today)), rt::lit("]")));
  rt::sassign(s, rt::sv(uScreen::GetStr(uScreen::MX0, 88, 18)));
  uMouse::c.MouseDisabled = false;
  // MouseOn;
  if (rt::empty(s)) {
    uScreen::Clear(uScreen::MX0, 70, uScreen::SRX, 111);
  } else {
    if (rt::in(s[1], {{'0','9'}})) {
      rt::val(rt::sv(s), n_turn, a);
    }
  }
  uScreen::ClearInfo();
  if (n_turn >= rt::nn(uVPAData::c.TRoot)->turn && n_turn <= uVPAData::c.today) {
    uVPAData::SetTurn(n_turn);
    uVPA3::TimeShift(0);
  }
}

void DrawUserCircle() {
  rt::PStr<20> s;
  i16 r;
  i16 a;
  uVPA2::MouseMove();
  // MouseOff;
  uMouse::c.MouseDisabled = true;
  uScreen::ClearInfo();
  uptcgraph::SetColor(uptcgraph::White);
  uptcgraph::OutTextXY(uScreen::MX0, 72, rt::PStr<255>(rt::lit("Radius (LY):")));
  uptcgraph::SetColor(uptcgraph::LightGray);
  uptcgraph::OutTextXY(uScreen::MX0, 88, rt::PStr<255>(rt::sv(uStrF::NStr(uVPA2::c.radius0))));
  rt::sassign(s, rt::sv(uScreen::GetStr(uScreen::MX0, 88, 18)));
  uScreen::MouseOff();
  uScreen::Clear(uScreen::MX0, 70, uScreen::SRX, 111);
  rt::val(rt::sv(s), r, a);
  if (r >= 0) {
    if (r > 0) {
      uVPA2::c.radius0 = r;
    }
    uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
    uptcgraph::SetColor(uptcgraph::DarkGray);
    uVPA2::DrawWCircle(uMouse::v.MouseX, uMouse::v.MouseY, rt::idiv((i32)uVPA2::c.radius0 * uScreen::v.ratio2, uScreen::v.ratio1));
    uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
    uVPA2::DrawMap(uAuxF::No);
  }
  uMouse::c.MouseDisabled = false;
  uScreen::MouseOn();
}

// draw circles for range of a ship - i.e. how far it can travel in 1-4 turns.
// If a planet is selected, assume warp 9, otherwise the max safe speed.
void DrawRange() {
  i16 lWarp;
  if ((uVPAData::v.lship == nullptr || rt::nn(uVPAData::v.lship)->El < 1) || rt::nn(uVPAData::v.lship)->El > 9) {
    lWarp = 9;
  } else {
    lWarp = uVPAData::GetSafeWarp(rt::nn(uVPAData::v.lship)->El);
  }
  uScreen::MouseOff();
  uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
  uptcgraph::SetColor(uptcgraph::DarkGray);
  uVPA2::DrawWCircle(uMouse::v.MouseX, uMouse::v.MouseY, rt::idiv((i64)(i32)(lWarp * lWarp) * uScreen::v.ratio2, uScreen::v.ratio1));
  uVPA2::DrawWCircle(uMouse::v.MouseX, uMouse::v.MouseY, rt::idiv((i64)(i32)((i64)(2 * lWarp) * lWarp) * uScreen::v.ratio2, uScreen::v.ratio1));
  uVPA2::DrawWCircle(uMouse::v.MouseX, uMouse::v.MouseY, rt::idiv((i64)(i32)((i64)(3 * lWarp) * lWarp) * uScreen::v.ratio2, uScreen::v.ratio1));
  uVPA2::DrawWCircle(uMouse::v.MouseX, uMouse::v.MouseY, rt::idiv((i64)(i32)((i64)(4 * lWarp) * lWarp) * uScreen::v.ratio2, uScreen::v.ratio1));
  uVPA2::DrawWCircle(uMouse::v.MouseX, uMouse::v.MouseY, rt::idiv((i64)(i32)((i64)(5 * lWarp) * lWarp) * uScreen::v.ratio2, uScreen::v.ratio1));
  uVPA2::DrawWCircle(uMouse::v.MouseX, uMouse::v.MouseY, rt::idiv((i64)(i32)((i64)(6 * lWarp) * lWarp) * uScreen::v.ratio2, uScreen::v.ratio1));
  uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
  uVPA2::DrawMap(uAuxF::No);
  uScreen::MouseOn();
}

void DrawHYPCircles() {
  uScreen::MouseOff();
  uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
  uptcgraph::SetColor(uptcgraph::DarkGray);
  // This restriction no longer applies in current hosts.
  // if SWPlan and not PHOST then
  // DrawWCircle(MouseX,MouseY,long(350)*ratio2 div ratio1)
  // else
  {
    uVPA2::DrawWCircle(uMouse::v.MouseX, uMouse::v.MouseY, rt::idiv(340 * uScreen::v.ratio2, uScreen::v.ratio1));
    uVPA2::DrawWCircle(uMouse::v.MouseX, uMouse::v.MouseY, rt::idiv(360 * uScreen::v.ratio2, uScreen::v.ratio1));
    if (uVPAData::v.Addon.Unity) {
      uVPA2::DrawWCircle(uMouse::v.MouseX, uMouse::v.MouseY, rt::idiv(690 * uScreen::v.ratio2, uScreen::v.ratio1));
    }
    // AHP Jump in Unity
    if (uVPAData::v.Addon.Unity) {
      uVPA2::DrawWCircle(uMouse::v.MouseX, uMouse::v.MouseY, rt::idiv(710 * uScreen::v.ratio2, uScreen::v.ratio1));
    }
  }
  uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
  uVPA2::DrawMap(uAuxF::No);
  uScreen::MouseOn();
}

void MoreInfoOnMinefield(i32 Y0, i32 units) {
  rt::PStr<12> s;
  rt::PStr<12> s1;
  double p;
  double safe1;
  double safe2;
  i32 rr;
  // More info
  // Sweep with beam number 10 (best ones)
  uptcgraph::OutTextXY(uScreen::MX0, (i64)Y0 + 8, rt::PStr<255>(rt::lit("To sweep use:")));
  p = rt::fdiv((double)units, (double)(100 * uVPAData::c.SweepRate));
  if (p != (double)rt::trunc_(p)) {
    p = (double)((float)rt::trunc_(p) + 1.0f);
  } else {
    p = (double)rt::trunc_(p);
  }
  rt::str(rt::fr(p, 5, 0), s);
  uptcgraph::OutTextXY(uScreen::MX0, (i64)Y0 + 16, rt::cat(rt::sv(s), rt::lit(" x "), rt::sv(uVPAData::v.Beams[10].name)));
  // Safe travel with warp =9 to center probability
  rr = rt::trunc_(rt::sqrt_(uNuRules::FieldR2(units, 0)));
  uptcgraph::OutTextXY(uScreen::MX0, (i64)Y0 + 32, rt::cat(rt::sv(uStrF::NStr(rr)), rt::lit(" LY travel prob")));
  p = (double)((100.0f - (float)uVPAData::c.MineHitOdds * (float)uNuRules::MineDensity(units, uAuxF::No)) / 100.0f);
  safe1 = rt::exp_((double)rr * rt::ln_(p));
  p = (double)((100.0f - (float)uNuRules::CloakOdds() * (float)uNuRules::MineDensity(units, uAuxF::No)) / 100.0f);
  safe2 = rt::exp_((double)rr * rt::ln_(p));
  rt::str(rt::fr(safe1 * 100.0, 5, 2), s);
  rt::str(rt::fr(safe2 * 100.0, 5, 2), s1);
  uptcgraph::OutTextXY(uScreen::MX0, (i64)Y0 + 40, rt::cat(rt::sv(s), rt::lit("% ("), rt::sv(s1), rt::lit("%)")));
  // Next turn decay
  p = (double)((float)units * (100.0f - (float)uVPAData::c.MineDecayRate) / 100.0f);
  p = (double)rt::trunc_(p);
  uptcgraph::OutTextXY(uScreen::MX0, (i64)Y0 + 56, rt::PStr<255>(rt::lit("Next turn     diff")));
  uptcgraph::OutTextXY(uScreen::MX0, (i64)Y0 + 64, rt::cat(rt::lit("Radius: "), rt::sv(uStrF::NStr0(rt::trunc_(rt::sqrt_((double)uAuxF::MaxL(rt::trunc_(p), 0)))))));
  rt::str(rt::fi(rr - rt::trunc_(rt::sqrt_((double)uAuxF::MaxL(rt::trunc_(p), 0))), 2), s);
  uptcgraph::OutTextXY(uScreen::MX0 + 128, (i64)Y0 + 64, rt::PStr<255>(rt::sv(s)));
  uptcgraph::OutTextXY(uScreen::MX0, (i64)Y0 + 72, rt::cat(rt::lit("Units : "), rt::sv(uStrF::NStr0(rt::trunc_(p)))));
  rt::str(rt::fi(units - rt::trunc_(p), 4), s);
  uptcgraph::OutTextXY(uScreen::MX0 + 112, (i64)Y0 + 72, rt::PStr<255>(rt::sv(s)));
  // now web
  uptcgraph::OutTextXY(uScreen::MX0, (i64)Y0 + 96, rt::PStr<255>(rt::lit("Web mines:")));
  uptcgraph::OutTextXY(uScreen::MX0, (i64)Y0 + 112, rt::PStr<255>(rt::lit("To sweep use:")));
  p = rt::fdiv((double)units, (double)(100 * uVPAData::c.WebSweepRate));
  if (p != (double)rt::trunc_(p)) {
    p = (double)((float)rt::trunc_(p) + 1.0f);
  } else {
    p = (double)rt::trunc_(p);
  }
  rt::str(rt::fr(p, 5, 0), s);
  uptcgraph::OutTextXY(uScreen::MX0, (i64)Y0 + 120, rt::cat(rt::sv(s), rt::lit(" x "), rt::sv(uVPAData::v.Beams[10].name)));
  // Safe travel with warp =9 to center probability
  rr = rt::trunc_(rt::sqrt_((double)uAuxF::MaxL(units, 0)));
  uptcgraph::OutTextXY(uScreen::MX0, (i64)Y0 + 136, rt::cat(rt::sv(uStrF::NStr(rr)), rt::lit(" LY travel prob")));
  p = (double)((100.0f - (float)uVPAData::c.WebMineHitOdds) / 100.0f);
  safe1 = rt::exp_((double)rr * rt::ln_(p));
  p = (double)((100.0f - (float)uVPAData::c.WebMineHitOdds) / 100.0f);
  safe2 = rt::exp_((double)rr * rt::ln_(p));
  rt::str(rt::fr(safe1 * 100.0, 5, 2), s);
  rt::str(rt::fr(safe2 * 100.0, 5, 2), s1);
  uptcgraph::OutTextXY(uScreen::MX0, (i64)Y0 + 144, rt::cat(rt::sv(s), rt::lit("% ("), rt::sv(s1), rt::lit("%)")));
  // Next turn decay
  p = (double)((float)units * (100.0f - (float)uVPAData::c.WebMineDecayRate) / 100.0f);
  p = (double)rt::trunc_(p);
  uptcgraph::OutTextXY(uScreen::MX0, (i64)Y0 + 160, rt::PStr<255>(rt::lit("Next turn     diff")));
  uptcgraph::OutTextXY(uScreen::MX0, (i64)Y0 + 168, rt::cat(rt::lit("Radius: "), rt::sv(uStrF::NStr0(rt::trunc_(rt::sqrt_((double)uAuxF::MaxL(rt::trunc_(p), 0)))))));
  rt::str(rt::fi(rr - rt::trunc_(rt::sqrt_((double)uAuxF::MaxL(rt::trunc_(p), 0))), 2), s);
  uptcgraph::OutTextXY(uScreen::MX0 + 128, (i64)Y0 + 168, rt::PStr<255>(rt::sv(s)));
  uptcgraph::OutTextXY(uScreen::MX0, (i64)Y0 + 176, rt::cat(rt::lit("Units : "), rt::sv(uStrF::NStr0(rt::trunc_(p)))));
  rt::str(rt::fi(units - rt::trunc_(p), 4), s);
  uptcgraph::OutTextXY(uScreen::MX0 + 112, (i64)Y0 + 176, rt::PStr<255>(rt::sv(s)));
}

void AdjustMinefieldUnits() {
}

void AdjustMinefieldRadius() {
  u8 ow;
  i16 r;
  i16 yy;
  uVPAData::MRec* m;
  u16 number;
  rt::PStr<12> s;
  u8 c_;
  i16 n;
  i16 i;
  i16 _Y0;
  i16 _X0;
  double p;
  double nt;
  i32 decay_units;
  i32 sub_units;
  i32 target_units;
  i16 owner;
  i16 gg;
  if (uVPAData::c.ltype != uVPAData::LockM) {
    return;
  }
  // FOR i:=1 TO 11 DO
  // AddMenuItem(Elf[i] + SpacerStr + RaceName[i], 7, FALSE);
  // i := SimpleListbox('Choose race', 200, 11, gg);
  number = uVPAData::c.lock & uVPAData::LockLo;
  m = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[number];
  if (m != nullptr) {
    {
      auto& w2 = (*rt::nn(m));
      ow = uVPAData::c.Race[w2.owner];
      // MouseMove;
      uMouse::c.MouseDisabled = true;
      uScreen::ClearInfo();
      r = rt::round_(rt::sqrt_(uNuRules::FieldR2(w2.units, w2.web)));
      // from vpa2.pas
      uptcgraph::SetColor(uptcgraph::White);
      if ((w2.web & 2) == 2 && w2.owner == 12) {
        rt::sassign(s, rt::lit("Someone's"));
      } else {
        rt::sassign(s, rt::sv(uVPAData::v.RaceName[w2.owner]));
      }
      uptcgraph::OutTextXY(uScreen::MX0, 72, rt::PStr<255>(rt::sv(s)));
      if ((w2.web & 1) == 0) {
        rt::sassign(s, rt::lit("field "));
      } else {
        rt::sassign(s, rt::lit("WEB "));
      }
      uptcgraph::OutTextXY(uScreen::MX0, 80, rt::cat(rt::lit("mine "), rt::sv(s), rt::sv(uStrF::NStr(number))));
      uptcgraph::SetColor(uptcgraph::LightGray);
      if (w2.when == uVPAData::v.turn) {
        uptcgraph::OutTextXY(uScreen::MX0, 88, rt::PStr<255>(rt::lit("(now)")));
      } else {
        uptcgraph::OutTextXY(uScreen::MX0, 88, rt::cat(rt::lit("("), rt::sv(uStrF::NStr(uVPAData::v.turn - w2.when)), rt::sv(uStrF::Proper(uVPAData::v.turn - w2.when, rt::PStr<20>(rt::lit(" turn")))), rt::lit(" ago)")));
      }
      c_ = uScreen::v.RaceColor[w2.owner][uScreen::_M_];
      uptcgraph::SetColor(c_);
      uptcgraph::OutTextXY(uScreen::MX0, 104, rt::cat(rt::lit("Center:("), rt::sv(uStrF::NStr0(w2.x)), rt::lit(","), rt::sv(uStrF::NStr0(w2.y)), rt::lit(")")));
      uptcgraph::OutTextXY(uScreen::MX0, 112, rt::cat(rt::lit("Radius: "), rt::sv(uStrF::NStr0(rt::round_(rt::sqrt_(uNuRules::FieldR2(w2.units, w2.web)))))));
      rt::sassign(s, rt::sv(uStrF::NStr00(w2.units, rt::PStr<20>(rt::lit("SWEPT OUT")))));
      if ((w2.web & 2) == 2 && w2.units > 0) {
        rt::sassign(s, rt::cat(rt::lit("\367"), rt::sv(s)));
      }
      uptcgraph::OutTextXY(uScreen::MX0, 120, rt::cat(rt::lit("Units : "), rt::sv(s)));
      // end
      // M.O.T.
      uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
      if (w2.units > 0) {
        n = rt::round_(rt::sqrt_(uNuRules::FieldR2(w2.units, w2.web)));
      } else {
        n = 0;
      }
      _Y0 = 160;
      _X0 = uScreen::SRX + 1 - 80;
      i = 999;
      p = (double)((float)w2.units * (100.0f - (float)uAuxF::IIF((w2.web & 1) == 0, uVPAData::PlCfg(uVPAData::c.pMineDecayRate, uVPAData::c.MineDecayRate, w2.owner), uVPAData::PlCfg(uVPAData::c.pWebMineDecayRate, uVPAData::c.WebMineDecayRate, w2.owner))) / 100.0f);
      // 4.1.73: per player
      decay_units = rt::trunc_(p);
      target_units = (i32)n * (i32)n;
      uptcgraph::OutTextXY(uScreen::MX0, 128, rt::cat(rt::lit("Decay : "), rt::sv(uStrF::NStr0((i64)w2.units - decay_units))));
      uptcgraph::OutTextXY(uScreen::MX0, 144, rt::PStr<255>(rt::lit(" REQUESTED")));
      uptcgraph::OutTextXY(uScreen::MX0, _Y0, rt::cat(rt::lit("Radius: "), rt::sv(uStrF::NStr0(rt::trunc_(rt::sqrt_(uNuRules::FieldR2(w2.units, w2.web)))))));
      uptcgraph::OutTextXY(uScreen::MX0, _Y0 + 8, rt::cat(rt::lit("Units : "), rt::sv(uStrF::NStr0(target_units))));
      uptcgraph::OutTextXY(uScreen::MX0, _Y0 + 128, rt::cat(rt::lit("(using "), rt::sv(uStrF::NStr(uVPAData::c.UnitsPerTorpRate[ow])), rt::lit("% rate)")));
      do {
        uScreen::Clear(_X0, _Y0, _X0 + 32, _Y0 + 7);
        uptcgraph::SetColor(c_);
        uptcgraph::OutTextXY(_X0, _Y0, rt::PStr<255>(rt::sv(uStrF::NStr0(n))));
        uptcgraph::SetColor(uptcgraph::Yellow);
        uptcgraph::Line(_X0, _Y0 + 7, _X0 + 23, _Y0 + 7);
        do {
          uScreen::ArrowBlink(_X0 + 32, _Y0);
        } while (!uKeyboard::KeyPressed());
        uptcgraph::SetColor(uptcgraph::Black);
        uptcgraph::Line(_X0, _Y0 + 7, _X0 + 23, _Y0 + 7);
        uScreen::c.ch = uKeyboard::ReadKey();
        switch (uScreen::c.ch) {
        case 19200: {
          n = uAuxF::IIF((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0, uAuxF::Max(n - 1, 0), 0);
          break;
        }
        case 19712: {
          n = uAuxF::IIF((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0, uAuxF::Min(n + 1, i), i);
          break;
        }
        case 29440: {
          n = uAuxF::Max(n - 10, 0);
          break;
        }
        case 29696: {
          n = uAuxF::Min(n + 10, i);
          break;
        }
        case 39680: {
          n = uAuxF::Max(n - 100, 0);
          break;
        }
        case 40192: {
          n = uAuxF::Min(n + 100, i);
          break;
        }
        case 48 ... 57: {
          uScreen::c.GetStr1stKey = uScreen::c.ch;
          rt::sassign(s, rt::sv(uScreen::GetStr(_X0, _Y0, 3)));
          if (uScreen::v.GetStrKey == 13) {
            n = uAuxF::Min(uAuxF::Max(uStrF::Value(rt::PStr<20>(rt::sv(s))), 0), i);
          }
          break;
        }
        case 15104: {
          uScreen::c.helpscr = 5;
          uScreen::Help();
          uScreen::c.helpscr = 0;
          uVPA2::DrawMap(uAuxF::Yes);
          break;
        }
        }
        // draw prediction
        uptcgraph::SetColor(c_);
        uScreen::Clear(uScreen::MX0 + 56, _Y0 + 40, uScreen::MX0 + 104, _Y0 + 120 + 7);
        target_units = (i32)n * (i32)n;
        sub_units = (i64)target_units - decay_units;
        uScreen::Clear(uScreen::MX0 + 56, _Y0 + 8, uScreen::MX0 + 112, _Y0 + 8 + 7);
        uptcgraph::OutTextXY(uScreen::MX0, _Y0 + 8, rt::cat(rt::lit("Units : "), rt::sv(uStrF::NStr0(target_units))));
        uScreen::Clear(uScreen::MX0 + 56, _Y0 + 24, uScreen::MX0 + 112, _Y0 + 24 + 7);
        if (sub_units > 0) {
          uptcgraph::OutTextXY(uScreen::MX0 + 56, _Y0 + 24, rt::PStr<255>(rt::lit("   Lay")));
        } else {
          uptcgraph::OutTextXY(uScreen::MX0 + 56, _Y0 + 24, rt::PStr<255>(rt::lit(" Scoop")));
        }
        for (rt::Up f3(yy, 1, uAuxF::IIF(uVPAData::v.Addon.NU, 11, 10)); f3.go; f3.next()) {
          // 4.0.29
          nt = (double)rt::fdiv((float)sub_units, (float)uVPAData::c.UnitsPerTorpRate[ow] / 100.0f * (float)(i32)yy * (float)(i32)yy);
          nt = rt::fabs_(nt);
          rt::str(rt::fr(nt, 6, 0), s);
          uptcgraph::OutTextXY(uScreen::MX0, _Y0 + 32 + yy * 8, rt::cat(rt::sv(uVPAData::v.Torps[yy].name), rt::sv(s)));
        }
      } while (!(uScreen::c.ch == 13 || uScreen::c.ch == 27));
      uScreen::Clear(_X0 + 32, _Y0, _X0 + 64, _Y0 + 7);
      // end M.O.T.
      uScreen::MouseOff();
      uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
      uptcgraph::SetColor(uptcgraph::DarkGray);
      uVPA2::DrawWCircle(uMouse::v.MouseX, uMouse::v.MouseY, rt::idiv((i32)n * uScreen::v.ratio2, uScreen::v.ratio1));
      uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
      uVPA2::DrawMap(uAuxF::No);
      uMouse::c.MouseDisabled = false;
      uScreen::MouseOn();
    }
  }
}

void DrawMineCircleRadius() {
  i16 y;
  i16 mn;
  rt::PStr<12> s;
  i16 id;
  i16 t;
  i16 n;
  u8 ow;
  double nt;
  i32 r;
  t = 10;
  n = 0;
  // MouseMove;
  // MouseOff;
  uMouse::c.MouseDisabled = true;
  uScreen::ClearInfo();
  ow = uVPAData::c.Race[uVPAData::v.player];
  uptcgraph::SetColor(uptcgraph::White);
  uptcgraph::OutTextXY(uScreen::MX0, 72, rt::PStr<255>(rt::lit("Enter desired")));
  uptcgraph::OutTextXY(uScreen::MX0, 80, rt::PStr<255>(rt::lit("minefield radius:")));
  rt::sassign(s, rt::sv(uScreen::GetStr(uScreen::MX0, 88, 3)));
  rt::val(rt::sv(s), r, mn);
  uScreen::ClearInfo();
  if (mn == 0) {
    uptcgraph::OutTextXY(uScreen::MX0, 72, rt::PStr<255>(rt::lit("Laying minefield")));
    uptcgraph::OutTextXY(uScreen::MX0, 80, rt::cat(rt::lit("of "), rt::sv(uStrF::NStr0(r)), rt::lit(" LY radius")));
    for (rt::Up f4(y, 1, uAuxF::IIF(uVPAData::v.Addon.NU, 11, 10)); f4.go; f4.next()) {
      // 4.0.29
      nt = (double)rt::fdiv((float)((i64)r * r), (float)uVPAData::c.UnitsPerTorpRate[ow] / 100.0f * (float)(i32)y * (float)(i32)y);
      rt::str(rt::fr(nt, 6, 0), s);
      uptcgraph::OutTextXY(uScreen::MX0, 88 + y * 8, rt::cat(rt::sv(uVPAData::v.Torps[y].name), rt::sv(s)));
    }
    uptcgraph::OutTextXY(uScreen::MX0, 184, rt::cat(rt::lit("(using "), rt::sv(uStrF::NStr(uVPAData::c.UnitsPerTorpRate[ow])), rt::lit("% rate)")));
    uVPA3::MoreInfoOnMinefield(200, (i64)r * r);
    uScreen::MouseOff();
    uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
    uptcgraph::SetColor(uptcgraph::DarkGray);
    uVPA2::DrawWCircle(uMouse::v.MouseX, uMouse::v.MouseY, rt::idiv((i64)(i32)r * uScreen::v.ratio2, uScreen::v.ratio1));
    uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
    uVPA2::DrawMap(uAuxF::No);
  }
  uMouse::c.MouseDisabled = false;
  uScreen::MouseOn();
}

void DrawMineCircle() {
  i16 r;
  i16 y;
  uVPAData::SRec* h;
  i16 id;
  i16 t;
  i16 n;
  u8 ow;
  i32 nnn;
  i16 mi_race;
  h = uVPAData::v.lship;
  id = uVPAData::c.lock & uVPAData::LockLo;
  t = 10;
  n = 0;
  uVPA2::MouseMove();
  // MouseOff;
  uMouse::c.MouseDisabled = true;
  uScreen::ClearInfo();
  ow = uVPAData::c.Race[uVPAData::v.player];
  if (h != nullptr && rt::nn(h)->launchers > 0 && rt::nn(h)->Tl != -1) {
    ow = uVPAData::RealShipOwner(id);
    t = rt::nn(h)->Tl;
    n = uAuxF::Max(rt::nn(h)->TFnum, 0);
    uptcgraph::SetColor(uScreen::c.cSInfo);
    uptcgraph::OutTextXY(uScreen::MX0, 72, rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr(id)), rt::lit(" has")));
    uptcgraph::OutTextXY(uScreen::MX0, 80, rt::cat(rt::sv(uStrF::NStr00(n, rt::PStr<20>(rt::lit("no")))), rt::lit(" "), rt::sv(uVPAData::TorpName(t)), rt::lit(" torps")));
    y = 88;
    if (rt::pos(rt::cat(rt::lit("|"), rt::sv(rt::nn(h)->fcode), rt::lit("|")), rt::lit("|mdh|mdq|md1|md2|md3|md4|md5|md6|md7|md8|md9|md0|")) != 0) {
      uptcgraph::OutTextXY(uScreen::MX0, y, rt::PStr<255>(rt::lit("and code \"   \"")));
      uScreen::WriteFCode(uScreen::MX0 + 80, y, uScreen::c.cSInfo, rt::nn(h)->fcode);
      y = y + 8;
      switch (rt::nn(h)->fcode[3]) {
      case 'h': {
        n = n / 2;
        break;
      }
      case 'q': {
        n = n / 4;
        break;
      }
      case '0': {
        n = uAuxF::Min(n, 100);
        break;
      }
      case '1' ... '9': {
        n = uAuxF::Min(n, ((u8)rt::nn(h)->fcode[3] - 48) * 10);
        break;
      }
      }
    }
    mi_race = rt::pos(rt::chs(rt::upcase(rt::nn(h)->fcode[3])), rt::lit("123456789AB"));
    if (uVPAData::FCPre(rt::nn(h)->fcode, 'm', 'i') && mi_race != 0) {
      if (uVPAData::c.UnitsPerTorpRate[mi_race] < uVPAData::c.UnitsPerTorpRate[ow]) {
        ow = mi_race;
      }
    }
    // if ow=9 then OutTextXY(MX0,y,'and has 4X bonus');
    uptcgraph::OutTextXY(uScreen::MX0, y, rt::cat(rt::lit("(using "), rt::sv(uStrF::NStr(uVPAData::c.UnitsPerTorpRate[ow])), rt::lit("% rate)")));
  }
  uptcgraph::SetColor(uptcgraph::White);
  uptcgraph::OutTextXY(uScreen::MX0, 112, rt::PStr<255>(rt::lit("Enter torpedo")));
  uptcgraph::OutTextXY(uScreen::MX0, 120, rt::PStr<255>(rt::lit("type and quantity:")));
  uScreen::NewMenu();
  uVPAData::UnLockReservedMemory(uScreen::MenuSize(uScreen::MX0 + 8, 136, uScreen::MX0 + 120, uAuxF::IIF(uVPAData::v.Addon.NU, 11, 10) + 2, uAuxF::Yes));
  for (rt::Up f5(y, 1, uAuxF::IIF(uVPAData::v.Addon.NU, 11, 10)); f5.go; f5.next()) {
    uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::sv(uVPAData::TorpName(y)), rt::lit("  "), rt::sv(uStrF::NStr(uAuxF::IIF(y == t, n, 0))))), uptcgraph::LightGray, uAuxF::No);
  }
  // 4.0.29
  uScreen::AddMenuItem(rt::PStr<50>(rt::lit("------")), uptcgraph::LightGray, uAuxF::No);
  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("Units   "), rt::sv(uStrF::NStr(0)))), uptcgraph::LightGray, uAuxF::No);
  uScreen::v.GetStrKey = 0;
  uScreen::ChooseMenu(uScreen::MX0 + 8, 136, uScreen::MX0 + 8, uScreen::MX0 + 120, uAuxF::IIF(uVPAData::v.Addon.NU, 11, 10) + 2, uptcgraph::LightGray, uptcgraph::Yellow, t, uAuxF::Yes, uAuxF::Yes, -1);
  uScreen::NewMenu();
  uVPAData::LockReservedMemory();
  uScreen::ClearInfo();
  uScreen::MouseOff();
  n = uAuxF::IIF(uScreen::v.MenuData > 0, uScreen::v.MenuData, uAuxF::IIF(uScreen::v.MenuValue == t, n, 0));
  if (uScreen::v.GetStrKey == 13 && n > 0 && uScreen::v.MenuValue != uAuxF::IIF(uVPAData::v.Addon.NU, 11, 10) + 1) {
    // 4.0.29: not the separator line
    if (uScreen::v.MenuValue == uAuxF::IIF(uVPAData::v.Addon.NU, 11, 10) + 2) {
      nnn = n;
    } else {
      nnn = rt::trunc_((double)((float)uVPAData::c.UnitsPerTorpRate[ow] / 100.0f * (float)(i32)uScreen::v.MenuValue * (float)(i32)uScreen::v.MenuValue * (float)n));
    }
    r = rt::round_(rt::sqrt_((double)nnn));
    // SetColor(White);
    if (uScreen::v.MenuValue == uAuxF::IIF(uVPAData::v.Addon.NU, 11, 10) + 2) {
      uptcgraph::OutTextXY(uScreen::MX0, 72, rt::cat(rt::sv(uStrF::NStr0(n)), rt::lit(" units")));
    } else {
      uptcgraph::OutTextXY(uScreen::MX0, 72, rt::cat(rt::sv(uStrF::NStr0(n)), rt::lit(" "), rt::sv(uVPAData::TorpName(uScreen::v.MenuValue)), rt::lit(" torps")));
    }
    uptcgraph::OutTextXY(uScreen::MX0, 80, rt::PStr<255>(rt::lit("form a minefield")));
    uptcgraph::OutTextXY(uScreen::MX0, 88, rt::cat(rt::lit("of "), rt::sv(uStrF::NStr0(r)), rt::lit(" LY radius")));
    uptcgraph::OutTextXY(uScreen::MX0, 96, rt::cat(rt::lit("("), rt::sv(uStrF::NStr0(nnn)), rt::lit(" mine units)")));
    // if ow=9 then OutTextXY(MX0,104,'(using 4X bonus)');
    uptcgraph::OutTextXY(uScreen::MX0, 104, rt::cat(rt::lit("(using "), rt::sv(uStrF::NStr(uVPAData::c.UnitsPerTorpRate[ow])), rt::lit("% rate)")));
    // more info
    uVPA3::MoreInfoOnMinefield(120, nnn);
    uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
    uptcgraph::SetColor(uptcgraph::DarkGray);
    uVPA2::DrawWCircle(uMouse::v.MouseX, uMouse::v.MouseY, rt::idiv((i32)r * uScreen::v.ratio2, uScreen::v.ratio1));
    uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
    uVPA2::DrawMap(uAuxF::No);
  }
  uMouse::c.MouseDisabled = false;
  uScreen::MouseOn();
}

void TimeShift(i16 dt) {
  Bool bs;
  if (dt != 0) {
    if (dt > 0) {
      if (rt::nn(uVPAData::v.TTurn)->next == nullptr) {
        return;
      } else {
        uVPAData::SetTurn(rt::nn(rt::nn(uVPAData::v.TTurn)->next)->turn);
      }
    }
    if (dt < 0) {
      if (rt::nn(uVPAData::v.TTurn)->prev == nullptr) {
        return;
      } else {
        uVPAData::SetTurn(rt::nn(rt::nn(uVPAData::v.TTurn)->prev)->turn);
      }
    }
  }
  uScreen::WriteTurn(uVPAData::v.turn);
  uVPA2::DrawMap(uAuxF::Yes);
  if (uVPAData::c.ltype == uVPAData::LockA) {
    uVPA2::MouseMove();
  }
  bs = uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lbase != nullptr;
  if (uVPAData::c.lock != 0) {
    uVPA2::InitObjList();
    uVPAData::c.force = uVPAData::c.lock;
    uVPA2::MouseMove();
    if (bs) {
      uVPAData::v.lbase = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[uVPAData::c.force & uVPAData::LockLo];
    }
    // lock=0!
    uScreen::c.ForceKey = 13;
  } else {
    uScreen::WriteFreeMem();
  }
}

void InputHull() {
  i16 i;
  if (((uVPAData::v.turn != uVPAData::c.today || uVPAData::v.lship == nullptr) || rt::nn(uVPAData::v.lship)->hull != -1) || rt::nn(uVPAData::v.lship)->owner == uVPAData::v.player) {
    return;
  }
  i = uScreen::EnterHull(uScreen::MX0 - 8, 88, -1, uAuxF::Yes);
  if (i > 0 && uVPAData::HullFit(i, rt::nn(uVPAData::v.lship)->mass, rt::nn(uVPAData::v.lship)->mass)) {
    rt::nn(uVPAData::v.lship)->hull = i;
    uVPAData::c.DataChg = uAuxF::Yes;
    uVPAData::c.force = uVPAData::c.lock;
    uScreen::c.ForceKey = 13;
  }
}

void ForgetShip() {
  {
    auto& w3 = (*rt::nn(uVPAData::v.lship));
    if ((((uVPAData::v.turn != uVPAData::c.today || uVPAData::v.lship == nullptr) || w3.hull == -1) || w3.mass == -1) || w3.owner == uVPAData::v.player) {
      return;
    }
    w3.hull = -1;
    // if not HullFit(hull,mass1,mass2) then    <-- what's this? --sr
    {
      rt::fill(&w3.name, 20, (int)255);
      w3.mass1 = w3.mass;
      w3.mass2 = w3.mass;
      rt::fill(&w3.px1, 8, (int)255);
    }
  }
  uVPAData::c.DataChg = uAuxF::Yes;
  uVPAData::c.force = uVPAData::c.lock;
  uScreen::c.ForceKey = 13;
}

void SetWarp() {
  rt::PStr<4> s;
  i16 i;
  u16 number;
  if (((uVPAData::v.turn != uVPAData::c.today || uVPAData::v.lship == nullptr) || rt::nn(uVPAData::v.lship)->owner != uVPAData::v.player) || rt::nn(uVPAData::v.lship)->when != uVPAData::v.turn) {
    return;
  }
  number = uVPAData::c.lock & uVPAData::LockLo;
  // MouseOff;
  uMouse::c.MouseDisabled = true;
  // Clear(MX0+6*8,136,MX0+7*8+7,143);
  rt::sassign(s, rt::sv(uScreen::GetStr(uScreen::MX0 + uScreen::PVal, 136, 1)));
  if (rt::as<u8>(s) == 1 && rt::in(s[1], {{'0','9'}}) && (u8)s[1] != rt::nn(uVPAData::v.lship)->warp + 48) {
    uVPA2::DrawPath();
    i = (u8)s[1] - 48;
    rt::nn(uVPAData::v.lship)->warp = i;
    // if i=0 then begin lship^.wx:=0; lship^.wy:=0 end;
    uVPAData::ChangeData(uVPAData::Sh, number);
    uScreen::SayFuel();
    uVPA2::DrawPath();
  }
  uVPA2::SayMoving();
  uMouse::c.MouseDisabled = false;
}

// 4.1.78: own starbase at the planet shown; 4.1.79: every host
Bool NuBaseHere() {
  uVPAData::BRec* b;
  Bool NuBaseHere_r;
  NuBaseHere_r = uAuxF::No;
  if (uVPAData::c.ltype != uVPAData::LockP) {
    return NuBaseHere_r;
  }
  if ((uVPAData::c.lock & uVPAData::LockLo) < 1 || (uVPAData::c.lock & uVPAData::LockLo) > uVPAData::NUM_PLANETS) {
    return NuBaseHere_r;
  }
  b = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[uVPAData::c.lock & uVPAData::LockLo];
  if (b != nullptr) {
    NuBaseHere_r = rt::nn(b)->owner == uVPAData::v.player;
  }
  return NuBaseHere_r;
}

void SetFCode(uVPAData::xtype p_s, Bool rnd) {
  rt::PStr<3> s;
  rt::PStr<3> s0;
  uVPAData::fcstr rs;
  i16 l0;
  i16 k;
  uVPAData::PRec* p;
  Bool all;
  if ((uVPAData::v.turn != uVPAData::c.today || (p_s == uVPAData::Sh && ((uVPAData::v.lship == nullptr || rt::nn(uVPAData::v.lship)->when != uVPAData::c.today) || rt::nn(uVPAData::v.lship)->owner != uVPAData::v.player))) || (p_s == uVPAData::Pl && ((uVPAData::v.lplan == nullptr || rt::nn(uVPAData::v.lplan)->when != uVPAData::c.today) || rt::nn(uVPAData::v.lplan)->owner != uVPAData::v.player))) {
    return;
  }
  all = (uKeyboard::KbdFlags() & uKeyboard::KbdCtrl) != 0;
  if (p_s == uVPAData::Sh) {
    rt::sassign(s0, rt::sv(rt::nn(uVPAData::v.lship)->fcode));
  } else {
    rt::sassign(s0, rt::sv(rt::nn(uVPAData::v.lplan)->fcode));
  }
  l0 = uAuxF::IIF(p_s == uVPAData::Sh, 168, 112);
  const i16 fx = uScreen::MX0 + uScreen::PVal;
  if (!rnd) {
    // MouseOff;
    uMouse::c.MouseDisabled = true;
    // Clear(MX0+7*8,l0,SRX,l0+7);
    rt::sassign(s, rt::sv(uScreen::GetStr(fx, l0, 3)));
    if (rt::cmp(rt::sv(s), rt::lit("\?")) == 0 && uScreen::v.GetStrKey == 13) {
      // 4.1.73: list of the special codes
      rt::sassign(s, rt::sv(uPHDiplo::FCPick(p_s == uVPAData::Sh, p_s == uVPAData::Pl && (uVPAData::v.lbase != nullptr || uVPA3::NuBaseHere()), rt::PStr<255>(rt::sv(s0)))));
    }
    uMouse::c.MouseDisabled = false;
  } else {
    uVPAData::RandomFCode(rs);
    rt::sassign(s, rt::sv(rs));
  }
  if (rt::as<u8>(s) != 0 && rt::cmp(rt::sv(s), rt::sv(s0)) != 0) {
    while (rt::as<u8>(s) < 3) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" ")));
    }
    for (rt::Up f6(k, 1, uVPAData::NUM_SHIPS); f6.go; f6.next()) {
      if (p_s == uVPAData::Sh || k <= uVPAData::NUM_PLANETS) {
        if (p_s == uVPAData::Pl) {
          p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[k];
        } else {
          rt::as<uVPAData::SRec*>(p) = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[k];
        }
        if (p != nullptr && ((p_s == uVPAData::Pl && rt::nn(p)->when == uVPAData::c.today && (all || p == uVPAData::v.lplan) && rt::nn(p)->owner == uVPAData::v.player && rt::cmp(rt::sv(rt::nn(p)->fcode), rt::sv(s0)) == 0) || (p_s == uVPAData::Sh && rt::nn(rt::as<uVPAData::SRec*>(p))->when == uVPAData::c.today && (all || rt::as<uVPAData::SRec*>(p) == uVPAData::v.lship) && rt::nn(rt::as<uVPAData::SRec*>(p))->owner == uVPAData::v.player && rt::cmp(rt::sv(rt::nn(rt::as<uVPAData::SRec*>(p))->fcode), rt::sv(s0)) == 0))) {
          if (p_s == uVPAData::Pl) {
            rt::move(&s[1], &rt::nn(p)->fcode, 3);
          } else {
            uVPA2::DrawPath();
            rt::move(&s[1], &rt::nn(rt::as<uVPAData::SRec*>(p))->fcode, 3);
            uVPA2::DrawPath();
          }
          uVPAData::ChangeData(p_s, k);
        }
      }
    }
  } else {
    rt::sassign(s, rt::sv(s0));
  }
  if (!rnd && rt::cmp(rt::sv(s), rt::sv(s0)) != 0) {
    uPHDiplo::FCRegWarning(rt::PStr<255>(rt::sv(s)));
  }
  // 4.1.73: registered-only code, player not registered
  rt::move(&s[1], &rs, 3);
  uScreen::Clear(fx, l0, fx + 87, l0 + 7);
  uScreen::WriteFCode(fx, l0, uAuxF::IIF(p_s == uVPAData::Sh, uScreen::c.cSInfo, uScreen::c.cPInfo), rs);
  if (p_s == uVPAData::Sh) {
    uVPA2::ShipInfo();
  } else {
    uptcgraph::SetColor(uVPAData::OldCode(uVPAData::c.lock & uVPAData::LockLo) ? uptcgraph::Yellow : uptcgraph::White);      // 1.0.33
    uptcgraph::OutTextXY(uScreen::MX0, 112, rt::PStr<255>(rt::lit("F")));
  }
  if (uVPAData::v.Addon.Unity || uVPAData::v.Addon.Teleport) {
    uVPAData::c.force = uVPAData::c.lock;
    uScreen::c.ForceKey = 13;
  }
  // Show changed Planets by Fcode - Quapla
  if (uVPAData::v.Addon.Teleport && uScreen::c.showV && p_s == uVPAData::Pl) {
    uVPA2::DrawMap(uAuxF::Yes);
  }
}

void RandAllPCodes() {
  uVPAData::PRec* p;
  uVPAData::PRec* p0;
  i16 i;
  if (((uVPAData::v.turn != uVPAData::c.today || uVPAData::v.lplan == nullptr) || rt::nn(uVPAData::v.lplan)->when != uVPAData::c.today) || rt::nn(uVPAData::v.lplan)->owner != uVPAData::v.player) {
    return;
  }
  p0 = uVPAData::v.lplan;
  for (rt::Up f7(i, 1, uVPAData::NUM_PLANETS); f7.go; f7.next()) {
    p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[i];
    if (p != nullptr && rt::nn(p)->when == uVPAData::c.today && rt::nn(p)->owner == uVPAData::v.player && !uVPAData::FCEq(rt::nn(p)->fcode, rt::lit("ATT")) && !uVPAData::FCEq(rt::nn(p)->fcode, rt::lit("NUK")) && rt::cmp(rt::sv(rt::copy(rt::sv(rt::nn(p)->fcode), 1, 2)), rt::lit("mf")) != 0) {
      uVPAData::v.lplan = p;
      uVPA3::SetFCode(uVPAData::Pl, uAuxF::Yes);
    }
  }
  uVPAData::v.lplan = p0;
  uVPA4::PlanetInfo();
}

void PBPInfo() {
  i16 i;
  i16 j;
  i16 col;
  i16 clone;
  rt::Arr<i16,1,10> found;
  uVPAData::fcstr fc;
  rt::PStr<255> s;
  uVPAData::PRec* p;
  uVPAData::BRec* b;
  uScreen::NewMenu();
  uVPAData::UnLockReservedMemory(uScreen::MenuSize(uScreen::MX0 - 112, 378, uScreen::SRX - 8, 9, uAuxF::Yes));
  fc[1] = 'P';
  fc[2] = 'B';
  for (rt::Up f8(i, 1, 9); f8.go; f8.next()) {
    fc[3] = (Char)(i % 10 + 48);
    found[i] = 0;
    s.len = 0;
    col = uptcgraph::White;
    for (rt::Up f9(j, 1, uVPAData::NUM_PLANETS); f9.go; f9.next()) {
      p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[j];
      if (p != nullptr && rt::nn(p)->owner == uVPAData::v.player && rt::cmp(rt::sv(rt::nn(p)->fcode), rt::sv(fc)) == 0) {
        if (found[i] > 0) {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" "), rt::sv(uStrF::NStr(j))));
          col = uptcgraph::Red;
        } else {
          rt::sassign(s, rt::sv(uStrF::NStr(j)));
          found[i] = j;
        }
      }
    }
    if (col == uptcgraph::Red) {
      rt::sassign(s, rt::cat(rt::lit("! "), rt::sv(s)));
    } else {
      if (found[i] > 0) {
        b = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[found[i]];
        if (b != nullptr && rt::nn(b)->owner == uVPAData::v.player) {
          clone = uVPA2::CheckClone(found[i]);
          if (uVPAData::c.PHOST && clone > 0 && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[clone] != nullptr) {
            rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" cln "), rt::sv(uVPAData::v.Hulls[rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[clone])->hull].name)));
          } else {
            if (rt::nn(b)->cHl > 0) {
              rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" "), rt::sv(uVPAData::v.Hulls[uVPAData::v.RaceHull[uVPAData::v.player][rt::nn(b)->cHl]].name)));
            } else {
              col = uptcgraph::Yellow;
              rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" no order")));
            }
          }
        } else {
          col = uptcgraph::Yellow;
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" no base")));
        }
      }
    }
    uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::sv(fc), rt::lit(" "), rt::sv(s))), col, uAuxF::No);
  }
  uScreen::ChooseMenu(uScreen::MX0 - 112, 378, uScreen::MX0 - 112, uScreen::SRX - 8, 9, uptcgraph::White, uptcgraph::Yellow, 1, uAuxF::No, uAuxF::Yes, -1);
  if (uScreen::v.MenuKey != 27) {
    if (found[uScreen::v.MenuValue] > 0) {
      uVPAData::c.force = found[uScreen::v.MenuValue] | uVPAData::LockP;
      uScreen::c.ForceKey = 13;
      uVPAData::v.lbase = nullptr;
    } else {
      if (uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr && rt::nn(uVPAData::v.lplan)->owner == uVPAData::v.player) {
        fc[3] = (Char)(uScreen::v.MenuValue % 10 + 48);
        rt::nn(uVPAData::v.lplan)->fcode = fc;
        for (rt::Up f10(j, 1, uVPAData::NUM_PLANETS); f10.go; f10.next()) {
          if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[j] == uVPAData::v.lplan) {
            uVPAData::ChangeData(uVPAData::Pl, j);
          }
        }
        if (uVPAData::v.lbase == nullptr) {
          uScreen::Clear(uScreen::MX0 + uScreen::PVal, 112, uScreen::SRX, 119);
          uScreen::WriteFCode(uScreen::MX0 + uScreen::PVal, 112, uScreen::c.cPInfo, fc);
        }
      }
    }
  }
  uScreen::NewMenu();
  uVPAData::LockReservedMemory();
}

void SetName() {
  rt::PStr<20> s;
  rt::PStr<20> s0;
  const Bool nu = uVPAData::v.Addon.NU;                    // 1.0.32: planets.nu takes more than 20 letters
  if (((uVPAData::v.turn != uVPAData::c.today || uVPAData::v.lship == nullptr) || rt::nn(uVPAData::v.lship)->owner != uVPAData::v.player) || rt::nn(uVPAData::v.lship)->when != uVPAData::c.today) {
    return;
  }
  uMouse::c.MouseDisabled = true;
  rt::sassign(s0, rt::sv(rt::nn(uVPAData::v.lship)->name));
  uScreen::Clear(uScreen::MX0, 96, uScreen::SRX, 103);
  uptcgraph::SetColor(uptcgraph::LightGray);
  uptcgraph::OutTextXY(uScreen::MX0, 96, uVPA2::FullName(uVPAData::c.lock & uVPAData::LockLo));
  rt::PStr<255> whole(rt::sv(uScreen::GetStr(uScreen::MX0, 96, nu ? 30 : 20)));
  const Bool clear = whole.len > 0;                        // 1.0.52: only a blank = no name
  while (whole.len > 0 && whole[whole.len] == ' ') {
    whole.len--;
  }
  rt::sassign(s, rt::copy(rt::sv(whole), 1, 20));
  if ((rt::as<u8>(s) != 0 || clear) && (rt::cmp(rt::sv(s), rt::sv(s0)) != 0 || (nu && rt::cmp(rt::sv(whole), rt::sv(uVPA2::FullName(uVPAData::c.lock & uVPAData::LockLo))) != 0))) {
    if (nu) {
      uNuGame::SetShipName(uVPAData::c.lock & uVPAData::LockLo, whole);
    }
    while (rt::as<u8>(s) < 20) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" ")));
    }
    rt::move(&s[1], &rt::nn(uVPAData::v.lship)->name, 20);
    uVPAData::ChangeData(uVPAData::Sh, uVPAData::c.lock & uVPAData::LockLo);
  }
  uScreen::Clear(uScreen::MX0, 96, uScreen::SRX, 103);
  uptcgraph::SetColor(uptcgraph::LightGray);
  uptcgraph::OutTextXY(uScreen::MX0, 96, uVPA2::FullName(uVPAData::c.lock & uVPAData::LockLo));
  uVPA2::ObjList();
  uMouse::c.MouseDisabled = false;
}

// 4.0a12: would the planets.nu client offer special mission m (VPA64 number =
// planets.nu number + 1) for this ship?  Conditions as in the client.
Bool NuMissionOK(i16 m, uVPAData::SRec* sh, i16 race, Bool atplanet, Bool othership) {
  i32 h;
  Bool cloak;
  Bool ok;
  Bool NuMissionOK_r;
  NuMissionOK_r = uAuxF::Yes;
  if (((!uVPAData::v.Addon.NU || uScreen::c.DullMissions) || m < 16) || m > 35) {
    return NuMissionOK_r;
  }
  if (!uNuGame::v.NuInfo) {
    // no VPA64NU.INI: only the race is known
    switch (m) {
    case 17: case 19: case 20: {
      NuMissionOK_r = race == 8;
      break;
    }
    case 27: {
      NuMissionOK_r = race == 9;
      break;
    }
    case 29: {
      NuMissionOK_r = race == 5;
      break;
    }
    case 30: {
      NuMissionOK_r = race == 12;
      break;
    }
    }
    return NuMissionOK_r;
  }
  h = uNuGame::NuHullOf(rt::nn(sh)->hull);
  cloak = uVPAData::IsShipFunc((*rt::nn(sh)), uVPAData::hfCloak) || uVPAData::IsShipFunc((*rt::nn(sh)), uVPAData::hfAdvCloak);
  ok = uAuxF::Yes;
  switch (m) {
  case 16: {
    ok = h == 1090 || (h == 90 && uNuGame::NuSetOn(rt::AStr(rt::lit("sageclassfrigatecanrepair"))));
    break;
  }
  case 17: {
    ok = h == 70 && uNuGame::v.NuAdv[44];
    break;
  }
  case 18: {
    ok = h == 111;
    break;
  }
  case 19: case 20: {
    ok = (h == 70 || (h == 72 && uNuGame::NuSetOn(rt::AStr(rt::lit("hrossfightertransfer"))))) && uNuGame::v.NuAdv[57];
    break;
  }
  case 21: {
    ok = cloak && uNuGame::v.NuAdv[63] && (!uNuGame::NuSetOn(rt::AStr(rt::lit("racehullsonlycloakandintercept"))) || uNuGame::NuIsRaceHull(h));
    break;
  }
  case 22: case 23: {
    ok = h == 113;
    break;
  }
  case 24: {
    ok = uNuGame::NuSetInt(rt::AStr(rt::lit("maxwormholes"))) > 0;
    break;
  }
  case 25: {
    ok = atplanet && (uNuGame::NuSetOn(rt::AStr(rt::lit("emorkslegacy"))) || uNuGame::v.NuArtifacts > 0);
    break;
  }
  case 26: {
    ok = uNuGame::NuSetOn(rt::AStr(rt::lit("emorkslegacy"))) || uNuGame::v.NuArtifacts > 0;
    break;
  }
  case 27: {
    ok = uNuGame::v.NuAdv[71];
    break;
  }
  case 28: {
    ok = uVPAData::v.Hulls[rt::nn(sh)->hull].mass < 60 && uNuGame::v.NuAdv[73];
    break;
  }
  case 29: {
    ok = race == 5 && rt::nn(sh)->launchers > 0 && uNuGame::v.NuAdv[85];
    break;
  }
  case 30: {
    ok = race == 12 && h == 115 && uNuGame::v.NuAdv[86];
    break;
  }
  case 31: {
    ok = uNuGame::v.NuAdv[87] && othership && (((h == 92 || h == 95) || h == 98) || (h >= 100 && h <= 103));
    break;
  }
  case 32: case 33: {
    ok = h >= 171 && h <= 173;
    break;
  }
  case 34: {
    ok = h == 123;
    break;
  }
  case 35: {
    ok = h == 30 && uNuGame::NuSetOn(rt::AStr(rt::lit("fighterfactoryshipset"))) && atplanet;
    break;
  }
  }
  NuMissionOK_r = ok;
  return NuMissionOK_r;
}

struct ChooseMission_F {
  i16& misn;
  Bool& md1;
  Bool& md2;
  uVPAData::SRec* sh;
  i16 race;
  Bool no_tow1;
  Bool no_plan1;
  i16 x;
  i16 y;
  i16 x2;
  i32 value1;
  i32 value2;
  i16 mis;
  i16 mn;
  rt::PStr<20> s;
  uVPAData::MITmisn* mp;
  i16 i;
  rt::PStr<40> inter;
  i16 hull;
  i16 nuitem;
  Bool hasext;
  std::vector<uVPAData::MITmisn*> nu;
  Bool ChooseMission_r;
  Bool MitOK(uVPAData::MITmisn* p) {
    Bool MitOK_r;
    MitOK_r = (rt::nn(p)->param & rt::shls(1, race)) != 0 && (rt::nn(p)->mission == misn || uVPA3::NuMissionOK(rt::nn(p)->mission, sh, race, !no_plan1, !no_tow1));
    return MitOK_r;
  }
  Bool run() {
    ChooseMission_r = uAuxF::No;
    mis = uAuxF::IIF(misn <= 15, misn, 0);
    hull = rt::nn(sh)->hull;
    // FIXME: too indirect
    uScreen::NewMenu();
    for (rt::Up f11(i, 1, 15); f11.go; f11.next()) {
      rt::as<u8>(s) = 0;
      if (!uScreen::c.DullMissions && (((((((!uVPAData::c.IsMines && (i == 2 || i == 3)) || ((i == 3 || (i == 9 && race == 7)) && uVPAData::v.Hulls[hull].launchers == 0)) || (i == 7 && (no_tow1 || (!uVPAData::c.OneEngineTow && uVPAData::v.Hulls[hull].engines < 2)))) || (i == 9 && (((((race == 1 && (!uVPAData::c.SuperRefit || no_plan1)) || (race == 2 && no_plan1)) || (race == 9 && !uVPAData::c.RobFBuild)) || (race == 10 && !uVPAData::c.RGA)) || (race == 11 && !uVPAData::c.ColFBuild)))) || (i == 9 && (race == 9 || race == 11) && uVPAData::v.Hulls[hull].bays == 0)) || (i == 9 && rt::in(race, {{2,2}, {4,4}, {5,5}}) && uVPAData::v.Hulls[hull].weapons == 0)) || (rt::in(i, {{11,15}}) && no_plan1))) {
      } else if (i == 10 && (!uVPAData::IsShipFunc((*rt::nn(sh)), uVPAData::hfCloak) && !uVPAData::IsShipFunc((*rt::nn(sh)), uVPAData::hfAdvCloak))) {
      } else if (i == 9) {
        rt::sassign(s, rt::sv(uVPAData::c.SpecMisn[race]));
      } else {
        rt::sassign(s, rt::sv(uVPAData::c.Missions[i]));
      }
      uScreen::AddMenuItem(rt::PStr<50>(rt::sv(s)), uScreen::c.cSInfo, uAuxF::No);
    }
    mn = 15;
    mp = uVPAData::c.MIT;
    while (mp != nullptr) {
      if (MitOK(mp) && uVPAData::v.Addon.NU) {
        // GodPlanets 1.0.14: the missions of planets.nu stand in the list itself
        uScreen::AddMenuItem(rt::PStr<50>(rt::sv(rt::nn(mp)->name)), uScreen::c.cSInfo, uAuxF::No);
        ++mn;
        nu.push_back(mp);
        if (misn == rt::nn(mp)->mission) {
          mis = mn;
        }
      } else if (MitOK(mp)) {
        if (mn == 15 && uVPAData::c.AllowExtendedMissions) {
          uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Ext. Misn.")), uScreen::c.cSInfo, uAuxF::No);
          ++mn;
        }
        if (misn == rt::nn(mp)->mission) {
          mis = 16;
        }
      }
      mp = rt::nn(mp)->next;
    }
    hasext = mn == 16 && nu.empty();
    nuitem = 0;
    if (uVPAData::v.Addon.NU && uScreen::c.DullMissions) {
      // 4.0a8: mission by number; 4.0a12: only with DullMissions
      uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Mission nr.")), uScreen::c.cSInfo, uAuxF::No);
      ++mn;
      nuitem = mn;
      if (mis == 0 && misn > 15 && misn < 900) {
        mis = nuitem;
      }
    }
    uScreen::ChooseMenu(x, y, x2, x2 + 152 - 1, uAuxF::Min(mn, 17), uScreen::c.cSInfo, uptcgraph::Yellow, mis, uAuxF::No, uAuxF::No, -1);
    uScreen::NewMenu();
    do {
      if (uScreen::v.MenuKey == 27) {
        break;
      }
      mis = uScreen::v.MenuValue;
      md1 = uAuxF::No;
      md2 = uAuxF::No;
      if (nuitem != 0 && mis == nuitem) {
        uScreen::Clear(x, y, x + 232 - 1, y + 136 - 1);
        uptcgraph::SetColor(uptcgraph::Yellow);
        uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::lit("Mission by number")));
        uptcgraph::SetColor(uScreen::c.cSInfo);
        uptcgraph::OutTextXY(x, y + 16, rt::PStr<255>(rt::lit("Number =")));
        if (misn > 15 && misn < 900) {
          rt::sassign(inter, rt::sv(uStrF::NStr0(misn)));
        } else {
          inter.len = 0;
        }
        rt::sassign(s, rt::sv(uScreen::GetStrMore(x + 72, y + 16, 5, inter)));
        if (rt::as<u8>(s) == 0) {
          break;
        }
        rt::val(rt::sv(s), mis, mn);
        if ((mn != 0 || mis < 1) || mis > 899) {
          break;
        }
        if (mis > 15) {
          uptcgraph::OutTextXY(x, y + 24, rt::PStr<255>(rt::lit("I =")));
          if (misn == mis) {
            rt::sassign(inter, rt::sv(uStrF::NStr0(value2)));
          } else {
            rt::sassign(inter, rt::lit("0"));
          }
          rt::sassign(s, rt::sv(uScreen::GetStrMore(x + 32, y + 24, 5, inter)));
          if (rt::as<u8>(s) == 0) {
            break;
          }
          rt::val(rt::sv(s), uScreen::v.MenuData, mn);
          if ((mn != 0 || uScreen::v.MenuData < 0) || uScreen::v.MenuData > 10000) {
            break;
          }
          uptcgraph::OutTextXY(x, y + 32, rt::PStr<255>(rt::lit("T =")));
          if (misn == mis) {
            rt::sassign(inter, rt::sv(uStrF::NStr0(value1)));
          } else {
            rt::sassign(inter, rt::lit("0"));
          }
          rt::sassign(s, rt::sv(uScreen::GetStrMore(x + 32, y + 32, 5, inter)));
          if (rt::as<u8>(s) == 0) {
            break;
          }
          rt::val(rt::sv(s), uScreen::v.MenuData2, mn);
          if ((mn != 0 || uScreen::v.MenuData2 < 0) || uScreen::v.MenuData2 > 10000) {
            break;
          }
          md1 = uAuxF::Yes;
          md2 = uAuxF::Yes;
        }
      } else if ((hasext && mis == 16) || (mis > 15 && mis <= 15 + (i16)nu.size())) {
        if (!nu.empty()) {
          mp = nu[mis - 16];
        } else {
        uScreen::Clear(x, y, x + 232 - 1, y + 128 - 1);
        mn = 0;
        mis = 1;
        mp = uVPAData::c.MIT;
        while (mp != nullptr) {
          if (MitOK(mp)) {
            uScreen::AddMenuItem(rt::PStr<50>(rt::sv(rt::nn(mp)->name)), uScreen::c.cSInfo, uAuxF::No);
            ++mn;
            if (misn == rt::nn(mp)->mission) {
              mis = mn;
            }
          }
          mp = rt::nn(mp)->next;
        }
        uScreen::ChooseMenu(x, y, x, x + 232 - 1, 16, uScreen::c.cSInfo, uptcgraph::Yellow, mis, uAuxF::No, uAuxF::No, -1);
        uScreen::NewMenu();
        if (uScreen::v.MenuKey == 27) {
          break;
        }
        mis = uScreen::v.MenuValue;
        mn = 0;
        mp = uVPAData::c.MIT;
        while (mp != nullptr) {
          if (MitOK(mp)) {
            ++mn;
            if (mn == mis) {
              break;
            }
          }
          mp = rt::nn(mp)->next;
        }
        }
        if (mp == nullptr) {
          break;
        }
        mis = rt::nn(mp)->mission;
        md1 = (rt::nn(mp)->param & uVPAData::MIT_I) != 0;
        md2 = (rt::nn(mp)->param & uVPAData::MIT_T) != 0;
        if (md1 || md2) {
          uScreen::Clear(x, y, x + 232 - 1, y + 128 - 1);
          uptcgraph::SetColor(uptcgraph::Yellow);
          uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::sv(rt::nn(mp)->name)));
          uptcgraph::SetColor(uScreen::c.cSInfo);
          // Quapla not finished....
          if (mis == uVPAData::c.ExtMissionsStartAt + 18) {
            uptcgraph::OutTextXY(x, y + 40, rt::PStr<255>(rt::lit("Experience added:")));
            uptcgraph::OutTextXY(x, y + 48, rt::PStr<255>(rt::lit("-----------------")));
            if (misn == mis) {
              uptcgraph::OutTextXY(x, y + 64, rt::cat(rt::sv(uStrF::NStr0Pad(value2, 4)), rt::lit(" Sup "), rt::sv(uStrF::NStr0Pad(uVPA3::GetExpShip(sh, value2), 4)), rt::lit(" EXP")));
            }
            for (rt::Up f12(i, 0, 4); f12.go; f12.next()) {
              uptcgraph::OutTextXY(x, y + (11 + i) * 8, rt::cat(rt::sv(uStrF::NStr0Pad(125 * rt::trunc_(rt::exp_((double)i * 0.6931471805599453)), 4)), rt::lit(" Sup "), rt::sv(uStrF::NStr0Pad(uVPA3::GetExpShip(sh, 125 * rt::trunc_(rt::exp_((double)i * 0.6931471805599453))), 4)), rt::lit(" EXP")));
            }
          }
          if (md1) {
            uptcgraph::SetColor(uScreen::c.cSInfo);
            uptcgraph::OutTextXY(x, y + 16, rt::cat(rt::sv(rt::nn(mp)->iname), rt::lit(" =")));
            if (misn == mis) {
              rt::sassign(inter, rt::sv(uStrF::NStr0(value2)));
            } else {
              inter.len = 0;
            }
            L_again:;
            rt::sassign(s, rt::sv(uScreen::GetStrMore(x + ((u8)rt::nn(mp)->iname[0] + 3) * 8, y + 16, 5, inter)));
            if (rt::as<u8>(s) == 0) {
              break;
            } else {
              rt::val(rt::sv(s), uScreen::v.MenuData, mn);
              if ((mn != 0 || uScreen::v.MenuData < 0) || uScreen::v.MenuData > 10000) {
                rt::sassign(inter, rt::sv(s));
                goto L_again;
              }
            }
          }
          if (md2) {
            uptcgraph::SetColor(uScreen::c.cSInfo);
            uptcgraph::OutTextXY(x, y + 24, rt::cat(rt::sv(rt::nn(mp)->tname), rt::lit(" =")));
            if (misn == mis) {
              rt::sassign(inter, rt::sv(uStrF::NStr0(value1)));
            } else {
              inter.len = 0;
            }
            L_again2:;
            rt::sassign(s, rt::sv(uScreen::GetStrMore(x + ((u8)rt::nn(mp)->tname[0] + 3) * 8, y + 24, 5, inter)));
            if (rt::as<u8>(s) == 0) {
              break;
            } else {
              rt::val(rt::sv(s), uScreen::v.MenuData2, mn);
              if ((mn != 0 || uScreen::v.MenuData2 < 0) || uScreen::v.MenuData2 > 10000) {
                rt::sassign(inter, rt::sv(s));
                goto L_again2;
              }
            }
          }
        }
      }
      misn = mis;
      ChooseMission_r = uAuxF::Yes;
    } while (!true);
    return ChooseMission_r;
  }
};
Bool ChooseMission(i16& misn, Bool& md1, Bool& md2, uVPAData::SRec* sh, i16 race, Bool no_tow1, Bool no_plan1, i16 x, i16 y, i16 x2, i32 value1, i32 value2) {
  ChooseMission_F f_{misn, md1, md2, sh, race, no_tow1, no_plan1, x, y, x2, value1, value2};
  return f_.run();
}

i16 GetExpShip(uVPAData::SRec*& sh, i16 sup) {
  double Points;
  i16 Rate;
  i16 GetExpShip_r;
  if (sup < 26) {
    Points = (double)sup;
  } else {
    Points = 25.0 + rt::sqrt_((double)(8 * (sup - 25)));
  }
  Rate = rt::trunc_((double)uVPAData::c.EPTrainingScale[uVPAData::v.player] * ((double)uAuxF::IIF(uHullfunc::ShipOrHullDoes(rt::nn(sh)->ship_id, 33, -1, -1), uVPAData::c.EPAcademyScale[uVPAData::v.player], 100) / 100.0));
  GetExpShip_r = rt::trunc_(rt::fdiv(Points * (double)Rate, rt::sqrt_((double)uVPAData::v.Hulls[rt::nn(sh)->hull].crew) + 1.0));
  return GetExpShip_r;
}

void SetMission() {
  u16 number;
  i16 mis;
  i16 tow;
  Bool md1;
  Bool md2;
  i16 xx0;
  i16 yy0;
  i16 mx;
  i16 my;
  i32 dd;
  i32 nd;
  i16 xx;
  i16 yy;
  Bool gmt;
  Bool NU;
  uVPAData::SRec* h;
  u16 i;
  u16 orace;
  if (((uVPAData::v.turn != uVPAData::c.today || uVPAData::v.lship == nullptr) || rt::nn(uVPAData::v.lship)->owner != uVPAData::v.player) || rt::nn(uVPAData::v.lship)->when != uVPAData::c.today) {
    return;
  }
  number = uVPAData::c.lock & uVPAData::LockLo;
  uMouse::c.MouseDisabled = true;
  uVPAData::UnLockReservedMemory(uScreen::MenuSize(uScreen::MX0, 192, uScreen::MX0 + 232 - 1, 17, uAuxF::No));
  // 4.0a8: one more line
  mis = rt::nn(uVPAData::v.lship)->mission;
  md1 = uAuxF::No;
  md2 = uAuxF::No;
  orace = uVPAData::c.Race[uVPAData::RealShipOwner(number)];
  NU = mis >= 900;
  // TRUE if unload $$$
  if (NU) {
    tow = rt::nn(uVPAData::v.lship)->tow_ship;
  } else {
    tow = 0;
  }
  // unload $$
  gmt = uVPA3::ChooseMission(mis, md1, md2, uVPAData::v.lship, orace, uVPA2::v.ShipN < 2, uVPA2::v.PlanN == 0, uScreen::MX0, 192, uScreen::MX0 + uScreen::PVal - 8, rt::nn(uVPAData::v.lship)->tow_ship, rt::nn(uVPAData::v.lship)->intr_ship);
  uVPAData::LockReservedMemory();
  if (gmt) {
    do {
      if (mis != rt::nn(uVPAData::v.lship)->mission && (mis == 9 || rt::nn(uVPAData::v.lship)->mission == 9)) {
        uVPAData::v.GSOP[1] = 0;
      }
      // Reset GetShipsOverPlanet, Ships will be recalculated
      if (mis == 7) {
        if (rt::nn(uVPAData::v.lship)->mission >= 900) {
          uptcgraph::OutTextXY(uScreen::MX0, 354, rt::PStr<255>(rt::lit("Unload MC first")));
          // Quapla find a better solution
          do {
            uScreen::ArrowBlink(uScreen::SRX + 1 - 16, 352);
          } while (!uKeyboard::KeyPressed());
          rt::nn(uVPAData::v.lship)->mission = rt::nn(uVPAData::v.lship)->mission - 900;
          // will be added later again
          break;
        }
        uScreen::Clear(uScreen::MX0, uVPA2::ListY, uScreen::SRX, 369);
        uptcgraph::SetColor(uptcgraph::Yellow);
        uptcgraph::OutTextXY(uScreen::MX0, uVPA2::ListY, rt::PStr<255>(rt::lit("Tow ship:")));
        uScreen::v.MenuData2 = uVPA3::SelectShip(uScreen::v.lx, uScreen::v.ly, uAuxF::No, uAuxF::No);
        if (uScreen::v.MenuData2 == 0) {
          break;
        }
        md2 = uAuxF::Yes;
      }
      if (mis == 8) {
        uScreen::Clear(uScreen::MX0, uVPA2::ListY, uScreen::SRX, 479);
        uptcgraph::SetColor(uptcgraph::Yellow);
        uptcgraph::OutTextXY(uScreen::MX0, 378, rt::PStr<255>(rt::lit("Select target ship")));
        xx0 = uMouse::v.MouseX;
        yy0 = uMouse::v.MouseY;
        gmt = uVPA4::MouseGetTarget(0, 0, uAuxF::No);
        if (gmt) {
          nd = 1000000000;
          for (rt::Up f13(i, 1, uVPAData::NUM_SHIPS); f13.go; f13.next()) {
            h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
            if (h != nullptr && rt::nn(h)->when == uVPAData::v.turn && h != uVPAData::v.lship && (rt::nn(h)->owner == uVPAData::v.player || uScreen::c.showE)) {
              dd = uVPAData::Distance2(uScreen::v.mmx, uScreen::v.mmy, rt::nn(h)->x, rt::nn(h)->y);
              if (dd < nd) {
                nd = dd;
                xx = rt::nn(h)->x;
                yy = rt::nn(h)->y;
              }
            }
          }
          if (nd != 1000000000) {
            uScreen::Abs2Scr(xx, yy, mx, my);
            uScreen::MoveMouseTo(mx, my);
            uScreen::WriteCoord();
            uptcgraph::SetColor(uptcgraph::Yellow);
            uptcgraph::OutTextXY(uScreen::MX0, uVPA2::ListY, rt::PStr<255>(rt::lit("Intercept ship:")));
            uScreen::v.MenuData = uVPA3::SelectShip(xx, yy, uAuxF::No, uAuxF::No, uAuxF::Yes);
            if (uScreen::v.MenuData == 0) {
              break;
            }
            md1 = uAuxF::Yes;
          }
        }
        uScreen::MoveMouseTo(xx0, yy0);
        if (!gmt) {
          break;
        }
      }
      {
        auto& w4 = (*rt::nn(uVPAData::v.lship));
        uVPAData::SRec want = w4;                          // 1.0.51: not at a ship that nobody sees
        want.mission = mis;
        want.intr_ship = md1 ? uScreen::v.MenuData : 0;
        want.tow_ship = md2 ? uScreen::v.MenuData2 : 0;
        if (const i16 t = uMessages::AssumedTarget(want); t != 0) {
          uScreen::Clear(uScreen::MX0, 328, uScreen::SRX, 479);
          uptcgraph::SetColor(uptcgraph::LightRed);
          uptcgraph::OutTextXY(uScreen::MX0, 344, rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(t)), rt::lit(" is NOT IN SIGHT:")));
          uptcgraph::OutTextXY(uScreen::MX0, 354, rt::PStr<255>(rt::lit("only assumed to be there.")));
          uptcgraph::OutTextXY(uScreen::MX0, 364, rt::cat(mis == 7 ? rt::lit("Tow") : rt::lit("Intercept"), rt::lit(" not possible")));
          do {
            uScreen::ArrowBlink(uScreen::SRX + 1 - 16, 362);
          } while (!uKeyboard::KeyPressed());
          uKeyboard::ReadKey();
          break;
        }
        if ((mis != w4.mission || (md1 && w4.intr_ship != uScreen::v.MenuData)) || (md2 && w4.tow_ship != uScreen::v.MenuData2)) {
          w4.mission = mis;
          w4.intr_ship = uAuxF::IIF(md1, uScreen::v.MenuData, 0);
          w4.tow_ship = uAuxF::IIF(md2, uScreen::v.MenuData2, 0);
          uVPAData::ChangeData(uVPAData::Sh, number);
          if (mis == 8) {
            uVPA2::DrawPath();
            w4.wx = xx - w4.x;
            w4.wy = yy - w4.y;
            if (uScreen::c.showT) {
              uVPA2::DrawMap(uAuxF::Yes);
            } else {
              uVPA2::DrawPath();
            }
          }
        }
      }
    } while (!true);
  }
  if (NU && rt::nn(uVPAData::v.lship)->mission != 7) {
    rt::nn(uVPAData::v.lship)->mission = rt::nn(uVPAData::v.lship)->mission + 900;
    rt::nn(uVPAData::v.lship)->tow_ship = tow;
  }
  uScreen::Clear(uScreen::MX0 - 8, 184, uScreen::MX0 - 1, 359);
  uVPA2::ShipInfo();
  uMouse::c.MouseDisabled = false;
}

Bool ChooseEnemy(i16& en, i16 x, i16 y, i16 x2) {
  u8 i;
  Bool ChooseEnemy_r;
  uScreen::NewMenu();
  uScreen::AddMenuItem(rt::PStr<50>(rt::lit("None")), uScreen::c.cSInfo, uAuxF::No);
  for (rt::Up f14(i, 1, uVPAData::NUM_RACES); f14.go; f14.next()) {
    uScreen::AddMenuItem(rt::PStr<50>(rt::sv(uVPAData::v.RaceName[i])), uScreen::c.cSInfo, uAuxF::No);
  }
  // 4.0: was 1..11
  uScreen::ChooseMenu(x, y, x2, x2 + 152 - 1, 13, uScreen::c.cSInfo, uptcgraph::Yellow, en + 1, uAuxF::No, uAuxF::Yes, -1);
  uScreen::NewMenu();
  ChooseEnemy_r = uScreen::v.MenuKey != 27;
  en = uScreen::v.MenuValue - 1;
  return ChooseEnemy_r;
}

void SetEnemy() {
  i16 en;
  i16 yy;
  if (((uVPAData::v.turn != uVPAData::c.today || uVPAData::v.lship == nullptr) || rt::nn(uVPAData::v.lship)->owner != uVPAData::v.player) || rt::nn(uVPAData::v.lship)->when != uVPAData::c.today) {
    return;
  }
  uMouse::c.MouseDisabled = true;
  en = rt::nn(uVPAData::v.lship)->enemy;
  yy = 200 + uAuxF::IIF(rt::nn(uVPAData::v.lship)->mission > 15, 8, 0);
  uVPAData::UnLockReservedMemory(uScreen::MenuSize(uScreen::MX0, yy, uScreen::SRX - 8, 13, uAuxF::Yes));
  if (uVPA3::ChooseEnemy(en, uScreen::MX0, yy, uScreen::MX0 + uScreen::PVal - 8) && en != rt::nn(uVPAData::v.lship)->enemy) {
    {
      auto& w5 = (*rt::nn(uVPAData::v.lship));
      w5.enemy = en;
      uVPAData::ChangeData(uVPAData::Sh, uVPAData::c.lock & uVPAData::LockLo);
      uScreen::Clear(uScreen::MX0 + uScreen::PVal, yy, uScreen::SRX, 207);
      uptcgraph::SetColor(uScreen::c.cSInfo);
      uptcgraph::OutTextXY(uScreen::MX0 + uScreen::PVal, yy, rt::PStr<255>(rt::sv(uVPAData::v.RaceName[w5.enemy])));
      uVPA2::ShipInfo();                                   // 1.0.36: the hint about cloak and enemy
    }
  }
  uVPAData::LockReservedMemory();
  uMouse::c.MouseDisabled = false;
}

Bool UnloadShip(i16 id) {
  uVPAData::SRec* h;
  uVPAData::PRec* p;
  i16 pn;
  Bool UnloadShip_r;
  UnloadShip_r = uAuxF::No;
  h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[id];
  {
    auto& w6 = (*rt::nn(h));
    if ((((uVPAData::v.turn != uVPAData::c.today || h == nullptr) || w6.owner != uVPAData::v.player) || w6.when != uVPAData::c.today) || w6.T + w6.D + w6.M + w6.Sup + uAuxF::IIF(uVPAData::c.Gambling && uVPAData::IsShipFunc((*rt::nn(h)), uVPAData::hfGambling), 0, w6.colonists) + w6.credits == 0) {
      return UnloadShip_r;
    }
    pn = uVPAData::v.splan[id];
    if (pn == 0) {
      return UnloadShip_r;
    }
    p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[pn];
    if ((p == nullptr || rt::nn(p)->when != uVPAData::c.today) || rt::nn(p)->owner != uVPAData::v.player) {
      return UnloadShip_r;
    }
    rt::nn(p)->T += w6.T;
    w6.T = 0;
    rt::nn(p)->D += w6.D;
    w6.D = 0;
    rt::nn(p)->M += w6.M;
    w6.M = 0;
    rt::nn(p)->supplies += w6.Sup;
    w6.Sup = 0;
    if (!uVPAData::c.Gambling || w6.hull != 42) {
      rt::nn(p)->colonists += w6.colonists;
      w6.colonists = 0;
    }
    rt::nn(p)->funds += w6.credits;
    w6.credits = 0;
    uVPAData::SetShipMass((*rt::nn(h)));
    uVPAData::ChangeData(uVPAData::Sh, id);
    uVPAData::ChangeData(uVPAData::Pl, pn);
    UnloadShip_r = uAuxF::Yes;
    if (uVPAData::c.ltype == uVPAData::LockS && h == uVPAData::v.lship) {
      uVPA2::ShipInfo();
    }
  }
  return UnloadShip_r;
}

void UnloadAllShips() {
  i16 i;
  i16 x;
  i16 y;
  Bool was;
  if (((uVPAData::v.turn != uVPAData::c.today || uVPAData::v.lplan == nullptr) || rt::nn(uVPAData::v.lplan)->when != uVPAData::c.today) || rt::nn(uVPAData::v.lplan)->owner != uVPAData::v.player) {
    return;
  }
  {
    auto& w7 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    x = w7.xyplan[uVPA2::v.PlanN][1];
    y = w7.xyplan[uVPA2::v.PlanN][2];
  }
  was = uAuxF::No;
  for (rt::Up f15(i, 1, uVPAData::NUM_SHIPS); f15.go; f15.next()) {
    if (uVPAData::ShipIsHere(i, x, y)) {
      was = uVPA3::UnloadShip(i) || was;
    }
  }
  // U or was! not the reverse!!
  if (was) {
    uVPA4::PlanetInfo();
  }
}

struct LoadForBuild_F {
  i16 i;
  i16 cost;
  uVPAData::PRec* p;
  i16 real_race;
  void HowMany(Bool fgt) {
    rt::PStr<10> s;
    u16 ch;
    i16 n;
    uScreen::Clear(uScreen::MX0, 336, uScreen::SRX, 351);
    uptcgraph::SetColor(uScreen::c.cSInfo);
    uptcgraph::OutTextXY(uScreen::MX0, 336, rt::PStr<255>(rt::lit("Build how many")));
    if (fgt) {
      rt::sassign(s, rt::lit("fighters\?"));
    } else {
      rt::sassign(s, rt::lit("torpedoes\?"));
    }
    uptcgraph::OutTextXY(uScreen::MX0, 344, rt::PStr<255>(rt::sv(s)));
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    n = 0;
    do {
      uScreen::Clear(uScreen::SRX + 1 - 32, 344, uScreen::SRX, 351);
      uptcgraph::SetColor(uScreen::c.cSInfo);
      uptcgraph::OutTextXY(uScreen::SRX + 1 - 32, 344, rt::PStr<255>(rt::sv(uStrF::NStr0(n))));
      uptcgraph::SetColor(uptcgraph::Yellow);
      uptcgraph::Line(uScreen::SRX + 1 - 32, 351, uScreen::SRX + 1 - 32 + 23, 351);
      do {
        uScreen::ArrowBlink(uScreen::SRX + 1 - 32 - 24, 344);
      } while (!uKeyboard::KeyPressed());
      uptcgraph::SetColor(uptcgraph::Black);
      uptcgraph::Line(uScreen::SRX + 1 - 32, 351, uScreen::SRX + 1 - 32 + 23, 351);
      ch = uKeyboard::ReadKey();
      switch (ch) {
      case 19200: {
        n = uAuxF::IIF((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0, uAuxF::Max(n - 1, 0), 0);
        break;
      }
      case 19712: {
        n = uAuxF::IIF((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0, uAuxF::Min(n + 1, i), i);
        break;
      }
      case 29440: {
        n = uAuxF::Max(n - 10, 0);
        break;
      }
      case 29696: {
        n = uAuxF::Min(n + 10, i);
        break;
      }
      case 39680: {
        n = uAuxF::Max(n - 100, 0);
        break;
      }
      case 40192: {
        n = uAuxF::Min(n + 100, i);
        break;
      }
      case 48 ... 57: {
        uScreen::c.GetStr1stKey = ch;
        rt::sassign(s, rt::sv(uScreen::GetStr(uScreen::SRX + 1 - 32, 344, 3)));
        if (uScreen::v.GetStrKey == 13) {
          n = uAuxF::Min(uAuxF::Max(uStrF::Value(rt::PStr<20>(rt::sv(s))), 0), i);
        }
        break;
      }
      case 15104: {
        uScreen::c.helpscr = 5;
        uScreen::Help();
        uScreen::c.helpscr = 0;
        uVPA2::DrawMap(uAuxF::Yes);
        break;
      }
      }
    } while (!(ch == 13 || ch == 27));
    i = n;
  }
  void run() {
    real_race = uVPAData::c.Race[uVPAData::RealShipOwner(uVPAData::c.lock & uVPAData::LockLo)];
    {
      auto& w8 = (*rt::nn(uVPAData::v.lship));
      if ((((uVPAData::v.turn != uVPAData::c.today || uVPAData::v.lship == nullptr) || w8.owner != uVPAData::v.player) || w8.when != uVPAData::c.today) || uVPA2::v.PlanN == 0) {
        return;
      }
      p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[uVPA2::v.PlanN];
      if ((p == nullptr || rt::nn(p)->when != uVPAData::c.today) || rt::nn(p)->owner != uVPAData::v.player) {
        return;
      }
      i = uVPAData::v.Hulls[w8.hull].cargo - w8.T - w8.D - w8.M - w8.Sup - w8.colonists - w8.TFnum;
      if (w8.bays > 0 && rt::in(real_race, {{9,11}})) {
        if ((real_race == 9 && !uVPAData::c.RobFBuild) || (real_race == 11 && !uVPAData::c.ColFBuild)) {
          return;
        }
        if ((i < 10 || rt::nn(p)->T < 3) || rt::nn(p)->M < 2) {
          if (uVPAData::v.Addon.NUNS && rt::nn(p)->funds < 5) {
            return;
          }
          if (!uVPAData::v.Addon.NUNS && rt::nn(p)->supplies < 5) {
            return;
          }
        }
        if (uVPAData::v.Addon.NUNS) {
          i = uAuxF::MinL(uAuxF::MinL(uAuxF::Min(rt::nn(p)->T / 3, rt::nn(p)->M / 2), rt::nn(p)->funds / 5), i / 5);
        } else {
          i = uAuxF::MinL(uAuxF::MinL(uAuxF::Min(rt::nn(p)->T / 3, rt::nn(p)->M / 2), rt::nn(p)->supplies / 5), i / 10);
        }
        HowMany(uAuxF::Yes);
        if (i == 0) {
          uVPA2::ShipInfo();
          return;
        }
        w8.T += i * 3;
        rt::nn(p)->T -= i * 3;
        w8.M += i * 2;
        rt::nn(p)->M -= i * 2;
        if (uVPAData::v.Addon.NUNS) {
          w8.credits += i * 5;
          rt::nn(p)->funds -= i * 5;
        } else {
          w8.Sup += i * 5;
          rt::nn(p)->supplies -= i * 5;
        }
        if (real_race != 10 && !uVPAData::FCEq(w8.fcode, rt::lit("lfm"))) {
          w8.mission = 9;
        }
      } else if (w8.launchers > 0) {
        cost = uVPAData::v.Torps[w8.Tl].cost;
        if (((((i < 3 || rt::nn(p)->T == 0) || rt::nn(p)->D == 0) || rt::nn(p)->M == 0) || 10000 - w8.credits < cost) || (i64)rt::nn(p)->funds + rt::nn(p)->supplies < cost) {
          return;
        }
        i = uAuxF::MinL(uAuxF::MinL(uAuxF::MinL(uAuxF::MinL(uAuxF::MinL(rt::nn(p)->T, rt::nn(p)->D), rt::nn(p)->M), rt::idiv((i64)rt::nn(p)->funds + rt::nn(p)->supplies, cost)), i / 3), rt::idiv(10000 - w8.credits, cost));
        HowMany(uAuxF::No);
        if (i == 0) {
          uVPA2::ShipInfo();
          return;
        }
        w8.T += i;
        rt::nn(p)->T -= i;
        w8.D += i;
        rt::nn(p)->D -= i;
        w8.M += i;
        rt::nn(p)->M -= i;
        w8.credits += i * cost;
        rt::nn(p)->funds -= i * cost;
        if (rt::nn(p)->funds < 0) {
          rt::nn(p)->supplies += rt::nn(p)->funds;
          rt::nn(p)->funds = 0;
        }
        rt::cassign(w8.fcode, rt::lit("mkt"));
      } else {
        return;
      }
    }
    uVPAData::SetShipMass((*rt::nn(uVPAData::v.lship)));
    uVPAData::ChangeData(uVPAData::Sh, uVPAData::c.lock & uVPAData::LockLo);
    uVPAData::ChangeData(uVPAData::Pl, uVPA2::v.PlanN);
    uVPA2::ShipInfo();
  }
};
void LoadForBuild() {
  uVPAData::CloneKeep keep;
  LoadForBuild_F f_{};
  f_.run();
}

void ChgSupplies(i32 amt) {
  {
    auto& w9 = (*rt::nn(uVPAData::v.lplan));
    w9.supplies += amt;
    uVPAData::ChangeData(uVPAData::Pl, uVPAData::c.lock & uVPAData::LockLo);
    uScreen::Clear(uScreen::MX0 + uScreen::PVal, 256, uScreen::MX0 + uScreen::P1 - 9, 263);
    uptcgraph::SetColor(uScreen::c.cPInfo);
    uptcgraph::OutTextXY(uScreen::MX0 + uScreen::PVal, 256, rt::PStr<255>(rt::sv(uStrF::NStr0(w9.supplies))));
    uScreen::Clear(uScreen::MX0 + uScreen::PVal, 264, uScreen::MX0 + uScreen::P1 - 1, 271);
    uptcgraph::OutTextXY(uScreen::MX0 + uScreen::PVal, 264, rt::PStr<255>(rt::sv(uStrF::NStr0(w9.funds))));
    uVPA4::WriteMcSup();
  }
}

void ChgFunds(i32 amt) {
  {
    auto& w10 = (*rt::nn(uVPAData::v.lplan));
    w10.funds += amt;
    uVPAData::ChangeData(uVPAData::Pl, uVPAData::c.lock & uVPAData::LockLo);
    uScreen::Clear(uScreen::MX0 + uScreen::PVal, 264, uScreen::MX0 + uScreen::P1 - 1, 271);
    uptcgraph::SetColor(uScreen::c.cPInfo);
    uptcgraph::OutTextXY(uScreen::MX0 + uScreen::PVal, 264, rt::PStr<255>(rt::sv(uStrF::NStr0(w10.funds))));
    uVPA4::WriteMcSup();
  }
}

void SellSupplies(i32 amt) {
  uVPA3::ChgSupplies(-(i64)amt);
  uVPA3::ChgFunds(amt);
}

i32 SoldSupp(i16 id) {
  i16 i;
  i32 dsupp;
  i32 SoldSupp_r;
  i = uVPAData::PDSearch(id);
  // MUST be i<>0
  {
    auto& w11 = (*rt::nn(uVPAData::c.PDis))[i];
    dsupp = (i64)w11.supplies + w11.mines + w11.factories + w11.defense;
  }
  {
    auto& w12 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[id]));
    dsupp -= (i64)w12.supplies + w12.mines + w12.factories + w12.defense;
  }
  for (rt::Up f16(i, 1, uVPAData::NUM_SHIPS); f16.go; f16.next()) {
    if (uVPAData::v.splan[i] == id) {
      {
        auto& w13 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i]));
        if (w13.owner == uVPAData::v.player) {
          dsupp -= w13.Sup + w13.CS + w13.TS;
        }
      }
    }
  }
  SoldSupp_r = dsupp;
  return SoldSupp_r;
}

struct BuildStructures_F {
  uVPAData::MFDtype mfd;
  void* mfdpp;
  uVPA3::MFDarr mfd0;
  uVPA3::MFDarr mfd1;
  u16 ch;
  i16 x;
  i16 y;
  i16 k;
  rt::PStr<3> s;
  uVPAData::MFDtype mf;
  i32 suppsold;
  i32 l;
  void PutNum() {
    uScreen::Clear(x, y, x + 24 - 1, y + 7);
    uptcgraph::SetColor(uScreen::c.cPInfo);
    rt::str(rt::fi((*rt::nn(rt::as<uVPA3::MFDarr*>(mfdpp)))[mfd], 3), s);
    uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::sv(s)));
  }
  void BuildStruct(i32 amt) {
    amt = uAuxF::Min(uAuxF::Max((i64)amt + (*rt::nn(rt::as<uVPA3::MFDarr*>(mfdpp)))[mfd], mfd0[mfd]), mfd1[mfd]) - (*rt::nn(rt::as<uVPA3::MFDarr*>(mfdpp)))[mfd];
    if (amt == 0) {
      return;
    }
    {
      auto& w14 = (*rt::nn(uVPAData::v.lplan));
      if (uVPAData::v.Addon.NUNS) {
        amt = uAuxF::MinL(amt, rt::idiv(w14.funds, uVPAData::c.mfdCost[mfd] + 1));
      } else {
        amt = uAuxF::MinL(uAuxF::MinL(amt, w14.supplies), rt::idiv((i64)w14.funds + w14.supplies, uVPAData::c.mfdCost[mfd] + 1));
      }
      if (amt == 0) {
        return;
      }
      if (uVPAData::v.Addon.NUNS) {
        uVPA3::ChgFunds(-(i64)amt);
      } else {
        uVPA3::ChgSupplies(-(i64)amt);
      }
      uVPA3::ChgFunds(-((i64)amt * uVPAData::c.mfdCost[mfd]));
      if (amt > 0) {
        if (w14.funds < 0 && !uVPAData::v.Addon.NUNS) {
          suppsold -= w14.funds;
          // funds<0 here
          uVPA3::SellSupplies(-(i64)w14.funds);
        }
      } else if (suppsold > 0 && !uVPAData::v.Addon.NUNS) {
        l = uAuxF::MinL(suppsold, w14.funds);
        suppsold -= l;
        uVPA3::SellSupplies(-(i64)l);
      }
      (*rt::nn(rt::as<uVPA3::MFDarr*>(mfdpp)))[mfd] += amt;
      uVPAData::ChangeData(uVPAData::Pl, uVPAData::c.lock & uVPAData::LockLo);
      if (mfd == uVPAData::_Mine) {
        uVPA4::WriteMiningRate();
      }
      if (mfd == uVPAData::_Defense) {
        uScreen::WritePlanCombatStrength(uVPAData::PlanetID(uVPAData::v.lplan));
      }
      if (mfd != uVPAData::_Defense) {
        if (w14.Nrace != 0) {
          uScreen::WriteHChange(uAuxF::Yes);
        }
        uScreen::WriteHChange(uAuxF::No);
      }
      uVPA4::WriteNext(uVPAData::c.lock & uVPAData::LockLo);
    }
  }
  void run() {
    if (((uVPAData::v.turn != uVPAData::c.today || uVPAData::v.lplan == nullptr) || rt::nn(uVPAData::v.lplan)->when != uVPAData::c.today) || rt::nn(uVPAData::v.lplan)->owner != uVPAData::v.player) {
      return;
    }
    {
      auto& w15 = (*rt::nn(uVPAData::v.lplan));
      mfdpp = &w15.mines;
      k = uVPAData::PDSearch(uVPAData::c.lock & uVPAData::LockLo);
      // MUST be k<>0
      rt::move(&(*rt::nn(uVPAData::c.PDis))[k].mines, &mfd0, (int)sizeof(uVPA3::MFDarr));
      for (rt::Up f17(mf, uVPAData::_Mine, uVPAData::_Defense); f17.go; f17.next()) {
        if (w15.colonists <= uVPAData::c.mfdFNum[mf]) {
          mfd1[mf] = w15.colonists;
        } else if (uVPAData::v.Addon.NU) {
          mfd1[mf] = rt::trunc_(rt::sqrt_((double)((i64)w15.colonists - uVPAData::c.mfdFNum[mf]))) + uVPAData::c.mfdFNum[mf];
        } else {
          mfd1[mf] = rt::round_(rt::sqrt_((double)((i64)w15.colonists - uVPAData::c.mfdFNum[mf]))) + uVPAData::c.mfdFNum[mf];
        }
        mfd1[mf] = uAuxF::Max(mfd0[mf], mfd1[mf]);
      }
    }
    suppsold = uVPA3::SoldSupp(uVPAData::c.lock & uVPAData::LockLo);
    // MouseOff;
    uMouse::c.MouseDisabled = true;
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    x = uScreen::MX0 + 88;
    y = 224 + (u8)mfd * 8;
    uScreen::Clear(x - 16, 224, x - 1, 247);
    do {
      PutNum();
      uptcgraph::SetColor(uptcgraph::Yellow);
      uptcgraph::Line(x, y + 7, x + 23, y + 7);
      do {
        uScreen::ArrowBlink(x - 16, y);
      } while (!uKeyboard::KeyPressed());
      uptcgraph::SetColor(uptcgraph::Black);
      uptcgraph::Line(x, y + 7, x + 23, y + 7);
      ch = uKeyboard::ReadKey();
      switch (ch) {
      case 18432: {
        uScreen::Clear(x - 16, y, x - 1, y + 7);
        if (mfd == uVPAData::_Mine) {
          mfd = uVPAData::_Defense;
        } else {
          rt::inc(mfd, -1);
        }
        y = 224 + (u8)mfd * 8;
        break;
      }
      case 20480: {
        uScreen::Clear(x - 16, y, x - 1, y + 7);
        if (mfd == uVPAData::_Defense) {
          mfd = uVPAData::_Mine;
        } else {
          rt::inc(mfd, 1);
        }
        y = 224 + (u8)mfd * 8;
        break;
      }
      case 19200: {
        if ((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0) {
          BuildStruct(-1);
        } else {
          BuildStruct(mfd0[mfd] - (*rt::nn(rt::as<uVPA3::MFDarr*>(mfdpp)))[mfd]);
        }
        break;
      }
      case 19712: {
        if ((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0) {
          BuildStruct(1);
        } else {
          BuildStruct(mfd1[mfd] - (*rt::nn(rt::as<uVPA3::MFDarr*>(mfdpp)))[mfd]);
        }
        break;
      }
      case 29440: {
        BuildStruct(-10);
        break;
      }
      case 29696: {
        BuildStruct(10);
        break;
      }
      case 39680: {
        BuildStruct(-100);
        break;
      }
      case 40192: {
        BuildStruct(100);
        break;
      }
      case 48 ... 57: {
        uScreen::c.GetStr1stKey = ch;
        rt::sassign(s, rt::sv(uScreen::GetStr(x, y, 3)));
        if (uScreen::v.GetStrKey == 13) {
          k = uAuxF::Min(uAuxF::Max(uStrF::Value(rt::PStr<20>(rt::sv(s))), mfd0[mfd]), mfd1[mfd]);
          BuildStruct(k - (*rt::nn(rt::as<uVPA3::MFDarr*>(mfdpp)))[mfd]);
        }
        break;
      }
      case 15104: {
        uScreen::c.helpscr = 5;
        uScreen::Help();
        uScreen::c.helpscr = 0;
        uVPA2::DrawMap(uAuxF::Yes);
        break;
      }
      }
    } while (!(ch == 13 || ch == 27));
    uVPA4::PlanetInfo();
    uMouse::c.MouseDisabled = false;
  }
};
void BuildStructures(uVPAData::MFDtype mfd) {
  uVPAData::CloneKeep keep;
  BuildStructures_F f_{mfd};
  f_.run();
}

void SellSupp() {
  uVPAData::CloneKeep keep;
  i16 x;
  i16 y;
  i32 k;
  i32 sp0;
  i32 ds;
  rt::PStr<6> s;
  u16 ch;
  void* spp;
  if (((uVPAData::v.turn != uVPAData::c.today || uVPAData::v.lplan == nullptr) || rt::nn(uVPAData::v.lplan)->when != uVPAData::c.today) || rt::nn(uVPAData::v.lplan)->owner != uVPAData::v.player) {
    return;
  }
  spp = &rt::nn(uVPAData::v.lplan)->supplies;
  sp0 = (i64)(*rt::nn(rt::as<i32*>(spp))) + uAuxF::MinL(uVPA3::SoldSupp(uVPAData::c.lock & uVPAData::LockLo), rt::nn(uVPAData::v.lplan)->funds);
  // MouseOff;
  uMouse::c.MouseDisabled = true;
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
  x = uScreen::MX0 + uScreen::PVal;
  y = 256;
  do {
    ds = (i64)sp0 - (*rt::nn(rt::as<i32*>(spp)));
    uScreen::Clear(x, y, uScreen::MX0 + uScreen::P1 - 1, y + 7);
    uVPA4::WriteNext(uVPAData::c.lock & uVPAData::LockLo);
    uptcgraph::SetColor(uScreen::c.cPInfo);
    uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::sv(uStrF::NStr0(rt::nn(uVPAData::v.lplan)->supplies))));
    uptcgraph::SetColor(uptcgraph::Yellow);
    uptcgraph::Line(x, y + 7, x + 47, y + 7);
    do {
      uScreen::ArrowBlink(x + 40, y);
    } while (!uKeyboard::KeyPressed());
    uptcgraph::SetColor(uptcgraph::Black);
    uptcgraph::Line(x, y + 7, x + 47, y + 7);
    ch = uKeyboard::ReadKey();
    switch (ch) {
    case 19200: {
      if ((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0) {
        uVPA3::SellSupplies(-(i64)uAuxF::MinL(1, ds));
      } else {
        uVPA3::SellSupplies(-(i64)ds);
      }
      break;
    }
    case 19712: {
      if ((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0) {
        uVPA3::SellSupplies(uAuxF::MinL(1, (*rt::nn(rt::as<i32*>(spp)))));
      } else {
        uVPA3::SellSupplies((*rt::nn(rt::as<i32*>(spp))));
      }
      break;
    }
    case 29440: {
      uVPA3::SellSupplies(-(i64)uAuxF::MinL(10, ds));
      break;
    }
    case 29696: {
      uVPA3::SellSupplies(uAuxF::MinL(10, (*rt::nn(rt::as<i32*>(spp)))));
      break;
    }
    case 39680: {
      uVPA3::SellSupplies(-(i64)uAuxF::MinL(100, ds));
      break;
    }
    case 40192: {
      uVPA3::SellSupplies(uAuxF::MinL(100, (*rt::nn(rt::as<i32*>(spp)))));
      break;
    }
    case 48 ... 57: {
      uScreen::c.GetStr1stKey = ch;
      rt::sassign(s, rt::sv(uScreen::GetStr(x, y, 6)));
      if (uScreen::v.GetStrKey == 13) {
        k = uAuxF::MinL(uAuxF::MaxL(uStrF::Value(rt::PStr<20>(rt::sv(s))), 0), sp0);
        uVPA3::SellSupplies((i64)(*rt::nn(rt::as<i32*>(spp))) - k);
      }
      break;
    }
    case 15104: {
      uScreen::c.helpscr = 5;
      uScreen::Help();
      uScreen::c.helpscr = 0;
      uVPA2::DrawMap(uAuxF::Yes);
      break;
    }
    }
  } while (!(ch == 13 || ch == 27));
  uVPA4::PlanetInfo();
  uMouse::c.MouseDisabled = false;
}

void BuildBase() {
  uVPAData::TFullPrice sbc;
  if (uVPAData::v.turn != uVPAData::c.today || uVPAData::v.lplan == nullptr) {
    return;
  }
  {
    auto& w16 = (*rt::nn(uVPAData::v.lplan));
    if ((((w16.when != uVPAData::c.today || w16.owner != uVPAData::v.player) || (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->eplan[uVPAData::c.lock & uVPAData::LockLo].activity & 128) != 0) || w16.build == 1) || !uVPAData::PlanetCanBuildBase(uVPAData::v.lplan)) {
      return;
    }
    uVPAData::GetBaseCost(w16.owner, sbc);
    uVPAData::PlanetoidBaseCost(uVPAData::v.lplan, sbc);
    // 4.1.1
    w16.T -= sbc.Tri;
    w16.D -= sbc.Dur;
    w16.M -= sbc.Mol;
    w16.supplies -= sbc.Supplies;
    w16.funds -= sbc.MC;
    if (w16.funds < 0) {
      uVPA3::SellSupplies(-(i64)w16.funds);
    }
    w16.build = 1;
    uVPAData::ChangeData(uVPAData::Pl, uVPAData::c.lock & uVPAData::LockLo);
    {
      auto& w17 = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->eplan[uVPAData::c.lock & uVPAData::LockLo];
      w17.activity = w17.activity | 128;
    }
    uVPA2::DrawMap(uAuxF::No);
  }
  uVPA4::PlanetInfo();
}

void CancelBase() {
  uVPAData::TFullPrice sbc;
  if (uVPAData::v.turn != uVPAData::c.today || uVPAData::v.lplan == nullptr) {
    return;
  }
  {
    auto& w18 = (*rt::nn(uVPAData::v.lplan));
    if ((w18.when != uVPAData::c.today || w18.owner != uVPAData::v.player) || w18.build == 0) {
      return;
    }
    uVPAData::GetBaseCost(w18.owner, sbc);
    uVPAData::PlanetoidBaseCost(uVPAData::v.lplan, sbc);
    // 4.1.1
    w18.T += sbc.Tri;
    w18.D += sbc.Dur;
    w18.M += sbc.Mol;
    w18.funds += sbc.MC;
    w18.supplies += sbc.Supplies;
    w18.build = 0;
    uVPAData::ChangeData(uVPAData::Pl, uVPAData::c.lock & uVPAData::LockLo);
    {
      auto& w19 = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->eplan[uVPAData::c.lock & uVPAData::LockLo];
      w19.activity = w19.activity & 127;
    }
    uVPA2::DrawMap(uAuxF::No);
  }
  uVPA4::PlanetInfo();
}

struct IncreaseBaseDefense_F {
  u16 ch;
  i16 bd0;
  void* bdp;
  i16 x;
  i16 y;
  i16 k;
  i32 suppsold;
  i32 l;
  rt::PStr<3> s;
  uVPAData::BRec b;
  void WriteRes() {
    uScreen::Clear(x, y, x + 23, y + 7);
    uptcgraph::SetColor(uScreen::c.cBInfo);
    uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::sv(uStrF::NStr0(rt::nn(uVPAData::v.lbase)->defense))));
    uVPA4::WriteBaseNext();
  }
  void BuildBDef(i32 amt) {
    amt = uAuxF::Min(uAuxF::Max((i64)amt + (*rt::nn(rt::as<i16*>(bdp))), bd0), uVPAData::NuMaxBaseDef(uVPAData::PlanetIdOf(uVPAData::v.lplan), rt::nn(uVPAData::v.lplan)->owner)) - (*rt::nn(rt::as<i16*>(bdp)));
    if (amt == 0) {
      return;
    }
    {
      auto& w20 = (*rt::nn(uVPAData::v.lplan));
      amt = uAuxF::MinL(uAuxF::MinL(amt, w20.D), ((i64)w20.funds + w20.supplies) / 10);
      if (amt == 0) {
        return;
      }
      w20.D -= amt;
      w20.funds -= (i64)amt * 10;
      if (amt > 0) {
        if (w20.funds < 0) {
          suppsold -= w20.funds;
          // funds<0 here
          w20.supplies += w20.funds;
          w20.funds = 0;
        }
      } else if (suppsold > 0) {
        l = uAuxF::MinL(suppsold, w20.funds);
        suppsold -= l;
        w20.supplies += l;
        w20.funds -= l;
      }
      rt::nn(uVPAData::v.lbase)->defense += amt;
      uVPAData::ChangeData(uVPAData::Pl, uVPA2::v.PlanN);
      uVPAData::ChangeData(uVPAData::Ba, uVPA2::v.PlanN);
    }
  }
  void run() {
    if ((((uVPAData::v.turn != uVPAData::c.today || uVPAData::v.lbase == nullptr) || rt::nn(uVPAData::v.lbase)->owner != uVPAData::v.player) || uVPAData::v.lplan == nullptr) || rt::nn(uVPAData::v.lplan)->owner != uVPAData::v.player) {
      return;
    }
    bdp = &rt::nn(uVPAData::v.lbase)->defense;
    // bd0:=bd^;
    uVPAData::LoadBDis(uVPAData::c.lock & uVPAData::LockLo, b);
    bd0 = b.defense;
    suppsold = uVPA3::SoldSupp(uVPAData::c.lock & uVPAData::LockLo);
    // MouseOff;
    uMouse::c.MouseDisabled = true;
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    x = uScreen::MX0 + 88;
    y = 96;
    uptcgraph::SetColor(uScreen::c.cBInfo);
    do {
      WriteRes();
      uptcgraph::SetColor(uptcgraph::Yellow);
      uptcgraph::Line(x, y + 7, x + 23, y + 7);
      do {
        uScreen::ArrowBlink(x + 32, y);
      } while (!uKeyboard::KeyPressed());
      uptcgraph::SetColor(uptcgraph::Black);
      uptcgraph::Line(x, y + 7, x + 23, y + 7);
      ch = uKeyboard::ReadKey();
      switch (ch) {
      case 19200: {
        if ((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0) {
          BuildBDef(-1);
        } else {
          BuildBDef(bd0 - (*rt::nn(rt::as<i16*>(bdp))));
        }
        break;
      }
      case 19712: {
        if ((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0) {
          BuildBDef(1);
        } else {
          BuildBDef(uVPAData::NuMaxBaseDef(uVPAData::PlanetIdOf(uVPAData::v.lplan), rt::nn(uVPAData::v.lplan)->owner) - (*rt::nn(rt::as<i16*>(bdp))));
        }
        break;
      }
      case 29440: {
        BuildBDef(-10);
        break;
      }
      case 29696: {
        BuildBDef(10);
        break;
      }
      case 39680: {
        BuildBDef(-100);
        break;
      }
      case 40192: {
        BuildBDef(100);
        break;
      }
      case 48 ... 57: {
        uScreen::c.GetStr1stKey = ch;
        rt::sassign(s, rt::sv(uScreen::GetStr(x, y, 3)));
        if (uScreen::v.GetStrKey == 13) {
          k = uAuxF::Min(uAuxF::Max(uStrF::Value(rt::PStr<20>(rt::sv(s))), bd0), uVPAData::NuMaxBaseDef(uVPAData::PlanetIdOf(uVPAData::v.lplan), rt::nn(uVPAData::v.lplan)->owner));
          BuildBDef(k - (*rt::nn(rt::as<i16*>(bdp))));
        }
        break;
      }
      case 15104: {
        uScreen::c.helpscr = 5;
        uScreen::Help();
        uScreen::c.helpscr = 0;
        uVPA2::DrawMap(uAuxF::Yes);
        break;
      }
      }
    } while (!(ch == 13 || ch == 27));
    uVPA4::BaseInfo();
    uMouse::c.MouseDisabled = false;
  }
};
void IncreaseBaseDefense() {
  uVPAData::CloneKeep keep;
  IncreaseBaseDefense_F f_{};
  f_.run();
}

// 4.0a12: own trade station (planets.nu hull 171..173) at warp 0, undamaged,
// within 100 ly of planet pid - as the planets.nu client checks it
Bool NuTradeStationNear(i16 pid) {
  i16 k;
  uVPAData::SRec* h;
  i32 nh;
  i16 px;
  i16 py;
  Bool NuTradeStationNear_r;
  NuTradeStationNear_r = uAuxF::No;
  if (pid < 1 || pid > uVPAData::NUM_PLANETS) {
    return NuTradeStationNear_r;
  }
  px = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[pid][1];
  py = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[pid][2];
  for (rt::Up f18(k, 1, uVPAData::NUM_SHIPS); f18.go; f18.next()) {
    h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[k];
    if (h != nullptr && rt::nn(h)->when == uVPAData::v.turn && rt::nn(h)->owner == uVPAData::v.player && rt::nn(h)->warp == 0 && rt::nn(h)->damage == 0) {
      nh = uNuGame::NuHullOf(rt::nn(h)->hull);
      if (nh >= 171 && nh <= 173 && uVPAData::Distance2(px, py, rt::nn(h)->x, rt::nn(h)->y) <= 10000) {
        // The client's "not at a planet" test never fires (it reads ship.X/ship.Y,
        // which do not exist), so the orders are offered with a station in orbit too.
        NuTradeStationNear_r = uAuxF::Yes;
        return NuTradeStationNear_r;
      }
    }
  }
  return NuTradeStationNear_r;
}

// 4.0a12: would the planets.nu client offer primary order o (7..23) for the base at planet pid?
Bool NuOrderOK(i16 o, i16 pid) {
  Bool ts;
  Bool NuOrderOK_r;
  NuOrderOK_r = uAuxF::Yes;
  if (uScreen::c.DullMissions || !uNuGame::v.NuInfo) {
    return NuOrderOK_r;
  }
  ts = uVPA3::NuTradeStationNear(pid);
  switch (o) {
  case 7: case 8: {
    NuOrderOK_r = uNuGame::v.NuAdv[38] || ts;
    break;
  }
  case 9: {
    NuOrderOK_r = uNuGame::v.NuAdv[39];
    break;
  }
  case 10: {
    NuOrderOK_r = uNuGame::v.NuAdv[39] && uVPAData::c.Race[uVPAData::v.player] == 7;
    break;
  }
  case 11: {
    NuOrderOK_r = uNuGame::v.NuAdv[40] || uNuGame::v.NuAdv[41];
    break;
  }
  case 12: case 13: {
    NuOrderOK_r = uNuGame::v.NuAdv[57] && uVPAData::c.Race[uVPAData::v.player] == 8;
    break;
  }
  case 16 ... 21: {
    NuOrderOK_r = ts;
    break;
  }
  case 22: case 23: {
    NuOrderOK_r = ts && !uVPAData::v.Addon.NUNS;
    break;
  }
  }
  return NuOrderOK_r;
}

rt::PStr<255> BaseOrdText(i16 o) {
  rt::PStr<255> BaseOrdText_r;
  switch (o) {
  case 1: {
    rt::sassign(BaseOrdText_r, rt::lit("Fills the fuel tanks of your ships here - and of ships with the planet's friendly code - with neutronium from the planet."));
    break;
  }
  case 2: {
    rt::sassign(BaseOrdText_r, rt::lit("Builds the starbase defence up to the maximum, paid with the planet's money and duranium."));
    break;
  }
  case 3: {
    rt::sassign(BaseOrdText_r, rt::lit("Loads torpedoes of the right type from the base onto your ships here that have launchers (also ships with the planet's friendly code)."));
    break;
  }
  case 4: {
    rt::sassign(BaseOrdText_r, rt::lit("Your ships here - and ships with the planet's friendly code - unload all cargo and money onto the planet."));
    break;
  }
  case 5: {
    rt::sassign(BaseOrdText_r, rt::lit("The base repairs the damage that enemy ships did to it."));
    break;
  }
  case 6: {
    rt::sassign(BaseOrdText_r, rt::lit("Enemy ships here with the planet's friendly code surrender to the base. Ships without fuel surrender whatever their code."));
    break;
  }
  case 7: {
    rt::sassign(BaseOrdText_r, rt::lit("Sends all money of the planet to the bases with Receive Megacredits, shared evenly. Needs Starbase Money Transfer or your Trade Station near."));
    break;
  }
  case 8: {
    rt::sassign(BaseOrdText_r, rt::lit("Receives the money that bases with Send Megacredits send."));
    break;
  }
  case 9: {
    rt::sassign(BaseOrdText_r, rt::lit("The base lays a minefield around the planet (advantage Starbase Mine Laying)."));
    break;
  }
  case 10: {
    rt::sassign(BaseOrdText_r, rt::lit("The base lays a web minefield around the planet (Crystals, advantage Starbase Mine Laying)."));
    break;
  }
  case 11: {
    rt::sassign(BaseOrdText_r, rt::lit("The beams of the base sweep enemy mines; with Starbase Fighter Sweeping its fighters also sweep up to 100 ly (no web mines)."));
    break;
  }
  case 12: {
    rt::sassign(BaseOrdText_r, rt::lit("Sends all fighters of the base to bases or Gorbies within 200 ly with Receive Fighters, or to the target set."));
    break;
  }
  case 13: {
    rt::sassign(BaseOrdText_r, rt::lit("Receives the fighters that bases and Gorbies with Send Fighters send."));
    break;
  }
  case 14: case 15: {
    rt::sassign(BaseOrdText_r, rt::lit("A planets.nu order that is set by number; see the planets.nu help."));
    break;
  }
  case 16: case 18: case 20: case 22: {
    rt::sassign(BaseOrdText_r, rt::cat(rt::lit("Only with your Trade Station near (warp 0, undamaged, within 100 ly): sends all "), rt::sv(uVPA3::pc.BaseOrdText_Res[(o - 16) / 2]), rt::lit(" of the planet to the bases of the same trade "), rt::lit("network that receive it.")));
    break;
  }
  case 17: case 19: case 21: case 23: {
    rt::sassign(BaseOrdText_r, rt::cat(rt::lit("Only with your Trade Station near: receives the "), rt::sv(uVPA3::pc.BaseOrdText_Res[(o - 17) / 2]), rt::lit(" that bases of the same trade network send.")));
    break;
  }
  default: {
    BaseOrdText_r.len = 0;
    break;
  }
  }
  return BaseOrdText_r;
}

void BaseOrdHelp() {
  i16 i;
  i16 y;
  i16 p;
  rt::PStr<255> s;
  uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
  uScreen::HalfPage();
  uptcgraph::SetColor(uptcgraph::White);
  uptcgraph::OutTextXY(0, 0, rt::PStr<255>(rt::lit("STARBASE ORDERS")));
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
  uptcgraph::Line(0, 9, 118, 9);
  y = 20;
  for (rt::Up f19(i, 1, uVPA3::pv.BOrdN); f19.go; f19.next()) {
    if (y > 430) {
      uptcgraph::SetColor(uptcgraph::DarkGray);
      uptcgraph::OutTextXY(0, 470, rt::PStr<255>(rt::lit("More - any key ...")));
      uKeyboard::ReadKey();
      uScreen::Clear(0, 20, uScreen::SMX, 479);
      y = 20;
    }
    uptcgraph::SetColor(uScreen::c.cBInfo);
    uptcgraph::OutTextXY(0, y, rt::PStr<255>(rt::sv(uVPAData::BaseOrdName(uVPA3::pv.BOrd[i]))));
    y += 10;
    rt::sassign(s, rt::sv(uVPA3::BaseOrdText(uVPA3::pv.BOrd[i])));
    uptcgraph::SetColor(uptcgraph::LightGray);
    while (!rt::empty(s)) {
      p = s.len;
      if (p > 57) {
        p = 57;
        while (p > 1 && s[p + 1] != ' ') {
          --p;
        }
      }
      uptcgraph::OutTextXY(16, y, rt::copy(rt::sv(s), 1, p));
      rt::del(s, 1, p);
      while (!rt::empty(s) && s[1] == ' ') {
        rt::del(s, 1, 1);
      }
      y += 9;
    }
    y += 5;
  }
  uptcgraph::SetColor(uptcgraph::DarkGray);
  uptcgraph::OutTextXY(0, 470, rt::PStr<255>(rt::lit("Any key ...")));
  uKeyboard::ReadKey();
}

void SetBaseOrder() {
  u8 i;
  i16 nn;
  i16 sel;
  i16 neworder;
  i16 vv;
  i16 ee;
  i16 nrItem;
  rt::Arr<i16,1,30> ords;
  rt::PStr<40> st;
  if ((uVPAData::v.turn != uVPAData::c.today || uVPAData::v.lbase == nullptr) || rt::nn(uVPAData::v.lbase)->owner != uVPAData::v.player) {
    return;
  }
  // MouseOff;
  uMouse::c.MouseDisabled = true;
  uScreen::NewMenu();
  uVPAData::UnLockReservedMemory(uScreen::MenuSize(uScreen::MX0, 136, uScreen::SRX - 8, 24, uAuxF::Yes));
  for (rt::Up f20(i, 1, 6); f20.go; f20.next()) {
    uScreen::AddMenuItem(rt::PStr<50>(rt::sv(uVPAData::c.BaseOrd[i])), uScreen::c.cBInfo, uAuxF::No);
    ords[i] = i;
  }
  nn = 6;
  nrItem = 0;
  if (uVPAData::v.Addon.NU) {
    // 4.0a11: planets.nu orders by name; 14 and 15 only by number
    for (rt::Up f21(i, 7, 23); f21.go; f21.next()) {
      if (i == rt::nn(uVPAData::v.lbase)->order || (!rt::in(i, {{14,14}, {15,15}}) && uVPA3::NuOrderOK(i, uVPAData::c.lock & uVPAData::LockLo))) {
        // 4.0a12
        uScreen::AddMenuItem(rt::PStr<50>(rt::sv(uVPAData::BaseOrdName(i))), uScreen::c.cBInfo, uAuxF::No);
        ++nn;
        ords[nn] = i;
      }
    }
    if (uScreen::c.DullMissions) {
      // 4.0a12: by number only with DullMissions
      uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Order nr.")), uScreen::c.cBInfo, uAuxF::No);
      ++nn;
      nrItem = nn;
      ords[nn] = -1;
    }
  }
  sel = 0;
  for (rt::Up f22(i, 1, nn); f22.go; f22.next()) {
    if (ords[i] == rt::nn(uVPAData::v.lbase)->order) {
      sel = i;
    }
  }
  if (sel == 0 && rt::nn(uVPAData::v.lbase)->order != 0 && nrItem != 0) {
    sel = nrItem;
  }
  uVPA3::pv.BOrdN = 0;
  // 4.1.50: "?" describes the orders
  for (rt::Up f23(i, 1, nn); f23.go; f23.next()) {
    if (ords[i] > 0) {
      ++uVPA3::pv.BOrdN;
      uVPA3::pv.BOrd[uVPA3::pv.BOrdN] = ords[i];
    }
  }
  uScreen::v.MenuQHook = &uVPA3::BaseOrdHelp;
  uScreen::Clear(uScreen::MX0, 472, uScreen::SRX, 479);
  uptcgraph::SetColor(uptcgraph::Yellow);
  uptcgraph::OutTextXY(uScreen::MX0, 472, rt::PStr<255>(rt::lit("\?")));
  uptcgraph::SetColor(uptcgraph::LightGray);
  uptcgraph::OutTextXY(uScreen::MX0 + 16, 472, rt::PStr<255>(rt::lit("- what they do")));
  uScreen::ChooseMenu(uScreen::MX0, 136, uScreen::MX0, uScreen::SRX - 8, nn, uScreen::c.cBInfo, uptcgraph::Yellow, sel, uAuxF::No, uAuxF::Yes, -1);
  uScreen::v.MenuQHook = nullptr;
  uScreen::Clear(uScreen::MX0, 472, uScreen::SRX, 479);
  uScreen::DrawHelpPrompt();
  uScreen::NewMenu();
  uVPAData::LockReservedMemory();
  neworder = rt::nn(uVPAData::v.lbase)->order;
  if (uScreen::v.MenuKey != 27 && uScreen::v.MenuValue >= 1 && uScreen::v.MenuValue <= nn && uScreen::v.MenuValue != nrItem) {
    neworder = ords[uScreen::v.MenuValue];
  }
  if (uScreen::v.MenuKey != 27 && uScreen::v.MenuValue == 0) {
    neworder = 0;
  }
  if (uScreen::v.MenuKey != 27 && nrItem != 0 && uScreen::v.MenuValue == nrItem) {
    // 4.0a8: planets.nu order by number
    neworder = rt::nn(uVPAData::v.lbase)->order;
    uptcgraph::SetColor(uptcgraph::Yellow);
    uptcgraph::OutTextXY(uScreen::MX0, 136, rt::PStr<255>(rt::lit("Order nr =")));
    if (rt::nn(uVPAData::v.lbase)->order > 6) {
      rt::sassign(st, rt::sv(uStrF::NStr0(rt::nn(uVPAData::v.lbase)->order)));
    } else {
      st.len = 0;
    }
    rt::sassign(st, rt::sv(uScreen::GetStrMore(uScreen::MX0 + 88, 136, 3, st)));
    rt::val(rt::sv(st), vv, ee);
    if ((u8)st[0] != 0 && ee == 0 && vv >= 0 && vv <= 255) {
      neworder = vv;
    }
    uScreen::Clear(uScreen::MX0, 136, uScreen::SRX, 143);
    uVPA4::WriteBaseNext();
  }
  {
    auto& w21 = (*rt::nn(uVPAData::v.lbase));
    if (uScreen::v.MenuKey != 27 && neworder != w21.order) {
      w21.order = neworder;
      uVPAData::ChangeData(uVPAData::Ba, uVPAData::c.lock & uVPAData::LockLo);
      uScreen::Clear(uScreen::MX0 + uScreen::PVal, 128, uScreen::SRX, 135);
      uptcgraph::SetColor(uScreen::c.cBInfo);
      uptcgraph::OutTextXY(uScreen::MX0 + uScreen::PVal, 128, rt::PStr<255>(rt::sv(uVPAData::BaseOrdName(w21.order))));
    }
  }
  uMouse::c.MouseDisabled = false;
}

i16 TFBuilt(i16 id, u8 tlv) {
  i16 k;
  i16 dtf;
  i16 TFBuilt_r;
  k = uVPAData::BDSearch(id);
  // MUST be k<>0
  {
    auto& w22 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[id]));
    dtf = uAuxF::IIF(tlv == 0, w22.fighters, w22.TT[tlv]) - (*rt::nn(uVPAData::c.BDis))[k].TF[tlv];
  }
  for (rt::Up f24(k, 1, uVPAData::NUM_SHIPS); f24.go; f24.next()) {
    if (uVPAData::v.splan[k] == id) {
      {
        auto& w23 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[k]));
        if (w23.owner == uVPAData::v.player && w23.Tl == tlv) {
          dtf += w23.TFnum;
        }
      }
    }
  }
  TFBuilt_r = dtf;
  return TFBuilt_r;
}

struct BuyTF_F {
  i16 y0;
  u8 c_;
  u8 tlv;
  i16 limit;
  i16& TFn;
  uVPAData::xtype xt;
  u16 xn;
  uVPAData::PRec* p;
  u16 ch;
  i16 l;
  i16 x;
  i16 k;
  i16 costT;
  i16 costD;
  i16 costM;
  i16 costC;
  i16 costS;
  i16 tf0;
  i32 suppsold;
  i32 sl;
  rt::PStr<40> s;
  uVPAData::TFullPrice cost;
  void WriteBTFs() {
    uScreen::Clear(uScreen::MX0 + 80, y0 + 8, uScreen::SRX, l + 8 + 7);
    uScreen::Clear(x, l + 24, uScreen::SRX, l + 32 + 7);
    uptcgraph::SetColor(c_);
    uptcgraph::OutTextXY(uScreen::MX0 + 80, y0 + 8, rt::PStr<255>(rt::sv(uStrF::NStr(rt::nn(p)->T))));
    if (tlv > 0) {
      uptcgraph::OutTextXY(uScreen::MX0 + 80, y0 + 16, rt::PStr<255>(rt::sv(uStrF::NStr(rt::nn(p)->D))));
    }
    uptcgraph::OutTextXY(uScreen::MX0 + 80, l, rt::PStr<255>(rt::sv(uStrF::NStr(rt::nn(p)->M))));
    uptcgraph::OutTextXY(uScreen::MX0 + 80, l + 8, rt::PStr<255>(rt::sv(uStrF::NStr((i64)rt::nn(p)->funds + rt::nn(p)->supplies))));
    if (limit < 30000) {
      uptcgraph::OutTextXY(x, l + 24, rt::PStr<255>(rt::sv(uStrF::NStr(limit - TFn))));
    }
    uptcgraph::OutTextXY(x, l + 32, rt::PStr<255>(rt::sv(uStrF::NStr(TFn))));
  }
  void BuyIt(i32 amt) {
    amt = (i64)uAuxF::MinL(uAuxF::MaxL((i64)amt + TFn, tf0), limit) - TFn;
    if (amt == 0) {
      return;
    }
    {
      auto& w24 = (*rt::nn(p));
      if (costT > 0) {
        amt = uAuxF::MinL(amt, rt::idiv(w24.T, costT));
      }
      if (costD > 0) {
        amt = uAuxF::MinL(amt, rt::idiv(w24.D, costD));
      }
      if (costM > 0) {
        amt = uAuxF::MinL(amt, rt::idiv(w24.M, costM));
      }
      if (costS > 0) {
        amt = uAuxF::MinL(amt, rt::idiv(w24.supplies, costS));
      }
      if (costC > 0) {
        amt = uAuxF::MinL(amt, rt::idiv((i64)w24.funds + w24.supplies, costC + costS));
      }
      if (amt == 0) {
        return;
      }
      w24.T -= (i64)amt * costT;
      w24.D -= (i64)amt * costD;
      w24.M -= (i64)amt * costM;
      w24.supplies -= (i64)amt * costS;
      w24.funds -= (i64)amt * costC;
      if (amt > 0) {
        if (w24.funds < 0) {
          suppsold -= w24.funds;
          // funds<0 here
          w24.supplies += w24.funds;
          w24.funds = 0;
        }
      } else if (suppsold > 0 && !uVPAData::v.Addon.NUNS) {
        sl = uAuxF::MinL(suppsold, w24.funds);
        suppsold -= sl;
        w24.supplies += sl;
        w24.funds -= sl;
      }
      TFn += amt;
      uVPAData::ChangeData(uVPAData::Pl, uVPA2::v.PlanN);
      uVPAData::ChangeData(xt, xn);
    }
  }
  void run() {
    if ((uVPAData::v.turn != uVPAData::c.today || uVPA2::v.PlanN == 0) || rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[uVPA2::v.PlanN] == nullptr) {
      return;
    }
    p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[uVPA2::v.PlanN];
    if (p == nullptr || rt::nn(p)->owner != uVPAData::v.player) {
      return;
    }
    uScreen::Clear(uScreen::MX0, y0, uScreen::SRX, y0 + 88 + 7);
    uptcgraph::SetColor(c_);
    uptcgraph::OutTextXY(uScreen::MX0, y0, rt::PStr<255>(rt::lit("Base resources:")));
    uptcgraph::OutTextXY(uScreen::MX0, y0 + 8, rt::PStr<255>(rt::lit("  Tr:")));
    if (tlv > 0) {
      costT = 1;
      costD = 1;
      costM = 1;
      costC = uVPAData::v.Torps[tlv].cost;
      costS = 0;
      uptcgraph::OutTextXY(uScreen::MX0, y0 + 16, rt::PStr<255>(rt::lit("  Du:")));
      l = y0 + 24;
      uptcgraph::OutTextXY(uScreen::MX0, y0 + 24 + 32, rt::PStr<255>(rt::lit("Torpedoes:")));
      uptcgraph::OutTextXY(uScreen::MX0, y0 + 24 + 48, rt::cat(rt::lit("1 "), rt::sv(uVPAData::TorpName(tlv)), rt::lit(" torpedo =")));
      uptcgraph::OutTextXY(uScreen::MX0, y0 + 24 + 56, rt::cat(rt::lit(" 1Tr+1Du+1Mo+"), rt::sv(uStrF::NStr0(costC)), rt::lit("mc")));
    } else {
      uVPAData::GetFighterCost(rt::nn(p)->owner, cost);
      costT = cost.Tri;
      costD = cost.Dur;
      costM = cost.Mol;
      costC = cost.MC;
      costS = cost.Supplies;
      l = y0 + 16;
      uptcgraph::OutTextXY(uScreen::MX0, y0 + 16 + 32, rt::PStr<255>(rt::lit("Fighters:")));
      uptcgraph::OutTextXY(uScreen::MX0, y0 + 16 + 48, rt::PStr<255>(rt::lit("1 fighter =")));
      s.len = 0;
      if (costT > 0) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("+"), rt::sv(uStrF::NStr0(costT)), rt::lit("Tr")));
      }
      if (costD > 0) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("+"), rt::sv(uStrF::NStr0(costD)), rt::lit("Du")));
      }
      if (costM > 0) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("+"), rt::sv(uStrF::NStr0(costM)), rt::lit("Mo")));
      }
      if (costC > 0) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("+"), rt::sv(uStrF::NStr0(costC)), rt::lit("mc")));
      }
      if (costS > 0) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("+"), rt::sv(uStrF::NStr0(costS)), rt::lit("Su")));
      }
      if (rt::empty(s)) {
        rt::sassign(s, rt::lit(" free!"));
      } else {
        s[1] = ' ';
      }
      uptcgraph::OutTextXY(uScreen::MX0, y0 + 16 + 56, rt::PStr<255>(rt::sv(s)));
    }
    uptcgraph::OutTextXY(uScreen::MX0, l, rt::PStr<255>(rt::lit("  Mo:")));
    uptcgraph::OutTextXY(uScreen::MX0, l + 8, rt::PStr<255>(rt::lit("  mc+sup: ")));
    if (limit < 30000) {
      uptcgraph::OutTextXY(uScreen::MX0, l + 24, rt::PStr<255>(rt::lit("Cargo room:")));
    }
    // tf0:=TFn;
    tf0 = uAuxF::Max(TFn - uVPA3::TFBuilt(uVPA2::v.PlanN, tlv), 0);
    suppsold = uVPA3::SoldSupp(uVPA2::v.PlanN);
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    x = uScreen::MX0 + 112;
    do {
      WriteBTFs();
      uptcgraph::SetColor(uptcgraph::Yellow);
      uptcgraph::Line(x, l + 32 + 7, x + 23, l + 32 + 7);
      do {
        uScreen::ArrowBlink(x - 16, l + 32);
      } while (!uKeyboard::KeyPressed());
      uptcgraph::SetColor(uptcgraph::Black);
      uptcgraph::Line(x, l + 32 + 7, x + 23, l + 32 + 7);
      ch = uKeyboard::ReadKey();
      switch (ch) {
      case 19200: {
        if ((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0) {
          BuyIt(-1);
        } else {
          BuyIt(tf0 - TFn);
        }
        break;
      }
      case 19712: {
        if ((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0) {
          BuyIt(1);
        } else {
          BuyIt(limit - TFn);
        }
        break;
      }
      case 29440: {
        BuyIt(-10);
        break;
      }
      case 29696: {
        BuyIt(10);
        break;
      }
      case 39680: {
        BuyIt(-100);
        break;
      }
      case 40192: {
        BuyIt(100);
        break;
      }
      case 48 ... 57: {
        uScreen::c.GetStr1stKey = ch;
        rt::sassign(s, rt::sv(uScreen::GetStr(x, l + 32, 4)));
        if (uScreen::v.GetStrKey == 13) {
          k = uAuxF::Min(uAuxF::Max(uStrF::Value(rt::PStr<20>(rt::sv(s))), tf0), limit);
          BuyIt(k - TFn);
        }
        break;
      }
      case 15104: {
        uScreen::c.helpscr = 5;
        uScreen::Help();
        uScreen::c.helpscr = 0;
        uVPA2::DrawMap(uAuxF::Yes);
        break;
      }
      }
    } while (!(ch == 13 || ch == 27));
  }
};
void BuyTF(i16 y0, u8 c_, u8 tlv, i16 limit, i16& TFn, uVPAData::xtype xt, u16 xn) {
  uVPAData::CloneKeep keep;
  BuyTF_F f_{y0, c_, tlv, limit, TFn, xt, xn};
  f_.run();
}

void BuyShipTF() {
  uVPAData::BRec* b;
  uVPAData::PRec* p;
  i16 free;
  if ((uVPAData::v.turn != uVPAData::c.today || uVPAData::v.lship == nullptr) || uVPA2::v.PlanN == 0) {
    return;
  }
  {
    auto& w25 = (*rt::nn(uVPAData::v.lship));
    if ((w25.owner != uVPAData::v.player || w25.when != uVPAData::c.today) || (w25.bays | w25.launchers) == 0) {
      return;
    }
    p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[uVPA2::v.PlanN];
    b = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[uVPA2::v.PlanN];
    if ((p == nullptr || rt::nn(p)->owner != uVPAData::v.player) || b == nullptr) {
      return;
    }
    if (w25.launchers > 0 && rt::nn(b)->Tl < uVPAData::v.Torps[w25.Tl].tech) {
      uScreen::Clear(uScreen::MX0 + 72, 320, uScreen::SRX, 327);
      uptcgraph::SetColor(uptcgraph::LightRed);
      uptcgraph::OutTextXY(uScreen::MX0 + 72, 320, rt::PStr<255>(rt::lit("Low tech!")));
      return;
    }
    free = uVPAData::v.Hulls[w25.hull].cargo - w25.colonists - w25.Sup - w25.T - w25.D - w25.M;
    if (free <= 0) {
      uScreen::Clear(uScreen::MX0 + 72, 320, uScreen::SRX, 327);
      uptcgraph::SetColor(uptcgraph::LightRed);
      uptcgraph::OutTextXY(uScreen::MX0 + 72, 320, rt::PStr<255>(rt::lit("No room!")));
      return;
    }
    // MouseOff;
    uMouse::c.MouseDisabled = true;
    uVPA3::BuyTF(uVPA2::CY0, uScreen::c.cSInfo, uAuxF::IIF(w25.bays == 0, w25.Tl, 0), free, w25.TFnum, uVPAData::Sh, uVPAData::c.lock & uVPAData::LockLo);
    uVPAData::SetShipMass((*rt::nn(uVPAData::v.lship)));
    uMouse::c.MouseDisabled = false;
    // MouseOn;
    uVPA2::ShipInfo();
  }
}

void BuyBaseTF() {
  u8 i;
  if ((uVPAData::v.turn != uVPAData::c.today || uVPAData::v.lbase == nullptr) || rt::nn(uVPAData::v.lbase)->owner != uVPAData::v.player) {
    return;
  }
  // MouseOff;
  uMouse::c.MouseDisabled = true;
  uScreen::Clear(uScreen::MX0, 192, uScreen::SRX, 327);
  uptcgraph::SetColor(uScreen::c.cBInfo);
  uptcgraph::OutTextXY(uScreen::MX0, 192, rt::PStr<255>(rt::lit("Buy items:")));
  uScreen::NewMenu();
  uVPAData::UnLockReservedMemory(uScreen::MenuSize(uScreen::MX0 + 8, 208, uScreen::SRX - 8, uAuxF::IIF(uVPAData::NuQuantumShown(uVPAData::v.lbase), 12, 11), uAuxF::Yes));
  // 4.1.0, 4.1.11
  uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Fighters")), uScreen::c.cBInfo, uAuxF::No);
  i = 1;
  while (i <= uAuxF::IIF(uVPAData::NuQuantumShown(uVPAData::v.lbase), 11, 10) && uVPAData::v.Torps[i].tech <= rt::nn(uVPAData::v.lbase)->Tl) {
    uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::sv(uVPAData::TorpName(i)), rt::lit(" torpedoes"))), uScreen::c.cBInfo, uAuxF::No);
    ++i;
  }
  uScreen::ChooseMenu(uScreen::MX0 + 8, 208, uScreen::MX0 + 8, uScreen::SRX - 8, uAuxF::IIF(uVPAData::NuQuantumShown(uVPAData::v.lbase), 12, 11), uScreen::c.cBInfo, uptcgraph::Yellow, 1, uAuxF::No, uAuxF::Yes, -1);
  uScreen::NewMenu();
  uVPAData::LockReservedMemory();
  if (uScreen::v.MenuKey != 27 && uScreen::v.MenuValue != 0) {
    --uScreen::v.MenuValue;
    if (uScreen::v.MenuValue == 0) {
      uVPA3::BuyTF(192, uScreen::c.cBInfo, 0, uVPAData::NuMaxBaseFig(uVPAData::BaseIdOf(uVPAData::v.lbase), rt::nn(uVPAData::v.lbase)->owner), rt::nn(uVPAData::v.lbase)->fighters, uVPAData::Ba, uVPA2::v.PlanN);
    } else {
      uVPA3::BuyTF(192, uScreen::c.cBInfo, uScreen::v.MenuValue, 30000, rt::nn(uVPAData::v.lbase)->TT[uScreen::v.MenuValue], uVPAData::Ba, uVPA2::v.PlanN);
    }
  }
  uMouse::c.MouseDisabled = false;
  // MouseOn;
  uVPA4::BaseInfo();
}

i16 Min20(i32 l) {
  i16 Min20_r;
  if (l < 20000) {
    Min20_r = l;
  } else {
    Min20_r = 20000;
  }
  return Min20_r;
}

// 1..8 = N,T,D,M,Sup,Cl,$,T/F (0+0 - disabled);
// 9 = Max Fuel (30000-unlimited);
// 10 = Max Cargo (30000-unl.);
// 11 = Max $ (30000-unl.);
// 12 = Add Cargo (blocked amount);
// [3,12] = Max T/F for base (0 - don't count);
// [3,1..8] = amounts loaded onto ship
// [2,1..8] = amounts on other ship/planet
// [1,1..8] = amounts on this ship
// draws the columns of the next turn while cargo is moved; side 1 = the ship, 2 = the other one
static std::function<void(u8)> ShipmentNext;

struct Shipment_F {
  uVPA3::SArray& a;
  i16 x1;
  i16 x2;
  i16 xa;
  i16 y;
  u8 c2;
  u8 lr;
  uVPAData::xtype xt;
  Bool chgburn;
  Bool showpop;
  u8 i;
  u16 ch;
  i16 xx;
  i16 yy;
  i16 k;
  rt::Arr<i16,1,2> cargo;
  i16 cargo0;
  rt::PStr<5> s;
  Bool allowss;
  Bool own;
  rt::Arr<i16,2,7> un;
  void PutNum(i16 x, i16 y, u8 c_, i16 n) {
    rt::PStr<5> s;
    if (n == 0) {
      s.len = 0;
    } else if (n > 19999) {
      rt::sassign(s, rt::lit("++++"));
    } else {
      rt::str(rt::fi(n), s);
    }
    uScreen::Clear(x, y, x + 39, y + 7);
    uptcgraph::SetColor(c_);
    uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::sv(s)));
  }
  void MoveCargo(i16 i1, i16 i2, i16 amt) {
    i16 amt1;
    i16 dm;
    rt::PStr<4> s1;
    rt::PStr<4> s2;
    if (allowss && i1 == 2 && i == 7 && a[2][7] == 0 && a[2][5] > 0) {
      // auto-sell supplies
      if (amt == 0) {
        amt = a[2][5];
      }
      amt = uAuxF::Min(uAuxF::Min(amt, a[1][11] - a[1][7]), a[2][5]);
      if (amt == 0) {
        return;
      }
      {
        auto& w26 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[uVPA2::v.PlanN]));
        w26.supplies -= amt;
        w26.funds += amt;
        uVPAData::ChangeData(uVPAData::Pl, uVPA2::v.PlanN);
      }
      a[2][5] -= amt;
      a[1][7] += amt;
      a[3][7] += amt;
      cargo[2] -= amt;
      PutNum(x1, yy, uScreen::c.cSInfo, a[1][7]);
      PutNum(x2, yy - 16, c2, a[2][5]);
      return;
    }
    if (i == 1) {
      amt1 = a[i2][9] - a[i2][1];
    } else if (i == 7) {
      // if (ADDON.NUDTMC) and (ADDON.NUNS) and (TTurn^.data^.planet[PlanN]^.owner<>player) then {amt1:=amt
      // something wrong here SHIP/SHIP crashes - Check SHIP-Planet - No Planetinfo when SHIP/SHIP!
      // amt1:=a[i2,11]-a[i2,7] else
      amt1 = a[i2][11] - a[i2][7];
    } else if (i == 8 && i2 == 2 && a[3][12] != 0) {
      amt1 = a[3][12] - a[2][8];
    } else {
      amt1 = a[i2][10] - cargo[i2];
    }
    amt = uAuxF::Min(uAuxF::Min(amt, a[i1][i]), amt1);
    if (amt <= 0) {   // less than nothing: the ship is overloaded already
      return;
    }
    if (i2 == 1) {
      a[3][i] += amt;
    } else {
      a[3][i] -= amt;
    }
    if (a[i1][i] < 20000) {
      a[i1][i] -= amt;
    }
    if (a[i2][i] < 20000) {
      a[i2][i] += amt;
    }
    if (rt::in(i, {{2,6}, {8,8}})) {
      cargo[i1] -= amt;
      cargo[i2] += amt;
      rt::str(rt::fi(cargo[1] + a[1][12]), s1);
      rt::str(rt::fi(a[1][10] + a[1][12]), s2);
      uScreen::Clear(uScreen::MX0 + 56, uVPA2::CY0, uScreen::MX0 + uScreen::P1 - 1, 263);
      uptcgraph::SetColor(uScreen::c.cSInfo);
      uptcgraph::OutTextXY(uScreen::MX0 + 56, uVPA2::CY0, rt::cat(rt::sv(s1), rt::lit("/"), rt::sv(s2)));
    }
    PutNum(x1, yy, uScreen::c.cSInfo, a[1][i]);
    PutNum(x2, yy, c2, a[2][i]);
    if (chgburn) {
      {
        auto& w27 = (*rt::nn(uVPAData::v.lship));
        dm = cargo[1] - cargo0 + a[3][1];
        w27.fuel += a[3][1];
        w27.mass += dm;
        uScreen::SayFuel();
        w27.fuel -= a[3][1];
        w27.mass -= dm;
      }
    }
  }
  void run() {
    cargo[1] = a[1][2] + a[1][3] + a[1][4] + a[1][5] + a[1][6] + a[1][8];
    cargo0 = cargo[1];
    if (a[2][10] == 30000) {
      cargo[2] = 20000;
    } else {
      cargo[2] = a[2][2] + a[2][3] + a[2][4] + a[2][5] + a[2][6] + a[2][8];
    }
    for (rt::Up f25(i, 1, 9); f25.go; f25.next()) {
      if ((a[1][i] | a[2][i]) != 0) {
        break;
      }
    }
    if (i > 8) {
      return;
    }
    allowss = xt == uVPAData::Pl && uVPA2::v.PlanN != 0 && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[uVPA2::v.PlanN] != nullptr;
    // allowss:= allowss) and (ADDON.NUDTMC) and (lship^.mission <> 7);   {Quapla, Check... No Money transfer with TOW
    if (allowss) {
      {
        auto& w28 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[uVPA2::v.PlanN]));
        allowss = w28.when == uVPAData::c.today && w28.owner == uVPAData::v.player;
      }
    }
    // NU allows moneytransfer to any planet - not for TOW (yet) no (ADDON.NUNS) anymore
    uScreen::Clear(x1, y, uScreen::MX0 + uScreen::P1 - 1, y + 64 - 1);
    yy = y;
    for (rt::Up f26(i, 1, 8); f26.go; f26.next()) {
      PutNum(x1, yy, uScreen::c.cSInfo, a[1][i]);
      PutNum(x2, yy, c2, a[2][i]);
      yy += 8;
    }
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    i = 1;
    yy = y;
    xx = uAuxF::IIF(lr == 1, x1, x2);
    if (uVPAData::v.Addon.NUUF) {
      do {
        ++i;
        if (i == 9) {
          return;
        }
      } while (!((a[1][i] != 0 || a[2][i] != 0) || (i == 7 && allowss)));
      yy = y + (i - 1) * 8;
    }
    do {
      if (ShipmentNext) {
        ShipmentNext(lr);
      }
      uScreen::Clear(uScreen::MX0, 328, uScreen::SRX, 343);
      // 4.1.81
      if (showpop && uVPAData::v.lplan != nullptr) {
        own = rt::nn(uVPAData::v.lplan)->owner == uVPAData::v.player && rt::nn(uVPAData::v.lplan)->when == uVPAData::c.today;
        for (rt::Up f27(k, 2, 7); f27.go; f27.next()) {
          if (own) {
            un[k] = -a[3][k];
          } else {
            un[k] = a[2][k];
          }
        }
        // what comes down to the planet
        if (i == 6 || (i == 5 && (own || rt::nn(uVPAData::v.lplan)->owner == 0))) {
          uScreen::WriteMaxPop(328, un[6], un[5], un[7]);
          uScreen::WriteDiskFood(334, un[6], un[5], un[7]);
        } else if (rt::in(i, {{2,2}, {3,3}, {4,4}, {7,7}})) {
          uScreen::WriteBaseNeed(332, un[2], un[3], un[4], (i32)un[5] + un[7]);
        }
      }
      PutNum(xx, yy, uAuxF::IIF(lr == 1, uScreen::c.cSInfo, c2), a[lr][i]);
      uptcgraph::SetColor(uptcgraph::Yellow);
      uptcgraph::Line(xx, yy + 7, xx + 39, yy + 7);
      do {
        uScreen::ArrowBlink(xa, yy);
      } while (!uKeyboard::KeyPressed());
      uptcgraph::SetColor(uptcgraph::Black);
      uptcgraph::Line(xx, yy + 7, xx + 39, yy + 7);
      ch = uKeyboard::ReadKey();
      switch (ch) {
      case 18432: {
        uScreen::Clear(xa, yy, xa + 15, yy + 7);
        do {
          --i;
          if (i == 0) {
            i = 8;
          }
        } while (!((a[1][i] != 0 || a[2][i] != 0) || (i == 7 && allowss)));
        yy = y + (i - 1) * 8;
        break;
      }
      case 20480: {
        uScreen::Clear(xa, yy, xa + 15, yy + 7);
        do {
          ++i;
          if (i == 9) {
            i = 1;
          }
        } while (!((a[1][i] != 0 || a[2][i] != 0) || (i == 7 && allowss)));
        yy = y + (i - 1) * 8;
        break;
      }
      case 19200: {
        if ((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0) {
          MoveCargo(2, 1, 1);
        } else {
          MoveCargo(2, 1, a[2][i]);
        }
        break;
      }
      case 19712: {
        if ((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0) {
          MoveCargo(1, 2, 1);
        } else {
          MoveCargo(1, 2, a[1][i]);
        }
        break;
      }
      case 29440: {
        MoveCargo(2, 1, 10);
        break;
      }
      case 29696: {
        MoveCargo(1, 2, 10);
        break;
      }
      case 39680: {
        MoveCargo(2, 1, 100);
        break;
      }
      case 40192: {
        MoveCargo(1, 2, 100);
        break;
      }
      case 9: {
        lr = lr ^ 3;
        xx = uAuxF::IIF(lr == 1, x1, x2);
        break;
      }
      case 48 ... 57: {
        if (a[lr][i] <= 19999) {
          uScreen::c.GetStr1stKey = ch;
          rt::sassign(s, rt::sv(uScreen::GetStr(xx, yy, 5)));
          if (uScreen::v.GetStrKey == 13) {
            k = uStrF::Value(rt::PStr<20>(rt::sv(s)));
            if (k >= 0 && k < 20000) {
              k -= a[lr][i];
              if (k > 0) {
                MoveCargo(lr ^ 3, lr, k);
              } else {
                MoveCargo(lr, lr ^ 3, -k);
              }
            }
          }
        }
        break;
      }
      case 15104: {
        uScreen::c.helpscr = 5;
        uScreen::Help();
        uScreen::c.helpscr = 0;
        uVPA2::DrawMap(uAuxF::Yes);
        break;
      }
      }
    } while (!(ch == 13 || ch == 27));
  }
};
void Shipment(uVPA3::SArray& a, i16 x1, i16 x2, i16 xa, i16 y, u8 c2, u8 lr, uVPAData::xtype xt, Bool chgburn, Bool showpop) {
  Shipment_F f_{a, x1, x2, xa, y, c2, lr, xt, chgburn, showpop};
  f_.run();
}

struct TransferCargo_F {
  uVPAData::xtype t;
  uVPA3::SArray a;
  i16 pn;
  i16 l0;
  i16 s0;
  u16 number;
  uVPAData::PRec* p;
  uVPAData::BRec* b;
  uVPAData::SRec* h;
  u8 c_;
  u8 lr;
  u16 ix1;
  u16 ix2;
  rt::PStr<3> s;
  Bool chgburn;
  Bool showpop;
  i32 ming;
  i32 maxc;
  i32 GAmin;
  i32 GAmax;
  // 1..8 = N,T,D,M,Sup,Cl,$,T/F (0+0 - disabled);
  // 9 = Max Fuel (30000-unlimited);
  // 10 = Max Cargo (30000-unl.);
  // 11 = Max $ (30000-unl.);
  // 12 = Add Cargo (blocked amount);
  // [3,12] = Max T/F for base (0 - don't count);
  // [3,1..8] = amounts loaded onto ship
  void PrepareShipTransfer(uVPA3::SArray& a, uVPAData::SRec* h, u8 i) {
    {
      auto& w29 = (*rt::nn(h));
      a[i][1] = w29.fuel;
      a[i][2] = w29.T;
      a[i][3] = w29.D;
      a[i][4] = w29.M;
      a[i][5] = w29.Sup;
      a[i][6] = w29.colonists;
      // if credits=-1 then a[i,7]:=0 else
      a[i][7] = w29.credits;
      if (uVPAData::v.Addon.NUNS) {
        a[i][5] = 0;
      }
      if (uVPAData::v.Addon.NUUF) {
        a[i][1] = 0;
      }
      a[i][12] = w29.TFnum;
      a[i][9] = uVPAData::v.Hulls[w29.hull].fuel;
      a[i][10] = uVPAData::v.Hulls[w29.hull].cargo - a[i][12];
      a[i][11] = 10000;
    }
  }
  // the forecast with the cargo as it is moved now: put into the records, reckoned, taken back
  void Next(u8 side) {
    uVPAData::SRec& s = *rt::nn(uVPAData::v.lship);
    const uVPAData::SRec s0 = s;
    uVPAData::SRec* o = t == uVPAData::Sh && pn != 0 && h != nullptr && rt::nn(h)->owner == uVPAData::v.player ? h : nullptr;
    const uVPAData::SRec o0 = o != nullptr ? *o : s;
    uVPAData::PRec* q = t == uVPAData::Pl ? p : nullptr;
    const uVPAData::PRec q0 = q != nullptr ? *q : uVPAData::PRec{};
    auto load = [&](uVPAData::SRec& x, i16 r) {
      x.fuel += r * a[3][1]; x.T += r * a[3][2]; x.D += r * a[3][3]; x.M += r * a[3][4];
      x.Sup += r * a[3][5]; x.colonists += r * a[3][6]; x.credits += r * a[3][7]; x.TFnum += r * a[3][8];
      uVPAData::SetShipMass(x);
    };
    load(s, 1);
    if (o != nullptr) {
      load(*o, -1);
    } else if (q != nullptr) {
      q->N -= a[3][1]; q->T -= a[3][2]; q->D -= a[3][3]; q->M -= a[3][4];
      q->supplies -= a[3][5]; q->colonists -= a[3][6]; q->funds -= a[3][7];
    } else if (t == uVPAData::Sh) {
      s.TN -= a[3][1]; s.TT -= a[3][2]; s.TD -= a[3][3]; s.TM -= a[3][4]; s.TS -= a[3][5]; s.TC -= a[3][6];
      s.TSh = pn;
    } else {
      s.CN -= a[3][1]; s.CT -= a[3][2]; s.CD -= a[3][3]; s.CM -= a[3][4]; s.CS -= a[3][5]; s.CC -= a[3][6];
      s.CPl = pn;
      if (uVPAData::v.Addon.NUDTMC && s.mission != 7) {
        s.tow_ship -= a[3][7];
        if (s.tow_ship != 0 && s.mission < 900) {
          s.mission += 900;
        } else if (s.tow_ship == 0 && s.mission > 900) {
          s.mission -= 900;
        }
      }
    }
    uVPAData::v.GSOP[1] = 0;
    uMouse::LockScreen();
    uScreen::Clear(uScreen::MX0 + uScreen::P1, 248, uScreen::SRX, 327);
    if (side == 2 && t == uVPAData::Pl && pn != 0 && uVPA4::WritePlanetCargoNext(pn)) {
      uVPA4::NextTag(rt::cat(rt::lit("Planet "), rt::sv(uStrF::NStr0(pn))), uScreen::c.cPInfo);
    } else {
      const i16 id = side == 2 && o != nullptr ? pn : number;
      uVPA4::WriteShipNext(id);
      uVPA4::NextTag(rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(id))), uScreen::c.cSInfo);
    }
    uMouse::UnlockScreen();
    if (q != nullptr) {
      *q = q0;
    }
    if (o != nullptr) {
      *o = o0;
    }
    s = s0;
    uVPAData::v.GSOP[1] = 0;
  }
  void TransferShipCargo(uVPA3::SArray& a, uVPAData::SRec* h, i16 hn, u8 i) {
    i16 r;
    // NEVER use [1..2,1..8]!!!  It may be:=0!!
    if (i == 1) {
      r = 1;
    } else {
      r = -1;
    }
    {
      auto& w30 = (*rt::nn(h));
      w30.fuel += a[3][1] * r;
      w30.T += a[3][2] * r;
      w30.D += a[3][3] * r;
      w30.M += a[3][4] * r;
      w30.Sup += a[3][5] * r;
      w30.colonists += a[3][6] * r;
      w30.credits += a[3][7] * r;
      w30.TFnum += a[3][8] * r;
      uVPAData::SetShipMass((*rt::nn(h)));
      // inc(mass,(a[3,1]+a[3,2]+a[3,3]+a[3,4]+a[3,5]+a[3,6]+a[3,8])*r);
      uVPAData::ChangeData(uVPAData::Sh, hn);
    }
  }
  i16 Min20(i32 l) {
    i16 Min20_r;
    if (l < 20000) {
      Min20_r = l;
    } else {
      Min20_r = 20000;
    }
    return Min20_r;
  }
  void EnableTF(uVPAData::SRec* h, u8 i) {
    rt::PStr<3> s;
    a[i][8] = rt::nn(h)->TFnum;
    a[i][10] += a[i][8];
    a[i][12] -= a[i][8];
  }
  void run() {
    if ((uVPAData::v.turn != uVPAData::c.today || rt::nn(uVPAData::v.lship)->owner != uVPAData::v.player) || rt::nn(uVPAData::v.lship)->when != uVPAData::c.today) {
      return;
    }
    number = uVPAData::c.lock & uVPAData::LockLo;
    // MouseOff;
    uMouse::c.MouseDisabled = true;
    rt::fill(&a, (int)sizeof(uVPA3::SArray), (int)0);
    PrepareShipTransfer(a, uVPAData::v.lship, 1);
    uScreen::Clear(uScreen::MX0, 336, uScreen::SRX, 351);
    if (t == uVPAData::Sh) {
      c_ = uptcgraph::LightBlue;
      ix1 = uScreen::MX0 + 104;
      ix2 = uScreen::MX0 + 80;
    } else {
      c_ = uptcgraph::LightGreen;
      ix1 = uScreen::MX0 + 72;
      ix2 = uScreen::MX0 + 120;
    }
    uptcgraph::SetColor(c_);
    lr = 2;
    chgburn = uAuxF::Yes;
    showpop = uAuxF::No;
    if (t == uVPAData::Sh) {
      uptcgraph::OutTextXY(uScreen::MX0, 344, rt::PStr<255>(rt::lit("Transfer to")));
      pn = rt::nn(uVPAData::v.lship)->TSh;
      if (pn == 0) {
        pn = uVPA3::SelectShip(uScreen::v.lx, uScreen::v.ly, uAuxF::No, uAuxF::No);
      }
      if (pn != 0) {
        s0 = uVPA2::v.ObjL0;
        l0 = uVPAData::c.lock;
        h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[pn];
        uVPA2::v.ObjL0 = (uVPA2::ShipNumXY(h, uScreen::v.lx, uScreen::v.ly) - 1) / 10;
        uVPAData::c.lock = pn | uVPAData::LockS;
        uVPAData::c.ltype = uVPAData::LockS;
        uVPA2::ObjList();
        uVPA2::v.ObjL0 = s0;
        uVPAData::c.lock = l0;
        uVPAData::c.ltype = uVPAData::c.lock & uVPAData::LockHi;
      }
      if (pn == 0) {
        goto L_cancel;
      }
      chgburn = rt::nn(uVPAData::v.lship)->mission != 7 || rt::nn(uVPAData::v.lship)->tow_ship != pn;
      if (rt::nn(h)->owner == uVPAData::v.player) {
        uScreen::Clear(uScreen::MX0, 344, uScreen::SRX, 351);
        uptcgraph::SetColor(uptcgraph::LightBlue);
        uptcgraph::OutTextXY(uScreen::MX0, 344, rt::cat(rt::lit("to/from ship "), rt::sv(uStrF::NStr0(pn))));
        PrepareShipTransfer(a, h, 2);
        if ((rt::nn(uVPAData::v.lship)->bays > 0 && rt::nn(h)->bays > 0) || (rt::nn(uVPAData::v.lship)->Tl > 0 && rt::nn(uVPAData::v.lship)->Tl == rt::nn(h)->Tl)) {
          EnableTF(uVPAData::v.lship, 1);
          EnableTF(h, 2);
        }
      } else {
        L_direct:;
        {
          auto& w31 = (*rt::nn(uVPAData::v.lship));
          uptcgraph::SetColor(uptcgraph::LightBlue);
          uptcgraph::OutTextXY(uScreen::MX0 + 96, 344, rt::PStr<255>(rt::sv(uStrF::NStr0(pn))));
          a[2][1] = w31.TN;
          a[2][2] = w31.TT;
          a[2][3] = w31.TD;
          a[2][4] = w31.TM;
          a[2][5] = w31.TS;
          a[2][6] = w31.TC;
          if (uVPAData::v.Addon.NUDTMC && w31.mission != 7) {
            // quapla not for tow yet
            a[2][7] = 0;
          } else {
            a[2][7] = 0;
          }
          // quapla not for transfer yet
          a[2][9] = 30000;
          a[2][10] = 30000;
        }
      }
    } else {
      p = nullptr;
      pn = uVPAData::v.splan[number];
      if (pn == 0) {
        uptcgraph::OutTextXY(uScreen::MX0, 344, rt::PStr<255>(rt::lit("Jettison cargo!")));
        a[1][7] = 0;
      } else {
        p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[pn];
        uVPAData::v.lplan = p;
        if ((p == nullptr || rt::nn(p)->when != uVPAData::c.today) || rt::nn(p)->owner != uVPAData::v.player) {
          p = nullptr;
          // transfer to unowned alloed in NU
          a[2][11] = 10000;
          // max. 10000 MC
          uScreen::Clear(uScreen::MX0, 344, uScreen::SRX, 359);
          // 4.1.46: no "Unload to <planet>" - the line shows the natives
          if (uVPAData::v.lplan != nullptr && rt::nn(uVPAData::v.lplan)->Nrace > 0 && rt::nn(uVPAData::v.lplan)->natives > 0) {
            // 4.0a6: was p^ after p:=nil
            // 4.0.26: own, cleared line; was CY0+94
            uptcgraph::OutTextXY(uScreen::MX0, 344, rt::cat(rt::sv(uStrF::NStr(rt::nn(uVPAData::v.lplan)->natives)), rt::lit(" of "), rt::sv(uVPAData::c.NatRace[rt::nn(uVPAData::v.lplan)->Nrace])));
          }
          showpop = uAuxF::Yes;
        } else {
          uptcgraph::OutTextXY(uScreen::MX0, 344, rt::cat(rt::lit("to/from planet "), rt::sv(uStrF::NStr0(pn))));
          lr = 1;
          showpop = uAuxF::Yes;
        }
      }
      if (p == nullptr) {
        {
          auto& w32 = (*rt::nn(uVPAData::v.lship));
          a[2][1] = w32.CN;
          a[2][2] = w32.CT;
          a[2][3] = w32.CD;
          a[2][4] = w32.CM;
          a[2][5] = w32.CS;
          if (uVPAData::v.Addon.NUDTMC && w32.mission != 7) {
            a[2][7] = w32.tow_ship;
          } else {
            a[2][7] = 0;
          }
          // if pn<>0 then
          a[2][6] = w32.CC;
          if (!(uVPAData::v.Addon.NUDTMC && w32.mission != 7)) {
            a[1][7] = 0;
          }
          // No Unload $$ with TOW, 1.5.23
          a[2][9] = 30000;
          a[2][10] = 30000;
        }
      } else {
        {
          auto& w33 = (*rt::nn(p));
          a[2][1] = Min20(w33.N);
          a[2][2] = Min20(w33.T);
          a[2][3] = Min20(w33.D);
          a[2][4] = Min20(w33.M);
          a[2][5] = Min20(w33.supplies);
          a[2][6] = Min20(w33.colonists);
          a[2][7] = Min20(w33.funds);
          a[2][9] = 30000;
          a[2][10] = 30000;
          a[2][11] = 30000;
        }
        {
          auto& w34 = (*rt::nn(uVPAData::v.lship));
          if (w34.bays + w34.launchers != 0) {
            b = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[pn];
            if (b != nullptr) {
              EnableTF(uVPAData::v.lship, 1);
              if (w34.bays == 0) {
                a[2][8] = rt::nn(b)->TT[w34.Tl];
              } else {
                a[2][8] = rt::nn(b)->fighters;
              }
              if (w34.bays != 0) {
                a[3][12] = uVPAData::NuMaxBaseFig(pn, rt::nn(b)->owner);
              }
            }
          }
        }
      }
    }
    if (uVPAData::v.Addon.NUUF) {
      a[1][1] = 0;
      a[2][1] = 0;
    }
    // no fuel transfer
    ShipmentNext = [this](u8 side) { Next(side); };
    uVPA3::Shipment(a, uScreen::MX0 + 32, ix1, ix2, 264, c_, lr, t, chgburn, showpop);
    ShipmentNext = nullptr;
    if ((a[3][1] | a[3][2] | a[3][3] | a[3][4] | a[3][5] | a[3][6] | a[3][7] | a[3][8]) != 0) {
      if (rt::nn(uVPAData::v.lship)->mission == 9 && (rt::nn(uVPAData::v.lship)->fuel == 0 || a[1][1] == 0)) {
        uVPAData::v.GSOP[1] = 0;
      }
      // Fuel zero manipulated, Reset GetShipsOverPlanet, Ships will be recalculated
      TransferShipCargo(a, uVPAData::v.lship, number, 1);
      if (t == uVPAData::Sh) {
        if (h != nullptr && rt::nn(h)->owner == uVPAData::v.player) {
          TransferShipCargo(a, h, pn, 2);
        } else {
          {
            auto& w35 = (*rt::nn(uVPAData::v.lship));
            w35.TN -= a[3][1];
            w35.TT -= a[3][2];
            w35.TD -= a[3][3];
            w35.TM -= a[3][4];
            // if (ADDON.NUDTMC) and (mission != 7) then dec(<transfer>,a[3,7]) not yet quapla
            w35.TS -= a[3][5];
            w35.TC -= a[3][6];
            if ((w35.TN | w35.TT | w35.TD | w35.TM | w35.TS | w35.TC) == 0) {
              pn = 0;
            }
            if (w35.TSh != pn) {
              w35.TSh = pn;
            }
            uVPAData::ChangeData(uVPAData::Sh, number);
          }
        }
      } else if (p == nullptr) {
        {
          auto& w36 = (*rt::nn(uVPAData::v.lship));
          w36.CN -= a[3][1];
          w36.CT -= a[3][2];
          w36.CD -= a[3][3];
          w36.CM -= a[3][4];
          if (uVPAData::v.Addon.NUDTMC && w36.mission != 7) {
            w36.tow_ship -= a[3][7];
            if (w36.tow_ship != 0 && w36.mission < 900) {
              w36.mission = w36.mission + 900;
            }
            if (w36.tow_ship == 0 && w36.mission > 900) {
              w36.mission = w36.mission - 900;
            }
          }
          w36.CS -= a[3][5];
          w36.CC -= a[3][6];
          if ((w36.CN | w36.CT | w36.CD | w36.CM | w36.CS | w36.CC | w36.tow_ship) == 0) {
            pn = 0;
          }
          if (w36.CPl != pn) {
            w36.CPl = pn;
          }
          uVPAData::ChangeData(uVPAData::Sh, number);
        }
      } else {
        {
          auto& w37 = (*rt::nn(p));
          w37.N -= a[3][1];
          w37.T -= a[3][2];
          w37.D -= a[3][3];
          w37.M -= a[3][4];
          w37.supplies -= a[3][5];
          w37.colonists -= a[3][6];
          w37.funds -= a[3][7];
          uVPAData::ChangeData(uVPAData::Pl, pn);
          if (a[3][8] != 0) {
            if (rt::nn(uVPAData::v.lship)->bays == 0) {
              rt::nn(b)->TT[rt::nn(uVPAData::v.lship)->Tl] -= a[3][8];
            } else {
              rt::nn(b)->fighters -= a[3][8];
            }
            uVPAData::ChangeData(uVPAData::Ba, pn);
          }
        }
      }
    }
    L_cancel:;
    uVPA2::ShipInfo();
    uMouse::c.MouseDisabled = false;
  }
};
void TransferCargo(uVPAData::xtype t) {
  uVPAData::CloneKeep keep;
  TransferCargo_F f_{t};
  f_.run();
}

struct UpgradeBaseTech_F {
  u16 ch;
  i16 x;
  i16 y;
  uVPAData::TLtype lv;
  void* lvlp;
  uVPA3::TLarr lvl0;
  uVPA3::TLarr lvl1;
  i32 suppsold;
  uVPAData::BRec b;
  i16 myrace;
  static constexpr int yy0 = 152;
  void WriteIt() {
    uptcgraph::SetColor(uScreen::c.cBInfo);
    uVPA4::WriteBaseNext();
    uptcgraph::SetColor(uScreen::c.cBInfo);
    uScreen::Clear(x, y, x + 16 - 1, y + 7);
    uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::sv(uStrF::NStr0((*rt::nn(rt::as<uVPA3::TLarr*>(lvlp)))[lv]))));
  }
  void UpgradeTech(i16 amt) {
    i16 level;
    i32 k;
    level = (*rt::nn(rt::as<uVPA3::TLarr*>(lvlp)))[lv];
    amt = uAuxF::Min(uAuxF::Max(level + amt, lvl0[lv]), lvl1[lv]) - level;
    if (amt == 0) {
      return;
    }
    {
      auto& w38 = (*rt::nn(uVPAData::v.lplan));
      if (amt == 1 && (i64)w38.funds + w38.supplies < level * 100) {
        return;
      }
      if (amt == 1) {
        w38.funds -= level * 100;
        if (w38.funds < 0) {
          suppsold -= w38.funds;
          // funds<0 here
          w38.supplies += w38.funds;
          w38.funds = 0;
        }
      } else {
        w38.funds += (level - 1) * 100;
        if (suppsold > 0 && !uVPAData::v.Addon.NUNS) {
          k = uAuxF::MinL(suppsold, w38.funds);
          suppsold -= k;
          w38.supplies += k;
          w38.funds -= k;
        }
      }
    }
    (*rt::nn(rt::as<uVPA3::TLarr*>(lvlp)))[lv] += amt;
    uVPAData::ChangeData(uVPAData::Pl, uVPA2::v.PlanN);
    uVPAData::ChangeData(uVPAData::Ba, uVPAData::c.lock & uVPAData::LockLo);
  }
  void run() {
    if (((uVPAData::v.turn != uVPAData::c.today || uVPAData::v.lbase == nullptr) || uVPAData::v.lplan == nullptr) || rt::nn(uVPAData::v.lbase)->owner != uVPAData::v.player) {
      return;
    }
    uptcgraph::SetColor(uScreen::c.cBInfo);
    {
      auto& w39 = (*rt::nn(uVPAData::v.lbase));
      lvlp = &w39.El;
      rt::move((rt::as<uVPA3::TLarr*>(lvlp)), &lvl0, (int)sizeof(uVPA3::TLarr));
      for (rt::Up f28(lv, uVPAData::_El, uVPAData::_Tl); f28.go; f28.next()) {
        // lvl1 must be >= lvl0
        lvl1[lv] = uAuxF::Max(lvl0[lv], uAuxF::IIF(uVPAData::c.SWPlan && rt::nn(uVPAData::v.lplan)->Nrace != uVPAData::c.TechRace[lv], 6, 10));
      }
    }
    uVPAData::LoadBDis(uVPAData::c.lock & uVPAData::LockLo, b);
    rt::move(&b.El, &lvl0, (int)sizeof(uVPA3::TLarr));
    if (uVPAData::c.TrueHullByRace) {
      myrace = uVPAData::c.Race[rt::nn(uVPAData::v.lbase)->owner];
    } else {
      myrace = rt::nn(uVPAData::v.lbase)->owner;
    }
    for (rt::Up f29(x, 1, uVPAData::MAX_RH); f29.go; f29.next()) {
      // 4.1.74: was 20
      if (rt::nn(uVPAData::v.lbase)->HH[x] - b.HH[x] > 0) {
        lvl0[uVPAData::_Hl] = uAuxF::Max(lvl0[uVPAData::_Hl], uVPAData::v.Hulls[uVPAData::v.RaceHull[myrace][x]].tech);
      }
    }
    for (rt::Up f30(x, 1, 10); f30.go; f30.next()) {
      if (rt::nn(uVPAData::v.lbase)->EE[x] - b.EE[x] > 0) {
        lvl0[uVPAData::_El] = uAuxF::Max(lvl0[uVPAData::_El], uVPAData::v.Engines[x].tech);
      }
    }
    for (rt::Up f31(x, 1, 10); f31.go; f31.next()) {
      if (rt::nn(uVPAData::v.lbase)->WW[x] - b.WW[x] > 0) {
        lvl0[uVPAData::_Wl] = uAuxF::Max(lvl0[uVPAData::_Wl], uVPAData::v.Beams[x].tech);
      }
    }
    for (rt::Up f32(x, 1, 11); f32.go; f32.next()) {
      // 4.1.0
      if (rt::nn(uVPAData::v.lbase)->LL[x] - b.LL[x] > 0) {
        lvl0[uVPAData::_Tl] = uAuxF::Max(lvl0[uVPAData::_Tl], uVPAData::v.Torps[x].tech);
      }
    }
    for (rt::Up f33(x, 1, uAuxF::IIF(uVPAData::v.Addon.NU, 11, 10)); f33.go; f33.next()) {
      // 4.0.29
      if (uVPA3::TFBuilt(uVPAData::c.lock & uVPAData::LockLo, x) > 0) {
        lvl0[uVPAData::_Tl] = uAuxF::Max(lvl0[uVPAData::_Tl], uVPAData::v.Torps[x].tech);
      }
    }
    suppsold = uVPA3::SoldSupp(uVPAData::c.lock & uVPAData::LockLo);
    // MouseOff;
    uMouse::c.MouseDisabled = true;
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    x = uScreen::MX0 + uScreen::PVal;
    y = yy0;
    lv = uVPAData::_El;
    do {
      WriteIt();
      uptcgraph::SetColor(uptcgraph::Yellow);
      uptcgraph::Line(x, y + 7, x + 15, y + 7);
      do {
        uScreen::ArrowBlink(x + 18, y);
      } while (!uKeyboard::KeyPressed());
      uptcgraph::SetColor(uptcgraph::Black);
      uptcgraph::Line(x, y + 7, x + 15, y + 7);
      ch = uKeyboard::ReadKey();
      switch (ch) {
      case 18432: {
        if (lv == uVPAData::_El) {
          lv = uVPAData::_Tl;
        } else {
          rt::inc(lv, -1);
        }
        y = yy0 + (u8)lv * 8;
        break;
      }
      case 20480: {
        if (lv == uVPAData::_Tl) {
          lv = uVPAData::_El;
        } else {
          rt::inc(lv, 1);
        }
        y = yy0 + (u8)lv * 8;
        break;
      }
      case 19200: {
        UpgradeTech(-1);
        break;
      }
      case 19712: {
        UpgradeTech(1);
        break;
      }
      case 15104: {
        uScreen::c.helpscr = 5;
        uScreen::Help();
        uScreen::c.helpscr = 0;
        uVPA2::DrawMap(uAuxF::Yes);
        break;
      }
      }
    } while (!(ch == 13 || ch == 27));
    uVPA4::BaseInfo();
    uMouse::c.MouseDisabled = false;
  }
};
void UpgradeBaseTech() {
  uVPAData::CloneKeep keep;
  UpgradeBaseTech_F f_{};
  f_.run();
}

void FixOrRecycleShip(i16 bn, i16 op, i16 n) {
  uVPAData::BRec* b;
  b = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[bn];
  if (b == nullptr || rt::nn(b)->owner != uVPAData::v.player) {
    return;
  }
  if (rt::nn(b)->fShip == n) {
    n = 0;
  }
  rt::nn(b)->fShip = n;
  if (n == 0) {
    op = 0;
  }
  rt::nn(b)->fOp = op;
  uVPAData::ChangeData(uVPAData::Ba, bn);
  if (uVPAData::c.ltype == uVPAData::LockS) {
    uVPA2::ShipInfo();
  } else {
    uVPA4::BaseInfo();
  }
}

void FixOrRecycle(u8 op) {
  i16 n;
  uVPAData::SRec* h;
  rt::PStr<3> s;
  if ((uVPAData::v.turn != uVPAData::c.today || uVPAData::v.lbase == nullptr) || rt::nn(uVPAData::v.lbase)->owner != uVPAData::v.player) {
    return;
  }
  uScreen::Clear(uScreen::MX0, uVPA2::ListY, uScreen::SRX, 369);
  uptcgraph::SetColor(uptcgraph::Yellow);
  if (op == 1) {
    uptcgraph::OutTextXY(uScreen::MX0, uVPA2::ListY, rt::PStr<255>(rt::lit("Fix ship:")));
  } else {
    uptcgraph::OutTextXY(uScreen::MX0, uVPA2::ListY, rt::PStr<255>(rt::lit("Recycle ship:")));
  }
  n = uVPA3::SelectShip(uScreen::v.lx, uScreen::v.ly, op == 2, uAuxF::No);
  uVPA3::FixOrRecycleShip(uVPAData::c.lock & uVPAData::LockLo, op, n);
}

Bool BuildClone() {
  uVPAData::SRec* h;
  Bool BuildClone_r;
  BuildClone_r = uAuxF::No;
  if ((uVPAData::v.turn != uVPAData::c.today || uVPAData::v.lbase == nullptr) || rt::nn(uVPAData::v.lbase)->owner != uVPAData::v.player) {
    return BuildClone_r;
  }
  uScreen::Clear(uScreen::MX0, uVPA2::ListY, uScreen::SRX, 369);
  uptcgraph::SetColor(uptcgraph::Yellow);
  uptcgraph::OutTextXY(uScreen::MX0, uVPA2::ListY, rt::PStr<255>(rt::lit("Clone ship:")));
  uVPAData::v.cloneID = uVPA3::SelectShip(uScreen::v.lx, uScreen::v.ly, uAuxF::Yes, uAuxF::Yes);
  if (uVPAData::v.cloneID == 0) {
    uVPA4::BaseInfo();
  } else {
    BuildClone_r = uAuxF::Yes;
  }
  return BuildClone_r;
}

Bool SameOwner(i16 r1, i16 r2) {
  Bool SameOwner_r;
  if (r1 == -1) {
    SameOwner_r = r2 == uVPAData::v.player;
  } else if (r1 == uVPAData::v.player || r1 == 0) {
    SameOwner_r = r2 == r1;
  } else if (uVPAData::c.IsData[r1]) {
    SameOwner_r = uVPAData::c.IsData[r2];
  } else {
    SameOwner_r = r2 > 0 && r2 != uVPAData::v.player && !uVPAData::c.IsData[r2];
  }
  return SameOwner_r;
}

void NextPlanet(i16 dn) {
  i16 n;
  i16 n0;
  uVPAData::PRec* p;
  if (uVPAData::v.lplan == nullptr) {
    return;
  }
  n = uVPAData::c.lock & uVPAData::LockLo;
  n0 = n;
  do {
    n += dn;
    if (n > uVPAData::NUM_PLANETS) {
      n = 1;
    } else if (n < 1) {
      n = uVPAData::NUM_PLANETS;
    }
    p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[n];
  } while (!(n == n0 || (p != nullptr && rt::nn(p)->when == uVPAData::v.turn && uVPA3::SameOwner(rt::nn(uVPAData::v.lplan)->owner, rt::nn(p)->owner) && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[n][1] != -1)));
  if (n == n0) {
    return;
  }
  // CenterMap(Planets[n].x,Planets[n].y,No);
  uVPAData::c.force = n | uVPAData::LockP;
  uScreen::c.ForceKey = 13;
}

void NextBase(i16 dn) {
  i16 n;
  i16 n0;
  uVPAData::BRec* p;
  if (uVPAData::v.lbase == nullptr) {
    return;
  }
  n = uVPAData::c.lock & uVPAData::LockLo;
  n0 = n;
  do {
    n += dn;
    if (n > uVPAData::NUM_PLANETS) {
      n = 1;
    } else if (n < 1) {
      n = uVPAData::NUM_PLANETS;
    }
    p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[n];
  } while (!(n == n0 || (p != nullptr && uVPA3::SameOwner(rt::nn(uVPAData::v.lbase)->owner, rt::nn(p)->owner) && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[n][1] != -1)));
  if (n == n0) {
    return;
  }
  // CenterMap(Planets[n].x,Planets[n].y,No);
  uVPAData::c.force = n | uVPAData::LockP;
  uVPAData::v.lbase = p;
  uScreen::c.ForceKey = 13;
}

void NextShip(i16 dn) {
  i16 n;
  i16 n0;
  uVPAData::SRec* p;
  n = uVPAData::c.lock & uVPAData::LockLo;
  n0 = n;
  const Bool station = uNuRules::IsStation(n0);            // 1.0.46: trade stations have a round of their own
  do {
    n += dn;
    if (n > uVPAData::NUM_SHIPS) {
      n = 1;
    } else if (n < 1) {
      n = uVPAData::NUM_SHIPS;
    }
    p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n];
  } while (!(n == n0 || (p != nullptr && rt::nn(p)->when == uVPAData::v.turn && uVPA3::SameOwner(rt::nn(uVPAData::v.lship)->owner & uVPAData::LockLo, rt::nn(p)->owner) && uNuRules::IsStation(n) == station)));
  if (n == n0) {
    return;
  }
  // CenterMap(p^.x,p^.y,nO);
  uVPAData::c.force = n | uVPAData::LockS;
  uScreen::c.ForceKey = 13;
}

void NextActivePlanet(i16 dn) {
  i16 n;
  i16 n0;
  uVPAData::PRec* p;
  if (uVPAData::v.lplan == nullptr) {
    return;
  }
  if (rt::nn(uVPAData::v.lplan)->owner != uVPAData::v.player) {
    return;
  }
  n = uVPAData::c.lock & uVPAData::LockLo;
  n0 = n;
  do {
    n += dn;
    if (n > uVPAData::NUM_PLANETS) {
      n = 1;
    } else if (n < 1) {
      n = uVPAData::NUM_PLANETS;
    }
    p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[n];
  } while (!(n == n0 || (p != nullptr && rt::nn(p)->when == uVPAData::v.turn && uVPA3::SameOwner(rt::nn(uVPAData::v.lplan)->owner, rt::nn(p)->owner) && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[n][1] != -1 && (uVPAData::v.actlist[n] & uVPAData::LockP) != uVPAData::LockP)));
  if (n == n0) {
    return;
  }
  uVPAData::c.force = n | uVPAData::LockP;
  uScreen::c.ForceKey = 13;
}

void NextActiveBase(i16 dn) {
  i16 n;
  i16 n0;
  uVPAData::BRec* p;
  if (uVPAData::v.lbase == nullptr) {
    return;
  }
  if (rt::nn(uVPAData::v.lbase)->owner != uVPAData::v.player) {
    return;
  }
  n = uVPAData::c.lock & uVPAData::LockLo;
  n0 = n;
  do {
    n += dn;
    if (n > uVPAData::NUM_PLANETS) {
      n = 1;
    } else if (n < 1) {
      n = uVPAData::NUM_PLANETS;
    }
    p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[n];
  } while (!(n == n0 || (p != nullptr && uVPA3::SameOwner(rt::nn(uVPAData::v.lbase)->owner, rt::nn(p)->owner) && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[n][1] != -1 && (uVPAData::v.actlist[n] & uVPAData::LockB) != uVPAData::LockB)));
  if (n == n0) {
    return;
  }
  uVPAData::c.force = n | uVPAData::LockP;
  uVPAData::v.lbase = p;
  uScreen::c.ForceKey = 13;
}

void NextActiveShip(i16 dn) {
  i16 n;
  i16 n0;
  uVPAData::SRec* p;
  n = uVPAData::c.lock & uVPAData::LockLo;
  n0 = n;
  const Bool station = uNuRules::IsStation(n0);
  do {
    n += dn;
    if (n > uVPAData::NUM_SHIPS) {
      n = 1;
    } else if (n < 1) {
      n = uVPAData::NUM_SHIPS;
    }
    p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n];
  } while (!(n == n0 || (p != nullptr && rt::nn(p)->when == uVPAData::v.turn && uVPA3::SameOwner(rt::nn(uVPAData::v.lship)->owner, rt::nn(p)->owner) && uNuRules::IsStation(n) == station && (uVPAData::v.actlist[n] & uVPAData::LockS) != uVPAData::LockS)));
  if (n == n0) {
    return;
  }
  // CenterMap(p^.x,p^.y,nO);
  uVPAData::c.force = n | uVPAData::LockS;
  uScreen::c.ForceKey = 13;
}

void SwitchActive(i16 mask) {
  i16 n;
  n = uVPAData::c.lock & uVPAData::LockLo;
  uVPAData::v.actlist[n] = uVPAData::v.actlist[n] ^ mask;
  if (mask == uVPAData::LockB) {
    mask = uVPAData::LockP;
  }
  uVPAData::c.force = n | mask;
  uScreen::c.ForceKey = 13;
}

void NextMines(i16 dn) {
  i16 n;
  i16 n0;
  uVPAData::MRec* p;
  i16 ow;
  if (uVPAData::c.ltype != uVPAData::LockM) {
    return;
  }
  n = uVPAData::c.lock & uVPAData::LockLo;
  ow = rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[n])->owner;
  n0 = n;
  do {
    n += dn;
    if (n > 500) {
      n = 1;
    } else if (n < 1) {
      n = 500;
    }
    p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[n];
  } while (!(n == n0 || (p != nullptr && uVPA3::SameOwner(ow, rt::nn(p)->owner))));
  if (n == n0) {
    return;
  }
  // CenterMap(p^.x,p^.y,nO);
  uVPAData::c.force = n | uVPAData::LockM;
  uScreen::c.ForceKey = 13;
}

void NextIon(i16 dn) {
  i16 n;
  i16 n0;
  uVPAData::IRec* p;
  n = uAuxF::IIF(uVPAData::c.lock == 0, 1, uVPAData::c.lock & uVPAData::LockLo);
  n0 = n;
  do {
    n += dn;
    if (n > 50) {
      n = 1;
    } else if (n < 1) {
      n = 50;
    }
    p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ion[n];
  } while (!(n == n0 || p != nullptr));
  if (n == n0) {
    return;
  }
  // CenterMap(p^.x,p^.y,No);
  uVPAData::c.force = n | uVPAData::LockI;
  uScreen::c.ForceKey = 13;
}

void NextWorm(i16 dn) {
  i16 n;
  i16 n0;
  uVPAData::WRec* p;
  n = uVPAData::c.lock & uVPAData::LockLo;
  n0 = n;
  do {
    n += dn;
    if (n > 199) {
      n = 0;
    } else if (n < 0) {
      n = 199;
    }
    p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->worm[n];
  } while (!(n == n0 || p != nullptr));
  if (n == n0) {
    return;
  }
  // CenterMap(p^.x,p^.y,No);
  uVPAData::c.force = n | uVPAData::LockW;
  uScreen::c.ForceKey = 13;
}

void NextUFO(i16 dn) {
  i16 n;
  i16 n0;
  uVPAData::URec* p;
  n = uVPAData::c.lock & uVPAData::LockLo;
  n0 = n;
  do {
    n += dn;
    if (n > 100) {
      n = 1;
    } else if (n < 1) {
      n = 100;
    }
    p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ufo[n];
  } while (!(n == n0 || p != nullptr));
  if (n == n0) {
    return;
  }
  // CenterMap(p^.x,p^.y,No);
  uVPAData::c.force = n | uVPAData::LockU;
  uScreen::c.ForceKey = 13;
}

void ChangePassword() {
  rt::PStr<10> s;
  rt::PStr<10> s1;
  if (!uVPAData::c.RWMode) {
    return;
  }
  uVPA2::MouseMove();
  uScreen::ClearInfo();
  uScreen::c.GetStrPwdChar = '*';
  if (rt::cmp(rt::sv(uVPAData::v.Password), rt::sv(uVPAData::c.NoPassword)) != 0) {
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(uScreen::MX0, 88, rt::PStr<255>(rt::lit("Type OLD password:")));
    rt::sassign(s, rt::sv(uScreen::GetStr(uScreen::MX0 + 32, 104, 10)));
    if (rt::cmp(rt::sv(s), rt::sv(uVPAData::v.Password)) != 0) {
      uptcgraph::SetColor(uptcgraph::Red);
      uptcgraph::OutTextXY(uScreen::MX0, 120, rt::PStr<255>(rt::lit("Invalid password!")));
      uScreen::c.GetStrPwdChar = 0x00;
      return;
    }
  }
  uptcgraph::SetColor(uptcgraph::White);
  uptcgraph::OutTextXY(uScreen::MX0, 120, rt::PStr<255>(rt::lit("Type NEW password:")));
  rt::sassign(s, rt::sv(uScreen::GetStr(uScreen::MX0 + 32, 136, 10)));
  uptcgraph::OutTextXY(uScreen::MX0, 152, rt::PStr<255>(rt::lit("Retype to confirm:")));
  rt::sassign(s1, rt::sv(uScreen::GetStr(uScreen::MX0 + 32, 168, 10)));
  uScreen::c.GetStrPwdChar = 0x00;
  if (rt::cmp(rt::sv(s), rt::sv(s1)) != 0) {
    uptcgraph::SetColor(uptcgraph::Red);
    uptcgraph::OutTextXY(uScreen::MX0, 184, rt::PStr<255>(rt::lit("Input mismatch!")));
    return;
  }
  uptcgraph::SetColor(uptcgraph::Yellow);
  if (rt::as<u8>(s) == 0) {
    rt::sassign(s, rt::sv(uVPAData::c.NoPassword));
  }
  if (rt::cmp(rt::sv(s), rt::sv(uVPAData::v.Password)) == 0) {
    uptcgraph::OutTextXY(uScreen::MX0, 192, rt::PStr<255>(rt::lit("Password unchanged")));
    return;
  }
  if (rt::cmp(rt::sv(s), rt::sv(uVPAData::c.NoPassword)) == 0) {
    uptcgraph::OutTextXY(uScreen::MX0, 192, rt::PStr<255>(rt::lit("Password will be")));
    uptcgraph::OutTextXY(uScreen::MX0, 200, rt::PStr<255>(rt::lit("disabled next time")));
  } else {
    uptcgraph::OutTextXY(uScreen::MX0, 192, rt::PStr<255>(rt::lit("Changes will take")));
    uptcgraph::OutTextXY(uScreen::MX0, 200, rt::PStr<255>(rt::lit("effect next time")));
  }
  uptcgraph::OutTextXY(uScreen::MX0, 208, rt::PStr<255>(rt::lit("you run VPA")));
  rt::sassign(uVPAData::c.NewPassword, rt::sv(s));
  uVPAData::c.DataChg = uAuxF::Yes;
}

void ResetShipsInWarp() {
  i16 i;
  i16 pn;
  i16 tow;
  uVPAData::SRec* s;
  rt::PStr<20> str;
  uVPA2::MouseMove();
  // MouseOff;
  uMouse::c.MouseDisabled = true;
  uScreen::ClearInfo();
  uptcgraph::SetColor(uptcgraph::White);
  uptcgraph::OutTextXY(uScreen::MX0, 72, rt::PStr<255>(rt::lit("Really reset all")));
  uptcgraph::OutTextXY(uScreen::MX0, 80, rt::PStr<255>(rt::lit("InWarp-Ships (Y/n)\?")));
  rt::sassign(str, rt::sv(uScreen::GetStr(uScreen::MX0, 96, 18)));
  uMouse::c.MouseDisabled = false;
  // MouseOn;
  if ((rt::empty(str) || str[1] == 'y') || str[1] == 'Y') {
    for (rt::Up f34(i, 1, uVPAData::NUM_SHIPS); f34.go; f34.next()) {
      s = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
      if (s != nullptr) {
        {
          auto& w40 = (*rt::nn(s));
          pn = uVPAData::PSearchXY(w40.x, w40.y);
          tow = uVPAData::UnderTow(i);
          if (rt::nn(s)->owner == uVPAData::v.player && pn != 0 && !uVPAData::NuPlanetoid(pn) && w40.warp > 1 && (w40.wx != 0 || w40.wy != 0) && tow == 0 && rt::abs32(w40.wx) <= uVPAData::c.GravityRange && rt::abs32(w40.wy) <= uVPAData::c.GravityRange) {
            w40.wx = 0;
            w40.wy = 0;
            uVPAData::ChangeData(uVPAData::Sh, i);
          }
        }
      }
    }
  }
  uScreen::ClearInfo();
  uVPA2::MouseMove();
  uVPA2::DrawMap(uAuxF::Yes);
}

void OKShip(i16 mark) {
  i16 n;
  i16 n0;
  i16 i;
  i16 l1;
  i16 l2;
  i16 x;
  i16 y;
  uVPAData::SRec* ps;
  uVPAData::PRec* pp;
  i32 d;
  i32 mind;
  n = uVPAData::c.lock & uVPAData::LockLo;
  if ((uVPAData::c.lock & uVPAData::LockHi) == uVPAData::LockS && uVPAData::v.lship == nullptr) {
    return;
  }
  // 4.1.80: no data of the object
  if ((uVPAData::c.lock & uVPAData::LockHi) == uVPAData::LockP && uVPAData::v.lplan == nullptr) {
    return;
  }
  if ((uVPAData::c.lock & uVPAData::LockS) == uVPAData::LockS) {
    l1 = uVPAData::LockSkipS;
    l2 = uVPAData::LockS;
    x = rt::nn(uVPAData::v.lship)->x;
    y = rt::nn(uVPAData::v.lship)->y;
  } else {
    if ((uVPAData::c.lock & uVPAData::LockP) == uVPAData::LockP) {
      l1 = uVPAData::LockSkipP;
      l2 = uVPAData::LockP;
      x = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[n][1];
      y = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[n][2];
    } else {
      return;
    }
  }
  if (mark < 0) {
    // Clear skip-markers
    for (rt::Up f35(i, 1, uVPAData::NUM_MAX); f35.go; f35.next()) {
      if ((uVPAData::v.actlist[i] & l1) == l1) {
        uVPAData::v.actlist[i] = uVPAData::v.actlist[i] & (i16)~l1;
      }
    }
    return;
  }
  if (mark == 1) {
    uVPAData::v.actlist[n] = uVPAData::v.actlist[n] | l1;
  }
  if (mark == 2) {
    uVPAData::v.actlist[n] = uVPAData::v.actlist[n] | l2;
  }
  n0 = n;
  mind = 10000;
  n = -1;
  for (rt::Up f36(i, 1, uVPAData::NUM_MAX); f36.go; f36.next()) {
    if (l2 == uVPAData::LockS) {
      ps = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
      if (ps != nullptr && i != n0 && rt::nn(ps)->when == uVPAData::v.turn && uVPA3::SameOwner(rt::nn(uVPAData::v.lship)->owner, rt::nn(ps)->owner) && (uVPAData::v.actlist[i] & 4097) == 0) {
        d = uVPAData::Distance(x, y, rt::nn(ps)->x, rt::nn(ps)->y);
        if (d < mind) {
          mind = d;
          n = i;
        }
      }
    } else if (l2 == uVPAData::LockP) {
      pp = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[i];
      if (pp != nullptr && i != n0 && rt::nn(pp)->when == uVPAData::v.turn && rt::nn(uVPAData::v.lplan)->owner == rt::nn(pp)->owner && (uVPAData::v.actlist[i] & (l1 | l2)) == 0) {
        d = uVPAData::Distance(x, y, rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][1], rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][2]);
        if (d < mind) {
          mind = d;
          n = i;
        }
      }
    }
  }
  if (n < 0) {
    if (mark == 3) {
      return;
    }
    uVPA3::OKShip(-1);
    uVPA3::OKShip(3);
    return;
  }
  // CenterMap(p^.x,p^.y,nO);
  uVPAData::c.force = n | l2;
  uScreen::c.ForceKey = 13;
}

struct DrawWarpCircles_F {
  i16 i;
  Bool mdr;
  uptcgraph::ViewPortType vp;
  void DrawWarpCircle(i16 x, i16 y, i16 warp, Bool grav, i16 solid) {
    i16 DWx;
    i16 DWy;
    i16 i;
    i16 r;
    if (x < 0) {
      return;
    }
    if (warp == 0) {
      if ((uScreen::c.showW & uVPA3::showW19) > 0) {
        for (rt::Up f37(i, 1, 9); f37.go; f37.next()) {
          DrawWarpCircle(x, y, i, grav, solid);
        }
      } else if ((uScreen::c.showW & uVPA3::showWmax) > 0) {
        DrawWarpCircle(x, y, 9, grav, -1);
      } else if ((uScreen::c.showW & uVPA3::showWmaxG) > 0) {
        DrawWarpCircle(x, y, 9, false, uAuxF::IIF(grav, 0, -1));
        DrawWarpCircle(x, y, 9, true, uAuxF::IIF(grav, -1, 0));
      }
      return;
    }
    uScreen::Abs2Scr(x, y, DWx, DWy);
    r = warp * warp;
    if (grav) {
      r = r * 2;
    }
    // 1.0.33: planets.nu: one turn at warp 9 is 81.5 ly at most; THost cuts the distance to whole ly
    if (uVPAData::v.Addon.NU) {
      r = rt::round_(rt::fdiv(((double)r + 0.5) * (double)uScreen::v.ratio2, (double)uScreen::v.ratio1));
    } else {
      r = rt::trunc_(rt::fdiv(((double)r + 0.9) * (double)uScreen::v.ratio2, (double)uScreen::v.ratio1));
    }
    uptcgraph::SetLineStyle(uAuxF::IIF(solid == warp || solid < 0, uptcgraph::SolidLn, uptcgraph::DottedLn), 0, uptcgraph::NormWidth);
    uVPA2::DrawWXCircle(DWx, DWy, r);
  }
  // DrawWarpCircle
  void DrawWarpShip(uVPAData::SRec* ship) {
    Bool grav;
    i16 x;
    i16 y;
    i16 w;
    if (uVPAData::IsShipFunc((*rt::nn(uVPAData::v.lship)), uVPAData::hfGravitonic)) {
      // FIXME: why does this read 'lship', not 'ship'?
      grav = true;
    } else {
      grav = false;
    }
    x = rt::nn(uVPAData::v.lship)->x;
    y = rt::nn(uVPAData::v.lship)->y;
    w = rt::nn(uVPAData::v.lship)->warp;
    DrawWarpCircle(x, y, 0, grav, w);
  }
  // DrawWarpShip
  void DrawWarpPlanet(i16 planet) {
    i16 x;
    i16 y;
    i16 w;
    x = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[planet][1];
    y = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[planet][2];
    DrawWarpCircle(x, y, 0, (uScreen::c.showW & uVPA3::showWgrav) > 0, 0);
  }
  void run() {
    if ((uScreen::c.showW & uVPA3::showWon) == 0) {
      return;
    }
    mdr = uScreen::c.mdraw;
    uScreen::MouseOff();
    uptcgraph::GetViewSettings(vp);
    uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
    uptcgraph::SetWriteMode(uptcgraph::XORPut);
    uptcgraph::SetColor(uptcgraph::DarkGray);
    if ((uScreen::c.showW & uVPA3::showWallP) > 0) {
      for (rt::Up f38(i, 1, uVPAData::NUM_PLANETS); f38.go; f38.next()) {
        DrawWarpPlanet(i);
      }
    }
    if ((uScreen::c.showW & 48) == 0) {
      if (uVPAData::c.ltype == uVPAData::LockS && uVPAData::v.lship != nullptr) {
        DrawWarpShip(uVPAData::v.lship);
      } else if (uVPAData::c.ltype == uVPAData::LockP) {
        DrawWarpPlanet(uVPAData::c.lock & uVPAData::LockLo);
      }
    }
    uVPA3::c.DWdrawn = !uVPA3::c.DWdrawn;
    uptcgraph::SetWriteMode(uptcgraph::NormalPut);
    uptcgraph::SetViewPort(vp.x1, vp.y1, vp.x2, vp.y2, vp.Clip);
    if (mdr) {
      uScreen::MouseOn();
    }
  }
};
void DrawWarpCircles() {
  DrawWarpCircles_F f_{};
  f_.run();
}

// DrawWarpCircles
void DrawWarpCirclesSelect() {
  constexpr int maxline = 10;
  constexpr int maxwidth = 30;
  rt::Arr<u8,1,20> code;
  i16 l;
  uScreen::NewMenu();
  uVPAData::UnLockReservedMemory(uScreen::MenuSize(10, 10, 250, maxline, uAuxF::Yes));
  l = 0;
  uScreen::AddMenuItem(rt::PStr<50>(rt::lit("none")), uptcgraph::Yellow, uAuxF::No);
  l = l + 1;
  code[l] = 0;
  uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Current Max Normal+Gravitonic")), uptcgraph::Yellow, uAuxF::No);
  l = l + 1;
  code[l] = uVPA3::showWmaxG;
  uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Current Max Normal")), uptcgraph::Yellow, uAuxF::No);
  l = l + 1;
  code[l] = uVPA3::showWmax;
  uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Current Max Gravitonic")), uptcgraph::Yellow, uAuxF::No);
  l = l + 1;
  code[l] = 6;
  uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Current 1-9 Normal")), uptcgraph::Yellow, uAuxF::No);
  l = l + 1;
  code[l] = uVPA3::showW19;
  uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Current 1-9 Gravitonic")), uptcgraph::Yellow, uAuxF::No);
  l = l + 1;
  code[l] = 3;
  // does anybody really want that?
  // AddMenuItem('All Ships Normal or Gravitonic',Yellow,No);
  // l:=l+1;code[l]:=showWmax or showWallS;
  // AddMenuItem('All Planets Normal+Gravitonic',Yellow,No);
  // l:=l+1;code[l]:=showWmaxG or showWallP;
  uScreen::ChooseMenu(10, 10, 10, 250, maxline, uptcgraph::White, uptcgraph::Yellow, 1, uAuxF::No, uAuxF::Yes, -1);
  if (uScreen::v.MenuKey != 27) {
    if (uScreen::v.MenuValue == 1) {
      uScreen::c.showW = 0;
    } else {
      uScreen::c.showW = code[uScreen::v.MenuValue] | uVPA3::showWon;
    }
  }
  uScreen::NewMenu();
  uVPAData::LockReservedMemory();
}

void PlanetYnfoSelect() {
  constexpr int maxline = 11;
  constexpr int maxwidth = 33;
  rt::Arr<u8,1,20> code;
  i16 l;
  u8 c_;
  rt::Arr<Char,1,7> s;
  uScreen::NewMenu();
  uVPAData::UnLockReservedMemory(uScreen::MenuSize(10, 10, 298, maxline, uAuxF::Yes));
  l = 0;
  l = l + 1;
  code[l] = 0;
  uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Show none")), uptcgraph::Yellow, uAuxF::No);
  l = l + 1;
  code[l] = uVPA3::showYN;
  c_ = l;
  if ((uScreen::c.showY & code[l]) > 0) {
    rt::cassign(s, uVPA3::Srem);
  } else {
    rt::cassign(s, uVPA3::Sshow);
  }
  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::sv(s), uVPA3::SN, uVPA3::SonP)), c_, uAuxF::No);
  l = l + 1;
  code[l] = uVPA3::showYT;
  c_ = l;
  if ((uScreen::c.showY & code[l]) > 0) {
    rt::cassign(s, uVPA3::Srem);
  } else {
    rt::cassign(s, uVPA3::Sshow);
  }
  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::sv(s), uVPA3::ST, uVPA3::SonP)), c_, uAuxF::No);
  l = l + 1;
  code[l] = uVPA3::showYD;
  c_ = l;
  if ((uScreen::c.showY & code[l]) > 0) {
    rt::cassign(s, uVPA3::Srem);
  } else {
    rt::cassign(s, uVPA3::Sshow);
  }
  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::sv(s), uVPA3::SD, uVPA3::SonP)), c_, uAuxF::No);
  l = l + 1;
  code[l] = uVPA3::showYM;
  c_ = l;
  if ((uScreen::c.showY & code[l]) > 0) {
    rt::cassign(s, uVPA3::Srem);
  } else {
    rt::cassign(s, uVPA3::Sshow);
  }
  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::sv(s), uVPA3::SM, uVPA3::SonP)), c_, uAuxF::No);
  l = l + 1;
  code[l] = uVPA3::showYS;
  c_ = l;
  if ((uScreen::c.showY & code[l]) > 0) {
    rt::cassign(s, uVPA3::Srem);
  } else {
    rt::cassign(s, uVPA3::Sshow);
  }
  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::sv(s), uVPA3::SS, uVPA3::SonP)), c_, uAuxF::No);
  l = l + 1;
  code[l] = uVPA3::showYC;
  c_ = l;
  if ((uScreen::c.showY & code[l]) > 0) {
    rt::cassign(s, uVPA3::Srem);
  } else {
    rt::cassign(s, uVPA3::Sshow);
  }
  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::sv(s), uVPA3::SC, uVPA3::SonP)), c_, uAuxF::No);
  l = l + 1;
  code[l] = uVPA3::showYSC;
  c_ = l;
  if ((uScreen::c.showY & code[l]) > 0) {
    rt::cassign(s, uVPA3::Srem);
  } else {
    rt::cassign(s, uVPA3::Sshow);
  }
  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::sv(s), uVPA3::SS, rt::lit("+"), uVPA3::SC, uVPA3::SonP)), c_, uAuxF::No);
  l = l + 1;
  code[l] = uVPA3::showYNAT;
  c_ = l;
  if ((uScreen::c.showY & code[l]) > 0) {
    rt::cassign(s, uVPA3::Srem);
  } else {
    rt::cassign(s, uVPA3::Sshow);
  }
  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::sv(s), rt::lit("Natives"), uVPA3::SonP)), c_, uAuxF::No);
  l = l + 1;
  code[l] = 255;
  uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Show all")), uptcgraph::Yellow, uAuxF::No);
  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(uScreen::c.showCore ? uVPA3::Srem : uVPA3::Sshow, rt::lit("Minerals in Core (full line)"))), uptcgraph::White, uAuxF::No);      // 1.0.33
  uScreen::ChooseMenu(10, 10, 10, 298, maxline, uptcgraph::White, uptcgraph::Yellow, 1, uAuxF::No, uAuxF::Yes, -1);
  if (uScreen::v.MenuKey != 27) {
    if (uScreen::v.MenuValue == 1) {
      uScreen::c.showY = 0;
    } else if (uScreen::v.MenuValue == maxline) {
      uScreen::c.showCore = !uScreen::c.showCore;
    } else {
      uScreen::c.showY = uScreen::c.showY ^ code[uScreen::v.MenuValue];
    }
  }
  uScreen::NewMenu();
  uVPAData::LockReservedMemory();
}

// PlanetYnfoSelect
struct DrawPlanetYnfos_F {
  i16 i;
  Bool mdr;
  uptcgraph::ViewPortType vp;
  void DrawYnfoCircle(i16 x, i16 y, i16 r, i16 clr, Bool core = false) {
    i16 DWx;
    i16 DWy;
    if (x < 0) {
      return;
    }
    uScreen::Abs2Scr(x, y, DWx, DWy);
    r = rt::trunc_(rt::fdiv(((double)r + 0.9) * (double)uScreen::v.ratio2, (double)uScreen::v.ratio1));
    uptcgraph::SetLineStyle(core ? uptcgraph::SolidLn : uptcgraph::UserBitLn, core ? 0 : 12336, uptcgraph::NormWidth);
    uptcgraph::SetColor(clr);
    uVPA2::DrawWXCircle(DWx, DWy, r);
  }
  // DrawWarpCircle ThickWidth
  void DrawYnfoPlanet(i16 planet) {
    i16 x;
    i16 y;
    x = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[planet][1];
    y = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[planet][2];
    if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[planet] != nullptr) {
      {
        auto& w41 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[planet]));
        if (uScreen::c.showCore) {                         // 1.0.33: in the core, same colour and scale
          const struct { int bit; i32 kt; i16 clr; } core[4] = {{uVPA3::showYN, w41.Nc, 2}, {uVPA3::showYT, w41.Tc, 3}, {uVPA3::showYD, w41.Dc, 4}, {uVPA3::showYM, w41.Mc, 5}};
          for (const auto& q : core) {
            if ((uScreen::c.showY & q.bit) > 0 && q.kt > 0) {
              DrawYnfoCircle(x, y, rt::trunc_(rt::sqrt_((double)q.kt)), q.clr, true);
            }
          }
        }
        if ((uScreen::c.showY & uVPA3::showYN) > 0 && w41.N > 0) {
          DrawYnfoCircle(x, y, rt::trunc_(rt::sqrt_((double)w41.N)), 2);
        }
        if ((uScreen::c.showY & uVPA3::showYT) > 0 && w41.T > 0) {
          DrawYnfoCircle(x, y, rt::trunc_(rt::sqrt_((double)w41.T)), 3);
        }
        if ((uScreen::c.showY & uVPA3::showYD) > 0 && w41.D > 0) {
          DrawYnfoCircle(x, y, rt::trunc_(rt::sqrt_((double)w41.D)), 4);
        }
        if ((uScreen::c.showY & uVPA3::showYM) > 0 && w41.M > 0) {
          DrawYnfoCircle(x, y, rt::trunc_(rt::sqrt_((double)w41.M)), 5);
        }
        if ((uScreen::c.showY & uVPA3::showYS) > 0 && w41.supplies > 0) {
          DrawYnfoCircle(x, y, rt::trunc_(rt::sqrt_((double)w41.supplies)), 6);
        }
        if ((uScreen::c.showY & uVPA3::showYC) > 0 && w41.funds > 0) {
          DrawYnfoCircle(x, y, rt::trunc_(rt::sqrt_((double)w41.funds)), 7);
        }
        if ((uScreen::c.showY & uVPA3::showYSC) > 0 && (i64)w41.supplies + w41.funds > 0) {
          DrawYnfoCircle(x, y, rt::trunc_(rt::sqrt_((double)((i64)w41.funds + w41.supplies))), 8);
        }
        if ((uScreen::c.showY & uVPA3::showYNAT) > 0 && w41.natives > 0) {
          DrawYnfoCircle(x, y, rt::trunc_(rt::sqrt_(rt::sqrt_((double)w41.natives))), 9);
        }
      }
    }
  }
  void run() {
    if ((uScreen::c.showY & uVPA3::showYAll) == 0) {
      return;
    }
    mdr = uScreen::c.mdraw;
    uScreen::MouseOff();
    uptcgraph::GetViewSettings(vp);
    uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
    // SetWriteMode(XORPut);
    for (rt::Up f39(i, 1, uVPAData::NUM_PLANETS); f39.go; f39.next()) {
      DrawYnfoPlanet(i);
    }
    // DWdrawn:=not DWdrawn;
    // SetWriteMode(NormalPut);
    uptcgraph::SetViewPort(vp.x1, vp.y1, vp.x2, vp.y2, vp.Clip);
    if (mdr) {
      uScreen::MouseOn();
    }
  }
};
void DrawPlanetYnfos() {
  DrawPlanetYnfos_F f_{};
  f_.run();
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
