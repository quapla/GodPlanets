// Part of GodPlanets. First version translated from vpa64/src/vpa/building.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// *******************************************************************
// * Building.PAS - Main Part Base Building
// *
// * $Id: building.pas,v 1.50 2016/07/16 07:55:40 sfplanets Exp $
// *
// *******************************************************************
#pragma once
#include "rt.h"
#include "TPCompat.h"
#include "AuxF.h"
#include "VPAData.h"
namespace GodPlanet {
namespace uBuilding {
constexpr int trNone = 0;
constexpr int trHold = 1;
constexpr int trAssume = 2;
constexpr int trFree = 3;
constexpr int trWarp = 4;
constexpr int trStrong = 5;
constexpr int trEngine = 6;
constexpr int trFuel = 7;
constexpr int trLost = 8;
constexpr int trSelf = 9;
constexpr int trHere = 10;
constexpr int trHull = 11;
constexpr int trHyp = 12;
constexpr int trCloak = 13;
constexpr int trLoop = 14;
using shipTable = rt::Arr<uVPAData::SRec*,1,2047>;
using stptr = uBuilding::shipTable*;
using GoodShipsTable = rt::Arr<Bool,1,2047>;
using GoodShipsPtr = uBuilding::GoodShipsTable*;
using TowedByTable = rt::Arr<i16,1,2047>;
using TowedByPtr = uBuilding::TowedByTable*;
using MineTable = rt::Arr<uVPAData::MRec*,1,2047>;
using mine2ptr = uBuilding::MineTable*;
void BaseBuild();
inline bool SimClone = false;         // 1.0.18: the simulated turn is the first one
void PretendBuild();
void PretendHost();
void PretendBase();
void PretendHostAnywhere(Bool showF_, i16 ShpNum);
void ShowShips(i16 turn__, i16 ly_, Bool showF_, uBuilding::shipTable* TempShipsPtr);
void ShowForecast();
Bool PlanetNext(uVPAData::PRec& out, uVPAData::BRec* base = nullptr);
inline i16 NextPct = 0;       // tax value of the natives after the last forecast of a planet
extern Bool NextOwnCargo;   // the forecast leaves the cargo of ships in the ships
void ShowPlanetNextTurn();
void ShowShipsNextTurn();
Bool ShipNext(i16 id, uVPAData::SRec& out, const char*& what);
i16 MineSim(i16 ship, uBuilding::shipTable* TempShipsPtr);
i16 ShowMinesim(i16 ship);
void RunHost(u16 number, uBuilding::shipTable* TempShipsPtr);
Bool ShipDataKnown(uVPAData::SRec* h);
Bool TowAssumed(uVPAData::SRec* h, uVPAData::SRec* e);
#pragma pack(push,1)
struct V_ {
  rt::Arr<i16,1,2047> SimInt;
  rt::Arr<Bool,1,2047> SimAim;
  Bool SimRun;
  rt::Arr<u8,1,2047> TowRes;
  rt::Arr<i16,1,2047> TowTgt;
  rt::Arr<u8,1,2047> TowStop;
  rt::Arr<i16,1,2047> SimWx;
  rt::Arr<i16,1,2047> SimWy;
};
#pragma pack(pop)
extern V_ v;
#pragma pack(push,1)
struct C_ {
  rt::Arr<i16,1,2> MyMineSim = {{-2, 0}};
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
