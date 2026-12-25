// Part of GodPlanets. First version translated from compatibility/pascal/gphost.pas (VPA64 4.1.85); this file is the source now.
#pragma once
#include "rt.h"
namespace GodPlanet {
namespace uGPHost {
i32 HostKey();
Bool HostMouse(i32& x, i32& y, i32& b, i32& wheel);
u8 HostMods();
void HostWarp(i32 x, i32 y);
Bool HostGraph();
void HostPresent();
void HostLock(i32 n);
void HostTone(i32 hz);
void HostSleep(double ms);
i64 HostMs();
void init_(); void fini_(); void reset_();
}}
