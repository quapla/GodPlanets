// Part of GodPlanets. Rules of planets.nu that need more than one switch: Campaign advantages, chunnel fields,
// refit parts, intercept interference, storms over mine fields. Nothing here is for THost or PHost.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#pragma once
#include <vector>
#include "rt.h"
#include "VPAData.h"
namespace GodPlanet {
namespace uNuRules {
struct Warn {
  rt::PStr<20> text;
  u8 color;
  i16 id;          // of the planet or ship to go to
};
Bool Game();                                              // planets.nu and a Campaign game
Bool Adv(i16 n);                                          // Campaign game and the own advantage n is active
i32 Hull(const uVPAData::SRec& s);                        // number of the hull at planets.nu
Bool Can(const uVPAData::SRec& s, rt::SV ability);        // ability of the hull by its name
i16 MaxHiss();
Bool HissCounts(const uVPAData::SRec& s);
Bool Spied(i16 planet, i16 turn);                         // own super spy there in that turn or the one before
Bool FieldInStorm(const uVPAData::MRec& m);
// a storm over the centre of the field stops the sweeping.  planets.nu, THost: of the beams; PHost: with IonStormsHideMines
// and a storm larger than the field, for beams and fighters
Bool SweepShut(const uVPAData::MRec& m, Bool fighters);
Bool ChunnelStable(const uVPAData::SRec& s, i16 x, i16 y);
Bool HiveStays(const uVPAData::SRec& s);
Bool IonSafe(i16 ship);
// 1.0.32, planets.nu: what a storm of 150 MeV or more does to an own ship that is not cloaked (Stefan Reuther, ion.html).
// when: 1 = next turn where it is, 2 = the turn after at its waypoint
struct StormHit {
  i32 volt = 0, shield = 0, damage = 0, crew = 0;          // damage in %, crew = men lost
};
i32 MineHit(i16 hull, Bool web);
Bool StormOn(i16 ship, i16 when, StormHit& h);             // false: no such storm, or it does not matter to the ship
rt::PStr<40> StormText(i16 ship, i16 when);
// 1.0.25, every host: does a storm drag the ship at x,y before it moves next turn?
Bool DragOf(i16 ship, i16 x, i16 y, uVPAData::TIonDrag& d);
// a growing storm just below 150 MeV: it gains 0 to 10 MeV a turn, in steps of 2 (204 turns of planets.nu storms).
// A game showed that it does not drag as long as it stays below: never counted, only said.  volt = its voltage now
Bool MayDrag(i16 ship, i16 x, i16 y, i16& volt);
// planets.nu and THost: the drag comes before the sweeping, so ships sweep from there; PHost: sweeping first
void SweepFrom(i16 ship, i16& x, i16& y);
// is the waypoint of the ship aimed against the drag (Alt-I, or a point of Alt-E)?  Only while the waypoint is the one set then
Bool IonAimed(i16 ship, uVPAData::TIonDrag& d);
void IonAimSet(i16 ship, Bool on);
// 0 = the ship gets to its target this turn, 1 = no warp, 2 = no fuel, 3 = too far; turns = how many
i16 IonAimTrouble(i16 ship, i16& turns);
Bool InterceptBlocked(i16 ship);
i16 RefitEngine(i16 ship);                                // every host: the engine after the Super Refit of this turn
i16 RefitWarp(i16 ship);                                  // every host: 0, or the warp to use: Super Refit (before the move) with a warp that costs turns
i16 RefitRisk(i16 planet, i16& ship);                     // 0 none, 1 better parts in store, 2 parts get lost, 3 incomplete set
i32 HomeLoss(i16& home, i16& enemy, i32& riots);
i32 FreeFighters(i16 owner);
i32 FearAt(i16 planet);
i16 ColTemp(i16 owner, i16 climate);                      // temperature the colonists grow by
i16 GroundKill(i16 race);
i16 GroundDef(i16 race);
// 1.0.32: clans that ship s drops on planet p, every host: a free planet is taken, an own one gets them, else ground combat
// (help.planets.nu/ground-attack; survivors and ties after donovansvgap.com, cargodrop.htm)
enum Drop : u8 { dropNone, dropOwn, dropFree, dropTaken, dropTie, dropLost, dropUnknown };
struct Ground {
  Drop what = dropNone;
  i32 clans = 0;                                           // on the planet afterwards
  i32 need = 0;                                            // clans that would have been enough
};
i16 MostDefense(i32 clans);
Ground DropClans(uVPAData::PRec& p, uVPAData::BRec* b, uVPAData::SRec& s);
// what the drop of ship comes to, after those of the ships with lower numbers.  low: with the least defense that is possible
Ground DropResult(i16 ship, Bool low);
rt::PStr<40> DropText(i16 ship, u8& color);
i32 BuildClans(uVPAData::SRec& s);
double FieldR2(i32 units, i16 web);                       // radius squared
// do the beams of a ship of race o at x,y reach field m with u units?  Every host: the whole radius counts.
// planets.nu: less than 6 ly from the edge, webs less than 1 ly (help.planets.nu/minefields-examples);
// THost and PHost: up to the range of the game's configuration (defaults 5/0 and 10/5)
Bool BeamsReach(i16 x, i16 y, const uVPAData::MRec& m, i32 u, i16 o);
double MineDensity(i32 units, Bool web);                  // 1 = normal, more in dense fields (only the Robots have them)
i16 SunHeat(i16 planet);                                  // degrees by Sunburst ships
i32 MoneyMove(i16 planet, i32 funds);                     // change of the money by Send/Receive money orders
i16 DefBeams(i16 planet);
Bool EdfOn(i16 planet);
void BaseLayStore(i16 planet, uVPAData::BRec& b);         // the torpedoes left in the base
void BaseLay(rt::Arr<uVPAData::MRec*,1,2047>& f, Bool take);         // starbase orders Lay Mines, Lay Web Mines
void BaseSweep(rt::Arr<uVPAData::MRec*,1,2047>& f);       // Sweep Mines
i32 HiveCall(i16 planet, i32 clans);
i32 HiveGain(i16 ship);
Bool InOwnField(i16 owner, i16 x1, i16 y1, i16 x2, i16 y2);
Bool InOwnWeb(i16 owner, i16 x, i16 y);
Bool HarmonicFight(const uVPAData::SRec& own, const uVPAData::SRec& foe);
void PlanetWarn(i16 planet, std::vector<Warn>& l);
i16 RecyclePP(const uVPAData::SRec& s);
void ShipWarn(i16 ship, std::vector<Warn>& l);
// 1.0.35
Bool GroupMoved(i16 ship, i16& x, i16& y);
void BattleKey(const uVPAData::SRec* s, uVPAData::ShipSortRecord& r);
i16 GiveTo(const uVPAData::fcstr& fc);
rt::PStr<40> GiveName(const uVPAData::fcstr& fc);
i16 CloneFull();
extern u8 HintOff;
double CloakOdds();                                       // percent for each ly in normal mines, cloaked
rt::PStr<60> SenseDelta(i16 planet);                      // a foreign planet: what has changed since the report before
rt::PStr<40> ShipHint(i16 ship, u8& color);
// 1.0.43: the net of the own trade stations: a starbase needs one within 100 ly, stations reach each other within 200 ly
enum : u8 { tradeOK = 0, tradePlanet, tradeMoves, tradeDamaged, tradeTowed };
struct TradeSt {
  i16 ship, x, y;
  Bool gts, goal;                                          // goal: where a tug brings it, not there yet
  u8 why;                                                  // why it does not work
  i16 net;                                                 // stations that reach each other have the same number, 0 = none
  Bool linked;                                             // its net has a Galactic Trade Station (or there is none at all)
  Bool alone;                                              // there are others, but it reaches none of them
};
constexpr i32 TradeLink2 = 39960;                          // 1.0.50: 199.9 ly: the circles of 100 ly overlap a little
std::vector<TradeSt> TradeNet();
Bool TradeThere();
Bool IsStation(i16 ship);                                 // an own trade station: no ship really, it has no engines
// 1.0.49: priority points: what the destroyer of this hull gets, what a priority build of it costs; false = not in this game
Bool HullPoints(i16 hull, i16& kill, i16& build);
i16 TradeStation(i16 ship, i16& tug);                      // the station of a ship: itself or the one it tows; 0 = none
constexpr i16 TradeTurns = 8;                              // no tow longer than this: another station is cheaper
// 1.0.50: R: the best place for this one station; the others stay where they are or where their tugs go
Bool TradeBest(i16 station, i16& x, i16& y);
// what will be: the stations that work now and the goals of the tugs; net 0 = does not work there
std::vector<TradeSt> TradeGoals();
i16 TradeNear(i16 planet, const std::vector<TradeSt>& net);     // the best station for a planet: its place in net, -1 = none
void init_();
void fini_();
void reset_();
}}
