// Part of GodPlanets. First version translated from vpa64/src/vpa/config.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#pragma once
#include "rt.h"
#include "TPCompat.h"
#include "StrF.h"
#include "AuxF.h"
namespace GodPlanet {
namespace uConfig {
enum cfgSec : u8 { sColor, sMarkers, sInterface, sSystem, sConfig, sPHOST, sRace, sData, sMap, sFreeCISReg, sUnknown };
void ReadConfig1();
void AutoAllies();                                         // 1.0.34
void ReadConfig2(Bool RWMode);
Bool ReadConfigFile(rt::PStr<79> fnm, uConfig::cfgSec sec);
void WriteHConfig();
void WriteDConfig();
void InitHullFunc();
#pragma pack(push,1)
struct V_ {
  rt::PStr<24> VPADATA_INI;
  rt::PStr<24> VPACLR_INI;
};
#pragma pack(pop)
extern V_ v;
#pragma pack(push,1)
struct C_ {
  rt::Arr<Char,1,11> PCONFIG_SRC = rt::tochars<rt::Arr<Char,1,11>>(rt::lit("PCONFIG.SRC"));
  Bool HConfChg = uAuxF::No;
  Bool OptimizeFuel = uAuxF::No;
  Bool AutoAdjustWarp = uAuxF::No;
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
