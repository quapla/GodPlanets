// Part of GodPlanets. First version translated from vpa64/src/vhlp/vhlp.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#pragma once
#include "rt.h"
#include "TPCompat.h"
#include "AuxF.h"
namespace GodPlanet {
namespace uVHLP {
struct VHRec;
struct VDRec;
constexpr int VHDoffs = 5;
#pragma pack(push,1)
struct VHRec {
  Char t;
  u8 c_;
  i16 x, y;
};
#pragma pack(pop)
static_assert(sizeof(VHRec)==6);
#pragma pack(push,1)
struct VDRec {
  i16 id;
  i32 ofs;
  i16 len;
};
#pragma pack(pop)
static_assert(sizeof(VDRec)==8);
void ShowHelp(rt::File& f, i16 pageid);
#pragma pack(push,1)
struct C_ {
  rt::Arr<Char,1,4> VHLPid = rt::tochars<rt::Arr<Char,1,4>>(rt::lit("VHLP"));
  u8 VHLPver = 1;
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
