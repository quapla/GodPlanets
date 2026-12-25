// Part of GodPlanets. First version translated from vpa64/src/vpa/pvcralg.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes (C) 2026 by Steffen Frey.
// Like the rest of this file they are subject to the PCC II License Terms
// (see LICENSE-PCC2.txt).
#include "PVCRALG.h"
#include "AuxF.h"
#include "Building.h"
#include "ccFileUtil.h"
#include "Config.h"
#include "ConfigIO.h"
#include "Details.h"
#include "Dos.h"
#include "ExtFeat.h"
#include "GPHost.h"
#include "Hullfunc.h"
#include "HullHelp.h"
#include "Ini.h"
#include "Keyboard.h"
#include "Manager.h"
#include "Messages.h"
#include "Mouse.h"
#include "MsgRead.h"
#include "MsgWin.h"
#include "NuGame.h"
#include "PcSpk.h"
#include "PHDiplo.h"
#include "PHostM.h"
#include "Plansim.h"
#include "PortWin.h"
#include "ptcgraph.h"
#include "Report.h"
#include "RST_TRN.h"
#include "Scores.h"
#include "Screen.h"
#include "ScrSaver.h"
#include "Simul.h"
#include "StrF.h"
#include "SVGA.h"
#include "SysUtils.h"
#include "TCombat.h"
#include "TPCompat.h"
#include "UtilExt.h"
#include "UtilFmt.h"
#include "VCS.h"
#include "VHLP.h"
#include "VPA.h"
#include "VPA2.h"
#include "VPA3.h"
#include "VPA4.h"
#include "VPACC.h"
#include "VPAData.h"
#include "VPAExit.h"
#include "VPAInit.h"
namespace GodPlanet {
namespace uPVCRALG {
V_ v;
struct TFixedStatus;
struct TRunningStatus;
struct TSideStatus;
struct TDetectorStatus;
constexpr int VCR_MAX_BEAMS = 20;
constexpr int VCR_MAX_TORPS = 20;
constexpr int VCR_MAX_FTRS = 50;
constexpr int VCR_MAX_BAYS = 50;
constexpr int cBeamChargeRate = 1;
constexpr int cTorpMissRate = 35;
constexpr int cTorpChargeRate = 1;
constexpr int cCrewDefenseRate = 0;
constexpr int FighterIdle = 0;
constexpr int FighterAttacks = 1;
constexpr int FighterReturns = 2;
constexpr int cDeathRayCapability = 1;
constexpr int cExperienceCapability = 2;
constexpr int cBeamCapability = 4;
constexpr int DET_MOVEMENT_TIMER = 100;
constexpr int DET_INACTIVITY_TIMER = 5000;
#pragma pack(push,1)
struct TFixedStatus {
  uPVCRALG::TVcrSide side;
  i32 beam_recharge, bay_recharge, torp_recharge;
  i32 beam_hit_odds, torp_hit_odds;
  i16 beam_kill, beam_damage, torp_kill, torp_damage;
  i16 beam_kill_rate;
  i32 scale, max_scaled, damage_limit_scaled, mass_plus1;
  i16 ShieldDamageScaling, ShieldKillScaling, HullDamageScaling, CrewKillScaling;
  i16 MaxFightersLaunched, StrikesPerFighter, BayLaunchInterval, FighterMovementSpeed;
  i16 FighterBeamExplosive, FighterBeamKill, BeamHitFighterCharge, BeamHitShipCharge;
  i32 FighterFiringRange, BeamHitFighterRange, BeamFiringRange, TorpFiringRange, ShipMovementSpeed;
};
#pragma pack(pop)
static_assert(sizeof(TFixedStatus)==91);
#pragma pack(push,1)
struct TRunningStatus {
  uPVCRALG::TVcrObject obj;
  rt::Arr<i32,0,19> m_beamStatus;
  rt::Arr<i32,0,19> m_launcherStatus;
  rt::Arr<i32,0,49> m_bayStatus;
  rt::Arr<u8,0,49> m_fighterStatus;
  rt::Arr<i32,0,49> m_fighterStrikesLeft;
  rt::Arr<i32,0,49> m_fighterX;
  i32 m_objectX;
  i16 m_activeFighters;
  i16 m_launchCountdown;
  i32 shield_scaled;
  i32 damage_scaled2;
  i32 crew_scaled2;
};
#pragma pack(pop)
static_assert(sizeof(TRunningStatus)==887);
#pragma pack(push,1)
struct TSideStatus {
  uPVCRALG::TFixedStatus f;
  uPVCRALG::TRunningStatus r;
};
#pragma pack(pop)
static_assert(sizeof(TSideStatus)==978);
#pragma pack(push,1)
struct TDetectorStatus {
  i32 shield_scaled, damage_scaled, crew_scaled;
  i16 fighters, torps;
};
#pragma pack(pop)
static_assert(sizeof(TDetectorStatus)==16);
i32 DivRound(i32 a, i32 b);
i16 PlayerRace(i16 owner);
i16 EMV(uVPAData::IArr11& opt, uPVCRALG::EArr& emod, uPVCRALG::TVcrObject& o, i16 lo, i16 hi);
i32 ComputeBeamHitOdds(i16 bkill, i16 bdmg, uPVCRALG::TVcrObject& o);
i32 ComputeBeamRechargeRate(i16 bkill, i16 bdmg, uPVCRALG::TVcrObject& o);
i32 ComputeTorpHitOdds(i16 tkill, i16 tdmg, uPVCRALG::TVcrObject& o);
i32 ComputeTubeRechargeRate(i16 tkill, i16 tdmg, uPVCRALG::TVcrObject& o);
i32 ComputeBayRechargeRate(i16 num, uPVCRALG::TVcrObject& o);
void BeamRecharge(uPVCRALG::TSideStatus& st);
void TorpsRecharge(uPVCRALG::TSideStatus& st);
void FighterRecharge(uPVCRALG::TSideStatus& st);
i32 MinL(i32 a, i32 b);
i32 ComputeShieldDamageS(i16 expl, i16 kill, uPVCRALG::TSideStatus& st);
i32 ComputeHullDamageS(i16 expl, i16 kill, uPVCRALG::TSideStatus& st);
i32 ComputeCrewKilledS(i16 kill, Bool death, uPVCRALG::TSideStatus& st);
Bool Hit(uPVCRALG::TSideStatus& st, i16 kill, i16 expl, Bool is_death_ray);
i32 GetDistance();
i16 BeamFindNearestFighter(uPVCRALG::TSideStatus& st, uPVCRALG::TSideStatus& opp);
Bool BeamFire(uPVCRALG::TSideStatus& st, uPVCRALG::TSideStatus& opp);
Bool TorpsFire(uPVCRALG::TSideStatus& st, uPVCRALG::TSideStatus& opp);
void FighterLaunch(uPVCRALG::TSideStatus& st);
void FighterMove(uPVCRALG::TSideStatus& st);
Bool FighterAttack(uPVCRALG::TSideStatus& st, uPVCRALG::TSideStatus& opp);
void FighterIntercept();
Bool CanStillFight(uPVCRALG::TSideStatus& st, uPVCRALG::TSideStatus& opp);
void MoveObjects();
Bool CompareDetectorStatus(uPVCRALG::TDetectorStatus& a, uPVCRALG::TSideStatus& st);
void SetDetectorStatus(uPVCRALG::TDetectorStatus& a, uPVCRALG::TSideStatus& st);
Bool CheckCombatActivity();
#pragma pack(push,1)
struct PV {
  rt::Arr<uPVCRALG::TSideStatus,0,1> m_status;
  uPVCRALG::TVcrVisualizer gVis;
  u32 m_seed;
  Bool m_alternativeCombat;
  Bool m_fireOnAttackFighters;
  i32 m_standoffDistance;
  Bool m_phost3Flag;
  u16 m_capabilities;
  i16 m_interceptProbability;
  i16 m_rightProbability;
  Bool m_done;
  i32 m_time;
  Bool m_detectorValid;
  i32 m_detectorTimer;
  rt::Arr<uPVCRALG::TDetectorStatus,0,1> m_detectorStatus;
  uPVCRALG::TVcrResult gResult;
};
#pragma pack(pop)
static PV pv;

// ---------------------------------------------------------------------------
struct MapVCR_F {
  uVPAData::VCRData& vcr;
  uPVCRALG::TVcrObject& lobj;
  uPVCRALG::TVcrObject& robj;
  u16& seed;
  u16& signature;
  u16& flags;
  u16& battleType;
  void MapSide(uVPAData::LRtype lr, uPVCRALG::TVcrObject& o) {
    {
      auto& w1 = vcr.dd[lr];
      o.name = w1.name;
      o.damage = w1.dam;
      o.crew = w1.crew;
      o.id = w1.id;
      o.owner = w1.race;
      // byte @26 = owner
      o.raceOrZero = w1.realrace;
      // byte @27 = raceOrZero
      o.picture = (u16)w1.pic & 255;
      // byte bajo @28 = pictureNumber
      o.hullOrZero = (i64)((u16)w1.pic >> 8) & 255;
      // byte alto @29 = hullTypeOrZero
      o.beamType = w1.wl;
      // int @30 = beamType
      o.numBeams = (u16)w1.weaps & 255;
      // byte bajo @32 = numBeams
      o.experience = (i64)((u16)w1.weaps >> 8) & 255;
      // byte alto @33 = experienceLevel
      o.numBays = w1.bays;
      // int @34 = numBays
      o.torpType = w1.tl;
      // int @36 = torpedoType
      o.isPlanet = lr == uVPAData::Right && vcr.planet != 0;
      o.race = 0;
      // 4.1.71: from the owner
      // Desempaquetar municion (logica de database.cpp unpack()):
      // tfn=ammo @38, launs=numLaunchersPacked @40.
      if (w1.launs != 0) {
        if (o.isPlanet && uPVCRALG::v.CombatCfg.PlanetsHaveTubes) {
          // planeta con tubos: launchers=byte bajo, torps=byte alto, ammo=fighters
          o.numLaunchers = w1.launs & 255;
          o.numTorps = (i32)(u16)w1.launs >> 8 & 255;
          o.numFighters = w1.tfn;
        } else {
          // solo torpedos
          o.numLaunchers = w1.launs;
          o.numTorps = w1.tfn;
          o.numFighters = 0;
        }
      } else {
        o.numLaunchers = 0;
        o.numTorps = 0;
        if (w1.bays != 0) {
          o.numFighters = w1.tfn;
        } else {
          o.numFighters = 0;
        }
      }
      // Correcciones silenciosas de database.cpp (evitan municion fantasma)
      if (o.beamType == 0) {
        o.numBeams = 0;
      }
      if (o.torpType == 0) {
        o.numLaunchers = 0;
        o.numTorps = 0;
      }
    }
    o.mass = vcr.shpw[lr];
    o.shield = vcr.shld[lr];
  }
  void run() {
    seed = (u16)vcr.K0;
    signature = (u16)vcr.int0;
    flags = (u16)vcr.plnpic;
    battleType = (u16)vcr.planet;
    MapSide(uVPAData::Left, lobj);
    MapSide(uVPAData::Right, robj);
  }
};
void MapVCR(uVPAData::VCRData& vcr, uPVCRALG::TVcrObject& lobj, uPVCRALG::TVcrObject& robj, u16& seed, u16& signature, u16& flags, u16& battleType) {
  MapVCR_F f_{vcr, lobj, robj, seed, signature, flags, battleType};
  f_.run();
}

// ---------------------------------------------------------------------------
// RNG de PHost, bit-exacto. Aritmetica unsigned de 32 bits (dword); el wrap a
// 2^32 se produce en la asignacion a m_seed (con overflow checks off, como el
// build). Referencias: pvcralgorithm.cpp (random64k/randomRange/...), pvcr.pas.
// ---------------------------------------------------------------------------
void RngSeed(u16 seed) {
  uPVCRALG::pv.m_seed = rt::shlu((u32)seed, 16);
}

u32 Random64k() {
  u32 Random64k_r;
  // m_seed = 13489*65536 + m_seed * (-259), todo en uint32 (envuelve a 2^32)
  uPVCRALG::pv.m_seed = 884015104 + (i64)uPVCRALG::pv.m_seed * 4294967037LL;
  Random64k_r = uPVCRALG::pv.m_seed;
  return Random64k_r;
}

u32 RandomRange(u32 max) {
  u32 divisor;
  u32 i;
  u32 RandomRange_r;
  divisor = rt::idiv(65535, (i64)max) * 65536;
  do {
    i = rt::idiv((i64)uPVCRALG::Random64k(), (i64)divisor);
  } while (!((i64)i < (i64)max));
  RandomRange_r = i;
  return RandomRange_r;
}

i16 RandomRange100() {
  u32 i;
  i16 RandomRange100_r;
  do {
    i = uPVCRALG::Random64k();
  } while (!((i64)i < 4292608000LL));
  RandomRange100_r = (i64)i / 42926080;
  return RandomRange100_r;
}

Bool RandomRange100LT(i16 comp) {
  u32 i;
  Bool RandomRange100LT_r;
  do {
    i = uPVCRALG::Random64k();
  } while (!((i64)i < 4292608000LL));
  i = rt::shru(i, 16);
  // comp puede ser >100; 65536*655*comp rebosaria, asi que se desplaza i antes
  RandomRange100LT_r = (i64)i < (i64)(u32)comp * 655;
  return RandomRange100LT_r;
}

// ---------------------------------------------------------------------------
// Precalculo (bloque 1 de la Fase B): port de initBattle de pvcralgorithm.cpp
// con PVCR_INTEGER (modelo entero, siempre activo en PCC2ng). Specs de armas:
// Beams[]/Torps[] de VPA (campo kill = kill power; expl = damage/destructive).
// ---------------------------------------------------------------------------
i32 DivRound(i32 a, i32 b) {
  i32 DivRound_r;
  DivRound_r = rt::idiv((i64)a + b / 2, b);
  return DivRound_r;
}

i16 PlayerRace(i16 owner) {
  i16 PlayerRace_r;
  if (owner >= 1 && owner <= 11) {
    PlayerRace_r = uVPAData::c.Race[owner];
  } else {
    PlayerRace_r = owner;
  }
  return PlayerRace_r;
}

i16 EMV(uVPAData::IArr11& opt, uPVCRALG::EArr& emod, uPVCRALG::TVcrObject& o, i16 lo, i16 hi) {
  i16 v_;
  i16 EMV_r;
  if (o.owner >= 1 && o.owner <= 11) {
    v_ = opt[o.owner];
  } else {
    v_ = opt[1];
  }
  if (o.experience >= 1 && o.experience <= 10) {
    v_ = v_ + emod[o.experience];
  }
  if (v_ < lo) {
    v_ = lo;
  } else if (v_ > hi) {
    v_ = hi;
  }
  EMV_r = v_;
  return EMV_r;
}

// Formulas documentadas de PHost. bkill/bdmg = kill+damage power del arma.
i32 ComputeBeamHitOdds(i16 bkill, i16 bdmg, uPVCRALG::TVcrObject& o) {
  i32 i;
  i32 ComputeBeamHitOdds_r;
  i = (i64)(i32)uPVCRALG::EMV(uPVCRALG::v.CombatCfg.BeamHitBonus, uPVCRALG::v.CombatCfg.EModBeamHitBonus, o, -4095, 4095) * (bkill + bdmg) / 100 + uPVCRALG::EMV(uPVCRALG::v.CombatCfg.BeamHitOdds, uPVCRALG::v.CombatCfg.EModBeamHitOdds, o, 0, 100);
  if (i < 0) {
    i = 0;
  }
  ComputeBeamHitOdds_r = i;
  return ComputeBeamHitOdds_r;
}

i32 ComputeBeamRechargeRate(i16 bkill, i16 bdmg, uPVCRALG::TVcrObject& o) {
  i32 i;
  i32 ComputeBeamRechargeRate_r;
  i = ((i64)(i32)(bkill + bdmg) * uPVCRALG::EMV(uPVCRALG::v.CombatCfg.BeamRechargeBonus, uPVCRALG::v.CombatCfg.EModBeamRechargeBonus, o, -4095, 4095) / 100 + uPVCRALG::EMV(uPVCRALG::v.CombatCfg.BeamRechargeRate, uPVCRALG::v.CombatCfg.EModBeamRechargeRate, o, 0, 16384)) * uPVCRALG::cBeamChargeRate;
  if (i < 1) {
    i = 1;
  }
  ComputeBeamRechargeRate_r = i;
  return ComputeBeamRechargeRate_r;
}

i32 ComputeTorpHitOdds(i16 tkill, i16 tdmg, uPVCRALG::TVcrObject& o) {
  i32 i;
  i32 ComputeTorpHitOdds_r;
  i = (i64)(i32)uPVCRALG::EMV(uPVCRALG::v.CombatCfg.TorpHitBonus, uPVCRALG::v.CombatCfg.EModTorpHitBonus, o, -4095, 4095) * (tkill + tdmg) / 100 + uPVCRALG::EMV(uPVCRALG::v.CombatCfg.TorpHitOdds, uPVCRALG::v.CombatCfg.EModTorpHitOdds, o, 0, 100);
  if (i < 0) {
    i = 0;
  }
  ComputeTorpHitOdds_r = i;
  return ComputeTorpHitOdds_r;
}

i32 ComputeTubeRechargeRate(i16 tkill, i16 tdmg, uPVCRALG::TVcrObject& o) {
  i32 i;
  i32 ComputeTubeRechargeRate_r;
  i = ((i64)(i32)uPVCRALG::EMV(uPVCRALG::v.CombatCfg.TubeRechargeBonus, uPVCRALG::v.CombatCfg.EModTubeRechargeBonus, o, -4095, 4095) * (tkill + tdmg) / 100 + uPVCRALG::EMV(uPVCRALG::v.CombatCfg.TubeRechargeRate, uPVCRALG::v.CombatCfg.EModTubeRechargeRate, o, 0, 16384)) * uPVCRALG::cTorpChargeRate;
  if (i < 1) {
    i = 1;
  }
  ComputeTubeRechargeRate_r = i;
  return ComputeTubeRechargeRate_r;
}

i32 ComputeBayRechargeRate(i16 num, uPVCRALG::TVcrObject& o) {
  i32 i;
  i32 ComputeBayRechargeRate_r;
  i = (i32)uPVCRALG::EMV(uPVCRALG::v.CombatCfg.BayRechargeBonus, uPVCRALG::v.CombatCfg.EModBayRechargeBonus, o, -500, 500) * num + uPVCRALG::EMV(uPVCRALG::v.CombatCfg.BayRechargeRate, uPVCRALG::v.CombatCfg.EModBayRechargeRate, o, 0, 16384);
  if (i < 1) {
    i = 1;
  }
  ComputeBayRechargeRate_r = i;
  return ComputeBayRechargeRate_r;
}

// ---------------------------------------------------------------------------
void SetPhost3(Bool flag) {
  uPVCRALG::pv.m_phost3Flag = flag;
}

void SetCapabilities(u16 caps) {
  uPVCRALG::pv.m_capabilities = caps;
}

// ---------------------------------------------------------------------------
struct InitBattle_F {
  uPVCRALG::TVcrObject& left;
  uPVCRALG::TVcrObject& right;
  u16 seed;
  uPVCRALG::TVcrVisualizer& vis;
  i32 left_odds;
  i32 right_odds;
  i32 left_f;
  i32 right_f;
  void PrepSide(uPVCRALG::TSideStatus& st, uPVCRALG::TVcrObject& o) {
    i16 i;
    i16 owner;
    i16 bt;
    i16 tt;
    i16 j;
    i16 charge;
    i16 orace;
    // 4.1.71: checkSide of PCC2ng - weapon types and counts within the PHost limits
    if (o.beamType < 1 || o.beamType > 10) {
      o.beamType = 0;
      o.numBeams = 0;
    }
    if (o.torpType < 1 || o.torpType > 10) {
      o.torpType = 0;
      o.numLaunchers = 0;
      o.numTorps = 0;
    }
    if (o.numBeams > uPVCRALG::VCR_MAX_BEAMS) {
      o.numBeams = uPVCRALG::VCR_MAX_BEAMS;
    }
    if (o.numLaunchers > uPVCRALG::VCR_MAX_TORPS) {
      o.numLaunchers = uPVCRALG::VCR_MAX_TORPS;
    }
    if (o.numBays > uPVCRALG::VCR_MAX_BAYS) {
      o.numBays = uPVCRALG::VCR_MAX_BAYS;
    }
    if (o.numBeams < 0) {
      o.numBeams = 0;
    }
    if (o.numLaunchers < 0) {
      o.numLaunchers = 0;
    }
    if (o.numBays < 0) {
      o.numBays = 0;
    }
    // Consistencia del nivel de experiencia (PCC2ng): si el registro VCR no
    // declara ExperienceCapability, o el nivel supera NumExperienceLevels, se
    // trata la unidad como nivel 0 (sin modificadores).
    if (o.experience != 0) {
      if ((uPVCRALG::pv.m_capabilities & uPVCRALG::cExperienceCapability) == 0 || o.experience > uVPAData::c.NumExperienceLevels) {
        o.experience = 0;
      }
    }
    st.r.obj = o;
    if (uPVCRALG::pv.m_alternativeCombat) {
      st.f.scale = o.mass + 1;
    } else {
      st.f.scale = 1;
    }
    st.r.shield_scaled = (i64)(i32)o.shield * st.f.scale;
    st.r.crew_scaled2 = (i64)(i32)o.crew * st.f.scale * 100;
    st.r.damage_scaled2 = (i64)(i32)o.damage * st.f.scale * 100;
    st.f.max_scaled = 10000 * (i64)st.f.scale;
    st.f.mass_plus1 = (i32)o.mass + 1;
    owner = o.owner;
    if (o.race > 0) {
      orace = o.race;
    } else {
      orace = uPVCRALG::PlayerRace(owner);
    }
    // 4.1.71
    // Privateer (raza 5): triple Kill_Power de los beams (formulas.html;
    // PCC2ng lo fija al cargar el VCR en database.cpp:87). Afecta tanto al
    // dano a tripulacion (CrewKillScaling) como al escudo (ShieldKillScaling),
    // porque ese 'kill' alimenta ambas formulas dentro de Hit.
    if (orace == 5) {
      st.f.beam_kill_rate = 3;
    } else {
      st.f.beam_kill_rate = 1;
    }
    // --- beams ---
    if (o.numBeams > 0) {
      bt = o.beamType;
      if (bt >= 1 && bt <= 10) {
        st.f.beam_hit_odds = uPVCRALG::ComputeBeamHitOdds(uVPAData::v.Beams[bt].kill, uVPAData::v.Beams[bt].expl, o);
        st.f.beam_recharge = uPVCRALG::ComputeBeamRechargeRate(uVPAData::v.Beams[bt].kill, uVPAData::v.Beams[bt].expl, o);
        st.f.beam_kill = uVPAData::v.Beams[bt].kill;
        st.f.beam_damage = uVPAData::v.Beams[bt].expl;
      } else {
        st.f.beam_hit_odds = 0;
        st.f.beam_recharge = 1;
        st.f.beam_kill = 0;
        st.f.beam_damage = 0;
      }
    } else {
      st.f.beam_hit_odds = 0;
      st.f.beam_recharge = 1;
      st.f.beam_kill = 0;
      st.f.beam_damage = 0;
    }
    // --- torpedos ---
    if (o.numLaunchers > 0) {
      tt = o.torpType;
      if (tt >= 1 && tt <= 10) {
        st.f.torp_hit_odds = uPVCRALG::ComputeTorpHitOdds(uVPAData::v.Torps[tt].kill, uVPAData::v.Torps[tt].expl, o);
        st.f.torp_recharge = uPVCRALG::ComputeTubeRechargeRate(uVPAData::v.Torps[tt].kill, uVPAData::v.Torps[tt].expl, o);
        st.f.torp_kill = uVPAData::v.Torps[tt].kill;
        st.f.torp_damage = uVPAData::v.Torps[tt].expl;
      } else {
        st.f.torp_hit_odds = 0;
        st.f.torp_recharge = 1;
        st.f.torp_kill = 0;
        st.f.torp_damage = 0;
      }
      if (!uPVCRALG::pv.m_alternativeCombat) {
        st.f.torp_kill = st.f.torp_kill * 2;
        st.f.torp_damage = st.f.torp_damage * 2;
      }
    } else {
      st.f.torp_hit_odds = 0;
      st.f.torp_recharge = 1;
      st.f.torp_kill = 0;
      st.f.torp_damage = 0;
    }
    // --- bahias ---
    if (o.numBays > 0) {
      st.f.bay_recharge = uPVCRALG::ComputeBayRechargeRate(o.numBays, o);
    } else {
      st.f.bay_recharge = 0;
    }
    // --- estado inicial ---
    if (o.shield >= 100) {
      charge = 1000;
    } else {
      charge = 0;
    }
    for (rt::Up f1(i, 0, 19); f1.go; f1.next()) {
      st.r.m_beamStatus[i] = charge;
    }
    for (rt::Up f2(i, 0, 19); f2.go; f2.next()) {
      st.r.m_launcherStatus[i] = charge;
    }
    for (rt::Up f3(i, 0, 49); f3.go; f3.next()) {
      st.r.m_bayStatus[i] = 0;
    }
    for (rt::Up f4(i, 0, 49); f4.go; f4.next()) {
      st.r.m_fighterStatus[i] = uPVCRALG::FighterIdle;
      st.r.m_fighterX[i] = 0;
      st.r.m_fighterStrikesLeft[i] = 0;
    }
    st.r.m_launchCountdown = 0;
    st.r.m_activeFighters = 0;
    // --- damage limit (entero): Lizard (raza 2) llega a 150, resto a 100 ---
    if (orace == 2) {
      st.f.damage_limit_scaled = 14950 * (i64)st.f.scale;
    } else {
      st.f.damage_limit_scaled = 9950 * (i64)st.f.scale;
    }
    // --- config cacheada/ajustada ---
    if (owner >= 1 && owner <= 11) {
      j = owner;
    } else {
      j = 1;
    }
    st.f.ShieldDamageScaling = uPVCRALG::EMV(uPVCRALG::v.CombatCfg.ShieldDamageScaling, uPVCRALG::v.CombatCfg.EModShieldDamageScaling, o, 0, 32767);
    st.f.ShieldKillScaling = uPVCRALG::EMV(uPVCRALG::v.CombatCfg.ShieldKillScaling, uPVCRALG::v.CombatCfg.EModShieldKillScaling, o, 0, 32767);
    st.f.HullDamageScaling = uPVCRALG::EMV(uPVCRALG::v.CombatCfg.HullDamageScaling, uPVCRALG::v.CombatCfg.EModHullDamageScaling, o, 0, 32767);
    st.f.MaxFightersLaunched = uPVCRALG::EMV(uPVCRALG::v.CombatCfg.MaxFightersLaunched, uPVCRALG::v.CombatCfg.EModMaxFightersLaunched, o, 0, uPVCRALG::VCR_MAX_FTRS);
    st.f.StrikesPerFighter = uPVCRALG::EMV(uPVCRALG::v.CombatCfg.StrikesPerFighter, uPVCRALG::v.CombatCfg.EModStrikesPerFighter, o, 1, 100);
    st.f.BayLaunchInterval = uPVCRALG::v.CombatCfg.BayLaunchInterval[j];
    st.f.FighterMovementSpeed = uPVCRALG::EMV(uPVCRALG::v.CombatCfg.FighterMovementSpeed, uPVCRALG::v.CombatCfg.EModFighterMovementSpeed, o, 1, 10000);
    st.f.FighterBeamExplosive = uPVCRALG::EMV(uPVCRALG::v.CombatCfg.FighterBeamExplosive, uPVCRALG::v.CombatCfg.EModFighterBeamExplosive, o, 1, 1000);
    st.f.FighterBeamKill = uPVCRALG::EMV(uPVCRALG::v.CombatCfg.FighterBeamKill, uPVCRALG::v.CombatCfg.EModFighterBeamKill, o, 1, 1000);
    st.f.BeamHitFighterCharge = uPVCRALG::EMV(uPVCRALG::v.CombatCfg.BeamHitFighterCharge, uPVCRALG::v.CombatCfg.EModBeamHitFighterCharge, o, 1, 1000);
    st.f.FighterFiringRange = uPVCRALG::v.CombatCfg.FighterFiringRange[j];
    st.f.BeamHitFighterRange = uPVCRALG::v.CombatCfg.BeamHitFighterRange[j];
    st.f.BeamFiringRange = uPVCRALG::v.CombatCfg.BeamFiringRange[j];
    st.f.BeamHitShipCharge = uPVCRALG::v.CombatCfg.BeamHitShipCharge[j];
    st.f.TorpFiringRange = uPVCRALG::v.CombatCfg.TorpFiringRange[j];
    st.f.ShipMovementSpeed = uPVCRALG::v.CombatCfg.ShipMovementSpeed[j];
    st.f.CrewKillScaling = uPVCRALG::DivRound(100 * uPVCRALG::EMV(uPVCRALG::v.CombatCfg.CrewKillScaling, uPVCRALG::v.CombatCfg.EModCrewKillScaling, o, 0, 32767), 100);
  }
  void run() {
    uPVCRALG::pv.gVis = vis;
    uPVCRALG::pv.m_done = false;
    uPVCRALG::pv.m_time = 0;
    uPVCRALG::RngSeed(seed);
    uPVCRALG::pv.m_alternativeCombat = uVPAData::c.AllowAlternativeCombat;
    // boolean de VPADATA
    uPVCRALG::pv.m_fireOnAttackFighters = uPVCRALG::v.CombatCfg.FireOnAttackFighters;
    uPVCRALG::pv.m_standoffDistance = uPVCRALG::v.CombatCfg.StandoffDistance;
    // reset del detector de inactividad y del resultado
    uPVCRALG::pv.m_detectorValid = false;
    uPVCRALG::pv.m_detectorTimer = uPVCRALG::DET_MOVEMENT_TIMER;
    uPVCRALG::pv.gResult.leftDestroyed = false;
    uPVCRALG::pv.gResult.leftCaptured = false;
    uPVCRALG::pv.gResult.rightDestroyed = false;
    uPVCRALG::pv.gResult.rightCaptured = false;
    // TODO: checkBattle (validar combate) -> Fase E.
    uPVCRALG::pv.m_status[uPVCRALG::vsLeft].f.side = uPVCRALG::vsLeft;
    uPVCRALG::pv.m_status[uPVCRALG::vsRight].f.side = uPVCRALG::vsRight;
    uPVCRALG::pv.m_status[uPVCRALG::vsLeft].r.m_objectX = -29000;
    uPVCRALG::pv.m_status[uPVCRALG::vsRight].r.m_objectX = 29000;
    PrepSide(uPVCRALG::pv.m_status[uPVCRALG::vsLeft], left);
    PrepSide(uPVCRALG::pv.m_status[uPVCRALG::vsRight], right);
    // --- probabilidad de intercepcion de fighters (FighterKillOdds) ---
    if (uPVCRALG::pv.m_status[uPVCRALG::vsLeft].r.obj.owner >= 1 && uPVCRALG::pv.m_status[uPVCRALG::vsLeft].r.obj.owner <= 11) {
      left_odds = uPVCRALG::v.CombatCfg.FighterKillOdds[uPVCRALG::pv.m_status[uPVCRALG::vsLeft].r.obj.owner];
    } else {
      left_odds = uPVCRALG::v.CombatCfg.FighterKillOdds[1];
    }
    if (uPVCRALG::pv.m_status[uPVCRALG::vsRight].r.obj.owner >= 1 && uPVCRALG::pv.m_status[uPVCRALG::vsRight].r.obj.owner <= 11) {
      right_odds = uPVCRALG::v.CombatCfg.FighterKillOdds[uPVCRALG::pv.m_status[uPVCRALG::vsRight].r.obj.owner];
    } else {
      right_odds = uPVCRALG::v.CombatCfg.FighterKillOdds[1];
    }
    if (uPVCRALG::pv.m_phost3Flag) {
      left_f = (100 - (i64)left_odds) * right_odds;
      right_f = (100 - (i64)right_odds) * left_odds;
      uPVCRALG::pv.m_interceptProbability = ((i64)left_f + right_f) / 100;
      if (uPVCRALG::pv.m_interceptProbability == 0) {
        uPVCRALG::pv.m_rightProbability = 50;
      } else {
        uPVCRALG::pv.m_rightProbability = rt::idiv(left_f, uPVCRALG::pv.m_interceptProbability);
      }
    } else {
      uPVCRALG::pv.m_interceptProbability = uPVCRALG::v.CombatCfg.FighterKillOdds[1];
      uPVCRALG::pv.m_rightProbability = 50;
    }
  }
};
void InitBattle(uPVCRALG::TVcrObject& left, uPVCRALG::TVcrObject& right, u16 seed, uPVCRALG::TVcrVisualizer& vis) {
  InitBattle_F f_{left, right, seed, vis};
  f_.run();
}

// ---------------------------------------------------------------------------
// Recarga (bloque 2). Cada tick, lo que no esta a tope (<1000) gana
// RandomRange(rate). RandomRange asume rate <= 65535 (igual que PHost: con un
// rate mayor su RNG se rompe, asi que los juegos validos no llegan ahi). El
// ORDEN de las llamadas al RNG (izq/der, beam/torp/bay) lo fija playCycle
// (bloque 6) y es lo que mantiene la bit-exactitud.
// ---------------------------------------------------------------------------
void BeamRecharge(uPVCRALG::TSideStatus& st) {
  i16 i;
  i16 mx;
  mx = st.r.obj.numBeams;
  for (rt::Up f5(i, 0, mx - 1); f5.go; f5.next()) {
    if (st.r.m_beamStatus[i] < 1000) {
      st.r.m_beamStatus[i] = (i64)st.r.m_beamStatus[i] + (i32)uPVCRALG::RandomRange(st.f.beam_recharge);
      if (uPVCRALG::pv.gVis.updateBeam != nullptr) {
        uPVCRALG::pv.gVis.updateBeam(st.f.side, i);
      }
    }
  }
}

void TorpsRecharge(uPVCRALG::TSideStatus& st) {
  i16 i;
  i16 mx;
  mx = st.r.obj.numLaunchers;
  for (rt::Up f6(i, 0, mx - 1); f6.go; f6.next()) {
    if (st.r.m_launcherStatus[i] < 1000) {
      st.r.m_launcherStatus[i] = (i64)st.r.m_launcherStatus[i] + (i32)uPVCRALG::RandomRange(st.f.torp_recharge);
      if (uPVCRALG::pv.gVis.updateLauncher != nullptr) {
        uPVCRALG::pv.gVis.updateLauncher(st.f.side, i);
      }
    }
  }
}

void FighterRecharge(uPVCRALG::TSideStatus& st) {
  i16 i;
  i16 mx;
  mx = st.r.obj.numBays;
  for (rt::Up f7(i, 0, mx - 1); f7.go; f7.next()) {
    if (st.r.m_bayStatus[i] < 1000) {
      st.r.m_bayStatus[i] = (i64)st.r.m_bayStatus[i] + (i32)uPVCRALG::RandomRange(st.f.bay_recharge);
    }
  }
}

// ---------------------------------------------------------------------------
// Beams y modelo de dano (bloque 3). Compute*S y Hit aplican el dano al escudo,
// casco y tripulacion (valores escalados, PVCR_INTEGER). beamFire dispara como
// mucho un beam por llamada. CRITICO para bit-exactitud: el 'missing' del path
// de fighter consume RNG aunque luego no haya fighter al que disparar.
// ---------------------------------------------------------------------------
i32 MinL(i32 a, i32 b) {
  i32 MinL_r;
  if (a < b) {
    MinL_r = a;
  } else {
    MinL_r = b;
  }
  return MinL_r;
}

i32 ComputeShieldDamageS(i16 expl, i16 kill, uPVCRALG::TSideStatus& st) {
  i32 ComputeShieldDamageS_r;
  if (uPVCRALG::pv.m_alternativeCombat) {
    ComputeShieldDamageS_r = uPVCRALG::MinL((i64)((i32)st.f.ShieldDamageScaling * expl) + (i32)st.f.ShieldKillScaling * kill, st.f.max_scaled);
  } else {
    ComputeShieldDamageS_r = uPVCRALG::MinL((i64)uPVCRALG::DivRound((i64)((i32)st.f.ShieldDamageScaling * expl) + (i32)st.f.ShieldKillScaling * kill, st.f.mass_plus1) + 1, 10000);
  }
  return ComputeShieldDamageS_r;
}

i32 ComputeHullDamageS(i16 expl, i16 kill, uPVCRALG::TSideStatus& st) {
  i32 ComputeHullDamageS_r;
  if (uPVCRALG::pv.m_alternativeCombat) {
    ComputeHullDamageS_r = uPVCRALG::MinL((i32)expl * st.f.HullDamageScaling, st.f.max_scaled);
  } else {
    ComputeHullDamageS_r = uPVCRALG::MinL((i64)uPVCRALG::DivRound((i64)uPVCRALG::ComputeShieldDamageS(expl, kill, st) * st.f.HullDamageScaling, st.f.mass_plus1) + 1, 10000);
  }
  return ComputeHullDamageS_r;
}

i32 ComputeCrewKilledS(i16 kill, Bool death, uPVCRALG::TSideStatus& st) {
  i32 rv;
  i32 ComputeCrewKilledS_r;
  if (uPVCRALG::pv.m_alternativeCombat) {
    ComputeCrewKilledS_r = (i32)st.f.CrewKillScaling * kill;
  } else {
    rv = uPVCRALG::DivRound((i32)st.f.CrewKillScaling * kill, st.f.mass_plus1);
    if (death && rv == 0) {
      rv = 1;
    }
    ComputeCrewKilledS_r = rv;
  }
  return ComputeCrewKilledS_r;
}

// Aplica un impacto. Devuelve True si el objetivo queda destruido.
Bool Hit(uPVCRALG::TSideStatus& st, i16 kill, i16 expl, Bool is_death_ray) {
  i32 damage_rate;
  i32 damage_s;
  i32 killed_s;
  Bool Hit_r;
  Hit_r = false;
  if (kill <= 0) {
    kill = 1;
  }
  if (expl <= 0) {
    expl = 1;
  }
  if ((uPVCRALG::pv.m_capabilities & uPVCRALG::cDeathRayCapability) == 0) {
    is_death_ray = false;
  }
  damage_rate = 100;
  if (!is_death_ray) {
    // golpear escudos
    if (st.r.shield_scaled > 0) {
      damage_s = uPVCRALG::ComputeShieldDamageS(expl, kill, st);
      if (st.r.shield_scaled < damage_s) {
        damage_rate = rt::idiv(((i64)damage_s - st.r.shield_scaled) * 100, damage_s);
        st.r.shield_scaled = 0;
      } else {
        damage_rate = 0;
        st.r.shield_scaled = (i64)st.r.shield_scaled - damage_s;
      }
      if (damage_rate <= 0) {
        return Hit_r;
      }
    }
    // escudos a cero -> dano al casco
    st.r.damage_scaled2 = st.r.damage_scaled2 + (i64)uPVCRALG::ComputeHullDamageS(expl, kill, st) * damage_rate;
    if (st.r.damage_scaled2 >= st.f.damage_limit_scaled) {
      Hit_r = true;
      return Hit_r;
    }
  }
  if (!st.r.obj.isPlanet) {
    killed_s = (i64)uPVCRALG::ComputeCrewKilledS(kill, is_death_ray, st) * damage_rate;
    st.r.crew_scaled2 = (i64)st.r.crew_scaled2 - killed_s;
    if (st.r.crew_scaled2 < 50 * (i64)st.f.scale) {
      st.r.crew_scaled2 = 0;
      Hit_r = true;
    }
  }
  return Hit_r;
}

i32 GetDistance() {
  i32 GetDistance_r;
  GetDistance_r = (i64)uPVCRALG::pv.m_status[uPVCRALG::vsRight].r.m_objectX - uPVCRALG::pv.m_status[uPVCRALG::vsLeft].r.m_objectX;
  return GetDistance_r;
}

// Indice del fighter enemigo mas cercano dentro de BeamHitFighterRange, o -1.
i16 BeamFindNearestFighter(uPVCRALG::TSideStatus& st, uPVCRALG::TSideStatus& opp) {
  i16 fighter;
  i16 retreatingFighter;
  i16 i;
  i16 limit;
  i16 fs;
  i32 mindist;
  i32 my_x;
  i32 d;
  Bool foaf;
  Bool hasAttackingFighter;
  i16 BeamFindNearestFighter_r;
  fighter = -1;
  if (opp.r.m_activeFighters != 0) {
    mindist = (i64)st.f.BeamHitFighterRange + 1;
    my_x = st.r.m_objectX;
    foaf = uPVCRALG::pv.m_fireOnAttackFighters;
    retreatingFighter = -1;
    hasAttackingFighter = false;
    limit = opp.f.MaxFightersLaunched;
    for (rt::Up f8(i, 0, limit - 1); f8.go; f8.next()) {
      fs = opp.r.m_fighterStatus[i];
      if (fs != uPVCRALG::FighterIdle) {
        if (fs == uPVCRALG::FighterAttacks) {
          hasAttackingFighter = true;
        }
        if (fs == uPVCRALG::FighterAttacks || !foaf) {
          d = rt::abs64((i64)my_x - opp.r.m_fighterX[i]);
          if (d < mindist) {
            mindist = d;
            fighter = i;
          }
        }
        if (fs != uPVCRALG::FighterAttacks && retreatingFighter < 0 && foaf) {
          retreatingFighter = i;
        }
      }
    }
    if (foaf && !hasAttackingFighter) {
      fighter = retreatingFighter;
    }
  }
  BeamFindNearestFighter_r = fighter;
  return BeamFindNearestFighter_r;
}

// Dispara los beams de un lado. Devuelve True si el combate termina.
Bool BeamFire(uPVCRALG::TSideStatus& st, uPVCRALG::TSideStatus& opp) {
  i16 beam;
  i16 beam_mx;
  i16 fighter;
  i16 kill;
  i16 dest;
  Bool missing;
  Bool hitr;
  Bool BeamFire_r;
  BeamFire_r = false;
  beam_mx = st.r.obj.numBeams;
  for (rt::Up f9(beam, 0, beam_mx - 1); f9.go; f9.next()) {
    // fuego a un fighter
    if (st.r.m_beamStatus[beam] >= st.f.BeamHitFighterCharge) {
      missing = !uPVCRALG::RandomRange100LT(st.f.beam_hit_odds);
      // RNG: consumido aunque no haya fighter
      fighter = uPVCRALG::BeamFindNearestFighter(st, opp);
      if (fighter >= 0) {
        st.r.m_beamStatus[beam] = 0;
        if (uPVCRALG::pv.gVis.updateBeam != nullptr) {
          uPVCRALG::pv.gVis.updateBeam(st.f.side, beam);
        }
        if (uPVCRALG::pv.gVis.fireBeam != nullptr) {
          if (missing) {
            uPVCRALG::pv.gVis.fireBeam(st.f.side, -1 - beam, fighter, -1, st.f.beam_damage, st.f.beam_kill);
          } else {
            uPVCRALG::pv.gVis.fireBeam(st.f.side, -1 - beam, fighter, 1, st.f.beam_damage, st.f.beam_kill);
          }
        }
        if (!missing) {
          if (uPVCRALG::pv.gVis.killFighter != nullptr) {
            uPVCRALG::pv.gVis.killFighter(opp.f.side, fighter);
          }
          opp.r.m_fighterStatus[fighter] = uPVCRALG::FighterIdle;
          --opp.r.m_activeFighters;
        }
        return BeamFire_r;
      }
    }
    // fuego a la nave enemiga
    if ((opp.r.m_activeFighters <= 0 || (uPVCRALG::pv.m_capabilities & uPVCRALG::cBeamCapability) != 0) && st.r.m_beamStatus[beam] >= st.f.BeamHitShipCharge && uPVCRALG::GetDistance() <= st.f.BeamFiringRange) {
      missing = !uPVCRALG::RandomRange100LT(st.f.beam_hit_odds);
      kill = (i64)(i32)st.f.beam_kill * (st.r.m_beamStatus[beam] / 10) / 100 * st.f.beam_kill_rate;
      dest = (i64)(i32)st.f.beam_damage * (st.r.m_beamStatus[beam] / 10) / 100;
      st.r.m_beamStatus[beam] = 0;
      if (uPVCRALG::pv.gVis.updateBeam != nullptr) {
        uPVCRALG::pv.gVis.updateBeam(st.f.side, beam);
      }
      if (!missing) {
        hitr = uPVCRALG::Hit(opp, kill, dest, st.f.beam_damage == 0);
        if (uPVCRALG::pv.gVis.fireBeam != nullptr) {
          uPVCRALG::pv.gVis.fireBeam(st.f.side, -1 - beam, -1, 1, dest, kill);
        }
        if (hitr) {
          BeamFire_r = true;
          return BeamFire_r;
        }
      } else if (uPVCRALG::pv.gVis.fireBeam != nullptr) {
        uPVCRALG::pv.gVis.fireBeam(st.f.side, -1 - beam, -1, -1, dest, kill);
      }
      return BeamFire_r;
    }
  }
  return BeamFire_r;
}

// ---------------------------------------------------------------------------
// Torpedos (bloque 4). Dispara como mucho un torpedo por llamada desde el primer
// tubo cargado (status>=1000): gasta un torpedo, consume RNG (RandomRange100) y,
// si rr <= torp_hit_odds, aplica Hit. torp_kill/torp_damage ya llevan el x2 de
// no-AC aplicado en InitBattle. Devuelve True si el combate termina.
// ---------------------------------------------------------------------------
Bool TorpsFire(uPVCRALG::TSideStatus& st, uPVCRALG::TSideStatus& opp) {
  i16 launcher;
  i16 limit;
  i16 rr;
  i16 kill;
  i16 damage;
  Bool TorpsFire_r;
  TorpsFire_r = false;
  if (uPVCRALG::GetDistance() > st.f.TorpFiringRange || st.r.obj.numTorps == 0) {
    return TorpsFire_r;
  }
  limit = st.r.obj.numLaunchers;
  for (rt::Up f10(launcher, 0, limit - 1); f10.go; f10.next()) {
    if (st.r.m_launcherStatus[launcher] >= 1000) {
      rr = uPVCRALG::RandomRange100();
      --st.r.obj.numTorps;
      st.r.m_launcherStatus[launcher] = 0;
      if (uPVCRALG::pv.gVis.updateLauncher != nullptr) {
        uPVCRALG::pv.gVis.updateLauncher(st.f.side, launcher);
      }
      if (rr <= st.f.torp_hit_odds) {
        kill = st.f.torp_kill;
        damage = st.f.torp_damage;
        TorpsFire_r = uPVCRALG::Hit(opp, kill, damage, damage == 0);
        if (uPVCRALG::pv.gVis.fireTorpedo != nullptr) {
          uPVCRALG::pv.gVis.fireTorpedo(st.f.side, rr, launcher);
        }
        return TorpsFire_r;
      } else {
        if (uPVCRALG::pv.gVis.fireTorpedo != nullptr) {
          uPVCRALG::pv.gVis.fireTorpedo(st.f.side, -1 - rr, launcher);
        }
        return TorpsFire_r;
      }
    }
  }
  return TorpsFire_r;
}

// ---------------------------------------------------------------------------
// Fighters (bloque 5). Lanzar (uno por llamada), mover (atacantes hacia el
// enemigo, los que vuelven aterrizan), atacar (con Hit) e intercepcion
// inter-fighter (con RNG). En FighterIntercept el ORDEN de llamadas al RNG es
// critico, incluido el caso degenerado que consume RandomRange100 lcount veces.
// El hash de posicion usa shr (logico): da el mismo resultado que el >> con
// signo de C para lo que aqui importa (igualdad de hash + bits bajos).
// ---------------------------------------------------------------------------
void FighterLaunch(uPVCRALG::TSideStatus& st) {
  i16 bay;
  i16 bay_mx;
  i16 track;
  if ((st.r.obj.numFighters == 0 || st.r.m_activeFighters >= st.f.MaxFightersLaunched) || st.r.m_launchCountdown > 0) {
    return;
  }
  bay_mx = st.r.obj.numBays;
  for (rt::Up f11(bay, 0, bay_mx - 1); f11.go; f11.next()) {
    if (st.r.m_bayStatus[bay] >= 1000) {
      for (rt::Up f12(track, 0, st.f.MaxFightersLaunched - 1); f12.go; f12.next()) {
        if (st.r.m_fighterStatus[track] == uPVCRALG::FighterIdle) {
          st.r.m_fighterStatus[track] = uPVCRALG::FighterAttacks;
          st.r.m_fighterX[track] = st.r.m_objectX;
          st.r.m_fighterStrikesLeft[track] = st.f.StrikesPerFighter;
          st.r.m_bayStatus[bay] = 0;
          ++st.r.m_activeFighters;
          --st.r.obj.numFighters;
          st.r.m_launchCountdown = st.f.BayLaunchInterval;
          if (uPVCRALG::pv.gVis.startFighter != nullptr) {
            uPVCRALG::pv.gVis.startFighter(st.f.side, track);
          }
          return;
        }
      }
    }
  }
}

void FighterMove(uPVCRALG::TSideStatus& st) {
  i16 track;
  i16 limit;
  i32 dir;
  if (st.r.m_activeFighters == 0) {
    return;
  }
  if (st.f.side == uPVCRALG::vsLeft) {
    dir = st.f.FighterMovementSpeed;
  } else {
    dir = -st.f.FighterMovementSpeed;
  }
  limit = st.f.MaxFightersLaunched;
  for (rt::Up f13(track, 0, limit - 1); f13.go; f13.next()) {
    if (st.r.m_fighterStatus[track] == uPVCRALG::FighterAttacks) {
      st.r.m_fighterX[track] = (i64)st.r.m_fighterX[track] + dir;
    } else if (st.r.m_fighterStatus[track] == uPVCRALG::FighterReturns) {
      st.r.m_fighterX[track] = (i64)st.r.m_fighterX[track] - dir;
      if ((st.f.side == uPVCRALG::vsLeft && st.r.m_fighterX[track] < st.r.m_objectX) || (st.f.side == uPVCRALG::vsRight && st.r.m_fighterX[track] > st.r.m_objectX)) {
        --st.r.m_activeFighters;
        ++st.r.obj.numFighters;
        if (uPVCRALG::pv.gVis.landFighter != nullptr) {
          uPVCRALG::pv.gVis.landFighter(st.f.side, track);
        }
        st.r.m_fighterStatus[track] = uPVCRALG::FighterIdle;
      }
    }
  }
}

Bool FighterAttack(uPVCRALG::TSideStatus& st, uPVCRALG::TSideStatus& opp) {
  i16 i;
  i16 limit;
  i32 enemy_x;
  Bool hitres;
  Bool FighterAttack_r;
  FighterAttack_r = false;
  if (st.r.m_activeFighters == 0) {
    return FighterAttack_r;
  }
  enemy_x = opp.r.m_objectX;
  limit = st.f.MaxFightersLaunched;
  for (rt::Up f14(i, 0, limit - 1); f14.go; f14.next()) {
    if (st.r.m_fighterStatus[i] == uPVCRALG::FighterAttacks) {
      if (rt::abs64((i64)st.r.m_fighterX[i] - enemy_x) <= st.f.FighterFiringRange) {
        --st.r.m_fighterStrikesLeft[i];
        if (st.r.m_fighterStrikesLeft[i] == 0) {
          st.r.m_fighterStatus[i] = uPVCRALG::FighterReturns;
        }
        hitres = uPVCRALG::Hit(opp, st.f.FighterBeamKill, st.f.FighterBeamExplosive, false);
        if (uPVCRALG::pv.gVis.fireBeam != nullptr) {
          uPVCRALG::pv.gVis.fireBeam(st.f.side, i, -1, 1, st.f.FighterBeamExplosive, st.f.FighterBeamKill);
        }
        if (hitres) {
          FighterAttack_r = true;
          return FighterAttack_r;
        }
      } else if ((uPVCRALG::pv.m_capabilities & uPVCRALG::cBeamCapability) != 0) {
        // si el fighter rebaso al enemigo, retirada
        if ((st.f.side == uPVCRALG::vsLeft && st.r.m_fighterX[i] > (i64)enemy_x + st.f.FighterFiringRange) || (st.f.side == uPVCRALG::vsRight && st.r.m_fighterX[i] < (i64)enemy_x - st.f.FighterFiringRange)) {
          st.r.m_fighterStrikesLeft[i] = 0;
          st.r.m_fighterStatus[i] = uPVCRALG::FighterReturns;
        }
      }
    }
  }
  return FighterAttack_r;
}

void FighterIntercept() {
  constexpr int NEVER = -16384;
  rt::Arr<i16,0,49> lmatch;
  rt::Arr<i16,0,49> rmatch;
  rt::Arr<i8,0,49> lslot;
  rt::Arr<i8,0,49> rslot;
  rt::Arr<u32,0,15> bins;
  i16 lcount;
  i16 rcount;
  i16 i;
  i16 limit;
  i16 ls;
  i16 rs;
  i16 lf;
  i16 rf;
  i32 hash;
  Bool found;
  if (uPVCRALG::pv.m_status[uPVCRALG::vsLeft].r.m_activeFighters == 0 || uPVCRALG::pv.m_status[uPVCRALG::vsRight].r.m_activeFighters == 0) {
    return;
  }
  for (rt::Up f15(i, 0, 15); f15.go; f15.next()) {
    bins[i] = 0;
  }
  lcount = 0;
  rcount = 0;
  // posiciones izquierda; marca slots ocupados
  limit = uPVCRALG::pv.m_status[uPVCRALG::vsLeft].f.MaxFightersLaunched;
  for (rt::Up f16(i, 0, limit - 1); f16.go; f16.next()) {
    if (uPVCRALG::pv.m_status[uPVCRALG::vsLeft].r.m_fighterStatus[i] != uPVCRALG::FighterIdle) {
      hash = rt::shrs(uPVCRALG::pv.m_status[uPVCRALG::vsLeft].r.m_fighterX[i], 7);
      lslot[lcount] = i;
      lmatch[lcount] = hash;
      // trunca a 16 bits, como int16_t
      ++lcount;
      bins[rt::shrs(hash, 5) & 15] = (i64)bins[rt::shrs(hash, 5) & 15] | (i64)rt::shlu(1, hash & 31);
    }
  }
  // posiciones derecha; elimina las imposibles
  limit = uPVCRALG::pv.m_status[uPVCRALG::vsRight].f.MaxFightersLaunched;
  for (rt::Up f17(i, 0, limit - 1); f17.go; f17.next()) {
    if (uPVCRALG::pv.m_status[uPVCRALG::vsRight].r.m_fighterStatus[i] != uPVCRALG::FighterIdle) {
      hash = rt::shrs(uPVCRALG::pv.m_status[uPVCRALG::vsRight].r.m_fighterX[i], 7);
      if (((i64)bins[rt::shrs(hash, 5) & 15] & (i64)rt::shlu(1, hash & 31)) != 0) {
        rslot[rcount] = i;
        rmatch[rcount] = hash;
        ++rcount;
      }
    }
  }
  // caso degenerado: sin match -> consumir RNG lcount veces y salir
  if (rcount == 0) {
    for (rt::Up f18(ls, 0, lcount - 1); f18.go; f18.next()) {
      uPVCRALG::RandomRange100();
    }
    return;
  }
  // version completa
  for (rt::Up f19(ls, 0, lcount - 1); f19.go; f19.next()) {
    if (uPVCRALG::RandomRange100LT(uPVCRALG::pv.m_interceptProbability)) {
      rs = 0;
      found = false;
      while (rs < rcount && !found) {
        if (rmatch[rs] == lmatch[ls]) {
          lf = lslot[ls];
          rf = rslot[rs];
          if (uPVCRALG::RandomRange100LT(uPVCRALG::pv.m_rightProbability)) {
            if (uPVCRALG::pv.gVis.fireBeam != nullptr) {
              uPVCRALG::pv.gVis.fireBeam(uPVCRALG::vsRight, rf, lf, 1, uPVCRALG::pv.m_status[uPVCRALG::vsRight].f.FighterBeamExplosive, uPVCRALG::pv.m_status[uPVCRALG::vsRight].f.FighterBeamKill);
            }
            --uPVCRALG::pv.m_status[uPVCRALG::vsLeft].r.m_activeFighters;
            if (uPVCRALG::pv.gVis.killFighter != nullptr) {
              uPVCRALG::pv.gVis.killFighter(uPVCRALG::vsLeft, lf);
            }
            uPVCRALG::pv.m_status[uPVCRALG::vsLeft].r.m_fighterStatus[lf] = uPVCRALG::FighterIdle;
          } else {
            if (uPVCRALG::pv.gVis.fireBeam != nullptr) {
              uPVCRALG::pv.gVis.fireBeam(uPVCRALG::vsLeft, lf, rf, 1, uPVCRALG::pv.m_status[uPVCRALG::vsLeft].f.FighterBeamExplosive, uPVCRALG::pv.m_status[uPVCRALG::vsLeft].f.FighterBeamKill);
            }
            --uPVCRALG::pv.m_status[uPVCRALG::vsRight].r.m_activeFighters;
            if (uPVCRALG::pv.gVis.killFighter != nullptr) {
              uPVCRALG::pv.gVis.killFighter(uPVCRALG::vsRight, rf);
            }
            uPVCRALG::pv.m_status[uPVCRALG::vsRight].r.m_fighterStatus[rf] = uPVCRALG::FighterIdle;
            rmatch[rs] = NEVER;
          }
          found = true;
        }
        ++rs;
      }
    }
  }
}

// ---------------------------------------------------------------------------
// Orquestacion del turno (bloque 6). PlayCycle ejecuta un turno completo en el
// ORDEN EXACTO de PHost (recarga -> lanzar -> atacar/disparar -> intercept ->
// mover), con el cortocircuito del 'or' replicado explicitamente (el orden y el
// paro en el primer True deciden cuantas llamadas al RNG se hacen). Es lo que
// ata la bit-exactitud de los bloques 2-5.
// ---------------------------------------------------------------------------
Bool CanStillFight(uPVCRALG::TSideStatus& st, uPVCRALG::TSideStatus& opp) {
  Bool drcheck;
  Bool CanStillFight_r;
  drcheck = (uPVCRALG::pv.m_capabilities & uPVCRALG::cDeathRayCapability) == 0 || !opp.r.obj.isPlanet;
  CanStillFight_r = (((st.r.obj.numBeams > 0 && (drcheck || st.f.beam_damage != 0)) || (st.r.obj.numFighters > 0 && st.r.obj.numBays > 0)) || st.r.m_activeFighters > 0) || (st.r.obj.numTorps > 0 && (drcheck || st.f.torp_damage != 0));
  return CanStillFight_r;
}

void MoveObjects() {
  i32 remain;
  i32 move_left;
  i32 move_right;
  remain = (i64)uPVCRALG::GetDistance() - uPVCRALG::pv.m_standoffDistance;
  if (remain <= 0) {
    return;
  }
  move_left = uPVCRALG::MinL(remain, uPVCRALG::pv.m_status[uPVCRALG::vsLeft].f.ShipMovementSpeed);
  uPVCRALG::pv.m_status[uPVCRALG::vsLeft].r.m_objectX = (i64)uPVCRALG::pv.m_status[uPVCRALG::vsLeft].r.m_objectX + move_left;
  remain = (i64)remain - move_left;
  if (!uPVCRALG::pv.m_status[uPVCRALG::vsRight].r.obj.isPlanet) {
    move_right = uPVCRALG::MinL(remain, uPVCRALG::pv.m_status[uPVCRALG::vsRight].f.ShipMovementSpeed);
    uPVCRALG::pv.m_status[uPVCRALG::vsRight].r.m_objectX = (i64)uPVCRALG::pv.m_status[uPVCRALG::vsRight].r.m_objectX - move_right;
  }
}

Bool CompareDetectorStatus(uPVCRALG::TDetectorStatus& a, uPVCRALG::TSideStatus& st) {
  Bool CompareDetectorStatus_r;
  CompareDetectorStatus_r = a.fighters == st.r.m_activeFighters + st.r.obj.numFighters && a.torps == st.r.obj.numTorps && a.shield_scaled == st.r.shield_scaled && a.damage_scaled == st.r.damage_scaled2 && a.crew_scaled == st.r.crew_scaled2;
  return CompareDetectorStatus_r;
}

void SetDetectorStatus(uPVCRALG::TDetectorStatus& a, uPVCRALG::TSideStatus& st) {
  a.fighters = st.r.m_activeFighters + st.r.obj.numFighters;
  a.torps = st.r.obj.numTorps;
  a.shield_scaled = st.r.shield_scaled;
  a.damage_scaled = st.r.damage_scaled2;
  a.crew_scaled = st.r.crew_scaled2;
}

// Detector de inactividad (PHost 4.1a): si el combate deja de progresar lo da
// por terminado, para evitar bucles infinitos. No cambia resultados reales.
Bool CheckCombatActivity() {
  i32 interval;
  i32 LL;
  uPVCRALG::TVcrSide i;
  Bool CheckCombatActivity_r;
  CheckCombatActivity_r = true;
  if (uPVCRALG::pv.m_detectorTimer > uPVCRALG::pv.m_time) {
    return CheckCombatActivity_r;
  }
  if (uPVCRALG::GetDistance() > uPVCRALG::pv.m_standoffDistance) {
    uPVCRALG::pv.m_detectorTimer = (i64)uPVCRALG::pv.m_time + uPVCRALG::DET_MOVEMENT_TIMER;
    return CheckCombatActivity_r;
  }
  if (uPVCRALG::pv.m_detectorValid) {
    if (uPVCRALG::CompareDetectorStatus(uPVCRALG::pv.m_detectorStatus[uPVCRALG::vsLeft], uPVCRALG::pv.m_status[uPVCRALG::vsLeft]) && uPVCRALG::CompareDetectorStatus(uPVCRALG::pv.m_detectorStatus[uPVCRALG::vsRight], uPVCRALG::pv.m_status[uPVCRALG::vsRight])) {
      CheckCombatActivity_r = false;
      // sin progreso -> fin
      return CheckCombatActivity_r;
    }
  }
  uPVCRALG::SetDetectorStatus(uPVCRALG::pv.m_detectorStatus[uPVCRALG::vsLeft], uPVCRALG::pv.m_status[uPVCRALG::vsLeft]);
  uPVCRALG::SetDetectorStatus(uPVCRALG::pv.m_detectorStatus[uPVCRALG::vsRight], uPVCRALG::pv.m_status[uPVCRALG::vsRight]);
  uPVCRALG::pv.m_detectorValid = true;
  interval = uPVCRALG::DET_INACTIVITY_TIMER;
  for (rt::Up f20(i, uPVCRALG::vsLeft, uPVCRALG::vsRight); f20.go; f20.next()) {
    if (uPVCRALG::pv.m_detectorStatus[i].fighters != 0) {
      LL = uPVCRALG::pv.m_status[i].f.BayLaunchInterval + 100;
      if (uPVCRALG::pv.m_status[i].f.FighterMovementSpeed > 0) {
        LL = LL + rt::idiv(2 * (i64)uPVCRALG::pv.m_standoffDistance, uPVCRALG::pv.m_status[i].f.FighterMovementSpeed);
      }
      if (LL > interval) {
        interval = LL;
      }
    }
  }
  uPVCRALG::pv.m_detectorTimer = (i64)uPVCRALG::pv.m_time + interval;
  return CheckCombatActivity_r;
}

// ---------------------------------------------------------------------------
Bool PlayCycle() {
  Bool ended;
  Bool PlayCycle_r;
  if (!uPVCRALG::CanStillFight(uPVCRALG::pv.m_status[uPVCRALG::vsLeft], uPVCRALG::pv.m_status[uPVCRALG::vsRight]) && !uPVCRALG::CanStillFight(uPVCRALG::pv.m_status[uPVCRALG::vsRight], uPVCRALG::pv.m_status[uPVCRALG::vsLeft])) {
    uPVCRALG::pv.m_done = true;
  } else if (!uPVCRALG::CheckCombatActivity()) {
    uPVCRALG::pv.m_done = true;
  }
  if (uPVCRALG::pv.m_done) {
    PlayCycle_r = false;
    return PlayCycle_r;
  }
  ++uPVCRALG::pv.m_time;
  if (uPVCRALG::pv.m_status[uPVCRALG::vsLeft].r.m_launchCountdown > 0) {
    --uPVCRALG::pv.m_status[uPVCRALG::vsLeft].r.m_launchCountdown;
  }
  if (uPVCRALG::pv.m_status[uPVCRALG::vsRight].r.m_launchCountdown > 0) {
    --uPVCRALG::pv.m_status[uPVCRALG::vsRight].r.m_launchCountdown;
  }
  uPVCRALG::FighterRecharge(uPVCRALG::pv.m_status[uPVCRALG::vsLeft]);
  uPVCRALG::FighterRecharge(uPVCRALG::pv.m_status[uPVCRALG::vsRight]);
  uPVCRALG::BeamRecharge(uPVCRALG::pv.m_status[uPVCRALG::vsLeft]);
  uPVCRALG::BeamRecharge(uPVCRALG::pv.m_status[uPVCRALG::vsRight]);
  uPVCRALG::TorpsRecharge(uPVCRALG::pv.m_status[uPVCRALG::vsLeft]);
  uPVCRALG::TorpsRecharge(uPVCRALG::pv.m_status[uPVCRALG::vsRight]);
  uPVCRALG::FighterLaunch(uPVCRALG::pv.m_status[uPVCRALG::vsLeft]);
  uPVCRALG::FighterLaunch(uPVCRALG::pv.m_status[uPVCRALG::vsRight]);
  // cortocircuito explicito del 'or' de PHost
  ended = uPVCRALG::FighterAttack(uPVCRALG::pv.m_status[uPVCRALG::vsLeft], uPVCRALG::pv.m_status[uPVCRALG::vsRight]);
  if (!ended) {
    ended = uPVCRALG::FighterAttack(uPVCRALG::pv.m_status[uPVCRALG::vsRight], uPVCRALG::pv.m_status[uPVCRALG::vsLeft]);
  }
  if (!ended) {
    ended = uPVCRALG::TorpsFire(uPVCRALG::pv.m_status[uPVCRALG::vsLeft], uPVCRALG::pv.m_status[uPVCRALG::vsRight]);
  }
  if (!ended) {
    ended = uPVCRALG::TorpsFire(uPVCRALG::pv.m_status[uPVCRALG::vsRight], uPVCRALG::pv.m_status[uPVCRALG::vsLeft]);
  }
  if (!ended) {
    ended = uPVCRALG::BeamFire(uPVCRALG::pv.m_status[uPVCRALG::vsLeft], uPVCRALG::pv.m_status[uPVCRALG::vsRight]);
  }
  if (!ended) {
    ended = uPVCRALG::BeamFire(uPVCRALG::pv.m_status[uPVCRALG::vsRight], uPVCRALG::pv.m_status[uPVCRALG::vsLeft]);
  }
  if (ended) {
    uPVCRALG::pv.m_done = true;
  } else {
    uPVCRALG::FighterIntercept();
    uPVCRALG::FighterMove(uPVCRALG::pv.m_status[uPVCRALG::vsLeft]);
    uPVCRALG::FighterMove(uPVCRALG::pv.m_status[uPVCRALG::vsRight]);
    uPVCRALG::MoveObjects();
  }
  PlayCycle_r = true;
  return PlayCycle_r;
}

void PlayFastForward() {
  // Bucle ingenuo: ejecuta turnos hasta el fin. PHost consulta el RNG en cada
  // tick, asi que correr todos los ticks da el mismo resultado bit-exacto que la
  // version optimizada de PCC2ng (que solo salta trabajo cuando no afecta al RNG).
  while (uPVCRALG::PlayCycle()) {
    // nada
    ;
  }
}

// ---------------------------------------------------------------------------
struct DoneBattle_F {
  uPVCRALG::TVcrObject& left;
  uPVCRALG::TVcrObject& right;
  void FinishSide(uPVCRALG::TVcrSide side, uPVCRALG::TVcrSide opp, uPVCRALG::TVcrObject& o) {
    i16 i;
    {
      auto& w2 = uPVCRALG::pv.m_status[side];
      // des-escalar al obj interno
      if (uPVCRALG::pv.m_alternativeCombat) {
        w2.r.obj.damage = uPVCRALG::DivRound(w2.r.damage_scaled2, (i64)w2.f.scale * 100);
        w2.r.obj.crew = uPVCRALG::DivRound(w2.r.crew_scaled2, (i64)w2.f.scale * 100);
        w2.r.obj.shield = uPVCRALG::DivRound(w2.r.shield_scaled, w2.f.scale);
      } else {
        w2.r.obj.damage = uPVCRALG::DivRound(w2.r.damage_scaled2, 100);
        w2.r.obj.crew = uPVCRALG::DivRound(w2.r.crew_scaled2, 100);
        w2.r.obj.shield = w2.r.shield_scaled;
      }
      // r.obj.damage es el dano REPORTADO para la logica de resultado (destruido
      // si >=100); PCC2ng lo satura a 100 aqui. El dano MOSTRADO al usuario sale
      // de VcrCurDamage (crudo, sin tope) para reflejar 104/127 como PVCR.EXE.
      if (w2.r.obj.damage > 100) {
        w2.r.obj.damage = 100;
      }
      // si sobrevive, aterrizar los fighters que quedan fuera
      if (uPVCRALG::CanStillFight(uPVCRALG::pv.m_status[side], uPVCRALG::pv.m_status[opp]) && w2.r.obj.damage < 100) {
        for (rt::Up f21(i, 0, w2.f.MaxFightersLaunched - 1); f21.go; f21.next()) {
          if (w2.r.m_fighterStatus[i] != uPVCRALG::FighterIdle) {
            ++w2.r.obj.numFighters;
            --w2.r.m_activeFighters;
            if (uPVCRALG::pv.gVis.landFighter != nullptr) {
              uPVCRALG::pv.gVis.landFighter(side, i);
            }
            w2.r.m_fighterStatus[i] = uPVCRALG::FighterIdle;
          }
        }
      }
      w2.r.m_activeFighters = 0;
      o = w2.r.obj;
    }
  }
  void run() {
    FinishSide(uPVCRALG::vsLeft, uPVCRALG::vsRight, left);
    FinishSide(uPVCRALG::vsRight, uPVCRALG::vsLeft, right);
    // resultado (los planetas se destruyen, no se capturan)
    uPVCRALG::pv.gResult.leftDestroyed = false;
    uPVCRALG::pv.gResult.leftCaptured = false;
    uPVCRALG::pv.gResult.rightDestroyed = false;
    uPVCRALG::pv.gResult.rightCaptured = false;
    if (uPVCRALG::pv.m_status[uPVCRALG::vsLeft].r.obj.damage >= 100) {
      uPVCRALG::pv.gResult.leftDestroyed = true;
    } else if (uPVCRALG::pv.m_status[uPVCRALG::vsLeft].r.obj.crew <= 0) {
      uPVCRALG::pv.gResult.leftCaptured = true;
    }
    if (uPVCRALG::pv.m_status[uPVCRALG::vsRight].r.obj.damage >= 100) {
      uPVCRALG::pv.gResult.rightDestroyed = true;
    } else if (!uPVCRALG::pv.m_status[uPVCRALG::vsRight].r.obj.isPlanet && uPVCRALG::pv.m_status[uPVCRALG::vsRight].r.obj.crew <= 0) {
      uPVCRALG::pv.gResult.rightCaptured = true;
    }
    if (uPVCRALG::pv.gResult.leftDestroyed && uPVCRALG::pv.gVis.killObject != nullptr) {
      uPVCRALG::pv.gVis.killObject(uPVCRALG::vsLeft);
    }
    if (uPVCRALG::pv.gResult.rightDestroyed && uPVCRALG::pv.gVis.killObject != nullptr) {
      uPVCRALG::pv.gVis.killObject(uPVCRALG::vsRight);
    }
  }
};
void DoneBattle(uPVCRALG::TVcrObject& left, uPVCRALG::TVcrObject& right) {
  DoneBattle_F f_{left, right};
  f_.run();
}

uPVCRALG::TVcrResult BattleResult() {
  uPVCRALG::TVcrResult BattleResult_r;
  BattleResult_r = uPVCRALG::pv.gResult;
  return BattleResult_r;
}

// --- Accessors de solo lectura (Fase C) ---
i32 VcrTime() {
  i32 VcrTime_r;
  VcrTime_r = uPVCRALG::pv.m_time;
  return VcrTime_r;
}

i32 VcrDistance() {
  i32 VcrDistance_r;
  VcrDistance_r = uPVCRALG::GetDistance();
  return VcrDistance_r;
}

i32 VcrObjectX(uPVCRALG::TVcrSide side) {
  i32 VcrObjectX_r;
  VcrObjectX_r = uPVCRALG::pv.m_status[side].r.m_objectX;
  return VcrObjectX_r;
}

i32 VcrFighterX(uPVCRALG::TVcrSide side, i16 id) {
  i32 VcrFighterX_r;
  VcrFighterX_r = uPVCRALG::pv.m_status[side].r.m_fighterX[id];
  return VcrFighterX_r;
}

i16 VcrFighterStatus(uPVCRALG::TVcrSide side, i16 id) {
  i16 VcrFighterStatus_r;
  VcrFighterStatus_r = uPVCRALG::pv.m_status[side].r.m_fighterStatus[id];
  return VcrFighterStatus_r;
}

i16 VcrActiveFighters(uPVCRALG::TVcrSide side) {
  i16 VcrActiveFighters_r;
  VcrActiveFighters_r = uPVCRALG::pv.m_status[side].r.m_activeFighters;
  return VcrActiveFighters_r;
}

i32 VcrBeamStatus(uPVCRALG::TVcrSide side, i16 id) {
  i32 VcrBeamStatus_r;
  VcrBeamStatus_r = uPVCRALG::pv.m_status[side].r.m_beamStatus[id];
  return VcrBeamStatus_r;
}

i32 VcrLauncherStatus(uPVCRALG::TVcrSide side, i16 id) {
  i32 VcrLauncherStatus_r;
  VcrLauncherStatus_r = uPVCRALG::pv.m_status[side].r.m_launcherStatus[id];
  return VcrLauncherStatus_r;
}

// Des-escalado en vivo, identico al de DoneBattle (AC vs no-AC).
i16 VcrCurShield(uPVCRALG::TVcrSide side) {
  i16 VcrCurShield_r;
  if (uPVCRALG::pv.m_alternativeCombat) {
    VcrCurShield_r = uPVCRALG::DivRound(uPVCRALG::pv.m_status[side].r.shield_scaled, uPVCRALG::pv.m_status[side].f.scale);
  } else {
    VcrCurShield_r = uPVCRALG::pv.m_status[side].r.shield_scaled;
  }
  return VcrCurShield_r;
}

i16 VcrCurDamage(uPVCRALG::TVcrSide side) {
  i32 d;
  i16 VcrCurDamage_r;
  if (uPVCRALG::pv.m_alternativeCombat) {
    d = uPVCRALG::DivRound(uPVCRALG::pv.m_status[side].r.damage_scaled2, (i64)uPVCRALG::pv.m_status[side].f.scale * 100);
  } else {
    d = uPVCRALG::DivRound(uPVCRALG::pv.m_status[side].r.damage_scaled2, 100);
  }
  // Sin tope: PVCR.EXE muestra el valor crudo al destruirse (p.ej. 104 en un
  // planeta o 127 en un Lizard). El destino del objeto lo decide la logica
  // interna (damage_limit_scaled), no este valor mostrado.
  VcrCurDamage_r = d;
  return VcrCurDamage_r;
}

i16 VcrCurCrew(uPVCRALG::TVcrSide side) {
  i16 VcrCurCrew_r;
  if (uPVCRALG::pv.m_alternativeCombat) {
    VcrCurCrew_r = uPVCRALG::DivRound(uPVCRALG::pv.m_status[side].r.crew_scaled2, (i64)uPVCRALG::pv.m_status[side].f.scale * 100);
  } else {
    VcrCurCrew_r = uPVCRALG::DivRound(uPVCRALG::pv.m_status[side].r.crew_scaled2, 100);
  }
  return VcrCurCrew_r;
}

// --- versiones x10 (tenths) para mostrar un decimal como PVCR.EXE. Forma
// des-escalada elegida para evitar overflow de 32 bits en valores altos. ---
i32 VcrCurShieldT(uPVCRALG::TVcrSide side) {
  i32 VcrCurShieldT_r;
  if (uPVCRALG::pv.m_alternativeCombat) {
    VcrCurShieldT_r = uPVCRALG::DivRound((i64)(i32)uPVCRALG::pv.m_status[side].r.shield_scaled * 10, uPVCRALG::pv.m_status[side].f.scale);
  } else {
    VcrCurShieldT_r = (i64)(i32)uPVCRALG::pv.m_status[side].r.shield_scaled * 10;
  }
  return VcrCurShieldT_r;
}

i32 VcrCurDamageT(uPVCRALG::TVcrSide side) {
  i32 d;
  i32 VcrCurDamageT_r;
  if (uPVCRALG::pv.m_alternativeCombat) {
    d = uPVCRALG::DivRound(uPVCRALG::pv.m_status[side].r.damage_scaled2, (i64)uPVCRALG::pv.m_status[side].f.scale * 10);
  } else {
    d = uPVCRALG::DivRound(uPVCRALG::pv.m_status[side].r.damage_scaled2, 10);
  }
  VcrCurDamageT_r = d;
  return VcrCurDamageT_r;
}

i32 VcrCurCrewT(uPVCRALG::TVcrSide side) {
  i32 VcrCurCrewT_r;
  if (uPVCRALG::pv.m_alternativeCombat) {
    VcrCurCrewT_r = uPVCRALG::DivRound(uPVCRALG::pv.m_status[side].r.crew_scaled2, (i64)uPVCRALG::pv.m_status[side].f.scale * 10);
  } else {
    VcrCurCrewT_r = uPVCRALG::DivRound(uPVCRALG::pv.m_status[side].r.crew_scaled2, 10);
  }
  return VcrCurCrewT_r;
}

uPVCRALG::TVcrObject VcrObjInfo(uPVCRALG::TVcrSide side) {
  uPVCRALG::TVcrObject VcrObjInfo_r;
  VcrObjInfo_r = uPVCRALG::pv.m_status[side].r.obj;
  return VcrObjInfo_r;
}

// --- Consulta de estado en curso (modelo entero: des-escala los valores). ---
i16 GetShield(uPVCRALG::TVcrSide side) {
  i16 GetShield_r;
  GetShield_r = uPVCRALG::DivRound(uPVCRALG::pv.m_status[side].r.shield_scaled, uPVCRALG::pv.m_status[side].f.scale);
  return GetShield_r;
}

i16 GetDamage(uPVCRALG::TVcrSide side) {
  i16 GetDamage_r;
  GetDamage_r = uPVCRALG::DivRound(uPVCRALG::pv.m_status[side].r.damage_scaled2, (i64)uPVCRALG::pv.m_status[side].f.scale * 100);
  return GetDamage_r;
}

i16 GetCrew(uPVCRALG::TVcrSide side) {
  i16 GetCrew_r;
  GetCrew_r = uPVCRALG::DivRound(uPVCRALG::pv.m_status[side].r.crew_scaled2, (i64)uPVCRALG::pv.m_status[side].f.scale * 100);
  return GetCrew_r;
}

i16 GetNumTorps(uPVCRALG::TVcrSide side) {
  i16 GetNumTorps_r;
  GetNumTorps_r = uPVCRALG::pv.m_status[side].r.obj.numTorps;
  return GetNumTorps_r;
}

i16 GetNumFighters(uPVCRALG::TVcrSide side) {
  i16 GetNumFighters_r;
  GetNumFighters_r = uPVCRALG::pv.m_status[side].r.obj.numFighters;
  return GetNumFighters_r;
}

i16 GetObjectX(uPVCRALG::TVcrSide side) {
  i16 GetObjectX_r;
  GetObjectX_r = uPVCRALG::pv.m_status[side].r.m_objectX;
  return GetObjectX_r;
}

// ---------------------------------------------------------------------------
// 4.1.71: PHost combat configuration.  From VPA-Linux CONFIG.PAS
// (InitCombatCfgDefaults, ReadCombatKey with GetArray/GetArrayL/GetEMod),
// moved into this unit.  Defaults from PCC2ng hostconfiguration.cpp.
// ---------------------------------------------------------------------------
struct InitCombatCfgDefaults_F {
  void F(uVPAData::IArr11& a, i16 v_) {
    u8 i;
    for (rt::Up f22(i, 1, 11); f22.go; f22.next()) {
      a[i] = v_;
    }
  }
  void FL(uPVCRALG::LArr11& a, i32 v_) {
    u8 i;
    for (rt::Up f23(i, 1, 11); f23.go; f23.next()) {
      a[i] = v_;
    }
  }
  void FE(uPVCRALG::EArr& a) {
    u8 i;
    for (rt::Up f24(i, 1, 10); f24.go; f24.next()) {
      a[i] = 0;
    }
  }
  void run() {
    {
      auto& w3 = uPVCRALG::v.CombatCfg;
      F(w3.BeamHitOdds, 100);
      F(w3.BeamHitBonus, 0);
      F(w3.BeamRechargeRate, 8);
      F(w3.BeamRechargeBonus, 0);
      F(w3.TorpHitOdds, 65);
      F(w3.TorpHitBonus, 0);
      F(w3.TubeRechargeRate, 45);
      F(w3.TubeRechargeBonus, 0);
      F(w3.BayRechargeRate, 52);
      F(w3.BayRechargeBonus, 2);
      F(w3.BayLaunchInterval, 3);
      F(w3.ShieldDamageScaling, 80);
      F(w3.ShieldKillScaling, 0);
      F(w3.HullDamageScaling, 80);
      F(w3.CrewKillScaling, 80);
      F(w3.MaxFightersLaunched, 19);
      F(w3.StrikesPerFighter, 7);
      F(w3.FighterMovementSpeed, 235);
      F(w3.ShipMovementSpeed, 75);
      F(w3.FighterBeamExplosive, 2);
      F(w3.FighterBeamKill, 2);
      FL(w3.FighterFiringRange, 3000);
      F(w3.FighterKillOdds, 20);
      FL(w3.BeamFiringRange, 20000);
      FL(w3.BeamHitFighterRange, 100000);
      F(w3.BeamHitFighterCharge, 500);
      F(w3.BeamHitShipCharge, 600);
      FL(w3.TorpFiringRange, 30000);
      w3.StandoffDistance = 3000;
      w3.FireOnAttackFighters = uAuxF::No;
      w3.PlanetsHaveTubes = uAuxF::No;
      FE(w3.EModBeamHitOdds);
      FE(w3.EModBeamHitBonus);
      FE(w3.EModBeamRechargeRate);
      FE(w3.EModBeamRechargeBonus);
      FE(w3.EModTorpHitOdds);
      FE(w3.EModTorpHitBonus);
      FE(w3.EModTubeRechargeRate);
      FE(w3.EModTubeRechargeBonus);
      FE(w3.EModBayRechargeRate);
      FE(w3.EModBayRechargeBonus);
      FE(w3.EModShieldDamageScaling);
      FE(w3.EModShieldKillScaling);
      FE(w3.EModHullDamageScaling);
      FE(w3.EModCrewKillScaling);
      FE(w3.EModMaxFightersLaunched);
      FE(w3.EModStrikesPerFighter);
      FE(w3.EModFighterMovementSpeed);
      FE(w3.EModFighterBeamExplosive);
      FE(w3.EModFighterBeamKill);
      FE(w3.EModBeamHitFighterCharge);
    }
  }
};
void InitCombatCfgDefaults() {
  InitCombatCfgDefaults_F f_{};
  f_.run();
}

struct PvcrConfigKey_F {
  rt::PStr<255> key;
  rt::PStr<255> val;
  rt::PStr<255> s;
  Bool PvcrConfigKey_r;
  Bool YesNo() {
    Bool YesNo_r;
    uStrF::Trim(s);
    uStrF::Upper(s);
    YesNo_r = ((rt::cmp(rt::sv(s), rt::lit("YES")) == 0 || rt::cmp(rt::sv(s), rt::lit("ON")) == 0) || rt::cmp(rt::sv(s), rt::lit("TRUE")) == 0) || rt::cmp(rt::sv(s), rt::lit("1")) == 0;
    return YesNo_r;
  }
  void GetArray(uVPAData::IArr11& a) {
    u8 i;
    rt::PStr<255> s1;
    for (rt::Up f25(i, 1, 11); f25.go; f25.next()) {
      uStrF::Parse(s, s1, rt::PStr<20>(rt::lit(",")));
      if (s1.len == 0 && i > 1) {
        a[i] = a[i - 1];
      } else {
        a[i] = uStrF::Value(rt::PStr<20>(rt::sv(s1)));
      }
    }
  }
  void GetArrayL(uPVCRALG::LArr11& a) {
    u8 i;
    rt::PStr<255> s1;
    for (rt::Up f26(i, 1, 11); f26.go; f26.next()) {
      uStrF::Parse(s, s1, rt::PStr<20>(rt::lit(",")));
      if (s1.len == 0 && i > 1) {
        a[i] = a[i - 1];
      } else {
        a[i] = uStrF::Value(rt::PStr<20>(rt::sv(s1)));
      }
    }
  }
  void GetEMod(uPVCRALG::EArr& a) {
    u8 i;
    rt::PStr<255> s1;
    for (rt::Up f27(i, 1, 10); f27.go; f27.next()) {
      uStrF::Parse(s, s1, rt::PStr<20>(rt::lit(",")));
      if (s1.len == 0 && i > 1) {
        a[i] = a[i - 1];
      } else {
        a[i] = uStrF::Value(rt::PStr<20>(rt::sv(s1)));
      }
    }
  }
  Bool run() {
    rt::sassign(s, rt::sv(val));
    PvcrConfigKey_r = true;
    {
      auto& w4 = uPVCRALG::v.CombatCfg;
      if (rt::cmp(rt::sv(key), rt::lit("BEAMHITODDS")) == 0) {
        GetArray(w4.BeamHitOdds);
      } else if (rt::cmp(rt::sv(key), rt::lit("BEAMHITBONUS")) == 0) {
        GetArray(w4.BeamHitBonus);
      } else if (rt::cmp(rt::sv(key), rt::lit("BEAMRECHARGERATE")) == 0) {
        GetArray(w4.BeamRechargeRate);
      } else if (rt::cmp(rt::sv(key), rt::lit("BEAMRECHARGEBONUS")) == 0) {
        GetArray(w4.BeamRechargeBonus);
      } else if (rt::cmp(rt::sv(key), rt::lit("TORPHITODDS")) == 0) {
        GetArray(w4.TorpHitOdds);
      } else if (rt::cmp(rt::sv(key), rt::lit("TORPHITBONUS")) == 0) {
        GetArray(w4.TorpHitBonus);
      } else if (rt::cmp(rt::sv(key), rt::lit("TUBERECHARGERATE")) == 0) {
        GetArray(w4.TubeRechargeRate);
      } else if (rt::cmp(rt::sv(key), rt::lit("TUBERECHARGEBONUS")) == 0) {
        GetArray(w4.TubeRechargeBonus);
      } else if (rt::cmp(rt::sv(key), rt::lit("BAYRECHARGERATE")) == 0) {
        GetArray(w4.BayRechargeRate);
      } else if (rt::cmp(rt::sv(key), rt::lit("BAYRECHARGEBONUS")) == 0) {
        GetArray(w4.BayRechargeBonus);
      } else if (rt::cmp(rt::sv(key), rt::lit("BAYLAUNCHINTERVAL")) == 0) {
        GetArray(w4.BayLaunchInterval);
      } else if (rt::cmp(rt::sv(key), rt::lit("SHIELDDAMAGESCALING")) == 0) {
        GetArray(w4.ShieldDamageScaling);
      } else if (rt::cmp(rt::sv(key), rt::lit("SHIELDKILLSCALING")) == 0) {
        GetArray(w4.ShieldKillScaling);
      } else if (rt::cmp(rt::sv(key), rt::lit("HULLDAMAGESCALING")) == 0) {
        GetArray(w4.HullDamageScaling);
      } else if (rt::cmp(rt::sv(key), rt::lit("CREWKILLSCALING")) == 0) {
        GetArray(w4.CrewKillScaling);
      } else if (rt::cmp(rt::sv(key), rt::lit("MAXFIGHTERSLAUNCHED")) == 0) {
        GetArray(w4.MaxFightersLaunched);
      } else if (rt::cmp(rt::sv(key), rt::lit("STRIKESPERFIGHTER")) == 0) {
        GetArray(w4.StrikesPerFighter);
      } else if (rt::cmp(rt::sv(key), rt::lit("FIGHTERMOVEMENTSPEED")) == 0) {
        GetArray(w4.FighterMovementSpeed);
      } else if (rt::cmp(rt::sv(key), rt::lit("FIGHTERBEAMEXPLOSIVE")) == 0) {
        GetArray(w4.FighterBeamExplosive);
      } else if (rt::cmp(rt::sv(key), rt::lit("FIGHTERBEAMKILL")) == 0) {
        GetArray(w4.FighterBeamKill);
      } else if (rt::cmp(rt::sv(key), rt::lit("FIGHTERFIRINGRANGE")) == 0) {
        GetArrayL(w4.FighterFiringRange);
      } else if (rt::cmp(rt::sv(key), rt::lit("FIGHTERKILLODDS")) == 0) {
        GetArray(w4.FighterKillOdds);
      } else if (rt::cmp(rt::sv(key), rt::lit("BEAMFIRINGRANGE")) == 0) {
        GetArrayL(w4.BeamFiringRange);
      } else if (rt::cmp(rt::sv(key), rt::lit("BEAMHITFIGHTERRANGE")) == 0) {
        GetArrayL(w4.BeamHitFighterRange);
      } else if (rt::cmp(rt::sv(key), rt::lit("BEAMHITFIGHTERCHARGE")) == 0) {
        GetArray(w4.BeamHitFighterCharge);
      } else if (rt::cmp(rt::sv(key), rt::lit("BEAMHITSHIPCHARGE")) == 0) {
        GetArray(w4.BeamHitShipCharge);
      } else if (rt::cmp(rt::sv(key), rt::lit("TORPFIRINGRANGE")) == 0) {
        GetArrayL(w4.TorpFiringRange);
      } else if (rt::cmp(rt::sv(key), rt::lit("SHIPMOVEMENTSPEED")) == 0) {
        GetArray(w4.ShipMovementSpeed);
      } else if (rt::cmp(rt::sv(key), rt::lit("STANDOFFDISTANCE")) == 0) {
        w4.StandoffDistance = uStrF::Value(rt::PStr<20>(rt::sv(s)));
      } else if (rt::cmp(rt::sv(key), rt::lit("FIREONATTACKFIGHTERS")) == 0) {
        w4.FireOnAttackFighters = YesNo();
      } else if (rt::cmp(rt::sv(key), rt::lit("PLANETSHAVETUBES")) == 0) {
        w4.PlanetsHaveTubes = YesNo();
      } else if (rt::cmp(rt::sv(key), rt::lit("EMODBEAMHITODDS")) == 0) {
        GetEMod(w4.EModBeamHitOdds);
      } else if (rt::cmp(rt::sv(key), rt::lit("EMODBEAMHITBONUS")) == 0) {
        GetEMod(w4.EModBeamHitBonus);
      } else if (rt::cmp(rt::sv(key), rt::lit("EMODBEAMRECHARGERATE")) == 0) {
        GetEMod(w4.EModBeamRechargeRate);
      } else if (rt::cmp(rt::sv(key), rt::lit("EMODBEAMRECHARGEBONUS")) == 0) {
        GetEMod(w4.EModBeamRechargeBonus);
      } else if (rt::cmp(rt::sv(key), rt::lit("EMODTORPHITODDS")) == 0) {
        GetEMod(w4.EModTorpHitOdds);
      } else if (rt::cmp(rt::sv(key), rt::lit("EMODTORPHITBONUS")) == 0) {
        GetEMod(w4.EModTorpHitBonus);
      } else if (rt::cmp(rt::sv(key), rt::lit("EMODTUBERECHARGERATE")) == 0) {
        GetEMod(w4.EModTubeRechargeRate);
      } else if (rt::cmp(rt::sv(key), rt::lit("EMODTUBERECHARGEBONUS")) == 0) {
        GetEMod(w4.EModTubeRechargeBonus);
      } else if (rt::cmp(rt::sv(key), rt::lit("EMODBAYRECHARGERATE")) == 0) {
        GetEMod(w4.EModBayRechargeRate);
      } else if (rt::cmp(rt::sv(key), rt::lit("EMODBAYRECHARGEBONUS")) == 0) {
        GetEMod(w4.EModBayRechargeBonus);
      } else if (rt::cmp(rt::sv(key), rt::lit("EMODSHIELDDAMAGESCALING")) == 0) {
        GetEMod(w4.EModShieldDamageScaling);
      } else if (rt::cmp(rt::sv(key), rt::lit("EMODSHIELDKILLSCALING")) == 0) {
        GetEMod(w4.EModShieldKillScaling);
      } else if (rt::cmp(rt::sv(key), rt::lit("EMODHULLDAMAGESCALING")) == 0) {
        GetEMod(w4.EModHullDamageScaling);
      } else if (rt::cmp(rt::sv(key), rt::lit("EMODCREWKILLSCALING")) == 0) {
        GetEMod(w4.EModCrewKillScaling);
      } else if (rt::cmp(rt::sv(key), rt::lit("EMODMAXFIGHTERSLAUNCHED")) == 0) {
        GetEMod(w4.EModMaxFightersLaunched);
      } else if (rt::cmp(rt::sv(key), rt::lit("EMODSTRIKESPERFIGHTER")) == 0) {
        GetEMod(w4.EModStrikesPerFighter);
      } else if (rt::cmp(rt::sv(key), rt::lit("EMODFIGHTERMOVEMENTSPEED")) == 0) {
        GetEMod(w4.EModFighterMovementSpeed);
      } else if (rt::cmp(rt::sv(key), rt::lit("EMODFIGHTERBEAMEXPLOSIVE")) == 0) {
        GetEMod(w4.EModFighterBeamExplosive);
      } else if (rt::cmp(rt::sv(key), rt::lit("EMODFIGHTERBEAMKILL")) == 0) {
        GetEMod(w4.EModFighterBeamKill);
      } else if (rt::cmp(rt::sv(key), rt::lit("EMODBEAMHITFIGHTERCHARGE")) == 0) {
        GetEMod(w4.EModBeamHitFighterCharge);
      } else {
        PvcrConfigKey_r = false;
      }
    }
    return PvcrConfigKey_r;
  }
};
Bool PvcrConfigKey(rt::PStr<255> key, rt::PStr<255> val) {
  PvcrConfigKey_F f_{key, val};
  return f_.run();
}

rt::PStr<255> ExpLevelName(i16 lvl) {
  i16 i;
  rt::PStr<255> s;
  rt::PStr<255> ExpLevelName_r;
  rt::sassign(s, rt::sv(uVPAData::c.ExperienceLevelNames));
  while (lvl > 0) {
    i = rt::pos(rt::lit(","), rt::sv(s));
    if (i > 0) {
      rt::del(s, 1, i);
    } else {
      s.len = 0;
    }
    --lvl;
  }
  i = rt::pos(rt::lit(","), rt::sv(s));
  if (i > 0) {
    rt::sassign(s, rt::sv(rt::copy(rt::sv(s), 1, i - 1)));
  }
  uStrF::Trim(s);
  rt::sassign(ExpLevelName_r, rt::sv(s));
  return ExpLevelName_r;
}

void init_() {
  uPVCRALG::InitCombatCfgDefaults();
  // 4.1.71
  uPVCRALG::v.VcrFileCaps = 0;
}

void fini_() {
}
void reset_() {
  rt::reinit(v);
  rt::reinit(pv);
}
}}
