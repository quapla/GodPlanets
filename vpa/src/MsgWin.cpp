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
#include "MsgWin.h"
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
namespace uMsgWin {
C_ c;
rt::PStr<255> Hack(rt::PStr<255> s);

// Read a character, upcase it
Char ReadkeyUC() {
  Char ReadkeyUC_r;
  ReadkeyUC_r = rt::upcase((Char)(u8)(uKeyboard::ReadKey()));
  return ReadkeyUC_r;
}

// Append string S to long string PC
void AddStr(uMsgWin::TChar* PC, const rt::PStr<255>& S) {
  i16 i;
  i16 L;
  if (rt::empty(S)) {
    return;
  }
  i = 1024 - rt::nn(PC)->Len;
  L = S.len;
  if (L > i) {
    L = i;
  }
  rt::move(&S[1], &rt::nn(PC)->Text[rt::nn(PC)->Len], L);
  rt::nn(PC)->Len += L;
}

// Format TEXT to WIDTH pixels width; count lines
i16 CountLines(i16 Width, uMsgWin::TChar* Text) {
  i16 LastTW;
  i16 i;
  i16 Wi;
  i16 Lines;
  Char C_;
  i16 CountLines_r;
  Lines = 1;
  i = 0;
  Wi = 0;
  LastTW = 0;
  do {
    C_ = rt::nn(Text)->Text[i];
    ++i;
    if (C_ == 0x0D) {
      ++Lines;
      Wi = 0;
      LastTW = 0;
    } else {
      Wi += uptcgraph::TextWidth(rt::PStr<255>(rt::chs(C_)));
      if (C_ == ' ') {
        LastTW = Wi;
      }
      if (Wi > Width) {
        if (LastTW == 0) {
          Wi = 0;
        } else {
          Wi -= LastTW;
          LastTW = 0;
        }
        ++Lines;
      }
    }
  } while (!(i >= rt::nn(Text)->Len));
  CountLines_r = Lines;
  return CountLines_r;
}

// Output text, formatted.
// X,Y    origin
// dy     line height
// width  formatting width
void OutFormatted(i16 X, i16 Y, i16 dy, i16 Width, uMsgWin::TChar* Text) {
  i16 LastSpace;
  i16 LastTW;
  i16 i;
  i16 j;
  i16 Wi;
  i16 Lines;
  Char C_;
  rt::PStr<255> S;
  if (rt::nn(Text)->Len == 0) {
    return;
  }
  Lines = 0;
  i = 0;
  Wi = 0;
  LastSpace = 0;
  // Index in S
  LastTW = 0;
  S.len = 0;
  do {
    C_ = rt::nn(Text)->Text[i];
    ++i;
    if (C_ != 0x0D) {
      Wi += uptcgraph::TextWidth(rt::PStr<255>(rt::chs(C_)));
      uVPACC::CatChar(S, C_);
      // S:=S+C;
      if (C_ == ' ') {
        LastSpace = S.len;
        LastTW = Wi;
      }
    }
    if (Wi > Width || C_ == 0x0D) {
      if (LastTW == 0 || C_ == 0x0D) {
        uptcgraph::OutTextXY(X, Y, S);
        Wi = 0;
        S.len = 0;
        LastSpace = 0;
        LastTW = 0;
      } else {
        Wi -= LastTW;
        uptcgraph::OutTextXY(X, Y, rt::copy(rt::sv(S), 1, LastSpace));
        rt::del(S, 1, LastSpace);
        LastSpace = 0;
        LastTW = 0;
      }
      ++Lines;
      Y += dy;
    }
  } while (!(i >= rt::nn(Text)->Len));
  uptcgraph::OutTextXY(X, Y, S);
}

// Like OutFormatted; shortcut for TP strings
void OutFormattedStr(i16 X, i16 Y, i16 dy, i16 Width, const rt::PStr<255>& S) {
  uMsgWin::TChar T;
  T.Len = 0;
  uMsgWin::AddStr(&T, S);
  uMsgWin::OutFormatted(X, Y, dy, Width, &T);
}

// *** CTextWindow class *****************************************************
// *** Main Entry Points *****************************************************
rt::PStr<255> Hack(rt::PStr<255> s) {
  i16 i;
  rt::PStr<255> Hack_r;
  for (rt::Down f1(i, s.len, 1); f1.go; f1.next()) {
    if (s[i] == 0x0D && (i == s.len || s[i + 1] != 0x0A)) {
      rt::ins(rt::lit("\012"), s, i);
    }
  }
  rt::sassign(Hack_r, rt::sv(s));
  return Hack_r;
}

// Message box. Equivalent to CCScript `MessageBox' command.
// This one can be called to report memory shortage, hence the
// unconventional widget handling.
void NMessageBox(const rt::PStr<255>& Text, rt::PStr<63> Title) {
  i16 w;
  uMsgWin::TChar p;
  if (rt::empty(Title)) {
    rt::sassign(Title, rt::lit("Error"));
  }
  if (!rt::as<Bool>(uScreen::c.GrMode)) {
    rt::writeln(rt::Output, {rt::fs(rt::sv(Title)), rt::fs(rt::sv(uVPACC::c.ColonSP)), rt::fs(rt::sv(uMsgWin::Hack(Text)))});
    return;
  }
  uMsgWin::NMessageDlg(Text, rt::PStr<255>(rt::sv(Title)), rt::PStr<63>(rt::lit("OK")));
}

// Message box with multiple buttons. Equivalen to CCScript `UI.Message'.
i16 NMessageDlg(const rt::PStr<255>& Text, const rt::PStr<255>& Title, rt::PStr<63> Buttons) {
  constexpr int MAX = 10;
  i16 i;
  i16 nbuttons;
  i16 w;
  i16 x;
  i16 bwi;
  i16 nlines;
  i16 y;
  i16 y2;
  Char c_;
  rt::Arr<rt::PStr<15>,1,10> btext;
  uMsgWin::TChar p;
  i16 NMessageDlg_r;
  // --- Split button string into individual texts ---
  nbuttons = 0;
  do {
    uVPACC::Strip1(rt::as<rt::PStr<255>>(Buttons));
    i = rt::pos(rt::lit(" "), rt::sv(Buttons));
    if (i == 0) {
      i = Buttons.len + 1;
    }
    if (i == 1) {
      goto L_break;
    }
    if (nbuttons < MAX) {
      ++nbuttons;
      rt::sassign(btext[nbuttons], rt::sv(rt::copy(rt::sv(Buttons), 1, i - 1)));
    }
    rt::del(Buttons, 1, i);
  } while (true);
  L_break:;
  if (nbuttons == 0) {
    NMessageDlg_r = 0;
    return NMessageDlg_r;
  }
  // --- Textmode Version ---
  if (!rt::as<Bool>(uScreen::c.GrMode)) {
    rt::write(rt::Output, {rt::fs(rt::sv(Title)), rt::fs(rt::sv(uVPACC::c.ColonSP)), rt::fs(rt::sv(uMsgWin::Hack(Text))), rt::fs(rt::lit(" ("))});
    for (rt::Up f2(i, 1, nbuttons); f2.go; f2.next()) {
      if (i != 1) {
        rt::write(rt::Output, {rt::fs(rt::lit("/"))});
      }
      rt::write(rt::Output, {rt::fc(btext[i][1])});
    }
    rt::write(rt::Output, {rt::fs(rt::lit(") "))});
    do {
      c_ = uMsgWin::ReadkeyUC();
      if (c_ == 0x0D) {
        c_ = rt::upcase(btext[1][1]);
      } else if (c_ == 0x1B) {
        c_ = rt::upcase(btext[nbuttons][1]);
      }
      for (rt::Up f3(i, 1, nbuttons); f3.go; f3.next()) {
        if (c_ == rt::upcase(btext[i][1])) {
          rt::writeln(rt::Output, {rt::fc(c_)});
          NMessageDlg_r = i;
          return NMessageDlg_r;
        }
      }
    } while (true);
  }
  uScreen::MouseOff();
  p.Len = 0;
  uMsgWin::AddStr(&p, Text);
  nlines = uMsgWin::CountLines(320, &p);
  y = 240 - nlines * 5 - 15;
  y2 = y + nlines * 10 + 30;
  uptcgraph::SetFillStyle(uptcgraph::SolidFill, 0);
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, 1);
  uptcgraph::Bar(0, y, 340, y2);
  uptcgraph::SetColor(15);
  uptcgraph::Rectangle(0, y, 340, y2);
  uptcgraph::SetTextStyle(0, 0, 0);
  uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
  uptcgraph::OutTextXY(10, y + 2, Title);
  uptcgraph::SetColor(7);
  uMsgWin::OutFormatted(10, y + 12, 10, 320, &p);
  x = 10;
  for (rt::Up f4(i, 1, nbuttons); f4.go; f4.next()) {
    uptcgraph::SetColor(7);
    uptcgraph::OutTextXY(x, y2 - 12, rt::PStr<255>(rt::sv(btext[i])));
    uptcgraph::SetColor(15);
    uptcgraph::OutTextXY(x, y2 - 12, rt::PStr<255>(rt::chs(btext[i][1])));
    x += 8 * btext[i].len + 16;
  }
  do {
    c_ = uMsgWin::ReadkeyUC();
    if (c_ == 0x0D) {
      c_ = rt::upcase(btext[i][1]);
    } else if (c_ == 0x1B) {
      c_ = rt::upcase(btext[nbuttons][1]);
    }
    for (rt::Up f5(i, 1, nbuttons); f5.go; f5.next()) {
      if (c_ == rt::upcase(btext[i][1])) {
        uVPACC::RedrawScreen();
        NMessageDlg_r = i;
        uScreen::MouseOn();
        return NMessageDlg_r;
      }
    }
  } while (true);
  return NMessageDlg_r;
}

// Yes/No Dialog Shortcut
Bool NYesNo(const rt::PStr<255>& Text, rt::PStr<63> Title) {
  Bool NYesNo_r;
  NYesNo_r = uMsgWin::NMessageDlg(Text, rt::PStr<255>(rt::sv(Title)), rt::PStr<63>(rt::lit("Yes No"))) == 1;
  return NYesNo_r;
}

// Yes/No/Cancel Dialog Shortcut
i16 NYesNoCancel(const rt::PStr<255>& Text, rt::PStr<63> Title) {
  i16 NYesNoCancel_r;
  NYesNoCancel_r = uMsgWin::NMessageDlg(Text, rt::PStr<255>(rt::sv(Title)), rt::PStr<63>(rt::lit("Yes No Cancel")));
  return NYesNoCancel_r;
}

// Report memory shortage
void NMemError() {
  uMsgWin::NMessageBox(rt::PStr<255>(rt::sv(uVPACC::c.OutOfMemory)), rt::PStr<63>(rt::sv(uVPACC::c.Leerstring)));
  uVPACC::c.Error = true;
}

// Report a warning. Supresses duplicate warnings.
void Warning(const rt::PStr<255>& S) {
  if (rt::cmp(rt::sv(S), rt::sv(uMsgWin::c.LastWarn)) == 0) {
    return;
  }
  uMsgWin::NMessageBox(S, rt::PStr<63>(rt::lit("Warning")));
  rt::sassign(uMsgWin::c.LastWarn, rt::sv(S));
}

void init_() {
}

void fini_() {
}
void reset_() {
  rt::reinit(c);
}
}}
