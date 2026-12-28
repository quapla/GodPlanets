// Part of GodPlanets. First version translated from vpa64/src/vpa/manager.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#pragma once
#include "rt.h"
#include "TPCompat.h"
#include "AuxF.h"
#include "VPAData.h"
namespace GodPlanet {
namespace uManager {
void ManagerPages();
void MgrTurnStart();
Bool MgrOn();
Bool MgrKept(i16 pid);
void MgrEdit(i16 pid);
rt::PStr<255> MgrWay(i16 pid, Bool& own);
rt::PStr<255> MgrWants(i16 pid);
void MgrDrawLayer();
void MgrAuto();
rt::PStr<255> MgrWord(i16 pid);
#pragma pack(push,1)
struct C_ {
  Bool MgrFresh = uAuxF::No;
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
