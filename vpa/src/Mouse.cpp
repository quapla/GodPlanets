// Part of GodPlanets. First version translated from compatibility/pascal/mouse.pas (VPA64 4.1.85); this file is the source now.
// GodPlanet: adapted copy; the operating system / PTC calls go to unit GPHost.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include "Mouse.h"
#include "gp_screen.h"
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
namespace uMouse {
V_ v;
C_ c;
struct ProgHist_e;
using TProcAnon = void (*)();
using TProc = uMouse::TProcAnon;
struct ProgHist_e {
  i32 x, y;
  u64 t;
};
static_assert(sizeof(ProgHist_e)==16);
Bool InGraphMode();
void Dispatch(u16 ev, i32 x, i32 y, u16 buttons);
Bool IsProgMove(i32 x, i32 y);
void FlushMouse();
#pragma pack(push,1)
struct PV {
  rt::Arr<void*,0,6> HandlerTable;
  Bool HandlerBusy;
  i32 RX1;
  i32 RY1;
  i32 RX2;
  i32 RY2;
  u16 LastButtons;
  i32 ProgX;
  i32 ProgY;
  rt::Arr<uMouse::ProgHist_e,0,15> ProgHist;
  i32 ProgNext;
  u64 WheelLast = 0;
  i32 ScrLockDepth = 0;
};
#pragma pack(pop)
static PV pv;

// 4.1.54
Bool InGraphMode() {
  Bool InGraphMode_r;
  InGraphMode_r = uGPHost::HostGraph();
  return InGraphMode_r;
}

void Dispatch(u16 ev, i32 x, i32 y, u16 buttons) {
  i16 i;
  if (rt::abs64((i64)x - uMouse::pv.ProgX) > 2 || rt::abs64((i64)y - uMouse::pv.ProgY) > 2) {
    uMouse::c.MouseProgPos = false;
  }
  if (uMouse::c.MouseDisabled) {
    // DOS version: a left click acts as Enter while the mouse is disabled
    if (ev == uMouse::EvLtPress) {
      uKeyboard::StuffKey(13);
    }
    return;
  }
  if (!uMouse::c.MouseHandlerInstalled || uMouse::pv.HandlerBusy) {
    return;
  }
  uMouse::pv.HandlerBusy = true;
  uMouse::c.MouseRawX = x;
  uMouse::c.MouseRawY = y;
  // 4.1.5: where the pointer really is
  if (x < uMouse::pv.RX1) {
    x = uMouse::pv.RX1;
  }
  if (x > scr::SRX) {
    x = scr::SRX;
  }
  if (y < uMouse::pv.RY1) {
    y = uMouse::pv.RY1;
  }
  if (y > uMouse::pv.RY2) {
    y = uMouse::pv.RY2;
  }
  uMouse::v.MouseEvent = ev;
  uMouse::v.MouseX = x;
  uMouse::v.MouseY = y;
  uMouse::v.MouseButtons = buttons;
  i = 0;
  while (i < 6 && (ev & rt::shls(1, i)) == 0) {
    ++i;
  }
  if (uMouse::pv.HandlerTable[i] != nullptr) {
    ((uMouse::TProcAnon)uMouse::pv.HandlerTable[i])();
  }
  uMouse::pv.HandlerBusy = false;
}

// 4.0a15: is this "movement" only the echo of a position the program set
// itself during the last half second?
Bool IsProgMove(i32 x, i32 y) {
  i32 i;
  u64 now;
  Bool IsProgMove_r;
  IsProgMove_r = false;
  now = uSysUtils::GetTickCount64();
  for (rt::Up f1(i, 0, 15); f1.go; f1.next()) {
    if (uMouse::pv.ProgHist[i].t != 0 && (i64)now - uMouse::pv.ProgHist[i].t < 500 && rt::abs64((i64)x - uMouse::pv.ProgHist[i].x) <= 2 && rt::abs64((i64)y - uMouse::pv.ProgHist[i].y) <= 2) {
      IsProgMove_r = true;
      return IsProgMove_r;
    }
  }
  return IsProgMove_r;
}

void PollMouse() {
  u16 b;
  u16 chg;
  i32 x;
  i32 y;
  i32 hb;
  i32 wh;
  Bool more;
  if (!uMouse::InGraphMode()) {
    return;
  }
  do {
    more = uGPHost::HostMouse(x, y, hb, wh);
    if (more) {
      b = hb;
      if (wh != 0) {
        if (uMouse::c.WheelZoom && uSysUtils::GetTickCount64() - uMouse::pv.WheelLast >= (u64)uMouse::c.WheelPause) {
          uMouse::pv.WheelLast = uSysUtils::GetTickCount64();
          if (wh > 0) {
            uKeyboard::StuffKey(64256);
          } else {
            uKeyboard::StuffKey(64512);
          }
        }
        continue;
      }
      chg = b ^ uMouse::pv.LastButtons;
      uMouse::pv.LastButtons = b;
      if (uMouse::c.ClickKeys && (chg & uMouse::LeftButton) != 0 && (b & uMouse::LeftButton) != 0) {
        // 4.1.63
        uMouse::c.MouseRawX = x;
        uMouse::c.MouseRawY = y;
        if (x < uMouse::pv.RX1) {
          x = uMouse::pv.RX1;
        }
        if (x > scr::SRX) {
          x = scr::SRX;
        }
        if (y < uMouse::pv.RY1) {
          y = uMouse::pv.RY1;
        }
        if (y > uMouse::pv.RY2) {
          y = uMouse::pv.RY2;
        }
        uMouse::v.MouseX = x;
        uMouse::v.MouseY = y;
        uKeyboard::StuffKey(64768);
        continue;
      }
      if (chg == 0) {
        if (!uMouse::IsProgMove(x, y)) {
          uMouse::Dispatch(uMouse::EvMouseMove, x, y, b);
        }
      } else {
        if ((chg & uMouse::LeftButton) != 0) {
          if ((b & uMouse::LeftButton) != 0) {
            uMouse::Dispatch(uMouse::EvLtPress, x, y, b);
          } else {
            uMouse::Dispatch(uMouse::EvLtRelease, x, y, b);
          }
        }
        if ((chg & uMouse::RightButton) != 0) {
          if ((b & uMouse::RightButton) != 0) {
            uMouse::Dispatch(uMouse::EvRtPress, x, y, b);
          } else {
            uMouse::Dispatch(uMouse::EvRtRelease, x, y, b);
          }
        }
        if ((chg & uMouse::CenterButton) != 0) {
          if ((b & uMouse::CenterButton) != 0) {
            uMouse::Dispatch(uMouse::EvCtPress, x, y, b);
          } else {
            uMouse::Dispatch(uMouse::EvCtRelease, x, y, b);
          }
        }
      }
    }
  } while (!!more);
}

void LockScreen() {
  if (!uMouse::InGraphMode()) {
    return;
  }
  uGPHost::HostLock(1);
  ++uMouse::pv.ScrLockDepth;
}

void UnlockScreen() {
  if (uMouse::pv.ScrLockDepth <= 0) {
    return;
  }
  --uMouse::pv.ScrLockDepth;
  uGPHost::HostLock(-1);
}

i32 SuspendScreenLock() {
  i32 SuspendScreenLock_r;
  SuspendScreenLock_r = uMouse::pv.ScrLockDepth;
  while (uMouse::pv.ScrLockDepth > 0) {
    uMouse::UnlockScreen();
  }
  return SuspendScreenLock_r;
}

void ResumeScreenLock(i32 n) {
  while (n > 0) {
    uMouse::LockScreen();
    --n;
  }
}

// 4.0a10: throw away the mouse events that are still waiting (only the button
// state is kept up to date)
void FlushMouse() {
  i32 x;
  i32 y;
  i32 hb;
  i32 wh;
  if (!uMouse::InGraphMode()) {
    return;
  }
  while (uGPHost::HostMouse(x, y, hb, wh)) {
    if (wh == 0) {
      uMouse::pv.LastButtons = hb;
    }
  }
}

void EnableMouse() {
  if (!uMouse::c.MousePresent || uMouse::c.MouseHandlerInstalled) {
    return;
  }
  uMouse::c.MouseHandlerInstalled = true;
  uMouse::c.MouseDisabled = false;
  uMouse::v.MouseX = 160;
  uMouse::v.MouseY = 100;
  uMouse::v.MouseButtons = 0;
}

void DisableMouse() {
  uMouse::c.MouseHandlerInstalled = false;
}

// The window uses the normal Windows pointer, which is always visible.
void ShowMouse() {
}

void HideMouse() {
}

void SuspendMouse() {
}

void ResumeMouse() {
}

void HookMouseEvent(u8 event, void* handler) {
  i16 i;
  if (event == 0) {
    return;
  }
  i = 0;
  while (i < 6 && (event & rt::shls(1, i)) == 0) {
    ++i;
  }
  uMouse::pv.HandlerTable[i] = handler;
}

void UnHookMouseEvent(u8 event) {
  uMouse::HookMouseEvent(event, nullptr);
}

void SetPointerShape(uMouse::PointerShape& shape, u16 hx, u16 hy) {
}

void SetMouseSensitivity(u8 mx, u8 my, u8 mt) {
}

void SetMouseRange(u16 x1, u16 y1, u16 x2, u16 y2) {
  uMouse::pv.RX1 = x1;
  uMouse::pv.RY1 = y1;
  ;   // the range is always the width of the screen
  uMouse::pv.RY2 = y2;
}

void MoveMouse(u16 x, u16 y) {
  i32 n;
  uMouse::v.MouseX = x;
  uMouse::v.MouseY = y;
  uMouse::pv.ProgHist[uMouse::pv.ProgNext].x = x;
  uMouse::pv.ProgHist[uMouse::pv.ProgNext].y = y;
  uMouse::pv.ProgHist[uMouse::pv.ProgNext].t = uSysUtils::GetTickCount64();
  uMouse::pv.ProgNext = (i64)uMouse::pv.ProgNext + 1 & 15;
  n = uMouse::SuspendScreenLock();
  // 4.0a14: the window thread must be free to move the pointer
  uMouse::FlushMouse();
  // 4.0a10: older movements must not count as the user's
  uMouse::pv.ProgX = x;
  uMouse::pv.ProgY = y;
  uMouse::c.MouseProgPos = true;
  uMouse::c.MouseRawX = x;
  uMouse::c.MouseRawY = y;
  if (uMouse::InGraphMode()) {
    uGPHost::HostWarp(x, y);
  }
  uMouse::ResumeScreenLock(n);
}

void AllocateStatusBuffer() {
  uMouse::v.StatusBufferSize = 0;
}

void SaveMouseStatus() {
}

void RestoreMouseStatus() {
}

void init_() {
  rt::fill(&uMouse::pv.HandlerTable, 56, (int)0);
  uMouse::pv.HandlerBusy = false;
  uMouse::pv.LastButtons = 0;
  uMouse::pv.RX1 = 0;
  uMouse::pv.RY1 = 0;
  uMouse::pv.RY2 = 479;
  uMouse::pv.ProgX = -100;
  uMouse::pv.ProgY = -100;
  rt::fill(&uMouse::pv.ProgHist, 256, (int)0);
  uMouse::pv.ProgNext = 0;
  uMouse::v.MouseX = 0;
  uMouse::v.MouseY = 0;
  uMouse::v.MouseButtons = 0;
  uMouse::v.MouseEvent = 0;
  uMouse::v.StatusBufferSize = 0;
}

void fini_() {
}
void reset_() {
  rt::reinit(v);
  rt::reinit(c);
  rt::reinit(pv);
}
}}
