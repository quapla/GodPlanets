// Part of GodPlanets. First version translated from vpa64/src/vpa/phdiplo.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// 4.1.73: PHost / THost diplomacy (Alt-D), PHost command messages, special
// friendly codes, WinPlan turn keys without VPH35.DLL.
// Parts derived from PCC2ng / PCC2 / PCC 1.x, (C) Stefan Reuther & contributors,
// PCC II License Terms (LICENSE-PCC2.txt):
// - alliance command logic (PCC 1.x phost.pas: ReadAllianceCommands,
// GenAllianceString, SendAllianceCommands, Read/SendTAllianceCommands; kept in
// VPA as cc/phostm.pas but never compiled), c2ng game/alliance/hosthandler.cpp
// - PHost command templates (c2ng game/v3/command.cpp)
// - friendly code list format and the list itself (specs/fcodes.cc, here
// FCODES.TXT / phdfcode.inc), random code rules (c2ng game/spec/friendlycodelist.cpp)
// - WinPlan trailer keys: MAGIC_NUMBERS and setRegistrationKey (c2ng
// game/v3/turnfile.cpp), random number generator (c2ng util/randomnumbergenerator.cpp)
#pragma once
#include "rt.h"
#include "TPCompat.h"
#include "AuxF.h"
#include "VPAData.h"
namespace GodPlanet {
namespace uPHDiplo {
using TWinTrailerKeys = rt::Arr<u8,0,107>;
void ClassicDiplomacy();
void ReadTAlliance(rt::Open<u8> t);
void PHostCommandList();
Bool FCIsSpecial(const rt::PStr<255>& s);
Bool FCAllowedRandom(const uVPAData::fcstr& s);
rt::PStr<255> FCPick(Bool forship, Bool base, const rt::PStr<255>& cur);
Bool FCRegOnly(const rt::PStr<255>& s);
void FCRegWarning(const rt::PStr<255>& s);
void WinTrailerKeys(i16 turnnr, i16 playerid, void* reg, uPHDiplo::TWinTrailerKeys& k);
void THostAllyFCodes(const rt::PStr<255>& arg, rt::PStr<255>& codes);
void init_(); void fini_(); void reset_();
}}
