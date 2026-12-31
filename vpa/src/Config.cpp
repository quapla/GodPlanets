// Part of GodPlanets. First version translated from vpa64/src/vpa/config.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include <algorithm>
#include <vector>
#include "Config.h"
#include "AuxF.h"
#include "Building.h"
#include "ccFileUtil.h"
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
#include "PVCRALG.h"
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
namespace uConfig {
V_ v;
C_ c;
struct ColorProfile;
constexpr int MaxKLen = 26;
constexpr int Ph73DSR = 1;
constexpr int Ph73MSR = 2;
constexpr int Ph73WMD = 3;
constexpr int Ph73CTW = 4;
constexpr int Ph73WTW = 5;
enum cfgKey : u16 { kcPInfo, kcOPInfo, kcBInfo, kcSInfo, kcIInfo, kcWInfo, kcUInfo, kcmPNeut, kcmIWeak, kcmIMod, kcmIDang, kcmWorm, kcmRoute, kcmTow, kcmTrace, kcmDist, kcMsg, kcMsgHL1, kcMsgHL2, kcMsgHL3, kcProfile, kcRace1, kcRace2, kcRace3, kcRace4, kcRace5, kcRace6, kcRace7, kcRace8, kcRace9, kcRace10, kcRace11, kiAutoScroll, kiStickyMouse, kiLargePlanets, kiPlanetNames, kiSmallFont, kiScreenSaverTime, kiKeepWayPoints, kiAutoUseGravity, kiDullMissions, kiDullMessages, kiDeleteRST, kiScrambleShipNames, kHelpFile, kResFile, kBadVideoOrMouse, kIsMines, kAlchemy, kColFB, kRobFB, kRGA, kSuperRefit, kDetectMine, kHissEffect, kWebMines, kSweepRate, kWebSweepRate, kESBonus, kFedCrew, kGravity, kMaxIncome, kCloakFB, kCloning, kGambling, kChunnel, kTerraformers, kCPDamage, kOneEngTow, kHyperDrive, kNoFuelMove, kGloryDevice, kAntiCloak, kAssault, kAdvRef, kBioScan, kRamScoop, kTax1, kTax2, kTax3, kTax4, kTax5, kTax6, kTax7, kTax8, kTax9, kTax10, kTax11, kMin1, kMin2, kMin3, kMin4, kMin5, kMin6, kMin7, kMin8, kMin9, kMin10, kMin11, kRace1, kRace2, kRace3, kRace4, kRace5, kRace6, kRace7, kRace8, kRace9, kRace10, kRace11, kAcceptData0, kAcceptData1, kAcceptData2, kAcceptData3, kAcceptData4, kAcceptData5, kAcceptData6, kAcceptData7, kAcceptData8, kAcceptData9, kAcceptData10, kAcceptData11, kpIsMines, kpAlchemy, kpColFB, kpRobFB, kpRGA, kpSuperRefit, kpMineScanRange, kpHissEffect, kpWebMines, kpSweepRate, kpIsESBonus, kpESBonus, kpFedCrew, kpGravity, kpGravityRange, kpRoundWells, kpMaxIncome, kpTaxRates, kpMinRates, kpPlayerRace, kpCloakFB, kpCloning, kpCloneCost, kpWormholes, kpWormPower, kpGambling, kpChunnel, kpTerraformers, kpCPDamage, kpOneEngTow, kpNoFuelMove, kpHyperDrive, kpHYPGravity, kpGloryDevice, kpAntiCloak, kpAssault, kpAdvRef, kpBioScan, kpRamScoop, kpTrueHullByRace, kpScoringMethod, kpAccurateFuelModel, kmSize, kmWrap, kmExplMap, kgMasks, kgNone, kgFlag, kgCircle, kgCross, kgSquare, kgRhombe, kgPoint, kgRCircle, kgLine, kgDLine, kgGrave, kgCactus, kgFlag1, kgFlag2, kgFlag3, kgArrow1, kgArrow2, kgArrow3, kgArrow4, kgArrow5, kgArrow6, kgArrow7, kgArrow8, kgNe, kgTr, kgDu, kgMo, kgSkull, kpNativeTaxRate, kpColonistTaxRate, kpMineHitDamageFor100KT, kpWebHitDamageFor100KT, kpUnitsPerTorpRate, kpMaxShipsHissing, kpMineHitOdds, kpWebMineHitOdds, kpMineHitOddsWhenCloakedX10, kpWebSweepRate, kpMineDecayRate, kpWebMineDecayRate, kpWrmTravelDistDivisor, kpWrmTravelWarpSpeed, kpWrmTravelCloaked, kiShowFinalHappy, kiAltWormholes, kpEnableGive, kpEnableRemote, kpAllowExtendedMissions, kpExtMissionsStartAt, kpFreeFighters, kpProductionRate, kpRecycleRate, kpDamageLevelForChunnelFail, kpMinimumChunnelDistance, kpAllowAlliedChunneling, kpExperienceLevelNames, kFont, kpGroundKillFactor, kpGroundDefenseFactor, kpMaxColTempSlope, kpClimateLimitsPopulation, kpClimateDeathRate, kpCrystalsLikeDesert, kpCrystalSinTemp, kpSweepRange, kpWebSweepRange, kpFighterSweepRange, kpFighterSweepRate, kpAllowColoniesSweepWebs, kAssimilationRate, kCrystalDesertAdvantage, kClimateLimitsPopulation, kEatSupplies, kStructureDecay, kSweepRange, kWebSweepRange, kMineDecay, kWebDecay, kiShowMaxPop, kiShowCombatStrength, kpCrystalSinTempBehavior, kpNativeClimateDeathRate, kpRaceGrowthRate, kpStructureDecay, kpAllowAlternativeCombat, kiShowMineTrack, kpNumExperienceLevels, kpStarbaseCost, kpBaseFighterCost, kpFreeFighterCost, kpShipFighterCost, kpMaximumFightersOnBase, kpMaximumDefenseOnBase, kiOptimizeFuel, kiAutoAdjustWarp, kpAllowWraparoundMap, kpWraparoundRectangle, kFF1, kFF2, kFF3, kFF4, kFF5, kFF6, kFF7, kFF8, kFF9, kFF10, kFF11, kVPAExtra, kEPShipAging, kEPShipAlchemy100KT, kEPShipChunnel, kEPShipHyperjump, kEPShipMovement100LY, kEPTrainingScale, kEPAcademyScale, kEPShipBuild10Fighters, kEPShipBuild1000TorpUnits, kUnknown };
using cpptr = uConfig::ColorProfile*;
#pragma pack(push,1)
struct ColorProfile {
  uConfig::ColorProfile* next;
  rt::PStr<12> name;
  uScreen::ColorProf colors;
};
#pragma pack(pop)
static_assert(sizeof(ColorProfile)==25);
void AddColorProfile(uConfig::ColorProfile& cp);
void InitColorProfiles();
void AssignRaceColors(u8 r, rt::PStr<20> s);
void ParseCost(uVPAData::T11Costs& costs, const rt::PStr<255>& s);
void PHostDefaults73();
void PHostFinal73();
Bool PHostKey73(rt::PStr<255> line);
void WriteRConfig();
void ReadMIT();
void FinishColorSetup();
void NuSlots();
#pragma pack(push,1)
struct PV {
  uConfig::ColorProfile* cproot;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  rt::Arr<Char,1,9> VPA_INI = rt::tochars<rt::Arr<Char,1,9>>(rt::lit("VPA64.INI"));
  rt::Arr<Char,1,11> HCONFIG_INI = rt::tochars<rt::Arr<Char,1,11>>(rt::lit("HCONFIG.INI"));
  rt::Arr<Char,1,9> RACES_INI = rt::tochars<rt::Arr<Char,1,9>>(rt::lit("RACES.INI"));
  rt::Arr<Char,1,101> SecNames = rt::tochars<rt::Arr<Char,1,101>>(rt::lit("COLORS MARKERS INTERFACE SYSTEM HCONFIG PHOST RACES DATA MAP MAP  "));
  rt::Arr<rt::Arr<Char,1,100>,1,38> KeyNames = {{rt::tochars<rt::Arr<Char,1,100>>(rt::lit("PLANETINFO OLDPLANETINFO BASEINFO SHIPINFO STORMINFO WORMINFO UFOINFO NEUTRALPLANET WEAKSTORM MODERA")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("TESTORM DANGEROUSSTORM WORMHOLE FLYPATH TOWPATH TRACE DISTLINE MESSAGE HIGHLIGHT/ HIGHLIGHT_ HIGHLIG")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("HT* PROFILE RACECOLOR1 RACECOLOR2 RACECOLOR3 RACECOLOR4 RACECOLOR5 RACECOLOR6 RACECOLOR7 RACECOLOR8 ")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("RACECOLOR9 RACECOLOR10 RACECOLOR11 AUTOSCROLL STICKYMOUSE LARGEPLANETS PLANETNAMES SMALLFONT SCREENS")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("AVERTIME KEEPWAYPOINTS AUTOUSEGRAVITY DULLMISSIONS DULLMESSAGES DELETERST SCRAMBLESHIPNAMES HELPFILE")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit(" RESOURCEFILE BADVIDEOORMOUSE MINES ALCHEMY COLONIALFBUILD ROBOTICFBUILD RGA SUPERREFIT DETECTMINERA")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("NGE HISSEFFECT WEBMINES SWEEPRATE WEBSWEEPRATE ESBONUS FEDCREWBONUS GRAVITYWELLS MAXINCOME CLOAKFUEL")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit(" CLONING GAMBLING CHUNNEL TERRAFORMERS CLOAKPREVENTDAMAGE ONEENGINETOW HYPERDRIVE NOFUELMOVE GLORYDE")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("VICE ANTI-CLOAK IMPERIALASSAULT ADVREFINERY BIOSCANNERS RAMSCOOP TAXRATE1 TAXRATE2 TAXRATE3 TAXRATE4")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit(" TAXRATE5 TAXRATE6 TAXRATE7 TAXRATE8 TAXRATE9 TAXRATE10 TAXRATE11 MININGRATE1 MININGRATE2 MININGRATE")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("3 MININGRATE4 MININGRATE5 MININGRATE6 MININGRATE7 MININGRATE8 MININGRATE9 MININGRATE10 MININGRATE11 ")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("PLAYERRACE1 PLAYERRACE2 PLAYERRACE3 PLAYERRACE4 PLAYERRACE5 PLAYERRACE6 PLAYERRACE7 PLAYERRACE8 PLAY")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("ERRACE9 PLAYERRACE10 PLAYERRACE11 ACCEPTDATA0 ACCEPTDATA1 ACCEPTDATA2 ACCEPTDATA3 ACCEPTDATA4 ACCEPT")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("DATA5 ACCEPTDATA6 ACCEPTDATA7 ACCEPTDATA8 ACCEPTDATA9 ACCEPTDATA10 ACCEPTDATA11 ALLOWMINEFIELDS ALLO")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("WALCHEMY COLONIESBUILDFIGHTERS ROBOTSBUILDFIGHTERS ALLOWREBELGROUNDATTACK ALLOWSUPERREFIT MINESCANRA")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("NGE HISSEFFECTRATE ALLOWWEBMINES MINESWEEPRATE ALLOWENGINESHIELDBONUS ENGINESHIELDBONUSRATE ALLOWFED")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("COMBATBONUS ALLOWGRAVITYWELLS GRAVITYWELLRANGE ROUNDGRAVITYWELLS MAXPLANETARYINCOME RACETAXRATE RACE")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("MININGRATE PLAYERRACE CLOAKFUELBURN ALLOWSHIPCLONING SHIPCLONECOSTRATE ALLOWWORMHOLES WRMENTRYPOWERX")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("100 ALLOWGAMBLINGSHIPS ALLOWCHUNNELING ALLOWSCIENCEMISSIONS DAMAGELEVELFORCLOAKFAIL ALLOWONEENGINETO")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("WING ALLOWNOFUELMOVEMENT ALLOWHYPERWARPS ALLOWHYPERJUMPGRAVWELLS ALLOWGLORYDEVICE ALLOWANTICLOAKSHIP")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("S ALLOWIMPERIALASSAULT ALLOWADVANCEDREFINERY ALLOWBIOSCANNERS RAMSCOOPFUELPERLY MAPTRUEHULLBYPLAYERR")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("ACE SCORINGMETHOD USEACCURATEFUELMODEL SIZE WRAP EXPLORE MASKS MARKNONE FLAG CIRCLE CROSS SQUARE RHO")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("MBE POINT RCIRCLE LINE DLINE GRAVE CACTUS FLAG1 FLAG2 FLAG3 ARROW1 ARROW2 ARROW3 ARROW4 ARROW5 ARROW")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("6 ARROW7 ARROW8 NE TR DU MO SKULL NATIVETAXRATE COLONISTTAXRATE MINEHITDAMAGEFOR100KT WEBHITDAMAGEFO")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("R100KT UNITSPERTORPRATE MAXSHIPSHISSING MINEHITODDS WEBMINEHITODDS MINEHITODDSWHENCLOAKEDX10 WEBMINE")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("SWEEPRATE MINEDECAYRATE WEBMINEDECAYRATE WRMTRAVELDISTDIVISOR WRMTRAVELWARPSPEED WRMTRAVELCLOAKED SH")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("OWFINALHAPPY ALTWORMHOLES CPENABLEGIVE CPENABLEREMOTE ALLOWEXTENDEDMISSIONS EXTMISSIONSSTARTAT FREEF")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("IGHTERS PRODUCTIONRATE RECYCLERATE DAMAGELEVELFORCHUNNELFAIL MINIMUMCHUNNELDISTANCE ALLOWALLIEDCHUNN")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("ELING EXPERIENCELEVELNAMES FONT GROUNDKILLFACTOR GROUNDDEFENSEFACTOR MAXCOLTEMPSLOPE CLIMATELIMITSPO")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("PULATION CLIMATEDEATHRATE CRYSTALSLIKEDESERT CRYSTALSINTEMP MINESWEEPRANGE WEBMINESWEEPRANGE FIGHTER")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("SWEEPRANGE FIGHTERSWEEPRATE ALLOWCOLONIESSWEEPWEBS ASSIMILATIONRATE CRYSTALDESERTADVANTAGE CLIMATELI")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("MITSPOP EATSUPPLIES STRUCTUREDECAY SWEEPRANGE WEBSWEEPRANGE MINEDECAY WEBDECAY SHOWMAXPOP SHOWCOMBAT")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("STRENGTH CRYSTALSINTEMPBEHAVIOR NATIVECLIMATEDEATHRATE RACEGROWTHRATE STRUCTUREDECAYPERTURN ALLOWALT")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("ERNATIVECOMBAT SHOWMINETRACK NUMEXPERIENCELEVELS STARBASECOST BASEFIGHTERCOST FREEFIGHTERCOST SHIPFI")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("GHTERCOST MAXIMUMFIGHTERSONBASE MAXIMUMDEFENSEONBASE OPTIMIZEFUEL AUTOADJUSTWARP ALLOWWRAPAROUNDMAP ")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("WRAPAROUNDRECTANGLE FF1 FF2 FF3 FF4 FF5 FF6 FF7 FF8 FF9 FF10 FF11 VPAEXTRA EPSHIPAGING EPSHIPALCHEMY")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("100KT EPSHIPCHUNNEL EPSHIPHYPERJUMP EPSHIPMOVEMENT100LY EPTRAININGSCALE EPACADEMYSCALE EPSHIPBUILD10")), 
        rt::tochars<rt::Arr<Char,1,100>>(rt::lit("FIGHTERS EPSHIPBUILD1000TORPUNITS                                                                   "))}};
  rt::Set<0,32> Ph73Set = rt::Set<0,32>(rt::mkset({}));
  rt::Arr<rt::PStr<3>,0,1> YNStr = {{rt::PStr<3>(rt::lit("NO")), rt::PStr<3>(rt::lit("YES"))}};
  rt::PStr<5> ParseCost_PConfigCost_Types = rt::PStr<5>(rt::lit("$TDMS"));
};
#pragma pack(pop)
static PC pc;

void AddColorProfile(uConfig::ColorProfile& cp) {
  uConfig::ColorProfile* cpp;
  cpp = uConfig::pv.cproot;
  while (cpp != nullptr && rt::cmp(rt::sv(rt::nn(cpp)->name), rt::sv(cp.name)) != 0) {
    cpp = rt::nn(cpp)->next;
  }
  if (cpp == nullptr) {
    uVPAData::CheckMem((int)sizeof(uConfig::ColorProfile));
    rt::new_(cpp);
    cp.next = uConfig::pv.cproot;
    uConfig::pv.cproot = cpp;
  } else {
    cp.next = rt::nn(cpp)->next;
  }
  (*rt::nn(cpp)) = cp;
}

static Bool RaceAuto[12];
void InitColorProfiles() {
  uConfig::ColorProfile cp;
  uConfig::pv.cproot = nullptr;
  for (Bool& q : RaceAuto) {
    q = uAuxF::Yes;
  }
  rt::sassign(cp.name, rt::lit("OWN"));
  cp.colors[uScreen::_P_] = uptcgraph::LightBlue;
  cp.colors[uScreen::_B_] = uptcgraph::LightCyan;
  cp.colors[uScreen::_S_] = uptcgraph::Green;
  cp.colors[uScreen::_M_] = uptcgraph::Cyan;
  uConfig::AddColorProfile(cp);
  rt::sassign(cp.name, rt::lit("ENEMY"));
  cp.colors[uScreen::_P_] = uptcgraph::Yellow;
  cp.colors[uScreen::_B_] = uptcgraph::LightRed;
  cp.colors[uScreen::_S_] = uptcgraph::LightRed;
  cp.colors[uScreen::_M_] = uptcgraph::Magenta;
  uConfig::AddColorProfile(cp);
  rt::sassign(cp.name, rt::lit("ALLY"));
  cp.colors[uScreen::_P_] = uptcgraph::Magenta;
  cp.colors[uScreen::_B_] = uptcgraph::LightMagenta;
  cp.colors[uScreen::_S_] = uptcgraph::LightGray;
  cp.colors[uScreen::_M_] = uptcgraph::Cyan;
  uConfig::AddColorProfile(cp);
  rt::fill(&uScreen::v.RaceColor, 56, (int)0);
}

// 1.0.34: AUTO in VPA64CLRn.INI: own race OWN, an alliance ALLY, everybody else ENEMY
static uScreen::ColorProf AutoCol[3];                      // OWN, ENEMY, ALLY as VPA64.INI has them
void AssignRaceColors(u8 r, rt::PStr<20> s) {
  uConfig::ColorProfile* cpp;
  uStrF::Trim(rt::as<rt::PStr<255>>(s));
  uStrF::Upper(rt::as<rt::PStr<255>>(s));
  if (r >= 1 && r <= 11) {
    RaceAuto[r] = rt::cmp(rt::sv(s), rt::lit("AUTO")) == 0;
  }
  cpp = uConfig::pv.cproot;
  while (cpp != nullptr && rt::cmp(rt::sv(rt::nn(cpp)->name), rt::sv(s)) != 0) {
    cpp = rt::nn(cpp)->next;
  }
  if (cpp != nullptr) {
    uScreen::v.RaceColor[r] = rt::nn(cpp)->colors;
  }
}

// This function borrowed from PCC, slightly hacked.
void ParseCost(uVPAData::T11Costs& costs, const rt::PStr<255>& s) {
  i16 i;
  i16 j;
  i16 amount;
  i16 race;
  // We accept two formats: cargospecs and PHost format.
  // Cargospec:  123TDM
  // PHost:      T123 D123 M123
  // Therefore, we cannot re-use the ParseCargospec nor
  // ReadBumCommand routines, but that would produce ugly
  // interdependencies anyway.
  amount = 0;
  // Clear this option completely
  rt::fill(&costs, (int)sizeof(uVPAData::T11Costs), (int)0);
  race = 0;
  i = 1;
  while (true) {
    // Skip whitespace
    while (i <= s.len && (s[i] == ' ' || s[i] == 0x09)) {
      ++i;
    }
    if (i > s.len) {
      break;
    }
    // Looking at a cargospec?
    if (s[i] >= '0' && s[i] <= '9') {
      // parse the count
      amount = 0;
      do {
        amount = 10 * amount + s[i] - 48;
        ++i;
      } while (!((i > s.len || s[i] < '0') || s[i] > '9'));
      // now parse the assignments
      while (i <= s.len) {
        j = rt::pos(rt::chs(rt::upcase(s[i])), rt::sv(uConfig::pc.ParseCost_PConfigCost_Types));
        if (j == 0) {
          break;
        }
        rt::as<rt::Arr<rt::Arr<i16,1,5>,0,10>>(costs)[race][j] += amount;
        ++i;
      }
    } else if (s[i] == ',') {
      // Next race
      ++i;
      ++race;
      if (race >= 11) {
        break;
      }
    } else {
      j = rt::pos(rt::chs(rt::upcase(s[i])), rt::sv(uConfig::pc.ParseCost_PConfigCost_Types));
      if (j == 0) {
        break;
      }
      // Looking at a PHost-style assignment
      ++i;
      amount = 0;
      while (i <= s.len && s[i] >= '0' && s[i] <= '9') {
        amount = 10 * amount + s[i] - 48;
        ++i;
      }
      rt::as<rt::Arr<rt::Arr<i16,1,5>,0,10>>(costs)[race][j] += amount;
    }
  }
  // Now, complete arrayized option
  while (race < 10) {
    for (rt::Up f1(i, 1, 5); f1.go; f1.next()) {
      rt::as<rt::Arr<rt::Arr<i16,1,5>,0,10>>(costs)[race + 1][i] = rt::as<rt::Arr<rt::Arr<i16,1,5>,0,10>>(costs)[race][i];
    }
    ++race;
  }
}

struct PHostDefaults73_F {
  void F(uVPAData::IArr11& a, i16 v_) {
    u8 i;
    for (rt::Up f2(i, 1, 11); f2.go; f2.next()) {
      a[i] = v_;
    }
  }
  void run() {
    F(uVPAData::c.pDetectMineRange, 200);
    F(uVPAData::c.pHissEffect, 5);
    F(uVPAData::c.pSweepRate, 4);
    F(uVPAData::c.pWebSweepRate, 3);
    F(uVPAData::c.pESBonus, 0);
    F(uVPAData::c.pMaxIncome, 5000);
    F(uVPAData::c.pCloakFuelBurn, 5);
    F(uVPAData::c.pMineHitOdds, 1);
    F(uVPAData::c.pWebMineHitOdds, 5);
    F(uVPAData::c.pMineHitOddsWhenCloakedX10, 5);
    F(uVPAData::c.pMineDecayRate, 5);
    F(uVPAData::c.pWebMineDecayRate, 5);
    F(uVPAData::c.pRecycleRate, 75);
    F(uVPAData::c.pClimateDeathRate, 10);
    F(uVPAData::c.pSweepRange, 10);
    F(uVPAData::c.pWebSweepRange, 5);
    F(uVPAData::c.pStructureDecay, 1);
    uVPAData::c.AllowPlanetAttacks = uAuxF::Yes;
    uVPAData::c.PlanetsAttackKlingons = uAuxF::No;
    uVPAData::c.PlanetsAttackRebels = uAuxF::No;
    uVPAData::c.AllowESBonusAgainstPlanets = uAuxF::Yes;
    uVPAData::c.AllowRegisteredFunctions = uAuxF::Yes;
    F(uVPAData::c.UseBaseTorpsInCombat, 1);
    F(uVPAData::c.PlanetaryTorpsPerTube, 3);
    F(uVPAData::c.ExtraFighterBays, 0);
    uVPAData::c.ExtraFighterBays[1] = 3;
    F(uVPAData::c.FuelUsagePerFightFor100KT, 0);
    F(uVPAData::c.FuelUsagePerTurnFor100KT, 0);
    F(uVPAData::c.MineOddsWarpBonusX100, 0);
    F(uVPAData::c.CloakMineOddsWarpBonusX100, 0);
    F(uVPAData::c.WebMineOddsWarpBonusX100, 0);
    F(uVPAData::c.MineTravelSafeWarp, 0);
    F(uVPAData::c.CloakedMineTravelSafeWarp, 0);
    F(uVPAData::c.WebMineTravelSafeWarp, 0);
    F(uVPAData::c.ScanRange, 300);
    F(uVPAData::c.SensorRange, 200);
    F(uVPAData::c.DarkSenseRange, 200);
    F(uVPAData::c.WrmScanRange, 100);
    F(uVPAData::c.EModExtraFighterBays, 0);
    F(uVPAData::c.EModEngineShieldBonusRate, 0);
    F(uVPAData::c.EModPlanetaryTorpsPerTube, 0);
    uVPAData::c.DamageLevelForChunnelFail = 100;
    uVPAData::c.MinimumChunnelDistance = 100;
    uVPAData::c.AllowAlliedChunneling = uAuxF::Yes;
    uVPAData::c.AllowAlternativeTowing = uAuxF::No;
    uVPAData::c.TowedShipsBreakFree = uAuxF::No;
    uVPAData::c.AllowTowCloakedShips = uAuxF::No;
    // 4.1.81
    uVPAData::c.TowedShipsCooperate = 255;
    F(uVPAData::c.TowStrengthEngineScale, 1);
    F(uVPAData::c.TowStrengthDistanceScale, 19);
    uVPAData::c.IsESBonus = uAuxF::No;
    uVPAData::c.ESBonus = 0;
    // PHost: AllowEngineShieldBonus = No, EngineShieldBonusRate = 0
    uConfig::pc.Ph73Set = rt::Set<0,32>(rt::mkset({}));
  }
};
void PHostDefaults73() {
  PHostDefaults73_F f_{};
  f_.run();
}

void PHostFinal73() {
  if (!uConfig::pc.Ph73Set.has(uConfig::Ph73DSR)) {
    uVPAData::c.DarkSenseRange = uVPAData::c.SensorRange;
  }
  if (!uConfig::pc.Ph73Set.has(uConfig::Ph73MSR)) {
    uVPAData::c.pDetectMineRange = uVPAData::c.SensorRange;
  }
  if (!uConfig::pc.Ph73Set.has(uConfig::Ph73WMD)) {
    uVPAData::c.pWebMineDecayRate = uVPAData::c.pMineDecayRate;
  }
  if (!uConfig::pc.Ph73Set.has(uConfig::Ph73CTW)) {
    uVPAData::c.CloakedMineTravelSafeWarp = uVPAData::c.MineTravelSafeWarp;
  }
  if (!uConfig::pc.Ph73Set.has(uConfig::Ph73WTW)) {
    uVPAData::c.WebMineTravelSafeWarp = uVPAData::c.MineTravelSafeWarp;
  }
  uVPAData::c.DetectMineRange = uVPAData::PlOwn(uVPAData::c.pDetectMineRange);
  uVPAData::c.HissEffect = uAuxF::Max(0, uAuxF::Min(uVPAData::PlOwn(uVPAData::c.pHissEffect), 255));
  uVPAData::c.SweepRate = uVPAData::PlOwn(uVPAData::c.pSweepRate);
  uVPAData::c.WebSweepRate = uVPAData::PlOwn(uVPAData::c.pWebSweepRate);
  uVPAData::c.ESBonus = uAuxF::Max(0, uAuxF::Min(uVPAData::PlOwn(uVPAData::c.pESBonus), 255));
  uVPAData::c.MaxIncome = uVPAData::PlOwn(uVPAData::c.pMaxIncome);
  uVPAData::c.CloakFuelBurn = uVPAData::PlOwn(uVPAData::c.pCloakFuelBurn);
  uVPAData::c.MineHitOdds = uVPAData::PlOwn(uVPAData::c.pMineHitOdds);
  uVPAData::c.WebMineHitOdds = uVPAData::PlOwn(uVPAData::c.pWebMineHitOdds);
  uVPAData::c.MineHitOddsWhenCloakedX10 = uVPAData::PlOwn(uVPAData::c.pMineHitOddsWhenCloakedX10);
  uVPAData::c.MineDecayRate = uVPAData::PlOwn(uVPAData::c.pMineDecayRate);
  uVPAData::c.WebMineDecayRate = uVPAData::PlOwn(uVPAData::c.pWebMineDecayRate);
  uVPAData::c.RecycleRate = uVPAData::PlOwn(uVPAData::c.pRecycleRate);
  uVPAData::c.ClimateDeathRate = uVPAData::PlOwn(uVPAData::c.pClimateDeathRate);
  uVPAData::c.SweepRange = uVPAData::PlOwn(uVPAData::c.pSweepRange);
  uVPAData::c.WebSweepRange = uVPAData::PlOwn(uVPAData::c.pWebSweepRange);
  uVPAData::c.StructureDecay = uVPAData::PlOwn(uVPAData::c.pStructureDecay);
}

struct PHostKey73_F {
  rt::PStr<255> line;
  rt::PStr<255> key;
  rt::PStr<255> s;
  rt::PStr<255> s1;
  i16 i;
  Bool PHostKey73_r;
  Bool YN(rt::PStr<255> t) {
    Bool YN_r;
    uStrF::Trim(t);
    uStrF::Upper(t);
    YN_r = ((rt::cmp(rt::sv(t), rt::lit("YES")) == 0 || rt::cmp(rt::sv(t), rt::lit("ON")) == 0) || rt::cmp(rt::sv(t), rt::lit("TRUE")) == 0) || rt::cmp(rt::sv(t), rt::lit("1")) == 0;
    return YN_r;
  }
  void GA(uVPAData::IArr11& a) {
    u8 i;
    for (rt::Up f3(i, 1, 11); f3.go; f3.next()) {
      uStrF::Parse(s, s1, rt::PStr<20>(rt::lit(",")));
      if (s1.len == 0 && i > 1) {
        a[i] = a[i - 1];
      } else {
        a[i] = uStrF::Value(rt::PStr<20>(rt::sv(s1)));
      }
    }
  }
  void GB(uVPAData::IArr11& a) {
    u8 i;
    for (rt::Up f4(i, 1, 11); f4.go; f4.next()) {
      uStrF::Parse(s, s1, rt::PStr<20>(rt::lit(",")));
      if (s1.len == 0 && i > 1) {
        a[i] = a[i - 1];
      } else {
        a[i] = uAuxF::IIF(YN(s1), 1, 0);
      }
    }
  }
  Bool run() {
    PHostKey73_r = uAuxF::No;
    i = rt::pos(rt::lit("="), rt::sv(line));
    if (i == 0) {
      return PHostKey73_r;
    }
    rt::sassign(key, rt::sv(rt::copy(rt::sv(line), 1, i - 1)));
    uStrF::Trim(key);
    uStrF::Upper(key);
    rt::sassign(s, rt::sv(rt::copy(rt::sv(line), i + 1, 255)));
    i = rt::pos(rt::lit("#"), rt::sv(s));
    if (i != 0) {
      rt::sassign(s, rt::sv(rt::copy(rt::sv(s), 1, i - 1)));
    }
    uStrF::Trim(s);
    PHostKey73_r = uAuxF::Yes;
    if (rt::cmp(rt::sv(key), rt::lit("MINESCANRANGE")) == 0) {
      GA(uVPAData::c.pDetectMineRange);
      uVPAData::c.DetectMineRange = uVPAData::PlOwn(uVPAData::c.pDetectMineRange);
      rt::incl(uConfig::pc.Ph73Set, uConfig::Ph73MSR);
    } else if (rt::cmp(rt::sv(key), rt::lit("HISSEFFECTRATE")) == 0) {
      GA(uVPAData::c.pHissEffect);
      uVPAData::c.HissEffect = uAuxF::Max(0, uAuxF::Min(uVPAData::PlOwn(uVPAData::c.pHissEffect), 255));
    } else if (rt::cmp(rt::sv(key), rt::lit("MINESWEEPRATE")) == 0) {
      GA(uVPAData::c.pSweepRate);
      uVPAData::c.SweepRate = uVPAData::PlOwn(uVPAData::c.pSweepRate);
    } else if (rt::cmp(rt::sv(key), rt::lit("WEBMINESWEEPRATE")) == 0) {
      GA(uVPAData::c.pWebSweepRate);
      uVPAData::c.WebSweepRate = uVPAData::PlOwn(uVPAData::c.pWebSweepRate);
    } else if (rt::cmp(rt::sv(key), rt::lit("ENGINESHIELDBONUSRATE")) == 0) {
      GA(uVPAData::c.pESBonus);
      uVPAData::c.ESBonus = uAuxF::Max(0, uAuxF::Min(uVPAData::PlOwn(uVPAData::c.pESBonus), 255));
    } else if (rt::cmp(rt::sv(key), rt::lit("MAXPLANETARYINCOME")) == 0) {
      GA(uVPAData::c.pMaxIncome);
      uVPAData::c.MaxIncome = uVPAData::PlOwn(uVPAData::c.pMaxIncome);
    } else if (rt::cmp(rt::sv(key), rt::lit("CLOAKFUELBURN")) == 0) {
      GA(uVPAData::c.pCloakFuelBurn);
      uVPAData::c.CloakFuelBurn = uVPAData::PlOwn(uVPAData::c.pCloakFuelBurn);
    } else if (rt::cmp(rt::sv(key), rt::lit("MINEHITODDS")) == 0) {
      GA(uVPAData::c.pMineHitOdds);
      uVPAData::c.MineHitOdds = uVPAData::PlOwn(uVPAData::c.pMineHitOdds);
    } else if (rt::cmp(rt::sv(key), rt::lit("WEBMINEHITODDS")) == 0) {
      GA(uVPAData::c.pWebMineHitOdds);
      uVPAData::c.WebMineHitOdds = uVPAData::PlOwn(uVPAData::c.pWebMineHitOdds);
    } else if (rt::cmp(rt::sv(key), rt::lit("MINEHITODDSWHENCLOAKEDX10")) == 0) {
      GA(uVPAData::c.pMineHitOddsWhenCloakedX10);
      uVPAData::c.MineHitOddsWhenCloakedX10 = uVPAData::PlOwn(uVPAData::c.pMineHitOddsWhenCloakedX10);
    } else if (rt::cmp(rt::sv(key), rt::lit("MINEDECAYRATE")) == 0) {
      GA(uVPAData::c.pMineDecayRate);
      uVPAData::c.MineDecayRate = uVPAData::PlOwn(uVPAData::c.pMineDecayRate);
    } else if (rt::cmp(rt::sv(key), rt::lit("WEBMINEDECAYRATE")) == 0) {
      GA(uVPAData::c.pWebMineDecayRate);
      uVPAData::c.WebMineDecayRate = uVPAData::PlOwn(uVPAData::c.pWebMineDecayRate);
      rt::incl(uConfig::pc.Ph73Set, uConfig::Ph73WMD);
    } else if (rt::cmp(rt::sv(key), rt::lit("RECYCLERATE")) == 0) {
      GA(uVPAData::c.pRecycleRate);
      uVPAData::c.RecycleRate = uVPAData::PlOwn(uVPAData::c.pRecycleRate);
    } else if (rt::cmp(rt::sv(key), rt::lit("CLIMATEDEATHRATE")) == 0) {
      GA(uVPAData::c.pClimateDeathRate);
      uVPAData::c.ClimateDeathRate = uVPAData::PlOwn(uVPAData::c.pClimateDeathRate);
    } else if (rt::cmp(rt::sv(key), rt::lit("MINESWEEPRANGE")) == 0) {
      GA(uVPAData::c.pSweepRange);
      uVPAData::c.SweepRange = uVPAData::PlOwn(uVPAData::c.pSweepRange);
    } else if (rt::cmp(rt::sv(key), rt::lit("WEBMINESWEEPRANGE")) == 0) {
      GA(uVPAData::c.pWebSweepRange);
      uVPAData::c.WebSweepRange = uVPAData::PlOwn(uVPAData::c.pWebSweepRange);
    } else if (rt::cmp(rt::sv(key), rt::lit("IONSTORMSHIDEMINES")) == 0) {
      uVPAData::c.IonStormsHideMines = YN(s);
    } else if (rt::cmp(rt::sv(key), rt::lit("STRUCTUREDECAYPERTURN")) == 0) {
      GA(uVPAData::c.pStructureDecay);
      uVPAData::c.StructureDecay = uVPAData::PlOwn(uVPAData::c.pStructureDecay);
    } else if (rt::cmp(rt::sv(key), rt::lit("ALLOWPLANETATTACKS")) == 0) {
      uVPAData::c.AllowPlanetAttacks = YN(s);
    } else if (rt::cmp(rt::sv(key), rt::lit("PLANETSATTACKKLINGONS")) == 0) {
      uVPAData::c.PlanetsAttackKlingons = YN(s);
    } else if (rt::cmp(rt::sv(key), rt::lit("PLANETSATTACKREBELS")) == 0) {
      uVPAData::c.PlanetsAttackRebels = YN(s);
    } else if (rt::cmp(rt::sv(key), rt::lit("ALLOWESBONUSAGAINSTPLANETS")) == 0) {
      uVPAData::c.AllowESBonusAgainstPlanets = YN(s);
    } else if (rt::cmp(rt::sv(key), rt::lit("ALLOWREGISTEREDFUNCTIONS")) == 0) {
      uVPAData::c.AllowRegisteredFunctions = YN(s);
    } else if (rt::cmp(rt::sv(key), rt::lit("ALLOWBUILDFIGHTERS")) == 0) {
      GB(uVPAData::c.AllowBuildFighters);      // 1.0.31
    } else if (rt::cmp(rt::sv(key), rt::lit("USEBASETORPSINCOMBAT")) == 0) {
      GB(uVPAData::c.UseBaseTorpsInCombat);
    } else if (rt::cmp(rt::sv(key), rt::lit("PLANETARYTORPSPERTUBE")) == 0) {
      GA(uVPAData::c.PlanetaryTorpsPerTube);
    } else if (rt::cmp(rt::sv(key), rt::lit("EXTRAFIGHTERBAYS")) == 0) {
      GA(uVPAData::c.ExtraFighterBays);
    } else if (rt::cmp(rt::sv(key), rt::lit("FUELUSAGEPERFIGHTFOR100KT")) == 0) {
      GA(uVPAData::c.FuelUsagePerFightFor100KT);
    } else if (rt::cmp(rt::sv(key), rt::lit("FUELUSAGEPERTURNFOR100KT")) == 0) {
      GA(uVPAData::c.FuelUsagePerTurnFor100KT);
    } else if (rt::cmp(rt::sv(key), rt::lit("MINEODDSWARPBONUSX100")) == 0) {
      GA(uVPAData::c.MineOddsWarpBonusX100);
    } else if (rt::cmp(rt::sv(key), rt::lit("CLOAKMINEODDSWARPBONUSX100")) == 0) {
      GA(uVPAData::c.CloakMineOddsWarpBonusX100);
    } else if (rt::cmp(rt::sv(key), rt::lit("WEBMINEODDSWARPBONUSX100")) == 0) {
      GA(uVPAData::c.WebMineOddsWarpBonusX100);
    } else if (rt::cmp(rt::sv(key), rt::lit("MINETRAVELSAFEWARP")) == 0) {
      GA(uVPAData::c.MineTravelSafeWarp);
    } else if (rt::cmp(rt::sv(key), rt::lit("CLOAKEDMINETRAVELSAFEWARP")) == 0) {
      GA(uVPAData::c.CloakedMineTravelSafeWarp);
      rt::incl(uConfig::pc.Ph73Set, uConfig::Ph73CTW);
    } else if (rt::cmp(rt::sv(key), rt::lit("WEBMINETRAVELSAFEWARP")) == 0) {
      GA(uVPAData::c.WebMineTravelSafeWarp);
      rt::incl(uConfig::pc.Ph73Set, uConfig::Ph73WTW);
    } else if (rt::cmp(rt::sv(key), rt::lit("SCANRANGE")) == 0) {
      GA(uVPAData::c.ScanRange);
    } else if (rt::cmp(rt::sv(key), rt::lit("SENSORRANGE")) == 0) {
      GA(uVPAData::c.SensorRange);
    } else if (rt::cmp(rt::sv(key), rt::lit("DARKSENSERANGE")) == 0) {
      GA(uVPAData::c.DarkSenseRange);
      rt::incl(uConfig::pc.Ph73Set, uConfig::Ph73DSR);
    } else if (rt::cmp(rt::sv(key), rt::lit("WRMSCANRANGE")) == 0) {
      GA(uVPAData::c.WrmScanRange);
    } else if (rt::cmp(rt::sv(key), rt::lit("EMODEXTRAFIGHTERBAYS")) == 0) {
      GA(uVPAData::c.EModExtraFighterBays);
    } else if (rt::cmp(rt::sv(key), rt::lit("EMODENGINESHIELDBONUSRATE")) == 0) {
      GA(uVPAData::c.EModEngineShieldBonusRate);
    } else if (rt::cmp(rt::sv(key), rt::lit("EMODPLANETARYTORPSPERTUBE")) == 0) {
      GA(uVPAData::c.EModPlanetaryTorpsPerTube);
    } else if (rt::cmp(rt::sv(key), rt::lit("ALLOWALTERNATIVETOWING")) == 0) {
      uVPAData::c.AllowAlternativeTowing = YN(s);
    } else if (rt::cmp(rt::sv(key), rt::lit("TOWEDSHIPSBREAKFREE")) == 0) {
      uVPAData::c.TowedShipsBreakFree = YN(s);
    } else if (rt::cmp(rt::sv(key), rt::lit("ALLOWTOWCLOAKEDSHIPS")) == 0) {
      uVPAData::c.AllowTowCloakedShips = YN(s);
    } else if (rt::cmp(rt::sv(key), rt::lit("TOWSTRENGTHENGINESCALE")) == 0) {
      GA(uVPAData::c.TowStrengthEngineScale);
    } else if (rt::cmp(rt::sv(key), rt::lit("TOWSTRENGTHDISTANCESCALE")) == 0) {
      GA(uVPAData::c.TowStrengthDistanceScale);
    } else if (rt::cmp(rt::sv(key), rt::lit("TOWEDSHIPSCOOPERATE")) == 0) {
      uStrF::Upper(s);
      if (rt::cmp(rt::sv(s), rt::lit("ALLIES")) == 0 || rt::cmp(rt::sv(s), rt::lit("2")) == 0) {
        uVPAData::c.TowedShipsCooperate = 2;
      } else {
        uVPAData::c.TowedShipsCooperate = uAuxF::IIF(YN(s), 1, 0);
      }
    } else {
      PHostKey73_r = uAuxF::No;
    }
    return PHostKey73_r;
  }
};
Bool PHostKey73(rt::PStr<255> line) {
  PHostKey73_F f_{line};
  return f_.run();
}

struct ReadConfigFile_F {
  rt::PStr<79> fnm;
  uConfig::cfgSec sec;
  rt::Text f;
  rt::PStr<255> s;
  rt::PStr<255> s1;
  u8 i;
  u8 j;
  uConfig::cfgKey key;
  uVPAData::MarkType mark;
  Bool ReadConfigFile_r;
  Bool YesNo() {
    Bool YesNo_r;
    uStrF::Trim(s);
    uStrF::Upper(s);
    YesNo_r = ((((rt::cmp(rt::sv(s), rt::lit("YES")) == 0 || rt::cmp(rt::sv(s), rt::lit("ON")) == 0) || rt::cmp(rt::sv(s), rt::lit("RULEZ")) == 0) || rt::cmp(rt::sv(s), rt::lit("EXTERNAL")) == 0) || rt::cmp(rt::sv(s), rt::lit("ALLIES")) == 0) || rt::cmp(rt::sv(s), rt::lit("TRUE")) == 0;
    return YesNo_r;
  }
  void GetArray(uVPAData::IArr11& a) {
    u8 i;
    for (rt::Up f5(i, 1, 11); f5.go; f5.next()) {
      uStrF::Parse(s, s1, rt::PStr<20>(rt::lit(",")));
      if (rt::as<u8>(s1) == 0 && i > 1) {
        a[i] = a[i - 1];
      } else {
        a[i] = uStrF::Value(rt::PStr<20>(rt::sv(s1)));
      }
    }
  }
  void GetWraparoundRectangle() {
    u8 i;
    rt::Arr<i16,1,4> xy;
    for (rt::Up f6(i, 1, 4); f6.go; f6.next()) {
      uStrF::Parse(s, s1, rt::PStr<20>(rt::lit(",")));
      if (rt::as<u8>(s1) == 0 && i > 1) {
        xy[i] = xy[i - 1];
      } else {
        xy[i] = uStrF::Value(rt::PStr<20>(rt::sv(s1)));
      }
    }
    uScreen::c.MapSize = xy[3] - xy[1];
    if ((xy[1] != xy[2] || xy[3] != xy[4]) || xy[1] + xy[3] != 4000) {
      rt::writeln(rt::Output, {rt::fs(rt::lit("\015\012This game uses a WraparoundRectangle not supported by VPA.\015\012")), rt::fs(rt::lit("  WraparoundRectangle=")), rt::fi(xy[1]), rt::fs(rt::lit(",")), rt::fi(xy[2]), rt::fs(rt::lit(",")), rt::fi(xy[3]), rt::fs(rt::lit(",")), rt::fi(xy[4]), rt::fs(rt::lit("\015\012")), rt::fs(rt::lit("VPA only supports square maps centered at (2000,2000).\015\012")), rt::fs(rt::lit("Map display will be wrong.\015\012"))});
      uVPAData::c.GPause = uAuxF::Yes;
    }
  }
  void GetColorProfile() {
    uConfig::ColorProfile cp;
    uStrF::Parse(s, s1, rt::PStr<20>(rt::lit(",")));
    uStrF::Upper(s1);
    rt::sassign(cp.name, rt::sv(s1));
    uStrF::Parse(s, s1, rt::PStr<20>(rt::lit(",")));
    cp.colors[uScreen::_P_] = uStrF::Value(rt::PStr<20>(rt::sv(s1)));
    uStrF::Parse(s, s1, rt::PStr<20>(rt::lit(",")));
    cp.colors[uScreen::_B_] = uStrF::Value(rt::PStr<20>(rt::sv(s1)));
    uStrF::Parse(s, s1, rt::PStr<20>(rt::lit(",")));
    cp.colors[uScreen::_S_] = uStrF::Value(rt::PStr<20>(rt::sv(s1)));
    uStrF::Parse(s, s1, rt::PStr<20>(rt::lit(",")));
    cp.colors[uScreen::_M_] = uStrF::Value(rt::PStr<20>(rt::sv(s1)));
    uConfig::AddColorProfile(cp);
  }
  Bool run() {
    ReadConfigFile_r = uAuxF::No;
    rt::assign(f, rt::sv(fnm));
    rt::reset(f);
    if (rt::ioresult() != 0) {
      return ReadConfigFile_r;
    }
    rt::writeln(rt::Output, {rt::fs(rt::lit("Reading ")), rt::fs(rt::sv(fnm)), rt::fs(rt::lit("..."))});
    while (!rt::eof(f)) {
      rt::rd(f, s); rt::readln(f);
      if (rt::pos(rt::lit("\012"), rt::sv(s)) != 0) {
        rt::writeln(rt::Output, {rt::fs(rt::lit("\015\012\007!!! Attention !!!\015\012")), rt::fs(rt::lit("The file ")), rt::fs(rt::sv(fnm)), rt::fs(rt::lit(" is a UNIX-style text file!\015\012")), rt::fs(rt::lit("Its format is not readable for most non-UNIX programs, including VPA.\015\012")), rt::fs(rt::lit("The contents of this file are ignored.\015\012")), rt::fs(rt::lit("Please provide a DOS-style version of this file.\015\012"))});
        uVPAData::c.GPause = uAuxF::Yes;
      }
      uStrF::Trim(s);
      if (rt::as<u8>(s) == 0 || rt::in(s[1], {{';',';'}, {'#','#'}})) {
        continue;
      }
      if (sec == uConfig::sPHOST && uVPAData::c.PHOST && !uVPAData::v.Addon.NU && uConfig::PHostKey73(s)) {
        continue;
      }
      // 4.1.73: PHost keys per player
      uUtilExt::UtilXConfigLine(s, sec == uConfig::sPHOST);
      // 4.1.73: A3 - ExperienceLevels, EPPlanetAging ... (not consumed)
      if (uExtFeat::ExtFeatReadConfigFileHook(s, sec)) {
        continue;
      }
      if ((s[1] == '[' && s[rt::as<u8>(s)] == ']') || s[1] == '%') {
        // pconfig.src can have sections delimited with %KEYWORD
        if (s[1] != '%') {
          --rt::as<u8>(s);
        }
        rt::del(s, 1, 1);
        uStrF::Trim(s);
        uStrF::Upper(s);
        if (rt::cmp(rt::sv(s), rt::lit("PCONFIG")) == 0) {
          rt::sassign(s, rt::lit("PHOST"));
        }
        // 4.1.73: PHost writes % PCONFIG too
        sec = (uConfig::cfgSec)uStrF::ItemPos(s, (void*)&uConfig::pc.SecNames);
        if (sec == uConfig::sFreeCISReg) {
          uStrF::StrSubst(s, rt::PStr<20>(rt::lit("_")), rt::PStr<20>(rt::lit(" ")));
          rt::writeln(rt::Output, {rt::fs(rt::sv(s))});
          uVPAData::c.RegVPA = uAuxF::Yes;
        }
      } else if (sec < uConfig::sUnknown) {
        i = rt::pos(rt::lit("="), rt::sv(s));
        if (i == 0) {
          continue;
        }
        rt::sassign(s1, rt::sv(rt::copy(rt::sv(s), 1, i - 1)));
        uStrF::Trim(s1);
        uStrF::Upper(s1);
        rt::del(s, 1, i);
        uStrF::LTrim(s);
        i = rt::pos(rt::lit("#"), rt::sv(s));
        if (i != 0) {
          s[0] = (Char)(i - 1);
          uStrF::Trim(s);
        }
        if (rt::cmp(rt::sv(s1), rt::lit("CRYSTALSPREFERDESERTS")) == 0) {
          rt::sassign(s1, rt::lit("CRYSTALSLIKEDESERT"));
        }
        // 4.1.73: PHost's name of the key
        key = (uConfig::cfgKey)uStrF::ItemPos(s1, (void*)&uConfig::pc.KeyNames);
        if (key < uConfig::kUnknown) {
          switch (sec) {
          case uConfig::sColor: {
            switch (key) {
            case uConfig::kcPInfo ... uConfig::kcMsgHL3: {
              rt::as<rt::Arr<u8,0,1>>(uScreen::c.cPInfo)[(int)key] = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kcProfile: {
              GetColorProfile();
              break;
            }
            case uConfig::kcRace1 ... uConfig::kcRace11: {
              uConfig::AssignRaceColors((int)key - 21 + 1, rt::PStr<20>(rt::sv(s)));
              break;
            }
            }
            break;
          }
          case uConfig::sMarkers: {
            mark = (uVPAData::MarkType)((int)key - 168);
            if (!rt::empty(s) && rt::in(mark, {{uVPAData::mrkNone,uVPAData::mrkSkull}})) {
              while (s.len < 15) {
                rt::sassign(s, rt::cat(rt::sv(s), rt::chs(s[s.len])));
              }
              // 15 colors
              rt::sassign(uVPAData::v.MarkGroup[mark], rt::sv(s));
            } else if (key == uConfig::kgMasks) {
              while (!rt::empty(s)) {
                uStrF::Parse(s, s1, rt::PStr<20>(rt::lit(",")));
                if (uVPAData::v.LastMarkMask < uVPAData::MarkMaskMax) {
                  ++uVPAData::v.LastMarkMask;
                  rt::sassign(uVPAData::v.MarkMask[uVPAData::v.LastMarkMask], rt::sv(s1));
                }
              }
            }
            break;
          }
          case uConfig::sInterface: {
            switch (key) {
            case uConfig::kiAutoScroll: {
              uScreen::c.AutoScroll = YesNo();
              break;
            }
            case uConfig::kiStickyMouse: {
              uScreen::c.StickyMouse = YesNo();
              break;
            }
            case uConfig::kiLargePlanets: {
              uScreen::c.LargePlanets = YesNo();
              break;
            }
            case uConfig::kiPlanetNames: {
              uScreen::c.PlanetNames = YesNo();
              break;
            }
            case uConfig::kiSmallFont: {
              uScreen::c.UseSmallFont = YesNo();
              break;
            }
            case uConfig::kiScreenSaverTime: {
              uScreen::c.ScreenSaverTime = (i64)uStrF::Value(rt::PStr<20>(rt::sv(s))) * 60 * 18;
              break;
            }
            case uConfig::kiKeepWayPoints: {
              uVPAInit::c.KeepWayPoints = YesNo();
              break;
            }
            case uConfig::kiAutoUseGravity: {
              uScreen::c.AutoUseGravity = YesNo();
              break;
            }
            case uConfig::kiDullMissions: {
              uScreen::c.DullMissions = YesNo();
              break;
            }
            case uConfig::kiDullMessages: {
              uMessages::c.BlankDeadRaces = !YesNo();
              break;
            }
            case uConfig::kiOptimizeFuel: {
              uConfig::c.OptimizeFuel = YesNo();
              break;
            }
            case uConfig::kiAutoAdjustWarp: {
              uConfig::c.AutoAdjustWarp = YesNo();
              break;
            }
            case uConfig::kiDeleteRST: {
              uRST_TRN::c.DeleteRST = YesNo();
              break;
            }
            case uConfig::kiScrambleShipNames: {
              uRST_TRN::c.ScrambleShipNames = YesNo();
              break;
            }
            case uConfig::kiShowFinalHappy: {
              uScreen::c.ShowFinalHappy = YesNo();
              break;
            }
            case uConfig::kiAltWormholes: {
              uScreen::c.AltWormholes = YesNo();
              break;
            }
            case uConfig::kiShowMaxPop: {
              uScreen::c.ShowMaxPop = YesNo();
              break;
            }
            case uConfig::kiShowCombatStrength: {
              uScreen::c.ShowCombatStrength = YesNo();
              break;
            }
            case uConfig::kiShowMineTrack: {
              uScreen::c.ShowMineTrack = YesNo();
              break;
            }
            }
            break;
          }
          case uConfig::sSystem: {
            switch (key) {
            case uConfig::kHelpFile: {
              uStrF::Trim(s);
              rt::sassign(uScreen::c.HelpName, rt::sv(uTPCompat::V64(rt::PStr<255>(rt::lit("")), s)));
              break;
            }
            // 4.0a5
            case uConfig::kResFile: {
              uStrF::Trim(s);
              rt::sassign(uScreen::c.ResName, rt::sv(s));
              break;
            }
            case uConfig::kBadVideoOrMouse: {
              uScreen::c.BadVideoOrMouse = YesNo();
              break;
            }
            case uConfig::kFont: {
              uStrF::Trim(s);
              rt::sassign(uScreen::c.FontName, rt::sv(s));
              break;
            }
            }
            break;
          }
          case uConfig::sConfig: {
            switch (key) {
            case uConfig::kIsMines: {
              uVPAData::c.IsMines = YesNo();
              break;
            }
            case uConfig::kAlchemy: {
              uVPAData::c.Alchemy = YesNo();
              break;
            }
            case uConfig::kColFB: {
              uVPAData::c.ColFBuild = YesNo();
              break;
            }
            case uConfig::kRobFB: {
              uVPAData::c.RobFBuild = YesNo();
              break;
            }
            case uConfig::kRGA: {
              uVPAData::c.RGA = YesNo();
              break;
            }
            case uConfig::kSuperRefit: {
              uVPAData::c.SuperRefit = YesNo();
              break;
            }
            case uConfig::kDetectMine: {
              uVPAData::c.DetectMineRange = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kHissEffect: {
              uVPAData::c.HissEffect = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kWebMines: {
              uVPAData::c.WebMines = YesNo();
              break;
            }
            case uConfig::kSweepRate: {
              uVPAData::c.SweepRate = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kWebSweepRate: {
              uVPAData::c.WebSweepRate = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kSweepRange: {
              uVPAData::c.SweepRange = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kWebSweepRange: {
              uVPAData::c.WebSweepRange = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kESBonus: {
              uVPAData::c.ESBonus = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kFedCrew: {
              uVPAData::c.FedCrew = YesNo();
              break;
            }
            case uConfig::kGravity: {
              uVPAData::c.Gravity = YesNo();
              break;
            }
            case uConfig::kMaxIncome: {
              uVPAData::c.MaxIncome = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kCloakFB: {
              uVPAData::c.CloakFuelBurn = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kCloning: {
              uVPAData::c.Cloning = YesNo();
              break;
            }
            case uConfig::kGambling: {
              uVPAData::c.Gambling = YesNo();
              break;
            }
            case uConfig::kChunnel: {
              uVPAData::c.Chunnel = YesNo();
              break;
            }
            case uConfig::kTerraformers: {
              uVPAData::c.Terraformers = YesNo();
              break;
            }
            case uConfig::kCPDamage: {
              uVPAData::c.CloakPreventDamage = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kOneEngTow: {
              uVPAData::c.OneEngineTow = YesNo();
              break;
            }
            case uConfig::kNoFuelMove: {
              uVPAData::c.NoFuelMove = YesNo();
              break;
            }
            case uConfig::kHyperDrive: {
              uVPAData::c.HyperDrive = YesNo();
              break;
            }
            case uConfig::kGloryDevice: {
              uVPAData::c.GloryDevice = YesNo();
              break;
            }
            case uConfig::kAntiCloak: {
              uVPAData::c.AntiCloak = YesNo();
              break;
            }
            case uConfig::kAssault: {
              uVPAData::c.ImperialAssault = YesNo();
              break;
            }
            case uConfig::kAdvRef: {
              uVPAData::c.AdvancedRefinery = YesNo();
              break;
            }
            case uConfig::kBioScan: {
              uVPAData::c.BioScanners = YesNo();
              break;
            }
            case uConfig::kRamScoop: {
              uVPAData::c.RamScoop = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kTax1 ... uConfig::kTax11: {
              uVPAData::c.TaxRate[(int)key - 77 + 1] = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kMin1 ... uConfig::kMin11: {
              uVPAData::c.MinRate[(int)key - 88 + 1] = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kAssimilationRate: {
              uVPAData::c.AssimilationRate = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kCrystalDesertAdvantage: {
              uVPAData::c.CrystalsLikeDesert = YesNo();
              break;
            }
            case uConfig::kClimateLimitsPopulation: {
              uVPAData::c.ClimateLimitsPopulation = YesNo();
              break;
            }
            case uConfig::kpClimateDeathRate: {
              uVPAData::c.ClimateDeathRate = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kEatSupplies: {
              uVPAData::c.OverpopulationEatsSupplies = YesNo();
              break;
            }
            case uConfig::kStructureDecay: {
              uVPAData::c.StructureDecay = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kMineDecay: {
              uVPAData::c.MineDecayRate = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kWebDecay: {
              uVPAData::c.WebMineDecayRate = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kVPAExtra: {
              uVPAData::c.VPAExtra = YesNo();
              break;
            }
            case uConfig::kFF1 ... uConfig::kFF11: {
              uVPAData::c.FreeFighters[(int)key - 265 + 1] = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            }
            break;
          }
          case uConfig::sPHOST: {
            switch (key) {
            case uConfig::kpIsMines: {
              uVPAData::c.IsMines = YesNo();
              break;
            }
            case uConfig::kpAlchemy: {
              uVPAData::c.Alchemy = YesNo();
              break;
            }
            case uConfig::kpColFB: {
              uVPAData::c.ColFBuild = YesNo();
              break;
            }
            case uConfig::kpRobFB: {
              uVPAData::c.RobFBuild = YesNo();
              break;
            }
            case uConfig::kpRGA: {
              uVPAData::c.RGA = YesNo();
              break;
            }
            case uConfig::kpSuperRefit: {
              uVPAData::c.SuperRefit = YesNo();
              break;
            }
            case uConfig::kpMineScanRange: {
              uVPAData::c.DetectMineRange = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpHissEffect: {
              uVPAData::c.HissEffect = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpMaxShipsHissing: {
              uVPAData::c.MaxShipsHissing = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpWebMines: {
              uVPAData::c.WebMines = YesNo();
              break;
            }
            case uConfig::kpSweepRate: {
              uVPAData::c.SweepRate = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpWebSweepRate: {
              uVPAData::c.WebSweepRate = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpUnitsPerTorpRate: {
              GetArray(uVPAData::c.UnitsPerTorpRate);
              break;
            }
            case uConfig::kpMineHitOdds: {
              uVPAData::c.MineHitOdds = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpWebMineHitOdds: {
              uVPAData::c.WebMineHitOdds = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpMineHitOddsWhenCloakedX10: {
              uVPAData::c.MineHitOddsWhenCloakedX10 = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpMineDecayRate: {
              uVPAData::c.MineDecayRate = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpWebMineDecayRate: {
              uVPAData::c.WebMineDecayRate = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpMineHitDamageFor100KT: {
              uVPAData::c.MineHitDamageFor100KT = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpWebHitDamageFor100KT: {
              uVPAData::c.WebHitDamageFor100KT = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpIsESBonus: {
              uVPAData::c.IsESBonus = YesNo();
              break;
            }
            case uConfig::kpESBonus: {
              uVPAData::c.ESBonus = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpFedCrew: {
              uVPAData::c.FedCrew = YesNo();
              break;
            }
            case uConfig::kpGravity: {
              uVPAData::c.Gravity = YesNo();
              break;
            }
            case uConfig::kpGravityRange: {
              uVPAData::c.GravityRange = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpRoundWells: {
              uVPAData::c.RoundWells = YesNo();
              break;
            }
            case uConfig::kpMaxIncome: {
              uVPAData::c.MaxIncome = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpTaxRates: {
              GetArray(uVPAData::c.TaxRate);
              break;
            }
            case uConfig::kpNativeTaxRate: {
              GetArray(uVPAData::c.TaxNRate);
              break;
            }
            case uConfig::kpColonistTaxRate: {
              GetArray(uVPAData::c.TaxCRate);
              break;
            }
            case uConfig::kpMinRates: {
              GetArray(uVPAData::c.MinRate);
              break;
            }
            case uConfig::kpPlayerRace: {
              GetArray(rt::as<uVPAData::IArr11>(uVPAData::c.Race));
              break;
            }
            case uConfig::kpCloakFB: {
              uVPAData::c.CloakFuelBurn = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpCloning: {
              uVPAData::c.Cloning = YesNo();
              break;
            }
            case uConfig::kpCloneCost: {
              GetArray(uVPAData::c.CloneCost);
              break;
            }
            case uConfig::kpWormholes: {
              uVPAData::c.Wormholes = YesNo();
              break;
            }
            case uConfig::kpWormPower: {
              uVPAData::c.WormPower = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpWrmTravelDistDivisor: {
              uVPAData::c.WrmTravelDistDivisor = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpWrmTravelWarpSpeed: {
              uVPAData::c.WrmTravelWarpSpeed = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpWrmTravelCloaked: {
              uVPAData::c.WrmTravelCloaked = YesNo();
              break;
            }
            case uConfig::kpGambling: {
              uVPAData::c.Gambling = YesNo();
              break;
            }
            case uConfig::kpChunnel: {
              uVPAData::c.Chunnel = YesNo();
              break;
            }
            case uConfig::kpTerraformers: {
              uVPAData::c.Terraformers = YesNo();
              break;
            }
            case uConfig::kpCPDamage: {
              uVPAData::c.CloakPreventDamage = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpOneEngTow: {
              uVPAData::c.OneEngineTow = YesNo();
              break;
            }
            case uConfig::kpNoFuelMove: {
              uVPAData::c.NoFuelMove = YesNo();
              break;
            }
            case uConfig::kpHyperDrive: {
              uVPAData::c.HyperDrive = YesNo();
              break;
            }
            case uConfig::kpHYPGravity: {
              uVPAData::c.HYPGravity = YesNo();
              break;
            }
            case uConfig::kpGloryDevice: {
              uVPAData::c.GloryDevice = YesNo();
              break;
            }
            case uConfig::kpAntiCloak: {
              uVPAData::c.AntiCloak = YesNo();
              break;
            }
            case uConfig::kpAssault: {
              uVPAData::c.ImperialAssault = YesNo();
              break;
            }
            case uConfig::kpAdvRef: {
              uVPAData::c.AdvancedRefinery = YesNo();
              break;
            }
            case uConfig::kpBioScan: {
              uVPAData::c.BioScanners = YesNo();
              break;
            }
            case uConfig::kpRamScoop: {
              uVPAData::c.RamScoop = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpTrueHullByRace: {
              uVPAData::c.TrueHullByRace = YesNo();
              break;
            }
            case uConfig::kpScoringMethod: {
              uStrF::Upper(s);
              if (rt::cmp(rt::sv(s), rt::lit("NONE")) == 0) {
                uMessages::c.BlankDeadRaces = uAuxF::No;
              }
              break;
            }
            case uConfig::kpAccurateFuelModel: {
              uVPAData::c.AccurateFuelModel = YesNo();
              break;
            }
            case uConfig::kpEnableGive: {
              uVPAData::c.EnableGive = YesNo();
              break;
            }
            case uConfig::kpEnableRemote: {
              uVPAData::c.EnableRemote = YesNo();
              break;
            }
            case uConfig::kpAllowExtendedMissions: {
              uVPAData::c.AllowExtendedMissions = YesNo();
              break;
            }
            case uConfig::kpExtMissionsStartAt: {
              uVPAData::c.ExtMissionsStartAt = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpFreeFighters: {
              GetArray(uVPAData::c.FreeFighters);
              break;
            }
            case uConfig::kpProductionRate: {
              GetArray(uVPAData::c.ProductionRate);
              break;
            }
            case uConfig::kpRecycleRate: {
              uVPAData::c.RecycleRate = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpDamageLevelForChunnelFail: {
              uVPAData::c.DamageLevelForChunnelFail = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpMinimumChunnelDistance: {
              uVPAData::c.MinimumChunnelDistance = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpAllowAlliedChunneling: {
              uVPAData::c.AllowAlliedChunneling = YesNo();
              break;
            }
            case uConfig::kpExperienceLevelNames: {
              rt::sassign(uVPAData::c.ExperienceLevelNames, rt::sv(s));
              break;
            }
            case uConfig::kpGroundKillFactor: {
              GetArray(uVPAData::c.GroundKillFactor);
              break;
            }
            case uConfig::kpGroundDefenseFactor: {
              GetArray(uVPAData::c.GroundDefenseFactor);
              break;
            }
            case uConfig::kpMaxColTempSlope: {
              uVPAData::c.MaxColTempSlope = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpClimateLimitsPopulation: {
              uVPAData::c.ClimateLimitsPopulation = YesNo();
              break;
            }
            case uConfig::kpClimateDeathRate: {
              uVPAData::c.ClimateDeathRate = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpCrystalsLikeDesert: {
              uVPAData::c.CrystalsLikeDesert = YesNo();
              break;
            }
            case uConfig::kpCrystalSinTemp: {
              uVPAData::c.CrystalSinTemp = YesNo();
              break;
            }
            case uConfig::kpSweepRange: {
              uVPAData::c.SweepRange = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpWebSweepRange: {
              uVPAData::c.WebSweepRange = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpFighterSweepRange: {
              GetArray(uVPAData::c.FighterSweepRange);
              break;
            }
            case uConfig::kpFighterSweepRate: {
              GetArray(uVPAData::c.FighterSweepRate);
              break;
            }
            case uConfig::kpAllowColoniesSweepWebs: {
              uVPAData::c.AllowColoniesSweepWebs = YesNo();
              break;
            }
            case uConfig::kpCrystalSinTempBehavior: {
              uVPAData::c.CrystalSinTemp = YesNo();
              break;
            }
            case uConfig::kpNativeClimateDeathRate: {
              uVPAData::c.NativeClimateDeathRate = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpRaceGrowthRate: {
              GetArray(uVPAData::c.RaceGrowthRate);
              break;
            }
            case uConfig::kpStructureDecay: {
              uVPAData::c.StructureDecay = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kpAllowAlternativeCombat: {
              uVPAData::c.AllowAlternativeCombat = YesNo();
              break;
            }
            case uConfig::kpNumExperienceLevels: {
              uVPAData::c.NumExperienceLevels = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kEPShipAging: {
              uVPAData::c.EPShipAging = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kEPShipAlchemy100KT: {
              uVPAData::c.EPShipAlchemy100KT = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kEPShipChunnel: {
              uVPAData::c.EPShipChunnel = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kEPShipHyperjump: {
              uVPAData::c.EPShipHyperjump = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kEPShipMovement100LY: {
              uVPAData::c.EPShipMovement100LY = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              break;
            }
            case uConfig::kEPTrainingScale: {
              GetArray(uVPAData::c.EPTrainingScale);
              break;
            }
            case uConfig::kEPAcademyScale: {
              GetArray(uVPAData::c.EPAcademyScale);
              break;
            }
            case uConfig::kEPShipBuild10Fighters: {
              GetArray(uVPAData::c.EPShipBuild10Fighters);     // 1.0.31: one value for each player
              break;
            }
            case uConfig::kEPShipBuild1000TorpUnits: {
              GetArray(uVPAData::c.EPShipBuild1000TorpUnits);     // 1.0.31: one value for each player
              break;
            }
            case uConfig::kpStarbaseCost: {
              uConfig::ParseCost(uVPAData::v.StarbaseCost, s);
              uVPAData::c.StarbaseCostSet = uAuxF::Yes;
              break;
            }
            case uConfig::kpFreeFighterCost: {
              uConfig::ParseCost(uVPAData::v.FreeFighterCost, s);
              uVPAData::c.FreeFighterCostSet = uAuxF::Yes;
              break;
            }
            case uConfig::kpBaseFighterCost: {
              uConfig::ParseCost(uVPAData::v.BaseFighterCost, s);
              uVPAData::c.BaseFighterCostSet = uAuxF::Yes;
              break;
            }
            case uConfig::kpShipFighterCost: {
              uConfig::ParseCost(uVPAData::v.ShipFighterCost, s);
              uVPAData::c.ShipFighterCostSet = uAuxF::Yes;
              break;
            }
            case uConfig::kpMaximumFightersOnBase: {
              GetArray(uVPAData::c.MaximumFightersOnBase);
              break;
            }
            case uConfig::kpMaximumDefenseOnBase: {
              GetArray(uVPAData::c.MaximumDefenseOnBase);
              break;
            }
            // Wrap parameters: pconfig.src is always read after map.ini, so it
            // overrides its parameters, which is just what we need.
            // - map.ini is read in ReadConfig1
            // - pconfig.src is read in ReadConfig2, which is called by ReadData
            // - pconfig.src is possibly read again in ReadMessages, called by ReadData
            // MapInit is called after ReadConfig2, but not after ReadMessages,
            // causing this to break when someone changes map geometry via a
            // pconfig.src file transfer.
            case uConfig::kpAllowWraparoundMap: {
              uScreen::c.MapWrap = YesNo();
              break;
            }
            case uConfig::kpWraparoundRectangle: {
              GetWraparoundRectangle();
              break;
            }
            }
            break;
          }
          case uConfig::sRace: {
            switch (key) {
            case uConfig::kRace1 ... uConfig::kRace11: {
              i = uStrF::Value(rt::PStr<20>(rt::sv(s)));
              if (rt::in(i, {{1,11}})) {
                uVPAData::c.Race[(int)key - 99 + 1] = i;
              }
              break;
            }
            }
            break;
          }
          case uConfig::sData: {
            switch (key) {
            case uConfig::kAcceptData0 ... uConfig::kAcceptData11: {
              uMessages::c.AcceptData[(int)key - 110] = YesNo();
              break;
            }
            }
            break;
          }
          case uConfig::sMap: {
            switch (key) {
            case uConfig::kmSize: {
              uScreen::c.MapSize = uAuxF::Min(uAuxF::Max(uStrF::Value(rt::PStr<20>(rt::sv(s))), 500), 4000);
              break;
            }
            // 4.0: smallest map size, not the planet count
            case uConfig::kmWrap: {
              uScreen::c.MapWrap = YesNo();
              break;
            }
            case uConfig::kmExplMap: {
              uScreen::c.ExplMap = YesNo();
              break;
            }
            }
            break;
          }
          }
        } else if (sec == uConfig::sPHOST) {
          uPVCRALG::PvcrConfigKey(s1, s);
        }
      }
    }
    rt::close(f);
    ReadConfigFile_r = uAuxF::Yes;
    return ReadConfigFile_r;
  }
};
Bool ReadConfigFile(rt::PStr<79> fnm, uConfig::cfgSec sec) {
  ReadConfigFile_F f_{fnm, sec};
  return f_.run();
}

void WriteHConfig() {
  rt::Text f;
  rt::PStr<6> s;
  rt::PStr<26> s1;
  uConfig::cfgKey key;
  rt::assign(f, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uConfig::pc.HCONFIG_INI)));
  rt::writeln(rt::Output, {rt::fs(rt::lit("Writing ")), rt::fs(rt::sv(uVPAData::c.addir)), rt::fs(rt::sv(uConfig::pc.HCONFIG_INI)), rt::fs(rt::lit("..."))});
  rt::rewrite(f);
  if (rt::ioresult() != 0) {
    return;
  }
  for (rt::Up f7(key, uConfig::kIsMines, uConfig::kUnknown); f7.go; f7.next()) {
    s.len = 0;
    switch (key) {
    case uConfig::kIsMines: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.IsMines]));
      break;
    }
    case uConfig::kAlchemy: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.Alchemy]));
      break;
    }
    case uConfig::kColFB: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.ColFBuild]));
      break;
    }
    case uConfig::kRobFB: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.RobFBuild]));
      break;
    }
    case uConfig::kRGA: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.RGA]));
      break;
    }
    case uConfig::kSuperRefit: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.SuperRefit]));
      break;
    }
    case uConfig::kDetectMine: {
      rt::str(rt::fi(uVPAData::c.DetectMineRange), s);
      break;
    }
    case uConfig::kHissEffect: {
      rt::str(rt::fi(uVPAData::c.HissEffect), s);
      break;
    }
    case uConfig::kWebMines: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.WebMines]));
      break;
    }
    case uConfig::kSweepRate: {
      rt::str(rt::fi(uVPAData::c.SweepRate), s);
      break;
    }
    case uConfig::kWebSweepRate: {
      rt::str(rt::fi(uVPAData::c.WebSweepRate), s);
      break;
    }
    case uConfig::kSweepRange: {
      rt::str(rt::fi(uVPAData::c.SweepRange), s);
      break;
    }
    case uConfig::kWebSweepRange: {
      rt::str(rt::fi(uVPAData::c.WebSweepRange), s);
      break;
    }
    case uConfig::kESBonus: {
      rt::str(rt::fi(uVPAData::c.ESBonus), s);
      break;
    }
    case uConfig::kFedCrew: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.FedCrew]));
      break;
    }
    case uConfig::kGravity: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.Gravity]));
      break;
    }
    case uConfig::kMaxIncome: {
      rt::str(rt::fi(uVPAData::c.MaxIncome), s);
      break;
    }
    case uConfig::kCloakFB: {
      rt::str(rt::fi(uVPAData::c.CloakFuelBurn), s);
      break;
    }
    case uConfig::kCloning: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.Cloning]));
      break;
    }
    case uConfig::kGambling: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.Gambling]));
      break;
    }
    case uConfig::kChunnel: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.Chunnel]));
      break;
    }
    case uConfig::kTerraformers: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.Terraformers]));
      break;
    }
    case uConfig::kCPDamage: {
      rt::str(rt::fi(uVPAData::c.CloakPreventDamage), s);
      break;
    }
    case uConfig::kOneEngTow: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.OneEngineTow]));
      break;
    }
    case uConfig::kNoFuelMove: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.NoFuelMove]));
      break;
    }
    case uConfig::kHyperDrive: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.HyperDrive]));
      break;
    }
    case uConfig::kGloryDevice: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.GloryDevice]));
      break;
    }
    case uConfig::kAntiCloak: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.AntiCloak]));
      break;
    }
    case uConfig::kAssault: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.ImperialAssault]));
      break;
    }
    case uConfig::kAdvRef: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.AdvancedRefinery]));
      break;
    }
    case uConfig::kBioScan: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.BioScanners]));
      break;
    }
    case uConfig::kRamScoop: {
      rt::str(rt::fi(uVPAData::c.RamScoop), s);
      break;
    }
    case uConfig::kTax1 ... uConfig::kTax11: {
      rt::str(rt::fi(uVPAData::c.TaxRate[(int)key - 77 + 1]), s);
      break;
    }
    case uConfig::kMin1 ... uConfig::kMin11: {
      rt::str(rt::fi(uVPAData::c.MinRate[(int)key - 88 + 1]), s);
      break;
    }
    case uConfig::kAssimilationRate: {
      rt::str(rt::fi(uVPAData::c.AssimilationRate), s);
      break;
    }
    case uConfig::kCrystalDesertAdvantage: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.CrystalsLikeDesert]));
      break;
    }
    case uConfig::kClimateLimitsPopulation: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.ClimateLimitsPopulation]));
      break;
    }
    case uConfig::kpClimateDeathRate: {
      rt::str(rt::fi(uVPAData::c.ClimateDeathRate), s);
      break;
    }
    case uConfig::kEatSupplies: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.OverpopulationEatsSupplies]));
      break;
    }
    case uConfig::kStructureDecay: {
      rt::str(rt::fi(uVPAData::c.StructureDecay), s);
      break;
    }
    case uConfig::kMineDecay: {
      rt::str(rt::fi(uVPAData::c.MineDecayRate), s);
      break;
    }
    case uConfig::kWebDecay: {
      rt::str(rt::fi(uVPAData::c.WebMineDecayRate), s);
      break;
    }
    case uConfig::kVPAExtra: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uVPAData::c.VPAExtra]));
      break;
    }
    case uConfig::kFF1 ... uConfig::kFF11: {
      rt::str(rt::fi(uVPAData::c.FreeFighters[(int)key - 265 + 1]), s);
      break;
    }
    }
    if (s.len > 0) {
      uStrF::ItemStr((void*)&uConfig::pc.KeyNames, (u16)key, rt::as<rt::PStr<255>>(s1));
      uStrF::RPad(rt::as<rt::PStr<255>>(s1), uConfig::MaxKLen);
      rt::writeln(f, {rt::fs(rt::sv(s1)), rt::fs(rt::lit(" = ")), rt::fs(rt::sv(s))});
    }
  }
  rt::close(f);
  uConfig::c.HConfChg = uAuxF::No;
}

void WriteDConfig() {
  rt::Text f;
  rt::PStr<6> s;
  rt::PStr<26> s1;
  uConfig::cfgKey key;
  rt::assign(f, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uConfig::v.VPADATA_INI)));
  rt::reset(f);
  if (rt::ioresult() == 0) {
    rt::close(f);
    return;
  }
  rt::writeln(rt::Output, {rt::fs(rt::lit("Writing ")), rt::fs(rt::sv(uVPAData::c.addir)), rt::fs(rt::sv(uConfig::v.VPADATA_INI)), rt::fs(rt::lit("..."))});
  rt::rewrite(f);
  if (rt::ioresult() != 0) {
    return;
  }
  for (rt::Up f8(key, uConfig::kAcceptData0, uConfig::kAcceptData11); f8.go; f8.next()) {
    switch (key) {
    case uConfig::kAcceptData0 ... uConfig::kAcceptData11: {
      rt::sassign(s, rt::sv(uConfig::pc.YNStr[uMessages::c.AcceptData[(int)key - 110]]));
      break;
    }
    }
    uStrF::ItemStr((void*)&uConfig::pc.KeyNames, (u16)key, rt::as<rt::PStr<255>>(s1));
    uStrF::RPad(rt::as<rt::PStr<255>>(s1), uConfig::MaxKLen);
    rt::writeln(f, {rt::fs(rt::sv(s1)), rt::fs(rt::lit(" = ")), rt::fs(rt::sv(s))});
  }
  rt::close(f);
}

void WriteRConfig() {
  rt::Text f;
  u8 i;
  rt::PStr<26> s;
  rt::assign(f, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uConfig::pc.RACES_INI)));
  rt::reset(f);
  if (rt::ioresult() == 0) {
    rt::close(f);
    return;
  }
  rt::writeln(rt::Output, {rt::fs(rt::lit("Writing ")), rt::fs(rt::sv(uVPAData::c.addir)), rt::fs(rt::sv(uConfig::pc.RACES_INI)), rt::fs(rt::lit("..."))});
  rt::rewrite(f);
  if (rt::ioresult() != 0) {
    return;
  }
  for (rt::Up f9(i, 1, 11); f9.go; f9.next()) {
    uStrF::ItemStr((void*)&uConfig::pc.KeyNames, 99 + i - 1, rt::as<rt::PStr<255>>(s));
    rt::writeln(f, {rt::fs(rt::sv(s)), rt::fs(rt::lit(" = ")), rt::fi(uVPAData::c.Race[i])});
  }
  rt::close(f);
}

struct ReadMIT_F {
  rt::Text f;
  rt::PStr<255> s;
  rt::PStr<20> s1;
  uVPAData::MITmisn* m;
  uVPAData::MITmisn* m1;
  i16 n;
  static constexpr int AllR = 8190;
  void NuMission(i16 num, rt::PStr<20> nm, u16 races, rt::PStr<20> ina, rt::PStr<20> tna) {
    rt::new_(m);
    rt::nn(m)->next = nullptr;
    if (uVPAData::c.MIT == nullptr) {
      uVPAData::c.MIT = m;
    } else {
      rt::nn(m1)->next = m;
    }
    m1 = m;
    rt::nn(m)->mission = num;
    rt::nn(m)->param = races;
    rt::sassign(rt::nn(m)->name, rt::sv(nm));
    rt::sassign(rt::nn(m)->iname, rt::sv(ina));
    rt::sassign(rt::nn(m)->tname, rt::sv(tna));
    if (ina[0] != 0x00) {
      rt::nn(m)->param = rt::nn(m)->param | uVPAData::MIT_I;
    }
    if (tna[0] != 0x00) {
      rt::nn(m)->param = rt::nn(m)->param | uVPAData::MIT_T;
    }
  }
  void run() {
    m1 = nullptr;
    if (uVPAData::v.Addon.NU) {
      NuMission(16, rt::PStr<20>(rt::lit("Repair Ship")), AllR, rt::PStr<20>(rt::lit("Ship")), rt::PStr<20>(rt::lit("")));
      NuMission(17, rt::PStr<20>(rt::lit("Destroy Planet")), AllR, rt::PStr<20>(rt::lit("")), rt::PStr<20>(rt::lit("")));
      NuMission(18, rt::PStr<20>(rt::lit("Tantrum")), AllR, rt::PStr<20>(rt::lit("")), rt::PStr<20>(rt::lit("")));
      NuMission(19, rt::PStr<20>(rt::lit("Send Fighters")), AllR, rt::PStr<20>(rt::lit("Target")), rt::PStr<20>(rt::lit("")));
      NuMission(20, rt::PStr<20>(rt::lit("Recv Fighters")), AllR, rt::PStr<20>(rt::lit("")), rt::PStr<20>(rt::lit("")));
      NuMission(21, rt::PStr<20>(rt::lit("Cloak+Intercpt")), AllR, rt::PStr<20>(rt::lit("Ship")), rt::PStr<20>(rt::lit("")));
      NuMission(22, rt::PStr<20>(rt::lit("Push Minefield")), AllR, rt::PStr<20>(rt::lit("")), rt::PStr<20>(rt::lit("")));
      NuMission(23, rt::PStr<20>(rt::lit("Pull Minefield")), AllR, rt::PStr<20>(rt::lit("")), rt::PStr<20>(rt::lit("")));
      NuMission(24, rt::PStr<20>(rt::lit("Enter Wormhole")), AllR, rt::PStr<20>(rt::lit("")), rt::PStr<20>(rt::lit("")));
      NuMission(25, rt::PStr<20>(rt::lit("Load Artifact")), AllR, rt::PStr<20>(rt::lit("")), rt::PStr<20>(rt::lit("Artifact")));
      NuMission(26, rt::PStr<20>(rt::lit("Xfer Artifact")), AllR, rt::PStr<20>(rt::lit("Target")), rt::PStr<20>(rt::lit("Artifact")));
      NuMission(27, rt::PStr<20>(rt::lit("Build Robots")), AllR, rt::PStr<20>(rt::lit("")), rt::PStr<20>(rt::lit("")));
      NuMission(28, rt::PStr<20>(rt::lit("Hide in Well")), AllR, rt::PStr<20>(rt::lit("")), rt::PStr<20>(rt::lit("")));
      NuMission(29, rt::PStr<20>(rt::lit("Hidden Mines")), AllR, rt::PStr<20>(rt::lit("")), rt::PStr<20>(rt::lit("")));
      NuMission(30, rt::PStr<20>(rt::lit("Call to Hive")), AllR, rt::PStr<20>(rt::lit("")), rt::PStr<20>(rt::lit("")));
      NuMission(31, rt::PStr<20>(rt::lit("Stack Ships")), AllR, rt::PStr<20>(rt::lit("Ship")), rt::PStr<20>(rt::lit("")));
      NuMission(32, rt::PStr<20>(rt::lit("Send Money")), AllR, rt::PStr<20>(rt::lit("")), rt::PStr<20>(rt::lit("")));
      NuMission(33, rt::PStr<20>(rt::lit("Receive Money")), AllR, rt::PStr<20>(rt::lit("")), rt::PStr<20>(rt::lit("")));
      NuMission(34, rt::PStr<20>(rt::lit("Interdict")), AllR, rt::PStr<20>(rt::lit("")), rt::PStr<20>(rt::lit("")));
      NuMission(35, rt::PStr<20>(rt::lit("Build Ftrs")), AllR, rt::PStr<20>(rt::lit("")), rt::PStr<20>(rt::lit("")));
    }
    if (uVPAData::v.Addon.NU) {
      rt::sassign(s, rt::lit("NU-MISSION.INI"));
    } else {
      rt::sassign(s, rt::lit("MISSION.INI"));
    }
    // 4.0a12: was MISSION.NU
    rt::assign(f, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(s)));
    rt::reset(f);
    if (rt::ioresult() != 0 && uVPAData::v.Addon.NU) {
      // the old name still works
      rt::sassign(s, rt::lit("MISSION.NU"));
      rt::assign(f, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(s)));
      rt::reset(f);
    }
    if (rt::ioresult() != 0) {
      return;
    }
    rt::writeln(rt::Output, {rt::fs(rt::cat(rt::lit("Reading "), rt::sv(s), rt::lit("...")))});
    while (!rt::eof(f)) {
      rt::rd(f, s); rt::readln(f);
      n = uStrF::Value(rt::PStr<20>(rt::sv(rt::copy(rt::sv(s), 1, 3))));
      if ((n >= 20 || (uVPAData::v.Addon.NU && n >= 16)) && n <= 999) {
        // 4.0a8: planets.nu missions start at 16
        m = uVPAData::c.MIT;
        // 4.0a11: a line of the file replaces the built-in entry
        while (m != nullptr && rt::nn(m)->mission != n) {
          m = rt::nn(m)->next;
        }
        if (m == nullptr) {
          rt::new_(m);
          rt::nn(m)->next = nullptr;
          if (uVPAData::c.MIT == nullptr) {
            uVPAData::c.MIT = m;
          } else {
            rt::nn(m1)->next = m;
          }
          m1 = m;
        }
        rt::nn(m)->mission = n;
        rt::del(s, 1, 3);
        uStrF::Trim(s);
        n = rt::pos(rt::lit("/"), rt::sv(s));
        if (n == 0) {
          rt::nn(m)->param = 4094;
        } else {
          rt::sassign(s1, rt::sv(rt::copy(rt::sv(s), n + 1, 20)));
          rt::as<u8>(s) = n - 1;
          uStrF::Upper(rt::as<rt::PStr<255>>(s1));
          rt::nn(m)->param = 0;
          for (rt::Up f10(n, 1, 11); f10.go; f10.next()) {
            if (rt::pos(rt::sv(rt::copy(rt::lit("123456789AB"), n, 1)), rt::sv(s1)) != 0) {
              rt::nn(m)->param = rt::nn(m)->param | rt::shls(1, n);
            }
          }
        }
        n = rt::pos(rt::lit("*"), rt::sv(s));
        if (n != 0) {
          rt::nn(m)->param = rt::nn(m)->param | uVPAData::MIT_I;
          rt::del(s, n, 1);
        }
        n = rt::pos(rt::lit("#"), rt::sv(s));
        if (n != 0) {
          rt::nn(m)->param = rt::nn(m)->param | uVPAData::MIT_T;
          rt::del(s, n, 1);
        }
        rt::sassign(rt::nn(m)->name, rt::sv(s));
        n = rt::pos(rt::lit("("), rt::sv(rt::nn(m)->name));
        if (n > 0) {
          rt::nn(m)->name[0] = (Char)(n - 1);
          uStrF::Trim(rt::as<rt::PStr<255>>(rt::nn(m)->name));
        }
        rt::nn(m)->iname.len = 0;
        rt::nn(m)->tname.len = 0;
        n = rt::pos(rt::lit("I:"), rt::sv(s));
        if (n == 0) {
          n = rt::pos(rt::lit("i:"), rt::sv(s));
        }
        if (n > 0) {
          rt::sassign(s1, rt::sv(rt::copy(rt::sv(s), n + 2, 20)));
          uStrF::Parse(rt::as<rt::PStr<255>>(s1), rt::as<rt::PStr<255>>(rt::nn(m)->iname), rt::PStr<20>(rt::lit(" )\011")));
        }
        n = rt::pos(rt::lit("T:"), rt::sv(s));
        if (n == 0) {
          n = rt::pos(rt::lit("t:"), rt::sv(s));
        }
        if (n > 0) {
          rt::sassign(s1, rt::sv(rt::copy(rt::sv(s), n + 2, 20)));
          uStrF::Parse(rt::as<rt::PStr<255>>(s1), rt::as<rt::PStr<255>>(rt::nn(m)->tname), rt::PStr<20>(rt::lit(" )\011")));
        }
      }
    }
    rt::close(f);
  }
};
void ReadMIT() {
  ReadMIT_F f_{};
  f_.run();
}

void FinishColorSetup() {
  uConfig::ColorProfile* cpp;
  uConfig::ColorProfile* cpp1;
  u8 r;
  rt::Text f;
  rt::PStr<26> s;
  rt::PStr<5> s1;
  uScreen::v.RaceColor[0][uScreen::_P_] = uScreen::c.cmPNeut;
  uScreen::v.RaceColor[0][uScreen::_B_] = uScreen::c.cmPNeut;
  uScreen::v.RaceColor[0][uScreen::_S_] = uptcgraph::LightGray;
  uScreen::v.RaceColor[0][uScreen::_M_] = uptcgraph::LightGray;
  uConfig::AssignRaceColors(12, rt::PStr<20>(rt::lit("OWN")));      // 1.0.34: kept for AutoAllies
  AutoCol[0] = uScreen::v.RaceColor[12];
  uConfig::AssignRaceColors(12, rt::PStr<20>(rt::lit("ALLY")));
  AutoCol[2] = uScreen::v.RaceColor[12];
  uConfig::AssignRaceColors(12, rt::PStr<20>(rt::lit("ENEMY")));
  AutoCol[1] = uScreen::v.RaceColor[12];
  uConfig::AssignRaceColors(uVPAData::RACE_UNKNOWN, rt::PStr<20>(rt::lit("ENEMY")));
  for (rt::Up f11(r, 1, 11); f11.go; f11.next()) {
    if (uScreen::v.RaceColor[r][uScreen::_P_] == 0) {
      const Bool was = RaceAuto[r];
      if (r == uVPAData::v.player) {
        uConfig::AssignRaceColors(r, rt::PStr<20>(rt::lit("OWN")));
      } else if (uVPAData::c.IsData[r]) {
        uConfig::AssignRaceColors(r, rt::PStr<20>(rt::lit("ALLY")));
      } else {
        uConfig::AssignRaceColors(r, rt::PStr<20>(rt::lit("ENEMY")));
      }
      RaceAuto[r] = was;
    }
  }
  cpp = uConfig::pv.cproot;
  // dispose profiles
  while (cpp != nullptr) {
    cpp1 = cpp;
    cpp = rt::nn(cpp)->next;
    rt::freemem((void*)cpp1);
  }
  if (!uVPAData::c.RWMode) {
    return;
  }
  rt::assign(f, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uConfig::v.VPACLR_INI)));
  rt::reset(f);
  if (rt::ioresult() == 0) {
    rt::close(f);
    return;
  }
  rt::writeln(rt::Output, {rt::fs(rt::lit("Writing ")), rt::fs(rt::sv(uVPAData::c.addir)), rt::fs(rt::sv(uConfig::v.VPACLR_INI)), rt::fs(rt::lit("..."))});
  rt::rewrite(f);
  if (rt::ioresult() != 0) {
    return;
  }
  rt::writeln(f, {rt::fs(rt::lit("; AUTO = OWN for yourself, ALLY for an alliance, else ENEMY. Or set ENEMY, ALLY, OWN here"))});
  for (rt::Up f12(r, 1, 11); f12.go; f12.next()) {
    uStrF::ItemStr((void*)&uConfig::pc.KeyNames, 21 + r - 1, rt::as<rt::PStr<255>>(s));
    rt::sassign(s1, rt::lit("AUTO"));                     // 1.0.34
    rt::writeln(f, {rt::fs(rt::sv(s)), rt::fs(rt::lit(" = ")), rt::fs(rt::sv(s1))});
  }
  rt::close(f);
}

// 1.0.34: a VPA64CLRn.INI just as VPA has written it before (own race OWN, all others ENEMY) becomes AUTO, once: with the
// remark in it the file is the player's
static void ClrToAuto() {
  rt::PStr<79> fn(rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uConfig::v.VPACLR_INI)));
  std::vector<rt::PStr<255>> l;
  rt::Text f;
  if (rt::ioresult() != 0) {
    ;
  }
  rt::assign(f, rt::sv(fn));
  rt::reset(f);
  if (rt::ioresult() != 0) {
    return;
  }
  int n = 0;
  while (!rt::eof(f) && l.size() < 1000) {
    rt::PStr<255> s;
    rt::rd(f, s); rt::readln(f);
    if (rt::ioresult() != 0) {
      break;
    }
    l.push_back(s);
  }
  rt::close(f);
  if (rt::ioresult() != 0) {
    ;
  }
  for (rt::PStr<255>& q : l) {
    rt::PStr<255> u = q;
    uStrF::Upper(u);
    if (rt::pos(rt::lit("AUTO"), rt::sv(u)) > 0) {
      return;
    }
    const int p = rt::pos(rt::lit("="), rt::sv(u));
    if (rt::pos(rt::lit("RACECOLOR"), rt::sv(u)) != 1 || p < 11) {
      continue;
    }
    rt::PStr<255> k(rt::copy(rt::sv(u), 10, p - 10)), v_(rt::copy(rt::sv(u), p + 1, 255));
    uStrF::Trim(k);
    uStrF::Trim(v_);
    const i32 r = uStrF::Value(rt::PStr<20>(rt::sv(k)));
    if (r < 1 || r > 11) {
      continue;
    }
    if (rt::cmp(rt::sv(v_), r == uVPAData::v.player ? rt::lit("OWN") : uVPAData::c.IsData[r] ? rt::lit("ALLY") : rt::lit("ENEMY")) != 0) {
      return;
    }
    q = rt::PStr<255>(rt::cat(rt::sv(rt::copy(rt::sv(q), 1, p)), rt::lit(" AUTO")));
    ++n;
  }
  if (n != 11 || !uVPAData::c.RWMode) {
    return;
  }
  rt::rewrite(f);
  if (rt::ioresult() != 0) {
    return;
  }
  rt::writeln(f, {rt::fs(rt::lit("; AUTO = OWN for yourself, ALLY for an alliance, else ENEMY. Or set ENEMY, ALLY, OWN here"))});
  for (const rt::PStr<255>& q : l) {
    rt::writeln(f, {rt::fs(rt::sv(q))});
  }
  rt::close(f);
  if (rt::ioresult() != 0) {
    ;
  }
}

// THost tells no alliances: VPA64ALYn.INI keeps what was offered (ffX, FFX) until eeX: "turn = n", "race = before this turn"
static void THostAllies(Bool (&ally)[12]) {
  static_assert(sizeof(ally) == 12 * sizeof(Bool));
  int base[12] = {}, now[12] = {};
  i32 ft = 0, old = 0;
  rt::Text f;
  const rt::PStr<79> fn(rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64ALY"), rt::sv(uVPAData::v.plstr), rt::lit(".INI")));
  if (rt::ioresult() != 0) {
    ;
  }
  rt::assign(f, rt::sv(fn));
  const auto fm = rt::filemode;
  rt::filemode = 0;
  rt::reset(f);
  rt::filemode = fm;
  if (rt::ioresult() == 0) {
    while (!rt::eof(f)) {
      rt::PStr<255> s;
      rt::rd(f, s); rt::readln(f);
      if (rt::ioresult() != 0) {
        break;
      }
      const int p = rt::pos(rt::lit("="), rt::sv(s));
      if (p < 2) {
        continue;
      }
      rt::PStr<255> k(rt::copy(rt::sv(s), 1, p - 1)), v_(rt::copy(rt::sv(s), p + 1, 20));
      uStrF::Trim(k);
      uStrF::Trim(v_);
      const i32 q = uStrF::Value(rt::PStr<20>(rt::sv(v_)));
      if (rt::cmp(rt::sv(k), rt::lit("turn")) == 0) {
        ft = q;
      } else if (const i32 r = uStrF::Value(rt::PStr<20>(rt::sv(k))); r >= 1 && r <= 11) {
        base[r] = q % 10;                                  // tens: the command of that turn
        now[r] = q / 10;
      }
    }
    rt::close(f);
    if (rt::ioresult() != 0) {
      ;
    }
  }
  old = ft;
  if (ft > uVPAData::c.today) {
    ft = 0;
    std::fill(base, base + 12, 0);
    std::fill(now, now + 12, 0);
  }
  const auto apply = [](int& b, int c) {
    b = c == 0 ? b : c == 3 ? 0 : 1;
  };
  const auto code = [](const uVPAData::fcstr& c, int (&to)[12]) {
    const int r = rt::pos(rt::chs(rt::upcase(c[3])), rt::sv(uVPACC::c.Elf));
    if (r < 1 || r > 11 || r == uVPAData::v.player || c[1] != c[2]) {
      return;
    }
    if (c[1] == 'f' || c[1] == 'F') {
      to[r] = 1;
    } else if (c[1] == 'e') {
      to[r] = 3;
    }
  };
  const auto ships = [&](uVPAData::TRec* t, int (&to)[12]) {
    for (i16 i = 1; i <= uVPAData::NUM_SHIPS; i++) {
      const uVPAData::SRec* s = t->data->ship[i];
      if (s != nullptr && s->owner == uVPAData::v.player && s->when == t->turn) {
        code(s->fcode, to);
      }
    }
  };
  if (ft < uVPAData::c.today) {
    for (int r = 1; r <= 11; r++) {
      apply(base[r], now[r]);
      now[r] = 0;
    }
    std::vector<uVPAData::TRec*> past;                     // the codes of the ships in the turns since then
    for (uVPAData::TRec* t = uVPAData::c.TEnd != nullptr ? uVPAData::c.TEnd->prev : nullptr; t != nullptr && t->turn >= std::max<i32>(ft, uVPAData::c.today - 30); t = t->prev) {
      if (t->data == nullptr) {
        uVPAData::LoadTurnData(t);
      }
      if (t->data != nullptr) {
        past.push_back(t);
      }
    }
    for (auto t = past.rbegin(); t != past.rend(); ++t) {
      int c[12] = {};
      ships(*t, c);
      for (int r = 1; r <= 11; r++) {
        apply(base[r], c[r]);
      }
    }
  }
  std::fill(now, now + 12, 0);
  if (uVPAData::c.TEnd != nullptr && uVPAData::c.TEnd->data != nullptr) {
    ships(uVPAData::c.TEnd, now);
  }
  rt::Arr<u8,1,11> t0;
  rt::fill(&t0, 11, (int)0);
  uPHDiplo::ReadTAlliance(rt::open(t0));
  bool any = old > 0;
  for (int r = 1; r <= 11; r++) {
    if (t0[r] != 0) {
      now[r] = t0[r] == 3 ? 3 : 1;
    }
    any = any || base[r] != 0 || now[r] != 0;
    int b = base[r];
    apply(b, now[r]);
    ally[r] = b != 0;
  }
  if (!any || !uVPAData::c.RWMode) {
    return;
  }
  rt::rewrite(f);
  if (rt::ioresult() != 0) {
    return;
  }
  rt::writeln(f, {rt::fs(rt::lit("turn = ")), rt::fs(rt::sv(uStrF::NStr0(uVPAData::c.today)))});
  for (int r = 1; r <= 11; r++) {
    if (base[r] != 0 || now[r] != 0) {
      rt::writeln(f, {rt::fs(rt::sv(uStrF::NStr0(r))), rt::fs(rt::lit(" = ")), rt::fs(rt::sv(uStrF::NStr0(now[r] * 10 + base[r])))});
    }
  }
  rt::close(f);
  if (rt::ioresult() != 0) {
    ;
  }
}

// the colours of the races with AUTO.  planets.nu: both sides at least Safe Passage; PHost: both sides Ship or Combat; THost: ffX given
void AutoAllies() {
  Bool ally[12] = {};
  if (uVPAData::v.Addon.NU) {
    for (int r = 1; r <= 11; r++) {
      const auto& q = uNuGame::v.NuRel[r];
      ally[r] = q.known && q.lto >= 2 && q.lfrom >= 2;
    }
  } else if (uVPAData::c.PHOST) {
    const auto& a = uPHostM::v.PAlliance;
    const int lev = uPHostM::pha_Ship | uPHostM::pha_Combat;      // Ship: no attacks, like a safe passage
    for (int r = 1; r <= 11; r++) {
      ally[r] = uPHostM::v.PAllyValid && (a.OfferedTo[r] & a.OfferedFrom[r] & uPHostM::pha_Valid) != 0 && (a.OfferedTo[r] & a.OfferedFrom[r] & lev) != 0;
    }
  } else {
    THostAllies(ally);
  }
  for (int r = 1; r <= 11; r++) {
    if (RaceAuto[r]) {
      uScreen::v.RaceColor[r] = AutoCol[r == uVPAData::v.player ? 0 : ally[r] || uVPAData::c.IsData[r] ? 2 : 1];
    }
  }
}

void ReadConfig1() {
  uConfig::InitColorProfiles();
  rt::sassign(uConfig::v.VPADATA_INI, rt::sv(uTPCompat::V64(rt::PStr<255>(rt::sv(uVPAData::c.addir)), rt::cat(rt::lit("VPADAT"), rt::sv(uVPAData::v.plstr), rt::lit(".INI")))));
  // 4.0a5
  rt::sassign(uConfig::v.VPACLR_INI, rt::sv(uTPCompat::V64(rt::PStr<255>(rt::sv(uVPAData::c.addir)), rt::cat(rt::lit("VPACLR"), rt::sv(uVPAData::v.plstr), rt::lit(".INI")))));
  if (rt::cmp(rt::sv(uTPCompat::V64(rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::sv(uConfig::pc.VPA_INI)))), rt::lit("")) == 0) {
    ;
  }
  if (uVPAData::c.addir[0] != 0x00) {
    if (rt::cmp(rt::sv(uTPCompat::V64(rt::PStr<255>(rt::sv(uVPAData::c.addir)), rt::PStr<255>(rt::sv(uConfig::pc.VPA_INI)))), rt::lit("")) == 0) {
      ;
    }
  }
  rt::filemode = 64;
  // PORT: allow shared open
  uConfig::ReadConfigFile(rt::PStr<79>(rt::sv(uConfig::pc.VPA_INI)), uConfig::sUnknown);
  if (uVPAData::c.addir[0] != 0x00) {
    uConfig::ReadConfigFile(rt::PStr<79>(rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uConfig::pc.VPA_INI))), uConfig::sUnknown);
  }
  ClrToAuto();
  uConfig::ReadConfigFile(rt::PStr<79>(rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uConfig::v.VPACLR_INI))), uConfig::sColor);
  uConfig::FinishColorSetup();
  uConfig::ReadConfigFile(rt::PStr<79>(rt::cat(rt::sv(uVPAData::c.addir), rt::lit("MAP.INI"))), uConfig::sMap);
  uConfig::ReadMIT();
}

// 4.1.85: [SLOTS] of VPA64NU.INI (c2nu.pl 0.4.45): number of a player = his race, when they differ.
// The values that belong to a race go along.
struct NuSlots_F {
  rt::Text t;
  rt::PStr<255> l;
  i16 n;
  i16 r;
  i16 p;
  i16 c_;
  u8 fm;
  Bool on;
  void CopyR(uVPAData::IArr11& a) {
    a[n] = a[r];
  }
  void run() {
    if (rt::ioresult() != 0) {
      ;
    }
    fm = rt::filemode;
    rt::filemode = 0;
    rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64NU.INI")));
    rt::reset(t);
    rt::filemode = fm;
    if (rt::ioresult() != 0) {
      return;
    }
    on = uAuxF::No;
    while (!rt::eof(t)) {
      rt::rd(t, l); rt::readln(t);
      if (rt::ioresult() != 0) {
        break;
      }
      if (!rt::empty(l) && l[1] == '[') {
        if (on) {
          break;
        }
        on = rt::cmp(rt::sv(rt::copy(rt::sv(l), 1, 7)), rt::lit("[SLOTS]")) == 0;
        continue;
      }
      if ((!on || rt::empty(l)) || l[1] == ';') {
        continue;
      }
      p = rt::pos(rt::lit(";"), rt::sv(l));
      if (p > 0) {
        rt::sassign(l, rt::sv(rt::copy(rt::sv(l), 1, p - 1)));
      }
      p = rt::pos(rt::lit("="), rt::sv(l));
      if (p < 2) {
        continue;
      }
      while (!rt::empty(l) && l[l.len] == ' ') {
        rt::del(l, l.len, 1);
      }
      rt::val(rt::sv(rt::copy(rt::sv(l), p + 2, 3)), r, c_);
      if (c_ != 0) {
        continue;
      }
      rt::sassign(l, rt::sv(rt::copy(rt::sv(l), 1, p - 1)));
      while (!rt::empty(l) && l[l.len] == ' ') {
        rt::del(l, l.len, 1);
      }
      rt::val(rt::sv(l), n, c_);
      if (c_ != 0) {
        continue;
      }
      if (((n < 1 || n > 11) || r < 1) || r > 12) {
        continue;
      }
      uVPAData::c.Race[n] = r;
      if (r <= 11) {
        CopyR(uVPAData::c.TaxRate);
        CopyR(uVPAData::c.TaxCRate);
        CopyR(uVPAData::c.TaxNRate);
        CopyR(uVPAData::c.TaxNBound);
        CopyR(uVPAData::c.MinRate);
        CopyR(uVPAData::c.FreeFighters);
        CopyR(uVPAData::c.GroundKillFactor);
        CopyR(uVPAData::c.GroundDefenseFactor);
        CopyR(uVPAData::c.FighterSweepRange);
        CopyR(uVPAData::c.FighterSweepRate);
        CopyR(uVPAData::c.UnitsPerTorpRate);
        CopyR(uVPAData::c.CloneCost);
        CopyR(uVPAData::c.ExtraFighterBays);
      }
    }
    rt::close(t);
    if (rt::ioresult() != 0) {
      ;
    }
  }
};
void NuSlots() {
  NuSlots_F f_{};
  f_.run();
}

void ReadConfig2(Bool RWMode) {
  uPVCRALG::InitCombatCfgDefaults();
  // 4.1.71: PHost combat defaults, pconfig.src overrides them
  if (uVPAData::c.PHOST && !uVPAData::v.Addon.NU) {
    uConfig::PHostDefaults73();
  }
  // 4.1.73: PHost defaults, pconfig.src overrides them
  if (uVPAData::c.PHOST) {
    uMessages::c.PHOSTget = uMessages::c.PHOSTget | (u8)!uConfig::ReadConfigFile(rt::PStr<79>(rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uConfig::c.PCONFIG_SRC))), uConfig::sPHOST);
  } else {
    if (!uConfig::ReadConfigFile(rt::PStr<79>(rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uConfig::pc.HCONFIG_INI))), uConfig::sConfig) && RWMode) {
      uConfig::WriteHConfig();
    }
    if (!uConfig::ReadConfigFile(rt::PStr<79>(rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uConfig::pc.RACES_INI))), uConfig::sRace) && RWMode) {
      uConfig::WriteRConfig();
    }
  }
  if (uVPAData::v.Addon.NU) {
    uConfig::NuSlots();
    uVPAData::c.IsESBonus = uAuxF::No;                       // planets.nu: the mass of the hull counts, not the engines
  }
  // 4.1.85
  if (uVPAData::c.PHOST && !uVPAData::v.Addon.NU) {
    uConfig::PHostFinal73();
  }
  // 4.1.73: dependant defaults, own player's values
  if (!uVPAData::c.IsESBonus) {
    uVPAData::c.ESBonus = 0;
  }
  if (uVPAData::c.GravityRange <= 0) {
    uVPAData::c.Gravity = uAuxF::No;
  }
}

void InitHullFunc() {
  uHullfunc::LoadHullfuncFile();
}

void init_() {
}

void fini_() {
}
void reset_() {
  rt::reinit(v);
  rt::reinit(c);
  rt::reinit(pv);
  rt::reinit(pc);
}
}}
