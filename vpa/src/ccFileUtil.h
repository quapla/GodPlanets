// Part of GodPlanets. First version translated from vpa64/src/cc/ccfileut.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// ---------------------------------------------------------------------------
// P l a n e t s   C o m m a n d   C e n t e r
// 1995-2002 by Streu
// ---------------------------------------------------------------------------
// File-related Functions For PCC (and VPA)
// (This is a subset of another unit "FileUtil" I wrote)
// ---------------------------------------------------------------------------
#pragma once
#include "rt.h"
#include "TPCompat.h"
#include "VPACC.h"
namespace GodPlanet {
namespace uccFileUtil {
struct TBuf;
constexpr int ae_Check = 0;
constexpr int ae_Force = 1;
constexpr int fa_ReadOnly = 1;
constexpr int fa_Hidden = 2;
constexpr int fa_System = 4;
constexpr int fa_VolumeID = 8;
constexpr int fa_Directory = 16;
constexpr int fa_Archive = 32;
constexpr int fa_Sharable = 128;
constexpr int sd_FileStart = 0;
constexpr int sd_CurPos = 1;
constexpr int sd_FileEnd = 2;
using TFileName = rt::PStr<79>;
using TExtension = rt::PStr<3>;
#pragma pack(push,1)
struct TBuf {
  u16 Len, Ptr;
  rt::Arr<u8,0,127> B;
};
#pragma pack(pop)
static_assert(sizeof(TBuf)==132);
void AppendExt(rt::PStr<79>& N, rt::PStr<3> X, u8 Force);
Bool IsPathSep(Char c_);
void ReadStr(uVPACC::TDosStream* H, rt::PStr<255>& S, uccFileUtil::TBuf& Buf);
Char ReadStrD(uVPACC::TDosStream* H, rt::PStr<255>& S, uccFileUtil::TBuf& Buf, Char delim);
u16 ReadBuf(uVPACC::TDosStream* H, void* D, u16 count, uccFileUtil::TBuf& Buf);
void InitBuf(uVPACC::TDosStream* H, uccFileUtil::TBuf& B);
u16 GetFAttr(rt::PStr<79> Name);
u16 EraseFile(rt::PStr<79> Name);
u16 RenameFile(rt::PStr<79> old, rt::PStr<79> new_);
#pragma pack(push,1)
struct C_ {
  u16 FileError = 0;
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
