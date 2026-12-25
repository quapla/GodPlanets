// Part of GodPlanets. First version translated from vpa64/src/unit/auxf.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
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
#include "VPA3.h"
#include "VPA4.h"
#include "VPACC.h"
#include "VPAData.h"
#include "VPAExit.h"
#include "VPAInit.h"
namespace GodPlanet {
namespace uAuxF {

i16 IIF(Bool b, i16 a1, i16 a2) {
  i16 IIF_r;
  if (b) {
    IIF_r = a1;
  } else {
    IIF_r = a2;
  }
  return IIF_r;
}

i32 IIFL(Bool b, i32 a1, i32 a2) {
  i32 IIFL_r;
  if (b) {
    IIFL_r = a1;
  } else {
    IIFL_r = a2;
  }
  return IIFL_r;
}

Bool Within(i16 a, i16 a1, i16 a2) {
  Bool Within_r;
  // exactly what the DOS assembler did (jl / je): false if a<a1 or a=a2
  Within_r = !(a < a1 || a == a2);
  return Within_r;
}

i16 Sign(i16 a) {
  i16 Sign_r;
  if (a > 0) {
    Sign_r = 1;
  } else if (a < 0) {
    Sign_r = -1;
  } else {
    Sign_r = 0;
  }
  return Sign_r;
}

i16 Min(i16 a, i16 b) {
  i16 Min_r;
  if (a <= b) {
    Min_r = a;
  } else {
    Min_r = b;
  }
  return Min_r;
}

i16 Max(i16 a, i16 b) {
  i16 Max_r;
  if (a >= b) {
    Max_r = a;
  } else {
    Max_r = b;
  }
  return Max_r;
}

i32 MinL(i32 a, i32 b) {
  i32 MinL_r;
  if (a < b) {
    MinL_r = a;
  } else {
    MinL_r = b;
  }
  return MinL_r;
}

i32 MaxL(i32 a, i32 b) {
  i32 MaxL_r;
  if (a > b) {
    MaxL_r = a;
  } else {
    MaxL_r = b;
  }
  return MaxL_r;
}

Bool Diff(void* arg1, void* arg2, u16 count) {
  Bool Diff_r;
  Diff_r = count != 0 && rt::cmpbyte(arg1, arg2, count) != 0;
  return Diff_r;
}

void Delay(u16 ms) {
  uTPCompat::SleepMs(ms);
}

void Sound(u16 hz) {
  uPcSpk::SpkSound(hz);
}

void NoSound() {
  uPcSpk::SpkNoSound();
}

i32 Timer() {
  i32 Timer_r;
  Timer_r = uTPCompat::RunTicks();
  return Timer_r;
}

void init_() {
}

void fini_() {
}
void reset_() {
}
}}
