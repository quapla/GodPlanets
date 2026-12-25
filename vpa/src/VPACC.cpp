// Part of GodPlanets. First version translated from vpa64/src/cc/vpacc.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// VPA / PCC Glue
// Some definitions to make PCC source code work inside VPA. Not
// all of this is actually used.
#include "VPACC.h"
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
#include "TPCompat.h"
#include "UtilExt.h"
#include "UtilFmt.h"
#include "VCS.h"
#include "VHLP.h"
#include "VPA.h"
#include "VPA2.h"
#include "VPA3.h"
#include "VPA4.h"
#include "VPAData.h"
#include "VPAExit.h"
#include "VPAInit.h"
namespace GodPlanet {
namespace uVPACC {
V_ v;
C_ c;

void CatChar(rt::PStr<255>& s, Char c_) {
  rt::sassign(s, rt::cat(rt::sv(s), rt::chs(c_)));
}

void Strip1(rt::PStr<255>& s) {
  uStrF::Trim(s);
}

void RedrawScreen() {
  uVPA2::DrawMap(true);
}

void* Malloc(u16 size) {
  void* p;
  void* Malloc_r;
  if (uTPCompat::MaxAvail() < size) {
    Malloc_r = nullptr;
  } else {
    rt::getmem(p, size);
    rt::fill(p, size, (int)0);
    Malloc_r = p;
  }
  return Malloc_r;
}

void* Realloc(u16 count, void* old, u16 oldsz) {
  void* p;
  void* Realloc_r;
  p = uVPACC::Malloc(count);
  if (p != nullptr) {
    if (count > oldsz) {
      count = oldsz;
    }
    if (count != 0) {
      rt::move(old, p, count);
    }
    rt::freemem((void*)old);
  }
  Realloc_r = p;
  return Realloc_r;
}

// *** TDosStream **********************************************************
// Cut & paste & hacked from the library used by PCC. Which in turn stole
// it years ago from Turbo Vision.
void TDosStream::Init(const rt::PStr<255>& fn, u16 mode) {
  status = 0;
  handle = uTPCompat::DosOpen(fn, mode, status);
}

void TDosStream::Done() {
  if (handle >= 0) {
    uTPCompat::DosClose(handle);
  }
}

u16 TDosStream::PRead(void* buf, u16 size) {
  i16 err;
  u16 n;
  u16 PRead_r;
  PRead_r = 0;
  if (status != 0) {
    return PRead_r;
  }
  // refuse read when there was an error
  n = uTPCompat::DosRead(handle, (void*)buf, size, err);
  if (err != 0) {
    status = err;
    n = 0;
  }
  PRead_r = n;
  return PRead_r;
}

u16 TDosStream::PWrite(void* buf, u16 size) {
  i16 err;
  u16 n;
  u16 PWrite_r;
  PWrite_r = 0;
  if (status != 0) {
    return PWrite_r;
  }
  // go on holiday after error
  n = uTPCompat::DosWrite(handle, (void*)buf, size, err);
  if (err != 0) {
    status = err;
    n = 0;
  }
  PWrite_r = n;
  return PWrite_r;
}

void TDosStream::Seek(i32 pos) {
  if (status == 0) {
    LSeek(pos, 0);
  }
}

i32 TDosStream::GetPos() {
  i32 GetPos_r;
  if (status == 0) {
    GetPos_r = LSeek(0, 1);
  } else {
    GetPos_r = -1;
  }
  return GetPos_r;
}

i32 TDosStream::GetSize() {
  i32 L;
  i32 GetSize_r;
  if (status == 0) {
    L = LSeek(0, 1);
    GetSize_r = LSeek(0, 2);
    LSeek(L, 0);
  } else {
    GetSize_r = -1;
  }
  return GetSize_r;
}

void TDosStream::Read(void* buf, u16 size) {
  if (PRead((void*)buf, size) != size) {
    rt::fill(buf, size, (int)0);
    if (status == 0) {
      status = 1;
    }
  }
}

void TDosStream::Write(void* buf, u16 size) {
  if (PWrite((void*)buf, size) != size) {
    if (status == 0) {
      status = 1;
    }
  }
}

i32 TDosStream::LSeek(i32 pos, i16 whence) {
  i32 LSeek_r;
  LSeek_r = uTPCompat::DosSeek(handle, pos, whence);
  return LSeek_r;
}

// { NOTE: VPA assumes that the values come in in order 1..N, so be
// careful with this one. }
// CONST MenuItemCount : INTEGER = 0;
// PROCEDURE AddListItem(value:INTEGER; CONST text:STRING);
// BEGIN
// AddMenuItem(text, 7, FALSE);
// Inc(MenuItemCount);
// END;
i16 SimpleListbox(const rt::PStr<255>& title, i16 wi, i16 he, i16 val) {
  i16 SimpleListbox_r;
  uScreen::MouseOff();
  uptcgraph::SetColor(uptcgraph::White);
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, 1);
  uptcgraph::SetFillStyle(uptcgraph::SolidFill, 0);
  uptcgraph::Bar(5, 100, wi + 11, 112);
  uptcgraph::Rectangle(5, 100, wi + 11, 112);
  uptcgraph::SetTextJustify(0, 2);
  uptcgraph::OutTextXY(10, 102, title);
  uScreen::ChooseMenu(8, 124, 10, 8 + wi, he, uptcgraph::White, uptcgraph::White, val, false, false, -1);
  uScreen::NewMenu();
  if (uScreen::v.MenuKey != 27) {
    SimpleListbox_r = uScreen::v.MenuValue;
  } else {
    SimpleListbox_r = -1;
  }
  uVPA2::DrawMap(true);
  uScreen::MouseOn();
  return SimpleListbox_r;
}

rt::PStr<15> itoa(i32 L) {
  rt::PStr<15> s;
  rt::PStr<15> itoa_r;
  rt::str(rt::fi(L), s);
  rt::sassign(itoa_r, rt::sv(s));
  return itoa_r;
}

// Open a (specification) file. Check game dir first, then
// current directory. In PCC, this also tries the resource file.
void OpenFile(const rt::PStr<15>& Name, i16 ResID) {
  uVPACC::TDosStream* PS;
  PS = rt::newo<uVPACC::TDosStream>([&](auto* o_) { o_->Init(rt::cat(rt::sv(uVPAData::c.addir), rt::sv(Name)), uVPACC::stOpenRead); });
  if (rt::nn(PS)->status != 0) {
    rt::delo(PS, [&](auto* o_) { o_->Done(); });
    PS = rt::newo<uVPACC::TDosStream>([&](auto* o_) { o_->Init(rt::PStr<255>(rt::sv(Name)), uVPACC::stOpenRead); });
    if (rt::nn(PS)->status != 0) {
      rt::delo(PS, [&](auto* o_) { o_->Done(); });
      if (ResID != 0) {
        rt::writeln(rt::Output, {rt::fs(rt::lit("\015\012Can't read file ")), rt::fs(rt::sv(Name))});
        rt::halt(0);
      }
      PS = nullptr;
    } else {
      rt::writeln(rt::Output, {rt::fs(rt::lit("Reading ")), rt::fs(rt::sv(Name)), rt::fs(rt::lit("..."))});
    }
  } else {
    rt::writeln(rt::Output, {rt::fs(rt::lit("Reading ")), rt::fs(rt::sv(uVPAData::c.addir)), rt::fs(rt::sv(Name)), rt::fs(rt::lit("..."))});
  }
  uVPACC::v.ofStream = PS;
}

// Close file opened with last OpenFile
void CloseFile() {
  if (uVPACC::v.ofStream != nullptr) {
    rt::delo(uVPACC::v.ofStream, [&](auto* o_) { o_->Done(); });
  }
  uVPACC::v.ofStream = nullptr;
}

void init_() {
}

void fini_() {
}
void reset_() {
  rt::reinit(v);
  rt::reinit(c);
}
}}
