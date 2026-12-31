// Part of GodPlanets. First version translated from vpa64/src/vpa/simul.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#pragma once
#include "rt.h"
#include <string>
#include <vector>
#include "TPCompat.h"
#include "AuxF.h"
#include "VPAData.h"
namespace GodPlanet {
namespace uSimul {
void SimKey(i16 dir);
Bool HavePlan();                                  // orders given in simulated turns are kept
void DropPlan();                                  // forgets them all; a running simulation starts again without them
std::vector<std::string> PlanToday(i16 plan, i16 ship, int width);  // 1.0.52: orders of the last simulation not given yet
Bool PlanTake(i16 plan, i16 ship);
Bool PlanTarget(i16 ship, i16& x, i16& y);
std::vector<std::string> PlanNote(i16 plan, i16 ship, int width);   // what is planned at this planet / for this ship in the shown turn
i16 SimEducators(i16 id);                         // turns of educator ships at the planet in the turns simulated so far
Bool SimStart();
void DrawStartHint();
Bool GameOverScreen();
void SimComparePage(Bool auto_);
void AiCheck(std::string& out);                  // an answer of the AI in the folder: what of it can not be carried out, as text
void AiChanges(std::string& out);                 // the changes since the turn before and the simulation against the real turn, as text
rt::PStr<255> SimTowNote(i16 id, u8& c_);
#pragma pack(push,1)
struct V_ {
  Bool SimWas;
  u8 StartHint;
};
#pragma pack(pop)
extern V_ v;
void init_(); void fini_(); void reset_();
}}
