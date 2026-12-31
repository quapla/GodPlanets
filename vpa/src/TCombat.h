// Part of GodPlanets. First version translated from vpa64/src/vpa/tcombat.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#pragma once
#include "rt.h"
#include "gp_pics.h"
#include <vector>
#include "TPCompat.h"
#include "AuxF.h"
#include "VPAData.h"
namespace GodPlanet {
namespace uTCombat {
constexpr int ExplPic = 51;
constexpr int SurrPic = 115;
constexpr int _Green = 11;
constexpr int _Red = 12;
constexpr int _Gray = 13;
constexpr int _Yellow = 14;
constexpr int __Gray = 8;
constexpr int __DarkGray = 11;
constexpr int __VeryDarkGray = 13;
constexpr int ImgSize = 5840;
void convertImage(void* sr, rt::Open<u8> dst);
void Combat(uVPAData::VCRData& vcr, Bool Animate, u8 speed, Bool Sounds, Bool KeyIntr);
void TCombatInit(Bool VCRPalette);
void TCombatFinish();
void NuCombatDefaults();
void CombatPHost(uVPAData::VCRData& vcr, Bool Animate, u8 speed, Bool Sounds, Bool KeyIntr, u16 caps, Bool phost3, Bool simul);
void LoadPic(uVPAData::LRtype lr, u8 pic, Bool rot, Bool fli, Bool truncpal, Bool process, i32 hull = 0, Bool fight = false, i32 nu = 0);   // hull: number in the ship list; nu: planets.nu, -1 = planet
void SetPal();
void EndShow(uVPAData::LRtype lr, Bool destroyed, Bool snd, i16 xl, i16 yl, i16 xr, i16 yr);
#pragma pack(push,1)
struct V_ {
  rt::Arr<uAuxF::IntArr*,0,1> img;
  rt::Arr<rt::Arr<u8,1,3>,0,15> pal;
  rt::Arr<u8,0,10832> img256;
};
#pragma pack(pop)
extern V_ v;
#pragma pack(push,1)
struct C_ {
  rt::Set<0,32> RotPic = rt::Set<0,32>(rt::mkset({{5,7}, {9,20}, {29,34}, {45,47}, {49,49}, {50,50}, {54,69}, {72,74}, {76,82}, {85,90}, {92,92}, {96,105}, {108,110}, {112,114}, {119,119}, {120,120}, {128,136}, {140,140}, {142,142}, {143,143}, {146,146}, {147,147}}));
  rt::Set<0,32> FliPic = rt::Set<0,32>(rt::mkset({{1,4}, {23,28}, {39,43}, {84,84}, {106,106}, {117,117}, {125,125}, {141,141}, {144,144}}));
  rt::Arr<i16,0,1> NuTorpMiss = {{35, 35}};
  rt::Arr<i16,0,1> NuTorpDist = {{300, 300}};
  rt::Arr<i16,0,1> NuFtrDef = {{0, 0}};
  rt::Arr<i16,0,1> NuBeamRate = {{1, 1}};
  rt::Arr<i16,0,1> NuTorpRate = {{1, 1}};
  rt::Arr<i16,0,1> NuBeamKill = {{0, 0}};
  rt::Arr<i16,0,1> NuCrewDef = {{0, 0}};
  rt::Arr<Bool,0,1> NuSquad = {{uAuxF::No, uAuxF::No}};
  rt::Arr<Bool,0,1> NuDisrupt = {{uAuxF::No, uAuxF::No}};
  rt::Arr<i16,0,1> NuShMax = {{100, 100}};
  rt::Arr<i16,0,1> PvcrSimPlayer = {{0, 0}};
  Bool ResultFirst = uAuxF::No;                            // 1.0.51: VcrResultFirst in VPA64.INI
  Bool AtOnce = uAuxF::No;                                 // this fight without waits and keys, to its last picture
  u16 EndKey = 0;                                          // the key that left the last picture
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
