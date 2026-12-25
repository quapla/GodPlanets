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
#include "ccFileUtil.h"
#include "AuxF.h"
#include "Building.h"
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
#include "TPCompat.h"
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
namespace uccFileUtil {
C_ c;
void FrobFN(rt::PStr<79>& fn);

// true iff c is a path separator
Bool IsPathSep(Char c_) {
  Bool IsPathSep_r;
  IsPathSep_r = (c_ == '\\' || c_ == '/') || c_ == ':';
  return IsPathSep_r;
}

// Append extension to file name.
// N      file name
// X      extension (without period)
// Force  replace existing extension if =ae_Force
void AppendExt(rt::PStr<79>& N, rt::PStr<3> X, u8 Force) {
  i16 i;
  i = N.len;
  while (i != 0 && N[i] != '.' && !uccFileUtil::IsPathSep(N[i])) {
    --i;
  }
  if (N[i] == '.' && Force == uccFileUtil::ae_Force) {
    N[0] = (Char)i;
    rt::sassign(N, rt::cat(rt::sv(N), rt::sv(X)));
  } else if (i == 0 || N[i] != '.') {
    rt::sassign(N, rt::cat(rt::sv(N), rt::lit("."), rt::sv(X)));
  }
}

// Read a line from file.
// H      file
// S      output string
// buf    buffer to use (-> InitBuf)
// delim  delimiter. Reading stops either at LF or delimiter
// Returns delimiter that caused end of read, or 0 (and FileError set to -1)
// on EOF/error.
Char ReadStrD(uVPACC::TDosStream* H, rt::PStr<255>& S, uccFileUtil::TBuf& Buf, Char delim) {
  Char c_;
  u16 amount;
  Char ReadStrD_r;
  S.len = 0;
  do {
    if (Buf.Ptr >= Buf.Len) {
      amount = rt::nn(H)->PRead((void*)&Buf.B, 128);
      Buf.Len = amount;
      Buf.Ptr = 0;
      if (amount == 0 || rt::nn(H)->status != 0) {
        uccFileUtil::c.FileError = 65535;
        ReadStrD_r = 0x00;
        return ReadStrD_r;
      }
    }
    c_ = (Char)Buf.B[Buf.Ptr];
    ++Buf.Ptr;
    if (c_ == 0x0A || c_ == delim) {
      ReadStrD_r = c_;
      return ReadStrD_r;
    }
    switch (c_) {
    case 0x0D: {
      ;
      break;
    }
    case 0x1A: {
      uccFileUtil::c.FileError = 65535;
      ReadStrD_r = 0x00;
      return ReadStrD_r;
      break;
    }
    default: {
      // avoid dependency to LowLevel: CatChar(S, c);
      if (S.len != 255) {
        ++S[0];
        S[S[0]] = c_;
      }
      break;
    }
    }
  } while (true);
  return ReadStrD_r;
}

// Read a line from file (normal reading with LF delimiter)
void ReadStr(uVPACC::TDosStream* H, rt::PStr<255>& S, uccFileUtil::TBuf& Buf) {
  uccFileUtil::ReadStrD(H, S, Buf, 0x0A);
}

// Read a block from file, using the buffer (the buffer is not filled,
// but its contents is used when possible).
// H      file
// D      data buffer
// count  amount to read
// buf    buffer
// Returns number of bytes read.
u16 ReadBuf(uVPACC::TDosStream* H, void* D, u16 count, uccFileUtil::TBuf& Buf) {
  u16 read;
  u16 n;
  u16 ReadBuf_r;
  read = 0;
  if (Buf.Ptr < Buf.Len) {
    n = Buf.Len - Buf.Ptr;
    if (n > count) {
      n = count;
    }
    rt::move(&Buf.B[Buf.Ptr], D, n);
    count -= n;
    read += n;
    Buf.Ptr += n;
  }
  if (count > 0) {
    read += rt::nn(H)->PRead((void*)((Char*)D + read), count);
  }
  ReadBuf_r = read;
  return ReadBuf_r;
}

// Initialize buffer before it can be used.
void InitBuf(uVPACC::TDosStream* H, uccFileUtil::TBuf& B) {
  B.Ptr = 1;
  B.Len = 0;
  uccFileUtil::c.FileError = 0;
}

// Convert Pascal string into zero-terminated string. In-place operation,
// string is not usable as pascal string afterwards.
void FrobFN(rt::PStr<79>& fn) {
  u8 len;
  len = fn.len;
  rt::move(&fn[1], &fn[0], len);
  fn[len] = 0x00;
}

// Fetch attributes of specified file. Returns attributes, or zero and
// FileError set on error
u16 GetFAttr(rt::PStr<79> Name) {
  u16 GetFAttr_r;
  GetFAttr_r = uTPCompat::DosGetAttr(rt::PStr<255>(rt::sv(Name)), uccFileUtil::c.FileError);
  return GetFAttr_r;
}

// Erase a file. Returns zero on success, or error code and FileError set
// on error.
u16 EraseFile(rt::PStr<79> Name) {
  u16 EraseFile_r;
  uccFileUtil::c.FileError = uTPCompat::DosErase(rt::PStr<255>(rt::sv(Name)));
  EraseFile_r = uccFileUtil::c.FileError;
  return EraseFile_r;
}

// Rename a file. Returns zero on success or error code and FileError set
// on error.
u16 RenameFile(rt::PStr<79> old, rt::PStr<79> new_) {
  u16 RenameFile_r;
  uccFileUtil::c.FileError = uTPCompat::DosRename(rt::PStr<255>(rt::sv(old)), rt::PStr<255>(rt::sv(new_)));
  RenameFile_r = uccFileUtil::c.FileError;
  return RenameFile_r;
}

void init_() {
}

void fini_() {
}
void reset_() {
  rt::reinit(c);
}
}}
