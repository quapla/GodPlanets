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
i32 BuildClans(uVPAData::SRec& s);
double FieldR2(i32 units, i16 web);                       // radius squared
// do the beams of a ship of race o at x,y reach field m with u units?  Every host: the whole radius counts.
// planets.nu: less than 5 ly from the edge, webs less than 1 ly (help.planets.nu/minefields-examples);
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
void init_();
void fini_();
void reset_();
}}
