// Part of GodPlanets. First version translated from vpa64/src/unit/hullhelp.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#pragma once
#include "rt.h"
namespace GodPlanet {
namespace uHullHelp {
rt::PStr<255> HullFnText(const rt::PStr<255>& name);
void init_(); void fini_(); void reset_();
}}
