// Part of GodPlanets. First version translated from vpa64/src/unit/nugame.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#pragma once
#include "rt.h"
namespace GodPlanet {
namespace uNuGame {
struct TNuRel;
struct TNuStellar;
struct TNuWorm;
constexpr int NuMaxHull = 255;
constexpr int NuStMax = 600;
constexpr int NuMaxPlan = 2047;
constexpr int stStar = 1;
constexpr int stNebula = 2;
constexpr int stBlackHole = 3;
constexpr int stDebris = 4;
constexpr int NuWormMax = 100;
constexpr int NuVcrMax = 600;
struct TNuRel {
  Bool known;
  i32 pid;
  i32 lto;
  i32 lfrom;
  i32 conflict;
  i32 relid;
  i32 lnew;
  rt::PStr<24> name;
};
static_assert(sizeof(TNuRel)==56);
struct TNuStellar {
  u8 kind;
  i32 x, y, r1, r2;
  i32 a, b;
  rt::PStr<20> name;
};
static_assert(sizeof(TNuStellar)==52);
struct TNuWorm {
  i32 id, x, y, tx, ty;
  i32 stab, turn;
  rt::PStr<20> name;
};
static_assert(sizeof(TNuWorm)==52);
i32 NuRadiationPath(i32 x1, i32 y1, i32 x2, i32 y2, double speed);
i32 NuWormEntry(i32 x, i32 y);
Bool NuWormTwoWay(i32 i);
Bool NuNeutronStar(i32 i);
// 1.0.31, planets.nu: in the radiation of a neutron star cluster
Bool NuInNeutrino(i32 x, i32 y);
i32 NuRadiationAt(i32 x, i32 y);
i32 NuRadiationSeg(i32 x1, i32 y1, i32 x2, i32 y2);
i32 NuNebulaIntensity(i32 x, i32 y);
i32 NuNebulaVisibility(i32 intensity);
i32 NuBlackHoleBand(i32 x, i32 y);
Bool NuFieldInNebula(i32 x, i32 y, i32 units);
i32 NuBlackHoleNear(i32 x, i32 y, i32 range);
i32 NuCoreOnCourse(i32 x1, i32 y1, i32 x2, i32 y2);
double NuSegDist(double cx, double cy, double x1, double y1, double x2, double y2);
void NuLoad(const rt::AStr& fn);
rt::AStr NuSet(const rt::AStr& key);
rt::PStr<255> NuShipName(i16 id);
i16 ShipExp(i16 id);                                       // 1.0.32: experience of an own ship, 0 = none or not known
rt::PStr<255> OwnShipName(i16 id);                         // 1.0.32
void SetShipName(i16 id, const rt::PStr<255>& name);   // the whole name of a ship from planets.nu, if it is longer than 20 letters
Bool NuSetOn(const rt::AStr& key);
i32 NuSetInt(const rt::AStr& key);
i32 NuFofInfo(i32 turn, i32 planets, rt::PStr<255>& txt);
rt::AStr NuWinInfo(i32 planets);
void NuRelLoad(const rt::AStr& fn, i32 turn);
void NuRelSave(const rt::AStr& fn, i32 turn);
i32 NuRelUsed(i32 level, i32 exceptRace);
rt::PStr<255> NuRelName(i32 level);
Bool NuIsRaceHull(i32 nuhull);
i32 NuHullOf(i32 place);
Bool NuHullGravitonic(i32 place);
Bool NuHullInterdictor(i32 place);
rt::AStr NuHullSpecial(i32 place);
rt::AStr NuHullText(i32 place);
Bool NuHullElusive(i32 place);
#pragma pack(push,1)
struct V_ {
  rt::Arr<uNuGame::TNuRel,1,12> NuRel;
  Bool NuInfo;
  rt::Arr<Bool,0,255> NuAdv;
  Bool NuAdvKnown;                   // the section [ADVANTAGES] was there
  rt::Arr<i32,1,255> NuHullId;
  i32 NuArtifacts;
  i32 NuWormholes;
  Bool NuHasRel;
  i32 NuWinCond;
  i32 NuVicTurns;
  Bool NuVicMine;
  i32 NuSrvTurn;
  i32 NuWinColor;
  i32 NuMyPP;
  double NuCapacity;                                       // 1.0.49: Home Sector: colonists all own planets can carry
  i32 NuStatus;
  rt::PStr<60> NuWinners;
  Bool NuHasScore;
  rt::Arr<rt::Arr<i32,1,15>,1,12> NuScore;
  rt::Arr<i32,0,5> NuBonus;
  rt::PStr<40> NuGoalName;
  rt::Arr<i32,1,8> NuGoal;
  rt::AStr NuIniName;
  rt::Arr<i32,1,11> NuTorpRange;
  rt::Arr<u8,1,255> NuHullFlags;
  rt::Arr<u8,1,12> NuRaceHullN;
  rt::Arr<rt::Arr<u16,1,255>,1,12> NuRaceHull;
  rt::Arr<rt::PStr<20>,1,30> NuPlName;
  rt::Arr<rt::PStr<40>,1,255> NuHullSpec;
  rt::Arr<rt::PStr<250>,1,255> NuHullTxt;
  Bool NuHasFlags;
  rt::Arr<uNuGame::TNuStellar,1,600> NuSt;
  i32 NuStN;
  rt::Arr<i16,1,2047> NuDebris;
  i32 NuDebrisN;
  Bool NuDebrisAdded;
  Bool NuHasStellar;
  rt::Arr<uNuGame::TNuWorm,1,100> NuWorm;
  i32 NuWormN;
  Bool NuHasWorm;
  Bool NuWormAdded;
  rt::Arr<i8,1,2047> NuBaseType;
  rt::Arr<rt::Arr<i16,0,9>,1,600> NuVcr;
  i32 NuVcrN;
  rt::Arr<rt::Arr<i32,0,1>,1,600> NuVcrHull;
  rt::Arr<rt::PStr<3>,1,500> NuMineFC;
  rt::Arr<i32,1,500> NuMineShip;
  rt::Arr<i16,0,2047> NuNatTax;      // 1.0.20: tax value of the natives in percent, 0 = not known
  rt::Arr<i16,0,2047> NuInfoTurn;    // 1.0.21: turn of what is known of a foreign planet, 0 = not known
  Bool NuEduHull;                    // some hull is an educator
};
#pragma pack(pop)
extern V_ v;
#pragma pack(push,1)
struct C_ {
  Bool NuShowK = true;
  Bool NuShowB = false;
  Bool NuShowJ = false;                                    // 1.0.43: the net of the trade stations
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
