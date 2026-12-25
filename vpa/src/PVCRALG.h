// Part of GodPlanets. First version translated from vpa64/src/vpa/pvcralg.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes (C) 2026 by Steffen Frey.
// Like the rest of this file they are subject to the PCC II License Terms
// (see LICENSE-PCC2.txt).
#pragma once
#include "rt.h"
#include "AuxF.h"
#include "VPAData.h"
namespace GodPlanet {
namespace uPVCRALG {
struct TCombatCfg;
struct TVcrObject;
struct TVcrResult;
struct TVcrVisualizer;
using EArr = rt::Arr<i16,1,10>;
using LArr11 = rt::Arr<i32,1,11>;
#pragma pack(push,1)
struct TCombatCfg {
  uVPAData::IArr11 BeamHitOdds, BeamHitBonus, BeamRechargeRate, BeamRechargeBonus, TorpHitOdds, TorpHitBonus, TubeRechargeRate, TubeRechargeBonus, BayRechargeRate, BayRechargeBonus, BayLaunchInterval, ShieldDamageScaling, ShieldKillScaling, HullDamageScaling, CrewKillScaling, MaxFightersLaunched, StrikesPerFighter, FighterMovementSpeed, FighterBeamExplosive, FighterBeamKill, FighterKillOdds, BeamHitFighterCharge, BeamHitShipCharge, ShipMovementSpeed;
  uPVCRALG::EArr EModBeamHitOdds, EModBeamHitBonus, EModBeamRechargeRate, EModBeamRechargeBonus, EModTorpHitOdds, EModTorpHitBonus, EModTubeRechargeRate, EModTubeRechargeBonus, EModBayRechargeRate, EModBayRechargeBonus, EModShieldDamageScaling, EModShieldKillScaling, EModHullDamageScaling, EModCrewKillScaling, EModMaxFightersLaunched, EModStrikesPerFighter, EModFighterMovementSpeed, EModFighterBeamExplosive, EModFighterBeamKill, EModBeamHitFighterCharge;
  uPVCRALG::LArr11 FighterFiringRange, BeamFiringRange, BeamHitFighterRange, TorpFiringRange;
  i32 StandoffDistance;
  Bool FireOnAttackFighters;
  Bool PlanetsHaveTubes;
};
#pragma pack(pop)
static_assert(sizeof(TCombatCfg)==1110);
#pragma pack(push,1)
struct TVcrObject {
  uVPAData::ch20 name;
  i16 mass;
  i16 shield;
  i16 damage;
  i16 crew;
  i16 id;
  i16 owner;
  i16 raceOrZero;
  i16 picture;
  i16 hullOrZero;
  i16 beamType;
  i16 numBeams;
  i16 torpType;
  i16 numTorps;
  i16 numLaunchers;
  i16 numBays;
  i16 numFighters;
  i16 experience;
  Bool isPlanet;
  i16 race;
};
#pragma pack(pop)
static_assert(sizeof(TVcrObject)==57);
enum TVcrSide : u8 { vsLeft, vsRight };
#pragma pack(push,1)
struct TVcrResult {
  Bool leftDestroyed, leftCaptured, rightDestroyed, rightCaptured;
};
#pragma pack(pop)
static_assert(sizeof(TVcrResult)==4);
using TProcAnon = void (*)(uPVCRALG::TVcrSide, i16);
using TVcrFtrProc = uPVCRALG::TProcAnon;
using TProcAnon_1 = void (*)(uPVCRALG::TVcrSide, i16, i16, i16, i16, i16);
using TVcrBeamProc = uPVCRALG::TProcAnon_1;
using TProcAnon_2 = void (*)(uPVCRALG::TVcrSide, i16, i16);
using TVcrTorpProc = uPVCRALG::TProcAnon_2;
using TProcAnon_3 = void (*)(uPVCRALG::TVcrSide, i16);
using TVcrUpdProc = uPVCRALG::TProcAnon_3;
using TProcAnon_4 = void (*)(uPVCRALG::TVcrSide);
using TVcrKillProc = uPVCRALG::TProcAnon_4;
#pragma pack(push,1)
struct TVcrVisualizer {
  uPVCRALG::TProcAnon startFighter;
  uPVCRALG::TProcAnon landFighter;
  uPVCRALG::TProcAnon killFighter;
  uPVCRALG::TProcAnon_1 fireBeam;
  uPVCRALG::TProcAnon_2 fireTorpedo;
  uPVCRALG::TProcAnon_3 updateBeam;
  uPVCRALG::TProcAnon_3 updateLauncher;
  uPVCRALG::TProcAnon_4 killObject;
};
#pragma pack(pop)
static_assert(sizeof(TVcrVisualizer)==64);
void InitCombatCfgDefaults();
Bool PvcrConfigKey(rt::PStr<255> key, rt::PStr<255> val);
rt::PStr<255> ExpLevelName(i16 lvl);
void MapVCR(uVPAData::VCRData& vcr, uPVCRALG::TVcrObject& lobj, uPVCRALG::TVcrObject& robj, u16& seed, u16& signature, u16& flags, u16& battleType);
void SetPhost3(Bool flag);
void SetCapabilities(u16 caps);
void InitBattle(uPVCRALG::TVcrObject& left, uPVCRALG::TVcrObject& right, u16 seed, uPVCRALG::TVcrVisualizer& vis);
Bool PlayCycle();
void PlayFastForward();
void DoneBattle(uPVCRALG::TVcrObject& left, uPVCRALG::TVcrObject& right);
uPVCRALG::TVcrResult BattleResult();
i32 VcrTime();
i32 VcrDistance();
i32 VcrObjectX(uPVCRALG::TVcrSide side);
i32 VcrFighterX(uPVCRALG::TVcrSide side, i16 id);
i16 VcrFighterStatus(uPVCRALG::TVcrSide side, i16 id);
i16 VcrActiveFighters(uPVCRALG::TVcrSide side);
i32 VcrBeamStatus(uPVCRALG::TVcrSide side, i16 id);
i32 VcrLauncherStatus(uPVCRALG::TVcrSide side, i16 id);
i16 VcrCurShield(uPVCRALG::TVcrSide side);
i16 VcrCurDamage(uPVCRALG::TVcrSide side);
i16 VcrCurCrew(uPVCRALG::TVcrSide side);
i32 VcrCurShieldT(uPVCRALG::TVcrSide side);
i32 VcrCurDamageT(uPVCRALG::TVcrSide side);
i32 VcrCurCrewT(uPVCRALG::TVcrSide side);
uPVCRALG::TVcrObject VcrObjInfo(uPVCRALG::TVcrSide side);
i16 GetShield(uPVCRALG::TVcrSide side);
i16 GetDamage(uPVCRALG::TVcrSide side);
i16 GetCrew(uPVCRALG::TVcrSide side);
i16 GetNumTorps(uPVCRALG::TVcrSide side);
i16 GetNumFighters(uPVCRALG::TVcrSide side);
i16 GetObjectX(uPVCRALG::TVcrSide side);
void RngSeed(u16 seed);
u32 Random64k();
u32 RandomRange(u32 max);
i16 RandomRange100();
Bool RandomRange100LT(i16 comp);
#pragma pack(push,1)
struct V_ {
  uPVCRALG::TCombatCfg CombatCfg;
  u16 VcrFileCaps;
};
#pragma pack(pop)
extern V_ v;
void init_(); void fini_(); void reset_();
}}
