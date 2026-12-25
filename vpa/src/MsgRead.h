// Part of GodPlanets. First version translated from vpa64/src/vpa/msgread.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// *******************************************************************
// * MSGREAD.PAS - Import Data from Message to VPA
// *
// * $Id: msgread.pas,v 1.40 2016/07/16 07:55:40 sfplanets Exp $
// *
// *******************************************************************
#pragma once
#include "rt.h"
#include "TPCompat.h"
#include "AuxF.h"
namespace GodPlanet {
namespace uMsgRead {
using IntArrPtr = uAuxF::IntArr*;
void ReadMessages(u8 race, Bool lookmsg);
void DecodeObject(void* buf, void* obj, u16 len);
#pragma pack(push,1)
struct C_ {
  uAuxF::IntArr* keepmsg = nullptr;
  uAuxF::IntArr* MCRC = nullptr;
  uAuxF::IntArr* VCRC = nullptr;
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
