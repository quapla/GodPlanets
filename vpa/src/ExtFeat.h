// Part of GodPlanets. First version translated from vpa64/src/vpa/extfeat.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// *******************************************************************
// * Extended Features for VPA
// *  2004 by Christian Graefe
// * based on 'CGExtensions to VPA' version 0.38 for VPA 3.61e
// * (c) 2003 by Christian Graefe <cg@graefe.net>
// * (c) 2013 by VPA-Team
// *
// * $Id: extfeat.pas,v 1.30 2016/07/16 07:55:40 sfplanets Exp $
// *
// * The features implemented here originate from an extension to VPA
// * formerly known to only a few people as 'CGExt'. They have been
// * merged with the main source tree and will no longer be maintained.
// * separately.
// *
// *******************************************************************
#pragma once
#include "rt.h"
#include <string>
#include "TPCompat.h"
#include "AuxF.h"
#include "StrF.h"
#include "VPAData.h"
#include "Mouse.h"
#include "Keyboard.h"
#include "Messages.h"
#include "Config.h"
#include "TCombat.h"
#include "ptcgraph.h"
#include "Screen.h"
#include "Building.h"
namespace GodPlanet {
namespace uExtFeat {
constexpr rt::SV CGExtVersion = rt::lit("0.38");
constexpr Char CheckMarkChar = 0xFB;
constexpr int CheckMarkColor = uptcgraph::Yellow;
constexpr int NoteIconColor = uptcgraph::White;
constexpr int NoteIconColorInactive = uptcgraph::DarkGray;
constexpr int MaxPopulation = 100000;
void ExtFeatStartVPAHook();
void ExtFeatQuitVPAHook();
void ExtFeatKeyHook(u16 ch);
void ExtFeatInfoDisplayHook();
void ExtFeatDrawMapBeginHook();
void ExtFeatDrawMapEndHook();
void ExtFeatSaveAllHook();
Bool ExtFeatReadConfigFileHook(rt::PStr<255> s, uConfig::cfgSec sec);
void ExtFeatReadDataHook();
void ExtFeatChangeDataHook(uVPAData::xtype xt, i16 n);
void ExtFeatBuildingWriteCalcHook(i16 Hn, i16 En, i16 blW, i16 Wn, i16 blT, i16 Tn);
void ExtFeatUnpackRSTEndHook(i16 race);
Bool ExtFeatReadMessagesHook(u8 sender, uMessages::Msg m);
void ShowQAOverview(u8 filter);
void DrawCheckMark(i16 x, i16 y, u8 c_);
void DrawConnections(i16 dist, u8 color, Bool dist_is_warp);
void ShowConnections();
void ExtFeatTransmitDataChoose(rt::PStr<20> name, void* obj, u16 size);
void BuildConnectionData(i32 dist, Bool dist_is_warp);
i32 GetShipScoreCurrent(uVPAData::SRec* ship);
void DrawNoteIcon(i16 x, i16 y, u8 c_);
Bool HasNote(i16 item);
void SetAiNote(i16 item, const std::string& text);         // 1.0.36: the part of the AI below the own lines
void DropAiNotes();
Bool GetActList(i16 obj);
i32 TRound(double d);
i32 DecayMineUnits(i32 units, Bool web, i16 x, i16 y);     // x,y: centre (planets.nu: three times the decay when it touches a nebula)
i32 AgedMineUnits(i32 units, u8 web, i16 when, i16 x, i16 y);
i16 MineRadius(i32 units);
i32 SupplyProduction(uVPAData::PRec* p);
Bool InStorm(uVPAData::IRec* ion, i16 sx, i16 sy);
i32 NativeGrowth(uVPAData::PRec* p, i16 num);
i32 CPopulationLimit(uVPAData::PRec* p);
i32 ColonistGrowth(uVPAData::PRec* p, i16 num, i32& supplEaten);
void ReCalcPlanet(uVPAData::PRec* new_, uVPAData::PRec* old);
void ReCalcDecay(uVPAData::PRec* new_, uVPAData::PRec* old);
#pragma pack(push,1)
struct C_ {
  Bool ShowMapBorder = uAuxF::Yes;
  Bool ShowColonistPrediction = uAuxF::No;
  Bool ShowCheckMark = uAuxF::Yes;
  Bool ShowScoreValue = uAuxF::No;
  Bool AutoDisapprove = uAuxF::No;
  Bool ConfirmNotes = uAuxF::No;
  rt::PStr<20> ScoringMethod = rt::PStr<20>(rt::lit("AutoScore"));
  rt::PStr<30> ShipNames = rt::PStr<30>(rt::lit("Own"));   // 1.0.52: Own, Clear, Random or a text
  i16 CGPlanId = 0;
  Bool CGSuppDone = uAuxF::No;
};
#pragma pack(pop)
extern C_ c;
int NamesMode();                                           // 1.0.52: ShipNames in VPA64.INI: 0 own, 1 clear, 2 random, 3 a text
void HideNames();
void init_(); void fini_(); void reset_();
}}
