// Part of GodPlanets. First version translated from vpa64/src/vpa/report.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#pragma once
#include "rt.h"
#include "TPCompat.h"
#include "StrF.h"
namespace GodPlanet {
namespace uReport {
void WriteReport(rt::PStr<79> frmname, rt::PStr<79> rptname);
void init_(); void fini_(); void reset_();
}}
