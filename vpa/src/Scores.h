// Part of GodPlanets. First version translated from vpa64/src/vpa/scores.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#pragma once
#include "rt.h"
#include "TPCompat.h"
#include "VPAData.h"
#include "AuxF.h"
namespace GodPlanet {
namespace uScores {
struct Scor;
using Score2 = rt::Arr<rt::Arr<i16,1,2>,1,11>;
#pragma pack(push,1)
struct Scor {
  uVPAData::ScoreList sc;
  uScores::Score2 sl;
  uVPAData::PBPList pbp;
};
#pragma pack(pop)
static_assert(sizeof(Scor)==154);
void ArrangeScores(uScores::Scor& sc);
void ReArrangeScores(uScores::Scor& sc, uScores::Scor& sc0);
void WriteScores();
void NuDiplomacy();
void NuTable();
void NuAdvList(i16 r0);
void ScoreScreens(u16 k);
void init_(); void fini_(); void reset_();
}}
