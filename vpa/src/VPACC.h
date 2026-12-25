// Part of GodPlanets. First version translated from vpa64/src/cc/vpacc.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// VPA / PCC Glue
// Some definitions to make PCC source code work inside VPA. Not
// all of this is actually used.
#pragma once
#include "rt.h"
#include "TPCompat.h"
#include "Screen.h"
#include "VPAData.h"
namespace GodPlanet {
namespace uVPACC {
struct TVCRObject;
struct TVCR;
struct TDosStream;
constexpr int NUM_SHIPS = uVPAData::NUM_SHIPS;
constexpr int NUM_PLANETS = uVPAData::NUM_PLANETS;
constexpr int MaxHulls = uVPAData::NUM_HULLS;
constexpr int HullCnt = uVPAData::NUM_HULLS;
constexpr int stCreate = 15360;
constexpr int stOpenRead = 15616;
constexpr int stOpenWrite = 15617;
constexpr int stOpen = 15618;
using Str15 = rt::PStr<15>;
using Str63 = rt::PStr<63>;
using TWho = uVPAData::LRtype;
#pragma pack(push,1)
struct TVCRObject {
  rt::Arr<Char,1,20> Name;
  i16 Damage;
  i16 Crew;
  i16 Id;
  i16 Owner;
  u8 Pic;
  u8 Hull;
  i16 BeamType;
  i16 BeamCount;
  i16 FighterCount;
  i16 TorpType;
  i16 TFCount;
  i16 TLauncherCount;
};
#pragma pack(pop)
static_assert(sizeof(TVCRObject)==42);
#pragma pack(push,1)
struct TVCR {
  u16 PsRandSeedInit;
  u16 Magic;
  i16 PlanetTemp;
  i16 BattleType;
  rt::Arr<i16,0,1> Mass;
  rt::Arr<uVPACC::TVCRObject,0,1> Objs;
  rt::Arr<i16,0,1> Shield;
};
#pragma pack(pop)
static_assert(sizeof(TVCR)==100);
struct TDosStream {
  i16 handle;
  i16 status;
  void Init(const rt::PStr<255>& fn, u16 mode);
  virtual void Done();
  u16 PRead(void* buf, u16 size);
  u16 PWrite(void* buf, u16 size);
  void Seek(i32 pos);
  i32 GetPos();
  i32 GetSize();
  void Read(void* buf, u16 size);
  void Write(void* buf, u16 size);
  i32 LSeek(i32 pos, i16 whence);
};
using PDosStream = uVPACC::TDosStream*;
using PStream = uVPACC::TDosStream*;
void CatChar(rt::PStr<255>& s, Char c_);
void Strip1(rt::PStr<255>& s);
void RedrawScreen();
void* Malloc(u16 size);
void* Realloc(u16 count, void* old, u16 oldsz);
rt::PStr<15> itoa(i32 l);
i16 SimpleListbox(const rt::PStr<255>& title, i16 wi, i16 he, i16 val);
void OpenFile(const rt::PStr<15>& Name, i16 ResID);
void CloseFile();
#pragma pack(push,1)
struct V_ {
  uVPACC::TDosStream* ofStream;
};
#pragma pack(pop)
extern V_ v;
#pragma pack(push,1)
struct C_ {
  rt::PStr<1> Leerstring = {};
  rt::PStr<3> Kilotons = rt::PStr<3>(rt::lit(" kt"));
  rt::PStr<1> LetterH = rt::PStr<1>(rt::lit("H"));
  rt::PStr<1> PlusStr = rt::PStr<1>(rt::lit("+"));
  rt::PStr<1> MinusStr = rt::PStr<1>(rt::lit("-"));
  rt::PStr<1> ClosePar = rt::PStr<1>(rt::lit(")"));
  rt::PStr<3> StartIdStr = rt::PStr<3>(rt::lit(" (#"));
  rt::PStr<3> YesStr = rt::PStr<3>(rt::lit("Yes"));
  rt::PStr<2> NoStr = rt::PStr<2>(rt::lit("No"));
  rt::PStr<4> DATExt = rt::PStr<4>(rt::lit(".dat"));
  rt::PStr<4> DISExt = rt::PStr<4>(rt::lit(".dis"));
  rt::PStr<3> CCExt = rt::PStr<3>(rt::lit(".cc"));
  rt::PStr<1> Percent = rt::PStr<1>(rt::lit("%"));
  rt::PStr<13> OutOfMemory = rt::PStr<13>(rt::lit("Out of memory"));
  rt::PStr<3> SpacerStr = rt::PStr<3>(rt::lit(" - "));
  rt::PStr<3> Lightyears = rt::PStr<3>(rt::lit(" ly"));
  rt::PStr<3> Megacredits = rt::PStr<3>(rt::lit(" mc"));
  rt::PStr<2> ColonSP = rt::PStr<2>(rt::lit(": "));
  rt::PStr<11> Elf = rt::PStr<11>(rt::lit("123456789AB"));
  Bool Error = false;
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
