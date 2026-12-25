// Part of GodPlanets. First version translated from compatibility/pascal/tpcompat.pas (VPA64 4.1.85); this file is the source now.
// GodPlanet: adapted copy; the operating system / PTC calls go to unit GPHost.
// VPA64 - 64-bit rewrite 2026: (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#pragma once
#include "rt.h"
namespace GodPlanet {
namespace uTPCompat {
i32 MaxAvail();
i32 MemAvail();
Bool AnyNonZero(void* buf, i32 count);
u16 RolSum16(void* buf, i32 count);
i32 BiosTicks();
i32 RunTicks();
void SleepMs(i32 ms);
void PreciseDelay(double ms);
i32 MsTimer();
void EarlyLog(const rt::PStr<255>& what);
i16 DosOpen(const rt::PStr<255>& fn, u16 mode, i16& err);
void DosClose(i16 h);
u16 DosRead(i16 h, void* buf, u16 size, i16& err);
u16 DosWrite(i16 h, void* buf, u16 size, i16& err);
i32 DosSeek(i16 h, i32 pos, i16 whence);
u16 DosGetAttr(const rt::PStr<255>& fn, u16& err);
u16 DosErase(const rt::PStr<255>& fn);
u16 DosRename(const rt::PStr<255>& old, const rt::PStr<255>& new_);
rt::PStr<255> V64(const rt::PStr<255>& dir, const rt::PStr<255>& name);
rt::PStr<255> V64Newer(const rt::PStr<255>& dir, const rt::PStr<255>& name);
Bool FileExistsDos(const rt::PStr<255>& fn);
rt::PStr<255> FindShared(const rt::PStr<255>& name);
void WriteSharedPlaces();
#pragma pack(push,1)
struct C_ {
  double StartLogT0 = 0.0;
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
