// Part of GodPlanets. First version translated from vpa64/src/vpa/vpa4.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// *******************************************************************
// * VPA4.PAS - Main Part - Misc
// *
// * $Id: vpa4.pas,v 1.27 2016/06/25 05:20:07 sfplanets Exp $
// *
// *
// *******************************************************************
#include <algorithm>
#include "VPA4.h"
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
#include "VPA3.h"
#include "VPACC.h"
#include "VPAData.h"
#include "VPAExit.h"
#include "VPAInit.h"
namespace GodPlanet {
namespace uVPA4 {
struct CMistakes;
struct VPAHELP;
struct TExtPoint;
#pragma pack(push,1)
struct CMistakes {
  Bool bovis, detect, unhappy70, lowntax, nontax;
  Bool btm0mc, towwarn, inwarp, tooslow, hypwarn, lowfuel;
  Bool chkchun, ahpwarn, da_max, rmt_tmx;
  Bool chkmines, clone, base, pop, trg, build, teleport;
  Bool oneclan, accurate, ion;
  Bool stellar, planetoid;
  Bool radiation, wormhole;
  Bool seen, psweep, hypwell, interd;
  Bool nurules;
  Bool ownhit, nuktow, cloakpe;                            // 1.0.35
};
#pragma pack(pop)
static_assert(sizeof(CMistakes)==37);
#pragma pack(push,1)
struct VPAHELP {
  Bool List, Help1, Help2, Help3, Help4;
  Bool Help5, Help6, Help7, Help8, Help9;
};
#pragma pack(pop)
static_assert(sizeof(VPAHELP)==10);
using str18 = rt::PStr<18>;
using NArray = rt::Arr<rt::Arr<i16,0,9>,0,2>;
using PExtPoint = uVPA4::TExtPoint*;
#pragma pack(push,1)
struct TExtPoint {
  double X;
  double Y;
};
#pragma pack(pop)
static_assert(sizeof(TExtPoint)==16);
#pragma pack(push,1)
struct PV {
  uVPA4::CMistakes CMistakes;
  uVPA4::VPAHELP VPAHELP;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  Bool ShowRules_lexist = false;
};
#pragma pack(pop)
static PC pc;

void WriteMiningRate() {
  rt::PStr<3> s;
  u8 c_;
  Bool b;
  if (uVPAData::v.lplan == nullptr) {
    return;
  }
  c_ = uAuxF::IIF(rt::nn(uVPAData::v.lplan)->when == uVPAData::v.turn && rt::nn(uVPAData::v.lplan)->when == rt::nn(uVPAData::v.lplan)->when0, uScreen::c.cPInfo, uScreen::c.cOPInfo);
  {
    auto& w1 = (*rt::nn(uVPAData::v.lplan));
    if (w1.Nc != -1 && w1.Nm != -1 && w1.Nc != 0) {
      uScreen::Clear(uScreen::MX0 + 96 + 1, 308, uScreen::MX0 + 120 - 1, 315);
      rt::str(rt::fi(uVPAData::MiningRate(uVPAData::v.lplan, w1.Nc, w1.Nm, &b), 3), s);
      uptcgraph::SetColor(uAuxF::IIF(b, uptcgraph::Yellow, c_));
      uptcgraph::OutTextXY(uScreen::MX0 + 96, 308, rt::PStr<255>(rt::sv(s)));
    }
    if (w1.Tc != -1 && w1.Tm != -1 && w1.Tc != 0) {
      uScreen::Clear(uScreen::MX0 + 96 + 1, 318, uScreen::MX0 + 120 - 1, 325);
      rt::str(rt::fi(uVPAData::MiningRate(uVPAData::v.lplan, w1.Tc, w1.Tm, &b), 3), s);
      uptcgraph::SetColor(uAuxF::IIF(b, uptcgraph::Yellow, c_));
      uptcgraph::OutTextXY(uScreen::MX0 + 96, 318, rt::PStr<255>(rt::sv(s)));
    }
    if (w1.Dc != -1 && w1.Dm != -1 && w1.Dc != 0) {
      uScreen::Clear(uScreen::MX0 + 96 + 1, 328, uScreen::MX0 + 120 - 1, 335);
      rt::str(rt::fi(uVPAData::MiningRate(uVPAData::v.lplan, w1.Dc, w1.Dm, &b), 3), s);
      uptcgraph::SetColor(uAuxF::IIF(b, uptcgraph::Yellow, c_));
      uptcgraph::OutTextXY(uScreen::MX0 + 96, 328, rt::PStr<255>(rt::sv(s)));
    }
    if (w1.Mc != -1 && w1.Mm != -1 && w1.Mc != 0) {
      uScreen::Clear(uScreen::MX0 + 96 + 1, 338, uScreen::MX0 + 120 - 1, 345);
      rt::str(rt::fi(uVPAData::MiningRate(uVPAData::v.lplan, w1.Mc, w1.Mm, &b), 3), s);
      uptcgraph::SetColor(uAuxF::IIF(b, uptcgraph::Yellow, c_));
      uptcgraph::OutTextXY(uScreen::MX0 + 96, 338, rt::PStr<255>(rt::sv(s)));
    }
  }
  uptcgraph::SetColor(c_);
}

void WriteMineral(i16 M, i16 y, i32 N, i32 Nc, i16 Nm) {
  rt::PStr<6> s;
  rt::PStr<6> s1;
  rt::PStr<6> s2;
  rt::PStr<6> s3;
  Bool b;
  u8 oc;
  s.len = 0;
  rt::sassign(s1, rt::lit("     "));
  s2.len = 0;
  oc = uptcgraph::GetColor();
  if (N > -1) {
    rt::str(rt::fi(N, 5), s);
  }
  if (Nc != -1 && Nc != -2) {
    rt::str(rt::fi(Nc, 5), s1);
  }
  uptcgraph::OutTextXY(uScreen::MX0, y, rt::cat(rt::sv(rt::as<rt::Arr<Char,1,2>>(M)), rt::sv(s), rt::sv(s1)));
  if (Nm != -1) {
    rt::str(rt::fi(uVPAData::MiningRate(uVPAData::v.lplan, Nc, Nm, &b), 3), s3);
    if (b) {
      uptcgraph::SetColor(uptcgraph::Yellow);
    }
    if (uStrF::Value(rt::PStr<20>(rt::sv(s3))) < 1) {
      rt::sassign(s3, rt::lit("   "));
    }
    rt::sassign(s2, rt::cat(rt::sv(s3), rt::lit("/"), rt::sv(uStrF::NStrMax(Nm, 2, '+'))));
  }
  uptcgraph::OutTextXY(uScreen::MX0 + 96, y, rt::PStr<255>(rt::sv(s2)));
  uptcgraph::SetColor(oc);
}

void WriteActivity(uVPAData::EPln& ep) {
  u8 k;
  k = ep.activity & 7;
  if (k == 0) {
    return;
  }
  if (k > 5) {
    k = 0;
  }
  uptcgraph::SetColor(uAuxF::IIF(ep.when == uVPAData::v.turn, uScreen::c.cPInfo, uScreen::c.cOPInfo));
  uptcgraph::OutTextXY(uScreen::MX0, 224, rt::PStr<255>(rt::sv(uVPAData::c.Industry[k])));
  uptcgraph::OutTextXY(uScreen::MX0, 232, rt::PStr<255>(rt::lit("    industrial")));
  uptcgraph::OutTextXY(uScreen::MX0, 240, rt::PStr<255>(rt::lit("          activity")));
}

// GodPlanets 1.0.4: the columns "change" and "next turn" beside the values of a planet or ship
static std::string NextNum(i64 v, size_t most) {
  std::string a = std::to_string(v);
  return a.size() > most ? std::to_string(v / 1000) + "K" : a;
}
static void NextRight(i16 x, i16 y, u8 c_, const std::string& a) {
  uptcgraph::SetColor(c_);
  uptcgraph::OutTextXY(x - (i16)a.size() * 8, y, rt::PStr<255>(rt::SV(a.data(), (i32)a.size())));
}
static void NextRow(i16 y, i64 now, i64 then, const char* unit = "") {
  uScreen::Clear(uScreen::MX0 + 150, y, uScreen::MX0 + uScreen::PChg - 1, y + 7);
  uScreen::Clear(uScreen::MX0 + uScreen::PLin + 2, y, uScreen::SRX, y + 7);
  if (!uScreen::c.showF) {
    // layer F off: only the next turn, not the change
  } else if (then > now) {
    NextRight(uScreen::MX0 + uScreen::PChg, y, uptcgraph::Green, "+" + NextNum(then - now, 5));
  } else if (then < now) {
    NextRight(uScreen::MX0 + uScreen::PChg, y, uptcgraph::LightRed, NextNum(then - now, 6));
  }
  NextRight(uScreen::SRX + 1, y, uptcgraph::Brown, NextNum(then, 7) + unit);
}
static void NextHead(i16 y1, i16 y2, u8 line, const char* word) {
  const i16 x0 = uScreen::MX0;
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
  // the double line belongs to the column F'cast and goes with it (Shift+F)
  uptcgraph::SetColor(uScreen::c.showF ? line : uptcgraph::Black);
  uptcgraph::Line(x0 + uScreen::P1 + 1, y1, x0 + uScreen::P1 + 1, y2);
  uptcgraph::Line(x0 + uScreen::P1 + 3, y1, x0 + uScreen::P1 + 3, y2);
  uptcgraph::SetColor(uptcgraph::Brown);
  uptcgraph::Line(x0 + uScreen::PLin, y1, x0 + uScreen::PLin, y2);
  uScreen::Clear(x0 + 150, y1, x0 + uScreen::PChg - 1, y1 + 7);
  if (uScreen::c.showF) NextRight(x0 + uScreen::PChg, y1, word[0] == 'F' ? uptcgraph::LightGray : uptcgraph::LightGreen, word);
  NextRight(uScreen::SRX + 1, y1, uptcgraph::Brown, "T" + std::to_string(uVPAData::v.turn + 1));
}

void WriteMcSup();
void WriteNext(i16 id) {
  uVPAData::CloneKeep keep;
  static uVPAData::PRec n;
  uVPAData::PRec* p = uVPAData::v.lplan;
  uScreen::PlanNext = p != nullptr && uBuilding::PlanetNext(n);
  if (!uScreen::PlanNext) {
    return;
  }
  const i16 l = uScreen::c.ShowMaxPop ? 0 : 8;
  NextHead(136, 346, uptcgraph::Green, "F'cast");
  if (p->Nrace > 0 && p->natives > 0) {
    const i16 g0 = uVPAData::NatPct(id, p->Ngovt);
    const i16 g1 = uBuilding::NextPct;
    if (p->Ngovt > 0 && g1 > g0) {
      NextRow(144 + l, g0, g1, "%");                     // an educator ship
    }
    NextRow(152 + l, p->natives, n.natives);
    NextRow(168 + l, p->Nstat, n.Nstat, "%");
  }
  auto kn = [](i64 a) { return a < 0 ? 0 : a; };         // not known = nothing (planet without colonists)
  if (p->owner != 0 || n.colonists > 0) {
    NextRow(p->owner != 0 ? 192 : 200, kn(p->colonists), n.colonists);  // "Colonists: None" stands one row lower
    NextRow(208, p->Cstat, n.Cstat, "%");
    NextRow(224, kn(p->mines), n.mines);
    NextRow(232, kn(p->factories), n.factories);
    if (p->defense >= 0) {
      NextRow(240, p->defense, n.defense);
    }
  }
  if (!uVPAData::v.Addon.NUNS) {
    if (p->supplies >= 0 || n.supplies > 0) {
      NextRow(256, kn(p->supplies), n.supplies);
    }
  }
  if (p->funds >= 0 || n.funds > 0) {
    NextRow(264, kn(p->funds), n.funds);
    WriteMcSup();                                          // the row has cleared what stands right of the funds
  }
  NextRight(uScreen::SRX + 1, 298, uptcgraph::Brown, "Avail");
  if (!uVPAData::v.Addon.NUUF) {
    NextRow(308, p->N, n.N);
  }
  NextRow(318, p->T, n.T);
  NextRow(328, p->D, n.D);
  NextRow(338, p->M, n.M);
}

// the same beside the cargo of a ship
void WriteShipNext(i16 id) {
  static uVPAData::SRec n;
  const char* word;
  const uVPAData::SRec& h = *rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[id]);
  if (!uBuilding::ShipNext(id, n, word)) {
    return;
  }
  auto cargo = [](const uVPAData::SRec& a) { return (i64)a.colonists + a.Sup + a.T + a.D + a.M + a.TFnum; };
  const Bool tf = (h.bays | h.launchers) != 0 && !uVPAData::v.Addon.NUUA;
  NextHead(248, tf ? 327 : 319, uScreen::c.cSInfo, word);
  NextRow(256, cargo(h), cargo(n));
  if (!uVPAData::v.Addon.NUUF) {
    NextRow(264, h.fuel, n.fuel);
    if (n.fuel < 1) {
      NextRight(uScreen::SRX + 1, 264, uptcgraph::LightRed, "0");
    }
  }
  NextRow(272, h.T, n.T);
  NextRow(280, h.D, n.D);
  NextRow(288, h.M, n.M);
  if (!uVPAData::v.Addon.NUNS) {
    NextRow(296, h.Sup, n.Sup);
  }
  NextRow(304, h.colonists, n.colonists);
  NextRow(312, h.credits, n.credits);
  if (tf) {
    NextRow(320, h.TFnum, n.TFnum);
  }
}

// while cargo is moved: the planet in the lines of the cargo, without what stays in the ships; No = not known
Bool WritePlanetCargoNext(i16 pn) {
  static uVPAData::PRec n;
  const auto lock = uVPAData::c.lock;
  const auto ltype = uVPAData::c.ltype;
  const auto lplan = uVPAData::v.lplan;
  const auto lbase = uVPAData::v.lbase;
  uVPAData::PRec* p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[pn];
  uVPAData::c.lock = pn | uVPAData::LockP;
  uVPAData::c.ltype = uVPAData::LockP;
  uVPAData::v.lplan = p;
  uVPAData::v.lbase = nullptr;
  uBuilding::NextOwnCargo = uAuxF::Yes;
  const Bool ok = uBuilding::PlanetNext(n);
  uBuilding::NextOwnCargo = uAuxF::No;
  uVPAData::c.lock = lock;
  uVPAData::c.ltype = ltype;
  uVPAData::v.lplan = lplan;
  uVPAData::v.lbase = lbase;
  if (!ok) {
    return uAuxF::No;
  }
  NextHead(248, 319, uScreen::c.cPInfo, "F'cast");
  uScreen::Clear(uScreen::MX0 + 150, 256, uScreen::MX0 + uScreen::PChg - 1, 263);
  uScreen::Clear(uScreen::MX0 + uScreen::PLin + 2, 256, uScreen::SRX, 263);
  uScreen::Clear(uScreen::MX0 + uScreen::P1, 320, uScreen::SRX, 327);
  if (!uVPAData::v.Addon.NUUF) {
    NextRow(264, p->N, n.N);
  }
  NextRow(272, p->T, n.T);
  NextRow(280, p->D, n.D);
  NextRow(288, p->M, n.M);
  if (!uVPAData::v.Addon.NUNS) {
    NextRow(296, p->supplies, n.supplies);
  }
  NextRow(304, p->colonists, n.colonists);
  NextRow(312, p->funds, n.funds);
  return uAuxF::Yes;
}

// starbase: its own values, and beside the tech levels what lies on the planet
void WriteBaseNext() {
  static uVPAData::PRec n;
  static uVPAData::BRec nb;
  const uVPAData::PRec* p = uVPAData::v.lplan;
  const uVPAData::BRec* b = uVPAData::v.lbase;
  if (p == nullptr || b == nullptr) {
    return;
  }
  const Bool next = uBuilding::PlanetNext(n, &nb);
  uScreen::PlanNext = next;
  if (next) {
    NextHead(88, 119, uScreen::c.cBInfo, "F'cast");
    NextRow(96, b->defense, nb.defense);
    NextRow(104, b->damage, nb.damage, "%");
    NextRow(112, b->fighters, nb.fighters);
  }
  const i16 x0 = uScreen::MX0;
  uScreen::Clear(x0 + 124, 136, uScreen::SRX, 191);
  NextRight(x0 + uScreen::PChg, 136, uptcgraph::LightGray, "Planet");
  if (next) {
    uptcgraph::SetColor(uptcgraph::Brown);
    uptcgraph::Line(x0 + uScreen::PLin, 136, x0 + uScreen::PLin, 191);
    NextRight(uScreen::SRX + 1, 136, uptcgraph::Brown, "T" + std::to_string(uVPAData::v.turn + 1));
  }
  const struct { const char* s; i32 now, then; Bool on; } a[] = {
    {"Ne", p->N, n.N, !uVPAData::v.Addon.NUUF}, {"Tr", p->T, n.T, true}, {"Du", p->D, n.D, true}, {"Mo", p->M, n.M, true},
    {"Sp", p->supplies, n.supplies, !uVPAData::v.Addon.NUNS}, {"$$", p->funds, n.funds, true}};
  i16 y = 144;
  for (const auto& q : a) {
    if (q.on && q.now >= 0) {
      NextRight(x0 + 140, y, uScreen::c.cPInfo, q.s);
      NextRight(x0 + uScreen::PChg, y, uScreen::c.cPInfo, NextNum(q.now, 7));
      if (next) {
        NextRight(uScreen::SRX + 1, y, uptcgraph::Brown, NextNum(q.then, 7));
      }
    }
    y += 8;
  }
}

// whose next turn the columns show, left of their head
void NextTag(const rt::PStr<255>& s, u8 c_) {
  uScreen::Clear(uScreen::MX0, 248, uScreen::MX0 + uScreen::P1 - 1, 255);
  uptcgraph::SetColor(c_);
  uptcgraph::OutTextXY(uScreen::MX0 + uScreen::P1 - s.len * 8, 248, s);
}

// 1.0.51: funds and supplies together, in brackets behind the funds, right up to the column of K and C, a longer one
// directly behind the funds; if the column F'cast is on (Shift+F) there is no room for it, it stands in the free row below the income
void WriteMcSup() {
  const auto& p = *rt::nn(uVPAData::v.lplan);
  const i16 right = uScreen::MX0 + uScreen::P1;
  rt::PStr<255> how;
  Bool fixed;
  const Bool taken = uVPAData::v.Addon.Teleport || (!uManager::MgrOn() && uVPAData::RmxGet(uVPAData::c.lock & uVPAData::LockLo, how, fixed));
  if (!taken) {
    uScreen::Clear(right - 72, 280, right - 1, 287);
  }
  if (!uScreen::c.showF) {
    uScreen::Clear(right, 264, uScreen::MX0 + uScreen::PChg - 1, 271);
  }
  if (p.funds < 0 || p.supplies < 0 || uVPAData::v.Addon.NUNS || p.owner != uVPAData::v.player) {
    return;
  }
  rt::PStr<20> s;
  rt::sassign(s, rt::cat(rt::lit("("), rt::sv(uStrF::NStr0((i64)p.funds + p.supplies)), rt::lit(")")));
  const i16 end = std::max<i16>(uScreen::P1, uScreen::PVal + (uStrF::NStr0(p.funds).len + 1 + s.len) * 8);
  const Bool room = end <= uScreen::P1 || (!uScreen::c.showF && end <= uScreen::PChg);
  if (!room && taken) {
    return;
  }
  uptcgraph::SetColor(uScreen::c.cPInfo);
  uptcgraph::OutTextXY(uScreen::MX0 + (room ? end : uScreen::P1) - s.len * 8, room ? 264 : 280, rt::PStr<255>(rt::sv(s)));
}

void WriteIncome(i16 id) {
  i32 l;
  uScreen::Clear(uScreen::MX0 + uScreen::PVal, 272, uScreen::MX0 + uScreen::P1 - 1, 279);
  l = uVPAData::PlanetIncome(uVPAData::v.lplan, id, true);
  if (l > 0) {
    uptcgraph::SetColor(uAuxF::IIF(rt::nn(uVPAData::v.lplan)->when == uVPAData::v.turn && rt::nn(uVPAData::v.lplan)->when == rt::nn(uVPAData::v.lplan)->when0, uScreen::c.cPInfo, uScreen::c.cOPInfo));
    uptcgraph::OutTextXY(uScreen::MX0, 272, rt::PStr<255>(rt::lit("Income   :")));
    if ((i64)l - uAuxF::IIF(uVPAData::v.Addon.NUNS, rt::nn(uVPAData::v.lplan)->factories, 0) >= uVPAData::c.MaxIncome) {
      uptcgraph::SetColor(uptcgraph::Yellow);
    }
    // 4.1.30
    uptcgraph::OutTextXY(uScreen::MX0 + uScreen::PVal, 272, rt::PStr<255>(rt::sv(uStrF::NStr0(l))));
  }
}

void WriteTaxes(i16 tax, i16 y) {
  uptcgraph::OutTextXY(uScreen::MX0, y, rt::PStr<255>(rt::lit(" Taxes   :")));
  uptcgraph::OutTextXY(uScreen::MX0 + uScreen::PVal, y, tax == 0 ? rt::PStr<255>(rt::lit("No")) : rt::PStr<255>(rt::cat(rt::sv(uStrF::NStr0(tax)), rt::lit("%"))));
}

void SetTaxes(Bool nat, i16& tax) {
  i16 x;
  i16 y;
  i16 tax0;
  i16 number;
  u16 ch;
  i16 l;
  rt::PStr<3> s;
  if ((uVPAData::v.lplan == nullptr || rt::nn(uVPAData::v.lplan)->when != uVPAData::c.today) || (nat && rt::nn(uVPAData::v.lplan)->Nrace == 0)) {
    return;
  }
  // MouseOff;
  uMouse::c.MouseDisabled = true;
  l = 0;
  if (nat && !uScreen::c.ShowMaxPop) {
    l = 8;
  }
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
  x = uScreen::MX0 + uScreen::PVal;
  y = uAuxF::IIF(nat, 160, 200);
  uScreen::Clear(x, y + l, uScreen::MX0 + uScreen::P1 - 1, y + 7 + l);
  tax0 = tax;
  number = uVPAData::c.lock & uVPAData::LockLo;
  do {
    uScreen::WriteHChange(nat);
    uScreen::WriteMaxPop(-1, 0, 0, 0);
    uScreen::Clear(x, y + l, uScreen::MX0 + uScreen::P1 - 1, y + 7 + l);
    uptcgraph::SetColor(uScreen::c.cPInfo);
    uVPA4::WriteTaxes(tax, y + l);
    uVPA4::WriteNext(number);
    do {
      uScreen::ArrowBlink(x + 36, y + l);
    } while (!uKeyboard::KeyPressed());
    ch = uKeyboard::ReadKey();
    switch (ch) {
    case 19200: {
      if (tax > 0) {
        if ((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0) {
          --tax;
        } else {
          tax = 0;
        }
        uVPA4::WriteIncome(number);
      }
      break;
    }
    case 19712: {
      if (tax < 100) {
        if ((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0) {
          ++tax;
        } else {
          tax = 100;
        }
        uVPA4::WriteIncome(number);
      }
      break;
    }
    case 29440: {
      if (tax >= 10) {
        tax -= 10;
        uVPA4::WriteIncome(number);
      }
      break;
    }
    case 29696: {
      if (tax <= 90) {
        tax += 10;
        uVPA4::WriteIncome(number);
      }
      break;
    }
    case 48 ... 57: {
      uScreen::c.GetStr1stKey = ch;
      rt::sassign(s, rt::sv(uScreen::GetStr(x, y + l, 3)));
      if (uScreen::v.GetStrKey == 13) {
        tax = uStrF::Value(rt::PStr<20>(rt::sv(s)));
        if (tax < 0) {
          tax = 0;
        }
        if (tax > 100) {
          tax = 100;
        }
        uVPA4::WriteIncome(number);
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
  // if ch=27 then tax:=tax0;
  if (tax != tax0) {
    uVPAData::ChangeData(uVPAData::Pl, uVPAData::c.lock & uVPAData::LockLo);
  }
  uScreen::Clear(x, y + l, uScreen::MX0 + uScreen::P1 - 1, y + 7 + l);
  uScreen::WriteHChange(nat);
  uptcgraph::SetColor(uScreen::c.cPInfo);                  // 1.0.49: was the colour of the blinking arrow, half of the time black
  uVPA4::WriteTaxes(tax, y + l);
  uptcgraph::SetColor(uptcgraph::White);
  if (nat) {
    uptcgraph::OutTextXY(uScreen::MX0 + 8, 160 + l, rt::PStr<255>(rt::lit("T")));
  } else {
    uptcgraph::OutTextXY(uScreen::MX0 + 24, 200 + l, rt::PStr<255>(rt::lit("x")));
  }
  uVPA4::WriteIncome(number);
  uMouse::c.MouseDisabled = false;
}

struct MouseGetTarget_F {
  u8 lcolor;
  u8 lstyle;
  Bool ctrl;
  u16 ch;
  u16 mEv0;
  Bool mdis0;
  i16 lock0;
  i16 glx0;
  i16 gly0;
  i16 lx0;
  i16 ly0;
  i16 x0;
  i16 y0;
  i16 x1;
  i16 y1;
  u16 ack;
  Bool MouseGetTarget_r;
  void DrawLine() {
    if (lcolor == 0) {
      return;
    }
    uScreen::MouseOff();
    uptcgraph::SetWriteMode(uptcgraph::XORPut);
    uptcgraph::SetColor(lcolor);
    uptcgraph::Line(x0, y0, x1, y1);
    uptcgraph::SetWriteMode(uptcgraph::NormalPut);
    uScreen::MouseOn();
  }
  void NewPoint() {
    DrawLine();
    uScreen::WriteCoord();
    x1 = uMouse::v.MouseX;
    y1 = uMouse::v.MouseY;
    DrawLine();
  }
  void LockObj() {
    i16 mx;
    i16 my;
    uScreen::v.lx = uScreen::v.mmx;
    uScreen::v.ly = uScreen::v.mmy;
    uVPAData::c.lock = uVPA4::NearestObject(uScreen::v.lx, uScreen::v.ly);
    uScreen::Abs2Scr(uScreen::v.lx, uScreen::v.ly, mx, my);
    uScreen::MoveMouseTo(mx, my);
  }
  Bool run() {
    ack = uAuxF::IIF(ctrl, 10, 13);
    lock0 = uVPAData::c.lock;
    uVPAData::c.lock = 0;
    lx0 = uScreen::v.lx;
    uScreen::v.lx = 0;
    ly0 = uScreen::v.ly;
    uScreen::v.ly = 0;
    glx0 = uScreen::c.glx;
    uScreen::c.glx = 0;
    gly0 = uScreen::c.gly;
    uScreen::c.gly = 0;
    mdis0 = uMouse::c.MouseDisabled;
    uMouse::c.MouseDisabled = uAuxF::No;
    uScreen::Abs2Scr(uScreen::v.mmx, uScreen::v.mmy, x0, y0);
    uptcgraph::SetLineStyle(lstyle, 0, uptcgraph::NormWidth);
    x1 = x0;
    y1 = y0;
    ch = 0;
    DrawLine();
    do {
      if (uKeyboard::KeyPressed()) {
        ch = uKeyboard::ReadKey();
        switch (ch) {
        // left
        case 19200: {
          if (uMouse::v.MouseX > 0) {
            uScreen::MoveMouseTo(uMouse::v.MouseX - uAuxF::Max(1, rt::idiv(uScreen::v.ratio2, uScreen::v.ratio1)), uMouse::v.MouseY);
          }
          break;
        }
        // right
        case 19712: {
          if (uMouse::v.MouseX < uScreen::SMX) {
            uScreen::MoveMouseTo(uMouse::v.MouseX + uAuxF::Max(1, rt::idiv(uScreen::v.ratio2, uScreen::v.ratio1)), uMouse::v.MouseY);
          }
          break;
        }
        // up
        case 18432: {
          if (uMouse::v.MouseY > 0) {
            uScreen::MoveMouseTo(uMouse::v.MouseX, uMouse::v.MouseY - uAuxF::Max(1, rt::idiv(uScreen::v.ratio2, uScreen::v.ratio1)));
          }
          break;
        }
        // down
        case 20480: {
          if (uMouse::v.MouseY < 479) {
            uScreen::MoveMouseTo(uMouse::v.MouseX, uMouse::v.MouseY + uAuxF::Max(1, rt::idiv(uScreen::v.ratio2, uScreen::v.ratio1)));
          }
          break;
        }
        // ~lt
        case 39680: {
          if (uMouse::v.MouseX > 9) {
            uScreen::MoveMouseTo(uMouse::v.MouseX - 10, uMouse::v.MouseY);
          }
          break;
        }
        // ~rt
        case 40192: {
          if (uMouse::v.MouseX < 470) {
            uScreen::MoveMouseTo(uMouse::v.MouseX + 10, uMouse::v.MouseY);
          }
          break;
        }
        // ~up
        case 38912: {
          if (uMouse::v.MouseY > 9) {
            uScreen::MoveMouseTo(uMouse::v.MouseX, uMouse::v.MouseY - 10);
          }
          break;
        }
        // ~dn
        case 40960: {
          if (uMouse::v.MouseY < 470) {
            uScreen::MoveMouseTo(uMouse::v.MouseX, uMouse::v.MouseY + 10);
          }
          break;
        }
        case 13: {
          LockObj();
          if (ctrl) {
            NewPoint();
          }
          break;
        }
        }
        NewPoint();
        if (ch != 13 && ch != ack) {
          uVPAData::c.lock = 0;
        }
      }
      if (uScreen::c.mEvent != 0) {
        mEv0 = uScreen::c.mEvent;
        uScreen::c.mEvent = 0;
        if (mEv0 == uMouse::EvMouseMove) {
          NewPoint();
          uVPAData::c.lock = 0;
        }
        if (mEv0 == uMouse::EvLtPress) {
          if (!ctrl || (uKeyboard::KbdFlags() & uKeyboard::KbdCtrl) != 0) {
            ch = ack;
          } else {
            LockObj();
            NewPoint();
          }
        }
        if (mEv0 == uMouse::EvRtPress) {
          ch = 27;
        }
        mEv0 = 0;
      }
    } while (!(ch == ack || ch == 27));
    DrawLine();
    uMouse::c.MouseDisabled = mdis0;
    uVPAData::c.lock = lock0;
    uScreen::v.lx = lx0;
    uScreen::v.ly = ly0;
    uScreen::c.glx = glx0;
    uScreen::c.gly = gly0;
    MouseGetTarget_r = ch == ack;
    return MouseGetTarget_r;
  }
};
Bool MouseGetTarget(u8 lcolor, u8 lstyle, Bool ctrl) {
  MouseGetTarget_F f_{lcolor, lstyle, ctrl};
  return f_.run();
}

struct NearestObject_F {
  i16& mx;
  i16& my;
  Bool shift;
  i16 i;
  i16 n;
  i32 nd;
  i32 dd;
  i16 nx;
  i16 ny;
  i16 lck;
  u16 NearestObject_r;
  void Check(i16 x, i16 y) {
    if (x == -1) {
      return;
    }
    dd = uVPAData::Distance2(mx, my, x, y);
    if (dd < nd) {
      nd = dd;
      nx = x;
      ny = y;
      n = i | lck;
    }
  }
  u16 run() {
    shift = (((uScreen::c.showM || uScreen::c.showI) || uScreen::c.showU) || uScreen::c.showA) && (uKeyboard::KbdFlags() & uKeyboard::KbdShft) != 0;
    n = 0;
    nd = 1000000000;
    {
      auto& w2 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      if (!shift) {
        lck = uVPAData::LockX;
        // 4.1.1: first, so that a star wins over the planet in its core
        if (uVPAData::v.Addon.NU && uNuGame::c.NuShowK) {
          for (rt::Up f1(i, 1, uNuGame::v.NuStN); f1.go; f1.next()) {
            if (uNuGame::v.NuSt[i].kind != uNuGame::stDebris) {
              // 4.1.10: debris disks further down, with Shift
              Check(uNuGame::v.NuSt[i].x, uNuGame::v.NuSt[i].y);
            } else {
              // 4.1.11: a click on the rim of a debris disk picks the disk, like a circle marker
              dd = rt::round_((double)rt::fabs_(rt::sqrt_(1.0f * (float)uVPAData::Distance2(mx, my, uNuGame::v.NuSt[i].x, uNuGame::v.NuSt[i].y)) - (float)uNuGame::v.NuSt[i].r1));
              dd = (i64)dd * dd;
              if (dd < nd) {
                nd = dd;
                nx = uNuGame::v.NuSt[i].x;
                ny = uNuGame::v.NuSt[i].y;
                n = i | uVPAData::LockX;
              }
            }
          }
        }
        lck = uVPAData::LockP;
        for (rt::Up f2(i, 1, uVPACC::NUM_PLANETS); f2.go; f2.next()) {
          Check(w2.xyplan[i][1], w2.xyplan[i][2]);
        }
        lck = uVPAData::LockS;
        if (uScreen::c.showS || uScreen::c.showE) {
          for (rt::Up f3(i, 1, uVPACC::NUM_SHIPS); f3.go; f3.next()) {
            {
              auto& w3 = (*rt::nn(w2.ship[i]));
              if (w2.ship[i] != nullptr && w3.when == uVPAData::v.turn && uVPAData::v.splan[i] == 0 && ((uScreen::c.showS && w3.owner == uVPAData::v.player) || (uScreen::c.showE && w3.owner != uVPAData::v.player))) {
                Check(w3.x, w3.y);
              }
            }
          }
        }
        if (uVPAData::c.distlock < 0) {
          lck = 0;
          i = uVPAData::c.distlock;
          Check(uVPA2::v.dlx, uVPA2::v.dly);
        }
      }
      lck = uVPAData::LockM;
      if (uScreen::c.showM) {
        for (rt::Up f4(i, 1, 500); f4.go; f4.next()) {
          {
            auto& w4 = (*rt::nn(w2.mines[i]));
            if (w2.mines[i] != nullptr) {
              Check(w4.x, w4.y);
            }
          }
        }
      }
      lck = uVPAData::LockI;
      if (uScreen::c.showI) {
        for (rt::Up f5(i, 1, 50); f5.go; f5.next()) {
          {
            auto& w5 = (*rt::nn(w2.ion[i]));
            if (w2.ion[i] != nullptr) {
              Check(w5.x, w5.y);
            }
          }
        }
      }
      lck = uVPAData::LockW;
      if (uScreen::c.showU) {
        for (rt::Up f6(i, 0, 199); f6.go; f6.next()) {
          {
            auto& w6 = (*rt::nn(w2.worm[i]));
            if (w2.worm[i] != nullptr) {
              Check(w6.x, w6.y);
            }
          }
        }
      }
      lck = uVPAData::LockU;
      if (uScreen::c.showU) {
        for (rt::Up f7(i, 1, 100); f7.go; f7.next()) {
          {
            auto& w7 = (*rt::nn(w2.ufo[i]));
            if (w2.ufo[i] != nullptr) {
              Check(w7.x, w7.y);
            }
          }
        }
      }
      if (uVPAData::v.Addon.NU && uNuGame::c.NuShowK && (uKeyboard::KbdFlags() & uKeyboard::KbdShft) != 0) {
        // 4.1.10
        for (rt::Up f8(i, 1, uNuGame::v.NuStN); f8.go; f8.next()) {
          if (uNuGame::v.NuSt[i].kind == uNuGame::stDebris) {
            dd = uVPAData::Distance2(mx, my, uNuGame::v.NuSt[i].x, uNuGame::v.NuSt[i].y);
            if (dd <= nd) {
              nd = dd;
              nx = uNuGame::v.NuSt[i].x;
              ny = uNuGame::v.NuSt[i].y;
              n = i | uVPAData::LockX;
            }
          }
        }
      }
      lck = uVPAData::LockA;
      if (uScreen::c.showA) {
        for (rt::Up f9(i, 1, w2.nmark); f9.go; f9.next()) {
          {
            auto& w8 = (*rt::nn(w2.mark))[i];
            if (w8.mtype != uVPAData::mrkNone && (!shift || w8.mtype == uVPAData::mrkRCircle)) {
              Check(w8.x, w8.y);
              if (rt::in(w8.mtype, {{uVPAData::mrkLine,uVPAData::mrkLine}, {uVPAData::mrkDLine,uVPAData::mrkDLine}})) {
                Check(w8.x + w8.dx, w8.y + w8.dy);
              }
            }
          }
        }
      }
    }
    NearestObject_r = n;
    if (n != 0) {
      mx = nx;
      my = ny;
    }
    return NearestObject_r;
  }
};
u16 NearestObject(i16& mx, i16& my) {
  NearestObject_F f_{mx, my};
  return f_.run();
}

// true = enable component
void Ini_Init_CMistakes() {
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Planets")), rt::PStr<20>(rt::lit("P-Bovis")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.bovis);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Planets")), rt::PStr<20>(rt::lit("P-Detect")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.detect);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Planets")), rt::PStr<20>(rt::lit("P-Unhappy70")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.unhappy70);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Planets")), rt::PStr<20>(rt::lit("P-LowNTax")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.lowntax);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Planets")), rt::PStr<20>(rt::lit("P-NoNTax")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.nontax);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Planets")), rt::PStr<20>(rt::lit("P-DA_Max")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.da_max);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Planets")), rt::PStr<20>(rt::lit("P-BldBase")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.base);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Planets")), rt::PStr<20>(rt::lit("P-OneClan")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.oneclan);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Planets")), rt::PStr<20>(rt::lit("P-Planetoid")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.planetoid);
  // 4.1.2
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Planets")), rt::PStr<20>(rt::lit("P-Sweep")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.psweep);
  // 4.1.67
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Base")), rt::PStr<20>(rt::lit("B-RMT_TMx")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.rmt_tmx);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Base")), rt::PStr<20>(rt::lit("B-No_Bld")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.build);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Base")), rt::PStr<20>(rt::lit("B-Teleport")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.teleport);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-btm0mc")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.btm0mc);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-Stellar")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.stellar);
  // 4.1.2
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-Radiation")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.radiation);
  // 4.1.14
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-Wormhole")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.wormhole);
  // 4.1.14
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-TowWarn")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.towwarn);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-InWarp")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.inwarp);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-TooSlow")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.tooslow);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-HypWarn")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.hypwarn);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-AHPWarn")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.ahpwarn);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-LowFuel")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.lowfuel);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-ChkChun")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.chkchun);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-ChkMines")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.chkmines);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-Clone")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.clone);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-Glorypop")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.pop);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-Glorytrg")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.trg);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-IonStorm")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.ion);
  // 4.1.67: was Setup and never asked
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-Seen")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.seen);
  // 4.1.67
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-HypWell")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.hypwell);
  // 4.1.67
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-Interd")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.interd);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("NU-Rules")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.nurules);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-OwnHit")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.ownhit);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-NukTow")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.nuktow);
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Ships")), rt::PStr<20>(rt::lit("S-CloakPE")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uVPA4::pv.CMistakes.cloakpe);
  // 4.1.67
  uIni::ini_add(uIni::ini_file_cmistakes, rt::PStr<20>(rt::lit("Setup")), rt::PStr<20>(rt::lit("Accurate Pill/RGA")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPA4::pv.CMistakes.accurate);
}

// Ini_Init_CMistakes
void Ini_Init_Addon() {
  uIni::ini_add(uIni::ini_file_addon, rt::PStr<20>(rt::lit("Addon")), rt::PStr<20>(rt::lit("Unity")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPAData::v.Addon.Unity);
  uIni::ini_add(uIni::ini_file_addon, rt::PStr<20>(rt::lit("Addon")), rt::PStr<20>(rt::lit("Starbase+")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPAData::v.Addon.SB_Plus);
  uIni::ini_add(uIni::ini_file_addon, rt::PStr<20>(rt::lit("Starbase+")), rt::PStr<20>(rt::lit("MaxMoney")), rt::PStr<20>(rt::lit("")), uIni::ini_size_int, &uVPAData::v.Addon.SB_PlusMM);
  uIni::ini_add(uIni::ini_file_addon, rt::PStr<20>(rt::lit("Addon")), rt::PStr<20>(rt::lit("Teleport")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPAData::v.Addon.Teleport);
  // No Orbiter Addon for VPAMM
  uIni::ini_add(uIni::ini_file_addon, rt::PStr<20>(rt::lit("Addon")), rt::PStr<20>(rt::lit("Orbiter")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPAData::v.Addon.Orbiter);
  uIni::ini_add(uIni::ini_file_addon, rt::PStr<20>(rt::lit("Host")), rt::PStr<20>(rt::lit("NU")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPAData::v.Addon.NU);
  // VPA reacts to special NU-Options of vgaplanets.nu - host
  uIni::ini_add(uIni::ini_file_addon, rt::PStr<20>(rt::lit("Host")), rt::PStr<20>(rt::lit("NU-UnlimitedFuel")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPAData::v.Addon.NUUF);
  // VPA reacts to NU-Option unlimited fuel -> Fuel is max.
  uIni::ini_add(uIni::ini_file_addon, rt::PStr<20>(rt::lit("Host")), rt::PStr<20>(rt::lit("NU-UnlimitedAmmo")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPAData::v.Addon.NUUA);
  // VPA reacts to NU-Option unlimited Ammo -> Amo is max.
  uIni::ini_add(uIni::ini_file_addon, rt::PStr<20>(rt::lit("Host")), rt::PStr<20>(rt::lit("NU-NoSupplies")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPAData::v.Addon.NUNS);
  // VPA reacts to special NU-Option no supplies -> buy with Ca$h
  uIni::ini_add(uIni::ini_file_addon, rt::PStr<20>(rt::lit("Host")), rt::PStr<20>(rt::lit("NU-DirectTransferAmmo")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPAData::v.Addon.NUDTA);
  uIni::ini_add(uIni::ini_file_addon, rt::PStr<20>(rt::lit("Host")), rt::PStr<20>(rt::lit("NU-DirectTransferMC")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPAData::v.Addon.NUDTMC);
  // VPA reacts to special NU-Option direct transfer http://planets.nu/post/important-rule-change-for-standard-1
  uIni::ini_add(uIni::ini_file_addon, rt::PStr<20>(rt::lit("Host")), rt::PStr<20>(rt::lit("NU-NuIonStorms")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPAData::v.Addon.NUION);
}

// Ini_Init_Addon
void MyMax() {
  constexpr int maxline = 20;
  constexpr int maxids = 200;
  i16 i;
  i16 j;
  i16 l;
  i16 lo;
  i16 los;
  i16 lop;
  i16 dplan;
  i16 pn;
  i16 nh;
  i16 mline;
  i16 tow;
  i16 grav;
  i16 use;
  i16 eta;
  i16 xx;
  i16 yy;
  i16 nx;
  i16 ny;
  i16 fc;
  i16 fa;
  i16 Rt;
  i16 Rd;
  i16 Rm;
  i16 Rcash;
  i16 cln;
  i16 wk;
  rt::PStr<255> nufof;
  i32 gr2;
  i32 lWayX;
  i32 lWayY;
  i32 tm;
  i32 rmt;
  uVPAData::PRec* p;
  uVPAData::PRec* p2;
  uVPAData::BRec* b;
  uVPAData::SRec* s;
  uVPAData::SRec* tows;
  uVPAData::SRec* chs;
  i32 income;
  double dist;
  double dist2;
  uVPAData::TIonDrag idr;
  rt::PStr<255> itx;
  i16 itc;
  rt::Arr<i16,1,202> ids;
  Char clnerror;
  rt::PStr<20> str;
  u8 c_;
  uScreen::NewMenu();
  uVPAData::UnLockReservedMemory(uScreen::MenuSize(10, 10, 120, maxline, uAuxF::Yes));
  mline = 1;
  gr2 = uVPAData::c.GravityRange * uVPAData::c.GravityRange;
  uptcgraph::SetColor(uptcgraph::White);
  if (uVPAData::v.lship != nullptr) {
    // show ships first
    los = 1;
    lop = 2;
  } else {
    // show planets first
    lop = 1;
    los = 2;
  }
  uScreen::AddMenuItem(rt::PStr<50>(rt::lit("used Addons:")), uptcgraph::Green, uAuxF::No);
  ids[mline] = -1;
  ++mline;
  if (uVPAData::v.Addon.Unity) {
    uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Unity")), uptcgraph::Green, uAuxF::No);
  } else {
    uScreen::AddMenuItem(rt::PStr<50>(rt::lit("No Unity")), uptcgraph::Red, uAuxF::No);
  }
  ids[mline] = -2;
  ++mline;
  if (uVPAData::v.Addon.SB_Plus) {
    uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Starbase+")), uptcgraph::Green, uAuxF::No);
  } else {
    uScreen::AddMenuItem(rt::PStr<50>(rt::lit("No Starbase+")), uptcgraph::Red, uAuxF::No);
  }
  ids[mline] = -2;
  ++mline;
  if (uVPAData::v.Addon.Teleport) {
    uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Teleport")), uptcgraph::Green, uAuxF::No);
  } else {
    uScreen::AddMenuItem(rt::PStr<50>(rt::lit("No Teleport")), uptcgraph::Red, uAuxF::No);
  }
  ids[mline] = -2;
  ++mline;
  if (uVPAData::v.Addon.Orbiter) {
    uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Orbiter")), uptcgraph::Green, uAuxF::No);
  } else {
    uScreen::AddMenuItem(rt::PStr<50>(rt::lit("No Orbiter")), uptcgraph::Red, uAuxF::No);
  }
  ids[mline] = -2;
  ++mline;
  if (uVPAData::v.Addon.NU && uNuGame::v.NuInfo) {
    // 4.1.20: Fight or Fail
    i = uNuGame::NuFofInfo(rt::nn(uVPAData::v.TTurn)->turn, rt::nn(uVPAData::v.TTurn)->score[uVPAData::v.player][1], nufof);
    if (i >= 2) {
      uScreen::AddMenuItem(rt::PStr<50>(rt::sv(rt::copy(rt::sv(nufof), 1, rt::pos(rt::lit(":"), rt::sv(nufof)) - 1))), uAuxF::IIF(i == 3, uptcgraph::Red, uptcgraph::Yellow), uAuxF::No);
      ids[mline] = -2;
      ++mline;
      if (i == 3) {
        uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("you "), rt::sv(uStrF::NStr(rt::nn(uVPAData::v.TTurn)->score[uVPAData::v.player][1])), rt::lit(": FAIL"))), uptcgraph::Red, uAuxF::No);
      } else {
        uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("you "), rt::sv(uStrF::NStr(rt::nn(uVPAData::v.TTurn)->score[uVPAData::v.player][1])), rt::lit(": limit"))), uptcgraph::Yellow, uAuxF::No);
      }
      ids[mline] = -2;
      ++mline;
    }
  }
  uScreen::AddMenuItem(rt::PStr<50>(rt::lit("--------------")), uptcgraph::Green, uAuxF::No);
  ids[mline] = -1;
  ++mline;
  for (rt::Up f10(lo, 1, 2); f10.go; f10.next()) {
    if (lo == lop) {
      rmt = 0;
      for (rt::Up f11(l, uVPAData::PlanetID(uVPAData::v.lplan) + 1, uVPAData::PlanetID(uVPAData::v.lplan) + uVPACC::NUM_PLANETS); f11.go; f11.next()) {
        if (l > uVPACC::NUM_PLANETS) {
          i = l - uVPACC::NUM_PLANETS;
        } else {
          i = l;
        }
        if (mline >= maxids) {
          break;
        }
        p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[i];
        if (p != nullptr && rt::nn(p)->owner == uVPAData::v.player && rt::nn(p)->when == uVPAData::c.today) {
          {
            auto& w9 = (*rt::nn(p));
            if (!uVPA4::pv.CMistakes.rmt_tmx && uVPAData::v.Addon.SB_Plus) {
              if (uVPAData::FCEq(w9.fcode, rt::lit("RMT"))) {
                // Starbase+ moneytransfer by Quapla
                // Parameters: RMT Receive all money Lowest ID
                // TM[1-5] Sendmoney *1000 (lower than setting)
                // Base must have 20+ Techlevels
                b = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[i];
                if (b == nullptr) {
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("RMT-NoBase"), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                  ids[mline] = i;
                  ++mline;
                } else if (rt::nn(b)->El + rt::nn(b)->Hl + rt::nn(b)->Wl + rt::nn(b)->Tl < 20) {
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("RMT-LowTec"), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                  ids[mline] = i;
                  ++mline;
                } else if (rmt > 0) {
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("RMT-Skipd "), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                  ids[mline] = i;
                  ++mline;
                } else {
                  // Correct RMT Parameters
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("RMT-GET$  "), rt::sv(uStrF::NStr(i)))), uptcgraph::Green, uAuxF::No);
                  ids[mline] = i;
                  ++mline;
                  for (rt::Up f12(j, 1, uVPACC::NUM_PLANETS); f12.go; f12.next()) {
                    b = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[j];
                    if (b != nullptr && rt::nn(b)->owner == uVPAData::v.player && rt::nn(b)->El + rt::nn(b)->Hl + rt::nn(b)->Wl + rt::nn(b)->Tl >= 20) {
                      p2 = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[j];
                      if ((((uVPAData::FCEq(rt::nn(p2)->fcode, rt::lit("TM1")) || uVPAData::FCEq(rt::nn(p2)->fcode, rt::lit("TM2"))) || uVPAData::FCEq(rt::nn(p2)->fcode, rt::lit("TM3"))) || uVPAData::FCEq(rt::nn(p2)->fcode, rt::lit("TM4"))) || uVPAData::FCEq(rt::nn(p2)->fcode, rt::lit("TM5"))) {
                        use = uAuxF::MinL((rt::nn(p2)->fcode[3] - 48) * 1000, rt::nn(p2)->funds);
                        // x*1000 or funds on planet
                        if (use > uVPAData::v.Addon.SB_PlusMM) {
                          use = 0;
                        }
                        // more than allowed -> 0
                        rmt = (i64)rmt + use;
                      }
                    }
                  }
                  if (rmt == 0) {
                    uScreen::AddMenuItem(rt::PStr<50>(rt::lit("->NoTransfer")), uptcgraph::Red, uAuxF::No);
                    ids[mline] = i;
                    ++mline;
                  } else {
                    uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("->Got "), rt::sv(uStrF::NStr(rmt)), rt::lit("$"))), uptcgraph::Green, uAuxF::No);
                    ids[mline] = i;
                    ++mline;
                  }
                }
              }
              if ((((uVPAData::FCEq(w9.fcode, rt::lit("TM1")) || uVPAData::FCEq(w9.fcode, rt::lit("TM2"))) || uVPAData::FCEq(w9.fcode, rt::lit("TM3"))) || uVPAData::FCEq(w9.fcode, rt::lit("TM4"))) || uVPAData::FCEq(w9.fcode, rt::lit("TM5"))) {
                b = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[i];
                if (b == nullptr) {
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("TM-NoBase: "), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                  ids[mline] = i;
                  ++mline;
                } else if (rt::nn(b)->El + rt::nn(b)->Hl + rt::nn(b)->Wl + rt::nn(b)->Tl < 20) {
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("TM-LowTec: "), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                  ids[mline] = i;
                  ++mline;
                } else {
                  // Correct RMT Parameters
                  use = 0;
                  for (rt::Up f13(j, 1, uVPACC::NUM_PLANETS); f13.go; f13.next()) {
                    b = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[j];
                    if (b != nullptr && rt::nn(b)->owner == uVPAData::v.player && rt::nn(b)->El + rt::nn(b)->Hl + rt::nn(b)->Wl + rt::nn(b)->Tl >= 20 && uVPAData::FCEq(rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[j])->fcode, rt::lit("RMT"))) {
                      use = uAuxF::MinL((w9.fcode[3] - 48) * 1000, w9.funds);
                      // x*1000 or funds on planet
                      if (use > uVPAData::v.Addon.SB_PlusMM) {
                        use = -1;
                      }
                      // more than allowed
                      break;
                    }
                  }
                  if (use > 0) {
                    uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("TM- "), rt::sv(uStrF::NStr(use)), rt::lit("$:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Green, uAuxF::No);
                  } else if (use == -1) {
                    uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("TM- Max MM:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                  } else {
                    uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("TM- No_RMT:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                  }
                  ids[mline] = i;
                  ++mline;
                }
              }
            }
            if (!uVPA4::pv.CMistakes.da_max && w9.owner == 6 && uVPAData::v.Addon.Unity && uVPAData::FCPre(w9.fcode, 'D', 'A') && rt::in(w9.fcode[3], {{'1','1'}, {'2','2'}, {'3','3'}, {'4','4'}, {'5','5'}, {'6','6'}, {'7','7'}, {'8','8'}, {'9','9'}})) {
              // Add-On Unity -> Planet-Code DA? -> 100*? Borg Clans will be disassempled into 50% Supplys Quapla
              if ((w9.fcode[3] - 48) * 100 > w9.colonists) {
                // all Clans disassembled
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("P-DA_MAX:  "), rt::sv(uStrF::NStr(i)))), uptcgraph::LightRed, uAuxF::No);
                ids[mline] = i;
                ++mline;
              }
            }
            if (!uVPA4::pv.CMistakes.nurules) {              // 1.0.22
              std::vector<uNuRules::Warn> l;
              uNuRules::PlanetWarn(i, l);
              for (const auto& q : l) {
                if (mline >= maxids) {
                  break;
                }
                uScreen::AddMenuItem(rt::PStr<50>(rt::sv(q.text)), q.color, uAuxF::No);
                ids[mline] = q.id;
                ++mline;
              }
            }
            if (!uVPA4::pv.CMistakes.teleport && uVPAData::v.Addon.Teleport) {
              str.len = 0;
              j = uVPA4::GetTeleportDataTX(i, c_, use);
              if (j < 0) {
                rt::sassign(str, rt::lit("B-No RX"));
              } else {
                j = uVPA4::GetTeleportDataRX(i, c_, use);
                if (j < 0) {
                  rt::sassign(str, rt::lit("B-No TX"));
                }
              }
              if (!rt::empty(str)) {
                c_ = uptcgraph::Red;
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::sv(str), rt::chs(w9.fcode[3]), rt::lit(" :"), rt::sv(uStrF::NStr(i)))), c_, uAuxF::No);
                ids[mline] = i;
                ++mline;
              }
            }
            if (!uVPA4::pv.CMistakes.bovis && w9.Nrace == 2 && w9.colonists < w9.natives / 100) {
              uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("P-Bovis:  "), rt::sv(uStrF::NStr(i)))), uptcgraph::Green, uAuxF::No);
              ids[mline] = i;
              ++mline;
            }
            if (uVPAData::v.Addon.NU && !uVPA4::pv.CMistakes.psweep && w9.defense < 16 && w9.colonists > 0 && (w9.factories > 15 || w9.mines > 20) && uNuGame::NuNebulaIntensity(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][1], rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][2]) == 0 && uVPAData::EnemySees(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][1], rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][2], 200) > 0) {
              uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("P-Sweep:  "), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
              ids[mline] = i;
              ++mline;
            } else if (!uVPA4::pv.CMistakes.detect && w9.defense < 15 && w9.colonists >= 15 && (w9.mines >= 20 || w9.factories >= 15)) {
              uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("P-Detect: "), rt::sv(uStrF::NStr(i)))), uptcgraph::Yellow, uAuxF::No);
              ids[mline] = i;
              ++mline;
            }
            nh = w9.Nstat + uVPAData::NHappyChange(i, uVPA4::pv.CMistakes.accurate);
            // Quapla Speed break!
            if (!uVPA4::pv.CMistakes.unhappy70 && nh < 70 && w9.Ntax > 0) {
              uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("P-Unhappy:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Yellow, uAuxF::No);
              ids[mline] = i;
              ++mline;
            }
            income = uVPAData::PlanetIncome(p, i, uVPA4::pv.CMistakes.accurate);
            // Quapla Speed break!
            if (!uVPA4::pv.CMistakes.oneclan || w9.colonists > 1) {
              // TRUE calculation only done for more than one clan
              if (w9.owner == uVPAData::v.player && w9.when == uVPAData::v.turn && w9.Nrace != 5 && income < w9.colonists && income < uVPAData::c.MaxIncome && w9.natives > 0) {
                if (nh >= 100 - uVPAData::HissHChange(i)) {
                  if (!uVPA4::pv.CMistakes.nontax) {
                    uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("P-NoNTax :"), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                    ids[mline] = i;
                    ++mline;
                  }
                } else {
                  if (!uVPA4::pv.CMistakes.lowntax) {
                    uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("P-LowNTax:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Yellow, uAuxF::No);
                    ids[mline] = i;
                    ++mline;
                  }
                }
              }
            }
            if (uVPAData::NuPlanetoid(i) && !uVPA4::pv.CMistakes.planetoid && w9.owner == uVPAData::v.player && w9.when == uVPAData::v.turn) {
              // 4.1.1: more clans than a planetoid supports
              if (w9.colonists > uVPAData::NuPlanetoidMaxClans(i)) {
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("P-Planetoid:"), rt::sv(uStrF::NStr(i)))), uAuxF::IIF(w9.supplies > 0, uptcgraph::Yellow, uptcgraph::Red), uAuxF::No);
                ids[mline] = i;
                ++mline;
              }
            }
            if (!uVPA4::pv.CMistakes.base && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[i] == nullptr && w9.build == 0) {
              if (uVPAData::PlanetCanBuildBase(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[i])) {
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("P-BldBase:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Green, uAuxF::No);
                ids[mline] = i;
                ++mline;
              } else if (uVPAData::PlanetMayBuildBase(i)) {
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("P-BldBase:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Yellow, uAuxF::No);
                ids[mline] = i;
                ++mline;
              }
            }
            if (uVPAData::v.Addon.NU) {
              j = uVPAData::PDSearch(i);
              // get P
              if (j != 0) {
                // has data
                // has more structures and can unbuild structures
                if (((rt::nn(p)->mines > uVPAData::MaxPlanetStruct(p, 200) && rt::nn(p)->mines > (*rt::nn(uVPAData::c.PDis))[j].mines) || (rt::nn(p)->factories > uVPAData::MaxPlanetStruct(p, 100) && rt::nn(p)->factories > (*rt::nn(uVPAData::c.PDis))[j].factories)) || (rt::nn(p)->defense > uVPAData::MaxPlanetStruct(p, 50) && rt::nn(p)->defense > (*rt::nn(uVPAData::c.PDis))[j].defense)) {
                  // Quapla automatic change here
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("NU-Struct:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                  ids[mline] = i + 2000;
                  ++mline;
                }
              }
            }
            if (!uVPA4::pv.CMistakes.build && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[i] != nullptr) {
              {
                auto& w10 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[i]));
                if (w10.cHl == 0 && w10.cEl == 0 && w10.cWl == 0 && w10.cWn == 0 && w10.cTl == 0 && w10.cTn == 0 && w10.cBn == 0) {
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("B-No_Bld: "), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                  ids[mline] = i + 2000;
                  ++mline;
                }
              }
            }
          }
        }
      }
    }
    if (lo == los) {
      cln = 0;
      // No Clone yet
      for (rt::Up f14(l, uVPAData::ShipID(uVPAData::v.lship) + 1, uVPAData::ShipID(uVPAData::v.lship) + uVPACC::NUM_SHIPS); f14.go; f14.next()) {
        if (l > uVPACC::NUM_SHIPS) {
          i = l - uVPACC::NUM_SHIPS;
        } else {
          i = l;
        }
        if (mline > 100) {
          break;
        }
        s = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
        if (s != nullptr) {
          {
            auto& w11 = (*rt::nn(s));
            // Check Ship in IonStorm  - (not CMistakes.ion)
            if (w11.owner == uVPAData::v.player) {
              // AddMenuItem(Nstr(i),White,No);
              // ids[mline]:=1000+i;
              // inc(mline);
              // 4.1.27: ion storm drag next turn - red: not aimed against it (Alt-I),
              // yellow: aimed; red also for ships that fly into a storm
              if (uVPA4::pv.CMistakes.ion) {
                idr.volt = 0;
              } else {
                // V1.0.2: planets.nu, the storm uncovers a cloaked ship
                if (i16 q = uVPAData::IonDecloak(i, idr)) {
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(q == 1 ? rt::lit("S-Decloak:") : rt::lit("S-IntoIon:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                  ids[mline] = 1000 + i;
                  ++mline;
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("  Voltage:"), rt::sv(uStrF::NStr(idr.volt)))), uptcgraph::Red, uAuxF::No);
                  ids[mline] = 1000 + i;
                  ++mline;
                }
                // 4.1.67: switch S-IonStorm
                if (!uNuRules::IonSafe(i) && uVPAData::IonDragAt(w11.x, w11.y, 1, idr)) {
                  if (uNuRules::IonAimed(i, idr) && idr.volt < 400) {
                    uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-DragFix:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Yellow, uAuxF::No);
                    ids[mline] = 1000 + i;
                    ++mline;
                    i16 tn = 0;
                    const i16 tr = uNuRules::IonAimTrouble(i, tn);
                    if (tr == 1) {
                      uScreen::AddMenuItem(rt::PStr<50>(rt::lit("  no warp")), uptcgraph::Red, uAuxF::No);
                    } else if (tr == 2) {
                      uScreen::AddMenuItem(rt::PStr<50>(rt::lit("  no fuel")), uptcgraph::Red, uAuxF::No);
                    } else if (tr == 3) {
                      uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("  turns:"), rt::sv(uStrF::NStr(tn)))), uptcgraph::Red, uAuxF::No);
                    } else {
                      uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("  aimed "), rt::sv(uStrF::NStr(idr.prob)), rt::lit("%"))), uptcgraph::Yellow, uAuxF::No);
                    }
                  } else {
                    if (idr.volt >= 400) {
                      uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-DANGER :"), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                    } else {
                      uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-Drag   :"), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                    }
                    ids[mline] = 1000 + i;
                    ++mline;
                    uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("  x:"), rt::sv(uStrF::NStr(idr.dx)), rt::lit("  y:"), rt::sv(uStrF::NStr(idr.dy)))), uptcgraph::Red, uAuxF::No);
                  }
                  ids[mline] = 1000 + i;
                  ++mline;
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("  Voltage:"), rt::sv(uStrF::NStr(idr.volt)))), uAuxF::IIF(idr.volt >= 200, uptcgraph::Red, uptcgraph::Yellow), uAuxF::No);
                  ids[mline] = 1000 + i;
                  ++mline;
                } else if (idr.volt > 0 && uVPAData::IonDecloak(i, idr) != 1) {
                  uVPAData::IonDragAt(w11.x, w11.y, 1, idr);
                  if (i16 mv = 0; uNuRules::MayDrag(i, w11.x, w11.y, mv)) {              // 1.0.25
                    uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-MayDrag:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Yellow, uAuxF::No);
                  } else {
                    uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-Ionstrm:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Green, uAuxF::No);
                  }
                  ids[mline] = 1000 + i;
                  ++mline;
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("  Voltage:"), rt::sv(uStrF::NStr(idr.volt)))), uptcgraph::Green, uAuxF::No);
                  ids[mline] = 1000 + i;
                  ++mline;
                } else if (!uVPA4::pv.CMistakes.ion && w11.warp > 0 && (w11.wx != 0 || w11.wy != 0) && rt::abs32(w11.wx) < 5000 && rt::abs32(w11.wy) < 5000 && uVPAData::IonDragAt(w11.x + w11.wx, w11.y + w11.wy, 2, idr)) {
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-IonIn  :"), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                  ids[mline] = 1000 + i;
                  ++mline;
                }
              }
              if (!uVPA4::pv.CMistakes.nurules) {            // 1.0.22
                std::vector<uNuRules::Warn> l;
                uNuRules::HintOff = (pv.CMistakes.ownhit ? 1 : 0) | (pv.CMistakes.nuktow ? 2 : 0) | (pv.CMistakes.cloakpe ? 4 : 0);
                uNuRules::ShipWarn(i, l);
                uNuRules::HintOff = 0;
                for (const auto& q : l) {
                  if (mline >= maxids) {
                    break;
                  }
                  uScreen::AddMenuItem(rt::PStr<50>(rt::sv(q.text)), q.color, uAuxF::No);
                  ids[mline] = q.id;
                  ++mline;
                }
              }
              if (!uVPA4::pv.CMistakes.hypwell && uVPAData::NuHypWellMiss(i) > 0) {
                // 4.1.46: HYP 3 ly beside a planet
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-HypWell:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                ids[mline] = 1000 + i;
                ++mline;
              }
              if (uVPAData::v.Addon.NU && !uVPA4::pv.CMistakes.seen && uVPAData::EnemySeesShip(i) != 0) {
                // 4.1.42: the enemy sees it; 4.1.43 cloak, nebula
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-Seen   :"), rt::sv(uStrF::NStr(i)))), uptcgraph::Yellow, uAuxF::No);
                ids[mline] = 1000 + i;
                ++mline;
              }
              if (!uVPA4::pv.CMistakes.interd && uVPAData::InterdictInfo(i, itx, itc) && itc != uptcgraph::LightGreen) {
                // 4.1.29
                if (rt::cmp(rt::sv(rt::copy(rt::sv(itx), 1, 3)), rt::lit("FIE")) == 0) {
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-IntrOff:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                } else if (rt::cmp(rt::sv(rt::copy(rt::sv(itx), 1, 3)), rt::lit("TOW")) == 0) {
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-TowBlk :"), rt::sv(uStrF::NStr(i)))), uAuxF::IIF(itc == uptcgraph::Yellow, uptcgraph::Yellow, uptcgraph::Red), uAuxF::No);
                } else {
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-Interd :"), rt::sv(uStrF::NStr(i)))), uAuxF::IIF(itc == uptcgraph::Yellow, uptcgraph::Yellow, uptcgraph::Red), uAuxF::No);
                }
                ids[mline] = 1000 + i;
                ++mline;
              }
            }
            // Check Chunneling 24.2.2011 by Quapla
            // 1. Checks if own ships can chunnel
            // 2. If yes, do they have a numeric FC? -> Write "Try Chunnel"
            // 3. "Chunnel from" Conditions not true -> Write "No Chunnel From"
            // 4. "Chunnel to" conditions not true   -> Write "No Chunnel to"
            if (!uVPA4::pv.CMistakes.chkchun && w11.owner == uVPAData::v.player && uVPAData::IsShipFunc3((*rt::nn(s)), uHullfunc::SPC_Chunneling, -1, -1)) {
              rt::val(rt::sv(w11.fcode), fc, fa);
              if (fa == 0 && fc > 0 && fc <= 999) {
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-Chunnel:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Green, uAuxF::No);
                ids[mline] = 1000 + i;
                ++mline;
                if (!((uNuRules::ChunnelStable(w11, w11.x, w11.y) || (w11.warp == 0 && uVPAData::UnderTow(i) == 0)) && w11.fuel >= uVPAData::ChunnelMinFuel() && w11.damage < uVPAData::c.DamageLevelForChunnelFail)) {
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("->NoStart:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                  ids[mline] = 1000 + i;
                  ++mline;
                }
                chs = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[fc];
                if (!(chs != nullptr && rt::nn(chs)->warp == 0 && rt::nn(chs)->fuel > 0 && uVPAData::ChunnelOwnerOK(w11.owner, rt::nn(chs)->owner) && ((!uVPAData::v.Addon.NU && rt::nn(chs)->damage < uVPAData::c.DamageLevelForChunnelFail) || (uVPAData::v.Addon.NU && w11.damage < uVPAData::c.DamageLevelForChunnelFail)) && uVPAData::IsShipFunc3((*rt::nn(chs)), uHullfunc::SPC_Chunneling, -1, -1) && uVPAData::UnderTow(fc) == 0)) {
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("->No End: "), rt::sv(uStrF::NStr(fc)))), uptcgraph::Red, uAuxF::No);
                  ids[mline] = 1000 + fc;
                  ++mline;
                } else if (!uVPAData::ChunnelDistOK(uVPAData::Distance2(rt::nn(s)->x, rt::nn(s)->y, rt::nn(chs)->x, rt::nn(chs)->y), s)) {
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("->LowDist:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                  ids[mline] = 1000 + i;
                  ++mline;
                }
              }
            }
            // End check chunneluing
            if (!uVPA4::pv.CMistakes.btm0mc && w11.owner == uVPAData::v.player && uVPAData::FCEq(w11.fcode, rt::lit("btm")) && w11.credits == 0) {
              uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-btm0MC: "), rt::sv(uStrF::NStr(i)))), uptcgraph::Yellow, uAuxF::No);
              ids[mline] = 1000 + i;
              ++mline;
            }
            tow = uVPAData::UnderTow(i);
            if (tow > 0) {
              tows = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[tow];
            } else {
              tows = nullptr;
            }
            if (!uVPA4::pv.CMistakes.towwarn && rt::nn(s)->owner == uVPAData::v.player && tow > 0 && w11.warp > 0) {
              uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-TowWarn:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Yellow, uAuxF::No);
              ids[mline] = 1000 + i;
              ++mline;
            }
            // Do not know for what this is/was good....
            // p:=NIL;
            // if (tows=NIL) then tows:=s;
            // nx:=tows^.x+tows^.wx;
            // ny:=tows^.y+tows^.wy;
            // for j:=NUM_PLANETS downto 1 do begin
            // xx:=TTurn^.data^.xyplan[j,1];
            // yy:=TTurn^.data^.xyplan[j,2];
            // gr2:=GravityRange*GravityRange;
            // if (RoundWells and (Distance2(nx,nx,xx,yy)<=gr2)) or
            // ((not RoundWells) and (Abs(nx-xx)<=GravityRange) and
            // (Abs(ny-yy)<=GravityRange)) then begin
            // p:=TTurn^.data^.planet[j];
            // break;
            // end;
            // end;
            pn = uVPAData::PSearchXY(w11.x, w11.y);
            lWayX = rt::abs32(w11.wx);
            lWayY = rt::abs32(w11.wy);
            if (!uVPA4::pv.CMistakes.inwarp && rt::nn(s)->owner == uVPAData::v.player && pn != 0 && !uVPAData::NuPlanetoid(pn) && w11.warp > 1 && (w11.wx != 0 || w11.wy != 0) && tow == 0) {
              if ((uVPAData::c.RoundWells && (i64)rt::sqr32(lWayX) + rt::sqr32(lWayY) <= gr2) || (!uVPAData::c.RoundWells && lWayX <= uVPAData::c.GravityRange && lWayY <= uVPAData::c.GravityRange)) {
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-InWarp :"), rt::sv(uStrF::NStr(i)))), uptcgraph::Yellow, uAuxF::No);
                ids[mline] = 1000 + i;
                ++mline;
              }
            }
            dist = (double)uVPAData::Distance(0, 0, w11.wx, w11.wy);
            if (uVPAData::IsShipFunc((*rt::nn(s)), uVPAData::hfGravitonic)) {
              grav = 2;
            } else {
              grav = 1;
            }
            if (!uVPA4::pv.CMistakes.tooslow && rt::nn(s)->owner == uVPAData::v.player && w11.warp > 0 && dist < (double)(81 * grav + 1) && dist > (double)((i64)(w11.warp * w11.warp) * grav) && tow == 0) {
              uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-TooSlow:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Yellow, uAuxF::No);
              ids[mline] = 1000 + i;
              ++mline;
            }
            if (!uVPA4::pv.CMistakes.hypwarn && uVPAData::IsShipFunc((*rt::nn(s)), uVPAData::hfHyperDrive)) {
              if (dist >= 340.0 && dist <= 360.0 && (w11.fuel < 50 || !uVPAData::FCEq(w11.fcode, rt::lit("HYP")))) {
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-HYPFuel:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Yellow, uAuxF::No);
                ids[mline] = 1000 + i;
                ++mline;
              } else if ((dist < 340.0 || dist > 360.0) && w11.fuel > 50 && uVPAData::FCEq(w11.fcode, rt::lit("HYP"))) {
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-HYPDist:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Yellow, uAuxF::No);
                ids[mline] = 1000 + i;
                ++mline;
              }
            }
            if (!uVPA4::pv.CMistakes.ahpwarn && uVPAData::IsShipFunc((*rt::nn(s)), uVPAData::hfHyperDrive) && uVPAData::v.Addon.Unity) {
              if (dist >= 690.0 && dist <= 710.0 && (w11.fuel < 60 || !uVPAData::FCEq(w11.fcode, rt::lit("AHP")))) {
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-AHPFuel:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Yellow, uAuxF::No);
                ids[mline] = 1000 + i;
                ++mline;
              } else if ((dist < 690.0 || dist > 710.0) && w11.fuel > 60 && uVPAData::FCEq(w11.fcode, rt::lit("AHP"))) {
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-AHPDist:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Yellow, uAuxF::No);
                ids[mline] = 1000 + i;
                ++mline;
              }
            }
            if (uVPAData::v.Addon.NU && !uVPA4::pv.CMistakes.stellar && w11.owner == uVPAData::v.player) {
              // 4.1.1: course ends in a star, black hole or debris disk
              if (uVPA2::StellarFatal(s)) {
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-Stellar:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                ids[mline] = 1000 + i;
                ++mline;
              } else if (uVPA2::StellarNoMines(s)) {
                // 4.1.14: mines laid where none can lie
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-NoMines:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Yellow, uAuxF::No);
                ids[mline] = 1000 + i;
                ++mline;
              }
            }
            if (uVPAData::v.Addon.NU && !uVPA4::pv.CMistakes.radiation && w11.owner == uVPAData::v.player) {
              // 4.1.14: red = the whole crew dies (ghost ship)
              if (!uVPA2::StellarFatal(s) && uVPA2::StellarRadiation(s) > 0) {
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-Rad:"), rt::sv(uStrF::NStr(i)))), uAuxF::IIF(w11.crew > 0 && uVPA2::StellarRadiation(s) >= w11.crew, uptcgraph::Red, uptcgraph::Yellow), uAuxF::No);
                ids[mline] = 1000 + i;
                ++mline;
              }
            }
            if (uVPAData::v.Addon.NU && !uVPA4::pv.CMistakes.wormhole && w11.owner == uVPAData::v.player) {
              // 4.1.14: Enter Wormhole without an entry, or an unstable one
              // 1.0.50: also one that flies or is towed there without the mission, but not the tower of another ship
              const i16 worm = uVPA2::WormCheck(s, wk);
              if (worm == 4 ? (w11.warp > 0 || uVPA2::WormTower(s) != nullptr) && uVPAData::StdTowPtr(w11) == nullptr : worm >= 2) {
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-Worm:"), rt::sv(uStrF::NStr(i)))), uAuxF::IIF(worm == 2, uptcgraph::Red, uptcgraph::Yellow), uAuxF::No);
                ids[mline] = 1000 + i;
                ++mline;
              }
            }
            if (!uVPA4::pv.CMistakes.lowfuel && w11.owner == uVPAData::v.player && w11.warp > 0) {
              uVPAData::CalcMovement(s, uVPAData::StdTowPtr((*rt::nn(s))), use, eta);
              if (use > w11.fuel) {
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-LowFuel:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Yellow, uAuxF::No);
                ids[mline] = 1000 + i;
                ++mline;
              }
            }
            if (!uVPA4::pv.CMistakes.chkmines && w11.owner == uVPAData::v.player && uVPAData::FCEq(w11.fcode, rt::lit("msc"))) {
              if (w11.mission != 2 || w11.fuel == 0) {
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-NoSweep:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                ids[mline] = 1000 + i;
                ++mline;
              }
            }
            if (!uVPA4::pv.CMistakes.chkmines && w11.owner == uVPAData::v.player && ((uVPAData::FCPre(w11.fcode, 'm', 'd') && rt::in(w11.fcode[3], {{'0','0'}, {'1','1'}, {'2','2'}, {'3','3'}, {'4','4'}, {'5','5'}, {'6','6'}, {'7','7'}, {'8','8'}, {'9','9'}, {'h','h'}, {'q','q'}})) || (uVPAData::FCPre(w11.fcode, 'm', 'i') && rt::in(w11.fcode[3], {{'1','1'}, {'2','2'}, {'3','3'}, {'4','4'}, {'5','5'}, {'6','6'}, {'7','7'}, {'8','8'}, {'9','9'}, {'a','a'}, {'b','b'}})))) {
              if (((uVPAData::c.Race[uVPAData::RealShipOwner(i)] != 7 && w11.mission != 3) || (uVPAData::c.Race[uVPAData::RealShipOwner(i)] == 7 && !rt::in(w11.mission, {{3,3}, {9,9}, {uVPAData::c.ExtMissionsStartAt + 11,uVPAData::c.ExtMissionsStartAt + 11}}))) || w11.fuel == 0) {
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-NoLayM.:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                ids[mline] = 1000 + i;
                ++mline;
              }
            }
            // 1.0.21: with Hardened Mines nobody can lay mines in the name of the Robots
            if (!uVPA4::pv.CMistakes.chkmines && w11.owner == uVPAData::v.player && uVPAData::c.Race[uVPAData::v.player] != 9 && w11.mission == 3 && w11.fuel > 0 && uVPAData::FCPre(w11.fcode, 'm', 'i') && rt::in(w11.fcode[3], {{'1','9'}, {'a','b'}}) && uVPAData::HardenedMines(w11.fcode[3] <= '9' ? w11.fcode[3] - '0' : w11.fcode[3] - 'a' + 10)) {
              uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-NoLayM.:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
              ids[mline] = 1000 + i;
              ++mline;
            }
            // Check Clone
            if (!uVPA4::pv.CMistakes.clone && w11.owner == uVPAData::v.player && uVPAData::FCEq(w11.fcode, rt::lit("cln"))) {
              pn = uVPAData::PSearchXY(w11.x, w11.y);
              clnerror = ' ';
              if (pn != 0) {
                p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[pn];
                b = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[pn];
                if (b != nullptr && p != nullptr) {
                  // Planet und Base da?
                  if (rt::nn(b)->owner == uVPAData::v.player && !uVPAData::OwnShipDesign(rt::nn(p)->owner, w11.hull)) {
                    // check if cloning is possible
                    Rt = 0;
                    Rd = 0;
                    Rm = 0;
                    Rcash = 0;
                    if (w11.weapons > 0) {
                      Rt += w11.weapons * uVPAData::v.Beams[w11.Wl].T;
                      Rd += w11.weapons * uVPAData::v.Beams[w11.Wl].D;
                      Rm += w11.weapons * uVPAData::v.Beams[w11.Wl].M;
                      Rcash += w11.weapons * uVPAData::v.Beams[w11.Wl].cost;
                    }
                    if (w11.launchers > 0) {
                      Rt += w11.launchers * uVPAData::v.Torps[w11.Tl].T;
                      Rd += w11.launchers * uVPAData::v.Torps[w11.Tl].D;
                      Rm += w11.launchers * uVPAData::v.Torps[w11.Tl].M;
                      Rcash += w11.launchers * uVPAData::v.Torps[w11.Tl].tcost;
                    }
                    // engines minerals
                    Rt += uVPAData::v.Hulls[w11.hull].engines * uVPAData::v.Engines[w11.El].T;
                    Rd += uVPAData::v.Hulls[w11.hull].engines * uVPAData::v.Engines[w11.El].D;
                    Rm += uVPAData::v.Hulls[w11.hull].engines * uVPAData::v.Engines[w11.El].M;
                    Rcash += uVPAData::v.Hulls[w11.hull].engines * uVPAData::v.Engines[w11.El].cost;
                    // hull minerals
                    Rt += uVPAData::v.Hulls[w11.hull].T;
                    Rd += uVPAData::v.Hulls[w11.hull].D;
                    Rm += uVPAData::v.Hulls[w11.hull].M;
                    Rcash += uVPAData::v.Hulls[w11.hull].cost;
                    Rcash = rt::round_((double)((float)uVPAData::c.CloneCost[rt::nn(b)->owner] / 100.0f * (float)Rcash));
                    // check tech levels
                    if (uVPAData::v.Hulls[w11.hull].tech <= rt::nn(b)->Hl && uVPAData::v.Engines[w11.El].tech <= rt::nn(b)->El && (uVPAData::v.Torps[w11.Tl].tech <= rt::nn(b)->Tl || w11.launchers == 0) && (uVPAData::v.Beams[w11.Wl].tech <= rt::nn(b)->Wl || w11.weapons == 0)) {
                      if ((rt::nn(p)->T < Rt || rt::nn(p)->D < Rd) || rt::nn(p)->M < Rm) {
                        clnerror = 'M';
                      } else if (rt::nn(p)->funds < Rcash) {
                        clnerror = '$';
                      } else if (w11.warp > 0) {
                        clnerror = 'W';
                      } else if (!uNuRules::Adv(52) && rt::nn(b)->cHl + rt::nn(b)->cEl + rt::nn(b)->cWl + rt::nn(b)->cWn + rt::nn(b)->cTl + rt::nn(b)->cTn > 0) {
                        clnerror = 'S';
                      } else if (uNuRules::CloneFull() > 0) {        // 1.0.35: no room, own limit or the whole game
                        clnerror = 'F';
                      } else if (cln > 0) {
                        // already clone
                        ++cln;
                        clnerror = '-';
                      } else {
                        clnerror = '!';
                      }
                    } else {
                      clnerror = 'L';
                    }
                  } else {
                    clnerror = 'B';
                  }
                }
              } else {
                clnerror = 'P';
              }
              // No Clone: Not over Planet
              if (clnerror != ' ') {
                if (clnerror == '!') {
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-CloneOK:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Green, uAuxF::No);
                  ids[mline] = 1000 + i;
                  ++mline;
                } else {
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-NoCln_"), rt::chs(clnerror), rt::lit(":"), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                  ids[mline] = 1000 + i;
                  ++mline;
                }
              }
            }
            if (uVPAData::c.GloryDevice && (uVPAData::IsShipFunc((*rt::nn(s)), uVPAData::hfGloryDeviceH) || uVPAData::IsShipFunc((*rt::nn(s)), uVPAData::hfGloryDeviceL))) {
              if (!uVPA4::pv.CMistakes.pop && uVPAData::FCEq(w11.fcode, rt::lit("pop"))) {
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-GlryPOP:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Yellow, uAuxF::No);
                ids[mline] = 1000 + i;
                ++mline;
              }
              if (!uVPA4::pv.CMistakes.trg && uVPAData::FCEq(w11.fcode, rt::lit("trg"))) {
                if (((w11.enemy != uVPAData::v.player && w11.enemy != 0) || (w11.mission == 4 && uVPAData::v.Addon.NU)) || (w11.mission == 4 && w11.fuel > 0)) {
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-GlryTRG:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Green, uAuxF::No);
                  ids[mline] = 1000 + i;
                  ++mline;
                } else {
                  uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("S-GlryTRG:"), rt::sv(uStrF::NStr(i)))), uptcgraph::Red, uAuxF::No);
                  ids[mline] = 1000 + i;
                  ++mline;
                }
              }
            }
          }
        }
      }
    }
  }
  // Check Ion-Storms
  if (lo == 2) {
    uScreen::AddMenuItem(rt::PStr<50>(rt::lit("--------------")), uptcgraph::Green, uAuxF::No);
    ids[mline] = 0;
    ++mline;
    {
      auto& w12 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      for (rt::Up f15(i, 1, 50); f15.go; f15.next()) {
        if (w12.ion[i] != nullptr) {
          if (rt::nn(w12.ion[i])->voltage >= 150) {
            if (rt::nn(w12.ion[i])->voltage >= 200) {
              c_ = uptcgraph::Red;
            } else {
              c_ = uptcgraph::Yellow;
            }
            if (rt::nn(w12.ion[i])->voltage >= 400) {
              uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("I-DANGER!:"), rt::sv(uStrF::NStr(i)))), c_, uAuxF::No);
            } else {
              uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("I-Drag:   "), rt::sv(uStrF::NStr(i)))), c_, uAuxF::No);
            }
            ids[mline] = 3000 + i;
            ++mline;
          }
          if (uVPAData::v.Addon.NUION) {
            use = 0;
            for (rt::Up f16(j, 1, 50); f16.go; f16.next()) {
              if (w12.ion[j] != nullptr) {
                // 4.1.26: was read when nil; y of storm i
                if (uVPAData::Distance2(rt::nn(w12.ion[j])->x, rt::nn(w12.ion[j])->y, rt::nn(w12.ion[i])->x, rt::nn(w12.ion[i])->y) <= rt::nn(w12.ion[j])->radius * rt::nn(w12.ion[j])->radius) {
                  use = use + rt::nn(w12.ion[j])->voltage;
                }
              }
            }
            if (use >= 150) {
              if (use >= 200) {
                c_ = uptcgraph::Red;
              } else {
                c_ = uptcgraph::Yellow;
              }
              if (use >= 400) {
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("I-Cloud!: "), rt::sv(uStrF::NStr(i)))), c_, uAuxF::No);
              } else {
                uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("I-Cloud:  "), rt::sv(uStrF::NStr(i)))), c_, uAuxF::No);
              }
              ids[mline] = 3000 + i;
              ++mline;
            }
          }
        }
      }
    }
  }
  uScreen::AddMenuItem(rt::PStr<50>(rt::lit("--------------")), uptcgraph::Green, uAuxF::No);
  uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Configure")), uptcgraph::Green, uAuxF::No);
  ids[mline] = 0;
  ids[mline + 1] = 0;
  uScreen::ChooseMenu(10, 10, 10, 120, maxline, uptcgraph::White, uptcgraph::Yellow, 1, uAuxF::No, uAuxF::Yes, 14);
  uScreen::NewMenu();
  uVPAData::LockReservedMemory();
  if (uScreen::v.MenuKey != 27) {
    i = ids[uScreen::v.MenuValue];
    if (i == 0) {
      uIni::ini_showmenu(uIni::ini_file_cmistakes, true);
    }
    if (i == -2) {
      uIni::ini_showmenu(uIni::ini_file_addon, true);
    }
    if (i > 0 && i < 1000) {
      uVPAData::c.force = i | uVPAData::LockP;
      uScreen::c.ForceKey = 13;
      uVPAData::v.lbase = nullptr;
    }
    if (i > 1000 && i <= 3047) {
      uVPAData::c.force = i - 1000 | uVPAData::LockS;
      uScreen::c.ForceKey = 13;
      uVPAData::v.lbase = nullptr;
    }
    if (i > 2000 && i < 3000) {
      uVPAData::c.force = i - 2000 | uVPAData::LockP;
      uScreen::c.ForceKey = 13;
      uVPAData::v.lbase = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[i - 2000];
    }
    if (i > 3000 && i < 4000) {
      uVPAData::c.force = i - 3000 | uVPAData::LockI;
      uScreen::c.ForceKey = 13;
      uVPAData::v.lbase = nullptr;
    }
  }
}

void PlanetInfo() {
  uVPAData::CloneKeep keep;
  rt::PStr<18> s;
  rt::PStr<255> rmo;
  Bool rmf;
  rt::PStr<8> s1;
  uVPAData::PRec* p;
  uVPAData::EPln ep;
  i32 l;
  i16 i;
  i16 t0;
  i16 t1;
  u16 number;
  u8 c_;
  u8 newpln;
  uPHostM::TPHostCommand* phc;
  if (uVPAData::c.ltype != uVPAData::LockP) {
    return;
  }
  number = uVPAData::c.lock & uVPAData::LockLo;
  if (number == 0 || number > uVPACC::NUM_PLANETS) {
    return;
  }
  {
    auto& w13 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    p = w13.planet[number];
    ep = w13.eplan[number];
    newpln = w13.newplan[number];
  }
  uScreen::Clear(uScreen::MX0, 70, uScreen::SRX, 359);
  uVPAData::v.lplan = p;
  uVPA4::WriteNext(number);
  if ((uVPAData::v.actlist[number] & uVPAData::LockP) != uVPAData::LockP || uVPAData::v.turn != uVPAData::c.today) {
    uptcgraph::SetColor(uScreen::c.cActive);
  } else {
    uptcgraph::SetColor(uScreen::c.cNonActive);
  }
  i = uUtilExt::PlanetExpLevelX(number);
  // 4.1.73: A3 - also from the experience points
  if (i >= 0) {
    rt::sassign(s, rt::cat(rt::lit(" (L"), rt::sv(uStrF::NStr0(i)), rt::lit(")")));
  } else {
    s.len = 0;
  }
  uptcgraph::OutTextXY(uScreen::MX0, 72, rt::cat(rt::lit("Planet "), rt::sv(uStrF::NStr(number)), rt::sv(s)));
  if (i >= 0 && uVPAData::c.NumExperienceLevels > 0) {
    // 4.1.73: A3 - level name, points, next level
    uptcgraph::SetTextStyle(uptcgraph::SmallFont, uptcgraph::HorizDir, 4);
    uptcgraph::OutTextXY(uScreen::MX0, 95, uUtilExt::ExpInfoLine(i, uUtilExt::PlanetExpPoints(number), uUtilExt::PlanetExpGrowth(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[number])));
    uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
  }
  uptcgraph::OutTextXY(uScreen::MX0, 80, rt::PStr<255>(rt::sv((*rt::nn(uVPAData::v.PlanName))[number])));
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
      uptcgraph::OutTextXY(uScreen::MX0, 104, rt::cat(rt::lit("Race     : "), rt::sv(uVPAData::v.RaceName[ep.owner])));
    }
    uVPA4::WriteActivity(ep);
  } else {
    {
      auto& w14 = (*rt::nn(p));
      uVPAData::v.lplan = p;
      i = uAuxF::Max(w14.when, ep.when);
      t0 = w14.when0;
      if (ep.when != 0 && ep.when < w14.when0) {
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
      uVPA4::LastBuilt(number);
      if (w14.when == uVPAData::v.turn && w14.when == w14.when0) {
        c_ = uScreen::c.cPInfo;
        newpln = newpln | 191;
      } else {
        c_ = uScreen::c.cOPInfo;
      }
      if (w14.owner != -1) {
        uptcgraph::SetColor(uAuxF::IIF((newpln & uVPAData::NP_Owner) == 0, uScreen::c.cOPInfo, uScreen::c.cPInfo));
        uptcgraph::OutTextXY(uScreen::MX0, 104, rt::cat(rt::lit("Race     : "), rt::sv(uVPAData::v.RaceName[uAuxF::IIF(ep.owner != 0, ep.owner, w14.owner)])));
      }
      if (rt::cmp(rt::sv(w14.fcode), rt::lit("\377\377\377")) != 0) {
        i = uAuxF::IIF((newpln & uVPAData::NP_MFD_FCode) == 0, uScreen::c.cOPInfo, uScreen::c.cPInfo);
        uptcgraph::SetColor(i);
        uptcgraph::OutTextXY(uScreen::MX0, 112, rt::PStr<255>(rt::lit("FCode    :")));
        uScreen::WriteFCode(uScreen::MX0 + uScreen::PVal, 112, i, w14.fcode);
        uVPAData::fcstr old;
        i16 seen;
        if (w14.owner > 0 && w14.owner != uVPAData::v.player) {
          if (const i16 q = uVPAData::CovertCode(number, old, seen); q > 0) {      // 1.0.21
            const Bool same = rt::cmp(rt::sv(old), rt::sv(w14.fcode)) == 0;
            uptcgraph::SetColor(q == 100 ? uptcgraph::LightGreen : uptcgraph::Yellow);
            uptcgraph::OutTextXY(uScreen::MX0 + uScreen::PVal + 32, 112, rt::cat(same ? rt::PStr<255>() : rt::PStr<255>(rt::cat(rt::sv(old), rt::lit(" "))), rt::lit("T"), rt::sv(uStrF::NStr0(seen)), rt::lit(" "), rt::sv(uStrF::NStr0(q)), rt::lit("%")));
          }
        }
      }
      if (w14.climate != -1) {
        uptcgraph::SetColor(uAuxF::IIF((newpln & uVPAData::NP_Climate) == 0, uScreen::c.cOPInfo, uScreen::c.cPInfo));
        uptcgraph::OutTextXY(uScreen::MX0, 128, rt::cat(rt::lit("Climate  : "), rt::sv(uVPAData::c.ClimStr[uVPAData::ClimateType(w14.climate)]), rt::lit(" "), rt::sv(uStrF::NStrMax(100 - w14.climate, 2, '+'))));
      }
      if (w14.Nrace != -1) {
        uptcgraph::SetColor(uAuxF::IIF((newpln & uVPAData::NP_NRace_NPop) == 0, uScreen::c.cOPInfo, uScreen::c.cPInfo));
        if (w14.Nrace != 0) {
          uptcgraph::OutTextXY(uScreen::MX0, 136, rt::PStr<255>(rt::lit("Natives  :")));
          if (w14.owner == uVPAData::v.player) {           // 1.0.39: the way they are taxed, yellow = set for this planet
            Bool own = false;
            const rt::PStr<255> way = uManager::MgrWay(number, own);
            const auto was = uptcgraph::GetColor();
            uptcgraph::SetColor(own ? uptcgraph::Yellow : uptcgraph::LightGray);
            uptcgraph::OutTextXY(uScreen::MX0 + 88, 136, way);
            uptcgraph::SetColor(was);
          }
          uptcgraph::OutTextXY(uScreen::MX0, 144, rt::cat(rt::lit(" "), rt::sv(uVPAData::c.NatRace[w14.Nrace])));
          l = 8;
          if (uScreen::c.ShowMaxPop) {
            l = 0;
          }
          if (w14.natives != -1) {
            rt::PStr<255> pn(rt::sv(uStrF::NStr0(w14.natives)));
            const i16 px = uScreen::MX0 + uAuxF::Min(uScreen::PVal, uScreen::P1 - pn.len * 8);
            uptcgraph::OutTextXY(uScreen::MX0 + 8, 152 + (i64)l, rt::PStr<255>(rt::lit("Pop.    :")));
            uptcgraph::OutTextXY(px, 152 + (i64)l, pn);
            uScreen::MakeNumDots(px, 152 + (i64)l, uptcgraph::Green, w14.natives);
          }
          uptcgraph::SetColor(c_);
          if (w14.Ngovt != -1) {
            if (uScreen::c.ShowMaxPop) {
              uptcgraph::OutTextXY(uScreen::MX0 + 96, 144, rt::cat(rt::lit("G:"), rt::sv(uStrF::NStr0(uVPAData::NatPct(number, w14.Ngovt))), rt::lit("%")));
            } else {
              const i16 gp = uVPAData::NatPct(number, w14.Ngovt);
              uptcgraph::OutTextXY(uScreen::MX0, 152, rt::cat(rt::lit(" "), rt::sv(uVPAData::c.NatGovt[w14.Ngovt]), rt::sv(gp % 20 == 0 ? rt::PStr<255>() : rt::PStr<255>(rt::cat(rt::lit(" "), rt::sv(uStrF::NStr0(gp)), rt::lit("%"))))));
            }
          }
          uScreen::WriteHChange(uAuxF::Yes);
          if (w14.Ntax != -1) {
            uVPA4::WriteTaxes(w14.Ntax, 160 + (i64)l);
          }
          if (w14.Nstat != -1 || w14.Ntax != -1) {
            uptcgraph::SetColor(uAuxF::IIF(w14.Nstat >= 70, c_, uAuxF::IIF(w14.Nstat < 30, uptcgraph::LightRed, uptcgraph::Yellow)));
            uptcgraph::OutTextXY(uScreen::MX0, 168 + (i64)l, rt::PStr<255>(rt::lit(" Happy   :")));
            uptcgraph::OutTextXY(uScreen::HappyX(w14.Nstat), 168 + (i64)l, rt::cat(rt::sv(uStrF::NStr0(w14.Nstat)), rt::lit("%")));
          }
        } else {
          uptcgraph::OutTextXY(uScreen::MX0, 144, rt::PStr<255>(rt::lit("(no native life)")));
        }
      }
      if (ep.owner != 0 && ep.owner != w14.owner && ep.when >= w14.when) {
        uVPA4::WriteActivity(ep);
      } else {
        if (w14.colonists != -1) {
          uptcgraph::SetColor(uAuxF::IIF((newpln & uVPAData::NP_CPop) == 0, uScreen::c.cOPInfo, uScreen::c.cPInfo));
          if (w14.owner != 0) {
            uptcgraph::OutTextXY(uScreen::MX0, 184, rt::PStr<255>(rt::lit("Colonists:")));
            if (w14.colonists != -1) {
              rt::sassign(s, rt::sv(uStrF::NStr0(w14.colonists)));
              const i16 px = uScreen::MX0 + uAuxF::Min(uScreen::PVal, uScreen::P1 - s.len * 8);
              uptcgraph::OutTextXY(uScreen::MX0 + 8, 192, rt::PStr<255>(rt::lit("Pop.    :")));
              uptcgraph::OutTextXY(px, 192, rt::PStr<255>(rt::sv(s)));
              uScreen::MakeNumDots(px, 192, uptcgraph::Green, w14.colonists);
            }
            uptcgraph::SetColor(c_);
            uScreen::WriteHChange(uAuxF::No);
            if (w14.Ctax != -1) {
              uVPA4::WriteTaxes(w14.Ctax, 200);
            }
          } else {
            uptcgraph::OutTextXY(uScreen::MX0, 200, rt::PStr<255>(rt::lit("Colonists: None")));
          }
        }
        // BBU: TODO improve formulas
        if (uScreen::c.ShowMaxPop) {
          uScreen::WriteMaxPop(-1, 0, 0, 0);
        }
        if (w14.Cstat != -1) {
          uptcgraph::SetColor(uAuxF::IIF(w14.Cstat >= 70, c_, uAuxF::IIF(w14.Cstat < 30, uptcgraph::LightRed, uptcgraph::Yellow)));
          rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(w14.Cstat)), rt::lit("%")));
          if (w14.owner == 0) {
            rt::sassign(s, rt::cat(rt::lit("("), rt::sv(s), rt::lit(")")));
          }
          uptcgraph::OutTextXY(uScreen::MX0 + 8, 208, rt::PStr<255>(rt::lit("Happy   :")));
          uptcgraph::OutTextXY(uScreen::HappyX(w14.Cstat), 208, rt::PStr<255>(rt::sv(s)));
        }
        if (w14.colonists != -1 && (w14.mines & w14.factories & w14.defense) != -1) {
          i = uAuxF::IIF((newpln & uVPAData::NP_MFD_FCode) == 0, uScreen::c.cOPInfo, uScreen::c.cPInfo);
          uptcgraph::SetColor(i);
          if (w14.mines != -1) {
            l = uVPAData::MaxPlanetStruct(p, 200);
            rt::str(rt::fi(w14.mines, 3), s);
            rt::str(rt::fi(l), s1);
            uptcgraph::OutTextXY(uScreen::MX0, 224, rt::cat(rt::lit("Mines    :    /"), rt::sv(s1)));
            if (w14.mines > l) {
              uptcgraph::SetColor(uptcgraph::Red);
            }
            uptcgraph::OutTextXY(uScreen::MX0 + 88, 224, rt::PStr<255>(rt::sv(s)));
            uptcgraph::SetColor(i);
          }
          if (w14.factories != -1) {
            l = uVPAData::MaxPlanetStruct(p, 100);
            rt::str(rt::fi(w14.factories, 3), s);
            rt::str(rt::fi(l), s1);
            uptcgraph::OutTextXY(uScreen::MX0, 232, rt::cat(rt::lit("Factories:    /"), rt::sv(s1)));
            if (w14.factories > l) {
              uptcgraph::SetColor(uptcgraph::Red);
            }
            uptcgraph::OutTextXY(uScreen::MX0 + 88, 232, rt::PStr<255>(rt::sv(s)));
            uptcgraph::SetColor(i);
          }
          if (w14.defense != -1) {
            l = uVPAData::MaxPlanetStruct(p, 50);
            rt::str(rt::fi(w14.defense, 3), s);
            rt::str(rt::fi(l), s1);
            uptcgraph::OutTextXY(uScreen::MX0, 240, rt::cat(rt::lit("Defense  :    /"), rt::sv(s1)));
            if (w14.defense > l) {
              uptcgraph::SetColor(uptcgraph::Red);
            }
            uptcgraph::OutTextXY(uScreen::MX0 + 88, 240, rt::PStr<255>(rt::sv(s)));
            uptcgraph::SetColor(i);
          }
        } else {
          uVPA4::WriteActivity(ep);
        }
        uScreen::WritePlanCombatStrength(number);
        uptcgraph::SetColor(i);
        if (uScreen::PlanNext && w14.owner == 0) {
          uptcgraph::SetColor(uScreen::c.cOPInfo);
          if (w14.supplies == -1 && !uVPAData::v.Addon.NUNS) {
            uptcgraph::OutTextXY(uScreen::MX0, 256, rt::PStr<255>(rt::lit("Supplies : -")));
          }
          if (w14.funds == -1) {
            uptcgraph::OutTextXY(uScreen::MX0, 264, rt::PStr<255>(rt::lit("Funds    : -")));
          }
        }
        if (w14.supplies != -1) {
          uptcgraph::SetColor(uAuxF::IIF((newpln & uVPAData::NP_Supplies) == 0, uScreen::c.cOPInfo, uScreen::c.cPInfo));
          // SetColor(c);
          if (!uVPAData::v.Addon.NUNS) {
            uptcgraph::OutTextXY(uScreen::MX0, 256, rt::cat(rt::lit("Supplies : "), rt::sv(uStrF::NStr0(w14.supplies))));
          }
        }
        if (w14.funds != -1) {
          uptcgraph::SetColor(uAuxF::IIF((newpln & uVPAData::NP_NTDM_Funds) == 0, uScreen::c.cOPInfo, uScreen::c.cPInfo));
          uptcgraph::OutTextXY(uScreen::MX0, 264, rt::cat(rt::lit("Funds    : "), rt::sv(uStrF::NStr0(w14.funds))));
        }
        uVPA4::WriteIncome(number);
        uVPA4::WriteMcSup();
        if (w14.owner == uVPAData::v.player && !uVPAData::v.Addon.Teleport && uManager::MgrOn()) {
          // 4.1.82: planet manager
          if (rt::cmp(rt::sv(uManager::MgrWord(number)), rt::lit("automatic")) == 0) {
            uptcgraph::SetColor(uptcgraph::White);
          } else if (rt::cmp(rt::sv(uManager::MgrWord(number)), rt::lit("manual")) == 0) {
            uptcgraph::SetColor(uptcgraph::Yellow);
          } else {
            uptcgraph::SetColor(uptcgraph::DarkGray);
          }
          uptcgraph::OutTextXY(uScreen::MX0 + 136, 256, rt::PStr<255>(rt::lit("K")));
          uptcgraph::SetColor(uptcgraph::Yellow);
          uptcgraph::OutTextXY(uScreen::MX0 + 80, 288, rt::copy(rt::sv(uManager::MgrWants(number)), 1, 8));
        } else if (w14.owner == uVPAData::v.player && !uVPAData::v.Addon.Teleport && uVPAData::RmxGet(number, rmo, rmf)) {
          // 4.1.16: Randmax line, yellow = fixed
          if (rmf) {
            uptcgraph::SetColor(uptcgraph::Yellow);
            uptcgraph::OutTextXY(uScreen::MX0, 280, rt::copy(rt::cat(rt::lit("R  keep "), rt::sv(rmo)), 1, 18));
          } else {
            uptcgraph::SetColor(uptcgraph::DarkGray);
            uptcgraph::OutTextXY(uScreen::MX0, 280, rt::copy(rt::cat(rt::lit("R  auto "), rt::sv(rmo)), 1, 18));
          }
          uptcgraph::SetColor(uptcgraph::White);
          uptcgraph::OutTextXY(uScreen::MX0 + 8, 280, rt::PStr<255>(rt::lit("K")));
        }
      }
      if (uVPAData::v.Addon.Teleport) {
        uptcgraph::SetColor(uptcgraph::LightMagenta);
        t0 = number;
        i = uVPA4::GetTeleportDataTX(t0, c_, t1);
        if (i > 0) {
          uptcgraph::OutTextXY(uScreen::MX0, 280, rt::cat(rt::lit("TP: "), rt::sv(uStrF::NStr0(t1)), rt::chs(uVPAData::c.TPFCode[c_]), rt::lit(" -> #"), rt::sv(uStrF::NStr(i))));
          uptcgraph::SetColor(uptcgraph::White);
          uptcgraph::OutTextXY(uScreen::MX0 + 8, 280, rt::PStr<255>(rt::lit("P")));
        } else {
          i = uVPA4::GetTeleportDataRX(t0, c_, t1);
          if (i > 0) {
            uptcgraph::OutTextXY(uScreen::MX0, 280, rt::cat(rt::lit("TP: "), rt::sv(uStrF::NStr0(t1)), rt::chs(uVPAData::c.TPFCode[c_]), rt::lit(" <- "), rt::sv(uStrF::NStr(i)), rt::lit("^")));
            uptcgraph::SetColor(uptcgraph::White);
            uptcgraph::OutTextXY(uScreen::MX0 + 8, 280, rt::PStr<255>(rt::lit("P")));
          } else if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[number] != nullptr || rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[number])->build == 1) {
            uptcgraph::OutTextXY(uScreen::MX0, 280, rt::PStr<255>(rt::lit("No TX/RX Teleport")));
            uptcgraph::SetColor(uptcgraph::White);
            uptcgraph::OutTextXY(uScreen::MX0 + 104, 280, rt::PStr<255>(rt::lit("p")));
          }
        }
      }
      if ((w14.N & w14.T & w14.D & w14.M) != -1) {
        uptcgraph::SetColor(uAuxF::IIF((newpln & uVPAData::NP_NTDM_Funds) == 0, uScreen::c.cOPInfo, uScreen::c.cPInfo));
        uptcgraph::OutTextXY(uScreen::MX0, 288, rt::PStr<255>(rt::lit("Minerals: ")));
        if (const rt::PStr<60> sd = uNuRules::SenseDelta(uVPAData::c.lock & uVPAData::LockLo); sd.len > 0) {      // 1.0.35
          const u8 was = uptcgraph::GetColor();
          uptcgraph::SetColor(uptcgraph::Yellow);
          uptcgraph::SetTextStyle(uptcgraph::SmallFont, uptcgraph::HorizDir, 4);
          uptcgraph::OutTextXY(uScreen::MX0, 277, rt::PStr<255>(rt::sv(sd)));
          uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
          uptcgraph::SetColor(was);
        }
        uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
        i = uAuxF::IIF((w14.Nm & w14.Tm & w14.Dm & w14.Mm) != -1, uScreen::PlanNext ? uScreen::SRX : uScreen::MX0 + uScreen::P1, uScreen::MX0 + 96);
        uptcgraph::Line(uScreen::MX0 + 16, 306, i, 306);
        uptcgraph::Line(uScreen::MX0 + 16, 316, i, 316);
        uptcgraph::Line(uScreen::MX0 + 16, 326, i, 326);
        uptcgraph::Line(uScreen::MX0 + 16, 336, i, 336);
        uptcgraph::Line(uScreen::MX0 + 16, 346, i, 346);
        uptcgraph::Line(uScreen::MX0 + 16, 307, uScreen::MX0 + 16, 345);
        uptcgraph::Line(uScreen::MX0 + 96, 307, uScreen::MX0 + 96, 345);
        if ((w14.Nc & w14.Tc & w14.Dc & w14.Mc) != -1) {
          uptcgraph::Line(uScreen::MX0 + 56, 307, uScreen::MX0 + 56, 345);
          uptcgraph::OutTextXY(uScreen::MX0, 298, rt::PStr<255>(rt::lit("   Surf Core  Extr")));
        } else {
          if (i > uScreen::MX0 + 96) {
            rt::sassign(s, rt::lit("  Ext"));
          } else {
            s.len = 0;
          }
          uptcgraph::OutTextXY(uScreen::MX0, 298, rt::cat(rt::lit("   Surf+Core"), rt::sv(s)));
        }
        if (!uVPAData::v.Addon.NUUF) {
          uVPA4::WriteMineral(25934, 308, w14.N, w14.Nc, w14.Nm);
        }
        uVPA4::WriteMineral(29268, 318, w14.T, w14.Tc, w14.Tm);
        uVPA4::WriteMineral(30020, 328, w14.D, w14.Dc, w14.Dm);
        uVPA4::WriteMineral(28493, 338, w14.M, w14.Mc, w14.Mm);
      }
      if (w14.build == 1) {
        uptcgraph::SetColor(uptcgraph::Yellow);
        uptcgraph::OutTextXY(uScreen::MX0, 351, rt::PStr<255>(rt::lit("BUILDING S-BASE")));
      }
      uptcgraph::SetColor(uptcgraph::White);
      if (w14.Nrace > 0 && w14.Ngovt != -1 && w14.natives != -1 && w14.climate != -1) {
        uptcgraph::OutTextXY(uScreen::MX0 + 8, 160 + uAuxF::IIF(uScreen::c.ShowMaxPop, 0, 8), rt::PStr<255>(rt::lit("T")));
      }
      if (uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today && w14.when == uVPAData::c.today && uVPAData::c.distlock == 0 && w14.owner == uVPAData::v.player) {
        uptcgraph::SetColor(uVPAData::OldCode(number) ? uptcgraph::Yellow : uptcgraph::White);      // 1.0.33
        uptcgraph::OutTextXY(uScreen::MX0, 112, rt::PStr<255>(rt::lit("F")));
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(uScreen::MX0 + 24, 200, rt::PStr<255>(rt::lit("x")));
        uptcgraph::OutTextXY(uScreen::MX0, 224, rt::PStr<255>(rt::lit("M")));
        uptcgraph::OutTextXY(uScreen::MX0 + 8, 232, rt::PStr<255>(rt::lit("a")));
        uptcgraph::OutTextXY(uScreen::MX0, 240, rt::PStr<255>(rt::lit("D")));
        if (!uVPAData::v.Addon.NUNS) {
          uptcgraph::OutTextXY(uScreen::MX0, 256, rt::PStr<255>(rt::lit("S")));
        }
        if (w14.build == 1) {
          uptcgraph::OutTextXY(uScreen::MX0, 351, rt::PStr<255>(rt::lit("B")));
          uptcgraph::OutTextXY(uScreen::MX0 + 136, 351, rt::PStr<255>(rt::lit("N")));
        }
        if ((ep.activity & uVPAData::EP_Base) == 0 && w14.build == 0) {
          if (uVPAData::PlanetCanBuildBase(p)) {
            uptcgraph::OutTextXY(uScreen::MX0, 351, rt::PStr<255>(rt::lit("B")));
            uptcgraph::SetColor(uScreen::c.cPInfo);
            uptcgraph::OutTextXY(uScreen::MX0 + 8, 351, rt::PStr<255>(rt::lit("uild Starbase")));
          } else {
            uScreen::WriteBaseNeed(350, 0, 0, 0, 0);
          }
        }
      }
      // Display status of object on the act-list.
      if ((uVPAData::v.actlist[number] & uVPAData::LockP) == uVPAData::LockP && uExtFeat::c.ShowCheckMark) {
        uExtFeat::DrawCheckMark(uScreen::SRX - 16, 72, uExtFeat::CheckMarkColor);
      }
    }
  }
  uVPAData::v.lbase = nullptr;
  uVPA2::ObjList();
  if (ep.owner != 0 && ep.owner != uVPAData::v.player && !uVPAData::c.IsData[ep.owner] && (ep.activity & uVPAData::EP_NoBase) != 0) {
    uptcgraph::SetColor(uAuxF::IIF((newpln & uVPAData::NP_Base) == 0, uScreen::c.cOPInfo, uScreen::c.cPInfo));
    uptcgraph::OutTextXY(uScreen::MX0 + uScreen::P1 - 72, uVPA2::ListY, rt::PStr<255>(rt::lit("<No Base>")));
  }
  // this re-uses the place where VPA usually says '<Planet>'. When
  // we are at a planet, there's no point in going to one :-)
  if (uVPAData::v.turn == uVPAData::c.today && uVPAData::c.PHOST && uVPAData::c.EnableGive && p != nullptr && rt::nn(p)->owner == uVPAData::v.player) {
    phc = uPHostM::GetPHostCmd(uPHostM::phc_GivePlanet, number);
    if (phc != nullptr) {
      uptcgraph::SetColor(uptcgraph::Green);
      uptcgraph::OutTextXY(uScreen::MX0, uVPA2::ListY, rt::cat(rt::lit("Giv:"), rt::sv(rt::nn(phc)->Arg)));
    } else {
      uptcgraph::SetColor(uScreen::c.cPInfo);
      uptcgraph::OutTextXY(uScreen::MX0, uVPA2::ListY, rt::PStr<255>(rt::lit("Give")));
    }
    if (uVPAData::c.RWMode) {
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(uScreen::MX0 + 16, uVPA2::ListY, rt::PStr<255>(rt::lit("v")));
    }
  }
  uExtFeat::ExtFeatInfoDisplayHook();
}

struct BaseStorage_F {
  rt::PStr<7> s;
  u16 l;
  u16 l0;
  u8 i;
  u8 j;
  i16 sl0;
  i16 myrace;
  void Say(const rt::PStr<255>& s) {
    // names in full length, up to the edge
    if (l >= uVPAData::v.BL0 && l <= uVPAData::v.BL0 + uVPA2::BL2 - uVPA2::BL1) {
      uptcgraph::OutTextXY(uScreen::MX0, uVPA2::BL1 + l - uVPAData::v.BL0, rt::copy(rt::sv(s), 1, 32));
      sl0 = 0;
    } else if (l > uVPAData::v.BL0 + uVPA2::BL2 - uVPA2::BL1) {
      uVPAData::v.bOver = uAuxF::Yes;
    }
    l += 8;
  }
  void SLine() {
    if (l != l0 && l >= uVPAData::v.BL0 + 8 && l <= uVPAData::v.BL0 - uVPA2::BL1 + uVPA2::BL2 + 8) {
      sl0 = uVPA2::BL1 + l - uVPAData::v.BL0 + 3;
      uptcgraph::Line(uScreen::MX0, sl0, uScreen::SRX, sl0);
    }
    l += 8;
    l0 = l;
  }
  void run() {
    uScreen::Clear(uScreen::MX0, uVPA2::BL1, uScreen::SRX, 327);
    uVPAData::v.bOver = uAuxF::No;
    sl0 = 0;
    {
      auto& w15 = (*rt::nn(uVPAData::v.lbase));
      if (uVPAData::c.TrueHullByRace) {
        myrace = uVPAData::c.Race[w15.owner];
      } else {
        myrace = w15.owner;
      }
      l = uVPA2::BL1;
      l0 = uVPA2::BL1;
      s.len = 0;
      for (rt::Up f17(i, 1, uVPAData::MAX_RH); f17.go; f17.next()) {
        // 4.1.74: was 20
        for (rt::Up f18(j, 1, w15.HH[i]); f18.go; f18.next()) {
          if (w15.cHl == i && rt::empty(s)) {
            uptcgraph::SetColor(uptcgraph::Yellow);
            rt::sassign(s, rt::lit("1"));
          } else {
            uptcgraph::SetColor(uScreen::c.cBInfo);
          }
          const i16 hn = uVPAData::v.RaceHull[myrace][i];
          Say(uVPAData::v.HullName30[hn].len > 0 ? rt::PStr<255>(rt::sv(uVPAData::v.HullName30[hn])) : rt::PStr<255>(rt::sv(uVPAData::v.Hulls[hn].name)));
        }
      }
      uptcgraph::SetColor(uScreen::c.cBInfo);
      SLine();
      for (rt::Up f19(i, 1, 9); f19.go; f19.next()) {
        if (w15.EE[i] != 0) {
          uptcgraph::SetColor(uAuxF::IIF(w15.cEl == i, uptcgraph::Yellow, uScreen::c.cBInfo));
          Say(rt::PStr<255>(rt::cat(rt::sv(uStrF::NStr(w15.EE[i])), rt::lit(" "), rt::sv(uStrF::Proper(w15.EE[i], rt::PStr<20>(rt::sv(uVPAData::v.Engines[i].name)))))));
        }
      }
      uptcgraph::SetColor(uScreen::c.cBInfo);
      SLine();
      for (rt::Up f20(i, 1, 10); f20.go; f20.next()) {
        if (w15.WW[i] != 0) {
          uptcgraph::SetColor(uAuxF::IIF(w15.cWl == i, uptcgraph::Yellow, uScreen::c.cBInfo));
          Say(rt::PStr<255>(rt::cat(rt::sv(uStrF::NStr(w15.WW[i])), rt::lit(" "), rt::sv(uStrF::Proper(w15.WW[i], rt::PStr<20>(rt::sv(uVPAData::v.Beams[i].name)))))));
        }
      }
      uptcgraph::SetColor(uScreen::c.cBInfo);
      SLine();
      for (rt::Up f21(i, 1, 11); f21.go; f21.next()) {
        // 4.1.0
        if (w15.LL[i] != 0) {
          uptcgraph::SetColor(uAuxF::IIF(w15.cTl == i, uptcgraph::Yellow, uScreen::c.cBInfo));
          Say(rt::PStr<255>(rt::cat(rt::sv(uStrF::NStr(w15.LL[i])), rt::lit(" "), rt::sv(uVPAData::TorpName(i, uScreen::SRX - uScreen::MX0 >= 208)), w15.LL[i] == 1 ? rt::lit(" launcher") : rt::lit(" launchers"))));
        }
      }
      uptcgraph::SetColor(uScreen::c.cBInfo);
      SLine();
      for (rt::Up f22(i, 1, 11); f22.go; f22.next()) {
        if (w15.TT[i] != 0) {
          Say(rt::PStr<255>(rt::cat(rt::sv(uStrF::NStr(w15.TT[i])), rt::lit(" "), rt::sv(uVPAData::TorpName(i, uScreen::SRX - uScreen::MX0 >= 208)), w15.TT[i] == 1 ? rt::lit(" torpedo") : rt::lit(" torpedoes"))));
        }
      }
      SLine();
    }
    if (sl0 != 0) {
      uptcgraph::SetColor(uptcgraph::Black);
      uptcgraph::Line(uScreen::MX0, sl0, uScreen::SRX, sl0);
    }
    uptcgraph::SetColor(uScreen::c.cBInfo);
    l = uVPAData::v.BL0 - uVPA2::BL1 + uVPA2::BL2 + 8;
    l0 = 0;
    SLine();
    uptcgraph::SetColor(uptcgraph::White);
    if (uVPAData::v.BL0 > uVPA2::BL1) {
      uptcgraph::OutTextXY(uScreen::MX0, 320, rt::PStr<255>(rt::lit("Home")));
    }
    if (uVPAData::v.bOver) {
      uptcgraph::OutTextXY(uScreen::SRX + 1 - 24, 320, rt::PStr<255>(rt::lit("End")));
    }
  }
};
void BaseStorage() {
  BaseStorage_F f_{};
  f_.run();
}

void LastBuilt(u16& id) {
  i16 i;
  i16 lap;
  rt::PStr<2> built;
  i = uVPAData::BuildQ(0);
  if (i < 1 || i > uVPACC::NUM_PLANETS) {
    i = 0;
  }
  // PORT: stored value can be no planet id; DOS then scanned unrelated memory
  if (i != 0) {
    // Data found...
    if (i == id) {
      uptcgraph::SetColor(uptcgraph::Green);
      built[2] = 'L';
    } else {
      built[2] = ' ';
    }
    if (uVPAData::BuildQ(id) > 0) {
      built[1] = 'B';
    } else {
      built[1] = ' ';
    }
    lap = 1;
    do {
      ++i;
      if (i > uVPACC::NUM_PLANETS) {
        i = 1;
        ++lap;
      }
      if (lap == 3) {
        i = 0;
      }
    } while (!(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[i] != nullptr || i == 0));
    if (i == id) {
      uptcgraph::SetColor(uptcgraph::LightRed);
      built[2] = 'N';
    }
    uptcgraph::OutTextXY(uScreen::MX0 + 128, 88, rt::PStr<255>(rt::sv(built)));
  }
}

void BaseInfo() {
  uVPAData::CloneKeep keep;
  i16 l;
  u16 number;
  i16 hull_nr;
  i16 myrace;
  uUtilFmt::Util39QueueEntry* ue;
  Bool no_c;
  i32 nbq;
  i32 ibq;
  if (uVPAData::c.ltype != uVPAData::LockP) {
    return;
  }
  number = uVPAData::c.lock & uVPAData::LockLo;
  if (number == 0 || number > uVPACC::NUM_PLANETS) {
    return;
  }
  uVPAData::v.lplan = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[number];
  uVPAData::v.lbase = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[number];
  if (uVPAData::v.lbase == nullptr) {
    return;
  }
  uScreen::Clear(uScreen::MX0, 70, uScreen::SRX, 359);
  if ((uVPAData::v.actlist[number] & uVPAData::LockB) != uVPAData::LockB || uVPAData::v.turn != uVPAData::c.today) {
    uptcgraph::SetColor(uScreen::c.cActive);
  } else {
    uptcgraph::SetColor(uScreen::c.cNonActive);
  }
  uptcgraph::OutTextXY(uScreen::MX0, 72, rt::cat(rt::lit("Starbase "), rt::sv(uStrF::NStr(number))));
  uptcgraph::OutTextXY(uScreen::MX0, 80, rt::PStr<255>(rt::sv((*rt::nn(uVPAData::v.PlanName))[number])));
  uVPAData::v.BL0 = uVPA2::BL1;
  {
    auto& w16 = (*rt::nn(uVPAData::v.lbase));
    uptcgraph::SetColor(uScreen::c.cBInfo);
    uptcgraph::OutTextXY(uScreen::MX0, 96, rt::cat(rt::lit("Defense  : "), rt::sv(uStrF::NStr0(w16.defense))));
    uptcgraph::OutTextXY(uScreen::MX0, 104, rt::PStr<255>(rt::lit("Damage   :")));
    {
      if (w16.damage > 0) {
        uptcgraph::SetColor(uptcgraph::LightRed);
      }
      uptcgraph::OutTextXY(uScreen::MX0 + uScreen::PVal, 104, rt::cat(rt::sv(uStrF::NStr0(w16.damage)), rt::lit("%")));
      uptcgraph::SetColor(uScreen::c.cBInfo);
    }
    uptcgraph::OutTextXY(uScreen::MX0, 112, rt::cat(rt::lit("Fighters : "), rt::sv(uStrF::NStr0(w16.fighters))));
    uptcgraph::OutTextXY(uScreen::MX0, 128, rt::cat(rt::lit("Order    : "), rt::sv(uVPAData::BaseOrdName(w16.order))));
    // 4.0a8
    uptcgraph::OutTextXY(uScreen::MX0, 144, rt::PStr<255>(rt::lit("Tech levels")));
    uptcgraph::OutTextXY(uScreen::MX0, 152, rt::cat(rt::lit(" Engines : "), rt::sv(uStrF::NStr0(w16.El))));
    uptcgraph::OutTextXY(uScreen::MX0, 160, rt::cat(rt::lit(" Hulls   : "), rt::sv(uStrF::NStr0(w16.Hl))));
    uptcgraph::OutTextXY(uScreen::MX0, 168, rt::cat(rt::lit(" Weapons : "), rt::sv(uStrF::NStr0(w16.Wl))));
    uptcgraph::OutTextXY(uScreen::MX0, 176, rt::cat(rt::lit(" Torps   : "), rt::sv(uStrF::NStr0(w16.Tl))));
    uptcgraph::OutTextXY(uScreen::MX0, 192, rt::PStr<255>(rt::lit("Base storage:")));
    {                                                       // 1.0.22: a Super Refit needs parts of the store
      i16 ship;
      const i16 risk = uNuRules::RefitRisk(number, ship);
      if (risk > 0) {
        uptcgraph::SetColor(risk == 1 ? uptcgraph::Yellow : uptcgraph::LightRed);
        uptcgraph::OutTextXY(uScreen::MX0 + 112, 192, rt::cat(risk == 1 ? rt::PStr<20>(rt::lit("Refit? S")) : risk == 2 ? rt::PStr<20>(rt::lit("KEEP: S")) : rt::PStr<20>(rt::lit("NO SET S")), rt::sv(uStrF::NStr(ship))));
        uptcgraph::SetColor(uScreen::c.cBInfo);
      }
    }
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::Line(uScreen::MX0, 203, uScreen::SRX, 203);
    uVPA4::BaseStorage();
    uVPA4::WriteBaseNext();
    uVPA4::LastBuilt(number);
    l = uVPA2::CheckClone(number);
    uptcgraph::SetColor(uptcgraph::Yellow);
    const auto& xyn = uVPAData::v.TTurn->data->xyplan[number];
    if (w16.owner == uVPAData::v.player && uNuGame::NuInNeutrino(xyn[1], xyn[2])) {      // 1.0.31
      uptcgraph::OutTextXY(uScreen::MX0 + 152, 328, rt::PStr<255>(rt::lit("neutrino -1PP")));
    }
    if (w16.cHl != 0) {
      uptcgraph::OutTextXY(uScreen::MX0, 328, rt::PStr<255>(rt::lit("BUILDING SHIP")));
    } else if (l > 0) {
      uptcgraph::OutTextXY(uScreen::MX0 + 48, 328, rt::PStr<255>(rt::lit("CLONING")));
    }
    if (w16.fOp != 0) {
      if (w16.fOp == 1) {
        uptcgraph::OutTextXY(uScreen::MX0, 344, rt::cat(rt::lit("FIXING Ship "), rt::sv(uStrF::NStr0(w16.fShip))));
      }
      if (w16.fOp == 2) {
        uptcgraph::OutTextXY(uScreen::MX0, 344, rt::cat(rt::lit("RECYCLING "), rt::sv(uStrF::NStr0(w16.fShip))));
        const uVPAData::SRec* rs = uVPAData::v.TTurn->data->ship[w16.fShip];
        if (const i16 pp = rs == nullptr ? 0 : uNuRules::RecyclePP(*rs); pp > 0) {       // 1.0.30: Campaign, Enhanced Recycle
          uptcgraph::OutTextXY(uScreen::MX0 + 120, 344, rt::cat(rt::lit("+"), rt::sv(uStrF::NStr0(pp)), rt::lit(" PP")));
        }
      }
    }
    no_c = false;
    if (uVPAData::v.turn == uVPAData::c.today && uVPAData::c.distlock == 0) {
      if (uVPAData::c.TrueHullByRace) {
        myrace = uVPAData::c.Race[w16.owner];
      } else {
        myrace = w16.owner;
      }
      if (l > 0) {
        hull_nr = rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[l])->hull;
      } else if (w16.cHl != 0) {
        hull_nr = uVPAData::v.RaceHull[myrace][w16.cHl];
      } else {
        hull_nr = 0;
      }
      ue = uPHostM::GetQueueEntry(number);
      if (ue != nullptr && hull_nr != 0) {
        if (hull_nr != rt::nn(ue)->hull) {
          uptcgraph::SetColor(uptcgraph::LightGray);
        } else {
          // 4.1.71 (VPA-Linux b346f94): share of all bases
          nbq = 0;
          for (rt::Up f23(ibq, 1, 11); f23.go; f23.next()) {
            nbq += rt::nn(uVPAData::v.TTurn)->score[ibq][4];
          }
          if (nbq <= 0) {
            uptcgraph::SetColor(uptcgraph::White);
          } else if (rt::nn(ue)->qpos * 100 > (i64)nbq * 50) {
            uptcgraph::SetColor(uptcgraph::LightRed);
          } else if (rt::nn(ue)->qpos * 100 > (i64)nbq * 25) {
            uptcgraph::SetColor(uptcgraph::Yellow);
          } else if (rt::nn(ue)->qpos * 100 > (i64)nbq * 10) {
            uptcgraph::SetColor(uptcgraph::LightGreen);
          } else {
            uptcgraph::SetColor(uptcgraph::White);
          }
        }
        uptcgraph::SetTextJustify(uptcgraph::RightText, uptcgraph::TopText);
        uptcgraph::OutTextXY(uScreen::MX0 + 144, 328, rt::cat(rt::lit("@"), rt::sv(uStrF::NStr(rt::nn(ue)->qpos))));
        uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
        no_c = true;
      }
    }
    if (uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today && uVPAData::c.distlock == 0) {
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(uScreen::MX0, 96, rt::PStr<255>(rt::lit("D")));
      uptcgraph::OutTextXY(uScreen::MX0, 128, rt::PStr<255>(rt::lit("O")));
      uptcgraph::OutTextXY(uScreen::MX0, 144, rt::PStr<255>(rt::lit("T")));
      uptcgraph::OutTextXY(uScreen::MX0, 328, rt::PStr<255>(rt::lit("B")));
      if (w16.cHl == 0 && l <= 0) {
        uptcgraph::SetColor(uScreen::c.cBInfo);
        uptcgraph::OutTextXY(uScreen::MX0 + 8, 328, rt::PStr<255>(rt::lit("uild ship")));
      }
      if (l >= 0) {
        if (w16.cHl != 0) {
          uptcgraph::SetColor(uptcgraph::White);
          if (!no_c) {
            uptcgraph::OutTextXY(uScreen::MX0 + 136, 328, rt::PStr<255>(rt::lit("C")));
          }
        } else if (l == 0) {
          uptcgraph::SetColor(uScreen::c.cBInfo);
          uptcgraph::OutTextXY(uScreen::MX0 + 104, 328, rt::PStr<255>(rt::lit("Clone")));
          uptcgraph::SetColor(uptcgraph::White);
          uptcgraph::OutTextXY(uScreen::MX0 + 104, 328, rt::PStr<255>(rt::lit("C")));
        } else {
          uptcgraph::SetColor(uptcgraph::White);
          uptcgraph::OutTextXY(uScreen::MX0 + 48, 328, rt::PStr<255>(rt::lit("C")));
        }
      }
      uptcgraph::SetColor(uScreen::c.cBInfo);
      uptcgraph::OutTextXY(uScreen::MX0, 336, rt::PStr<255>(rt::lit("Buy torps/fighters")));
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(uScreen::MX0 + 16, 336, rt::PStr<255>(rt::lit("y")));
      if (w16.fOp == 0) {
        uptcgraph::SetColor(uScreen::c.cBInfo);
        uptcgraph::OutTextXY(uScreen::MX0, 344, rt::PStr<255>(rt::lit("Fix ship   Recycle")));
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(uScreen::MX0, 344, rt::PStr<255>(rt::lit("F          R")));
      } else if (w16.fOp != 2) {
        uptcgraph::OutTextXY(uScreen::MX0, 344, rt::PStr<255>(rt::lit("F                R")));
      } else {
        uptcgraph::OutTextXY(uScreen::MX0, 344, rt::PStr<255>(rt::lit("R                F")));
      }
      // Display status of object on the act-list.
      if ((uVPAData::v.actlist[number] & uVPAData::LockB) == uVPAData::LockB && uExtFeat::c.ShowCheckMark) {
        uExtFeat::DrawCheckMark(uScreen::SRX - 16, 72, uExtFeat::CheckMarkColor);
      }
    }
  }
  uVPA2::ObjList();
  uExtFeat::ExtFeatInfoDisplayHook();
}

struct DoChooseNumber_F {
  i32 x;
  i32 y;
  i32 len;
  i32 arrow;
  Bool yes_no;
  i32 min_;
  i32 max_;
  i32 initnumber;
  u8 c_;
  i32 what;
  i32 k;
  rt::PStr<16> s;
  i32 DoChooseNumber_r;
  void PutNum() {
    rt::PStr<16> s;
    uScreen::Clear(x, y, x + (i64)len * 8 - 1, (i64)y + 7);
    uptcgraph::SetColor(c_);
    rt::str(rt::fi(what), s);
    uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::sv(s)));
  }
  void BuildStruct(i32 i) {
    what += i;
    what = uAuxF::MaxL(uAuxF::MinL(what, max_), min_);
  }
  i32 run() {
    c_ = uptcgraph::LightGreen;
    what = initnumber;
    do {
      PutNum();
      uptcgraph::SetColor(uptcgraph::Yellow);
      uptcgraph::Line(x, (i64)y + 7, x + (i64)len * 8 - 1, (i64)y + 7);
      if (yes_no) {
        uScreen::Clear(x + (i64)arrow * 8, y, x + (i64)arrow * 8 + 16 - 1, (i64)y + 8);
      }
      do {
        uScreen::ArrowBlink(x + (i64)arrow * 8, y);
      } while (!uKeyboard::KeyPressed());
      uptcgraph::SetColor(uptcgraph::Black);
      uptcgraph::Line(x, (i64)y + 7, x + (i64)len * 8 - 1, (i64)y + 7);
      uScreen::c.ch = uKeyboard::ReadKey();
      switch (uScreen::c.ch) {
      case 19200: {
        BuildStruct(-1);
        break;
      }
      case 19712: {
        BuildStruct(1);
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
        uScreen::c.GetStr1stKey = uScreen::c.ch;
        rt::sassign(s, rt::sv(uScreen::GetStr(x, y, len)));
        if (uScreen::v.GetStrKey == 13) {
          k = uStrF::Value(rt::PStr<20>(rt::sv(s)));
          BuildStruct((i64)k - what);
        }
        break;
      }
      case 15104: {
        what = -999;
        break;
      }
      }
    } while (!((uScreen::c.ch == 13 || uScreen::c.ch == 27) || what == -999));
    DoChooseNumber_r = what;
    return DoChooseNumber_r;
  }
};
i32 DoChooseNumber(i32 x, i32 y, i32 len, i32 arrow, Bool yes_no, i32 min_, i32 max_, i32 initnumber) {
  DoChooseNumber_F f_{x, y, len, arrow, yes_no, min_, max_, initnumber};
  return f_.run();
}

struct MyCalc_F {
  i16 i;
  i16 ls;
  rt::PStr<40> s;
  rt::PStr<40> s2;
  Bool cur;
  i32 t0;
  void DrawCursor(i16 x, i16 y) {
    uptcgraph::SetWriteMode(uptcgraph::XORPut);
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::Line(x, y + 8, x + 7, y + 8);
    uptcgraph::SetWriteMode(uptcgraph::NormalPut);
    cur = !cur;
  }
  // 4.1.80: rewritten - 64 bit numbers with sign (was 16 bit: 300*300=24464), a division by zero is
  // a message (was a run-time error), only Del clears (was every extended key), backspace on the empty
  // field does nothing.  The number typed is always read from the text on the screen.
  struct MyGetNum_F {
    MyCalc_F& up;
    i16 xa;
    i16 ya;
    rt::PStr<40> mych;
    i64 num1;
    i64 num2;
    i64 r;
    Char op;
    i16 opp;
    i16 dy;
    i16 dx;
    rt::PStr<16> err;
    Bool sq;
    rt::PStr<255> MyGetNum_r;
    static constexpr int MaxLen = 17;
    static constexpr double MaxNum = 999999999999.0;
    rt::PStr<40> N2S(i64 n) {
      rt::PStr<40> t;
      rt::PStr<40> N2S_r;
      rt::str(rt::fi(n), t);
      rt::sassign(N2S_r, rt::sv(t));
      return N2S_r;
    }
    void GetNums() {
      i16 c_;
      num1 = 0;
      num2 = 0;
      if (op == 0x00) {
        rt::val(rt::sv(mych), num2, c_);
        if (c_ != 0) {
          num2 = 0;
        }
      } else {
        rt::val(rt::sv(rt::copy(rt::sv(mych), 1, opp - 1)), num1, c_);
        if (c_ != 0) {
          num1 = 0;
        }
        rt::val(rt::sv(rt::copy(rt::sv(mych), opp + 1, 40)), num2, c_);
        if (c_ != 0) {
          num2 = 0;
        }
      }
    }
    void ShowLine() {
      uptcgraph::Bar(xa, ya, xa + dx, ya + dy);
      uptcgraph::OutTextXY(xa, ya, rt::PStr<255>(rt::sv(mych)));
      up.ls = mych.len;
    }
    void ClearAll() {
      mych.len = 0;
      op = 0x00;
      opp = 0;
    }
    rt::PStr<255> run() {
      dy = 40;
      dx = uScreen::SRX - xa;
      up.ls = 0;
      ClearAll();
      do {
        up.cur = uAuxF::Off;
        up.t0 = uAuxF::Timer();
        while (!uKeyboard::KeyPressed()) {
          if (uAuxF::Timer() > (i64)up.t0 + 1) {
            up.DrawCursor(xa + up.ls * 8, ya);
            up.t0 = uAuxF::Timer();
          }
        }
        if (up.cur) {
          up.DrawCursor(xa + up.ls * 8, ya);
        }
        uScreen::c.ch = uKeyboard::ReadKey();
        switch (uScreen::c.ch) {
        case 48 ... 57: {
          if (mych.len < MaxLen) {
            rt::sassign(mych, rt::cat(rt::sv(mych), rt::chs((Char)uScreen::c.ch)));
            ShowLine();
          }
          break;
        }
        // backspace
        case 8: {
          if (!rt::empty(mych)) {
            if (op != 0x00 && opp == mych.len) {
              op = 0x00;
              opp = 0;
            }
            rt::del(mych, mych.len, 1);
            ShowLine();
          }
          break;
        }
        case 43: case 45: case 42: case 47: {
          if (mych.len < MaxLen) {
            if (op == 0x00 && rt::cmp(rt::sv(mych), rt::lit("-")) != 0) {
              if (rt::empty(mych) && uScreen::c.ch != 45) {
                rt::sassign(mych, rt::lit("0"));
              }
              if (!rt::empty(mych)) {
                op = (Char)uScreen::c.ch;
                opp = mych.len + 1;
              }
              // else the sign of the first number
              rt::sassign(mych, rt::cat(rt::sv(mych), rt::chs((Char)uScreen::c.ch)));
              ShowLine();
            } else if (uScreen::c.ch == 45 && opp == mych.len && op != 0x00) {
              // sign of the second number
              rt::sassign(mych, rt::cat(rt::sv(mych), rt::lit("-")));
              ShowLine();
            }
          }
          break;
        }
        case 13: case 61: case 115: {
          sq = uScreen::c.ch == 115;
          if (sq || op != 0x00) {
            GetNums();
            err.len = 0;
            r = 0;
            if (sq) {
              if (num2 < 0) {
                rt::sassign(err, rt::lit("no square root"));
              } else {
                r = rt::round_(rt::sqrt_((double)num2));
              }
            } else {
              switch (op) {
              case '+': {
                r = (i64)num1 + num2;
                break;
              }
              case '-': {
                r = (i64)num1 - num2;
                break;
              }
              case '*': {
                if ((double)rt::fabs_(1.0f * (float)num1 * (float)num2) > 999999999999.0) {
                  rt::sassign(err, rt::lit("too large"));
                } else {
                  r = (i64)num1 * num2;
                }
                break;
              }
              case '/': {
                if (num2 == 0) {
                  rt::sassign(err, rt::lit("division by 0"));
                } else {
                  r = rt::idiv(num1, num2);
                }
                break;
              }
              }
            }
            if ((double)rt::fabs_(1.0f * (float)r) > 999999999999.0) {
              rt::sassign(err, rt::lit("too large"));
            }
            ShowLine();
            if (!rt::empty(err)) {
              uptcgraph::OutTextXY(xa, ya + 16, rt::PStr<255>(rt::sv(err)));
            } else {
              if (sq) {
                uptcgraph::OutTextXY(xa, ya + 16, rt::cat(rt::lit("sqrt "), rt::sv(N2S(num2))));
              } else {
                uptcgraph::OutTextXY(xa + 16, ya + 16, rt::PStr<255>(rt::sv(N2S(num1))));
                uptcgraph::OutTextXY(xa, ya + 24, rt::cat(rt::chs(op), rt::lit(" "), rt::sv(N2S(num2))));
              }
              uptcgraph::OutTextXY(xa, ya + 32, rt::cat(rt::lit("= "), rt::sv(N2S(r))));
              ClearAll();
              rt::sassign(mych, rt::sv(N2S(r)));
              uptcgraph::Bar(xa, ya, xa + dx, ya + 8);
              uptcgraph::OutTextXY(xa, ya, rt::PStr<255>(rt::sv(mych)));
              up.ls = mych.len;
            }
          }
          break;
        }
        // DEL
        case 21248: {
          ClearAll();
          ShowLine();
          break;
        }
        }
      } while (!(uScreen::c.ch == 27));
      // enter
      rt::sassign(MyGetNum_r, rt::sv(mych));
      return MyGetNum_r;
    }
  };
  rt::PStr<255> MyGetNum(i16 xa, i16 ya) {
    MyGetNum_F f_{*this, xa, ya};
    return f_.run();
  }
  void run() {
    uScreen::WriteFreeMem();
    uScreen::MouseOff();
    uMouse::c.MouseDisabled = true;
    uScreen::Clear(uScreen::MX0, 70, uScreen::SRX, 479);
    uptcgraph::OutTextXY(uScreen::MX0, 72, rt::PStr<255>(rt::lit("My Calculator")));
    uptcgraph::OutTextXY(uScreen::MX0, 80, rt::PStr<255>(rt::lit("=============")));
    uptcgraph::OutTextXY(uScreen::MX0, 88, rt::PStr<255>(rt::lit("ESC = to end")));
    uptcgraph::OutTextXY(uScreen::MX0, 104, rt::PStr<255>(rt::lit("Operators:")));
    uptcgraph::OutTextXY(uScreen::MX0, 112, rt::PStr<255>(rt::lit("-----------")));
    uptcgraph::OutTextXY(uScreen::MX0, 120, rt::PStr<255>(rt::lit("+ - * /")));
    uptcgraph::OutTextXY(uScreen::MX0, 128, rt::PStr<255>(rt::lit("s - Square Root")));
    uptcgraph::OutTextXY(uScreen::MX0, 136, rt::PStr<255>(rt::lit("Del - Clear")));
    // 4.1.80
    uptcgraph::OutTextXY(uScreen::MX0, 144, rt::PStr<255>(rt::lit("Multiply lay with")));
    // 1.0.22: Quantum where the game has it, price of a torpedo
    const Bool quantum = uVPAData::v.Addon.NU && uNuGame::NuSetOn(rt::AStr(rt::lit("quantumtorpedos")));
    const i16 low = quantum ? 8 : 0;
    // 1.0.27: names and prices in columns
    int nw = 0, cw = 0;
    for (int i = 1; i <= (quantum ? 11 : 10); ++i) {
      rt::PStr<255> nm(rt::sv(uVPAData::TorpName(i)));
      uStrF::Trim(nm);
      nw = std::max(nw, (int)(u8)nm[0]);
      nm = rt::PStr<255>(rt::sv(uStrF::NStr(uVPAData::v.Torps[i].cost)));
      cw = std::max(cw, (int)(u8)nm[0]);
    }
    const Bool wide = uScreen::SRX - uScreen::MX0 >= (7 + nw + 8 + 1 + cw + 6) * 8 - 1;
    uptcgraph::OutTextXY(uScreen::MX0, 240 + low, rt::PStr<255>(rt::lit("Multiply sweep w.")));
    for (rt::Up f24(i, 1, quantum ? 11 : 10); f24.go; f24.next()) {
      rt::str(rt::fr((double)(i * i) * ((double)uVPAData::c.UnitsPerTorpRate[uVPAData::v.player] / 100.0), 4, 0), s);
      rt::PStr<255> nm(rt::sv(uVPAData::TorpName(i)));
      uStrF::Trim(nm);
      while ((u8)nm[0] < nw) {
        rt::sassign(nm, rt::cat(rt::sv(nm), rt::lit(" ")));
      }
      rt::PStr<255> co(rt::sv(uStrF::NStr(uVPAData::v.Torps[i].cost)));
      while ((u8)co[0] < cw) {
        rt::sassign(co, rt::cat(rt::lit(" "), rt::sv(co)));
      }
      uptcgraph::OutTextXY(uScreen::MX0, 144 + i * 8, rt::cat(rt::sv(s), rt::lit(" ^ "), rt::sv(nm), rt::sv(wide ? rt::PStr<16>(rt::lit(" (Torp. $")) : rt::PStr<16>(rt::lit(" ($"))), rt::sv(co), rt::sv(wide ? rt::PStr<16>(rt::lit(" each)")) : rt::PStr<16>(rt::lit(")")))));
      if (i == 11) {
        break;
      }
      rt::str(rt::frs((float)((i64)(i * i) * uVPAData::c.SweepRate) * 1.0f, 4, 0), s);
      rt::str(rt::frs((float)((i64)(i * i) * uVPAData::c.WebSweepRate) * 1.0f, 4, 0), s2);
      uptcgraph::OutTextXY(uScreen::MX0, 240 + low + i * 8, rt::cat(rt::sv(s), rt::lit("/"), rt::sv(s2), rt::lit(" ^ "), rt::sv(uVPAData::v.Beams[i].name)));
    }
    MyGetNum(uScreen::MX0, 336 + low);
    uScreen::NewMenu();
    uMouse::c.MouseDisabled = false;
    uScreen::MouseOn();
    uScreen::c.ch = 1;
  }
};
void MyCalc() {
  MyCalc_F f_{};
  f_.run();
}

// No use anymore....
// procedure SimGA;
// type  NArray = array[0..3,0..9] of int;
// var dp, i : int;
// num, df, af, GAMin, GAmax, ar, dr, GARem, GA, calc : long;
// a : NArray;
// {
// procedure AdvChooseNumber(var a :long);
// a - Array [Counter,Data]
// [0,0]  : Length of array [1..x]
// [0,1]  : Index
// [x,1]  : Data of variable x
// [x,2]  : Min
// [x,3]  : Max
// [x,4]  : Init Number
// [x,5]  : X-Pos on Screen
// [x,6]  : Y-Pos on Screen
// [x,7]  : length
// [x,8]  : arrow
// [x,9]  : yes=1, no=0
// x=1: Colonists
// x=2: Defense
// x=3: New Colonists}
// procedure AdvChooseNumber(var a : NArray);
// {
// a - Array [Counter,Data]
// [0,0]  : Length of array [1..x]
// [0,1]  : Index
// [x,1]  : Data of variable x
// [x,2]  : Min
// [x,3]  : Max
// [x,4]  : Init Number
// [x,5]  : X-Pos on Screen
// [x,6]  : Y-Pos on Screen
// [x,7]  : length
// [x,8]  : arrow
// [x,9]  : yes=1, no=0
// Old Data
// x,y,len,arrow: long; yes_no : Boolean; min_,max_,initnumber : long):long;
// line - number of digits to underline
// }
// var
// x,y,len,arrow,yes_no,min_,max_,what : long;
// k       : long;
// s       : string[16];
// procedure PutNum;
// var
// s       : string[16];
// begin
// Clear(x,y,x+len*8-1,y+7);
// SetColor(LightGreen);
// Str(what,s);
// OutTextXY(x,y,s);
// end;
// procedure BuildStruct(i: int);
// begin
// inc(what,i);
// a[a[0,1],1]:=max(min(what,max_),min_);
// end;
// begin
// if a[0,1] > a[0,0] then exit; {Out of limits}
// Min_ := a[a[0,1],2];
// Max_ := a[a[0,1],3];
// what := a[a[0,1],1];
// x := a[a[0,1],5];
// y := a[a[0,1],6];
// len := a[a[0,1],7];
// arrow := a[a[0,1],8];
// yes_no := a[a[0,1],9];
// PutNum;
// SetColor(Yellow);
// Line(x,y+7,x+len*8-1,y+7);
// if (yes_no>0) then Clear(x+arrow*8,y,x+arrow*8+16-1,y+8);
// repeat ArrowBlink(x+arrow*8,y) until KeyPressed;
// SetColor(Black);
// Line(x,y+7,x+len*8-1,y+7);
// ch:=ReadKey;
// a[a[0,1],4] := ch;
// case ch of
// $4B00   : BuildStruct(-1);
// $4D00   : BuildStruct(1);
// $7300   : BuildStruct(-10);
// $7400   : BuildStruct(10);
// $9B00   : BuildStruct(-100);
// $9D00   : BuildStruct(100);
// ord('0')..ord('9')      : begin
// GetStr1stKey:=ch;
// s:=GetStr(x,y,len);
// if GetStrKey=13 then
// begin
// k:=Value(s);
// BuildStruct(k-what);
// end;
// end;
// end;
// end;
// procedure CalcResult;
// begin
// with lplan^ do begin
// if (colonists>50) then dp:=50+trunc(sqrt(colonists-50))
// else if (colonists>0) then dp:=colonists
// else dp:=0;
// df:=long(GroundDefenseFactor[owner]);
// af:=long(GroundKillFactor[player]);
// GAmin:=long(Ceil(colonists*(df/af)));
// GAmax:=long(Ceil(colonists*df*((1+dp/20.0)/af)));     {Quapla Formula changed}
// ar := long(a[1,1]*af); {??}
// dr := long(trunc (colonists * df*((1+a[2,1]/20.0))));
// if (ar>dr) then GARem := long(TRound((ar-dr)/af))
// else GARem := long(TRound((ar-dr)/df));
// GA := long(Ceil(colonists*df*((1+a[2,1]/20.0)/af)));
// calc := GARem; {Only this calculated yet}
// end;
// end;
// procedure ShowResults;
// begin
// Clear(MX0,184+8*8,SRX,358);
// setcolor(green);
// if a[1,1] >= 0 then OutTextXY(MX0,184+8*8,'Colonists : '+Nstr0(a[1,1]));
// if a[2,1] >= 0 then begin
// OutTextXY(MX0,184+9*8,'Defense P : ');
// if (a[2,1]>dp) then setcolor(red);
// OutTextXY(MX0+8*12,184+9*8,Nstr0(a[2,1]));
// if (a[2,1]>dp) then setcolor(green);
// end;
// if a[3,1] >= 0 then OutTextXY(MX0,184+10*8,'New Clans : '+Nstr0(a[3,1]));
// OutTextXY(MX0,184+12*8,'A-Clans   : '+Nstr0(ar));
// OutTextXY(MX0,184+13*8,'D-Clans   : '+Nstr0(dr));
// OutTextXY(MX0,184+14*8,'Cal-AForce: '+Nstr0(GA));
// OutTextXY(MX0,184+16*8,'Attack-DP-Remain');
// OutTextXY(MX0,184+18*8,'show new owner:');
// { Calclulate Attack Force }
// if (calc<0) then begin
// SetColor(lightred);
// OutTextXY(MX0,184+19*8,copy(RaceName[lplan^.owner],1,10)+': '+Nstr0(minL(calc*(-1),lplan^.colonists)));
// end else if (GARem>0) then OutTextXY(MX0,184+19*8,copy(RaceName[player],1,10)+': '+Nstr0(calc))
// else begin
// SetColor(Yellow);
// OutTextXY(MX0,184+19*8,'unowned Planet');
// end;
// setcolor(white);
// OutTextXY(MX0,184+16*8,'A');
// OutTextXY(MX0+8*8,184+16*8,'P');
// OutTextXY(MX0+8*10,184+16*8,'R');
// end;
// begin
// MouseOff;
// Calc := 0;
// for i := 1 to 3 do begin   {Initialize Data}
// a[i,1] := 0;
// a[i,2] := 0;
// a[i,3] := 9999;
// a[i,4] := 0;
// a[i,5] := MX0+8*12;
// a[i,6] := 184+8*8+(i-1)*8;
// a[i,7] := 4;
// a[i,8] := -2;
// a[i,9] := 1;
// end;
// a[0,0] := 3; a[0,1] := 1; a[3,1] := -1; a[2,3] := 999;
// Clear(MX0,184,SRX,358);
// CalcResult;
// ShowResults;
// setcolor(green);
// OutTextXY(MX0,184,'Ground Attack Sim');
// OutTextXY(MX0,184+1*8,'===============ESC');
// OutTextXY(MX0,184+3*8,'Colonists : '+Nstr0(lplan^.colonists));
// OutTextXY(MX0,184+4*8,'Max. Def. : '+Nstr0(dp));
// OutTextXY(MX0,184+5*8,'Min-AForce: '+Nstr0(GAmin));
// OutTextXY(MX0,184+6*8,'Max-AForce: '+Nstr0(GAmax));
// repeat
// AdvChooseNumber(a);
// Case a[a[0,1],4] of
// $3B00   : begin
// helpscr:=5;
// Help;
// DrawMap(yes);
// helpscr:=0;
// {Exit Identifier for Help in Function}
// end;
// $4800   : begin
// repeat
// dec(a[0,1],1);
// if a[0,1]<1 then a[0,1] := a[0,0]; {Identifier for UP in Function}
// until (a[a[0,1],1]>=0);
// end;
// $5000   : begin
// repeat
// inc(a[0,1],1);
// if a[0,1]>a[0,0] then a[0,1] := 1; {Identifier for UP in Function}
// until (a[a[0,1],1]>=0);
// end;
// ord ('a') : begin
// if a[1,1] <= 0 then a[1,1] := 0;
// if a[2,1] <= 0 then a[2,1] := 0;
// a[3,1] := -1;
// a[0,1] := 1;
// end;
// ord ('p') : begin
// a[1,1] := -1;
// if a[2,1] <= 0 then a[2,1] := 0;
// if a[3,1] <= 0 then a[3,1] := 0;
// a[0,1] := 2;
// end;
// ord ('r') : begin
// if a[1,1] <= 0 then a[1,1] := 0;
// a[2,1] := -1;
// if a[3,1] <= 0 then a[3,1] := 0;
// a[0,1] := 3;
// end;
// end;
// CalcResult;
// ShowResults;
// until (a[a[0,1],4] in [27]);
// {force:=number or LockS;}
// ForceKey:=13;
// MouseOn;
// end;
void SimOwnGroundAttack() {
  do {
    ++uVPAData::c.iRace;
    if (uVPAData::c.iRace > 11) {
      uVPAData::c.iRace = 0;
    }
  } while (!!(uVPAData::c.iRace == uVPAData::v.player));
  uVPA4::PlanetInfo();
}

struct SimGroundAttack_F {
  u8 Input;
  i16 dp;
  i16 i;
  i32 num;
  i32 df;
  i32 af;
  i32 GAMin;
  i32 GAmax;
  i32 ar;
  i32 dr;
  i32 GARem;
  i32 GA;
  i32 calc;
  uVPA4::NArray a;
  // a - Array [Counter,Data]
  // [0,0]  : Length of array [1..x]
  // [0,1]  : Index
  // [x,1]  : Data of variable x
  // [x,2]  : Min
  // [x,3]  : Max
  // [x,4]  : Init Number
  // [x,5]  : X-Pos on Screen
  // [x,6]  : Y-Pos on Screen
  // [x,7]  : length
  // [x,8]  : arrow
  // [x,9]  : yes=1, no=0
  // x=1: Colonists
  // x=2: Defense
  // x=3: New Colonists
  struct AdvChooseNumber_F {
    SimGroundAttack_F& up;
    uVPA4::NArray& a;
    i16 x;
    i16 y;
    i16 len;
    i16 arrow;
    i16 yes_no;
    i16 min_;
    i16 max_;
    i16 what;
    i32 k;
    rt::PStr<16> s;
    void PutNum() {
      rt::PStr<16> s;
      uScreen::Clear(x, y, x + len * 8 - 1, y + 7);
      uptcgraph::SetColor(uptcgraph::LightGreen);
      rt::str(rt::fi(what), s);
      uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::sv(s)));
    }
    void BuildStruct(i16 i) {
      what += i;
      a[a[0][1]][1] = uAuxF::Max(uAuxF::Min(what, max_), min_);
    }
    void run() {
      if (a[0][1] > a[0][0]) {
        return;
      }
      // Out of limits
      min_ = a[a[0][1]][2];
      max_ = a[a[0][1]][3];
      what = a[a[0][1]][1];
      x = a[a[0][1]][5];
      y = a[a[0][1]][6];
      len = a[a[0][1]][7];
      arrow = a[a[0][1]][8];
      yes_no = a[a[0][1]][9];
      PutNum();
      uptcgraph::SetColor(uptcgraph::Yellow);
      uptcgraph::Line(x, y + 7, x + len * 8 - 1, y + 7);
      if (yes_no > 0) {
        uScreen::Clear(x + arrow * 8, y, x + arrow * 8 + 16 - 1, y + 8);
      }
      do {
        uScreen::ArrowBlink(x + arrow * 8, y);
      } while (!uKeyboard::KeyPressed());
      uptcgraph::SetColor(uptcgraph::Black);
      uptcgraph::Line(x, y + 7, x + len * 8 - 1, y + 7);
      uScreen::c.ch = uKeyboard::ReadKey();
      a[a[0][1]][4] = uScreen::c.ch;
      switch (uScreen::c.ch) {
      case 19200: {
        BuildStruct(-1);
        break;
      }
      case 19712: {
        BuildStruct(1);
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
        uScreen::c.GetStr1stKey = uScreen::c.ch;
        rt::sassign(s, rt::sv(uScreen::GetStr(x, y, len)));
        if (uScreen::v.GetStrKey == 13) {
          k = uStrF::Value(rt::PStr<20>(rt::sv(s)));
          BuildStruct((i64)k - what);
        }
        break;
      }
      }
    }
  };
  void AdvChooseNumber(uVPA4::NArray& a) {
    AdvChooseNumber_F f_{*this, a};
    f_.run();
  }
  void run() {
    calc = 0;
    for (rt::Up f25(i, 1, 2); f25.go; f25.next()) {
      // Initialize Data
      a[i][2] = 0;
      a[i][4] = 0;
      a[i][8] = -2;
      a[i][9] = 1;
    }
    a[0][0] = 2;
    a[0][1] = Input;
    a[1][1] = uVPAData::c.iColo;
    a[2][1] = uVPAData::c.iDefense;
    a[1][3] = 9999;
    a[2][3] = 999;
    a[1][5] = uScreen::MX0 + 112;
    a[2][5] = uScreen::MX0 + 88;
    a[1][6] = 200;
    a[2][6] = 248;
    a[1][7] = 4;
    a[2][7] = 3;
    do {
      AdvChooseNumber(a);
      switch (a[a[0][1]][4]) {
      case 15104: {
        uScreen::c.helpscr = 5;
        uScreen::Help();
        uVPA2::DrawMap(uAuxF::Yes);
        uScreen::c.helpscr = 0;
        break;
      }
      case 18432: {
        a[0][1] -= 1;
        if (a[0][1] < 1) {
          a[0][1] = a[0][0];
        }
        break;
      }
      case 20480: {
        a[0][1] += 1;
        if (a[0][1] > a[0][0]) {
          a[0][1] = 1;
        }
        break;
      }
      }
      uVPAData::c.iColo = a[1][1];
      uVPAData::c.iDefense = a[2][1];
      uVPA4::PlanetInfo();
    } while (!rt::in(a[a[0][1]][4], {{27,27}, {13,13}}));
  }
};
void SimGroundAttack(u8 Input) {
  SimGroundAttack_F f_{Input};
  f_.run();
}

i16 GetTeleportDataTX(i16 pl, u8& mineral, i16& data) {
  i16 i;
  i16 p_;
  u8 j;
  i16 GetTeleportDataTX_r;
  GetTeleportDataTX_r = 0;
  {
    auto& w17 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    if (w17.planet[pl] == nullptr || rt::nn(w17.planet[pl])->when != uVPAData::v.turn) {
      return GetTeleportDataTX_r;
    }
    // No Planet/This turn
    if (w17.base[pl] == nullptr && rt::nn(w17.planet[pl])->build == 0) {
      return GetTeleportDataTX_r;
    }
    // No base built
    p_ = uVPAData::v.player;
    if (p_ > 20) {
      p_ -= 20;
    }
    // while Buildbase player+=20
    if (rt::nn(w17.planet[pl])->owner == p_ && uVPAData::FCPre(rt::nn(w17.planet[pl])->fcode, 'T', 'X')) {
      for (rt::Up f26(j, 1, 7); f26.go; f26.next()) {
        if (rt::nn(w17.planet[pl])->fcode[3] == uVPAData::c.TPFCode[j]) {
          GetTeleportDataTX_r = -1;
          mineral = j;
          for (rt::Up f27(i, 1, uVPACC::NUM_PLANETS); f27.go; f27.next()) {
            if (w17.planet[i] != nullptr && rt::nn(w17.planet[i])->owner == p_ && rt::nn(w17.planet[i])->when == uVPAData::v.turn && uVPAData::FCPre(rt::nn(w17.planet[i])->fcode, 'R', 'X') && rt::nn(w17.planet[i])->fcode[3] == rt::nn(w17.planet[pl])->fcode[3]) {
              if (w17.base[i] == nullptr) {
                if (rt::nn(w17.planet[i])->build == 0) {
                  continue;
                }
              }
              // next one...
              switch (mineral) {
              case 1: {
                data = rt::nn(w17.planet[pl])->colonists / 5;
                break;
              }
              case 2: {
                data = rt::nn(w17.planet[pl])->N / 5;
                break;
              }
              case 3: {
                data = rt::nn(w17.planet[pl])->T / 5;
                break;
              }
              case 4: {
                data = rt::nn(w17.planet[pl])->D / 5;
                break;
              }
              case 5: {
                data = rt::nn(w17.planet[pl])->M / 5;
                break;
              }
              case 6: {
                data = rt::nn(w17.planet[pl])->supplies / 5;
                break;
              }
              case 7: {
                data = rt::nn(w17.planet[pl])->funds / 5;
                break;
              }
              }
              GetTeleportDataTX_r = i;
              return GetTeleportDataTX_r;
            }
          }
        }
      }
    }
  }
  return GetTeleportDataTX_r;
}

i16 GetTeleportDataRX(i16 pl, u8& mineral, i16& data) {
  i16 i;
  i16 p_;
  i16 count;
  u8 j;
  i16 GetTeleportDataRX_r;
  GetTeleportDataRX_r = 0;
  count = 0;
  {
    auto& w18 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    if (w18.planet[pl] == nullptr || rt::nn(w18.planet[pl])->when != uVPAData::v.turn) {
      return GetTeleportDataRX_r;
    }
    if (w18.base[pl] == nullptr) {
      if (rt::nn(w18.planet[pl])->build == 0) {
        return GetTeleportDataRX_r;
      }
    }
    // No base built
    p_ = uVPAData::v.player;
    if (p_ > 20) {
      p_ -= 20;
    }
    // while Buildbase player+=20
    if (rt::nn(w18.planet[pl])->owner == p_ && uVPAData::FCPre(rt::nn(w18.planet[pl])->fcode, 'R', 'X')) {
      for (rt::Up f28(j, 1, 7); f28.go; f28.next()) {
        if (rt::nn(w18.planet[pl])->fcode[3] == uVPAData::c.TPFCode[j]) {
          mineral = j;
          data = 0;
          for (rt::Up f29(i, 1, pl - 1); f29.go; f29.next()) {
            if (w18.planet[i] != nullptr && rt::nn(w18.planet[i])->owner == p_ && rt::cmp(rt::sv(rt::nn(w18.planet[pl])->fcode), rt::sv(rt::nn(w18.planet[i])->fcode)) == 0 && rt::nn(w18.planet[i])->when == uVPAData::v.turn && (w18.base[i] != nullptr || (rt::nn(w18.planet[i])->build == 1 && w18.base[i] == nullptr))) {
              count = -2;
              GetTeleportDataRX_r = count;
              return GetTeleportDataRX_r;
            }
          }
          // RX with lower ID
          if (count == -2) {
            return GetTeleportDataRX_r;
          }
          count = 0;
          for (rt::Up f30(i, 1, uVPACC::NUM_PLANETS); f30.go; f30.next()) {
            if (w18.planet[i] != nullptr && rt::nn(w18.planet[i])->owner == p_ && rt::nn(w18.planet[i])->when == uVPAData::v.turn && uVPAData::FCPre(rt::nn(w18.planet[i])->fcode, 'T', 'X') && rt::nn(w18.planet[i])->fcode[3] == rt::nn(w18.planet[pl])->fcode[3] && (w18.base[i] != nullptr || (rt::nn(w18.planet[i])->build == 1 && w18.base[i] == nullptr))) {
              // this one...
              switch (mineral) {
              case 1: {
                data += rt::nn(w18.planet[i])->colonists / 5;
                break;
              }
              case 2: {
                data += rt::nn(w18.planet[i])->N / 5;
                break;
              }
              case 3: {
                data += rt::nn(w18.planet[i])->T / 5;
                break;
              }
              case 4: {
                data += rt::nn(w18.planet[i])->D / 5;
                break;
              }
              case 5: {
                data += rt::nn(w18.planet[i])->M / 5;
                break;
              }
              case 6: {
                data += rt::nn(w18.planet[i])->supplies / 5;
                break;
              }
              case 7: {
                data += rt::nn(w18.planet[i])->funds / 5;
                break;
              }
              }
              count += 1;
            }
          }
          if (count == 0) {
            count = -1;
          }
        }
      }
    }
  }
  GetTeleportDataRX_r = count;
  return GetTeleportDataRX_r;
}

void GetTeleport(i16 PlanN) {
  i16 i;
  i16 ii;
  i16 col;
  i16 pla;
  i16 amo;
  i32 j;
  u8 c_;
  uVPAData::fcstr fc;
  uVPAData::fcstr fcsave;
  rt::PStr<255> s;
  rt::PStr<255> ss;
  if ((rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[PlanN] == nullptr || rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[PlanN])->when != uVPAData::v.turn) || (rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[PlanN])->build == 0 && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[PlanN] == nullptr)) {
    return;
  }
  uScreen::MouseOff();
  uScreen::NewMenu();
  uVPAData::UnLockReservedMemory(uScreen::MenuSize(uScreen::MX0 - 112, 354, uScreen::SRX - 8, 15, uAuxF::Yes));
  {
    auto& w19 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[PlanN]));
    fcsave = w19.fcode;
    // TX-Codes
    fc[1] = 'T';
    fc[2] = 'X';
    for (rt::Up f31(i, 1, 7); f31.go; f31.next()) {
      fc[3] = uVPAData::c.TPFCode[i];
      rt::sassign(s, rt::cat(rt::sv(fc), rt::lit(": ")));
      w19.fcode = fc;
      pla = uVPA4::GetTeleportDataTX(PlanN, c_, amo);
      if (pla > 0) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("Send "), rt::sv(rt::copy(rt::cat(rt::lit("   "), rt::sv(uStrF::NStr0(amo))), rt::length(uStrF::NStr0(amo)), 4)), rt::chs(uVPAData::c.TPFCode[c_])));
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" -> #"), rt::sv(rt::copy(rt::cat(rt::lit("  "), rt::sv(uStrF::NStr(pla))), rt::length(uStrF::NStr(pla)), 3)), rt::lit(" : ")));
        j = amo;
        uVPA4::GetTeleportDataRX(pla, c_, amo);
        rt::sassign(s, rt::cat(rt::sv(s), rt::sv(rt::copy(rt::cat(rt::lit("   "), rt::sv(uStrF::NStr0(amo))), rt::length(uStrF::NStr0(amo)), 4)), rt::chs(uVPAData::c.TPFCode[c_])));
        col = uptcgraph::White;
      } else if (pla < 0) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("     no RX"), rt::chs(fc[3])));
        j = 0;
        col = uptcgraph::LightGray;
      }
      if (rt::cmp(rt::sv(fc), rt::sv(fcsave)) == 0) {
        col = uptcgraph::Green;
      }
      uScreen::AddMenuItem(rt::PStr<50>(rt::sv(s)), col, uAuxF::No);
    }
    // RX-Rodes
    fc[1] = 'R';
    for (rt::Up f32(i, 1, 7); f32.go; f32.next()) {
      fc[3] = uVPAData::c.TPFCode[i];
      rt::sassign(s, rt::cat(rt::sv(fc), rt::lit(": ")));
      w19.fcode = fc;
      pla = uVPA4::GetTeleportDataRX(PlanN, c_, amo);
      if (pla > 0) {
        col = uptcgraph::White;
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("Get  "), rt::sv(rt::copy(rt::cat(rt::lit("   "), rt::sv(uStrF::NStr0(amo))), rt::length(uStrF::NStr0(amo)), 4)), rt::chs(fc[3]), rt::lit(" <- "), rt::sv(rt::copy(rt::cat(rt::lit("  "), rt::sv(uStrF::NStr(pla))), rt::length(uStrF::NStr(pla)), 3)), rt::lit("^ ")));
        switch (i) {
        case 1: {
          j = (i64)w19.colonists + amo;
          break;
        }
        case 2: {
          j = (i64)w19.N + amo;
          break;
        }
        case 3: {
          j = (i64)w19.T + amo;
          break;
        }
        case 4: {
          j = (i64)w19.D + amo;
          break;
        }
        case 5: {
          j = (i64)w19.M + amo;
          break;
        }
        case 6: {
          j = (i64)w19.supplies + amo;
          break;
        }
        case 7: {
          j = (i64)w19.funds + amo;
          break;
        }
        }
        rt::sassign(ss, rt::cat(rt::lit(": "), rt::sv(rt::copy(rt::cat(rt::lit("   "), rt::sv(uStrF::NStr0(j))), rt::length(uStrF::NStr0(j)), 4)), rt::chs(uVPAData::c.TPFCode[i])));
        for (rt::Up f33(ii, PlanN + 1, uVPACC::NUM_PLANETS); f33.go; f33.next()) {
          pla = uVPA4::GetTeleportDataRX(ii, c_, amo);
          if (pla == -2 && c_ == i) {
            rt::sassign(ss, rt::cat(rt::lit("-> #"), rt::sv(rt::copy(rt::cat(rt::lit("  "), rt::sv(uStrF::NStr(ii))), rt::length(uStrF::NStr(ii)), 3))));
            col = uptcgraph::LightRed;
            break;
          }
        }
        rt::sassign(s, rt::cat(rt::sv(s), rt::sv(ss)));
      } else if (pla == 0) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("     no valid RX"), rt::chs(fc[3])));
        col = uptcgraph::LightGray;
      } else if (pla == -1) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("     no TX"), rt::chs(fc[3])));
        col = uptcgraph::LightGray;
      } else {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("     ID is too high")));
        col = uptcgraph::LightGray;
      }
      if (rt::cmp(rt::sv(fc), rt::sv(fcsave)) == 0) {
        col = uptcgraph::Green;
      }
      uScreen::AddMenuItem(rt::PStr<50>(rt::sv(s)), col, uAuxF::No);
    }
    uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Reset FCode <-> ESC to exit")), uptcgraph::Yellow, uAuxF::No);
    w19.fcode = fcsave;
  }
  uScreen::ChooseMenu(uScreen::MX0 - 112, 354, uScreen::MX0 - 112, uScreen::SRX - 8, 15, uptcgraph::White, uptcgraph::Yellow, 1, uAuxF::No, uAuxF::Yes, -1);
  if (uScreen::v.MenuKey != 27) {
    if (uScreen::v.MenuValue == 15) {
      rt::cassign(fc, rt::lit("QPL"));
    } else {
      if (uScreen::v.MenuValue < 8) {
        fc[1] = 'T';
      } else {
        uScreen::v.MenuValue -= 7;
        fc[1] = 'R';
      }
      fc[2] = 'X';
      fc[3] = uVPAData::c.TPFCode[uScreen::v.MenuValue];
    }
    rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[PlanN])->fcode = fc;
    uVPAData::ChangeData(uVPAData::Pl, PlanN);
    uVPA4::PlanetInfo();
  }
  uScreen::NewMenu();
  uVPAData::LockReservedMemory();
  uScreen::MouseOn();
}

void ShowTeleport() {
  i16 pla;
  i16 amo;
  i16 count;
  i16 line;
  u8 c_;
  u8 c2;
  uScreen::MouseOff();
  uScreen::NewMenu();
  uVPAData::UnLockReservedMemory(uScreen::MenuSize(uScreen::MX0, 100, uScreen::MX0 + 136, 30, uAuxF::Yes));
  line = 1;
  uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Teleport-Info")), uptcgraph::White, uAuxF::No);
  uScreen::AddMenuItem(rt::PStr<50>(rt::lit("TAB   to zoom")), uptcgraph::White, uAuxF::No);
  uScreen::AddMenuItem(rt::PStr<50>(rt::lit("SPACE to center")), uptcgraph::White, uAuxF::No);
  for (rt::Up f34(c2, 1, 7); f34.go; f34.next()) {
    uScreen::AddMenuItem(rt::PStr<50>(rt::lit("- - - - - - -")), uptcgraph::White, uAuxF::No);
    uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("TX"), rt::chs(uVPAData::c.TPFCode[c2]), rt::lit(" / RX"), rt::chs(uVPAData::c.TPFCode[c2]))), uptcgraph::Yellow, uAuxF::No);
    for (rt::Up f35(count, 1, uVPACC::NUM_PLANETS); f35.go; f35.next()) {
      pla = uVPA4::GetTeleportDataTX(count, c_, amo);
      if (c_ == c2) {
        if (pla > 0) {
          uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("#"), rt::sv(rt::copy(rt::cat(rt::lit("  "), rt::sv(uStrF::NStr(count))), rt::length(uStrF::NStr(count)), 3)), rt::lit("  -> "), rt::sv(rt::copy(rt::cat(rt::lit("    "), rt::sv(uStrF::NStr0(amo))), rt::length(uStrF::NStr0(amo)), 5)), rt::chs(uVPAData::c.TPFCode[c_]))), uptcgraph::Magenta, uAuxF::No);
        } else if (pla == -1) {
          uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("#"), rt::sv(rt::copy(rt::cat(rt::lit("  "), rt::sv(uStrF::NStr(count))), rt::length(uStrF::NStr(count)), 3)), rt::lit(" -- No RX"), rt::chs(uVPAData::c.TPFCode[c2]))), uptcgraph::Magenta, uAuxF::No);
        }
      }
    }
    for (rt::Up f36(count, 1, uVPACC::NUM_PLANETS); f36.go; f36.next()) {
      pla = uVPA4::GetTeleportDataRX(count, c_, amo);
      if (c_ == c2) {
        if (pla > 0) {
          uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("#"), rt::sv(rt::copy(rt::cat(rt::lit("  "), rt::sv(uStrF::NStr(count))), rt::length(uStrF::NStr(count)), 3)), rt::lit("  <- "), rt::sv(rt::copy(rt::cat(rt::lit("    "), rt::sv(uStrF::NStr0(amo))), rt::length(uStrF::NStr0(amo)), 5)), rt::chs(uVPAData::c.TPFCode[c_]))), uptcgraph::LightMagenta, uAuxF::No);
        } else if (pla == -2) {
          uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("#"), rt::sv(rt::copy(rt::cat(rt::lit("  "), rt::sv(uStrF::NStr(count))), rt::length(uStrF::NStr(count)), 3)), rt::lit(" -- ID too High"))), uptcgraph::LightMagenta, uAuxF::No);
        } else if (pla == -1) {
          uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("#"), rt::sv(rt::copy(rt::cat(rt::lit("  "), rt::sv(uStrF::NStr(count))), rt::length(uStrF::NStr(count)), 3)), rt::lit(" -- No TX"), rt::chs(uVPAData::c.TPFCode[c2]))), uptcgraph::LightMagenta, uAuxF::No);
        }
      }
    }
  }
  uScreen::AddMenuItem(rt::PStr<50>(rt::lit("- - - - - - - -")), uptcgraph::White, uAuxF::No);
  uScreen::AddMenuItem(rt::PStr<50>(rt::lit("No TX / RX")), uptcgraph::Yellow, uAuxF::No);
  for (rt::Up f37(count, 1, uVPACC::NUM_PLANETS); f37.go; f37.next()) {
    if ((rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[count] == nullptr || (rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[count])->build == 0 && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[count] == nullptr)) || rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[count])->owner != uVPAData::v.player) {
      continue;
    }
    pla = uVPA4::GetTeleportDataTX(count, c_, amo);
    if (pla == 0) {
      pla = uVPA4::GetTeleportDataRX(count, c_, amo);
    }
    if (pla != 0) {
      continue;
    }
    uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("#"), rt::sv(rt::copy(rt::cat(rt::lit("  "), rt::sv(uStrF::NStr(count))), rt::length(uStrF::NStr(count)), 3)), rt::lit(" -- "), rt::sv(rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[count])->fcode))), uptcgraph::LightGray, uAuxF::No);
  }
  uScreen::ChooseMenu(uScreen::MX0, 100, uScreen::MX0, uScreen::MX0 + 136, 30, uptcgraph::White, uptcgraph::LightGreen, 1, uAuxF::No, uAuxF::Yes, -2);
  if (uScreen::v.MenuKey != 27) {
    rt::val(rt::sv(rt::copy(rt::sv(uScreen::v.MenuString), 2, 3)), pla, amo);
    if (amo == 0 && pla > 0 && pla < 2048) {
      uVPAData::c.force = pla | uVPAData::LockP;
      uScreen::c.ForceKey = 13;
    }
  }
  uScreen::NewMenu();
  uVPAData::LockReservedMemory();
  uScreen::MouseOn();
}

void Ini_Init_Help() {
  constexpr rt::SV hlp = rt::lit("Help");
  constexpr rt::SV empty = rt::lit("Empty");
  uIni::ini_add(uIni::ini_file_vpahelp, rt::PStr<20>(rt::lit("List-Program")), rt::PStr<20>(rt::lit("vh.exe")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPA4::pv.VPAHELP.List);
  uIni::ini_add(uIni::ini_file_vpahelp, rt::PStr<20>(rt::lit("Help1")), rt::PStr<20>(rt::lit("Help\\Help\\index.htm")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPA4::pv.VPAHELP.Help1);
  uIni::ini_add(uIni::ini_file_vpahelp, rt::PStr<20>(rt::lit("Help2")), rt::PStr<20>(rt::lit("Help\\Teleport.txt")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPA4::pv.VPAHELP.Help2);
  uIni::ini_add(uIni::ini_file_vpahelp, rt::PStr<20>(rt::lit("Help3")), rt::PStr<20>(rt::lit("Help\\Starbase.txt")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPA4::pv.VPAHELP.Help3);
  uIni::ini_add(uIni::ini_file_vpahelp, rt::PStr<20>(rt::lit("Help4")), rt::PStr<20>(rt::lit("Help\\Unity.txt")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPA4::pv.VPAHELP.Help4);
  uIni::ini_add(uIni::ini_file_vpahelp, rt::PStr<20>(rt::lit("Help5")), rt::PStr<20>(rt::lit("Help\\hostor~1.txt")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPA4::pv.VPAHELP.Help5);
  uIni::ini_add(uIni::ini_file_vpahelp, rt::PStr<20>(rt::lit("Help6")), rt::PStr<20>(empty), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPA4::pv.VPAHELP.Help6);
  uIni::ini_add(uIni::ini_file_vpahelp, rt::PStr<20>(rt::lit("Help7")), rt::PStr<20>(empty), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPA4::pv.VPAHELP.Help7);
  uIni::ini_add(uIni::ini_file_vpahelp, rt::PStr<20>(rt::lit("Help8")), rt::PStr<20>(empty), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPA4::pv.VPAHELP.Help8);
  uIni::ini_add(uIni::ini_file_vpahelp, rt::PStr<20>(rt::lit("Help9")), rt::PStr<20>(empty), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPA4::pv.VPAHELP.Help9);
}

// Ini_Init_Addon
void ShowRules() {
  uDos::SearchRec sr;
  i16 a;
  i16 b;
  // 4.1.72: the help files live in the VPA64 Suite now
  uScreen::Clear(0, 454, uScreen::SMX, 479);
  uptcgraph::SetColor(uptcgraph::Yellow);
  uptcgraph::OutTextXY(4, 458, rt::PStr<255>(rt::lit("Help files: in the VPA64 Suite - button")));
  uptcgraph::OutTextXY(4, 468, rt::PStr<255>(rt::lit("\"Help files\" (VPA64SUITE.INI [Helps])")));
}

// No Orbiter Addon for VPAMM
void Orbiter() {
  u16 number;
  i16 i;
  i16 j;
  i16 x1;
  i16 x2;
  i16 y1;
  i16 y2;
  i16 fx1;
  i16 fx2;
  i16 fy1;
  i16 fy2;
  uVPA4::TExtPoint prev;
  uVPA4::TExtPoint now;
  uVPA4::TExtPoint next;
  uVPA4::TExtPoint view1;
  uVPA4::TExtPoint view2;
  uVPA4::TExtPoint Center1;
  uVPA4::TExtPoint Center2;
  uVPA4::TExtPoint* R;
  uVPA4::TExtPoint* Rs;
  double Dist;
  double Move;
  double Radius1;
  double Radius2;
  double m;
  double n;
  double p;
  double q;
  if (uVPAData::c.ltype == uVPAData::LockP) {
    number = uVPAData::c.lock & uVPAData::LockLo;
  } else {
    number = uVPAData::PSearchXY(uScreen::v.mmx, uScreen::v.mmy);
  }
  if ((number < 1 || number > uVPACC::NUM_PLANETS) || !uVPAData::v.Addon.Orbiter) {
    return;
  }
  uptcgraph::SetLineStyle(uptcgraph::UserBitLn, 23387, uptcgraph::NormWidth);
  uptcgraph::SetColor(uptcgraph::Yellow);
  now.X = (double)rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][1];
  now.Y = (double)rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[number][2];
  Dist = (double)uVPAData::Distance(2000, 2000, rt::round_(now.X), rt::round_(now.Y));
  // OutTextXY(100,110,' 0: x: '+NStr0(x[1])+' y: '+NStr0(y[1])+' R: '+NStr0(round(dist[1])));
  // Abs2Scr(2000,2000,x1,y1);
  // DrawWCircle (x1,y1,round(dist));
  if (rt::nn(rt::nn(uVPAData::v.TTurn)->prev)->data == nullptr) {
    uVPAData::LoadTurnData(rt::nn(uVPAData::v.TTurn)->prev);
  }
  if (rt::nn(rt::nn(uVPAData::v.TTurn)->prev)->data != nullptr) {
    prev.X = (double)rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->prev)->data)->xyplan[number][1];
    prev.Y = (double)rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->prev)->data)->xyplan[number][2];
  } else {
    return;
  }
  // no last Turn
  Move = (double)uVPAData::Distance(rt::round_(now.X), rt::round_(now.Y), rt::round_(prev.X), rt::round_(prev.Y));
  // OutTextXY(100,100+i*10,'-'+Nstr0(i-1)+': x: '+NStr0(x[i])+' y: '+NStr0(y[i])+' R: '+
  // NStr0(round(dist[i]))+' DX: '+Nstr0(x1)+' DY: '+Nstr0(y1)+' D: '+Nstr0(move[i]));
  // Abs2Scr(round(now.x),round(now.y),x1,y1);
  uScreen::Abs2Scr(rt::round_(prev.X), rt::round_(prev.Y), x2, y2);
  // DrawWLine(x1,y1,x2,y2,Yes);
  uVPA2::DrawMark(x2, y2, uptcgraph::Yellow, uVPAData::mrkCross);
  uptcgraph::OutTextXY(x2 - 82, y2 - 3, rt::cat(rt::sv(uStrF::NStr0(rt::round_(prev.X))), rt::lit("/"), rt::sv(uStrF::NStr0(rt::round_(prev.Y)))));
  // OutTextXY(100,170,'x1: '+nstr0(x[1])+' y1: '+nstr0(y[1])+' R1:'+nstr0(move[2])+
  // ' 2000 2000 R2:'+nstr0(dist[1]));
  Center2.X = 2000.0;
  Center2.Y = 2000.0;
  Center1 = now;
  Radius1 = Move;
  Radius2 = Dist + 1.0;
  // m senkrecht auf dY / dX => m = -1 / (dY / dX) = - dX / dY
  m = rt::fdiv(Center1.X - Center2.X, Center2.Y - Center1.Y);
  // // (X - Xm)▓ + (Y - Ym)▓ - r▓ = 0
  // // n = Y, wenn X = 0 =>
  // // (1) Xm1▓ + n▓ - 2 * n * Ym1 + Ym1▓ - r1▓ = 0
  // // (2) Xm2▓ + n▓ - 2 * n * Ym2 + Ym2▓ - r2▓ = 0
  // // (1) - (2) Xm1▓ - Xm2▓ + Ym1▓ - Ym2▓ - r1▓ + r2▓ + 2 * n * (Ym2 - Ym1) = 0
  // // => n = (Xm1▓ + Ym1▓ - r1▓ - Xm2▓ - Ym2▓ + r2▓) / 2 / (Ym1 - Ym2)
  n = rt::fdiv((rt::fsqr(Center1.X) + rt::fsqr(Center1.Y) - rt::fsqr(Radius1) - rt::fsqr(Center2.X) - rt::fsqr(Center2.Y) + rt::fsqr(Radius2)) / 2.0, Center1.Y - Center2.Y);
  // // Y = m * X + n einsetzen in 0 = (X - Xm)▓ + (Y - Ym)▓ - r▓:
  // // 0 = (X - Xm)▓ + (m * X + n - Ym)▓ - r▓
  // // 0 = (m▓+1) * X▓ + 2*(m*n-Xm-Ym*m) * X + Xm▓+Ym▓-r▓+n▓-2*Ym*n
  // // 0 = X▓ + 2*(m*n-Xm-Ym*m)/(m▓-1) * X + (Xm▓+Ym▓-r▓+n▓-2*Ym*n)/(m▓-1)
  // // p = (m*n-Xm-Ym*m)/(m▓-1)
  p = rt::fdiv(m * n - Center1.X - Center1.Y * m, rt::fsqr(m) + 1.0);
  // // 0 = X▓ + 2 * p * X + (Xm▓+Ym▓-r▓+n▓-2*Ym*n)/(m▓-1)
  // // 0 = (X + p)▓ - p▓ + (Xm▓+Ym▓-r▓+n▓-2*Ym*n)/(m▓-1)
  // // q = p▓ - (Xm▓+Ym▓-r▓+n▓-2*Ym*n)/(m▓-1)
  q = rt::fsqr(p) - rt::fdiv(rt::fsqr(Center1.X) + rt::fsqr(Center1.Y) - rt::fsqr(Radius1) + rt::fsqr(n) - 2.0 * Center1.Y * n, rt::fsqr(m) + 1.0);
  // // 0 = (X + p)▓ - q => X = - p + Sqrt(q)
  // // oder - p - Sqrt(q)
  view1.X = -p - rt::sqrt_(q);
  view2.X = -p + rt::sqrt_(q);
  // // Y = m * X + n
  view1.Y = m * view1.X + n;
  view2.Y = m * view2.X + n;
  fx1 = rt::round_(view1.X);
  fy1 = rt::round_(view1.Y);
  fx2 = rt::round_(view2.X);
  fy2 = rt::round_(view2.Y);
  uScreen::Abs2Scr(fx1, fy1, x1, y1);
  uVPA2::DrawMark(x1, y1, uptcgraph::Red, uVPAData::mrkSquare);
  uScreen::Abs2Scr(fx2, fy2, x2, y2);
  uVPA2::DrawMark(x2, y2, uptcgraph::Red, uVPAData::mrkSquare);
  uptcgraph::OutTextXY(x1 + 5, y1 - 3, rt::cat(rt::sv(uStrF::NStr0(fx1)), rt::lit("/"), rt::sv(uStrF::NStr0(fy1))));
  uptcgraph::OutTextXY(x2 + 5, y2 - 3, rt::cat(rt::sv(uStrF::NStr0(fx2)), rt::lit("/"), rt::sv(uStrF::NStr0(fy2))));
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
