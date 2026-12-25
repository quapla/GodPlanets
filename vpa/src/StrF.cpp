// Part of GodPlanets. First version translated from vpa64/src/unit/strf.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include "StrF.h"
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
namespace uStrF {
C_ c;

void LTrim(rt::PStr<255>& s) {
  while (rt::as<u8>(s) > 0 && rt::in(s[1], {{' ',' '}, {0x09,0x09}})) {
    rt::del(s, 1, 1);
  }
}

void RTrim(rt::PStr<255>& s) {
  while (rt::as<u8>(s) > 0 && rt::in(s[rt::as<u8>(s)], {{' ',' '}, {0x09,0x09}})) {
    --rt::as<u8>(s);
  }
}

void Trim(rt::PStr<255>& s) {
  uStrF::RTrim(s);
  uStrF::LTrim(s);
}

rt::PStr<255> ITrim(rt::PStr<255> s) {
  rt::PStr<255> ITrim_r;
  uStrF::Trim(s);
  rt::sassign(ITrim_r, rt::sv(s));
  return ITrim_r;
}

u8 RLen(rt::PStr<255> s) {
  u8 RLen_r;
  uStrF::RTrim(s);
  RLen_r = rt::as<u8>(s);
  return RLen_r;
}

void LPad(rt::PStr<255>& s, u8 l) {
  while (rt::as<u8>(s) < l) {
    rt::sassign(s, rt::cat(rt::lit(" "), rt::sv(s)));
  }
}

void RPad(rt::PStr<255>& s, u8 l) {
  while (rt::as<u8>(s) < l) {
    rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" ")));
  }
}

void Upper(rt::PStr<255>& s) {
  u8 i;
  for (rt::Up f1(i, 1, rt::as<u8>(s)); f1.go; f1.next()) {
    s[i] = uStrF::c.UChr[(u8)s[i]];
  }
}

void Lower(rt::PStr<255>& s) {
  u8 i;
  for (rt::Up f2(i, 1, rt::as<u8>(s)); f2.go; f2.next()) {
    s[i] = uStrF::c.LChr[(u8)s[i]];
  }
}

void Capitalize(rt::PStr<255>& s) {
  u8 i;
  i = 1;
  while (i <= rt::as<u8>(s)) {
    while (i <= rt::as<u8>(s) && rt::in(s[i], {{' ',' '}, {0x09,0x09}})) {
      ++i;
    }
    s[i] = uStrF::c.UChr[(u8)s[i]];
    ++i;
    while (i <= rt::as<u8>(s) && !rt::in(s[i], {{' ',' '}, {0x09,0x09}})) {
      s[i] = uStrF::c.LChr[(u8)s[i]];
      ++i;
    }
  }
}

void ProcessTabs(rt::PStr<255>& s) {
  u8 i;
  rt::PStr<9> s1;
  i = rt::pos(rt::lit("\011"), rt::sv(s));
  while (i != 0) {
    rt::as<u8>(s1[0]) = 9 - (i & 7);
    rt::fill(&s1[1], (u8)s1[0], ' ');
    rt::sassign(s, rt::cat(rt::sv(rt::copy(rt::sv(s), 1, i - 1)), rt::sv(s1), rt::sv(rt::copy(rt::sv(s), i + 1, 255))));
    i = rt::pos(rt::lit("\011"), rt::sv(s));
  }
}

i32 Value(rt::PStr<20> s) {
  i16 a;
  i32 l;
  i32 Value_r;
  uStrF::Trim(rt::as<rt::PStr<255>>(s));
  uStrF::Upper(rt::as<rt::PStr<255>>(s));
  rt::as<u8>(a) = 1;
  if (rt::as<u8>(s) > 1 && rt::in(s[1], {{'-','-'}, {'$','$'}})) {
    ++rt::as<u8>(a);
  }
  while (rt::as<u8>(a) <= rt::as<u8>(s) && (rt::in(s[rt::as<u8>(a)], {{'0','9'}}) || (s[1] == '$' && rt::in(s[rt::as<u8>(a)], {{'A','F'}})))) {
    ++rt::as<u8>(a);
  }
  rt::as<u8>(s) = rt::as<u8>(a) - 1;
  rt::val(rt::sv(s), l, a);
  Value_r = l;
  return Value_r;
}

rt::PStr<20> NStr(i32 a) {
  rt::PStr<20> s;
  rt::PStr<20> NStr_r;
  if (a == 0) {
    s.len = 0;
  } else {
    rt::str(rt::fi(a), s);
  }
  rt::sassign(NStr_r, rt::sv(s));
  return NStr_r;
}

rt::PStr<20> NStr0(i32 a) {
  rt::PStr<20> s;
  rt::PStr<20> NStr0_r;
  if (a == 0) {
    rt::sassign(s, rt::lit("0"));
  } else {
    rt::str(rt::fi(a), s);
  }
  rt::sassign(NStr0_r, rt::sv(s));
  return NStr0_r;
}

rt::PStr<20> NStr0Pad(i32 a, u8 b) {
  rt::PStr<20> s;
  rt::PStr<20> NStr0Pad_r;
  if (a == 0) {
    rt::sassign(s, rt::lit("0"));
  } else {
    rt::str(rt::fi(a), s);
  }
  uStrF::LPad(rt::as<rt::PStr<255>>(s), b);
  rt::sassign(NStr0Pad_r, rt::sv(s));
  return NStr0Pad_r;
}

rt::PStr<20> NStr00(i32 a, rt::PStr<20> s0) {
  rt::PStr<20> s;
  rt::PStr<20> NStr00_r;
  if (a == 0) {
    rt::sassign(s, rt::sv(s0));
  } else {
    rt::str(rt::fi(a), s);
  }
  rt::sassign(NStr00_r, rt::sv(s));
  return NStr00_r;
}

rt::PStr<20> NSStr(i32 a) {
  rt::PStr<20> s;
  rt::PStr<20> NSStr_r;
  rt::sassign(s, rt::sv(uStrF::NStr0(a)));
  if (a >= 0) {
    rt::sassign(s, rt::cat(rt::lit("+"), rt::sv(s)));
  }
  rt::sassign(NSStr_r, rt::sv(s));
  return NSStr_r;
}

rt::PStr<20> NStrMax(i32 a, u8 n, Char c_) {
  rt::PStr<20> s;
  rt::PStr<20> NStrMax_r;
  rt::str(rt::fi(a, n), s);
  if (rt::as<u8>(s) > n) {
    rt::as<u8>(s) = 0;
    while (rt::as<u8>(s) < n) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::chs(c_)));
    }
  }
  rt::sassign(NStrMax_r, rt::sv(s));
  return NStrMax_r;
}

rt::PStr<20> NStrDiff(i32 a, u8 n) {
  rt::PStr<20> s;
  Char c_;
  rt::PStr<20> NStrDiff_r;
  rt::as<u8>(s) = 0;
  if (a != 0) {
    if (a > 0) {
      c_ = '+';
    } else {
      c_ = '-';
    }
    rt::sassign(s, rt::sv(uStrF::NStrMax(rt::abs32(a), n, c_)));
    uStrF::LTrim(rt::as<rt::PStr<255>>(s));
    rt::sassign(s, rt::cat(rt::lit("("), rt::chs(c_), rt::sv(s), rt::lit(")")));
  }
  uStrF::RPad(rt::as<rt::PStr<255>>(s), n + 3);
  rt::sassign(NStrDiff_r, rt::sv(s));
  return NStrDiff_r;
}

rt::PStr<20> Proper(u8 n, rt::PStr<20> s) {
  rt::PStr<20> Proper_r;
  while (rt::as<u8>(s) > 0 && rt::in(s[rt::as<u8>(s)], {{' ',' '}, {0x09,0x09}})) {
    --rt::as<u8>(s);
  }
  if (n != 1) {
    rt::sassign(s, rt::cat(rt::sv(s), rt::lit("s")));
  }
  rt::sassign(Proper_r, rt::sv(s));
  return Proper_r;
}

rt::PStr<20> LeftWord(rt::PStr<255> s) {
  u8 i;
  rt::PStr<20> a;
  rt::PStr<20> LeftWord_r;
  uStrF::LTrim(s);
  a.len = 0;
  i = 1;
  while (i <= rt::as<u8>(s) && !rt::in(s[i], {{' ',' '}, {0x09,0x09}})) {
    rt::sassign(a, rt::cat(rt::sv(a), rt::chs(s[i])));
    ++i;
  }
  rt::sassign(LeftWord_r, rt::sv(a));
  return LeftWord_r;
}

Char Parse(rt::PStr<255>& s, rt::PStr<255>& s1, rt::PStr<20> delim) {
  u8 i;
  Bool ddel;
  Char Parse_r;
  uStrF::LTrim(s);
  // erase spaces and tabs at the beginning of s
  rt::as<u8>(s1) = 0;
  i = 1;
  do {
    while (i <= rt::as<u8>(s) && rt::pos(rt::chs(s[i]), rt::sv(delim)) == 0) {
      rt::sassign(s1, rt::cat(rt::sv(s1), rt::chs(s[i])));
      ++i;
    }
    ddel = i < rt::as<u8>(s) && !rt::in(s[i], {{' ',' '}, {0x09,0x09}}) && s[i] == s[i + 1];
    if (ddel) {
      rt::sassign(s1, rt::cat(rt::sv(s1), rt::chs(s[i])));
      i += 2;
    }
  } while (!!ddel);
  if (i > rt::as<u8>(s)) {
    Parse_r = 0x00;
  } else {
    Parse_r = s[i];
  }
  // returns delimiter or #0 if eol
  rt::del(s, 1, i);
  return Parse_r;
}

void StrSubst(rt::PStr<255>& s, rt::PStr<20> a, rt::PStr<20> b) {
  i16 k;
  i16 k0;
  k0 = 0;
  do {
    k = rt::pos(rt::sv(a), rt::sv(rt::copy(rt::sv(s), k0 + 1, 255)));
    if (k != 0) {
      rt::sassign(s, rt::cat(rt::sv(rt::copy(rt::sv(s), 1, k0 + k - 1)), rt::sv(b), rt::sv(rt::copy(rt::sv(s), k0 + k + rt::as<u8>(a), 255))));
    }
    k0 = k + rt::as<u8>(b) - 1;
  } while (!(k == 0 || k > rt::as<u8>(s)));
}

Bool StrCmp(rt::PStr<40> s1, rt::PStr<40> s2, u8 l) {
  u8 i;
  Bool StrCmp_r;
  if (rt::as<u8>(s1) < l || rt::as<u8>(s2) < l) {
    StrCmp_r = false;
    return StrCmp_r;
  }
  StrCmp_r = true;
  for (rt::Up f3(i, 1, l); f3.go; f3.next()) {
    if (uStrF::c.UChr[(u8)s1[i]] != uStrF::c.UChr[(u8)s2[i]]) {
      StrCmp_r = false;
      break;
    }
  }
  return StrCmp_r;
}

u8 PosInStr(rt::PStr<255>& s1, rt::PStr<255>& s2) {
  u8 i;
  u8 j;
  Char c1;
  Bool found;
  u8 PosInStr_r;
  PosInStr_r = 0;
  if (rt::as<u8>(s1) == 0 || rt::as<u8>(s1) > rt::as<u8>(s2)) {
    return PosInStr_r;
  }
  c1 = uStrF::c.UChr[(u8)s1[1]];
  for (rt::Up f4(i, 1, rt::as<u8>(s2)); f4.go; f4.next()) {
    if (uStrF::c.UChr[(u8)s2[i]] == c1) {
      found = true;
      for (rt::Up f5(j, 1, rt::as<u8>(s1) - 1); f5.go; f5.next()) {
        if (uStrF::c.UChr[(u8)s2[i + j]] != uStrF::c.UChr[(u8)s1[1 + j]]) {
          found = false;
          break;
        }
      }
      if (found) {
        PosInStr_r = i;
        return PosInStr_r;
      }
    }
  }
  return PosInStr_r;
}

u16 ItemPos(rt::PStr<255>& s1, void* s) {
  Char* p;
  u16 n;
  u16 i;
  u16 l;
  u16 ItemPos_r;
  p = (Char*)s;
  n = 0;
  l = s1.len;
  do {
    i = 0;
    while (i < l && (*rt::nn(p)) != ' ' && (*rt::nn(p)) == s1[i + 1]) {
      ++p;
      ++i;
    }
    if (i == l && (*rt::nn(p)) == ' ') {
      ItemPos_r = n;
      return ItemPos_r;
    }
    while ((*rt::nn(p)) != ' ') {
      ++p;
    }
    ++p;
    ++n;
  } while (!((*rt::nn(p)) == ' '));
  ItemPos_r = n;
  return ItemPos_r;
}

void ItemStr(void* s, u16 n, rt::PStr<255>& s1) {
  Char* p;
  u8 l;
  p = (Char*)s;
  while (n != 0) {
    while ((*rt::nn(p)) != ' ') {
      ++p;
    }
    ++p;
    --n;
  }
  l = 0;
  while ((*rt::nn(p)) != ' ') {
    ++l;
    s1[l] = (*rt::nn(p));
    ++p;
  }
  s1[0] = (Char)l;
}

void init_() {
}

void fini_() {
}
void reset_() {
  rt::reinit(c);
}
}}
