// Part of GodPlanets. First version translated from compatibility/pascal/tpcompat.pas (VPA64 4.1.85); this file is the source now.
// GodPlanet: adapted copy; the operating system / PTC calls go to unit GPHost.
// VPA64 - 64-bit rewrite 2026: (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include "TPCompat.h"
#include "AuxF.h"
#include "Building.h"
#include "ccFileUtil.h"
#include "Config.h"
#include "ConfigIO.h"
#include "Details.h"
#include "Dos.h"
#include "ExtFeat.h"
#include "GPHost.h"
#include "Hullfunc.h"
#include "HullHelp.h"
#include "Ini.h"
#include "Keyboard.h"
#include "Manager.h"
#include "Messages.h"
#include "Mouse.h"
#include "MsgRead.h"
#include "MsgWin.h"
#include "NuGame.h"
#include "PcSpk.h"
#include "PHDiplo.h"
#include "PHostM.h"
#include "Plansim.h"
#include "PortWin.h"
#include "ptcgraph.h"
#include "PVCRALG.h"
#include "Report.h"
#include "RST_TRN.h"
#include "Scores.h"
#include "Screen.h"
#include "ScrSaver.h"
#include "Simul.h"
#include "StrF.h"
#include "SVGA.h"
#include "SysUtils.h"
#include "TCombat.h"
#include "UtilExt.h"
#include "UtilFmt.h"
#include "VCS.h"
#include "VHLP.h"
#include "VPA.h"
#include "VPA2.h"
#include "VPA3.h"
#include "VPA4.h"
#include "VPACC.h"
#include "VPAData.h"
#include "VPAExit.h"
#include "VPAInit.h"
namespace GodPlanet {
namespace uTPCompat {
C_ c;
constexpr int MaxHandles = 32;
Bool V64Names(const rt::PStr<255>& name, rt::PStr<255>& oldn, rt::PStr<255>& newn);
Bool V64CopyFile(const rt::PStr<255>& src, const rt::PStr<255>& dst);
rt::PStr<255> V64Do(const rt::PStr<255>& dir, const rt::PStr<255>& name, Bool newer);
Bool Valid(i16 h);
double SecondsSinceProcessStart();
#pragma pack(push,1)
struct PV {
  rt::Arr<i64,1,32> Handles;
  rt::Arr<Bool,1,32> Used;
  u64 RunT0 = 0;
  i32 RunBase = 0;
};
#pragma pack(pop)
static PV pv;

Bool V64Names(const rt::PStr<255>& name, rt::PStr<255>& oldn, rt::PStr<255>& newn) {
  rt::PStr<255> u;
  rt::PStr<255> rest;
  i16 i;
  Bool dig;
  Bool V64Names_r;
  V64Names_r = false;
  rt::sassign(oldn, rt::sv(name));
  rt::sassign(newn, rt::sv(name));
  rt::sassign(u, rt::sv(uSysUtils::UpperCase(rt::AStr(rt::sv(name)))));
  if (rt::cmp(rt::sv(rt::copy(rt::sv(u), 1, 3)), rt::lit("VPA")) != 0) {
    return V64Names_r;
  }
  if ((rt::pos(rt::lit("\\"), rt::sv(name)) > 0 || rt::pos(rt::lit("/"), rt::sv(name)) > 0) || rt::pos(rt::lit(":"), rt::sv(name)) > 0) {
    return V64Names_r;
  }
  if (rt::cmp(rt::sv(rt::copy(rt::sv(u), 1, 6)), rt::lit("VPADXC")) == 0) {
    return V64Names_r;
  }
  if (rt::cmp(rt::sv(rt::copy(rt::sv(u), 1, 5)), rt::lit("VPA64")) == 0) {
    rt::sassign(rest, rt::sv(rt::copy(rt::sv(name), 6, 255)));
    if (rest.len > 1 && rest[1] == '_' && rt::in(rest[2], {{'0','9'}})) {
      rt::sassign(oldn, rt::cat(rt::lit("VPA"), rt::sv(rt::copy(rt::sv(rest), 2, 255))));
    } else {
      rt::sassign(oldn, rt::cat(rt::lit("VPA"), rt::sv(rest)));
    }
    rt::sassign(newn, rt::sv(name));
  } else {
    rt::sassign(rest, rt::sv(rt::copy(rt::sv(name), 4, 255)));
    i = 1;
    dig = false;
    while (i <= rest.len && rt::in(rest[i], {{'0','9'}})) {
      dig = true;
      ++i;
    }
    if (dig && rt::cmp(rt::sv(uSysUtils::UpperCase(rt::AStr(rt::sv(rt::copy(rt::sv(rest), i, 255))))), rt::lit(".DB")) == 0) {
      rt::sassign(newn, rt::cat(rt::lit("VPA64_"), rt::sv(rest)));
    } else {
      rt::sassign(newn, rt::cat(rt::lit("VPA64"), rt::sv(rest)));
    }
    rt::sassign(oldn, rt::sv(name));
  }
  V64Names_r = true;
  return V64Names_r;
}

Bool V64CopyFile(const rt::PStr<255>& src, const rt::PStr<255>& dst) {
  rt::File fi;
  rt::File fo;
  rt::Arr<u8,0,16383> buf;
  i32 n;
  i32 w;
  Bool ok;
  u8 fm;
  Bool V64CopyFile_r;
  V64CopyFile_r = false;
  if (rt::ioresult() != 0) {
    ;
  }
  fm = rt::filemode;
  rt::filemode = 64;
  rt::assign(fi, rt::sv(src));
  rt::iochk();
  rt::reset(fi, 1);
  rt::filemode = fm;
  if (rt::ioresult() != 0) {
    return V64CopyFile_r;
  }
  rt::assign(fo, rt::sv(dst));
  rt::iochk();
  rt::rewrite(fo, 1);
  if (rt::ioresult() != 0) {
    rt::close(fi);
    rt::iochk();
    if (rt::ioresult() != 0) {
      ;
    }
    return V64CopyFile_r;
  }
  ok = true;
  do {
    rt::blockread(fi, &buf, 16384, n);
    if (rt::ioresult() != 0) {
      ok = false;
    }
    if (ok && n > 0) {
      rt::blockwrite(fo, &buf, n, w);
      if (rt::ioresult() != 0 || w != n) {
        ok = false;
      }
    }
  } while (!(!ok || n == 0));
  rt::close(fi);
  rt::close(fo);
  if (rt::ioresult() != 0) {
    ;
  }
  if (!ok) {
    rt::erase(fo);
    if (rt::ioresult() != 0) {
      ;
    }
  }
  V64CopyFile_r = ok;
  return V64CopyFile_r;
}

rt::PStr<255> V64Do(const rt::PStr<255>& dir, const rt::PStr<255>& name, Bool newer) {
  rt::PStr<255> oldn;
  rt::PStr<255> newn;
  i32 ao;
  i32 an;
  rt::PStr<255> V64Do_r;
  if (!uTPCompat::V64Names(name, oldn, newn)) {
    rt::sassign(V64Do_r, rt::sv(name));
    return V64Do_r;
  }
  rt::sassign(V64Do_r, rt::sv(newn));
  if (!uSysUtils::FileExists(rt::AStr(rt::cat(rt::sv(dir), rt::sv(oldn))))) {
    return V64Do_r;
  }
  if (!uSysUtils::FileExists(rt::AStr(rt::cat(rt::sv(dir), rt::sv(newn))))) {
    if (uTPCompat::V64CopyFile(rt::cat(rt::sv(dir), rt::sv(oldn)), rt::cat(rt::sv(dir), rt::sv(newn)))) {
      rt::writeln(rt::Output, {rt::fs(rt::lit("  (taking over ")), rt::fs(rt::sv(dir)), rt::fs(rt::sv(oldn)), rt::fs(rt::lit(" as ")), rt::fs(rt::sv(newn)), rt::fs(rt::lit(")"))});
      rt::iochk();
    }
  } else if (newer) {
    ao = uSysUtils::FileAge(rt::AStr(rt::cat(rt::sv(dir), rt::sv(oldn))));
    an = uSysUtils::FileAge(rt::AStr(rt::cat(rt::sv(dir), rt::sv(newn))));
    if (ao != -1 && an != -1 && uSysUtils::FileDateToDateTime(ao) > uSysUtils::FileDateToDateTime(an)) {
      if (uTPCompat::V64CopyFile(rt::cat(rt::sv(dir), rt::sv(oldn)), rt::cat(rt::sv(dir), rt::sv(newn)))) {
        rt::writeln(rt::Output, {rt::fs(rt::lit("  (")), rt::fs(rt::sv(dir)), rt::fs(rt::sv(oldn)), rt::fs(rt::lit(" is newer, taken over as ")), rt::fs(rt::sv(newn)), rt::fs(rt::lit(")"))});
        rt::iochk();
      }
    }
  }
  return V64Do_r;
}

Bool FileExistsDos(const rt::PStr<255>& fn) {
  Bool FileExistsDos_r;
  FileExistsDos_r = uSysUtils::FileExists(rt::AStr(rt::sv(fn)));
  return FileExistsDos_r;
}

rt::PStr<255> V64(const rt::PStr<255>& dir, const rt::PStr<255>& name) {
  rt::PStr<255> V64_r;
  rt::sassign(V64_r, rt::sv(uTPCompat::V64Do(dir, name, false)));
  return V64_r;
}

rt::PStr<255> V64Newer(const rt::PStr<255>& dir, const rt::PStr<255>& name) {
  rt::PStr<255> V64Newer_r;
  rt::sassign(V64Newer_r, rt::sv(uTPCompat::V64Do(dir, name, true)));
  return V64Newer_r;
}

i32 MaxAvail() {
  i32 MaxAvail_r;
  MaxAvail_r = 67108864;
  return MaxAvail_r;
}

i32 MemAvail() {
  i32 MemAvail_r;
  MemAvail_r = 67108864;
  return MemAvail_r;
}

Bool AnyNonZero(void* buf, i32 count) {
  i32 i;
  Bool AnyNonZero_r;
  AnyNonZero_r = false;
  for (rt::Up f1(i, 0, (i64)count - 1); f1.go; f1.next()) {
    if (((u8*)buf)[i] != 0) {
      AnyNonZero_r = true;
      return AnyNonZero_r;
    }
  }
  return AnyNonZero_r;
}

u16 RolSum16(void* buf, i32 count) {
  i32 i;
  u16 w;
  u16 RolSum16_r;
  w = 0;
  for (rt::Up f2(i, 0, (i64)count - 1); f2.go; f2.next()) {
    w = (u16)((u16)((i64)(w << 1) | (i64)(w >> 15)) + ((u8*)buf)[i]);
  }
  RolSum16_r = w;
  return RolSum16_r;
}

i32 BiosTicks() {
  i32 BiosTicks_r;
  BiosTicks_r = rt::trunc_(rt::frac_(uSysUtils::Now()) * 86400.0 * 1193182.0 / 65536.0);
  return BiosTicks_r;
}

i32 RunTicks() {
  u64 t;
  i32 RunTicks_r;
  t = uSysUtils::GetTickCount64();
  if (uTPCompat::pv.RunT0 == 0) {
    uTPCompat::pv.RunT0 = t;
    uTPCompat::pv.RunBase = uTPCompat::BiosTicks();
  }
  RunTicks_r = uTPCompat::pv.RunBase + rt::trunc_((double)((float)((i64)t - uTPCompat::pv.RunT0) * 1193182.0f / 65536000.0f));
  return RunTicks_r;
}

void SleepMs(i32 ms) {
  if (ms > 0) {
    uSysUtils::Sleep(ms);
  }
}

void PreciseDelay(double ms) {
  if (ms > 0.0) {
    uGPHost::HostSleep(ms);
  }
}

i32 MsTimer() {
  i32 MsTimer_r;
  MsTimer_r = (i32)(uSysUtils::GetTickCount64() & 2147483647);
  return MsTimer_r;
}

i16 DosOpen(const rt::PStr<255>& fn, u16 mode, i16& err) {
  i16 i;
  i64 h;
  i32 fm;
  i16 DosOpen_r;
  DosOpen_r = -1;
  err = 4;
  // too many open files
  i = 1;
  while (i <= uTPCompat::MaxHandles && uTPCompat::pv.Used[i]) {
    ++i;
  }
  if (i > uTPCompat::MaxHandles) {
    return DosOpen_r;
  }
  if ((u8)(mode >> 8) == 60) {
    h = uSysUtils::FileCreate(rt::AStr(rt::sv(fn)));
  } else {
    switch ((u8)(mode) & 3) {
    case 0: {
      fm = uSysUtils::fmOpenRead;
      break;
    }
    case 1: {
      fm = uSysUtils::fmOpenWrite;
      break;
    }
    default: {
      fm = uSysUtils::fmOpenReadWrite;
      break;
    }
    }
    h = uSysUtils::FileOpen(rt::AStr(rt::sv(fn)), fm | uSysUtils::fmShareDenyNone);
  }
  if (h == -1) {
    err = 2;
    return DosOpen_r;
  }
  // file not found
  uTPCompat::pv.Handles[i] = h;
  uTPCompat::pv.Used[i] = true;
  err = 0;
  DosOpen_r = i;
  return DosOpen_r;
}

Bool Valid(i16 h) {
  Bool Valid_r;
  Valid_r = h >= 1 && h <= uTPCompat::MaxHandles && uTPCompat::pv.Used[h];
  return Valid_r;
}

void DosClose(i16 h) {
  if (!uTPCompat::Valid(h)) {
    return;
  }
  uSysUtils::FileClose(uTPCompat::pv.Handles[h]);
  uTPCompat::pv.Used[h] = false;
}

u16 DosRead(i16 h, void* buf, u16 size, i16& err) {
  i32 n;
  u16 DosRead_r;
  DosRead_r = 0;
  err = 6;
  // invalid handle
  if (!uTPCompat::Valid(h)) {
    return DosRead_r;
  }
  n = uSysUtils::FileRead(uTPCompat::pv.Handles[h], (void*)buf, size);
  if (n < 0) {
    err = 5;
    return DosRead_r;
  }
  err = 0;
  DosRead_r = n;
  return DosRead_r;
}

u16 DosWrite(i16 h, void* buf, u16 size, i16& err) {
  i32 n;
  u16 DosWrite_r;
  DosWrite_r = 0;
  err = 6;
  if (!uTPCompat::Valid(h)) {
    return DosWrite_r;
  }
  n = uSysUtils::FileWrite(uTPCompat::pv.Handles[h], (void*)buf, size);
  if (n < 0) {
    err = 5;
    return DosWrite_r;
  }
  err = 0;
  DosWrite_r = n;
  return DosWrite_r;
}

i32 DosSeek(i16 h, i32 pos, i16 whence) {
  i64 r;
  i32 DosSeek_r;
  DosSeek_r = 0;
  if (!uTPCompat::Valid(h)) {
    return DosSeek_r;
  }
  r = uSysUtils::FileSeek(uTPCompat::pv.Handles[h], (i64)pos, whence);
  if (r < 0) {
    r = 0;
  }
  DosSeek_r = r;
  return DosSeek_r;
}

u16 DosGetAttr(const rt::PStr<255>& fn, u16& err) {
  i32 a;
  u16 DosGetAttr_r;
  a = uSysUtils::FileGetAttr(rt::AStr(rt::sv(fn)));
  if (a == -1) {
    err = 2;
    DosGetAttr_r = 0;
  } else {
    err = 0;
    DosGetAttr_r = a & 65535;
  }
  return DosGetAttr_r;
}

u16 DosErase(const rt::PStr<255>& fn) {
  u16 DosErase_r;
  if (uSysUtils::DeleteFile(rt::AStr(rt::sv(fn)))) {
    DosErase_r = 0;
  } else {
    DosErase_r = 2;
  }
  return DosErase_r;
}

u16 DosRename(const rt::PStr<255>& old, const rt::PStr<255>& new_) {
  u16 DosRename_r;
  if (uSysUtils::RenameFile(rt::AStr(rt::sv(old)), rt::AStr(rt::sv(new_)))) {
    DosRename_r = 0;
  } else {
    DosRename_r = 5;
  }
  return DosRename_r;
}

rt::PStr<255> FindShared(const rt::PStr<255>& name) {
  rt::PStr<255> d;
  rt::PStr<255> r;
  i16 i;
  rt::PStr<255> FindShared_r;
  rt::sassign(FindShared_r, rt::sv(name));
  if (rt::empty(name)) {
    return FindShared_r;
  }
  for (rt::Up f3(i, 1, name.len); f3.go; f3.next()) {
    if (rt::in(name[i], {{':',':'}, {'\\','\\'}, {'/','/'}})) {
      return FindShared_r;
    }
  }
  if (uTPCompat::FileExistsDos(name)) {
    return FindShared_r;
  }
  rt::sassign(d, rt::sv(uSysUtils::ExtractFilePath(rt::AStr(rt::sv(rt::paramstr(0))))));
  if (rt::empty(d)) {
    return FindShared_r;
  }
  // 4.1.25: no limit of 79 characters any more - a suite installed in a
  // deep folder (Documents, OneDrive) did not find RESOURCE.PLN although
  // the suite's own check did; the name goes straight to Assign
  rt::sassign(r, rt::cat(rt::sv(d), rt::sv(name)));
  if (r.len <= 255 && uTPCompat::FileExistsDos(r)) {
    rt::sassign(FindShared_r, rt::sv(r));
    return FindShared_r;
  }
  rt::sassign(r, rt::sv(uSysUtils::ExtractFilePath(uSysUtils::ExcludeTrailingPathDelimiter(rt::AStr(rt::sv(d))))));
  if (rt::empty(r)) {
    return FindShared_r;
  }
  rt::sassign(r, rt::cat(rt::sv(r), rt::sv(name)));
  if (r.len <= 255 && uTPCompat::FileExistsDos(r)) {
    rt::sassign(FindShared_r, rt::sv(r));
  }
  return FindShared_r;
}

void WriteSharedPlaces() {
  rt::AStr d;
  d = uSysUtils::ExtractFilePath(rt::AStr(rt::sv(rt::paramstr(0))));
  rt::writeln(rt::Output, {rt::fs(rt::lit("Looked in:"))});
  rt::iochk();
  rt::writeln(rt::Output, {rt::fs(rt::lit("  ")), rt::fs(rt::sv(uSysUtils::IncludeTrailingPathDelimiter(uSysUtils::GetCurrentDir())))});
  rt::iochk();
  rt::writeln(rt::Output, {rt::fs(rt::lit("  ")), rt::fs(rt::sv(d))});
  rt::iochk();
  rt::writeln(rt::Output, {rt::fs(rt::lit("  ")), rt::fs(rt::sv(uSysUtils::ExtractFilePath(uSysUtils::ExcludeTrailingPathDelimiter(d))))});
  rt::iochk();
}

// 4.1.73: start log and the GDI-only display mode list (see EarlyLog in the interface)
double SecondsSinceProcessStart() {
  double SecondsSinceProcessStart_r;
  SecondsSinceProcessStart_r = 0.0;
  return SecondsSinceProcessStart_r;
}

void EarlyLog(const rt::PStr<255>& what) {
  rt::Text f;
  double t;
  rt::PStr<12> s;
  t = uSysUtils::Now() * 86400.0;
  rt::assign(f, rt::lit("VPA64START.LOG"));
  rt::iochk();
  if (uTPCompat::c.StartLogT0 == 0.0) {
    uTPCompat::c.StartLogT0 = t - uTPCompat::SecondsSinceProcessStart();
    rt::rewrite(f);
  } else {
    rt::append(f);
    if (rt::ioresult() != 0) {
      rt::rewrite(f);
    }
  }
  if (rt::ioresult() != 0) {
    return;
  }
  rt::str(rt::fr(t - uTPCompat::c.StartLogT0, 7, 2), s);
  rt::writeln(f, {rt::fs(rt::sv(s)), rt::fs(rt::lit(" s  ")), rt::fs(rt::sv(what))});
  rt::close(f);
  if (rt::ioresult() != 0) {
    ;
  }
}

void init_() {
  rt::fill(&uTPCompat::pv.Used, 32, (int)0);
  rt::filemode = 66;
  // read/write, shared - DOS allowed opening a file twice
  uTPCompat::c.StartLogT0 = 0.0;
  uTPCompat::EarlyLog(rt::PStr<255>(rt::lit("first unit initialisation (TPCompat)")));
}

void fini_() {
}
void reset_() {
  rt::reinit(c);
  rt::reinit(pv);
}
}}
