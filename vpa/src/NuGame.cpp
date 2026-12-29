// Part of GodPlanets. First version translated from vpa64/src/unit/nugame.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include <string>
#include <map>
#include "NuGame.h"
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
namespace uNuGame {
static std::map<i32, rt::PStr<255>> ShipNames;
static std::map<i32, i32> ShipExps;                        // 1.0.32
rt::PStr<255> NuShipName(i16 id) {
  auto i = ShipNames.find(id);
  return i == ShipNames.end() ? rt::PStr<255>() : i->second;
}

i16 ShipExp(i16 id) {
  auto i = ShipExps.find(id);
  return i == ShipExps.end() ? 0 : (i16)i->second;
}

// 1.0.32: the names given with N, up to 30 letters; the ship files take 20 only.
// VPA64NAM<player>.INI: "turn = n", then "ship = name"; c2nu reads it for the turn file
static std::map<i32, rt::PStr<255>> OwnNames;
static i32 OwnTurn = -1;

static void OwnFile(rt::Text& f) {
  if (rt::ioresult() != 0) {
    ;
  }
  rt::assign(f, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64NAM"), rt::sv(uStrF::NStr0(uVPAData::v.player)), rt::lit(".INI")));
}

static void OwnLoad() {
  if (OwnTurn == uVPAData::c.today) {
    return;
  }
  OwnTurn = uVPAData::c.today;
  OwnNames.clear();
  rt::Text f;
  OwnFile(f);
  const auto fm = rt::filemode;
  rt::filemode = 0;
  rt::reset(f);
  rt::filemode = fm;
  if (rt::ioresult() != 0) {
    return;
  }
  i32 turn = 0;
  while (!rt::eof(f)) {
    rt::PStr<255> l;
    rt::rd(f, l); rt::readln(f);
    if (rt::ioresult() != 0) {
      break;
    }
    const int q = rt::pos(rt::lit(" = "), rt::sv(l));
    if (q < 2) {
      continue;
    }
    const rt::PStr<255> k(rt::copy(rt::sv(l), 1, q - 1)), w(rt::copy(rt::sv(l), q + 3, 40));
    i32 n = 0;
    i16 code = 0;
    if (rt::cmp(rt::sv(k), rt::lit("turn")) == 0) {
      rt::val(rt::sv(w), turn, code);
    } else if (turn == OwnTurn) {
      rt::val(rt::sv(k), n, code);
      if (code == 0) {
        OwnNames[n] = w;
      }
    }
  }
  rt::close(f);
  if (rt::ioresult() != 0) {
    ;
  }
}

rt::PStr<255> OwnShipName(i16 id) {
  if (!uVPAData::v.Addon.NU) {
    return rt::PStr<255>();
  }
  OwnLoad();
  auto i = OwnNames.find(id);
  return i == OwnNames.end() ? rt::PStr<255>() : i->second;
}

void SetShipName(i16 id, const rt::PStr<255>& name) {
  OwnLoad();
  OwnNames[id] = name;
  rt::Text f;
  OwnFile(f);
  rt::rewrite(f);
  if (rt::ioresult() != 0) {
    return;
  }
  rt::writeln(f, {rt::fs(rt::lit("turn = ")), rt::fs(rt::sv(uStrF::NStr0(OwnTurn)))});
  for (const auto& [n, w] : OwnNames) {
    rt::writeln(f, {rt::fs(rt::sv(uStrF::NStr0(n))), rt::fs(rt::lit(" = ")), rt::fs(rt::sv(w))});
  }
  rt::close(f);
  if (rt::ioresult() != 0) {
    ;
  }
}
V_ v;
C_ c;
constexpr int MaxSet = 400;
constexpr int MaxRH = uNuGame::NuMaxHull;
using TKey = rt::PStr<48>;
using TVal = rt::PStr<100>;
void Reset0();
Bool IsOn(const rt::AStr& v_);
i32 CutNum(rt::AStr& v_);
void AddStellar(u8 k, rt::AStr v_);
void AddWorm(const rt::AStr& k, rt::AStr v_);
i32 CeilL(double v_);
i32 RelNum(rt::AStr& v_);
#pragma pack(push,1)
struct PV {
  rt::Arr<rt::PStr<48>,1,400> SetKey;
  rt::Arr<rt::PStr<100>,1,400> SetVal;
  i32 SetCount;
  rt::Arr<i32,1,255> RaceHull;
  i32 RHCount;
};
#pragma pack(pop)
static PV pv;

void Reset0() {
  i32 i;
  uNuGame::v.NuInfo = false;
  rt::fill(&uNuGame::v.NuAdv, 256, (int)0);
  uNuGame::v.NuAdvKnown = false;
  for (rt::Up f1(i, 1, uNuGame::NuMaxHull); f1.go; f1.next()) {
    if (i <= 105) {
      uNuGame::v.NuHullId[i] = i;
    } else {
      uNuGame::v.NuHullId[i] = 0;
    }
  }
  uNuGame::v.NuArtifacts = 0;
  uNuGame::v.NuWormholes = 0;
  uNuGame::v.NuWinCond = 0;
  uNuGame::v.NuMyPP = 0;
  uNuGame::v.NuCapacity = 0;
  uNuGame::v.NuVicTurns = 0;
  uNuGame::v.NuVicMine = false;
  uNuGame::v.NuSrvTurn = 0;
  uNuGame::v.NuStatus = 0;
  uNuGame::v.NuWinners.len = 0;
  uNuGame::v.NuHasScore = false;
  rt::fill(&uNuGame::v.NuScore, 720, (int)0);
  rt::fill(&uNuGame::v.NuBonus, 24, (int)0);
  uNuGame::v.NuGoalName.len = 0;
  rt::fill(&uNuGame::v.NuGoal, 32, (int)0);
  uNuGame::v.NuHasRel = false;
  rt::fill(&uNuGame::v.NuRel, 672, (int)0);
  for (rt::Up f2(i, 1, 11); f2.go; f2.next()) {
    uNuGame::v.NuTorpRange[i] = 300;
  }
  uNuGame::v.NuTorpRange[11] = 340;
  // Quantum Torpedo
  rt::fill(&uNuGame::v.NuHullFlags, 255, (int)0);
  rt::fill(&uNuGame::v.NuHullSpec, 10455, (int)0);
  rt::fill(&uNuGame::v.NuHullTxt, 64005, (int)0);
  rt::fill(&uNuGame::v.NuRaceHullN, 12, (int)0);
  rt::fill(&uNuGame::v.NuRaceHull, 6120, (int)0);
  rt::fill(&uNuGame::v.NuPlName, 630, (int)0);
  uNuGame::v.NuHasFlags = false;
  uNuGame::v.NuStN = 0;
  uNuGame::v.NuDebrisN = 0;
  uNuGame::v.NuHasStellar = false;
  uNuGame::v.NuDebrisAdded = false;
  uNuGame::v.NuWormN = 0;
  uNuGame::v.NuHasWorm = false;
  uNuGame::v.NuWormAdded = false;
  uNuGame::v.NuVcrN = 0;
  rt::fill(&uNuGame::v.NuVcrHull, 4800, (int)0);
  rt::fill(&uNuGame::v.NuMineFC, 2000, (int)0);
  ShipNames.clear();
  ShipExps.clear();
  rt::fill(&uNuGame::v.NuMineShip, 2000, (int)0);
  rt::fill(&uNuGame::v.NuNatTax, (int)sizeof(uNuGame::v.NuNatTax), (int)0);
  rt::fill(&uNuGame::v.NuInfoTurn, (int)sizeof(uNuGame::v.NuInfoTurn), (int)0);
  uNuGame::v.NuEduHull = false;
  rt::fill(&uNuGame::v.NuBaseType, 2047, (int)255);
  rt::fill(&uNuGame::v.NuDebris, 4094, (int)0);
  uNuGame::pv.SetCount = 0;
  uNuGame::pv.RHCount = 0;
}

i32 NuHullOf(i32 place) {
  i32 NuHullOf_r;
  if (place >= 1 && place <= uNuGame::NuMaxHull) {
    NuHullOf_r = uNuGame::v.NuHullId[place];
  } else {
    NuHullOf_r = 0;
  }
  return NuHullOf_r;
}

Bool IsOn(const rt::AStr& v_) {
  rt::AStr u;
  Bool IsOn_r;
  u = uSysUtils::UpperCase(uSysUtils::Trim(v_));
  IsOn_r = ((rt::cmp(rt::sv(u), rt::lit("1")) == 0 || rt::cmp(rt::sv(u), rt::lit("YES")) == 0) || rt::cmp(rt::sv(u), rt::lit("TRUE")) == 0) || rt::cmp(rt::sv(u), rt::lit("ON")) == 0;
  return IsOn_r;
}

// next number of a list "a,b,c,name" - removes it from v
i32 CutNum(rt::AStr& v_) {
  i32 p;
  i32 code;
  i32 n;
  i32 CutNum_r;
  p = rt::pos(rt::lit(","), rt::sv(v_));
  if (p == 0) {
    p = (i64)rt::length(rt::sv(v_)) + 1;
  }
  rt::val(rt::sv(uSysUtils::Trim(rt::copya(rt::sv(v_), 1, (i64)p - 1))), n, code);
  if (code != 0) {
    n = 0;
  }
  rt::del(v_, 1, p);
  CutNum_r = n;
  return CutNum_r;
}

void AddStellar(u8 k, rt::AStr v_) {
  if (uNuGame::v.NuStN >= uNuGame::NuStMax) {
    return;
  }
  ++uNuGame::v.NuStN;
  {
    auto& w1 = uNuGame::v.NuSt[uNuGame::v.NuStN];
    w1.kind = k;
    w1.x = uNuGame::CutNum(v_);
    w1.y = uNuGame::CutNum(v_);
    w1.r1 = uNuGame::CutNum(v_);
    w1.a = 0;
    w1.b = 0;
    w1.r2 = w1.r1;
    switch (k) {
    case uNuGame::stStar: {
      w1.a = uNuGame::CutNum(v_);
      w1.b = uNuGame::CutNum(v_);
      w1.r2 = rt::trunc_(rt::sqrt_((double)w1.a));
      if ((i64)w1.r2 * w1.r2 < w1.a) {
        ++w1.r2;
      }
      break;
    }
    // 4.1.8: rounded up, as planets.nu shows it
    case uNuGame::stNebula: {
      w1.a = uNuGame::CutNum(v_);
      w1.b = uNuGame::CutNum(v_);
      break;
    }
    case uNuGame::stBlackHole: {
      w1.a = uNuGame::CutNum(v_);
      w1.r2 = w1.r1 + 9 * (i64)w1.a;
      break;
    }
    }
    rt::sassign(w1.name, rt::sv(rt::copya(rt::sv(uSysUtils::Trim(v_)), 1, 20)));
  }
}

void AddWorm(const rt::AStr& k, rt::AStr v_) {
  i32 n;
  i32 code;
  rt::val(rt::sv(k), n, code);
  if (code != 0 || uNuGame::v.NuWormN >= uNuGame::NuWormMax) {
    return;
  }
  ++uNuGame::v.NuWormN;
  {
    auto& w2 = uNuGame::v.NuWorm[uNuGame::v.NuWormN];
    w2.id = n;
    w2.x = uNuGame::CutNum(v_);
    w2.y = uNuGame::CutNum(v_);
    w2.tx = uNuGame::CutNum(v_);
    w2.ty = uNuGame::CutNum(v_);
    w2.stab = uNuGame::CutNum(v_);
    w2.turn = uNuGame::CutNum(v_);
    rt::sassign(w2.name, rt::sv(rt::copya(rt::sv(uSysUtils::Trim(v_)), 1, 20)));
  }
}

i32 NuWormEntry(i32 x, i32 y) {
  i32 i;
  i32 NuWormEntry_r;
  NuWormEntry_r = 0;
  for (rt::Up f3(i, 1, uNuGame::v.NuWormN); f3.go; f3.next()) {
    if (uNuGame::v.NuWorm[i].x == x && uNuGame::v.NuWorm[i].y == y) {
      NuWormEntry_r = i;
      return NuWormEntry_r;
    }
  }
  return NuWormEntry_r;
}

Bool NuWormTwoWay(i32 i) {
  i32 j;
  Bool NuWormTwoWay_r;
  NuWormTwoWay_r = false;
  if (i < 1 || i > uNuGame::v.NuWormN) {
    return NuWormTwoWay_r;
  }
  for (rt::Up f4(j, 1, uNuGame::v.NuWormN); f4.go; f4.next()) {
    if (j != i && rt::cmp(rt::sv(uNuGame::v.NuWorm[j].name), rt::sv(uNuGame::v.NuWorm[i].name)) == 0 && uNuGame::v.NuWorm[j].x == uNuGame::v.NuWorm[i].tx && uNuGame::v.NuWorm[j].y == uNuGame::v.NuWorm[i].ty) {
      NuWormTwoWay_r = true;
    }
  }
  return NuWormTwoWay_r;
}

Bool NuNeutronStar(i32 i) {
  Bool NuNeutronStar_r;
  NuNeutronStar_r = i >= 1 && i <= uNuGame::v.NuStN && uNuGame::v.NuSt[i].kind == uNuGame::stStar && uNuGame::v.NuSt[i].r1 >= 5 && uNuGame::v.NuSt[i].r1 <= 10;
  return NuNeutronStar_r;
}

Bool NuInNeutrino(i32 x, i32 y) {
  for (i32 i = 1; uVPAData::v.Addon.NU && i <= uNuGame::v.NuStN; i++) {
    const auto& q = uNuGame::v.NuSt[i];
    if (NuNeutronStar(i) && std::hypot((double)x - q.x, (double)y - q.y) <= q.r2) {
      return true;
    }
  }
  return false;
}

i32 CeilL(double v_) {
  i32 n;
  i32 CeilL_r;
  n = rt::trunc_(v_);
  if (v_ > (double)n) {
    ++n;
  }
  CeilL_r = n;
  return CeilL_r;
}

double NuSegDist(double cx, double cy, double x1, double y1, double x2, double y2) {
  double dx;
  double dy;
  double l2;
  double t;
  double NuSegDist_r;
  dx = x2 - x1;
  dy = y2 - y1;
  l2 = dx * dx + dy * dy;
  if (l2 <= 0.0) {
    t = 0.0;
  } else {
    t = rt::fdiv((cx - x1) * dx + (cy - y1) * dy, l2);
    if (t < 0.0) {
      t = 0.0;
    } else if (t > 1.0) {
      t = 1.0;
    }
  }
  NuSegDist_r = rt::sqrt_(rt::fsqr(cx - (x1 + t * dx)) + rt::fsqr(cy - (y1 + t * dy)));
  return NuSegDist_r;
}

i32 NuRadiationAt(i32 x, i32 y) {
  i32 i;
  i32 r;
  double d;
  double rr;
  i32 NuRadiationAt_r;
  r = 0;
  for (rt::Up f5(i, 1, uNuGame::v.NuStN); f5.go; f5.next()) {
    if (uNuGame::v.NuSt[i].kind == uNuGame::stStar && !uNuGame::NuNeutronStar(i) && uNuGame::v.NuSt[i].a > 0) {
      rr = rt::sqrt_((double)uNuGame::v.NuSt[i].a);
      d = (double)rt::sqrt_(rt::fsqr(1.0f * (float)x - (float)uNuGame::v.NuSt[i].x) + rt::fsqr(1.0f * (float)y - (float)uNuGame::v.NuSt[i].y));
      if (d <= rr) {
        r += uNuGame::CeilL((double)uNuGame::v.NuSt[i].b / 100.0 * (1.0 - rt::fdiv(d, rr)));
      }
    }
  }
  NuRadiationAt_r = r;
  return NuRadiationAt_r;
}

i32 NuRadiationSeg(i32 x1, i32 y1, i32 x2, i32 y2) {
  i32 i;
  i32 r;
  double d;
  double rr;
  i32 NuRadiationSeg_r;
  r = 0;
  for (rt::Up f6(i, 1, uNuGame::v.NuStN); f6.go; f6.next()) {
    if (uNuGame::v.NuSt[i].kind == uNuGame::stStar && !uNuGame::NuNeutronStar(i) && uNuGame::v.NuSt[i].a > 0) {
      rr = rt::sqrt_((double)uNuGame::v.NuSt[i].a);
      d = uNuGame::NuSegDist((double)uNuGame::v.NuSt[i].x, (double)uNuGame::v.NuSt[i].y, (double)x1, (double)y1, (double)x2, (double)y2);
      if (d <= rr + 1.0) {
        r += uNuGame::CeilL((double)uNuGame::v.NuSt[i].b / 100.0 * (1.0 - rt::fdiv(d, rr)));
      }
    }
  }
  if (r < 0) {
    r = 0;
  }
  NuRadiationSeg_r = r;
  return NuRadiationSeg_r;
}

// 4.1.14: the radiation of a whole course - one value for every turn on the
// way, added up (getPathRadiation of the planets.nu client)
i32 NuRadiationPath(i32 x1, i32 y1, i32 x2, i32 y2, double speed) {
  double cx;
  double cy;
  double nx;
  double ny;
  double d;
  double dx;
  double dy;
  i32 r;
  i32 n;
  i32 NuRadiationPath_r;
  NuRadiationPath_r = 0;
  if (uNuGame::v.NuStN == 0) {
    return NuRadiationPath_r;
  }
  if ((x1 == x2 && y1 == y2) || speed <= 0.0) {
    NuRadiationPath_r = uNuGame::NuRadiationSeg(x1, y1, x1, y1);
    return NuRadiationPath_r;
  }
  r = 0;
  n = 0;
  cx = (double)x1;
  cy = (double)y1;
  d = (double)rt::sqrt_(rt::fsqr(1.0f * (float)x2 - (float)x1) + rt::fsqr(1.0f * (float)y2 - (float)y1));
  dx = (double)((i64)x2 - x1);
  dy = (double)((i64)y2 - y1);
  do {
    if (rt::sqrt_(rt::fsqr((double)x2 - cx) + rt::fsqr((double)y2 - cy)) < speed + 0.5) {
      nx = (double)x2;
      ny = (double)y2;
    } else {
      nx = cx + rt::fdiv(dx * speed, d);
      ny = cy + rt::fdiv(dy * speed, d);
    }
    r += uNuGame::NuRadiationSeg(rt::round_(cx), rt::round_(cy), rt::round_(nx), rt::round_(ny));
    cx = nx;
    cy = ny;
    ++n;
  } while (!((cx == (double)x2 && cy == (double)y2) || n >= 200));
  NuRadiationPath_r = r;
  return NuRadiationPath_r;
}

i32 NuNebulaIntensity(i32 x, i32 y) {
  i32 i;
  i32 n;
  double d;
  i32 NuNebulaIntensity_r;
  n = 0;
  for (rt::Up f7(i, 1, uNuGame::v.NuStN); f7.go; f7.next()) {
    if (uNuGame::v.NuSt[i].kind == uNuGame::stNebula && uNuGame::v.NuSt[i].r1 > 0) {
      d = (double)rt::sqrt_(rt::fsqr(1.0f * (float)x - (float)uNuGame::v.NuSt[i].x) + rt::fsqr(1.0f * (float)y - (float)uNuGame::v.NuSt[i].y));
      if (d < (double)uNuGame::v.NuSt[i].r1) {
        n += uNuGame::CeilL((double)uNuGame::v.NuSt[i].a * (1.0 - rt::fdiv(d, (double)uNuGame::v.NuSt[i].r1)));
      }
    }
  }
  if (n > 0 && n < 15) {
    n = 15;
  }
  NuNebulaIntensity_r = n;
  return NuNebulaIntensity_r;
}

i32 NuNebulaVisibility(i32 intensity) {
  i32 NuNebulaVisibility_r;
  if (intensity > 0) {
    NuNebulaVisibility_r = rt::idiv(4000, (i64)intensity + 1);
  } else {
    NuNebulaVisibility_r = -1;
  }
  return NuNebulaVisibility_r;
}

// a mine field that touches a nebula
Bool NuFieldInNebula(i32 x, i32 y, i32 units) {
  for (i32 i = 1; i <= uNuGame::v.NuStN; i++) {
    const auto& q = uNuGame::v.NuSt[i];
    if (q.kind == uNuGame::stNebula && q.r1 > 0 && units > 0 && std::hypot((double)x - q.x, (double)y - q.y) < q.r1 + std::sqrt((double)units)) {
      return true;
    }
  }
  return false;
}

// ly from x,y to the outer edge of the nearest black hole within 'range'; -1 = none.  planets.nu says that mine fields and
// storms near one drift towards it, but not how far (a field 187 ly outside the edge stayed where it was)
i32 NuBlackHoleNear(i32 x, i32 y, i32 range) {
  i32 best = -1;
  for (i32 i = 1; i <= uNuGame::v.NuStN; i++) {
    const auto& q = uNuGame::v.NuSt[i];
    if (q.kind == uNuGame::stBlackHole) {
      const i32 d = std::max<i32>(0, (i32)(std::hypot((double)x - q.x, (double)y - q.y) - q.r2));
      if (d <= range && (best < 0 || d < best)) {
        best = d;
      }
    }
  }
  return best;
}

i32 NuBlackHoleBand(i32 x, i32 y) {
  i32 i;
  double d;
  i32 NuBlackHoleBand_r;
  NuBlackHoleBand_r = -1;
  for (rt::Up f8(i, 1, uNuGame::v.NuStN); f8.go; f8.next()) {
    if (uNuGame::v.NuSt[i].kind == uNuGame::stBlackHole && uNuGame::v.NuSt[i].a > 0) {
      d = (double)rt::sqrt_(rt::fsqr(1.0f * (float)x - (float)uNuGame::v.NuSt[i].x) + rt::fsqr(1.0f * (float)y - (float)uNuGame::v.NuSt[i].y));
      if (d <= (double)uNuGame::v.NuSt[i].r2) {
        if (d <= (double)uNuGame::v.NuSt[i].r1) {
          NuBlackHoleBand_r = 0;
        } else {
          NuBlackHoleBand_r = uNuGame::CeilL(rt::fdiv(d - (double)uNuGame::v.NuSt[i].r1, (double)uNuGame::v.NuSt[i].a));
        }
        return NuBlackHoleBand_r;
      }
    }
  }
  return NuBlackHoleBand_r;
}

i32 NuCoreOnCourse(i32 x1, i32 y1, i32 x2, i32 y2) {
  i32 i;
  i32 NuCoreOnCourse_r;
  NuCoreOnCourse_r = 0;
  for (rt::Up f9(i, 1, uNuGame::v.NuStN); f9.go; f9.next()) {
    if (rt::in(uNuGame::v.NuSt[i].kind, {{uNuGame::stStar,uNuGame::stStar}, {uNuGame::stBlackHole,uNuGame::stBlackHole}})) {
      if (uNuGame::NuSegDist((double)uNuGame::v.NuSt[i].x, (double)uNuGame::v.NuSt[i].y, (double)x1, (double)y1, (double)x2, (double)y2) <= (double)((i64)uNuGame::v.NuSt[i].r1 + 1)) {
        NuCoreOnCourse_r = i;
        return NuCoreOnCourse_r;
      }
    }
  }
  return NuCoreOnCourse_r;
}

// 4.1.21: takes the first number off a comma separated list
i32 RelNum(rt::AStr& v_) {
  i32 p;
  i32 n;
  i32 code;
  i32 RelNum_r;
  p = rt::pos(rt::lit(","), rt::sv(v_));
  if (p == 0) {
    p = (i64)rt::length(rt::sv(v_)) + 1;
  }
  rt::val(rt::sv(uSysUtils::Trim(rt::copya(rt::sv(v_), 1, (i64)p - 1))), n, code);
  if (code != 0) {
    n = 0;
  }
  rt::del(v_, 1, p);
  RelNum_r = n;
  return RelNum_r;
}

void NuLoad(const rt::AStr& fn) {
  rt::Text t;
  rt::AStr line;
  rt::AStr sec;
  rt::AStr k;
  rt::AStr v_;
  i32 p;
  i32 n;
  i32 code;
  u8 fm;
  uNuGame::Reset0();
  uNuGame::v.NuIniName = fn;
  if (rt::ioresult() != 0) {
    ;
  }
  fm = rt::filemode;
  rt::filemode = 0;
  rt::assign(t, rt::sv(fn));
  rt::iochk();
  rt::reset(t);
  rt::filemode = fm;
  if (rt::ioresult() != 0) {
    return;
  }
  sec = rt::lit("");
  while (!rt::eof(t)) {
    rt::rd(t, line); rt::readln(t);
    if (rt::ioresult() != 0) {
      break;
    }
    line = uSysUtils::Trim(line);
    if (rt::empty(line) || line[1] == ';') {
      continue;
    }
    if (line[1] == '[') {
      p = rt::pos(rt::lit("]"), rt::sv(line));
      if (p > 0) {
        sec = uSysUtils::UpperCase(rt::copya(rt::sv(line), 2, (i64)p - 2));
      }
      if (rt::cmp(rt::sv(sec), rt::lit("STARS")) == 0) {
        uNuGame::v.NuHasStellar = true;
      }
      if (rt::cmp(rt::sv(sec), rt::lit("WORMHOLES")) == 0) {
        uNuGame::v.NuHasWorm = true;
      }
      if (rt::cmp(rt::sv(sec), rt::lit("RELATIONS")) == 0) {
        uNuGame::v.NuHasRel = true;
      }
      if (rt::cmp(rt::sv(sec), rt::lit("SCORES")) == 0) {
        uNuGame::v.NuHasScore = true;
      }
      continue;
    }
    p = rt::pos(rt::lit("="), rt::sv(line));
    if (p == 0) {
      continue;
    }
    k = uSysUtils::Trim(rt::copya(rt::sv(line), 1, (i64)p - 1));
    v_ = rt::copya(rt::sv(line), (i64)p + 1, rt::length(rt::sv(line)));
    // 4.1.75: was 255 - [RACEHULLS] and RaceHulls can be longer
    if (rt::cmp(rt::sv(sec), rt::lit("SETTINGS")) != 0) {
      n = rt::pos(rt::lit(";"), rt::sv(v_));
      if (n > 0) {
        v_ = rt::copya(rt::sv(v_), 1, (i64)n - 1);
      }
    }
    v_ = uSysUtils::Trim(v_);
    if (rt::cmp(rt::sv(sec), rt::lit("BONUSES")) == 0) {
      // 4.1.23
      rt::val(rt::sv(k), n, code);
      if (code == 0 && n >= 0 && n <= 5) {
        rt::val(rt::sv(v_), p, code);
        if (code == 0) {
          uNuGame::v.NuBonus[n] = p;
        }
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("GOAL")) == 0) {
      // 4.1.23
      k = uSysUtils::UpperCase(k);
      if (rt::cmp(rt::sv(k), rt::lit("NAME")) == 0) {
        rt::sassign(uNuGame::v.NuGoalName, rt::sv(rt::copya(rt::sv(v_), 1, 40)));
      } else {
        rt::val(rt::sv(v_), p, code);
        if (code != 0) {
          p = 0;
        }
        if (rt::cmp(rt::sv(k), rt::lit("LEVEL")) == 0) {
          uNuGame::v.NuGoal[1] = p;
        } else if (rt::cmp(rt::sv(k), rt::lit("ENDTURN")) == 0) {
          uNuGame::v.NuGoal[2] = p;
        } else if (rt::cmp(rt::sv(k), rt::lit("ACHIEVEMENT")) == 0) {
          uNuGame::v.NuGoal[3] = p;
        } else if (rt::cmp(rt::sv(k), rt::lit("PLANETS")) == 0) {
          uNuGame::v.NuGoal[4] = p;
        } else if (rt::cmp(rt::sv(k), rt::lit("SHIPS")) == 0) {
          uNuGame::v.NuGoal[5] = p;
        } else if (rt::cmp(rt::sv(k), rt::lit("STARBASES")) == 0) {
          uNuGame::v.NuGoal[6] = p;
        } else if (rt::cmp(rt::sv(k), rt::lit("MILITARY")) == 0) {
          uNuGame::v.NuGoal[7] = p;
        } else if (rt::cmp(rt::sv(k), rt::lit("BATTLESWON")) == 0) {
          uNuGame::v.NuGoal[8] = p;
        }
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("SCORES")) == 0) {
      // 4.1.22: race = eight numbers
      rt::val(rt::sv(k), n, code);
      if (code == 0 && n >= 1 && n <= 12) {
        for (rt::Up f10(p, 1, 15); f10.go; f10.next()) {
          uNuGame::v.NuScore[n][p] = uNuGame::RelNum(v_);
        }
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("RELATIONS")) == 0) {
      // 4.1.21: race = player id, to, from, conflict, relation id ; user name
      rt::val(rt::sv(k), n, code);
      if (code == 0 && n >= 1 && n <= 12) {
        {
          auto& w3 = uNuGame::v.NuRel[n];
          w3.known = true;
          w3.pid = uNuGame::RelNum(v_);
          w3.lto = uNuGame::RelNum(v_);
          w3.lfrom = uNuGame::RelNum(v_);
          w3.conflict = uNuGame::RelNum(v_);
          w3.relid = uNuGame::RelNum(v_);
          w3.lnew = w3.lto;
          p = rt::pos(rt::lit(";"), rt::sv(line));
          if (p > 0) {
            rt::sassign(w3.name, rt::sv(uSysUtils::Trim(rt::copya(rt::sv(line), (i64)p + 1, 24))));
          } else {
            w3.name.len = 0;
          }
        }
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("ADVANTAGES")) == 0) {
      rt::val(rt::sv(k), n, code);
      if (code == 0 && n >= 0 && n <= 255) {
        uNuGame::v.NuAdv[n] = uNuGame::IsOn(v_);
        uNuGame::v.NuAdvKnown = true;
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("HULLS")) == 0) {
      rt::val(rt::sv(k), n, code);
      if (code == 0 && n >= 1 && n <= uNuGame::NuMaxHull) {
        rt::val(rt::sv(v_), p, code);
        if (code == 0) {
          uNuGame::v.NuHullId[n] = p;
        }
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("STARS")) == 0) {
      uNuGame::AddStellar(uNuGame::stStar, v_);
    } else if (rt::cmp(rt::sv(sec), rt::lit("NEBULAS")) == 0) {
      uNuGame::AddStellar(uNuGame::stNebula, v_);
    } else if (rt::cmp(rt::sv(sec), rt::lit("BLACKHOLES")) == 0) {
      uNuGame::AddStellar(uNuGame::stBlackHole, v_);
    } else if (rt::cmp(rt::sv(sec), rt::lit("VCRS")) == 0) {
      rt::val(rt::sv(k), n, code);
      if (code == 0 && n >= 1 && n <= uNuGame::NuVcrMax) {
        for (rt::Up f11(p, 0, 9); f11.go; f11.next()) {
          uNuGame::v.NuVcr[n][p] = uNuGame::CutNum(v_);
        }
        if (n > uNuGame::v.NuVcrN) {
          uNuGame::v.NuVcrN = n;
        }
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("VCRHULLS")) == 0) {
      // GP 1.0.1: number = left,right
      rt::val(rt::sv(k), n, code);
      if (code == 0 && n >= 1 && n <= uNuGame::NuVcrMax) {
        for (rt::Up f12(p, 0, 1); f12.go; f12.next()) {
          uNuGame::v.NuVcrHull[n][p] = uNuGame::CutNum(v_);
        }
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("MINECODES")) == 0) {
      // GP 1.0.1: minefield = ship,three characters as numbers
      rt::val(rt::sv(k), n, code);
      if (code == 0 && n >= 1 && n <= 500) {
        uNuGame::v.NuMineShip[n] = uNuGame::CutNum(v_);
        uNuGame::v.NuMineFC[n].len = 0;
        for (rt::Up f13(p, 1, 3); f13.go; f13.next()) {
          rt::sassign(uNuGame::v.NuMineFC[n], rt::cat(rt::sv(uNuGame::v.NuMineFC[n]), rt::chs((Char)(uNuGame::CutNum(v_) & 255))));
        }
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("INFOTURN")) == 0) {
      rt::val(rt::sv(k), n, code);
      if (code == 0 && n >= 1 && n <= uNuGame::NuMaxPlan) {
        rt::val(rt::sv(v_), p, code);
        if (code == 0 && p > 0 && p < 10000) {
          uNuGame::v.NuInfoTurn[n] = p;
        }
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("NATIVETAX")) == 0) {
      rt::val(rt::sv(k), n, code);
      if (code == 0 && n >= 1 && n <= uNuGame::NuMaxPlan) {
        rt::val(rt::sv(v_), p, code);
        if (code == 0 && p > 0 && p <= 400) {
          uNuGame::v.NuNatTax[n] = p;
        }
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("SHIPNAMES")) == 0) {
      // GP 1.0.4: ship = name, if longer than 20 letters
      rt::val(rt::sv(k), n, code);
      if (code == 0 && n >= 1 && n <= uVPAData::NUM_SHIPS) {
        rt::sassign(ShipNames[n], rt::sv(v_));
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("SHIPEXP")) == 0) {
      rt::val(rt::sv(k), n, code);                         // 1.0.32
      if (code == 0 && n >= 1 && n <= uVPAData::NUM_SHIPS) {
        rt::val(rt::sv(v_), p, code);
        if (code == 0 && p > 0 && p < 10000) {
          ShipExps[n] = p;
        }
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("WORMHOLES")) == 0) {
      uNuGame::AddWorm(k, v_);
    } else if (rt::cmp(rt::sv(sec), rt::lit("BASETYPES")) == 0) {
      rt::val(rt::sv(k), n, code);
      if (code == 0 && n >= 1 && n <= uNuGame::NuMaxPlan) {
        rt::val(rt::sv(v_), p, code);
        if (code == 0 && p >= 0 && p <= 3) {
          uNuGame::v.NuBaseType[n] = p;
        }
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("DEBRIS")) == 0) {
      rt::val(rt::sv(k), n, code);
      if (code == 0 && n >= 1 && n <= uNuGame::NuMaxPlan) {
        rt::val(rt::sv(v_), p, code);
        if (code == 0 && p > 0) {
          uNuGame::v.NuDebris[n] = p;
          ++uNuGame::v.NuDebrisN;
        }
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("TORPS")) == 0) {
      rt::val(rt::sv(k), n, code);
      if (code == 0 && n >= 1 && n <= 11) {
        rt::val(rt::sv(v_), p, code);
        if (code == 0 && p > 0) {
          uNuGame::v.NuTorpRange[n] = p;
        }
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("RACEHULLS")) == 0) {
      // 4.1.31, c2nu.pl 0.4.30: race = place,place,...
      rt::val(rt::sv(k), n, code);
      if (code == 0 && n >= 1 && n <= 12) {
        while (rt::cmp(rt::sv(uSysUtils::Trim(v_)), rt::lit("")) != 0 && uNuGame::v.NuRaceHullN[n] < uNuGame::NuMaxHull) {
          // 4.1.75: was 64
          p = uNuGame::CutNum(v_);
          if (p >= 1 && p <= uNuGame::NuMaxHull) {
            ++uNuGame::v.NuRaceHullN[n];
            uNuGame::v.NuRaceHull[n][uNuGame::v.NuRaceHullN[n]] = p;
          }
        }
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("PLAYERS")) == 0) {
      // 4.1.31, c2nu.pl 0.4.30: player = user name
      rt::val(rt::sv(k), n, code);
      if (code == 0 && n >= 1 && n <= 30) {
        rt::sassign(uNuGame::v.NuPlName[n], rt::sv(rt::copya(rt::sv(uSysUtils::Trim(v_)), 1, 20)));
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("HULLSPECIALTEXT")) == 0) {
      // 4.1.52, c2nu.pl 0.4.37
      rt::val(rt::sv(k), n, code);
      if (code == 0 && n >= 1 && n <= uNuGame::NuMaxHull) {
        rt::sassign(uNuGame::v.NuHullTxt[n], rt::sv(rt::copya(rt::sv(v_), 1, 250)));
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("HULLSPECIAL")) == 0) {
      // 4.1.30, c2nu.pl 0.4.29
      rt::val(rt::sv(k), n, code);
      if (code == 0 && n >= 1 && n <= uNuGame::NuMaxHull) {
        rt::sassign(uNuGame::v.NuHullSpec[n], rt::sv(rt::copya(rt::sv(v_), 1, 40)));
        if (rt::pos(rt::lit("ducator"), rt::sv(uNuGame::v.NuHullSpec[n])) > 0) {
          uNuGame::v.NuEduHull = true;
        }
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("HULLFLAGS")) == 0) {
      uNuGame::v.NuHasFlags = true;
      rt::val(rt::sv(k), n, code);
      if (code == 0 && n >= 1 && n <= uNuGame::NuMaxHull) {
        v_ = uSysUtils::UpperCase(v_);
        uNuGame::v.NuHullFlags[n] = 0;
        if (rt::pos(rt::lit("G"), rt::sv(v_)) > 0) {
          uNuGame::v.NuHullFlags[n] = uNuGame::v.NuHullFlags[n] | 1;
        }
        if (rt::pos(rt::lit("E"), rt::sv(v_)) > 0) {
          uNuGame::v.NuHullFlags[n] = uNuGame::v.NuHullFlags[n] | 2;
        }
        if (rt::pos(rt::lit("S"), rt::sv(v_)) > 0) {
          uNuGame::v.NuHullFlags[n] = uNuGame::v.NuHullFlags[n] | 4;
        }
        if (rt::pos(rt::lit("P"), rt::sv(v_)) > 0) {
          uNuGame::v.NuHullFlags[n] = uNuGame::v.NuHullFlags[n] | 8;
        }
        if (rt::pos(rt::lit("I"), rt::sv(v_)) > 0) {
          uNuGame::v.NuHullFlags[n] = uNuGame::v.NuHullFlags[n] | 16;
        }
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("SETTINGS")) == 0) {
      if (uNuGame::pv.SetCount < uNuGame::MaxSet) {
        ++uNuGame::pv.SetCount;
        rt::sassign(uNuGame::pv.SetKey[uNuGame::pv.SetCount], rt::sv(uSysUtils::LowerCase(k)));
        rt::sassign(uNuGame::pv.SetVal[uNuGame::pv.SetCount], rt::sv(v_));
      }
    } else if (rt::cmp(rt::sv(sec), rt::lit("GAME")) == 0) {
      k = uSysUtils::UpperCase(k);
      if (rt::cmp(rt::sv(k), rt::lit("ARTIFACTS")) == 0) {
        rt::val(rt::sv(v_), n, code);
        if (code == 0) {
          uNuGame::v.NuArtifacts = n;
        }
      } else if (rt::cmp(rt::sv(k), rt::lit("WORMHOLES")) == 0) {
        rt::val(rt::sv(v_), n, code);
        if (code == 0) {
          uNuGame::v.NuWormholes = n;
        }
      } else if (rt::cmp(rt::sv(k), rt::lit("WINCONDITION")) == 0) {
        rt::val(rt::sv(v_), n, code);
        if (code == 0) {
          uNuGame::v.NuWinCond = n;
        }
      } else if (rt::cmp(rt::sv(k), rt::lit("SERVERTURN")) == 0) {
        rt::val(rt::sv(v_), n, code);
        if (code == 0) {
          uNuGame::v.NuSrvTurn = n;
        }
      } else if (rt::cmp(rt::sv(k), rt::lit("COLONISTCAPACITY")) == 0) {
        uNuGame::v.NuCapacity = std::atof(std::string((const char*)rt::sv(v_).d(), rt::sv(v_).n).c_str());
      } else if (rt::cmp(rt::sv(k), rt::lit("MYPP")) == 0) {
        rt::val(rt::sv(v_), n, code);
        if (code == 0) {
          uNuGame::v.NuMyPP = n;
        }
      } else if (rt::cmp(rt::sv(k), rt::lit("STATUS")) == 0) {
        rt::val(rt::sv(v_), n, code);
        if (code == 0) {
          uNuGame::v.NuStatus = n;
        }
      } else if (rt::cmp(rt::sv(k), rt::lit("WINNERS")) == 0) {
        rt::sassign(uNuGame::v.NuWinners, rt::sv(rt::cata(rt::lit(","), rt::sv(v_), rt::lit(","))));
      } else if (rt::cmp(rt::sv(k), rt::lit("RACEHULLS")) == 0) {
        // the list can be longer than 255 characters: read it from the raw line
        v_ = rt::cata(rt::sv(v_), rt::lit(","));
        while (!rt::empty(v_) && uNuGame::pv.RHCount < uNuGame::MaxRH) {
          p = rt::pos(rt::lit(","), rt::sv(v_));
          if (p == 0) {
            break;
          }
          rt::val(rt::sv(uSysUtils::Trim(rt::copya(rt::sv(v_), 1, (i64)p - 1))), n, code);
          if (code == 0) {
            ++uNuGame::pv.RHCount;
            uNuGame::pv.RaceHull[uNuGame::pv.RHCount] = n;
          }
          rt::del(v_, 1, p);
        }
      }
    }
  }
  rt::close(t);
  rt::iochk();
  uNuGame::v.NuInfo = true;
}

rt::AStr NuSet(const rt::AStr& key) {
  i32 i;
  rt::AStr k;
  rt::AStr NuSet_r;
  NuSet_r = rt::lit("");
  k = uSysUtils::LowerCase(key);
  for (rt::Up f14(i, 1, uNuGame::pv.SetCount); f14.go; f14.next()) {
    if (rt::cmp(rt::sv(uNuGame::pv.SetKey[i]), rt::sv(k)) == 0) {
      NuSet_r = rt::sv(uNuGame::pv.SetVal[i]);
      return NuSet_r;
    }
  }
  return NuSet_r;
}

Bool NuSetOn(const rt::AStr& key) {
  Bool NuSetOn_r;
  NuSetOn_r = uNuGame::IsOn(uNuGame::NuSet(key));
  return NuSetOn_r;
}

i32 NuSetInt(const rt::AStr& key) {
  i32 n;
  i32 code;
  i32 NuSetInt_r;
  rt::val(rt::sv(uSysUtils::Trim(uNuGame::NuSet(key))), n, code);
  if (code != 0) {
    n = 0;
  }
  NuSetInt_r = n;
  return NuSetInt_r;
}

// 4.1.20: Fight or Fail. settings.fightorfail is the number of planets a
// player must own now, fofincrement the number of turns after which it rises
// by one. Result: 0 = not played with Fight or Fail, 1 = safe, 2 = exactly at
// the limit or below the limit of the next rise, 3 = below the limit.
i32 NuFofInfo(i32 turn, i32 planets, rt::PStr<255>& txt) {
  i32 fof;
  i32 step;
  i32 nxt;
  rt::AStr s1;
  rt::AStr s2;
  i32 NuFofInfo_r;
  NuFofInfo_r = 0;
  txt.len = 0;
  if (!uNuGame::v.NuInfo) {
    return NuFofInfo_r;
  }
  fof = uNuGame::NuSetInt(rt::AStr(rt::lit("fightorfail")));
  step = uNuGame::NuSetInt(rt::AStr(rt::lit("fofincrement")));
  if (fof <= 0) {
    if (step > 0) {
      NuFofInfo_r = 1;
      rt::sassign(txt, rt::lit("FoF: not active yet"));
    }
    return NuFofInfo_r;
  }
  rt::str(rt::fi(fof), s1);
  rt::sassign(txt, rt::sv(rt::cata(rt::lit("FoF "), rt::sv(s1))));
  nxt = 0;
  if (uNuGame::NuSetInt(rt::AStr(rt::lit("fofaccelstartturn"))) > 0 && turn >= uNuGame::NuSetInt(rt::AStr(rt::lit("fofaccelstartturn")))) {
    rt::sassign(txt, rt::cat(rt::sv(txt), rt::lit(" (accelerating)")));
  } else if (step > 0) {
    nxt = (rt::idiv(turn, step) + 1) * step;
    rt::str(rt::fi(nxt), s2);
    rt::sassign(txt, rt::sv(rt::cata(rt::cat(rt::sv(txt), rt::lit(" (+1 T")), rt::sv(s2), rt::lit(")"))));
  }
  rt::str(rt::fi(planets), s1);
  rt::sassign(txt, rt::sv(rt::cata(rt::cat(rt::sv(txt), rt::lit(": you ")), rt::sv(s1))));
  if (planets < fof) {
    NuFofInfo_r = 3;
    rt::sassign(txt, rt::cat(rt::sv(txt), rt::lit(", FAIL")));
  } else if (planets == fof || (nxt > 0 && (i64)nxt - turn <= 1 && planets < (i64)fof + 1)) {
    NuFofInfo_r = 2;
    rt::sassign(txt, rt::cat(rt::sv(txt), rt::lit(", at limit")));
  } else {
    NuFofInfo_r = 1;
    rt::sassign(txt, rt::cat(rt::sv(txt), rt::lit(", safe")));
  }
  return NuFofInfo_r;
}

// 4.1.20: the win condition. Diplomatic planets: 40 % of the planets alone,
// 10 % more for each full ally; total planets: 50 % alone.
rt::AStr NuWinInfo(i32 planets) {
  i32 np;
  i32 solo;
  i32 ally;
  i32 ma;
  rt::AStr s1;
  rt::AStr s2;
  rt::AStr s3;
  rt::AStr NuWinInfo_r;
  NuWinInfo_r = rt::lit("");
  uNuGame::v.NuWinColor = 7;
  // LightGray
  if (!uNuGame::v.NuInfo) {
    return NuWinInfo_r;
  }
  np = uNuGame::NuSetInt(rt::AStr(rt::lit("numplanets")));
  switch (uNuGame::v.NuWinCond) {
  case 1: case 2: {
    if (np > 0) {
      if (uNuGame::v.NuWinCond == 1) {
        solo = ((i64)np * 4 + 9) / 10;
      } else {
        solo = ((i64)np + 1) / 2;
      }
      rt::str(rt::fi(solo), s1);
      rt::str(rt::fi(np), s2);
      s3 = rt::cata(rt::lit("Win: "), rt::sv(s1), rt::lit("/"), rt::sv(s2), rt::lit(" planets"));
      ma = uNuGame::NuSetInt(rt::AStr(rt::lit("maxallies")));
      if (uNuGame::v.NuWinCond == 1 && ma > 0) {
        if (ma > 6) {
          ma = 6;
        }
        ally = (np * (4 + (i64)ma) + 9) / 10;
        rt::str(rt::fi(ally), s1);
        rt::str(rt::fi(ma), s2);
        if (ma == 1) {
          s3 = rt::cata(rt::sv(s3), rt::lit(" ("), rt::sv(s1), rt::lit(" with ally)"));
        } else {
          s3 = rt::cata(rt::sv(s3), rt::lit(" ("), rt::sv(s1), rt::lit(" with "), rt::sv(s2), rt::lit(" allies)"));
        }
      }
      if (planets >= solo) {
        s3 = rt::cata(rt::sv(s3), rt::lit(", reached"));
      } else {
        rt::str(rt::fi((i64)solo - planets), s1);
        s3 = rt::cata(rt::sv(s3), rt::lit(", "), rt::sv(s1), rt::lit(" to go"));
      }
      // 4.1.36: the victory countdown of planets.nu
      if (uNuGame::v.NuVicTurns > 0) {
        rt::str(rt::fi(uNuGame::v.NuVicTurns), s1);
        rt::str(rt::fi(solo), s2);
        if (uNuGame::v.NuVicMine) {
          s3 = rt::cata(rt::lit("Win: "), rt::sv(s2), rt::lit(" planets reached - hold "), rt::sv(s1), rt::lit(" more turn"));
          if (uNuGame::v.NuVicTurns > 1) {
            s3 = rt::cata(rt::sv(s3), rt::lit("s"));
          }
          uNuGame::v.NuWinColor = 10;
        } else {
          s3 = rt::cata(rt::lit("Win: "), rt::sv(s2), rt::lit(" planets - ENEMY WINS IN "), rt::sv(s1), rt::lit(" TURN"));
          if (uNuGame::v.NuVicTurns > 1) {
            s3 = rt::cata(rt::sv(s3), rt::lit("S"));
          }
          uNuGame::v.NuWinColor = 12;
        }
      }
      NuWinInfo_r = s3;
    }
    break;
  }
  case 3: {
    NuWinInfo_r = rt::lit("Win: military score");
    break;
  }
  case 4: {
    NuWinInfo_r = rt::lit("Win: fixed number of turns");
    break;
  }
  case 5: {
    if (np > 0) {
      // 4.1.65: how many are missing
      rt::str(rt::fi(planets), s1);
      rt::str(rt::fi(np), s2);
      s3 = rt::cata(rt::lit("Win: all planets, "), rt::sv(s1), rt::lit("/"), rt::sv(s2));
      if (planets >= np) {
        s3 = rt::cata(rt::sv(s3), rt::lit(", reached"));
      } else {
        rt::str(rt::fi((i64)np - planets), s1);
        s3 = rt::cata(rt::sv(s3), rt::lit(", "), rt::sv(s1), rt::lit(" to go"));
      }
      NuWinInfo_r = s3;
    } else {
      NuWinInfo_r = rt::lit("Win: all planets");
    }
    break;
  }
  case 6: {
    NuWinInfo_r = rt::lit("Win: no winner");
    break;
  }
  case 7: {
    NuWinInfo_r = rt::lit("Win: last players standing");
    break;
  }
  case 8: {
    NuWinInfo_r = rt::lit("Win: victory score");
    break;
  }
  }
  return NuWinInfo_r;
}

// 4.1.21: number of players we offer at least this level, without one race
i32 NuRelUsed(i32 level, i32 exceptRace) {
  i32 i;
  i32 n;
  i32 NuRelUsed_r;
  n = 0;
  for (rt::Up f15(i, 1, 12); f15.go; f15.next()) {
    if (uNuGame::v.NuRel[i].known && i != exceptRace && uNuGame::v.NuRel[i].lnew >= level) {
      ++n;
    }
  }
  NuRelUsed_r = n;
  return NuRelUsed_r;
}

rt::PStr<255> NuRelName(i32 level) {
  rt::PStr<255> NuRelName_r;
  switch (level) {
  case -1: {
    rt::sassign(NuRelName_r, rt::lit("Blocked"));
    break;
  }
  case 0: {
    rt::sassign(NuRelName_r, rt::lit("None"));
    break;
  }
  case 1: {
    rt::sassign(NuRelName_r, rt::lit("Ambassador"));
    break;
  }
  case 2: {
    rt::sassign(NuRelName_r, rt::lit("Safe Passage"));
    break;
  }
  case 3: {
    rt::sassign(NuRelName_r, rt::lit("Share Intel"));
    break;
  }
  case 4: {
    rt::sassign(NuRelName_r, rt::lit("Full Alliance"));
    break;
  }
  default: {
    rt::sassign(NuRelName_r, rt::lit("\?"));
    break;
  }
  }
  return NuRelName_r;
}

// 4.1.21: VPA64DIP.INI holds the levels chosen in VPA64 for one turn:
// "Turn = n" and "race = level". c2nu sends them with the turn. A file of
// another turn is ignored.
void NuRelLoad(const rt::AStr& fn, i32 turn) {
  rt::Text t;
  rt::AStr line;
  rt::AStr k;
  rt::AStr v_;
  i32 p;
  i32 n;
  i32 l;
  i32 code;
  i32 ft;
  u8 fm;
  for (rt::Up f16(n, 1, 12); f16.go; f16.next()) {
    uNuGame::v.NuRel[n].lnew = uNuGame::v.NuRel[n].lto;
  }
  if (rt::ioresult() != 0) {
    ;
  }
  fm = rt::filemode;
  rt::filemode = 0;
  rt::assign(t, rt::sv(fn));
  rt::iochk();
  rt::reset(t);
  rt::filemode = fm;
  if (rt::ioresult() != 0) {
    return;
  }
  ft = -1;
  while (!rt::eof(t)) {
    rt::rd(t, line); rt::readln(t);
    if (rt::ioresult() != 0) {
      break;
    }
    line = uSysUtils::Trim(line);
    if ((rt::empty(line) || line[1] == ';') || line[1] == '[') {
      continue;
    }
    p = rt::pos(rt::lit("="), rt::sv(line));
    if (p == 0) {
      continue;
    }
    k = uSysUtils::UpperCase(uSysUtils::Trim(rt::copya(rt::sv(line), 1, (i64)p - 1)));
    v_ = uSysUtils::Trim(rt::copya(rt::sv(line), (i64)p + 1, 255));
    if (rt::cmp(rt::sv(k), rt::lit("TURN")) == 0) {
      rt::val(rt::sv(v_), ft, code);
      if (code != 0) {
        ft = -1;
      }
    } else if (ft == turn) {
      rt::val(rt::sv(k), n, code);
      if (code == 0 && n >= 1 && n <= 12 && uNuGame::v.NuRel[n].known) {
        rt::val(rt::sv(v_), l, code);
        if (code == 0 && l >= -1 && l <= 4) {
          uNuGame::v.NuRel[n].lnew = l;
        }
      }
    }
  }
  rt::close(t);
  rt::iochk();
}

void NuRelSave(const rt::AStr& fn, i32 turn) {
  rt::Text t;
  i32 n;
  Bool any;
  any = false;
  for (rt::Up f17(n, 1, 12); f17.go; f17.next()) {
    if (uNuGame::v.NuRel[n].known && uNuGame::v.NuRel[n].lnew != uNuGame::v.NuRel[n].lto) {
      any = true;
    }
  }
  if (rt::ioresult() != 0) {
    ;
  }
  rt::assign(t, rt::sv(fn));
  rt::iochk();
  if (!any) {
    rt::erase(t);
    if (rt::ioresult() != 0) {
      ;
    }
    return;
  }
  rt::rewrite(t);
  if (rt::ioresult() != 0) {
    return;
  }
  rt::writeln(t, {rt::fs(rt::lit("; diplomacy levels chosen in VPA64 (Alt-D) - c2nu sends them with the turn"))});
  rt::iochk();
  rt::writeln(t, {rt::fs(rt::lit("; race = level: -1 block communications, 0 none, 1 ambassador, 2 safe passage, 3 share intel, 4 full alliance"))});
  rt::iochk();
  rt::writeln(t, {rt::fs(rt::lit("[DIPLOMACY]"))});
  rt::iochk();
  rt::writeln(t, {rt::fs(rt::lit("Turn = ")), rt::fi(turn)});
  rt::iochk();
  for (rt::Up f18(n, 1, 12); f18.go; f18.next()) {
    if (uNuGame::v.NuRel[n].known && uNuGame::v.NuRel[n].lnew != uNuGame::v.NuRel[n].lto) {
      rt::writeln(t, {rt::fi(n), rt::fs(rt::lit(" = ")), rt::fi(uNuGame::v.NuRel[n].lnew)});
      rt::iochk();
    }
  }
  rt::close(t);
  rt::iochk();
}

Bool NuHullGravitonic(i32 place) {
  i32 h;
  Bool NuHullGravitonic_r;
  NuHullGravitonic_r = false;
  if (place < 1 || place > uNuGame::NuMaxHull) {
    return NuHullGravitonic_r;
  }
  if (uNuGame::v.NuHasFlags) {
    NuHullGravitonic_r = (uNuGame::v.NuHullFlags[place] & 1) != 0;
  } else {
    h = uNuGame::v.NuHullId[place];
    // older VPA64NU.INI: the three classic hulls
    NuHullGravitonic_r = (h == 44 || h == 45) || h == 46;
  }
  return NuHullGravitonic_r;
}

// 4.1.29: the hull can set the Interdict mission - flag I from c2nu.pl 0.4.28,
// else hull 123 of planets.nu, the Aggregator Class Interdictor
Bool NuHullInterdictor(i32 place) {
  Bool NuHullInterdictor_r;
  NuHullInterdictor_r = false;
  if (place < 1 || place > uNuGame::NuMaxHull) {
    return NuHullInterdictor_r;
  }
  NuHullInterdictor_r = (uNuGame::v.NuHullFlags[place] & 16) != 0 || uNuGame::v.NuHullId[place] == 123;
  return NuHullInterdictor_r;
}

rt::AStr NuHullText(i32 place) {
  rt::AStr NuHullText_r;
  NuHullText_r = rt::lit("");
  if (place >= 1 && place <= uNuGame::NuMaxHull) {
    NuHullText_r = rt::sv(uNuGame::v.NuHullTxt[place]);
  }
  return NuHullText_r;
}

rt::AStr NuHullSpecial(i32 place) {
  rt::AStr NuHullSpecial_r;
  NuHullSpecial_r = rt::lit("");
  if (place >= 1 && place <= uNuGame::NuMaxHull) {
    NuHullSpecial_r = rt::sv(uNuGame::v.NuHullSpec[place]);
  }
  return NuHullSpecial_r;
}

Bool NuHullElusive(i32 place) {
  i32 h;
  Bool NuHullElusive_r;
  NuHullElusive_r = false;
  if (place < 1 || place > uNuGame::NuMaxHull) {
    return NuHullElusive_r;
  }
  h = uNuGame::v.NuHullId[place];
  if (uNuGame::v.NuHasFlags) {
    NuHullElusive_r = (uNuGame::v.NuHullFlags[place] & 2) != 0;
  } else {
    NuHullElusive_r = ((h == 1065 || h == 1071) || h == 2065) || h == 2071;
  }
  // Topez Class Gunboat and Ru25 Gunboat: elusive where the game sets a miss rate
  if ((h == 65 || h == 71) && uNuGame::NuSetInt(rt::AStr(rt::lit("torpedomissrateforsinglegunboats"))) > 0) {
    NuHullElusive_r = true;
  }
  return NuHullElusive_r;
}

Bool NuIsRaceHull(i32 nuhull) {
  i32 i;
  Bool NuIsRaceHull_r;
  NuIsRaceHull_r = false;
  for (rt::Up f19(i, 1, uNuGame::pv.RHCount); f19.go; f19.next()) {
    if (uNuGame::pv.RaceHull[i] == nuhull) {
      NuIsRaceHull_r = true;
      return NuIsRaceHull_r;
    }
  }
  return NuIsRaceHull_r;
}

void init_() {
  uNuGame::Reset0();
}

void fini_() {
}
void reset_() {
  rt::reinit(v);
  rt::reinit(c);
  rt::reinit(pv);
}
}}
