// Part of GodPlanets. First version translated from vpa64/src/vpa/vcs.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#pragma once
#include "rt.h"
namespace GodPlanet {
namespace uVCS {
void InitVCR();
void CombatSimulation();
i16 SimLossPct(void* a, void* b, void* pl, void* bs, i16 n);
void init_(); void fini_(); void reset_();
}}
