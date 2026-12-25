// Part of GodPlanets. First version translated from compatibility/pascal/keyboard.pas (VPA64 4.1.85); this file is the source now.
// GodPlanet: adapted copy; the operating system / PTC calls go to unit GPHost.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include "Keyboard.h"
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
namespace uKeyboard {
constexpr int BufSize = 64;
void Pump();
#pragma pack(push,1)
struct PV {
  u64 LastRefresh = 0;
  rt::Arr<u16,0,63> Buf;
  i32 Head;
  i32 Tail;
};
#pragma pack(pop)
static PV pv;

void StuffKey(u16 k) {
  i32 n;
  n = ((i64)uKeyboard::pv.Tail + 1) % uKeyboard::BufSize;
  if (n == uKeyboard::pv.Head) {
    return;
  }
  // buffer full: drop, like the BIOS does
  uKeyboard::pv.Buf[uKeyboard::pv.Tail] = k;
  uKeyboard::pv.Tail = n;
}

void Pump() {
  i32 c_;
  c_ = uGPHost::HostKey();
  while (c_ >= 0) {
    uKeyboard::StuffKey((u16)c_);
    c_ = uGPHost::HostKey();
  }
  uMouse::PollMouse();
}

Bool FastKeyPressed() {
  Bool FastKeyPressed_r;
  uKeyboard::Pump();
  FastKeyPressed_r = uKeyboard::pv.Head != uKeyboard::pv.Tail;
  return FastKeyPressed_r;
}

Bool KeyPressed() {
  Bool KeyPressed_r;
  uKeyboard::Pump();
  KeyPressed_r = uKeyboard::pv.Head != uKeyboard::pv.Tail;
  if (uKeyboard::pv.Head == uKeyboard::pv.Tail) {
    uSysUtils::Sleep(1);
  }
  return KeyPressed_r;
}

u16 ReadKey() {
  i32 n;
  u16 ReadKey_r;
  uKeyboard::Pump();
  n = 0;
  if (uKeyboard::pv.Head == uKeyboard::pv.Tail) {
    n = uMouse::SuspendScreenLock();
  }
  // 4.0a14: waiting for a key needs the window thread
  while (uKeyboard::pv.Head == uKeyboard::pv.Tail) {
    uSysUtils::Sleep(2);
    uKeyboard::Pump();
  }
  uMouse::ResumeScreenLock(n);
  ReadKey_r = uKeyboard::pv.Buf[uKeyboard::pv.Head];
  uKeyboard::pv.Head = ((i64)uKeyboard::pv.Head + 1) % uKeyboard::BufSize;
  return ReadKey_r;
}

u16 PreviewKey() {
  u16 PreviewKey_r;
  uKeyboard::Pump();
  if (uKeyboard::pv.Head != uKeyboard::pv.Tail) {
    PreviewKey_r = uKeyboard::pv.Buf[uKeyboard::pv.Head];
  } else {
    PreviewKey_r = 0;
  }
  return PreviewKey_r;
}

u8 KbdFlags() {
  u8 f;
  u8 KbdFlags_r;
  uKeyboard::Pump();
  f = 0;
  f = uGPHost::HostMods();
  KbdFlags_r = f;
  return KbdFlags_r;
}

void init_() {
  uKeyboard::pv.Head = 0;
  uKeyboard::pv.Tail = 0;
}

void fini_() {
}
void reset_() {
  rt::reinit(pv);
}
}}
