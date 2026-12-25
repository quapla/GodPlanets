// Part of GodPlanets. First version translated from vpa64/src/vhlp/vhlp.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include "VHLP.h"
#include "gp_screen.h"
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
#include "VPA.h"
#include "VPA2.h"
#include "VPA3.h"
#include "VPA4.h"
#include "VPACC.h"
#include "VPAData.h"
#include "VPAExit.h"
#include "VPAInit.h"
namespace GodPlanet {
namespace uVHLP {
C_ c;
void HelpOutText(i16 x, i16 y, const rt::PStr<255>& s);
#pragma pack(push,1)
struct PC {
  rt::Arr<rt::Arr<u8,0,7>,128,255> CyrFont8 = {{{{14, 30, 54, 102, 254, 198, 198, 0}}, {{252, 192, 192, 252, 198, 198, 252, 0}}, {{248, 204, 204, 252, 198, 198, 252, 0}}, 
        {{252, 192, 192, 192, 192, 192, 192, 0}}, {{126, 102, 102, 102, 102, 102, 255, 195}}, {{252, 192, 192, 248, 192, 192, 254, 0}}, 
        {{219, 219, 126, 24, 126, 219, 219, 0}}, {{60, 102, 6, 60, 6, 198, 124, 0}}, {{198, 198, 206, 222, 246, 230, 198, 0}}, 
        {{214, 198, 206, 222, 246, 230, 198, 0}}, {{198, 204, 216, 248, 204, 198, 198, 0}}, {{6, 14, 30, 54, 102, 198, 198, 0}}, 
        {{198, 238, 254, 214, 198, 198, 198, 0}}, {{198, 198, 198, 254, 198, 198, 198, 0}}, {{124, 198, 198, 198, 198, 198, 124, 0}}, 
        {{254, 198, 198, 198, 198, 198, 198, 0}}, {{252, 198, 198, 252, 192, 192, 192, 0}}, {{124, 198, 192, 192, 192, 198, 124, 0}}, 
        {{252, 48, 48, 48, 48, 48, 48, 0}}, {{198, 198, 198, 126, 6, 198, 124, 0}}, {{24, 126, 219, 219, 219, 126, 24, 0}}, 
        {{195, 102, 60, 24, 60, 102, 195, 0}}, {{204, 204, 204, 204, 204, 204, 254, 6}}, {{198, 198, 198, 126, 6, 6, 6, 0}}, 
        {{214, 214, 214, 214, 214, 214, 254, 0}}, {{214, 214, 214, 214, 214, 214, 255, 3}}, {{240, 48, 48, 62, 51, 51, 62, 0}}, 
        {{194, 194, 194, 242, 218, 218, 242, 0}}, {{192, 192, 192, 252, 198, 198, 252, 0}}, {{124, 198, 6, 30, 6, 198, 124, 0}}, 
        {{206, 219, 219, 251, 219, 219, 206, 0}}, {{126, 198, 198, 126, 54, 102, 198, 0}}, {{0, 0, 120, 12, 124, 204, 126, 0}}, 
        {{4, 120, 192, 248, 204, 204, 120, 0}}, {{0, 0, 248, 204, 248, 198, 252, 0}}, {{0, 0, 252, 192, 192, 192, 192, 0}}, 
        {{0, 0, 126, 102, 102, 102, 255, 195}}, {{0, 0, 120, 204, 252, 192, 124, 0}}, {{0, 0, 219, 126, 24, 126, 219, 0}}, {{0, 0, 120, 204, 24, 204, 120, 0}}, 
        {{0, 0, 204, 204, 220, 236, 204, 0}}, {{48, 0, 204, 204, 220, 236, 204, 0}}, {{0, 0, 204, 216, 240, 204, 204, 0}}, {{0, 0, 14, 30, 54, 102, 198, 0}}, 
        {{0, 0, 198, 238, 214, 198, 198, 0}}, {{0, 0, 204, 204, 252, 204, 204, 0}}, {{0, 0, 120, 204, 204, 204, 120, 0}}, {{0, 0, 252, 204, 204, 204, 204, 0}}, 
        {{34, 136, 34, 136, 34, 136, 34, 136}}, {{85, 170, 85, 170, 85, 170, 85, 170}}, {{219, 119, 219, 238, 219, 119, 219, 238}}, 
        {{16, 16, 16, 16, 16, 16, 16, 16}}, {{16, 16, 16, 16, 240, 16, 16, 16}}, {{16, 16, 240, 16, 240, 16, 16, 16}}, {{20, 20, 20, 20, 244, 20, 20, 20}}, 
        {{0, 0, 0, 0, 252, 20, 20, 20}}, {{0, 0, 240, 16, 240, 16, 16, 16}}, {{20, 20, 244, 4, 244, 20, 20, 20}}, {{20, 20, 20, 20, 20, 20, 20, 20}}, 
        {{0, 0, 252, 4, 244, 20, 20, 20}}, {{20, 20, 244, 4, 252, 0, 0, 0}}, {{20, 20, 20, 20, 252, 0, 0, 0}}, {{16, 16, 240, 16, 240, 0, 0, 0}}, 
        {{0, 0, 0, 0, 240, 16, 16, 16}}, {{16, 16, 16, 16, 31, 0, 0, 0}}, {{16, 16, 16, 16, 255, 0, 0, 0}}, {{0, 0, 0, 0, 255, 16, 16, 16}}, 
        {{16, 16, 16, 16, 31, 16, 16, 16}}, {{0, 0, 0, 0, 255, 0, 0, 0}}, {{16, 16, 16, 16, 255, 16, 16, 16}}, {{16, 16, 31, 16, 31, 16, 16, 16}}, 
        {{20, 20, 20, 20, 23, 20, 20, 20}}, {{20, 20, 23, 16, 31, 0, 0, 0}}, {{0, 0, 31, 16, 23, 20, 20, 20}}, {{20, 20, 247, 0, 255, 0, 0, 0}}, 
        {{0, 0, 255, 0, 247, 20, 20, 20}}, {{20, 20, 23, 16, 23, 20, 20, 20}}, {{0, 0, 255, 0, 255, 0, 0, 0}}, {{20, 20, 247, 0, 247, 20, 20, 20}}, 
        {{16, 16, 255, 0, 255, 0, 0, 0}}, {{20, 20, 20, 20, 255, 0, 0, 0}}, {{0, 0, 255, 0, 255, 16, 16, 16}}, {{0, 0, 0, 0, 255, 20, 20, 20}}, 
        {{20, 20, 20, 20, 31, 0, 0, 0}}, {{16, 16, 31, 16, 31, 0, 0, 0}}, {{0, 0, 31, 16, 31, 16, 16, 16}}, {{0, 0, 0, 0, 31, 20, 20, 20}}, 
        {{20, 20, 20, 20, 255, 20, 20, 20}}, {{16, 16, 255, 16, 255, 16, 16, 16}}, {{16, 16, 16, 16, 240, 0, 0, 0}}, {{0, 0, 0, 0, 31, 16, 16, 16}}, 
        {{255, 255, 255, 255, 255, 255, 255, 255}}, {{0, 0, 0, 0, 255, 255, 255, 255}}, {{240, 240, 240, 240, 240, 240, 240, 240}}, 
        {{15, 15, 15, 15, 15, 15, 15, 15}}, {{255, 255, 255, 255, 0, 0, 0, 0}}, {{0, 0, 248, 204, 204, 248, 192, 192}}, {{0, 0, 120, 204, 192, 204, 120, 0}}, 
        {{0, 0, 252, 48, 48, 48, 48, 0}}, {{0, 0, 204, 204, 124, 12, 204, 120}}, {{0, 24, 126, 219, 219, 126, 24, 24}}, {{0, 0, 198, 108, 56, 108, 198, 0}}, 
        {{0, 0, 204, 204, 204, 204, 254, 6}}, {{0, 0, 204, 204, 124, 12, 12, 0}}, {{0, 0, 214, 214, 214, 214, 254, 0}}, {{0, 0, 214, 214, 214, 214, 255, 3}}, 
        {{0, 0, 240, 48, 62, 51, 62, 0}}, {{0, 0, 194, 194, 242, 218, 242, 0}}, {{0, 0, 192, 192, 248, 204, 248, 0}}, {{0, 0, 124, 198, 30, 198, 124, 0}}, 
        {{0, 0, 206, 219, 251, 219, 206, 0}}, {{0, 0, 124, 204, 124, 108, 204, 0}}, {{108, 252, 192, 192, 248, 192, 192, 254}}, 
        {{108, 0, 120, 204, 252, 192, 124, 0}}, {{96, 48, 24, 48, 96, 0, 120, 0}}, {{24, 48, 96, 48, 24, 0, 120, 0}}, {{8, 20, 16, 16, 16, 16, 16, 16}}, 
        {{16, 16, 16, 16, 16, 80, 32, 0}}, {{48, 48, 0, 252, 0, 48, 48, 0}}, {{0, 0, 100, 152, 0, 100, 152, 0}}, {{96, 144, 144, 96, 0, 0, 0, 0}}, 
        {{0, 0, 0, 48, 48, 0, 0, 0}}, {{0, 0, 0, 0, 48, 0, 0, 0}}, {{31, 16, 16, 144, 80, 48, 16, 0}}, {{160, 208, 144, 144, 144, 0, 0, 0}}, 
        {{96, 144, 32, 64, 240, 0, 0, 0}}, {{0, 0, 60, 60, 60, 60, 0, 0}}, {{0, 0, 0, 0, 0, 0, 0, 0}}}};
};
#pragma pack(pop)
static PC pc;

// 4.1.71: like OutTextXY, but codes 128-255 come from CyrFont8
void HelpOutText(i16 x, i16 y, const rt::PStr<255>& s) {
  i16 i;
  i16 j;
  i16 r;
  i16 b;
  u16 col;
  u8 row;
  col = uptcgraph::GetColor();
  i = 1;
  while (i <= s.len) {
    if (s[i] < 0x80) {
      j = i;
      while (j <= s.len && s[j] < 0x80) {
        ++j;
      }
      uptcgraph::OutTextXY(x + (i - 1) * 8, y, rt::copy(rt::sv(s), i, j - i));
      i = j;
    } else {
      for (rt::Up f1(r, 0, 7); f1.go; f1.next()) {
        row = uVHLP::pc.CyrFont8[s[i]][r];
        if (row != 0) {
          for (rt::Up f2(b, 0, 7); f2.go; f2.next()) {
            if ((row & rt::shrs(128, b)) != 0) {
              uptcgraph::PutPixel(x + (i - 1) * 8 + b, y + r, col);
            }
          }
        }
      }
      ++i;
    }
  }
}

void ShowHelp(rt::File& f, i16 pageid) {
  uVHLP::VDRec vd;
  uVHLP::VHRec vh;
  rt::PStr<255> s;
  i16 r;
  i16 x2;
  i16 y2;
  rt::Arr<rt::Arr<i16,1,2>,1,100> keys;
  u8 nkeys;
  u8 k;
  u16 ch;
  if (!scr::onpage && scr::SMX < 479) {
    uptcgraph::ClearDevice();
  }
  i16 ox = scr::onpage ? 80 : (scr::SMX - 479) / 2;   // the pages are 480 dots wide
  if (pageid == -1) {
    return;
  }
  do {
    if (pageid != -1) {
      if (pageid >= 40 && pageid <= 42) {                  // 1.0.25: friendly codes: 40 THost, 43 PHost, 46 planets.nu
        pageid += uVPAData::v.Addon.NU ? 6 : uVPAData::c.PHOST ? 3 : 0;
      }
      rt::seek(f, uVHLP::VHDoffs);
      do {
        rt::blockread(f, &vd, (int)sizeof(uVHLP::VDRec));
      } while (!((rt::eof(f) || vd.id == -1) || vd.id == pageid));
      if (vd.id != pageid) {
        return;
      }
      nkeys = 0;
      rt::seek(f, vd.ofs);
      uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Black);
      uptcgraph::Bar(0, 0, scr::onpage ? scr::SRX : scr::SMX, 479);
      while (!rt::eof(f) && rt::filepos(f) < (i64)vd.ofs + vd.len) {
        rt::blockread(f, &vh, (int)sizeof(uVHLP::VHRec));
        switch (vh.t) {
        case '$': {
          // hotkey
          ++nkeys;
          keys[nkeys][1] = vh.x;
          keys[nkeys][2] = vh.y;
          break;
        }
        case 'C': {
          // C
          rt::blockread(f, &r, 2);
          uptcgraph::SetColor(vh.c_);
          uptcgraph::Circle(ox + vh.x, vh.y, r);
          break;
        }
        case 'L': {
          // L
          rt::blockread(f, &x2, 2);
          rt::blockread(f, &y2, 2);
          uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
          uptcgraph::SetColor(vh.c_);
          uptcgraph::Line(ox + vh.x, vh.y, ox + x2, y2);
          break;
        }
        case 'F': {
          // F
          rt::blockread(f, &x2, 2);
          rt::blockread(f, &y2, 2);
          uptcgraph::SetFillStyle(uptcgraph::SolidFill, vh.c_);
          uptcgraph::Bar(ox + vh.x, vh.y, ox + x2, y2);
          break;
        }
        case 'R': {
          // R
          rt::blockread(f, &x2, 2);
          rt::blockread(f, &y2, 2);
          uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
          uptcgraph::SetColor(vh.c_);
          uptcgraph::Rectangle(ox + vh.x, vh.y, ox + x2, y2);
          break;
        }
        default: {
          {
            // T
            rt::blockread(f, &rt::as<u8>(s), 1);
            rt::blockread(f, &s[1], rt::as<u8>(s));
            uptcgraph::SetColor(vh.c_);
            uVHLP::HelpOutText(ox + vh.x, vh.y, s);
          }
          break;
        }
        }
      }
    }
    ch = uKeyboard::ReadKey();
    pageid = -1;
    for (rt::Up f3(k, 1, nkeys); f3.go; f3.next()) {
      if (ch == (u16)keys[k][1]) {
        pageid = keys[k][2];
        break;
      }
    }
  } while (!(ch == 27));
}

void init_() {
}

void fini_() {
}
void reset_() {
  rt::reinit(c);
  rt::reinit(pc);
}
}}
