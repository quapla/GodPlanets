// Part of GodPlanets. First version translated from vpa64/src/vpa/utilfmt.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// UTILx.DAT format definition. This file is shared between VPA and PCC.
#pragma once
#include "rt.h"
#include "VPAData.h"
namespace GodPlanet {
namespace uUtilFmt {
struct TTarget;
struct Util0Minefield;
struct Util1Explosion;
struct Util2MineHit;
struct Util3DarkSense;
struct Util4SuperSpy;
struct Util5Explore;
struct Util6Sensor;
struct Util7Battle;
struct Util8Meteor;
struct Util11Base;
struct Util12Planet;
struct Util13Control;
struct Util14Wormhole;
struct Util15WormTravel;
struct Util16Recycle;
struct Util17IonStorm;
struct Util18LnD;
struct Util19Surrender;
struct Util20ShipBuilt;
struct Util21ShipTrade;
struct Util23Bioscan;
struct Util24Glory;
struct Util25GloryDamage;
struct Util26Boarding;
struct Util28GroundCombat;
struct Util29MinesExplode;
struct Util31MineScoop;
struct Util32Pillage;
struct Util33GO;
struct Util35CloakFail;
struct Util36Loki;
struct Util38PAL;
struct Util39QueueEntry;
struct Util40WebDrain;
struct Util41RGA;
struct Util42GODestruction;
struct Util43MinefieldStatus;
struct Util44Failure;
struct Util49ShipScore;
struct Util51PlayerScore;
struct Util53OneMinefieldExploding;
struct Util55Production;
struct Util56Repair;
struct Util57SpecialDef;
constexpr int uscore_Experience = 1;
constexpr int pscore_GameScore = 1;
constexpr int pscore_BuildPoints = 2;
constexpr int pscore_MinesAllowed = 3;
constexpr int pscore_MinesLaid = 4;
using TFCode = rt::Arr<Char,1,3>;
using TTimestamp = uVPAData::TimeStamp;
#pragma pack(push,1)
struct TTarget {
  i16 id;
  uVPAData::STRec t;
};
#pragma pack(pop)
static_assert(sizeof(TTarget)==34);
#pragma pack(push,1)
struct Util0Minefield {
  i16 id;
  i16 x, y;
  i16 owner;
  i32 units;
  i16 web;
  i16 fcplanet;
  i16 action;
};
#pragma pack(pop)
static_assert(sizeof(Util0Minefield)==18);
#pragma pack(push,1)
struct Util1Explosion {
  i16 x, y;
  i16 sid;
};
#pragma pack(pop)
static_assert(sizeof(Util1Explosion)==6);
#pragma pack(push,1)
struct Util2MineHit {
  i16 sid;
  i16 x, y;
  i16 damage;
};
#pragma pack(pop)
static_assert(sizeof(Util2MineHit)==8);
#pragma pack(push,1)
struct Util3DarkSense {
  i16 pid;
  i16 owner;
  i32 n, t, d, m;
  i32 mc;
  i16 base;
};
#pragma pack(pop)
static_assert(sizeof(Util3DarkSense)==26);
#pragma pack(push,1)
struct Util4SuperSpy {
  i16 pid;
  i16 mines, factories, defense;
  uUtilFmt::TFCode fc;
  i32 n, t, d, m;
  i32 mc;
  i32 supplies;
};
#pragma pack(pop)
static_assert(sizeof(Util4SuperSpy)==35);
#pragma pack(push,1)
struct Util5Explore {
  i16 pid;
  i16 temp;
  i16 owner;
  i32 colonists;
  i16 base;
};
#pragma pack(pop)
static_assert(sizeof(Util5Explore)==12);
#pragma pack(push,1)
struct Util6Sensor {
  i16 pid;
  i16 owner;
  i16 activity;
};
#pragma pack(pop)
static_assert(sizeof(Util6Sensor)==6);
#pragma pack(push,1)
struct Util7Battle {
  i16 sid1, sid2;
  i16 isplanet2;
  i16 owner1, owner2;
  i16 damage1, damage2;
  i16 torps1, torps2;
  i16 ftr1, ftr2;
  i16 outcome1, outcome2;
  i16 locx, locy;
  i16 seed;
};
#pragma pack(pop)
static_assert(sizeof(Util7Battle)==32);
#pragma pack(push,1)
struct Util8Meteor {
  i16 pid;
  i32 n, t, d, m;
};
#pragma pack(pop)
static_assert(sizeof(Util8Meteor)==18);
using Util9Meteor = uUtilFmt::Util8Meteor;
using Util10Target = uUtilFmt::TTarget;
#pragma pack(push,1)
struct Util11Base {
  i16 bid;
  i16 owner;
};
#pragma pack(pop)
static_assert(sizeof(Util11Base)==4);
#pragma pack(push,1)
struct Util12Planet {
  i16 pid;
  i16 owner;
  i16 temp;
  i16 ntype;
  i16 ngov;
  i32 natives;
  i32 n, t, d, m;
  i32 colonists;
  i32 sup, mc;
};
#pragma pack(pop)
static_assert(sizeof(Util12Planet)==42);
#pragma pack(push,1)
struct Util13Control {
  uVPAData::TimeStamp timestamp;
  i16 turn;
  i16 player;
  u8 major, minor;
  rt::Arr<i32,1,8> digest;
  rt::Arr<Char,1,32> game;
  Char release;
};
#pragma pack(pop)
static_assert(sizeof(Util13Control)==89);
#pragma pack(push,1)
struct Util14Wormhole {
  i16 x, y;
  i16 mass;
  i16 stable;
  i16 id;
};
#pragma pack(pop)
static_assert(sizeof(Util14Wormhole)==10);
#pragma pack(push,1)
struct Util15WormTravel {
  i16 sid;
  i16 x, y;
  i16 newdamage;
  i16 totaldamage;
  i16 wormid;
};
#pragma pack(pop)
static_assert(sizeof(Util15WormTravel)==12);
#pragma pack(push,1)
struct Util16Recycle {
  i16 sid, bid;
};
#pragma pack(pop)
static_assert(sizeof(Util16Recycle)==4);
#pragma pack(push,1)
struct Util17IonStorm {
  i16 stormid;
  i16 x, y;
  i16 volt;
  i16 head;
  i16 speed;
  i16 radius;
  i16 class_;
  i16 grow;
};
#pragma pack(pop)
static_assert(sizeof(Util17IonStorm)==18);
#pragma pack(push,1)
struct Util18LnD {
  i16 sid, pid;
};
#pragma pack(pop)
static_assert(sizeof(Util18LnD)==4);
#pragma pack(push,1)
struct Util19Surrender {
  i16 sid, oso, bid;
  i16 baseowner;
};
#pragma pack(pop)
static_assert(sizeof(Util19Surrender)==8);
#pragma pack(push,1)
struct Util20ShipBuilt {
  i16 sid, bid;
  i16 cloned;
};
#pragma pack(pop)
static_assert(sizeof(Util20ShipBuilt)==6);
#pragma pack(push,1)
struct Util21ShipTrade {
  i16 sid;
  i16 oldown, newown;
};
#pragma pack(pop)
static_assert(sizeof(Util21ShipTrade)==6);
using Util22Alliance = rt::Arr<u8,1,44>;
#pragma pack(push,1)
struct Util23Bioscan {
  i16 pid;
  i16 ntype;
  i32 npop;
  i16 temp;
};
#pragma pack(pop)
static_assert(sizeof(Util23Bioscan)==10);
#pragma pack(push,1)
struct Util24Glory {
  i16 sid, x, y;
};
#pragma pack(pop)
static_assert(sizeof(Util24Glory)==6);
#pragma pack(push,1)
struct Util25GloryDamage {
  i16 sid, x, y;
  i16 damage, owner;
};
#pragma pack(pop)
static_assert(sizeof(Util25GloryDamage)==10);
#pragma pack(push,1)
struct Util26Boarding {
  i16 sid;
  i16 oldown, newown;
  i16 boarderid;
};
#pragma pack(pop)
static_assert(sizeof(Util26Boarding)==8);
#pragma pack(push,1)
struct Util28GroundCombat {
  i16 pid;
  i16 owner;
  i16 attacker;
  i16 outcome;
};
#pragma pack(pop)
static_assert(sizeof(Util28GroundCombat)==8);
#pragma pack(push,1)
struct Util29MinesExplode {
  i16 x1, y1, mid1;
  i16 x2, y2, mid2;
  i32 units;
};
#pragma pack(pop)
static_assert(sizeof(Util29MinesExplode)==16);
#pragma pack(push,1)
struct Util31MineScoop {
  i16 sid, mid;
  i16 torps;
  i32 units;
  i32 origunits;
};
#pragma pack(pop)
static_assert(sizeof(Util31MineScoop)==14);
#pragma pack(push,1)
struct Util32Pillage {
  i16 pid;
  i32 colonists;
  i32 natives;
};
#pragma pack(pop)
static_assert(sizeof(Util32Pillage)==10);
#pragma pack(push,1)
struct Util33GO {
  i16 oid, x, y;
  i16 color;
  i16 radius;
  i16 speed;
  i16 head;
  rt::Arr<Char,1,20> name, info1, info2;
  i16 utilcode;
};
#pragma pack(pop)
static_assert(sizeof(Util33GO)==76);
#pragma pack(push,1)
struct Util35CloakFail {
  i16 sid;
  i16 reason;
};
#pragma pack(pop)
static_assert(sizeof(Util35CloakFail)==4);
#pragma pack(push,1)
struct Util36Loki {
  i16 sid;
  i16 x, y, owner;
};
#pragma pack(pop)
static_assert(sizeof(Util36Loki)==8);
#pragma pack(push,1)
struct Util38PAL {
  i32 old, decay, new_, total;
};
#pragma pack(pop)
static_assert(sizeof(Util38PAL)==16);
using PUtil39QueueEntry = uUtilFmt::Util39QueueEntry*;
#pragma pack(push,1)
struct Util39QueueEntry {
  i16 bid;
  i16 hull;
  i16 qpos;
  i32 prio;
};
#pragma pack(pop)
static_assert(sizeof(Util39QueueEntry)==10);
#pragma pack(push,1)
struct Util40WebDrain {
  i16 sid;
};
#pragma pack(pop)
static_assert(sizeof(Util40WebDrain)==2);
#pragma pack(push,1)
struct Util41RGA {
  i16 pid;
  i16 native_flag;
};
#pragma pack(pop)
static_assert(sizeof(Util41RGA)==4);
#pragma pack(push,1)
struct Util42GODestruction {
  i16 oid;
  i16 typecode;
};
#pragma pack(pop)
static_assert(sizeof(Util42GODestruction)==4);
#pragma pack(push,1)
struct Util43MinefieldStatus {
  rt::Arr<i16,1,11> limits, counts;
};
#pragma pack(pop)
static_assert(sizeof(Util43MinefieldStatus)==44);
#pragma pack(push,1)
struct Util44Failure {
  i16 action;
  i16 sid, pid;
  i16 cause;
};
#pragma pack(pop)
static_assert(sizeof(Util44Failure)==8);
using Util45PlanetTrade = uUtilFmt::Util21ShipTrade;
using Util46Minefield = uUtilFmt::Util0Minefield;
#pragma pack(push,1)
struct Util49ShipScore {
  rt::Arr<Char,1,50> name;
  i16 id;
  i16 limit;
};
#pragma pack(pop)
static_assert(sizeof(Util49ShipScore)==54);
using Util50PlanetScore = uUtilFmt::Util49ShipScore;
#pragma pack(push,1)
struct Util51PlayerScore {
  rt::Arr<Char,1,50> name;
  i16 id;
  i16 turnlimit;
  i32 scorelimit;
  rt::Arr<i32,1,11> scores;
};
#pragma pack(pop)
static_assert(sizeof(Util51PlayerScore)==102);
#pragma pack(push,1)
struct Util53OneMinefieldExploding {
  i16 x, y;
  i16 id;
  i32 units;
};
#pragma pack(pop)
static_assert(sizeof(Util53OneMinefieldExploding)==10);
#pragma pack(push,1)
struct Util55Production {
  i16 sid;
  i16 what;
  i16 how;
  i16 amount;
};
#pragma pack(pop)
static_assert(sizeof(Util55Production)==8);
#pragma pack(push,1)
struct Util56Repair {
  i16 sid;
  i16 reason;
  i16 repairer_id;
  i16 damage;
  i16 crew;
};
#pragma pack(pop)
static_assert(sizeof(Util56Repair)==10);
#pragma pack(push,1)
struct Util57SpecialDef {
  i16 id;
  i16 func;
  i16 levelmask;
};
#pragma pack(pop)
static_assert(sizeof(Util57SpecialDef)==6);
void init_(); void fini_(); void reset_();
}}
