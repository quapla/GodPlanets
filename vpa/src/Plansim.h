// Part of GodPlanets. First version translated from vpa64/src/vpa/plansim.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// *******************************************************************
// * PLANSIM - Simulation of planet economy (F6)
// *
// * $Id: plansim.pas,v 1.20 2016/06/25 05:20:07 sfplanets Exp $
// *
// *
// *******************************************************************
#pragma once
#include "rt.h"
#include "TPCompat.h"
#include "VPAData.h"
#include "VPA4.h"
#include "VPA2.h"
namespace GodPlanet {
namespace uPlansim {
struct MyPlanet;
using MyPlanetPtr = uPlansim::MyPlanet*;
#pragma pack(push,1)
struct MyPlanet {
  double OWNER;
  double CLANS, CHAPPY;
  double NATCLANS, NHAPPY;
  double CTAX, NTAX;
  double SUP, MC;
  double DP, M, F;
  double NEU, TRI, DUR, MOL;
  double NEUDEN, TRIDEN, DURDEN, MOLDEN;
  double NEUCORE, TRICORE, DURCORE, MOLCORE;
  double NATTYPE, NATGOV, NATPCT;
  double TEMP, TURN;
  double TAKECLANS;
  double AAA, AF, AM, ADP;
  double SS, MCS, TSS, TMCS;
  double CTL, NTL, NTTURN;
  double NOPILL, PILLSUP, PILLMC, NORGA, HISS;
};
#pragma pack(pop)
static_assert(sizeof(MyPlanet)==368);
void PlanSimDo();
void init_(); void fini_(); void reset_();
}}
