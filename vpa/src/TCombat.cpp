// Part of GodPlanets. First version translated from vpa64/src/vpa/tcombat.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include "TCombat.h"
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
namespace uTCombat {
V_ v;
C_ c;
constexpr int SY = 146;
constexpr int SR = 30;
constexpr int BR = 2;
constexpr int LY = 416;
constexpr int LN = 4;
constexpr int TN = 10;
constexpr int TR = 5;
constexpr int TY = 391;
constexpr int FR = 7;
constexpr int ER = 3;
constexpr int DDelay = 5;
constexpr int BeamSoundBase = 256;
constexpr int TorpSoundBase = 1000;
constexpr int LemmiThemeLen = 120;
constexpr int bshY = 306;
constexpr int bdaY = 322;
constexpr int bcrY = 338;
constexpr int bamY = 354;
constexpr int RLen = 5537;
constexpr int RSize = 5330;
constexpr int POffs = 5300;
constexpr int pvMaxFtr = 50;
constexpr int pvMaxWpn = 20;
using ImArr = rt::Arr<rt::Arr<u8,0,103>,0,103>;
using BArr = rt::Arr<u8,0,12000>;
using _BArr = uTCombat::BArr*;
void Delay(u16 ms);
i32 VRound(double x);
void GetStep();
i16 RND(i16 k1, i16 k2);
void Lemmings(uVPAData::LRtype lr);
void Blast(i16 x, i16 y);
void Gauge(i16 bX, i16 bY, u8 c_, i16 x1, i16 x2);
void DrawShield(uVPAData::LRtype lr, Bool draw);
void Hit(uVPAData::LRtype lr, i16 damg, i16 kill);
void Beam(i16 x1, i16 y1, i16 x2, i16 y2, i16 c_, i16 sn);
void Fighter(i16 i, i16 x, i16 h, i16 c_);
void Laser(uVPAData::LRtype lr, i16 i);
void Launcher(uVPAData::LRtype lr, i16 i);
void Torpedo(i16 x1, i16 y1, i16 x2, i16 y2, i16 c_, i16 sn);
void FireBeam(uVPAData::LRtype lr, i16 n);
void FireAFB(uVPAData::LRtype lr, i16 n);
void FireTorpedo(uVPAData::LRtype lr, u8 n);
void LaunchFighter(uVPAData::LRtype lr);
void MoveFighters();
void RechargeLasers(uVPAData::LRtype lr);
void Battle();
void AnalysePic(uVPAData::LRtype lr, u8 pic);
i16 pvSX(i32 m);
uVPAData::LRtype pvLR(uPVCRALG::TVcrSide side);
i16 pvFY(uPVCRALG::TVcrSide side, i16 track);
rt::PStr<255> pvFmt1(i32 t, u8 w);
void pvDrawFighter(i16 x, i16 y, i16 h, i16 c_);
void pvPutShip(uVPAData::LRtype lr);
void pvRefreshAmmo(uPVCRALG::TVcrSide side);
void pvRefreshGauges(uPVCRALG::TVcrSide side);
void pvShipPoint(uVPAData::LRtype lr, i16& px, i16& py);
void pvStartFighter(uPVCRALG::TVcrSide side, i16 track);
void pvLandFighter(uPVCRALG::TVcrSide side, i16 track);
void pvKillFighter(uPVCRALG::TVcrSide side, i16 track);
void pvFireBeam(uPVCRALG::TVcrSide side, i16 track, i16 target, i16 hit, i16 damage, i16 kill);
void pvFireTorpedo(uPVCRALG::TVcrSide side, i16 hit, i16 launcher);
void pvKillObject(uPVCRALG::TVcrSide side);
void pvUpdateBeam(uPVCRALG::TVcrSide side, i16 id);
void pvUpdateLauncher(uPVCRALG::TVcrSide side, i16 id);
void pvDrawWeapons();
void pvUpdateShips();
void pvUpdateFighters();
#pragma pack(push,1)
struct PV {
  void* rbuf;
  uTCombat::ImArr* buf;
  rt::Arr<i16,0,1> x;
  rt::Arr<i16,0,1> y;
  rt::Arr<i16,0,1> szx;
  rt::Arr<i16,0,1> szy;
  rt::Arr<rt::Arr<rt::Arr<u8,1,2>,1,20>,0,1> las;
  rt::Arr<u8,0,1> nlas;
  rt::Arr<rt::Arr<rt::Arr<u8,1,2>,1,20>,0,1> ftr;
  rt::Arr<i16,1,20> fy;
  rt::PStr<79> s;
  u16 x01;
  u16 y01;
  u16 x02;
  u16 y02;
  rt::Arr<rt::Arr<i16,1,20>,0,1> aa;
  rt::Arr<rt::Arr<i16,1,20>,0,1> dd;
  rt::Arr<rt::Arr<i16,1,20>,0,1> bb;
  rt::Arr<rt::Arr<i16,1,20>,0,1> cc;
  rt::Arr<i16,0,1> shpw;
  rt::Arr<i16,0,1> dam;
  rt::Arr<i16,0,1> crew;
  rt::Arr<i16,0,1> race;
  rt::Arr<i16,0,1> pic;
  rt::Arr<i16,0,1> wl;
  rt::Arr<i16,0,1> weaps;
  rt::Arr<i16,0,1> bays;
  rt::Arr<i16,0,1> tl;
  rt::Arr<i16,0,1> tfn;
  rt::Arr<i16,0,1> tf;
  rt::Arr<i16,0,1> launs;
  rt::Arr<i16,0,1> shld;
  rt::Arr<rt::PStr<20>,0,1> name;
  i16 planet;
  rt::Arr<i16,0,1> SX;
  i16 Dist;
  u16 r;
  i16 i;
  i16 n;
  i16 rr;
  uVPAData::LRtype lr;
  Bool Show;
  Bool Beep;
  Bool KeyStop;
  Bool SingleStep;
  i16 bexpl0;
  i16 bkill0;
  i16 texpl0;
  i16 tkill0;
  rt::Arr<rt::Arr<i16,0,49>,0,1> pvFX;
  rt::Arr<rt::Arr<i16,0,49>,0,1> pvFH;
  rt::Arr<Bool,0,1> pvDead;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  u8 WAIT = 25;
  rt::Arr<u8,0,1> TX = {{13, 53}};
  rt::Arr<u8,0,47> VCRpal = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 12, 12, 55, 58, 0, 0, 11, 11, 11, 60, 0, 59, 57, 57, 
        57}};
  rt::Arr<u8,0,47> PLpal = {{0, 0, 0, 24, 0, 1, 31, 21, 22, 34, 24, 29, 28, 23, 32, 18, 14, 9, 37, 3, 18, 42, 42, 42, 20, 22, 19, 0, 62, 0, 12, 12, 55, 17, 17, 17, 58, 0, 0, 11, 
        11, 11, 60, 0, 59, 57, 57, 57}};
  rt::Arr<rt::Arr<rt::Arr<u8,1,52>,0,1>,0,7> Lemming = {{
        {{
        {{7, 0, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 60, 0, 60, 60, 56, 8, 56, 56, 28, 28, 28, 28, 24, 24, 8, 8, 24, 24, 8, 8, 24, 24, 8, 8, 24, 24, 0, 0, 56, 56, 32, 
        32, 24, 24, 24, 24, 0, 0, 0, 0}}, 
        {{7, 0, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 60, 0, 60, 60, 28, 16, 28, 28, 56, 56, 56, 56, 24, 24, 16, 16, 24, 24, 16, 16, 24, 24, 16, 16, 24, 24, 0, 0, 28, 
        28, 4, 4, 24, 24, 24, 24, 0, 0, 0, 0}}}}, 
        {{
        {{7, 0, 11, 0, 0, 0, 0, 0, 20, 0, 20, 20, 56, 0, 56, 56, 56, 8, 56, 56, 28, 28, 28, 28, 24, 24, 16, 16, 56, 56, 32, 32, 58, 58, 34, 34, 26, 26, 2, 2, 52, 
        52, 4, 4, 48, 48, 48, 48, 0, 0, 0, 0}}, 
        {{7, 0, 11, 0, 0, 0, 0, 0, 40, 0, 40, 40, 28, 0, 28, 28, 28, 16, 28, 28, 56, 56, 56, 56, 24, 24, 8, 8, 28, 28, 4, 4, 92, 92, 68, 68, 88, 88, 64, 64, 44, 
        44, 32, 32, 12, 12, 12, 12, 0, 0, 0, 0}}}}, 
        {{
        {{7, 0, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 40, 0, 40, 40, 56, 0, 56, 56, 24, 8, 24, 24, 28, 28, 28, 28, 56, 56, 48, 48, 56, 56, 32, 32, 124, 124, 96, 96, 60, 
        60, 0, 0, 102, 102, 102, 102, 0, 0, 0, 0}}, 
        {{7, 0, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 20, 0, 20, 20, 28, 0, 28, 28, 24, 16, 24, 24, 56, 56, 56, 56, 28, 28, 12, 12, 28, 28, 4, 4, 62, 62, 6, 6, 60, 60, 
        0, 0, 102, 102, 102, 102, 0, 0, 0, 0}}}}, 
        {{
        {{7, 0, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 24, 0, 24, 24, 60, 8, 60, 60, 60, 28, 60, 60, 24, 24, 16, 16, 24, 24, 16, 16, 56, 56, 32, 32, 24, 24, 0, 0, 124, 
        124, 64, 64, 76, 76, 76, 76, 0, 0, 0, 0}}, 
        {{7, 0, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 24, 0, 24, 24, 60, 16, 60, 60, 60, 56, 60, 60, 24, 24, 8, 8, 24, 24, 8, 8, 28, 28, 4, 4, 24, 24, 0, 0, 62, 62, 2, 
        2, 50, 50, 50, 50, 0, 0, 0, 0}}}}, 
        {{
        {{7, 0, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 60, 0, 60, 60, 56, 8, 56, 56, 60, 28, 60, 60, 24, 24, 16, 16, 24, 24, 8, 8, 24, 24, 16, 16, 24, 24, 0, 0, 56, 56, 
        32, 32, 24, 24, 24, 24, 0, 0, 0, 0}}, 
        {{7, 0, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 60, 0, 60, 60, 28, 16, 28, 28, 60, 56, 60, 60, 24, 24, 8, 8, 24, 24, 16, 16, 24, 24, 8, 8, 24, 24, 0, 0, 28, 28, 
        4, 4, 24, 24, 24, 24, 0, 0, 0, 0}}}}, 
        {{
        {{7, 0, 11, 0, 0, 0, 0, 0, 20, 0, 20, 20, 56, 0, 56, 56, 56, 8, 56, 56, 28, 28, 28, 28, 24, 24, 16, 16, 24, 24, 8, 8, 26, 26, 10, 10, 26, 26, 2, 2, 52, 
        52, 4, 4, 48, 48, 48, 48, 0, 0, 0, 0}}, 
        {{7, 0, 11, 0, 0, 0, 0, 0, 40, 0, 40, 40, 28, 0, 28, 28, 28, 16, 28, 28, 56, 56, 56, 56, 24, 24, 8, 8, 24, 24, 16, 16, 88, 88, 80, 80, 88, 88, 64, 64, 
        44, 44, 32, 32, 12, 12, 12, 12, 0, 0, 0, 0}}}}, 
        {{
        {{7, 0, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 40, 0, 40, 40, 56, 0, 56, 56, 24, 8, 24, 24, 28, 28, 28, 28, 24, 24, 8, 8, 24, 24, 8, 8, 28, 28, 4, 4, 60, 60, 0, 
        0, 102, 102, 102, 102, 0, 0, 0, 0}}, 
        {{7, 0, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 20, 0, 20, 20, 28, 0, 28, 28, 24, 8, 24, 24, 56, 56, 56, 56, 24, 24, 16, 16, 24, 24, 16, 16, 56, 56, 32, 32, 60, 
        60, 0, 0, 102, 102, 102, 102, 0, 0, 0, 0}}}}, 
        {{
        {{7, 0, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 24, 0, 24, 24, 60, 8, 60, 60, 60, 28, 60, 60, 24, 24, 16, 16, 24, 24, 16, 16, 24, 24, 8, 8, 24, 24, 0, 0, 124, 
        124, 64, 64, 76, 76, 76, 76, 0, 0, 0, 0}}, 
        {{7, 0, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 24, 0, 24, 24, 60, 16, 60, 60, 60, 56, 60, 60, 24, 24, 8, 8, 24, 24, 8, 8, 24, 24, 16, 16, 24, 24, 0, 0, 62, 62, 
        2, 2, 50, 50, 50, 50, 0, 0, 0, 0}}}}}};
  rt::Arr<i16,0,10> BeamSound = {{1760, 1440, 1152, 896, 672, 480, 320, 192, 96, 32, 0}};
  rt::Arr<i16,0,10> TorpSound = {{1760, 1440, 1152, 896, 672, 480, 320, 192, 96, 32, 0}};
  rt::Arr<i16,64,72> ToneFreq = {{233, 465, 493, 277, 310, 348, 391, 414, 522}};
  rt::Arr<Char,1,120> LemmiTheme = rt::tochars<rt::Arr<Char,1,120>>(rt::lit("D.,F,@D.,@.,D.,F,DE.,A.,E.,F,GA,,.,GF.,E,DE.,@.,D.,F.@D.,@.,D.,FEDE.,,,,H.,G.EF.,A.AE.,F.FD,.,,,H.,GFEF.,A.AE.,F.FD,.,,,"));
  rt::Arr<u8,0,1> bclr = {{uTCombat::_Green, uTCombat::_Yellow}};
  rt::Arr<i16,0,1> barX = {{100, 420}};
  rt::Arr<i16,1,119> Rand = {{411, 357, 534, 387, 227, 197, 406, 449, 728, 39, 467, 133, 708, 893, 7, 693, 760, 826, 43, 154, 495, 632, 776, 866, 523, 468, 660, 327, 40, 367, 625, 
        607, 879, 280, 616, 580, 252, 604, 288, 665, 152, 12, 984, 782, 809, 57, 361, 459, 882, 138, 985, 764, 817, 752, 239, 958, 789, 682, 43, 712, 539, 243, 
        427, 867, 751, 166, 122, 572, 779, 955, 562, 870, 513, 622, 638, 357, 128, 43, 730, 223, 575, 280, 471, 262, 426, 765, 989, 945, 878, 840, 550, 9, 139, 
        566, 323, 608, 760, 208, 306, 604, 100, 121, 303, 699, 448, 918, 609, 103, 803, 706, 132, 612, 439, 696, 33, 395, 312, 167, 741}};
};
#pragma pack(pop)
static PC pc;

// 4.1.71: PVCRALG
// 4.0a13: every wait of the combat animation is a quarter of the DOS value and
// exact (PreciseDelay); hides Delay of unit AuxF inside this unit
void Delay(u16 ms) {
  if (uTCombat::c.AtOnce) {
    return;
  }
  uTPCompat::PreciseDelay((double)ms / 4.0);
}

// 1.0.51: the last picture stays until a key; Space plays the fight if only the result was shown
static void EndWait() {
  if (uTCombat::c.AtOnce) {
    uScreen::c.TextAttr = uptcgraph::White;
    uScreen::WriteXY(31, 29, rt::PStr<255>(rt::lit("Space: play the fight")));
  }
  uTCombat::c.EndKey = uKeyboard::ReadKey();
}

// 4.0a13: rounding of the combat formulas.  THost and PHost round a half to the
// even number (as Round does), planets.nu rounds a half up.
i32 VRound(double x) {
  i32 r;
  i32 VRound_r;
  if (uVPAData::v.Addon.NU) {
    r = rt::trunc_(x + 0.5);
    if (x + 0.5 < 0.0 && (double)r != x + 0.5) {
      --r;
    }
    // floor for negative values
    VRound_r = r;
  } else {
    VRound_r = rt::round_(x);
  }
  return VRound_r;
}

void convertImage(void* sr, rt::Open<u8> dst) {
  uTCombat::BArr* src;
  u16 width;
  u16 height;
  u16 length;
  u16 i;
  u16 j;
  u16 period;
  u16 k;
  u16 kk;
  src = (uTCombat::BArr*)sr;
  rt::move(sr, &dst, 4);
  width = (*rt::nn(src))[0] + 1 + (*rt::nn(src))[1] * 256;
  height = (*rt::nn(src))[2] + 1 + (*rt::nn(src))[3] * 256;
  length = (i64)width * height;
  period = width / 8;
  if (width % 8 > 0) {
    ++period;
  }
  i = 4;
  j = 4;
  while (j < (i64)width * height + 4) {
    k = 0;
    for (rt::Up f1(kk, 1, width); f1.go; f1.next()) {
      if (k < 8) {
        ++k;
      } else {
        k = 1;
        ++i;
      }
      if (j + (kk - 1) > length - 1 + 4) {
        break;
      }
      dst[j + (kk - 1)] = rt::shr64((*rt::nn(src))[i] & rt::shrs(256, k), 8 - k) * 8 + rt::shr64((*rt::nn(src))[i + period] & rt::shrs(256, k), 8 - k) * 4 + rt::shr64((*rt::nn(src))[i + period * 2] & rt::shrs(256, k), 8 - k) * 2 + rt::shr64((*rt::nn(src))[i + period * 3] & rt::shrs(256, k), 8 - k);
    }
    j += width;
    i += period * 3 + 1;
  }
}

void GetStep() {
  u16 ch;
  if (uTCombat::pv.SingleStep) {
    ch = uKeyboard::ReadKey();
    if (ch == 13 || ch == 27) {
      uTCombat::pv.SingleStep = uAuxF::Off;
    }
  }
}

i16 RND(i16 k1, i16 k2) {
  i16 RND_r;
  // Writeln('RND:  r=',r,' k1=',k1,' k2=',k2);
  ++uTCombat::pv.r;
  if (uTCombat::pv.r > 119) {
    uTCombat::pv.r = 1;
  }
  uTCombat::pv.rr = rt::trunc_((double)((i32)uTCombat::pc.Rand[uTCombat::pv.r] * (k2 - k1)) / 1000.0 + 0.5 + (double)k1);
  // Writeln(rr);
  RND_r = uTCombat::pv.rr;
  return RND_r;
}

void Lemmings(uVPAData::LRtype lr) {
  i16 x1;
  i16 x2;
  i16 y1;
  i16 y2;
  i16 xl;
  i16 yl;
  i16 dxl;
  i16 ddy;
  i16 n;
  float dyl;
  u8 i;
  rt::Arr<i16,0,1> xs;
  rt::Arr<i16,0,1> ys;
  rt::Arr<i16,0,1> yy;
  rt::Arr<i16,0,1> dy;
  uVPAData::LRtype l;
  uVPAData::LRtype nl;
  u8 gc;
  u8 bc;
  u8 theme;
  Char tone;
  for (rt::Up f2(l, uVPAData::Left, uVPAData::Right); f2.go; f2.next()) {
    n = 1;
    ys[l] = uTCombat::pv.ftr[l][1][2];
    for (rt::Up f3(i, 1, 20); f3.go; f3.next()) {
      if (uTCombat::pv.ftr[l][i][2] < ys[l]) {
        ys[l] = uTCombat::pv.ftr[l][i][2];
        n = i;
      }
    }
    xs[l] = uTCombat::pv.x[l] + uTCombat::pv.ftr[l][n][1];
    ys[l] += uTCombat::pv.y[l] - 1;
  }
  yy[uVPAData::Left] = 30;
  yy[uVPAData::Right] = 30;
  dy[uVPAData::Left] = 2;
  dy[uVPAData::Right] = 2;
  ddy = -7;
  uptcgraph::SetWriteMode(uptcgraph::XORPut);
  uptcgraph::SetColor(uptcgraph::White);
  do {
    uptcgraph::Line(xs[uVPAData::Left], yy[uVPAData::Left], xs[uVPAData::Right], yy[uVPAData::Right]);
    uTCombat::Delay(13);
    if (uKeyboard::KeyPressed()) {
      uptcgraph::SetWriteMode(uptcgraph::NormalPut);
      return;
    }
    uptcgraph::Line(xs[uVPAData::Left], yy[uVPAData::Left], xs[uVPAData::Right], yy[uVPAData::Right]);
    for (rt::Up f4(l, uVPAData::Left, uVPAData::Right); f4.go; f4.next()) {
      nl = (uVPAData::LRtype)((u8)l ^ 1);
      if (yy[l] >= ys[l] && dy[nl] > 0) {
        dy[l] = ddy;
        ++ddy;
        yy[nl] += 2;
      }
      if (dy[l] < 2) {
        ++dy[l];
      }
      if (yy[l] < ys[l] || dy[l] < 0) {
        yy[l] += dy[l];
      }
    }
  } while (!(yy[uVPAData::Left] >= ys[uVPAData::Left] && yy[uVPAData::Right] >= ys[uVPAData::Right]));
  uptcgraph::Line(xs[uVPAData::Left], ys[uVPAData::Left], xs[uVPAData::Right], ys[uVPAData::Right]);
  uptcgraph::SetWriteMode(uptcgraph::NormalPut);
  x1 = xs[(uVPAData::LRtype)((u8)lr ^ 1)];
  x2 = xs[lr];
  y1 = ys[(uVPAData::LRtype)((u8)lr ^ 1)];
  y2 = ys[lr];
  dxl = uAuxF::IIF(x2 > x1, 1, -1);
  dyl = (float)rt::fdiv((double)(y2 - y1), (double)rt::abs64(x2 - x1));
  xl = x1;
  n = 0;
  gc = 1;
  bc = 1;
  theme = 0;
  do {
    --gc;
    if (gc == 0) {
      yl = y1 + rt::round_((double)(dyl * (float)n));
      if (uVPAData::c.useSVGA) {
        if (lr == uVPAData::Left) {
          uTCombat::convertImage((void*)&uTCombat::pc.Lemming[7 - (xl & 7)][uVPAData::Right], rt::open(uTCombat::v.img256));
          uScreen::PortPutPic(xl - 4, yl - 11, (void*)&uTCombat::v.img256, uptcgraph::NormalPut);
        } else {
          uTCombat::convertImage((void*)&uTCombat::pc.Lemming[xl & 7][uVPAData::Left], rt::open(uTCombat::v.img256));
          uScreen::PortPutPic(xl - 4, yl - 11, (void*)&uTCombat::v.img256, uptcgraph::NormalPut);
        }
      } else if (lr == uVPAData::Left) {
        uScreen::PortPutPic(xl - 4, yl - 11, (void*)&uTCombat::pc.Lemming[7 - (xl & 7)][uVPAData::Right], uptcgraph::NormalPut);
      } else {
        uScreen::PortPutPic(xl - 4, yl - 11, (void*)&uTCombat::pc.Lemming[xl & 7][uVPAData::Left], uptcgraph::NormalPut);
      }
      uptcgraph::Line(xs[uVPAData::Left], ys[uVPAData::Left], xs[uVPAData::Right], ys[uVPAData::Right]);
      xl += dxl;
      ++n;
      gc = 2;
    }
    if (uTCombat::pv.Beep) {
      --bc;
      if (bc == 0) {
        bc = 3;
        ++theme;
        if (theme > uTCombat::LemmiThemeLen) {
          theme = 1;
        }
        tone = uTCombat::pc.LemmiTheme[theme];
        if (tone != ',') {
          if (tone == '.') {
            uAuxF::NoSound();
          } else {
            uAuxF::Sound(uTCombat::pc.ToneFreq[tone]);
          }
        }
      }
    }
    uTCombat::Delay(50);
  } while (!(uKeyboard::KeyPressed() || xl == x2 + dxl));
  if (uTCombat::pv.Beep) {
    uAuxF::NoSound();
  }
  if (uKeyboard::KeyPressed()) {
    return;
  }
  if (uVPAData::c.useSVGA) {
    uTCombat::convertImage((void*)&uTCombat::pc.Lemming[xl & 7][uVPAData::Left], rt::open(uTCombat::v.img256));
    uScreen::PortPutPic(xl - 4, yl - 11, (void*)&uTCombat::v.img256, uptcgraph::NormalPut);
  } else {
    uScreen::PortPutPic(xl - 4, yl - 11, (void*)&uTCombat::pc.Lemming[xl & 7][uVPAData::Left], uptcgraph::NormalPut);
  }
  uptcgraph::SetFillStyle(1, uptcgraph::Black);
  uptcgraph::Bar(xl - dxl - 4, yl - 11, xl - dxl + 3, yl - 1);
  if (uVPAData::c.useSVGA) {
    uTCombat::convertImage((void*)&uTCombat::pc.Lemming[0][lr], rt::open(uTCombat::v.img256));
    uScreen::PortPutPic(xl - 5 * dxl - 4, yl - 11, (void*)&uTCombat::v.img256, uptcgraph::NormalPut);
  } else {
    uScreen::PortPutPic(xl - 5 * dxl - 4, yl - 11, (void*)&uTCombat::pc.Lemming[0][lr], uptcgraph::NormalPut);
  }
  uptcgraph::Line(xs[uVPAData::Left], ys[uVPAData::Left], xs[uVPAData::Right], ys[uVPAData::Right]);
  uptcgraph::Line(xs[lr], ys[lr], xs[lr], ys[lr] - 15);
  uptcgraph::SetFillStyle(1, uptcgraph::White);
  uptcgraph::Bar(xs[lr], ys[lr] - 25, xs[lr] + 15, ys[lr] - 16);
}

struct EndShow_F {
  uVPAData::LRtype lr;
  Bool destroyed;
  Bool snd;
  i16 xl;
  i16 yl;
  i16 xr;
  i16 yr;
  void* bg;
  i32 size;
  i16 i;
  i16 xx;
  i16 yy;
  Bool sb;
  void Rest(i16 ms) {
    i16 n;
    for (rt::Up f5(n, 1, ms / 20); f5.go; f5.next()) {
      if (!uKeyboard::KeyPressed()) {
        uTPCompat::PreciseDelay(20.0);
      }
    }
  }
  void run() {
    while (uKeyboard::KeyPressed()) {
      if (uKeyboard::ReadKey() == 0) {
        ;
      }
    }
    sb = uTCombat::pv.Beep;
    uTCombat::pv.Beep = snd;
    size = uptcgraph::ImageSize(0, 0, 479, 479);
    rt::getmem(bg, size);
    uptcgraph::GetImage(0, 0, 479, 479, (void*)bg);
    uTCombat::pv.x[uVPAData::Left] = xl + (104 - (*rt::nn(uTCombat::v.img[uVPAData::Left]))[1]) / 2;
    uTCombat::pv.y[uVPAData::Left] = yl + (104 - (*rt::nn(uTCombat::v.img[uVPAData::Left]))[2]) / 2;
    uTCombat::pv.x[uVPAData::Right] = xr + (104 - (*rt::nn(uTCombat::v.img[uVPAData::Right]))[1]) / 2;
    uTCombat::pv.y[uVPAData::Right] = yr + (104 - (*rt::nn(uTCombat::v.img[uVPAData::Right]))[2]) / 2;
    if (destroyed) {
      if (lr == uVPAData::Left) {
        xx = xl;
        yy = yl;
      } else {
        xx = xr;
        yy = yr;
      }
      for (rt::Up f6(i, 1, 14); f6.go; f6.next()) {
        // hits all over the ship
        if (uKeyboard::KeyPressed()) {
          break;
        }
        if (uTCombat::pv.Beep) {
          uAuxF::Sound(100 + rt::random32(500));
        }
        uTCombat::Blast(xx + 20 + rt::random32(64), yy + 25 + rt::random32(54));
        uTPCompat::PreciseDelay(25.0);
      }
      uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Black);
      uptcgraph::Bar(xx, yy, xx + 103, yy + 103);
      uTCombat::LoadPic(lr, uTCombat::ExplPic, uAuxF::No, uAuxF::No, uAuxF::Yes, uAuxF::Yes);
      uTCombat::SetPal();
      if (uVPAData::c.useSVGA) {
        uTCombat::convertImage((void*)(uTCombat::v.img[lr]), rt::open(uTCombat::v.img256));
        uScreen::PortPutPic(xx + (104 - (*rt::nn(uTCombat::v.img[lr]))[1]) / 2, yy + (104 - (*rt::nn(uTCombat::v.img[lr]))[2]) / 2, (void*)&uTCombat::v.img256, uptcgraph::NormalPut);
      } else {
        uScreen::PortPutPic(xx + (104 - (*rt::nn(uTCombat::v.img[lr]))[1]) / 2, yy + (104 - (*rt::nn(uTCombat::v.img[lr]))[2]) / 2, (void*)(uTCombat::v.img[lr]), uptcgraph::NormalPut);
      }
      if (uTCombat::pv.Beep) {
        for (rt::Up f7(i, 1, 60); f7.go; f7.next()) {
          if (uKeyboard::KeyPressed()) {
            break;
          }
          uAuxF::Sound(100 + rt::random32(500));
          uTPCompat::PreciseDelay(5.0);
        }
      }
      if (uTCombat::pv.Beep) {
        uAuxF::NoSound();
      }
      Rest(1200);
    } else {
      uTCombat::Lemmings(lr);
      Rest(900);
    }
    uAuxF::NoSound();
    uptcgraph::SetWriteMode(uptcgraph::NormalPut);
    uptcgraph::PutImage(0, 0, (void*)bg, uptcgraph::NormalPut);
    rt::freemem((void*)bg);
    uTCombat::pv.Beep = sb;
  }
};
void EndShow(uVPAData::LRtype lr, Bool destroyed, Bool snd, i16 xl, i16 yl, i16 xr, i16 yr) {
  EndShow_F f_{lr, destroyed, snd, xl, yl, xr, yr};
  f_.run();
}

void Gauge(i16 bX, i16 bY, u8 c_, i16 x1, i16 x2) {
  x1 = bX - uAuxF::Min(uAuxF::Max(x1, 0), 100);
  x2 = bX - uAuxF::Min(uAuxF::Max(x2, 0), 100);
  if (x1 == x2) {
    return;
  }
  if (x1 < x2) {
    uptcgraph::SetFillStyle(1, uptcgraph::Black);
    uptcgraph::Bar(x1, bY, x2 - 1, bY + 9);
  } else {
    uptcgraph::SetFillStyle(1, c_);
    uptcgraph::Bar(x2, bY, x1 - 1, bY + 9);
  }
}

void DrawShield(uVPAData::LRtype lr, Bool draw) {
  i16 ry;
  i16 a1;
  i16 a2;
  if (uTCombat::pv.shld[lr] <= 0) {
    return;
  }
  ry = uTCombat::pv.szy[lr] / 2 + 10;
  if (lr == uVPAData::Left) {
    a1 = 270;
    a2 = 90;
  } else {
    a1 = 90;
    a2 = 270;
  }
  uptcgraph::SetColor(uAuxF::IIF(draw, uAuxF::IIF(uTCombat::pv.shld[lr] > 60, uTCombat::_Green, uAuxF::IIF(uTCombat::pv.shld[lr] > 25, uTCombat::_Yellow, uTCombat::_Red)), uptcgraph::Black));
  uptcgraph::Ellipse(uTCombat::pv.x[lr] + uAuxF::IIF(lr == uVPAData::Left, uTCombat::pv.szx[lr], -1), uTCombat::pv.y[lr] + ry - 10, a1, a2, 9, ry);
}

void Hit(uVPAData::LRtype lr, i16 damg, i16 kill) {
  i16 j;
  i16 k;
  u8 xs;
  i16 s0;
  i16 d0;
  i16 c0;
  if (uTCombat::pv.Show) {
    s0 = uTCombat::pv.shld[lr];
    d0 = uTCombat::pv.dam[lr];
    c0 = uTCombat::pv.crew[lr];
  }
  xs = 23 + (u8)lr * 40;
  j = uTCombat::VRound((double)uTCombat::pv.shld[lr] - rt::fdiv((double)damg, (double)(uTCombat::pv.shpw[lr] + 1)) * 80.0 - 1.0);
  if (uTCombat::pv.Show && s0 > 0 && j <= 0) {
    uTCombat::DrawShield(lr, uAuxF::Off);
  }
  if (j < 0) {
    uTCombat::pv.shld[lr] = 0;
    j = -j;
    uTCombat::pv.dam[lr] = uTCombat::VRound((double)uTCombat::pv.dam[lr] + rt::fdiv((double)j, (double)(uTCombat::pv.shpw[lr] + 1)) * 80.0 + 1.0);
    if (lr == uVPAData::Right && uTCombat::pv.planet == 1 && uTCombat::pv.wl[uVPAData::Right] > 0 && damg > 1) {
      k = 10 - uTCombat::pv.dam[uVPAData::Right] / 10;
      if (k < uTCombat::pv.wl[uVPAData::Right]) {
        uTCombat::pv.wl[uVPAData::Right] = k;
        if (uTCombat::pv.Show && uTCombat::pv.weaps[uVPAData::Right] > 0 && rt::in(k, {{1,10}})) {
          uScreen::Clear(uTCombat::pc.TX[uVPAData::Right] * 8, 400, uScreen::SRX, 415);
          rt::sassign(uTCombat::pv.s, rt::sv(uVPAData::v.Beams[uTCombat::pv.wl[lr]].name));
          uStrF::Trim(rt::as<rt::PStr<255>>(uTCombat::pv.s));
          uScreen::WriteXY(uTCombat::pc.TX[uVPAData::Right], 25, rt::cat(rt::sv(uStrF::Proper(uTCombat::pv.weaps[uVPAData::Right], rt::PStr<20>(rt::sv(uTCombat::pv.s)))), rt::lit(" ("), rt::sv(uStrF::NStr0(uTCombat::pv.weaps[uVPAData::Right])), rt::lit(")")));
        }
      }
    }
    j = 0;
  }
  if (uTCombat::pv.shld[lr] == 0) {
    if (uTCombat::c.NuCrewDef[lr] > 0 && (lr == uVPAData::Left || uTCombat::pv.planet == 0)) {
      // 4.1.15
      kill = uTCombat::VRound((double)kill * (1.0 - (double)uAuxF::Min(uTCombat::c.NuCrewDef[lr], 100) / 100.0));
    }
    if (lr == uVPAData::Left || uTCombat::pv.planet == 0) {
      uTCombat::pv.crew[lr] = uTCombat::VRound((double)uTCombat::pv.crew[lr] - rt::fdiv((double)kill, (double)(uTCombat::pv.shpw[lr] + 1)) * 80.0);
    }
    if (uTCombat::pv.crew[lr] < 0) {
      uTCombat::pv.crew[lr] = 0;
    }
    if (uTCombat::pv.Show && (lr == uVPAData::Left || uTCombat::pv.planet == 0)) {
      rt::str(rt::fi(uTCombat::pv.crew[lr], 4), uTCombat::pv.s);
      uScreen::WriteXY(xs, 21, rt::PStr<255>(rt::sv(uTCombat::pv.s)));
      uTCombat::Gauge(uTCombat::pc.barX[lr], uTCombat::bcrY, uTCombat::_Yellow, c0, uTCombat::pv.crew[lr]);
    }
  }
  uTCombat::pv.shld[lr] = j;
  if (uTCombat::pv.Show) {
    uTCombat::DrawShield(lr, uAuxF::On);
    rt::str(rt::fi(uTCombat::pv.shld[lr], 3), uTCombat::pv.s);
    uScreen::WriteXY(xs, 19, rt::PStr<255>(rt::sv(uTCombat::pv.s)));
    rt::str(rt::fi(uTCombat::pv.dam[lr], 3), uTCombat::pv.s);
    uScreen::WriteXY(xs, 20, rt::PStr<255>(rt::sv(uTCombat::pv.s)));
    uTCombat::Gauge(uTCombat::pc.barX[lr], uTCombat::bshY, uTCombat::_Green, s0, uTCombat::pv.shld[lr]);
    uTCombat::Gauge(uTCombat::pc.barX[lr], uTCombat::bdaY, uTCombat::_Red, d0, uTCombat::pv.dam[lr]);
  }
}

struct Blast_F {
  i16 x;
  i16 y;
  void DrawBlast() {
    uptcgraph::Line(x - uTCombat::ER, y - uTCombat::ER, x + uTCombat::ER, y + uTCombat::ER);
    uptcgraph::Line(x - uTCombat::ER, y + uTCombat::ER, x + uTCombat::ER, y - uTCombat::ER);
    uptcgraph::Line(x, y - uTCombat::ER, x, y + uTCombat::ER);
    uptcgraph::Line(x - uTCombat::ER, y, x + uTCombat::ER, y);
  }
  void run() {
    uptcgraph::SetWriteMode(uptcgraph::XORPut);
    uptcgraph::SetColor(uTCombat::_Red);
    DrawBlast();
    uTCombat::Delay(uTCombat::pc.WAIT);
    DrawBlast();
    uptcgraph::SetWriteMode(uptcgraph::NormalPut);
  }
};
void Blast(i16 x, i16 y) {
  Blast_F f_{x, y};
  f_.run();
}

struct Beam_F {
  i16 x1;
  i16 y1;
  i16 x2;
  i16 y2;
  i16 c_;
  i16 sn;
  i16 i;
  i16 dx;
  i16 dy;
  i16 bs;
  i16 bsi;
  void DrawBeam() {
    uptcgraph::Line(x1 + (i - 1) * dx, y1 + (i - 1) * dy, x1 + i * dx, y1 + i * dy);
  }
  void run() {
    if (!uTCombat::pv.Show) {
      return;
    }
    bs = uTCombat::pc.BeamSound[sn] + uTCombat::BeamSoundBase;
    bsi = bs / 20;
    uptcgraph::SetWriteMode(uptcgraph::XORPut);
    uptcgraph::SetColor(c_);
    dx = (x2 - x1) / uTCombat::LN;
    dy = (y2 - y1) / uTCombat::LN;
    for (rt::Up f8(i, 1, uTCombat::LN); f8.go; f8.next()) {
      if (uTCombat::pv.Beep) {
        uAuxF::Sound(bs - i * bsi);
      }
      DrawBeam();
      uTCombat::Delay(uTCombat::pc.WAIT);
      DrawBeam();
    }
    if (uTCombat::pv.Beep) {
      uAuxF::NoSound();
    }
    uptcgraph::SetWriteMode(uptcgraph::NormalPut);
    uTCombat::Blast(x2, y2);
  }
};
void Beam(i16 x1, i16 y1, i16 x2, i16 y2, i16 c_, i16 sn) {
  Beam_F f_{x1, y1, x2, y2, c_, sn};
  f_.run();
}

void Fighter(i16 i, i16 x, i16 h, i16 c_) {
  if (!uTCombat::pv.Show) {
    return;
  }
  uptcgraph::SetColor(c_);
  rt::as<i16>(i) = uTCombat::pv.fy[i];
  h = h * 2 - 3;
  uptcgraph::Line(x + h, rt::as<i16>(i) - 2, x + h, rt::as<i16>(i) + 2);
  uptcgraph::Line(x + h, rt::as<i16>(i) - 2, x - h, rt::as<i16>(i));
  uptcgraph::Line(x + h, rt::as<i16>(i) + 2, x - h, rt::as<i16>(i));
}

void Laser(uVPAData::LRtype lr, i16 i) {
  i16 y;
  i16 xs;
  if (!uTCombat::pv.Show) {
    return;
  }
  xs = 104 + 320 * (u8)lr;
  y = uTCombat::LY + i * 3;
  uptcgraph::SetLineStyle(0, 0, 2);
  uptcgraph::SetColor(uTCombat::_Red);
  uptcgraph::Line(xs, y, xs + 100, y);
  uptcgraph::SetColor(uTCombat::_Green);
  uptcgraph::Line(xs, y, xs + uTCombat::pv.bb[lr][i], y);
  uptcgraph::SetLineStyle(0, 0, 1);
}

void Launcher(uVPAData::LRtype lr, i16 i) {
  u8 k;
  u8 c_;
  i16 xs;
  if (!uTCombat::pv.Show) {
    return;
  }
  xs = 104 + 320 * (u8)lr;
  c_ = 0;
  if (uTCombat::pv.cc[lr][i] == 1) {
    c_ = uTCombat::_Red;
  }
  if (uTCombat::pv.cc[lr][i] == 15) {
    c_ = uTCombat::_Yellow;
  }
  if (rt::in((u8)uTCombat::pv.cc[lr][i], {{29,29}, {30,30}})) {
    c_ = uTCombat::_Green;
  }
  if (c_ == 0) {
    return;
  }
  uptcgraph::SetColor(c_);
  for (rt::Up f9(k, 1, 4); f9.go; f9.next()) {
    uptcgraph::Circle(xs - uTCombat::TR + i * uTCombat::TR * 2, uTCombat::TY, k);
  }
}

struct Torpedo_F {
  i16 x1;
  i16 y1;
  i16 x2;
  i16 y2;
  i16 c_;
  i16 sn;
  i16 i;
  i16 xx;
  i16 yy;
  i16 ts;
  i16 tsi;
  void DrawTorp() {
    uptcgraph::SetColor(uTCombat::_Red);
    uptcgraph::Line(xx - uTCombat::TR, yy, xx + uTCombat::TR, yy);
    uptcgraph::SetColor(c_);
    uptcgraph::Line(xx - uTCombat::TR + 2, yy - 1, xx + uTCombat::TR - 2, yy - 1);
    uptcgraph::Line(xx - uTCombat::TR + 2, yy + 1, xx + uTCombat::TR - 2, yy + 1);
  }
  void run() {
    if (!uTCombat::pv.Show) {
      return;
    }
    ts = uTCombat::pc.TorpSound[sn] + uTCombat::TorpSoundBase;
    tsi = ts / 50;
    uptcgraph::SetWriteMode(uptcgraph::XORPut);
    for (rt::Up f10(i, 1, uTCombat::TN); f10.go; f10.next()) {
      if (uTCombat::pv.Beep) {
        uAuxF::Sound(ts - i * tsi);
      }
      xx = x1 + ((x2 - x1) * 10 / uTCombat::TN * i + 5) / 10;
      yy = y1 + ((y2 - y1) * 10 / uTCombat::TN * i + 5) / 10;
      DrawTorp();
      uTCombat::Delay(uTCombat::pc.WAIT);
      DrawTorp();
    }
    uptcgraph::SetWriteMode(uptcgraph::NormalPut);
    uTCombat::Blast(x2, y2);
    // for i:=1 to 3 do
    if (x2 > 0 && x2 < uScreen::SRX) {
      for (rt::Up f11(i, 1, uTCombat::pc.WAIT * 5 / 10); f11.go; f11.next()) {
        if (uTCombat::pv.Beep) {
          uAuxF::Sound(100 + rt::random32(500));
        }
        uTCombat::Delay(5);
      }
    }
    if (uTCombat::pv.Beep) {
      uAuxF::NoSound();
    }
  }
};
void Torpedo(i16 x1, i16 y1, i16 x2, i16 y2, i16 c_, i16 sn) {
  Torpedo_F f_{x1, y1, x2, y2, c_, sn};
  f_.run();
}

void FireBeam(uVPAData::LRtype lr, i16 n) {
  i16 damg;
  i16 kill;
  i16 i;
  uVPAData::LRtype nlr;
  nlr = (uVPAData::LRtype)((u8)lr ^ 1);
  if (rt::in(uTCombat::pv.wl[lr], {{1,10}})) {
    uTCombat::pv.bexpl0 = uVPAData::v.Beams[uTCombat::pv.wl[lr]].expl;
    uTCombat::pv.bkill0 = uVPAData::v.Beams[uTCombat::pv.wl[lr]].kill;
  }
  damg = uTCombat::VRound((double)(uTCombat::pv.bexpl0 * uTCombat::pv.bb[lr][n]) / 100.0);
  kill = uTCombat::VRound((double)(uTCombat::pv.bkill0 * uTCombat::pv.bb[lr][n]) / 100.0);
  if (uTCombat::c.NuBeamKill[lr] > 0) {
    kill = kill * uTCombat::c.NuBeamKill[lr];
  } else if (uTCombat::pv.race[lr] == 5) {
    kill = kill * 3;
  }
  if (uTCombat::pv.Show) {
    i = rt::random32(uTCombat::pv.nlas[nlr]) + 1;
    uTCombat::Beam(uTCombat::pv.x[lr] + uTCombat::pv.las[lr][n][1], uTCombat::pv.y[lr] + uTCombat::pv.las[lr][n][2], uTCombat::pv.x[nlr] + uTCombat::pv.las[nlr][i][1], uTCombat::pv.y[nlr] + uTCombat::pv.las[nlr][i][2], uTCombat::pc.bclr[lr], uTCombat::pv.wl[lr]);
    uTCombat::Laser(lr, n);
  }
  uTCombat::Hit(nlr, damg, kill);
  uTCombat::pv.bb[lr][n] = 0;
  if (uTCombat::pv.Show) {
    uTCombat::GetStep();
  }
}

void FireAFB(uVPAData::LRtype lr, i16 n) {
  i16 i;
  i16 j;
  i16 k;
  i16 l;
  uVPAData::LRtype nlr;
  nlr = (uVPAData::LRtype)((u8)lr ^ 1);
  j = 0;
  k = 600;
  // find closest fighter -> j
  for (rt::Up f12(i, 1, 20); f12.go; f12.next()) {
    if (uTCombat::pv.aa[nlr][i] > 0) {
      l = rt::abs64(uTCombat::pv.SX[lr] - uTCombat::pv.dd[nlr][i]);
      if (l < k) {
        j = i;
        k = l;
      }
    }
  }
  if (j > 0 && uTCombat::pv.aa[nlr][j] > 0) {
    uTCombat::Beam(uTCombat::pv.x[lr] + uTCombat::pv.las[lr][n][1], uTCombat::pv.y[lr] + uTCombat::pv.las[lr][n][2], uTCombat::pv.dd[nlr][j], uTCombat::pv.fy[j], uTCombat::pc.bclr[lr], uTCombat::pv.wl[lr]);
    uTCombat::Fighter(j, uTCombat::pv.dd[nlr][j], uTCombat::pv.aa[nlr][j] ^ 3 * (u8)nlr, uptcgraph::Black);
    uTCombat::Laser(lr, n);
    uTCombat::pv.bb[lr][n] = 0;
    uTCombat::pv.aa[nlr][j] = 0;
    if (uTCombat::pv.Show) {
      --uTCombat::pv.tf[nlr];
      rt::str(rt::fi(uTCombat::pv.tf[nlr], 4), uTCombat::pv.s);
      uScreen::WriteXY(23 + (u8)nlr * 40, 22, rt::PStr<255>(rt::sv(uTCombat::pv.s)));
      uTCombat::Gauge(uTCombat::pc.barX[nlr], uTCombat::bamY, uptcgraph::White, uTCombat::pv.tf[nlr] + 1, uTCombat::pv.tf[nlr]);
      uTCombat::GetStep();
    }
  }
}

void NuCombatDefaults() {
  uTCombat::c.NuTorpMiss[uVPAData::Left] = 35;
  uTCombat::c.NuTorpMiss[uVPAData::Right] = 35;
  uTCombat::c.NuTorpDist[uVPAData::Left] = 300;
  uTCombat::c.NuTorpDist[uVPAData::Right] = 300;
  uTCombat::c.NuFtrDef[uVPAData::Left] = 0;
  uTCombat::c.NuFtrDef[uVPAData::Right] = 0;
  uTCombat::c.NuBeamRate[uVPAData::Left] = 1;
  uTCombat::c.NuBeamRate[uVPAData::Right] = 1;
  uTCombat::c.NuTorpRate[uVPAData::Left] = 1;
  uTCombat::c.NuTorpRate[uVPAData::Right] = 1;
  uTCombat::c.NuBeamKill[uVPAData::Left] = 0;
  uTCombat::c.NuBeamKill[uVPAData::Right] = 0;
  uTCombat::c.NuCrewDef[uVPAData::Left] = 0;
  uTCombat::c.NuCrewDef[uVPAData::Right] = 0;
  uTCombat::c.NuSquad[uVPAData::Left] = uAuxF::No;
  uTCombat::c.NuSquad[uVPAData::Right] = uAuxF::No;
  uTCombat::c.NuDisrupt[uVPAData::Left] = uAuxF::No;
  uTCombat::c.NuDisrupt[uVPAData::Right] = uAuxF::No;
  uTCombat::c.NuShMax[uVPAData::Left] = 100;
  uTCombat::c.NuShMax[uVPAData::Right] = 100;
}

void FireTorpedo(uVPAData::LRtype lr, u8 n) {
  i16 damg;
  i16 kill;
  i16 xx;
  i16 yy;
  i16 y0;
  uVPAData::LRtype nlr;
  Bool yeah;
  u8 i;
  u8 dy;
  u8 mdy;
  nlr = (uVPAData::LRtype)((u8)lr ^ 1);
  yeah = uTCombat::RND(1, 100) >= uTCombat::c.NuTorpMiss[lr];
  // 4.0.29: was 35
  if (uTCombat::pv.Show) {
    y0 = uTCombat::SY + (n - (uTCombat::pv.launs[lr] + 1) / 2) * uTCombat::TR;
    if (yeah) {
      mdy = 200;
      for (rt::Up f13(i, 1, uTCombat::pv.nlas[nlr]); f13.go; f13.next()) {
        dy = rt::abs64(y0 - (uTCombat::pv.y[nlr] + uTCombat::pv.las[nlr][i][2]));
        if (dy < mdy) {
          mdy = dy;
          xx = uTCombat::pv.x[nlr] + uTCombat::pv.las[nlr][i][1];
          yy = uTCombat::pv.y[nlr] + uTCombat::pv.las[nlr][i][2];
        }
      }
    } else {
      if (lr == uVPAData::Left) {
        xx = uScreen::SRX + uTCombat::TR;
      } else {
        xx = -5;
      }
      yy = uTCombat::SY + ((uTCombat::pv.tfn[lr] & 1) * 2 - 1) * uTCombat::SR * 2;
    }
    uTCombat::Torpedo(uTCombat::pv.SX[lr], y0, xx, yy, uTCombat::_Green, uTCombat::pv.tl[lr]);
  }
  if (yeah) {
    // hit!
    if (rt::in(uTCombat::pv.tl[lr], {{1,11}})) {
      // 4.0.29: Quantum
      uTCombat::pv.texpl0 = uVPAData::v.Torps[uTCombat::pv.tl[lr]].expl;
      uTCombat::pv.tkill0 = uVPAData::v.Torps[uTCombat::pv.tl[lr]].kill;
    }
    damg = uTCombat::pv.texpl0 * 2;
    kill = uTCombat::pv.tkill0 * 2;
    uTCombat::Hit(nlr, damg, kill);
  }
}

void LaunchFighter(uVPAData::LRtype lr) {
  i16 i;
  i16 j;
  i = 0;
  j = 0;
  while (i < 20 && j == 0) {
    ++i;
    if (i == 9) {
      i = 10;
    }
    if (uTCombat::pv.aa[lr][i] == 0) {
      --uTCombat::pv.tfn[lr];
      uTCombat::pv.aa[lr][i] = 1;
      uTCombat::pv.dd[lr][i] = uTCombat::pv.SX[lr];
      j = 1;
      uTCombat::Fighter(i, uTCombat::pv.dd[lr][i], 1 + (u8)lr, uTCombat::pc.bclr[lr]);
      if (uTCombat::pv.Show) {
        uTCombat::GetStep();
      }
    }
  }
}

void MoveFighters() {
  i16 i;
  i16 j;
  uVPAData::LRtype lr;
  uVPAData::LRtype nlr;
  for (rt::Up f14(i, 1, 20); f14.go; f14.next()) {
    if (uTCombat::pv.aa[uVPAData::Left][i] != 0) {
      uTCombat::Fighter(i, uTCombat::pv.dd[uVPAData::Left][i], uTCombat::pv.aa[uVPAData::Left][i], uptcgraph::Black);
    }
    if (uTCombat::pv.aa[uVPAData::Right][i] != 0) {
      uTCombat::Fighter(i, uTCombat::pv.dd[uVPAData::Right][i], uTCombat::pv.aa[uVPAData::Right][i] ^ 3, uptcgraph::Black);
    }
    if (uTCombat::pv.aa[uVPAData::Left][i] == 1 && uTCombat::pv.dd[uVPAData::Left][i] > uTCombat::pv.SX[uVPAData::Right] + 10) {
      uTCombat::pv.aa[uVPAData::Left][i] = 2;
    }
    // turn around
    if (uTCombat::pv.aa[uVPAData::Right][i] == 1 && uTCombat::pv.dd[uVPAData::Right][i] < uTCombat::pv.SX[uVPAData::Left] - 10) {
      uTCombat::pv.aa[uVPAData::Right][i] = 2;
    }
    if (uTCombat::pv.aa[uVPAData::Left][i] == 2 && uTCombat::pv.dd[uVPAData::Left][i] < uTCombat::pv.SX[uVPAData::Left]) {
      // land
      uTCombat::pv.aa[uVPAData::Left][i] = 0;
      ++uTCombat::pv.tfn[uVPAData::Left];
    }
    if (uTCombat::pv.aa[uVPAData::Right][i] == 2 && uTCombat::pv.dd[uVPAData::Right][i] > uTCombat::pv.SX[uVPAData::Right]) {
      uTCombat::pv.aa[uVPAData::Right][i] = 0;
      ++uTCombat::pv.tfn[uVPAData::Right];
    }
    if (uTCombat::pv.aa[uVPAData::Left][i] == 1) {
      uTCombat::pv.dd[uVPAData::Left][i] = uTCombat::pv.dd[uVPAData::Left][i] + 4;
    }
    // move
    if (uTCombat::pv.aa[uVPAData::Left][i] == 2) {
      uTCombat::pv.dd[uVPAData::Left][i] = uTCombat::pv.dd[uVPAData::Left][i] - 4;
    }
    if (uTCombat::pv.aa[uVPAData::Right][i] == 1) {
      uTCombat::pv.dd[uVPAData::Right][i] = uTCombat::pv.dd[uVPAData::Right][i] - 4;
    }
    if (uTCombat::pv.aa[uVPAData::Right][i] == 2) {
      uTCombat::pv.dd[uVPAData::Right][i] = uTCombat::pv.dd[uVPAData::Right][i] + 4;
    }
    if (uTCombat::pv.aa[uVPAData::Left][i] != 0) {
      uTCombat::Fighter(i, uTCombat::pv.dd[uVPAData::Left][i], uTCombat::pv.aa[uVPAData::Left][i], uTCombat::_Green);
    }
    if (uTCombat::pv.aa[uVPAData::Right][i] != 0) {
      uTCombat::Fighter(i, uTCombat::pv.dd[uVPAData::Right][i], uTCombat::pv.aa[uVPAData::Right][i] ^ 3, uTCombat::_Yellow);
    }
  }
  for (rt::Up f15(i, 1, 20); f15.go; f15.next()) {
    // fire at enemy ship
    for (rt::Up f16(lr, uVPAData::Left, uVPAData::Right); f16.go; f16.next()) {
      nlr = (uVPAData::LRtype)((u8)lr ^ 1);
      if (uTCombat::pv.aa[lr][i] == 1 && rt::abs64(uTCombat::pv.dd[lr][i] - uTCombat::pv.SX[nlr]) < 20) {
        uTCombat::Beam(uTCombat::pv.dd[lr][i], uTCombat::pv.fy[i], uTCombat::pv.x[nlr] + uTCombat::pv.ftr[nlr][i][1], uTCombat::pv.y[nlr] + uTCombat::pv.ftr[nlr][i][2], uTCombat::_Red, 0);
        // 4.0.29: elusive ships, Fed frigates: part of the fighter shots miss
        if (uTCombat::c.NuFtrDef[nlr] <= 0 || uTCombat::RND(1, 100) > uTCombat::c.NuFtrDef[nlr]) {
          uTCombat::Hit(nlr, 2, 2);
        }
        if (uTCombat::pv.Show) {
          uTCombat::GetStep();
        }
      }
    }
  }
  for (rt::Up f17(i, 1, 20); f17.go; f17.next()) {
    // inter-fighter combats
    if (uTCombat::pv.aa[uVPAData::Left][i] > 0) {
      for (rt::Up f18(j, 1, 20); f18.go; f18.next()) {
        if (uTCombat::pv.aa[uVPAData::Right][j] > 0 && uTCombat::pv.dd[uVPAData::Left][i] == uTCombat::pv.dd[uVPAData::Right][j]) {
          if (uTCombat::RND(1, 200) < 100) {
            uTCombat::Beam(uTCombat::pv.dd[uVPAData::Right][j], uTCombat::pv.fy[j], uTCombat::pv.dd[uVPAData::Left][i], uTCombat::pv.fy[i], uTCombat::_Red, 0);
            uTCombat::Fighter(i, uTCombat::pv.dd[uVPAData::Left][i], uTCombat::pv.aa[uVPAData::Left][i], uptcgraph::Black);
            uTCombat::pv.aa[uVPAData::Left][i] = 0;
            if (uTCombat::pv.Show) {
              --uTCombat::pv.tf[uVPAData::Left];
              rt::str(rt::fi(uTCombat::pv.tf[uVPAData::Left], 4), uTCombat::pv.s);
              uScreen::WriteXY(23, 22, rt::PStr<255>(rt::sv(uTCombat::pv.s)));
              uTCombat::Gauge(uTCombat::pc.barX[uVPAData::Left], uTCombat::bamY, uptcgraph::White, uTCombat::pv.tf[uVPAData::Left] + 1, uTCombat::pv.tf[uVPAData::Left]);
              uTCombat::GetStep();
            }
          } else {
            uTCombat::Beam(uTCombat::pv.dd[uVPAData::Left][i], uTCombat::pv.fy[i], uTCombat::pv.dd[uVPAData::Right][j], uTCombat::pv.fy[j], uTCombat::_Red, 0);
            uTCombat::Fighter(j, uTCombat::pv.dd[uVPAData::Right][j], uTCombat::pv.aa[uVPAData::Right][j] ^ 3, uptcgraph::Black);
            uTCombat::pv.aa[uVPAData::Right][j] = 0;
            if (uTCombat::pv.Show) {
              --uTCombat::pv.tf[uVPAData::Right];
              rt::str(rt::fi(uTCombat::pv.tf[uVPAData::Right], 4), uTCombat::pv.s);
              uScreen::WriteXY(63, 22, rt::PStr<255>(rt::sv(uTCombat::pv.s)));
              uTCombat::Gauge(uTCombat::pc.barX[uVPAData::Right], uTCombat::bamY, uptcgraph::White, uTCombat::pv.tf[uVPAData::Right] + 1, uTCombat::pv.tf[uVPAData::Right]);
              uTCombat::GetStep();
            }
          }
        }
      }
    }
  }
}

void RechargeLasers(uVPAData::LRtype lr) {
  i16 i;
  if (uTCombat::pv.weaps[lr] > 0) {
    for (rt::Up f19(i, 1, uTCombat::pv.weaps[lr]); f19.go; f19.next()) {
      if (uTCombat::c.NuBeamRate[lr] <= 1) {
        uTCombat::pv.bb[lr][i] += uTCombat::RND(0, 1);
      } else if (uTCombat::pv.bb[lr][i] < 100) {
        uTCombat::pv.bb[lr][i] += uTCombat::RND(0, 1) * uTCombat::c.NuBeamRate[lr];
      } else if (uTCombat::RND(0, 1) == 0) {
        ;
      }
      // the random number is used all the same
      if (uTCombat::pv.bb[lr][i] > 100 && uTCombat::c.NuBeamRate[lr] <= 1) {
        uTCombat::pv.bb[lr][i] = 100;
      } else {
        uTCombat::Laser(lr, i);
      }
    }
  }
}

void Battle() {
  i16 i;
  i16 time;
  rt::Arr<i16,0,1> d;
  i16 xx;
  i16 x1;
  i16 yy1;
  i16 yy2;
  uVPAData::LRtype lr;
  u16 ch;
  uVPAData::LRtype sq;
  uVPAData::LRtype sq2;
  rt::Arr<i16,0,1> s0i;
  rt::Arr<i16,0,1> c0i;
  Bool again;
  if (uTCombat::pv.Show) {
    uTCombat::pv.SingleStep = uAuxF::Off;
    uTCombat::pv.szx[uVPAData::Left] = (*rt::nn(uTCombat::v.img[uVPAData::Left]))[1] + 1;
    uTCombat::pv.szx[uVPAData::Right] = (*rt::nn(uTCombat::v.img[uVPAData::Right]))[1] + 1;
    uTCombat::pv.szy[uVPAData::Left] = (*rt::nn(uTCombat::v.img[uVPAData::Left]))[2] + 1;
    uTCombat::pv.szy[uVPAData::Right] = (*rt::nn(uTCombat::v.img[uVPAData::Right]))[2] + 1;
    uTCombat::pv.x[uVPAData::Left] = uTCombat::pv.SX[uVPAData::Left] - uTCombat::pv.szx[uVPAData::Left] / 2;
    uTCombat::pv.x[uVPAData::Right] = uTCombat::pv.SX[uVPAData::Right] - uTCombat::pv.szx[uVPAData::Right] / 2;
    yy1 = (*rt::nn(uTCombat::v.img[uVPAData::Left]))[2] + 1;
    yy2 = (*rt::nn(uTCombat::v.img[uVPAData::Right]))[2] + 1;
    uTCombat::pv.y[uVPAData::Left] = uTCombat::SY - yy1 / 2;
    uTCombat::pv.y[uVPAData::Right] = uTCombat::SY - yy2 / 2;
    if (yy1 > yy2) {
      yy2 = uTCombat::pv.y[uVPAData::Left] + yy1;
      yy1 = uTCombat::pv.y[uVPAData::Left];
    } else {
      yy1 = uTCombat::pv.y[uVPAData::Right];
      yy2 = uTCombat::pv.y[uVPAData::Right] + yy2;
    }
    for (rt::Up f20(i, 1, 10); f20.go; f20.next()) {
      uTCombat::pv.fy[i] = yy1 - uTCombat::FR * i;
      uTCombat::pv.fy[i + 10] = yy2 + uTCombat::FR * i;
    }
  }
  time = 0;
  rt::fill(&uTCombat::pv.aa, 80, (int)0);
  // don't gather them together - stack!!!
  rt::fill(&uTCombat::pv.bb, 80, (int)0);
  rt::fill(&uTCombat::pv.cc, 80, (int)0);
  rt::fill(&uTCombat::pv.dd, 80, (int)0);
  for (rt::Up f21(lr, uVPAData::Left, uVPAData::Right); f21.go; f21.next()) {
    if (uTCombat::pv.shld[lr] >= 100 && !uTCombat::c.NuDisrupt[lr]) {
      // if full shield then lasers & launs are ready
      // 4.1.19: >=
      for (rt::Up f22(i, 1, 20); f22.go; f22.next()) {
        // * 20! DIFFERENCE WITH VCR - 10 *
        uTCombat::pv.cc[lr][i] = 30;
        uTCombat::pv.bb[lr][i] = 100;
      }
    }
  }
  for (rt::Up f23(lr, uVPAData::Left, uVPAData::Right); f23.go; f23.next()) {
    for (rt::Up f24(i, 1, 10); f24.go; f24.next()) {
      if (i <= uTCombat::pv.weaps[lr]) {
        uTCombat::Laser(lr, i);
      }
      if (i <= uTCombat::pv.launs[lr]) {
        uTCombat::Launcher(lr, i);
      }
    }
  }
  for (rt::Up f25(lr, uVPAData::Left, uVPAData::Right); f25.go; f25.next()) {
    if (uTCombat::pv.race[lr] == 2) {
      d[lr] = 151;
    } else {
      d[lr] = 100;
    }
  }
  for (rt::Up f26(lr, uVPAData::Left, uVPAData::Right); f26.go; f26.next()) {
    s0i[lr] = uTCombat::pv.shld[lr];
    c0i[lr] = uTCombat::pv.crew[lr];
  }
  do {
    // 4.1.19: until no squadron can fight on
    // finish the battle if one side is destroyed, killed, or time is out
    while (uTCombat::pv.dam[uVPAData::Left] < d[uVPAData::Left] && uTCombat::pv.dam[uVPAData::Right] < d[uVPAData::Right] && ((uTCombat::pv.crew[uVPAData::Left] > 0 && uTCombat::pv.crew[uVPAData::Right] > 0) || uTCombat::pv.planet != 0) && time < 2000) {
      ++time;
      if (uTCombat::pv.Show) {
        if ((uTCombat::pv.Show && !uTCombat::c.AtOnce && uKeyboard::KeyPressed()) || (!uTCombat::pv.Show && uKeyboard::FastKeyPressed())) {
          ch = uKeyboard::ReadKey();
          switch (ch) {
          case 27: {
            uTCombat::pv.Show = uAuxF::No;
            break;
          }
          case 49 ... 57: {
            uTCombat::pc.WAIT = (10 - (ch - 48)) * uTCombat::DDelay;
            break;
          }
          case 45: {
            if (uTCombat::pc.WAIT < 45) {
              uTCombat::pc.WAIT += uTCombat::DDelay;
            }
            break;
          }
          case 43: {
            if (uTCombat::pc.WAIT > 5) {
              uTCombat::pc.WAIT -= uTCombat::DDelay;
            }
            break;
          }
          case 32: {
            uTCombat::pv.SingleStep = uAuxF::On;
            break;
          }
          case 111: {
            uTCombat::pv.Beep = !uTCombat::pv.Beep;
            break;
          }
          }
        }
      } else if (uTCombat::pv.KeyStop && uKeyboard::FastKeyPressed()) {
        return;
      }
      if (uTCombat::pv.Dist > 30) {
        // move them towards each other
        ++uTCombat::pv.SX[uVPAData::Left];
        if (uTCombat::pv.planet == 0) {
          --uTCombat::pv.SX[uVPAData::Right];
        }
      }
      uTCombat::pv.Dist = uTCombat::pv.SX[uVPAData::Right] - uTCombat::pv.SX[uVPAData::Left];
      if (uTCombat::pv.Show) {
        rt::str(rt::fi(uTCombat::pv.Dist, 3), uTCombat::pv.s);
        uScreen::WriteXY(42, 17, rt::PStr<255>(rt::sv(uTCombat::pv.s)));
        if (uTCombat::pv.planet == 0) {
          xx = (uTCombat::pv.SX[uVPAData::Left] + uTCombat::pv.SX[uVPAData::Right]) / 2;
        } else {
          xx = uTCombat::pv.x[uVPAData::Right] - 10;
        }
        x1 = uAuxF::Min(uAuxF::Max(uTCombat::pv.SX[uVPAData::Left] - uTCombat::pv.szx[uVPAData::Left] / 2, 0), xx - 10 - uTCombat::pv.szx[uVPAData::Left]);
        if (x1 != uTCombat::pv.x[uVPAData::Left]) {
          uTCombat::DrawShield(uVPAData::Left, uAuxF::Off);
          uTCombat::pv.x[uVPAData::Left] = x1;
        }
        uTCombat::DrawShield(uVPAData::Left, uAuxF::On);
        if (uVPAData::c.useSVGA) {
          uTCombat::convertImage((void*)(uTCombat::v.img[uVPAData::Left]), rt::open(uTCombat::v.img256));
          uScreen::PortPutPic(uTCombat::pv.x[uVPAData::Left], uTCombat::pv.y[uVPAData::Left], (void*)&uTCombat::v.img256, uptcgraph::NormalPut);
        } else {
          uScreen::PortPutPic(uTCombat::pv.x[uVPAData::Left], uTCombat::pv.y[uVPAData::Left], (void*)(uTCombat::v.img[uVPAData::Left]), uptcgraph::NormalPut);
        }
        if (uTCombat::pv.planet == 0) {
          x1 = uAuxF::Max(uAuxF::Min(uTCombat::pv.SX[uVPAData::Right] - uTCombat::pv.szx[uVPAData::Right] / 2, uScreen::SRX + 1 - uTCombat::pv.szx[uVPAData::Right]), xx + 10);
          if (x1 != uTCombat::pv.x[uVPAData::Right]) {
            uTCombat::DrawShield(uVPAData::Right, uAuxF::Off);
            uTCombat::pv.x[uVPAData::Right] = x1;
          }
        }
        uTCombat::DrawShield(uVPAData::Right, uAuxF::On);
        if (uVPAData::c.useSVGA) {
          uTCombat::convertImage((void*)(uTCombat::v.img[uVPAData::Right]), rt::open(uTCombat::v.img256));
          uScreen::PortPutPic(uTCombat::pv.x[uVPAData::Right], uTCombat::pv.y[uVPAData::Right], (void*)&uTCombat::v.img256, uptcgraph::NormalPut);
        } else {
          uScreen::PortPutPic(uTCombat::pv.x[uVPAData::Right], uTCombat::pv.y[uVPAData::Right], (void*)(uTCombat::v.img[uVPAData::Right]), uptcgraph::NormalPut);
        }
        uTCombat::Delay(uTCombat::pc.WAIT);
        uTCombat::GetStep();
      }
      if (uTCombat::pv.weaps[uVPAData::Left] > 0 && uTCombat::pv.Dist < 200) {
        // fire beams 1 at enemy
        for (rt::Up f27(i, 1, uTCombat::pv.weaps[uVPAData::Left]); f27.go; f27.next()) {
          if (uTCombat::RND(1, 20) < 7 && uTCombat::pv.bb[uVPAData::Left][i] > 50) {
            uTCombat::FireBeam(uVPAData::Left, i);
          }
        }
      }
      if (uTCombat::pv.weaps[uVPAData::Left] > 0) {
        // fire beams 1 at enemy fighters
        for (rt::Up f28(i, 1, uTCombat::pv.weaps[uVPAData::Left]); f28.go; f28.next()) {
          if (uTCombat::RND(1, 20) < 5 && uTCombat::pv.bb[uVPAData::Left][i] > 40) {
            uTCombat::FireAFB(uVPAData::Left, i);
          }
        }
      }
      if (uTCombat::pv.weaps[uVPAData::Right] > 0) {
        // fire beams 2 at enemy fighters
        for (rt::Up f29(i, 1, uTCombat::pv.weaps[uVPAData::Right]); f29.go; f29.next()) {
          if (uTCombat::RND(1, 20) < 5 && uTCombat::pv.bb[uVPAData::Right][i] > 40) {
            uTCombat::FireAFB(uVPAData::Right, i);
          }
        }
      }
      if (uTCombat::pv.weaps[uVPAData::Right] > 0 && uTCombat::pv.Dist < 200) {
        // fire beams 2 at enemy
        for (rt::Up f30(i, 1, uTCombat::pv.weaps[uVPAData::Right]); f30.go; f30.next()) {
          if (uTCombat::RND(1, 20) < 7 && uTCombat::pv.bb[uVPAData::Right][i] > 50) {
            uTCombat::FireBeam(uVPAData::Right, i);
          }
        }
      }
      for (rt::Up f31(lr, uVPAData::Left, uVPAData::Right); f31.go; f31.next()) {
        if (uTCombat::pv.Dist < uTCombat::c.NuTorpDist[lr] && uTCombat::pv.launs[lr] > 0 && uTCombat::pv.tfn[lr] > 0) {
          // 4.0.29: was 300
          // fire torpedoes
          for (rt::Up f32(i, 1, uTCombat::pv.launs[lr]); f32.go; f32.next()) {
            if (uTCombat::pv.tfn[lr] > 0) {
              if ((uTCombat::RND(1, 17) < uTCombat::pv.tl[lr] && uTCombat::pv.cc[lr][i] > 30) || uTCombat::pv.cc[lr][i] > 40) {
                --uTCombat::pv.tfn[lr];
                --uTCombat::pv.tf[lr];
                uTCombat::pv.cc[lr][i] = 0;
                uTCombat::FireTorpedo(lr, i);
                if (uTCombat::pv.Show) {
                  rt::str(rt::fi(uTCombat::pv.tf[lr], 4), uTCombat::pv.s);
                  uScreen::WriteXY(23 + (u8)lr * 40, 22, rt::PStr<255>(rt::sv(uTCombat::pv.s)));
                  uTCombat::Gauge(uTCombat::pc.barX[lr], uTCombat::bamY, uptcgraph::White, uTCombat::pv.tf[lr] + 1, uTCombat::pv.tf[lr]);
                  uTCombat::GetStep();
                }
              }
              uTCombat::pv.cc[lr][i] += uTCombat::c.NuTorpRate[lr];
              // recharge
              // 4.1.15
              uTCombat::Launcher(lr, i);
            }
          }
        }
      }
      for (rt::Up f33(lr, uVPAData::Left, uVPAData::Right); f33.go; f33.next()) {
        if (uTCombat::pv.bays[lr] > 0 && uTCombat::RND(1, 20) <= uTCombat::pv.bays[lr] && uTCombat::pv.tfn[lr] > 0) {
          uTCombat::LaunchFighter(lr);
        }
      }
      if (uTCombat::pv.bays[uVPAData::Left] > 0 || uTCombat::pv.bays[uVPAData::Right] > 0) {
        uTCombat::MoveFighters();
      }
      // move fighters and fight
      uTCombat::RechargeLasers(uVPAData::Left);
      uTCombat::RechargeLasers(uVPAData::Right);
    }
    // main while
    // 4.1.19: a squadron that lost a ship goes on with the next one: one beam
    // less, no damage, shield and crew as at the start, both sides back at
    // their starting distance, the fighters in space return first
    again = uAuxF::No;
    if (time < 2000) {
      for (rt::Up f34(sq, uVPAData::Left, uVPAData::Right); f34.go; f34.next()) {
        if (!again && uTCombat::c.NuSquad[sq] && (sq == uVPAData::Left || uTCombat::pv.planet == 0) && uTCombat::pv.weaps[sq] > 1 && (uTCombat::pv.dam[sq] >= d[sq] || uTCombat::pv.crew[sq] <= 0)) {
          again = uAuxF::Yes;
          for (rt::Up f35(sq2, uVPAData::Left, uVPAData::Right); f35.go; f35.next()) {
            for (rt::Up f36(i, 1, 20); f36.go; f36.next()) {
              if (uTCombat::pv.aa[sq2][i] != 0) {
                uTCombat::Fighter(i, uTCombat::pv.dd[sq2][i], uAuxF::IIF(sq2 == uVPAData::Left, uTCombat::pv.aa[sq2][i], uTCombat::pv.aa[sq2][i] ^ 3), uptcgraph::Black);
                uTCombat::pv.aa[sq2][i] = 0;
                ++uTCombat::pv.tfn[sq2];
              }
            }
          }
          if (uTCombat::pv.Show) {
            uTCombat::Gauge(uTCombat::pc.barX[sq], uTCombat::bshY, uTCombat::_Green, uTCombat::pv.shld[sq], s0i[sq]);
            uTCombat::Gauge(uTCombat::pc.barX[sq], uTCombat::bdaY, uTCombat::_Red, uTCombat::pv.dam[sq], 0);
            uTCombat::Gauge(uTCombat::pc.barX[sq], uTCombat::bcrY, uTCombat::_Yellow, uTCombat::pv.crew[sq], c0i[sq]);
          }
          --uTCombat::pv.weaps[sq];
          uTCombat::pv.dam[sq] = 0;
          uTCombat::pv.shld[sq] = s0i[sq];
          uTCombat::pv.crew[sq] = c0i[sq];
          for (rt::Up f37(i, 1, 20); f37.go; f37.next()) {
            if (i <= uTCombat::pv.weaps[sq]) {
              uTCombat::pv.bb[sq][i] = 100;
            } else {
              uTCombat::pv.bb[sq][i] = 0;
            }
            if (i <= uTCombat::pv.launs[sq]) {
              uTCombat::pv.cc[sq][i] = 30;
            } else {
              uTCombat::pv.cc[sq][i] = 0;
            }
          }
          uTCombat::pv.SX[uVPAData::Left] = 30;
          uTCombat::pv.SX[uVPAData::Right] = uAuxF::IIF(uTCombat::pv.planet == 0, 610, 570);
          uTCombat::pv.Dist = uTCombat::pv.SX[uVPAData::Right] - uTCombat::pv.SX[uVPAData::Left];
          if (uTCombat::pv.Show) {
            uptcgraph::SetFillStyle(1, uptcgraph::Black);
            uptcgraph::Bar(0, 16, uScreen::SRX, 271);
            uTCombat::pv.x[uVPAData::Left] = uTCombat::pv.SX[uVPAData::Left] - uTCombat::pv.szx[uVPAData::Left] / 2;
            uTCombat::pv.x[uVPAData::Right] = uTCombat::pv.SX[uVPAData::Right] - uTCombat::pv.szx[uVPAData::Right] / 2;
            rt::str(rt::fi(uTCombat::pv.shld[sq], 3), uTCombat::pv.s);
            uScreen::WriteXY(23 + (u8)sq * 40, 19, rt::PStr<255>(rt::sv(uTCombat::pv.s)));
            rt::str(rt::fi(uTCombat::pv.dam[sq], 3), uTCombat::pv.s);
            uScreen::WriteXY(23 + (u8)sq * 40, 20, rt::PStr<255>(rt::sv(uTCombat::pv.s)));
            rt::str(rt::fi(uTCombat::pv.crew[sq], 4), uTCombat::pv.s);
            uScreen::WriteXY(23 + (u8)sq * 40, 21, rt::PStr<255>(rt::sv(uTCombat::pv.s)));
            uptcgraph::SetLineStyle(0, 0, 2);
            uptcgraph::SetColor(uptcgraph::Black);
            uptcgraph::Line(104 + 320 * (u8)sq, uTCombat::LY + (uTCombat::pv.weaps[sq] + 1) * 3, 204 + 320 * (u8)sq, uTCombat::LY + (uTCombat::pv.weaps[sq] + 1) * 3);
            uptcgraph::SetLineStyle(0, 0, 1);
            uScreen::Clear((13 + (u8)sq * 40) * 8, 400, (13 + (u8)sq * 40) * 8 + 208 - 1, 415);
            rt::sassign(uTCombat::pv.s, rt::sv(uVPAData::v.Beams[uTCombat::pv.wl[sq]].name));
            uStrF::Trim(rt::as<rt::PStr<255>>(uTCombat::pv.s));
            uScreen::WriteXY(13 + (u8)sq * 40, 25, rt::cat(rt::sv(uStrF::Proper(uTCombat::pv.weaps[sq], rt::PStr<20>(rt::sv(uTCombat::pv.s)))), rt::lit(" ("), rt::sv(uStrF::NStr0(uTCombat::pv.weaps[sq])), rt::lit(")")));
            for (rt::Up f38(i, 1, uTCombat::pv.weaps[sq]); f38.go; f38.next()) {
              uTCombat::Laser(sq, i);
            }
            for (rt::Up f39(i, 1, uAuxF::Min(uTCombat::pv.launs[sq], 10)); f39.go; f39.next()) {
              uTCombat::Launcher(sq, i);
            }
          }
        }
      }
    }
  } while (!!again);
  for (rt::Up f40(lr, uVPAData::Left, uVPAData::Right); f40.go; f40.next()) {
    for (rt::Up f41(i, 1, 20); f41.go; f41.next()) {
      // gather all remaining fighters
      if (uTCombat::pv.bays[lr] > 0 && uTCombat::pv.aa[lr][i] > 0) {
        ++uTCombat::pv.tfn[lr];
      }
    }
    if (((lr == uVPAData::Left || uTCombat::pv.planet == 0) && uTCombat::pv.dam[lr] >= d[lr]) || (lr == uVPAData::Left && uTCombat::pv.planet != 0 && uTCombat::pv.crew[uVPAData::Left] <= 0)) {
      uTCombat::pv.pic[lr] = uTCombat::ExplPic;
      if (uTCombat::pv.Show) {
        // GodPlanets: the ship is gone, only the explosion is left
        uTCombat::DrawShield(lr, uAuxF::Off);
        uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Black);
        uptcgraph::Bar(uTCombat::pv.x[lr], uTCombat::pv.y[lr], uTCombat::pv.x[lr] + uTCombat::pv.szx[lr] - 1, uTCombat::pv.y[lr] + uTCombat::pv.szy[lr] - 1);
        uTCombat::pv.x[lr] += (*rt::nn(uTCombat::v.img[lr]))[1] / 2;
        uTCombat::LoadPic(lr, uTCombat::ExplPic, uAuxF::No, uAuxF::No, uAuxF::Yes, uAuxF::Yes);
        uTCombat::pv.x[lr] = uTCombat::pv.x[lr] - (*rt::nn(uTCombat::v.img[lr]))[1] / 2;
        uTCombat::pv.y[lr] = uTCombat::SY - (*rt::nn(uTCombat::v.img[lr]))[2] / 2;
        uTCombat::SetPal();
      }
    }
    if (uTCombat::pv.Show) {
      uTCombat::DrawShield(lr, uAuxF::Off);
      if (uVPAData::c.useSVGA) {
        uTCombat::convertImage((void*)(uTCombat::v.img[lr]), rt::open(uTCombat::v.img256));
        uScreen::PortPutPic(uTCombat::pv.x[lr], uTCombat::pv.y[lr], (void*)&uTCombat::v.img256, uptcgraph::OrPut);
      } else {
        uScreen::PortPutPic(uTCombat::pv.x[lr], uTCombat::pv.y[lr], (void*)(uTCombat::v.img[lr]), uptcgraph::OrPut);
      }
      if (uTCombat::pv.Beep && uTCombat::pv.pic[lr] == uTCombat::ExplPic) {
        for (rt::Up f42(i, 1, 150); f42.go; f42.next()) {
          uAuxF::Sound(100 + rt::random32(500));
          uTCombat::Delay(5);
        }
        uAuxF::NoSound();
      }
    }
    if (time < 2000 && uTCombat::pv.pic[lr] != uTCombat::ExplPic && ((uTCombat::pv.crew[lr] <= 0 && uTCombat::pv.dam[lr] < d[lr]) || (lr == uVPAData::Right && uTCombat::pv.planet != 0 && uTCombat::pv.dam[uVPAData::Right] >= 100))) {
      // not d[Right] here!
      uTCombat::pv.pic[lr] = uTCombat::SurrPic;
      if (uTCombat::pv.Show) {
        uTCombat::Lemmings(lr);
      }
    }
  }
  if (uTCombat::pv.Show && time >= 2000 && uTCombat::pv.pic[uVPAData::Left] != uTCombat::ExplPic && uTCombat::pv.pic[uVPAData::Right] != uTCombat::ExplPic) {
    uScreen::WriteXY(30, 17, rt::PStr<255>(rt::lit("...to be continued...")));
  }
  if (uTCombat::pv.Show) {
    EndWait();
  }
}

struct LoadPic_F {
  uVPAData::LRtype lr;
  u8 pic;
  Bool rot;
  Bool fli;
  Bool truncpal;
  Bool process;
  i32 hull;
  Bool fight;
  i32 nu;
  u16 x;
  u16 y;
  u16 x1;
  u16 x2;
  u16 y1;
  u16 y2;
  i16 i;
  i16 k;
  rt::File f;
  u16 buf_ofs;
  u8* rb;
  u8* fb;
  u8* ob;
  u8* tmp;
  i32 si;
  i32 di;
  i32 li;
  i32 base;
  i32 o;
  u8 m;
  u8 bt;
  i32 c1;
  i32 c2;
  i32 ya;
  i32 yb;
  i32 bpl;
  i32 nl;
  i32 xx;
  i32 yy;
  i32 kk;
  u8 FB0(i32 idx) {
    u8 FB0_r;
    if (idx < 0 || idx >= 10816) {
      FB0_r = 0;
    } else {
      FB0_r = fb[idx];
    }
    return FB0_r;
  }
  void run() {
    // GodPlanets: pictures in full resolution
    if (!pics::ready()) {
      std::vector<u8> d;
      if (uVPAData::OpenFile(f, rt::PStr<79>(rt::lit("PICTURES.GP")), 0, uAuxF::No)) {
        d.resize(rt::filesize(f));
        rt::blockread(f, d.data(), (i32)d.size());
        uVPAData::CloseData(f);
      }
      pics::load(d.data(), d.size());
    }
    const void* key = uTCombat::v.img[lr];
    pics::drop(key);
    i32 gp = nu < 0 ? pics::planet(nu == -2 ? 0 : pic) : pics::find(uVPAData::v.Addon.NU ? (nu > 0 ? nu : uNuGame::NuHullOf(hull)) : 0, hull, pic);
    if (pic <= 0 || pic > 151) {
      pic = 111;
      rot = uAuxF::No;
    }
    if (gp == 0 && uVPAData::OpenFile(f, uScreen::c.ResName, 0, uAuxF::No)) {
      rt::seek(f, (i32)(pic - 1) * uTCombat::RLen);
      rt::blockread(f, uTCombat::pv.rbuf, uTCombat::RSize);
      uVPAData::CloseData(f);
    }
    buf_ofs = (i64)uTCombat::pv.buf;
    // PORT: translated from assembler
    rb = (u8*)uTCombat::pv.rbuf;
    // palette: 5 colours of the picture -> colours 1..5 (left) or 6..10 (right)
    kk = 3;
    if (lr != uVPAData::Left) {
      kk = 18;
    }
    for (rt::Up f43(i, 0, 14); f43.go; f43.next()) {
      ((u8*)&uTCombat::v.pal)[(i64)kk + i] = rb[uTCombat::POffs + 2 * i];
    }
    if (gp != 0) {
      pics::grays((u8*)&uTCombat::v.pal, lr == uVPAData::Left ? 0 : 5);
      fb = (u8*)uTCombat::pv.buf;
      pics::draw(gp, fight ? pics::Fight : pics::Frame, lr == uVPAData::Left, lr == uVPAData::Left ? 0 : 5, fb, key);
      process = uAuxF::Yes;
      truncpal = rot = fli = uAuxF::No;
    }
    ob = (u8*)uTCombat::v.img[lr];
    if (process) {
      fb = (u8*)uTCombat::pv.buf;
      if (gp == 0) {
      rt::fill(fb, 10816, (int)0);
      // 93 lines, 4 bit planes of 13 bytes (+1 unused) each, plane 0 first
      si = 4;
      for (rt::Up f44(yy, 0, 92); f44.go; f44.next()) {
        m = 1;
        while (m < 16) {
          di = (i64)yy * 104;
          for (rt::Up f45(i, 0, 12); f45.go; f45.next()) {
            bt = rb[si];
            ++si;
            for (rt::Down f46(kk, 7, 0); f46.go; f46.next()) {
              if ((bt & rt::shls(1, kk)) != 0) {
                fb[di] = fb[di] | m;
              }
              ++di;
            }
          }
          ++si;
          m = m << 1;
        }
      }
      }
      if (truncpal) {
        // colours 6..10 -> black; right ship: 1..5 -> 6..10
        for (rt::Up f47(li, 0, 10815); f47.go; f47.next()) {
          bt = fb[li];
          if (bt >= 6 && bt <= 10) {
            fb[li] = 0;
          } else if (lr != uVPAData::Left && bt >= 1 && bt <= 5) {
            fb[li] = bt + 5;
          }
        }
      }
      if (rot) {
        // quarter turn clockwise
        rt::getmem(tmp, 10816);
        rt::move(fb, tmp, 10816);
        for (rt::Up f48(yy, 0, 103); f48.go; f48.next()) {
          for (rt::Up f49(xx, 0, 103); f49.go; f49.next()) {
            fb[(i64)xx * 104 + (103 - (i64)yy)] = tmp[(i64)yy * 104 + xx];
          }
        }
        rt::freemem((void*)tmp);
      }
      if (fli) {
        // mirror left-right
        for (rt::Up f50(yy, 0, 103); f50.go; f50.next()) {
          for (rt::Up f51(xx, 0, 51); f51.go; f51.next()) {
            bt = fb[(i64)yy * 104 + xx];
            fb[(i64)yy * 104 + xx] = fb[(i64)yy * 104 + 103 - xx];
            fb[(i64)yy * 104 + 103 - xx] = bt;
          }
        }
      }
      if (lr == uVPAData::Left) {
        kk = 0;
      } else {
        kk = 103;
      }
      // black out the outer column
      for (rt::Up f52(yy, 0, 103); f52.go; f52.next()) {
        fb[(i64)yy * 104 + kk] = 0;
      }
      // real picture edges
      li = 0;
      while (li < 10816 && fb[li] == 0) {
        ++li;
      }
      if (li >= 10816) {
        li = 10815;
      }
      ya = li / 104;
      li = 10815;
      while (li >= 0 && fb[li] == 0) {
        --li;
      }
      if (li < 0) {
        li = 0;
      }
      yb = li / 104;
      if (ya > yb) {
        kk = ya;
        ya = yb;
        yb = kk;
      }
      c1 = 104;
      for (rt::Down f53(xx, 103, 0); f53.go; f53.next()) {
        for (rt::Up f54(yy, 0, 103); f54.go; f54.next()) {
          if (fb[(i64)yy * 104 + xx] != 0) {
            c1 = xx;
          }
        }
      }
      if (lr == uVPAData::Left) {
        --c1;
      }
      c2 = 0;
      for (rt::Up f55(xx, 0, 103); f55.go; f55.next()) {
        for (rt::Up f56(yy, 0, 103); f56.go; f56.next()) {
          if (fb[(i64)yy * 104 + xx] != 0) {
            c2 = (i64)xx + 1;
          }
        }
      }
      if (lr != uVPAData::Left) {
        ++c2;
      }
      c1 = c1 & 255;
      c2 = c2 & 255;
      if (c1 > c2) {
        kk = c1;
        c1 = c2;
        c2 = kk;
      }
      x1 = c1;
      x2 = c2;
      y1 = ya;
      y2 = yb;
      // work buffer -> bitmap: per line 4 planes, plane 3 first
      o = 4;
      base = (i32)y1 * 104 + x1;
      nl = y2 - y1 + 1 & 255;
      bpl = rt::shr64(x2 - x1, 3) + 1;
      if (bpl > 14) {
        bpl = 14;
      }
      for (rt::Up f57(yy, 1, nl); f57.go; f57.next()) {
        m = 8;
        while (m > 0) {
          li = base;
          for (rt::Up f58(i, 1, bpl); f58.go; f58.next()) {
            bt = 0;
            for (rt::Up f59(kk, 1, 8); f59.go; f59.next()) {
              bt = bt << 1;
              if ((FB0(li) & m) != 0) {
                bt = bt | 1;
              }
              ++li;
            }
            ob[o] = bt;
            ++o;
          }
          m = m >> 1;
        }
        base += 104;
      }
      (*rt::nn((u16*)ob)) = x2 - x1;
      (*rt::nn((u16*)(ob + 2))) = y2 - y1;
      if (gp != 0) {
        pics::crop(key, x1, y1, x2, y2);
      }
    } else {
      // whole picture 104x93, unchanged
      x1 = 0;
      y1 = 0;
      x2 = 103;
      y2 = 92;
      (*rt::nn((u16*)ob)) = 103;
      (*rt::nn((u16*)(ob + 2))) = 92;
      o = 4;
      si = 4;
      for (rt::Up f60(yy, 0, 92); f60.go; f60.next()) {
        for (rt::Down f61(kk, 3, 0); f61.go; f61.next()) {
          rt::move(&rb[si + (i64)kk * 14], &ob[o], 13);
          o += 13;
        }
        si += 56;
      }
    }
    uTCombat::pv.x01 = x1;
    uTCombat::pv.y01 = y1;
    uTCombat::pv.x02 = x2;
    uTCombat::pv.y02 = y2;
  }
};
void LoadPic(uVPAData::LRtype lr, u8 pic, Bool rot, Bool fli, Bool truncpal, Bool process, i32 hull, Bool fight, i32 nu) {
  LoadPic_F f_{lr, pic, rot, fli, truncpal, process, hull, fight, nu};
  f_.run();
}

void AnalysePic(uVPAData::LRtype lr, u8 pic) {
  i32 x;
  i32 y;
  i16 i;
  i16 k;
  uVPAData::LRtype nlr;
  nlr = (uVPAData::LRtype)((u8)lr ^ 1);
  uTCombat::pv.nlas[lr] = uAuxF::Min(uAuxF::Max(uTCombat::pv.weaps[lr], uAuxF::Max(uTCombat::pv.weaps[nlr], uTCombat::pv.launs[nlr])), 20);
  if (uTCombat::pv.nlas[lr] > 0) {
    // GodPlanets: spread evenly also over flat ships
    k = uTCombat::pv.y02 - uTCombat::pv.y01 + 1 - 4;
    for (rt::Up f62(i, 1, uTCombat::pv.nlas[lr]); f62.go; f62.next()) {
      y = 2 + (2 * i - 1) * k / (2 * uTCombat::pv.nlas[lr]);
      uTCombat::pv.las[lr][i][2] = y;
      y += uTCombat::pv.y01;
      if (lr == uVPAData::Left) {
        x = uTCombat::pv.x02;
        while (x > uTCombat::pv.x01 && (*rt::nn(uTCombat::pv.buf))[y][x] == 0) {
          --x;
        }
      } else {
        x = uTCombat::pv.x01;
        while (x < uTCombat::pv.x02 && (*rt::nn(uTCombat::pv.buf))[y][x] == 0) {
          ++x;
        }
      }
      uTCombat::pv.las[lr][i][1] = (i64)x - uTCombat::pv.x01;
    }
  } else {
    uTCombat::pv.las[lr][1][1] = (uTCombat::pv.x02 + uTCombat::pv.x01) / 2 - uTCombat::pv.x01;
    uTCombat::pv.las[lr][1][2] = (uTCombat::pv.y02 + uTCombat::pv.y01) / 2 - uTCombat::pv.y01;
  }
  k = (uTCombat::pv.x02 - uTCombat::pv.x01 - 1) / 10;
  for (rt::Up f63(i, 1, 10); f63.go; f63.next()) {
    if (lr == uVPAData::Left) {
      x = uTCombat::pv.x02 - 2 - k * (i - 1);
    } else {
      x = uTCombat::pv.x01 + 2 + k * (i - 1);
    }
    uTCombat::pv.ftr[lr][i][1] = (i64)x - uTCombat::pv.x01;
    uTCombat::pv.ftr[lr][i + 10][1] = (i64)x - uTCombat::pv.x01;
    y = uTCombat::pv.y01;
    while (y <= uTCombat::pv.y02 && (*rt::nn(uTCombat::pv.buf))[y][x] == 0) {
      ++y;
    }
    uTCombat::pv.ftr[lr][i][2] = uAuxF::IIF(y <= uTCombat::pv.y02, (i64)y - uTCombat::pv.y01, (uTCombat::pv.y02 - uTCombat::pv.y01) / 2);
    y = uTCombat::pv.y02;
    while (y >= uTCombat::pv.y01 && (*rt::nn(uTCombat::pv.buf))[y][x] == 0) {
      --y;
    }
    uTCombat::pv.ftr[lr][i + 10][2] = uAuxF::IIF(y >= uTCombat::pv.y01, (i64)y - uTCombat::pv.y01, (uTCombat::pv.y02 - uTCombat::pv.y01) / 2);
  }
}

void SetPal() {
  rt::Arr<rt::Arr<u8,1,3>,0,255> rgb;
  rt::Arr<u8,0,16> pal17;
  i16 i;
  // PORT: the DOS code wrote the 16 colours into the VGA colour registers.
  // pal holds red, blue, green with 6 bits each.
  for (rt::Up f64(i, 0, 15); f64.go; f64.next()) {
    uptcgraph::SetRGBPalette(i, 4 * uTCombat::v.pal[i][1], 4 * uTCombat::v.pal[i][3], 4 * uTCombat::v.pal[i][2]);
  }
}

// GodPlanets: hull of one side of the fight for its picture
i32 FightHull(uVPAData::LRtype lr, const uVPAData::VCRData& vcr) {
  i32 h = pics::fight_hull[lr], id = vcr.dd[lr].id;
  if (h == 0 && uVPAData::v.TTurn != nullptr && uVPAData::v.TTurn->data != nullptr && id >= 1 && id <= uVPAData::NUM_SHIPS) {
    auto* s = uVPAData::v.TTurn->data->ship[id];
    if (s != nullptr && s->hull > 0 && s->hull <= uVPAData::NUM_HULLS && uVPAData::v.Hulls[s->hull].pic == vcr.dd[lr].pic) h = s->hull;
  }
  return h;
}

void FightPic(uVPAData::LRtype lr, const uVPAData::VCRData& vcr) {
  u8 pic = uTCombat::pv.pic[lr];
  Bool pln = lr == uVPAData::Right && vcr.planet != 0;
  uTCombat::LoadPic(lr, pic, uTCombat::c.RotPic.has(pic), uTCombat::c.FliPic.has(pic) != (lr == uVPAData::Right), uAuxF::Yes, uAuxF::Yes, pln ? 0 : FightHull(lr, vcr), uAuxF::Yes, pln ? (pic == 23 ? -2 : -1) : pics::fight_nu[lr]);
  uTCombat::AnalysePic(lr, pic);
  pics::fight_hull[lr] = pics::fight_nu[lr] = 0;
}

void Combat(uVPAData::VCRData& vcr, Bool Animate, u8 speed, Bool Sounds, Bool KeyIntr) {
  uVPAData::LRtype lr;
  i16 x;
  rt::Text ttt;
  uTCombat::pv.Show = Animate;
  uTCombat::pv.Beep = Sounds;
  uTCombat::pv.KeyStop = KeyIntr;
  uTCombat::pc.WAIT = (10 - speed) * uTCombat::DDelay;
  uTCombat::pv.planet = vcr.planet;
  uTCombat::pv.r = vcr.K0;
  for (rt::Up f65(lr, uVPAData::Left, uVPAData::Right); f65.go; f65.next()) {
    uTCombat::pv.shpw[lr] = vcr.shpw[lr];
    uTCombat::pv.dam[lr] = vcr.dd[lr].dam;
    uTCombat::pv.crew[lr] = vcr.dd[lr].crew;
    uTCombat::pv.race[lr] = vcr.dd[lr].race;
    uTCombat::pv.pic[lr] = vcr.dd[lr].pic;
    uTCombat::pv.wl[lr] = vcr.dd[lr].wl;
    uTCombat::pv.weaps[lr] = uAuxF::Min(vcr.dd[lr].weaps, 20);
    uTCombat::pv.bays[lr] = vcr.dd[lr].bays;
    uTCombat::pv.tl[lr] = vcr.dd[lr].tl;
    uTCombat::pv.tfn[lr] = vcr.dd[lr].tfn;
    uTCombat::pv.tf[lr] = vcr.dd[lr].tfn;
    uTCombat::pv.launs[lr] = uAuxF::Min(vcr.dd[lr].launs, 20);
    uTCombat::pv.shld[lr] = uAuxF::Max(vcr.shld[lr], 0);
    rt::sassign(uTCombat::pv.name[lr], rt::sv(vcr.dd[lr].name));
  }
  if (uTCombat::pv.pic[uVPAData::Right] == 0) {
    uTCombat::pv.pic[uVPAData::Right] = vcr.plnpic;
  }
  uStrF::Trim(rt::as<rt::PStr<255>>(uTCombat::pv.name[uVPAData::Left]));
  uStrF::LPad(rt::as<rt::PStr<255>>(uTCombat::pv.name[uVPAData::Left]), 20);
  uTCombat::pv.SX[uVPAData::Left] = 30;
  uTCombat::pv.SX[uVPAData::Right] = uAuxF::IIF(uTCombat::pv.planet == 0, 610, 570);
  uTCombat::pv.Dist = uTCombat::pv.SX[uVPAData::Right] - uTCombat::pv.SX[uVPAData::Left];
  for (rt::Up f66(lr, uVPAData::Left, uVPAData::Right); f66.go; f66.next()) {
    uTCombat::pv.i = uAuxF::Max(100 - uTCombat::pv.dam[lr], 0);
    if (uTCombat::c.NuShMax[lr] > 100 && uTCombat::pv.dam[lr] <= 0) {
      uTCombat::pv.i = uTCombat::c.NuShMax[lr];
    }
    // 4.1.19
    if (uTCombat::pv.i < uTCombat::pv.shld[lr]) {
      uTCombat::pv.shld[lr] = uTCombat::pv.i;
    }
  }
  if (uTCombat::pv.weaps[uVPAData::Left] == 0 && uTCombat::pv.launs[uVPAData::Left] == 0 && uTCombat::pv.bays[uVPAData::Left] == 0) {
    uTCombat::pv.shld[uVPAData::Left] = 0;
  }
  if (uTCombat::pv.planet == 0 && uTCombat::pv.weaps[uVPAData::Right] == 0 && uTCombat::pv.launs[uVPAData::Right] == 0 && uTCombat::pv.bays[uVPAData::Right] == 0) {
    uTCombat::pv.shld[uVPAData::Right] = 0;
  }
  if (uTCombat::pv.planet == 1 && uTCombat::pv.crew[uVPAData::Right] < 1) {
    uTCombat::pv.shld[uVPAData::Right] = 0;
  }
  if (uTCombat::pv.Show) {
    uTCombat::FightPic(uVPAData::Left, vcr);
    uTCombat::FightPic(uVPAData::Right, vcr);
    uptcgraph::ClearDevice();
    uTCombat::SetPal();
    uScreen::c.TextAttr = uptcgraph::White;
    uScreen::WriteXY(10, 0, rt::cat(rt::sv(uTCombat::pv.name[uVPAData::Left]), rt::lit("       versus       "), rt::sv(uTCombat::pv.name[uVPAData::Right])));
    uScreen::WriteXY(32, 17, rt::PStr<255>(rt::lit("Distance:    00")));
    for (rt::Up f67(lr, uVPAData::Left, uVPAData::Right); f67.go; f67.next()) {
      x = uTCombat::pc.TX[lr];
      rt::str(rt::fi(uTCombat::pv.shld[lr], 3), uTCombat::pv.s);
      uScreen::WriteXY(x, 19, rt::cat(rt::lit("Shield:   "), rt::sv(uTCombat::pv.s), rt::lit("% ("), rt::sv(uStrF::NStr0(uTCombat::pv.shpw[lr])), rt::lit("tw)")));
      rt::str(rt::fi(uTCombat::pv.dam[lr], 3), uTCombat::pv.s);
      uScreen::WriteXY(x, 20, rt::cat(rt::lit("Damage:   "), rt::sv(uTCombat::pv.s), rt::lit("%")));
      if (lr == uVPAData::Left || uTCombat::pv.planet == 0) {
        rt::str(rt::fi(uTCombat::pv.crew[lr], 4), uTCombat::pv.s);
        uScreen::WriteXY(x, 21, rt::cat(rt::lit("Crew  :   "), rt::sv(uTCombat::pv.s)));
      }
      if (uTCombat::pv.tl[lr] > 0 && (uTCombat::pv.launs[lr] | uTCombat::pv.tf[lr]) > 0) {
        rt::str(rt::fi(uTCombat::pv.tf[lr], 4), uTCombat::pv.s);
        uScreen::WriteXY(x, 22, rt::cat(rt::lit("Torps :   "), rt::sv(uTCombat::pv.s)));
        rt::sassign(uTCombat::pv.s, rt::sv(uVPAData::v.Torps[uTCombat::pv.tl[lr]].name));
        uStrF::Trim(rt::as<rt::PStr<255>>(uTCombat::pv.s));
        uScreen::WriteXY(x, 23, rt::cat(rt::sv(uTCombat::pv.s), rt::sv(uStrF::Proper(uTCombat::pv.launs[lr], rt::PStr<20>(rt::lit(" tube")))), rt::lit(" ("), rt::sv(uStrF::NStr00(uTCombat::pv.launs[lr], rt::PStr<20>(rt::lit("NTP")))), rt::lit(")")));
      } else if ((uTCombat::pv.bays[lr] | uTCombat::pv.tf[lr]) > 0) {
        rt::str(rt::fi(uTCombat::pv.tf[lr], 4), uTCombat::pv.s);
        uScreen::WriteXY(x, 22, rt::cat(rt::lit("Fgtrs :   "), rt::sv(uTCombat::pv.s)));
        uScreen::WriteXY(x, 23, rt::cat(rt::sv(uStrF::Proper(uTCombat::pv.bays[lr], rt::PStr<20>(rt::lit("Fighter bay")))), rt::lit(" ("), rt::sv(uStrF::NStr00(uTCombat::pv.bays[lr], rt::PStr<20>(rt::lit("NTP")))), rt::lit(")")));
      }
      if (uTCombat::pv.weaps[lr] > 0) {
        rt::sassign(uTCombat::pv.s, rt::sv(uVPAData::v.Beams[uTCombat::pv.wl[lr]].name));
        uStrF::Trim(rt::as<rt::PStr<255>>(uTCombat::pv.s));
        uScreen::WriteXY(x, 25, rt::cat(rt::sv(uStrF::Proper(uTCombat::pv.weaps[lr], rt::PStr<20>(rt::sv(uTCombat::pv.s)))), rt::lit(" ("), rt::sv(uStrF::NStr0(uTCombat::pv.weaps[lr])), rt::lit(")")));
      }
      x = uTCombat::pc.barX[lr];
      uTCombat::Gauge(x, uTCombat::bshY, uTCombat::_Green, 0, uTCombat::pv.shld[lr]);
      uTCombat::Gauge(x, uTCombat::bdaY, uTCombat::_Red, 0, uTCombat::pv.dam[lr]);
      if (lr == uVPAData::Left || uTCombat::pv.planet == 0) {
        uTCombat::Gauge(x, uTCombat::bcrY, uTCombat::_Yellow, 0, uTCombat::pv.crew[lr]);
      }
      uTCombat::Gauge(x, uTCombat::bamY, uptcgraph::White, 0, uTCombat::pv.tf[lr]);
    }
  }
  uTCombat::pv.bexpl0 = 0;
  uTCombat::pv.bkill0 = 0;
  uTCombat::pv.texpl0 = 0;
  uTCombat::pv.tkill0 = 0;
  uTCombat::Battle();
  if (Animate) {
    uptcgraph::ClearDevice();
  }
  for (rt::Up f68(lr, uVPAData::Left, uVPAData::Right); f68.go; f68.next()) {
    vcr.shld[lr] = uTCombat::pv.shld[lr];
    vcr.dd[lr].dam = uTCombat::pv.dam[lr];
    vcr.dd[lr].crew = uTCombat::pv.crew[lr];
    vcr.dd[lr].tfn = uTCombat::pv.tfn[lr];
    if (uTCombat::c.NuSquad[lr]) {
      vcr.dd[lr].weaps = uTCombat::pv.weaps[lr];
    }
    // 4.1.19: ships left in the squadron
    vcr.dd[lr].pic = uTCombat::pv.pic[lr];
  }
}

// destroyed: explosion at the end
i16 pvSX(i32 m) {
  i16 pvSX_r;
  pvSX_r = 320 + m / 100;
  return pvSX_r;
}

uVPAData::LRtype pvLR(uPVCRALG::TVcrSide side) {
  uVPAData::LRtype pvLR_r;
  if (side == uPVCRALG::vsLeft) {
    pvLR_r = uVPAData::Left;
  } else {
    pvLR_r = uVPAData::Right;
  }
  return pvLR_r;
}

i16 pvFY(uPVCRALG::TVcrSide side, i16 track) {
  i16 pvFY_r;
  if (side == uPVCRALG::vsLeft) {
    pvFY_r = uTCombat::pv.fy[1 + track % 10];
  } else {
    pvFY_r = uTCombat::pv.fy[11 + track % 10];
  }
  return pvFY_r;
}

rt::PStr<255> pvFmt1(i32 t, u8 w) {
  rt::PStr<255> r;
  Bool neg;
  rt::PStr<255> pvFmt1_r;
  neg = t < 0;
  if (neg) {
    t = -(i64)t;
  }
  rt::str(rt::fi(t / 10), r);
  rt::sassign(r, rt::cat(rt::sv(r), rt::lit("."), rt::chs((Char)(48 + t % 10))));
  if (neg) {
    rt::sassign(r, rt::cat(rt::lit("-"), rt::sv(r)));
  }
  while (r.len < w) {
    rt::sassign(r, rt::cat(rt::lit(" "), rt::sv(r)));
  }
  rt::sassign(pvFmt1_r, rt::sv(r));
  return pvFmt1_r;
}

void pvDrawFighter(i16 x, i16 y, i16 h, i16 c_) {
  if (!uTCombat::pv.Show) {
    return;
  }
  uptcgraph::SetColor(c_);
  h = h * 2 - 3;
  uptcgraph::Line(x + h, y - 2, x + h, y + 2);
  uptcgraph::Line(x + h, y - 2, x - h, y);
  uptcgraph::Line(x + h, y + 2, x - h, y);
}

void pvPutShip(uVPAData::LRtype lr) {
  if (uVPAData::c.useSVGA) {
    uTCombat::convertImage((void*)(uTCombat::v.img[lr]), rt::open(uTCombat::v.img256));
    uScreen::PortPutPic(uTCombat::pv.x[lr], uTCombat::pv.y[lr], (void*)&uTCombat::v.img256, uptcgraph::NormalPut);
  } else {
    uScreen::PortPutPic(uTCombat::pv.x[lr], uTCombat::pv.y[lr], (void*)(uTCombat::v.img[lr]), uptcgraph::NormalPut);
  }
}

void pvRefreshAmmo(uPVCRALG::TVcrSide side) {
  uVPAData::LRtype lr;
  i16 nf;
  uPVCRALG::TVcrObject oi;
  lr = uTCombat::pvLR(side);
  oi = uPVCRALG::VcrObjInfo(side);
  // as PVCR: only the fighters in the bays, not those in flight
  if (oi.numBays > 0) {
    nf = oi.numFighters;
  } else {
    nf = oi.numTorps;
  }
  if (uTCombat::pv.Show && (oi.numBays > 0 || oi.numLaunchers > 0)) {
    uTCombat::Gauge(uTCombat::pc.barX[lr], uTCombat::bamY, uptcgraph::White, uTCombat::pv.tf[lr], nf);
    rt::str(rt::fi(nf, 4), uTCombat::pv.s);
    uScreen::WriteXY(23 + (u8)lr * 40, 22, rt::PStr<255>(rt::sv(uTCombat::pv.s)));
  }
  uTCombat::pv.tf[lr] = nf;
}

void pvRefreshGauges(uPVCRALG::TVcrSide side) {
  uVPAData::LRtype lr;
  i16 ns;
  i16 nd;
  i16 nc;
  lr = uTCombat::pvLR(side);
  ns = uPVCRALG::VcrCurShield(side);
  nd = uPVCRALG::VcrCurDamage(side);
  nc = uPVCRALG::VcrCurCrew(side);
  if (uTCombat::pv.Show) {
    uTCombat::DrawShield(lr, uAuxF::Off);
    uTCombat::Gauge(uTCombat::pc.barX[lr], uTCombat::bshY, uTCombat::_Green, uTCombat::pv.shld[lr], ns);
    uTCombat::Gauge(uTCombat::pc.barX[lr], uTCombat::bdaY, uTCombat::_Red, uTCombat::pv.dam[lr], nd);
    if (lr == uVPAData::Left || uTCombat::pv.planet == 0) {
      uTCombat::Gauge(uTCombat::pc.barX[lr], uTCombat::bcrY, uTCombat::_Yellow, uTCombat::pv.crew[lr], nc);
    }
    uTCombat::pv.shld[lr] = ns;
    uTCombat::DrawShield(lr, uAuxF::On);
    uScreen::WriteXY(uTCombat::pc.TX[lr] + 8, 19, uTCombat::pvFmt1(uPVCRALG::VcrCurShieldT(side), 5));
    uScreen::WriteXY(uTCombat::pc.TX[lr] + 8, 20, uTCombat::pvFmt1(uPVCRALG::VcrCurDamageT(side), 5));
    if (lr == uVPAData::Left || uTCombat::pv.planet == 0) {
      uScreen::WriteXY(uTCombat::pc.TX[lr] + 8, 21, uTCombat::pvFmt1(uPVCRALG::VcrCurCrewT(side), 6));
    }
  }
  uTCombat::pv.shld[lr] = ns;
  uTCombat::pv.dam[lr] = nd;
  uTCombat::pv.crew[lr] = nc;
}

void pvShipPoint(uVPAData::LRtype lr, i16& px, i16& py) {
  i16 i;
  if (uTCombat::pv.nlas[lr] > 0) {
    i = rt::random32(uTCombat::pv.nlas[lr]) + 1;
    px = uTCombat::pv.x[lr] + uTCombat::pv.las[lr][i][1];
    py = uTCombat::pv.y[lr] + uTCombat::pv.las[lr][i][2];
  } else {
    px = uTCombat::pvSX(uPVCRALG::VcrObjectX((uPVCRALG::TVcrSide)(u8)lr));
    py = uTCombat::SY;
  }
}

// --- the 8 events of the visualizer (TVcrVisualizer of PVCRALG) ---
void pvStartFighter(uPVCRALG::TVcrSide side, i16 track) {
  uTCombat::pv.pvFX[side][track] = -1;
  uTCombat::pvRefreshAmmo(side);
}

void pvLandFighter(uPVCRALG::TVcrSide side, i16 track) {
  if (uTCombat::pv.pvFX[side][track] >= 0) {
    uTCombat::pvDrawFighter(uTCombat::pv.pvFX[side][track], uTCombat::pvFY(side, track), uTCombat::pv.pvFH[side][track], uptcgraph::Black);
  }
  uTCombat::pv.pvFX[side][track] = -1;
  uTCombat::pvRefreshAmmo(side);
}

void pvKillFighter(uPVCRALG::TVcrSide side, i16 track) {
  if (uTCombat::pv.pvFX[side][track] >= 0) {
    uTCombat::pvDrawFighter(uTCombat::pv.pvFX[side][track], uTCombat::pvFY(side, track), uTCombat::pv.pvFH[side][track], uptcgraph::Black);
    if (uTCombat::pv.Show) {
      uTCombat::Blast(uTCombat::pv.pvFX[side][track], uTCombat::pvFY(side, track));
    }
  }
  uTCombat::pv.pvFX[side][track] = -1;
  uTCombat::pvRefreshAmmo(side);
}

void pvFireBeam(uPVCRALG::TVcrSide side, i16 track, i16 target, i16 hit, i16 damage, i16 kill) {
  uPVCRALG::TVcrSide opp;
  i16 x1;
  i16 y1;
  i16 x2;
  i16 y2;
  i16 c_;
  if (side == uPVCRALG::vsLeft) {
    opp = uPVCRALG::vsRight;
  } else {
    opp = uPVCRALG::vsLeft;
  }
  if (uTCombat::pv.Show) {
    if (track < 0) {
      uTCombat::pvShipPoint(uTCombat::pvLR(side), x1, y1);
    } else {
      x1 = uTCombat::pvSX(uPVCRALG::VcrFighterX(side, track));
      y1 = uTCombat::pvFY(side, track);
    }
    if (target < 0) {
      uTCombat::pvShipPoint(uTCombat::pvLR(opp), x2, y2);
    } else {
      x2 = uTCombat::pvSX(uPVCRALG::VcrFighterX(opp, target));
      y2 = uTCombat::pvFY(opp, target);
    }
    if (track >= 0) {
      c_ = uTCombat::_Red;
    } else if (hit > 0) {
      c_ = uTCombat::pc.bclr[uTCombat::pvLR(side)];
    } else {
      c_ = uTCombat::_Gray;
    }
    if (track < 0) {
      uTCombat::Beam(x1, y1, x2, y2, c_, uTCombat::pv.wl[uTCombat::pvLR(side)]);
    } else {
      uTCombat::Beam(x1, y1, x2, y2, c_, 0);
    }
  }
  if (hit > 0 && target < 0) {
    uTCombat::pvRefreshGauges(opp);
  }
}

void pvFireTorpedo(uPVCRALG::TVcrSide side, i16 hit, i16 launcher) {
  uPVCRALG::TVcrSide opp;
  uVPAData::LRtype lr;
  i16 x1;
  i16 y1;
  i16 x2;
  i16 y2;
  if (side == uPVCRALG::vsLeft) {
    opp = uPVCRALG::vsRight;
  } else {
    opp = uPVCRALG::vsLeft;
  }
  lr = uTCombat::pvLR(side);
  if (uTCombat::pv.Show) {
    x1 = uTCombat::pvSX(uPVCRALG::VcrObjectX(side));
    y1 = uTCombat::SY + (launcher + 1 - (uTCombat::pv.launs[lr] + 1) / 2) * uTCombat::TR;
    if (hit >= 0) {
      uTCombat::pvShipPoint(uTCombat::pvLR(opp), x2, y2);
    } else {
      if (lr == uVPAData::Left) {
        x2 = uScreen::SRX + uTCombat::TR;
      } else {
        x2 = -5;
      }
      y2 = uTCombat::SY + ((launcher & 1) * 2 - 1) * uTCombat::SR * 2;
    }
    uTCombat::Torpedo(x1, y1, x2, y2, uTCombat::_Green, uAuxF::Min(uAuxF::Max(uTCombat::pv.tl[lr], 0), 10));
  }
  if (hit >= 0) {
    uTCombat::pvRefreshGauges(opp);
  }
  uTCombat::pvRefreshAmmo(side);
}

void pvKillObject(uPVCRALG::TVcrSide side) {
  i16 i;
  uTCombat::pv.pvDead[uTCombat::pvLR(side)] = true;
  if (uTCombat::pv.Show && uTCombat::pv.Beep) {
    for (rt::Up f69(i, 1, 150); f69.go; f69.next()) {
      uAuxF::Sound(100 + rt::random32(500));
      uTCombat::Delay(5);
    }
    uAuxF::NoSound();
  }
}

void pvUpdateBeam(uPVCRALG::TVcrSide side, i16 id) {
  uVPAData::LRtype lr;
  if (id < 0 || id >= uTCombat::pvMaxWpn) {
    return;
  }
  lr = uTCombat::pvLR(side);
  uTCombat::pv.bb[lr][id + 1] = uAuxF::Min(uPVCRALG::VcrBeamStatus(side, id) / 10, 100);
  uTCombat::Laser(lr, id + 1);
}

void pvUpdateLauncher(uPVCRALG::TVcrSide side, i16 id) {
  uVPAData::LRtype lr;
  i16 step;
  if (id < 0 || id >= uTCombat::pvMaxWpn) {
    return;
  }
  lr = uTCombat::pvLR(side);
  switch (uPVCRALG::VcrLauncherStatus(side, id)) {
  case 0 ... 499: {
    step = 1;
    break;
  }
  case 500 ... 999: {
    step = 15;
    break;
  }
  default: {
    step = 30;
    break;
  }
  }
  if (uTCombat::pv.cc[lr][id + 1] == step) {
    return;
  }
  uTCombat::pv.cc[lr][id + 1] = step;
  uTCombat::Launcher(lr, id + 1);
}

void pvDrawWeapons() {
  uPVCRALG::TVcrSide side;
  uPVCRALG::TVcrObject oi;
  i16 i;
  rt::fill(&uTCombat::pv.bb, 80, (int)0);
  rt::fill(&uTCombat::pv.cc, 80, (int)0);
  for (rt::Up f70(side, uPVCRALG::vsLeft, uPVCRALG::vsRight); f70.go; f70.next()) {
    oi = uPVCRALG::VcrObjInfo(side);
    for (rt::Up f71(i, 0, uAuxF::Min(oi.numBeams, 10) - 1); f71.go; f71.next()) {
      uTCombat::pvUpdateBeam(side, i);
    }
    for (rt::Up f72(i, 0, uAuxF::Min(oi.numLaunchers, 10) - 1); f72.go; f72.next()) {
      uTCombat::pvUpdateLauncher(side, i);
    }
  }
}

void pvUpdateShips() {
  i16 nx;
  if (!uTCombat::pv.Show) {
    return;
  }
  uTCombat::pv.SX[uVPAData::Left] = uTCombat::pvSX(uPVCRALG::VcrObjectX(uPVCRALG::vsLeft));
  uTCombat::pv.SX[uVPAData::Right] = uTCombat::pvSX(uPVCRALG::VcrObjectX(uPVCRALG::vsRight));
  uTCombat::pv.Dist = uPVCRALG::VcrDistance() / 100;
  rt::str(rt::fi(uTCombat::pv.Dist, 3), uTCombat::pv.s);
  uScreen::WriteXY(42, 17, rt::PStr<255>(rt::sv(uTCombat::pv.s)));
  nx = uTCombat::pv.SX[uVPAData::Left] - uTCombat::pv.szx[uVPAData::Left] / 2;
  if (uTCombat::pv.planet != 0) {
    if (nx > uTCombat::pv.x[uVPAData::Right] - 10 - uTCombat::pv.szx[uVPAData::Left]) {
      nx = uTCombat::pv.x[uVPAData::Right] - 10 - uTCombat::pv.szx[uVPAData::Left];
    }
  }
  if (nx < 0) {
    nx = 0;
  }
  if (nx != uTCombat::pv.x[uVPAData::Left]) {
    uTCombat::DrawShield(uVPAData::Left, uAuxF::Off);
    uTCombat::pv.x[uVPAData::Left] = nx;
  }
  uTCombat::DrawShield(uVPAData::Left, uAuxF::On);
  uTCombat::pvPutShip(uVPAData::Left);
  if (uTCombat::pv.planet == 0) {
    nx = uTCombat::pv.SX[uVPAData::Right] - uTCombat::pv.szx[uVPAData::Right] / 2;
    if (nx > uScreen::SRX + 1 - uTCombat::pv.szx[uVPAData::Right]) {
      nx = uScreen::SRX + 1 - uTCombat::pv.szx[uVPAData::Right];
    }
    if (nx != uTCombat::pv.x[uVPAData::Right]) {
      uTCombat::DrawShield(uVPAData::Right, uAuxF::Off);
      uTCombat::pv.x[uVPAData::Right] = nx;
    }
  }
  uTCombat::DrawShield(uVPAData::Right, uAuxF::On);
  uTCombat::pvPutShip(uVPAData::Right);
}

void pvUpdateFighters() {
  uPVCRALG::TVcrSide side;
  i16 track;
  i16 nx;
  i16 h;
  i16 c_;
  i16 st;
  if (!uTCombat::pv.Show) {
    return;
  }
  for (rt::Up f73(side, uPVCRALG::vsLeft, uPVCRALG::vsRight); f73.go; f73.next()) {
    for (rt::Up f74(track, 0, 49); f74.go; f74.next()) {
      st = uPVCRALG::VcrFighterStatus(side, track);
      if (st != 0) {
        if (uTCombat::pv.pvFX[side][track] >= 0) {
          uTCombat::pvDrawFighter(uTCombat::pv.pvFX[side][track], uTCombat::pvFY(side, track), uTCombat::pv.pvFH[side][track], uptcgraph::Black);
        }
        nx = uTCombat::pvSX(uPVCRALG::VcrFighterX(side, track));
        if (st == 1) {
          h = uAuxF::IIF(side == uPVCRALG::vsLeft, 1, 2);
        } else {
          h = uAuxF::IIF(side == uPVCRALG::vsLeft, 2, 1);
        }
        if (side == uPVCRALG::vsLeft) {
          c_ = uTCombat::_Green;
        } else {
          c_ = uTCombat::_Yellow;
        }
        uTCombat::pvDrawFighter(nx, uTCombat::pvFY(side, track), h, c_);
        uTCombat::pv.pvFX[side][track] = nx;
        uTCombat::pv.pvFH[side][track] = h;
      } else if (uTCombat::pv.pvFX[side][track] >= 0) {
        uTCombat::pvDrawFighter(uTCombat::pv.pvFX[side][track], uTCombat::pvFY(side, track), uTCombat::pv.pvFH[side][track], uptcgraph::Black);
        uTCombat::pv.pvFX[side][track] = -1;
      }
    }
  }
}

struct CombatPHost_F {
  uVPAData::VCRData& vcr;
  Bool Animate;
  u8 speed;
  Bool Sounds;
  Bool KeyIntr;
  u16 caps;
  Bool phost3;
  Bool simul;
  uPVCRALG::TVcrObject lobj;
  uPVCRALG::TVcrObject robj;
  u16 seed;
  u16 sig;
  u16 flags;
  u16 btype;
  uPVCRALG::TVcrVisualizer vis;
  uVPAData::LRtype lr;
  i16 xx;
  i16 yy1;
  i16 yy2;
  i16 p;
  uPVCRALG::TVcrSide side;
  i16 track;
  u16 ch;
  i16 ex;
  uPVCRALG::TVcrResult res;
  Bool aborted;
  i16 RClass(i16 p) {
    i16 RClass_r;
    if (rt::in(uVPAData::c.Race[p], {{1,1}, {2,2}, {5,5}})) {
      RClass_r = uVPAData::c.Race[p];
    } else {
      RClass_r = 3;
    }
    return RClass_r;
  }
  i16 SimOwner(uVPAData::LRtype lr, i16 rc) {
    i16 p;
    i16 SimOwner_r;
    SimOwner_r = 1;
    if (rt::in(uTCombat::c.PvcrSimPlayer[lr], {{1,11}}) && RClass(uTCombat::c.PvcrSimPlayer[lr]) == rc) {
      SimOwner_r = uTCombat::c.PvcrSimPlayer[lr];
      return SimOwner_r;
    }
    for (rt::Down f75(p, 11, 1); f75.go; f75.next()) {
      if (RClass(p) == rc) {
        SimOwner_r = p;
      }
    }
    return SimOwner_r;
  }
  void run() {
    uTCombat::pv.Show = Animate;
    uTCombat::pv.Beep = Sounds;
    uTCombat::pv.KeyStop = KeyIntr;
    uTCombat::pc.WAIT = (10 - speed) * uTCombat::DDelay;
    uTCombat::pv.planet = vcr.planet;
    uTCombat::pv.r = vcr.K0;
    uPVCRALG::MapVCR(vcr, lobj, robj, seed, sig, flags, btype);
    if (simul) {
      lobj.race = vcr.dd[uVPAData::Left].race;
      lobj.owner = SimOwner(uVPAData::Left, lobj.race);
      robj.race = vcr.dd[uVPAData::Right].race;
      robj.owner = SimOwner(uVPAData::Right, robj.race);
    }
    for (rt::Up f76(lr, uVPAData::Left, uVPAData::Right); f76.go; f76.next()) {
      uTCombat::pv.shpw[lr] = vcr.shpw[lr];
      uTCombat::pv.dam[lr] = vcr.dd[lr].dam;
      uTCombat::pv.crew[lr] = vcr.dd[lr].crew;
      uTCombat::pv.race[lr] = vcr.dd[lr].race;
      uTCombat::pv.pic[lr] = vcr.dd[lr].pic;
      uTCombat::pv.wl[lr] = vcr.dd[lr].wl;
      uTCombat::pv.bays[lr] = vcr.dd[lr].bays;
      uTCombat::pv.tl[lr] = vcr.dd[lr].tl;
      uTCombat::pv.shld[lr] = uAuxF::Max(vcr.shld[lr], 0);
      rt::sassign(uTCombat::pv.name[lr], rt::sv(vcr.dd[lr].name));
    }
    // counts as PVCRALG sees them (weaps has the experience level in its high byte,
    // launs of a planet with tubes the torpedoes)
    uTCombat::pv.weaps[uVPAData::Left] = uAuxF::Min(lobj.numBeams, 20);
    uTCombat::pv.weaps[uVPAData::Right] = uAuxF::Min(robj.numBeams, 20);
    uTCombat::pv.launs[uVPAData::Left] = uAuxF::Min(lobj.numLaunchers, 20);
    uTCombat::pv.launs[uVPAData::Right] = uAuxF::Min(robj.numLaunchers, 20);
    if (lobj.numBays > 0) {
      uTCombat::pv.tfn[uVPAData::Left] = lobj.numFighters;
    } else {
      uTCombat::pv.tfn[uVPAData::Left] = lobj.numTorps;
    }
    if (robj.numBays > 0) {
      uTCombat::pv.tfn[uVPAData::Right] = robj.numFighters;
    } else {
      uTCombat::pv.tfn[uVPAData::Right] = robj.numTorps;
    }
    uTCombat::pv.tf[uVPAData::Left] = uTCombat::pv.tfn[uVPAData::Left];
    uTCombat::pv.tf[uVPAData::Right] = uTCombat::pv.tfn[uVPAData::Right];
    if (uTCombat::pv.pic[uVPAData::Right] == 0) {
      uTCombat::pv.pic[uVPAData::Right] = vcr.plnpic;
    }
    uStrF::Trim(rt::as<rt::PStr<255>>(uTCombat::pv.name[uVPAData::Left]));
    uStrF::LPad(rt::as<rt::PStr<255>>(uTCombat::pv.name[uVPAData::Left]), 20);
    uTCombat::pv.SX[uVPAData::Left] = uTCombat::pvSX(-29000);
    uTCombat::pv.SX[uVPAData::Right] = uTCombat::pvSX(29000);
    uTCombat::pv.Dist = uTCombat::pv.SX[uVPAData::Right] - uTCombat::pv.SX[uVPAData::Left];
    for (rt::Up f77(lr, uVPAData::Left, uVPAData::Right); f77.go; f77.next()) {
      uTCombat::pv.i = uAuxF::Max(100 - uTCombat::pv.dam[lr], 0);
      if (uTCombat::pv.i < uTCombat::pv.shld[lr]) {
        uTCombat::pv.shld[lr] = uTCombat::pv.i;
      }
    }
    if (uTCombat::pv.Show) {
      uTCombat::FightPic(uVPAData::Left, vcr);
      uTCombat::FightPic(uVPAData::Right, vcr);
      uptcgraph::ClearDevice();
      uTCombat::SetPal();
      uScreen::c.TextAttr = uptcgraph::White;
      uScreen::WriteXY(10, 0, rt::cat(rt::sv(uTCombat::pv.name[uVPAData::Left]), rt::lit("       versus       "), rt::sv(uTCombat::pv.name[uVPAData::Right])));
      uScreen::WriteXY(32, 17, rt::PStr<255>(rt::lit("Distance:    00")));
      uScreen::WriteXY(36, 1, rt::PStr<255>(rt::lit("PHost combat")));
      for (rt::Up f78(lr, uVPAData::Left, uVPAData::Right); f78.go; f78.next()) {
        xx = uTCombat::pc.TX[lr];
        if ((caps & 2) != 0 && (!simul || ((i64)((u16)vcr.dd[lr].weaps >> 8) & 255) > 0)) {
          // 4.1.73: the simulator has levels
          ex = (i64)((u16)vcr.dd[lr].weaps >> 8) & 255;
          if (ex > uVPAData::c.NumExperienceLevels) {
            ex = 0;
          }
          uScreen::WriteXY(xx, 18, rt::cat(rt::lit("Rank  : "), rt::sv(uPVCRALG::ExpLevelName(ex))));
        }
        uScreen::WriteXY(xx, 19, rt::cat(rt::lit("Shield: "), rt::sv(uTCombat::pvFmt1((i32)uTCombat::pv.shld[lr] * 10, 5)), rt::lit("% ("), rt::sv(uStrF::NStr0(uTCombat::pv.shpw[lr])), rt::lit("tw)")));
        uScreen::WriteXY(xx, 20, rt::cat(rt::lit("Damage: "), rt::sv(uTCombat::pvFmt1((i32)uTCombat::pv.dam[lr] * 10, 5)), rt::lit("%")));
        if (lr == uVPAData::Left || uTCombat::pv.planet == 0) {
          uScreen::WriteXY(xx, 21, rt::cat(rt::lit("Crew  : "), rt::sv(uTCombat::pvFmt1((i32)uTCombat::pv.crew[lr] * 10, 6))));
        }
        if (uTCombat::pv.tl[lr] > 0 && (uTCombat::pv.launs[lr] | uTCombat::pv.tf[lr]) > 0 && uTCombat::pv.tl[lr] <= 10) {
          rt::str(rt::fi(uTCombat::pv.tf[lr], 4), uTCombat::pv.s);
          uScreen::WriteXY(xx, 22, rt::cat(rt::lit("Torps :   "), rt::sv(uTCombat::pv.s)));
          rt::sassign(uTCombat::pv.s, rt::sv(uVPAData::v.Torps[uTCombat::pv.tl[lr]].name));
          uStrF::Trim(rt::as<rt::PStr<255>>(uTCombat::pv.s));
          uScreen::WriteXY(xx, 23, rt::cat(rt::sv(uTCombat::pv.s), rt::sv(uStrF::Proper(uTCombat::pv.launs[lr], rt::PStr<20>(rt::lit(" tube")))), rt::lit(" ("), rt::sv(uStrF::NStr00(uTCombat::pv.launs[lr], rt::PStr<20>(rt::lit("NTP")))), rt::lit(")")));
        } else if ((uTCombat::pv.bays[lr] | uTCombat::pv.tf[lr]) > 0) {
          rt::str(rt::fi(uTCombat::pv.tf[lr], 4), uTCombat::pv.s);
          uScreen::WriteXY(xx, 22, rt::cat(rt::lit("Fgtrs :   "), rt::sv(uTCombat::pv.s)));
          uScreen::WriteXY(xx, 23, rt::cat(rt::sv(uStrF::Proper(uTCombat::pv.bays[lr], rt::PStr<20>(rt::lit("Fighter bay")))), rt::lit(" ("), rt::sv(uStrF::NStr00(uTCombat::pv.bays[lr], rt::PStr<20>(rt::lit("NTP")))), rt::lit(")")));
        }
        if (uTCombat::pv.weaps[lr] > 0 && rt::in(uTCombat::pv.wl[lr], {{1,10}})) {
          rt::sassign(uTCombat::pv.s, rt::sv(uVPAData::v.Beams[uTCombat::pv.wl[lr]].name));
          uStrF::Trim(rt::as<rt::PStr<255>>(uTCombat::pv.s));
          uScreen::WriteXY(xx, 25, rt::cat(rt::sv(uStrF::Proper(uTCombat::pv.weaps[lr], rt::PStr<20>(rt::sv(uTCombat::pv.s)))), rt::lit(" ("), rt::sv(uStrF::NStr0(uTCombat::pv.weaps[lr])), rt::lit(")")));
        }
        xx = uTCombat::pc.barX[lr];
        uTCombat::Gauge(xx, uTCombat::bshY, uTCombat::_Green, 0, uTCombat::pv.shld[lr]);
        uTCombat::Gauge(xx, uTCombat::bdaY, uTCombat::_Red, 0, uTCombat::pv.dam[lr]);
        if (lr == uVPAData::Left || uTCombat::pv.planet == 0) {
          uTCombat::Gauge(xx, uTCombat::bcrY, uTCombat::_Yellow, 0, uTCombat::pv.crew[lr]);
        }
        uTCombat::Gauge(xx, uTCombat::bamY, uptcgraph::White, 0, uTCombat::pv.tf[lr]);
      }
      uTCombat::pv.szx[uVPAData::Left] = (*rt::nn(uTCombat::v.img[uVPAData::Left]))[1] + 1;
      uTCombat::pv.szx[uVPAData::Right] = (*rt::nn(uTCombat::v.img[uVPAData::Right]))[1] + 1;
      uTCombat::pv.szy[uVPAData::Left] = (*rt::nn(uTCombat::v.img[uVPAData::Left]))[2] + 1;
      uTCombat::pv.szy[uVPAData::Right] = (*rt::nn(uTCombat::v.img[uVPAData::Right]))[2] + 1;
      uTCombat::pv.x[uVPAData::Left] = uAuxF::Max(uTCombat::pv.SX[uVPAData::Left] - uTCombat::pv.szx[uVPAData::Left] / 2, 0);
      if (uTCombat::pv.planet == 0) {
        uTCombat::pv.x[uVPAData::Right] = uAuxF::Min(uTCombat::pv.SX[uVPAData::Right] - uTCombat::pv.szx[uVPAData::Right] / 2, uScreen::SRX + 1 - uTCombat::pv.szx[uVPAData::Right]);
      } else {
        uTCombat::pv.x[uVPAData::Right] = 570 - uTCombat::pv.szx[uVPAData::Right] / 2;
      }
      // the planet stands where the THost viewer has it
      uTCombat::pv.y[uVPAData::Left] = uTCombat::SY - uTCombat::pv.szy[uVPAData::Left] / 2;
      uTCombat::pv.y[uVPAData::Right] = uTCombat::SY - uTCombat::pv.szy[uVPAData::Right] / 2;
      yy1 = uTCombat::pv.szy[uVPAData::Left];
      yy2 = uTCombat::pv.szy[uVPAData::Right];
      // fighter rows as in Battle
      if (yy1 > yy2) {
        yy2 = uTCombat::pv.y[uVPAData::Left] + yy1;
        yy1 = uTCombat::pv.y[uVPAData::Left];
      } else {
        yy1 = uTCombat::pv.y[uVPAData::Right];
        yy2 = uTCombat::pv.y[uVPAData::Right] + yy2;
      }
      for (rt::Up f79(p, 1, 10); f79.go; f79.next()) {
        uTCombat::pv.fy[p] = yy1 - uTCombat::FR * p;
        uTCombat::pv.fy[p + 10] = yy2 + uTCombat::FR * p;
      }
    }
    for (rt::Up f80(side, uPVCRALG::vsLeft, uPVCRALG::vsRight); f80.go; f80.next()) {
      for (rt::Up f81(track, 0, 49); f81.go; f81.next()) {
        uTCombat::pv.pvFX[side][track] = -1;
        uTCombat::pv.pvFH[side][track] = 1;
      }
    }
    uTCombat::pv.pvDead[uVPAData::Left] = false;
    uTCombat::pv.pvDead[uVPAData::Right] = false;
    vis.startFighter = &uTCombat::pvStartFighter;
    vis.landFighter = &uTCombat::pvLandFighter;
    vis.killFighter = &uTCombat::pvKillFighter;
    vis.fireBeam = &uTCombat::pvFireBeam;
    vis.fireTorpedo = &uTCombat::pvFireTorpedo;
    vis.updateBeam = &uTCombat::pvUpdateBeam;
    vis.updateLauncher = &uTCombat::pvUpdateLauncher;
    vis.killObject = &uTCombat::pvKillObject;
    uPVCRALG::SetCapabilities(caps);
    uPVCRALG::SetPhost3(phost3);
    uPVCRALG::InitBattle(lobj, robj, seed, vis);
    uTCombat::pvDrawWeapons();
    aborted = uAuxF::No;
    while (uPVCRALG::PlayCycle()) {
      if (uTCombat::pv.Show) {
        uTCombat::pvUpdateShips();
        uTCombat::pvUpdateFighters();
        uTCombat::Delay(uTCombat::pc.WAIT);
        if (!uTCombat::c.AtOnce && uKeyboard::KeyPressed()) {
          ch = uKeyboard::ReadKey();
          switch (ch) {
          case 27: {
            uTCombat::pv.Show = uAuxF::No;
            break;
          }
          case 49 ... 57: {
            uTCombat::pc.WAIT = (10 - (ch - 48)) * uTCombat::DDelay;
            break;
          }
          case 45: {
            if (uTCombat::pc.WAIT < 45) {
              uTCombat::pc.WAIT += uTCombat::DDelay;
            }
            break;
          }
          case 43: {
            if (uTCombat::pc.WAIT > 5) {
              uTCombat::pc.WAIT -= uTCombat::DDelay;
            }
            break;
          }
          case 111: {
            uTCombat::pv.Beep = !uTCombat::pv.Beep;
            break;
          }
          }
        }
      } else if (uTCombat::pv.KeyStop && uKeyboard::FastKeyPressed()) {
        aborted = uAuxF::Yes;
        break;
      }
    }
    if (aborted) {
      return;
    }
    // message list: the next key comes, no result needed
    uPVCRALG::DoneBattle(lobj, robj);
    uTCombat::pvRefreshGauges(uPVCRALG::vsLeft);
    uTCombat::pvRefreshGauges(uPVCRALG::vsRight);
    uTCombat::pvRefreshAmmo(uPVCRALG::vsLeft);
    uTCombat::pvRefreshAmmo(uPVCRALG::vsRight);
    if (uTCombat::pv.Show) {
      for (rt::Up f82(lr, uVPAData::Left, uVPAData::Right); f82.go; f82.next()) {
        if (uTCombat::pv.pvDead[lr]) {
          uTCombat::DrawShield(lr, uAuxF::Off);
          uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Black);
          uptcgraph::Bar(uTCombat::pv.x[lr], uTCombat::pv.y[lr], uTCombat::pv.x[lr] + uTCombat::pv.szx[lr] - 1, uTCombat::pv.y[lr] + uTCombat::pv.szy[lr] - 1);
          xx = uTCombat::pv.x[lr] + uTCombat::pv.szx[lr] / 2;
          uTCombat::LoadPic(lr, uTCombat::ExplPic, uAuxF::No, uAuxF::No, uAuxF::Yes, uAuxF::Yes);
          uTCombat::pv.szx[lr] = (*rt::nn(uTCombat::v.img[lr]))[1] + 1;
          uTCombat::pv.szy[lr] = (*rt::nn(uTCombat::v.img[lr]))[2] + 1;
          uTCombat::pv.x[lr] = xx - uTCombat::pv.szx[lr] / 2;
          uTCombat::pv.y[lr] = uTCombat::SY - uTCombat::pv.szy[lr] / 2;
          uTCombat::SetPal();
          if (uVPAData::c.useSVGA) {
            uTCombat::convertImage((void*)(uTCombat::v.img[lr]), rt::open(uTCombat::v.img256));
            uScreen::PortPutPic(uTCombat::pv.x[lr], uTCombat::pv.y[lr], (void*)&uTCombat::v.img256, uptcgraph::OrPut);
          } else {
            uScreen::PortPutPic(uTCombat::pv.x[lr], uTCombat::pv.y[lr], (void*)(uTCombat::v.img[lr]), uptcgraph::OrPut);
          }
        }
      }
    }
    vcr.shld[uVPAData::Left] = uPVCRALG::VcrCurShield(uPVCRALG::vsLeft);
    vcr.shld[uVPAData::Right] = uPVCRALG::VcrCurShield(uPVCRALG::vsRight);
    vcr.dd[uVPAData::Left].dam = uPVCRALG::VcrCurDamage(uPVCRALG::vsLeft);
    vcr.dd[uVPAData::Right].dam = uPVCRALG::VcrCurDamage(uPVCRALG::vsRight);
    vcr.dd[uVPAData::Left].crew = uPVCRALG::VcrCurCrew(uPVCRALG::vsLeft);
    vcr.dd[uVPAData::Right].crew = uPVCRALG::VcrCurCrew(uPVCRALG::vsRight);
    vcr.dd[uVPAData::Left].tfn = uTCombat::pv.tf[uVPAData::Left];
    vcr.dd[uVPAData::Right].tfn = uTCombat::pv.tf[uVPAData::Right];
    // fighters or torpedoes left
    res = uPVCRALG::BattleResult();
    if (res.leftDestroyed) {
      vcr.dd[uVPAData::Left].pic = uTCombat::ExplPic;
    } else if (res.leftCaptured) {
      vcr.dd[uVPAData::Left].pic = uTCombat::SurrPic;
    }
    if (res.rightDestroyed) {
      vcr.dd[uVPAData::Right].pic = uTCombat::ExplPic;
    } else if (res.rightCaptured) {
      vcr.dd[uVPAData::Right].pic = uTCombat::SurrPic;
    }
    if (uTCombat::pv.Show && (res.leftCaptured || res.rightCaptured)) {
      if (res.leftCaptured) {
        uTCombat::Lemmings(uVPAData::Left);
      } else {
        uTCombat::Lemmings(uVPAData::Right);
      }
      uScreen::c.TextAttr = uTCombat::_Yellow;
      uScreen::WriteXY(28, 2, rt::PStr<255>(rt::lit("SHIP HAS BEEN CAPTURED!")));
    }
    if (uTCombat::pv.Show) {
      EndWait();
    }
    // pause at the end, as the THost viewer
    if (Animate) {
      uptcgraph::ClearDevice();
    }
  }
};
void CombatPHost(uVPAData::VCRData& vcr, Bool Animate, u8 speed, Bool Sounds, Bool KeyIntr, u16 caps, Bool phost3, Bool simul) {
  CombatPHost_F f_{vcr, Animate, speed, Sounds, KeyIntr, caps, phost3, simul};
  f_.run();
}

void TCombatInit(Bool VCRPalette) {
  uVPAData::CheckMem(uTCombat::RSize);
  rt::getmem(uTCombat::pv.rbuf, uTCombat::RSize);
  uVPAData::CheckMem(10816);
  // 104!! the rightmost col is omitted
  rt::getmem(uTCombat::pv.buf, 10816);
  uVPAData::CheckMem(uTCombat::ImgSize);
  rt::getmem(uTCombat::v.img[uVPAData::Left], uTCombat::ImgSize);
  uVPAData::CheckMem(uTCombat::ImgSize);
  rt::getmem(uTCombat::v.img[uVPAData::Right], uTCombat::ImgSize);
  if (VCRPalette) {
    rt::move(&uTCombat::pc.VCRpal, &uTCombat::v.pal, 48);
  } else {
    rt::move(&uTCombat::pc.PLpal, &uTCombat::v.pal, 48);
  }
}

void TCombatFinish() {
  rt::freemem((void*)uTCombat::pv.rbuf);
  rt::freemem((void*)uTCombat::pv.buf);
  rt::freemem((void*)uTCombat::v.img[uVPAData::Left]);
  rt::freemem((void*)uTCombat::v.img[uVPAData::Right]);
  if (uVPAData::c.useSVGA) {
    uScreen::PortSetGraphMode(3);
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
