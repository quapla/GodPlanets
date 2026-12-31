// Part of GodPlanets. First version translated from vpa64/src/vpa/vpa2.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// *******************************************************************
// * VPA 2 - Main Part Display
// *
// * $Id: vpa2.pas,v 1.100 2016/06/25 05:20:07 sfplanets Exp $
// *
// *
// *******************************************************************
#pragma once
#include "rt.h"
#include "TPCompat.h"
#include "AuxF.h"
#include "VPAData.h"
#include "Building.h"
namespace GodPlanet {
namespace uVPA2 {
constexpr int ListY = 362;
constexpr int BL1 = 208;
constexpr int BL2 = 312;
constexpr int CY0 = 256;
constexpr int DistanceDigits = 1;
inline u32 MapSerial = 0;              // counts the drawings of the map
void DrawMap(Bool clr);
i16 GoToShipXY(uVPAData::SRec*& h, i16 x, i16 y, i16 k);
i16 GoToShipXYSorted(uVPAData::SRec*& h, i16 x, i16 y, i16 k);
void MouseMove();
i16 HomeworldsOf(i16 owner);                               // 1.0.35
u8 NuWebColor(i16 r);
Bool WebAltE();
void DrawWLine(i16 x1, i16 y1, i16 x2, i16 y2, Bool FindMin);
void DrawWCircle(i16 x, i16 y, i16 r);
rt::PStr<255> StellarWarning(uVPAData::SRec* sh, Bool& fatal);
Bool StellarFatal(uVPAData::SRec* sh);
i32 StellarRadiation(uVPAData::SRec* sh);
Bool StellarNoMines(uVPAData::SRec* sh);
i16 WormCheck(uVPAData::SRec* sh, i16& k);
const uVPAData::SRec* WormTower(const uVPAData::SRec* sh);
void DrawWXCircle(i16 x, i16 y, i16 r);
void DrawMark(i16 x, i16 y, u8 c_, uVPAData::MarkType t);
void DrawPath();
void SayMoving();
void ShipInfo();
void SimSweep(uVPAData::TurnData* t, i16 tno, rt::Arr<uVPAData::MRec*,1,2047>& f);
Bool ForeignLoad();
void MineInfo();
void InitObjList();
void ObjList();
rt::PStr<255> FullName(const uVPAData::SRec& r, i16 id);
rt::PStr<255> FullName(i16 id);
Bool HiddenName(const rt::PStr<255>& name);               // 1.0.52
rt::PStr<255> HullTitle(i16 hull);
rt::PStr<255> ListName(const uVPAData::SRec& h, i16 id);
i16 CheckClone(i16 baseId);
u16 ShipNumXY(uVPAData::SRec* h, i16 x, i16 y);
void GetObjectCoord(i16 obj, i16& lx, i16& ly);
void CenterMap(i16 x, i16 y, Bool forced);
void Zoom(u8 k);
// 1.0.34: a key for a chooser on the map; 0 = the map was zoomed at the pointer or moved (wheel, middle and right button,
// edge of the map, Ctrl-arrows): draw again.  ChooserEnd: at the end of the chooser
u16 ChooserKey();
void ChooserEnd();
void LockDistTarget(i16 xx, i16 yy);
void ResetMouseAndVideo();
void Main();
#pragma pack(push,1)
struct V_ {
  i16 ObjN;
  i16 PlanN;
  i16 ShipN;
  i16 ObjL0;
  i16 Obj0;
  i16 dlx;
  i16 dly;
};
#pragma pack(pop)
extern V_ v;
#pragma pack(push,1)
struct C_ {
  Bool dline = uAuxF::Off;
  i16 radius0 = 0;
  Bool ShowMassDiff = uAuxF::On;
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
