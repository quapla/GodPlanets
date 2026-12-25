// Part of GodPlanets. First version translated from vpa64/src/vpa/vpa.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#pragma once
#include "rt.h"
#include "TPCompat.h"
#include "AuxF.h"
#include "Screen.h"
#include "VPA2.h"
#include "VPAInit.h"
#include "VPAExit.h"
#include "Building.h"
#include "Messages.h"
#include "Report.h"
#include "VCS.h"
#include "Simul.h"
#include "Manager.h"
#include "VPAData.h"
#include "Scores.h"
#include "ScrSaver.h"
#include "Details.h"
namespace GodPlanet {
namespace uVPA {
void init_(); void fini_(); void reset_();
}}
