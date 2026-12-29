// Part of GodPlanets. First version translated from vpa64/src/vpa/vpadata.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// *******************************************************************
// * VPADATA.PAS - Mainpart DATA Structures
// *
// * ${Id}: vpadata.pas,v 1.119 2016/07/16 07:55:40 sfplanets Exp $
// *
// *******************************************************************
#include <cmath>
#include <map>
#include <algorithm>
#include <vector>
#include "VPAData.h"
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
#include "VPA4.h"
#include "VPACC.h"
#include "VPAExit.h"
#include "VPAInit.h"
namespace GodPlanet {
namespace uVPAData {
V_ v;
C_ c;
struct IonFixL_e;
struct TPt;
constexpr int IonFixMax = 400;
#pragma pack(push,1)
struct IonFixL_e {
  i16 sh, dx, dy;
};
#pragma pack(pop)
static_assert(sizeof(IonFixL_e)==6);
using ArrayType = rt::Arr<rt::Arr<u8,0,20>,1,168>;
using TReach = rt::Arr<rt::Arr<Bool,-170,170>,-170,170>;
#pragma pack(push,1)
struct TPt {
  i16 ex, ey, wx, wy, pl;
};
#pragma pack(pop)
static_assert(sizeof(TPt)==10);
void* TH48Ptr(void* p, i16 i);
void NewPlanetExpData(uVPAData::TRec* t);
void NewShipExpData(uVPAData::TRec* t);
void ConvertDatabase6();
Bool FreeDataMemory(i32 size, Bool critical);
i16 TimDist(i16 dx, i16 dy);
i32 NuFuelMods(i16 owner, i16 hull, i32 f);
Bool IonDragHost(i16 sx, i16 sy, i16 moves, uVPAData::TIonDrag& d);
rt::PStr<255> IonT0(rt::PStr<255> s);
void IonFixLoad();
i32 RmxLineId(const rt::AStr& line);
Bool RmxStars(const rt::AStr& line);
void RmxSplit(const rt::AStr& line, rt::AStr& ord, rt::AStr& rem);
#pragma pack(push,1)
struct PV {
  i16 IonFixN;
  rt::Arr<uVPAData::IonFixL_e,1,400> IonFixL;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  rt::Arr<rt::PStr<17>,7,23> NuBaseOrd = {{rt::PStr<17>(rt::lit("Send Megacredits")), rt::PStr<17>(rt::lit("Recv Megacredits")), rt::PStr<17>(rt::lit("Lay Mines")), 
        rt::PStr<17>(rt::lit("Lay Web Mines")), rt::PStr<17>(rt::lit("Mine Sweep")), rt::PStr<17>(rt::lit("Send Fighters")), 
        rt::PStr<17>(rt::lit("Receive Fighters")), rt::PStr<17>(rt::lit("Upgrade to CCC")), rt::PStr<17>(rt::lit("Make Homeworld")), 
        rt::PStr<17>(rt::lit("Send Duranium")), rt::PStr<17>(rt::lit("Receive Duranium")), rt::PStr<17>(rt::lit("Send Tritanium")), 
        rt::PStr<17>(rt::lit("Receive Tritanium")), rt::PStr<17>(rt::lit("Send Molybdenum")), rt::PStr<17>(rt::lit("Recv Molybdenum")), 
        rt::PStr<17>(rt::lit("Send Supplies")), rt::PStr<17>(rt::lit("Receive Supplies"))}};
  i16 IonFixT = -1;
  i16 RmxPid = -1;
  rt::PStr<255> RmxOrd = {};
  Bool RmxFest = uAuxF::No;
  Bool RmxFound = uAuxF::No;
  double StartT0 = 0.0;
  uVPAData::ArrayType* TimDist_fuel_ptr = nullptr;
};
#pragma pack(pop)
static PC pc;

void CheckMem(i32 m) {
  if (uTPCompat::MaxAvail() < (i64)m + 15) {
    rt::runerror(250);
  }
}

void LockReservedMemory() {
  if (uVPAData::c.ResMem != nullptr) {
    rt::runerror(251);
  }
  if (uTPCompat::MaxAvail() < uVPAData::ReservedMemory) {
    rt::runerror(250);
  }
  rt::getmem(uVPAData::c.ResMem, uVPAData::ReservedMemory);
}

void UnLockReservedMemory(i32 m) {
  if (uVPAData::c.ResMem == nullptr) {
    rt::runerror(251);
  }
  // PORT: size check against the DOS memory reserve removed
  rt::freemem((void*)uVPAData::c.ResMem);
  uVPAData::c.ResMem = nullptr;
}

i32 Distance2(i16 x1, i16 y1, i16 x2, i16 y2) {
  i32 dx;
  i32 dy;
  i32 Distance2_r;
  dx = x1 - x2;
  dy = y1 - y2;
  if (uScreen::c.MapWrap) {
    while (2 * (i64)dx > uScreen::c.MapSize) {
      dx = (i64)dx - uScreen::c.MapSize;
    }
    while (2 * (i64)dx < -uScreen::c.MapSize) {
      dx = (i64)dx + uScreen::c.MapSize;
    }
    while (2 * (i64)dy > uScreen::c.MapSize) {
      dy = (i64)dy - uScreen::c.MapSize;
    }
    while (2 * (i64)dy < -uScreen::c.MapSize) {
      dy = (i64)dy + uScreen::c.MapSize;
    }
  }
  Distance2_r = (i64)dx * dx + (i64)dy * dy;
  return Distance2_r;
}

i32 Distance(i16 x1, i16 y1, i16 x2, i16 y2) {
  i32 Distance_r;
  Distance_r = rt::trunc_(rt::sqrt_((double)uVPAData::Distance2(x1, y1, x2, y2)));
  return Distance_r;
}

i32 Distance2Wrap(i16 x1, i16 y1, i16 x2, i16 y2) {
  i32 dx;
  i32 dy;
  i32 t;
  i32 Distance2Wrap_r;
  dx = rt::abs64(x1 - x2);
  dy = rt::abs64(y1 - y2);
  if (uScreen::c.MapWrap) {
    t = (i64)uScreen::c.MapSize - dx;
    if (dx > t) {
      dx = t;
    }
    t = (i64)uScreen::c.MapSize - dy;
    if (dy > t) {
      dy = t;
    }
  }
  Distance2Wrap_r = (i64)dx * dx + (i64)dy * dy;
  return Distance2Wrap_r;
}

i32 Ceil(float a) {
  i32 Ceil_r;
  if (rt::frac_((double)a) == 0.0) {
    Ceil_r = rt::round_((double)a);
  } else if (a > 0.0f) {
    Ceil_r = rt::round_((double)(a + 0.5f));
  } else {
    Ceil_r = rt::round_((double)(a - 0.5f));
  }
  return Ceil_r;
}

i32 ERND(float a) {
  float f;
  i32 b;
  i32 ERND_r;
  f = (float)rt::frac_((double)a);
  b = rt::trunc_((double)a);
  if (b / 2 * 2 == b) {
    if (f <= 0.5f) {
      ERND_r = b;
    } else {
      ERND_r = (i64)b + 1;
    }
  } else if (f < 0.5f) {
    ERND_r = b;
  } else {
    ERND_r = (i64)b + 1;
  }
  return ERND_r;
}

uVPAData::TRec* TSearch(i16 turn) {
  uVPAData::TRec* t;
  uVPAData::TRec* TSearch_r;
  t = uVPAData::c.TEnd;
  while (t != nullptr && rt::nn(t)->turn != turn) {
    t = rt::nn(t)->prev;
  }
  TSearch_r = t;
  return TSearch_r;
}

i16 PSearchXY(i16 xx, i16 yy) {
  i16 i;
  uVPAData::TurnData* data;
  i16 PSearchXY_r;
  PSearchXY_r = 0;
  if (uVPAData::v.TTurn == nullptr || rt::nn(uVPAData::v.TTurn)->data == nullptr) {
    data = rt::nn(uVPAData::c.TEnd)->data;
  } else {
    data = rt::nn(uVPAData::v.TTurn)->data;
  }
  {
    auto& w1 = (*rt::nn(data));
    for (rt::Up f1(i, 1, uVPAData::NUM_PLANETS); f1.go; f1.next()) {
      if (w1.xyplan[i][1] == xx && w1.xyplan[i][2] == yy) {
        PSearchXY_r = i;
        break;
      }
    }
  }
  return PSearchXY_r;
}

i16 PSearchNm(rt::PStr<20> s) {
  u16 i;
  u16 found;
  u16 len;
  i16 PSearchNm_r;
  len = rt::as<u8>(s);
  found = 0;
  for (rt::Up f2(i, rt::as<u8>(s) + 1, 20); f2.go; f2.next()) {
    s[i] = ' ';
  }
  rt::as<u8>(s) = 20;
  {
    auto& w2 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    for (rt::Up f3(i, 1, uVPAData::NUM_PLANETS); f3.go; f3.next()) {
      if (w2.xyplan[i][1] != -1 && uStrF::StrCmp(rt::PStr<40>(rt::sv((*rt::nn(uVPAData::v.PlanName))[i])), rt::PStr<40>(rt::sv(s)), rt::as<u8>(s))) {
        found = i;
        break;
      }
    }
    rt::as<u8>(s) = len;
    if (found == 0) {
      for (rt::Up f4(i, 1, uVPAData::NUM_PLANETS); f4.go; f4.next()) {
        if (w2.xyplan[i][1] != -1 && uStrF::StrCmp(rt::PStr<40>(rt::sv((*rt::nn(uVPAData::v.PlanName))[i])), rt::PStr<40>(rt::sv(s)), rt::as<u8>(s))) {
          found = i;
          break;
        }
      }
    }
  }
  PSearchNm_r = found;
  return PSearchNm_r;
}

i16 PDSearch(i16 id) {
  i16 i;
  i16 PDSearch_r;
  for (rt::Up f5(i, 1, uVPAData::c.PDisN); f5.go; f5.next()) {
    if ((*rt::nn(uVPAData::c.PDis))[i].id == id) {
      PDSearch_r = i;
      return PDSearch_r;
    }
  }
  PDSearch_r = 0;
  return PDSearch_r;
}

i16 BDSearch(i16 id) {
  i16 i;
  i16 BDSearch_r;
  for (rt::Up f6(i, 1, uVPAData::c.BDisN); f6.go; f6.next()) {
    if ((*rt::nn(uVPAData::c.BDis))[i].id == id) {
      BDSearch_r = i;
      return BDSearch_r;
    }
  }
  BDSearch_r = 0;
  return BDSearch_r;
}

// 4.1.0: file layout: owner..WW (92 bytes), 10 launchers, 10 torpedoes, fighters..cBn (22 bytes)
void BaseFromDat(uVPAData::BDatRec& d, uVPAData::BRec& b) {
  rt::fill(&b, (int)sizeof(uVPAData::BRec), (int)0);
  // 4.1.74: hull places 21..MAX_RH, LL[11], TT[11] = 0
  rt::move(&d[1], &b, 72);
  // 4.1.74: owner..HH[20]
  rt::move(&d[73], &b.WW, 40);
  // WW, LL[1..10]
  rt::move(&d[113], &b.TT, 20);
  rt::move(&d[133], &b.fighters, 22);
}

void BaseToDat(uVPAData::BRec& b, uVPAData::BDatRec& d) {
  rt::move(&b, &d[1], 72);
  // 4.1.74: owner..HH[20]
  rt::move(&b.WW, &d[73], 40);
  rt::move(&b.TT, &d[113], 20);
  rt::move(&b.fighters, &d[133], 22);
}

// 4.1.74: BRec of 4.1.73 and older: owner..HH[20] (72 bytes), WW..cBn (86 bytes)
void BaseFromOld(uVPAData::OldBRec& o, uVPAData::BRec& b) {
  rt::fill(&b, (int)sizeof(uVPAData::BRec), (int)0);
  rt::move(&o[1], &b, 72);
  rt::move(&o[73], &b.WW, 86);
}

void BaseToOld(uVPAData::BRec& b, uVPAData::OldBRec& o) {
  rt::move(&b, &o[1], 72);
  rt::move(&b.WW, &o[73], 86);
}

// 4.1.75: base record of a file with "places" hull places (>=20): owner..HH[20] (72 bytes),
// HH[21..places], WW..cBn (86 bytes) - OldBRecSize+(places-20)*2 bytes.  Places beyond
// MAX_RH are dropped.
void BaseFromN(void* o, i16 places, uVPAData::BRec& b) {
  i16 n;
  rt::fill(&b, (int)sizeof(uVPAData::BRec), (int)0);
  if (places < 20) {
    return;
  }
  n = places;
  if (n > uVPAData::MAX_RH) {
    n = uVPAData::MAX_RH;
  }
  rt::move(o, &b, 72);
  if (n > 20) {
    rt::move((void*)(u64)((u64)(i64)o + 72), &b.HH[21], (n - 20) * 2);
  }
  rt::move((void*)(u64)((u64)(i64)o + 72 + (u64)(places - 20) * 2), &b.WW, 86);
}

Bool BaseHas48(uVPAData::BRec& b) {
  i16 i;
  Bool BaseHas48_r;
  BaseHas48_r = uAuxF::Yes;
  for (rt::Up f7(i, 21, uVPAData::MAX_RH); f7.go; f7.next()) {
    if (b.HH[i] != 0) {
      return BaseHas48_r;
    }
  }
  BaseHas48_r = uAuxF::No;
  return BaseHas48_r;
}

// 4.1.74: VPA64BASEn.INI, c2nu.pl 0.4.40: [HULLNOW]/[HULLOLD] planet=hulls of the places 21,22,...
// in store (as ordered / at the beginning of the turn).  Without a line the places stay 0.
Bool Hull48Get(Bool old, i16 id, uVPAData::BRec& b) {
  rt::Text tf;
  rt::AStr s;
  rt::AStr v_;
  rt::PStr<12> want;
  rt::PStr<12> sec;
  i16 p;
  i16 q;
  i16 n;
  i32 k;
  i32 code;
  u8 fm;
  Bool Hull48Get_r;
  Hull48Get_r = uAuxF::No;
  for (rt::Up f8(n, 21, uVPAData::MAX_RH); f8.go; f8.next()) {
    b.HH[n] = 0;
  }
  if (!uVPAData::v.Addon.NU) {
    return Hull48Get_r;
  }
  if (old) {
    rt::sassign(want, rt::lit("[HULLOLD]"));
  } else {
    rt::sassign(want, rt::lit("[HULLNOW]"));
  }
  if (rt::ioresult() != 0) {
    ;
  }
  fm = rt::filemode;
  rt::filemode = 0;
  rt::assign(tf, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64BASE"), rt::sv(uVPAData::v.plstr), rt::lit(".INI")));
  rt::reset(tf);
  rt::filemode = fm;
  if (rt::ioresult() != 0) {
    return Hull48Get_r;
  }
  sec.len = 0;
  while (!rt::eof(tf)) {
    rt::rd(tf, s); rt::readln(tf);
    if (rt::ioresult() != 0) {
      break;
    }
    if (rt::empty(s)) {
      continue;
    }
    if (s[1] == '[') {
      rt::sassign(sec, rt::sv(uSysUtils::UpperCase(rt::copya(rt::sv(s), 1, 12))));
    } else if (rt::cmp(rt::sv(sec), rt::sv(want)) == 0) {
      p = rt::pos(rt::lit("="), rt::sv(s));
      if (p > 1) {
        rt::val(rt::sv(rt::copya(rt::sv(s), 1, p - 1)), k, code);
        if (code == 0 && k == id) {
          v_ = rt::cata(rt::sv(rt::copya(rt::sv(s), p + 1, rt::length(rt::sv(s)))), rt::lit(","));
          // 4.1.75: was 255
          n = 21;
          while (n <= uVPAData::MAX_RH && !rt::empty(v_)) {
            q = rt::pos(rt::lit(","), rt::sv(v_));
            if (q == 0) {
              break;
            }
            rt::val(rt::sv(rt::copya(rt::sv(v_), 1, q - 1)), k, code);
            if (code == 0) {
              b.HH[n] = k;
            }
            rt::del(v_, 1, q);
            ++n;
          }
          Hull48Get_r = uAuxF::Yes;
          break;
        }
      }
    }
  }
  rt::close(tf);
  if (rt::ioresult() != 0) {
    ;
  }
  return Hull48Get_r;
}

// 4.1.74: TRUEHULL.DAT has eleven rows of 20 places; planets.nu (c2nu.pl 0.4.40) lists the
// hulls of the own race up to MAX_RH in [TRUEHULL] of VPA64NU.INI ("race = place,place,...")
// and in [GAME] HullsCut how many planets.nu lists beyond that
void ReadTrueHull(rt::File& f) {
  rt::Arr<rt::Arr<u16,1,20>,1,11> th;
  i16 i;
  i16 k;
  i16 r;
  i16 n;
  rt::Text tf;
  rt::AStr s;
  rt::PStr<255> sec;
  rt::PStr<255> key;
  i16 p;
  i32 x;
  i32 code;
  u8 fm;
  rt::Arr<u16,1,255> l;
  rt::fill(&uVPAData::v.RaceHull, 6120, (int)0);
  rt::fill(&th, 440, (int)0);
  rt::blockread(f, &th, 440);
  // 4.0: the file has eleven rows
  for (rt::Up f9(i, 1, 11); f9.go; f9.next()) {
    for (rt::Up f10(k, 1, 20); f10.go; f10.next()) {
      uVPAData::v.RaceHull[i][k] = th[i][k];
    }
  }
  uVPAData::v.NuHullSlots = 0;
  uVPAData::v.NuHullsCut = 0;
  if (!uVPAData::v.Addon.NU) {
    return;
  }
  r = uVPAData::c.Race[uVPAData::v.player];
  if (r >= 1 && r <= uVPAData::NUM_RACES) {
    while (uVPAData::v.NuHullSlots < uVPAData::MAX_RH && uVPAData::v.RaceHull[r][uVPAData::v.NuHullSlots + 1] != 0) {
      ++uVPAData::v.NuHullSlots;
    }
  }
  if (rt::ioresult() != 0) {
    ;
  }
  fm = rt::filemode;
  rt::filemode = 0;
  rt::assign(tf, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64NU.INI")));
  rt::reset(tf);
  rt::filemode = fm;
  if (rt::ioresult() != 0) {
    return;
  }
  sec.len = 0;
  while (!rt::eof(tf)) {
    rt::rd(tf, s); rt::readln(tf);
    if (rt::ioresult() != 0) {
      break;
    }
    while (!rt::empty(s) && rt::in(s[1], {{' ',' '}, {0x09,0x09}})) {
      rt::del(s, 1, 1);
    }
    if (rt::empty(s) || s[1] == ';') {
      continue;
    }
    if (s[1] == '[') {
      rt::sassign(sec, rt::sv(uSysUtils::UpperCase(s)));
      continue;
    }
    p = rt::pos(rt::lit("="), rt::sv(s));
    if (p < 2) {
      continue;
    }
    rt::sassign(key, rt::sv(uSysUtils::UpperCase(rt::copya(rt::sv(s), 1, p - 1))));
    while (!rt::empty(key) && rt::in(key[key.len], {{' ',' '}, {0x09,0x09}})) {
      rt::del(key, key.len, 1);
    }
    s = rt::copya(rt::sv(s), p + 1, rt::length(rt::sv(s)));
    // 4.1.75: was 255
    if (rt::cmp(rt::sv(rt::copy(rt::sv(sec), 1, 6)), rt::lit("[GAME]")) == 0 && rt::cmp(rt::sv(key), rt::lit("HULLSCUT")) == 0) {
      while (!rt::empty(s) && s[1] == ' ') {
        rt::del(s, 1, 1);
      }
      rt::val(rt::sv(s), x, code);
      if (code == 0 && x > uVPAData::v.NuHullsCut) {
        uVPAData::v.NuHullsCut = x;
      }
    } else if (rt::cmp(rt::sv(rt::copy(rt::sv(sec), 1, 10)), rt::lit("[TRUEHULL]")) == 0) {
      rt::val(rt::sv(key), x, code);
      if ((code != 0 || x < 1) || x > uVPAData::NUM_RACES) {
        continue;
      }
      r = x;
      n = 0;
      k = 0;
      s = rt::cata(rt::sv(s), rt::lit(","));
      while (!rt::empty(s)) {
        p = rt::pos(rt::lit(","), rt::sv(s));
        if (p == 0) {
          break;
        }
        rt::sassign(key, rt::sv(rt::copya(rt::sv(s), 1, p - 1)));
        rt::del(s, 1, p);
        while (!rt::empty(key) && key[1] == ' ') {
          rt::del(key, 1, 1);
        }
        while (!rt::empty(key) && key[key.len] == ' ') {
          rt::del(key, key.len, 1);
        }
        if (rt::empty(key)) {
          continue;
        }
        rt::val(rt::sv(key), x, code);
        if (code != 0) {
          continue;
        }
        if (n < uVPAData::MAX_RH) {
          ++n;
          if (x < 0 || x > uVPAData::NUM_HULLS) {
            x = 0;
          }
          l[n] = x;
        } else {
          ++k;
        }
      }
      if (n > 0) {
        for (rt::Up f11(i, 1, uVPAData::MAX_RH); f11.go; f11.next()) {
          if (i <= n) {
            uVPAData::v.RaceHull[r][i] = l[i];
          } else {
            uVPAData::v.RaceHull[r][i] = 0;
          }
        }
        if (r == uVPAData::c.Race[uVPAData::v.player]) {
          uVPAData::v.NuHullSlots = n;
          if (k > uVPAData::v.NuHullsCut) {
            uVPAData::v.NuHullsCut = k;
          }
        }
      }
    }
  }
  rt::close(tf);
  if (rt::ioresult() != 0) {
    ;
  }
  if (uVPAData::v.NuHullsCut > 0) {
    rt::writeln(rt::Output);
    rt::writeln(rt::Output, {rt::fs(rt::lit("WARNING: planets.nu lists ")), rt::fi(uVPAData::v.NuHullSlots + uVPAData::v.NuHullsCut), rt::fs(rt::lit(" hulls your race can build, VPA64 handles"))});
    rt::writeln(rt::Output, {rt::fs(rt::lit("         only the first ")), rt::fi(uVPAData::MAX_RH), rt::fs(rt::lit(": ")), rt::fi(uVPAData::v.NuHullsCut), rt::fs(rt::lit(" cannot be built here (use the planets.nu client)."))});
    uVPAData::StartLog(rt::cat(rt::lit("WARNING: "), rt::sv(uStrF::NStr0(uVPAData::v.NuHullsCut)), rt::lit(" buildable hulls beyond "), rt::sv(uStrF::NStr0(uVPAData::MAX_RH)), rt::lit(" cut off")));
    uVPAData::c.GPause = uAuxF::Yes;
  }
}

void ReadBaseDat(rt::File& f, uVPAData::BRec& b) {
  uVPAData::BDatRec d;
  rt::blockread(f, &d, 154);
  uVPAData::BaseFromDat(d, b);
}

// 4.1.0: VPA64BASEn.INI, written by c2nu.pl 0.4.14 on every unpack:
// [NOW]  planet=launchers,torpedoes   of type 11 on the base, as ordered
// [OLD]  the same at the beginning of the turn
// VPA64 rewrites [NOW] when it saves; c2nu.pl reads it for the turn file.
Bool Base11Get(Bool old, i16 id, i16& l, i16& t) {
  rt::Text tf;
  rt::PStr<255> s;
  rt::PStr<5> want;
  rt::PStr<5> sec;
  i16 p;
  i16 q;
  i32 k;
  i32 code;
  u8 fm;
  Bool Base11Get_r;
  Base11Get_r = uAuxF::No;
  l = 0;
  t = 0;
  if (!uVPAData::v.Addon.NU) {
    return Base11Get_r;
  }
  if (old) {
    rt::sassign(want, rt::lit("[OLD]"));
  } else {
    rt::sassign(want, rt::lit("[NOW]"));
  }
  if (rt::ioresult() != 0) {
    ;
  }
  fm = rt::filemode;
  rt::filemode = 0;
  rt::assign(tf, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64BASE"), rt::sv(uVPAData::v.plstr), rt::lit(".INI")));
  rt::reset(tf);
  rt::filemode = fm;
  if (rt::ioresult() != 0) {
    return Base11Get_r;
  }
  sec.len = 0;
  while (!rt::eof(tf)) {
    rt::rd(tf, s); rt::readln(tf);
    if (rt::ioresult() != 0) {
      break;
    }
    if (rt::empty(s)) {
      continue;
    }
    if (s[1] == '[') {
      rt::sassign(sec, rt::sv(rt::copy(rt::sv(s), 1, 5)));
    } else if (rt::cmp(rt::sv(sec), rt::sv(want)) == 0) {
      p = rt::pos(rt::lit("="), rt::sv(s));
      q = rt::pos(rt::lit(","), rt::sv(s));
      if (p > 1 && q > p) {
        rt::val(rt::sv(rt::copy(rt::sv(s), 1, p - 1)), k, code);
        if (code == 0 && k == id) {
          rt::val(rt::sv(rt::copy(rt::sv(s), p + 1, q - p - 1)), k, code);
          if (code == 0) {
            l = k;
          }
          rt::val(rt::sv(rt::copy(rt::sv(s), q + 1, 255)), k, code);
          if (code == 0) {
            t = k;
          }
          Base11Get_r = uAuxF::Yes;
          break;
        }
      }
    }
  }
  rt::close(tf);
  if (rt::ioresult() != 0) {
    ;
  }
  return Base11Get_r;
}

// 4.1.74: entry i (1..) of a block of TH48
void* TH48Ptr(void* p, i16 i) {
  void* TH48Ptr_r;
  TH48Ptr_r = (void*)(u64)((u64)(i64)p + (u64)(i - 1) * (int)sizeof(uVPAData::TH48));
  return TH48Ptr_r;
}

void Base11Save() {
  rt::Text tf;
  i16 i;
  i16 id;
  i16 pass;
  i16 l;
  i16 t;
  uVPAData::BRec* b;
  rt::Arr<uAuxF::IntArr*,1,2> ol;
  rt::Arr<uAuxF::IntArr*,1,2> ot;
  uVPAData::TH48* oh;
  uVPAData::BRec bb;
  i16 m;
  if ((!uVPAData::v.Addon.NU || uVPAData::c.BDis == nullptr) || uVPAData::c.BDisN <= 0) {
    return;
  }
  if (rt::ioresult() != 0) {
    ;
  }
  rt::getmem(oh, (i32)uVPAData::c.BDisN * (int)sizeof(uVPAData::TH48));
  // 4.1.74
  for (rt::Up f12(i, 1, uVPAData::c.BDisN); f12.go; f12.next()) {
    uVPAData::Hull48Get(uAuxF::Yes, (*rt::nn(uVPAData::c.BDis))[i].id, bb);
    rt::move(&bb.HH[21], uVPAData::TH48Ptr(oh, i), (int)sizeof(uVPAData::TH48));
  }
  rt::getmem(ol[1], uVPAData::c.BDisN * 2);
  rt::getmem(ol[2], uVPAData::c.BDisN * 2);
  for (rt::Up f13(i, 1, uVPAData::c.BDisN); f13.go; f13.next()) {
    uVPAData::Base11Get(uAuxF::Yes, (*rt::nn(uVPAData::c.BDis))[i].id, l, t);
    (*rt::nn(ol[1]))[i] = l;
    (*rt::nn(ol[2]))[i] = t;
  }
  rt::assign(tf, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64BASE"), rt::sv(uVPAData::v.plstr), rt::lit(".INI")));
  rt::rewrite(tf);
  if (rt::ioresult() == 0) {
    rt::writeln(tf, {rt::fs(rt::lit("; launchers and torpedoes of type 11 (Quantum) on the own starbases"))});
    rt::writeln(tf, {rt::fs(rt::lit("; planet=launchers,torpedoes   [NOW] as ordered, [OLD] at the beginning of the turn"))});
    for (rt::Up f14(pass, 1, 2); f14.go; f14.next()) {
      if (pass == 1) {
        rt::writeln(tf, {rt::fs(rt::lit("[NOW]"))});
      } else {
        rt::writeln(tf, {rt::fs(rt::lit("[OLD]"))});
      }
      for (rt::Up f15(i, 1, uVPAData::c.BDisN); f15.go; f15.next()) {
        id = (*rt::nn(uVPAData::c.BDis))[i].id;
        l = (*rt::nn(ol[1]))[i];
        t = (*rt::nn(ol[2]))[i];
        if (pass == 1) {
          b = rt::nn(rt::nn(uVPAData::c.TEnd)->data)->base[id];
          if (b != nullptr) {
            l = rt::nn(b)->LL[11];
            t = rt::nn(b)->TT[11];
          }
        }
        rt::writeln(tf, {rt::fi(id), rt::fs(rt::lit("=")), rt::fi(l), rt::fs(rt::lit(",")), rt::fi(t)});
      }
    }
    if (uVPAData::v.NuHullSlots > 20) {
      // 4.1.74: hull places 21..NuHullSlots
      rt::writeln(tf, {rt::fs(rt::lit("; planet=hulls of the places 21,22,... in store   [HULLNOW] as ordered, [HULLOLD] at the beginning of the turn"))});
      for (rt::Up f16(pass, 1, 2); f16.go; f16.next()) {
        if (pass == 1) {
          rt::writeln(tf, {rt::fs(rt::lit("[HULLNOW]"))});
        } else {
          rt::writeln(tf, {rt::fs(rt::lit("[HULLOLD]"))});
        }
        for (rt::Up f17(i, 1, uVPAData::c.BDisN); f17.go; f17.next()) {
          id = (*rt::nn(uVPAData::c.BDis))[i].id;
          rt::move(uVPAData::TH48Ptr(oh, i), &bb.HH[21], (int)sizeof(uVPAData::TH48));
          b = rt::nn(rt::nn(uVPAData::c.TEnd)->data)->base[id];
          if (pass == 1 && b != nullptr) {
            rt::move(&rt::nn(b)->HH[21], &bb.HH[21], (int)sizeof(uVPAData::TH48));
          }
          rt::write(tf, {rt::fi(id), rt::fs(rt::lit("="))});
          for (rt::Up f18(m, 21, uAuxF::Min(uVPAData::v.NuHullSlots, uVPAData::MAX_RH)); f18.go; f18.next()) {
            if (m > 21) {
              rt::write(tf, {rt::fs(rt::lit(","))});
            }
            rt::write(tf, {rt::fi(bb.HH[m])});
          }
          rt::writeln(tf);
        }
      }
    }
    rt::close(tf);
  }
  if (rt::ioresult() != 0) {
    ;
  }
  rt::freemem((void*)ol[1]);
  rt::freemem((void*)ol[2]);
  rt::freemem((void*)oh);
}

void LoadBDis(i16 id, uVPAData::BRec& b) {
  i16 i;
  rt::File f;
  if (uVPAData::v.SimActive && uVPAData::v.SimBDisHook != nullptr) {
    // 4.1.48: the start of the simulated turn
    if (uVPAData::v.SimBDisHook(id, b)) {
      return;
    }
  }
  i = uVPAData::BDSearch(id);
  // MUST be i<>0
  uVPAData::OpenRW(f, rt::PStr<24>(rt::cat(rt::sv(uVPAData::c.xFName[uVPAData::Ba]), rt::sv(uVPAData::v.plstr), rt::lit(".DIS"))), uAuxF::Yes);
  rt::seek(f, (*rt::nn(uVPAData::c.BDis))[i].fpos);
  uVPAData::ReadBaseDat(f, b);
  // 4.1.0
  uVPAData::CloseData(f);
  uVPAData::Base11Get(uAuxF::Yes, id, b.LL[11], b.TT[11]);
  uVPAData::Hull48Get(uAuxF::Yes, id, b);
}

Bool ShipIsHere(i16 i, i16 x, i16 y) {
  uVPAData::SRec* h;
  Bool ShipIsHere_r;
  h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
  ShipIsHere_r = h != nullptr && rt::nn(h)->when == uVPAData::v.turn && rt::nn(h)->x == x && rt::nn(h)->y == y;
  return ShipIsHere_r;
}

Bool ShipIsCloaking(i16 player, i16 mission) {
  Bool ShipIsCloaking_r;
  ShipIsCloaking_r = (rt::in(mission, {{10,10}, {uVPAData::c.ExtMissionsStartAt + 10,uVPAData::c.ExtMissionsStartAt + 10}}) || (uVPAData::c.Race[player] == 3 && rt::in(mission, {{9,9}, {uVPAData::c.ExtMissionsStartAt + 9,uVPAData::c.ExtMissionsStartAt + 9}, {uVPAData::c.ExtMissionsStartAt + 11,uVPAData::c.ExtMissionsStartAt + 11}}))) || (uVPAData::v.Addon.NU && uVPAData::c.Race[player] == 3 && mission == 21);
  return ShipIsCloaking_r;
}

i16 MSearchXY(i16 x, i16 y) {
  i16 i;
  uVPAData::MRec* m;
  i16 MSearchXY_r;
  for (rt::Up f19(i, 1, 500); f19.go; f19.next()) {
    m = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[i];
    if (m != nullptr && rt::nn(m)->x == x && rt::nn(m)->y == y) {
      MSearchXY_r = i;
      return MSearchXY_r;
    }
  }
  MSearchXY_r = 0;
  return MSearchXY_r;
}

Bool EraseGameFile(const rt::PStr<255>& name) {
  rt::File f;
  Bool EraseGameFile_r;
  rt::assign(f, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(name)));
  rt::erase(f);
  EraseGameFile_r = rt::ioresult() == 0;
  return EraseGameFile_r;
}

Bool OpenFile(rt::File& f, rt::PStr<79> name, u8 mode, Bool mustbe) {
  Bool OpenFile_r;
  OpenFile_r = uAuxF::No;
  if (rt::ioresult() != 0) {
    // PORT
    ;
  }
  rt::filemode = mode | 64;
  // PORT: allow shared open
  rt::assign(f, rt::sv(uTPCompat::FindShared(rt::PStr<255>(rt::sv(name)))));
  // 4.0a16
  rt::reset(f, 1);
  if (rt::ioresult() != 0 || rt::filesize(f) == 0) {
    if (mustbe) {
      rt::writeln(rt::Output, {rt::fs(rt::lit("\015\012Can't read file ")), rt::fs(rt::sv(name))});
      if (rt::pos(rt::lit(":"), rt::sv(name)) == 0 && rt::pos(rt::lit("\\"), rt::sv(name)) == 0) {
        uTPCompat::WriteSharedPlaces();
      }
      // 4.1.25
      rt::halt(0);
    } else {
      return OpenFile_r;
    }
  }
  OpenFile_r = uAuxF::Yes;
  return OpenFile_r;
}

rt::PStr<20> BaseOrdName(i16 o) {
  rt::PStr<20> BaseOrdName_r;
  if (o >= 0 && o <= 6) {
    rt::sassign(BaseOrdName_r, rt::sv(uVPAData::c.BaseOrd[o]));
  } else if (o >= 7 && o <= 23) {
    rt::sassign(BaseOrdName_r, rt::sv(uVPAData::pc.NuBaseOrd[o]));
  } else {
    rt::sassign(BaseOrdName_r, rt::cat(rt::lit("NU order "), rt::sv(uStrF::NStr0(o))));
  }
  return BaseOrdName_r;
}

Bool OpenData(rt::File& f, rt::PStr<24> name, Bool mustbe) {
  Bool OpenData_r;
  OpenData_r = uAuxF::No;
  if (rt::ioresult() != 0) {
    // PORT: drop stale I/O error
    ;
  }
  if (uVPAData::c.addir[0] != 0x00) {
    if (rt::cmp(rt::sv(uTPCompat::V64(rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::sv(name)))), rt::lit("")) == 0) {
      ;
    }
  }
  // 4.0a5
  rt::sassign(name, rt::sv(uTPCompat::V64(rt::PStr<255>(rt::sv(uVPAData::c.addir)), rt::PStr<255>(rt::sv(name)))));
  // 4.0a5: VPA64 file names
  rt::filemode = 64;
  // PORT: allow shared open
  rt::assign(f, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(name)));
  rt::reset(f, 1);
  if (rt::ioresult() != 0 || rt::filesize(f) == 0) {
    rt::assign(f, rt::sv(uTPCompat::FindShared(rt::PStr<255>(rt::sv(name)))));
    // 4.0a16
    rt::reset(f, 1);
    if (rt::ioresult() != 0 || rt::filesize(f) == 0) {
      if (mustbe) {
        rt::writeln(rt::Output, {rt::fs(rt::lit("\015\012Can't read file ")), rt::fs(rt::sv(name)), rt::fs(rt::lit(" (looked in ")), rt::fs(rt::sv(uVPAData::c.addir)), rt::fs(rt::lit(", the current directory, the VPA64 directory and the one above)"))});
        rt::halt(0);
      } else {
        return OpenData_r;
      }
    }
  }
  OpenData_r = uAuxF::Yes;
  return OpenData_r;
}

Bool Exists(rt::PStr<24> name) {
  rt::File f;
  Bool Exists_r;
  Exists_r = uAuxF::No;
  if (rt::ioresult() != 0) {
    // PORT
    ;
  }
  rt::sassign(name, rt::sv(uTPCompat::V64(rt::PStr<255>(rt::sv(uVPAData::c.addir)), rt::PStr<255>(rt::sv(name)))));
  // 4.0a5
  rt::filemode = 64;
  // PORT: allow shared open
  rt::assign(f, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(name)));
  rt::reset(f, 1);
  if (rt::ioresult() != 0 || rt::filesize(f) == 0) {
    return Exists_r;
  }
  rt::close(f);
  Exists_r = uAuxF::Yes;
  return Exists_r;
}

Bool OpenRW(rt::File& f, rt::PStr<24> name, Bool mustbe) {
  Bool OpenRW_r;
  OpenRW_r = uAuxF::Yes;
  if (rt::ioresult() != 0) {
    // PORT
    ;
  }
  rt::sassign(name, rt::sv(uTPCompat::V64(rt::PStr<255>(rt::sv(uVPAData::c.addir)), rt::PStr<255>(rt::sv(name)))));
  // 4.0a5
  rt::filemode = 66;
  // PORT: allow shared open
  rt::assign(f, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(name)));
  rt::reset(f, 1);
  if (rt::ioresult() != 0) {
    if (mustbe) {
      rt::writeln(rt::Output, {rt::fs(rt::lit("\015\012Can't read/write file ")), rt::fs(rt::sv(uVPAData::c.addir)), rt::fs(rt::sv(name))});
      rt::halt(0);
    } else {
      OpenRW_r = uAuxF::No;
    }
  }
  return OpenRW_r;
}

Bool OpenW(rt::File& f, rt::PStr<24> name, Bool mustbe) {
  Bool OpenW_r;
  if (rt::ioresult() != 0) {
    // PORT
    ;
  }
  rt::sassign(name, rt::sv(uTPCompat::V64(rt::PStr<255>(rt::sv(uVPAData::c.addir)), rt::PStr<255>(rt::sv(name)))));
  // 4.0a5
  rt::assign(f, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(name)));
  rt::rewrite(f, 1);
  if (rt::ioresult() == 0) {
    OpenW_r = uAuxF::Yes;
  } else {
    rt::writeln(rt::Output, {rt::fs(rt::lit("\015\012Can't write file ")), rt::fs(rt::sv(uVPAData::c.addir)), rt::fs(rt::sv(name))});
    if (mustbe) {
      rt::halt(0);
    }
    OpenW_r = uAuxF::No;
  }
  return OpenW_r;
}

void CloseData(rt::File& f) {
  rt::close(f);
  if (rt::ioresult() == 0) {
    ;
  }
}

// Ensure that turn t has space for Queue-Data
void NewBuildQData(uVPAData::TRec* t) {
  if (rt::nn(rt::nn(t)->data)->buildQ == nullptr) {
    rt::new_(rt::nn(rt::nn(t)->data)->buildQ);
    rt::fill((rt::nn(rt::nn(t)->data)->buildQ), (int)sizeof(uVPAData::BuildQData), (int)0);
  }
}

// Ensure that turn t has space for planet experience levels
void NewPlanetExpData(uVPAData::TRec* t) {
  if (rt::nn(rt::nn(t)->data)->planetexp == nullptr) {
    rt::new_(rt::nn(rt::nn(t)->data)->planetexp);
    rt::fill((rt::nn(rt::nn(t)->data)->planetexp), (int)sizeof(uVPAData::PlanetExpData), (int)255);
  }
}

// Ensure that turn t has space for ship experience levels
void NewShipExpData(uVPAData::TRec* t) {
  if (rt::nn(rt::nn(t)->data)->shipexp == nullptr) {
    rt::new_(rt::nn(rt::nn(t)->data)->shipexp);
    rt::fill((rt::nn(rt::nn(t)->data)->shipexp), (int)sizeof(uVPAData::ShipExpData), (int)255);
  }
}

// Experience level of ship /sid/ in current turn. -1 if unknown or
// experience not used.
i16 ShipExperience(i16 sid) {
  uVPAData::TRec* t;
  i16 ShipExperience_r;
  // NOTE: We generally want TTurn^.data. However, this function
  // is called during turn setup, when TTurn^.data is nil, but
  // TEnd contains the new/old data. So we fall back to using
  // TEnd in this case. This may use the old experience levels
  // for BackTrack(), but that's actually a good thing (the old
  // levels were used to move the old ships), and in addition,
  // level-restricted hyperjumpers are rare.
  if (uVPAData::v.TTurn != nullptr && rt::nn(uVPAData::v.TTurn)->data != nullptr) {
    t = uVPAData::v.TTurn;
  } else {
    t = uVPAData::c.TEnd;
  }
  if (t != nullptr && rt::nn(t)->data != nullptr && rt::nn(rt::nn(t)->data)->shipexp != nullptr) {
    ShipExperience_r = (*rt::nn(rt::nn(rt::nn(t)->data)->shipexp))[sid];
  } else {
    ShipExperience_r = -1;
  }
  return ShipExperience_r;
}

// Experience level of planet /pid/ in current turn. -1 if unknown or
// experience not used.
i16 PlanetExperience(i16 pid) {
  uVPAData::TRec* t;
  i16 PlanetExperience_r;
  if (uVPAData::v.TTurn != nullptr && rt::nn(uVPAData::v.TTurn)->data != nullptr) {
    t = uVPAData::v.TTurn;
  } else {
    t = uVPAData::c.TEnd;
  }
  if (t != nullptr && rt::nn(t)->data != nullptr && rt::nn(rt::nn(t)->data)->planetexp != nullptr) {
    PlanetExperience_r = (*rt::nn(rt::nn(rt::nn(t)->data)->planetexp))[pid];
  } else {
    PlanetExperience_r = -1;
  }
  return PlanetExperience_r;
}

// Build Ship at that Planet? Planet 0 for Last Basein current turn. 0 if unknown or
// BuilQ not used.
i16 BuildQ(i16 pid) {
  uVPAData::TRec* t;
  i16 BuildQ_r;
  if (uVPAData::v.TTurn != nullptr && rt::nn(uVPAData::v.TTurn)->data != nullptr) {
    t = uVPAData::v.TTurn;
  } else {
    t = uVPAData::c.TEnd;
  }
  if (t != nullptr && rt::nn(t)->data != nullptr && rt::nn(rt::nn(t)->data)->buildQ != nullptr) {
    BuildQ_r = (*rt::nn(rt::nn(rt::nn(t)->data)->buildQ))[pid];
  } else {
    BuildQ_r = 0;
  }
  return BuildQ_r;
}

// Put ship experience level of ship /sid/ in most-recent turn. This does
// range checks and can thus be passed the raw, unchecked data from util.dat.
void PutShipExperience(i16 sid, i16 exp) {
  if (exp >= 0 && sid > 0 && sid <= uVPAData::NUM_SHIPS) {
    uVPAData::NewShipExpData(uVPAData::c.TEnd);
    (*rt::nn(rt::nn(rt::nn(uVPAData::c.TEnd)->data)->shipexp))[sid] = exp;
  }
}

// Put planet experience level of planet /pid/ in most-recent turn. This does
// range checks and can thus be passed the raw, unchecked data from util.dat.
void PutPlanetExperience(i16 pid, i16 exp) {
  if (exp >= 0 && pid > 0 && pid <= uVPAData::NUM_PLANETS) {
    uVPAData::NewPlanetExpData(uVPAData::c.TEnd);
    (*rt::nn(rt::nn(rt::nn(uVPAData::c.TEnd)->data)->planetexp))[pid] = exp;
  }
}

// Put planet Build in most-recent turn.
void PutBuildQ(i16 pid, i16 exp) {
  if (exp >= 0 && pid >= 0 && pid <= uVPAData::NUM_PLANETS) {
    uVPAData::NewBuildQData(uVPAData::c.TEnd);
    (*rt::nn(rt::nn(rt::nn(uVPAData::c.TEnd)->data)->buildQ))[pid] = exp;
  }
}

// 4.1.71: repair reports of a turn. Taken from VPA-Linux 56d6239,
// (c) 2026 Pablo Romano Gomez (MPL 2.0).
void ClearRepairs(uVPAData::TRec* t) {
  if (t == nullptr || rt::nn(t)->data == nullptr) {
    return;
  }
  {
    auto& w3 = (*rt::nn(rt::nn(t)->data));
    if (w3.repair != nullptr) {
      rt::freemem((void*)w3.repair);
    }
    w3.repair = nullptr;
    w3.repnum = 0;
  }
}

// 4.1.71: one more report; the data come unchecked from UTIL.DAT or the database,
// ship ids out of range are dropped
void AddRepair(uVPAData::TRec* t, const uVPAData::RepairRec& r) {
  uVPAData::RepairArr* p;
  if (t == nullptr || rt::nn(t)->data == nullptr) {
    return;
  }
  if (r.sid < 1 || r.sid > uVPAData::NUM_SHIPS) {
    return;
  }
  {
    auto& w4 = (*rt::nn(rt::nn(t)->data));
    if (w4.repnum >= uVPAData::NUM_SHIPS) {
      return;
    }
    rt::getmem(p, (i32)(w4.repnum + 1) * (int)sizeof(uVPAData::RepairRec));
    if (w4.repair != nullptr) {
      rt::move(w4.repair, p, (i32)w4.repnum * (int)sizeof(uVPAData::RepairRec));
      rt::freemem((void*)w4.repair);
    }
    w4.repair = p;
    ++w4.repnum;
    (*rt::nn(w4.repair))[w4.repnum] = r;
  }
}

void ClearPassages(uVPAData::TRec* t) {
  if (t != nullptr && t->data != nullptr) {
    if (t->data->passage != nullptr) {
      rt::freemem((void*)t->data->passage);
    }
    t->data->passage = nullptr;
    t->data->passnum = 0;
  }
}

uVPAData::PassageRec* FindPassage(uVPAData::TRec* t, i16 sid) {
  if (t != nullptr && t->data != nullptr && t->data->passage != nullptr) {
    for (i16 i = 1; i <= t->data->passnum; i++) {
      if ((*t->data->passage)[i].sid == sid) {
        return &(*t->data->passage)[i];
      }
    }
  }
  return nullptr;
}

void AddPassage(uVPAData::TRec* t, const uVPAData::PassageRec& r) {
  if (t == nullptr || t->data == nullptr || r.sid < 1 || r.sid > uVPAData::NUM_SHIPS || r.ly < 1 || FindPassage(t, r.sid) != nullptr) {
    return;
  }
  auto& d = *t->data;
  uVPAData::PassageArr* p;
  rt::getmem(p, (i32)(d.passnum + 1) * (int)sizeof(uVPAData::PassageRec));
  if (d.passage != nullptr) {
    rt::move(d.passage, p, (i32)d.passnum * (int)sizeof(uVPAData::PassageRec));
    rt::freemem((void*)d.passage);
  }
  d.passage = p;
  ++d.passnum;
  (*d.passage)[d.passnum] = r;
}

// function  ExperienceLevelName(exp:int):string;
// var  i : int;
// s : string;
// begin
// if exp < 0 then begin
// ExperienceLevelName := '';
// end else begin
// s := ExperienceLevelNames;
// while exp > 0 do begin
// i := Pos(',', s);
// if i > 0 then Delete(s, 1, i);
// dec(exp);
// end;
// i := Pos(',', s);
// if i > 0 then s[0] := chr(i-1);
// Trim(s);
// ExperienceLevelName := s;
// end;
// end;
// Read turn list. This will build up a list of turns in 'TRoot', and set
// 'TEnd' to the data block of the current turn. It will initialize all
// file pointers. When you're unpacking an old turn, or a new version
// (rehost) of an existing turn, everything after that will be discarded.
// --sr
// 4.0: one-time conversion of a version 6 database (VPA up to 3.83) to version 7.
// Only the tables whose size depends on the number of planets and ships change:
// they are padded to the new size, everything else is copied unchanged.
// The old file is kept as VPAn.DB6.
struct ConvertDatabase6_F {
  rt::File src;
  rt::File dst;
  uVPAData::TBlock tb;
  uVPAData::DBlock b;
  void* buf;
  i32 fpT;
  i32 fpEnd;
  i32 want;
  u16 got;
  u8 fill;
  Bool ok;
  rt::PStr<80> bak;
  uVPAData::DBlock b2;
  i32 p0;
  i32 pp;
  i32 qq;
  i32 skipped;
  i16 skipturns;
  Bool found;
  Bool turnbad;
  static constexpr int BufSize = 60000;
  Bool GoodHdr(uVPAData::DBlock& h, i32 after) {
    i16 i;
    Bool GoodHdr_r;
    GoodHdr_r = uAuxF::No;
    for (rt::Up f20(i, 1, 4); f20.go; f20.next()) {
      if (!rt::in(rt::as<rt::Arr<Char,1,4>>(h)[i], {{'A','Z'}})) {
        return GoodHdr_r;
      }
    }
    if (h.size < 0 || (i64)after + h.size > fpEnd) {
      return GoodHdr_r;
    }
    GoodHdr_r = uAuxF::Yes;
    return GoodHdr_r;
  }
  void CopyBytes(i32 count) {
    i32 k;
    while (ok && count > 0) {
      k = count;
      if (k > BufSize) {
        k = BufSize;
      }
      rt::blockread(src, buf, k, got);
      if (got != k) {
        ok = uAuxF::No;
      } else {
        rt::blockwrite(dst, buf, k);
      }
      count -= k;
    }
  }
  void PadBytes(i32 count, u8 value) {
    i32 k;
    rt::fill(buf, BufSize, (int)value);
    while (count > 0) {
      k = count;
      if (k > BufSize) {
        k = BufSize;
      }
      rt::blockwrite(dst, buf, k);
      count -= k;
    }
  }
  void run() {
    rt::writeln(rt::Output, {rt::fs(rt::lit("Converting VPA database to the 4.0 format (one time)..."))});
    // 4.1.71: also databases of VPA-Linux (version 6 as well); its REPR blocks are copied as they are
    rt::sassign(bak, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uVPAData::v.dbname), rt::lit("6")));
    rt::assign(dst, rt::sv(bak));
    rt::erase(dst);
    if (rt::ioresult() != 0) {
      ;
    }
    rt::assign(src, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uVPAData::v.dbname)));
    rt::rename(src, rt::sv(bak));
    if (rt::ioresult() != 0) {
      rt::writeln(rt::Output, {rt::fs(rt::lit("ERROR: can't rename ")), rt::fs(rt::sv(uVPAData::c.addir)), rt::fs(rt::sv(uVPAData::v.dbname)), rt::fs(rt::lit(" to ")), rt::fs(rt::sv(bak))});
      rt::halt(0);
    }
    rt::filemode = 64;
    rt::reset(src, 1);
    rt::assign(dst, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uVPAData::v.dbname)));
    rt::rewrite(dst, 1);
    if (rt::ioresult() != 0) {
      rt::runerror(252);
    }
    rt::getmem(buf, BufSize);
    ok = uAuxF::Yes;
    skipped = 0;
    skipturns = 0;
    rt::blockwrite(dst, &uVPAData::c.DBHeader, 14);
    rt::blockwrite(dst, &uVPAData::c.DBVersion, 1);
    // 4.1.71: VPA-Linux e43c6d5
    rt::seek(src, uVPAData::DBHeadLen);
    while (ok && !rt::eof(src)) {
      rt::blockread(src, &tb, (int)sizeof(uVPAData::TBlock), got);
      if ((got != (int)sizeof(uVPAData::TBlock) || tb.tag != uVPAData::T_TAG) || tb.size < 0) {
        ok = uAuxF::No;
        break;
      }
      fpEnd = rt::filepos(src) + tb.size;
      if (fpEnd > rt::filesize(src)) {
        ok = uAuxF::No;
        break;
      }
      fpT = rt::filepos(dst);
      rt::blockwrite(dst, &tb, (int)sizeof(uVPAData::TBlock));
      turnbad = uAuxF::No;
      while (ok && rt::filepos(src) + (int)sizeof(uVPAData::DBlock) <= fpEnd) {
        p0 = rt::filepos(src);
        rt::blockread(src, &b, (int)sizeof(uVPAData::DBlock), got);
        if (got != (int)sizeof(uVPAData::DBlock)) {
          ok = uAuxF::No;
          break;
        }
        if (!GoodHdr(b, (i64)p0 + (int)sizeof(uVPAData::DBlock))) {
          // 4.0a9: look for the next valid block of this turn
          found = uAuxF::No;
          pp = (i64)p0 + 1;
          while (!found && (i64)pp + (int)sizeof(uVPAData::DBlock) <= fpEnd) {
            rt::seek(src, pp);
            rt::blockread(src, &b, (int)sizeof(uVPAData::DBlock), got);
            if (got == (int)sizeof(uVPAData::DBlock) && GoodHdr(b, (i64)pp + (int)sizeof(uVPAData::DBlock))) {
              qq = (i64)pp + (int)sizeof(uVPAData::DBlock) + b.size;
              if (qq == fpEnd) {
                found = uAuxF::Yes;
              } else if ((i64)qq + (int)sizeof(uVPAData::DBlock) <= fpEnd) {
                rt::seek(src, qq);
                rt::blockread(src, &b2, (int)sizeof(uVPAData::DBlock), got);
                if (got == (int)sizeof(uVPAData::DBlock) && GoodHdr(b2, (i64)qq + (int)sizeof(uVPAData::DBlock))) {
                  found = uAuxF::Yes;
                }
              }
            }
            if (!found) {
              ++pp;
            }
          }
          if (!turnbad) {
            turnbad = uAuxF::Yes;
            ++skipturns;
          }
          if (!found) {
            skipped += (i64)fpEnd - p0;
            rt::seek(src, fpEnd);
            break;
          }
          skipped += (i64)pp - p0;
          rt::seek(src, (i64)pp + (int)sizeof(uVPAData::DBlock));
        }
        want = b.size;
        fill = 0;
        if (b.tag == uVPAData::E_TAG) {
          want = 8188;
          b.number = uVPAData::NUM_PLANETS;
        } else if (b.tag == uVPAData::N_TAG) {
          want = uVPAData::NUM_PLANETS;
          b.number = uVPAData::NUM_PLANETS;
        } else if (b.tag == uVPAData::XY_TAG) {
          want = 8188;
          fill = 255;
          b.number = uVPAData::NUM_PLANETS;
        } else if (b.tag == uVPAData::PEXP_TAG) {
          want = uVPAData::NUM_PLANETS;
          fill = 255;
          b.number = uVPAData::NUM_PLANETS;
        } else if (b.tag == uVPAData::SEXP_TAG) {
          want = uVPAData::NUM_SHIPS;
          fill = 255;
          b.number = uVPAData::NUM_SHIPS;
        } else if (b.tag == uVPAData::BQ_TAG) {
          want = 4096;
          b.number = 2048;
        }
        got = 0;
        if (want >= b.size) {
          fpEnd = fpEnd;
          // nothing to skip
          tb.size = b.size;
          b.size = want;
          rt::blockwrite(dst, &b, (int)sizeof(uVPAData::DBlock));
          CopyBytes(tb.size);
          PadBytes((i64)want - tb.size, fill);
        } else {
          // table was larger than now: cut
          tb.size = b.size;
          b.size = want;
          rt::blockwrite(dst, &b, (int)sizeof(uVPAData::DBlock));
          CopyBytes(want);
          rt::seek(src, rt::filepos(src) + tb.size - want);
        }
      }
      if (ok) {
        CopyBytes(fpEnd - rt::filepos(src));
        // odd bytes at the end of the turn, if any
        tb.size = rt::filepos(dst) - fpT - (int)sizeof(uVPAData::TBlock);
        rt::seek(dst, (i64)fpT + 4);
        rt::blockwrite(dst, &tb.size, 4);
        rt::seek(dst, rt::filesize(dst));
      }
    }
    if (rt::ioresult() != 0) {
      ok = uAuxF::No;
    }
    if (ok && skipped > 0) {
      rt::writeln(rt::Output, {rt::fs(rt::lit("  NOTE: ")), rt::fi(skipped), rt::fs(rt::lit(" unreadable bytes in ")), rt::fi(skipturns), rt::fs(rt::lit(" old turn(s) were left out."))});
    }
    rt::freemem((void*)buf);
    rt::close(src);
    rt::close(dst);
    if (rt::ioresult() != 0) {
      ;
    }
    if (!ok) {
      // put the old file back
      rt::erase(dst);
      if (rt::ioresult() != 0) {
        ;
      }
      rt::assign(src, rt::sv(bak));
      rt::rename(src, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uVPAData::v.dbname)));
      rt::writeln(rt::Output, {rt::fs(rt::lit("ERROR: VPA database is damaged, conversion not possible."))});
      rt::runerror(254);
    }
    if (uTPCompat::FileExistsDos(rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA"), rt::sv(uVPAData::v.plstr), rt::lit(".DB")))) {
      // 4.0a5: the untouched VPAn.DB is the backup
      rt::assign(src, rt::sv(bak));
      rt::erase(src);
      if (rt::ioresult() != 0) {
        ;
      }
      rt::writeln(rt::Output, {rt::fs(rt::lit("  done. The old database VPA")), rt::fs(rt::sv(uVPAData::v.plstr)), rt::fs(rt::lit(".DB stays unchanged."))});
    } else {
      rt::writeln(rt::Output, {rt::fs(rt::lit("  done. The old database is kept as ")), rt::fs(rt::sv(bak))});
    }
  }
};
void ConvertDatabase6() {
  ConvertDatabase6_F f_{};
  f_.run();
}

struct ReadTurnList_F {
  rt::Arr<Char,1,15> id;
  uVPAData::TBlock tb;
  uVPAData::DBlock b;
  uVPAData::TRec* t;
  i32 fp;
  i32 p;
  i32 pe;
  rt::File f;
  void AddTurn() {
    uVPAData::CheckMem((int)sizeof(uVPAData::TRec));
    rt::new_(t);
    rt::nn(t)->next = nullptr;
    if (uVPAData::c.TRoot == nullptr) {
      rt::nn(t)->prev = nullptr;
      uVPAData::c.TRoot = t;
    } else {
      rt::nn(uVPAData::c.TEnd)->next = t;
      rt::nn(t)->prev = uVPAData::c.TEnd;
    }
    uVPAData::c.TEnd = t;
    rt::nn(t)->fpos = fp;
    rt::nn(t)->unk = uAuxF::No;
    rt::nn(t)->IsPBP = uAuxF::No;
    rt::nn(t)->data = nullptr;
  }
  void run() {
    fp = 0;
    rt::assign(f, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uVPAData::v.dbname)));
    rt::reset(f, 1);
    if (rt::ioresult() != 0) {
      rt::writeln(rt::Output, {rt::fs(rt::lit(" doesn't exist yet."))});
    } else {
      rt::writeln(rt::Output);
      rt::blockread(f, &id, uVPAData::DBHeadLen);
      if (rt::cmp(rt::sv(rt::copy(rt::sv(id), 1, 14)), rt::sv(uVPAData::c.DBHeader)) != 0) {
        rt::runerror(254);
      }
      if ((u8)id[15] == 6) {
        // 4.0: old format, convert once
        rt::close(f);
        uVPAData::ConvertDatabase6();
        rt::assign(f, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uVPAData::v.dbname)));
        rt::reset(f, 1);
        rt::blockread(f, &id, uVPAData::DBHeadLen);
      }
      if ((u8)id[15] != uVPAData::c.DBVersion && (u8)id[15] != 7) {
        // 4.1.0: 7 differs only in the base records, see B_TAG
        rt::writeln(rt::Output, {rt::fs(rt::lit("ERROR: Unknown version of VPA database"))});
        rt::halt(0);
      }
      fp = rt::filepos(f);
      while (!rt::eof(f)) {
        rt::blockread(f, &tb, (int)sizeof(uVPAData::TBlock));
        if (((rt::ioresult() != 0 || tb.tag != uVPAData::T_TAG) || tb.size < 0) || tb.number <= 0) {
          rt::runerror(254);
        }
        if (uVPAData::c.today != 0 && (tb.number > uVPAData::c.today || (tb.number == uVPAData::c.today && tb.stamp[1] != 0x00 && rt::cmp(rt::sv(tb.stamp), rt::sv(uVPAData::c.Stamp)) != 0))) {
          break;
        }
        AddTurn();
        rt::nn(t)->turn = tb.number;
        rt::nn(t)->score = tb.score;
        // 4.1.80: the build points are not always the first block of the turn (saved a second time:
        // behind the blocks that were kept), so all blocks are looked at
        p = (i64)fp + (int)sizeof(uVPAData::TBlock);
        pe = (i64)p + tb.size;
        while ((i64)pe - p >= (int)sizeof(uVPAData::DBlock) && !rt::nn(t)->IsPBP) {
          rt::seek(f, p);
          rt::blockread(f, &b, (int)sizeof(uVPAData::DBlock));
          p += (int)sizeof(uVPAData::DBlock);
          if ((rt::ioresult() != 0 || b.size < 0) || b.size > (i64)pe - p) {
            break;
          }
          if (b.tag == uVPAData::PP_TAG && b.size >= (int)sizeof(uVPAData::PBPList)) {
            rt::blockread(f, &rt::nn(t)->PBP, (int)sizeof(uVPAData::PBPList));
            rt::nn(t)->IsPBP = rt::ioresult() == 0;
          }
          p += b.size;
        }
        rt::seek(f, (i64)fp + (int)sizeof(uVPAData::TBlock) + tb.size);
        if (rt::ioresult() != 0) {
          rt::runerror(254);
        }
        fp = rt::filepos(f);
      }
      uVPAData::CloseData(f);
    }
    uVPAData::v.TTurn = uVPAData::c.TEnd;
    // set TTurn to the last turn in db
    if (uVPAData::c.today != 0 && (uVPAData::c.TEnd == nullptr || rt::nn(uVPAData::c.TEnd)->turn != uVPAData::c.today)) {
      AddTurn();
      rt::nn(t)->turn = uVPAData::c.today;
    }
    if (uVPAData::c.TEnd != nullptr) {
      uVPAData::c.today = rt::nn(uVPAData::c.TEnd)->turn;
    }
  }
};
void ReadTurnList() {
  ReadTurnList_F f_{};
  f_.run();
}

void NewTurnData(uVPAData::TRec* t) {
  i16 i;
  if (rt::nn(t)->data != nullptr) {
    return;
  }
  rt::new_(rt::nn(t)->data);
  rt::fill((rt::nn(t)->data), (int)sizeof(uVPAData::TurnData), (int)0);
  rt::nn(rt::nn(t)->data)->xyplan[1][1] = -30000;
}

void DisposeTurnData(uVPAData::TRec* t) {
  i16 i;
  if (rt::nn(t)->data == nullptr) {
    return;
  }
  {
    auto& w5 = (*rt::nn(rt::nn(t)->data));
    for (rt::Up f21(i, 0, uVPAData::NUM_SHIPS); f21.go; f21.next()) {
      // Bug? This should't be on 500, Quapla
      if (i >= 1 && i <= uVPAData::NUM_PLANETS) {
        if (w5.planet[i] != nullptr) {
          rt::freemem((void*)w5.planet[i]);
        }
        if (w5.base[i] != nullptr) {
          rt::freemem((void*)w5.base[i]);
        }
        if (w5.mines[i] != nullptr) {
          rt::freemem((void*)w5.mines[i]);
        }
      }
      if (i >= 1 && i <= uVPAData::NUM_SHIPS) {
        if (w5.ship[i] != nullptr) {
          rt::freemem((void*)w5.ship[i]);
        }
      }
      if (i >= 1 && i <= 50 && w5.ion[i] != nullptr) {
        rt::freemem((void*)w5.ion[i]);
      }
      if (i >= 1 && i <= 100 && w5.ufo[i] != nullptr) {
        rt::freemem((void*)w5.ufo[i]);
      }
      if (i >= 0 && i <= 199 && w5.worm[i] != nullptr) {
        rt::freemem((void*)w5.worm[i]);
      }
    }
    if (w5.mark != nullptr) {
      rt::freemem((void*)w5.mark);
    }
    if (w5.mtext != nullptr) {
      rt::freemem((void*)w5.mtext);
    }
    if (w5.shipexp != nullptr) {
      rt::freemem((void*)w5.shipexp);
    }
    if (w5.planetexp != nullptr) {
      rt::freemem((void*)w5.planetexp);
    }
  }
  uVPAData::ClearRepairs(t);
  uVPAData::ClearPassages(t);
  // 4.1.71
  rt::freemem((void*)rt::nn(t)->data);
  rt::nn(t)->data = nullptr;
}

Bool FreeDataMemory(i32 size, Bool critical) {
  uVPAData::TRec* t;
  uVPAData::TRec* t1;
  uVPAData::TRec* t2;
  i32 m;
  Bool FreeDataMemory_r;
  m = uTPCompat::MaxAvail();
  t1 = uVPAData::c.TRoot;
  t2 = rt::nn(uVPAData::c.TEnd)->prev;
  if (t2 == nullptr) {
    t2 = t1;
  }
  while (m < size && (t1 != uVPAData::v.TTurn || t2 != uVPAData::v.TTurn)) {
    if (rt::abs64(rt::nn(t1)->turn - uVPAData::v.turn) > rt::abs64(rt::nn(t2)->turn - uVPAData::v.turn)) {
      t = t1;
      t1 = rt::nn(t1)->next;
    } else {
      t = t2;
      t2 = rt::nn(t2)->prev;
    }
    if (t == nullptr) {
      break;
    }
    uVPAData::DisposeTurnData(t);
    m = uTPCompat::MaxAvail();
  }
  FreeDataMemory_r = m >= size;
  if (critical && m < size) {
    rt::runerror(250);
  }
  return FreeDataMemory_r;
}

Bool DBFileThere(const rt::PStr<255>& fn) {
  rt::File f;
  Bool DBFileThere_r;
  if (rt::ioresult() != 0) {
    ;
  }
  rt::assign(f, rt::sv(fn));
  rt::reset(f, 1);
  DBFileThere_r = rt::ioresult() == 0;
  rt::close(f);
  if (rt::ioresult() != 0) {
    ;
  }
  return DBFileThere_r;
}

// 4.1.66: the working files that belong to the history of the game
rt::PStr<255> DBFileName(i16 k) {
  rt::PStr<255> DBFileName_r;
  switch (k) {
  case 1: {
    rt::sassign(DBFileName_r, rt::lit("VPA64CHAT.TXT"));
    break;
  }
  case 2: {
    rt::sassign(DBFileName_r, rt::lit("VPA64CHAT.SNT"));
    break;
  }
  case 3: {
    rt::sassign(DBFileName_r, rt::lit("VPA64CHAT.SEE"));
    break;
  }
  case 4: {
    rt::sassign(DBFileName_r, rt::cat(rt::lit("VPA64SECT"), rt::sv(uVPAData::v.plstr), rt::lit(".INI")));
    break;
  }
  case 5: {
    rt::sassign(DBFileName_r, rt::lit("VPA64DIP.INI"));
    break;
  }
  case 6: {
    rt::sassign(DBFileName_r, rt::lit("VPA64NOTE.INI"));
    break;
  }
  default: {
    DBFileName_r.len = 0;
    break;
  }
  }
  return DBFileName_r;
}

// 4.1.66: a block of a turn in the database (FILE blocks: the one with this
// name); p is new memory of size bytes (the caller frees it with FreeMem)
Bool DBGetBlock(uVPAData::TRec* t, i32 tag, const rt::PStr<255>& name, void*& p, i32& size) {
  rt::File f;
  uVPAData::TBlock tb;
  uVPAData::DBlock b;
  i32 fend;
  rt::PStr<255> nm;
  u8 l;
  Bool DBGetBlock_r;
  DBGetBlock_r = uAuxF::No;
  p = nullptr;
  size = 0;
  if (t == nullptr || rt::nn(t)->fpos <= 0) {
    return DBGetBlock_r;
  }
  if (rt::ioresult() != 0) {
    ;
  }
  rt::assign(f, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uVPAData::v.dbname)));
  rt::iochk();
  rt::reset(f, 1);
  if (rt::ioresult() != 0) {
    return DBGetBlock_r;
  }
  if ((i64)rt::nn(t)->fpos + (int)sizeof(uVPAData::TBlock) > rt::filesize(f)) {
    rt::close(f);
    if (rt::ioresult() != 0) {
      ;
    }
    return DBGetBlock_r;
  }
  // 4.1.67: turn not saved yet
  rt::seek(f, rt::nn(t)->fpos);
  rt::blockread(f, &tb, (int)sizeof(uVPAData::TBlock));
  if ((rt::ioresult() != 0 || tb.tag != uVPAData::T_TAG) || tb.size < 0) {
    rt::close(f);
    if (rt::ioresult() != 0) {
      ;
    }
    return DBGetBlock_r;
  }
  fend = (i64)rt::nn(t)->fpos + (int)sizeof(uVPAData::TBlock) + tb.size;
  if (fend > rt::filesize(f)) {
    fend = rt::filesize(f);
  }
  while (rt::filepos(f) + (int)sizeof(uVPAData::DBlock) <= fend) {
    rt::blockread(f, &b, (int)sizeof(uVPAData::DBlock));
    if ((rt::ioresult() != 0 || b.size < 0) || rt::filepos(f) + b.size > fend) {
      break;
    }
    if (b.tag == tag) {
      if (tag == uVPAData::FL_TAG) {
        rt::blockread(f, &l, 1);
        nm[0] = (Char)l;
        if (l > 0) {
          rt::blockread(f, &nm[1], l);
        }
        if (rt::cmp(rt::sv(uSysUtils::UpperCase(rt::AStr(rt::sv(nm)))), rt::sv(uSysUtils::UpperCase(rt::AStr(rt::sv(name))))) != 0) {
          rt::seek(f, rt::filepos(f) + b.size - 1 - l);
          continue;
        }
        size = (i64)b.size - 1 - l;
      } else {
        size = b.size;
      }
      if (size < 0) {
        break;
      }
      if (size > 0) {
        rt::getmem(p, size);
        rt::blockread(f, p, size);
      }
      DBGetBlock_r = rt::ioresult() == 0;
      break;
    }
    rt::seek(f, rt::filepos(f) + b.size);
  }
  rt::close(f);
  if (rt::ioresult() != 0) {
    ;
  }
  return DBGetBlock_r;
}

// 4.1.66: given only the database (a friend, a new folder) - the working files
// come back from the last turn that has them
void DBRestoreFiles() {
  i16 k;
  uVPAData::TRec* t;
  void* p;
  i32 size;
  rt::File g;
  for (rt::Up f22(k, 1, uVPAData::DBFileN); f22.go; f22.next()) {
    if (uVPAData::DBFileThere(rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uVPAData::DBFileName(k))))) {
      continue;
    }
    t = uVPAData::c.TEnd;
    while (t != nullptr) {
      if (uVPAData::DBGetBlock(t, uVPAData::FL_TAG, uVPAData::DBFileName(k), p, size)) {
        rt::assign(g, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uVPAData::DBFileName(k))));
        rt::iochk();
        rt::rewrite(g, 1);
        if (rt::ioresult() == 0) {
          if (size > 0) {
            rt::blockwrite(g, p, size);
            rt::iochk();
          }
          rt::close(g);
          rt::iochk();
          if (rt::ioresult() != 0) {
            ;
          }
          rt::writeln(rt::Output, {rt::fs(rt::lit("Restored ")), rt::fs(rt::sv(uVPAData::DBFileName(k))), rt::fs(rt::lit(" from the database (turn ")), rt::fi(rt::nn(t)->turn), rt::fs(rt::lit(")"))});
          rt::iochk();
        }
        if (p != nullptr) {
          rt::freemem((void*)p);
        }
        break;
      }
      t = rt::nn(t)->prev;
    }
  }
}

struct LoadTurnData_F {
  uVPAData::TRec* t;
  u16 i;
  u16 k;
  uVPAData::DBlock b;
  i32 fp;
  rt::File f;
  Bool isxyplan;
  uVPAData::RepairRec rep;
  uVPAData::OldBRec ob;
  i32 hxpos;
  i32 hxsize;
  i32 hxnum;
  i32 es;
  rt::Arr<i16,0,235> hx;
  rt::Arr<u8,1,1024> bx;
  i32 bs;
  Bool LoadTurnData_r;
  Bool BadNum(Bool bad) {
    Bool BadNum_r;
    BadNum_r = bad;
    if (bad) {
      rt::close(f);
      rt::iochk();
      if (rt::ioresult() == 0) {
        ;
      }
      rt::runerror(253);
    }
    return BadNum_r;
  }
  struct CheckIonTrail_F {
    LoadTurnData_F& up;
    uVPAData::IRec& r;
    // 4.1.80: storms of UTIL.DAT were stored with a random trail
    Bool Far(i32 a, i32 b) {
      Bool Far_r;
      a = rt::abs64((i64)a - b);
      if (uScreen::c.MapWrap && 2 * (i64)a > uScreen::c.MapSize) {
        a = rt::abs64((i64)uScreen::c.MapSize - a);
      }
      Far_r = a > 250;
      return Far_r;
    }
    void run() {
      {
        if ((r.px1 == -1 || Far(r.x, r.px1)) || Far(r.y, r.py1)) {
          rt::fill(&r.px1, 8, (int)255);
        } else if ((r.px2 == -1 || Far(r.px1, r.px2)) || Far(r.py1, r.py2)) {
          r.px2 = -1;
          r.py2 = -1;
        }
      }
    }
  };
  void CheckIonTrail(uVPAData::IRec& r) {
    CheckIonTrail_F f_{*this, r};
    f_.run();
  }
  Bool NoMem(u16 m) {
    Bool NoMem_r;
    NoMem_r = uAuxF::No;
    if (!uVPAData::FreeDataMemory(m, uAuxF::Yes)) {
      rt::close(f);
      rt::iochk();
      NoMem_r = uAuxF::Yes;
    }
    return NoMem_r;
  }
  Bool run() {
    LoadTurnData_r = uAuxF::No;
    if ((t == nullptr || rt::nn(t)->fpos == 0) || rt::nn(t)->data != nullptr) {
      return LoadTurnData_r;
    }
    if (!uVPAData::FreeDataMemory((int)sizeof(uVPAData::TurnData), uAuxF::Yes)) {
      return LoadTurnData_r;
    }
    rt::assign(f, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uVPAData::v.dbname)));
    rt::iochk();
    rt::reset(f, 1);
    rt::iochk();
    if (rt::ioresult() != 0) {
      rt::runerror(253);
    }
    rt::seek(f, (i64)rt::nn(t)->fpos + (int)sizeof(uVPAData::TBlock));
    rt::iochk();
    if (rt::ioresult() != 0) {
      rt::runerror(253);
    }
    uVPAData::NewTurnData(t);
    hxpos = 0;
    hxnum = 0;
    hxsize = 0;
    // 4.1.74
    {
      auto& w6 = (*rt::nn(rt::nn(t)->data));
      do {
        rt::blockread(f, &b, (int)sizeof(uVPAData::DBlock));
        rt::iochk();
        if (rt::ioresult() != 0) {
          rt::runerror(253);
        }
        fp = rt::filepos(f);
        if (b.tag == uVPAData::PP_TAG) {
          rt::nn(t)->IsPBP = uAuxF::Yes;
          rt::blockread(f, &rt::nn(t)->PBP, (int)sizeof(uVPAData::PBPList));
          rt::iochk();
        } else if (b.tag == uVPAData::P_TAG) {
          for (rt::Up f23(i, 1, b.number); f23.go; f23.next()) {
            rt::blockread(f, &k, 2);
            rt::iochk();
            if (BadNum(k < 1 || k > uVPAData::NUM_PLANETS) || NoMem((int)sizeof(uVPAData::PRec))) {
              return LoadTurnData_r;
            }
            // 4.1.80
            if (w6.planet[k] == nullptr) {
              rt::new_(w6.planet[k]);
            }
            rt::blockread(f, (w6.planet[k]), (int)sizeof(uVPAData::PRec));
            rt::iochk();
          }
        } else if (b.tag == uVPAData::B_TAG) {
          for (rt::Up f24(i, 1, b.number); f24.go; f24.next()) {
            rt::blockread(f, &k, 2);
            rt::iochk();
            if (BadNum(k < 1 || k > uVPAData::NUM_PLANETS) || NoMem((int)sizeof(uVPAData::BRec))) {
              return LoadTurnData_r;
            }
            // 4.1.80
            if (w6.base[k] == nullptr) {
              rt::new_(w6.base[k]);
            }
            if (rt::idiv(b.size, b.number) - 2 == 154) {
              // 4.1.0: record of database version 7
              rt::blockread(f, &uVPAData::v.BaseDatBuf, 154);
              rt::iochk();
              uVPAData::BaseFromDat(uVPAData::v.BaseDatBuf, (*rt::nn(w6.base[k])));
            } else if (rt::idiv(b.size, b.number) - 2 == uVPAData::OldBRecSize) {
              // 4.1.74: the layout of the file (20 hull places)
              rt::blockread(f, &ob, uVPAData::OldBRecSize);
              rt::iochk();
              uVPAData::BaseFromOld(ob, (*rt::nn(w6.base[k])));
            } else {
              // 4.1.75: 20+n hull places inline (not written so far)
              bs = rt::idiv(b.size, b.number) - 2;
              rt::fill((w6.base[k]), (int)sizeof(uVPAData::BRec), (int)0);
              if (bs > uVPAData::OldBRecSize && bs <= 1024 && ((i64)bs - uVPAData::OldBRecSize) % 2 == 0) {
                rt::blockread(f, &bx, bs);
                rt::iochk();
                uVPAData::BaseFromN((void*)&bx, 20 + ((i64)bs - uVPAData::OldBRecSize) / 2, (*rt::nn(w6.base[k])));
              } else if (bs > 0) {
                rt::seek(f, rt::filepos(f) + bs);
                rt::iochk();
              }
            }
          }
        } else if (b.tag == uVPAData::S_TAG) {
          for (rt::Up f25(i, 1, b.number); f25.go; f25.next()) {
            rt::blockread(f, &k, 2);
            rt::iochk();
            if (BadNum(k < 1 || k > uVPAData::NUM_SHIPS) || NoMem((int)sizeof(uVPAData::SRec))) {
              return LoadTurnData_r;
            }
            // 4.1.80
            if (w6.ship[k] == nullptr) {
              rt::new_(w6.ship[k]);
            }
            rt::blockread(f, (w6.ship[k]), 121);
            rt::iochk();
            rt::nn(w6.ship[k])->ship_id = k;
          }
        } else if (b.tag == uVPAData::M_TAG) {
          for (rt::Up f26(i, 1, b.number); f26.go; f26.next()) {
            rt::blockread(f, &k, 2);
            rt::iochk();
            if (BadNum(k < 1 || k > uVPAData::NUM_MINES) || NoMem((int)sizeof(uVPAData::MRec))) {
              return LoadTurnData_r;
            }
            // 4.1.80
            if (w6.mines[k] == nullptr) {
              rt::new_(w6.mines[k]);
            }
            rt::blockread(f, (w6.mines[k]), (int)sizeof(uVPAData::MRec));
            rt::iochk();
          }
        } else if (b.tag == uVPAData::I_TAG) {
          for (rt::Up f27(i, 1, b.number); f27.go; f27.next()) {
            rt::blockread(f, &k, 2);
            rt::iochk();
            if (BadNum(k < 1 || k > 50) || NoMem((int)sizeof(uVPAData::IRec))) {
              return LoadTurnData_r;
            }
            // 4.1.80
            if (w6.ion[k] == nullptr) {
              rt::new_(w6.ion[k]);
            }
            rt::blockread(f, (w6.ion[k]), (int)sizeof(uVPAData::IRec));
            rt::iochk();
            CheckIonTrail((*rt::nn(w6.ion[k])));
          }
        } else if (b.tag == uVPAData::U_TAG) {
          for (rt::Up f28(i, 1, b.number); f28.go; f28.next()) {
            rt::blockread(f, &k, 2);
            rt::iochk();
            if (BadNum(k < 1 || k > 100) || NoMem((int)sizeof(uVPAData::URec))) {
              return LoadTurnData_r;
            }
            // 4.1.80
            if (w6.ufo[k] == nullptr) {
              rt::new_(w6.ufo[k]);
            }
            rt::blockread(f, (w6.ufo[k]), (int)sizeof(uVPAData::URec));
            rt::iochk();
          }
        } else if (b.tag == uVPAData::W_TAG) {
          for (rt::Up f29(i, 1, b.number); f29.go; f29.next()) {
            rt::blockread(f, &k, 2);
            rt::iochk();
            if (BadNum(k < 0 || k > 199) || NoMem((int)sizeof(uVPAData::WRec))) {
              return LoadTurnData_r;
            }
            // 4.1.80
            if (w6.worm[k] == nullptr) {
              rt::new_(w6.worm[k]);
            }
            rt::blockread(f, (w6.worm[k]), (int)sizeof(uVPAData::WRec));
            rt::iochk();
          }
        } else if (b.tag == uVPAData::E_TAG) {
          rt::blockread(f, &w6.eplan, uAuxF::MinL(b.size, 8188));
          rt::iochk();
          rt::seek(f, (i64)fp + b.size);
          rt::iochk();
        } else if (b.tag == uVPAData::N_TAG) {
          rt::blockread(f, &w6.newplan, uAuxF::MinL(b.size, 2047));
          rt::iochk();
          rt::seek(f, (i64)fp + b.size);
          rt::iochk();
        } else if (b.tag == uVPAData::XY_TAG) {
          rt::blockread(f, &w6.xyplan, uAuxF::MinL(b.size, 8188));
          rt::iochk();
          rt::seek(f, (i64)fp + b.size);
          rt::iochk();
        } else if (b.tag == uVPAData::A_TAG) {
          if (w6.mark != nullptr) {
            rt::freemem((void*)w6.mark);
          }
          if (w6.mtext != nullptr) {
            rt::freemem((void*)w6.mtext);
          }
          if (NoMem((i64)b.size + 16)) {
            return LoadTurnData_r;
          }
          w6.nmark = b.number;
          k = w6.nmark * (int)sizeof(uVPAData::MapMark);
          if (w6.nmark > 0) {
            rt::getmem(w6.mark, k);
            rt::blockread(f, w6.mark, k);
            rt::iochk();
          }
          w6.mtsize = (i64)b.size - k;
          if (w6.mtsize > 0) {
            rt::getmem(w6.mtext, w6.mtsize);
            rt::blockread(f, w6.mtext, w6.mtsize);
            rt::iochk();
          }
        } else if (b.tag == uVPAData::IM_TAG) {
          w6.ipos = (i64)fp - 2;
          w6.inum = b.number;
          rt::seek(f, (i64)fp + b.size);
          rt::iochk();
        } else if (b.tag == uVPAData::OM_TAG) {
          w6.opos = (i64)fp - 2;
          w6.onum = b.number;
          rt::seek(f, (i64)fp + b.size);
          rt::iochk();
        } else if (b.tag == uVPAData::V_TAG) {
          w6.vpos = (i64)fp - 2;
          w6.vnum = b.number;
          rt::seek(f, (i64)fp + b.size);
          rt::iochk();
        } else if (b.tag == uVPAData::MO_TAG) {
          w6.mopos = fp;
          rt::seek(f, (i64)fp + b.size);
          rt::iochk();
        } else if (b.tag == uVPAData::PW_TAG) {
          if (rt::nn(t)->turn == uVPAData::c.today) {
            uVPAData::c.PWpos = fp;
          }
          rt::seek(f, (i64)fp + b.size);
          rt::iochk();
        } else if (b.tag == uVPAData::VE_TAG) {
          uVPAData::c.TurnVer = b.number;
        } else if (b.tag == uVPAData::PH_TAG) {
          if (rt::nn(t)->turn == uVPAData::c.today) {
            uVPAData::c.PHOST = uAuxF::Yes;
            uVPAData::v.PHOSTver[0] = (Char)b.size;
            rt::blockread(f, &uVPAData::v.PHOSTver[1], b.size);
            rt::iochk();
          } else {
            rt::seek(f, (i64)fp + b.size);
            rt::iochk();
          }
        } else if (b.tag == uVPAData::PEXP_TAG) {
          uVPAData::NewPlanetExpData(t);
          i = uAuxF::Min(b.size, uVPAData::NUM_PLANETS);
          rt::blockread(f, w6.planetexp, i);
          rt::iochk();
          rt::seek(f, (i64)fp + b.size);
          rt::iochk();
        } else if (b.tag == uVPAData::SEXP_TAG) {
          uVPAData::NewShipExpData(t);
          i = uAuxF::Min(b.size, uVPAData::NUM_SHIPS);
          rt::blockread(f, w6.shipexp, i);
          rt::iochk();
          rt::seek(f, (i64)fp + b.size);
          rt::iochk();
        } else if (b.tag == uVPAData::BQ_TAG) {
          uVPAData::NewBuildQData(t);
          i = uAuxF::MinL(b.size, (int)sizeof(uVPAData::BuildQData));
          // 4.0: was NUM_PLANETS+1 bytes, i.e. only half of the table
          rt::blockread(f, w6.buildQ, i);
          rt::iochk();
          rt::seek(f, (i64)fp + b.size);
          rt::iochk();
        } else if (b.tag == uVPAData::RP_TAG) {
          // 4.1.71: repair reports (also from VPA-Linux databases)
          uVPAData::ClearRepairs(t);
          k = b.number;
          if ((i32)k * (int)sizeof(uVPAData::RepairRec) > b.size) {
            k = b.size / (int)sizeof(uVPAData::RepairRec);
          }
          for (rt::Up f30(i, 1, k); f30.go; f30.next()) {
            rt::blockread(f, &rep, (int)sizeof(uVPAData::RepairRec));
            rt::iochk();
            uVPAData::AddRepair(t, rep);
          }
          rt::seek(f, (i64)fp + b.size);
          rt::iochk();
        } else if (b.tag == uVPAData::MP_TAG) {              // 1.0.31
          uVPAData::ClearPassages(t);
          for (i32 n = std::min<i32>(b.number, b.size / (int)sizeof(uVPAData::PassageRec)); n > 0; n--) {
            uVPAData::PassageRec pas;
            rt::blockread(f, &pas, (int)sizeof(pas));
            rt::iochk();
            uVPAData::AddPassage(t, pas);
          }
          rt::seek(f, (i64)fp + b.size);
          rt::iochk();
        } else if (b.tag == uVPAData::HX_TAG) {
          // 4.1.74: read after all blocks, the bases must be there
          hxpos = fp;
          hxnum = b.number;
          hxsize = b.size;
          rt::seek(f, (i64)fp + b.size);
          rt::iochk();
        } else if (b.tag != uVPAData::T_TAG) {
          rt::nn(t)->unk = uAuxF::Yes;
          rt::seek(f, (i64)fp + b.size);
          rt::iochk();
        }
        if (rt::ioresult() != 0) {
          rt::runerror(253);
        }
      } while (!(rt::eof(f) || b.tag == uVPAData::T_TAG));
      if (hxpos > 0 && hxnum > 0) {
        // 4.1.74: hull places 21..MAX_RH
        es = rt::idiv(hxsize, hxnum);
        rt::seek(f, hxpos);
        rt::iochk();
        if (es >= 4) {
          for (rt::Up f31(i, 1, hxnum); f31.go; f31.next()) {
            rt::fill(&hx, 472, (int)0);
            rt::blockread(f, &hx, uAuxF::MinL(es, 472));
            rt::iochk();
            if (es > 472) {
              rt::seek(f, rt::filepos(f) + es - 472);
              rt::iochk();
            }
            if (rt::ioresult() != 0) {
              break;
            }
            k = hx[0];
            if (k >= 1 && k <= uVPAData::NUM_PLANETS && w6.base[k] != nullptr) {
              rt::move(&hx[1], &rt::nn(w6.base[k])->HH[21], 470);
            }
          }
        }
        if (rt::ioresult() != 0) {
          ;
        }
      }
      if (t != uVPAData::c.TEnd && w6.xyplan[1][1] == -30000) {
        // XREF to LoadMap
        rt::move(&rt::nn(rt::nn(uVPAData::c.TEnd)->data)->xyplan, &w6.xyplan, 8188);
      }
    }
    rt::close(f);
    rt::iochk();
    LoadTurnData_r = uAuxF::Yes;
    return LoadTurnData_r;
  }
};
Bool LoadTurnData(uVPAData::TRec* t) {
  LoadTurnData_F f_{t};
  return f_.run();
}

void SetSPlan() {
  i16 i;
  rt::fill(&uVPAData::v.splan, 4094, (int)0);
  uVPAData::v.chuns = uAuxF::No;
  for (rt::Up f32(i, 1, uVPAData::NUM_SHIPS); f32.go; f32.next()) {
    if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i] != nullptr) {
      {
        auto& w7 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i]));
        uVPAData::v.splan[i] = uVPAData::PSearchXY(w7.x, w7.y);
        if (!uVPAData::v.chuns && uVPAData::v.turn == rt::nn(uVPAData::v.TTurn)->turn && uVPAData::IsShipFunc3((*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i])), uHullfunc::SPC_Chunneling, uHullfunc::SPC_ChunnelSelf, uHullfunc::SPC_ChunnelOthers)) {
          uVPAData::v.chuns = uAuxF::Yes;
        }
      }
    }
  }
}

void SetTurn(i16 t) {
  uVPAData::v.TTurn = uVPAData::TSearch(t);
  if (uVPAData::v.TTurn == nullptr) {
    return;
  }
  uVPAData::v.turn = t;
  if (rt::nn(uVPAData::v.TTurn)->data == nullptr) {
    uVPAData::LoadTurnData(uVPAData::v.TTurn);
  }
  uVPAData::v.TPrev = uVPAData::TSearch(t - 1);
  if (uVPAData::v.TPrev != nullptr && rt::nn(uVPAData::v.TPrev)->data == nullptr) {
    uVPAData::v.TPrev = nullptr;
  }
  uVPAData::SetSPlan();
}

i16 CreateMark(uVPAData::MapMark& m) {
  i16 i;
  u16 s;
  void* p;
  i16 CreateMark_r;
  CreateMark_r = 0;
  {
    auto& w8 = (*rt::nn(rt::nn(uVPAData::c.TEnd)->data));
    i = 1;
    while (i <= w8.nmark && (*rt::nn(w8.mark))[i].mtype != uVPAData::mrkNone) {
      ++i;
    }
    if (i > w8.nmark) {
      if (i > 2047 || i > 5460) {
        return CreateMark_r;
      }
      s = i * (int)sizeof(uVPAData::MapMark);
      if (!uVPAData::FreeDataMemory(s, uAuxF::No)) {
        return CreateMark_r;
      }
      rt::getmem(p, s);
      if (w8.nmark > 0) {
        s -= (int)sizeof(uVPAData::MapMark);
        rt::move(w8.mark, p, s);
        rt::freemem((void*)w8.mark);
      }
      w8.mark = (uVPAData::Marks*)p;
      ++w8.nmark;
    }
    (*rt::nn(w8.mark))[i] = m;
  }
  CreateMark_r = i;
  return CreateMark_r;
}

void EraseMark(i16 k) {
  rt::PStr<1> s;
  {
    auto& w9 = (*rt::nn(rt::nn(rt::nn(uVPAData::c.TEnd)->data)->mark))[k];
    if (w9.mtype == uVPAData::mrkNone) {
      return;
    }
    if (!rt::in(w9.mtype, {{uVPAData::mrkRCircle,uVPAData::mrkDLine}}) && w9.text != 0) {
      s[0] = 0x00;
      uVPAData::SetMarkText(k, rt::as<rt::PStr<255>>(s));
    }
    w9.mtype = uVPAData::mrkNone;
  }
}

void SetMarkText(i16 k, rt::PStr<255>& s) {
  u16 p;
  i16 i;
  i16 mts;
  uAuxF::ByteArr* m;
  {
    auto& w10 = (*rt::nn(rt::nn(uVPAData::c.TEnd)->data));
    if (k > w10.nmark || rt::in((*rt::nn(w10.mark))[k].mtype, {{uVPAData::mrkNone,uVPAData::mrkNone}, {uVPAData::mrkRCircle,uVPAData::mrkDLine}})) {
      return;
    }
    mts = 0;
    for (rt::Up f33(i, 1, w10.nmark); f33.go; f33.next()) {
      if (i != k && !rt::in((*rt::nn(w10.mark))[i].mtype, {{uVPAData::mrkNone,uVPAData::mrkNone}, {uVPAData::mrkRCircle,uVPAData::mrkDLine}}) && (*rt::nn(w10.mark))[i].text != 0) {
        mts += (*rt::nn(w10.mtext))[(*rt::nn(w10.mark))[i].text] + 1;
      }
    }
    mts += uAuxF::IIF(rt::as<u8>(s) == 0, 0, (u16)rt::as<u8>(s) + 1);
    if (uTPCompat::MaxAvail() < mts) {
      return;
    }
    rt::getmem(m, mts);
    p = 1;
    for (rt::Up f34(i, 1, w10.nmark); f34.go; f34.next()) {
      if (i != k && !rt::in((*rt::nn(w10.mark))[i].mtype, {{uVPAData::mrkNone,uVPAData::mrkNone}, {uVPAData::mrkRCircle,uVPAData::mrkDLine}}) && (*rt::nn(w10.mark))[i].text != 0) {
        rt::move(&(*rt::nn(w10.mtext))[(*rt::nn(w10.mark))[i].text], &(*rt::nn(m))[p], (*rt::nn(w10.mtext))[(*rt::nn(w10.mark))[i].text] + 1);
        (*rt::nn(w10.mark))[i].text = p;
        p += (*rt::nn(m))[p] + 1;
      }
    }
    if (rt::as<u8>(s) == 0) {
      (*rt::nn(w10.mark))[k].text = 0;
    } else {
      rt::move(&s, &(*rt::nn(m))[p], rt::as<u8>(s) + 1);
      (*rt::nn(w10.mark))[k].text = p;
    }
    rt::freemem((void*)w10.mtext);
    w10.mtext = (uAuxF::ByteArr*)(void*)m;
    w10.mtsize = mts;
  }
}

rt::PStr<20> GetMarkText(i16 k) {
  rt::PStr<20> s;
  u16 p;
  rt::PStr<20> GetMarkText_r;
  s.len = 0;
  {
    auto& w11 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    if (k <= w11.nmark && !rt::in((*rt::nn(w11.mark))[k].mtype, {{uVPAData::mrkNone,uVPAData::mrkNone}, {uVPAData::mrkRCircle,uVPAData::mrkDLine}})) {
      p = (*rt::nn(w11.mark))[k].text;
      if (p > 0) {
        rt::move(&(*rt::nn(w11.mtext))[p], &s, rt::lim(uAuxF::Min((*rt::nn(w11.mtext))[p] + 1, 20), 21));
        if (rt::as<u8>(s) > 20) {
          rt::as<u8>(s) = 20;
        }
      }
    }
  }
  rt::sassign(GetMarkText_r, rt::sv(s));
  return GetMarkText_r;
}

Bool Botanical(const uVPAData::PRec& p) {
  return uVPAData::v.Addon.NU && p.Nrace == 10 && p.natives > 0;
}

i16 SubspaceBy(i16 n) {
  if (!uVPAData::v.Addon.NU || !uVPAData::SubspaceMove(n)) {
    return 0;
  }
  const uVPAData::TurnData* d = rt::nn(uVPAData::v.TTurn->data);
  const uVPAData::SRec& s = *d->ship[n];
  const Bool hyp = s.warp > 0;
  double dx = s.wx, dy = s.wy;
  if (!hyp) {                                             // chunnel: the other end
    rt::PStr<3> f;
    i32 tgt = 0, code = 0;
    rt::sassign(f, rt::sv(s.fcode));
    while (f.len > 0 && f[f.len] == ' ') {
      --f.len;
    }
    rt::val(rt::sv(f), tgt, code);
    if (code != 0 || tgt < 1 || tgt > uVPAData::NUM_SHIPS || d->ship[tgt] == nullptr) {
      return 0;
    }
    dx = d->ship[tgt]->x - s.x;
    dy = d->ship[tgt]->y - s.y;
  } else if ((s.wx == 0 && s.wy == 0) || s.hull < 1 || s.hull > uVPAData::NUM_HULLS) {
    return 0;
  }
  i32 r, st;
  Bool sure;
  for (i16 i = 1; i <= uVPAData::NUM_SHIPS; i++) {
    if (i == n || !uVPAData::InterdictField(i, r, st, sure) || uVPAData::InterdictSpares(d->ship[i]->owner, s.owner) || (hyp && uVPAData::v.Hulls[s.hull].mass >= st)) {
      continue;
    }
    const double fx = d->ship[i]->x - s.x, fy = d->ship[i]->y - s.y, a = dx * dx + dy * dy;
    double t = a > 0 ? std::min(1.0, std::max(0.0, (fx * dx + fy * dy) / a)) : 0;
    if (!hyp) {
      t = std::hypot(fx, fy) <= r ? 0 : 1;                  // only the two ends count
    }
    if (std::hypot(fx - t * dx, fy - t * dy) <= r) {
      return i;
    }
  }
  return 0;
}

// 1.0.22: planets.nu takes the special codes in every spelling (Hyp, mKt); THost and PHost compare exactly.
// Codes that match to avoid a fight are exact everywhere - do not use this there.
static Char Up1(Char c) {
  return c >= 'a' && c <= 'z' ? (Char)(c - 32) : c;
}

Bool FCEq(const uVPAData::fcstr& fc, rt::SV code) {
  if (!uVPAData::v.Addon.NU) {
    return rt::cmp(rt::sv(fc), code) == 0;
  }
  const uVPAData::fcstr& f = fc;
  rt::PStr<3> c;
  rt::sassign(c, code);
  return c.len == 3 && Up1(f[1]) == Up1(c[1]) && Up1(f[2]) == Up1(c[2]) && Up1(f[3]) == Up1(c[3]);
}

Bool FCPre(const uVPAData::fcstr& fc, Char a, Char b) {
  return uVPAData::v.Addon.NU ? Up1(fc[1]) == Up1(a) && Up1(fc[2]) == Up1(b) : fc[1] == a && fc[2] == b;
}

// name of a torpedo without the blanks behind it; full: the whole words of planets.nu ("Heavy Proton+", "Quantum")
rt::PStr<20> TorpName(i16 i, Bool full) {
  rt::PStr<20> s;
  if (i < 1 || i > 11) {
    return s;
  }
  if (full && uVPAData::v.Addon.NU && uVPAData::v.TorpFull[i].len > 0) {
    s = uVPAData::v.TorpFull[i];
    for (const rt::SV w : {rt::lit(" Photon"), rt::lit(" Torp")}) {
      const i16 p = rt::pos(w, rt::sv(s));
      if (p > 1) {
        s.len = p - 1;
      }
    }
    return s;
  }
  rt::sassign(s, rt::sv(uVPAData::v.Torps[i].name));
  while (s.len > 0 && s[s.len] == ' ') {
    --s.len;
  }
  return s;
}

// the code of a ship that has jumped in the calculation: it does not jump again
rt::SV HypDone() {
  return uVPAData::v.Addon.NU ? rt::lit("hy-") : rt::lit("hyp");
}

Bool KnownCode(const uVPAData::PRec* p) {
  return p != nullptr && (u8)p->fcode[1] != 255 && !(p->fcode[1] == '?' && p->fcode[2] == '?' && p->fcode[3] == '?');
}

i16 CovertCode(i16 id, uVPAData::fcstr& code, i16& seen) {
  if (!uVPAData::NuAdvOn(83) || uVPAData::v.turn != uVPAData::c.today || uVPAData::v.SimActive || id < 1 || id > uVPAData::NUM_PLANETS) {
    return 0;
  }
  uVPAData::TRec* t = uVPAData::v.TTurn;
  for (int k = 0; k < 10 && t != nullptr; k++, t = t->prev) {
    if (t->data == nullptr) {
      uVPAData::LoadTurnData(t);
    }
    if (t->data == nullptr) {
      break;
    }
    const uVPAData::PRec* p = t->data->planet[id];
    if (!KnownCode(p)) {
      continue;
    }
    code = p->fcode;
    seen = p->when;
    if (k == 0 && uNuGame::v.NuInfoTurn[id] > 0) {
      seen = uAuxF::Min(seen, uNuGame::v.NuInfoTurn[id]);
    }
    // 1.0.22: only a code that an own super spy has brought opens the link
    return uNuRules::Spied(id, seen) ? uAuxF::Max(0, 100 - 10 * (uVPAData::c.today - seen)) : 0;
  }
  return 0;
}

Bool IsEducator(const uVPAData::SRec& h) {
  return uVPAData::v.Addon.NU && uNuGame::v.NuEduHull && h.hull > 0 && rt::pos(rt::lit("ducator"), rt::sv(uNuGame::NuHullSpecial(h.hull))) > 0;
}

// educators with fuel at the planet: where the ships are, or after the next movement
i16 EducatorsAt(uVPAData::TurnData* d, i16 id, Bool move) {
  if (d == nullptr || !uVPAData::v.Addon.NU || !uNuGame::v.NuEduHull || id < 1 || id > uVPAData::NUM_PLANETS) {
    return 0;
  }
  i16 n = 0;
  for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
    if (d->ship[k] == nullptr || !uVPAData::IsEducator(*d->ship[k]) || (move && d->ship[k]->when != uVPAData::v.turn)) {
      continue;
    }
    uVPAData::SRec h = *d->ship[k];
    if (move) {
      const i16 t = uVPAData::UnderTow(k);
      if (t > 0 && d->ship[t] != nullptr) {
        const i16 fuel = h.fuel;
        h = *d->ship[t];
        if (h.hull != -1 && h.mission != -1 && h.fuel != -1 && h.mass != -1 && h.warp != -1 && h.El != -1) {
          uVPAData::CalcMove(h, uVPAData::StdTowPtr(h), uAuxF::No);
        }
        h.fuel = fuel;
      } else if (h.mission != -1 && h.fuel != -1 && h.mass != -1 && h.warp != -1 && h.El != -1) {
        uVPAData::CalcMove(h, uVPAData::StdTowPtr(h), uAuxF::No);
      }
    }
    if (h.fuel > 0 && h.x == d->xyplan[id][1] && h.y == d->xyplan[id][2]) {
      ++n;
    }
  }
  return n;
}

i16 NatPctAdd(i16 pct, i16 edu) {
  return pct >= uVPAData::NatPctMax || edu <= 0 ? pct : (i16)uAuxF::Min(uVPAData::NatPctMax, pct + 5 * edu);
}

i16 NatPct(i16 id, i16 govt) {
  const i16 step = govt * 20;
  if (!uVPAData::v.Addon.NU || govt < 1 || id < 1 || id > uVPAData::NUM_PLANETS || uNuGame::v.NuNatTax[id] <= 0 || uVPAData::v.turn < uVPAData::c.today) {
    return step;
  }
  const i16 a = uVPAData::NatPctAdd(uNuGame::v.NuNatTax[id], uSimul::SimEducators(id));
  return a >= step && a < step + 20 ? a : step;         // otherwise it does not belong to this turn
}

i16 NatPctNext(i16 id, i16 govt) {
  const i16 a = uVPAData::NatPct(id, govt);
  if (!uVPAData::v.Addon.NU || !uNuGame::v.NuEduHull || a <= 0 || a >= uVPAData::NatPctMax || uVPAData::v.turn < uVPAData::c.today) {
    return a;
  }
  return uVPAData::NatPctAdd(a, uVPAData::NatEduForecast >= 0 ? uVPAData::NatEduForecast : uVPAData::EducatorsAt(rt::nn(uVPAData::v.TTurn)->data, id, uAuxF::Yes));
}

double NatTaxMC(double natives, i16 rate, i16 pct) {
  return natives * rate * pct / 100000.0;
}

i32 PlanetIncome(uVPAData::PRec* p, i16 id, Bool accurate) {
  i32 l;
  i32 c_;
  i16 nt;
  i32 PlanetIncome_r;
  l = -1;
  if (p != nullptr) {
    {
      auto& w12 = (*rt::nn(p));
      if (w12.colonists > 0 && w12.Ctax != -1 && w12.Nrace != -1 && w12.natives != -1 && w12.Ntax != -1 && w12.Ngovt != -1) {
        if (w12.colonists != 0) {
          l = 0;
          nt = w12.Ntax;
          if (!uVPAData::c.PHOST && nt > uVPAData::c.TaxNBound[w12.owner]) {
            nt = uVPAData::c.TaxNBound[w12.owner];
          }
          if (w12.Nrace != 5) {
            l = rt::round_(uVPAData::NatTaxMC(w12.natives, nt, uVPAData::NatPctNext(id, w12.Ngovt)));
          }
          if (w12.colonists < l) {
            l = w12.colonists;
          }
          if (w12.Nrace == 6) {
            l = (i64)l * 2;
          }
          if (uVPAData::c.PHOST) {
            if (w12.Nstat + uVPAData::NHappyChange(id, accurate) < 30) {
              l = 0;
            }
            // No tax cash when happy < 30
            if (w12.Cstat + uVPAData::CHappyChange(id, accurate) < 30) {
              c_ = 0;
            } else {
              c_ = w12.colonists;
            }
          } else {
            if (w12.Nstat + uVPAData::NHappyChange(id, accurate) < 31) {
              l = 0;
            }
            // No tax cash when happy < 31
            if (w12.Cstat + uVPAData::CHappyChange(id, accurate) < 31) {
              c_ = 0;
            } else {
              c_ = w12.colonists;
            }
          }
          if (uVPAData::v.PHOSTver[1] > '2') {
            // char(50) = '2'
            l = (i64)l * uVPAData::c.TaxNRate[w12.owner] / 100 + rt::round_((double)((i64)c_ * w12.Ctax) / 1000.0) * uVPAData::c.TaxCRate[w12.owner] / 100;
          } else {
            l = (i64)l * uVPAData::c.TaxRate[w12.owner] / 100 + rt::round_((double)((i64)c_ * w12.Ctax) / 1000.0) * uVPAData::c.TaxRate[w12.owner] / 100;
          }
          if (l > uVPAData::PlCfg(uVPAData::c.pMaxIncome, uVPAData::c.MaxIncome, w12.owner)) {
            l = uVPAData::PlCfg(uVPAData::c.pMaxIncome, uVPAData::c.MaxIncome, w12.owner);
          }
          // 4.1.73: per player
          if (uVPAData::v.Addon.NUNS) {
            l += w12.factories;
          }
        }
      }
    }
  }
  PlanetIncome_r = l;
  return PlanetIncome_r;
}

i16 MiningRate(uVPAData::PRec* p, i32 NTDMc, i16 NTDMm, Bool* plimited) {
  i16 l;
  i16 add;
  i16 MiningRate_r;
  l = 0;
  if (plimited != nullptr) {
    (*rt::nn(plimited)) = false;
  }
  // 4.1.84
  if (p != nullptr) {
    {
      auto& w13 = (*rt::nn(p));
      if (w13.owner > 0 && w13.owner <= 11 && w13.Nrace != -1 && w13.mines != -1 && NTDMc != 0) {
        if (uVPAData::c.PHOST) {
          if (rt::cmp(rt::sv(uVPAData::v.PHOSTver), rt::lit("4.1")) >= 0 || (rt::cmp(rt::sv(uVPAData::v.PHOSTver), rt::lit("4")) < 0 && rt::cmp(rt::sv(uVPAData::v.PHOSTver), rt::lit("3.5")) >= 0)) {
            add = 50;
          } else {
            add = 0;
          }
          l = ((i64)(((i32)NTDMm * uVPAData::c.MinRate[w13.owner] + add) / 100) * uAuxF::IIF(w13.Nrace == 3, 2, 1) * w13.mines + add) / 100;
        } else if (uVPAData::v.Addon.NU) {
          l = rt::round_((double)((i32)NTDMm * w13.mines) / 100.0 * (double)uVPAData::c.MinRate[w13.owner] / 100.0 * (double)uAuxF::IIF(w13.Nrace == 3, 2, 1));
          // different calc NU
          if (uNuGame::v.NuDebrisN > 0) {
            // 4.1.1: a mining station doubles the rate
            add = uVPAData::PlanetIdOf(p);
            if (uVPAData::NuPlanetoid(add)) {
              if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[add] != nullptr) {
                l = rt::round_((double)((i32)NTDMm * w13.mines) / 100.0 * (double)uVPAData::c.MinRate[w13.owner] / 100.0 * (double)uAuxF::IIF(w13.Nrace == 3, 2, 1) * 2.0);
              }
            }
          }
        } else {
          l = rt::round_((double)(rt::round_((double)((i32)NTDMm * w13.mines) / 100.0) * uVPAData::c.MinRate[w13.owner]) / 100.0) * uAuxF::IIF(w13.Nrace == 3, 2, 1);
        }
        if (plimited != nullptr) {
          (*rt::nn(plimited)) = l > NTDMc;
        }
        if (l > NTDMc) {
          l = NTDMc;
        }
      }
    }
  }
  MiningRate_r = l;
  return MiningRate_r;
}

i16 MaxPlanetStruct(uVPAData::PRec* p, i16 limit) {
  i16 MaxPlanetStruct_r;
  MaxPlanetStruct_r = 0;
  {
    auto& w14 = (*rt::nn(p));
    if (w14.colonists > 0) {
      if (w14.colonists <= limit) {
        MaxPlanetStruct_r = w14.colonists;
      } else if (uVPAData::v.Addon.NU) {
        MaxPlanetStruct_r = rt::trunc_(rt::sqrt_((double)((i64)w14.colonists - limit))) + limit;
      } else {
        MaxPlanetStruct_r = rt::round_(rt::sqrt_((double)((i64)w14.colonists - limit))) + limit;
      }
    }
  }
  return MaxPlanetStruct_r;
}

i16 HissHChange(i16 id) {
  i16 HissHChange_r;
  HissHChange_r = uAuxF::Min(uVPAData::GetShipsOverPlanet(id, 2), uNuRules::MaxHiss()) * uVPAData::c.HissEffect;
  return HissHChange_r;
}

i16 GetShipsOverPlanet(i16 id, i16 myrace) {
  i16 k;
  i16 x;
  i16 y;
  uVPAData::SRec h;
  i16 GetShipsOverPlanet_r;
  GetShipsOverPlanet_r = 0;
  if (uVPAData::v.GSOP[1] != id || uVPAData::v.GSOP[2] != uVPAData::v.turn) {
    x = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[id][1];
    y = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[id][2];
    uVPAData::v.GSOP[1] = id;
    uVPAData::v.GSOP[2] = uVPAData::v.turn;
    for (rt::Up f35(k, 3, 8); f35.go; f35.next()) {
      uVPAData::v.GSOP[k] = 0;
    }
    for (rt::Up f36(k, 1, uVPAData::NUM_SHIPS); f36.go; f36.next()) {
      if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[k] != nullptr) {
        h = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[k]));
        if (h.when == uVPAData::v.turn) {
          if (h.x == x && h.y == y && h.weapons > 0 && h.fuel > 0) {
            // Missions before move! QUAPLA!!
            // Hiss
            if (rt::in(h.mission, {{9,9}, {uVPAData::c.ExtMissionsStartAt + 11,uVPAData::c.ExtMissionsStartAt + 11}}) && uVPAData::c.Race[uVPAData::RealShipOwner(k)] == 2 && uNuRules::HissCounts(h)) {
              ++uVPAData::v.GSOP[3];
              continue;
            }
            // HEAT 50
            if (uVPAData::IsShipFunc(h, uVPAData::hfHeat50)) {
              ++uVPAData::v.GSOP[6];
              continue;
            }
            // COOL 50
            if (uVPAData::IsShipFunc(h, uVPAData::hfCool50)) {
              ++uVPAData::v.GSOP[7];
              continue;
            }
            // HEAT 100
            if (uVPAData::IsShipFunc(h, uVPAData::hfHeat100)) {
              ++uVPAData::v.GSOP[8];
              continue;
            }
          }
          if (uScreen::c.showF) {
            // Mission after Move, only if ShowF
            if (uVPAData::UnderTow(k) > 0) {
              h = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[uVPAData::UnderTow(k)]));
            }
            // being towed
            if (h.hull != -1 && h.mission != -1 && h.fuel != -1 && h.mass != -1 && h.warp != -1 && h.El != -1) {
              // Engines[-1]/Hulls[-1] otherwise
              uVPAData::CalcMove(h, uVPAData::StdTowPtr(h), uAuxF::No);
            }
          }
          if (h.x == x && h.y == y && h.weapons > 0 && h.fuel > 0) {
            // after move
            // Pill
            if (rt::in(h.mission, {{9,9}, {uVPAData::c.ExtMissionsStartAt + 11,uVPAData::c.ExtMissionsStartAt + 11}}) && uVPAData::c.Race[uVPAData::RealShipOwner(k)] == 4) {
              ++uVPAData::v.GSOP[4];
            }
            // RGA
            if (rt::in(h.mission, {{9,9}, {uVPAData::c.ExtMissionsStartAt + 11,uVPAData::c.ExtMissionsStartAt + 11}}) && uVPAData::c.Race[uVPAData::RealShipOwner(k)] == 10) {
              ++uVPAData::v.GSOP[5];
            }
          }
        }
      }
    }
  }
  // Same Parameters, end Calculation
  switch (myrace) {
  case 2: {
    GetShipsOverPlanet_r = uVPAData::v.GSOP[3];
    break;
  }
  case 4: {
    GetShipsOverPlanet_r = uVPAData::v.GSOP[4];
    break;
  }
  case 10: {
    GetShipsOverPlanet_r = uVPAData::v.GSOP[5];
    break;
  }
  case 50: {
    GetShipsOverPlanet_r = uVPAData::v.GSOP[6];
    break;
  }
  case 0: {
    GetShipsOverPlanet_r = uVPAData::v.GSOP[7];
    break;
  }
  case 100: {
    GetShipsOverPlanet_r = uVPAData::v.GSOP[8];
    break;
  }
  }
  return GetShipsOverPlanet_r;
}

i16 CHappyChange(i16 id, Bool accurate) {
  i16 i;
  uVPAData::PRec* p;
  i16 tempCtax;
  i16 CHappyChange_r;
  i = 0;
  p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[id];
  if (p != nullptr) {
    {
      auto& w15 = (*rt::nn(p));
      tempCtax = w15.Ctax;
      if (w15.Cstat < 30) {
        tempCtax = 0;
      }
      // No taxation below happy=30
      if (w15.colonists > 0 && w15.owner != -1 && tempCtax != -1 && w15.climate != -1 && w15.mines != -1 && w15.factories != -1) {
        i = uAuxF::Min(uVPAData::HissHChange(id), uAuxF::Max(100 - w15.Cstat, 0));
        if (uVPAData::GetShipsOverPlanet(id, 4) > 0) {
          i = i - 10;
        }
        // Pillage (above): -10.  PILLAGE-CHECK: see the note in Building.cpp (13a)
        if (uVPAData::GetShipsOverPlanet(id, 10) > 0) {
          i = i - 60;
        }
        // RGA
        i = i + rt::trunc_(1000.0 - rt::sqrt_((double)w15.colonists) - (double)(tempCtax * 80) - (double)(rt::abs64(w15.climate - uAuxF::IIF(uVPAData::c.Race[w15.owner] == 7, 0, 50)) * 3) - (double)((w15.mines + w15.factories) / 3)) / 100;
      }
    }
  }
  if (const i32 f = uNuRules::FearAt(id); f > 0) {         // 1.0.22: Campaign; 1.0.45: it comes after the limit of 100
    i = uAuxF::Min(i, uAuxF::Max(100 - rt::nn(p)->Cstat, 0)) - f;
  }
  CHappyChange_r = i;
  return CHappyChange_r;
}

i16 NHappyChange(i16 id, Bool accurate) {
  i16 i;
  uVPAData::PRec* p;
  i16 tempNtax;
  i16 NHappyChange_r;
  i = 0;
  p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[id];
  if (p != nullptr) {
    {
      auto& w16 = (*rt::nn(p));
      tempNtax = w16.Ntax;
      if (w16.Nstat < 30) {
        tempNtax = 0;
      }
      // No taxation below happy=30
      if (w16.Nrace > 0 && w16.natives > 0 && w16.Ntax != -1 && w16.Ngovt != -1 && w16.mines != -1 && w16.factories != -1) {
        i = uAuxF::Min(uVPAData::HissHChange(id), uAuxF::Max(100 - w16.Nstat, 0));
        // Hisss Quapla
        if (uVPAData::GetShipsOverPlanet(id, 4) > 0) {
          i = i - 10;
        }
        // Pillage+RGA no move with accurate=false
        if (uVPAData::GetShipsOverPlanet(id, 10) > 0) {
          i = i + uAuxF::Min(30, uAuxF::Max(100 - (w16.Nstat + i), 0));
        }
        // RGA
        i = i + rt::trunc_((500.0 - rt::sqrt_((double)w16.natives) - (double)(tempNtax * 85) - (double)((w16.mines + w16.factories) / 2) + (double)(w16.Ngovt * 50)) / 100.0) + uAuxF::IIF(w16.Nrace == 4, 10, 0);
        // Dacian
        if (uVPAData::v.Addon.NU && uNuGame::v.NuStN > 0) {
          // 4.1.9: nebula bonus
          {
            auto& w17 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
            if (id >= 1 && id <= uVPAData::NUM_PLANETS && w17.xyplan[id][1] >= 0) {
              if (uNuGame::NuNebulaIntensity(w17.xyplan[id][1], w17.xyplan[id][2]) > 0) {
                if (uNuGame::NuNebulaVisibility(uNuGame::NuNebulaIntensity(w17.xyplan[id][1], w17.xyplan[id][2])) < 50) {
                  i += 5;
                }
              }
            }
          }
        }
      }
    }
  }
  if (const i32 f = uNuRules::FearAt(id); f > 0) {         // 1.0.22: Campaign; 1.0.45: it comes after the limit of 100
    i = uAuxF::Min(i, uAuxF::Max(100 - rt::nn(p)->Nstat, 0)) - f;
  }
  NHappyChange_r = i;
  return NHappyChange_r;
}

void CalcMaxPop(uVPAData::PRec* plan, i32& colo, i32& ming, i32& maxc, i32& grow, i32& maxnat, i32& grownat, i32& GAmin, i32& GAmax, i32& GA, i32& GARem) {
  i32 newnat;
  i32 Amin;
  i32 Amax;
  i32 amorph;
  i32 assim;
  i32 supp;
  i32 ar;
  i32 dr;
  i32 af;
  i32 df;
  i32 nudie;
  i32 nueat;
  Bool nudisk;
  i16 tax;
  i16 dp;
  i16 temp;
  i16 r;
  i16 i;
  {
    auto& w18 = (*rt::nn(plan));
    temp = uNuRules::ColTemp(w18.owner, w18.climate);
    // should be predicted
    if ((w18.colonists == 0 || w18.owner < 1) || w18.owner > uVPAData::NUM_RACES) {
      r = uVPAData::c.Race[uVPAData::v.player];
    } else {
      r = uVPAData::c.Race[w18.owner];
    }
    // 4.1.71: VPA-Linux ec0461f
    if (r == 0) {
      r = uVPAData::c.Race[uVPAData::v.player];
    }
    grow = 0;
    supp = 0;
    colo = w18.colonists;
    // Add-On Unity -> Planet-Code DA? -> 100*? Borg Clans will be disassempled into 50% Supplys Quapla
    assim = 0;
    if (uVPAData::v.Addon.Unity && r == 6 && uVPAData::FCPre(w18.fcode, 'D', 'A') && rt::in(w18.fcode[3], {{'1','1'}, {'2','2'}, {'3','3'}, {'4','4'}, {'5','5'}, {'6','6'}, {'7','7'}, {'8','8'}, {'9','9'}})) {
      assim = -((w18.fcode[3] - 48) * 100);
      // Quick hack -> DA5 -> assim := -500
      if (-(i64)assim > colo) {
        assim = -(i64)colo;
      }
    }
    // Pillage/RGA Colonists.  PILLAGE-CHECK: before growth here - see the note in Building.cpp (13a)
    if (uVPAData::GetShipsOverPlanet(uVPAData::PlanetID(plan), 4) > 0) {
      colo = colo - rt::trunc_((double)colo * 0.2 + 20.9);
      newnat = w18.natives - rt::trunc_((double)w18.natives * 0.2 + 120.9);   // 1.0.24: was taken from the colonists
    } else {
      newnat = w18.natives;
    }
    if (uVPAData::GetShipsOverPlanet(uVPAData::PlanetID(plan), 10) > 0) {
      colo = rt::trunc_((double)colo * 0.8);
    }
    // Maximum population: maxc
    if (!uVPAData::c.ClimateLimitsPopulation) {
      maxc = 250000;
    } else if (r == 7 && uVPAData::c.CrystalsLikeDesert) {
      if (uVPAData::c.PHOST && uVPAData::c.CrystalSinTemp) {
        if (temp < 15) {
          maxc = rt::trunc_(3.0 + (double)(uVPAData::c.MaxColTempSlope * temp) / 100.0);
        } else {
          maxc = rt::trunc_(100000.0 * rt::sin_((double)temp * 3.14159 / 200.0));
        }
      } else {
        maxc = 1000 * (i32)temp;
      }
    } else if (r == 10 && temp < 20) {
      maxc = 90000;
    } else if (temp < 15) {
      if (uVPAData::c.PHOST) {
        maxc = rt::trunc_(3.0 + (double)(temp * uVPAData::c.MaxColTempSlope) / 100.0);
      } else {
        maxc = rt::trunc_(rt::fdiv(299.9 + (double)(200 * temp), (double)uVPAData::c.ClimateDeathRate));
      }
    } else if (temp > 84) {
      if (uVPAData::c.PHOST) {
        maxc = rt::trunc_(1.0 + (double)((100 - temp) * uVPAData::c.MaxColTempSlope) / 100.0);
      } else {
        maxc = rt::trunc_(rt::fdiv(20099.9 - (double)(200 * temp), (double)uVPAData::c.ClimateDeathRate));
      }
    } else if (uVPAData::c.PHOST) {
      maxc = rt::round_(rt::sin_((double)temp * 3.14159 / 100.0) * 100000.0);
    } else {
      maxc = rt::round_(rt::sin_((double)(100 - temp) * 3.14 / 100.0) * 100000.0);
    }
    if (maxc == 0) {
      maxc = 1;
    }
    if (maxc < 60 && rt::in(r, {{4,4}, {9,9}, {10,10}, {11,11}}) && temp > 80) {
      maxc = 60;
    }
    // Donovan says Temp>80, was 84)
    // {!
    if ((double)maxc < rt::fdiv(100.0, (double)uVPAData::c.ClimateDeathRate) - 1.0) {
      maxc = rt::trunc_(rt::fdiv(99.0, (double)uVPAData::c.ClimateDeathRate) - 1.0);
    }
    // TODO: check above formula
    if (uVPAData::Botanical(w18)) {
      maxc = (i64)maxc * 3 / 2;
    }
    nudisk = uVPAData::NuPlanetoid(uVPAData::PlanetID(plan));
    // 4.1.80: debris disk: 0 clans, 500 with a mining station
    if (nudisk) {
      maxc = uVPAData::NuPlanetoidMaxFor(uVPAData::PlanetID(plan), r);
    }
    // Make Supplies on planet
    if (uVPAData::v.Addon.Unity) {
      supp = uVPAData::Unity_Disassemble(plan);
    }
    // Adds DA? Supps Quapla
    // !
    if (w18.factories > 0) {
      supp = (i64)supp + w18.factories;
    }
    // should be predicted - decay?
    if (w18.Nrace == 2 && w18.natives > 0) {
      supp = (i64)supp + uAuxF::MinL(colo, w18.natives / 100);
    }
    if (uVPAData::c.PHOST) {
      supp = rt::trunc_((double)((i64)supp * uVPAData::c.ProductionRate[r]) / 100.0);
    }
    // Supplies production before assimilation, before growth, after decay
    if (uVPAData::c.OverpopulationEatsSupplies && colo > maxc && !uVPAData::v.Addon.NU) {
      // 4.1.80: planets.nu below
      supp = (i64)supp + w18.supplies - 1 - rt::trunc_((double)((i64)colo - maxc) / 40.0);
      // -trunc((colo-maxc)/40) added by quapla
      maxc = (i64)maxc + supp / 40;
    }
    // Minimum population to get at least 1 clan growth, considering amorphous
    amorph = 0;
    if (w18.Nrace == 5 && w18.natives > 0) {
      if (uVPAData::c.PHOST) {
        if (w18.owner > 0 || w18.Nstat != -1) {
          switch (w18.Nstat + uVPAData::NHappyChange(uVPAData::PlanetID(plan), true)) {
          case 70 ... 200: {
            amorph = 5;
            break;
          }
          case 50 ... 69: {
            amorph = 20;
            break;
          }
          default: {
            amorph = 40;
            break;
          }
          }
        } else {
          amorph = 5;
        }
      } else {
        amorph = uAuxF::Max(5, 95 - (w18.Nstat + uVPAData::NHappyChange(uVPAData::PlanetID(plan), true)));
      }
    }
    if (r == 7 && uVPAData::c.CrystalsLikeDesert && temp > 0) {
      if (w18.Nrace == 5 && w18.natives > 0) {
        ming = uVPAData::Ceil((float)rt::fdiv(11000.0, (double)temp));
        Amin = uAuxF::Max(uVPAData::NHappyChange(uVPAData::PlanetID(plan), true), 0);
        // only helper variable
        if (Amin == 0) {
          ming = uVPAData::Ceil(rt::fdiv(2000.0f * ((float)amorph + 0.5f), (float)temp));
        } else if (uVPAData::c.PHOST) {
          Amax = uAuxF::Max(rt::idiv(69 - w18.Nstat, Amin), 0);
          for (rt::Up f37(i, 1, Amax); f37.go; f37.next()) {
            ming = rt::round_(rt::fdiv((double)(2000 * ((i64)ming + uAuxF::IIF(w18.Nstat + (i64)i * Amin < 50, 40, 20))), (double)(2000 + temp)));
          }
        } else {
          Amax = uAuxF::Max(rt::idiv(89 - w18.Nstat, Amin), 0);
          for (rt::Up f38(i, 1, Amax); f38.go; f38.next()) {
            ming = rt::round_(rt::fdiv((double)(2000 * ((i64)ming + 95 - (w18.Nstat + (i64)i * Amin))), (double)(2000 + temp)));
          }
        }
      } else {
        ming = uVPAData::Ceil((float)rt::fdiv(1000.0, (double)temp));
      }
    } else if (temp < 15 || temp > 84) {
      ming = 0;
    } else if (w18.Nrace == 5 && w18.natives > 0) {
      ming = uVPAData::Ceil((float)rt::fdiv(110.0, rt::sin_(3.14 * (double)(100 - temp) / 100.0)));
      Amin = uAuxF::Max(uVPAData::NHappyChange(uVPAData::PlanetID(plan), true), 0);
      // only helper variable
      if (Amin == 0) {
        ming = uVPAData::Ceil((float)rt::fdiv((double)(20.0f * ((float)amorph + 0.5f)), rt::sin_(3.14 * (double)(100 - temp) / 100.0)));
      } else if (uVPAData::c.PHOST) {
        Amax = uAuxF::Max(rt::idiv(69 - w18.Nstat, Amin), 0);
        for (rt::Up f39(i, 1, Amax); f39.go; f39.next()) {
          ming = rt::round_(rt::fdiv((double)(20 * ((i64)ming + uAuxF::IIF(w18.Nstat + (i64)i * Amin < 50, 40, 20))), 20.0 + rt::sin_(3.14 * (double)(100 - temp) / 100.0)));
        }
      } else {
        Amax = uAuxF::Max(rt::idiv(89 - w18.Nstat, Amin), 0);
        for (rt::Up f40(i, 1, Amax); f40.go; f40.next()) {
          ming = rt::round_(rt::fdiv((double)(20 * ((i64)ming + 95 - (w18.Nstat + (i64)i * Amin))), 20.0 + rt::sin_(3.14 * (double)(100 - temp) / 100.0)));
        }
      }
    } else {
      ming = uVPAData::Ceil((float)rt::fdiv(10.0, rt::sin_(3.14 * (double)(100 - temp) / 100.0)));
    }
    if (nudisk) {
      ming = -1;
    }
    // 4.1.80: never any growth there
    // population growth through borg assimilation (only if not Amorphous=5)
    if (r == 6 && w18.Nrace > 0 && w18.Nrace != 5 && w18.natives > 0) {
      assim = (i64)uAuxF::MinL(rt::round_((double)(((i64)colo + assim) * uVPAData::c.AssimilationRate) / 100.0), w18.natives) + assim;
      ming = uAuxF::MaxL((i64)ming - w18.natives, 1);
    }
    if ((i64)colo + assim == 0) {
      colo = -3;
    } else {
      colo = (i64)colo + assim;
    }
    // To identify full assimilation later in WriteMaxPop
    if (w18.colonists > 0 && w18.owner != 0 && w18.owner != uVPAData::v.player) {
      // original colononist, since no more DP can be built because of assimilation
      // Enemy planet, calculate Ground Attack Amin and Amax
      if (w18.colonists > 50) {
        dp = 50 + rt::trunc_(rt::sqrt_((double)((i64)w18.colonists - 50)));
      } else if (w18.colonists > 0) {
        dp = w18.colonists;
      } else {
        dp = 0;
      }
      df = (i32)uNuRules::GroundDef(w18.owner);
      af = (i32)uNuRules::GroundKill(uVPAData::v.player);
      GAmin = (i32)uVPAData::Ceil((float)((double)colo * rt::fdiv((double)df, (double)af)));
      GAmax = (i32)uVPAData::Ceil((float)((i64)colo * df) * rt::fdiv(1.0f + (float)dp / 20.0f, (float)af));
      // Quapla Formula changed
      ar = (i32)((i64)uVPAData::c.iColo * af);
      // ??
      dr = (i32)rt::trunc_((double)((float)((i64)colo * df) * (1.0f + (float)uVPAData::c.iDefense / 20.0f)));
      if (ar > dr) {
        GARem = (i32)uExtFeat::TRound(rt::fdiv((double)((i64)ar - dr), (double)af));
      } else {
        GARem = (i32)uExtFeat::TRound(rt::fdiv((double)((i64)ar - dr), (double)df));
      }
      GA = (i32)uVPAData::Ceil((float)((i64)colo * df) * rt::fdiv(1.0f + (float)uVPAData::c.iDefense / 20.0f, (float)af));
    } else {
      // Ground Attack Calculation
      if (uVPAData::c.iRace > 0) {
        // =0 shows nothing but Key
        if (w18.colonists > 50) {
          dp = 50 + rt::trunc_(rt::sqrt_((double)((i64)w18.colonists - 50)));
        } else if (w18.colonists > 0) {
          dp = w18.colonists;
        } else {
          dp = 0;
        }
        df = (i32)uNuRules::GroundDef(uVPAData::v.player);
        af = (i32)uVPAData::c.GroundKillFactor[uVPAData::c.iRace];
        GAmin = (i32)uVPAData::Ceil((float)((i64)colo * df) * rt::fdiv(1.0f + (float)w18.defense / 20.0f, (float)af));
        GAmax = (i32)uVPAData::Ceil((float)((i64)colo * df) * rt::fdiv(1.0f + (float)dp / 20.0f, (float)af));
      }
      if (nudisk || (uVPAData::v.Addon.NU && colo > maxc)) {
        // 4.1.80: planets.nu: no growth, overpopulation
        uVPAData::NuOverpop(colo, maxc, (i64)supp + uAuxF::MaxL(w18.supplies, 0), nudie, nueat);
        grow = (i64)assim - nudie - amorph;
        if (nudisk && w18.colonists <= 0) {
          grow = 0;
          colo = -1;
        }
      } else if (colo < ming) {
        grow = 0;
      } else if (colo < maxc) {
        if (w18.Ctax >= 0) {
          tax = w18.Ctax;
        } else {
          tax = 0;
        }
        // grow:assimilation, add growth, minus amorph, limited by maxc
        if (w18.Cstat + uVPAData::CHappyChange(uVPAData::PlanetID(plan), true) > 69) {
          if (r == 7 && uVPAData::c.CrystalsLikeDesert) {
            if (uVPAData::c.PHOST) {
              if (uVPAData::c.CrystalSinTemp && temp >= 15) {
                grow = rt::round_(rt::fdiv(rt::sin_((double)temp * 3.14159 / 200.0) * (double)colo * (double)uVPAData::c.RaceGrowthRate[uVPAData::v.player], 2000.0 * (1.0 + (double)tax / 5.0)));
              } else {
                grow = rt::round_(rt::fdiv((double)((i64)temp * colo * uVPAData::c.RaceGrowthRate[uVPAData::v.player]), 200000.0 * (1.0 + (double)tax / 5.0)));
              }
            } else {
              grow = rt::round_(rt::fdiv((double)((i64)colo * temp), (double)(400 * (tax + 5))) * (uVPAData::Botanical(w18) ? 2 : 1));
            }
          } else if (temp >= 15 && temp <= 84) {
            // No r=7 and grow-temp
            if (uVPAData::c.PHOST) {
              grow = assim + rt::round_(rt::fdiv(rt::sin_((double)temp * 3.14159 / 100.0) * (double)colo * (double)uVPAData::c.RaceGrowthRate[uVPAData::v.player], (1.0 + (double)tax / 5.0) * 2000.0));
            } else {
              // No PHOST, no R=7, grow-temp
              grow = assim + rt::round_(rt::fdiv(rt::sin_(3.14 * (double)(100 - temp) / 100.0) * (double)colo, (double)(4 * (5 + tax))) * (uVPAData::Botanical(w18) ? 2 : 1));
            }
            if ((i64)colo + grow > maxc) {
              grow = (i64)maxc - colo;
            }
          } else {
            grow = assim;
          }
        } else {
          grow = assim;
        }
        // no grow because unhappy, just assimilation
        grow = (i64)grow - amorph;
      } else if (colo == maxc) {
        grow = (i64)assim - amorph;
      } else {
        // population exceeds maxc, overpop die
        if (uVPAData::c.ClimateLimitsPopulation) {
          if (uVPAData::c.PHOST) {
            if (colo > 250000) {
              grow = (i64)maxc - colo;
            } else {
              grow = -(i64)uVPAData::Ceil((float)((double)((i64)colo * uVPAData::c.ClimateDeathRate) / 100.0));
              if ((i64)colo - grow < maxc) {
                grow = (i64)maxc - colo;
              }
            }
          } else if (r == 7 && uVPAData::c.CrystalsLikeDesert) {
            grow = (i64)maxc - colo;
          } else if (temp < 15) {
            grow = (i64)assim + (temp + 1) * 2 - rt::trunc_((double)((i64)colo * uVPAData::c.ClimateDeathRate) / 100.0) + supp / 40;
          } else if (temp > 84) {
            grow = (i64)assim + (100 - temp) * 2 - rt::trunc_((double)((i64)colo * uVPAData::c.ClimateDeathRate) / 100.0) + supp / 40;
          } else {
            grow = (i64)maxc - colo;
          }
        }
        grow = (i64)grow - amorph;
      }
      if (!(nudisk && w18.colonists <= 0)) {
        // 4.1.80
        grow = grow - ((i64)w18.colonists - colo);
      }
      if (colo < 0) {
        colo = -1;
      }
    }
    // max and growth for natives
    if (w18.Nrace > 0 && newnat > 0) {
      if (w18.Ntax >= 0) {
        tax = w18.Ntax;
      } else {
        tax = 0;
      }
      grownat = 0;
      temp = 100 - w18.climate;                            // 1.0.22: the natives by the real temperature
      if (w18.Nrace == 9 && (!uVPAData::c.PHOST || (uVPAData::c.PHOST && uVPAData::c.CrystalsLikeDesert))) {
        maxnat = 1000 * (i32)temp;
        if (uVPAData::c.PHOST) {
          grownat = rt::trunc_(rt::fdiv((double)((i64)newnat - assim) / 2500.0 * (double)temp, 1.0 + (double)tax / 5.0));
        } else if ((i64)newnat - assim < maxnat) {
          grownat = rt::round_(rt::fdiv((double)temp / 500.0 * (double)((i64)newnat - assim), (double)(tax + 5)));
        }
      } else if (uVPAData::c.PHOST) {
        maxnat = rt::trunc_(rt::sin_((double)temp * 3.1415927 / 100.0) * 156000.0 + 0.01);
        // if (temp=50) then maxnat:=156000;
        grownat = rt::trunc_(rt::fdiv(rt::sin_((double)temp * 3.14159 / 100.0) * (double)((i64)newnat - assim), 25.0 * (1.0 + (double)tax / 5.0)));
      } else {
        maxnat = rt::trunc_(rt::sin_(3.14 * (double)(100 - temp) / 100.0) * 150000.0);
        if ((i64)newnat - assim < maxnat) {
          grownat = rt::round_(rt::fdiv(rt::sin_(3.14 * (double)(100 - temp) / 100.0) * (double)((i64)newnat - assim), (double)(5 * (tax + 5))));
        }
      }
      if (w18.Nstat + uVPAData::NHappyChange(uVPAData::PlanetID(plan), true) < 70) {
        grownat = 0;
      }
      if (uVPAData::c.PHOST) {
        if (newnat > maxnat) {
          grownat = -(i64)uAuxF::MinL((i64)newnat - maxnat, rt::trunc_((double)((i64)newnat * uVPAData::c.NativeClimateDeathRate) / 100.0));
        } else if ((i64)newnat + grownat > maxnat) {
          grownat = (i64)maxnat - newnat;
        }
      } else if ((i64)newnat - assim > 66000) {
        grownat = grownat / 2;
      }
      grownat = (i64)grownat - assim;
    } else {
      maxnat = -1;
    }
    grownat = grownat + ((i64)newnat - w18.natives);
  }
}

uVPAData::climate ClimateType(i16 t) {
  uVPAData::climate c_;
  uVPAData::climate ClimateType_r;
  for (rt::Up f41(c_, uVPAData::Arctic, uVPAData::Desert); f41.go; f41.next()) {
    if (100 - t >= uVPAData::c.TScale[c_]) {
      ClimateType_r = c_;
    }
  }
  return ClimateType_r;
}

rt::PStr<20> PlName(i16 n, Bool SayPlanet) {
  rt::PStr<20> s;
  rt::PStr<20> PlName_r;
  if (uScreen::c.PlanetNames) {
    rt::sassign(s, rt::sv((*rt::nn(uVPAData::v.PlanName))[n]));
  } else {
    rt::sassign(s, rt::sv(uStrF::NStr0(n)));
    if (SayPlanet) {
      rt::sassign(s, rt::cat(rt::lit("Planet "), rt::sv(s)));
    }
  }
  uStrF::Trim(rt::as<rt::PStr<255>>(s));
  // 4.1.81: not the function of SysUtils
  rt::sassign(PlName_r, rt::sv(s));
  return PlName_r;
}

rt::PStr<20> Location(i16 x, i16 y) {
  i16 k;
  i16 xx;
  i16 yy;
  i32 gr2;
  uVPAData::TurnData* data;
  rt::PStr<20> Location_r;
  if (uScreen::c.MapWrap) {
    uScreen::WrapXY(x, y);
  }
  uVPAData::v.LocationPlanet = uVPAData::PSearchXY(x, y);
  uVPAData::v.LocationX = x;
  uVPAData::v.LocationY = y;
  if (uVPAData::v.LocationPlanet != 0) {
    rt::sassign(Location_r, rt::sv(uVPAData::PlName(uVPAData::v.LocationPlanet, uAuxF::Yes)));
  } else {
    if (uVPAData::c.Gravity) {
      if (uVPAData::v.TTurn == nullptr || rt::nn(uVPAData::v.TTurn)->data == nullptr) {
        data = rt::nn(uVPAData::c.TEnd)->data;
      } else {
        data = rt::nn(uVPAData::v.TTurn)->data;
      }
      {
        auto& w19 = (*rt::nn(data));
        for (rt::Down f42(k, uVPAData::NUM_PLANETS, 1); f42.go; f42.next()) {
          xx = w19.xyplan[k][1];
          yy = w19.xyplan[k][2];
          gr2 = uVPAData::c.GravityRange * uVPAData::c.GravityRange;
          if (!uVPAData::NuPlanetoid(k) && ((uVPAData::c.RoundWells && uVPAData::Distance2(x, y, xx, yy) <= gr2) || (!uVPAData::c.RoundWells && rt::abs64(x - xx) <= uVPAData::c.GravityRange && rt::abs64(y - yy) <= uVPAData::c.GravityRange))) {
            uVPAData::v.LocationPlanet = k;
            uVPAData::v.LocationX = xx;
            uVPAData::v.LocationY = yy;
            break;
          }
        }
      }
    }
    if (uVPAData::v.LocationPlanet != 0) {
      rt::sassign(Location_r, rt::cat(rt::lit("\367"), rt::sv(uVPAData::PlName(uVPAData::v.LocationPlanet, uAuxF::Yes))));
    } else {
      rt::sassign(Location_r, rt::cat(rt::lit("("), rt::sv(uStrF::NStr0(x)), rt::lit(","), rt::sv(uStrF::NStr0(y)), rt::lit(")")));
    }
  }
  return Location_r;
}

Bool HullFit(u8 n, i16 m1, i16 m2) {
  Bool HullFit_r;
  HullFit_r = m1 >= uVPAData::v.Hulls[n].mass && m2 <= uVPAData::v.Hulls[n].maxmass;
  return HullFit_r;
}

Bool OwnShipDesign(u8 owner, u8 hull) {
  u8 i;
  i16 myrace;
  Bool OwnShipDesign_r;
  OwnShipDesign_r = uAuxF::No;
  if (uVPAData::c.TrueHullByRace) {
    myrace = uVPAData::c.Race[owner];
  } else {
    myrace = owner;
  }
  for (rt::Up f43(i, 1, uVPAData::MAX_RH); f43.go; f43.next()) {
    // 4.1.74: was 20
    if (hull == uVPAData::v.RaceHull[myrace][i]) {
      OwnShipDesign_r = uAuxF::Yes;
      break;
    }
  }
  return OwnShipDesign_r;
}

// 1.0.48: the reported mass has the weapons in it: hull + beams + tubes + fuel + cargo
i16 LoadExact(const uVPAData::SRec& h) {
  if (h.hull < 1 || h.hull > NUM_HULLS || h.mass < 0) {
    return -1;
  }
  const i16 nb = uVPAData::v.Hulls[h.hull].weapons == 0 ? 0 : h.weapons, nt = uVPAData::v.Hulls[h.hull].launchers == 0 ? 0 : h.launchers;
  if (nb < 0 || nt < 0 || (nb > 0 && (h.Wl < 1 || h.Wl > 10)) || (nt > 0 && (h.Tl < 1 || h.Tl > 11))) {
    return -1;
  }
  const i32 rest = h.mass - uVPAData::v.Hulls[h.hull].mass - (nb > 0 ? nb * uVPAData::v.Beams[h.Wl].mass : 0) - (nt > 0 ? nt * uVPAData::v.Torps[h.Tl].mass : 0);
  return rest < 0 ? -1 : (i16)rest;                        // less than nothing: it was refitted since
}

rt::PStr<20> FuelCargoMass(uVPAData::SRec* h) {
  i16 i;
  i16 j;
  rt::PStr<6> s;
  rt::PStr<6> s1;
  rt::PStr<20> FuelCargoMass_r;
  s.len = 0;
  s1.len = 0;
  if (const i16 e = uVPAData::LoadExact(*rt::nn(h)); e >= 0) {
    rt::sassign(FuelCargoMass_r, rt::sv(uStrF::NStr0(e)));
    return FuelCargoMass_r;
  }
  {
    auto& w20 = (*rt::nn(h));
    if (w20.hull != -1 && w20.mass != -1) {
      j = w20.mass - uVPAData::v.Hulls[w20.hull].mass;
      rt::str(rt::fi(j), s);
      i = (i64)(uVPAData::v.Hulls[w20.hull].launchers * uVPAData::v.tmm) + uVPAData::v.Hulls[w20.hull].weapons * uVPAData::v.wmm;
      if (i > 0) {
        if (j <= i) {
          rt::sassign(s1, rt::lit("0"));
        } else {
          rt::str(rt::fi(j - i), s1);
        }
        rt::sassign(s1, rt::cat(rt::sv(s1), rt::lit("-")));
      }
    }
  }
  rt::sassign(FuelCargoMass_r, rt::cat(rt::sv(s1), rt::sv(s)));
  return FuelCargoMass_r;
}

// This function returns pointer to ship beeing towed using std data
// The function is called when adjusting ship speeds in turn processing -
// in this case we don't want a fallback to TEnd since we may no longer
// tow the ship
uVPAData::SRec* StdTowPtrID(i16 id) {
  i16 i;
  uVPAData::SRec* h;
  uVPAData::SRec* h1;
  uVPAData::SRec* StdTowPtrID_r;
  h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[id];
  h1 = nullptr;
  if (h != nullptr && rt::nn(h)->mission == 7) {
    i = uAuxF::IIF(rt::nn(h)->mission == 7, rt::nn(h)->tow_ship, 0);
    if (i > 0) {
      h1 = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
    }
  }
  StdTowPtrID_r = h1;
  return StdTowPtrID_r;
}

// This function returns pointer to ship beeing towed using std data
uVPAData::SRec* StdTowPtr(uVPAData::SRec h) {
  i16 i;
  uVPAData::SRec* h1;
  uVPAData::SRec* StdTowPtr_r;
  h1 = nullptr;
  if (h.mission == 7) {
    i = uAuxF::IIF(h.mission == 7, h.tow_ship, 0);
    if (uVPAData::v.TTurn != nullptr && rt::nn(uVPAData::v.TTurn)->data != nullptr && i > 0) {
      h1 = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
    }
  }
  StdTowPtr_r = h1;
  return StdTowPtr_r;
}

// Compute distance, Tim-style.
// Tim's compiler disagrees with this one (and both differ from IEEE) when
// considering pythagoras terms. INT(SQR(3^2)) yields 2 with PDS BASIC.
// Instead of finding a formula which matches that behaviour, we just build
// a table of distances. Only distances <= 162 ly matter, for other
// distances it just matters that they're larger. Therefore we don't
// need to care about precision for large values, and our table has a
// bounded size.
struct TimDist_F {
  i16 dx;
  i16 dy;
  i16 value;
  i16 index;
  i16 bit;
  i16 TimDist_r;
  i16 BitCount(i16 a) {
    i16 BitCount_r;
    a = (a & 85) + rt::shr64(a & 170, 1);
    a = (a & 51) + rt::shr64(a & 204, 2);
    BitCount_r = (a & 15) + rt::shr64(a & 240, 4);
    return BitCount_r;
  }
  i16 run() {
    if (dx < 0) {
      dx = -dx;
    }
    if (dy < 0) {
      dy = -dy;
    }
    if (dy == 0) {
      if (dx == 0) {
        TimDist_r = 0;
        return TimDist_r;
      }
      dy = dx;
      dx = 0;
    }
    // Imprecise mode. We do this if the value is out of range anyway, and
    // if the distance table is not available. The latter can happen when
    // PHost was not detected upon load, but user browses to a previous
    // turn which did use PHost.
    if ((dx >= 168 || dy >= 168) || uVPAData::c.distance_table == nullptr) {
      TimDist_r = rt::trunc_(rt::sqrt_((double)uVPAData::Distance2(0, 0, dx, dy)));
      return TimDist_r;
    }
    value = dy - 1;
    index = 0;
    while (dx >= 8) {
      value += BitCount((*rt::nn(uVPAData::c.distance_table))[dy][index]);
      ++index;
      dx -= 8;
    }
    for (rt::Up f44(bit, 0, dx); f44.go; f44.next()) {
      if (((*rt::nn(uVPAData::c.distance_table))[dy][index] & rt::shls(1, bit)) != 0) {
        ++value;
      }
    }
    TimDist_r = value;
    return TimDist_r;
  }
};
i16 TimDist(i16 dx, i16 dy) {
  TimDist_F f_{dx, dy};
  return f_.run();
}

static Bool PHostOnly() {
  return uVPAData::c.PHOST && !uVPAData::v.Addon.NU;
}

// 1.0.31: friendly for the extended missions of PHost: the same owner or the same friendly code
Bool FriendlyPlanet(const uVPAData::SRec& s, const uVPAData::PRec* p) {
  return p != nullptr && (p->owner == s.owner || rt::cmp(rt::sv(p->fcode), rt::sv(s.fcode)) == 0);
}

// 1.0.31, PHost: missions 24 (torpedoes) and 32 (fighters) take the minerals from a friendly planet: for how many.  The
// Intercept argument is the most, 0 = all.  Torpedoes are paid by the planet alone and only they must fit; for fighters the
// minerals must fit.  After VPA-Linux 7890290 (Pablo Romano, promano) and phost.de, missions.html
i32 GatherBuild(const uVPAData::SRec& s, const uVPAData::PRec* p) {
  const Bool torps = s.mission == uVPAData::c.ExtMissionsStartAt + 4, ftrs = s.mission == uVPAData::c.ExtMissionsStartAt + 12;
  if (!PHostOnly() || (!torps && !ftrs) || s.fuel < 1 || s.hull < 1 || !FriendlyPlanet(s, p)) {
    return 0;
  }
  i32 n = 0;
  const i32 room = (i32)uVPAData::v.Hulls[s.hull].cargo - s.T - s.D - s.M - s.Sup - s.colonists - s.TFnum;
  if (torps && s.launchers > 0) {
    n = std::min<i32>({(i32)p->T, (i32)p->D, (i32)p->M, room});
    if (uVPAData::v.Torps[s.Tl].cost > 0) {
      n = std::min<i32>(n, p->funds / uVPAData::v.Torps[s.Tl].cost);
    }
  } else if (ftrs && s.bays > 0 && rt::in(uVPAData::c.Race[s.owner], {{9,11}})) {
    uVPAData::TFullPrice c_;
    uVPAData::GetShipFighterCost(s.owner, c_);
    const i32 k = c_.Tri + c_.Mol + c_.Supplies;
    if (k < 1) {
      return 0;
    }
    n = room / k;
    n = c_.Tri > 0 ? std::min<i32>(n, p->T / c_.Tri) : n;
    n = c_.Mol > 0 ? std::min<i32>(n, p->M / c_.Mol) : n;
    n = c_.Supplies > 0 ? std::min<i32>(n, p->supplies / c_.Supplies) : n;
  }
  if (s.intr_ship > 0) {
    n = std::min<i32>(n, s.intr_ship);
  }
  return std::max<i32>(n, 0);
}

Bool GatherDone = false;                                   // the forecast has loaded and built already

i32 GatherHere(const uVPAData::SRec& s) {
  if (GatherDone || !PHostOnly() || (s.mission != uVPAData::c.ExtMissionsStartAt + 4 && s.mission != uVPAData::c.ExtMissionsStartAt + 12)) {
    return 0;
  }
  const i16 p = uVPAData::PSearchXY(s.x, s.y);
  return p > 0 ? GatherBuild(s, uVPAData::v.TTurn->data->planet[p]) : 0;
}

Bool MayBuildFighters(i16 owner) {
  return !PHostOnly() || owner < 1 || owner > 11 || uVPAData::c.AllowBuildFighters[owner] != 0;
}

// 1.0.31: fighters the ship makes from its cargo and from what it gathers (was CalcMassMove, together with the torpedoes)
i32 FightersMade(const uVPAData::SRec& s, i32 gath) {
  if (!rt::in(uVPAData::c.Race[s.owner], {{9,11}}) || s.bays <= 0 || s.fuel <= 0) {
    return 0;
  }
  // 1.0.31: the Rebels need no order (planets.nu, THost, PHost); PHost: AllowBuildFighters
  if (!uVPAData::MayBuildFighters(s.owner) || !((s.mission == 9 || uVPAData::c.Race[s.owner] == 10) || uVPAData::FCEq(s.fcode, rt::lit("lfm")) || (PHostOnly() && s.mission == uVPAData::c.ExtMissionsStartAt + 12))) {
    return 0;
  }
  uVPAData::TFullPrice c_;
  uVPAData::GetShipFighterCost(s.owner, c_);
  i32 n = 10000;
  n = c_.Tri > 0 ? std::min<i32>(n, s.T / c_.Tri + gath) : n;
  n = c_.Mol > 0 ? std::min<i32>(n, s.M / c_.Mol + gath) : n;
  n = c_.Supplies > 0 ? std::min<i32>(n, s.Sup / c_.Supplies + gath) : n;
  n = c_.MC > 0 ? std::min<i32>(n, s.credits / c_.MC) : n;
  return c_.Tri + c_.Mol + c_.Supplies < 1 ? 0 : std::max<i32>(n, 0);
}

// torpedoes made from the cargo: mkt, mission 20
i32 TorpsMade(const uVPAData::SRec& s) {
  if (s.launchers <= 0 || s.fuel <= 0 || !(uVPAData::FCEq(s.fcode, rt::lit("mkt")) || s.mission == uVPAData::c.ExtMissionsStartAt)) {
    return 0;
  }
  return std::max<i32>(0, std::min<i32>({(i32)s.T, (i32)s.D, (i32)s.M, (i32)s.credits / std::max<i32>(uVPAData::v.Torps[s.Tl].cost, 1)}));
}

// 1.0.31, PHost: the ship starts a chunnel at the end of its turn (the conditions of the forecast in Building.cpp)
Bool StartsChunnel(i16 id, const uVPAData::SRec& s) {
  if (!uVPAData::c.Chunnel || s.warp != 0 || s.mission == uVPAData::c.ExtMissionsStartAt + 18 || uVPAData::UnderTow(id) != 0 || s.fuel < uVPAData::ChunnelMinFuel() || s.damage >= uVPAData::c.DamageLevelForChunnelFail) {
    return false;
  }
  i16 n, bad;
  rt::val(rt::sv(s.fcode), n, bad);
  if (bad != 0 || n < 1 || n > uVPAData::NUM_SHIPS || n == id) {
    return false;
  }
  const uVPAData::SRec* t = uVPAData::v.TTurn->data->ship[n];
  return t != nullptr && t->when == uVPAData::v.turn && t->warp == 0 && t->fuel > 0 && t->damage < uVPAData::c.DamageLevelForChunnelFail && uVPAData::UnderTow(n) == 0 && uVPAData::ChunnelOwnerOK(s.owner, t->owner) &&
      uVPAData::IsShipFunc3(s, uHullfunc::SPC_Chunneling, uHullfunc::SPC_ChunnelOthers, uHullfunc::SPC_ChunnelSelf) && uVPAData::IsShipFunc3(*t, uHullfunc::SPC_Chunneling, uHullfunc::SPC_ChunnelTarget, -1) &&
      uVPAData::ChunnelDistOK(uVPAData::Distance2Wrap(s.x, s.y, t->x, t->y), &s);
}

Bool NuExtraAlchemy(const uVPAData::fcstr& fc) {
  rt::PStr<3> c_;
  Bool NuExtraAlchemy_r;
  rt::sassign(c_, rt::sv(rt::upcases(rt::sv(fc))));
  NuExtraAlchemy_r = uVPAData::v.Addon.NU && ((rt::cmp(rt::sv(c_), rt::lit("NAD")) == 0 || rt::cmp(rt::sv(c_), rt::lit("NAT")) == 0) || rt::cmp(rt::sv(c_), rt::lit("NAM")) == 0) && uNuGame::NuSetOn(rt::AStr(rt::lit("fcodesextraalchemy")));
  return NuExtraAlchemy_r;
}

// 4.1.78: planets.nu client getFuelEfficiencyMods + turnFuel: the movement fuel of one
// turn (already rounded down) times each percentage, one after the other, rounded up at
// the end; the cloak fuel is not part of it
i32 NuFuelMods(i16 owner, i16 hull, i32 f) {
  double v_;
  i16 p;
  Bool md;
  i32 NuFuelMods_r;
  NuFuelMods_r = f;
  if (!uVPAData::v.Addon.NU) {
    return NuFuelMods_r;
  }
  v_ = (double)f;
  md = uAuxF::No;
  if (owner == uVPAData::v.player && uVPAData::NuAdvOn(88)) {
    v_ = v_ * 70.0;
    v_ = v_ / 100.0;
    md = uAuxF::Yes;
  }
  if (uNuGame::NuHullOf(hull) == 18) {
    p = uNuGame::NuSetInt(rt::AStr(rt::lit("supertransportfuelmod")));
    if (p > 0) {
      v_ = v_ * (double)p;
      v_ = v_ / 100.0;
      md = uAuxF::Yes;
    }
  }
  if (md) {
    NuFuelMods_r = uVPAData::Ceil((float)v_);
  }
  return NuFuelMods_r;
}

struct CalcMove_F {
  uVPAData::SRec& sh;
  uVPAData::SRec* tow_sh;
  Bool limit_fuel;
  i32 _fuel;
  i32 _mass;
  i32 _pmass;
  i32 _mass_save;
  i16 _dist;
  i16 _travel;
  i16 i;
  i16 _hypfuel;
  i32 _hypdist;
  uVPAData::SRec* h1;
  float _sdist;
  i32 dist_squared;
  i16 dx;
  i16 dy;
  Bool gr0;
  Bool rw0;
  i32 _cloakm;
  // 4.1.76: planets.nu client model: cloak fuel still in the moving mass
  // This function corrects ship mass prediction due to
  // alchemy, rafinery, torpedo and fighter building,
  // Borg Self repair and supplies repairing damage
  // Mines laying should be here too
  void CorrectShipMass(uVPAData::SRec* p, i32& _mass) {
    i32 mkt;
    i32 k;
    i16 _damage;
    if (uBuilding::v.SimRun) {
      return;
    }
    // 4.1.50: the simulation's RunHost did all this before the move
    {
      auto& w22 = (*rt::nn(p));
      // Ship cannot Alchemy and Rafinery at once
      // FIXME: in PHost 4, it can
      if (uVPAData::NuExtraAlchemy(w22.fcode) && uVPAData::IsShipFunc((*rt::nn(p)), uVPAData::hfAlchemy)) {
        // 4.1.78: 6 supplies -> 1+1
        _mass = (i64)_mass - w22.Sup / 6 * 4;
      } else if (uVPAData::v.Addon.NU && uVPAData::IsShipFunc((*rt::nn(p)), uVPAData::hfAlchemy)) {
        // 4.1.79: 9 supplies -> 3 minerals, NAL in any case
        if (rt::cmp(rt::sv(rt::upcases(rt::sv(w22.fcode))), rt::lit("NAL")) != 0) {
          _mass = (i64)_mass - w22.Sup / 9 * 6;
        }
      } else if (uVPAData::IsShipFunc((*rt::nn(p)), uVPAData::hfAlchemy) && !uVPAData::FCEq(w22.fcode, rt::lit("NAL"))) {
        _mass = (i64)_mass - w22.Sup + w22.Sup / 3 + w22.Sup % 3;
      }
      if (uVPAData::IsShipFunc((*rt::nn(p)), uVPAData::hfRefinery) && !uVPAData::FCEq(w22.fcode, rt::lit("NAL")) && !(uVPAData::v.Addon.NU && rt::cmp(rt::sv(rt::upcases(rt::sv(w22.fcode))), rt::lit("NAL")) == 0)) {
        // 4.1.79
        _mass = (i64)_mass - uAuxF::Min(w22.Sup, uAuxF::Min(w22.M + w22.D + w22.T, uVPAData::v.Hulls[w22.hull].fuel - w22.fuel));
      }
      // -2 + 1
      // Advanced Rafinery does not change ship mass
      // minefield laying/sweep/scoop - all done in ShowMineSim
      if (((rt::in(w22.mission, {{3,3}, {uVPAData::c.ExtMissionsStartAt + 1,uVPAData::c.ExtMissionsStartAt + 1}, {uVPAData::c.ExtMissionsStartAt + 16,uVPAData::c.ExtMissionsStartAt + 16}}) || (uVPAData::c.Race[w22.owner] == 7 && rt::in(w22.mission, {{9,9}, {uVPAData::c.ExtMissionsStartAt + 2,uVPAData::c.ExtMissionsStartAt + 2}, {uVPAData::c.ExtMissionsStartAt + 11,uVPAData::c.ExtMissionsStartAt + 11}, {uVPAData::c.ExtMissionsStartAt + 17,uVPAData::c.ExtMissionsStartAt + 17}}))) && w22.launchers > 0 && w22.fuel > 0 && w22.TFnum > 0) || (((w22.mission == 2 && uVPAData::FCEq(rt::nn(p)->fcode, rt::lit("msc"))) || w22.mission == uVPAData::c.ExtMissionsStartAt + 3) && w22.launchers > 0 && w22.fuel > 0 && w22.weapons > 0)) {
        k = uBuilding::ShowMinesim(rt::nn(p)->ship_id);
        _mass += k;
      }
      // Borg self repair - fixed Quapla
      _damage = w22.damage;
      if (uVPAData::c.Race[w22.owner] == 6 && w22.mission == 9 && _damage > 0 && w22.fuel > 0) {
        _damage = _damage - uAuxF::Min(_damage, 10);
      }
      // fighter and torpedo building; 1.0.31: what missions 24 and 32 load from the planet weighs too
      const i32 gath = GatherHere(w22);
      uVPAData::TFullPrice fc;
      uVPAData::GetShipFighterCost(w22.owner, fc);
      const i32 kt = fc.Tri + fc.Mol + fc.Supplies;
      _mass += w22.mission == uVPAData::c.ExtMissionsStartAt + 12 ? gath * kt : gath;
      _mass -= FightersMade(w22, w22.mission == uVPAData::c.ExtMissionsStartAt + 12 ? gath : 0) * (kt - 1);
      _mass -= TorpsMade(w22) * 2;
      // using supplies for ship repair
      if (_damage > 0 && w22.Sup > 0) {
        mkt = uAuxF::Min(_damage, w22.Sup / 5);
        _mass = _mass - (i64)mkt * 5;
      }
    }
  }
  void CalcMoveTim() {
    i32 tdist;
    tdist = uVPAData::TimDist(sh.wx, sh.wy);
    {
      if (tdist <= _travel) {
        _fuel = rt::idiv((i64)(i32)_fuel * tdist * _mass, (i32)_travel * 10000);
        if (_fuel > sh.fuel && sh.fuel > 0) {
          _fuel = uAuxF::Max(sh.fuel, uVPAData::Ceil((float)rt::fdiv((double)(rt::trunc_((double)_sdist + 0.44) * _fuel), (double)_travel)));
        }
      } else {
        _fuel = (i64)(i32)_fuel * _mass / 10000;
      }
      if (limit_fuel && _fuel > sh.fuel) {
        if (sh.fuel > 0) {
          _travel = rt::round_(rt::fdiv((double)((i32)_travel * sh.fuel), (double)_fuel));
          sh.fuel = 0;
        } else {
          _travel = 0;
        }
        _fuel = 0;
      }
      if (_sdist > (float)_travel) {
        if (rt::abs32(sh.wx) > rt::abs32(sh.wy)) {
          dx = rt::trunc_((double)(rt::fdiv((float)((i32)_travel * rt::abs32(sh.wx)), _sdist) + 0.5f));
          dy = rt::trunc_(rt::fdiv((double)((i32)dx * rt::abs32(sh.wy)), (double)rt::abs32(sh.wx)) + 0.5);
        } else {
          dy = rt::trunc_((double)(rt::fdiv((float)((i32)_travel * rt::abs32(sh.wy)), _sdist) + 0.5f));
          dx = rt::trunc_(rt::fdiv((double)((i32)dy * rt::abs32(sh.wx)), (double)rt::abs32(sh.wy)) + 0.5);
        }
        if (sh.wx < 0) {
          dx = -dx;
        }
        if (sh.wy < 0) {
          dy = -dy;
        }
      } else {
        dx = sh.wx;
        dy = sh.wy;
      }
      _sdist = (float)rt::sqrt_((double)((i64)((i32)dx * dx) + (i32)dy * dy));
      // for Cobol
      _dist = rt::trunc_((double)_sdist);
    }
  }
  // Compute movement for one turn.
  // Nu uses the same model as PHOST - I aussumed - Quapla - max Movement NU up to 81.5LY not 81.9LY
  // Input:  _fuel    EngineFuelConsumption, i.e. 8100 for TWD at Warp 9
  // _mass    ship mass, corrected
  // _pmass   ship mass, not corrected
  // _travel  warp^2 * gravfactor
  // Output: _fuel    fuel usage
  // dx,dy    relative movement
  // _dist    position
  // 4.1.73: PHost rounds a partial move away from zero and keeps the sign (-10.3 -> -11);
  // Ceil gave -10 for ships flying west or south.  Derived from PCC2ng
  // (C) Stefan Reuther & contributors, game/map/shippredictor.cpp computeMovementStep.
  i32 RoundAway(double v_) {
    i32 RoundAway_r;
    if (v_ >= 0.0) {
      RoundAway_r = uVPAData::Ceil((float)v_);
    } else {
      RoundAway_r = -(i64)uVPAData::Ceil((float)(-v_));
    }
    return RoundAway_r;
  }
  void CalcMovePHOST() {
    float _rate;
    float _distf;
    float _move;
    {
      if (_sdist > (float)_travel) {
        _move = (float)_travel;
      } else {
        _move = _sdist;
      }
      _rate = (float)rt::fdiv((double)_fuel, (double)((i64)(i32)_travel * 100000));
      if (uVPAData::c.AccurateFuelModel) {
        _fuel = rt::round_((1.0 - rt::exp_((double)(-(_rate * _move)))) * (double)_pmass);
      } else if (uVPAData::v.Addon.NU) {
        // 4.1.75: planets.nu turnFuel, exact in integers
        _fuel = uVPAData::NuFuelMods(sh.owner, sh.hull, rt::idiv((i64)_fuel * _mass * rt::trunc_((double)_move), (i64)_travel * 10000));
        // 1.0.22: Campaign: 20 % less in the own mine field, only when the whole way lies in one
        if (sh.owner == uVPAData::v.player && _sdist > 0.0f && uNuRules::Adv(78) && uNuRules::InOwnField(sh.owner, sh.x, sh.y, sh.x + rt::round_((double)(_move * (float)sh.wx / _sdist)), sh.y + rt::round_((double)(_move * (float)sh.wy / _sdist)))) {
          _fuel = uVPAData::Ceil((float)_fuel * 0.8f);
        }
      } else {
        _fuel = rt::trunc_((double)(_rate * 10.0f * (float)_mass * (float)rt::trunc_((double)_move)));
      }
      if (limit_fuel && _fuel > sh.fuel) {
        if (sh.fuel < 1) {
          _move = 0.0f;
        } else if (uVPAData::c.AccurateFuelModel) {
          _move = (float)rt::fdiv(rt::ln_(rt::fdiv((double)_pmass, (double)((i64)_pmass - sh.fuel))), (double)_rate);
        } else if (uVPAData::v.Addon.NU) {
          _move = (float)(rt::fdiv((double)sh.fuel, (double)_fuel) * (double)_move);
        } else {
          _distf = (float)_mass * _rate * 10.0f;
          _dist = rt::trunc_((double)rt::fdiv((float)sh.fuel, _distf));
          while (rt::trunc_((double)(_distf * (float)_dist)) <= sh.fuel) {
            ++_dist;
          }
          _move = (float)((double)_dist - 1e-06);
        }
        _fuel = uAuxF::Max(sh.fuel, 0);
      }
      if (_move == _sdist) {
        dx = sh.wx;
        dy = sh.wy;
      } else if (uVPAData::v.Addon.NU) {
        // 1.0.34: the long axis is rounded first, the short one follows from it (as HostMove; flights of three games)
        const double ax = rt::abs32(sh.wx), ay = rt::abs32(sh.wy), ma = std::floor((double)_move * std::max(ax, ay) / (double)_sdist + 0.5);
        const double mi = std::floor(ma * std::min(ax, ay) / std::max(ax, ay) + 0.5);
        dx = (i16)(ax >= ay ? ma : mi) * uAuxF::Sign(sh.wx);
        dy = (i16)(ax >= ay ? mi : ma) * uAuxF::Sign(sh.wy);
      } else {
        if (sh.wx == 0) {
          dx = 0;
        } else {
          dx = RoundAway((double)rt::fdiv((float)sh.wx * _move, _sdist));
        }
        // 4.1.73
        if (sh.wy == 0) {
          dy = 0;
        } else {
          dy = RoundAway((double)rt::fdiv((float)sh.wy * _move, _sdist));
        }
      }
      _dist = rt::trunc_((double)_move);
      // was: for Cobol. probably no longer used -sr
      _sdist = (float)rt::trunc_((double)_move);
    }
  }
  void run() {
    // CalcMove
    _cloakm = 0;
    // 4.1.76
    {
      if (uVPAData::IsShipFunc3(sh, uHullfunc::SPC_Cloak, uHullfunc::SPC_HardenedCloak, -1) && uVPAData::ShipIsCloaking(sh.owner, sh.mission) && !uHullfunc::ShipOrHullDoes(sh.ship_id, 15, -1, -1)) {
        _fuel = uAuxF::Max((i64)uVPAData::v.Hulls[sh.hull].mass * uVPAData::PlCfg(uVPAData::c.pCloakFuelBurn, uVPAData::c.CloakFuelBurn, sh.owner) / 100, uVPAData::PlCfg(uVPAData::c.pCloakFuelBurn, uVPAData::c.CloakFuelBurn, sh.owner));
        // 4.1.73: per player
        if (sh.fuel > _fuel || !limit_fuel) {
          sh.fuel -= _fuel;
          // assuming that Cl.F.B. works before movement
          uVPAData::v.CloakBurnSum += _fuel;
          // 4.1.75
          sh.mass -= uAuxF::Max(uAuxF::Min(_fuel, sh.fuel), 0);
          // 4.1.76: planets.nu client (fuel.js getFuelUsage): the movement fuel of the turn is
          // computed with the mass before the cloak fuel, then mass -= move + cloak fuel.
          // Host order (NuCloakFuelModel=Host): cloak fuel first, as THost/PHost.
          if (uVPAData::v.Addon.NU && !uVPAData::c.NuCloakFuelHost) {
            _cloakm = uAuxF::Max(uAuxF::Min(_fuel, sh.fuel), 0);
          }
        } else {
          sh.mission = 0;
        }
      }
      // No Movement at Warp=0, no Waypoints or Misssion = Training
      if ((sh.warp < 1 || (sh.wx | sh.wy) == 0) || sh.mission == uVPAData::c.ExtMissionsStartAt + 18) {
        return;
      }
      dist_squared = uVPAData::Distance2(0, 0, sh.wx, sh.wy);
      _sdist = (float)rt::sqrt_((double)dist_squared);
      _hypdist = 0;
      _hypfuel = 0;
      if (uVPAData::v.Addon.Unity && uVPAData::FCEq(sh.fcode, rt::lit("AHP")) && sh.fuel >= 60) {
        _hypdist = 700;
        _hypfuel = 60;
      }
      if (uVPAData::FCEq(sh.fcode, rt::lit("HYP")) && sh.fuel >= 50) {
        _hypdist = 350;
        _hypfuel = 50;
      }
      if (uVPAData::c.HyperDrive && uVPAData::IsShipFunc(sh, uVPAData::hfHyperDrive) && _hypdist > 0) {
        // in PHost, a 340 ly jump is exact; in THost it isn't.
        if (uVPAData::c.PHOST || uVPAData::v.Addon.NU) {
          i = 0;
        } else {
          i = 1;
        }
        if ((i64)dist_squared - i >= (i32)((i64)_hypdist - 10) * ((i64)_hypdist - 10) && (i64)dist_squared + i <= (i32)((i64)_hypdist + 10) * ((i64)_hypdist + 10)) {
          dx = sh.wx;
          dy = sh.wy;
        } else {
          dx = rt::trunc_((double)(rt::fdiv((float)_hypdist, _sdist) * (float)rt::abs32(sh.wx)) + 0.4999999) * uAuxF::Sign(sh.wx);
          dy = rt::trunc_((double)(rt::fdiv((float)_hypdist, _sdist) * (float)rt::abs32(sh.wy)) + 0.4999999) * uAuxF::Sign(sh.wy);
        }
        sh.x += dx;
        sh.wx -= dx;
        sh.y += dy;
        sh.wy -= dy;
        // wx:=0; wy:=0; warp:=0;
        rt::cassign(sh.fcode, uVPAData::HypDone());
        sh.fuel -= _hypfuel;
        if (uVPAData::c.HYPGravity) {
          if (!(uVPAData::c.PHOST || uVPAData::v.Addon.NU)) {
            gr0 = uVPAData::c.Gravity;
            i = uVPAData::c.GravityRange;
            rw0 = uVPAData::c.RoundWells;
            uVPAData::c.Gravity = uAuxF::Yes;
            uVPAData::c.GravityRange = 2;
            uVPAData::c.RoundWells = uAuxF::No;
          }
          uVPAData::Location(sh.x, sh.y);
          sh.x = uVPAData::v.LocationX;
          sh.y = uVPAData::v.LocationY;
          if (!(uVPAData::c.PHOST || uVPAData::v.Addon.NU)) {
            uVPAData::c.Gravity = gr0;
            uVPAData::c.GravityRange = i;
            uVPAData::c.RoundWells = rw0;
          }
        }
        return;
      }
      _dist = rt::trunc_((double)_sdist);
      _travel = sh.warp * sh.warp;
      if (uVPAData::IsShipFunc(sh, uVPAData::hfGravitonic)) {
        _travel = _travel * 2;
      }
      if (((sh.El < 1 || sh.El > 9) || sh.warp < 1) || sh.warp > 9) {
        _fuel = 0;
      } else {
        _fuel = uVPAData::v.Engines[sh.El].burn[sh.warp];
      }
      _pmass = (i64)sh.mass + _cloakm;
      // 4.1.76: was mass; _cloakm = 0 except planets.nu client model
      CorrectShipMass(&sh, _pmass);
      _mass_save = _pmass;
      _mass = uAuxF::Max(_pmass / 10, 1);
      if (!uVPAData::c.AccurateFuelModel && uVPAData::c.PHOST && !uVPAData::v.Addon.NU) {
        _mass = uAuxF::Max(uVPAData::ERND((float)_pmass / 10.0f), 1);
      }
      // 4.1.75: planets.nu floor(mass/10), as its client
      i = uAuxF::IIF(sh.mission == 7, sh.tow_ship, 0);
      if (i > 0) {
        // tow
        // what about self-towing?
        // h1:=TTurn^.data^.ship[i];
        h1 = tow_sh;
        if (h1 != nullptr && rt::nn(h1)->mass != -1 && rt::nn(h1)->hull != -1) {
          _pmass = rt::nn(h1)->mass;
          // Ship cannot Alchemy and Rafinery at once
          CorrectShipMass(h1, _pmass);
          if (sh.TSh == i) {
            _pmass += sh.TN + sh.TT + sh.TD + sh.TM + sh.TC + sh.TS;
          }
          if (uVPAData::c.PHOST || uVPAData::v.Addon.NU) {
            // HOST rounds both masses to multiple of 10, PHost rounds just the sum
            _pmass += _mass_save;
            _mass = 0;
          }
          _mass += uAuxF::Max(_pmass / 10, 1);
          if (!uVPAData::c.AccurateFuelModel && uVPAData::c.PHOST && !uVPAData::v.Addon.NU) {
            _mass = uAuxF::Max(uVPAData::ERND((float)_pmass / 10.0f), 1);
          }
        }
      }
      if (uVPAData::c.PHOST || uVPAData::v.Addon.NU) {
        CalcMovePHOST();
      } else {
        CalcMoveTim();
      }
      sh.x += dx;
      sh.wx -= dx;
      sh.y += dy;
      sh.wy -= dy;
      sh.mass -= uAuxF::Max(uAuxF::Min(_fuel, sh.fuel), 0);
      sh.fuel -= _fuel;
      if (sh.fuel >= 0) {
        // don't add fuel in Cobol runs out of fuel - to show BURN, not MAKE
        if (sh.mission != 8) {
          // 1.0.42, planets.nu: none for a move that ends in a nebula (help.planets.nu/nebulas)
          if (uVPAData::IsShipFunc(sh, uVPAData::hfRamScoop) && !(uVPAData::v.Addon.NU && uNuGame::NuNebulaIntensity(sh.x, sh.y) > 0)) {
            sh.fuel = uAuxF::Min(rt::round_((double)((float)sh.fuel + _sdist * (float)uVPAData::c.RamScoop)), uVPAData::v.Hulls[sh.hull].fuel);
          }
        }
      }
      if (sh.warp > 1) {
        uVPAData::Location(sh.x, sh.y);
        sh.x = uVPAData::v.LocationX;
        sh.y = uVPAData::v.LocationY;
      }
    }
  }
};
void CalcMove(uVPAData::SRec& sh, uVPAData::SRec* tow_sh, Bool limit_fuel) {
  if (InterdictStands(sh)) {
    return;
  }
  CalcMove_F f_{sh, tow_sh, limit_fuel};
  f_.run();
}

// CalcMove
void CalcMovement(uVPAData::SRec* h, uVPAData::SRec* tow_h, i16& burn, i16& time) {
  uVPAData::SRec sh;
  {
    auto& w23 = (*rt::nn(h));
    if (((((w23.hull == -1 || w23.mission == -1) || w23.fuel == -1) || w23.mass == -1) || w23.warp == -1) || w23.El == -1) {
      burn = 20000;
      time = 20000;
      return;
    }
  }
  if (InterdictStands(*h)) {
    burn = 0;
    time = 0;
    return;
  }
  sh = (*rt::nn(h));
  time = 0;
  uVPAData::v.CloakBurnSum = 0;
  // 4.1.75
  do {
    // CalcMove must be called at least once for cloaking without moving
    if (time >= 100) {
      burn = 20000;
      time = 20000;
      break;
    }
    // if (not NoFuelMove) and (sh.fuel=0) then Break;
    uVPAData::CalcMove(sh, tow_h, uAuxF::No);
    ++time;
  } while (!(sh.warp == 0 || (sh.wx | sh.wy) == 0));
  burn = rt::nn(h)->fuel - sh.fuel;
}

// function CloakFuel (h:sptr) : int;
// begin
// CloakFuel:=0;
// with h^ do
// if (IsShipFunc(h^,hfCloak)) and
// ((mission in [10,ExtMissionsStartAt+10]) or ((Race[owner]=3) and (mission in [9,ExtMissionsStartAt+9]))) then
// CloakFuel:=Max(Hulls[hull].mass*CloakFuelBurn div 100,CloakFuelBurn);
// end;
// function CalcFuel (h:sptr) : long;
// var   mm,i2,n         : int;
// ef,r            : long;
// n1              : int;
// h1              : sptr;
// nd,dd,kf        : single;
// begin
// r:=0; n:=0;
// with h^ do
// begin
// if (warp=-1) or (mission=-1) then r:=-1 else
// if (warp>0) and (wx or wy<>0) then
// begin
// dd:=wx; nd:=wy;
// dd:=Sqrt(dd*dd+nd*nd);            [ XREF to LockDistTarget ]
// mm:=mass;
// n1:=IIF(mission=7,tow_ship,0);
// if n1>0 then               [ tow ]
// begin
// h1:=TTurn^.data^.ship[n1];
// if (h1<>nil) and (h1^.mass<>-1) then inc(mm,h1^.mass);
// if TSh=n1 then inc(mm,TN+TT+TD+TM+TC+TS);
// end;
// i2:=warp*warp;
// if IsShipFunc(h^,hfGravitonic) then i2:=i2*2;
// if (El<1) or (El>9) or (warp<1) or (warp>9) then ef:=0 {4.0a6}
// else ef:=Engines[El].burn[warp];
// kf:=ef/100000;
// n:=Ceil(dd/i2);
// dec(n);
// if n>0 then inc(r,Trunc(long(mm)*(1-Exp(n*Ln(1-kf)))));
// nd:=dd-i2*n;
// inc( r , Trunc(nd*((long(mm)-MinL(r,fuel)) div 10)*(ef/i2)/10000) );
// end;
// inc(n);
// inc(r,long(CloakFuel(h))*n);
// end;
// CalcFuel:=r;
// end;
// function ETA (h:sptr) : int;
// var   i2      : int;
// dd      : long;
// begin
// ETA:=0;
// with h^ do
// begin
// if (warp=0) or (wx or wy=0) then Exit;
// i2:=warp*warp;                    [ XREF to LockDistTarget ]
// if IsShipFunc(h^,hfGravitonic) then i2:=i2*2;
// dd:=Distance2(0,0,wx,wy);
// if dd<(i2+1)*(i2+1) then ETA:=1 else ETA:=Ceil(Sqrt(dd)/i2);     [ XREF to Report ]
// end;
// end;
void SetShipMass(uVPAData::SRec& h) {
  h.mass = (i64)(uVPAData::v.Hulls[h.hull].mass + h.weapons * uVPAData::v.Beams[h.Wl].mass) + h.launchers * uVPAData::v.Torps[h.Tl].mass + h.fuel + h.T + h.D + h.M + h.Sup + h.colonists + h.TFnum;
  h.mass1 = h.mass;
  h.mass2 = h.mass;
}

void RandomFCode(uVPAData::fcstr& s) {
  i16 n;
  n = 0;
  do {
    // 4.1.73: never a special code (FCODES.TXT, XTRFCODE.TXT), as PCC2ng
    s[1] = uVPAData::c.FCChar[rt::random32(36)];
    s[2] = uVPAData::c.FCChar[36 + rt::random32(26)];
    s[3] = uVPAData::c.FCChar[rt::random32(62)];
    ++n;
  } while (!(uPHDiplo::FCAllowedRandom(s) || n > 200));
}

// 4.1.27: ion storm drag of a position (4.1.71: planets.nu only, THost and
// PHost in IonDragHost).  planets.nu cloudy storms add up
// (weighted by the distance from the centre), otherwise the strongest storm
// counts; it drags from 150 MeV on, see uNuRules::MayDrag (1.0.25).  The direction is
// that of the storm whose centre is nearest (cloudy) or the strongest one.
// prob: chance in % that a ship aimed against the drag ends in the gravity
// well of its target, the heading of the storm changing by up to 10 degrees.
// 4.1.71: ion storm rules for THost and PHost.
// Speed rules of Host 3.22.003 and later, the same in PHost - derived from PCC2,
// Stefan Reuther's ion storm description (ion.html), (c) Stefan Reuther; PHost:
// phost4doc formulas.html.  Taken from VPA-Linux 9a1fab3 (IonFcGetWarps),
// (c) 2026 Pablo Romano Gomez, MPL 2.0:
// more than 250 MeV: warp 8, else radius below 200: warp 6,
// else warp 2 (20%), 3 (48%) or 4 (32%) at random.
// Returns the likely warp, w1..w2 the possible ones.  planets.nu: its own warp.
i16 IonWarpRange(uVPAData::IRec* ion, i16& w1, i16& w2) {
  i16 IonWarpRange_r;
  if (uVPAData::v.Addon.NU) {
    w1 = rt::nn(ion)->warp;
    w2 = w1;
  } else if (rt::nn(ion)->voltage > 250) {
    w1 = 8;
    w2 = 8;
  } else if (rt::nn(ion)->radius < 200) {
    w1 = 6;
    w2 = 6;
  } else {
    w1 = 2;
    w2 = 4;
  }
  if (w1 == w2) {
    IonWarpRange_r = w1;
  } else {
    IonWarpRange_r = 3;
  }
  return IonWarpRange_r;
}

// 4.1.71: chance in % that the storm moves at warp w next turn
i16 IonWarpChance(uVPAData::IRec* ion, i16 w) {
  i16 w1;
  i16 w2;
  i16 IonWarpChance_r;
  uVPAData::IonWarpRange(ion, w1, w2);
  if (w < w1 || w > w2) {
    IonWarpChance_r = 0;
  } else if (w1 == w2) {
    IonWarpChance_r = 100;
  } else if (w == 2) {
    IonWarpChance_r = 20;
  } else if (w == 3) {
    IonWarpChance_r = 48;
  } else {
    IonWarpChance_r = 32;
  }
  return IonWarpChance_r;
}

// 4.1.71: likely centre after 1 or 2 moves (likely warp, heading unchanged)
void IonNextPos(uVPAData::IRec* ion, i16 moves, i16& px, i16& py) {
  i16 w;
  i16 w1;
  i16 w2;
  double d;
  w = uVPAData::IonWarpRange(ion, w1, w2);
  d = (double)(1.0f * (float)w * (float)w * (float)moves);
  px = rt::nn(ion)->x + rt::round_(rt::sin_((double)rt::nn(ion)->heading * 3.141592653589793 / 180.0) * d);
  py = rt::nn(ion)->y + rt::round_(rt::cos_((double)rt::nn(ion)->heading * 3.141592653589793 / 180.0) * d);
}

// 4.1.71: does the storm drag ships next turn (THost/PHost)?  The same test for
// the Alt-I distance mode, S-Drag, the map and the simulation.
// HOST: storms of 150 MeV or more (class 4 and 5, ion.html); a growing storm
// from 140 MeV on only may drag (the order of growth and
// ship effects is not documented for HOST).
// PHost: more than 150 MeV, and the voltage changes before the effects
// (MoveIonStorms before IonStormEffects, pcontrol.html): growing storms gain
// 2*Random(6) (0..10), weakening ones lose 4..14 MeV (formulas.html).  Counted
// when it is more likely than not: growing from 145, weakening from 159 MeV.
Bool IonDrags(uVPAData::IRec* ion) {
  i16 v_;
  Bool IonDrags_r;
  v_ = rt::nn(ion)->voltage;
  if (uVPAData::c.PHOST) {
    if (rt::nn(ion)->grow) {
      IonDrags_r = v_ >= 145;
    } else {
      IonDrags_r = v_ >= 159;
    }
  } else {
    IonDrags_r = v_ >= 150;                               // 1.0.25: a growing storm below that only may drag (uNuRules::MayDrag)
  }
  return IonDrags_r;
}

// 4.1.71: THost/PHost part of IonDragAt.  The storm moves at its likely warp
// (IonWarpRange); prob counts all possible warps (with their chance) and
// headings (+-10 degrees).
Bool IonDragHost(i16 sx, i16 sy, i16 moves, uVPAData::TIonDrag& d) {
  i16 i;
  i16 best;
  i16 c_;
  i16 w;
  i16 w1;
  i16 w2;
  i16 wl;
  i16 px;
  i16 py;
  i32 dd;
  double g;
  double dr;
  double ex;
  double ey;
  double sum;
  Bool drag;
  Bool res;
  Bool IonDragHost_r;
  IonDragHost_r = uAuxF::No;
  res = uAuxF::No;
  best = 0;
  {
    auto& w24 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    for (rt::Up f45(i, 1, 50); f45.go; f45.next()) {
      if (w24.ion[i] != nullptr) {
        uVPAData::IonNextPos(w24.ion[i], moves, px, py);
        dd = rt::sqr64((i32)px - sx) + rt::sqr64((i32)py - sy);
        if (dd > (i32)rt::nn(w24.ion[i])->radius * rt::nn(w24.ion[i])->radius) {
          continue;
        }
        drag = uVPAData::IonDrags(w24.ion[i]);
        if ((best == 0 || (drag && !res)) || (drag == res && rt::nn(w24.ion[i])->voltage > rt::nn(w24.ion[best])->voltage)) {
          best = i;
          res = drag;
        }
      }
    }
  }
  if (best == 0) {
    return IonDragHost_r;
  }
  IonDragHost_r = res;
  d.ion = best;
  {
    auto& w25 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ion[best]));
    d.volt = w25.voltage;
    if (res && d.volt < 150) {
      d.volt = 150;
    }
    // growing: dragging next turn
    wl = uVPAData::IonWarpRange(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ion[best], w1, w2);
    dr = (double)(0.75f * (float)wl * (float)wl);
    d.dist = rt::round_(dr);
    d.dx = rt::round_(rt::sin_((double)w25.heading * 3.141592653589793 / 180.0) * dr);
    d.dy = rt::round_(rt::cos_((double)w25.heading * 3.141592653589793 / 180.0) * dr);
    if (uVPAData::c.Gravity) {
      g = (double)((float)uVPAData::c.GravityRange + 0.5f);
    } else {
      g = 0.5;
    }
    sum = 0.0;
    for (rt::Up f46(w, w1, w2); f46.go; f46.next()) {
      for (rt::Up f47(c_, -10, 10); f47.go; f47.next()) {
        ex = rt::sin_((double)(w25.heading + c_) * 3.141592653589793 / 180.0) * 0.75 * (double)w * (double)w - (double)d.dx;
        ey = rt::cos_((double)(w25.heading + c_) * 3.141592653589793 / 180.0) * 0.75 * (double)w * (double)w - (double)d.dy;
        if (rt::sqrt_(ex * ex + ey * ey) <= g) {
          sum = sum + (double)uVPAData::IonWarpChance(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ion[best], w);
        }
      }
    }
    d.prob = rt::round_(sum / 21.0);
  }
  return IonDragHost_r;
}

Bool IonDragAt(i16 sx, i16 sy, i16 moves, uVPAData::TIonDrag& d) {
  i16 i;
  i16 v_;
  i16 best;
  i16 c_;
  i16 n;
  i32 px;
  i32 py;
  i32 dd;
  i32 bd;
  double g;
  Bool IonDragAt_r;
  rt::fill(&d, (int)sizeof(uVPAData::TIonDrag), (int)0);
  IonDragAt_r = uAuxF::No;
  best = 0;
  bd = 0;
  if (uVPAData::v.TTurn == nullptr || rt::nn(uVPAData::v.TTurn)->data == nullptr) {
    return IonDragAt_r;
  }
  if (!uVPAData::v.Addon.NU) {
    IonDragAt_r = uVPAData::IonDragHost(sx, sy, moves, d);
    return IonDragAt_r;
  }
  // 4.1.71: THost/PHost
  {
    auto& w26 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    for (rt::Up f48(i, 1, 50); f48.go; f48.next()) {
      if (w26.ion[i] != nullptr) {
        {
          auto& w27 = (*rt::nn(w26.ion[i]));
          px = w27.x + rt::round_(rt::sin_((double)w27.heading * 3.141592653589793 / 180.0) * (double)(i32)w27.warp * (double)w27.warp * (double)moves);
          py = w27.y + rt::round_(rt::cos_((double)w27.heading * 3.141592653589793 / 180.0) * (double)(i32)w27.warp * (double)w27.warp * (double)moves);
          dd = rt::sqr64((i64)px - sx) + rt::sqr64((i64)py - sy);
          if (dd > (i32)w27.radius * w27.radius) {
            continue;
          }
          if (uVPAData::v.Addon.NU && uVPAData::v.Addon.NUION) {
            if (w27.radius > 0) {
              v_ = rt::round_((1.0 - rt::fdiv(rt::sqrt_((double)dd), (double)w27.radius)) * (double)w27.voltage);
            } else {
              v_ = w27.voltage;
            }
            d.volt += v_;
            if (best == 0 || dd < bd) {
              best = i;
              bd = dd;
            }
          } else {
            v_ = w27.voltage;
            if (v_ > d.volt) {
              d.volt = v_;
              best = i;
            }
          }
        }
      }
    }
  }
  if (best == 0) {
    return IonDragAt_r;
  }
  d.ion = best;
  {
    auto& w28 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ion[best]));
    d.dist = rt::round_((double)((float)((i32)w28.warp * w28.warp) * 0.75f));
    d.dx = rt::round_(rt::sin_((double)w28.heading * 3.141592653589793 / 180.0) * (double)d.dist);
    d.dy = rt::round_(rt::cos_((double)w28.heading * 3.141592653589793 / 180.0) * (double)d.dist);
  }
  if (uVPAData::c.Gravity) {
    g = (double)((float)uVPAData::c.GravityRange + 0.5f);
  } else {
    g = 0.5;
  }
  n = 0;
  for (rt::Up f49(c_, -10, 10); f49.go; f49.next()) {
    if (rt::fabs_(rt::sin_((double)c_ * 3.141592653589793 / 180.0) * (double)d.dist) <= g) {
      ++n;
    }
  }
  d.prob = rt::round_((double)(n * 100) / 21.0);
  IonDragAt_r = d.volt >= 150;
  return IonDragAt_r;
}

// GodPlanets V1.0.2, planets.nu: an ion storm of any strength uncovers cloaked ships.  The
// storms move first, then the ships: next turn counts where the ship stands now, the turn
// after where it arrives (storms two moves on).  Not with an advanced cloak or an ion shield.
i16 IonDecloak(i16 n, uVPAData::TIonDrag& d) {
  rt::fill(&d, (int)sizeof(uVPAData::TIonDrag), (int)0);
  if (!uVPAData::v.Addon.NU || uVPAData::v.TTurn == nullptr || uVPAData::v.TTurn->data == nullptr || uVPAData::v.TTurn->data->ship[n] == nullptr) {
    return 0;
  }
  uVPAData::SRec sh = *uVPAData::v.TTurn->data->ship[n];
  if (!uVPAData::ShipIsCloaking(sh.owner, sh.mission) || !uVPAData::IsShipFunc3(sh, uHullfunc::SPC_Cloak, uHullfunc::SPC_HardenedCloak, -1)
      || uHullfunc::ShipOrHullDoes(n, uHullfunc::SPC_AdvancedCloak, uHullfunc::SPC_IonShield, -1)) {
    return 0;
  }
  uVPAData::IonDragAt(sh.x, sh.y, 1, d);
  if (d.ion > 0) {
    return 1;
  }
  if (sh.warp > 0 && (sh.wx != 0 || sh.wy != 0) && rt::abs32(sh.wx) < 5000 && rt::abs32(sh.wy) < 5000) {
    i16 burn = uVPAData::v.CloakBurnSum;
    uVPAData::CalcMove(sh, nullptr, uAuxF::Yes);
    uVPAData::v.CloakBurnSum = burn;
    uVPAData::IonDragAt(sh.x, sh.y, 2, d);
    if (d.ion > 0) {
      return 2;
    }
  }
  return 0;
}

rt::PStr<255> IonT0(rt::PStr<255> s) {
  rt::PStr<255> IonT0_r;
  while (!rt::empty(s) && s[1] == ' ') {
    rt::del(s, 1, 1);
  }
  while (!rt::empty(s) && s[s.len] == ' ') {
    rt::del(s, s.len, 1);
  }
  rt::sassign(IonT0_r, rt::sv(s));
  return IonT0_r;
}

void IonFixLoad() {
  rt::Text t;
  rt::PStr<255> l;
  i16 p;
  i16 a;
  i16 b;
  i16 c_;
  i16 e;
  i16 code;
  u8 fm;
  if (uVPAData::pc.IonFixT == uVPAData::c.today) {
    return;
  }
  uVPAData::pc.IonFixT = uVPAData::c.today;
  uVPAData::pv.IonFixN = 0;
  if (rt::ioresult() != 0) {
    ;
  }
  fm = rt::filemode;
  rt::filemode = 0;
  rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64ION"), rt::sv(uVPAData::v.plstr), rt::lit(".INI")));
  rt::iochk();
  rt::reset(t);
  rt::filemode = fm;
  if (rt::ioresult() != 0) {
    return;
  }
  while (!rt::eof(t) && uVPAData::pv.IonFixN < uVPAData::IonFixMax) {
    rt::rd(t, l); rt::readln(t);
    if (rt::ioresult() != 0) {
      break;
    }
    p = rt::pos(rt::lit("="), rt::sv(l));
    if (p == 0 || l[1] == ';') {
      continue;
    }
    rt::val(rt::sv(uVPAData::IonT0(rt::copy(rt::sv(l), 1, p - 1))), a, code);
    if (code != 0) {
      continue;
    }
    rt::del(l, 1, p);
    rt::sassign(l, rt::cat(rt::sv(l), rt::lit(",")));
    p = rt::pos(rt::lit(","), rt::sv(l));
    rt::val(rt::sv(uVPAData::IonT0(rt::copy(rt::sv(l), 1, p - 1))), e, code);
    rt::del(l, 1, p);
    if (code != 0 || e != uVPAData::c.today) {
      continue;
    }
    p = rt::pos(rt::lit(","), rt::sv(l));
    rt::val(rt::sv(uVPAData::IonT0(rt::copy(rt::sv(l), 1, p - 1))), b, code);
    rt::del(l, 1, p);
    p = rt::pos(rt::lit(","), rt::sv(l));
    rt::val(rt::sv(uVPAData::IonT0(rt::copy(rt::sv(l), 1, p - 1))), c_, code);
    ++uVPAData::pv.IonFixN;
    uVPAData::pv.IonFixL[uVPAData::pv.IonFixN].sh = a;
    uVPAData::pv.IonFixL[uVPAData::pv.IonFixN].dx = b;
    uVPAData::pv.IonFixL[uVPAData::pv.IonFixN].dy = c_;
  }
  rt::close(t);
  rt::iochk();
}

Bool IonFixed(i16 sh, i16& dx, i16& dy) {
  i16 i;
  Bool IonFixed_r;
  IonFixed_r = uAuxF::No;
  dx = 0;
  dy = 0;
  uVPAData::IonFixLoad();
  for (rt::Up f50(i, 1, uVPAData::pv.IonFixN); f50.go; f50.next()) {
    if (uVPAData::pv.IonFixL[i].sh == sh) {
      dx = uVPAData::pv.IonFixL[i].dx;
      dy = uVPAData::pv.IonFixL[i].dy;
      IonFixed_r = uAuxF::Yes;
      return IonFixed_r;
    }
  }
  return IonFixed_r;
}

void IonFixSet(i16 sh, i16 dx, i16 dy, Bool on) {
  i16 i;
  i16 k;
  rt::Text t;
  if (uVPAData::v.SimActive) {
    return;
  }
  // 4.1.48: not in a simulated turn
  uVPAData::IonFixLoad();
  k = 0;
  for (rt::Up f51(i, 1, uVPAData::pv.IonFixN); f51.go; f51.next()) {
    if (uVPAData::pv.IonFixL[i].sh == sh) {
      k = i;
    }
  }
  if (on) {
    if (k == 0) {
      if (uVPAData::pv.IonFixN >= uVPAData::IonFixMax) {
        return;
      }
      ++uVPAData::pv.IonFixN;
      k = uVPAData::pv.IonFixN;
    }
    uVPAData::pv.IonFixL[k].sh = sh;
    uVPAData::pv.IonFixL[k].dx = dx;
    uVPAData::pv.IonFixL[k].dy = dy;
  } else if (k > 0) {
    uVPAData::pv.IonFixL[k] = uVPAData::pv.IonFixL[uVPAData::pv.IonFixN];
    --uVPAData::pv.IonFixN;
  }
  if (rt::ioresult() != 0) {
    ;
  }
  rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64ION"), rt::sv(uVPAData::v.plstr), rt::lit(".INI")));
  rt::iochk();
  if (uVPAData::pv.IonFixN == 0) {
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
  rt::writeln(t, {rt::fs(rt::lit("; waypoints moved against ion storm drag (VPA64, Alt-I): ship = turn,dx,dy"))});
  rt::iochk();
  for (rt::Up f52(i, 1, uVPAData::pv.IonFixN); f52.go; f52.next()) {
    rt::writeln(t, {rt::fi(uVPAData::pv.IonFixL[i].sh), rt::fs(rt::lit(" = ")), rt::fi(uVPAData::c.today), rt::fs(rt::lit(",")), rt::fi(uVPAData::pv.IonFixL[i].dx), rt::fs(rt::lit(",")), rt::fi(uVPAData::pv.IonFixL[i].dy)});
    rt::iochk();
  }
  rt::close(t);
  rt::iochk();
}

// 4.1.29: planets.nu, Aggregator Class Interdictor.  With the Interdict
// mission (planets.nu 33, here 34) the ship stays put and holds a field of
// radius warp^2 ly.  Ships with a hull mass below the field strength cannot
// move away from it, and no ship can be towed inside it.  The strength is
// (engine warp)^4 / warp^2: transwarp at warp 9 81 kt over 81 ly, at warp 7
// 134 kt over 49 ly.  Foreign ships: their mission and engines are not known -
// a stopped-looking interdictor with a warp set may hold a field, the strength
// then assumed for transwarp (sure = No).
Bool InterdictField(i16 n, i32& range, i32& strength, Bool& sure) {
  uVPAData::SRec* sh;
  i32 e;
  i32 w;
  Bool InterdictField_r;
  InterdictField_r = uAuxF::No;
  range = 0;
  strength = 0;
  sure = uAuxF::No;
  if (!uVPAData::v.Addon.NU) {
    return InterdictField_r;
  }
  if (n < 1 || n > uVPAData::NUM_SHIPS) {
    return InterdictField_r;
  }
  sh = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n];
  if (sh == nullptr) {
    return InterdictField_r;
  }
  if (!uNuGame::NuHullInterdictor(rt::nn(sh)->hull)) {
    return InterdictField_r;
  }
  w = rt::nn(sh)->warp;
  if (w < 1 || w > 9) {
    return InterdictField_r;
  }
  if (rt::nn(sh)->owner == uVPAData::v.player && rt::nn(sh)->mission != -1) {
    if (rt::nn(sh)->mission != 34) {
      return InterdictField_r;
    }
    if (rt::nn(sh)->fuel <= 0) {
      return InterdictField_r;
    }
    e = rt::nn(sh)->El;
    if (e < 1 || e > 9) {
      e = 9;
    }
    if (w > e) {
      w = e;
    }
    sure = uAuxF::Yes;
  } else {
    e = 9;
  }
  range = (i64)w * w;
  strength = rt::idiv((i64)e * e * e * e + (i64)w * w / 2, (i64)w * w);
  InterdictField_r = uAuxF::Yes;
  return InterdictField_r;
}

// 4.1.42: planets.nu - the range in which ships are seen (shipscanrange)
i16 NuShipScan() {
  i16 NuShipScan_r;
  NuShipScan_r = 300;
  if (uVPAData::v.Addon.NU && uNuGame::NuSetInt(rt::AStr(rt::lit("shipscanrange"))) > 0) {
    NuShipScan_r = uNuGame::NuSetInt(rt::AStr(rt::lit("shipscanrange")));
  }
  return NuShipScan_r;
}

// 4.1.42: an enemy ship of this turn (number > 0) or an enemy planet (- number)
// within range of x,y; 0 = none
i16 EnemySees(i16 x, i16 y, i16 range) {
  i16 i;
  i16 EnemySees_r;
  EnemySees_r = 0;
  {
    auto& w29 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    for (rt::Up f53(i, 1, uVPAData::NUM_SHIPS); f53.go; f53.next()) {
      if (w29.ship[i] != nullptr && rt::nn(w29.ship[i])->owner > 0 && rt::nn(w29.ship[i])->owner != uVPAData::v.player && rt::nn(w29.ship[i])->when == rt::nn(uVPAData::v.TTurn)->turn && uVPAData::Distance(x, y, rt::nn(w29.ship[i])->x, rt::nn(w29.ship[i])->y) <= range) {
        EnemySees_r = i;
        return EnemySees_r;
      }
    }
    if (range >= uVPAData::NuShipScan()) {
      for (rt::Up f54(i, 1, uVPAData::NUM_PLANETS); f54.go; f54.next()) {
        if (w29.planet[i] != nullptr && rt::nn(w29.planet[i])->owner > 0 && rt::nn(w29.planet[i])->owner <= 11 && rt::nn(w29.planet[i])->owner != uVPAData::v.player && w29.xyplan[i][1] > 0 && uVPAData::Distance(x, y, w29.xyplan[i][1], w29.xyplan[i][2]) <= range) {
          EnemySees_r = -i;
          return EnemySees_r;
        }
      }
    }
  }
  return EnemySees_r;
}

// 4.1.43: who of the enemy sees own ship n (as EnemySees; 0 = nobody): ships and
// planets see ships within shipscanrange; inside a nebula only within the
// visibility there; a cloaking ship is not seen (in a nebula only advanced cloak)
i16 EnemySeesShip(i16 n) {
  i16 vr;
  i16 nk;
  i16 i;
  Bool cl;
  i16 EnemySeesShip_r;
  EnemySeesShip_r = 0;
  if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n] == nullptr) {
    return EnemySeesShip_r;
  }
  {
    auto& w30 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n]));
    vr = uVPAData::NuShipScan();
    nk = uNuGame::NuNebulaIntensity(w30.x, w30.y);
    if (nk > 0) {
      vr = uAuxF::Min(vr, uNuGame::NuNebulaVisibility(nk));
    }
    cl = uVPAData::IsShipFunc3((*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n])), uHullfunc::SPC_Cloak, uHullfunc::SPC_HardenedCloak, uHullfunc::SPC_AdvancedCloak) && uVPAData::ShipIsCloaking(w30.owner, w30.mission) && w30.fuel > 0 && (nk == 0 || uHullfunc::ShipOrHullDoes(w30.ship_id, 15, -1, -1));
    if (cl) {
      return EnemySeesShip_r;
    }
    EnemySeesShip_r = uVPAData::EnemySees(w30.x, w30.y, vr);
    // EnemySees takes the planets only at the full scan range
    if (vr < uVPAData::NuShipScan()) {
      {
        auto& w31 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
        for (rt::Up f55(i, 1, uVPAData::NUM_PLANETS); f55.go; f55.next()) {
          if (w31.planet[i] != nullptr && rt::nn(w31.planet[i])->owner > 0 && rt::nn(w31.planet[i])->owner <= 11 && rt::nn(w31.planet[i])->owner != uVPAData::v.player && w31.xyplan[i][1] > 0 && uVPAData::Distance(w30.x, w30.y, w31.xyplan[i][1], w31.xyplan[i][2]) <= vr) {
            EnemySeesShip_r = -i;
            return EnemySeesShip_r;
          }
        }
      }
    }
  }
  return EnemySeesShip_r;
}

// 4.1.29: the line for the ship screen.  Red: an own ship is held by a foreign
// field or tows inside a field; yellow: perhaps (foreign interdictor, mission
// unknown); green: the field of an own interdictor.
// 4.1.62: ship n leaves by hyperjump (friendly code HYP, warp set) or through
// a chunnel (warp 0, friendly code = number of the target ship): both pass
// any interdiction field
Bool SubspaceMove(i16 n) {
  uVPAData::SRec* sh;
  rt::PStr<3> fcs;
  i32 tgt;
  i32 code;
  Bool SubspaceMove_r;
  SubspaceMove_r = uAuxF::No;
  sh = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n];
  if (sh == nullptr || rt::nn(sh)->owner != uVPAData::v.player) {
    return SubspaceMove_r;
  }
  if (uVPAData::c.HyperDrive && uVPAData::IsShipFunc((*rt::nn(sh)), uVPAData::hfHyperDrive) && uVPAData::FCEq(rt::nn(sh)->fcode, rt::lit("HYP")) && rt::nn(sh)->warp > 0) {
    SubspaceMove_r = uAuxF::Yes;
    return SubspaceMove_r;
  }
  if (uVPAData::c.Chunnel && rt::nn(sh)->warp == 0 && uVPAData::IsShipFunc((*rt::nn(sh)), uVPAData::hfChunneling)) {
    rt::sassign(fcs, rt::sv(rt::nn(sh)->fcode));
    while (fcs.len > 0 && fcs[fcs.len] == ' ') {
      rt::del(fcs, fcs.len, 1);
    }
    rt::val(rt::sv(fcs), tgt, code);
    if (!rt::empty(fcs) && code == 0 && tgt >= 1 && tgt <= uVPAData::NUM_SHIPS) {
      if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[tgt] != nullptr) {
        SubspaceMove_r = uAuxF::Yes;
      }
    }
  }
  return SubspaceMove_r;
}

// GodPlanets 1.0.13: a field does not hold the ships its owner gives Safe Passage
Bool InterdictSpares(i16 owner, i16 shipowner) {
  if (owner == shipowner) {
    return uAuxF::Yes;
  }
  const i16 o = owner == uVPAData::v.player ? shipowner : owner;
  if ((owner != uVPAData::v.player && shipowner != uVPAData::v.player) || o < 1 || o > 12 || !uNuGame::v.NuRel[o].known) {
    return uAuxF::No;
  }
  return (owner == uVPAData::v.player ? uNuGame::v.NuRel[o].lto : uNuGame::v.NuRel[o].lfrom) >= 2;
}

// GodPlanets 1.0.15 (field tests of Darian_Sturmfels, PlanetsCon LIVE 2026): a lighter ship moves in a field as long as
// it comes closer and stops at the nearest point to the centre - also a ship that only enters or crosses the field.
// The move of ship n from sx,sy to tx,ty (one turn): Yes = stopped at px,py by the interdictor by
Bool InterdictStop(i16 n, i16 owner, i32 hm, double sx, double sy, double tx, double ty, Bool own, i16& px, i16& py, i16& by) {
  i32 r, st;
  Bool sure;
  double best = 1;
  const double dx = tx - sx, dy = ty - sy, len = std::hypot(dx, dy);
  by = 0;
  if (len <= 0) {
    return uAuxF::No;
  }
  for (i16 i = 1; i <= uVPAData::NUM_SHIPS; i++) {
    if (i == n || !uVPAData::InterdictField(i, r, st, sure) || (own && !sure) || hm >= st) {
      continue;
    }
    const uVPAData::SRec* o = rt::nn(uVPAData::v.TTurn->data)->ship[i];
    if (InterdictSpares(o->owner, owner)) {
      continue;
    }
    const double t = std::max(0.0, ((o->x - sx) * dx + (o->y - sy) * dy) / (len * len));      // nearest point of the course
    if ((1 - t) * len < 0.5 || t >= best || std::hypot(sx + t * dx - o->x, sy + t * dy - o->y) > r + 0.5) {
      continue;
    }
    best = t;
    by = i;
  }
  px = rt::round_(sx + best * dx);
  py = rt::round_(sy + best * dy);
  return by > 0;
}

// the place of an own ship after one turn on its course
static void OneTurn(const uVPAData::SRec& s, double& x, double& y) {
  const double d = std::hypot((double)s.wx, (double)s.wy);
  double m = s.warp * s.warp;
  if (uVPAData::IsShipFunc(s, uVPAData::hfGravitonic)) {
    m *= 2;
  }
  const double k = d > m ? m / d : 1;
  x = s.x + s.wx * k;
  y = s.y + s.wy * k;
}

// 4.1.62: ship n (any owner) wants to move away from a field of another owner
// and is lighter than its strength: held.  Own ships: their waypoint; foreign
// ships: their heading as seen.  by = the interdictor
Bool HeldBy(i16 n, i16& by, i16& px, i16& py) {
  by = 0;
  if (!uVPAData::v.Addon.NU) {
    return uAuxF::No;
  }
  const uVPAData::SRec* sh = rt::nn(uVPAData::v.TTurn->data)->ship[n];
  if (sh == nullptr || sh->hull < 1 || sh->hull > uVPAData::NUM_HULLS || uVPAData::SubspaceMove(n) || sh->warp <= 0) {
    return uAuxF::No;
  }
  double tx, ty;
  if (sh->owner == uVPAData::v.player) {
    if (sh->mission == -1 || (sh->wx == 0 && sh->wy == 0) || rt::abs32(sh->wx) >= 5000 || rt::abs32(sh->wy) >= 5000 || InterdictStands(*sh)) {
      return uAuxF::No;
    }
    OneTurn(*sh, tx, ty);
  } else {
    if (sh->mission != -1 || sh->when != uVPAData::v.TTurn->turn || sh->enemy < 0) {
      return uAuxF::No;
    }
    const double g = sh->enemy * 3.141592653589793 / 180.0, m = sh->warp * sh->warp;
    tx = sh->x + m * rt::sin_(g);
    ty = sh->y + m * rt::cos_(g);
  }
  return InterdictStop(n, sh->owner, uVPAData::v.Hulls[sh->hull].mass, sh->x, sh->y, tx, ty, uAuxF::No, px, py, by);
}

Bool HeldBy(i16 n, i16& by) {
  i16 px, py;
  return HeldBy(n, by, px, py);
}

// 4.1.62: an own tow inside any interdiction field does not work; the field
i16 TowBlockedBy(i16 n) {
  uVPAData::SRec* sh;
  uVPAData::SRec* o;
  i16 i;
  i32 r;
  i32 st;
  Bool sure;
  i16 TowBlockedBy_r;
  TowBlockedBy_r = 0;
  if (!uVPAData::v.Addon.NU) {
    return TowBlockedBy_r;
  }
  sh = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n];
  if ((sh == nullptr || rt::nn(sh)->owner != uVPAData::v.player) || rt::nn(sh)->mission != 7) {
    return TowBlockedBy_r;
  }
  for (rt::Up f57(i, 1, uVPAData::NUM_SHIPS); f57.go; f57.next()) {
    if (i != n && uVPAData::InterdictField(i, r, st, sure)) {
      o = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
      if (uVPAData::Distance(rt::nn(sh)->x, rt::nn(sh)->y, rt::nn(o)->x, rt::nn(o)->y) <= r) {
        TowBlockedBy_r = i;
        return TowBlockedBy_r;
      }
    }
  }
  return TowBlockedBy_r;
}

// GodPlanets 1.0.15: an own tow that flies into a field: the beam breaks at the edge (px,py), the towed ship is left
// there, the tower goes on.  Returns the interdictor, own fields and those of friends count, too
i16 TowCutBy(i16 n, i16& px, i16& py) {
  i16 by = 0;
  const uVPAData::SRec* sh = uVPAData::v.Addon.NU ? rt::nn(uVPAData::v.TTurn->data)->ship[n] : nullptr;
  if (sh == nullptr || sh->owner != uVPAData::v.player || sh->mission != 7 || sh->tow_ship < 1 || sh->warp <= 0 || (sh->wx == 0 && sh->wy == 0) || TowBlockedBy(n) > 0) {
    return 0;
  }
  double tx, ty, best = 1;
  OneTurn(*sh, tx, ty);
  const double dx = tx - sh->x, dy = ty - sh->y, a = dx * dx + dy * dy;
  i32 r, st;
  Bool sure;
  for (i16 i = 1; i <= uVPAData::NUM_SHIPS; i++) {
    if (i == n || a <= 0 || !uVPAData::InterdictField(i, r, st, sure)) {
      continue;
    }
    const uVPAData::SRec* o = rt::nn(uVPAData::v.TTurn->data)->ship[i];
    const double fx = sh->x - o->x, fy = sh->y - o->y, b = fx * dx + fy * dy, q = b * b - a * (fx * fx + fy * fy - (double)r * r);
    const double t = q > 0 ? (-b - std::sqrt(q)) / a : -1;          // the course meets the edge
    if (t >= 0 && t < best) {
      best = t;
      by = i;
    }
  }
  px = rt::round_(sh->x + best * dx);
  py = rt::round_(sh->y + best * dy);
  return by;
}

// the own ship n keeps its place: Interdict mission with fuel and a warp
Bool InterdictStands(const uVPAData::SRec& sh) {
  return uVPAData::v.Addon.NU && sh.owner == uVPAData::v.player && sh.mission == 34 && sh.warp > 0 && sh.fuel > 0 && uNuGame::NuHullInterdictor(sh.hull);
}

// the field needs fuel on board; a rate per turn is not documented.  Too little: less than one turn at full warp
// burns (returned), so the ship could not leave; 0 = enough
i16 InterdictLowFuel(const uVPAData::SRec& sh) {
  uVPAData::SRec t = sh;
  t.warp = sh.El < 1 || sh.El > 9 ? 9 : sh.El;
  t.mission = 1;
  t.wx = t.warp * t.warp;
  t.wy = 0;
  i16 burn = 0, time = 0;
  uVPAData::CalcMovement(&t, nullptr, burn, time);
  return sh.fuel < burn ? burn : 0;
}

// an own interdictor got a waypoint: with the field on it would stay, so Interdict (and the plain missions
// Exploration and Sensor Sweep) become Dark Sense, for other races than the Empire Sensor Sweep
void InterdictMoves(uVPAData::SRec& sh) {
  if (!uVPAData::v.Addon.NU || sh.owner != uVPAData::v.player || (sh.wx == 0 && sh.wy == 0) || !uNuGame::NuHullInterdictor(sh.hull)) {
    return;
  }
  const i16 money = sh.mission >= 900 ? 900 : 0, m = sh.mission - money;
  if (m == 34 || m == 0 || m == 1 || m == 5) {
    sh.mission = money + (uVPAData::NuR(uVPAData::v.player) == 8 ? 9 : 5);
  }
}

// the foreign ships seen this turn (and up to 3 turns ago) that lie within the largest field of interdictor i, the held ones first.
// held: at this warp; best: the highest warp that holds the ship (0 = too heavy); leaves: its course leads away
std::vector<InterdictShip> InterdictShips(i16 i, i16 warp) {
  std::vector<InterdictShip> out;
  const uVPAData::SRec* sh = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
  if (sh == nullptr) {
    return out;
  }
  const i32 e = sh->El < 1 || sh->El > 9 ? 9 : sh->El;
  for (i16 j = 1; j <= uVPAData::NUM_SHIPS; j++) {
    const uVPAData::SRec* o = rt::nn(uVPAData::v.TTurn->data)->ship[j];
    if (o == nullptr || j == i || o->owner <= 0 || o->when > uVPAData::v.TTurn->turn || o->when < uVPAData::v.TTurn->turn - 3 || o->hull < 1 || o->hull > uVPAData::NUM_HULLS || InterdictSpares(sh->owner, o->owner)) {
      continue;
    }
    InterdictShip a{};
    a.id = j;
    a.age = uVPAData::v.TTurn->turn - o->when;        // known from the last turns: only shown, never counted
    a.dist = uVPAData::Distance(o->x, o->y, sh->x, sh->y);
    a.kt = uVPAData::v.Hulls[o->hull].mass;
    if (a.dist > e * e) {
      continue;
    }
    for (i32 w = 1; w <= e; w++) {
      if (a.dist <= w * w && a.kt < (e * e * e * e + w * w / 2) / (w * w)) {
        a.best = w;
        a.held = a.held || (w == warp && a.age == 0);
      }
    }
    if (o->warp > 0 && o->mission == -1 && o->enemy >= 0) {
      const double g = o->enemy * 3.141592653589793 / 180.0, m = o->warp * o->warp;
      const i32 d1 = uVPAData::Distance(o->x + rt::round_(m * rt::sin_(g)), o->y + rt::round_(m * rt::cos_(g)), sh->x, sh->y);
      a.leaves = d1 > a.dist;
      a.comes = d1 < a.dist;
    }
    out.push_back(a);
  }
  std::sort(out.begin(), out.end(), [](const InterdictShip& a, const InterdictShip& b) {
    const int x = a.age ? 2 + a.age : a.held ? 0 : a.best ? 1 : 2, y = b.age ? 2 + b.age : b.held ? 0 : b.best ? 1 : 2;
    return x != y ? x < y : a.dist < b.dist;
  });
  return out;
}

// 4.1.62: own interdictor i at warp w: radius, strength and how many foreign
// ships seen this turn lie in the field and are lighter (they can only stay
// or come closer)
i16 InterdictCatch(i16 i, i16 warp, i32& range, i32& strength) {
  uVPAData::SRec* sh;
  i16 j;
  i16 n;
  i16 e;
  i16 InterdictCatch_r;
  InterdictCatch_r = 0;
  range = 0;
  strength = 0;
  sh = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
  if ((sh == nullptr || warp < 1) || warp > 9) {
    return InterdictCatch_r;
  }
  e = rt::nn(sh)->El;
  if (e < 1 || e > 9) {
    e = 9;
  }
  if (warp > e) {
    warp = e;
  }
  range = warp * warp;
  strength = rt::idiv((i64)((i32)e * e) * e * e + warp * warp / 2, warp * warp);
  n = 0;
  for (const InterdictShip& a : InterdictShips(i, warp)) {
    n += a.held;
  }
  InterdictCatch_r = n;
  return InterdictCatch_r;
}

Bool InterdictInfo(i16 n, rt::PStr<255>& txt, i16& col) {
  uVPAData::SRec* sh;
  uVPAData::SRec* o;
  i16 i;
  i16 by;
  i32 r;
  i32 st;
  Bool sure;
  i32 d0;
  i32 d1;
  i32 hm;
  Bool InterdictInfo_r;
  InterdictInfo_r = uAuxF::No;
  txt.len = 0;
  col = 0;
  if (!uVPAData::v.Addon.NU) {
    return InterdictInfo_r;
  }
  sh = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n];
  if (sh == nullptr) {
    return InterdictInfo_r;
  }
  if (rt::nn(sh)->owner != uVPAData::v.player) {
    // 4.1.62: a foreign ship in an own field
    if ((rt::nn(sh)->when != rt::nn(uVPAData::v.TTurn)->turn || rt::nn(sh)->hull < 1) || rt::nn(sh)->hull > uVPAData::NUM_HULLS) {
      return InterdictInfo_r;
    }
    for (rt::Up f59(i, 1, uVPAData::NUM_SHIPS); f59.go; f59.next()) {
      if (i != n && uVPAData::InterdictField(i, r, st, sure) && sure) {
        o = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
        if (uVPAData::Distance(rt::nn(sh)->x, rt::nn(sh)->y, rt::nn(o)->x, rt::nn(o)->y) > r || InterdictSpares(rt::nn(o)->owner, rt::nn(sh)->owner)) {
          continue;
        }
        if (uVPAData::v.Hulls[rt::nn(sh)->hull].mass < st) {
          rt::sassign(txt, rt::cat(rt::lit("held by "), rt::sv(uStrF::NStr0(i)), rt::lit(" (W"), rt::sv(uStrF::NStr0(rt::nn(o)->warp)), rt::lit(", <"), rt::sv(uStrF::NStr0(st)), rt::lit("kt)")));
          col = uptcgraph::LightRed;
        } else {
          rt::sassign(txt, rt::cat(rt::lit("in field "), rt::sv(uStrF::NStr0(i)), rt::lit(", too heavy")));
          col = uptcgraph::LightGray;
        }
        InterdictInfo_r = uAuxF::Yes;
        return InterdictInfo_r;
      }
    }
    return InterdictInfo_r;
  }
  if (rt::nn(sh)->mission == -1) {
    return InterdictInfo_r;
  }
  if (uVPAData::SubspaceMove(n)) {
    if (const i16 b = SubspaceBy(n); b > 0) {              // 1.0.21: where a hyperjump ends then is not known
      if (sh->warp > 0) {
        rt::sassign(txt, rt::cat(rt::lit("HYP STOPPED? field "), rt::sv(uStrF::NStr0(b))));
      } else {
        rt::sassign(txt, rt::cat(rt::lit("NO CHUNNEL? field "), rt::sv(uStrF::NStr0(b))));
      }
      col = uptcgraph::LightRed;
      return uAuxF::Yes;
    }
    return InterdictInfo_r;
  }
  i16 px, py;
  if (const i16 t = TowBlockedBy(n); t > 0) {
    // tow - blocked by every field
    rt::sassign(txt, rt::cat(rt::lit("TOW BLOCKED (field "), rt::sv(uStrF::NStr0(t)), rt::lit(")")));
    col = uptcgraph::LightRed;
    return uAuxF::Yes;
  }
  if (const i16 t = TowCutBy(n, px, py); t > 0) {
    uVPAData::InterdictField(t, r, st, sure);
    rt::sassign(txt, rt::cat(rt::lit("TOW BREAKS at field "), rt::sv(uStrF::NStr0(t))));
    col = sure ? uptcgraph::LightRed : uptcgraph::Yellow;
    return uAuxF::Yes;
  }
  if (HeldBy(n, by, px, py)) {
    uVPAData::InterdictField(by, r, st, sure);
    rt::sassign(txt, rt::cat(rt::lit("Interdict? ship "), rt::sv(uStrF::NStr0(by)), rt::lit(" "), rt::sv(uStrF::NStr0(r)), rt::lit("ly")));
    col = uptcgraph::Yellow;
    if (uVPAData::IsShipFunc3((*rt::nn(sh)), uHullfunc::SPC_Cloak, uHullfunc::SPC_HardenedCloak, uHullfunc::SPC_AdvancedCloak) && uVPAData::ShipIsCloaking(rt::nn(sh)->owner, rt::nn(sh)->mission)) {
      rt::sassign(txt, rt::cat(rt::sv(txt), rt::lit(" (cloaked)")));      // 4.1.62: held all the same, only not seen
    }
    return uAuxF::Yes;
  }
  if (InterdictStands(*sh) && (sh->wx != 0 || sh->wy != 0)) {
    rt::sassign(txt, rt::lit("STAYS: waypoint is ignored"));
    col = uptcgraph::LightRed;
    InterdictInfo_r = uAuxF::Yes;
  } else if (InterdictStands(*sh) && InterdictLowFuel(*sh) > 0) {
    rt::sassign(txt, rt::cat(rt::lit("LOW FUEL: "), rt::sv(uStrF::NStr0(InterdictLowFuel(*sh))), rt::lit(" kt a turn")));
    col = uptcgraph::Yellow;
    InterdictInfo_r = uAuxF::Yes;
  } else if (uVPAData::InterdictField(n, r, st, sure)) {
    rt::sassign(txt, rt::cat(rt::lit("Field "), rt::sv(uStrF::NStr0(r)), rt::lit("ly <"), rt::sv(uStrF::NStr0(st)), rt::lit("kt")));
    col = uptcgraph::LightGreen;
    InterdictInfo_r = uAuxF::Yes;
  } else if (uNuGame::NuHullInterdictor(rt::nn(sh)->hull)) {
    // GodPlanets 1.0.13: no field, but there are ships it could hold
    int k = 0;
    for (const InterdictShip& a : InterdictShips(n, 0)) {
      k += a.best > 0 && a.age == 0;
    }
    if (k > 0) {
      rt::sassign(txt, rt::cat(rt::lit("FIELD OFF: could hold "), rt::sv(uStrF::NStr0(k))));
      col = uptcgraph::LightRed;
      InterdictInfo_r = uAuxF::Yes;
    }
  }
  return InterdictInfo_r;
}

// 4.1.29: where a ship with warp w ends for the waypoint dx,dy (THost and
// planets.nu, normal engines): within w^2 ly it gets there, else it moves along
// the major axis round(w^2*major/dist) and along the minor axis
// round(that*minor/major) - so it can end a bit beyond w^2 ly.
void HostMove(i16 dx, i16 dy, i16 travel, i16& ex, i16& ey) {
  i32 ax;
  i32 ay;
  i32 ma;
  i32 mi;
  double d;
  Bool swap;
  ex = dx;
  ey = dy;
  if ((i64)((i32)dx * dx) + (i32)dy * dy <= rt::sqr32((i32)travel)) {
    return;
  }
  ax = rt::abs32(dx);
  ay = rt::abs32(dy);
  swap = ay > ax;
  if (swap) {
    ma = ay;
    mi = ax;
  } else {
    ma = ax;
    mi = ay;
  }
  d = (double)rt::sqrt_(1.0f * (float)ma * (float)ma + 1.0f * (float)mi * (float)mi);
  ma = rt::trunc_(rt::fdiv((double)(1.0f * (float)travel * (float)ma), d) + 0.5);
  if ((i64)ax + ay == 0) {
    return;
  }
  if (swap) {
    mi = rt::trunc_((double)((float)ma * rt::fdiv(1.0f * (float)ax, (float)ay) + 0.5f));
  } else {
    mi = rt::trunc_((double)((float)ma * rt::fdiv(1.0f * (float)ay, (float)ax) + 0.5f));
  }
  if (swap) {
    ex = mi;
    ey = ma;
  } else {
    ex = ma;
    ey = mi;
  }
  if (dx < 0) {
    ex = -ex;
  }
  if (dy < 0) {
    ey = -ey;
  }
}

// 4.1.29: escape point.  An enemy at the same place intercepts the ship: it
// flies to where the ship ends.  With a long waypoint the ship can end beyond
// w^2 ly on a point that the enemy, flying there with the same warp, misses by
// 1 ly through the rounding of HostMove (the same points as in McNimble's
// Toolkit for planets.nu by Kero van Gelder, evasionDeltas; gravitonic ships
// with twice the reach against gravitonic interceptors).  Such a long waypoint also breaks a
// tow (waypoint longer than w^2, 25 kt fuel, two engines, warp not below the
// tower's).  Chosen: the escape point nearest in direction to the waypoint set
// now, with the shortest long waypoint that leads there.
struct EscapePoint_F {
  i16 n;
  i16& wx;
  i16& wy;
  i16& ex;
  i16& ey;
  uVPAData::SRec* sh;
  i16 w;
  i16 tr;
  i16 r;
  i16 x;
  i16 y;
  i16 fx;
  i16 fy;
  i16 gx;
  i16 gy;
  double a0;
  double a;
  double best;
  i32 bl;
  i32 l;
  i32 lim;
  Bool EscapePoint_r;
  double AT2(double y, double x) {
    double AT2_r;
    if (x > 0.0) {
      AT2_r = rt::atan_(rt::fdiv(y, x));
    } else if (x < 0.0) {
      if (y >= 0.0) {
        AT2_r = rt::atan_(rt::fdiv(y, x)) + 3.141592653589793;
      } else {
        AT2_r = rt::atan_(rt::fdiv(y, x)) - 3.141592653589793;
      }
    } else if (y > 0.0) {
      AT2_r = 1.5707963267948966;
    } else if (y < 0.0) {
      AT2_r = -1.5707963267948966;
    } else {
      AT2_r = 0.0;
    }
    return AT2_r;
  }
  Bool run() {
    EscapePoint_r = uAuxF::No;
    sh = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n];
    if ((sh == nullptr || rt::nn(sh)->warp < 1) || rt::nn(sh)->warp > 9) {
      return EscapePoint_r;
    }
    if (rt::nn(sh)->wx == 0 && rt::nn(sh)->wy == 0) {
      return EscapePoint_r;
    }
    w = rt::nn(sh)->warp;
    tr = w * w;
    if (uVPAData::v.Addon.NU && uNuGame::NuHullGravitonic(rt::nn(sh)->hull)) {
      tr = 2 * tr;
    }
    // gravitonic: twice as far, the escape points too
    a0 = AT2((double)rt::nn(sh)->wy, (double)rt::nn(sh)->wx);
    lim = rt::sqr32((i32)tr) + tr / 5 + 1;
    // at least 0.1 ly longer than the reach
    r = 2 * tr + 3;
    best = 99.0;
    bl = 2147483647;
    for (rt::Up f61(x, -r, r); f61.go; f61.next()) {
      for (rt::Up f62(y, -r, r); f62.go; f62.next()) {
        l = (i64)((i32)x * x) + (i32)y * y;
        if (l < lim || l > rt::sqr32((i32)r)) {
          continue;
        }
        uVPAData::HostMove(x, y, tr, fx, fy);
        uVPAData::HostMove(fx, fy, tr, gx, gy);
        if (gx == fx && gy == fy) {
          continue;
        }
        // the enemy gets there too
        a = rt::fabs_(AT2((double)fy, (double)fx) - a0);
        if (a > 3.141592653589793) {
          a = 6.283185307179586 - a;
        }
        if (a < best - 1e-09 || (rt::fabs_(a - best) < 1e-09 && l < bl)) {
          best = a;
          bl = l;
          wx = x;
          wy = y;
          ex = fx;
          ey = fy;
          EscapePoint_r = uAuxF::Yes;
        }
      }
    }
    return EscapePoint_r;
  }
};
Bool EscapePoint(i16 n, i16& wx, i16& wy, i16& ex, i16& ey) {
  EscapePoint_F f_{n, wx, wy, ex, ey};
  return f_.run();
}

// GodPlanets 1.0.18: the host takes the minerals and the money of a clone from the planet itself, so the turn file must
// keep them.  VPA only holds them back wherever they are shown or could be spent (CloneKeep)
i16 CloneCostAt(i16 id, i32& t, i32& d, i32& m, i32& mc) {
  t = d = m = mc = 0;
  if (uVPAData::v.SimActive || uVPAData::v.TTurn == nullptr || uVPAData::v.TTurn->data == nullptr || uVPAData::v.turn != uVPAData::c.today || id < 1 || id > uVPAData::NUM_PLANETS || !uVPAData::c.Cloning ||
      uVPAData::c.CloneCost[uVPAData::v.player] == 32767) {
    return 0;
  }
  const uVPAData::TurnData& w = *uVPAData::v.TTurn->data;
  const uVPAData::PRec* p = w.planet[id];
  const uVPAData::BRec* b = w.base[id];
  if (p == nullptr || b == nullptr || p->owner != uVPAData::v.player || b->owner != uVPAData::v.player) {
    return 0;
  }
  for (i16 i = 1; i <= uVPAData::NUM_SHIPS; i++) {      // the lowest id wins, as in RunHost
    const uVPAData::SRec* s = w.ship[i];
    if (s == nullptr || s->owner != uVPAData::v.player || s->when != uVPAData::v.turn || s->x != w.xyplan[id][1] || s->y != w.xyplan[id][2] || !uVPAData::FCEq(s->fcode, rt::lit("cln")) || s->hull < 1 ||
        uVPAData::OwnShipDesign(p->owner, s->hull)) {
      continue;
    }
    const auto& h = uVPAData::v.Hulls[s->hull];
    const auto& e = uVPAData::v.Engines[s->El];
    if (h.tech > b->Hl || e.tech > b->El || (s->weapons > 0 && uVPAData::v.Beams[s->Wl].tech > b->Wl) || (s->launchers > 0 && uVPAData::v.Torps[s->Tl].tech > b->Tl)) {
      continue;
    }
    i32 a[4] = {h.T + h.engines * e.T, h.D + h.engines * e.D, h.M + h.engines * e.M, h.cost + h.engines * e.cost};
    if (s->weapons > 0) {
      const auto& q = uVPAData::v.Beams[s->Wl];
      a[0] += s->weapons * q.T; a[1] += s->weapons * q.D; a[2] += s->weapons * q.M; a[3] += s->weapons * q.cost;
    }
    if (s->launchers > 0) {
      const auto& q = uVPAData::v.Torps[s->Tl];
      a[0] += s->launchers * q.T; a[1] += s->launchers * q.D; a[2] += s->launchers * q.M; a[3] += s->launchers * q.tcost;
    }
    a[3] = rt::round_((double)((float)uVPAData::c.CloneCost[p->owner] / 100.0f) * (double)a[3]);
    if (p->T < a[0] || p->D < a[1] || p->M < a[2] || p->funds < a[3]) {
      continue;                                          // cannot be cloned (S-NoCln tells it): nothing to keep
    }
    t = a[0]; d = a[1]; m = a[2]; mc = a[3];
    return i;
  }
  return 0;
}

struct Kept { i16 id; uVPAData::PRec* p; i32 t, d, m, mc; };
static std::vector<Kept> KeptNow;
static bool KeepOn = false;

Bool CloneKept(i16 id) {
  return std::any_of(KeptNow.begin(), KeptNow.end(), [id](const Kept& k) { return k.id == id; });
}

void CloneRelease() {
  for (const Kept& k : KeptNow) {
    k.p->T += k.t;
    k.p->D += k.d;
    k.p->M += k.m;
    k.p->funds += k.mc;
  }
  KeptNow.clear();
}

CloneKeep::CloneKeep(bool want) : on(want && !KeepOn) {
  if (!on) {
    return;
  }
  KeepOn = true;
  for (i16 i = 1; i <= uVPAData::NUM_PLANETS; i++) {
    if (uVPAData::v.TTurn == nullptr || uVPAData::v.TTurn->data == nullptr || uVPAData::v.TTurn->data->base[i] == nullptr) {
      continue;
    }
    Kept k{i, uVPAData::v.TTurn->data->planet[i], 0, 0, 0, 0};
    if (CloneCostAt(i, k.t, k.d, k.m, k.mc) > 0) {
      k.p->T -= k.t;
      k.p->D -= k.d;
      k.p->M -= k.m;
      k.p->funds -= k.mc;
      KeptNow.push_back(k);
    }
  }
}

CloneKeep::~CloneKeep() {
  if (on) {
    CloneRelease();
    KeepOn = false;
  }
}

// 4.1.46: planets.nu - own ship n jumps (HYP) to a point exactly 3 ly beside a
// planet on a straight line (dx or dy = 3): the warp well does not pull it in,
// the ship stays 3 ly away.  Result: that planet, 0 = no such case
i16 NuHypWellMiss(i16 n) {
  uVPAData::SRec* sh;
  i16 tx;
  i16 ty;
  i16 i;
  i16 dx;
  i16 dy;
  i16 NuHypWellMiss_r;
  NuHypWellMiss_r = 0;
  if (!uVPAData::v.Addon.NU) {
    return NuHypWellMiss_r;
  }
  sh = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n];
  if (((sh == nullptr || rt::nn(sh)->owner != uVPAData::v.player) || rt::nn(sh)->warp == 0) || !uVPAData::FCEq(rt::nn(sh)->fcode, rt::lit("HYP"))) {
    return NuHypWellMiss_r;
  }
  if (!(uVPAData::c.HyperDrive && uVPAData::IsShipFunc((*rt::nn(sh)), uVPAData::hfHyperDrive))) {
    return NuHypWellMiss_r;
  }
  if (rt::nn(sh)->wx == 0 && rt::nn(sh)->wy == 0) {
    return NuHypWellMiss_r;
  }
  tx = rt::nn(sh)->x + rt::nn(sh)->wx;
  ty = rt::nn(sh)->y + rt::nn(sh)->wy;
  {
    auto& w33 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    for (rt::Up f63(i, 1, uVPAData::NUM_PLANETS); f63.go; f63.next()) {
      if (w33.xyplan[i][1] == tx && w33.xyplan[i][2] == ty) {
        return NuHypWellMiss_r;
      }
    }
    // right on a planet
    for (rt::Up f64(i, 1, uVPAData::NUM_PLANETS); f64.go; f64.next()) {
      if (w33.xyplan[i][1] > 0 && (i > uNuGame::NuMaxPlan || uNuGame::v.NuDebris[i] == 0)) {
        dx = rt::abs64(w33.xyplan[i][1] - tx);
        dy = rt::abs64(w33.xyplan[i][2] - ty);
        if ((dx == 3 && dy == 0) || (dx == 0 && dy == 3)) {
          NuHypWellMiss_r = i;
          return NuHypWellMiss_r;
        }
      }
    }
  }
  return NuHypWellMiss_r;
}

// 4.1.46: angle of x,y (-Pi..Pi)
double EscAngle(i16 x, i16 y) {
  double EscAngle_r;
  if (x > 0) {
    EscAngle_r = rt::atan_(rt::fdiv((double)y, (double)x));
  } else if (x < 0) {
    if (y >= 0) {
      EscAngle_r = rt::atan_(rt::fdiv((double)y, (double)x)) + 3.141592653589793;
    } else {
      EscAngle_r = rt::atan_(rt::fdiv((double)y, (double)x)) - 3.141592653589793;
    }
  } else if (y > 0) {
    EscAngle_r = 1.5707963267948966;
  } else if (y < 0) {
    EscAngle_r = -1.5707963267948966;
  } else {
    EscAngle_r = 0.0;
  }
  return EscAngle_r;
}

// 4.1.46: all escape points of ship n at warp w (see EscapePoint): EscX/EscY
// where the ship ends, EscWX/EscWY the shortest waypoint that leads there;
// sorted by the angle
void EscCompute(i16 n, i16 w) {
  uVPAData::SRec* sh;
  i16 tr;
  i16 r;
  i16 x;
  i16 y;
  i16 fx;
  i16 fy;
  i16 gx;
  i16 gy;
  i16 i;
  i16 j;
  i32 l;
  i32 lim;
  rt::Arr<double,1,400> ang;
  rt::Arr<i32,1,400> bl;
  i16 t;
  double td;
  i32 tl;
  uVPAData::v.EscN = 0;
  sh = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n];
  if ((sh == nullptr || w < 1) || w > 9) {
    return;
  }
  tr = w * w;
  if (uVPAData::v.Addon.NU && uNuGame::NuHullGravitonic(rt::nn(sh)->hull)) {
    tr = 2 * tr;
  }
  lim = rt::sqr32((i32)tr) + tr / 5 + 1;
  r = 2 * tr + 3;
  for (rt::Up f65(x, -r, r); f65.go; f65.next()) {
    for (rt::Up f66(y, -r, r); f66.go; f66.next()) {
      l = (i64)((i32)x * x) + (i32)y * y;
      if (l < lim || l > rt::sqr32((i32)r)) {
        continue;
      }
      uVPAData::HostMove(x, y, tr, fx, fy);
      uVPAData::HostMove(fx, fy, tr, gx, gy);
      if (gx == fx && gy == fy) {
        continue;
      }
      j = 0;
      for (rt::Up f67(i, 1, uVPAData::v.EscN); f67.go; f67.next()) {
        if (uVPAData::v.EscX[i] == fx && uVPAData::v.EscY[i] == fy) {
          j = i;
          break;
        }
      }
      if (j == 0) {
        if (uVPAData::v.EscN >= uVPAData::EscMax) {
          continue;
        }
        ++uVPAData::v.EscN;
        j = uVPAData::v.EscN;
        uVPAData::v.EscX[j] = fx;
        uVPAData::v.EscY[j] = fy;
        bl[j] = 2147483647;
        ang[j] = uVPAData::EscAngle(fx, fy);
      }
      if (l < bl[j]) {
        bl[j] = l;
        uVPAData::v.EscWX[j] = x;
        uVPAData::v.EscWY[j] = y;
      }
    }
  }
  for (rt::Up f68(i, 2, uVPAData::v.EscN); f68.go; f68.next()) {
    // by the angle
    j = i;
    while (j > 1 && ang[j - 1] > ang[j]) {
      td = ang[j];
      ang[j] = ang[j - 1];
      ang[j - 1] = td;
      tl = bl[j];
      bl[j] = bl[j - 1];
      bl[j - 1] = tl;
      t = uVPAData::v.EscX[j];
      uVPAData::v.EscX[j] = uVPAData::v.EscX[j - 1];
      uVPAData::v.EscX[j - 1] = t;
      t = uVPAData::v.EscY[j];
      uVPAData::v.EscY[j] = uVPAData::v.EscY[j - 1];
      uVPAData::v.EscY[j - 1] = t;
      t = uVPAData::v.EscWX[j];
      uVPAData::v.EscWX[j] = uVPAData::v.EscWX[j - 1];
      uVPAData::v.EscWX[j - 1] = t;
      t = uVPAData::v.EscWY[j];
      uVPAData::v.EscWY[j] = uVPAData::v.EscWY[j - 1];
      uVPAData::v.EscWY[j - 1] = t;
      --j;
    }
  }
}

// 4.1.84: of the escape points at warp 9 only those from which the ship reaches the warp well of a
// planet in the next turn, again with warp 9, while the interceptor, 1 ly beside, reaches it with
// no waypoint at all.  EscPl = this planet; one entry for each planet.
i16 EscDX = 0, EscDY = 0;
struct EscSpecial_F {
  i16 n;
  uVPAData::TReach* R;
  uVPAData::SRec* sh;
  i16 tr;
  i16 x;
  i16 y;
  i16 fx;
  i16 fy;
  i16 i;
  i16 p;
  i16 k;
  i16 m;
  i32 l;
  rt::Arr<uVPAData::TPt,1,400> Pt;
  static constexpr int RM = 170;
  i32 Diff_(i16 a, i16 b) {
    i32 d;
    i32 Diff__r;
    d = (i32)a - b;
    if (uScreen::c.MapWrap) {
      if (d > uScreen::c.MapSize / 2) {
        d = (i64)d - uScreen::c.MapSize;
      } else if (d < -(uScreen::c.MapSize / 2)) {
        d = (i64)d + uScreen::c.MapSize;
      }
    }
    Diff__r = d;
    return Diff__r;
  }
  Bool Into(i32 dx, i32 dy) {
    i16 a;
    i16 b;
    i32 u;
    i32 v_;
    Bool Into_r;
    Into_r = uAuxF::Yes;
    for (rt::Up f69(a, -uVPAData::c.GravityRange, uVPAData::c.GravityRange); f69.go; f69.next()) {
      for (rt::Up f70(b, -uVPAData::c.GravityRange, uVPAData::c.GravityRange); f70.go; f70.next()) {
        if (!uVPAData::c.RoundWells || (i64)((i32)a * a) + (i32)b * b <= (i32)uVPAData::c.GravityRange * uVPAData::c.GravityRange) {
          u = (i64)dx + a;
          v_ = (i64)dy + b;
          if ((i64)u * u + (i64)v_ * v_ <= (i32)tr * tr) {
            return Into_r;
          }
          if (rt::abs32(u) <= RM && rt::abs32(v_) <= RM) {
            if ((*rt::nn(R))[u][v_]) {
              return Into_r;
            }
          }
        }
      }
    }
    Into_r = uAuxF::No;
    return Into_r;
  }
  void run() {
    uVPAData::EscCompute(n, 9);
    sh = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n];
    if (sh == nullptr || uVPAData::v.EscN == 0) {
      return;
    }
    if (!uVPAData::c.Gravity) {
      uVPAData::v.EscN = 0;
      return;
    }
    tr = 81;
    if (uVPAData::v.Addon.NU && uNuGame::NuHullGravitonic(rt::nn(sh)->hull)) {
      tr = 162;
    }
    rt::new_(R);
    rt::fill(R, (int)sizeof(uVPAData::TReach), (int)0);
    for (rt::Up f71(x, -(2 * tr + 3), 2 * tr + 3); f71.go; f71.next()) {
      for (rt::Up f72(y, -(2 * tr + 3), 2 * tr + 3); f72.go; f72.next()) {
        l = (i64)((i32)x * x) + (i32)y * y;
        if (l <= (i32)tr * tr) {
          continue;
        }
        uVPAData::HostMove(x, y, tr, fx, fy);
        if (rt::abs32(fx) <= RM && rt::abs32(fy) <= RM) {
          (*rt::nn(R))[fx][fy] = uAuxF::Yes;
        }
      }
    }
    k = 0;
    m = 0;
    {
      auto& w34 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      for (rt::Up f73(i, 1, uVPAData::v.EscN); f73.go; f73.next()) {
        uVPAData::HostMove(uVPAData::v.EscX[i], uVPAData::v.EscY[i], tr, fx, fy);
        // here the interceptor ends
        for (rt::Up f74(p, 1, uVPAData::NUM_PLANETS); f74.go; f74.next()) {
          if (w34.xyplan[p][1] > 0 && !uVPAData::NuPlanetoid(p)) {
            l = (i64)rt::sqr32(Diff_(w34.xyplan[p][1], rt::nn(sh)->x + EscDX + uVPAData::v.EscX[i])) + rt::sqr32(Diff_(w34.xyplan[p][2], rt::nn(sh)->y + EscDY + uVPAData::v.EscY[i]));
            if (l < rt::sqr64((i32)tr - 2) || l > rt::sqr64((i32)tr + 8)) {
              continue;
            }
            if (!Into(Diff_(w34.xyplan[p][1], rt::nn(sh)->x + EscDX + uVPAData::v.EscX[i]), Diff_(w34.xyplan[p][2], rt::nn(sh)->y + EscDY + uVPAData::v.EscY[i]))) {
              continue;
            }
            if (Into(Diff_(w34.xyplan[p][1], rt::nn(sh)->x + EscDX + fx), Diff_(w34.xyplan[p][2], rt::nn(sh)->y + EscDY + fy))) {
              continue;
            }
            if (k < uVPAData::EscMax) {
              ++k;
              {
                auto& w35 = Pt[k];
                w35.ex = uVPAData::v.EscX[i];
                w35.ey = uVPAData::v.EscY[i];
                w35.wx = uVPAData::v.EscWX[i];
                w35.wy = uVPAData::v.EscWY[i];
                w35.pl = p;
              }
            }
          }
        }
      }
    }
    rt::freemem((void*)R);
    uVPAData::v.EscN = k;
    for (rt::Up f75(i, 1, k); f75.go; f75.next()) {
      {
        auto& w36 = Pt[i];
        uVPAData::v.EscX[i] = w36.ex;
        uVPAData::v.EscY[i] = w36.ey;
        uVPAData::v.EscWX[i] = w36.wx;
        uVPAData::v.EscWY[i] = w36.wy;
        uVPAData::v.EscPl[i] = w36.pl;
      }
    }
  }
};
void EscSpecial(i16 n) {
  EscSpecial_F f_{n};
  f_.run();
}

// 1.0.34: all in one list, at warp 9: green = in this turn into the warp well of a planet where an interceptor (same
// place, same warp, aimed at the planet) stops short; red = over two turns; yellow = the other points
static std::vector<EscMore> EscList;
const EscMore& EscInfo(i16 i) {
  static const EscMore none;
  return i >= 1 && i <= (i16)EscList.size() ? EscList[i - 1] : none;
}

void EscAll(i16 n) {
  EscList.clear();
  uVPAData::EscCompute(n, 9);
  const uVPAData::SRec* sh = uVPAData::v.TTurn->data->ship[n];
  if (sh == nullptr) {
    return;
  }
  const auto& w = *uVPAData::v.TTurn->data;
  const int tr = uVPAData::v.Addon.NU && uNuGame::NuHullGravitonic(sh->hull) ? 162 : 81, g = uVPAData::c.GravityRange;
  const double most = uVPAData::v.Addon.NU ? tr + 0.5 : tr + 0.99;       // an ordinary waypoint of one turn
  const auto diff = [](i32 a, i32 b) {
    i32 d = a - b;
    if (uScreen::c.MapWrap) {
      const i32 m = uScreen::c.MapSize;
      d = d > m / 2 ? d - m : d < -(m / 2) ? d + m : d;
    }
    return d;
  };
  const auto well = [&](int a, int b) {
    return uVPAData::c.RoundWells ? a * a + b * b <= g * g : std::abs(a) <= g && std::abs(b) <= g;
  };
  // the nearest point of the well of a planet at px,py that a ship at 0,0 reaches with an ordinary waypoint
  const auto into = [&](int px, int py, int& qx, int& qy) {
    double best = 1e9;
    for (int a = -g; a <= g; a++) {
      for (int b = -g; b <= g; b++) {
        const double d = std::hypot(px + a, py + b);
        i16 ex, ey;
        if (!well(a, b) || d > most || d >= best) {
          continue;
        }
        uVPAData::HostMove(px + a, py + b, tr, ex, ey);
        if (ex == px + a && ey == py + b) {
          best = d;
          qx = ex;
          qy = ey;
        }
      }
    }
    return best < 1e9;
  };
  struct P { EscMore m; int x, y, wx, wy; };
  std::vector<P> yellow, red, green;
  for (int i = 1; i <= uVPAData::v.EscN; i++) {
    yellow.push_back({EscMore(), uVPAData::v.EscX[i], uVPAData::v.EscY[i], uVPAData::v.EscWX[i], uVPAData::v.EscWY[i]});
  }
  const int bx = sh->x + EscDX, by = sh->y + EscDY;
  if (uVPAData::c.Gravity) {
    for (i16 p = 1; p <= uVPAData::NUM_PLANETS; p++) {
      if (w.xyplan[p][1] <= 0 || uVPAData::NuPlanetoid(p)) {
        continue;
      }
      const int px = diff(w.xyplan[p][1], bx), py = diff(w.xyplan[p][2], by);
      const double d = std::hypot(px, py);
      int qx, qy;
      i16 ex, ey;
      if (d > tr && d < tr + 2 * g + 3 && into(px, py, qx, qy)) {
        uVPAData::HostMove(px, py, tr, ex, ey);
        if (!well(ex - px, ey - py)) {
          EscMore m;
          m.kind = 1;
          m.planet = p;
          green.push_back({m, qx, qy, qx, qy});
        }
      }
    }
    uVPAData::EscSpecial(n);                               // the interceptor has no way into that well
    for (int i = 1; i <= uVPAData::v.EscN; i++) {
      const i16 p = uVPAData::v.EscPl[i];
      int qx, qy;
      if (!into(diff(w.xyplan[p][1], bx + uVPAData::v.EscX[i]), diff(w.xyplan[p][2], by + uVPAData::v.EscY[i]), qx, qy)) {
        continue;                                          // only with a longer waypoint: not counted on
      }
      EscMore m;
      m.kind = 2;
      m.planet = p;
      m.nx = bx + uVPAData::v.EscX[i] + qx;
      m.ny = by + uVPAData::v.EscY[i] + qy;
      m.nd = std::hypot(qx, qy);
      red.push_back({m, uVPAData::v.EscX[i], uVPAData::v.EscY[i], uVPAData::v.EscWX[i], uVPAData::v.EscWY[i]});
    }
  }
  int k = 0;
  const auto put = [&](const P& q) {
    if (k < uVPAData::EscMax) {
      ++k;
      uVPAData::v.EscX[k] = q.x;
      uVPAData::v.EscY[k] = q.y;
      uVPAData::v.EscWX[k] = q.wx;
      uVPAData::v.EscWY[k] = q.wy;
      uVPAData::v.EscPl[k] = q.m.planet;
      EscList.push_back(q.m);
    }
  };
  for (const P& q : green) {
    put(q);
  }
  for (const P& q : red) {
    put(q);
  }
  for (const P& q : yellow) {
    if (std::none_of(red.begin(), red.end(), [&](const P& r) { return r.x == q.x && r.y == q.y; })) {
      put(q);
    }
  }
  uVPAData::v.EscN = k;
}

// 4.1.84: the database keeps the mass that was seen, not the one the player has set for planning
void MassSwap() {
  i16 i;
  i16 m;
  if (uVPAData::c.TEnd == nullptr || rt::nn(uVPAData::c.TEnd)->data == nullptr) {
    return;
  }
  for (rt::Up f76(i, 1, uVPAData::NUM_SHIPS); f76.go; f76.next()) {
    if (uVPAData::v.MassWas[i] != 0 && rt::nn(rt::nn(uVPAData::c.TEnd)->data)->ship[i] != nullptr) {
      m = rt::nn(rt::nn(rt::nn(uVPAData::c.TEnd)->data)->ship[i])->mass;
      rt::nn(rt::nn(rt::nn(uVPAData::c.TEnd)->data)->ship[i])->mass = uVPAData::v.MassWas[i] - 2;
      uVPAData::v.MassWas[i] = m + 2;
    }
  }
}

// 4.1.29: a foreign ship on the same place (it could intercept or tow)
i16 EnemyHere(i16 n) {
  uVPAData::SRec* sh;
  uVPAData::SRec* o;
  i16 i;
  i16 EnemyHere_r;
  EnemyHere_r = 0;
  sh = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n];
  if (sh == nullptr) {
    return EnemyHere_r;
  }
  for (rt::Up f77(i, 1, uVPAData::NUM_SHIPS); f77.go; f77.next()) {
    o = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
    if (i != n && o != nullptr && rt::nn(o)->owner != uVPAData::v.player && rt::nn(o)->owner > 0 && rt::nn(o)->x == rt::nn(sh)->x && rt::nn(o)->y == rt::nn(sh)->y && rt::nn(o)->when == rt::nn(uVPAData::v.TTurn)->turn) {
      EnemyHere_r = i;
      return EnemyHere_r;
    }
  }
  return EnemyHere_r;
}

// 4.1.29: planets.nu "hardenedmines\": fighters cannot sweep mines of the Robots
Bool HardenedMines(i16 mineowner) {
  Bool HardenedMines_r;
  HardenedMines_r = uVPAData::v.Addon.NU && mineowner >= 1 && mineowner <= 11 && uVPAData::c.Race[mineowner] == 9 && uNuGame::NuSetOn(rt::AStr(rt::lit("hardenedmines")));
  return HardenedMines_r;
}

static std::map<i16, uVPAData::fcstr> OrgCodes;            // 1.0.33
void PutOrgCode(i16 id, const uVPAData::fcstr& fc) {
  if (id < 1) {
    OrgCodes.clear();
  } else {
    OrgCodes[id] = fc;
  }
}

Bool JustTaken(i16 id) {
  uVPAData::TRec* t = uVPAData::v.TTurn;
  if (t == nullptr || t->data == nullptr || uVPAData::v.SimActive || uVPAData::v.turn != uVPAData::c.today || id < 1 || id > uVPAData::NUM_PLANETS) {
    return false;
  }
  const uVPAData::PRec* p = t->data->planet[id];
  if (p == nullptr || p->owner != uVPAData::v.player || t->prev == nullptr) {
    return false;
  }
  if (t->prev->data == nullptr) {
    uVPAData::LoadTurnData(t->prev);
  }
  if (t->prev->data == nullptr) {
    return false;
  }
  const uVPAData::PRec* q = t->prev->data->planet[id];
  return q == nullptr || q->owner != uVPAData::v.player;
}

Bool OldCode(i16 id) {
  if (!JustTaken(id)) {
    return false;
  }
  const auto o = OrgCodes.find(id);
  return o != OrgCodes.end() && rt::cmp(rt::sv(o->second), rt::sv(uVPAData::v.TTurn->data->planet[id]->fcode)) == 0;
}

void ChangeData(uVPAData::xtype xt, i16 n) {
  --n;
  uVPAData::v.Changed[xt][n / 8] = uVPAData::v.Changed[xt][n / 8] | rt::shls(1, n & 7);
  uVPAData::c.DataChg = uAuxF::Yes;
  if (!uVPAData::v.SimActive) {
    uExtFeat::ExtFeatChangeDataHook(xt, n + 1);
  }
}

// 4.1.48
Bool SimBlock() {
  Bool SimBlock_r;
  SimBlock_r = uVPAData::v.SimActive;
  if (!uVPAData::v.SimActive) {
    return SimBlock_r;
  }
  uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
  uScreen::Clear(0, 468, uScreen::SMX, 479);
  uptcgraph::SetColor(uptcgraph::LightRed);
  uptcgraph::OutTextXY(0, 468, rt::PStr<255>(rt::lit("Simulation: not here - = goes back. (key)")));
  uKeyboard::ReadKey();
  uScreen::Clear(0, 468, uScreen::SMX, 479);
  return SimBlock_r;
}

i16 SimRiskOf(i16 id) {
  i16 SimRiskOf_r;
  SimRiskOf_r = -1;
  if (uVPAData::v.SimActive && uVPAData::v.SimRisk != nullptr && id >= 1 && id <= uVPAData::NUM_SHIPS) {
    SimRiskOf_r = (*rt::nn(uVPAData::v.SimRisk))[id];
  }
  return SimRiskOf_r;
}

Bool IfChanged(uVPAData::xtype xt, i16 n) {
  Bool IfChanged_r;
  --n;
  IfChanged_r = (uVPAData::v.Changed[xt][n / 8] & rt::shls(1, n & 7)) != 0;
  return IfChanged_r;
}

Bool IsShipFunc3(const uVPAData::SRec& sh, i16 a, i16 b, i16 c_) {
  i16 omask;
  i16 xmask;
  i16 i;
  Bool IsShipFunc3_r;
  if (sh.ship_id > 0 && sh.ship_id <= uVPAData::NUM_SHIPS) {
    // do we know the hull?
    if (sh.hull > 0) {
      if (sh.owner > 0) {
        omask = rt::shls(1, sh.owner);
      } else {
        omask = -1;
      }
      i = uVPAData::ShipExperience(sh.ship_id);
      if (i >= 0) {
        xmask = rt::shls(1, i);
      } else {
        xmask = -1;
      }
      if (uHullfunc::HullDoes(sh.hull, a, b, c_, omask, xmask, uHullfunc::hf_NoNewShips)) {
        IsShipFunc3_r = true;
        return IsShipFunc3_r;
      }
    }
    // just ask whether it has a ship-specific function
    IsShipFunc3_r = uHullfunc::ShipDoes(sh.ship_id, a, b, c_);
  } else {
    IsShipFunc3_r = false;
  }
  return IsShipFunc3_r;
}

// check whether ship has a function
Bool IsShipFunc(const uVPAData::SRec& sh, uVPAData::HullFuncs f) {
  Bool IsShipFunc_r;
  IsShipFunc_r = uVPAData::IsShipFunc3(sh, (i16)f, -1, -1);
  return IsShipFunc_r;
}

void EnumNewShipFunctions(uVPAData::THullFuncQueryResult& qr, i16 hull) {
  i16 player_;
  if (uVPAData::v.player > 20) {
    player_ = uVPAData::v.player - 20;
  } else {
    player_ = uVPAData::v.player;
  }
  qr.count = uHullfunc::EnumHullfuncsForHull(hull, nullptr, 0, rt::shls(1, player_), -1, uHullfunc::hf_NoRacialAbilities);
  if (qr.count != 0) {
    qr.data = uVPACC::Malloc(qr.count * (int)sizeof(uHullfunc::THullFunction));
    if (qr.data == nullptr) {
      qr.count = 0;
    } else {
      uHullfunc::EnumHullfuncsForHull(hull, (uHullfunc::THullFunctionArray*)qr.data, 0, rt::shls(1, player_), -1, uHullfunc::hf_NoRacialAbilities);
    }
  }
}

void EnumExistingShipFunctions(uVPAData::THullFuncQueryResult& qr, uVPAData::SRec* sh, Bool all) {
  uHullfunc::THullFuncSelection q;
  i16 i;
  q.ship_id = rt::nn(sh)->ship_id;
  q.hull_id = rt::nn(sh)->hull;
  if (rt::nn(sh)->owner > 0 && !all) {
    q.filter_owner_mask = rt::shls(1, rt::nn(sh)->owner);
  } else {
    q.filter_owner_mask = -1;
  }
  i = uVPAData::ShipExperience(q.ship_id);
  if (i >= 0 && !all) {
    q.filter_level_mask = rt::shls(1, i);
  } else {
    q.filter_level_mask = -1;
  }
  if (all) {
    i = 0;
  } else {
    i = uHullfunc::hf_NoRacialAbilities;
  }
  qr.count = uHullfunc::EnumHullfuncs(q, nullptr, 0, i);
  if (qr.count != 0) {
    qr.data = uVPACC::Malloc(qr.count * (int)sizeof(uHullfunc::THullFunction));
    if (qr.data == nullptr) {
      qr.count = 0;
    } else {
      uHullfunc::EnumHullfuncs(q, (uHullfunc::THullFunctionArray*)qr.data, 0, i);
    }
  }
}

void FreeShipFuncQueryResult(uVPAData::THullFuncQueryResult& qr) {
  if (qr.count != 0) {
    rt::freemem((void*)qr.data);
  }
}

// Real owner of a ship
i16 RealShipOwner(i16 sid) {
  i16 RealShipOwner_r;
  if (uVPAData::v.rcflags[sid] != 0 && uVPAData::v.rcflags[sid] != 255) {
    RealShipOwner_r = uVPAData::v.rcflags[sid];
  } else {
    RealShipOwner_r = rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[sid])->owner;
  }
  return RealShipOwner_r;
}

Bool IsAllied(i16 bit, i16 r1, i16 r2) {
  Bool IsAllied_r;
  if (r1 == r2 || uVPAData::v.alliance[bit][r1][r2] == 3) {
    IsAllied_r = true;
    return IsAllied_r;
  }
  if (uVPAData::v.alliance[4][r1][r2] > 0 && (uVPAData::v.alliance[bit][r1][r2] == 2 || (uVPAData::v.alliance[bit][r1][r2] > 0 && uVPAData::v.alliance[bit][r2][r1] > 0))) {
    IsAllied_r = true;
  } else {
    IsAllied_r = false;
  }
  return IsAllied_r;
}

// 4.1.73: chunnel rules per host.  Derived from PCC2ng (C) Stefan Reuther & contributors
// (PCC II License): game/map/chunnelmission.cpp, game/hostversion.cpp.
// PHost: initiator needs 51 kt fuel, distance >= MinimumChunnelDistance, another owner only with
// AllowAlliedChunneling and a full ship alliance both ways.  THost: 50 kt, the host compares
// ERND(Sqrt(d2))>=100, i.e. d2>=9901, same owner only.  planets.nu: as before.
i16 ChunnelMinFuel() {
  i16 ChunnelMinFuel_r;
  if (uVPAData::c.PHOST && !uVPAData::v.Addon.NU) {
    ChunnelMinFuel_r = 51;
  } else {
    ChunnelMinFuel_r = 50;
  }
  return ChunnelMinFuel_r;
}

Bool ChunnelDistOK(i32 d2, const uVPAData::SRec* s) {
  Bool ChunnelDistOK_r;
  if (s != nullptr && uNuRules::ChunnelStable(*s, s->x, s->y)) {      // 1.0.22: 1 ly in a stabilization field
    return d2 >= 1;
  }
  if (!uVPAData::c.PHOST && !uVPAData::v.Addon.NU) {
    ChunnelDistOK_r = d2 >= 9901;
  } else {
    ChunnelDistOK_r = d2 >= (i32)uVPAData::c.MinimumChunnelDistance * (i32)uVPAData::c.MinimumChunnelDistance;
  }
  return ChunnelDistOK_r;
}

Bool ChunnelOwnerOK(i16 o1, i16 o2) {
  Bool ChunnelOwnerOK_r;
  if (o1 == o2) {
    ChunnelOwnerOK_r = true;
  } else if (uVPAData::c.PHOST && !uVPAData::v.Addon.NU) {
    if ((((!uVPAData::c.AllowAlliedChunneling || o1 < 1) || o1 > uVPAData::NUM_RACES) || o2 < 1) || o2 > uVPAData::NUM_RACES) {
      ChunnelOwnerOK_r = false;
    } else if (o1 == uVPAData::v.player || o2 == uVPAData::v.player) {
      // the own alliances are known from UTIL.DAT
      ChunnelOwnerOK_r = uVPAData::v.alliance[0][o1][o2] >= 2 && uVPAData::v.alliance[0][o2][o1] >= 2;
    } else {
      ChunnelOwnerOK_r = true;
    }
  } else {
    ChunnelOwnerOK_r = uVPAData::c.PHOST && uVPAData::c.AllowAlliedChunneling;
  }
  return ChunnelOwnerOK_r;
}

i32 ControlPosition(uVPAData::xtype xt, i16 id) {
  i32 ControlPosition_r;
  if (xt == uVPAData::Sh && id > 500) {
    // 4.0: layout of the control file, not the planet count
    ControlPosition_r = (1499 + id) * 4;
  } else {
    ControlPosition_r = (i16)xt * 2000 + (id - 1) * 4;
  }
  return ControlPosition_r;
}

i16 UnderTow(i16 id) {
  i16 i;
  uVPAData::SRec* h0;
  uVPAData::SRec* h1;
  i16 UnderTow_r;
  UnderTow_r = 0;
  h0 = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[id];
  if (h0 == nullptr || rt::nn(h0)->when != uVPAData::v.turn) {
    return UnderTow_r;
  }
  for (rt::Up f78(i, 1, uVPAData::NUM_SHIPS); f78.go; f78.next()) {
    h1 = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
    if (i != id && h1 != nullptr && rt::nn(h1)->when == uVPAData::v.turn && rt::nn(h1)->mission == 7 && rt::nn(h1)->tow_ship == id && rt::nn(h0)->x == rt::nn(h1)->x && rt::nn(h0)->y == rt::nn(h1)->y) {
      UnderTow_r = i;
      return UnderTow_r;
    }
  }
  return UnderTow_r;
}

Bool InGravityWell(i16 pid, i16 x, i16 y) {
  i16 xx;
  i16 yy;
  Bool InGravityWell_r;
  xx = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[pid][1];
  yy = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[pid][2];
  InGravityWell_r = (x == xx && y == yy) || (!uVPAData::NuPlanetoid(pid) && ((uVPAData::c.RoundWells && uVPAData::Distance2(x, y, xx, yy) <= uVPAData::c.GravityRange * uVPAData::c.GravityRange) || (!uVPAData::c.RoundWells && rt::abs64(x - xx) <= uVPAData::c.GravityRange && rt::abs64(y - yy) <= uVPAData::c.GravityRange)));
  return InGravityWell_r;
}

Bool NextTurnOnPlanet(i16 pid, i16 sid, i16 speed) {
  uVPAData::SRec* s;
  i16 x;
  i16 y;
  i16 d;
  Bool NextTurnOnPlanet_r;
  s = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[sid];
  if (s != nullptr && rt::nn(s)->when == uVPAData::c.today) {
    if (speed < 0) {
      speed = rt::nn(s)->warp;
    }
    speed = speed * speed;
    d = rt::round_(rt::sqrt_((double)((i64)(rt::nn(s)->wx * rt::nn(s)->wx) + rt::nn(s)->wy * rt::nn(s)->wy)));
    if (d <= speed) {
      x = rt::nn(s)->x + rt::nn(s)->wx;
      y = rt::nn(s)->y + rt::nn(s)->wy;
    } else {
      x = rt::nn(s)->x + rt::round_(rt::fdiv((double)((i32)rt::nn(s)->wx * speed), (double)d));
      y = rt::nn(s)->y + rt::round_(rt::fdiv((double)((i32)rt::nn(s)->wy * speed), (double)d));
    }
    NextTurnOnPlanet_r = uVPAData::InGravityWell(pid, x, y);
  } else {
    NextTurnOnPlanet_r = false;
  }
  return NextTurnOnPlanet_r;
}

i16 ShipID(uVPAData::SRec* p) {
  i16 i;
  i16 ShipID_r;
  if (p == nullptr) {
    ShipID_r = 0;
  } else {
    for (rt::Up f79(i, 1, uVPAData::NUM_SHIPS); f79.go; f79.next()) {
      if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i] == p) {
        ShipID_r = i;
        return ShipID_r;
      }
    }
  }
  ShipID_r = 0;
  return ShipID_r;
}

i16 PlanetID(uVPAData::PRec* p) {
  i16 i;
  i16 PlanetID_r;
  if (p == nullptr) {
    PlanetID_r = 0;
  } else {
    for (rt::Up f80(i, 1, uVPAData::NUM_PLANETS); f80.go; f80.next()) {
      if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[i] == p) {
        PlanetID_r = i;
        return PlanetID_r;
      }
    }
  }
  PlanetID_r = 0;
  return PlanetID_r;
}

// The following functions copied from PCC:
// Get cost of a starbase
void GetBaseCost(i16 player, uVPAData::TFullPrice& c_) {
  if (uVPAData::c.StarbaseCostSet) {
    if (player > 0 && player <= 11) {
      c_ = uVPAData::v.StarbaseCost[player];
    } else {
      c_ = uVPAData::v.StarbaseCost[1];
    }
  } else {
    c_.MC = 900;
    c_.Tri = 402;
    c_.Dur = 120;
    c_.Mol = 340;
    c_.Supplies = 0;
  }
}

// Get cost of a fighter
void GetFighterCost(i16 player, uVPAData::TFullPrice& c_) {
  if (uVPAData::c.BaseFighterCostSet) {
    if (player > 0 && player <= 11) {
      c_ = uVPAData::v.BaseFighterCost[player];
    } else {
      c_ = uVPAData::v.BaseFighterCost[1];
    }
  } else {
    c_.MC = 100;
    c_.Tri = 3;
    c_.Dur = 0;
    c_.Mol = 2;
    c_.Supplies = 0;
  }
}

// Get cost of a fighter on ship
void GetShipFighterCost(i16 player, uVPAData::TFullPrice& c_) {
  if (uVPAData::c.ShipFighterCostSet) {
    if (player > 0 && player <= 11) {
      c_ = uVPAData::v.ShipFighterCost[player];
    } else {
      c_ = uVPAData::v.ShipFighterCost[1];
    }
  } else {
    c_.MC = 0;
    c_.Tri = 3;
    c_.Dur = 0;
    c_.Mol = 2;
    c_.Supplies = 5;
    if (uVPAData::v.Addon.NUNS) {                          // 1.0.31: planets.nu without supplies: money instead
      c_.Supplies = 0;
      c_.MC = 5;
    }
  }
}

// Get cost of a "free" fighter
void GetFreeFighterCost(i16 player, uVPAData::TFullPrice& c_) {
  if (uVPAData::c.FreeFighterCostSet) {
    if (player > 0 && player <= 11) {
      c_ = uVPAData::v.FreeFighterCost[player];
    } else {
      c_ = uVPAData::v.FreeFighterCost[1];
    }
  } else {
    c_.MC = 0;
    c_.Tri = 3;
    c_.Dur = 0;
    c_.Mol = 2;
    c_.Supplies = 0;
  }
}

// Get maximum allowed fighters on a base
i16 GetMaxFightersOnBase(i16 player) {
  i16 GetMaxFightersOnBase_r;
  if (player > 0 && player <= 11) {
    GetMaxFightersOnBase_r = uVPAData::c.MaximumFightersOnBase[player];
  } else {
    GetMaxFightersOnBase_r = 60;
  }
  return GetMaxFightersOnBase_r;
}

// Get maximum allowed defense on a base
i16 GetMaxDefenseOnBase(i16 player) {
  i16 GetMaxDefenseOnBase_r;
  if (player > 0 && player <= 11) {
    GetMaxDefenseOnBase_r = uVPAData::c.MaximumDefenseOnBase[player];
  } else {
    GetMaxDefenseOnBase_r = 200;
  }
  return GetMaxDefenseOnBase_r;
}

i16 PlanetIdOf(uVPAData::PRec* p) {
  i16 i;
  i16 PlanetIdOf_r;
  PlanetIdOf_r = 0;
  if (p == nullptr) {
    return PlanetIdOf_r;
  }
  {
    auto& w37 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    for (rt::Up f81(i, 1, uVPAData::NUM_PLANETS); f81.go; f81.next()) {
      if (w37.planet[i] == p) {
        PlanetIdOf_r = i;
        return PlanetIdOf_r;
      }
    }
  }
  return PlanetIdOf_r;
}

Bool NuAdvOn(i16 n) {
  Bool NuAdvOn_r;
  NuAdvOn_r = uVPAData::v.Addon.NU && n >= 0 && n <= 255 && uNuGame::v.NuAdv[n];
  return NuAdvOn_r;
}

Bool NuQuantumShown(uVPAData::BRec* b) {
  Bool NuQuantumShown_r;
  NuQuantumShown_r = uAuxF::No;
  if (!uVPAData::v.Addon.NU) {
    return NuQuantumShown_r;
  }
  if (uVPAData::c.Race[uVPAData::v.player] == 1 && (uNuGame::NuSetOn(rt::AStr(rt::lit("quantumtorpedos"))) || !uNuGame::v.NuInfo) && (!uNuGame::v.NuAdvKnown || uNuGame::v.NuAdv[79])) {
    NuQuantumShown_r = uAuxF::Yes;
  } else if (b != nullptr) {
    NuQuantumShown_r = rt::nn(b)->LL[11] > 0 || rt::nn(b)->TT[11] > 0;
  }
  return NuQuantumShown_r;
}

Bool NuPlanetoid(i16 id) {
  Bool NuPlanetoid_r;
  NuPlanetoid_r = uVPAData::v.Addon.NU && id >= 1 && id <= uNuGame::NuMaxPlan && uNuGame::v.NuDebris[id] > 0;
  return NuPlanetoid_r;
}

// planets.nu client: 0 clans, 500 with a mining station; the hot/cold world
// rules of Fury, Robots, Rebels and Colonies still apply where the planetoid
// has a temperature
i32 NuPlanetoidMaxFor(i16 id, i16 r) {
  i32 m;
  uVPAData::PRec* p;
  i32 NuPlanetoidMaxFor_r;
  m = 0;
  if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[id] != nullptr) {
    m = 500;
  }
  p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[id];
  if (p != nullptr && rt::nn(p)->climate >= 0 && rt::nn(p)->climate <= 100) {
    // climate = 100 - temperature
    if (rt::in(r, {{4,4}, {9,9}, {10,10}, {11,11}}) && 100 - rt::nn(p)->climate > 80 && m < 60) {
      m = 60;
    }
    if (r == 10 && 100 - rt::nn(p)->climate <= 19) {
      m = 90000;
    }
  }
  NuPlanetoidMaxFor_r = m;
  return NuPlanetoidMaxFor_r;
}

i32 NuPlanetoidMaxClans(i16 id) {
  uVPAData::PRec* p;
  i16 r;
  i32 NuPlanetoidMaxClans_r;
  p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[id];
  r = 0;
  if (p != nullptr && rt::nn(p)->owner >= 1 && rt::nn(p)->owner <= uVPAData::NUM_RACES) {
    r = uVPAData::c.Race[rt::nn(p)->owner];
  }
  NuPlanetoidMaxClans_r = uVPAData::NuPlanetoidMaxFor(id, r);
  return NuPlanetoidMaxClans_r;
}

// 4.1.80: planets.nu client: every turn above the limit costs 1 supply and 1 more for
// each 400 clans too many; each 4 supplies left feed a clan; a tenth of the rest dies
void NuOverpop(i32 clans, i32 limit, i32 suppl, i32& die, i32& eaten) {
  i32 rem;
  die = 0;
  eaten = 0;
  if (clans <= limit) {
    return;
  }
  eaten = 1 + ((i64)clans - limit + 9) / 10 / 40;
  rem = (i64)suppl - eaten;
  if (rem < 0) {
    rem = 0;
  }
  if (eaten > suppl) {
    eaten = suppl;
  }
  if (eaten < 0) {
    eaten = 0;
  }
  limit = limit + ((i64)rem + 2) / 4;
  if (clans > limit) {
    die = ((i64)clans - limit + 9) / 10;
  }
}

i32 RmxLineId(const rt::AStr& line) {
  i16 i;
  i32 n;
  i32 RmxLineId_r;
  RmxLineId_r = -1;
  i = 1;
  n = 0;
  while (i <= rt::length(rt::sv(line)) && rt::in(line[i], {{'0','9'}})) {
    n = (i64)n * 10 + line[i] - 48;
    ++i;
    if (n > 99999) {
      return RmxLineId_r;
    }
  }
  if (i > 1 && (i > rt::length(rt::sv(line)) || rt::in(line[i], {{' ',' '}, {0x09,0x09}}))) {
    RmxLineId_r = n;
  }
  return RmxLineId_r;
}

Bool RmxStars(const rt::AStr& line) {
  Bool RmxStars_r;
  RmxStars_r = rt::cmp(rt::sv(rt::copya(rt::sv(line), 1, 3)), rt::lit("***")) == 0;
  return RmxStars_r;
}

void RmxSplit(const rt::AStr& line, rt::AStr& ord, rt::AStr& rem) {
  i16 i;
  i16 a;
  i16 b;
  i = 1;
  while (i <= rt::length(rt::sv(line)) && rt::in(line[i], {{'0','9'}})) {
    ++i;
  }
  ord = rt::copya(rt::sv(line), i, rt::length(rt::sv(line)));
  rem = rt::lit("");
  a = rt::pos(rt::lit("#"), rt::sv(ord));
  b = rt::pos(rt::lit(";"), rt::sv(ord));
  if (a == 0 || (b > 0 && b < a)) {
    a = b;
  }
  if (a > 0) {
    rem = rt::copya(rt::sv(ord), a + 1, rt::length(rt::sv(ord)));
    ord = rt::copya(rt::sv(ord), 1, a - 1);
  }
  while (rt::length(rt::sv(ord)) > 0 && rt::in(ord[1], {{' ',' '}, {0x09,0x09}})) {
    rt::del(ord, 1, 1);
  }
  while (rt::length(rt::sv(ord)) > 0 && rt::in(ord[rt::length(rt::sv(ord))], {{' ',' '}, {0x09,0x09}})) {
    rt::del(ord, rt::length(rt::sv(ord)), 1);
  }
  while (rt::length(rt::sv(rem)) > 0 && rt::in(rem[1], {{' ',' '}, {0x09,0x09}})) {
    rt::del(rem, 1, 1);
  }
}

Bool RmxGet(i16 pid, rt::PStr<255>& orders, Bool& fest) {
  rt::Text t;
  rt::AStr line;
  rt::AStr o;
  rt::AStr r;
  i16 sec;
  Bool RmxGet_r;
  if (pid != uVPAData::pc.RmxPid) {
    uVPAData::pc.RmxPid = pid;
    uVPAData::pc.RmxFound = uAuxF::No;
    uVPAData::pc.RmxOrd.len = 0;
    uVPAData::pc.RmxFest = uAuxF::No;
    rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("randmax.ini")));
    rt::reset(t);
    if (rt::ioresult() == 0) {
      sec = 1;
      while (!rt::eof(t) && sec <= 2) {
        rt::rd(t, line); rt::readln(t);
        if (rt::ioresult() != 0) {
          break;
        }
        if (uVPAData::RmxStars(line)) {
          ++sec;
        } else if (sec == 2 && pid > 0 && uVPAData::RmxLineId(line) == pid) {
          uVPAData::RmxSplit(line, o, r);
          rt::sassign(uVPAData::pc.RmxOrd, rt::sv(rt::copya(rt::sv(o), 1, 80)));
          uVPAData::pc.RmxFest = rt::cmp(rt::sv(uSysUtils::LowerCase(rt::copya(rt::sv(r), 1, 4))), rt::lit("keep")) == 0 || rt::cmp(rt::sv(uSysUtils::LowerCase(rt::copya(rt::sv(r), 1, 4))), rt::lit("fest")) == 0;
          // "fest": 4.1.16
          uVPAData::pc.RmxFound = uAuxF::Yes;
          break;
        }
      }
      rt::close(t);
      if (rt::ioresult() == 0) {
        ;
      }
    }
  }
  rt::sassign(orders, rt::sv(uVPAData::pc.RmxOrd));
  fest = uVPAData::pc.RmxFest;
  RmxGet_r = uVPAData::pc.RmxFound;
  return RmxGet_r;
}

// writes the line of the planet; everything else in the file stays as it is.
// The old file is kept as randmax.vpa until the new one is complete.
struct RmxPut_F {
  i16 pid;
  const rt::PStr<255>& orders;
  Bool fest;
  rt::Text t;
  rt::Text u;
  rt::AStr line;
  rt::AStr o;
  rt::AStr r;
  rt::AStr nl;
  i16 sec;
  Bool done;
  rt::PStr<8> ids;
  void NewLine() {
    rt::str(rt::fi(pid), ids);
    while (ids.len < 3) {
      rt::sassign(ids, rt::cat(rt::lit("0"), rt::sv(ids)));
    }
    nl = rt::cat(rt::sv(ids), rt::lit(" "), rt::sv(orders));
    if (rt::cmp(rt::sv(uSysUtils::LowerCase(rt::copya(rt::sv(r), 1, 4))), rt::lit("keep")) == 0 || rt::cmp(rt::sv(uSysUtils::LowerCase(rt::copya(rt::sv(r), 1, 4))), rt::lit("fest")) == 0) {
      rt::del(r, 1, 4);
      while (rt::length(rt::sv(r)) > 0 && rt::in(r[1], {{' ',' '}, {0x09,0x09}})) {
        rt::del(r, 1, 1);
      }
    }
    if (fest) {
      nl = rt::cata(rt::sv(nl), rt::lit(" #keep"));
      if (!rt::empty(r)) {
        nl = rt::cata(rt::sv(nl), rt::lit(" "), rt::sv(r));
      }
    } else if (!rt::empty(r)) {
      nl = rt::cata(rt::sv(nl), rt::lit(" # "), rt::sv(r));
    }
  }
  void run() {
    if (uVPAData::SimBlock()) {
      return;
    }
    // 4.1.48
    if (pid <= 0) {
      return;
    }
    uVPAData::pc.RmxPid = -1;
    rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("randmax.ini")));
    rt::reset(t);
    if (rt::ioresult() != 0) {
      return;
    }
    rt::assign(u, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("randmax.new")));
    rt::rewrite(u);
    if (rt::ioresult() != 0) {
      rt::close(t);
      if (rt::ioresult() == 0) {
        ;
      }
      return;
    }
    sec = 1;
    done = uAuxF::No;
    while (!rt::eof(t)) {
      rt::rd(t, line); rt::readln(t);
      if (uVPAData::RmxStars(line)) {
        if (sec == 2 && !done) {
          r = rt::lit("");
          NewLine();
          rt::writeln(u, {rt::fs(rt::sv(nl))});
          done = uAuxF::Yes;
        }
        ++sec;
        rt::writeln(u, {rt::fs(rt::sv(line))});
      } else if (sec == 2 && !done && uVPAData::RmxLineId(line) == pid) {
        uVPAData::RmxSplit(line, o, r);
        NewLine();
        rt::writeln(u, {rt::fs(rt::sv(nl))});
        done = uAuxF::Yes;
      } else {
        rt::writeln(u, {rt::fs(rt::sv(line))});
      }
    }
    rt::close(t);
    rt::close(u);
    if (rt::ioresult() == 0 && done) {
      rt::assign(u, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("randmax.vpa")));
      rt::erase(u);
      if (rt::ioresult() == 0) {
        ;
      }
      rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("randmax.ini")));
      rt::rename(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("randmax.vpa")));
      if (rt::ioresult() == 0) {
        rt::assign(u, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("randmax.new")));
        rt::rename(u, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("randmax.ini")));
        if (rt::ioresult() != 0) {
          // put the old file back
          rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("randmax.vpa")));
          rt::rename(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("randmax.ini")));
          if (rt::ioresult() == 0) {
            ;
          }
        }
      }
    } else {
      rt::assign(u, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("randmax.new")));
      rt::erase(u);
      if (rt::ioresult() == 0) {
        ;
      }
    }
  }
};
void RmxPut(i16 pid, const rt::PStr<255>& orders, Bool fest) {
  RmxPut_F f_{pid, orders, fest};
  f_.run();
}

i16 NuBaseTypeOf(i16 pid) {
  i16 NuBaseTypeOf_r;
  NuBaseTypeOf_r = 0;
  if (((!uVPAData::v.Addon.NU || pid < 1) || pid > uVPAData::NUM_PLANETS) || pid > uNuGame::NuMaxPlan) {
    return NuBaseTypeOf_r;
  }
  {
    auto& w38 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    if (uNuGame::v.NuBaseType[pid] >= 0 && w38.base[pid] != nullptr) {
      NuBaseTypeOf_r = uNuGame::v.NuBaseType[pid];
      return NuBaseTypeOf_r;
    }
    if (uVPAData::NuPlanetoid(pid)) {
      NuBaseTypeOf_r = 2;
      return NuBaseTypeOf_r;
    }
    if (w38.planet[pid] != nullptr && uNuGame::v.NuStN > 0) {
      if (rt::nn(w38.planet[pid])->owner >= 1 && rt::nn(w38.planet[pid])->owner <= uVPAData::NUM_RACES) {
        if (uVPAData::c.Race[rt::nn(w38.planet[pid])->owner] != 9 && uNuGame::NuRadiationAt(w38.xyplan[pid][1], w38.xyplan[pid][2]) > 0) {
          NuBaseTypeOf_r = 1;
        }
      }
    }
  }
  return NuBaseTypeOf_r;
}

i16 NuMaxBaseDef(i16 pid, i16 owner) {
  i16 NuMaxBaseDef_r;
  switch (uVPAData::NuBaseTypeOf(pid)) {
  case 1: {
    NuMaxBaseDef_r = 250;
    break;
  }
  case 2: {
    NuMaxBaseDef_r = 50;
    break;
  }
  case 3: {
    NuMaxBaseDef_r = 300;
    break;
  }
  default: {
    NuMaxBaseDef_r = uVPAData::GetMaxDefenseOnBase(owner);
    break;
  }
  }
  return NuMaxBaseDef_r;
}

i16 NuMaxBaseFig(i16 pid, i16 owner) {
  i16 NuMaxBaseFig_r;
  switch (uVPAData::NuBaseTypeOf(pid)) {
  case 1: {
    NuMaxBaseFig_r = 80;
    break;
  }
  case 2: {
    NuMaxBaseFig_r = 20;
    break;
  }
  case 3: {
    NuMaxBaseFig_r = 120;
    break;
  }
  default: {
    NuMaxBaseFig_r = uVPAData::GetMaxFightersOnBase(owner);
    break;
  }
  }
  return NuMaxBaseFig_r;
}

i16 BaseIdOf(uVPAData::BRec* b) {
  i16 i;
  i16 BaseIdOf_r;
  BaseIdOf_r = 0;
  if (b == nullptr) {
    return BaseIdOf_r;
  }
  {
    auto& w39 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    for (rt::Up f82(i, 1, uVPAData::NUM_PLANETS); f82.go; f82.next()) {
      if (w39.base[i] == b) {
        BaseIdOf_r = i;
        return BaseIdOf_r;
      }
    }
  }
  return BaseIdOf_r;
}

void PlanetoidBaseCost(uVPAData::PRec* p, uVPAData::TFullPrice& c_) {
  if (!uVPAData::v.Addon.NU) {
    return;
  }
  switch (uVPAData::NuBaseTypeOf(uVPAData::PlanetIdOf(p))) {
  case 2: {
    c_.MC = 480;
    c_.Tri = 242;
    c_.Dur = 70;
    c_.Mol = 160;
    c_.Supplies = 0;
    break;
  }
  case 1: {
    c_.MC = 1100;
    c_.Tri = 582;
    c_.Dur = 145;
    c_.Mol = 380;
    c_.Supplies = 0;
    break;
  }
  }
}

Bool PlanetCanBuildBase(uVPAData::PRec* p) {
  uVPAData::TFullPrice sbc;
  Bool PlanetCanBuildBase_r;
  uVPAData::GetBaseCost(rt::nn(p)->owner, sbc);
  uVPAData::PlanetoidBaseCost(p, sbc);
  // 4.1.1
  PlanetCanBuildBase_r = (i64)rt::nn(p)->funds + rt::nn(p)->supplies >= sbc.Supplies + sbc.MC && rt::nn(p)->supplies >= sbc.Supplies && rt::nn(p)->T >= sbc.Tri && rt::nn(p)->D >= sbc.Dur && rt::nn(p)->M >= sbc.Mol;
  return PlanetCanBuildBase_r;
}

Bool PlanetMayBuildBase(i16 id) {
  uVPAData::TFullPrice sbc;
  uVPAData::TFullPrice rc;
  i16 j;
  uVPAData::PRec* p;
  uVPAData::SRec* s;
  Bool PlanetMayBuildBase_r;
  p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[id];
  uVPAData::GetBaseCost(rt::nn(p)->owner, sbc);
  uVPAData::PlanetoidBaseCost(p, sbc);
  // 4.1.1
  rc.MC = rt::nn(p)->funds;
  rc.Supplies = rt::nn(p)->supplies;
  rc.Tri = rt::nn(p)->T;
  rc.Dur = rt::nn(p)->D;
  rc.Mol = rt::nn(p)->M;
  for (rt::Up f83(j, 1, uVPAData::NUM_SHIPS); f83.go; f83.next()) {
    s = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[j];
    if (s != nullptr) {
      if (rt::nn(s)->owner == uVPAData::v.player && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[id][1] == rt::nn(s)->x && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[id][2] == rt::nn(s)->y) {
        rc.Tri += rt::nn(s)->T;
        rc.Dur += rt::nn(s)->D;
        rc.Mol += rt::nn(s)->M;
        rc.MC += rt::nn(s)->credits;
        rc.Supplies += rt::nn(s)->Sup;
      }
    }
  }
  PlanetMayBuildBase_r = rc.Supplies + rc.MC >= sbc.Supplies + sbc.MC && rc.Supplies >= sbc.Supplies && rc.Tri >= sbc.Tri && rc.Dur >= sbc.Dur && rc.Mol >= sbc.Mol;
  return PlanetMayBuildBase_r;
}

Bool PlanetCanBuildFighter(uVPAData::PRec* p) {
  uVPAData::TFullPrice sbc;
  Bool PlanetCanBuildFighter_r;
  uVPAData::GetFighterCost(rt::nn(p)->owner, sbc);
  PlanetCanBuildFighter_r = (i64)rt::nn(p)->funds + rt::nn(p)->supplies >= sbc.Supplies + sbc.MC && rt::nn(p)->supplies >= sbc.Supplies && rt::nn(p)->T >= sbc.Tri && rt::nn(p)->D >= sbc.Dur && rt::nn(p)->M >= sbc.Mol;
  return PlanetCanBuildFighter_r;
}

void InitVPAData() {
  rt::randomize();
  rt::fill(&uVPAData::v.Changed, 771, (int)0);
  rt::fill(&uVPAData::v.rcflags, 2047, (int)0);
  rt::fill(&uVPAData::v.alliance, 720, (int)0);
  rt::new_(uVPAData::v.MineExplosions);
  rt::nn(uVPAData::v.MineExplosions)->next = nullptr;
}

// return the highest warp that the engine can fly without
// consuming excessive fuel - within 120% of the norm
i16 GetSafeWarp(i16 engineLevel) {
  i32 lWarp;
  i16 GetSafeWarp_r;
  for (rt::Down f84(lWarp, 9, 1); f84.go; f84.next()) {
    if (uVPAData::v.Engines[engineLevel].burn[lWarp] <= (i64)lWarp * lWarp * 120) {
      GetSafeWarp_r = lWarp;
      return GetSafeWarp_r;
    }
  }
  return GetSafeWarp_r;
}

// return the optimal warp for a ship
i16 GetOptimalWarp(uVPAData::SRec* pShip) {
  uVPAData::SRec lDummyShip;
  i16 eta;
  i16 fuel;
  i16 warp;
  i16 newEta;
  i16 newFuel;
  i16 i;
  i16 GetOptimalWarp_r;
  if (!uConfig::c.OptimizeFuel) {
    GetOptimalWarp_r = uVPAData::GetSafeWarp(rt::nn(pShip)->El);
    return GetOptimalWarp_r;
  }
  if (rt::nn(pShip)->mission == 8) {
    // intercept
    GetOptimalWarp_r = uVPAData::GetSafeWarp(rt::nn(pShip)->El);
    return GetOptimalWarp_r;
  }
  uVPAData::Location(rt::nn(pShip)->x + rt::nn(pShip)->wx, rt::nn(pShip)->y + rt::nn(pShip)->wy);
  if (uVPAData::v.LocationPlanet == 0) {
    // destination is no planet
    GetOptimalWarp_r = uVPAData::GetSafeWarp(rt::nn(pShip)->El);
    return GetOptimalWarp_r;
  }
  // start with safe warp, go down if it saves fuel
  lDummyShip = (*rt::nn(pShip));
  lDummyShip.warp = uVPAData::GetSafeWarp(lDummyShip.El);
  warp = lDummyShip.warp;
  uVPAData::CalcMovement(&lDummyShip, uVPAData::StdTowPtr(lDummyShip), fuel, eta);
  for (rt::Down f85(i, lDummyShip.warp - 1, 1); f85.go; f85.next()) {
    lDummyShip.warp = i;
    uVPAData::CalcMovement(&lDummyShip, uVPAData::StdTowPtr(lDummyShip), newFuel, newEta);
    if (newEta == eta && newFuel < fuel) {
      warp = i;
      fuel = newFuel;
    }
  }
  GetOptimalWarp_r = warp;
  return GetOptimalWarp_r;
}

// Unity Addon disassembles 100 Colos in 50 Supps - Called from different points - Quapla
i16 Unity_Disassemble(uVPAData::PRec* Unity_Planet) {
  i16 _tmp;
  i16 Unity_Disassemble_r;
  Unity_Disassemble_r = 0;
  {
    auto& w40 = (*rt::nn(Unity_Planet));
    if (w40.owner == 6 && uVPAData::FCPre(w40.fcode, 'D', 'A') && rt::in(w40.fcode[3], {{'1','1'}, {'2','2'}, {'3','3'}, {'4','4'}, {'5','5'}, {'6','6'}, {'7','7'}, {'8','8'}, {'9','9'}})) {
      _tmp = (w40.fcode[3] - 48) * 50;
      if (_tmp > (i64)w40.colonists - _tmp * 2) {
        Unity_Disassemble_r = w40.colonists / 2;
      } else {
        Unity_Disassemble_r = _tmp;
      }
    }
  }
  return Unity_Disassemble_r;
}

void CutShipNames(rt::PStr<255>& s) {
  rt::as<u8>(s) = uStrF::RLen(s);
  uStrF::StrSubst(s, rt::PStr<20>(rt::lit(" CLASS")), rt::PStr<20>(rt::lit("")));
  uStrF::StrSubst(s, rt::PStr<20>(rt::lit(" TORPEDO")), rt::PStr<20>(rt::lit("")));
  if (rt::as<u8>(s) > 18) {
    uStrF::StrSubst(s, rt::PStr<20>(rt::lit(" DEEP SPACE")), rt::PStr<20>(rt::lit("")));
    uStrF::StrSubst(s, rt::PStr<20>(rt::lit(" BLOCKADE")), rt::PStr<20>(rt::lit("")));
    uStrF::StrSubst(s, rt::PStr<20>(rt::lit("EY SHIP")), rt::PStr<20>(rt::lit("EYER")));
    uStrF::StrSubst(s, rt::PStr<20>(rt::lit(" VESSEL")), rt::PStr<20>(rt::lit("ER")));
    uStrF::StrSubst(s, rt::PStr<20>(rt::lit("BATTLE")), rt::PStr<20>(rt::lit("B-")));
    uStrF::StrSubst(s, rt::PStr<20>(rt::lit("NEUTRONIC")), rt::PStr<20>(rt::lit("N.")));
    uStrF::StrSubst(s, rt::PStr<20>(rt::lit("T FREIGHTER")), rt::PStr<20>(rt::lit("T")));
    uStrF::StrSubst(s, rt::PStr<20>(rt::lit("SUPER-")), rt::PStr<20>(rt::lit("")));
    uStrF::StrSubst(s, rt::PStr<20>(rt::lit(" LIGHT")), rt::PStr<20>(rt::lit("")));
    if (rt::as<u8>(s) > 18) {
      uStrF::StrSubst(s, rt::PStr<20>(rt::lit("CRUISER")), rt::PStr<20>(rt::lit("CR.")));
      uStrF::StrSubst(s, rt::PStr<20>(rt::lit("CARRIER")), rt::PStr<20>(rt::lit("CARR.")));
      uStrF::StrSubst(s, rt::PStr<20>(rt::lit("DESTROYER")), rt::PStr<20>(rt::lit("DS.")));
      uStrF::StrSubst(s, rt::PStr<20>(rt::lit("FRIGATE")), rt::PStr<20>(rt::lit("FR.")));
      uStrF::StrSubst(s, rt::PStr<20>(rt::lit("TRANSPORT")), rt::PStr<20>(rt::lit("TR.")));
      uStrF::StrSubst(s, rt::PStr<20>(rt::lit("BASESHIP")), rt::PStr<20>(rt::lit("BS.")));
      uStrF::StrSubst(s, rt::PStr<20>(rt::lit("SHIP")), rt::PStr<20>(rt::lit("SH.")));
    }
  }
  if (rt::as<u8>(s) > 18) {
    rt::as<u8>(s) = 18;
  }
  while (rt::as<u8>(s) < 18) {
    rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" ")));
  }
}

void StartLog(const rt::PStr<255>& what) {
  rt::Text f;
  double t;
  rt::PStr<12> s;
  t = uSysUtils::Now() * 86400.0;
  rt::assign(f, rt::lit("VPA64START.LOG"));
  rt::iochk();
  if (uVPAData::pc.StartT0 == 0.0) {
    uVPAData::pc.StartT0 = uTPCompat::c.StartLogT0;
  }
  // 4.1.73: same clock as TPCompat.EarlyLog
  if (uVPAData::pc.StartT0 == 0.0) {
    uVPAData::pc.StartT0 = t;
    rt::rewrite(f);
  } else {
    rt::append(f);
    if (rt::ioresult() != 0) {
      rt::rewrite(f);
    }
  }
  if (rt::ioresult() != 0) {
    return;
  }
  rt::str(rt::fr(t - uVPAData::pc.StartT0, 7, 2), s);
  rt::writeln(f, {rt::fs(rt::sv(s)), rt::fs(rt::lit(" s  ")), rt::fs(rt::sv(what))});
  rt::close(f);
  if (rt::ioresult() != 0) {
    ;
  }
  if (uVPAData::c.StartShow) {
    uptcgraph::SetViewPort(0, 0, uptcgraph::GetMaxX(), uptcgraph::GetMaxY(), uptcgraph::ClipOn);
    uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Black);
    uptcgraph::Bar(0, 460, uScreen::SMX, 479);
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(4, 466, rt::cat(rt::lit("VPA64 starting: "), rt::sv(what), rt::lit(" ...")));
  }
}

// ---- 4.1.73 (a2): PHost options per player ----
i32 PlCfg(const uVPAData::IArr11& a, i32 sc, i16 pl) {
  i32 PlCfg_r;
  if (uVPAData::c.PHOST && !uVPAData::v.Addon.NU && pl >= 1 && pl <= 11) {
    PlCfg_r = a[pl];
  } else {
    PlCfg_r = sc;
  }
  return PlCfg_r;
}

// 4.1.85: planets.nu can have a race more than once: the number of a player is no longer his race.
// THost and PHost: unchanged, the number itself.
i16 NuR(i16 o) {
  i16 NuR_r;
  if (uVPAData::v.Addon.NU && o >= 1 && o <= uVPAData::NUM_RACES) {
    NuR_r = uVPAData::c.Race[o];
  } else {
    NuR_r = o;
  }
  return NuR_r;
}

i32 PlOwn(const uVPAData::IArr11& a) {
  i32 PlOwn_r;
  if (uVPAData::v.player >= 1 && uVPAData::v.player <= 11) {
    PlOwn_r = a[uVPAData::v.player];
  } else {
    PlOwn_r = a[1];
  }
  return PlOwn_r;
}

// ---- 4.1.73 (a2): battle order, derived from PCC2ng game/battleorderrule.cpp and
// game/spec/friendlycodelist.cpp (isNumeric), (C) Stefan Reuther & contributors ----
Bool FCodeNumeric(const uVPAData::fcstr& fc, i16& n) {
  i16 i;
  i16 e;
  i16 a;
  Bool neg;
  Bool ph;
  Bool FCodeNumeric_r;
  FCodeNumeric_r = false;
  n = 1000;
  ph = uVPAData::c.PHOST && !uVPAData::v.Addon.NU;
  i = 1;
  e = 3;
  if (ph && ((rt::empty(uVPAData::v.PHOSTver) || rt::cmp(rt::sv(uVPAData::v.PHOSTver), rt::lit("4.0h")) >= 0) || (rt::cmp(rt::sv(uVPAData::v.PHOSTver), rt::lit("4")) < 0 && rt::cmp(rt::sv(uVPAData::v.PHOSTver), rt::lit("3.4j")) >= 0))) {
    // space padded codes (PHost 4.0h, 3.4j)
    while (e >= 1 && fc[e] == ' ') {
      --e;
    }
    while (i <= e && fc[i] == ' ') {
      ++i;
    }
    if (i > e) {
      return FCodeNumeric_r;
    }
  }
  neg = uAuxF::No;
  if (ph && (rt::empty(uVPAData::v.PHOSTver) || rt::cmp(rt::sv(uVPAData::v.PHOSTver), rt::lit("2.9")) >= 0) && fc[i] == '-') {
    // negative codes (PHost 2.9)
    neg = uAuxF::Yes;
    ++i;
    if (i > e) {
      return FCodeNumeric_r;
    }
  }
  a = 0;
  while (i <= e) {
    if (!rt::in(fc[i], {{'0','9'}})) {
      return FCodeNumeric_r;
    }
    a = a * 10 + fc[i] - 48;
    ++i;
  }
  if (neg) {
    n = -a;
  } else {
    n = a;
  }
  FCodeNumeric_r = true;
  return FCodeNumeric_r;
}

i16 ShipBattleOrder(const uVPAData::fcstr& fc, Bool kill, Bool armed, Bool enemy, Bool fuel) {
  i16 n;
  i16 ShipBattleOrder_r;
  if (!uVPAData::FCodeNumeric(fc, n)) {
    n = 1000;
  }
  if (uVPAData::c.PHOST && !uVPAData::v.Addon.NU) {
    if (n == 1000) {
      if (kill) {
        n = 1000;
      } else if (armed) {
        n = 1002;
      } else {
        n = 1004;
      }
    }
  } else {
    if (!fuel) {
      n = 1000;
    }
    if (n == 1000) {
      if (!kill) {
        n += 10;
      }
      if (!enemy) {
        n += 5;
      }
    }
  }
  ShipBattleOrder_r = n;
  return ShipBattleOrder_r;
}

i16 PlanetBattleOrder(const uVPAData::fcstr& fc, Bool defense) {
  i16 n;
  i16 PlanetBattleOrder_r;
  PlanetBattleOrder_r = -1;
  if (!(uVPAData::c.PHOST && !uVPAData::v.Addon.NU)) {
    return PlanetBattleOrder_r;
  }
  if (rt::cmp(rt::sv(fc), rt::lit("ATT")) == 0 || rt::cmp(rt::sv(fc), rt::lit("NUK")) == 0) {
    n = 0;
  } else if (!uVPAData::FCodeNumeric(fc, n)) {
    if (defense) {
      n = 1001;
    } else {
      n = 1003;
    }
  }
  PlanetBattleOrder_r = n;
  return PlanetBattleOrder_r;
}

i16 PlanetBattleOrderAt(i16 x, i16 y) {
  i16 i;
  i16 PlanetBattleOrderAt_r;
  PlanetBattleOrderAt_r = -1;
  if (uVPAData::v.TTurn == nullptr || !(uVPAData::c.PHOST && !uVPAData::v.Addon.NU)) {
    return PlanetBattleOrderAt_r;
  }
  {
    auto& w41 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    for (rt::Up f86(i, 1, uVPAData::NUM_PLANETS); f86.go; f86.next()) {
      if (w41.xyplan[i][1] == x && w41.xyplan[i][2] == y && x != -1) {
        if (w41.planet[i] != nullptr && rt::cmp(rt::sv(rt::nn(w41.planet[i])->fcode), rt::lit("\377\377\377")) != 0 && rt::nn(w41.planet[i])->defense >= 0) {
          PlanetBattleOrderAt_r = uVPAData::PlanetBattleOrder(rt::nn(w41.planet[i])->fcode, rt::nn(w41.planet[i])->defense > 0);
        }
        return PlanetBattleOrderAt_r;
      }
    }
  }
  return PlanetBattleOrderAt_r;
}

// the key of the ship list "battle order" (lower first):
// PHost: numeric friendly code 1000+fc (blue: before the planet at this place,
// green: after it), Kill mission 2000+id, armed 3000+id, unarmed 4000+id (as
// the host: 1000/1002/1004), no fuel 5000+id;
// THost: as before, but only three digits 000..999 are numeric (no sign)
void BattleOrderSortKey(uVPAData::SRec* s, uVPAData::ShipSortRecord& r, i16 pb) {
  i16 fc;
  Bool armed;
  Bool kill;
  Bool num;
  {
    auto& w42 = (*rt::nn(s));
    if (w42.fuel != -1 && w42.mission != -1 && w42.enemy != -1 && rt::cmp(rt::sv(w42.fcode), rt::lit("\377\377\377")) != 0) {
      armed = (w42.weapons > 0 || w42.bays > 0) || w42.launchers > 0;
      kill = w42.mission == 4;
      num = uVPAData::FCodeNumeric(w42.fcode, fc) && fc >= -99 && fc <= 999;
      if (uVPAData::c.PHOST && !uVPAData::v.Addon.NU) {
        if (w42.fuel <= 0) {
          r.Key = r.Id + 5000;
          r.Icon = uVPAData::mrkCross;
          r.Color = uVPAData::COLOR_SHIP_NO_FUEL;
        } else if (num) {
          r.Key = fc + 1000;
          if (!armed) {
            r.Icon = uVPAData::mrkRhombe;
            r.Color = uVPAData::COLOR_SHIP_PASSIVE;
          } else if ((pb >= 0 && fc < pb) || (pb < 0 && fc < 0)) {
            r.Icon = uVPAData::mrkCircle;
            r.Color = uVPAData::COLOR_SHIP_BEFORE_PLANET;
          } else {
            r.Icon = uVPAData::mrkCircle;
            r.Color = uVPAData::COLOR_SHIP_AFTER_PLANET;
          }
        } else if (kill) {
          r.Key = r.Id + 2000;
          r.Icon = uVPAData::mrkCircle;
          r.Color = uVPAData::COLOR_SHIP_NO_FC;
        } else if (armed) {
          r.Key = r.Id + 3000;
          r.Icon = uVPAData::mrkRhombe;
          r.Color = uVPAData::COLOR_SHIP_NO_FIGHT;
        } else {
          r.Key = r.Id + 4000;
          r.Icon = uVPAData::mrkRhombe;
          r.Color = uVPAData::COLOR_SHIP_PASSIVE;
        }
      } else if (w42.fuel <= 0) {
        r.Key = r.Id + 5000;
        r.Icon = uVPAData::mrkCross;
        r.Color = uVPAData::COLOR_SHIP_NO_FUEL;
      } else if (!armed) {
        r.Key = r.Id + 4000;
        r.Icon = uVPAData::mrkRhombe;
        r.Color = uVPAData::COLOR_SHIP_PASSIVE;
      } else if (!(w42.mission == 4 || w42.enemy != 0)) {
        r.Key = r.Id + 3000;
        r.Icon = uVPAData::mrkRhombe;
        r.Color = uVPAData::COLOR_SHIP_NO_FIGHT;
      } else if (num) {
        r.Key = fc + 1000;
        r.Icon = uVPAData::mrkCircle;
        r.Color = uVPAData::COLOR_SHIP_AFTER_PLANET;
      } else {
        r.Key = r.Id + 2000;
        r.Icon = uVPAData::mrkCircle;
        r.Color = uVPAData::COLOR_SHIP_NO_FC;
      }
    } else {
      r.Key = r.Id + 6000;
    }
  }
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
