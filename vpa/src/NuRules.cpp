// Part of GodPlanets. Rules of planets.nu that need more than one switch, see NuRules.h.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include <cmath>
#include <algorithm>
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
    return d <= 0.0 || d < (web ? 1.0 : (double)uVPAData::c.SweepRange);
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
i32 FearAt(i16 planet) {
  if (!Game() || !PlanetOK(planet) || D()->planet[planet] == nullptr) {
    return 0;
  }
  const i16 o = D()->planet[planet]->owner;
  if (o < 1 || uVPAData::NuR(o) == 12) {
    return 0;
  }
  i32 worst = 0;
  for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
    const SRec* s = D()->ship[k];
    if (!Known(s) || s->when != Now() || s->owner == o || !Can(*s, rt::lit("Fear"))) {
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

static Bool StationNear(i16 p, i16 q) {
  for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
    const SRec* s = D()->ship[k];
    if (!Mine(s) || s->warp != 0 || s->damage != 0) {
      continue;
    }
    const i32 h = Hull(*s);
    if (h >= 171 && h <= 173 && Dist2(s->x, s->y, D()->xyplan[p][1], D()->xyplan[p][2]) <= 10000 && Dist2(s->x, s->y, D()->xyplan[q][1], D()->xyplan[q][2]) <= 10000 && PlanetHere(s->x, s->y) == 0) {
      return true;
    }
  }
  return false;
}

static Bool Linked(i16 p, i16 q) {
  return Adv(38) || StationNear(p, q);
}

// money sent (order 7) is shared evenly by the bases that receive (order 8); the other planets with today's money
i32 MoneyMove(i16 planet, i32 funds) {
  if (!Game() || !PlanetOK(planet) || D()->base[planet] == nullptr || D()->base[planet]->owner != Me()) {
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

Bool HarmonicFight(const SRec& own, const SRec& foe) {
  return Adv(84) && own.owner == Me() && foe.owner != own.owner && own.fcode[1] == foe.fcode[1] && own.fcode[2] == foe.fcode[2] && own.fcode[3] == foe.fcode[3];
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

// PP for a recycled ship: 1; Enhanced Recycle: 75 % (rounded up) of what the ship costs as a priority build
i16 RecyclePP(const SRec& s) {
  if (!Adv(74) || s.hull < 1 || s.hull > uVPAData::NUM_HULLS) {
    return 0;
  }
  const i32 cost = 1 + (std::min<i32>(uVPAData::v.Hulls[s.hull].mass, 1000) + 49) / 50;
  return (i16)((cost * 3 + 3) / 4);
}

void ShipWarn(i16 i, std::vector<Warn>& l) {
  if (const i16 w = RefitWarp(i); w > 0) {                 // 1.0.24: every host
    Add(l, rt::lit("S-RefitWp:"), i, uptcgraph::Yellow, 1000 + i);
    Add(l, rt::lit("  use warp:"), w, uptcgraph::Yellow, 1000 + i);
  }
  if (!uVPAData::v.Addon.NU || D() == nullptr || !Mine(D()->ship[i])) {
    return;
  }
  const SRec& s = *D()->ship[i];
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
