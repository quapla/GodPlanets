// Part of GodPlanets. First version translated from vpa64/src/vpa/screen.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// *******************************************************************
// * SCREEN.PAS - Main Part - Screen Output
// *
// * $Id: screen.pas,v 1.69 2014/01/11 11:40:04 sfplanets Exp $
// *
// *
// *******************************************************************
#include "Screen.h"
#include "gp_pics.h"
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
#include "NuRules.h"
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
namespace uScreen {
V_ v;
C_ c;
struct item;
constexpr int baColor = uptcgraph::Yellow;
constexpr int baDelay = 7;
constexpr int Cp437N = 32;
using Font16 = rt::Arr<rt::Arr<u8,0,15>,0,255>;
using iptr = uScreen::item*;
#pragma pack(push,1)
struct item {
  uScreen::item* next;
  i16 n;
  u8 c_;
  rt::PStr<50> text;
};
#pragma pack(pop)
static_assert(sizeof(item)==62);
void WriteChar(u8 x, u8 y, i16 attr, Char c_);
uScreen::item* FindItem(u8 n);
void CenterPlanetID(i16& n);
i16 HullChoice(i16 x, i16 y, i16 cur, Bool restore, Bool build);
rt::PStr<255> NuHoverText(i16 x, i16 y);
#pragma pack(push,1)
struct PV {
  i32 ti0;
  rt::Arr<rt::Arr<i16,1,3>,0,15> PortPal0;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  uScreen::item* Menu = nullptr;
  u8 tic = 1;
  u8 bac = uScreen::baColor;
  void* VGABuf = nullptr;
  rt::Arr<u8,0,4095> StandardFont = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 124, 254, 146, 146, 186, 238, 238, 254, 124, 84, 124, 56, 0, 0, 255, 255, 131, 1, 109, 109, 69, 
        17, 17, 1, 131, 171, 131, 199, 255, 255, 0, 0, 108, 238, 254, 254, 254, 124, 124, 56, 56, 16, 16, 0, 0, 0, 0, 0, 16, 56, 56, 124, 124, 254, 124, 124, 
        56, 56, 16, 0, 0, 0, 0, 0, 56, 56, 56, 16, 214, 254, 254, 214, 16, 16, 56, 0, 0, 0, 0, 0, 16, 56, 56, 124, 124, 254, 254, 214, 16, 16, 56, 0, 0, 0, 0, 
        0, 0, 0, 24, 60, 60, 60, 60, 24, 0, 0, 0, 0, 0, 0, 255, 255, 255, 255, 231, 195, 195, 195, 195, 231, 255, 255, 255, 255, 255, 255, 0, 0, 0, 60, 36, 
        102, 66, 66, 66, 102, 36, 60, 0, 0, 0, 0, 255, 255, 255, 195, 219, 153, 189, 189, 189, 153, 219, 195, 255, 255, 255, 255, 0, 0, 30, 6, 10, 10, 16, 112, 
        136, 136, 136, 136, 112, 0, 0, 0, 0, 0, 56, 68, 68, 68, 68, 56, 16, 16, 124, 16, 16, 0, 0, 0, 0, 0, 16, 24, 20, 20, 18, 18, 16, 16, 112, 240, 224, 0, 
        0, 0, 0, 32, 48, 40, 36, 50, 42, 38, 34, 226, 194, 2, 14, 12, 0, 0, 0, 0, 0, 130, 40, 84, 56, 254, 56, 84, 40, 130, 0, 0, 0, 0, 0, 0, 0, 0, 128, 224, 
        248, 254, 248, 224, 128, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 14, 62, 254, 62, 14, 2, 0, 0, 0, 0, 0, 0, 16, 56, 124, 254, 56, 56, 56, 56, 56, 254, 124, 56, 
        16, 0, 0, 0, 0, 36, 36, 36, 36, 36, 36, 36, 0, 0, 36, 36, 0, 0, 0, 0, 0, 127, 146, 146, 146, 146, 114, 18, 18, 18, 18, 18, 0, 0, 0, 0, 56, 68, 64, 32, 
        88, 132, 130, 66, 52, 8, 4, 68, 56, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 126, 126, 126, 126, 126, 0, 0, 0, 0, 16, 56, 124, 84, 16, 16, 16, 16, 84, 124, 56, 
        16, 0, 255, 0, 0, 0, 16, 56, 124, 254, 56, 56, 56, 56, 56, 56, 56, 0, 0, 0, 0, 0, 56, 56, 56, 56, 56, 56, 56, 254, 124, 56, 16, 0, 0, 0, 0, 0, 0, 0, 8, 
        12, 254, 255, 254, 12, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 16, 48, 127, 255, 127, 48, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 64, 64, 64, 64, 64, 126, 0, 0, 0, 0, 
        0, 0, 0, 0, 0, 0, 36, 102, 255, 102, 36, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 16, 16, 56, 56, 124, 124, 254, 0, 0, 0, 0, 0, 0, 0, 0, 0, 254, 124, 124, 56, 56, 
        16, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 48, 48, 48, 48, 48, 48, 48, 48, 0, 0, 48, 0, 0, 0, 0, 0, 102, 102, 34, 68, 
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 108, 108, 254, 108, 108, 108, 108, 108, 254, 108, 108, 0, 0, 0, 0, 24, 126, 219, 219, 216, 216, 126, 27, 27, 219, 
        219, 126, 24, 0, 0, 0, 112, 216, 218, 118, 12, 24, 48, 96, 220, 182, 54, 28, 0, 0, 0, 0, 0, 112, 216, 216, 216, 216, 112, 94, 204, 204, 204, 118, 0, 0, 
        0, 0, 0, 24, 24, 8, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 12, 24, 48, 48, 96, 96, 96, 96, 96, 48, 48, 24, 12, 0, 0, 0, 192, 96, 48, 48, 24, 24, 24, 24, 
        24, 48, 48, 96, 192, 0, 0, 0, 0, 0, 0, 24, 219, 126, 60, 126, 219, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 48, 48, 252, 48, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
        0, 0, 0, 0, 0, 0, 0, 48, 48, 16, 32, 0, 0, 0, 0, 0, 0, 0, 0, 126, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 48, 48, 0, 0, 0, 0, 3, 3, 6, 
        6, 12, 12, 24, 24, 24, 48, 48, 96, 96, 0, 0, 0, 0, 124, 198, 206, 206, 222, 214, 246, 230, 230, 198, 124, 0, 0, 0, 0, 0, 24, 56, 24, 24, 24, 24, 24, 
        24, 24, 24, 60, 0, 0, 0, 0, 0, 124, 198, 198, 198, 6, 12, 24, 48, 96, 192, 254, 0, 0, 0, 0, 0, 124, 198, 198, 6, 28, 6, 6, 198, 198, 198, 124, 0, 0, 0, 
        0, 0, 12, 28, 44, 44, 76, 76, 140, 140, 254, 12, 30, 0, 0, 0, 0, 0, 252, 192, 192, 252, 134, 6, 6, 6, 198, 198, 124, 0, 0, 0, 0, 0, 60, 96, 192, 192, 
        252, 198, 198, 198, 198, 198, 124, 0, 0, 0, 0, 0, 254, 6, 12, 12, 24, 24, 48, 48, 48, 48, 48, 0, 0, 0, 0, 0, 124, 198, 198, 198, 124, 198, 198, 198, 
        198, 198, 124, 0, 0, 0, 0, 0, 124, 198, 198, 198, 198, 198, 126, 6, 6, 198, 124, 0, 0, 0, 0, 0, 0, 0, 0, 48, 48, 0, 0, 0, 0, 48, 48, 0, 0, 0, 0, 0, 0, 
        0, 0, 48, 48, 0, 0, 0, 0, 48, 48, 16, 32, 0, 0, 0, 2, 6, 12, 24, 48, 96, 48, 24, 12, 6, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 126, 0, 126, 0, 0, 0, 0, 0, 0, 0, 
        0, 0, 64, 96, 48, 24, 12, 6, 12, 24, 48, 96, 64, 0, 0, 0, 0, 0, 124, 198, 198, 6, 12, 24, 24, 24, 0, 24, 24, 0, 0, 0, 0, 56, 68, 130, 158, 182, 182, 
        182, 182, 182, 154, 128, 126, 60, 0, 0, 0, 0, 62, 102, 198, 198, 198, 198, 198, 198, 254, 198, 198, 0, 0, 0, 0, 0, 252, 198, 198, 198, 252, 198, 198, 
        198, 198, 198, 252, 0, 0, 0, 0, 0, 124, 198, 198, 198, 192, 192, 192, 198, 198, 198, 124, 0, 0, 0, 0, 0, 248, 204, 198, 198, 198, 198, 198, 198, 198, 
        198, 252, 0, 0, 0, 0, 0, 254, 192, 192, 192, 248, 192, 192, 192, 192, 192, 254, 0, 0, 0, 0, 0, 254, 192, 192, 192, 192, 248, 192, 192, 192, 192, 192, 
        0, 0, 0, 0, 0, 124, 198, 198, 198, 192, 222, 198, 198, 198, 206, 118, 0, 0, 0, 0, 0, 198, 198, 198, 198, 198, 254, 198, 198, 198, 198, 198, 0, 0, 0, 0, 
        0, 120, 48, 48, 48, 48, 48, 48, 48, 48, 48, 120, 0, 0, 0, 0, 0, 30, 6, 6, 6, 6, 6, 6, 198, 198, 198, 124, 0, 0, 0, 0, 0, 198, 198, 204, 216, 216, 240, 
        216, 216, 204, 198, 198, 0, 0, 0, 0, 0, 192, 192, 192, 192, 192, 192, 192, 192, 192, 192, 254, 0, 0, 0, 0, 0, 195, 195, 231, 255, 219, 219, 219, 219, 
        195, 195, 195, 0, 0, 0, 0, 0, 198, 198, 230, 230, 246, 214, 222, 206, 206, 198, 198, 0, 0, 0, 0, 0, 124, 198, 198, 198, 198, 198, 198, 198, 198, 198, 
        124, 0, 0, 0, 0, 0, 252, 198, 198, 198, 198, 198, 252, 192, 192, 192, 192, 0, 0, 0, 0, 0, 124, 198, 198, 198, 198, 198, 198, 198, 214, 206, 124, 6, 6, 
        0, 0, 0, 252, 198, 198, 198, 198, 198, 252, 216, 204, 198, 198, 0, 0, 0, 0, 0, 124, 198, 198, 192, 192, 124, 6, 6, 198, 198, 124, 0, 0, 0, 0, 0, 255, 
        24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 0, 0, 0, 0, 0, 198, 198, 198, 198, 198, 198, 198, 198, 198, 198, 124, 0, 0, 0, 0, 0, 195, 195, 195, 102, 102, 
        102, 60, 60, 60, 24, 24, 0, 0, 0, 0, 0, 195, 195, 195, 219, 219, 219, 219, 219, 255, 255, 102, 0, 0, 0, 0, 0, 198, 198, 108, 108, 56, 56, 56, 108, 108, 
        198, 198, 0, 0, 0, 0, 0, 195, 195, 102, 102, 60, 60, 24, 24, 24, 24, 24, 0, 0, 0, 0, 0, 254, 6, 12, 12, 24, 56, 48, 96, 96, 192, 254, 0, 0, 0, 0, 60, 
        48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 60, 0, 0, 0, 192, 192, 96, 96, 48, 48, 24, 24, 24, 12, 12, 6, 6, 0, 0, 0, 120, 24, 24, 24, 24, 24, 24, 24, 
        24, 24, 24, 24, 120, 0, 0, 0, 16, 40, 68, 130, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, 0, 0, 32, 32, 16, 16, 0, 
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 124, 6, 6, 126, 198, 198, 198, 123, 0, 0, 0, 0, 0, 192, 192, 192, 252, 198, 198, 198, 198, 198, 198, 124, 
        0, 0, 0, 0, 0, 0, 0, 0, 124, 198, 198, 192, 192, 198, 198, 124, 0, 0, 0, 0, 0, 6, 6, 6, 126, 198, 198, 198, 198, 198, 198, 126, 0, 0, 0, 0, 0, 0, 0, 0, 
        124, 198, 198, 198, 254, 192, 192, 124, 0, 0, 0, 0, 0, 28, 48, 48, 48, 120, 48, 48, 48, 48, 48, 120, 0, 0, 0, 0, 0, 0, 0, 0, 126, 198, 198, 198, 198, 
        198, 126, 6, 6, 124, 0, 0, 0, 192, 192, 192, 252, 198, 198, 198, 198, 198, 198, 198, 0, 0, 0, 0, 0, 24, 24, 0, 56, 24, 24, 24, 24, 24, 24, 60, 0, 0, 0, 
        0, 0, 12, 12, 0, 28, 12, 12, 12, 12, 12, 12, 204, 204, 120, 0, 0, 0, 192, 192, 192, 198, 204, 216, 240, 240, 216, 204, 198, 0, 0, 0, 0, 0, 56, 24, 24, 
        24, 24, 24, 24, 24, 24, 24, 60, 0, 0, 0, 0, 0, 0, 0, 0, 254, 219, 219, 219, 219, 219, 219, 219, 0, 0, 0, 0, 0, 0, 0, 0, 252, 198, 198, 198, 198, 198, 
        198, 198, 0, 0, 0, 0, 0, 0, 0, 0, 124, 198, 198, 198, 198, 198, 198, 124, 0, 0, 0, 0, 0, 0, 0, 0, 252, 198, 198, 198, 198, 198, 198, 252, 192, 192, 
        192, 0, 0, 0, 0, 0, 124, 198, 198, 198, 198, 198, 198, 126, 6, 6, 0, 0, 0, 0, 0, 0, 220, 230, 198, 192, 192, 192, 192, 192, 0, 0, 0, 0, 0, 0, 0, 0, 
        124, 198, 192, 124, 6, 6, 198, 124, 0, 0, 0, 0, 0, 0, 16, 48, 48, 120, 48, 48, 48, 48, 48, 28, 0, 0, 0, 0, 0, 0, 0, 0, 198, 198, 198, 198, 198, 198, 
        198, 124, 0, 0, 0, 0, 0, 0, 0, 0, 198, 198, 198, 108, 124, 56, 56, 16, 0, 0, 0, 0, 0, 0, 0, 0, 195, 195, 195, 219, 219, 255, 231, 66, 0, 0, 0, 0, 0, 0, 
        0, 0, 198, 198, 108, 56, 56, 108, 198, 198, 0, 0, 0, 0, 0, 0, 0, 0, 198, 198, 198, 198, 198, 198, 126, 6, 6, 124, 0, 0, 0, 0, 0, 0, 254, 6, 12, 24, 48, 
        96, 192, 254, 0, 0, 0, 0, 12, 28, 24, 24, 24, 24, 48, 24, 24, 24, 24, 28, 12, 0, 0, 0, 0, 16, 16, 16, 16, 16, 0, 16, 16, 16, 16, 16, 0, 0, 0, 0, 96, 
        112, 48, 48, 48, 48, 24, 48, 48, 48, 48, 112, 96, 0, 0, 0, 96, 146, 146, 12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 16, 16, 40, 40, 68, 68, 130, 
        130, 254, 0, 0, 0, 0, 0, 126, 198, 198, 198, 198, 198, 254, 198, 198, 198, 198, 0, 0, 0, 0, 0, 252, 192, 192, 192, 252, 198, 198, 198, 198, 198, 252, 
        0, 0, 0, 0, 0, 252, 198, 198, 198, 252, 198, 198, 198, 198, 198, 252, 0, 0, 0, 0, 0, 254, 192, 192, 192, 192, 192, 192, 192, 192, 192, 192, 0, 0, 0, 0, 
        0, 62, 102, 102, 102, 102, 102, 102, 102, 102, 102, 255, 195, 0, 0, 0, 0, 254, 192, 192, 192, 192, 248, 192, 192, 192, 192, 254, 0, 0, 0, 0, 0, 219, 
        219, 219, 219, 126, 60, 126, 219, 219, 219, 219, 0, 0, 0, 0, 0, 124, 198, 198, 6, 12, 56, 12, 6, 198, 198, 124, 0, 0, 0, 0, 0, 198, 198, 206, 206, 222, 
        214, 246, 230, 230, 198, 198, 0, 0, 0, 56, 16, 198, 198, 206, 206, 222, 214, 246, 230, 230, 198, 198, 0, 0, 0, 0, 0, 198, 198, 204, 216, 240, 240, 216, 
        204, 198, 198, 198, 0, 0, 0, 0, 0, 30, 54, 54, 54, 102, 102, 102, 198, 198, 198, 198, 0, 0, 0, 0, 0, 198, 198, 238, 238, 254, 214, 214, 198, 198, 198, 
        198, 0, 0, 0, 0, 0, 198, 198, 198, 198, 198, 254, 198, 198, 198, 198, 198, 0, 0, 0, 0, 0, 124, 198, 198, 198, 198, 198, 198, 198, 198, 198, 124, 0, 0, 
        0, 0, 0, 254, 198, 198, 198, 198, 198, 198, 198, 198, 198, 198, 0, 0, 0, 0, 0, 252, 198, 198, 198, 198, 198, 198, 252, 192, 192, 192, 0, 0, 0, 0, 0, 
        124, 198, 198, 192, 192, 192, 192, 198, 198, 198, 124, 0, 0, 0, 0, 0, 255, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 0, 0, 0, 0, 0, 198, 198, 198, 198, 
        198, 198, 126, 6, 6, 198, 124, 0, 0, 0, 0, 0, 60, 24, 126, 219, 219, 219, 219, 219, 126, 24, 60, 0, 0, 0, 0, 0, 198, 198, 108, 108, 56, 56, 56, 108, 
        108, 198, 198, 0, 0, 0, 0, 0, 198, 198, 198, 198, 198, 198, 198, 198, 198, 198, 255, 3, 3, 0, 0, 0, 198, 198, 198, 198, 198, 198, 126, 6, 6, 6, 6, 0, 
        0, 0, 0, 0, 219, 219, 219, 219, 219, 219, 219, 219, 219, 219, 255, 0, 0, 0, 0, 0, 198, 198, 198, 198, 218, 218, 218, 218, 218, 218, 255, 3, 3, 0, 0, 0, 
        224, 96, 96, 96, 126, 99, 99, 99, 99, 99, 126, 0, 0, 0, 0, 0, 195, 195, 195, 195, 243, 219, 219, 219, 219, 219, 243, 0, 0, 0, 0, 0, 192, 192, 192, 192, 
        252, 198, 198, 198, 198, 198, 252, 0, 0, 0, 0, 0, 124, 198, 198, 6, 6, 62, 6, 6, 198, 198, 124, 0, 0, 0, 0, 0, 206, 219, 219, 219, 219, 251, 219, 219, 
        219, 219, 206, 0, 0, 0, 0, 0, 126, 198, 198, 198, 198, 198, 126, 54, 102, 102, 198, 0, 0, 0, 0, 0, 0, 0, 0, 124, 198, 6, 126, 198, 198, 206, 118, 0, 0, 
        0, 0, 2, 126, 252, 128, 252, 198, 198, 198, 198, 198, 198, 124, 0, 0, 0, 0, 0, 0, 0, 0, 252, 198, 198, 252, 198, 198, 198, 252, 0, 0, 0, 0, 0, 0, 0, 0, 
        254, 192, 192, 192, 192, 192, 192, 192, 0, 0, 0, 0, 0, 0, 0, 0, 62, 102, 102, 102, 102, 102, 102, 255, 195, 0, 0, 0, 0, 0, 0, 0, 124, 198, 198, 254, 
        192, 192, 198, 124, 0, 0, 0, 0, 0, 0, 0, 0, 219, 219, 219, 126, 126, 219, 219, 219, 0, 0, 0, 0, 0, 0, 0, 0, 124, 198, 6, 28, 6, 6, 198, 124, 0, 0, 0, 
        0, 0, 0, 0, 0, 198, 206, 206, 214, 214, 230, 230, 198, 0, 0, 0, 0, 0, 0, 56, 0, 198, 206, 206, 214, 214, 230, 230, 198, 0, 0, 0, 0, 0, 0, 0, 0, 198, 
        204, 216, 240, 240, 216, 204, 198, 0, 0, 0, 0, 0, 0, 0, 0, 62, 102, 102, 102, 102, 102, 102, 198, 0, 0, 0, 0, 0, 0, 0, 0, 198, 198, 238, 238, 214, 214, 
        198, 198, 0, 0, 0, 0, 0, 0, 0, 0, 198, 198, 198, 254, 198, 198, 198, 198, 0, 0, 0, 0, 0, 0, 0, 0, 124, 198, 198, 198, 198, 198, 198, 124, 0, 0, 0, 0, 
        0, 0, 0, 0, 254, 198, 198, 198, 198, 198, 198, 198, 0, 0, 0, 136, 0, 34, 0, 136, 0, 34, 0, 136, 0, 34, 0, 136, 0, 34, 0, 170, 0, 170, 0, 170, 0, 170, 
        0, 170, 0, 170, 0, 170, 0, 170, 0, 85, 170, 85, 170, 85, 170, 85, 170, 85, 170, 85, 170, 85, 170, 85, 170, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 
        24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 248, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 248, 24, 248, 24, 24, 24, 24, 24, 24, 24, 24, 
        54, 54, 54, 54, 54, 54, 54, 246, 54, 54, 54, 54, 54, 54, 54, 54, 0, 0, 0, 0, 0, 0, 0, 254, 54, 54, 54, 54, 54, 54, 54, 54, 0, 0, 0, 0, 0, 248, 24, 248, 
        24, 24, 24, 24, 24, 24, 24, 24, 54, 54, 54, 54, 54, 246, 6, 246, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 
        54, 54, 54, 0, 0, 0, 0, 0, 254, 6, 246, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 246, 6, 254, 0, 0, 0, 0, 0, 0, 0, 0, 54, 54, 54, 54, 54, 
        54, 54, 254, 0, 0, 0, 0, 0, 0, 0, 0, 24, 24, 24, 24, 24, 248, 24, 248, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 248, 24, 24, 24, 24, 24, 24, 24, 
        24, 24, 24, 24, 24, 24, 24, 24, 31, 0, 0, 0, 0, 0, 0, 0, 0, 24, 24, 24, 24, 24, 24, 24, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, 24, 24, 
        24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 31, 24, 24, 24, 24, 24, 24, 24, 24, 0, 0, 0, 0, 0, 0, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 24, 24, 24, 
        24, 24, 24, 24, 255, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 31, 24, 31, 24, 24, 24, 24, 24, 24, 24, 24, 54, 54, 54, 54, 54, 54, 54, 55, 
        54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 55, 48, 63, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 63, 48, 55, 54, 54, 54, 54, 54, 54, 54, 54, 54, 
        54, 54, 54, 54, 247, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, 0, 247, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 55, 48, 55, 54, 
        54, 54, 54, 54, 54, 54, 54, 0, 0, 0, 0, 0, 255, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 54, 54, 54, 54, 54, 247, 0, 247, 54, 54, 54, 54, 54, 54, 54, 54, 24, 
        24, 24, 24, 24, 255, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 54, 54, 54, 54, 54, 54, 54, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, 0, 255, 24, 24, 24, 
        24, 24, 24, 24, 24, 0, 0, 0, 0, 0, 0, 0, 255, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 63, 0, 0, 0, 0, 0, 0, 0, 0, 24, 24, 24, 24, 
        24, 31, 24, 31, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 31, 24, 31, 24, 24, 24, 24, 24, 24, 24, 24, 0, 0, 0, 0, 0, 0, 0, 63, 54, 54, 54, 54, 54, 54, 54, 
        54, 54, 54, 54, 54, 54, 54, 54, 255, 54, 54, 54, 54, 54, 54, 54, 54, 24, 24, 24, 24, 24, 255, 24, 255, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 
        24, 24, 24, 248, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 31, 24, 24, 24, 24, 24, 24, 24, 24, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 
        255, 255, 255, 255, 255, 255, 0, 0, 0, 0, 0, 0, 0, 0, 255, 255, 255, 255, 255, 255, 255, 255, 240, 240, 240, 240, 240, 240, 240, 240, 240, 240, 240, 
        240, 240, 240, 240, 240, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 255, 255, 255, 255, 255, 255, 255, 255, 0, 0, 0, 0, 0, 0, 0, 
        0, 0, 0, 0, 0, 0, 252, 198, 198, 198, 198, 198, 198, 252, 192, 192, 0, 0, 0, 0, 0, 0, 124, 198, 198, 192, 192, 192, 198, 124, 0, 0, 0, 0, 0, 0, 0, 0, 
        255, 24, 24, 24, 24, 24, 24, 24, 0, 0, 0, 0, 0, 0, 0, 0, 198, 198, 198, 198, 198, 198, 126, 6, 198, 124, 0, 0, 0, 56, 24, 24, 126, 219, 219, 219, 219, 
        219, 219, 126, 24, 60, 0, 0, 0, 0, 0, 0, 198, 198, 108, 56, 56, 108, 198, 198, 0, 0, 0, 0, 0, 0, 0, 0, 198, 198, 198, 198, 198, 198, 198, 255, 3, 3, 0, 
        0, 0, 0, 0, 0, 198, 198, 198, 198, 126, 6, 6, 6, 0, 0, 0, 0, 0, 0, 0, 0, 219, 219, 219, 219, 219, 219, 219, 255, 0, 0, 0, 0, 0, 0, 0, 0, 198, 198, 198, 
        218, 218, 218, 218, 255, 3, 3, 0, 0, 0, 0, 0, 0, 224, 96, 96, 124, 102, 102, 102, 124, 0, 0, 0, 0, 0, 0, 0, 0, 195, 195, 195, 243, 219, 219, 219, 243, 
        0, 0, 0, 0, 0, 0, 0, 0, 192, 192, 192, 252, 198, 198, 198, 252, 0, 0, 0, 0, 0, 0, 0, 0, 124, 198, 6, 30, 6, 6, 198, 124, 0, 0, 0, 0, 0, 0, 0, 0, 206, 
        219, 219, 219, 251, 219, 219, 206, 0, 0, 0, 0, 0, 0, 0, 0, 126, 198, 198, 198, 126, 54, 102, 198, 0, 0, 0, 0, 0, 0, 0, 126, 0, 0, 126, 0, 0, 126, 0, 0, 
        0, 0, 0, 0, 0, 0, 16, 16, 16, 254, 16, 16, 16, 0, 254, 0, 0, 0, 0, 0, 0, 0, 192, 48, 12, 2, 12, 48, 192, 0, 254, 0, 0, 0, 0, 0, 0, 0, 6, 24, 96, 128, 
        96, 24, 6, 0, 254, 0, 0, 0, 0, 0, 12, 18, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 144, 
        96, 0, 0, 0, 0, 0, 48, 0, 0, 254, 0, 0, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 98, 146, 140, 0, 98, 146, 140, 0, 0, 0, 0, 0, 0, 24, 36, 36, 24, 0, 0, 0, 0, 0, 
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 56, 56, 56, 56, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 56, 56, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15, 8, 8, 8, 8, 136, 136, 
        72, 72, 40, 40, 24, 0, 0, 0, 0, 88, 104, 72, 72, 72, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 48, 72, 16, 32, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
        60, 60, 60, 60, 60, 60, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
  uScreen::Font16* ourFont = (uScreen::Font16*)&StandardFont;
  Bool PortPal0Set = false;
  rt::PStr<20> NuHoverLast = {};
  rt::Arr<u8,1,32> Cp437Code = {{128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 147, 148, 149, 150, 151, 152, 153, 154, 160, 161, 162, 163, 164, 
        165, 225}};
  rt::Arr<rt::Arr<u8,0,15>,1,32> Cp437Glyph = {{{{0, 0, 124, 198, 198, 198, 192, 192, 192, 198, 198, 198, 124, 24, 48, 0}}, {{0, 0, 108, 108, 0, 198, 198, 198, 198, 198, 198, 198, 124, 0, 0, 0}}, 
        {{0, 0, 12, 24, 0, 124, 198, 198, 198, 254, 192, 192, 124, 0, 0, 0}}, {{0, 0, 24, 102, 0, 124, 6, 6, 126, 198, 198, 198, 123, 0, 0, 0}}, 
        {{0, 0, 108, 108, 0, 124, 6, 6, 126, 198, 198, 198, 123, 0, 0, 0}}, {{0, 0, 48, 24, 0, 124, 6, 6, 126, 198, 198, 198, 123, 0, 0, 0}}, 
        {{0, 56, 40, 56, 0, 124, 6, 6, 126, 198, 198, 198, 123, 0, 0, 0}}, {{0, 0, 0, 0, 0, 124, 198, 198, 192, 192, 198, 198, 124, 24, 48, 0}}, 
        {{0, 0, 24, 102, 0, 124, 198, 198, 198, 254, 192, 192, 124, 0, 0, 0}}, {{0, 0, 108, 108, 0, 124, 198, 198, 198, 254, 192, 192, 124, 0, 0, 0}}, 
        {{0, 0, 48, 24, 0, 124, 198, 198, 198, 254, 192, 192, 124, 0, 0, 0}}, {{0, 0, 108, 108, 0, 56, 24, 24, 24, 24, 24, 24, 60, 0, 0, 0}}, 
        {{0, 0, 24, 102, 0, 56, 24, 24, 24, 24, 24, 24, 60, 0, 0, 0}}, {{0, 0, 48, 24, 0, 56, 24, 24, 24, 24, 24, 24, 60, 0, 0, 0}}, 
        {{108, 0, 62, 102, 198, 198, 198, 198, 198, 198, 254, 198, 198, 0, 0, 0}}, {{56, 40, 62, 102, 198, 198, 198, 198, 198, 198, 254, 198, 198, 0, 0, 0}}, 
        {{12, 24, 254, 192, 192, 192, 248, 192, 192, 192, 192, 192, 254, 0, 0, 0}}, {{0, 0, 24, 102, 0, 124, 198, 198, 198, 198, 198, 198, 124, 0, 0, 0}}, 
        {{0, 0, 108, 108, 0, 124, 198, 198, 198, 198, 198, 198, 124, 0, 0, 0}}, {{0, 0, 48, 24, 0, 124, 198, 198, 198, 198, 198, 198, 124, 0, 0, 0}}, 
        {{0, 0, 24, 102, 0, 198, 198, 198, 198, 198, 198, 198, 124, 0, 0, 0}}, {{0, 0, 48, 24, 0, 198, 198, 198, 198, 198, 198, 198, 124, 0, 0, 0}}, 
        {{0, 0, 108, 108, 0, 198, 198, 198, 198, 198, 198, 126, 6, 6, 124, 0}}, {{108, 0, 124, 198, 198, 198, 198, 198, 198, 198, 198, 198, 124, 0, 0, 0}}, 
        {{108, 0, 198, 198, 198, 198, 198, 198, 198, 198, 198, 198, 124, 0, 0, 0}}, {{0, 0, 12, 24, 0, 124, 6, 6, 126, 198, 198, 198, 123, 0, 0, 0}}, 
        {{0, 0, 12, 24, 0, 56, 24, 24, 24, 24, 24, 24, 60, 0, 0, 0}}, {{0, 0, 12, 24, 0, 124, 198, 198, 198, 198, 198, 198, 124, 0, 0, 0}}, 
        {{0, 0, 12, 24, 0, 198, 198, 198, 198, 198, 198, 198, 124, 0, 0, 0}}, {{0, 0, 118, 220, 0, 252, 198, 198, 198, 198, 198, 198, 198, 0, 0, 0}}, 
        {{118, 220, 198, 198, 230, 230, 246, 214, 222, 206, 206, 198, 198, 0, 0, 0}}, {{0, 0, 60, 102, 102, 108, 120, 108, 102, 102, 102, 108, 96, 96, 0, 0}}}};
  rt::Arr<Char,0,12> DisplayHullfuncs_elf = rt::tochars<rt::Arr<Char,0,12>>(rt::lit("0123456789ABC"));
};
#pragma pack(pop)
static PC pc;

void EGAVGADriverProc() {
}

void SmallFontProc() {
}

// 4.1.82: the font is in little_vpa.inc
// PORT: the DOS version switched the video mode to get a clean screen with
// default settings. In the window the same is done without a mode switch.
void PortSetGraphMode(i16 mode) {
  if (!uScreen::c.GrMode) {
    return;
  }
  uptcgraph::GraphDefaults();
  uScreen::PortRestorePalette();
  uptcgraph::ClearDevice();
}

void PortRestoreCrtMode() {
}

// PORT: draws a picture that is stored in the Turbo Pascal 16 colour bitmap
// layout (ship pictures built by LoadPic, the small figures of the combat
// screen): word width-1, word height-1, then per line 4 bit planes, plane 3
// first.  It is converted to the layout of Free Pascal's PutImage.
void PortPutPic(i16 x, i16 y, void* bitmap, u16 mode) {
  u8* src;
  i32 w;
  i32 h;
  i32 bpl;
  i32 xx;
  i32 yy;
  i32 pl;
  i32 o;
  u16 c_;
  void* p;
  u16* pw;
  i32 size;
  if (!uScreen::c.GrMode) {
    return;
  }
  src = (u8*)bitmap;
  w = (*rt::nn((u16*)src)) + 1;
  h = (*rt::nn((u16*)(src + 2))) + 1;
  if (((w < 1 || h < 1) || w > uScreen::SRX + 1) || h > 480) {
    return;
  }
  bpl = ((i64)w + 7) / 8;
  size = 12 + (i64)w * h * 2;
  rt::getmem(p, size);
  (*rt::nn((i32*)p)) = w;
  // Free Pascal stores width and height, not width-1
  (*rt::nn((i32*)(void*)((u8*)p + 4))) = h;
  (*rt::nn((i32*)(void*)((u8*)p + 8))) = 0;
  pw = (u16*)(void*)((u8*)p + 12);
  o = 4;
  for (rt::Up f1(yy, 0, (i64)h - 1); f1.go; f1.next()) {
    for (rt::Up f2(xx, 0, (i64)w - 1); f2.go; f2.next()) {
      c_ = 0;
      for (rt::Up f3(pl, 0, 3); f3.go; f3.next()) {
        if ((src[o + (i64)pl * bpl + rt::shrs(xx, 3)] & rt::shrs(128, xx & 7)) != 0) {
          c_ = c_ | rt::shrs(8, pl);
        }
      }
      (*rt::nn(pw)) = c_;
      ++pw;
    }
    o += 4 * (i64)bpl;
  }
  if (!pics::put(x, y, bitmap, p, mode)) {
    uptcgraph::PutImage(x, y, (void*)p, mode);
  }
  rt::freemem((void*)p);
}

void PortSavePalette() {
  i16 i;
  for (rt::Up f4(i, 0, 15); f4.go; f4.next()) {
    uptcgraph::GetRGBPalette(i, uScreen::pv.PortPal0[i][1], uScreen::pv.PortPal0[i][2], uScreen::pv.PortPal0[i][3]);
  }
  uScreen::pc.PortPal0Set = true;
}

void PortRestorePalette() {
  i16 i;
  if (!uScreen::pc.PortPal0Set) {
    return;
  }
  for (rt::Up f5(i, 0, 15); f5.go; f5.next()) {
    uptcgraph::SetRGBPalette(i, uScreen::pv.PortPal0[i][1], uScreen::pv.PortPal0[i][2], uScreen::pv.PortPal0[i][3]);
  }
}

void CloseGraphics() {
  uMouse::DisableMouse();
  if (uScreen::c.GrMode) {
    uPortWin::PortBeforeCloseGraph();
    // 4.1.62: the refresh thread stops first
    uptcgraph::CloseGraph();
    // PORT: restoring the BIOS text mode is not needed
    uScreen::c.GrMode = uAuxF::No;
  }
}

void WaitRetrace() {
}

// PORT: the DOS version let the BIOS draw text into the graphics screen
// (80x30 cells of 8x16 pixels). Here the same cells are drawn with VPA's
// own 8x16 font, which the DOS version already used for its SVGA mode.
void WriteChar(u8 x, u8 y, i16 attr, Char c_) {
  uptcgraph::ViewPortType vp;
  uptcgraph::FillSettingsType fs;
  i16 sx;
  i16 sy;
  i16 r;
  i16 b;
  u8 row;
  if (!uScreen::c.GrMode) {
    return;
  }
  uptcgraph::GetViewSettings(vp);
  uptcgraph::GetFillSettings(fs);
  uptcgraph::SetViewPort(0, 0, uptcgraph::GetMaxX(), uptcgraph::GetMaxY(), uptcgraph::ClipOn);
  sx = x * 8;
  sy = y * 16;
  uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Black);
  uptcgraph::Bar(sx, sy, sx + 7, sy + 15);
  uptcgraph::SmoothBegin();
  if (c_ > ' ') {
    for (rt::Up f6(r, 0, 15); f6.go; f6.next()) {
      row = (*rt::nn(uScreen::pc.ourFont))[c_][r];
      if (row != 0) {
        for (rt::Up f7(b, 0, 7); f7.go; f7.next()) {
          if ((row & rt::shrs(128, b)) != 0) {
            uptcgraph::PutPixel(sx + b, sy + r, attr & 15);
          }
        }
      }
    }
  }
  uptcgraph::SmoothEnd();
  uptcgraph::SetFillStyle(fs.Pattern, fs.Color);
  uptcgraph::SetViewPort(vp.x1, vp.y1, vp.x2, vp.y2, vp.Clip);
}

void WriteXY(u8 x, u8 y, rt::PStr<255> s) {
  u8 curchar;
  for (rt::Up f8(curchar, 1, s.len); f8.go; f8.next()) {
    uScreen::WriteChar(x, y, uScreen::c.TextAttr, s[curchar]);
    ++x;
  }
}

void WriteXYAttr(u8 x, u8 y, rt::PStr<255>& s) {
  i16 curchar;
  curchar = 1;
  while (curchar < s.len) {
    uScreen::WriteChar(x, y, s[curchar + 1], s[curchar]);
    ++x;
    curchar += 2;
  }
}

void MakeNumDots(i16 x, i16 y, i16 c_, i32 num) {
  rt::PStr<255> s;
  rt::str(rt::fi(num), s);
  if (rt::as<u8>(s) > 3) {
    uptcgraph::PutPixel(x + (rt::as<u8>(s) - 3) * 8 - 1, y + 7, c_);
  }
  if (rt::as<u8>(s) > 6) {
    uptcgraph::PutPixel(x + (rt::as<u8>(s) - 6) * 8 - 1, y + 7, c_);
  }
}

void MouseHandler() {
  uScreen::c.mEvent = uMouse::v.MouseEvent;
}

void MouseMotionHandler() {
  uScreen::c.mEvent = uMouse::v.MouseEvent;
  if (uScreen::c.mdraw) {
    if (uMouse::v.MouseX < 7) {
      uMouse::v.MouseX = 7;
    }
    if (uMouse::v.MouseX > 472) {
      uMouse::v.MouseX = 472;
    }
    if (uMouse::v.MouseY < 7) {
      uMouse::v.MouseY = 7;
    }
    uScreen::v.cx0 = uMouse::v.MouseX - 7;
    uScreen::v.cy0 = uMouse::v.MouseY - 7;
    uptcgraph::PutImage(uScreen::v.OldX - 7, uScreen::v.OldY - 7, (void*)uScreen::v.Cross0, uptcgraph::NormalPut);
    uptcgraph::GetImage(uScreen::v.cx0, uScreen::v.cy0, uScreen::v.cx0 + 14, uScreen::v.cy0 + 14, (void*)uScreen::v.Cross0);
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::Line(uScreen::v.cx0, uMouse::v.MouseY, uMouse::v.MouseX - 2, uMouse::v.MouseY);
    uptcgraph::Line(uMouse::v.MouseX + 2, uMouse::v.MouseY, uMouse::v.MouseX + 7, uMouse::v.MouseY);
    uptcgraph::Line(uMouse::v.MouseX, uScreen::v.cy0, uMouse::v.MouseX, uMouse::v.MouseY - 2);
    uptcgraph::Line(uMouse::v.MouseX, uMouse::v.MouseY + 2, uMouse::v.MouseX, uMouse::v.MouseY + 7);
    uScreen::v.OldX = uMouse::v.MouseX;
    uScreen::v.OldY = uMouse::v.MouseY;
  }
}

void MouseOff() {
  if (!uScreen::c.mdraw) {
    return;
  }
  if (uMouse::c.MousePresent) {
    if (uVPAData::c.useSVGA) {
      uptcgraph::PutImage(uScreen::v.OldX - 7, uScreen::v.OldY - 7, (void*)uScreen::v.Cross0, uptcgraph::NormalPut);
    } else {
      uMouse::HideMouse();
    }
  } else {
    uptcgraph::PutImage(uScreen::v.cx0, uScreen::v.cy0, (void*)uScreen::v.Cross0, uptcgraph::NormalPut);
  }
  uScreen::c.mdraw = uAuxF::No;
}

void MouseOn() {
  if (uScreen::c.mdraw) {
    return;
  }
  if (uMouse::c.MousePresent && !uVPAData::c.useSVGA) {
    uMouse::ShowMouse();
  } else {
    uScreen::v.cx0 = uAuxF::Max(0, uMouse::v.MouseX - 7);
    uScreen::v.cy0 = uAuxF::Max(0, uMouse::v.MouseY - 7);
    uScreen::v.OldX = uMouse::v.MouseX;
    uScreen::v.OldY = uMouse::v.MouseY;
    uptcgraph::GetImage(uScreen::v.cx0, uScreen::v.cy0, uScreen::v.cx0 + 14, uScreen::v.cy0 + 14, (void*)uScreen::v.Cross0);
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::Line(uMouse::v.MouseX - 7, uMouse::v.MouseY, uMouse::v.MouseX - 2, uMouse::v.MouseY);
    uptcgraph::Line(uMouse::v.MouseX + 2, uMouse::v.MouseY, uMouse::v.MouseX + 7, uMouse::v.MouseY);
    uptcgraph::Line(uMouse::v.MouseX, uMouse::v.MouseY - 7, uMouse::v.MouseX, uMouse::v.MouseY - 2);
    uptcgraph::Line(uMouse::v.MouseX, uMouse::v.MouseY + 2, uMouse::v.MouseX, uMouse::v.MouseY + 7);
  }
  uScreen::c.mdraw = uAuxF::Yes;
}

void ResetMouse() {
  if (uMouse::c.MousePresent) {
    uMouse::RestoreMouseStatus();
    if (uVPAData::c.useSVGA) {
      uMouse::HideMouse();
    } else {
      uMouse::SetPointerShape(uScreen::c.CrossPointer, 7, 7);
    }
    uMouse::MoveMouse(uMouse::v.MouseX, uMouse::v.MouseY);
  }
}

void MoveMouseTo(i16 x, i16 y) {
  uScreen::MouseOff();
  uMouse::MoveMouse(x, y);
  uScreen::MouseOn();
}

void NewMenu() {
  uScreen::item* i;
  while (uScreen::pc.Menu != nullptr) {
    i = uScreen::pc.Menu;
    uScreen::pc.Menu = rt::nn(uScreen::pc.Menu)->next;
    rt::freemem((void*)i);
  }
}

void SaveMenu(void*& m) {
  m = uScreen::pc.Menu;
  uScreen::pc.Menu = nullptr;
}

void RestoreMenu(void* m) {
  uScreen::pc.Menu = (uScreen::item*)m;
}

i32 MenuSize(u16 x, u16 y, u16 x2, u8 h, Bool SaveScr) {
  i32 ms;
  i32 MenuSize_r;
  ms = h * (int)sizeof(uScreen::item);
  if (SaveScr) {
    ms += uptcgraph::ImageSize(x - 8, y - 8, x2 + 7, y + h * 8 + 7);
  }
  MenuSize_r = ms;
  return MenuSize_r;
}

std::vector<std::string>* MenuTap = nullptr;
void AddMenuItem(rt::PStr<50> t, u8 color, Bool sort) {
  if (MenuTap != nullptr) {
    MenuTap->push_back(std::string((const char*)t.s, t.len));
    return;
  }
  uScreen::item* i;
  uScreen::item* i1;
  if (uTPCompat::MaxAvail() < (int)sizeof(uScreen::item)) {
    return;
  }
  rt::new_(i);
  if (rt::as<u8>(t) > 1 && rt::cmp(rt::sv(rt::copy(rt::sv(t), rt::as<u8>(t) - 1, 2)), rt::lit(" 0")) == 0) {
    --rt::as<u8>(t);
  }
  rt::nn(i)->c_ = color;
  rt::sassign(rt::nn(i)->text, rt::sv(t));
  i1 = uScreen::pc.Menu;
  if (sort) {
    while (i1 != nullptr && rt::cmp(rt::sv(rt::nn(i)->text), rt::sv(rt::nn(i1)->text)) < 0) {
      i1 = rt::nn(i1)->next;
    }
  }
  rt::nn(i)->next = i1;
  if (i1 == nullptr) {
    rt::nn(i)->n = 1;
  } else {
    rt::nn(i)->n = rt::nn(i1)->n + 1;
  }
  if (sort) {
    i1 = uScreen::pc.Menu;
    while (i1 != nullptr && rt::nn(i1)->n >= rt::nn(i)->n) {
      ++rt::nn(i1)->n;
      if (rt::nn(i1)->n == rt::nn(i)->n + 1) {
        rt::nn(i1)->next = i;
        break;
      }
      i1 = rt::nn(i1)->next;
    }
  }
  if (rt::nn(i)->next == uScreen::pc.Menu) {
    uScreen::pc.Menu = i;
  }
}

uScreen::item* FindItem(u8 n) {
  uScreen::item* i;
  uScreen::item* FindItem_r;
  i = uScreen::pc.Menu;
  while (i != nullptr && rt::nn(i)->n != n) {
    i = rt::nn(i)->next;
  }
  FindItem_r = i;
  return FindItem_r;
}

void CenterPlanetID(i16& n) {
  i16 xx2;
  i16 yy2;
  i16 pla2;
  uScreen::item* i;
  i = uScreen::FindItem(n);
  if (i == nullptr) {
    return;
  }
  pla2 = 0;
  rt::val(rt::sv(rt::copy(rt::sv(rt::nn(i)->text), 2, 3)), pla2, xx2);
  if (xx2 == 0 && pla2 > 0 && pla2 < 2048) {
    uVPA2::GetObjectCoord(pla2 | uVPAData::LockP, xx2, yy2);
    uVPA2::CenterMap(xx2, yy2, uAuxF::Yes);
  }
}

struct ChooseMenu_F {
  u16 x;
  u16 y;
  u16 x1;
  u16 x2;
  u8 h;
  u8 c_;
  u8 c1;
  u8 v0;
  Bool AskVal;
  Bool SaveScr;
  i16 hlp;
  i32 is;
  void* p;
  u8 top;
  u8 hei;
  u8 ilen;
  rt::PStr<5> s;
  i16 xx;
  i16 yy;
  i16 ch_;
  i16 pla;
  uScreen::item* i;
  uScreen::item* i0;
  rt::PStr<50> inp;
  void ReDraw() {
    u8 k;
    uScreen::item* i;
    uScreen::Clear(x1 - 2, y, x2 + 2, y + h * 8 - 1);
    i = uScreen::FindItem(top + hei - 1);
    for (rt::Down f9(k, uAuxF::Min(h, rt::nn(uScreen::pc.Menu)->n), 1); f9.go; f9.next()) {
      uptcgraph::SetColor(rt::nn(i)->c_);
      uptcgraph::OutTextXY(x1, y + (rt::nn(i)->n - top) * 8, rt::copy(rt::sv(rt::nn(i)->text), 1, ilen));
      i = rt::nn(i)->next;
    }
  }
  void Draw(Bool hilite) {
    uScreen::item* i;
    i16 yy;
    i = uScreen::FindItem(uScreen::v.MenuValue);
    if (i == nullptr) {
      return;
    }
    rt::sassign(uScreen::v.MenuString, rt::sv(rt::nn(i)->text));
    yy = y + (rt::nn(i)->n - top) * 8;
    uptcgraph::SetFillStyle(uptcgraph::SolidFill, uAuxF::IIF(hilite, uScreen::c.MenuHiliteColor, 0));
    uptcgraph::Bar(x1 - 2, yy, x2 + 2, yy + 7);
    uptcgraph::SetColor(uAuxF::IIF(hilite, c1, rt::nn(i)->c_));
    uptcgraph::OutTextXY(x1, yy, rt::copy(rt::sv(rt::nn(i)->text), 1, ilen));
  }
  i32 InputVal(i16 x, Char s1) {
    i32 iv;
    i32 InputVal_r;
    yy = y + (uScreen::v.MenuValue - top) * 8;
    // Clear(x,yy,x+4*8-1,yy+7);
    uptcgraph::SetColor(c_);
    uptcgraph::OutTextXY(x, yy, rt::PStr<255>(rt::chs(s1)));
    rt::sassign(s, rt::sv(uScreen::GetStr(x + 8, yy, 5)));
    if (rt::as<u8>(s) == 0) {
      uScreen::v.MenuKey = 27;
    } else {
      rt::val(rt::sv(s), iv, x);
      if (x != 0) {
        uScreen::v.MenuKey = 27;
      }
    }
    if (uScreen::v.MenuKey == 27) {
      iv = -1;
    }
    InputVal_r = iv;
    return InputVal_r;
  }
  void run() {
    if (uScreen::pc.Menu == nullptr) {
      return;
    }
    if (uScreen::FindItem(v0) == nullptr) {
      v0 = 1;
    }
    if (SaveScr) {
      is = uptcgraph::ImageSize(x - 8, y - 8, x2 + 7, y + h * 8 + 7);
      if (uTPCompat::MaxAvail() < is) {
        SaveScr = uAuxF::No;
      } else {
        rt::getmem(p, is);
        uptcgraph::GetImage(x - 8, y - 8, x2 + 7, y + h * 8 + 7, (void*)p);
      }
    }
    uScreen::v.MenuValue = v0;
    uScreen::v.MenuData = 0;
    top = uAuxF::Max(v0 - h + 1, 1);
    hei = uAuxF::Min(h, rt::nn(uScreen::pc.Menu)->n);
    ilen = (x2 - x1 + 1) / 8;
    inp.len = 0;
    do {
      uScreen::Clear(x - 8, y - 8, x2 + 7, y - 1);
      uScreen::Clear(x1, y, x2 + 7, y + 7);
      uScreen::Clear(x - 8, y + 8, x2 + 7, y + h * 8 + 7);
      uptcgraph::SetColor(c_);
      uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
      uptcgraph::Rectangle(x - 3, y - 3, x2 + 3, y + h * 8 + 2);
      ReDraw();
      do {
        Draw(uAuxF::Yes);
        uScreen::v.MenuKey = uKeyboard::ReadKey();
        Draw(uAuxF::No);
        switch (uScreen::v.MenuKey) {
        // up
        case 18432: {
          if (uScreen::v.MenuValue > 1) {
            --uScreen::v.MenuValue;
            if (uScreen::v.MenuValue < top) {
              --top;
              ReDraw();
            }
          }
          break;
        }
        // down
        case 20480: {
          if (uScreen::v.MenuValue < rt::nn(uScreen::pc.Menu)->n) {
            ++uScreen::v.MenuValue;
            if (uScreen::v.MenuValue >= top + hei) {
              ++top;
              ReDraw();
            }
          }
          break;
        }
        // pgup
        case 18688: {
          if (uScreen::v.MenuValue == top) {
            uScreen::v.MenuValue = uAuxF::Max(1, uScreen::v.MenuValue - hei + 1);
            if (uScreen::v.MenuValue < top) {
              top = uScreen::v.MenuValue;
              ReDraw();
            }
          } else {
            uScreen::v.MenuValue = top;
          }
          break;
        }
        // pgdn
        case 20736: {
          if (uScreen::v.MenuValue == top + hei - 1) {
            uScreen::v.MenuValue = uAuxF::Min(rt::nn(uScreen::pc.Menu)->n, uScreen::v.MenuValue + hei - 1);
            if (uScreen::v.MenuValue >= top + hei) {
              top = uScreen::v.MenuValue - hei + 1;
              ReDraw();
            }
          } else {
            uScreen::v.MenuValue = top + hei - 1;
          }
          break;
        }
        // home
        case 18176: {
          uScreen::v.MenuValue = 1;
          if (uScreen::v.MenuValue < top) {
            top = 1;
            ReDraw();
          }
          break;
        }
        // end
        case 20224: {
          uScreen::v.MenuValue = rt::nn(uScreen::pc.Menu)->n;
          if (uScreen::v.MenuValue >= top + hei) {
            top = rt::nn(uScreen::pc.Menu)->n - hei + 1;
            ReDraw();
          }
          break;
        }
        // tab
        case 9: {
          if (hlp == -2) {
            uVPA2::Zoom(1);
          }
          break;
        }
        // _tab
        case 3840: {
          if (hlp == -2) {
            uVPA2::Zoom(255);
          }
          break;
        }
        // ^tab
        case 37888: {
          if (hlp == -2) {
            uVPA2::Zoom(0);
          }
          break;
        }
        // space
        case 32: {
          if (hlp == -2) {
            uScreen::CenterPlanetID(uScreen::v.MenuValue);
          }
          break;
        }
        // ?
        case 63: {
          if (uScreen::v.MenuQHook != nullptr) {
            // 4.1.50
            ch_ = uScreen::c.ch;
            uScreen::v.MenuQHook();
            uScreen::c.ch = ch_;
            uVPA2::DrawMap(uAuxF::Yes);
          }
          break;
        }
        // f1
        case 15104: {
          if (hlp >= 0) {
            uScreen::c.helpscr = hlp;
            // MyMax - Most common mistakes
            ch_ = uScreen::c.ch;
            uScreen::Help();
            uScreen::c.ch = ch_;
            uScreen::c.helpscr = 0;
            uVPA2::DrawMap(uAuxF::Yes);
          }
          break;
        }
        }
        if (inp.len == 0 && rt::in(uScreen::v.MenuKey, {{97,122}})) {
          i0 = uScreen::FindItem(uScreen::v.MenuValue);
          if (i0 == nullptr) {
            i0 = uScreen::pc.Menu;
          }
          i = rt::nn(i0)->next;
          if (i == nullptr) {
            i = uScreen::pc.Menu;
          }
          if (i != nullptr) {
            while ((u8)rt::nn(i)->text[0] == 0 || uStrF::c.UChr[(u8)rt::nn(i)->text[1]] != uStrF::c.UChr[uScreen::v.MenuKey]) {
              i = rt::nn(i)->next;
              if (i == nullptr) {
                i = uScreen::pc.Menu;
              }
              if (i == i0) {
                break;
              }
            }
          }
          if (i != i0) {
            uScreen::v.MenuValue = rt::nn(i)->n;
            top = uAuxF::Max(uScreen::v.MenuValue - h + 1, 1);
            ReDraw();
          }
        } else if (inp.len == 0 && rt::in(uScreen::v.MenuKey, {{48,57}})) {
          if (uScreen::v.MenuKey == 48) {
            uScreen::v.MenuValue = uAuxF::Min(rt::nn(uScreen::pc.Menu)->n, top + 9);
          } else {
            uScreen::v.MenuValue = uAuxF::Min(rt::nn(uScreen::pc.Menu)->n, top + (uScreen::v.MenuKey - 49));
          }
          if (uScreen::v.MenuValue >= top + hei) {
            top = uScreen::v.MenuValue - hei + 1;
            ReDraw();
          }
        } else if (rt::in(uScreen::v.MenuKey, {{97,122}, {65,90}, {48,57}, {32,32}, {45,45}, {46,46}})) {
          if (uScreen::pc.Menu != nullptr) {
            rt::sassign(inp, rt::cat(rt::sv(inp), rt::chs((Char)uScreen::v.MenuKey)));
            i = uScreen::pc.Menu;
            while (i != nullptr && !uStrF::StrCmp(rt::PStr<40>(rt::sv(rt::nn(i)->text)), rt::PStr<40>(rt::sv(inp)), inp.len)) {
              i = rt::nn(i)->next;
            }
            if (i != nullptr) {
              while (rt::nn(i)->next != nullptr && uStrF::StrCmp(rt::PStr<40>(rt::sv(rt::nn(rt::nn(i)->next)->text)), rt::PStr<40>(rt::sv(inp)), inp.len)) {
                i = rt::nn(i)->next;
              }
            }
            if (i != nullptr) {
              uScreen::v.MenuValue = rt::nn(i)->n;
              if (uScreen::v.MenuValue < top || uScreen::v.MenuValue >= top + hei) {
                top = uAuxF::Min(uScreen::v.MenuValue, rt::nn(uScreen::pc.Menu)->n - hei + 1);
                ReDraw();
              }
            }
          }
        } else {
          inp.len = 0;
        }
        i = uScreen::FindItem(uScreen::v.MenuValue);
        while (i != nullptr && rt::cmp(rt::sv(uStrF::ITrim(rt::PStr<255>(rt::sv(rt::nn(i)->text)))), rt::lit("")) == 0 && uScreen::v.MenuValue > 1 && uScreen::v.MenuValue < rt::nn(uScreen::pc.Menu)->n) {
          if (uScreen::v.MenuKey == 18432 || uScreen::v.MenuKey == 18688) {
            --uScreen::v.MenuValue;
          } else {
            ++uScreen::v.MenuValue;
          }
          i = uScreen::FindItem(uScreen::v.MenuValue);
        }
      } while (!((uScreen::v.MenuKey == 27 || uScreen::v.MenuKey == 13) || uScreen::v.MenuKey == 15104));
    } while (!(uScreen::v.MenuKey != 15104));
    if (rt::as<u8>(uScreen::v.MenuString) == 0) {
      uScreen::v.MenuKey = 27;
    }
    if (uScreen::v.MenuKey == 13) {
      if (AskVal) {
        while (rt::as<u8>(uScreen::v.MenuString) > 0 && rt::in(uScreen::v.MenuString[rt::as<u8>(uScreen::v.MenuString)], {{'0','9'}})) {
          --rt::as<u8>(uScreen::v.MenuString);
        }
        if (uScreen::v.MenuString[rt::as<u8>(uScreen::v.MenuString)] == ' ') {
          uScreen::v.MenuData = InputVal(x1 + rt::as<u8>(uScreen::v.MenuString) * 8 - 8, ' ');
        }
      } else {
        rt::sassign(uScreen::v.MenuString, rt::sv(rt::nn(uScreen::FindItem(uScreen::v.MenuValue))->text));
      }
    }
    if (SaveScr) {
      uptcgraph::PutImage(x - 8, y - 8, (void*)p, uptcgraph::NormalPut);
      rt::freemem((void*)p);
    }
  }
};
void ChooseMenu(u16 x, u16 y, u16 x1, u16 x2, u8 h, u8 c_, u8 c1, u8 v0, Bool AskVal, Bool SaveScr, i16 hlp) {
  if (MenuTap != nullptr) {
    uScreen::v.MenuKey = 27;
    return;
  }
  ChooseMenu_F f_{x, y, x1, x2, h, c_, c1, v0, AskVal, SaveScr, hlp};
  f_.run();
}

void Clear(i16 x1, i16 y1, i16 x2, i16 y2) {
  if (x1 <= 0 && y1 <= 0 && x2 >= uScreen::SRX && y2 >= 479) {
    uptcgraph::ClearDevice();   // a full page begins
    return;
  }
  uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Black);
  uptcgraph::Bar(x1, y1, x2, y2);
}

struct GetStr_F {
  i16 x;
  i16 y;
  u8 l;
  rt::PStr<40> s;
  u8 ch;
  Bool cur;
  i32 t0;
  Bool first;
  rt::PStr<40> GetStr_r;
  void DrawCursor() {
    uptcgraph::SetWriteMode(uptcgraph::XORPut);
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::Line(x + rt::as<u8>(s) * 8, y + 8, x + rt::as<u8>(s) * 8 + 7, y + 8);
    uptcgraph::SetWriteMode(uptcgraph::NormalPut);
    cur = !cur;
  }
  rt::PStr<40> run() {
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    rt::as<u8>(s) = 0;
    ch = 0;
    first = uAuxF::Yes;
    do {
      if (uScreen::c.GetStr1stKey == 0) {
        cur = uAuxF::Off;
        t0 = uAuxF::Timer();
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
      } else {
        ch = uScreen::c.GetStr1stKey;
        uScreen::c.GetStr1stKey = 0;
      }
      if (rt::in(ch, {{8,8}, {32,175}, {224,239}})) {
        if (first) {
          uScreen::Clear(x, y, x + l * 8 - 1, y + 7);
          first = uAuxF::No;
        }
        if (ch == 8 || ch == 127) {
          if (rt::as<u8>(s) > 0) {
            uptcgraph::SetColor(uptcgraph::Black);
            uptcgraph::OutTextXY(x + rt::as<u8>(s) * 8 - 8, y, rt::PStr<255>(rt::lit("\333")));
            --rt::as<u8>(s);
          }
        } else if (rt::as<u8>(s) < l) {
          uptcgraph::SetColor(uptcgraph::White);
          uptcgraph::OutTextXY(x + rt::as<u8>(s) * 8, y, rt::PStr<255>(rt::chs((Char)uAuxF::IIF(uScreen::c.GetStrPwdChar == 0x00, ch, (u8)uScreen::c.GetStrPwdChar))));
          rt::sassign(s, rt::cat(rt::sv(s), rt::chs((Char)ch)));
        }
      }
    } while (!((ch == 13 || ch == 27) || (l == 1 && rt::as<u8>(s) == 1)));
    if (ch == 27) {
      uScreen::Clear(x, y, x + l * 8 - 1, y + 7);
      rt::as<u8>(s) = 0;
    }
    rt::sassign(GetStr_r, rt::sv(s));
    uScreen::v.GetStrKey = ch;
    return GetStr_r;
  }
};
rt::PStr<40> GetStr(i16 x, i16 y, u8 l) {
  GetStr_F f_{x, y, l};
  return f_.run();
}

struct GetStrMore_F {
  i16 x;
  i16 y;
  u8 l;
  rt::PStr<40> ss;
  rt::PStr<40> s;
  u8 ch;
  Bool cur;
  i32 t0;
  Bool first;
  u8 i;
  rt::PStr<40> GetStrMore_r;
  void DrawCursor() {
    uptcgraph::SetWriteMode(uptcgraph::XORPut);
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::Line(x + rt::as<u8>(s) * 8, y + 8, x + rt::as<u8>(s) * 8 + 7, y + 8);
    uptcgraph::SetWriteMode(uptcgraph::NormalPut);
    cur = !cur;
  }
  rt::PStr<40> run() {
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    rt::as<u8>(s) = 0;
    ch = 0;
    first = uAuxF::Yes;
    if (ss.len > 0) {
      first = uAuxF::No;
      // s    := ss;
      i = 1;
      while (i <= ss.len) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::chs(ss[i])));
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(x + (rt::as<u8>(s) - 1) * 8, y, rt::PStr<255>(rt::chs((Char)uAuxF::IIF(uScreen::c.GetStrPwdChar == 0x00, (u8)ss[rt::as<u8>(s)], (u8)uScreen::c.GetStrPwdChar))));
        ++i;
      }
    }
    do {
      if (uScreen::c.GetStr1stKey == 0) {
        cur = uAuxF::Off;
        t0 = uAuxF::Timer();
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
      } else {
        ch = uScreen::c.GetStr1stKey;
        uScreen::c.GetStr1stKey = 0;
      }
      if (rt::in(ch, {{8,8}, {32,175}, {224,239}})) {
        if (first) {
          uScreen::Clear(x, y, x + l * 8 - 1, y + 7);
          first = uAuxF::No;
        }
        if (ch == 8 || ch == 127) {
          if (rt::as<u8>(s) > 0) {
            uptcgraph::SetColor(uptcgraph::Black);
            uptcgraph::OutTextXY(x + rt::as<u8>(s) * 8 - 8, y, rt::PStr<255>(rt::lit("\333")));
            --rt::as<u8>(s);
          }
        } else if (rt::as<u8>(s) < l) {
          uptcgraph::SetColor(uptcgraph::White);
          uptcgraph::OutTextXY(x + rt::as<u8>(s) * 8, y, rt::PStr<255>(rt::chs((Char)uAuxF::IIF(uScreen::c.GetStrPwdChar == 0x00, ch, (u8)uScreen::c.GetStrPwdChar))));
          rt::sassign(s, rt::cat(rt::sv(s), rt::chs((Char)ch)));
        }
      }
    } while (!((ch == 13 || ch == 27) || (l == 1 && rt::as<u8>(s) == 1)));
    if (ch == 27) {
      uScreen::Clear(x, y, x + l * 8 - 1, y + 7);
      rt::as<u8>(s) = 0;
    }
    rt::sassign(GetStrMore_r, rt::sv(s));
    uScreen::v.GetStrKey = ch;
    return GetStrMore_r;
  }
};
rt::PStr<40> GetStrMore(i16 x, i16 y, u8 l, rt::PStr<40> ss) {
  GetStrMore_F f_{x, y, l, ss};
  return f_.run();
}

void ArrowBlink(i16 x, i16 y) {
  if (uAuxF::Timer() != uScreen::pv.ti0) {
    --uScreen::pc.tic;
    if (uScreen::pc.tic == 0) {
      uScreen::pc.tic = uScreen::baDelay;
      uptcgraph::SetColor(uScreen::pc.bac);
      uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::lit("\033")));
      uScreen::pc.bac = uScreen::pc.bac ^ uScreen::baColor;
      uptcgraph::SetColor(uScreen::pc.bac);
      uptcgraph::OutTextXY(x + 8, y, rt::PStr<255>(rt::lit("\032")));
    }
    uScreen::pv.ti0 = uAuxF::Timer();
  }
}

void WriteTurn(u16 turn) {
  rt::PStr<3> s;
  uScreen::Clear(uScreen::MX0 + 40, 40, uScreen::MX0 + 63, 47);
  uptcgraph::SetColor(uptcgraph::LightGray);
  rt::str(rt::fi(turn), s);
  uptcgraph::OutTextXY(uScreen::MX0, 40, rt::cat(rt::lit("turn "), rt::sv(s)));
  uScreen::Clear(uScreen::MX0, 50, uScreen::SRX, 57);
  // 4.1.48
  if (uVPAData::v.SimActive) {
    uptcgraph::SetColor(uptcgraph::LightRed);
    uptcgraph::OutTextXY(uScreen::MX0, 50, rt::cat(rt::lit("SIMULATION T+"), rt::sv(uStrF::NStr0(uVPAData::v.SimK))));
  }
}

// GodPlanets 1.0.4: the letters of the map layers (Shift + letter), all in one row in the order of the alphabet
void WriteShows() {
  uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
  const Bool nu = uVPAData::v.Addon.NU, tp = uVPAData::v.Addon.Teleport;
  const struct { Char k; Bool there, on; } a[] = {
    {'A', true, uScreen::c.showA}, {'B', nu, uNuGame::c.NuShowB}, {'C', true, uScreen::c.showC}, {'E', true, uScreen::c.showE},
    {'F', true, uScreen::c.showF}, {'G', true, uScreen::c.showG && uVPAData::c.Gravity}, {'I', true, uScreen::c.showI}, {'J', nu && uNuRules::TradeThere(), uNuGame::c.NuShowJ}, {'K', nu, uNuGame::c.NuShowK},
    {'L', true, uScreen::c.showL}, {'M', true, uScreen::c.showM}, {'N', true, uScreen::c.showN}, {'P', true, uScreen::c.showP},
    {'R', true, uScreen::c.showR3}, {'S', true, uScreen::c.showS}, {'T', true, uScreen::c.showT}, {'U', true, uScreen::c.showU},
    {'V', tp, uScreen::c.showV}, {'W', true, uScreen::c.showW > 0}, {'X', true, uScreen::c.showX}, {'Y', true, uScreen::c.showY > 0}};
  i16 x = uScreen::SRX + 1;
  for (const auto& q : a) {
    if (q.there) {
      x -= 8;
    }
  }
  uScreen::Clear(uScreen::MX0 + 72, 0, uScreen::SRX, 7);
  for (const auto& q : a) {
    if (q.there) {
      uptcgraph::SetColor(q.on ? uptcgraph::White : uptcgraph::DarkGray);
      uptcgraph::OutTextXY(x, 0, rt::PStr<255>(rt::chs(q.k)));
      x += 8;
    }
  }
}

void WriteFreeMem() {
  uScreen::Clear(uScreen::MX0 - 13, 0, uScreen::MX0 - 13 + 80 - 1, 7);
  uptcgraph::SetColor(uptcgraph::LightGray);
  if (uTPCompat::MemAvail() / 1048576 > 9) {
    uptcgraph::OutTextXY(uScreen::MX0 - 13, 0, rt::cat(rt::sv(uStrF::NStr0(uTPCompat::MemAvail() / 1048576)), rt::lit("M free")));
  } else {
    uptcgraph::OutTextXY(uScreen::MX0 - 13, 0, rt::cat(rt::sv(uStrF::NStr0(uTPCompat::MemAvail() / 1024)), rt::lit("K free")));
  }
}

void InitRatios() {
  uScreen::v.ratio1 = uScreen::c.Ratios[uScreen::c.ratioN][1];
  uScreen::v.ratio2 = uScreen::c.Ratios[uScreen::c.ratioN][2];
  uScreen::c.MapSSize = rt::idiv((i32)uScreen::c.MapSize * uScreen::v.ratio2, uScreen::v.ratio1);
}

// the whole map (first scale): as large as the space allows, in its middle
void WholeMap() {
  if (uScreen::c.ratioN == 1) {
    uScreen::c.Ratios[1][2] = uAuxF::Min(479, uScreen::SMX);
    uScreen::InitRatios();
    uScreen::c.x0 = -(uScreen::SMX - uScreen::c.MapSSize) / 2;
    uScreen::c.y0 = -(479 - uScreen::c.MapSSize) / 2;
  }
}

// a page on the place of the map; where the map is too small for it, a full page
void HalfPage() {
  if (!scr::onpage && uScreen::SMX < 479) {
    uptcgraph::ClearDevice();
  } else {
    uScreen::Clear(0, 0, uScreen::SMX, 479);
  }
}

void WrapXY(i16& x, i16& y) {
  if (uVPAData::c.PHOST && (((uVPAData::v.PHOSTver[1] == '3' && uVPAData::v.PHOSTver[3] == '3' && uVPAData::v.PHOSTver[4] >= 'c') || uVPAData::v.PHOSTver[1] > '3') || (uVPAData::v.PHOSTver[1] == '3' && uVPAData::v.PHOSTver[3] > '3'))) {
    if (x < uScreen::c.MapX0) {
      x += uScreen::c.MapSize;
    }
    if (x >= uScreen::c.MapX0 + uScreen::c.MapSize) {
      x -= uScreen::c.MapSize;
    }
    if (y >= uScreen::c.MapY0) {
      y -= uScreen::c.MapSize;
    }
    if (y < uScreen::c.MapY0 - uScreen::c.MapSize) {
      y += uScreen::c.MapSize;
    }
  } else {
    if (x < uScreen::c.MapX0) {
      x += uScreen::c.MapSize;
    }
    if (x > uScreen::c.MapX0 + uScreen::c.MapSize) {
      x -= uScreen::c.MapSize;
    }
    if (y > uScreen::c.MapY0) {
      y -= uScreen::c.MapSize;
    }
    if (y < uScreen::c.MapY0 - uScreen::c.MapSize) {
      y += uScreen::c.MapSize;
    }
  }
}

void WrapWayPoint(i16 x, i16 y, i16& mx, i16& my) {
  i16 x1;
  i16 y1;
  i16 x2;
  i16 y2;
  uScreen::Abs2Scr(x, y, x1, y1);
  uScreen::Abs2Scr(mx, my, x2, y2);
  if (uAuxF::Sign(x - mx) != uAuxF::Sign(x1 - x2)) {
    mx += uScreen::c.MapSize * uAuxF::Sign(x2 - x1);
  }
  if (uAuxF::Sign(y - my) != uAuxF::Sign(y2 - y1)) {
    my += uScreen::c.MapSize * uAuxF::Sign(y1 - y2);
  }
}

void Scr2Abs(i16 sx, i16 sy, i16& ax, i16& ay) {
  i32 x;
  i32 y;
  x = sx;
  y = sy;
  ax = rt::idiv(((i64)x + uScreen::c.x0) * uScreen::v.ratio1, uScreen::v.ratio2) + uScreen::c.MapX0;
  ay = uScreen::c.MapY0 - rt::idiv(((i64)y + uScreen::c.y0) * uScreen::v.ratio1, uScreen::v.ratio2);
  if (uScreen::c.MapWrap) {
    uScreen::WrapXY(ax, ay);
  }
}

Bool Abs2Scr(i16 ax, i16 ay, i16& sx, i16& sy) {
  i32 x;
  i32 y;
  i16 t;
  Bool Abs2Scr_r;
  x = ax;
  y = ay;
  sx = rt::idiv(((i64)x - uScreen::c.MapX0) * uScreen::v.ratio2, uScreen::v.ratio1) - uScreen::c.x0;
  sy = rt::idiv(((i64)uScreen::c.MapY0 - y) * uScreen::v.ratio2, uScreen::v.ratio1) - uScreen::c.y0;
  if (uScreen::c.MapWrap) {
    if (sx < 0 || sx > uScreen::SMX) {
      t = sx - uScreen::c.MapSSize * uAuxF::Sign(sx);
      if (rt::abs64(t - uScreen::SCX) < rt::abs64(sx - uScreen::SCX)) {
        sx = t;
      }
    }
    if (sy < 0 || sy > 479) {
      t = sy - uScreen::c.MapSSize * uAuxF::Sign(sy);
      if (rt::abs64(t - 240) < rt::abs64(sy - 240)) {
        sy = t;
      }
    }
  }
  Abs2Scr_r = sx >= 0 && sx <= uScreen::SMX && sy >= 0 && sy <= 479;
  return Abs2Scr_r;
}

// 4.1.78: the hulls by name; the choice goes by the number of the hull, no longer
// by its name (two hulls can have the same first 18 characters).  build: only the
// hulls that a race of this planets.nu game can build ([RACEHULLS], c2nu 0.4.42)
i16 HullChoice(i16 x, i16 y, i16 cur, Bool restore, Bool build) {
  i16 i;
  i16 k;
  i16 n;
  i16 r;
  i16 p;
  Bool ok;
  rt::Arr<u8,1,255> lst;
  rt::Arr<Bool,1,255> can;
  i16 HullChoice_r;
  HullChoice_r = cur;
  rt::fill(&can, 255, (int)0);
  n = 0;
  if (build && uVPAData::v.Addon.NU) {
    for (rt::Up f10(p, 1, uVPAData::NUM_RACES); f10.go; f10.next()) {
      r = uVPAData::c.Race[p];
      if (r >= 1 && r <= 12 && (r < 12 || !rt::empty(uNuGame::v.NuPlName[12]))) {
        // Horwasp only when they play
        for (rt::Up f11(i, 1, uNuGame::v.NuRaceHullN[r]); f11.go; f11.next()) {
          k = uNuGame::v.NuRaceHull[r][i];
          if (k >= 1 && k <= uVPAData::NUM_HULLS && !can[k]) {
            can[k] = uAuxF::Yes;
            ++n;
          }
        }
      }
    }
  }
  ok = n == 0;
  // no list: all hulls
  n = 0;
  for (rt::Up f12(i, 1, uVPAData::NUM_HULLS); f12.go; f12.next()) {
    if ((ok || can[i]) && rt::cmp(rt::sv(uStrF::ITrim(rt::PStr<255>(rt::sv(uVPAData::v.Hulls[i].name)))), rt::lit("")) != 0) {
      k = n;
      while (k >= 1 && rt::cmp(rt::sv(uVPAData::v.Hulls[lst[k]].name), rt::sv(uVPAData::v.Hulls[i].name)) > 0) {
        lst[k + 1] = lst[k];
        --k;
      }
      lst[k + 1] = i;
      ++n;
    }
  }
  if (n == 0) {
    uScreen::v.MenuKey = 27;
    return HullChoice_r;
  }
  p = 1;
  uScreen::NewMenu();
  if (restore) {
    uVPAData::UnLockReservedMemory(uScreen::MenuSize(x, y, x + 144, 10, uAuxF::Yes));
  }
  for (rt::Up f13(i, 1, n); f13.go; f13.next()) {
    uScreen::AddMenuItem(rt::PStr<50>(rt::sv(uVPAData::v.Hulls[lst[i]].name)), uptcgraph::White, uAuxF::No);
    if (lst[i] == cur) {
      p = i;
    }
  }
  uScreen::ChooseMenu(x, y, x, x + 144, 10, uptcgraph::White, uptcgraph::Yellow, p, uAuxF::No, restore, -1);
  if (uScreen::v.MenuKey == 13 && uScreen::v.MenuValue >= 1 && uScreen::v.MenuValue <= n) {
    HullChoice_r = lst[uScreen::v.MenuValue];
  }
  uScreen::NewMenu();
  if (restore) {
    uVPAData::LockReservedMemory();
  }
  return HullChoice_r;
}

i16 EnterHull(i16 x, i16 y, i16 ha0, Bool restore) {
  i16 EnterHull_r;
  EnterHull_r = uScreen::HullChoice(x, y, ha0, restore, uAuxF::No);
  return EnterHull_r;
}

i16 EnterHullSim(i16 x, i16 y, i16 cur, Bool restore) {
  i16 EnterHullSim_r;
  EnterHullSim_r = uScreen::HullChoice(x, y, cur, restore, uAuxF::Yes);
  return EnterHullSim_r;
}

i16 EnterEngine(i16 x, i16 y, i16 ha0, Bool restore) {
  constexpr int xsize = 18;
  constexpr int lines = 9;
  constexpr int cI = uptcgraph::White;
  constexpr int cH = uptcgraph::Yellow;
  constexpr int cB = uptcgraph::White;
  i16 i;
  Bool isres;
  i16 EnterEngine_r;
  uScreen::NewMenu();
  isres = uVPAData::c.ResMem != nullptr;
  if (restore && isres) {
    uVPAData::UnLockReservedMemory(uScreen::MenuSize(x, y, x + 144, lines, uAuxF::Yes));
  }
  for (rt::Up f14(i, 1, 9); f14.go; f14.next()) {
    uScreen::AddMenuItem(rt::PStr<50>(rt::sv(uVPAData::v.Engines[i].name)), cI, uAuxF::No);
  }
  uScreen::ChooseMenu(x, y, x, x + 144, lines, cB, cH, ha0, uAuxF::No, restore, -1);
  if (uScreen::v.MenuKey == 13 && uScreen::v.MenuValue > 0 && uScreen::v.MenuValue <= 9) {
    for (rt::Up f15(i, 1, 9); f15.go; f15.next()) {
      if (rt::cmp(rt::sv(uVPAData::v.Engines[i].name), rt::sv(uScreen::v.MenuString)) == 0) {
        EnterEngine_r = i;
        break;
      }
    }
  } else {
    EnterEngine_r = ha0;
  }
  uScreen::NewMenu();
  if (restore && isres) {
    uVPAData::LockReservedMemory();
  }
  return EnterEngine_r;
}

i16 EnterBeam(i16 x, i16 y, i16 ha0, Bool restore) {
  constexpr int xsize = 15;
  constexpr int lines = 10;
  constexpr int cI = uptcgraph::White;
  constexpr int cH = uptcgraph::Yellow;
  constexpr int cB = uptcgraph::White;
  i16 i;
  Bool isres;
  i16 EnterBeam_r;
  uScreen::NewMenu();
  isres = uVPAData::c.ResMem != nullptr;
  if (restore && isres) {
    uVPAData::UnLockReservedMemory(uScreen::MenuSize(x, y, x + 120, lines, uAuxF::Yes));
  }
  for (rt::Up f16(i, 1, 10); f16.go; f16.next()) {
    uScreen::AddMenuItem(rt::PStr<50>(rt::sv(uVPAData::v.Beams[i].name)), cI, uAuxF::No);
  }
  uScreen::ChooseMenu(x, y, x, x + 120, lines, cB, cH, ha0, uAuxF::No, restore, -1);
  if (uScreen::v.MenuKey == 13 && uScreen::v.MenuValue > 0 && uScreen::v.MenuValue <= 10) {
    for (rt::Up f17(i, 1, 10); f17.go; f17.next()) {
      if (rt::cmp(rt::sv(uVPAData::v.Beams[i].name), rt::sv(uScreen::v.MenuString)) == 0) {
        EnterBeam_r = i;
        break;
      }
    }
  } else {
    EnterBeam_r = ha0;
  }
  uScreen::NewMenu();
  if (restore && isres) {
    uVPAData::LockReservedMemory();
  }
  return EnterBeam_r;
}

i16 EnterTorp(i16 x, i16 y, i16 ha0, Bool restore) {
  constexpr int xsize = 10;
  constexpr int cI = uptcgraph::White;
  constexpr int cH = uptcgraph::Yellow;
  constexpr int cB = uptcgraph::White;
  i16 i;
  i16 lines;
  Bool isres;
  i16 EnterTorp_r;
  lines = uAuxF::IIF(uVPAData::v.Addon.NU, 11, 10);
  // 4.0.29: planets.nu has 11 torpedo types
  uScreen::NewMenu();
  isres = uVPAData::c.ResMem != nullptr;
  if (restore && isres) {
    uVPAData::UnLockReservedMemory(uScreen::MenuSize(x, y, x + 80, lines, uAuxF::Yes));
  }
  for (rt::Up f18(i, 1, lines); f18.go; f18.next()) {
    uScreen::AddMenuItem(rt::PStr<50>(rt::sv(uVPAData::v.Torps[i].name)), cI, uAuxF::No);
  }
  uScreen::ChooseMenu(x, y, x, x + 80, lines, cB, cH, ha0, uAuxF::No, restore, -1);
  if (uScreen::v.MenuKey == 13 && uScreen::v.MenuValue > 0 && uScreen::v.MenuValue <= lines) {
    for (rt::Up f19(i, 1, lines); f19.go; f19.next()) {
      if (rt::cmp(rt::sv(uVPAData::v.Torps[i].name), rt::sv(uScreen::v.MenuString)) == 0) {
        EnterTorp_r = i;
        break;
      }
    }
  } else {
    EnterTorp_r = ha0;
  }
  uScreen::NewMenu();
  if (restore && isres) {
    uVPAData::LockReservedMemory();
  }
  return EnterTorp_r;
}

void DrawHelpPrompt() {
  uptcgraph::SetColor(uptcgraph::LightGray);
  uptcgraph::OutTextXY(uScreen::MX0, 472, rt::PStr<255>(rt::lit("Press F1 for help")));
}

void DrawRightScreen() {
  scr::page(false);   // back to map and panel
  uScreen::Clear(uScreen::SMX + 1, 0, uScreen::SRX, 479);
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::ThickWidth);
  uptcgraph::SetColor(uptcgraph::DarkGray);
  uptcgraph::Line(uScreen::SMX + 2, 0, uScreen::SMX + 2, 479);
  uptcgraph::Line(uScreen::SMX + 3, 11, uScreen::SRX, 11);
  uptcgraph::Line(uScreen::SMX + 3, 59, uScreen::SRX, 59);
  uptcgraph::Line(uScreen::MX0 - 13 + 80 + 1, 0, uScreen::MX0 - 13 + 80 + 1, 10);
  uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
  uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
  uptcgraph::SetColor(uptcgraph::Yellow);
  uptcgraph::OutTextXY(uScreen::MX0, 24, rt::PStr<255>(rt::sv(uVPAData::v.pname)));
  uptcgraph::Line(uScreen::MX0, 33, uScreen::MX0 + uStrF::RLen(rt::PStr<255>(rt::sv(uVPAData::v.pname))) * 8 - 2, 33);
  uScreen::DrawHelpPrompt();
  uScreen::WriteTurn(uVPAData::v.turn);
  uScreen::WriteShows();
}

void ClearInfo() {
  if (uVPAData::c.distlock != 0) {
    uScreen::Clear(uScreen::MX0 - 8, 70, uScreen::SRX, uVPAData::c.dll - 2);
  } else {
    uScreen::Clear(uScreen::MX0 - 8, 70, uScreen::SRX, 479);
    uScreen::DrawHelpPrompt();
  }
}

void PressAnyKey() {
  if (uVPAData::c.AiRun) {                                 // 1.0.38: nobody is there to press one
    return;
  }
  while (uKeyboard::KeyPressed()) {
    uKeyboard::ReadKey();
  }
  rt::write(rt::Output, {rt::fs(rt::lit("\015\012Press any key to continue..."))});
  uKeyboard::ReadKey();
  rt::writeln(rt::Output);
}

Bool YesNo() {
  u16 ch;
  Bool YesNo_r;
  do {
    ch = uKeyboard::ReadKey();
  } while (!(((ch == 121 || ch == 110) || ch == 89) || ch == 78));
  YesNo_r = ch == 121 || ch == 89;
  return YesNo_r;
}

void ScrToBuf() {
  rt::fill(&uScreen::v.ScrBuf, (int)sizeof(uScreen::VPAScr), (int)0);
  uScreen::v.ScrBuf.ratioN = uScreen::c.ratioN;
  uScreen::v.ScrBuf.x0 = uScreen::c.x0;
  uScreen::v.ScrBuf.y0 = uScreen::c.y0;
  uScreen::v.ScrBuf.showS = (int)uScreen::c.showS;
  uScreen::v.ScrBuf.showE = (int)uScreen::c.showE;
  uScreen::v.ScrBuf.showM = (int)uScreen::c.showM;
  uScreen::v.ScrBuf.showI = (int)uScreen::c.showI;
  uScreen::v.ScrBuf.showU = (int)uScreen::c.showU;
  uScreen::v.ScrBuf.showA = (int)uScreen::c.showA;
  uScreen::v.ScrBuf.showT = (int)uScreen::c.showT;
  uScreen::v.ScrBuf.showP = (int)uScreen::c.showP;
  uScreen::v.ScrBuf.showG = (int)uScreen::c.showG;
  uScreen::v.ScrBuf.showL = (int)uScreen::c.showL;
  uScreen::v.ScrBuf.showX = (int)uScreen::c.showX;
  uScreen::v.ScrBuf.showC = (int)uScreen::c.showC;
  uScreen::v.ScrBuf.showF = (int)uScreen::c.showF;
  uScreen::v.ScrBuf.showY = uScreen::c.showY;
  uScreen::v.ScrBuf.showW = uScreen::c.showW;
  uScreen::v.ScrBuf.showN = (int)uScreen::c.showN | (uScreen::c.showCore ? 0 : 2);
  uScreen::v.ScrBuf.showV = (int)uScreen::c.showV;
  uScreen::v.ScrBuf.res3 = uScreen::c.showR3;
  uScreen::v.ScrBuf.res4 = uScreen::c.showR4;
  uScreen::v.ScrBuf.res5 = uScreen::c.showR5;
}

void ScrFromBuf() {
  uScreen::c.ratioN = uScreen::v.ScrBuf.ratioN;
  uScreen::c.x0 = uScreen::v.ScrBuf.x0;
  uScreen::c.y0 = uScreen::v.ScrBuf.y0;
  uScreen::c.showS = uScreen::v.ScrBuf.showS != 0;
  uScreen::c.showE = uScreen::v.ScrBuf.showE != 0;
  uScreen::c.showM = uScreen::v.ScrBuf.showM != 0;
  uScreen::c.showI = uScreen::v.ScrBuf.showI != 0;
  uScreen::c.showU = uScreen::v.ScrBuf.showU != 0;
  uScreen::c.showA = uScreen::v.ScrBuf.showA != 0;
  uScreen::c.showT = uScreen::v.ScrBuf.showT != 0;
  uScreen::c.showP = uScreen::v.ScrBuf.showP != 0;
  uScreen::c.showG = uScreen::v.ScrBuf.showG != 0;
  uScreen::c.showL = uScreen::v.ScrBuf.showL != 0;
  uScreen::c.showX = uScreen::v.ScrBuf.showX != 0;
  uScreen::c.showC = uScreen::v.ScrBuf.showC != 0;
  uScreen::c.showF = uScreen::v.ScrBuf.showF != 0;
  uScreen::c.showY = uScreen::v.ScrBuf.showY;
  uScreen::c.showW = uScreen::v.ScrBuf.showW;
  uScreen::c.showN = (uScreen::v.ScrBuf.showN & 1) != 0;
  uScreen::c.showCore = (uScreen::v.ScrBuf.showN & 2) == 0;
  uScreen::c.showV = uScreen::v.ScrBuf.showV != 0;
  uScreen::c.showR3 = uScreen::v.ScrBuf.res3;
  uScreen::c.showR4 = uScreen::v.ScrBuf.res4;
  uScreen::c.showR5 = uScreen::v.ScrBuf.res5;
}

void Help() {
  i16 mx;
  i16 my;
  i16 hs;
  Bool md0;
  md0 = uMouse::c.MouseDisabled;
  if (!md0) {
    uScreen::MouseOff();
    uMouse::c.MouseDisabled = true;
    mx = uMouse::v.MouseX;
    my = uMouse::v.MouseY;
  }
  hs = uScreen::c.helpscr;
  if (hs == 0) {
    hs = uVPAData::c.ltype;
  }
  if (hs == uVPAData::LockP && uVPAData::v.lbase != nullptr) {
    ++hs;
  }
  if (hs == uVPAData::LockM || hs == uVPAData::LockI) {
    hs = 0;
  }
  uVHLP::ShowHelp(uScreen::v.helpfile, hs);
  uScreen::c.ch = 2;
  if (!md0) {
    uScreen::MoveMouseTo(mx, my);
    uMouse::c.MouseDisabled = false;
    uScreen::MouseOn();
  }
}

// 1.0.24: F12, the friendly codes that the host of the game knows (pages 40 to 48; after VPA-Linux 11672d1, (c) 2026 Pablo Romano Gomez, MPL 2.0)
void FCodeHelp() {
  const i16 old = uScreen::c.helpscr;
  uScreen::c.helpscr = uVPAData::c.ltype == uVPAData::LockP || uVPAData::c.ltype == uVPAData::LockB ? 42 : 40;
  uScreen::Help();
  uScreen::c.helpscr = old;
}

void WriteFCode(i16 x, i16 y, u8 c_, uVPAData::fcstr fc) {
  u8 i;
  uptcgraph::SetColor(c_);
  uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::sv(fc)));
  for (rt::Up f20(i, 1, 3); f20.go; f20.next()) {
    if (fc[i] == '0') {
      uptcgraph::PutPixel(x + i * 8 - 5, y + 3, c_);
    }
  }
}

// 4.1.8
rt::PStr<255> NuHoverText(i16 x, i16 y) {
  i32 i;
  i32 k;
  i32 rad;
  i32 vis;
  rt::PStr<20> t;
  rt::PStr<255> NuHoverText_r;
  NuHoverText_r.len = 0;
  for (rt::Up f21(i, 1, uNuGame::v.NuStN); f21.go; f21.next()) {
    if (uNuGame::v.NuSt[i].kind == uNuGame::stStar) {
      if (rt::sqrt_(rt::fsqr(1.0f * (float)x - (float)uNuGame::v.NuSt[i].x) + rt::fsqr(1.0f * (float)y - (float)uNuGame::v.NuSt[i].y)) <= (float)uNuGame::v.NuSt[i].r1) {
        rt::sassign(NuHoverText_r, rt::lit("Star core"));
        return NuHoverText_r;
      }
    }
  }
  k = uNuGame::NuBlackHoleBand(x, y);
  if (k == 0) {
    rt::sassign(NuHoverText_r, rt::lit("Black hole core"));
    return NuHoverText_r;
  }
  if (k > 0) {
    rt::sassign(NuHoverText_r, rt::cat(rt::lit("BH band "), rt::sv(uStrF::NStr0(k)), rt::lit(" warp<="), rt::sv(uStrF::NStr0(k))));
    return NuHoverText_r;
  }
  t.len = 0;
  rad = uNuGame::NuRadiationAt(x, y);
  if (rad > 0) {
    rt::sassign(t, rt::cat(rt::lit("Rad "), rt::sv(uStrF::NStr0(rad))));
  }
  if (uNuGame::v.NuDebrisN > 0) {
    {
      auto& w1 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      for (rt::Up f22(i, 1, uVPAData::NUM_PLANETS); f22.go; f22.next()) {
        if (i <= uNuGame::NuMaxPlan && uNuGame::v.NuDebris[i] > 1) {
          if (rt::sqrt_(rt::fsqr(1.0f * (float)x - (float)w1.xyplan[i][1]) + rt::fsqr(1.0f * (float)y - (float)w1.xyplan[i][2])) <= (float)uNuGame::v.NuDebris[i]) {
            break;
          }
        }
      }
    }
  }
  k = uNuGame::NuNebulaIntensity(x, y);
  if (k > 0) {
    vis = uNuGame::NuNebulaVisibility(k);
    if (rt::empty(t)) {
      rt::sassign(t, rt::cat(rt::lit("Nebula vis "), rt::sv(uStrF::NStr0(vis)), rt::lit(" LY")));
    } else if (t.len <= 9) {
      rt::sassign(t, rt::cat(rt::sv(t), rt::lit(" Neb "), rt::sv(uStrF::NStr0(vis)), rt::lit("LY")));
    }
  }
  rt::sassign(NuHoverText_r, rt::sv(t));
  return NuHoverText_r;
}

void WriteCoord() {
  rt::PStr<4> sx;
  rt::PStr<4> sy;
  i16 hx;
  i16 hy;
  rt::PStr<20> ht;
  if (uVPAData::v.Addon.NU && uVPAData::v.TTurn != nullptr) {
    // 4.1.8
    ht.len = 0;
    if (uNuGame::c.NuShowK && (uNuGame::v.NuStN > 0 || uNuGame::v.NuDebrisN > 0) && uMouse::v.MouseX >= 0 && uMouse::v.MouseX <= uScreen::SMX) {
      uScreen::Scr2Abs(uMouse::v.MouseX, uMouse::v.MouseY, hx, hy);
      rt::sassign(ht, rt::sv(uScreen::NuHoverText(hx, hy)));
    }
    if (rt::cmp(rt::sv(ht), rt::sv(uScreen::pc.NuHoverLast)) != 0) {
      uScreen::Clear(uScreen::MX0, 49, uScreen::SRX, 57);
      // 4.1.13: clear of the separator line below
      uptcgraph::SetColor(uptcgraph::Yellow);
      uptcgraph::OutTextXY(uScreen::MX0, 50, rt::PStr<255>(rt::sv(ht)));
      rt::sassign(uScreen::pc.NuHoverLast, rt::sv(ht));
    }
  }
  if ((uVPAData::c.lock | uScreen::c.glx | uScreen::c.gly) == 0) {
    uScreen::Scr2Abs(uMouse::v.MouseX, uMouse::v.MouseY, uScreen::v.mmx, uScreen::v.mmy);
  } else if (uVPAData::c.lock != 0) {
    uScreen::v.mmx = uScreen::v.lx;
    uScreen::v.mmy = uScreen::v.ly;
  } else {
    uScreen::v.mmx = uScreen::c.glx;
    uScreen::v.mmy = uScreen::c.gly;
  }
  rt::str(rt::fi(uScreen::v.mmx, 4), sx);
  rt::str(rt::fi(uScreen::v.mmy, 4), sy);
  uptcgraph::SetColor(uptcgraph::LightGray);
  uScreen::Clear(uScreen::MX0 - 13, 0, uScreen::MX0 - 13 + 80 - 1, 7);
  uptcgraph::OutTextXY(uScreen::MX0 - 8, 0, rt::cat(rt::sv(sx), rt::lit(","), rt::sv(sy)));
}

Bool PlanNext = uAuxF::No;

// where the happiness begins: without the column of the next turn "100%" one place earlier, so that {73} fits behind it
i16 HappyX(i16 h) {
  return uScreen::MX0 + (!PlanNext && (h > 99 || h < -9) ? PVal - 8 : PVal);
}

void WriteHChange(Bool nat) {
  i16 hc;
  i16 hs;
  i16 y;
  rt::PStr<7> s;
  y = uAuxF::IIF(nat, uAuxF::IIF(uScreen::c.ShowMaxPop, 168, 176), 208);
  i16 right = uScreen::MX0 + P1;   // the end of the first column
  rt::str(rt::fi(uAuxF::IIF(nat, rt::nn(uVPAData::v.lplan)->Nstat, rt::nn(uVPAData::v.lplan)->Cstat)), s);
  const i16 left = HappyX(uAuxF::IIF(nat, rt::nn(uVPAData::v.lplan)->Nstat, rt::nn(uVPAData::v.lplan)->Cstat)) + (rt::as<u8>(s) + 1) * 8;
  uScreen::Clear(left, y, PlanNext ? right - 1 : uScreen::SRX, y + 7);
  if (PlanNext) {
    return;   // the column of the next turn says it
  }
  if (nat) {
    hc = uVPAData::NHappyChange(uVPAData::c.lock & uVPAData::LockLo, true);
  } else {
    hc = uVPAData::CHappyChange(uVPAData::c.lock & uVPAData::LockLo, true);
  }
  hs = uAuxF::IIF(nat, rt::nn(uVPAData::v.lplan)->Nstat, rt::nn(uVPAData::v.lplan)->Cstat);
  if (!uScreen::c.ShowFinalHappy) {
    // old way
    uptcgraph::SetColor(uAuxF::IIF(hc < 0, uptcgraph::Red, uAuxF::IIF(rt::nn(uVPAData::v.lplan)->when == uVPAData::v.turn && rt::nn(uVPAData::v.lplan)->when == rt::nn(uVPAData::v.lplan)->when0, uptcgraph::LightGreen, uptcgraph::Green)));
    hc = uAuxF::Max(uAuxF::Min(hs + hc, 100), -300) - hs;
    if (hc != 0 || (rt::nn(uVPAData::v.lplan)->owner == 0 && nat)) {
      rt::str(rt::fi(hc), s);
      if (hc >= 0) {
        rt::sassign(s, rt::cat(rt::lit("+"), rt::sv(s)));
      }
      if (rt::nn(uVPAData::v.lplan)->owner == 0) {
        rt::sassign(s, rt::cat(rt::lit("("), rt::sv(s), rt::lit(")")));
      } else {
        rt::sassign(s, rt::cat(rt::lit("["), rt::sv(s), rt::lit("]")));
      }
      if (!PlanNext) right = uAuxF::Max(right, left + rt::as<u8>(s) * 8);
      if (right - rt::as<u8>(s) * 8 >= left) uptcgraph::OutTextXY(right - rt::as<u8>(s) * 8, y, rt::PStr<255>(rt::sv(s)));
    }
  } else {
    // ShowFinalHappy = On
    hc = uAuxF::Max(uAuxF::Min(hs + hc, 100), -300);
    if (rt::nn(uVPAData::v.lplan)->when == uVPAData::v.turn && rt::nn(uVPAData::v.lplan)->when == rt::nn(uVPAData::v.lplan)->when0) {
      uptcgraph::SetColor(uAuxF::IIF(hc >= 70, uptcgraph::LightGreen, uAuxF::IIF(hc < 40, uptcgraph::LightRed, uptcgraph::Yellow)));
    } else {
      uptcgraph::SetColor(uAuxF::IIF(hc >= 70, uptcgraph::Green, uAuxF::IIF(hc < 40, uptcgraph::Red, uptcgraph::Yellow)));
    }
    if ((nat && rt::nn(uVPAData::v.lplan)->natives > 0 && rt::nn(uVPAData::v.lplan)->Ntax != -1 && rt::nn(uVPAData::v.lplan)->Ngovt != -1) || (!nat && rt::nn(uVPAData::v.lplan)->Ctax != -1 && rt::nn(uVPAData::v.lplan)->mines != -1 && rt::nn(uVPAData::v.lplan)->factories != -1 && rt::nn(uVPAData::v.lplan)->owner != 0)) {
      rt::str(rt::fi(hc), s);
      if (rt::nn(uVPAData::v.lplan)->owner == 0) {
        rt::sassign(s, rt::cat(rt::lit("("), rt::sv(s), rt::lit(")")));
      } else {
        rt::sassign(s, rt::cat(rt::lit("{"), rt::sv(s), rt::lit("}")));
      }
      if (!PlanNext) right = uAuxF::Max(right, left + rt::as<u8>(s) * 8);
      if (right - rt::as<u8>(s) * 8 >= left) uptcgraph::OutTextXY(right - rt::as<u8>(s) * 8, y, rt::PStr<255>(rt::sv(s)));
    }
  }
}

// 4.1.81: small font, what a starbase (mining station) here costs: green = lies on the planet,
// yellow = with the cargo of the own ships in orbit, red = missing.  d.. = being beamed down;
// supplies count as megacredits
struct WriteBaseNeed_F {
  i16 y;
  i32 dT;
  i32 dD;
  i32 dM;
  i32 dF;
  uVPAData::TFullPrice c_;
  uVPAData::TFullPrice c0;
  i16 j;
  i16 id;
  i32 sT;
  i32 sD;
  i32 sM;
  i32 sF;
  i16 x;
  Bool may;
  uVPAData::SRec* h;
  u8 Col(i32 need, i32 have, i32 ships) {
    u8 Col_r;
    if (have >= need) {
      Col_r = uptcgraph::LightGreen;
    } else if ((i64)have + ships >= need) {
      Col_r = uptcgraph::Yellow;
    } else {
      Col_r = uptcgraph::LightRed;
    }
    return Col_r;
  }
  void Put(u8 cl, const rt::PStr<255>& t) {
    uptcgraph::SetColor(cl);
    uptcgraph::OutTextXY(x, y, t);
    x = x + uptcgraph::TextWidth(t) + 4;
  }
  void run() {
    if (uVPAData::v.lplan == nullptr) {
      return;
    }
    if (rt::nn(uVPAData::v.lplan)->owner != 0 && rt::nn(uVPAData::v.lplan)->owner != uVPAData::v.player) {
      return;
    }
    id = uVPAData::PlanetIdOf(uVPAData::v.lplan);
    if ((id == 0 || rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[id] != nullptr) || rt::nn(uVPAData::v.lplan)->build == 1) {
      return;
    }
    uVPAData::GetBaseCost(uVPAData::v.player, c_);
    c0 = c_;
    uVPAData::PlanetoidBaseCost(uVPAData::v.lplan, c_);
    if (c_.Tri == c0.Tri && c_.Dur == c0.Dur && c_.Mol == c0.Mol && c_.MC == c0.MC && c_.Supplies == c0.Supplies) {
      return;
    }
    // 4.1.84: only special costs
    sT = 0;
    sD = 0;
    sM = 0;
    sF = 0;
    for (rt::Up f23(j, 1, uVPAData::NUM_SHIPS); f23.go; f23.next()) {
      h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[j];
      if (h != nullptr) {
        if (rt::nn(h)->owner == uVPAData::v.player && rt::nn(h)->when == uVPAData::v.turn && rt::nn(h)->x == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[id][1] && rt::nn(h)->y == rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[id][2]) {
          sT += uAuxF::MaxL(rt::nn(h)->T, 0);
          sD += uAuxF::MaxL(rt::nn(h)->D, 0);
          sM += uAuxF::MaxL(rt::nn(h)->M, 0);
          sF += (i64)uAuxF::MaxL(rt::nn(h)->credits, 0) + uAuxF::MaxL(rt::nn(h)->Sup, 0);
        }
      }
    }
    sT = uAuxF::MaxL((i64)sT - dT, 0);
    sD = uAuxF::MaxL((i64)sD - dD, 0);
    sM = uAuxF::MaxL((i64)sM - dM, 0);
    sF = uAuxF::MaxL((i64)sF - dF, 0);
    {
      auto& w2 = (*rt::nn(uVPAData::v.lplan));
      dT = (i64)dT + uAuxF::MaxL(w2.T, 0);
      dD = (i64)dD + uAuxF::MaxL(w2.D, 0);
      dM = (i64)dM + uAuxF::MaxL(w2.M, 0);
      dF = (i64)dF + uAuxF::MaxL(w2.funds, 0) + uAuxF::MaxL(w2.supplies, 0);
    }
    may = (i64)dT + sT >= c_.Tri && (i64)dD + sD >= c_.Dur && (i64)dM + sM >= c_.Mol && (i64)dF + sF >= c_.MC + c_.Supplies;
    uptcgraph::SetTextStyle(uptcgraph::SmallFont, uptcgraph::HorizDir, 4);
    x = uScreen::MX0;
    if (may) {
      Put(uScreen::c.cPInfo, rt::PStr<255>(rt::lit("May build:")));
    } else {
      Put(uScreen::c.cPInfo, rt::PStr<255>(rt::lit("Base:")));
    }
    Put(Col(c_.Tri, dT, sT), rt::cat(rt::lit("T"), rt::sv(uStrF::NStr0(c_.Tri))));
    Put(Col(c_.Dur, dD, sD), rt::cat(rt::lit("D"), rt::sv(uStrF::NStr0(c_.Dur))));
    Put(Col(c_.Mol, dM, sM), rt::cat(rt::lit("M"), rt::sv(uStrF::NStr0(c_.Mol))));
    Put(Col((i32)c_.MC + c_.Supplies, dF, sF), rt::cat(rt::sv(uStrF::NStr0((i32)c_.MC + c_.Supplies)), rt::lit("$")));
    uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
  }
};
void WriteBaseNeed(i16 y, i32 dT, i32 dD, i32 dM, i32 dF) {
  WriteBaseNeed_F f_{y, dT, dD, dM, dF};
  f_.run();
}

// 4.1.81: planetoid in a debris disk with more clans than the limit: the supplies eaten in the
// next turn and how many clans stay for good, with the best number of factories that the
// megacredits and supplies pay for (3 MC and 1 supply each).  A colony that lands in this turn
// can build them one turn later
struct WriteDiskFood_F {
  i16 y;
  i32 cdiff;
  i32 sdiff;
  i32 fdiff;
  i16 id;
  i16 k;
  i16 bk;
  i32 lim;
  i32 cl;
  i32 su;
  i32 mc;
  i32 fa;
  i32 best;
  i32 r;
  i32 die;
  i32 eat;
  Bool landed;
  rt::PStr<255> t;
  i32 Stay(i16 k) {
    i32 c_;
    i32 s;
    i32 f;
    i32 d;
    i32 e;
    i16 n;
    i32 Stay_r;
    c_ = cl;
    s = su;
    f = fa;
    for (rt::Up f24(n, 1, 150); f24.go; f24.next()) {
      if (c_ <= lim) {
        break;
      }
      if (n == uAuxF::IIF(landed, 1, 2)) {
        if (k > s || (i64)f + k > c_) {
          Stay_r = -1;
          return Stay_r;
        }
        s -= k;
        f += k;
      }
      if (f > c_) {
        f = c_;
      }
      // not more factories than clans
      s = (i64)s + f;
      uVPAData::NuOverpop(c_, lim, s, d, e);
      s -= e;
      c_ -= d;
    }
    Stay_r = c_;
    return Stay_r;
  }
  void run() {
    if (uVPAData::v.lplan == nullptr || !uVPAData::v.Addon.NU) {
      return;
    }
    if (rt::nn(uVPAData::v.lplan)->owner != 0 && rt::nn(uVPAData::v.lplan)->owner != uVPAData::v.player) {
      return;
    }
    id = uVPAData::PlanetIdOf(uVPAData::v.lplan);
    if (!uVPAData::NuPlanetoid(id)) {
      return;
    }
    landed = rt::nn(uVPAData::v.lplan)->owner == uVPAData::v.player;
    lim = uVPAData::NuPlanetoidMaxFor(id, uVPAData::c.Race[uVPAData::v.player]);
    cl = (i64)uAuxF::MaxL(rt::nn(uVPAData::v.lplan)->colonists, 0) + cdiff;
    su = (i64)uAuxF::MaxL(rt::nn(uVPAData::v.lplan)->supplies, 0) + sdiff;
    mc = (i64)uAuxF::MaxL(rt::nn(uVPAData::v.lplan)->funds, 0) + fdiff;
    fa = uAuxF::MaxL(rt::nn(uVPAData::v.lplan)->factories, 0);
    if (cl <= lim || cl <= 0) {
      return;
    }
    best = -1;
    bk = 0;
    for (rt::Up f25(k, 0, uAuxF::MinL(100, uAuxF::MinL(mc / 3, su))); f25.go; f25.next()) {
      r = Stay(k);
      if (r > best) {
        best = r;
        bk = k;
      }
    }
    uVPAData::NuOverpop(cl, lim, (i64)su + uAuxF::MinL(fa, cl), die, eat);
    uptcgraph::SetTextStyle(uptcgraph::SmallFont, uptcgraph::HorizDir, 4);
    rt::sassign(t, rt::cat(rt::lit("eats "), rt::sv(uStrF::NStr0(eat)), rt::lit(" sup, ")));
    if (best <= 0) {
      uptcgraph::SetColor(uptcgraph::LightRed);
      rt::sassign(t, rt::cat(rt::sv(t), rt::lit("dies out")));
    } else {
      uptcgraph::SetColor(uptcgraph::Green);
      rt::sassign(t, rt::cat(rt::sv(t), rt::sv(uStrF::NStr0(best)), rt::lit(" cl. stay")));
      if ((i64)fa + bk > 0) {
        rt::sassign(t, rt::cat(rt::sv(t), rt::lit(" ("), rt::sv(uStrF::NStr0((i64)fa + bk)), rt::lit(" fact.)")));
      }
    }
    uptcgraph::OutTextXY(uScreen::MX0, y, t);
    uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
  }
};
void WriteDiskFood(i16 y, i32 cdiff, i32 sdiff, i32 fdiff) {
  WriteDiskFood_F f_{y, cdiff, sdiff, fdiff};
  f_.run();
}

void WriteMaxPop(i16 cpos, i32 cdiff, i32 sdiff, i32 fdiff) {
  constexpr int nline = 176;
  constexpr int defcline = 216;
  i32 colo;
  i32 ming;
  i32 maxcol;
  i32 maxnat;
  i32 growcol;
  i32 grownat;
  i32 GAmin;
  i32 GAmax;
  i32 GA;
  i32 GARem;
  i32 GAOwn;
  i16 dp;
  i16 r;
  i16 cline;
  i32 sup0;
  Bool enemy;
  rt::PStr<255> s;
  if (!uScreen::c.ShowMaxPop) {
    return;
  }
  if (uVPAData::v.lplan == nullptr) {
    return;
  }
  if (rt::nn(uVPAData::v.lplan)->climate < 0) {
    return;
  }
  if (cpos > 0) {
    cline = cpos;
  } else {
    cline = defcline;
  }
  if (rt::nn(uVPAData::v.lplan)->owner == 0 || rt::nn(uVPAData::v.lplan)->owner == uVPAData::v.player) {
    enemy = false;
  } else {
    enemy = true;
  }
  sup0 = rt::nn(uVPAData::v.lplan)->supplies;
  if (!enemy && sdiff != 0) {
    rt::nn(uVPAData::v.lplan)->supplies = (i64)uAuxF::MaxL(sup0, 0) + sdiff;
  }
  // 4.1.81
  if (!enemy) {
    rt::nn(uVPAData::v.lplan)->colonists = (i64)rt::nn(uVPAData::v.lplan)->colonists + cdiff;
  }
  uVPAData::CalcMaxPop(uVPAData::v.lplan, colo, ming, maxcol, growcol, maxnat, grownat, GAmin, GAmax, GA, GARem);
  if (!enemy) {
    rt::nn(uVPAData::v.lplan)->colonists = (i64)rt::nn(uVPAData::v.lplan)->colonists - cdiff;
  }
  rt::nn(uVPAData::v.lplan)->supplies = sup0;
  // with lplan^ do begin
  if ((colo == 0 || rt::nn(uVPAData::v.lplan)->owner < 1) || rt::nn(uVPAData::v.lplan)->owner > uVPAData::NUM_RACES) {
    r = uVPAData::c.Race[uVPAData::v.player];
  } else {
    r = uVPAData::c.Race[rt::nn(uVPAData::v.lplan)->owner];
  }
  // 4.1.71: VPA-Linux ec0461f
  uScreen::Clear(uScreen::MX0 + 8, cline, cpos <= 0 && PlanNext ? uScreen::MX0 + P1 - 1 : uScreen::SRX, cline + 7);
  uptcgraph::SetColor(uptcgraph::Green);
  if (enemy) {
    if (rt::nn(uVPAData::v.lplan)->colonists > 0) {
      // Enemy planet, show only Ground Attack Amin and Amax
      if (rt::nn(uVPAData::v.lplan)->colonists > 50) {
        dp = 50 + rt::trunc_(rt::sqrt_((double)((i64)rt::nn(uVPAData::v.lplan)->colonists - 50)));
      } else if (rt::nn(uVPAData::v.lplan)->colonists > 0) {
        dp = rt::nn(uVPAData::v.lplan)->colonists;
      } else {
        dp = 0;
      }
      if (cdiff <= GAmin) {
        uptcgraph::SetColor(uptcgraph::LightRed);
      } else if (cdiff <= GAmax) {
        uptcgraph::SetColor(uptcgraph::Yellow);
      }
      if (GAmin >= 10000) {
        rt::sassign(s, rt::lit(">9999"));
      } else {
        s.len = 0;
        if (GAmax > GAmin) {
          rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(GAmin)), rt::lit("-")));
        }
        if (GAmax < 10000) {
          rt::sassign(s, rt::cat(rt::sv(s), rt::sv(uStrF::NStr0(GAmax))));
        } else {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit(">9999")));
        }
      }
      uptcgraph::OutTextXY(uScreen::MX0 + 8, cline, rt::cat(rt::lit("GC:"), rt::sv(s)));
      if (rt::nn(uVPAData::v.lplan)->defense >= 0 && GAmax > GAmin) {
        // with the defense posts there are now
        uptcgraph::SetTextStyle(uptcgraph::SmallFont, uptcgraph::HorizDir, 4);
        uptcgraph::OutTextXY(uScreen::MX0 + 10 + (3 + s.len) * 8, cline - 1, rt::cat(rt::lit("="), rt::sv(uStrF::NStr0((i32)uVPAData::Ceil((float)((i64)colo * (i32)uVPAData::c.GroundDefenseFactor[rt::nn(uVPAData::v.lplan)->owner]) * rt::fdiv(1.0f + (float)rt::nn(uVPAData::v.lplan)->defense / 20.0f, (float)(i32)uVPAData::c.GroundKillFactor[uVPAData::v.player]))))));
        uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
      }
      if (cpos < 72) {
        uptcgraph::SetColor(uptcgraph::LightGreen);
        rt::str(rt::fi(uVPAData::c.iDefense, 3), s);
        uptcgraph::OutTextXY(uScreen::MX0, cline + 32, rt::cat(rt::lit("Sim-Def. : "), rt::sv(s), rt::lit("/"), rt::sv(uStrF::NStr0(dp))));
        uptcgraph::OutTextXY(uScreen::MX0 + 152, cline - 32, rt::PStr<255>(rt::lit("Sim-")));
        uptcgraph::OutTextXY(uScreen::MX0 + 152, cline - 24, rt::PStr<255>(rt::lit("Col.")));
        uptcgraph::OutTextXY(uScreen::MX0 + 152, cline - 16, rt::PStr<255>(rt::sv(uStrF::NStr0(uVPAData::c.iColo))));
        if (GARem < 0) {
          uptcgraph::SetColor(uptcgraph::LightRed);
          uptcgraph::OutTextXY(uScreen::MX0 + 8, cline + 136, rt::cat(rt::sv(rt::copy(rt::sv(uVPAData::v.RaceName[rt::nn(uVPAData::v.lplan)->owner]), 1, 3)), rt::lit(": "), rt::sv(uStrF::NStr0(uAuxF::MinL((i64)GARem * -1, rt::nn(uVPAData::v.lplan)->colonists)))));
          uptcgraph::SetColor(uptcgraph::Green);
        } else if (GARem > 0) {
          uptcgraph::OutTextXY(uScreen::MX0 + 8, cline + 136, rt::cat(rt::sv(rt::copy(rt::sv(uVPAData::v.RaceName[uVPAData::v.player]), 1, 3)), rt::lit(": "), rt::sv(uStrF::NStr0(GARem))));
        } else {
          uptcgraph::SetColor(uptcgraph::Yellow);
          uptcgraph::OutTextXY(uScreen::MX0 + 8, cline + 136, rt::PStr<255>(rt::lit("unowned")));
          uptcgraph::SetColor(uptcgraph::Green);
        }
        uptcgraph::OutTextXY(uScreen::MX0 + 8 + 80, cline + 136, rt::cat(rt::lit("/ "), rt::sv(uStrF::NStr0((i64)GA + 1))));
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(uScreen::MX0 + 152, cline - 24, rt::PStr<255>(rt::lit("C")));
        uptcgraph::OutTextXY(uScreen::MX0 + 32, cline + 32, rt::PStr<255>(rt::lit("D")));
      }
    }
  } else {
    if (cpos <= 0) {
      // 4.1.28: only on the planet screen - there C chooses the race for the Ground Attack estimate; 4.1.46: the growth below on every screen again
      if (uVPAData::c.iRace == 0) {
        uptcgraph::SetColor(uptcgraph::DarkGray);
        uptcgraph::OutTextXY(uScreen::MX0 + 112, cline - 32, rt::PStr<255>(rt::lit("GA-")));
      }
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(uScreen::MX0 + 136, cline - 32, rt::PStr<255>(rt::lit("C")));
      if (uVPAData::c.iRace > 0) {
        // =0 shows nothing but Key
        uptcgraph::SetColor(uptcgraph::LightRed);
        uptcgraph::OutTextXY(uScreen::MX0 + 112, cline - 32, rt::PStr<255>(rt::lit("GA-")));
        uptcgraph::OutTextXY(uScreen::MX0 + 80, cline - 32, rt::PStr<255>(rt::sv(rt::copy(rt::sv(uVPAData::v.RaceName[uVPAData::c.iRace]), 1, 3))));
        uScreen::Clear(uScreen::MX0 + 120, cline - 16, uScreen::MX0 + 143, cline - 9);
        if (GAmin < 10000) {
          uptcgraph::OutTextXY(uScreen::MX0 + P1 - 8 * (i16)uStrF::NStr0(GAmin).len, cline - 16, rt::PStr<255>(rt::sv(uStrF::NStr0(GAmin))));
        } else {
          uptcgraph::OutTextXY(uScreen::MX0 + 120, cline - 16, rt::PStr<255>(rt::lit(">10")));
        }
      }
    }
    uptcgraph::SetColor(uptcgraph::LightGreen);
    if (colo == -3) {
      // All Borgs are Disassembled Quapla
      uptcgraph::SetColor(uptcgraph::LightRed);
      colo = 0;
      uptcgraph::OutTextXY(uScreen::MX0 + 16, cline, rt::PStr<255>(rt::lit("No colos left!")));
    } else if (colo < ming && ming != -1) {
      // no or too few colonist to growcol, show min and maxcol - but not all disassembled
      uptcgraph::OutTextXY(uScreen::MX0 + 16, cline, rt::cat(rt::lit(">="), rt::sv(uStrF::NStr(ming))));
      uptcgraph::OutTextXY(uScreen::MX0 + 16 + 64, cline, rt::cat(rt::lit("<="), rt::sv(uStrF::NStr0(maxcol))));
      uScreen::MakeNumDots(uScreen::MX0 + 16 + 64 + 16, cline, uptcgraph::Green, maxcol);
    } else if (colo < maxcol) {
      // colonist can grow, show growth and maximum in correct color
      uptcgraph::OutTextXY(uScreen::MX0 + 16 + 64, cline, rt::cat(rt::lit("<="), rt::sv(uStrF::NStr0(maxcol))));
      uScreen::MakeNumDots(uScreen::MX0 + 16 + 64 + 16, cline, uptcgraph::Green, maxcol);
      if (growcol == 0) {
        // OutTextXY(MX0+16,cline,'no grow')
      } else {
        if (growcol < 0) {
          uptcgraph::SetColor(uptcgraph::Red);
        }
        if (colo > 0) {
          uptcgraph::OutTextXY(uScreen::MX0 + 16, cline, rt::PStr<255>(rt::sv(uStrF::NSStr(growcol))));
        } else {
          uptcgraph::OutTextXY(uScreen::MX0 + 16, cline, rt::cat(rt::lit("("), rt::sv(uStrF::NSStr(growcol)), rt::lit(")")));
        }
      }
    } else if (colo == maxcol && growcol == 0) {
      // show only "=max"
      uptcgraph::OutTextXY(uScreen::MX0 + 8 + 56, cline, rt::PStr<255>(rt::lit("=max")));
    } else {
      // colo>maxcol
      // population exceeds maxcol, overpop die or amorphous, show death and maxcol
      uptcgraph::SetColor(uptcgraph::Red);
      uptcgraph::OutTextXY(uScreen::MX0 + 16 + 64, cline, rt::cat(rt::lit("<="), rt::sv(uStrF::NStr0(maxcol))));
      uScreen::MakeNumDots(uScreen::MX0 + 16 + 64 + 16, cline, uptcgraph::Green, maxcol);
      if (growcol > 0) {
        uptcgraph::SetColor(uptcgraph::Green);
      }
      uptcgraph::OutTextXY(uScreen::MX0 + 16, cline, rt::PStr<255>(rt::sv(uStrF::NSStr(growcol))));
    }
  }
  if (cpos > 0) {
    if (rt::nn(uVPAData::v.lplan)->Nrace > 0 && rt::nn(uVPAData::v.lplan)->natives > 0 && uVPAData::v.Addon.NU) {
      // 4.1.28: cleared, was written over the line of the cargo screen
      uScreen::Clear(uScreen::MX0, cline + 16, uScreen::SRX, cline + 23);
      // 4.1.46: where "Unload to" was
      uptcgraph::SetColor(uptcgraph::Green);
      uptcgraph::OutTextXY(uScreen::MX0, cline + 16, rt::cat(rt::lit("has "), rt::sv(uStrF::NStr(rt::nn(uVPAData::v.lplan)->natives / 1000)), rt::lit("K of "), rt::sv(uVPAData::c.NatRace[rt::nn(uVPAData::v.lplan)->Nrace])));
    }
    // Show only Colonist-Info for unloading ships only for NU / az PHOST there is GIVE
    return;
  }
  // max and growth for natives
  uScreen::Clear(uScreen::MX0, nline, PlanNext ? uScreen::MX0 + P1 - 1 : uScreen::SRX, 183);
  if (!enemy && maxnat <= 0) {
    uScreen::WriteDiskFood(175, 0, 0, 0);
  }
  // 4.1.81
  if (maxnat > 0) {
    uptcgraph::SetColor(uptcgraph::Green);
    uptcgraph::OutTextXY(uScreen::MX0 + 16 + 64, nline, rt::cat(rt::lit("<="), rt::sv(uStrF::NStr0(maxnat))));
    uScreen::MakeNumDots(uScreen::MX0 + 16 + 64 + 16, nline, uptcgraph::Green, maxnat);
    if (grownat == 0) {
      uptcgraph::OutTextXY(uScreen::MX0 + 16, nline, rt::PStr<255>(rt::lit("no grow")));
    } else {
      if (grownat < 0) {
        uptcgraph::SetColor(uptcgraph::Red);
      }
      if (colo > 0) {
        uptcgraph::OutTextXY(uScreen::MX0 + 16, nline, rt::PStr<255>(rt::sv(uStrF::NSStr(grownat))));
      } else {
        uptcgraph::OutTextXY(uScreen::MX0 + 16, nline, rt::cat(rt::lit("("), rt::sv(uStrF::NSStr(grownat)), rt::lit(")")));
      }
    }
  }
}

void WritePlanCombatStrength(i16 n) {
  constexpr int line = 248;
  uVPAData::PRec* p;
  uVPAData::BRec* b;
  i16 dp;
  i16 i;
  if (!uScreen::c.ShowCombatStrength) {
    return;
  }
  uScreen::Clear(uScreen::MX0 + 8, line, PlanNext ? uScreen::MX0 + P1 - 1 : uScreen::SRX, 255);
  uptcgraph::SetColor(uptcgraph::Green);
  {
    auto& w3 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    p = w3.planet[n];
    b = w3.base[n];
  }
  if (p == nullptr) {
    return;
  }
  {
    auto& w4 = (*rt::nn(p));
    dp = uAuxF::Max(w4.defense, 0);
    if (b != nullptr && rt::nn(b)->defense > 0) {
      dp += rt::nn(b)->defense;
    }
    if (dp > 0) {
      i = 100 + dp;
      // Battlemass:Trc(100+DP+BDP *PH)
      uptcgraph::OutTextXY(uScreen::MX0 + 8, line, rt::cat(rt::sv(uStrF::NStr(i)), rt::lit("kt")));
      i = rt::round_(rt::sqrt_((double)dp / 3.0));
      // BeamCount:Rnd(Sqrt([DP+BDP]/3 *PH))
      if (uVPAData::c.PHOST && uVPAData::c.AllowAlternativeCombat) {
        i = uAuxF::Min(i, 20);
      } else {
        i = uAuxF::Min(i, 10);
      }
      uptcgraph::OutTextXY(uScreen::MX0 + uAuxF::IIF(i > 9, 7, 8) * 8, line, rt::PStr<255>(rt::sv(uStrF::NStr(i))));
      i = 1;
      // Beamtype:Rnd(Sqrt(DP/2 *PH))|BTech
      if (b != nullptr && rt::nn(b)->Wl > 0) {
        i = rt::nn(b)->Wl;
      }
      i = uAuxF::Max(i, uAuxF::Min(10, rt::round_(rt::sqrt_((double)uAuxF::Max(w4.defense, 0) / 2.0))));
      uptcgraph::OutTextXY(uScreen::MX0 + 72, line, rt::cat(rt::lit("x"), rt::sv(uStrF::NStr(i))));
    }
    if (w4.defense > 0) {
      i = rt::round_(rt::sqrt_((double)w4.defense));
      // FghtCount: Rnd(Sqrt((DP-?0.75)*ph))
      if (b != nullptr && rt::nn(b)->fighters > 0) {
        i = i + rt::nn(b)->fighters;
      }
      uptcgraph::OutTextXY(uScreen::MX0 + uAuxF::IIF(i > 9, 13, 14) * 8, line, rt::PStr<255>(rt::sv(uStrF::NStr(i))));
      i = w4.defense;
      // FghtBays: Rnd/Trc(Sqrt(DP))+?5
      if (uVPAData::c.PHOST) {
        i = rt::round_(rt::sqrt_((double)i));
      } else {
        i = rt::trunc_(rt::sqrt_((double)i));
      }
      if (b != nullptr) {
        i = i + 5;
      }
      uptcgraph::OutTextXY(uScreen::MX0 + 120, line, rt::cat(rt::lit(":"), rt::sv(uStrF::NStr(i))));
    }
  }
}

void SayFuel() {
  i16 i;
  i16 e;
  rt::PStr<4> s;
  rt::PStr<12> s1;
  uptcgraph::SetColor(uScreen::c.cSInfo);
  {
    auto& w5 = (*rt::nn(uVPAData::v.lship));
    if (w5.hull != -1) {
      if (w5.fuel != -1) {
        uScreen::Clear(uScreen::MX0, 144, uScreen::SRX, 159);
        rt::str(rt::fi(w5.fuel), s);
        uScreen::Clear(uScreen::MX0, 144, uScreen::SRX, 151);
        uptcgraph::OutTextXY(uScreen::MX0, 144, rt::cat(rt::lit("Fuel     : "), rt::sv(s), rt::lit("/"), rt::sv(uStrF::NStr0(uVPAData::v.Hulls[w5.hull].fuel)), rt::lit(" kt")));
        if (w5.warp != -1 && w5.mission != -1) {
          uVPAData::CalcMovement(uVPAData::v.lship, uVPAData::StdTowPtr((*rt::nn(uVPAData::v.lship))), i, e);
          rt::sassign(s1, rt::sv(uStrF::NStrMax(i, 4, '+')));
          uStrF::Trim(rt::as<rt::PStr<255>>(s1));
          if (i > 0 && uVPAData::v.CloakBurnSum > 0 && uVPAData::v.CloakBurnSum <= i) {
            // 4.1.75: the cloak fuel separately
            rt::sassign(s1, rt::cat(rt::sv(uStrF::NStr0(i - uVPAData::v.CloakBurnSum)), rt::lit("+"), rt::sv(uStrF::NStr0(uVPAData::v.CloakBurnSum)), rt::lit("="), rt::sv(uStrF::NStr0(i))));
          }
          // 4.1.77: with the sum
          if (i > 0 && rt::pos(rt::lit("="), rt::sv(s1)) > 0) {
            uptcgraph::OutTextXY(uScreen::MX0, 152, rt::cat(rt::lit("Burn     : "), rt::sv(s1), rt::lit("kt")));
          } else {
            // 4.1.77: 45+24=69kt
            if (i > 0) {
              uptcgraph::OutTextXY(uScreen::MX0, 152, rt::cat(rt::lit("Burn     : "), rt::sv(s1), rt::lit(" kt")));
            } else if (i < 0) {
              s1[1] = '+';
              uptcgraph::OutTextXY(uScreen::MX0, 152, rt::cat(rt::lit("Make     : "), rt::sv(s1), rt::lit(" kt")));
            }
          }
          if (w5.fuel <= i + uAuxF::IIF(w5.warp > 0 && (w5.wx | w5.wy) != 0, 1, 0)) {
            uptcgraph::SetColor(uAuxF::IIF(w5.fuel >= i, uptcgraph::Yellow, uptcgraph::LightRed));
            uptcgraph::OutTextXY(uScreen::MX0 + uScreen::PVal, 144, rt::PStr<255>(rt::sv(s)));
            if (i > 0) {
              uptcgraph::OutTextXY(uScreen::MX0 + uScreen::PVal, 152, rt::PStr<255>(rt::sv(s1)));
            }
          }
        }
      }
      if (w5.M == -1 && w5.mass != -1) {
        if (uVPAData::v.MassWas[uVPAData::c.lock & uVPAData::LockLo] != 0 && !uVPAData::v.SimActive) {
          // 4.1.84: set by the player
          uptcgraph::SetColor(uptcgraph::Yellow);
          uptcgraph::OutTextXY(uScreen::MX0, 152, rt::cat(rt::lit("Ne+Crgo  : "), rt::sv(uStrF::NStr0(w5.mass - uVPAData::v.Hulls[w5.hull].mass)), rt::lit(" kt")));
        } else {
          uptcgraph::OutTextXY(uScreen::MX0, 152, rt::cat(rt::lit("Ne+Crgo  : "), rt::sv(uVPAData::FuelCargoMass(uVPAData::v.lship)), rt::lit(" kt")));
        }
        if (uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today && w5.owner != uVPAData::v.player) {
          uptcgraph::SetColor(uptcgraph::White);
          uptcgraph::OutTextXY(uScreen::MX0 + 24, 152, rt::PStr<255>(rt::lit("C")));
        }
      }
    }
  }
}

void DrawGravityWellEnv(i16 x, i16 y) {
  i16 i;
  i16 j;
  i16 gr1;
  i32 gr2;
  gr1 = uVPAData::c.GravityRange + 1;
  gr2 = uVPAData::c.GravityRange * uVPAData::c.GravityRange;
  for (rt::Up f26(i, -gr1, gr1); f26.go; f26.next()) {
    for (rt::Up f27(j, -gr1, gr1); f27.go; f27.next()) {
      if (!((uVPAData::c.RoundWells && uVPAData::Distance2(x, y, x + i, y + j) <= gr2) || (!uVPAData::c.RoundWells && rt::abs32(i) < gr1 && rt::abs32(j) < gr1))) {
        uptcgraph::PutPixel(x + i * uScreen::v.ratio2, y + j * uScreen::v.ratio2, uptcgraph::DarkGray);
      }
    }
  }
}

Bool WellHypShip() {
  uVPAData::SRec* sh;
  i16 n;
  Bool WellHypShip_r;
  WellHypShip_r = uAuxF::No;
  if (!(uVPAData::v.Addon.NU && uVPAData::c.HyperDrive) || uVPAData::v.TTurn == nullptr) {
    return WellHypShip_r;
  }
  if (uVPAData::c.ltype == uVPAData::LockS) {
    n = uVPAData::c.lock & uVPAData::LockLo;
  } else if (uVPAData::c.distlock > 0 && (uVPAData::c.distlock & uVPAData::LockHi) == uVPAData::LockS) {
    n = uVPAData::c.distlock & uVPAData::LockLo;
  } else {
    return WellHypShip_r;
  }
  if (n < 1 || n > uVPAData::NUM_SHIPS) {
    return WellHypShip_r;
  }
  sh = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n];
  WellHypShip_r = sh != nullptr && rt::nn(sh)->owner == uVPAData::v.player && uVPAData::IsShipFunc((*rt::nn(sh)), uVPAData::hfHyperDrive);
  return WellHypShip_r;
}

void DrawGravityWell(i16 x, i16 y) {
  i16 i;
  i16 j;
  i16 gr1;
  i32 gr2;
  Bool hyp;
  gr1 = uVPAData::c.GravityRange + 1;
  gr2 = uVPAData::c.GravityRange * uVPAData::c.GravityRange;
  // 4.1.47: planets.nu - with an own hyperjump ship chosen, the points that pull
  // a jumping ship to the planet light blue (all but those 3 ly away in line);
  // 4.1.60: also for the ship of the distance line
  hyp = uScreen::WellHypShip();
  for (rt::Up f28(i, -gr1, gr1); f28.go; f28.next()) {
    for (rt::Up f29(j, -gr1, gr1); f29.go; f29.next()) {
      if ((uVPAData::c.RoundWells && uVPAData::Distance2(x, y, x + i, y + j) <= gr2) || (!uVPAData::c.RoundWells && rt::abs32(i) < gr1 && rt::abs32(j) < gr1)) {
        if (hyp && rt::abs32(i) != 3 && rt::abs32(j) != 3) {
          uptcgraph::PutPixel(x + i * uScreen::v.ratio2, y + j * uScreen::v.ratio2, uptcgraph::LightBlue);
        } else {
          uptcgraph::PutPixel(x + i * uScreen::v.ratio2, y + j * uScreen::v.ratio2, uptcgraph::Blue);
        }
      }
    }
  }
}

// 4.1.82: is the font loaded with "Font = ..." a Cyrillic one (code page 866)?  There the Russian
// letters at 130 and 142 look like the Latin B and O; VPA64RUS.FNT yes, sanserif.fnt no.  Without
// such a font VPA64 writes code page 437
struct CyrillicFont_F {
  Bool CyrillicFont_r;
  Bool Same(i16 a, i16 b) {
    i16 i;
    Bool Same_r;
    Same_r = uAuxF::No;
    for (rt::Up f30(i, 0, 15); f30.go; f30.next()) {
      if (uScreen::pc.StandardFont[a * 16 + i] != uScreen::pc.StandardFont[b * 16 + i]) {
        return Same_r;
      }
    }
    Same_r = uAuxF::Yes;
    return Same_r;
  }
  Bool run() {
    CyrillicFont_r = !rt::empty(uScreen::c.FontName) && Same(130, 66) && Same(142, 79);
    return CyrillicFont_r;
  }
};
Bool CyrillicFont() {
  CyrillicFont_F f_{};
  return f_.run();
}

void LoadAlternateFont() {
  rt::File f;
  u16 r;
  i16 i;
  for (rt::Up f31(i, 1, uScreen::Cp437N); f31.go; f31.next()) {
    rt::move(&uScreen::pc.Cp437Glyph[i], &uScreen::pc.StandardFont[uScreen::pc.Cp437Code[i] * 16], 16);
  }
  // 4.1.47
  if (rt::empty(uScreen::c.FontName)) {
    return;
  }
  uVPAData::OpenFile(f, uScreen::c.FontName, 0, uAuxF::Yes);
  rt::blockread(f, &uScreen::pc.StandardFont, 4096, r);
  uVPAData::CloseData(f);
  if (r != 4096) {
    rt::writeln(rt::Output, {rt::fs(rt::lit("Font file ")), rt::fs(rt::sv(uScreen::c.FontName)), rt::fs(rt::lit(" is too short."))});
    rt::halt(0);
  }
}

void ShowClock() {
  u16 h;
  u16 m;
  u16 s;
  u16 c_;
  rt::PStr<3> s3;
  rt::PStr<10> s10;
  uDos::GetTime(h, m, s, c_);
  uptcgraph::SetColor(uptcgraph::LightGray);
  rt::str(rt::fi(h), s10);
  rt::str(rt::fi(m), s3);
  if (m < 10) {
    rt::sassign(s10, rt::cat(rt::sv(s10), rt::lit(":0"), rt::sv(s3)));
  } else {
    rt::sassign(s10, rt::cat(rt::sv(s10), rt::lit(":"), rt::sv(s3)));
  }
  uScreen::Clear(uScreen::SRX + 1 - 40, 40, uScreen::SRX + 1, 48);
  uptcgraph::OutTextXY(uScreen::SRX + 1 - 40, 40, rt::PStr<255>(rt::sv(s10)));
}

void DisplayHullfuncs(const uVPAData::THullFuncQueryResult& qr, Bool build, i16 highpl, i16 highlvl) {
  constexpr int x0 = 20;
  constexpr int y0 = 20;
  constexpr int ybody = 35;
  i16 i;
  i16 j;
  uHullfunc::THullFunction* phf;
  i16 y;
  i16 xname;
  i16 wname;
  i16 wplayer;
  i16 wexp;
  i16 xr;
  i16 ybot;
  rt::PStr<3> as;
  if (qr.count == 0) {
    return;
  }
  xname = 51;
  wname = 320;
  if (uVPAData::c.PHOST) {
    wplayer = 96;
  } else {
    wplayer = 0;
  }
  if (uVPAData::c.NumExperienceLevels > 0) {
    wexp = uVPAData::c.NumExperienceLevels * 8 + 16;
  } else {
    wexp = 0;
  }
  ybot = ybody + qr.count * 10;
  if (ybot < 135) {
    ybot = 135;
  }
  xr = xname + wname + wplayer + wexp;
  uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Black);
  uptcgraph::Bar(x0, y0, xr, ybot);
  uptcgraph::SetColor(uptcgraph::White);
  uptcgraph::Rectangle(x0, y0, xr, ybot);
  uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
  uptcgraph::OutTextXY(xname, 23, rt::PStr<255>(rt::lit("Ship functions:")));
  if (wplayer != 0) {
    uptcgraph::OutTextXY(xname + wname, 23, rt::PStr<255>(rt::lit("Players")));
  }
  if (wexp != 0) {
    uptcgraph::OutTextXY(xname + wname + wplayer, 23, rt::PStr<255>(rt::lit("Level")));
  }
  for (rt::Up f32(i, 1, qr.count); f32.go; f32.next()) {
    phf = &(*rt::nn((uHullfunc::THullFunctionArray*)qr.data))[i];
    y = ybody + 10 * (i - 1);
    if (rt::nn(phf)->AssignedTo == uHullfunc::asRace) {
      if (rt::nn(phf)->RaceMask == uHullfunc::ALL_PLAYERS) {
        rt::sassign(as, rt::lit("[U]"));
      } else {
        rt::sassign(as, rt::lit("[R]"));
      }
    } else {
      if (rt::nn(phf)->AssignedTo == uHullfunc::asHull) {
        rt::sassign(as, rt::lit("[C]"));
      } else {
        rt::sassign(as, rt::lit("[S]"));
      }
    }
    uptcgraph::SetColor(uptcgraph::DarkGray);
    uptcgraph::OutTextXY(23, y, rt::PStr<255>(rt::sv(as)));
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(xname, y, rt::copy(rt::sv(uHullfunc::GetBasicFunctionTitle(rt::nn(phf)->BasicFunction)), 1, 39));
    if (wplayer != 0) {
      for (rt::Up f33(j, 1, 11); f33.go; f33.next()) {
        if ((rt::nn(phf)->RaceMask & rt::shls(1, j)) != 0) {
          if (j == highpl) {
            uptcgraph::SetColor(uAuxF::IIF(build, 9, uptcgraph::LightBlue));
          } else {
            uptcgraph::SetColor(uptcgraph::LightGray);
          }
          uptcgraph::OutTextXY(xname + wname + 8 * (j - 1), y, rt::PStr<255>(rt::chs(uScreen::pc.DisplayHullfuncs_elf[j])));
        }
      }
    }
    uptcgraph::SetColor(uptcgraph::LightGray);
    if (wexp != 0) {
      for (rt::Up f34(j, 0, uVPAData::c.NumExperienceLevels); f34.go; f34.next()) {
        if ((rt::nn(phf)->LevelMask & rt::shls(1, j)) != 0) {
          if (j == highlvl) {
            uptcgraph::SetColor(uAuxF::IIF(build, 9, uptcgraph::LightBlue));
          } else {
            uptcgraph::SetColor(uptcgraph::LightGray);
          }
          uptcgraph::OutTextXY(xname + wname + wplayer + 8 * j, y, rt::PStr<255>(rt::chs(uScreen::pc.DisplayHullfuncs_elf[j])));
        }
      }
    }
  }
  uKeyboard::ReadKey();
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
