// Part of GodPlanets. First version translated from vpa64/src/vpa/vpa4.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// *******************************************************************
// * VPA4.PAS - Main Part - Misc
// *
// * $Id: vpa4.pas,v 1.27 2016/06/25 05:20:07 sfplanets Exp $
// *
// *
// *******************************************************************
#pragma once
#include "rt.h"
#include "TPCompat.h"
#include "ptcgraph.h"
#include "VPAData.h"
#include "AuxF.h"
#include "Building.h"
namespace GodPlanet {
namespace uVPA4 {
void SetTaxes(Bool nat, i16& tax);
void WriteMiningRate();
void WriteMineral(i16 M, i16 y, i32 N, i32 Nc, i16 Nm);
void WriteActivity(uVPAData::EPln& ep);
void WriteTaxes(i16 tax, i16 y);
void WriteNext(i16 id);
void WriteShipNext(i16 id);
void WriteBaseNext();
Bool WritePlanetCargoNext(i16 pn);
void NextTag(const rt::PStr<255>& s, u8 c_);
void WriteMcSup();
void WriteIncome(i16 id);
Bool MouseGetTarget(u8 lcolor, u8 lstyle, Bool ctrl);
u16 NearestObject(i16& mx, i16& my);
void Ini_Init_CMistakes();
void MyMax();
void Ini_Init_Addon();
void Ini_Init_Help();
void PlanetInfo();
void BaseInfo();
void LastBuilt(u16& id);
void BaseStorage();
void MyCalc();
void SimGroundAttack(u8 Input);
void SimOwnGroundAttack();
i32 DoChooseNumber(i32 x, i32 y, i32 len, i32 arrow, Bool yes_no, i32 min_, i32 max_, i32 initnumber);
void GetTeleport(i16 PlanN);
i16 GetTeleportDataTX(i16 pl, u8& mineral, i16& data);
i16 GetTeleportDataRX(i16 pl, u8& mineral, i16& data);
void ShowTeleport();
void ShowRules();
void Orbiter();
void init_(); void fini_(); void reset_();
}}
