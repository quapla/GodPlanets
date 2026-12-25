// Part of GodPlanets. First version translated from compatibility/pascal/dos.pas (VPA64 4.1.85); this file is the source now.
#pragma once
#include "rt.h"
namespace GodPlanet {
namespace uDos {
struct DateTime;
struct SearchRec;
constexpr int ReadOnly = 1;
constexpr int Hidden = 2;
constexpr int SysFile = 4;
constexpr int VolumeID = 8;
constexpr int Directory = 16;
constexpr int Archive = 32;
constexpr int AnyFile = 63;
constexpr int FMClosed = 55216;
using ComStr = rt::PStr<255>;
using PathStr = rt::PStr<255>;
using DirStr = rt::PStr<255>;
using NameStr = rt::PStr<255>;
using ExtStr = rt::PStr<255>;
#pragma pack(push,1)
struct DateTime {
  u16 Year, Month, Day, Hour, Min, Sec;
};
#pragma pack(pop)
static_assert(sizeof(DateTime)==12);
#pragma pack(push,1)
struct SearchRec {
  rt::Arr<u8,1,21> Fill;
  u8 Attr;
  i32 Time;
  i64 Size;
  rt::PStr<255> Name;
  void* Handle;
};
#pragma pack(pop)
static_assert(sizeof(SearchRec)==298);
void FindFirst(const rt::PStr<255>& path, u16 attr, uDos::SearchRec& f);
void FindNext(uDos::SearchRec& f);
void FindClose(uDos::SearchRec& f);
void GetDate(u16& y, u16& m, u16& d, u16& dow);
void GetTime(u16& h, u16& m, u16& s, u16& s100);
void GetFTime(void* f, i32& t);
void GetFAttr(void* f, u16& a);
void SetFTime(void* f, i32 t);
void UnpackTime(i32 t, uDos::DateTime& d);
void PackTime(uDos::DateTime& d, i32& t);
rt::PStr<255> FExpand(const rt::PStr<255>& p);
void FSplit(rt::PStr<255> p, rt::PStr<255>& d, rt::PStr<255>& n, rt::PStr<255>& e);
rt::PStr<255> FSearch(rt::PStr<255> p, rt::PStr<255> l);
rt::PStr<255> GetEnv(rt::PStr<255> e);
void Exec(const rt::PStr<255>& p, const rt::PStr<255>& a);
void SwapVectors();
#pragma pack(push,1)
struct V_ {
  i16 DosError;
  u16 DosExitCode;
};
#pragma pack(pop)
extern V_ v;
void init_(); void fini_(); void reset_();
}}
