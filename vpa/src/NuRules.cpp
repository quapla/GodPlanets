// Part of GodPlanets. Rules of planets.nu that need more than one switch, see NuRules.h.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include <cmath>
#include <algorithm>
#include <cstring>
#include "NuRules.h"
#include "AuxF.h"
#include "StrF.h"
#include "NuGame.h"
#include "ExtFeat.h"
#include "Hullfunc.h"
#include "ptcgraph.h"
#include "Building.h"
namespace GodPlanet {
namespace uNuRules {
using uVPAData::SRec;
using uVPAData::PRec;
using uVPAData::BRec;

static uVPAData::TurnData* D() {
  return uVPAData::v.TTurn == nullptr ? nullptr : uVPAData::v.TTurn->data;
}
// the forecast of a planet counts as turn + 1 and hides the player behind + 20
static i16 Me() {
  return uVPAData::v.player > 20 ? uVPAData::v.player - 20 : uVPAData::v.player;
}
static i16 Now() {
  return uVPAData::v.turn > uVPAData::c.today ? uVPAData::c.today : uVPAData::v.turn;
}
static Bool Set(rt::SV key) {
  return uVPAData::v.Addon.NU && uNuGame::NuSetOn(rt::AStr(key));
}
static Bool PlanetOK(i16 p) {
  return D() != nullptr && p >= 1 && p <= uVPAData::NUM_PLANETS && D()->xyplan[p][1] >= 0;
}
static Bool Known(const SRec* s) {
  return s != nullptr && s->hull >= 1 && s->hull <= uVPAData::NUM_HULLS;
}
static Bool Mine(const SRec* s) {
  return Known(s) && s->owner == Me() && s->when == Now();
}
static i32 Dist2(i32 x1, i32 y1, i32 x2, i32 y2) {
  return uVPAData::Distance2(x1, y1, x2, y2);
}
static i16 PlanetHere(i16 x, i16 y) {
  return uVPAData::PSearchXY(x, y);
}

Bool Game() {
  return Set(rt::lit("campaignmode"));
}

Bool Adv(i16 n) {
  return Game() && uVPAData::NuAdvOn(n);
}

i32 Hull(const SRec& s) {
  return s.hull < 1 || s.hull > uVPAData::NUM_HULLS ? 0 : uNuGame::NuHullOf(s.hull);
}

Bool Can(const SRec& s, rt::SV ability) {
  return uVPAData::v.Addon.NU && Known(&s) && rt::pos(ability, rt::sv(uNuGame::NuHullSpecial(s.hull))) > 0;
}

// ---------------------------------------------------------------- Hisssss
i16 MaxHiss() {
  const i32 n = uVPAData::v.Addon.NU ? uNuGame::NuSetInt(rt::AStr(rt::lit("maxhissersperplanet"))) : 0;
  return n > 0 ? (i16)std::min<i32>(n, uVPAData::c.MaxShipsHissing) : uVPAData::c.MaxShipsHissing;
}

// the own hulls are known only for the own race
Bool HissCounts(const SRec& s) {
  return !uVPAData::v.Addon.NU || uVPAData::c.Race[Me()] != 2 || !Set(rt::lit("racehullsonlyhiss")) || uNuGame::NuIsRaceHull(Hull(s));
}

// ---------------------------------------------------------------- Covert Data Link
static Bool SpyIn(const uVPAData::TRec* t, i16 planet) {
  if (t == nullptr || t->data == nullptr) {
    return false;
  }
  const i16 x = t->data->xyplan[planet][1], y = t->data->xyplan[planet][2];
  for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
    const SRec* s = t->data->ship[k];
    if (s != nullptr && s->owner == Me() && s->when == t->turn && s->mission == 9 && s->x == x && s->y == y) {
      return true;
    }
  }
  return false;
}

Bool Spied(i16 planet, i16 turn) {
  if (!PlanetOK(planet) || uVPAData::c.Race[Me()] != 3) {
    return false;
  }
  for (uVPAData::TRec* t = uVPAData::v.TTurn; t != nullptr && t->turn >= turn - 1; t = t->prev) {
    if (t->turn > turn) {
      continue;
    }
    if (t->data == nullptr) {
      uVPAData::LoadTurnData(t);
    }
    if (SpyIn(t, planet)) {
      return true;
    }
  }
  return false;
}

// ---------------------------------------------------------------- mine fields
// the storms move before the sweeping
static Bool StormOver(const uVPAData::MRec& m, i32 larger, Bool moved = true) {   // the storms before or after their move
  if (D() == nullptr) {
    return false;
  }
  for (i16 i = 1; i <= 50; i++) {
    const uVPAData::IRec* s = D()->ion[i];
    if (s == nullptr || s->radius <= larger) {
      continue;
    }
    const double a = s->heading * 3.141592653589793 / 180.0, w = moved ? (double)s->warp * s->warp : 0.0;
    if (Dist2(m.x, m.y, s->x + (i32)std::lround(std::sin(a) * w), s->y + (i32)std::lround(std::cos(a) * w)) <= (i32)s->radius * s->radius) {
      return true;
    }
  }
  return false;
}

Bool FieldInStorm(const uVPAData::MRec& m) {
  return uVPAData::v.Addon.NU && StormOver(m, -1);
}

Bool SweepShut(const uVPAData::MRec& m, Bool fighters) {
  if (uVPAData::c.PHOST && !uVPAData::v.Addon.NU) {
    return uVPAData::c.IonStormsHideMines && StormOver(m, (i32)std::sqrt((double)std::max<i32>(m.units, 0)), false);   // 1.0.25: the sweeping is before the storms move
  }
  return !fighters && StormOver(m, -1);
}

double MineDensity(i32 units, Bool web) {
  return !web && units > 22500 && Game() ? units / 22500.0 : 1.0;
}

// 1.0.35: 102 finished games of planets.nu: 1.046 % for each ly with cloak (1159 hits on 110844 ly), as without; the help says 0.5
double CloakOdds() {
  return uVPAData::v.Addon.NU ? (double)uVPAData::c.MineHitOdds : uVPAData::c.MineHitOddsWhenCloakedX10 / 10.0;
}

double FieldR2(i32 units, i16 web) {
  units = std::max<i32>(units, 0);
  return units / MineDensity(units, (web & 1) == 1);
}

Bool BeamsReach(i16 x, i16 y, const uVPAData::MRec& m, i32 u, i16 o) {
  if (u <= 0) {
    return uAuxF::No;
  }
  const Bool web = (m.web & 1) == 1;
  const double d = std::hypot((double)x - m.x, (double)y - m.y) - std::floor(std::sqrt(FieldR2(u, m.web)));
  if (uVPAData::v.Addon.NU) {
    return d <= 0.0 || d < (web ? 1.0 : uVPAData::c.SweepRange + 1.0);      // 1.0.35: less than 6 ly, as the client counts and players have seen
  }
  return d <= (double)(web ? uVPAData::PlCfg(uVPAData::c.pWebSweepRange, uVPAData::c.WebSweepRange, o) : uVPAData::PlCfg(uVPAData::c.pSweepRange, uVPAData::c.SweepRange, o));
}

Bool InOwnField(i16 owner, i16 x1, i16 y1, i16 x2, i16 y2) {
  if (D() == nullptr) {
    return false;
  }
  for (i16 i = 1; i <= uVPAData::NUM_MINES; i++) {
    const uVPAData::MRec* m = D()->mines[i];
    if (m == nullptr || m->owner != owner || m->units <= 0 || m->when < uVPAData::c.today) {
      continue;
    }
    const i32 r2 = MineDensity(m->units, (m->web & 1) == 1) > 1 ? 22500 : m->units;
    if (Dist2(m->x, m->y, x1, y1) <= r2 && Dist2(m->x, m->y, x2, y2) <= r2) {
      return true;                                         // a circle: the way between is inside too
    }
  }
  return false;
}

Bool InOwnWeb(i16 owner, i16 x, i16 y) {
  if (D() == nullptr) {
    return false;
  }
  for (i16 i = 1; i <= uVPAData::NUM_MINES; i++) {
    const uVPAData::MRec* m = D()->mines[i];
    if (m != nullptr && m->owner == owner && (m->web & 1) == 1 && m->units > 0 && Dist2(m->x, m->y, x, y) <= m->units) {
      return true;
    }
  }
  return false;
}

i16 DefBeams(i16 planet) {
  if (!PlanetOK(planet) || D()->planet[planet] == nullptr) {
    return 0;
  }
  const i32 d = uAuxF::Max(D()->planet[planet]->defense, 0) + (D()->base[planet] == nullptr ? 0 : uAuxF::Max(D()->base[planet]->defense, 0));
  return (i16)std::min<i32>(10, std::lround(std::sqrt(d / 3.0)));
}

// all torpedoes of the base, the small ones first, until the field has its largest size
static i32 LayFrom(BRec& b, i32 have) {
  const i32 most = Adv(48) ? 22500 : 10000;
  for (i16 t = 1; t <= 11 && have < most; t++) {
    const i32 one = std::lround(t * t * uVPAData::c.UnitsPerTorpRate[Me()] / 100.0);
    if (one > 0 && b.TT[t] > 0) {
      const i32 n = std::min<i32>(b.TT[t], (most - have) / one);
      have += n * one;
      b.TT[t] -= n;
    }
  }
  return have;
}

static Bool Lays(const BRec* b) {
  return b != nullptr && b->owner == Me() && Adv(39) && (b->order == 9 || (b->order == 10 && uVPAData::NuR(Me()) == 7));
}

static i16 LayField(const rt::Arr<uVPAData::MRec*,1,2047>& f, i16 p, i16 web, i16& empty) {
  i16 field = 0;
  double near = 1e9;
  empty = 0;
  for (i16 i = 1; i <= uVPAData::NUM_MINES; i++) {
    if (f[i] == nullptr || f[i]->units <= 0) {
      empty = empty == 0 ? i : empty;
      continue;
    }
    const double d = std::sqrt((double)Dist2(D()->xyplan[p][1], D()->xyplan[p][2], f[i]->x, f[i]->y));
    if (f[i]->owner == Me() && (f[i]->web & 1) == web && d <= std::sqrt((double)f[i]->units) && d < near) {
      near = d;
      field = i;
    }
  }
  return field;
}

void BaseLayStore(i16 p, BRec& b) {
  if (PlanetOK(p) && Lays(&b)) {
    i16 e;
    const i16 k = LayField(D()->mines, p, b.order == 10 ? 1 : 0, e);
    LayFrom(b, k > 0 ? D()->mines[k]->units : 0);
  }
}

void BaseLay(rt::Arr<uVPAData::MRec*,1,2047>& f, Bool take) {
  if (!Adv(39) || D() == nullptr) {
    return;
  }
  for (i16 p = 1; p <= uVPAData::NUM_PLANETS; p++) {
    if (!Lays(D()->base[p])) {
      continue;
    }
    BRec b = *D()->base[p];
    const i16 web = b.order == 10 ? 1 : 0;
    i16 empty, field = LayField(f, p, web, empty);
    const i32 have = LayFrom(b, field > 0 ? f[field]->units : 0);
    if (have <= 0 || (field == 0 && empty == 0)) {
      continue;
    }
    if (field == 0) {
      field = empty;
      if (f[field] == nullptr) {
        rt::new_(f[field]);
      }
      f[field]->x = D()->xyplan[p][1];
      f[field]->y = D()->xyplan[p][2];
      f[field]->owner = Me();
      f[field]->web = web;
      f[field]->when = uVPAData::v.turn;
    }
    f[field]->units = have;
    if (take) {
      *D()->base[p] = b;
    }
  }
}

void BaseSweep(rt::Arr<uVPAData::MRec*,1,2047>& f) {
  if ((!Adv(40) && !Adv(41)) || D() == nullptr) {
    return;
  }
  const i16 me = Me();
  for (i16 p = 1; p <= uVPAData::NUM_PLANETS; p++) {
    const BRec* b = D()->base[p];
    if (b == nullptr || b->owner != me || b->order != 11) {
      continue;
    }
    i16 beam = 1;                                          // the best beam the base can build
    for (i16 i = 1; i <= 10; i++) {
      beam = uVPAData::v.Beams[i].tech <= b->Wl ? i : beam;
    }
    const i32 power = Adv(40) ? DefBeams(p) * beam * beam : 0;
    for (i16 i = 1; i <= uVPAData::NUM_MINES; i++) {
      uVPAData::MRec* m = f[i];
      if (m == nullptr || m->units <= 0 || uVPAData::IsAllied(2, m->owner, me)) {
        continue;
      }
      const Bool web = (m->web & 1) == 1;
      const double d = std::sqrt((double)Dist2(D()->xyplan[p][1], D()->xyplan[p][2], m->x, m->y)) - uExtFeat::MineRadius(m->units);
      if (!FieldInStorm(*m) && BeamsReach(D()->xyplan[p][1], D()->xyplan[p][2], *m, m->units, me)) {
        m->units = std::max<i32>(0, m->units - power * (web ? uVPAData::PlCfg(uVPAData::c.pWebSweepRate, uVPAData::c.WebSweepRate, me) : uVPAData::PlCfg(uVPAData::c.pSweepRate, uVPAData::c.SweepRate, me)));
      }
      if (Adv(41) && !web && d <= 100 && !uVPAData::HardenedMines(m->owner)) {
        m->units = std::max<i32>(0, m->units - 20 * b->fighters);
      }
    }
  }
}

// ---------------------------------------------------------------- chunnel
Bool ChunnelStable(const SRec& s, i16 x, i16 y) {
  if (!uVPAData::v.Addon.NU || D() == nullptr) {
    return false;
  }
  if (Set(rt::lit("chunnelstabilizationeverywhere")) && uVPAData::NuR(s.owner) == 6) {
    return true;
  }
  if (!Game()) {
    return false;
  }
  for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
    const SRec* g = D()->ship[k];
    if (Known(g) && g->when == Now() && Can(*g, rt::lit("Chunnel Stabilizer"))) {
      const i32 r = 100 + 50 * std::max<i32>(1, g->El);     // Stardrive 1: 150 ly, Transwarp: 550 ly
      if (Dist2(g->x, g->y, x, y) <= r * r) {
        return true;
      }
    }
  }
  return false;
}

Bool HiveStays(const SRec& s) {
  return Set(rt::lit("nochunnelhives")) && Hull(s) == 115;
}

// ---------------------------------------------------------------- storms, own bases with shield
Bool IonSafe(i16 ship) {
  if (!Adv(37) || D() == nullptr || ship < 1 || ship > uVPAData::NUM_SHIPS || !Mine(D()->ship[ship])) {
    return false;
  }
  const i16 p = PlanetHere(D()->ship[ship]->x, D()->ship[ship]->y);
  return p > 0 && D()->base[p] != nullptr && D()->base[p]->owner == Me();
}

// 1.0.49: damage of one mine in percent.  THost and planets.nu round 10000 / (mass + 1) (11 hits in real turns: Missouri 25, Patriot 110,
// LDSF 76, Diplomacy 55, Cobol 86, RU25 152 ...); PHost cuts off and has no + 1 (PHost formulas)
i32 MineHit(i16 hull, Bool web) {
  const double d = 100.0 * (web ? uVPAData::c.WebHitDamageFor100KT : uVPAData::c.MineHitDamageFor100KT);
  const i16 mass = uVPAData::v.Hulls[hull].mass;
  if (uVPAData::c.PHOST && !uVPAData::v.Addon.NU) {
    return (i32)(d / std::max<i16>(mass, 1));
  }
  return (i32)std::floor(d / (mass + 1) + 0.5);
}

Bool StormOn(i16 ship, i16 when, StormHit& h) {
  h = StormHit();
  if (!uVPAData::v.Addon.NU || D() == nullptr || ship < 1 || ship > uVPAData::NUM_SHIPS || !Mine(D()->ship[ship]) || (when == 1 && IonSafe(ship))) {
    return false;
  }
  SRec s = *D()->ship[ship];
  if (uHullfunc::ShipOrHullDoes(ship, uHullfunc::SPC_IonShield, -1, -1) || (uVPAData::ShipIsCloaking(s.owner, s.mission) && uVPAData::IsShipFunc3(s, uHullfunc::SPC_Cloak, uHullfunc::SPC_HardenedCloak, uHullfunc::SPC_AdvancedCloak))) {
    return false;
  }
  uVPAData::TIonDrag d;
  if (when == 2) {
    if (s.warp < 1 || std::abs(s.wx) >= 5000 || std::abs(s.wy) >= 5000) {
      return false;
    }
    s.x += s.wx;
    s.y += s.wy;
  }
  if (!uVPAData::IonDragAt(s.x, s.y, when, d) || d.volt < 150) {
    return false;
  }
  uVPAData::SetShipMass(s);
  const i32 exp = uNuGame::ShipExp(ship);
  h.volt = d.volt;
  h.shield = s.mass + exp - 20 * (10 - s.El) - (s.fuel < 1 ? 50 : 0);
  h.damage = std::max<i32>(h.volt - h.shield, 0);
  if (h.damage > 0) {
    h.crew = std::clamp<i32>((i32)std::lround(h.volt - s.mass - 2.0 * exp + 0.3 * s.crew), 0, std::max<i32>(s.crew, 0));
  }
  return true;
}

rt::PStr<40> StormText(i16 ship, i16 when) {
  StormHit h;
  if (!StormOn(ship, when, h)) {
    return rt::PStr<40>();
  }
  if (h.damage >= 100) {
    return rt::PStr<40>(rt::lit(" LOST"));
  }
  return h.damage > 0 ? rt::PStr<40>(rt::cat(rt::lit(" dmg "), rt::sv(uStrF::NStr0(h.damage)), rt::lit("%"))) : rt::PStr<40>(rt::lit(" no dmg"));
}

Bool DragOf(i16 ship, i16 x, i16 y, uVPAData::TIonDrag& d) {
  return !IonSafe(ship) && uVPAData::IonDragAt(x, y, 1, d);
}

Bool MayDrag(i16 ship, i16 x, i16 y, i16& volt) {
  uVPAData::TIonDrag d;
  if (D() == nullptr || DragOf(ship, x, y, d) || IonSafe(ship) || d.ion <= 0 || D()->ion[d.ion] == nullptr || (uVPAData::c.PHOST && !uVPAData::v.Addon.NU)) {
    return false;
  }
  volt = d.volt;
  return D()->ion[d.ion]->grow && d.volt >= 140 && d.volt < 150;
}

void SweepFrom(i16 ship, i16& x, i16& y) {
  uVPAData::TIonDrag d;
  if ((uVPAData::v.Addon.NU || !uVPAData::c.PHOST) && DragOf(ship, x, y, d)) {
    x += d.dx;
    y += d.dy;
  }
  GroupMoved(ship, x, y);
}

// 1.0.35, Campaign: the ships at the place of a Command Ship move before mines are laid and swept (host order 19, 21, 24).
// Not those that intercept, tow or are towed.  x, y = where the ship is then
Bool GroupMoved(i16 ship, i16& x, i16& y) {
  if (!Game() || D() == nullptr || !Mine(D()->ship[ship])) {
    return false;
  }
  SRec s = *D()->ship[ship];
  if (s.warp < 1 || (s.wx == 0 && s.wy == 0) || s.mission == 7 || s.mission == 8 || s.mission == 21 || uVPAData::UnderTow(ship) != 0) {
    return false;
  }
  for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
    const SRec* o = D()->ship[k];
    if (Mine(o) && o->x == s.x && o->y == s.y && Can(*o, rt::lit("Command Ship"))) {
      s.x = x;
      s.y = y;
      uVPAData::CalcMove(s, nullptr, uAuxF::No);
      x = s.x;
      y = s.y;
      return true;
    }
  }
  return false;
}

// records of VPA64ION: ship = the drag it is aimed against, ship + 20000 = the waypoint set then
static constexpr i16 AimWp = 20000;

Bool IonAimed(i16 ship, uVPAData::TIonDrag& d) {
  if (D() == nullptr || uVPAData::v.turn != uVPAData::c.today || uVPAData::v.SimActive || ship < 1 || ship > uVPAData::NUM_SHIPS || !Mine(D()->ship[ship])) {
    return false;
  }
  const SRec& s = *D()->ship[ship];
  i16 a, b;
  if (!uVPAData::IonFixed(ship, a, b) || !DragOf(ship, s.x, s.y, d)) {
    return false;
  }
  return !uVPAData::IonFixed(ship + AimWp, a, b) || (a == s.wx && b == s.wy);
}

void IonAimSet(i16 ship, Bool on) {
  uVPAData::TIonDrag d;
  const SRec& s = *D()->ship[ship];
  on = on && DragOf(ship, s.x, s.y, d);
  uVPAData::IonFixSet(ship, on ? d.dx : 0, on ? d.dy : 0, on);
  uVPAData::IonFixSet(ship + AimWp, on ? s.wx : 0, on ? s.wy : 0, on);
}

i16 IonAimTrouble(i16 ship, i16& turns) {
  turns = 0;
  uVPAData::TIonDrag d;
  if (!IonAimed(ship, d)) {
    return 0;
  }
  SRec s = *D()->ship[ship];
  if (s.wx == 0 && s.wy == 0) {
    return 0;
  }
  if (s.warp < 1) {
    return 1;
  }
  s.x += d.dx;
  s.y += d.dy;
  i16 burn = 0;
  uVPAData::CalcMovement(&s, uVPAData::StdTowPtr(s), burn, turns);
  if (s.fuel < 1 || burn > s.fuel) {
    return 2;
  }
  i16 a, b;                                                // an escape point: its waypoint lies further out on purpose
  return turns > 1 && !uVPAData::IonFixed(ship + 10000, a, b) ? 3 : 0;
}

// ---------------------------------------------------------------- Intercept Interference
// protects every ship of the same owner that starts the turn where the cruiser is
// 1.0.35: a cloaked ship that intercepts its Primary Enemy
static Bool Priority(const SRec& s) {
  if (!uVPAData::v.Addon.NU || (s.mission != 21 && s.mission != 8) || s.intr_ship < 1 || s.intr_ship > uVPAData::NUM_SHIPS || !Known(D()->ship[s.intr_ship])) {
    return false;
  }
  const i16 o = D()->ship[s.intr_ship]->owner;
  return o != s.owner && s.enemy == o && (s.mission == 21 || uVPAData::IsShipFunc(s, uVPAData::hfCloak) || uVPAData::IsShipFunc(s, uVPAData::hfAdvCloak));
}

Bool InterceptBlocked(i16 ship) {
  if (!uVPAData::v.Addon.NU || D() == nullptr || !Mine(D()->ship[ship])) {
    return false;
  }
  const SRec& s = *D()->ship[ship];
  const Bool cloakint = s.mission == 21;
  if ((!cloakint && s.mission != 8) || s.intr_ship < 1 || s.intr_ship > uVPAData::NUM_SHIPS || !Known(D()->ship[s.intr_ship])) {
    return false;
  }
  const SRec& t = *D()->ship[s.intr_ship];
  if (t.owner == s.owner) {
    return false;
  }
  if (!cloakint && (s.enemy != t.owner || !(uVPAData::IsShipFunc(s, uVPAData::hfCloak) || uVPAData::IsShipFunc(s, uVPAData::hfAdvCloak)))) {
    return false;                                          // a plain intercept is not disturbed
  }
  if (Can(s, rt::lit("Recloak Intercept"))) {
    return false;
  }
  const Bool mos = Set(rt::lit("moscowinterceptinterference")), ssc = Set(rt::lit("sscruiserinterceptinterference"));
  for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
    const SRec* g = D()->ship[k];
    if (!Known(g) || g->when != Now() || g->owner != t.owner || g->x != t.x || g->y != t.y) {
      continue;
    }
    const auto n = rt::sv(uVPAData::v.Hulls[g->hull].name);
    if ((mos && rt::pos(rt::lit("Moscow"), n) == 1) || (ssc && rt::pos(rt::lit("Super Star Cruiser"), n) == 1) || Can(*g, rt::lit("Intercept Interference"))) {
      return true;
    }
  }
  return false;
}

// ---------------------------------------------------------------- Super Refit
i16 RefitEngine(i16 ship) {
  if (D() == nullptr || !Mine(D()->ship[ship])) {
    return 0;
  }
  const SRec& s = *D()->ship[ship];
  const i16 p = PlanetHere(s.x, s.y);
  if (p <= 0 || D()->base[p] == nullptr || D()->planet[p] == nullptr || D()->planet[p]->owner != Me() || D()->base[p]->owner != Me()) {
    return s.El;                                           // no refit here: it flies with what it has
  }
  const BRec& b = *D()->base[p];
  i32 store[10] = {};
  for (i16 i = 1; i <= 9; i++) {
    store[i] = b.EE[i];
  }
  if (b.cHl >= 1 && b.cHl <= uVPAData::MAX_RH && uVPAData::v.RaceHull[b.owner][b.cHl] > 0 && b.cEl >= 1 && b.cEl <= 9) {
    store[b.cEl] = std::max<i32>(0, store[b.cEl] - uVPAData::v.Hulls[uVPAData::v.RaceHull[b.owner][b.cHl]].engines);   // the new ship first
  }
  for (i16 k = 1; k <= ship; k++) {                        // the refits by the number of the ship
    const SRec* q = D()->ship[k];
    if (!Mine(q) || (q->mission != 9 && q->mission != uVPAData::c.ExtMissionsStartAt + 11) || q->fuel <= 0 || q->x != s.x || q->y != s.y || q->El < 1 || q->El > 9) {
      continue;
    }
    const i16 n = uVPAData::v.Hulls[q->hull].engines;
    store[q->El] += n;
    for (i16 i = 9; i >= 1; i--) {
      if (store[i] >= n) {
        store[i] -= n;
        if (k == ship) {
          return i;
        }
        break;
      }
    }
  }
  return s.El;
}

i16 RefitWarp(i16 ship) {
  if (D() == nullptr || uVPAData::c.Race[Me()] != 1 || !uVPAData::c.SuperRefit || !Mine(D()->ship[ship])) {
    return 0;
  }
  const SRec& s = *D()->ship[ship];
  if ((s.mission != 9 && s.mission != uVPAData::c.ExtMissionsStartAt + 11) || s.fuel <= 0 || s.warp < 1 || (s.wx == 0 && s.wy == 0) || uVPAData::UnderTow(ship) != 0) {
    return 0;
  }
  const i16 e = RefitEngine(ship);
  const i16 w = e >= 1 && e <= 9 ? uVPAData::GetSafeWarp(e) : 0;
  const double d = std::hypot((double)s.wx, (double)s.wy);
  // only when the faster engine saves a turn
  return w > s.warp && std::ceil(d / (s.warp * s.warp)) > std::ceil(d / (w * w)) ? w : 0;
}

static Bool RefitThere(const SRec* s, i16 x, i16 y) {
  if (!Mine(s) || (s->mission != 9 && s->mission != uVPAData::c.ExtMissionsStartAt + 11)) {
    return false;
  }
  return (s->x == x && s->y == y) || (s->warp > 0 && s->x + s->wx == x && s->y + s->wy == y);
}

i16 RefitRisk(i16 planet, i16& ship) {
  ship = 0;
  if (!uVPAData::v.Addon.NU || !uVPAData::c.SuperRefit || uVPAData::c.Race[Me()] != 1 || !PlanetOK(planet) || D()->planet[planet] == nullptr || D()->base[planet] == nullptr || D()->planet[planet]->owner != Me()) {
    return 0;
  }
  const BRec& b = *D()->base[planet];
  const i16 x = D()->xyplan[planet][1], y = D()->xyplan[planet][2];
  const Bool dmp = uVPAData::FCEq(D()->planet[planet]->fcode, rt::lit("dmp"));
  // what a new ship here takes away first (builds 29, refit 31, dmp 46)
  i16 nE = 0, nW = 0, nT = 0;
  if (b.cHl >= 1 && b.cHl <= uVPAData::MAX_RH && uVPAData::v.RaceHull[b.owner][b.cHl] > 0) {
    nE = b.cEl >= 1 && b.cEl <= 9 ? uVPAData::v.Hulls[uVPAData::v.RaceHull[b.owner][b.cHl]].engines : 0;
    nW = b.cWl >= 1 && b.cWl <= 10 ? b.cWn : 0;
    nT = b.cTl >= 1 && b.cTl <= 11 ? b.cTn : 0;
  }
  i16 best = 0;
  for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
    const SRec* s = D()->ship[k];
    if (!Mine(s)) {
      continue;
    }
    const auto& h = uVPAData::v.Hulls[s->hull];
    const Bool here = RefitThere(s, x, y);
    // is there a set that the ship would take, now and after the new ship
    Bool set = false, left = false;
    auto look = [&](i16 store, i16 used, i16 need, Bool better) {
      if (need > 0 && better && store >= need) {
        set = true;
        left = left || store - used >= need;
      }
    };
    for (i16 i = 1; i <= 9; i++) {
      look(b.EE[i], i == b.cEl ? nE : 0, h.engines, i > s->El);
    }
    for (i16 i = 1; i <= 10; i++) {
      look(b.WW[i], i == b.cWl ? nW : 0, h.weapons, i > s->Wl || s->weapons < h.weapons);
    }
    for (i16 i = 1; i <= 11; i++) {
      look(b.LL[i], i == b.cTl ? nT : 0, h.launchers, i > s->Tl || s->launchers < h.launchers);
    }
    const Bool orbit = s->x == x && s->y == y, coming = s->warp > 0 && s->x + s->wx == x && s->y + s->wy == y;
    i16 is = 0;
    if (here) {
      if (set && !left) {
        is = 2;                                            // the new ship takes the parts
      } else {
        // no whole set at all: the ship's own incomplete weapons stay in the store
        Bool w = h.weapons == 0 || s->weapons == 0, t = h.launchers == 0 || s->launchers == 0;
        for (i16 i = 1; i <= 10; i++) {
          w = w || b.WW[i] - (i == b.cWl ? nW : 0) + (i == s->Wl ? s->weapons : 0) >= h.weapons;
        }
        for (i16 i = 1; i <= 11; i++) {
          t = t || b.LL[i] - (i == b.cTl ? nT : 0) + (i == s->Tl ? s->launchers : 0) >= h.launchers;
        }
        is = !w || !t ? 3 : 0;
      }
    } else if (set) {
      // the parts go this turn (dmp, or the new ship takes them), or the ship is there without the order
      const Bool goes = dmp || !left;
      is = goes && (orbit || coming) ? 2 : goes || orbit ? 1 : 0;
    }
    if (is > 0 && (best == 0 || (best == 1 && is > 1))) {
      best = is;
      ship = k;
    }
  }
  return best;
}

// ---------------------------------------------------------------- homeworld
static i16 HomeWorld() {
  static i16 home = 0, who = 0;
  static const uVPAData::TRec* from = nullptr;
  uVPAData::TRec* t = uVPAData::v.TTurn;
  while (t != nullptr && t->prev != nullptr) {
    t = t->prev;
  }
  if (t == nullptr || t->turn > 3) {
    return 0;                                              // the start of the game is not in the database
  }
  if (from == t && who == Me()) {
    return home;
  }
  from = t;
  who = Me();
  home = 0;
  if (t->data == nullptr) {
    uVPAData::LoadTurnData(t);
  }
  if (t->data == nullptr) {
    return 0;
  }
  i32 most = 0;
  for (i16 p = 1; p <= uVPAData::NUM_PLANETS; p++) {
    const PRec* q = t->data->planet[p];
    if (q != nullptr && q->owner == who && t->data->base[p] != nullptr && q->colonists > most) {
      most = q->colonists;
      home = p;
    }
  }
  return home;
}

// what the loss of the homeworld costs: happiness of the colonists; an armed enemy ship one move away or nearer
i32 HomeLoss(i16& home, i16& enemy, i32& riots) {
  home = enemy = 0;
  riots = 0;
  if (!uVPAData::v.Addon.NU || D() == nullptr || uVPAData::v.turn != uVPAData::c.today || uVPAData::NuR(Me()) == 12) {
    return 0;
  }
  const i32 c = uNuGame::NuSetInt(rt::AStr(rt::lit("hwlosthappinesslosscolonists"))), n = uNuGame::NuSetInt(rt::AStr(rt::lit("hwlosthappinesslossnatives")));
  if (c <= 0 && n <= 0) {
    return 0;
  }
  home = HomeWorld();
  if (home < 1 || D()->planet[home] == nullptr || D()->planet[home]->owner != Me()) {
    home = 0;
    return 0;
  }
  i32 near2 = 84 * 84 + 1;
  for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
    const SRec* s = D()->ship[k];
    if (!Known(s) || s->when != Now() || s->owner < 1 || s->owner > uVPAData::NUM_RACES || s->owner == Me() || uVPAData::IsAllied(2, Me(), s->owner)) {
      continue;
    }
    const auto& h = uVPAData::v.Hulls[s->hull];
    const i32 d = Dist2(s->x, s->y, D()->xyplan[home][1], D()->xyplan[home][2]);
    if ((h.weapons > 0 || h.bays > 0 || h.launchers > 0) && d < near2) {
      near2 = d;
      enemy = k;
    }
  }
  if (enemy > 0) {
    for (i16 p = 1; p <= uVPAData::NUM_PLANETS; p++) {
      const PRec* q = D()->planet[p];
      if (q != nullptr && p != home && q->owner == Me() && ((q->Cstat >= 0 && q->Cstat - c < 40) || (q->natives > 0 && q->Nstat >= 0 && q->Nstat - n < 40))) {
        ++riots;
      }
    }
  }
  return c;
}

// ---------------------------------------------------------------- Campaign: economy
i32 FreeFighters(i16 owner) {
  if (owner < 1 || owner > 11) {
    return 0;
  }
  i32 n = uVPAData::c.FreeFighters[owner];
  if (owner == Me()) {
    n += (Adv(53) ? 4 : 0) + (Adv(54) ? 3 : 0) + (Adv(55) ? 2 : 0) + (Adv(56) ? 1 : 0);
  }
  return n;
}

i16 ColTemp(i16 owner, i16 climate) {
  return owner == Me() && Adv(76) ? 50 : 100 - climate;
}

i16 GroundKill(i16 race) {
  const i16 n = uVPAData::c.GroundKillFactor[race];
  return race == Me() && Adv(80) ? std::max<i16>(n, 5) : n;
}

i16 GroundDef(i16 race) {
  const i16 n = uVPAData::c.GroundDefenseFactor[race];
  return race == Me() && Adv(81) ? std::max<i16>(n, 5) : n;
}

i16 MostDefense(i32 clans) {
  return clans > 50 ? 50 + (i16)std::sqrt((double)clans - 50) : (i16)std::max<i32>(clans, 0);
}

Ground DropClans(uVPAData::PRec& p, uVPAData::BRec* b, uVPAData::SRec& s) {
  Ground g;
  if (s.CC <= 0 || s.owner < 1 || s.owner > 11) {
    return g;
  }
  const i32 n = s.CC;
  s.CC = 0;
  if (p.owner == s.owner) {
    p.colonists += n;
    g.what = dropOwn;
    g.clans = p.colonists;
    return g;
  }
  const auto take = [&](i32 clans) {
    p.owner = s.owner;
    p.colonists = g.clans = clans;
    p.Ctax = 0;
    p.build = 0;
    if (b != nullptr) {                                    // the base changes hands: no orders, no hulls
      b->owner = s.owner;
      b->order = b->fOp = b->fShip = 0;
      b->cHl = b->cEl = b->cWl = b->cWn = b->cTl = b->cTn = b->cBn = 0;
      rt::fill(&b->HH, (int)sizeof(b->HH), (int)0);
    }
  };
  if (p.owner <= 0) {
    p.Cstat = 100;
    take(n);
    g.what = dropFree;
    return g;
  }
  const i16 foe = p.owner;
  const i32 kill = std::max<i32>(GroundKill(s.owner), 1), def = foe <= 11 ? std::max<i32>(GroundDef(foe), 1) : 1;
  if (n >= 10 && s.fuel > 0 && s.damage <= 0 && uVPAData::IsShipFunc(s, uVPAData::hfImperialAssault)) {
    p.defense = 0;
    take(n);
    g.what = dropTaken;
    return g;
  }
  if (p.colonists <= 0) {                                  // somebody's planet has clans: they are not known
    g.what = dropUnknown;
    return g;
  }
  const double each = def * (1.0 + 0.05 * std::max<i16>(p.defense, 0));
  const i64 a = (i64)n * kill, d = (i64)std::floor(p.colonists * each + 1e-6);
  g.need = (i32)(d / kill + 1);
  if (a > d) {
    take(std::max<i32>(1, (i32)std::lround((double)(a - d) / kill)));
    g.what = dropTaken;
  } else if (a == d) {
    p.owner = 0;
    p.colonists = 0;
    g.what = dropTie;
  } else {
    p.colonists = std::max<i32>(1, (i32)std::lround((double)(d - a) / each));
    g.what = dropLost;
    g.clans = p.colonists;
  }
  return g;
}

Ground DropResult(i16 ship, Bool low) {
  Ground g;
  const SRec* t = D() == nullptr || ship < 1 || ship > uVPAData::NUM_SHIPS ? nullptr : D()->ship[ship];
  if (t == nullptr || t->CC <= 0 || !PlanetOK(t->CPl) || t->owner != Me()) {
    return g;
  }
  const i16 n = t->CPl;
  PRec p;
  if (D()->planet[n] != nullptr) {
    p = *D()->planet[n];
  } else {
    rt::fill(&p, (int)sizeof(p), (int)255);
    p.owner = 0;
  }
  if (p.owner <= 0 && D()->eplan[n].owner >= 1 && D()->eplan[n].owner <= 12) {      // known to belong to somebody, nothing more
    p.owner = D()->eplan[n].owner;
    p.colonists = -1;
  }
  if (p.owner > 0 && p.defense < 0) {
    p.defense = low ? 0 : MostDefense(p.colonists);
  }
  uVPAData::BRec b;
  uVPAData::BRec* pb = nullptr;
  if (D()->base[n] != nullptr) {
    b = *D()->base[n];
    pb = &b;
  }
  for (i16 k = 1; k <= ship; k++) {
    const SRec* o = D()->ship[k];
    if (Mine(o) && o->CC > 0 && o->CPl == n && o->x == t->x && o->y == t->y) {
      SRec s = *o;
      g = DropClans(p, pb, s);
      if (g.what == dropTie) {
        pb = nullptr;
      }
    }
  }
  return g;
}

rt::PStr<40> DropText(i16 ship, u8& color) {
  rt::PStr<40> r;
  const Ground g = DropResult(ship, false), e = DropResult(ship, true);
  const auto num = [](i32 v_) { return uStrF::NStr0(v_); };
  color = uptcgraph::LightGreen;
  if (g.what == dropFree) {
    rt::sassign(r, rt::lit("new colony"));
  } else if (g.what == dropTaken) {
    rt::sassign(r, rt::cat(rt::lit("TAKEN, "), rt::sv(num(g.clans)), rt::lit(" left")));
  } else if (g.what == dropTie || g.what == dropLost || g.what == dropUnknown) {
    color = uptcgraph::LightRed;
    if (g.what == dropUnknown) {
      color = uptcgraph::Yellow;
      rt::sassign(r, rt::lit("clans unknown"));
    } else if (e.need != g.need) {                         // the defense posts are not known
      color = e.what == dropTaken ? uptcgraph::Yellow : uptcgraph::LightRed;
      rt::sassign(r, rt::cat(rt::lit("need "), rt::sv(num(e.need)), rt::lit("-"), rt::sv(num(g.need))));
    } else if (g.what == dropTie) {
      rt::sassign(r, rt::lit("TIE, nobody's"));
    } else {
      rt::sassign(r, rt::cat(rt::lit("FAILS, need "), rt::sv(num(g.need))));
    }
  }
  return r;
}

// mission 27: 1 clan from 1 kt of supplies and 1 kt of a mineral; which mineral goes first is not documented
i32 BuildClans(SRec& s) {
  if (s.mission != 27 || s.owner != Me() || !Adv(71)) {
    return 0;
  }
  i32 n = std::max<i32>(0, std::min<i32>(s.Sup, s.T + s.D + s.M)), left = n;
  for (i16* m : {&s.T, &s.D, &s.M}) {
    const i32 k = std::min<i32>(left, std::max<i32>(0, *m));
    *m -= k;
    left -= k;
  }
  s.Sup -= n;
  s.colonists += n;
  return n;
}

// "Fear": 1 to 10 points a turn by the distance, only the nearest ship counts
// 1.0.45: a Horwasp hive does the same in every game of planets.nu (help: Horwasp Starships); 230 turns of a Home Sector fit exactly
i32 FearAt(i16 planet) {
  if (!uVPAData::v.Addon.NU || !PlanetOK(planet) || D()->planet[planet] == nullptr) {
    return 0;
  }
  const i16 o = D()->planet[planet]->owner;
  if (o < 1 || uVPAData::NuR(o) == 12) {
    return 0;
  }
  i32 worst = 0;
  for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
    const SRec* s = D()->ship[k];
    if (!Known(s) || s->when != Now() || s->owner == o || !((Game() && Can(*s, rt::lit("Fear"))) || Hull(*s) == 106)) {
      continue;
    }
    if (o == Me() && s->owner >= 1 && s->owner <= 12 && uNuGame::v.NuRel[s->owner].known && uNuGame::v.NuRel[s->owner].lfrom >= 2) {
      continue;                                            // Safe Passage or better
    }
    const double d = std::sqrt((double)Dist2(s->x, s->y, D()->xyplan[planet][1], D()->xyplan[planet][2]));
    if (d <= 100) {
      worst = std::max<i32>(worst, 11 - std::max<i32>(1, (i32)std::ceil(d / 10)));
    }
  }
  return worst;
}

// Sunburst Device: 200 units of energy, one lost per light year, 1 degree for each 100 that arrive together
i16 SunHeat(i16 planet) {
  if (!Game() || !PlanetOK(planet)) {
    return 0;
  }
  const i16 px = D()->xyplan[planet][1], py = D()->xyplan[planet][2];
  double sum = 0;
  for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
    const SRec* s = D()->ship[k];
    if (!Mine(s) || s->fuel <= 0 || !Can(*s, rt::lit("Sunburst"))) {
      continue;
    }
    const i32 tx = s->x + s->wx, ty = s->y + s->wy;
    if (Dist2(tx, ty, px, py) > 9) {
      continue;                                            // the waypoint is the planet or its warp well
    }
    double x = s->x, y = s->y;                             // terraforming comes after the movement
    const double w = std::hypot((double)s->wx, (double)s->wy), go = (double)s->warp * s->warp;
    if (w > 0 && s->warp > 0 && !uBuilding::v.SimRun) {
      x += s->wx * std::min(1.0, go / w);
      y += s->wy * std::min(1.0, go / w);
    }
    sum += std::max(0.0, 200.0 - std::hypot(px - x, py - y));
  }
  return (i16)(sum / 100);
}

static Bool Station(const SRec* s) {
  return Mine(s) && Hull(*s) >= 171 && Hull(*s) <= 173;    // 171 = Galactic Trade Station
}

Bool IsStation(i16 ship) {
  return uVPAData::v.Addon.NU && D() != nullptr && ship >= 1 && ship <= uVPAData::NUM_SHIPS && Station(D()->ship[ship]);
}

Bool TradeThere() {
  if (!uVPAData::v.Addon.NU || D() == nullptr) {
    return false;
  }
  for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
    if (Station(D()->ship[k])) {
      return true;
    }
  }
  return false;
}

// 1.0.43 (text of the hull): "Must be away from a planet and not move to be active"; stations link within 200 ly
std::vector<TradeSt> TradeNet() {
  std::vector<TradeSt> l;
  if (!uVPAData::v.Addon.NU || D() == nullptr) {                    // the Home Sector has stations and is no Campaign game
    return l;
  }
  Bool gts = false;
  int all = 0;
  for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
    const SRec* s = D()->ship[k];
    if (!Station(s)) {
      continue;
    }
    TradeSt t{k, s->x, s->y, Hull(*s) == 171, false, tradeOK, 0, false, false};
    const i16 by = uVPAData::UnderTow(k);
    const i16 tug = by > 0 && by <= uVPAData::NUM_SHIPS && D()->ship[by] != nullptr ? by : 0;      // 1.0.49: also if the tug stands
    t.why = tug > 0 ? tradeTowed : PlanetHere(s->x, s->y) != 0 ? tradePlanet : s->warp != 0 ? tradeMoves : s->damage != 0 ? tradeDamaged : tradeOK;
    gts = gts || t.gts;
    all++;
    l.push_back(t);
    if (tug > 0 && tug <= uVPAData::NUM_SHIPS && Mine(D()->ship[tug]) && (D()->ship[tug]->wx != 0 || D()->ship[tug]->wy != 0)) {
      const SRec& g = *D()->ship[tug];
      t.x = (i16)(g.x + g.wx);
      t.y = (i16)(g.y + g.wy);
      t.goal = true;
      t.why = PlanetHere(t.x, t.y) != 0 ? tradePlanet : tradeOK;
      l.push_back(t);
    }
  }
  i16 n = 0;
  for (size_t i = 0; i < l.size(); i++) {
    if (l[i].goal || l[i].why != tradeOK || l[i].net != 0) {
      continue;
    }
    n++;
    Bool g = !gts;
    std::vector<size_t> q{i};
    l[i].net = n;
    for (size_t h = 0; h < q.size(); h++) {
      g = g || l[q[h]].gts;
      for (size_t j = 0; j < l.size(); j++) {
        if (!l[j].goal && l[j].why == tradeOK && l[j].net == 0 && Dist2(l[q[h]].x, l[q[h]].y, l[j].x, l[j].y) <= TradeLink2) {
          l[j].net = n;
          q.push_back(j);
        }
      }
    }
    for (size_t h : q) {
      l[h].linked = g;
      l[h].alone = q.size() == 1 && all > 1;
    }
  }
  return l;
}

i16 TradeNear(i16 planet, const std::vector<TradeSt>& net) {
  i16 best = -1;
  i32 bd = 0;
  for (size_t i = 0; i < net.size() && PlanetOK(planet); i++) {
    if (net[i].net == 0) {
      continue;
    }
    const i32 d = (i32)Dist2(net[i].x, net[i].y, D()->xyplan[planet][1], D()->xyplan[planet][2]);
    if (d <= 10000 && (best < 0 || (net[i].linked && !net[best].linked) || (net[i].linked == net[best].linked && d < bd))) {
      best = (i16)i;
      bd = d;
    }
  }
  return best;
}

static i16 TradeBases(i16 x, i16 y) {
  i16 n = 0;
  for (i16 p = 1; p <= uVPAData::NUM_PLANETS; p++) {
    n += PlanetOK(p) && D()->base[p] != nullptr && D()->base[p]->owner == Me() && Dist2(x, y, D()->xyplan[p][1], D()->xyplan[p][2]) <= 10000 ? 1 : 0;
  }
  return n;
}

i16 TradeStation(i16 ship, i16& tug) {
  tug = 0;
  if (!uVPAData::v.Addon.NU || D() == nullptr || ship < 1 || ship > uVPAData::NUM_SHIPS || !Mine(D()->ship[ship])) {
    return 0;
  }
  const SRec& s = *D()->ship[ship];
  if (Station(&s)) {
    const i16 t = uVPAData::UnderTow(ship);
    tug = t > 0 && t <= uVPAData::NUM_SHIPS && Mine(D()->ship[t]) ? t : 0;
    return ship;
  }
  if (s.mission == 7 && s.tow_ship >= 1 && s.tow_ship <= uVPAData::NUM_SHIPS && Station(D()->ship[s.tow_ship])) {
    tug = ship;
    return s.tow_ship;
  }
  return 0;
}

std::vector<TradeSt> TradeGoals() {
  std::vector<TradeSt> l;
  for (const TradeSt& q : TradeNet()) {
    if (q.goal) {
      l.erase(std::remove_if(l.begin(), l.end(), [&](const TradeSt& o) { return o.ship == q.ship; }), l.end());
    }
    l.push_back(q);
  }
  Bool gts = false;
  for (TradeSt& q : l) {
    q.net = 0;
    q.linked = false;
    q.alone = false;
    gts = gts || q.gts;
  }
  const auto works = [](const TradeSt& q) { return q.goal ? q.why != tradePlanet : q.why == tradeOK; };
  i16 n = 0;
  for (size_t i = 0; i < l.size(); i++) {
    if (l[i].net != 0 || !works(l[i])) {
      continue;
    }
    n++;
    std::vector<size_t> q{i};
    l[i].net = n;
    Bool g = !gts;
    for (size_t h = 0; h < q.size(); h++) {
      g = g || l[q[h]].gts;
      for (size_t j = 0; j < l.size(); j++) {
        if (l[j].net == 0 && works(l[j]) && Dist2(l[q[h]].x, l[q[h]].y, l[j].x, l[j].y) <= TradeLink2) {
          l[j].net = n;
          q.push_back(j);
        }
      }
    }
    for (size_t h : q) {
      l[h].linked = g;
      l[h].alone = q.size() == 1 && l.size() > 1;
    }
  }
  return l;
}

Bool TradeBest(i16 station, i16& bx, i16& by) {
  if (D() == nullptr || !IsStation(station)) {
    return false;
  }
  const SRec& me = *D()->ship[station];
  std::vector<TradeSt> o;
  Bool gts = false, self = Hull(me) == 171;
  for (const TradeSt& q : TradeGoals()) {
    if (q.ship != station && q.net != 0) {
      o.push_back(q);
      gts = gts || q.gts;
    }
  }
  // the nets of the others without this one
  std::vector<int> net(o.size(), -1), size;
  std::vector<char> good;
  for (size_t i = 0; i < o.size(); i++) {
    if (net[i] >= 0) {
      continue;
    }
    std::vector<size_t> q{i};
    net[i] = (int)size.size();
    Bool g = self || !gts;
    for (size_t h = 0; h < q.size(); h++) {
      g = g || o[q[h]].gts;
      for (size_t j = 0; j < o.size(); j++) {
        if (net[j] < 0 && Dist2(o[q[h]].x, o[q[h]].y, o[j].x, o[j].y) <= TradeLink2) {
          net[j] = net[i];
          q.push_back(j);
        }
      }
    }
    size.push_back((int)q.size());
    good.push_back(g);
  }
  struct Base { i32 x, y; Bool has; };
  std::vector<Base> bases;
  std::vector<std::pair<i32, i32>> planets;
  for (i16 p = 1; p <= uVPAData::NUM_PLANETS; p++) {
    if (!PlanetOK(p)) {
      continue;
    }
    const i32 x = D()->xyplan[p][1], y = D()->xyplan[p][2];
    if (Dist2(x, y, me.x, me.y) > 40000) {
      continue;
    }
    planets.push_back({x, y});
    if (D()->base[p] != nullptr && D()->base[p]->owner == Me()) {
      bases.push_back({x, y, std::any_of(o.begin(), o.end(), [&](const TradeSt& q) { return Dist2(q.x, q.y, x, y) <= 10000; })});
    }
  }
  const auto legal = [&](i32 x, i32 y) {
    if (x < 1 || y < 1 || uNuGame::NuRadiationAt(x, y) > 0) {
      return false;
    }
    for (const auto& p : planets) {                        // beside every planet, outside of its warp well
      if (Dist2(x, y, p.first, p.second) <= 9) {
        return false;
      }
    }
    for (i16 k = 1; k <= uNuGame::v.NuStN; k++) {
      const auto& w = uNuGame::v.NuSt[k];
      const i64 r = w.kind == uNuGame::stBlackHole ? w.r2 : w.kind == uNuGame::stStar || (w.kind == uNuGame::stDebris && w.r1 > 1) ? w.r1 : -1;
      if (r >= 0 && Dist2(x, y, w.x, w.y) <= r * r) {
        return false;
      }
    }
    return true;
  };
  constexpr i32 Far = TradeTurns * 9;
  double top = -1e300;
  for (i32 dy = -Far; dy <= Far; dy++) {
    for (i32 dx = -Far; dx <= Far; dx++) {
      if (dx * dx + dy * dy > Far * Far) {
        continue;
      }
      const i32 x = me.x + dx, y = me.y + dy;
      std::vector<char> hit(size.size(), 0);
      Bool link = false;
      double gap = 1e6;
      for (size_t i = 0; i < o.size(); i++) {
        const i32 d = Dist2(x, y, o[i].x, o[i].y);
        if (d <= TradeLink2) {
          hit[net[i]] = 1;
          link = link || good[net[i]];
        } else if (good[net[i]]) {
          gap = std::min(gap, std::sqrt((double)d));
        }
      }
      int n = 0;
      for (size_t k = 0; k < hit.size(); k++) {
        n += hit[k] ? size[k] : 0;
      }
      // first the way to the galactic one with as many others as possible, then bases nobody has yet, then all bases, then a short way
      double w = (link ? 1e7 : -1000 * gap) + n * 1e5 - std::sqrt((double)(dx * dx + dy * dy));
      for (const Base& b : bases) {
        w += Dist2(x, y, b.x, b.y) <= 10000 ? (b.has ? 20 : 1000) : 0;
      }
      if (w > top && legal(x, y)) {
        top = w;
        bx = (i16)x;
        by = (i16)y;
      }
    }
  }
  return top > -1e300;
}

// 1.0.43: what the station does, or what it will do where the tug brings it (at most 18 letters)
static rt::PStr<40> TradeHint(i16 i, u8& color) {
  rt::PStr<40> t;
  t.len = 0;
  i16 tug = 0;
  const i16 st = TradeStation(i, tug);
  if (st == 0) {
    return t;
  }
  color = uptcgraph::Yellow;
  const Bool goal = st != i;
  if (goal && D()->ship[i]->warp > 3) {
    rt::sassign(t, rt::lit("TOW: max. warp 3"));
    color = uptcgraph::LightRed;
    return t;
  }
  if (uNuGame::c.NuShowJ && uVPA2::v.ObjN <= 4) {           // 1.0.49: Shift-J says it below the list of the objects
    return t;
  }
  for (const TradeSt& q : TradeNet()) {
    if (q.ship != st || q.goal != goal) {
      continue;
    }
    const i16 n = TradeBases(q.x, q.y);
    const auto num = [&] { return rt::PStr<20>(rt::cat(rt::sv(uStrF::NStr0(n)), n == 1 ? rt::lit(" base") : rt::lit(" bases"))); };
    if (goal) {
      Bool any = false, gts = false;                       // 1.0.47: with the goals of the others
      for (const TradeSt& o : TradeGoals()) {
        if (o.ship == st) {
          gts = o.linked;
        } else if (o.net != 0 && Dist2(o.x, o.y, q.x, q.y) <= TradeLink2) {
          any = true;
        }
      }
      if (q.why == tradePlanet) {
        rt::sassign(t, rt::lit("Goal: on a planet"));
      } else if (!gts) {
        rt::sassign(t, rt::cat(rt::lit("Goal: "), rt::sv(uStrF::NStr0(n)), any ? rt::lit(", no GTS") : rt::lit(", no link")));
      } else {
        rt::sassign(t, rt::cat(rt::lit("Goal: "), rt::sv(num()), rt::lit(", OK")));
        color = uptcgraph::LightGreen;
      }
    } else if (q.why != tradeOK) {
      rt::sassign(t, q.why == tradePlanet ? rt::lit("OFF: at a planet") : q.why == tradeTowed ? rt::lit("OFF: on tow") : q.why == tradeMoves ? rt::lit("OFF: set warp 0") : rt::lit("OFF: damaged"));
    } else if (!q.linked) {
      rt::sassign(t, rt::cat(rt::sv(num()), rt::lit(", no GTS")));
    } else {
      rt::sassign(t, rt::cat(rt::lit("OK: "), rt::sv(num())));
      color = uptcgraph::LightGreen;
    }
    return t;
  }
  return t;
}

// 1.0.43: also over several stations, not only one that is near both
static Bool Linked(i16 p, i16 q) {
  if (Adv(38)) {
    return true;
  }
  const std::vector<TradeSt> net = TradeNet();
  for (const TradeSt& a : net) {
    if (a.net == 0 || Dist2(a.x, a.y, D()->xyplan[p][1], D()->xyplan[p][2]) > 10000) {
      continue;
    }
    for (const TradeSt& b : net) {
      if (b.net == a.net && Dist2(b.x, b.y, D()->xyplan[q][1], D()->xyplan[q][2]) <= 10000) {
        return true;
      }
    }
  }
  return false;
}

// money sent (order 7) is shared evenly by the bases that receive (order 8); the other planets with today's money
i32 MoneyMove(i16 planet, i32 funds) {
  if (!(Game() || TradeThere()) || !PlanetOK(planet) || D()->base[planet] == nullptr || D()->base[planet]->owner != Me()) {
    return 0;
  }
  const i16 o = D()->base[planet]->order;
  if (o != 7 && o != 8) {
    return 0;
  }
  auto base = [](i16 q, i16 order) {
    return D()->base[q] != nullptr && D()->base[q]->owner == Me() && D()->base[q]->order == order && D()->planet[q] != nullptr;
  };
  if (o == 7) {
    for (i16 q = 1; q <= uVPAData::NUM_PLANETS; q++) {
      if (q != planet && base(q, 8) && Linked(planet, q)) {
        return -funds;
      }
    }
    return 0;
  }
  i32 sum = 0;
  for (i16 q = 1; q <= uVPAData::NUM_PLANETS; q++) {
    if (q == planet || !base(q, 7) || !Linked(q, planet)) {
      continue;
    }
    i32 n = 0;
    for (i16 r = 1; r <= uVPAData::NUM_PLANETS; r++) {
      n += base(r, 8) && Linked(q, r) ? 1 : 0;
    }
    if (n > 0) {
      sum += std::max<i32>(0, D()->planet[q]->funds) / n;
    }
  }
  return sum;
}

Bool EdfOn(i16 planet) {
  if (!Adv(42) || !PlanetOK(planet) || D()->planet[planet] == nullptr) {
    return false;
  }
  const PRec& p = *D()->planet[planet];
  return p.owner == Me() && uVPAData::FCEq(p.fcode, rt::lit("EDF")) && p.defense >= 20 && p.N >= 25 && D()->base[planet] == nullptr;
}

// Call to Hive: 1 % of the clans of each own planet within 100 ly, for each hive that calls
static Bool Calls(const SRec* s) {
  return Mine(s) && s->mission == 30 && Hull(*s) == 115 && s->warp == 0;
}

i32 HiveCall(i16 planet, i32 clans) {
  if (!Adv(86) || !PlanetOK(planet)) {
    return 0;
  }
  i32 gone = 0;
  for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
    if (Calls(D()->ship[k]) && Dist2(D()->ship[k]->x, D()->ship[k]->y, D()->xyplan[planet][1], D()->xyplan[planet][2]) <= 10000) {
      gone += (clans - gone) / 100;
    }
  }
  return gone;
}

i32 HiveGain(i16 ship) {
  if (!Adv(86) || D() == nullptr || !Calls(D()->ship[ship])) {
    return 0;
  }
  i32 sum = 0;
  for (i16 p = 1; p <= uVPAData::NUM_PLANETS; p++) {
    const PRec* q = D()->planet[p];
    if (q != nullptr && q->owner == Me() && q->colonists > 0 && Dist2(D()->ship[ship]->x, D()->ship[ship]->y, D()->xyplan[p][1], D()->xyplan[p][2]) <= 10000) {
      sum += q->colonists / 100;
    }
  }
  return sum;
}

// 1.0.35: "since T12: Ne-400 Mo+55", from the last two reports with minerals (Dark Sense and others).  Ne far down = ships
// have taken fuel, one mineral up and others down = a Merlin, all down = something was built
rt::PStr<60> SenseDelta(i16 planet) {
  static i16 lastP = 0, lastT = 0;
  static const uVPAData::TRec* lastR = nullptr;
  static rt::PStr<60> kept;
  if (lastP == planet && lastT == uVPAData::v.turn && lastR == uVPAData::v.TTurn) {
    return kept;
  }
  lastP = planet;
  lastT = uVPAData::v.turn;
  lastR = uVPAData::v.TTurn;
  kept.len = 0;
  const PRec* p = PlanetOK(planet) ? D()->planet[planet] : nullptr;
  if (p == nullptr || p->owner <= 0 || p->owner == Me() || p->N < 0 || p->T < 0 || p->D < 0 || p->M < 0) {
    return kept;
  }
  i16 n = 0;
  for (uVPAData::TRec* t = uVPAData::v.TTurn->prev; t != nullptr && n < 25; t = t->prev, ++n) {
    if (t->data == nullptr) {
      uVPAData::LoadTurnData(t);
    }
    const PRec* q = t->data == nullptr ? nullptr : t->data->planet[planet];
    if (q == nullptr || q->when >= p->when || q->N < 0 || q->T < 0 || q->D < 0 || q->M < 0) {
      continue;
    }
    if (q->owner != p->owner) {
      return kept;
    }
    rt::PStr<255> s(rt::cat(rt::lit("Since T"), rt::sv(uStrF::NStr0(q->when)), rt::lit(":")));
    const i32 d[5] = {p->N - q->N, p->T - q->T, p->D - q->D, p->M - q->M, p->funds >= 0 && q->funds >= 0 ? p->funds - q->funds : 0};
    static const char* const w[5] = {" N", " T", " D", " M", " $"};
    Bool any = false;
    for (int k = 0; k < 5; k++) {
      if (d[k] != 0) {
        any = true;
        rt::sassign(s, rt::cat(rt::sv(s), rt::SV(w[k], 2), rt::sv(uStrF::NSStr(d[k]))));
      }
    }
    if (any) {
      rt::sassign(kept, rt::sv(rt::copy(rt::sv(s), 1, 60)));
    }
    return kept;
  }
  return kept;
}

Bool HarmonicFight(const SRec& own, const SRec& foe) {
  return Adv(84) && own.owner == Me() && foe.owner != own.owner && own.fcode[1] == foe.fcode[1] && own.fcode[2] == foe.fcode[2] && own.fcode[3] == foe.fcode[3];
}

// ---------------------------------------------------------------- 1.0.35: battle order of planets.nu
// Priority Intercept (cloaked, intercepts its Primary Enemy) comes before all others, the highest number first, codes do not
// matter (help.planets.nu/cloak-intercept).  Then numeric codes, Kill with enemy, Kill, enemy, none; in each group the lowest
// number (help.planets.nu/battle-order).  The Horwasp have their own order: kind of ship, then the most clans (horwasp-details)
void BattleKey(const SRec* p, uVPAData::ShipSortRecord& r) {
  const SRec& s = *p;
  r.Key2 = r.Id;
  static const char* const kind[] = {"Stinger", "Jacker", "Brood", "Soldier", "Hive", "Sentry", "Nest", "Accelerator"};
  if (uVPAData::NuR(s.owner) == 12 && Known(p)) {
    i16 k = 0;
    while (k < 8 && !(rt::pos(rt::SV(kind[k], (i32)std::strlen(kind[k])), rt::sv(uVPAData::v.Hulls[s.hull].name)) > 0 && (k != 6 || rt::pos(rt::lit("Arm"), rt::sv(uVPAData::v.Hulls[s.hull].name)) > 0))) {
      ++k;
    }
    r.Key = 5000 + k;
    r.Key2 = (u16)(60000 - std::max<i32>(0, std::min<i32>(s.colonists, 57000)) + (s.colonists > 0 ? 0 : r.Id));
    r.Icon = uVPAData::mrkRhombe;
    r.Color = uVPAData::COLOR_SHIP_NO_FC;
    return;
  }
  if (s.fuel == -1 || s.mission == -1 || s.enemy == -1 || rt::cmp(rt::sv(s.fcode), rt::lit("\377\377\377")) == 0) {
    r.Key = 9000;
    return;
  }
  if (s.fuel <= 0) {
    r.Key = 8000;
    r.Icon = uVPAData::mrkCross;
    r.Color = uVPAData::COLOR_SHIP_NO_FUEL;
    return;
  }
  if (s.weapons <= 0 && s.bays <= 0 && s.launchers <= 0) {
    r.Key = 7000;
    r.Icon = uVPAData::mrkRhombe;
    r.Color = uVPAData::COLOR_SHIP_PASSIVE;
    return;
  }
  if (Priority(s)) {
    r.Key = (u16)(2100 - r.Id);
    r.Icon = uVPAData::mrkSquare;
    r.Color = uVPAData::COLOR_SHIP_BEFORE_PLANET;
    return;
  }
  const i16 n = uVPAData::ShipBattleOrder(s.fcode, s.mission == 4, uAuxF::Yes, s.enemy != 0, uAuxF::Yes);
  r.Key = (u16)(3000 + n);
  r.Icon = n < 1015 ? uVPAData::mrkCircle : uVPAData::mrkRhombe;
  r.Color = n < 1000 ? uVPAData::COLOR_SHIP_AFTER_PLANET : n < 1015 ? uVPAData::COLOR_SHIP_NO_FC : uVPAData::COLOR_SHIP_NO_FIGHT;
}

// ---------------------------------------------------------------- 1.0.35: gsX, X = number of the player at planets.nu, not the race
i16 GiveTo(const uVPAData::fcstr& fc) {                    // the number in VPA; 0 = no such code, -1 = nobody
  if (!uVPAData::v.Addon.NU || !uVPAData::FCPre(fc, 'g', 's')) {
    return 0;
  }
  const char c = (char)fc[3];
  const i32 n = c >= '1' && c <= '9' ? c - '0' : c >= 'a' && c <= 'z' ? c - 'a' + 10 : c >= 'A' && c <= 'Z' ? c - 'A' + 10 : 0;
  if (n == 0) {
    return 0;
  }
  if (!uNuGame::v.NuHasRel) {
    return n <= 12 && n != Me() ? (i16)n : -1;
  }
  for (i16 r = 1; r <= 12; r++) {
    if (uNuGame::v.NuRel[r].known && uNuGame::v.NuRel[r].pid == n) {
      return r;
    }
  }
  return -1;
}

rt::PStr<40> GiveName(const uVPAData::fcstr& fc) {
  rt::PStr<40> t;
  t.len = 0;
  const i16 r = GiveTo(fc);
  if (r == 0) {
    return t;
  }
  if (Set(rt::lit("fcodesnogsx"))) {
    rt::sassign(t, rt::lit("off here"));
  } else if (r < 0) {
    rt::sassign(t, rt::lit("nobody"));
  } else if (!rt::empty(uNuGame::v.NuPlName[r])) {
    rt::sassign(t, rt::sv(uNuGame::v.NuPlName[r]));
  } else {
    rt::sassign(t, rt::sv(uVPAData::v.RaceName[r]));
  }
  return t;
}

// 0 = nothing to say, 1 = a clan is beamed over or nothing else to do, 2 = a ship of him is here, does it have a clan?, 3 = none in sight
static i16 GiveState(const SRec& s, i16 ship) {
  const i16 r = GiveTo(s.fcode);
  if (r <= 0) {
    return 0;
  }
  Bool here = false;
  for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
    const SRec* o = D()->ship[k];
    if (Known(o) && o->owner == r && o->when == Now() && o->x == s.x && o->y == s.y) {
      here = true;
      for (i16 q = 1; q <= uVPAData::NUM_SHIPS; q++) {     // any own ship may send the clan
        const SRec* m = D()->ship[q];
        if (Mine(m) && m->TSh == k && m->TC > 0 && m->x == s.x && m->y == s.y) {
          return 1;
        }
      }
    }
  }
  (void)ship;
  return here ? 2 : 3;
}

// ---------------------------------------------------------------- 1.0.35: room for a clone
// 0 = yes, 1 = the own limit (planet limited ships) is reached, 2 = the limit of the whole game.  planets.nu checks the
// second one for clones in games with planet limited ships, too (seen by players, not in the help)
i16 CloneFull() {
  if (!uVPAData::v.Addon.NU || D() == nullptr) {
    return 0;
  }
  auto num = [](rt::SV k) { return uNuGame::NuSetInt(rt::AStr(k)); };
  if (num(rt::lit("shiplimittype")) != 0) {
    i32 ns = 0, np = 0;
    for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
      ns += Mine(D()->ship[k]) ? 1 : 0;
    }
    for (i16 k = 1; k <= uVPAData::NUM_PLANETS; k++) {
      const PRec* q = D()->planet[k];
      np += q != nullptr && q->owner == Me() && q->when == Now() ? 1 : 0;
    }
    if (ns >= std::max(np * num(rt::lit("plsshipsperplanet")) + num(rt::lit("plsextraships")), num(rt::lit("plsminships")))) {
      return 1;
    }
  }
  const i32 lim = num(rt::lit("shiplimit"));
  if (lim <= 0 || !uNuGame::v.NuHasScore) {
    return 0;
  }
  i32 all = 0;
  for (i16 r = 1; r <= 12; r++) {
    all += uNuGame::v.NuScore[r][3] + uNuGame::v.NuScore[r][4];
  }
  return all >= lim ? 2 : 0;
}

// ---------------------------------------------------------------- Common Mistakes
static void Add(std::vector<Warn>& l, rt::SV t, i16 n, u8 color, i16 id) {
  Warn w;
  rt::sassign(w.text, rt::cat(t, rt::sv(uStrF::NStr(n))));
  w.color = color;
  w.id = id;
  l.push_back(w);
}

void PlanetWarn(i16 i, std::vector<Warn>& l) {
  if (PlanetOK(i) && D()->planet[i] != nullptr) {          // 1.0.45, every host: taxed at riot
    const PRec& r = *D()->planet[i];
    if (r.owner == Me() && ((r.Ctax > 0 && r.colonists > 0 && r.Cstat < 40) || (r.Ntax > 0 && r.natives > 0 && r.Nrace > 0 && r.Nstat >= -300 && r.Nstat < 40))) {
      Add(l, rt::lit("P-RiotTax:"), i, uptcgraph::Red, i);
    }
  }
  if (!uVPAData::v.Addon.NU || !PlanetOK(i) || D()->planet[i] == nullptr) {
    return;
  }
  const PRec& p = *D()->planet[i];
  i16 ship = 0;
  switch (RefitRisk(i, ship)) {
  case 1: Add(l, rt::lit("B-Refit? :"), i, uptcgraph::Yellow, i); Add(l, rt::lit("  for S  :"), ship, uptcgraph::Yellow, 1000 + ship); break;
  case 2: Add(l, rt::lit("B-KeepPrt:"), i, uptcgraph::Red, i); Add(l, rt::lit("  for S  :"), ship, uptcgraph::Red, 1000 + ship); break;
  case 3: Add(l, rt::lit("B-NoSet  :"), i, uptcgraph::Red, i); Add(l, rt::lit("  for S  :"), ship, uptcgraph::Red, 1000 + ship); break;
  }
  if (uVPAData::FCPre(p.fcode, 'm', 'f')) {                // the highest planet number wins
    for (i16 k = uVPAData::NUM_PLANETS; k > i; k--) {
      const PRec* q = D()->planet[k];
      if (q != nullptr && q->owner == p.owner && q->when == p.when && uVPAData::FCPre(q->fcode, 'm', 'f')) {
        Add(l, rt::lit("P-mf off :"), i, uptcgraph::Yellow, i);
        Add(l, rt::lit("  valid P:"), k, uptcgraph::Yellow, k);
        break;
      }
    }
  }
  i16 home, enemy;
  i32 riots;
  if (HomeLoss(home, enemy, riots) > 0 && home == i && enemy > 0 && riots > 0) {
    Add(l, rt::lit("P-HWorld :"), i, uptcgraph::Red, i);
    Add(l, rt::lit("  enemy S:"), enemy, uptcgraph::Red, 1000 + enemy);
    Add(l, rt::lit("  riots  :"), (i16)riots, uptcgraph::Red, i);
  }
  if (Adv(42) && uVPAData::FCEq(p.fcode, rt::lit("EDF")) && !EdfOn(i)) {
    Add(l, rt::lit("P-No EDF :"), i, uptcgraph::Red, i);
  }
  if (const i32 f = FearAt(i); f > 0) {
    Add(l, rt::lit("P-Fear   :"), i, uptcgraph::Yellow, i);
  }
}

// PP for a recycled ship: 1; Enhanced Recycle: 75 % of mass / 50, rounded up twice.
// S104 (1.0.35): the help page (adv-enhanced-recycle) takes 75 % of the price of a priority build, with its + 1.  Two players
// have measured less in games of January 2026, a Nova gives 10 and not 11: so we count as they do.  If a turn shows
// something else: the old formula was ((1 + ceil(mass / 50)) * 3 + 3) / 4.  Cheaper hulls (Thor, D3) are not known to be different
Bool HullPoints(i16 hull, i16& kill, i16& build) {
  if (hull < 1 || hull > uVPAData::NUM_HULLS || uVPAData::v.Hulls[hull].mass <= 0 || uVPAData::c.PHOST) {
    return false;                                          // PHost counts by its own configuration
  }
  const i32 mass = uVPAData::v.Hulls[hull].mass;
  i32 per = 100, base = 0;
  if (uVPAData::v.Addon.NU) {
    if (uNuGame::NuSetInt(rt::AStr(rt::lit("shiplimittype"))) != 0) {
      return false;                                        // Planets Limit Ships: every player has a limit of his own, no points
    }
    per = std::max<i32>(1, uNuGame::NuSetInt(rt::AStr(rt::lit("destructionmassperpp"))));
    per = per == 1 ? 100 : per;
    base = uNuGame::NuSetOn(rt::AStr(rt::lit("productionqueue"))) ? uNuGame::NuSetInt(rt::AStr(rt::lit("productionbasecost"))) : 0;
  }
  kill = (i16)((mass + per - 1) / per);
  build = (i16)(base + (std::min<i32>(mass, 1000) + 49) / 50);
  return true;
}

i16 RecyclePP(const SRec& s) {
  if (!Adv(74) || s.hull < 1 || s.hull > uVPAData::NUM_HULLS) {
    return 0;
  }
  const i32 cost = (std::min<i32>(uVPAData::v.Hulls[s.hull].mass, 1000) + 49) / 50;
  return (i16)((cost * 3 + 3) / 4);
}

// 1.0.35: one line for the ship and its entry in Common Mistakes: the worst first.  off: bit 0 own or allied planet, 1 NUK, 2 cloak
u8 HintOff = 0;
rt::PStr<40> ShipHint(i16 i, u8& color) {
  rt::PStr<40> t;
  t.len = 0;
  if (D() == nullptr || uVPAData::v.turn != uVPAData::c.today || !Mine(D()->ship[i])) {
    return t;
  }
  const SRec& s = *D()->ship[i];
  const i16 race = uVPAData::c.Race[Me()], ext = uVPAData::c.ExtMissionsStartAt;
  auto end = [&](i16& x, i16& y) {                         // where it is after its move
    SRec h = s;
    if (h.warp > 0 && (h.wx != 0 || h.wy != 0) && uVPAData::UnderTow(i) == 0) {
      const i16 q = h.mission == 7 ? h.tow_ship : 0;
      SRec w;
      if (q >= 1 && q <= uVPAData::NUM_SHIPS && D()->ship[q] != nullptr) {
        w = *D()->ship[q];
      }
      uVPAData::CalcMove(h, q >= 1 && q <= uVPAData::NUM_SHIPS && D()->ship[q] != nullptr && w.mass > 0 ? &w : nullptr, uAuxF::No);
    }
    x = h.x;
    y = h.y;
  };
  // Pillage / Plunder (Fury) and Ground Attack (Rebels) spare nobody: no alliance helps
  const Bool special = s.mission == 9 || s.mission == ext + 11;
  i16 x, y;
  if (!(HintOff & 1) && special && s.fuel > 0 && ((race == 4 && s.weapons > 0) || race == 10)) {
    end(x, y);
    const i16 p = PlanetHere(x, y);
    const PRec* q = p > 0 ? D()->planet[p] : nullptr;
    if (q != nullptr && q->owner > 0 && (q->owner == Me() || uVPAData::IsAllied(4, q->owner, Me()) || (uVPAData::v.Addon.NU && q->owner <= 12 && uNuGame::v.NuRel[q->owner].known && uNuGame::v.NuRel[q->owner].lto >= 3))) {
      const Bool own = q->owner == Me();
      rt::sassign(t, rt::cat(own ? rt::lit("OWN planet ") : rt::lit("ALLY planet "), rt::sv(uStrF::NStr0(p)), race == 4 ? rt::lit(" is pillaged") : rt::lit(" is attacked")));
      color = own ? uptcgraph::Yellow : uptcgraph::LightRed;
      return t;
    }
  }
  // Rob inside of a protofield: the robber is lost (help.planets.nu/mis-rob-ship).  It counts before the move
  if (uVPAData::v.Addon.NU && race == 5 && special) {
    for (i16 k = 1; k <= uVPAData::NUM_MINES; k++) {
      const uVPAData::MRec* m = D()->mines[k];
      if (m != nullptr && m->units > 0 && m->when >= uVPAData::c.today && uVPAData::NuR(m->owner) == 12 && Dist2(s.x, s.y, m->x, m->y) <= m->units) {
        rt::sassign(t, rt::lit("PROTOFIELD: no Rob!"));
        color = uptcgraph::LightRed;
        return t;
      }
    }
  }
  // a foreign ship without fuel towed to an own planet with NUK: it is shot, not taken
  if (!(HintOff & 2) && s.mission == 7 && s.tow_ship >= 1 && s.tow_ship <= uVPAData::NUM_SHIPS && Known(D()->ship[s.tow_ship]) && D()->ship[s.tow_ship]->owner != Me() && D()->ship[s.tow_ship]->fuel == 0) {
    end(x, y);
    const i16 p = PlanetHere(x, y);
    const PRec* q = p > 0 ? D()->planet[p] : nullptr;
    if (q != nullptr && q->owner == Me() && q->defense > 0 && uVPAData::FCEq(q->fcode, rt::lit("NUK"))) {
      rt::sassign(t, rt::cat(rt::lit("NUK on planet "), rt::sv(uStrF::NStr0(p)), rt::lit(" kills it")));
      color = uptcgraph::LightRed;
      return t;
    }
  }
  if (const i16 g = GiveState(s, i); g >= 2) {
    rt::sassign(t, g == 2 ? rt::lit("gs: beam 1 clan to him") : rt::lit("gs: he has no ship here"));
    color = uptcgraph::Yellow;
    return t;
  }
  // 1.0.42, every host: a game without warp wells: a ship that aims beside a planet is not pulled in.  Warp 1 is meant so
  if (uVPAData::v.Addon.NU && Station(&s)) {              // 1.0.43: it has no engines: only what the net says
    return TradeHint(i, color);
  }
  if (!uVPAData::c.Gravity && s.warp > 1 && (s.wx != 0 || s.wy != 0) && s.mission != 8 && s.mission != 21 && uVPAData::UnderTow(i) == 0) {
    x = s.x + s.wx;
    y = s.y + s.wy;
    if (PlanetHere(x, y) == 0) {
      i32 best = 0;
      i16 near = 0;
      for (i16 k = 1; k <= uVPAData::NUM_PLANETS; k++) {
        const i32 d = D()->xyplan[k][1] > 0 ? (i32)Dist2(x, y, D()->xyplan[k][1], D()->xyplan[k][2]) : 0;
        if (d > 0 && (near == 0 || d < best) && uVPAData::InGravityWell(k, x, y)) {
          near = k;
          best = d;
        }
      }
      if (near > 0) {
        rt::sassign(t, rt::cat(rt::lit("NO WELL: P"), rt::sv(uStrF::NStr0(near)), rt::lit(", "), rt::sv(uStrF::NStr0((i16)std::lround(std::sqrt((double)best)))), rt::lit("ly")));
        color = uptcgraph::LightRed;
        return t;
      }
    }
  }
  if (uVPAData::v.Addon.NU && !(HintOff & 4) && s.enemy != 0 && s.fuel > 0 && s.mission != 21 && uVPAData::ShipIsCloaking(s.owner, s.mission) && (s.weapons > 0 || s.bays > 0 || s.launchers > 0)) {
    rt::sassign(t, rt::lit("CLOAK + enemy: fights"));
    color = uptcgraph::Yellow;
  }
  if (t.len == 0 && uVPAData::v.Addon.NU) {
    t = TradeHint(i, color);
  }
  return t;
}

void ShipWarn(i16 i, std::vector<Warn>& l) {
  if (const i16 w = RefitWarp(i); w > 0) {                 // 1.0.24: every host
    Add(l, rt::lit("S-RefitWp:"), i, uptcgraph::Yellow, 1000 + i);
    Add(l, rt::lit("  use warp:"), w, uptcgraph::Yellow, 1000 + i);
  }
  if (D() != nullptr && Mine(D()->ship[i])) {              // 1.0.32: every host
    if (const Ground g = DropResult(i, false); g.what == dropLost || g.what == dropTie) {
      const Bool may = DropResult(i, true).what == dropTaken;
      Add(l, may ? rt::lit("S-Ground?:") : rt::lit("S-NoTake :"), i, may ? uptcgraph::Yellow : uptcgraph::Red, 1000 + i);
      Add(l, rt::lit("  need   :"), (i16)std::min<i32>(g.need, 30000), may ? uptcgraph::Yellow : uptcgraph::Red, 1000 + i);
    }
  }
  u8 wc = 0;
  if (const rt::PStr<40> t = ShipHint(i, wc); t.len > 0) {  // 1.0.35
    static const struct { rt::SV head, line; } T[] = {
        {rt::lit("OWN"), rt::lit("S-OwnHit :")}, {rt::lit("ALLY"), rt::lit("S-AllyHit:")}, {rt::lit("NUK"), rt::lit("S-NukTow :")},
        {rt::lit("PROTO"), rt::lit("S-RobProt:")}, {rt::lit("gs"), rt::lit("S-Give 1C:")}, {rt::lit("CLOAK"), rt::lit("S-CloakPE:")}, {rt::lit("NO WELL"), rt::lit("S-NoWell :")}};
    for (const auto& q : T) {
      if (rt::pos(q.head, rt::sv(t)) == 1) {
        Add(l, q.line, i, wc, 1000 + i);
      }
    }
  }
  if (!uVPAData::v.Addon.NU || D() == nullptr || !Mine(D()->ship[i])) {
    return;
  }
  const SRec& s = *D()->ship[i];
  StormHit hit;
  if ((StormOn(i, 1, hit) || StormOn(i, 2, hit)) && hit.damage > 0) {      // 1.0.32
    Add(l, hit.damage >= 100 ? rt::lit("S-IonLost:") : rt::lit("S-IonDmg :"), i, uptcgraph::Red, 1000 + i);
    Add(l, rt::lit("  damage :"), (i16)hit.damage, uptcgraph::Red, 1000 + i);
    if (hit.crew > 0) {
      Add(l, rt::lit("  crew  -:"), (i16)hit.crew, uptcgraph::Red, 1000 + i);
    }
  }
  const i16 id = 1000 + i;
  if (InterceptBlocked(i)) {
    Add(l, s.mission == 21 ? rt::lit("S-IcptOff:") : rt::lit("S-NoPrior:"), i, uptcgraph::Red, id);
  }
  if (uVPAData::c.Race[Me()] == 1 && uVPAData::c.SuperRefit && (s.mission == 9 || s.mission == uVPAData::c.ExtMissionsStartAt + 11)) {
    const i16 p = PlanetHere(s.x + (s.warp > 0 ? s.wx : 0), s.y + (s.warp > 0 ? s.wy : 0));
    if (p > 0 && D()->base[p] != nullptr && D()->base[p]->owner != s.owner) {
      Add(l, rt::lit("S-RefitNo:"), i, uptcgraph::Red, id);
    }
  }
  if (s.mission == 2 && s.weapons > 0) {                   // sweeping: every enemy field in reach has its centre in a storm
    i16 reach = 0, storm = 0;
    const Bool ftr = s.bays > 0 && s.TFnum > 0 && uVPAData::c.FighterSweepRate[s.owner] > 0;
    for (i16 k = 1; k <= uVPAData::NUM_MINES; k++) {
      const uVPAData::MRec* m = D()->mines[k];
      if (m == nullptr || m->units <= 0 || m->when < uVPAData::c.today || uVPAData::IsAllied(2, m->owner, s.owner)) {
        continue;
      }
      if (BeamsReach(s.x, s.y, *m, m->units, s.owner)) {
        ++reach;
        storm += FieldInStorm(*m) && (!ftr || (m->web & 1)) ? 1 : 0;
      }
    }
    if (reach > 0 && storm > 0) {
      Add(l, rt::lit("S-SwpStrm:"), i, storm == reach ? uptcgraph::Red : uptcgraph::Yellow, id);
    }
  }
  if (!Game()) {
    return;
  }
  const Bool moves = s.warp > 0 && (s.wx != 0 || s.wy != 0);
  if (Can(s, rt::lit("Web Cloak")) && InOwnWeb(s.owner, s.x, s.y)) {
    SRec h = s;
    if (moves) {
      uVPAData::CalcMove(h, nullptr, uAuxF::No);
    }
    if (!InOwnWeb(s.owner, h.x, h.y)) {
      Add(l, rt::lit("S-WebOut :"), i, uptcgraph::Red, id);  // is seen at the end of its move
    }
  }
  if (Can(s, rt::lit("Blink Cloak")) && s.mission == 10 && uVPAData::v.TTurn->prev != nullptr) {
    uVPAData::TRec* t = uVPAData::v.TTurn->prev;
    if (t->data == nullptr) {
      uVPAData::LoadTurnData(t);
    }
    const SRec* o = t->data == nullptr ? nullptr : t->data->ship[i];
    if (o != nullptr && o->owner == s.owner && o->hull == s.hull && o->mission == 10) {
      Add(l, rt::lit("S-Blink  :"), i, uptcgraph::Red, id);  // the device recharges for one turn
    }
  }
  if (Adv(87) && s.mission == 31) {
    i16 n = 0;
    Bool fit = !moves && s.damage == 0;
    for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
      const SRec* o = D()->ship[k];
      if (k != i && Mine(o) && o->mission == 31 && o->x == s.x && o->y == s.y) {
        ++n;
        fit = fit && o->warp * (std::abs(o->wx) + std::abs(o->wy)) == 0 && o->damage == 0 && o->El == s.El && (o->weapons == 0 || s.weapons == 0 || o->Wl == s.Wl) && (o->launchers == 0 || s.launchers == 0 || o->Tl == s.Tl);
      }
    }
    Add(l, n == 1 && fit ? rt::lit("S-StackOK:") : rt::lit("S-NoStack:"), i, n == 1 && fit ? uptcgraph::Green : uptcgraph::Red, id);
  }
  // 1.0.30: Rob Fighters, Red Wind: what is robbed needs free cargo room, or it is lost
  if (s.mission == 9 && uVPAData::c.Race[Me()] == 5 && s.bays > 0 && (Adv(69) || (Adv(89) && (Hull(s) == 47 || Hull(s) == 214)))) {
    const i32 room = uVPAData::v.Hulls[s.hull].cargo - s.T - s.D - s.M - s.Sup - s.colonists - s.TFnum;
    if (room <= 0) {
      Add(l, rt::lit("S-RobFull:"), i, uptcgraph::Yellow, id);
    }
  }
  if (Adv(86) && s.mission == 30) {
    if (s.warp > 0 || uVPAData::UnderTow(i) > 0) {
      Add(l, rt::lit("S-NoCall :"), i, uptcgraph::Red, id);
    }
  }
  if (Adv(75) && s.mission == 6 && Hull(s) == 42 && !moves) {
    const i16 p = PlanetHere(s.x, s.y);
    if (p > 0 && D()->planet[p] != nullptr) {
      Add(l, D()->planet[p]->climate == 50 ? rt::lit("S-Pleasur:") : rt::lit("S-Not 50 :"), i, D()->planet[p]->climate == 50 ? uptcgraph::Green : uptcgraph::Yellow, id);
    }
  }
}

void init_() {
}
void fini_() {
}
void reset_() {
}
}}
