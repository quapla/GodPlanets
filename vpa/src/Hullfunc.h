// Part of GodPlanets. First version translated from vpa64/src/cc/hullfunc.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// ---------------------------------------------------------------------------
// P l a n e t s   C o m m a n d   C e n t e r
// 2005,2006 by Streu
// ---------------------------------------------------------------------------
// Hull Function Management
// ---------------------------------------------------------------------------
// This manages the following information:
// - association of hull functions to hulls
// . whether function is associated to hull or newly-built ships
// . race restrictions
// - ship-specific functions
// - definition of modified functions
// . basic function + level restriction
// . the number under which PHost refers to the function
// Memory usage:
// - Tim's ship list:  10k
// - PList 3:          13.5k
// Of that, 8k is for the "per-ship functions" array and can potentially
// be saved.
// TODO:
// - Tow, PlanetImmunity specials
// - synthesize specials like 'Tow' depending on host config
#pragma once
#include "rt.h"
#include "TPCompat.h"
#include "UtilFmt.h"
namespace GodPlanet {
namespace uHullfunc {
struct THullFunction;
struct THullFuncSelection;
constexpr int SPC_Alchemy = 0;
constexpr int SPC_Refinery = 1;
constexpr int SPC_AdvancedRefinery = 2;
constexpr int SPC_HeatsTo50 = 3;
constexpr int SPC_CoolsTo50 = 4;
constexpr int SPC_HeatsTo100 = 5;
constexpr int SPC_Hyperdrive = 6;
constexpr int SPC_Gravitonic = 7;
constexpr int SPC_ScansAllWormholes = 8;
constexpr int SPC_Gambling = 9;
constexpr int SPC_AntiCloak = 10;
constexpr int SPC_ImperialAssault = 11;
constexpr int SPC_Chunneling = 12;
constexpr int SPC_Ramscoop = 13;
constexpr int SPC_FullBioscan = 14;
constexpr int SPC_AdvancedCloak = 15;
constexpr int SPC_Cloak = 16;
constexpr int SPC_Bioscan = 17;
constexpr int SPC_GloryDeviceLow = 18;
constexpr int SPC_GloryDeviceHigh = 19;
constexpr int SPC_Unclonable = 20;
constexpr int SPC_CloneOnce = 21;
constexpr int SPC_Ungiveable = 22;
constexpr int SPC_GiveOnce = 23;
constexpr int SPC_Level2Tow = 24;
constexpr int SPC_Tow = 25;
constexpr int SPC_ChunnelSelf = 26;
constexpr int SPC_ChunnelOthers = 27;
constexpr int SPC_ChunnelTarget = 28;
constexpr int SPC_PlanetImmunity = 29;
constexpr int SPC_OreCondenser = 30;
constexpr int SPC_Boarding = 31;
constexpr int SPC_AntiCloakImmunity = 32;
constexpr int SPC_Academy = 33;
constexpr int SPC_Repairs = 34;
constexpr int SPC_FullWeaponry = 35;
constexpr int SPC_HardenedEngines = 36;
constexpr int SPC_Commander = 37;
constexpr int SPC_IonShield = 38;
constexpr int SPC_HardenedCloak = 39;
constexpr int SPC_AdvancedAntiCloak = 40;
constexpr int ALL_LEVELS = 2047;
constexpr int ALL_PLAYERS = 4094;
constexpr int FIRST_SYNTH = 100;
constexpr int hf_NoNewShips = 1;
constexpr int hf_NoRacialAbilities = 2;
enum THullFunctionAssignment : u8 { asHull, asNewShips, asShip, asRace };
#pragma pack(push,1)
struct THullFunction {
  i16 BasicFunction;
  i16 LevelMask;
  i16 RaceMask;
  i16 HostId;
  uHullfunc::THullFunctionAssignment AssignedTo;
};
#pragma pack(pop)
static_assert(sizeof(THullFunction)==9);
using PHullFunction = uHullfunc::THullFunction*;
using THullFunctionArray = rt::Arr<uHullfunc::THullFunction,1,1000>;
using PHullFunctionArray = uHullfunc::THullFunctionArray*;
using TProcAnon = Bool (*)(const uHullfunc::THullFunction&, const uHullfunc::THullFunction&, i16);
using TSortFunction = uHullfunc::TProcAnon;
#pragma pack(push,1)
struct THullFuncSelection {
  i16 ship_id;
  i16 hull_id;
  i16 filter_owner_mask;
  i16 filter_level_mask;
  i16 display_owner_mask;
  i16 display_level_mask;
};
#pragma pack(pop)
static_assert(sizeof(THullFuncSelection)==12);
void InitHullfunc();
void DoneHullfunc();
void LoadHullfuncFile();
void AddSpecialDef(const uUtilFmt::Util57SpecialDef& sd);
void AddShipFunctions(void* data, i16 size);
i16 EnumHullfuncsForHull(i16 hull, uHullfunc::THullFunctionArray* ptr, i16 index, i16 racemask, i16 levelmask, i16 flags);
i16 EnumHullfuncsForShip(i16 ship, uHullfunc::THullFunctionArray* ptr, i16 index, i16 flags);
Bool ShipDoes(i16 sid, i16 f1, i16 f2, i16 f3);
Bool HullDoes(i16 hull, i16 f1, i16 f2, i16 f3, i16 ownermask, i16 levelmask, i16 flags);
Bool ShipOrHullDoes(i16 sid, i16 f1, i16 f2, i16 f3);
Bool ShipHasAnySpecificHullfunc(i16 sid);
rt::PStr<255> GetBasicFunctionName(i16 f);
rt::PStr<255> GetBasicFunctionTitle(i16 f);
i16 GetBasicFunctionByName(const rt::PStr<255>& s);
void SortHullfuncArray(uHullfunc::THullFunctionArray* ptr, i16 len, uHullfunc::TProcAnon sf, i16 arg);
Bool SortForNewShip(const uHullfunc::THullFunction& a, const uHullfunc::THullFunction& b, i16 arg);
rt::PStr<255> FormatLevelMask(i16 lm);
rt::PStr<255> FormatRaceMask(i16 rm);
Bool HaveAnyRacialAbilities();
i16 EnumHullfuncs(const uHullfunc::THullFuncSelection& select, uHullfunc::THullFunctionArray* ptr, i16 index, i16 more_flags);
void init_(); void fini_(); void reset_();
}}
