// Part of GodPlanets. First version translated from compatibility/pascal/fpcreal.pas (VPA64 4.1.85); this file is the source now.
#pragma once
#include "rt.h"
namespace GodPlanet {
namespace ufpcreal {
using ValReal = double;
using ValSInt = i64;
enum treal_type : i32 { rt_s32real, rt_s64real, rt_s80real, rt_sc80real, rt_c64bit, rt_currency, rt_s128real };
void StrReal(i32 len, i32 f, double d, Bool single_, rt::PStr<255>& s);
void init_(); void fini_(); void reset_();
}}
