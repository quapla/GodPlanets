// Part of GodPlanets. (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
//
// Start option /AI: writes the turn as a text for an analysis (VPA64AI.TXT in the folder of the game) and ends without saving.
// The numbers are those VPA shows: nobody has to work out fuel, reach or growth again.  No names of players, no messages and no
// names of foreign ships (other players write them).  The suite runs it on a copy of the game folder.
#include <algorithm>
#include <cmath>
#include <cstring>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>
#include "AiExport.h"
#include "AiHints.h"
#include "AuxF.h"
#include "Building.h"
#include "ExtFeat.h"
#include "NuGame.h"
#include "NuRules.h"
#include "Screen.h"
#include "Simul.h"
#include "StrF.h"
#include "VPA4.h"
#include "VPAData.h"
namespace GodPlanet {
namespace uAiExport {
static std::string out;
static uVPAData::TurnData* D;
static i16 me, now;

static std::string N(i64 v) { return std::to_string(v); }
template<class T> static std::string Txt(const T& a) {
  rt::PStr<255> t;
  rt::sassign(t, rt::sv(a));
  uStrF::Trim(t);
  std::string s;
  for (int i = 0; i < t.len; i++) {                        // the table sign and what is not plain text goes
    const u8 c = t.s[i];
    s += c < 32 || c > 126 || c == '|' ? ' ' : (char)c;
  }
  return s;
}
static void Head(const char* t) { out += std::string("\n## ") + t + "\n"; }
static void Row(const std::vector<std::string>& c) {
  for (size_t i = 0; i < c.size(); i++) {
    out += (i ? "|" : "") + c[i];
  }
  out += "\n";
}
static std::string Code(const uVPAData::fcstr& f) { return Txt(rt::PStr<3>(rt::cat(rt::chs(f[1]), rt::chs(f[2]), rt::chs(f[3])))); }
static std::string Race(i16 r) { return r >= 1 && r <= 12 ? N(r) + " " + Txt(uVPAData::v.RaceName[r]) : r == 0 ? "nobody" : "?"; }
static std::string Pl(i16 p) { return "P" + N(p) + " " + Txt((*uVPAData::v.PlanName)[p]); }
static i16 At(i32 x, i32 y) {
  for (i16 p = 1; p <= uVPAData::NUM_PLANETS; p++) {
    if (D->xyplan[p][1] == x && D->xyplan[p][2] == y && x > 0) {
      return p;
    }
  }
  return 0;
}
static std::string Place(i32 x, i32 y) {
  const i16 p = At(x, y);
  return (p > 0 ? Pl(p) + " " : "") + "(" + N(x) + "," + N(y) + ")";
}
static double Ly(double x1, double y1, double x2, double y2) { return std::hypot(x1 - x2, y1 - y2); }
static std::string D1(double v) {
  char b[32];
  snprintf(b, sizeof b, "%.1f", v);
  return b;
}
static const uVPAData::HullType* Hull(i16 h) { return h >= 1 && h <= uVPAData::NUM_HULLS ? &uVPAData::v.Hulls[h] : nullptr; }
static std::string HullName(i16 h) { return Hull(h) ? Txt(Hull(h)->name) : "unknown hull"; }
static std::string Known(i32 v) { return v < 0 ? "?" : N(v); }
static std::string Join(const std::vector<std::string>& v, const char* s = ", ") {
  std::string o;
  for (const auto& x : v) {
    o += (o.empty() ? "" : s) + x;
  }
  return o;
}
static std::string Warns(const std::vector<uNuRules::Warn>& l) {
  std::vector<std::string> v;
  for (const auto& w : l) {
    v.push_back(Txt(w.text));
  }
  return Join(v);
}
static std::string Ammo(const uVPAData::SRec& s) { return uVPAData::v.Addon.NU && uVPAData::v.Addon.NUUA ? "unlimited" : Known(s.TFnum); }
static std::string Arms(const uVPAData::SRec& s) {
  std::vector<std::string> v;
  if (s.weapons > 0 && s.Wl >= 1 && s.Wl <= 10) {
    v.push_back(N(s.weapons) + "x " + Txt(uVPAData::v.Beams[s.Wl].name));
  }
  if (s.launchers > 0 && s.Tl >= 1 && s.Tl <= 11) {
    v.push_back(N(s.launchers) + "x " + Txt(uVPAData::v.Torps[s.Tl].name) + " tubes, " + Ammo(s) + " torps");
  }
  if (s.bays > 0) {
    v.push_back(N(s.bays) + " bays, " + Ammo(s) + " fighters");
  }
  return v.empty() ? "unarmed" : Join(v);
}
static std::string Cargo(const uVPAData::SRec& s) {
  std::vector<std::string> v;
  const auto a = [&](const char* n, i32 q) {
    if (q > 0) {
      v.push_back(std::string(n) + " " + N(q));
    }
  };
  a("Tri", s.T); a("Dur", s.D); a("Mol", s.M); a("Sup", s.Sup); a("clans", s.colonists); a("MC", s.credits);
  a("unloads Ne", s.CN); a("unloads Tri", s.CT); a("unloads Dur", s.CD); a("unloads Mol", s.CM); a("unloads Sup", s.CS); a("unloads clans", s.CC);
  a("gives Ne", s.TN); a("gives Tri", s.TT); a("gives Dur", s.TD); a("gives Mol", s.TM); a("gives Sup", s.TS); a("gives clans", s.TC);
  return v.empty() ? "empty" : Join(v);
}

// ---------------------------------------------------------------- the rules of this game, where they are not the usual ones
// planets.nu: key, usual value, what another value means (%s = the value, "" = say it as it is)
struct NuKey {
  const char *key, *usual, *text;
};
static const NuKey NuKeys[] = {
  {"unlimitedammo", "0", "Unlimited Ammo: torpedoes and fighters are always there and cost nothing, nobody has to build, load or fetch them"},
  {"unlimitedfuel", "0", "Unlimited Fuel: no ship needs neutronium to move or to fight"},
  {"nosupplies", "0", "No Supplies: there are none, planets make MC instead, and structures and fighters cost MC instead of supplies"},
  {"nominefields", "0", "No Minefields: nobody can lay mines"},
  {"nowarpwells", "0", "No Warp Wells: a ship is on a planet only at the exact place, 1 to 3 ly beside it is beside it"},
  {"directtransferammo", "0", "Direct transfer of torpedoes and fighters between own ships and bases is possible"},
  {"directtransfermc", "0", "Direct transfer of MC to ships and planets is possible"},
  {"productionqueue", "0", "Production Queue (PQ): below the ship limit every base builds. At the limit a build costs priority points, and a base without a build order earns some"},
  {"planetaryproductionqueue", "0", "Planetary Production Queue (PPQ): at the ship limit the builds are shared out by the number of planets. Priority points as with PQ: a base without a build order earns some"},
  {"productionbasecost", "1", ""}, {"productionstarbaseoutput", "2", ""}, {"productionstarbasereward", "2", ""},
  {"shiplimittype", "0", "Planet limited ships: the own number of planets sets how many ships we may have"},
  {"plsshipsperplanet", "1", ""}, {"plsextraships", "0", ""},
  {"shiplimit", "500", "the ship limit of the game is %s"},
  {"cloningenabled", "1", "Cloning is off"},
  {"maxions", "4", "highest number of ion storms: %s"},
  {"nuionstorms", "0", "Nu ion storms (they are made of several clouds)"},
  {"cloakfail", "0", "a cloak fails with %s percent"},
  {"stealthmode", "0", "Stealth Mode is on"},
  {"fightorfail", "0", "Fight or Fail: who owns too few planets is out of the game"}, {"fofincrement", "0", ""},
   {"quantumtorpedos", "1", "there are no Quantum Torpedos"},
  {"fascistdoublebeams", "1", ""}, {"galacticpower", "1", ""}, {"superspyadvanced", "1", ""}, {"cloakandintercept", "1", ""},
  {"starbasefightertransfer", "1", ""}, {"hardenedmines", "0", ""}, {"crystalwebimmunity", "2", ""}, {"sapphirenowebimmunity", "1", ""},
  {"destroyplanetcausesfear", "1", ""}, {"hwlosthappinesslosscolonists", "70", ""}, {"hwlosthappinesslossnatives", "20", ""},
  {"burrowsimprovemining", "1", ""}, {"nochunnelhives", "1", ""}, {"nowebfriendlycodes", "1", ""}, {"nowebsinotherids", "1", ""},
  {"structuredecayrate", "3", "structures without enough clans decay by %s a turn"},
  {"maxhissersperplanet", "0", "highest number of ships that hiss at one planet: %s"},
  {"freestarbasefighters5adjustment", "0", ""}, {"colonisttaxrateadjustments", "", ""}, {"nativetaxrateadjustments", "", ""},
  {"mining200adjustment", "0", ""}, {"groundattackadjustments", "", ""}, {"assimilationrateadjustment", "0", ""},
  {"cyborgmaxnativetaxrateadjustment", "0", ""}, {"chunnelstabilizationeverywhere", "0", ""}, {"developmentfactor", "1", ""},
  {"maxallies", "1", "at most %s full allies"}, {"allvisible", "0", "everything is visible"}, {"allplanetsvisible", "0", "all planets are visible"},
  {"minefieldsvisible", "0", "all minefields are visible"}, {"shipscanrange", "300", "ships are seen up to %s ly"}, {"disallowedraces", "", "races that do not play: %s"},
  {"maxwormholes", "0", "there are wormholes"}, {"blackholes", "0", "there are black holes"}, {"stars", "0", "there are star clusters, their radiation kills crews"},
  {"nebulas", "0", "there are nebulas, ships and planets in them are seen only from near"}, {"ndebrisdiscs", "0", "there are debris disks"},
};
static void Rules() {
  std::vector<std::string> l;
  const auto& c = uVPAData::c;
  const i16 race = me >= 1 && me <= 11 ? c.Race[me] : 0;
  const auto trim = [](std::string s) {
    while (!s.empty() && (u8)s.back() <= 32) s.pop_back();
    size_t i = 0;
    while (i < s.size() && (u8)s[i] <= 32) i++;
    return s.substr(i);
  };
  const Bool nu = uVPAData::v.Addon.NU;
  std::string active, off;
  if (nu) {
    std::map<std::string, std::string> set, adv, info;
    std::string part, line;
    std::string mine;
    std::istringstream f(uAiHints::ReadAll(Txt(c.addir) + "VPA64NU.INI"));
    while (std::getline(f, line)) {
      line = trim(line);
      if (line.empty() || line[0] == ';') continue;
      if (line[0] == '[') {
        part = line;
        continue;
      }
      const size_t q = line.find('=');
      if (q == std::string::npos) continue;
      const std::string k = trim(line.substr(0, q)), v = trim(line.substr(q + 1));
      if (part == "[SETTINGS]") set[k] = v;
      if (part == "[ADVANTAGES]") adv[k] = v;
      if (part == "[ADVINFO]") info[k] = v;
      if (part == "[RACEADV]" && k == std::to_string(race)) mine = "," + v + ",";
    }
    for (const auto& k : NuKeys) {
      const auto it = set.find(k.key);
      if (!strcmp(k.key, "productionqueue") && set["planetaryproductionqueue"] == "1") continue;
      if (it == set.end() || it->second == k.usual || (it->second.empty() && !strcmp(k.usual, "0"))) continue;
      std::string t = k.text;
      if (t.empty()) {
        t = std::string("setting ") + k.key + " = " + it->second + (k.usual[0] ? std::string(" (usual ") + k.usual + ")" : " (usual: none)");
      } else if (const size_t q = t.find("%s"); q != std::string::npos) {
        t.replace(q, 2, it->second);
      }
      l.push_back(t);
    }
    for (const auto& a : adv) {
      const size_t q = a.second.find(';');
      const std::string name = q == std::string::npos ? a.first : trim(a.second.substr(q + 1));
      if (a.second.compare(0, 3, "Yes") == 0) {
        active += (active.empty() ? "" : ", ") + name;
      } else if (const auto it = info.find(a.first); it != info.end() && it->second.find("|B|") != std::string::npos && mine.find("," + a.first + ",") != std::string::npos) {
        off += (off.empty() ? "" : ", ") + name;             // belongs to the race, but not in this game
      }
    }
  }
  // the numbers of the host as VPA uses them, against those it takes when nothing is said
  static std::unique_ptr<uVPAData::C_> d;
  d = std::make_unique<uVPAData::C_>();
  const auto num = [&](const char* t, i32 v, i32 u) {
    if (v != u) l.push_back(std::string(t) + ": " + N(v) + " (usual " + N(u) + ")");
  };
  const auto yes = [&](const char* t, Bool v, Bool u) {
    if ((v != 0) != (u != 0)) l.push_back(std::string(t) + ": " + (v ? "yes" : "no") + " (usual " + (u ? "yes" : "no") + ")");
  };
  if (race >= 1 && race <= 11) {
    const Bool two = nu || c.PHOST;                          // THost has one rate for both
    num("our tax rate on colonists, percent", two ? c.TaxCRate[me] : c.TaxRate[me], d->TaxRate[race]);
    num("our tax rate on natives, percent", two ? c.TaxNRate[me] : c.TaxRate[me], d->TaxRate[race]);
    num("our highest tax on natives, percent", c.TaxNBound[me], d->TaxNBound[race]);
    num("our mining rate, percent", c.MinRate[me], d->MinRate[race]);
    num("our ground attack factor", c.GroundKillFactor[me], d->GroundKillFactor[race]);
    num("our ground defense factor", c.GroundDefenseFactor[me], d->GroundDefenseFactor[race]);
    num("our free fighters per starbase and turn", c.FreeFighters[me], d->FreeFighters[race]);
    num("our mine units per torpedo, percent", c.UnitsPerTorpRate[me], d->UnitsPerTorpRate[race]);
  }
  num("highest income of a planet, MC", c.MaxIncome, d->MaxIncome);
  yes("climate limits the clans", c.ClimateLimitsPopulation, d->ClimateLimitsPopulation);
  yes("Crystals like the desert", c.CrystalsLikeDesert, d->CrystalsLikeDesert);
  yes("too many clans eat supplies", c.OverpopulationEatsSupplies, d->OverpopulationEatsSupplies);
  num("assimilation rate, percent", c.AssimilationRate, d->AssimilationRate);
  num("a hissing ship calms by", c.HissEffect, d->HissEffect);
  num("beam sweep rate, mines", c.SweepRate, d->SweepRate);
  num("beam sweep rate, web mines", c.WebSweepRate, d->WebSweepRate);
  num("fuel to cloak, kt per 100 kt", c.CloakFuelBurn, d->CloakFuelBurn);
  num("a ship can not cloak from this damage on", c.CloakPreventDamage, d->CloakPreventDamage);
  num("ram scoop, kt fuel per ly", c.RamScoop, d->RamScoop);
  num("engine shield bonus, percent", c.IsESBonus ? c.ESBonus : 0, !nu && c.PHOST ? 0 : d->ESBonus);
  yes("Fed crew bonus", c.FedCrew, d->FedCrew);
  yes("one engine is enough to tow", c.OneEngineTow, d->OneEngineTow);
  if (!nu && c.PHOST) {
    num("PHost: experience levels", c.NumExperienceLevels, d->NumExperienceLevels);
    yes("PHost: alternative combat", c.AllowAlternativeCombat, d->AllowAlternativeCombat);
    yes("PHost: alternative towing", c.AllowAlternativeTowing, d->AllowAlternativeTowing);
    yes("PHost: extended missions", c.AllowExtendedMissions, d->AllowExtendedMissions);
    yes("PHost: allied chunneling", c.AllowAlliedChunneling, true);
    yes("PHost: wormholes", c.Wormholes, d->Wormholes);
    yes("PHost: planets attack ships", c.AllowPlanetAttacks, d->AllowPlanetAttacks);
    if (race >= 1 && race <= 11) {
      num("PHost: our growth rate, percent", c.RaceGrowthRate[me], d->RaceGrowthRate[race]);
      num("PHost: our production rate, percent", c.ProductionRate[me], d->ProductionRate[race]);
      num("PHost: highest number of fighters on our bases", c.MaximumFightersOnBase[me], d->MaximumFightersOnBase[race]);
      num("PHost: highest defense of our bases", c.MaximumDefenseOnBase[me], d->MaximumDefenseOnBase[race]);
    }
  }
  if (!nu) {
    yes("mine fields", c.IsMines, d->IsMines);
    yes("web mines", c.WebMines, d->WebMines);
    yes("warp wells", c.Gravity, d->Gravity);
    yes("cloning", c.Cloning, d->Cloning);
    yes("alchemy ships", c.Alchemy, d->Alchemy);
    yes("Colonies build fighters in space", c.ColFBuild, d->ColFBuild);
    yes("Robots build fighters in space", c.RobFBuild, d->RobFBuild);
    yes("Rebel Ground Attack", c.RGA, d->RGA);
    yes("Super Refit", c.SuperRefit, d->SuperRefit);
    yes("Lizards hiss", c.IsHiss, d->IsHiss);
    yes("gambling ships", c.Gambling, d->Gambling);
    yes("chunnels", c.Chunnel, d->Chunnel);
    yes("hyperdrive", c.HyperDrive, d->HyperDrive);
    yes("Glory Device", c.GloryDevice, d->GloryDevice);
    yes("Loki uncovers cloaked ships", c.AntiCloak, d->AntiCloak);
    yes("Imperial Assault", c.ImperialAssault, d->ImperialAssault);
    yes("Merlin and refineries improved", c.AdvancedRefinery, d->AdvancedRefinery);
    yes("bioscanners", c.BioScanners, d->BioScanners);
    yes("terraforming ships", c.Terraformers, d->Terraformers);
    yes("ships without fuel move", c.NoFuelMove, d->NoFuelMove);
    num("structures without enough clans decay by", c.StructureDecay, d->StructureDecay);
    num("mines decay, percent", c.MineDecayRate, d->MineDecayRate);
    num("web mines decay, percent", c.WebMineDecayRate, d->WebMineDecayRate);
    num("mines are seen up to, ly", c.DetectMineRange, d->DetectMineRange);
    num("mine hit odds, percent per ly", c.MineHitOdds, d->MineHitOdds);
    num("web mine hit odds, percent per ly", c.WebMineHitOdds, d->WebMineHitOdds);
    num("climate death rate, percent", c.ClimateDeathRate, d->ClimateDeathRate);
    num("recycling gives back, percent", c.RecycleRate, d->RecycleRate);
  }
  Head("RULES OF THIS GAME");
  out += "Only what differs from the usual. These rules go before everything you know about the game.\n";
  for (const auto& t : l) {
    out += "- " + t + "\n";
  }
  if (l.empty() && off.empty()) out += "- nothing special\n";
  if (!off.empty()) out += "advantages of our race that are SWITCHED OFF in this game: " + off + "\n";
  if (!active.empty()) out += "our active advantages: " + active + "\n";
}

static void Game() {
  Head("GAME");
  out += "turn " + N(now) + ", we are player " + Race(me) + ", host " + (uVPAData::v.Addon.NU ? "planets.nu" : uVPAData::c.PHOST ? "PHost" : "THost") + (uNuRules::Game() ? " (Campaign)" : "") + "\n";
  Row({"player", "race number", "planets", "starbases", "warships", "freighters", "military", "relation"});
  for (i16 r = 1; r <= 12; r++) {
    std::string pl, ba, wa, fr, mi;
    if (uVPAData::v.Addon.NU && uNuGame::v.NuHasScore) {
      const auto& q = uNuGame::v.NuScore[r];
      if (q[1] + q[3] + q[4] <= 0) continue;
      pl = N(q[1]); ba = N(q[2]); wa = N(q[3]); fr = N(q[4]); mi = N(q[5]);
    } else {
      if (r > 11) continue;
      const auto& q = uVPAData::v.TTurn->score[r];
      if (q[1] + q[2] + q[3] <= 0) continue;
      pl = N(q[1]); wa = N(q[2]); fr = N(q[3]); ba = N(q[4]);
    }
    std::string rel = r == me ? "we" : "-";
    if (r != me && uVPAData::v.Addon.NU && uNuGame::v.NuRel[r].known) {
      rel = "from us " + Txt(uNuGame::NuRelName(uNuGame::v.NuRel[r].lfrom)) + ", to us " + Txt(uNuGame::NuRelName(uNuGame::v.NuRel[r].lto));
    } else if (r != me && uVPAData::IsAllied(1, r, me)) {
      rel = "allied";
    }
    Row({Race(r), N(uVPAData::c.Race[r]), pl, ba, wa, fr, mi, rel});
  }
}

static void Ships() {
  Head("OWN SHIPS");
  out += "after = fuel left after this host run. eta = turns. cargo used counts torps and fighters. unloads/gives = ordered already, no longer part of the load.\n";
  Row({"ship", "hull", "at", "target", "ly", "warp", "eta", "fuel/tank", "burn", "after: fuel", "cargo used/room", "load", "arms", "engine", "mission", "enemy", "fcode", "dmg%", "crew/max", "mass", "warnings"});
  for (i16 i = 1; i <= uVPAData::NUM_SHIPS; i++) {
    uVPAData::SRec* s = D->ship[i];
    if (s == nullptr || s->owner != me || s->when != now) continue;
    const uVPAData::HullType* h = Hull(s->hull);
    i16 burn = 0, time = 0;
    const Bool moves = s->warp > 0 && (s->wx != 0 || s->wy != 0);
    if (moves) {
      uVPAData::CalcMovement(s, uVPAData::StdTowPtrID(i), burn, time);
    }
    uVPAData::SRec n;
    const char* word;
    std::string after = "?";
    if (uBuilding::ShipNext(i, n, word)) {
      after = N(n.fuel);
    }
    std::vector<uNuRules::Warn> w;
    uNuRules::ShipWarn(i, w);
    const i16 m = s->mission % 900;
    std::string mis = uAiHints::MissionText(m, i) + (m == 7 ? " " + N(s->tow_ship) : m == 8 || m == 21 ? " " + N(s->intr_ship) : "");
    if (s->mission >= 900) mis += ", unloads " + N(s->tow_ship) + " MC";
    if (const i16 t = uVPAData::UnderTow(i); t > 0) mis += " (towed by " + N(t) + ")";
    const i32 used = (i32)s->T + s->D + s->M + s->Sup + s->colonists + std::max<i16>(s->TFnum, 0);
    Row({"S" + N(i), HullName(s->hull), Place(s->x, s->y), moves ? Place(s->x + s->wx, s->y + s->wy) : "-", moves ? D1(std::hypot(s->wx, s->wy)) : "0", N(s->warp), moves ? N(time) : "-",
         N(s->fuel) + "/" + (h ? N(h->fuel) : "?"), moves ? N(burn) : "0", after, N(used) + "/" + (h ? N(h->cargo) : "?"), Cargo(*s), Arms(*s), s->El >= 1 && s->El <= 9 ? Txt(uVPAData::v.Engines[s->El].name) : "?", mis,
         s->enemy > 0 ? Race(s->enemy) : "none", Code(s->fcode), N(s->damage), N(s->crew) + "/" + (h ? N(h->crew) : "?"), N(s->mass), Warns(w)});
  }
}

static std::string Natives(const uVPAData::PRec& p, i16 id) {
  if (p.Nrace < 0) return "?";
  if (p.Nrace == 0 || p.natives == 0) return "none";
  const std::string race = p.Nrace <= 10 ? Txt(uVPAData::c.NatRace[p.Nrace]) : "?";
  return race + " " + Known(p.natives) + " tax value " + N(uVPAData::NatPct(id, p.Ngovt)) + "%";
}

static void Planets() {
  Head("OWN PLANETS");
  out += "clans/room: how many the climate holds. next = after this host run with everything at the planet. structures: now/possible now.\n";
  Row({"planet", "at", "temp", "clans/room", "natives", "happy col/nat", "happy next", "tax col/nat", "Ne+core", "Tri+core", "Dur+core", "Mol+core", "density N/T/D/M", "Sup", "MC", "next: Ne/Tri/Dur/Mol/Sup/MC/clans", "mines", "factories", "defense", "fcode", "starbase", "warnings"});
  const auto lock = uVPAData::c.lock;
  const auto type = uVPAData::c.ltype;
  for (i16 i = 1; i <= uVPAData::NUM_PLANETS; i++) {
    uVPAData::PRec* p = D->planet[i];
    if (p == nullptr || p->owner != me) continue;
    uVPAData::c.lock = i | uVPAData::LockP;
    uVPAData::c.ltype = uVPAData::LockP;
    uVPAData::v.lplan = p;
    uVPAData::v.lbase = D->base[i];
    uVPAData::PRec n;
    uBuilding::NextOwnCargo = uAuxF::Yes;
    const Bool ok = uBuilding::PlanetNext(n);
    uBuilding::NextOwnCargo = uAuxF::No;
    i32 colo, ming, maxc, grow, maxnat, grownat, a1, a2, a3, a4;
    uVPAData::CalcMaxPop(p, colo, ming, maxc, grow, maxnat, grownat, a1, a2, a3, a4);
    std::vector<uNuRules::Warn> w;
    uNuRules::PlanetWarn(i, w);
    Row({Pl(i), "(" + N(D->xyplan[i][1]) + "," + N(D->xyplan[i][2]) + ")", N(100 - p->climate), N(p->colonists) + "/" + N(maxc), Natives(*p, i), N(p->Cstat) + "/" + (p->natives > 0 ? N(p->Nstat) : "-"), ok ? N(n.Cstat) + "/" + (p->natives > 0 ? N(n.Nstat) : "-") : "?",
         N(p->Ctax) + "/" + (p->natives > 0 ? N(p->Ntax) : "-"), N(p->N) + "+" + N(p->Nc), N(p->T) + "+" + N(p->Tc), N(p->D) + "+" + N(p->Dc), N(p->M) + "+" + N(p->Mc), N(p->Nm) + "/" + N(p->Tm) + "/" + N(p->Dm) + "/" + N(p->Mm),
         N(p->supplies), N(p->funds), ok ? N(n.N) + "/" + N(n.T) + "/" + N(n.D) + "/" + N(n.M) + "/" + N(n.supplies) + "/" + N(n.funds) + "/" + N(n.colonists) : "?",
         N(p->mines) + "/" + N(uVPAData::MaxPlanetStruct(p, 200)), N(p->factories) + "/" + N(uVPAData::MaxPlanetStruct(p, 100)), N(p->defense) + "/" + N(uVPAData::MaxPlanetStruct(p, 50)), Code(p->fcode),
         D->base[i] != nullptr && D->base[i]->owner == me ? "yes" : p->build == 1 ? "ordered" : "no", Warns(w)});
  }
  uVPAData::c.lock = lock;
  uVPAData::c.ltype = type;
  uVPAData::v.lplan = nullptr;
  uVPAData::v.lbase = nullptr;
}

static void Bases() {
  Head("OWN STARBASES");
  const i16 row = uVPAData::v.Addon.NU ? uVPAData::v.player : uVPAData::c.Race[uVPAData::v.player];
  for (i16 i = 1; i <= uVPAData::NUM_PLANETS; i++) {
    const uVPAData::BRec* b = D->base[i];
    if (b == nullptr || b->owner != me) continue;
    out += Pl(i) + ": tech engines/hulls/beams/torps " + N(b->El) + "/" + N(b->Hl) + "/" + N(b->Wl) + "/" + N(b->Tl) + ", defense " + N(b->defense) + ", fighters " + N(b->fighters) + ", damage " + N(b->damage) + ", order " + Txt(uVPAData::BaseOrdName(b->order));
    if (b->cHl >= 1 && b->cHl <= uVPAData::MAX_RH) {
      out += ", builds " + HullName(uVPAData::v.RaceHull[row][b->cHl]) + (b->cEl >= 1 && b->cEl <= 9 ? " with " + Txt(uVPAData::v.Engines[b->cEl].name) : "") + (b->cWn > 0 && b->cWl >= 1 ? ", " + N(b->cWn) + "x " + Txt(uVPAData::v.Beams[b->cWl].name) : "") + (b->cTn > 0 && b->cTl >= 1 ? ", " + N(b->cTn) + "x " + Txt(uVPAData::v.Torps[b->cTl].name) : "");
    } else {
      out += ", builds nothing";
    }
    std::vector<std::string> v;
    for (int k = 1; k <= 9; k++) if (b->EE[k] > 0) v.push_back(N(b->EE[k]) + "x " + Txt(uVPAData::v.Engines[k].name));
    for (int k = 1; k <= uVPAData::MAX_RH; k++) if (b->HH[k] > 0 && uVPAData::v.RaceHull[row][k] > 0) v.push_back(N(b->HH[k]) + "x hull " + HullName(uVPAData::v.RaceHull[row][k]));
    for (int k = 1; k <= 10; k++) if (b->WW[k] > 0) v.push_back(N(b->WW[k]) + "x " + Txt(uVPAData::v.Beams[k].name));
    for (int k = 1; k <= 11; k++) {
      if (b->LL[k] > 0) v.push_back(N(b->LL[k]) + "x tube " + Txt(uVPAData::v.Torps[k].name));
      if (b->TT[k] > 0) v.push_back(N(b->TT[k]) + " torps " + Txt(uVPAData::v.Torps[k].name));
    }
    out += ", in store: " + (v.empty() ? std::string("nothing") : Join(v)) + "\n";
  }
  Head("HULLS WE CAN BUILD");
  Row({"hull", "tech", "MC", "Tri", "Dur", "Mol", "engines", "beams", "tubes", "bays", "cargo", "tank", "crew", "mass"});
  std::vector<i16> seen;
  for (int k = 1; k <= uVPAData::MAX_RH; k++) {
    const i16 q = uVPAData::v.RaceHull[row][k];
    const uVPAData::HullType* h = Hull(q);
    if (h == nullptr || Txt(h->name).empty() || std::find(seen.begin(), seen.end(), q) != seen.end()) continue;
    seen.push_back(q);
    Row({Txt(h->name), N(h->tech), N(h->cost), N(h->T), N(h->D), N(h->M), N(h->engines), N(h->weapons), N(h->launchers), N(h->bays), N(h->cargo), N(h->fuel), N(h->crew), N(h->mass)});
  }
}

static std::vector<i16> Region() {                         // planets within two moves of an own planet or ship
  std::vector<std::pair<i16, i16>> q;
  for (i16 i = 1; i <= uVPAData::NUM_PLANETS; i++) {
    if (D->planet[i] != nullptr && D->planet[i]->owner == me) q.push_back({D->xyplan[i][1], D->xyplan[i][2]});
  }
  for (i16 i = 1; i <= uVPAData::NUM_SHIPS; i++) {
    if (D->ship[i] != nullptr && D->ship[i]->owner == me && D->ship[i]->when == now) q.push_back({D->ship[i]->x, D->ship[i]->y});
  }
  std::vector<i16> v;
  for (i16 i = 1; i <= uVPAData::NUM_PLANETS; i++) {
    if (D->xyplan[i][1] <= 0) continue;
    if (std::any_of(q.begin(), q.end(), [&](const auto& a) { return Ly(a.first, a.second, D->xyplan[i][1], D->xyplan[i][2]) <= 170; })) v.push_back(i);
  }
  return v;
}

static void Others(const std::vector<i16>& reg) {
  Head("OTHER PLANETS NEAR US");
  out += "within 170 ly of an own planet or ship. ? = not known. seen = turn of the last report.\n";
  Row({"planet", "at", "owner", "temp", "clans", "natives", "Ne+core", "Tri+core", "Dur+core", "Mol+core", "seen", "room for our clans"});
  std::string dark;
  for (i16 i : reg) {
    const uVPAData::PRec* p = D->planet[i];
    if (p != nullptr && p->owner == me) continue;
    const i16 o = D->eplan[i].owner;
    const std::string own = p != nullptr && p->owner > 0 ? Race(p->owner) : o > 0 && o <= 12 ? Race(o) : p != nullptr && p->owner == 0 ? "nobody" : "?";
    if (p == nullptr || (p->climate < 0 && p->N < 0 && p->natives < 0 && own == "?")) {
      dark += (dark.empty() ? "" : ", ") + ("P" + N(i)) + " (" + N(D->xyplan[i][1]) + "," + N(D->xyplan[i][2]) + ")" + (own == "?" ? "" : " " + own);
      continue;
    }
    std::string room = "?";
    if (p->climate >= 0) {
      uVPAData::PRec q = *p;
      q.owner = me;
      q.colonists = std::max<i32>(q.colonists, 0);
      i32 colo, ming, maxc, grow, maxnat, grownat, a1, a2, a3, a4;
      uVPAData::PRec* keep = D->planet[i];
      D->planet[i] = &q;                                   // the number of a planet is found by its record
      uVPAData::CalcMaxPop(&q, colo, ming, maxc, grow, maxnat, grownat, a1, a2, a3, a4);
      D->planet[i] = keep;
      room = N(maxc);
    }
    const auto min = [](i32 a, i32 c) { return Known(a) + "+" + Known(c); };
    Row({Pl(i), "(" + N(D->xyplan[i][1]) + "," + N(D->xyplan[i][2]) + ")", own, p->climate < 0 ? "?" : N(100 - p->climate), Known(p->colonists), Natives(*p, i), min(p->N, p->Nc), min(p->T, p->Tc), min(p->D, p->Dc), min(p->M, p->Mc), N(p->when), room});
  }
  if (!dark.empty()) {
    out += "nothing known of: " + dark + "\n";
  }
  Head("DISTANCES");
  out += "to planets within 170 ly, light years; up to 81 is one turn at warp 9 (planets have a gravity well of 3 ly, not at warp 1).\n";
  for (i16 i : reg) {
    if (D->planet[i] == nullptr || D->planet[i]->owner != me) continue;
    std::vector<std::pair<double, i16>> v;
    for (i16 j : reg) {
      const double d = Ly(D->xyplan[i][1], D->xyplan[i][2], D->xyplan[j][1], D->xyplan[j][2]);
      if (j != i && d <= 170) v.push_back({d, j});
    }
    std::sort(v.begin(), v.end());
    out += "P" + N(i) + ":";
    for (size_t k = 0; k < v.size() && k < 14; k++) {
      out += " P" + N(v[k].second) + "=" + D1(v[k].first);
    }
    out += "\n";
  }
}

static void Space() {
  Head("FOREIGN SHIPS");
  out += "seen in the last three turns; the target is not known, only heading and warp.\n";
  Row({"ship", "owner", "hull", "at", "warp", "heading", "mass", "arms", "seen", "next to"});
  for (i16 i = 1; i <= uVPAData::NUM_SHIPS; i++) {
    const uVPAData::SRec* s = D->ship[i];
    if (s == nullptr || s->owner == me || s->owner <= 0 || s->when < now - 2) continue;
    double best = 1e9;
    i16 b = 0;
    for (i16 p = 1; p <= uVPAData::NUM_PLANETS; p++) {
      if (D->planet[p] != nullptr && D->planet[p]->owner == me) {
        if (const double d = Ly(s->x, s->y, D->xyplan[p][1], D->xyplan[p][2]); d < best) best = d, b = p;
      }
    }
    Row({"S" + N(i), Race(s->owner), HullName(s->hull), Place(s->x, s->y), Known(s->warp), s->mission == -1 && s->warp > 0 ? N(s->enemy) : "-", Known(s->mass), s->Wl != -1 ? Arms(*s) : "?", N(s->when), b > 0 ? "our P" + N(b) + " " + D1(best) + " ly" : "-"});
  }
  Head("MINE FIELDS");
  Row({"field", "owner", "at", "units", "radius", "kind", "seen"});
  for (i16 i = 1; i <= uVPAData::NUM_MINES; i++) {
    const uVPAData::MRec* m = D->mines[i];
    if (m == nullptr || m->when < now - 3) continue;
    const i32 u = uExtFeat::AgedMineUnits(m->units, m->web, m->when, m->x, m->y);
    if (u <= 0) continue;
    Row({"M" + N(i), m->owner == me ? "we" : Race(m->owner), Place(m->x, m->y), N(u), N(uExtFeat::MineRadius(u)), (m->web & 1) == 1 ? "Web Mines" : "Mines", N(m->when)});
  }
  Head("ION STORMS");
  Row({"storm", "at", "radius", "MeV", "warp", "heading"});
  for (i16 i = 1; i <= 50; i++) {
    const uVPAData::IRec* q = D->ion[i];
    if (q != nullptr && q->radius > 0) Row({"I" + N(i), "(" + N(q->x) + "," + N(q->y) + ")", N(q->radius), N(q->voltage), N(q->warp), N(q->heading)});
  }
}

static void Checks() {
  Head("COMMON MISTAKES (Shift-F11)");
  std::vector<std::string> v;
  uScreen::MenuTap = &v;
  uVPA4::MyMax();
  uScreen::MenuTap = nullptr;
  std::string o;
  for (size_t i = 5; i + 2 < v.size(); i++) {              // the first lines are the addons, the last two the end of the menu
    if (v[i].compare(0, 3, "---") != 0) {
      o += Txt(rt::PStr<255>(rt::SV(v[i].data(), (i32)v[i].size()))) + "\n";
    }
  }
  out += o.empty() ? "none\n" : o;
  uSimul::AiChanges(out);
}

static Bool Has(const std::string& f) { return !uAiHints::ReadAll(f).empty(); }
void Write() {
  out.clear();
  D = uVPAData::c.TEnd->data;
  me = uVPAData::v.player;
  now = uVPAData::c.today;
  out = "# VPA64 turn data, format 1\n";
  Game();
  Rules();
  Ships();
  Planets();
  Bases();
  Others(Region());
  Space();
  Checks();
  if (Has(Txt(uVPAData::c.addir) + "KI_" + N(me) + "_" + N(now) + ".md")) {
    uSimul::AiCheck(out);
  }
  out += "\n## END\n";
  rt::File f;
  const std::string fn = Txt(uVPAData::c.addir) + "VPA64AI.TXT";
  rt::assign(f, rt::SV(fn.data(), (i32)fn.size()));
  rt::rewrite(f, 1);
  if (rt::ioresult() == 0) {
    rt::blockwrite(f, out.data(), (i32)out.size());
    rt::close(f);
  }
  if (rt::ioresult() != 0) {
    ;
  }
}
}}
