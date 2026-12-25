// Part of GodPlanets. First version translated from vpa64/src/vpa/rst_trn.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#pragma once
#include "rt.h"
#include "TPCompat.h"
#include "AuxF.h"
namespace GodPlanet {
namespace uRST_TRN {
constexpr int ScrambledNameLen = 8;
void CheckPlanetsRegistration();
void MakeTRN();
void UnpackRST(i16 race);
#pragma pack(push,1)
struct C_ {
  Bool DeleteRST = uAuxF::Yes;
  Bool ScrambleShipNames = uAuxF::No;
  rt::Arr<Char,1,8> ScrambledName = rt::tochars<rt::Arr<Char,1,8>>(rt::lit("Serial #"));
  rt::Arr<Char,1,4> ExtraTargetSig = rt::tochars<rt::Arr<Char,1,4>>(rt::lit("1120"));
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
