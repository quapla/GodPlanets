// Part of GodPlanets. (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#pragma once
#include "rt.h"
#include <string>
#include <vector>
#include "VPAData.h"
namespace GodPlanet {
// 1.0.36: the analysis of a turn (a file *.md in the folder of the game with a block [VPA64KI]).  It proposes orders for the
// page of Alt-S and brings hints: a marker with a short text and a note at the ship or planet.
namespace uAiHints {
struct Order {
  std::string key, val, old;
};
struct Item {
  u8 kind = 0;                       // 1 ship, 2 planet
  i16 id = 0;
  Bool task = false;                 // task (marker of its own), else information
  std::string mark, note, why;
  std::vector<Order> orders;
};
struct Row {
  u8 kind;
  i16 id;
  Bool ok;                           // can be taken over
  std::string txt;
};
extern std::string File;             // the file read, empty = none for this turn
std::string ReadAll(const std::string& path);    // a whole file, empty = not there
Bool Load();                         // reads the newest file for this turn and player
void Place();                        // sets markers and notes, once per file; those of the AI from before go, own ones stay
std::vector<Row> Propose(uVPAData::TurnData* s, uVPAData::TurnData* e);    // e = copy of s, gets the proposed orders
Bool Marked(const uVPAData::MapMark& m);                                   // a marker of the AI
std::string MissionText(i16 m, i16 ship);                                   // its name in VPA
constexpr u8 MarkFlag = 64;          // in yalg of its markers
}}
