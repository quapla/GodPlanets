// Part of GodPlanets. First version translated from vpa64/src/cc/msgwin.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// ---------------------------------------------------------------------------
// P l a n e t s   C o m m a n d   C e n t e r
// 1995-2002 by Streu
// ---------------------------------------------------------------------------
// M e s s a g e b o x e s
// ---------------------------------------------------------------------------
#pragma once
#include "rt.h"
namespace GodPlanet {
namespace uMsgWin {
struct TChar;
using PChar = uMsgWin::TChar*;
#pragma pack(push,1)
struct TChar {
  u16 Len;
  rt::Arr<Char,0,1023> Text;
};
#pragma pack(pop)
static_assert(sizeof(TChar)==1026);
using MStr63 = rt::PStr<63>;
void AddStr(uMsgWin::TChar* PC, const rt::PStr<255>& S);
i16 CountLines(i16 Width, uMsgWin::TChar* Text);
void OutFormatted(i16 X, i16 Y, i16 dy, i16 Width, uMsgWin::TChar* Text);
void OutFormattedStr(i16 X, i16 Y, i16 dy, i16 Width, const rt::PStr<255>& S);
void NMessageBox(const rt::PStr<255>& Text, rt::PStr<63> Title);
Bool NYesNo(const rt::PStr<255>& Text, rt::PStr<63> Title);
i16 NYesNoCancel(const rt::PStr<255>& Text, rt::PStr<63> Title);
i16 NMessageDlg(const rt::PStr<255>& Text, const rt::PStr<255>& Title, rt::PStr<63> Buttons);
void NMemError();
void Warning(const rt::PStr<255>& S);
Char ReadkeyUC();
#pragma pack(push,1)
struct C_ {
  rt::PStr<255> LastWarn = {};
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
