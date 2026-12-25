// Part of GodPlanets. First version translated from compatibility/pascal/mouse.pas (VPA64 4.1.85); this file is the source now.
// GodPlanet: adapted copy; the operating system / PTC calls go to unit GPHost.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#pragma once
#include "rt.h"
namespace GodPlanet {
namespace uMouse {
constexpr int EvMouseMove = 1;
constexpr int EvLtPress = 2;
constexpr int EvLtRelease = 4;
constexpr int EvRtPress = 8;
constexpr int EvRtRelease = 16;
constexpr int EvCtPress = 32;
constexpr int EvCtRelease = 64;
constexpr int AllEvents = 127;
constexpr int DisableHandler = 0;
constexpr int LeftButton = 1;
constexpr int RightButton = 2;
constexpr int CenterButton = 4;
using PointerShape = rt::Arr<rt::Arr<u16,1,16>,1,2>;
void EnableMouse();
void DisableMouse();
void ShowMouse();
void HideMouse();
void SuspendMouse();
void ResumeMouse();
void HookMouseEvent(u8 event, void* handler);
void UnHookMouseEvent(u8 event);
void SetPointerShape(uMouse::PointerShape& shape, u16 hx, u16 hy);
void SetMouseSensitivity(u8 mx, u8 my, u8 mt);
void SetMouseRange(u16 x1, u16 y1, u16 x2, u16 y2);
void MoveMouse(u16 x, u16 y);
void AllocateStatusBuffer();
void SaveMouseStatus();
void RestoreMouseStatus();
void PollMouse();
void LockScreen();
void UnlockScreen();
i32 SuspendScreenLock();
void ResumeScreenLock(i32 n);
#pragma pack(push,1)
struct V_ {
  i16 MouseX;
  i16 MouseY;
  u16 MouseButtons;
  u16 MouseEvent;
  u16 StatusBufferSize;
};
#pragma pack(pop)
extern V_ v;
#pragma pack(push,1)
struct C_ {
  Bool MousePresent = true;
  Bool MouseHandlerInstalled = false;
  Bool MouseDisabled = true;
  void* StatusBuffer = nullptr;
  Bool MouseProgPos = false;
  Bool WheelZoom = false;
  i32 WheelPause = 350;
  Bool ClickKeys = false;
  i32 MouseRawX = 0;
  i32 MouseRawY = 0;
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
