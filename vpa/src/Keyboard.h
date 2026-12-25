// Part of GodPlanets. First version translated from compatibility/pascal/keyboard.pas (VPA64 4.1.85); this file is the source now.
// GodPlanet: adapted copy; the operating system / PTC calls go to unit GPHost.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#pragma once
#include "rt.h"
namespace GodPlanet {
namespace uKeyboard {
constexpr int KbdShft = 3;
constexpr int KbdCtrl = 4;
constexpr int KbdAlt = 8;
Bool FastKeyPressed();
Bool KeyPressed();
u16 ReadKey();
u16 PreviewKey();
u8 KbdFlags();
void StuffKey(u16 k);
void init_(); void fini_(); void reset_();
}}
