// Part of GodPlanets. First version translated from vpa64/src/vpa/utilext.pas (VPA64 4.1.85); this file is the source now.
#pragma once
#include "rt.h"
#include "TPCompat.h"
#include "AuxF.h"
#include "VPAData.h"
namespace GodPlanet {
namespace uUtilExt {
struct BangRec;
struct XScoreRec;
constexpr int MaxBang = 600;
constexpr int XUfoFirst = 101;
constexpr int XUfoLast = 1000;
constexpr int MaxXScore = 16;
constexpr int MaxExpLevels = 10;
constexpr int bkExplosion = 1;
constexpr int bkMineHit = 2;
constexpr int bkMineField = 53;
constexpr int bkMineHitNew = 58;
#pragma pack(push,1)
struct BangRec {
  i16 x, y;
  i16 kind;
  i16 sid;
  i16 info;
  rt::PStr<20> name;
};
#pragma pack(pop)
static_assert(sizeof(BangRec)==31);
#pragma pack(push,1)
struct XScoreRec {
  i16 id;
  rt::PStr<50> name;
  i16 turnlimit;
  i32 winlimit;
  rt::Arr<i32,1,11> val;
};
#pragma pack(pop)
static_assert(sizeof(XScoreRec)==103);
void UtilXBegin();
void UtilXAddBang(i16 ax, i16 ay, i16 akind, i16 asid, i16 ainfo, const rt::PStr<255>& aname);
void UtilXSetUfo(i16 id, const uVPAData::URec& u);
void UtilXLoadSkore(i16 pl);
i16 UtilXFindScore(i16 aid, Bool create);
void UtilXConfigLine(rt::PStr<255> s, Bool isPHost);
Bool UtilXIsPHost();
rt::PStr<255> StrIf(Bool b, const rt::PStr<255>& a1, const rt::PStr<255>& a2);
i16 ExpLevelFromPoints(i32 pts);
rt::PStr<255> ExpLevelName(i16 lvl);
i16 ExpTurnsUntil(i32 target, i32 pts, i16 growth);
i32 ShipExpPoints(i16 id);
i32 PlanetExpPoints(i16 id);
i16 ShipExpLevelX(i16 id);
i16 PlanetExpLevelX(i16 id);
i16 GetShipExpLevel(i16 id);
i16 GetPlanetExpLevel(i16 id);
i16 PlanetExpGrowth(uVPAData::PRec* p);
rt::PStr<255> ExpNextText(i16 lvl, i32 pts, i16 growth);
rt::PStr<255> ExpInfoLine(i16 lvl, i32 pts, i16 growth);
rt::PStr<255> WormStabilityName(i16 code);
rt::PStr<255> BangKindName(i16 k);
rt::PStr<255> MineQuotaText(i16 owner);
void UtilXScorePage();
Bool UtilXHaveScores();
#pragma pack(push,1)
struct V_ {
  i16 UtilXTurn;
  i16 NumBang;
  rt::Arr<uUtilExt::BangRec,1,600> Bang;
  rt::Arr<uVPAData::URec*,101,1000> XUfo;
  rt::Arr<i16,0,199> WormUfo;
  rt::Arr<i16,0,199> WormBidir;
  rt::Arr<Bool,1,2047> NonExist;
  i16 NumNonExist;
  i16 NumXScore;
  rt::Arr<uUtilExt::XScoreRec,1,16> XScore;
  i32 PALOld;
  i32 PALDecay;
  i32 PALGain;
  i32 PALTotal;
  rt::Arr<i32,1,2047> ShipExpPts;
  rt::Arr<i32,1,2047> PlanetExpPts;
  i16 ShipExpGrowthId;
  i16 ShipExpGrowth;
  rt::PStr<255> LFName;
  Bool LFOpen;
  rt::Arr<i32,1,10> ExpLevelPts;
  i32 ExperienceLimit;
  i16 EPPlanetAging;
  i16 EPPlanetGovernment;
  i16 EPShipIonStorm100MEV;
  i16 EPCombatKillScaling;
  i16 EPCombatDamageScaling;
  rt::Arr<i16,1,10> EPCombatBoostRate;
  rt::Arr<i16,1,10> EPCombatBoostLevel;
  i16 EPRecrewScaling;
  Bool ExactExperienceReports;
};
#pragma pack(pop)
extern V_ v;
void init_(); void fini_(); void reset_();
}}
