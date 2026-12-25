// Part of GodPlanets. First version translated from vpa64/src/unit/auxf.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#pragma once
#include "rt.h"
namespace GodPlanet {
namespace uAuxF {
constexpr Bool Yes = true;
constexpr Bool No = false;
constexpr Bool On = true;
constexpr Bool Off = false;
using int_ = i16;
using long_ = i32;
using CharArr = rt::Arr<Char,1,32767>;
using ByteArr = rt::Arr<u8,1,32767>;
using IntArr = rt::Arr<i16,1,32767>;
using LongArr = rt::Arr<i32,1,16383>;
i16 IIF(Bool b, i16 a1, i16 a2);
i32 IIFL(Bool b, i32 a1, i32 a2);
Bool Within(i16 a, i16 a1, i16 a2);
i16 Sign(i16 a);
i16 Min(i16 a, i16 b);
i16 Max(i16 a, i16 b);
i32 MinL(i32 a, i32 b);
i32 MaxL(i32 a, i32 b);
Bool Diff(void* arg1, void* arg2, u16 count);
void Delay(u16 ms);
void Sound(u16 hz);
void NoSound();
i32 Timer();
void init_(); void fini_(); void reset_();
}}
