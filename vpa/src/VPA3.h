// Part of GodPlanets. First version translated from vpa64/src/vpa/vpa3.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// *******************************************************************
// * VPA3.PAS - Main Part Actions
// *
// * $Id: vpa3.pas,v 1.60 2016/06/25 05:20:07 sfplanets Exp $
// *
// *******************************************************************
#pragma once
#include "rt.h"
#include "TPCompat.h"
#include "AuxF.h"
#include "VPAData.h"
namespace GodPlanet {
namespace uVPA3 {
void CalcTaxes();
void FindPlanet();
void FindShip();
void GoTurn();
void DrawUserCircle();
void DrawRange();
void DrawHYPCircles();
void DrawMineCircle();
void DrawMineCircleRadius();
void AdjustMinefieldUnits();
void AdjustMinefieldRadius();
void TimeShift(i16 dt);
void InputHull();
void ForgetShip();
void SetWarp();
void SetFCode(uVPAData::xtype p_s, Bool rnd);
void RandAllPCodes();
void PBPInfo();
void SetName();
Bool ChooseMission(i16& misn, Bool& md1, Bool& md2, uVPAData::SRec* sh, i16 race, Bool no_tow1, Bool no_plan1, i16 x, i16 y, i16 x2, i32 value1, i32 value2);
void SetMission();
Bool ChooseEnemy(i16& en, i16 x, i16 y, i16 x2);
void SetEnemy();
Bool UnloadShip(i16 id);
void UnloadAllShips();
void LoadForBuild();
void BuildStructures(uVPAData::MFDtype mfd);
void SellSupp();
void BuildBase();
void CancelBase();
void IncreaseBaseDefense();
void SetBaseOrder();
void BuyShipTF();
void BuyBaseTF();
void TransferCargo(uVPAData::xtype t);
void UpgradeBaseTech();
void FixOrRecycleShip(i16 bn, i16 op, i16 n);
void FixOrRecycle(u8 op);
Bool BuildClone();
void NextPlanet(i16 dn);
void NextBase(i16 dn);
void NextShip(i16 dn);
void NextMines(i16 dn);
void NextIon(i16 dn);
void NextWorm(i16 dn);
void NextUFO(i16 dn);
void ChangePassword();
void NextActivePlanet(i16 dn);
void NextActiveBase(i16 dn);
void NextActiveShip(i16 dn);
void SwitchActive(i16 mask);
void ResetShipsInWarp();
void OKShip(i16 mark);
void DrawWarpCircles();
void DrawWarpCirclesSelect();
void PlanetYnfoSelect();
void DrawPlanetYnfos();
i16 GetExpShip(uVPAData::SRec*& sh, i16 sup);
#pragma pack(push,1)
struct C_ {
  Bool DWdrawn = uAuxF::No;
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
