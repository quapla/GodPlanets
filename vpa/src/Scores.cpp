// Part of GodPlanets. First version translated from vpa64/src/vpa/scores.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include "Scores.h"
#include <algorithm>
#include <array>
#include <ctime>
#include <string>
#include <vector>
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
namespace uScores {
struct TPProf;
struct TMsg;
#pragma pack(push,1)
struct TPProf {
  Bool ok;
  rt::PStr<30> name;
  rt::PStr<30> country, tz;
  rt::PStr<10> joined, seen;
  rt::PStr<30> title;
  rt::PStr<80> verdict;
  rt::PStr<60> err;
  i32 race, turns, missed, games, fin, drop, run_, wins, podium, avgp, rgames, rfin, rbest, rwins, stars;
  i16 ng;
  rt::Arr<rt::PStr<90>,1,12> g;
  i16 nt;
  rt::Arr<rt::PStr<90>,1,8> tg;
};
#pragma pack(pop)
static_assert(sizeof(TPProf)==2173);
#pragma pack(push,1)
struct TMsg {
  Char dir;
  i16 turn;
  i16 ra;
  rt::PStr<16> date;
  rt::AStr txt;
};
#pragma pack(pop)
static_assert(sizeof(TMsg)==30);
void NuWinLoad();
i16 CalcScore(uVPAData::Score4 sc);
void DrawHistory();
rt::PStr<255> PTrim(rt::PStr<255> s);
i32 PVal(rt::PStr<255> s);
i32 PDay(rt::PStr<255> s);
void PProfLoad();
u8 PStarColor(i16 n);
void PStars(i16 x, i16 y, i16 n, Bool big);
rt::PStr<255> Place(i16 n);
rt::PStr<255> PadR(const rt::PStr<255>& a, i16 w);
void PProfPage(rt::Open<u8> list, i16 cnt, i16& cur);
#pragma pack(push,1)
struct PV {
  u16 ScoreJump;
  Bool ScoreOpenNu;
  i16 NuChatJump;
  rt::Arr<uScores::TPProf,1,11> PProf;
  Bool PProfOK;
  rt::PStr<10> PProfDate;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  rt::Arr<u8,1,11> RaceColor = {{uptcgraph::White, uptcgraph::Yellow, uptcgraph::LightGreen, uptcgraph::Brown, uptcgraph::Cyan, uptcgraph::LightMagenta, uptcgraph::LightGray, 
        uptcgraph::LightRed, uptcgraph::Magenta, uptcgraph::LightBlue, uptcgraph::LightCyan}};
  rt::Arr<rt::PStr<10>,1,12> NuRaceShort = {{rt::PStr<10>(rt::lit("Feds")), rt::PStr<10>(rt::lit("Lizards")), rt::PStr<10>(rt::lit("Bird Men")), rt::PStr<10>(rt::lit("Fury")), 
        rt::PStr<10>(rt::lit("Privateers")), rt::PStr<10>(rt::lit("Cyborg")), rt::PStr<10>(rt::lit("Crystals")), rt::PStr<10>(rt::lit("Empire")), 
        rt::PStr<10>(rt::lit("Robots")), rt::PStr<10>(rt::lit("Rebels")), rt::PStr<10>(rt::lit("Colonies")), rt::PStr<10>(rt::lit("Horwasp"))}};
  rt::Arr<i16,1,12> PDay_cum = {{0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334}};
  rt::Arr<i16,-1,4> NuDiplomacy_LX = {{33, 39, 44, 49, 54, 60}};
  rt::Arr<rt::PStr<5>,-1,4> NuDiplomacy_LN = {{rt::PStr<5>(rt::lit("Block")), rt::PStr<5>(rt::lit("None")), rt::PStr<5>(rt::lit("Amb.")), rt::PStr<5>(rt::lit("Safe")), rt::PStr<5>(rt::lit("Intel")), 
        rt::PStr<5>(rt::lit("Ally"))}};
  rt::Arr<u8,0,7> ChatOut_GO = {{198, 124, 198, 198, 198, 198, 124, 0}};
  rt::Arr<u8,0,7> ChatOut_GU = {{40, 198, 198, 198, 198, 198, 124, 0}};
  rt::Arr<u8,1,9> NuTable_RE = {{24, 30, 37, 45, 54, 62, 68, 74, 79}};
};
#pragma pack(pop)
static PC pc;

// 4.1.36: the countdown the message reader found for this turn (VPA64WIN<n>.INI)
void NuWinLoad() {
  rt::Text t;
  rt::PStr<255> l;
  i16 tu;
  i16 n;
  i16 mi;
  i16 code;
  uNuGame::v.NuVicTurns = 0;
  uNuGame::v.NuVicMine = false;
  tu = -1;
  n = 0;
  mi = 0;
  if (rt::ioresult() != 0) {
    ;
  }
  rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64WIN"), rt::sv(uStrF::NStr(uVPAData::v.player)), rt::lit(".INI")));
  rt::reset(t);
  if (rt::ioresult() != 0) {
    return;
  }
  while (!rt::eof(t)) {
    rt::rd(t, l); rt::readln(t);
    rt::iochk();
    if (rt::cmp(rt::sv(rt::copy(rt::sv(l), 1, 5)), rt::lit("Turn=")) == 0) {
      rt::val(rt::sv(rt::copy(rt::sv(l), 6, 9)), tu, code);
    } else if (rt::cmp(rt::sv(rt::copy(rt::sv(l), 1, 6)), rt::lit("Turns=")) == 0) {
      rt::val(rt::sv(rt::copy(rt::sv(l), 7, 9)), n, code);
    } else if (rt::cmp(rt::sv(rt::copy(rt::sv(l), 1, 5)), rt::lit("Mine=")) == 0) {
      rt::val(rt::sv(rt::copy(rt::sv(l), 6, 9)), mi, code);
    }
  }
  rt::close(t);
  rt::iochk();
  if (tu != rt::nn(uVPAData::v.TTurn)->turn) {
    return;
  }
  uNuGame::v.NuVicTurns = n;
  uNuGame::v.NuVicMine = mi == 1;
}

i16 CalcScore(uVPAData::Score4 sc) {
  constexpr int kF = 1;
  constexpr int kP = 10;
  constexpr int kC = 10;
  constexpr int kB = 120;
  i16 CalcScore_r;
  CalcScore_r = sc[1] * kP + sc[2] * kC + sc[3] * kF + sc[4] * kB;
  return CalcScore_r;
}

void ArrangeScores(uScores::Scor& sc) {
  i16 i;
  i16 j;
  i16 k;
  i16 p;
  uVPAData::Score4 s;
  {
    for (rt::Up f1(i, 1, 11); f1.go; f1.next()) {
      sc.sl[i][1] = i;
      sc.sl[i][2] = uScores::CalcScore(sc.sc[i]);
    }
    for (rt::Up f2(i, 1, 10); f2.go; f2.next()) {
      for (rt::Up f3(j, i + 1, 11); f3.go; f3.next()) {
        if (sc.sl[j][2] > sc.sl[i][2]) {
          s = sc.sc[i];
          sc.sc[i] = sc.sc[j];
          sc.sc[j] = s;
          p = sc.pbp[i];
          sc.pbp[i] = sc.pbp[j];
          sc.pbp[j] = p;
          k = sc.sl[i][1];
          sc.sl[i][1] = sc.sl[j][1];
          sc.sl[j][1] = k;
          k = sc.sl[i][2];
          sc.sl[i][2] = sc.sl[j][2];
          sc.sl[j][2] = k;
        }
      }
    }
  }
}

void ReArrangeScores(uScores::Scor& sc, uScores::Scor& sc0) {
  uScores::Scor sc1;
  u8 i;
  u8 j;
  for (rt::Up f4(i, 1, 11); f4.go; f4.next()) {
    j = 1;
    while (sc0.sl[j][1] != sc.sl[i][1]) {
      ++j;
    }
    sc1.sc[i] = sc0.sc[j];
    sc1.pbp[i] = sc0.pbp[j];
    sc1.sl[i] = sc0.sl[j];
  }
  sc0 = sc1;
}

void DrawHistory() {
  constexpr int XSize = 550;
  constexpr int YSize = 200;
  constexpr int X0 = 54;
  constexpr int Y0 = 465;
  constexpr int Yn = 10;
  uVPAData::TRec* t;
  i16 i;
  i16 k;
  i16 sc;
  i16 m1;
  i16 m2;
  i16 t0;
  i16 dx;
  i16 dy;
  rt::Arr<Bool,1,11> r;
  if (uVPAData::c.TRoot == nullptr || uVPAData::c.TRoot == uVPAData::c.TEnd) {
    return;
  }
  uptcgraph::SetColor(uptcgraph::DarkGray);
  uptcgraph::Rectangle(53, 466, 604, 265);
  rt::fill(&r, 11, (int)uAuxF::No);
  t = uVPAData::c.TRoot;
  m1 = 20000;
  m2 = 0;
  t0 = rt::nn(t)->turn;
  while (t != nullptr) {
    for (rt::Up f5(i, 1, 11); f5.go; f5.next()) {
      k = uScores::CalcScore(rt::nn(t)->score[i]);
      if (k > 0) {
        r[i] = uAuxF::Yes;
        m1 = uAuxF::Min(m1, k);
        m2 = uAuxF::Max(m2, k);
      }
    }
    t = rt::nn(t)->next;
  }
  dx = uAuxF::Max(rt::idiv(XSize, uVPAData::c.today - t0), 1);
  // pixels per turn
  dy = (m2 - m1) / YSize + 1;
  // points per pixel
  for (rt::Up f6(i, 1, 11); f6.go; f6.next()) {
    if (r[i]) {
      uptcgraph::SetColor(uScores::pc.RaceColor[i]);
      uptcgraph::MoveTo(X0 + (rt::nn(uVPAData::c.TRoot)->turn - t0) * dx, Y0 - rt::idiv(uScores::CalcScore(rt::nn(uVPAData::c.TRoot)->score[i]) - m1, dy));
      t = rt::nn(uVPAData::c.TRoot)->next;
      while (t != nullptr) {
        sc = uScores::CalcScore(rt::nn(t)->score[i]);
        if (sc > 0) {
          uptcgraph::LineTo(X0 + (rt::nn(t)->turn - t0) * dx, Y0 - rt::idiv(sc - m1, dy));
        } else {
          uptcgraph::MoveTo(X0 + (rt::nn(t)->turn - t0) * dx, Y0 - rt::idiv(sc - m1, dy));
        }
        t = rt::nn(t)->next;
      }
    }
  }
  uptcgraph::SetTextJustify(uptcgraph::CenterText, uptcgraph::TopText);
  uptcgraph::SetColor(uptcgraph::White);
  uptcgraph::OutTextXY(329, 281, rt::PStr<255>(rt::lit("POWER GRAPH")));
  uptcgraph::SetColor(uptcgraph::DarkGray);
  t = uVPAData::c.TRoot;
  i = 0;
  while (t != nullptr) {
    k = X0 + (rt::nn(t)->turn - t0) * dx;
    uptcgraph::MoveTo(k, 466);
    if (k - i < 32) {
      uptcgraph::LineRel(0, 2);
    } else {
      uptcgraph::LineRel(0, 3);
      uptcgraph::OutTextXY(k, 472, rt::PStr<255>(rt::sv(uStrF::NStr(rt::nn(t)->turn))));
      i = k;
    }
    t = rt::nn(t)->next;
  }
  uptcgraph::SetTextJustify(uptcgraph::RightText, uptcgraph::CenterText);
  dx = uAuxF::Max((m2 - m1) / Yn / 5 * 5, 10);
  i = m1 / 5 * 5;
  while (i < m1 + YSize * dy) {
    k = Y0 - rt::idiv(i - m1, dy);
    uptcgraph::MoveTo(53, k);
    uptcgraph::LineRel(-3, 0);
    uptcgraph::OutTextXY(49, k, rt::PStr<255>(rt::sv(uStrF::NStr(i))));
    i += dx;
  }
  uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
  uptcgraph::OutTextXY(0, 472, rt::PStr<255>(rt::lit("turn:")));
}

// 1.0.50: planetoids of player r as far as we know them.  planets.nu does not count them as planets, neither here nor for the
// win condition nor for Fight or Fail
static i16 Planetoids(i16 r, uVPAData::TRec* t = uVPAData::v.TTurn) {
  i16 n = 0;
  if (t == nullptr || (t->data == nullptr && !uVPAData::LoadTurnData(t)) || t->data == nullptr) {
    return -1;                                             // not known
  }
  auto& d = *t->data;
  for (i16 i = 1; i <= uVPAData::NUM_PLANETS; ++i) {
    if (d.planet[i] != nullptr && d.planet[i]->owner == r && uVPAData::NuPlanetoid(i)) {
      ++n;
    }
  }
  return n;
}

static rt::PStr<255> Text(const std::string& t) {
  return rt::PStr<255>(rt::SV(t.data(), (i32)std::min<size_t>(t.size(), 79)));
}

struct WriteScores_F {
  uScores::Scor sc;
  uScores::Scor sc0;
  u8 i;
  u8 lnr;
  rt::PStr<80> s;
  rt::PStr<6> s1;
  rt::PStr<6> s2;
  rt::PStr<6> s3;
  rt::PStr<6> s4;
  rt::PStr<6> s5;
  rt::PStr<6> s6;
  uVPAData::TRec* t;
  uVPAData::TRec* t0;
  u16 chh;
  i16 n1;
  i16 n2;
  i16 n3;
  i16 n4;
  i16 n01;
  i16 n02;
  i16 n03;
  i16 n04;
  i16 mx;
  i16 my;
  rt::Arr<rt::Arr<Char,1,20>,1,11> RName;
  rt::File f;
  Bool show;
  static constexpr int CX1 = 172;
  // 1.0.50: planets.nu has no P.B.P. here; with debris disks a column for the planetoids takes the room
  const Bool nu = uVPAData::v.Addon.NU, oid = nu && uNuGame::v.NuDebrisN > 0;
  const int CX2 = oid ? 532 : 460;
  const Bool pbp = !uVPAData::c.PHOST && !nu;
  static constexpr int CX3 = 564;
  void Clr() {
    i16 yy;
    yy = 40 + i * 16 + 24 + 7;
    uScreen::Clear(1, 52, 171, yy);
    uScreen::Clear(173, 52, CX2 - 1, yy);
    uScreen::Clear(CX2 + 1, 52, pbp ? CX3 - 1 : 638, yy);
    if (pbp) {
      uScreen::Clear(CX3 + 1, 52, 638, yy);
    }
  }
  // a line of the table without and with the planetoids: a = to the end of the planets, o = 8 characters, b = the rest
  rt::PStr<255> Row(const rt::PStr<255>& a, const std::string& o, const rt::PStr<255>& b) {
    return oid ? rt::PStr<255>(rt::cat(rt::sv(a), rt::sv(Text(" " + o + std::string(8 - std::min<size_t>(8, o.size()), ' '))), rt::sv(b))) : rt::PStr<255>(rt::cat(rt::sv(a), rt::sv(b)));
  }
  // "  6" for the own ones, " 2+" for those of others that we know of, none = empty
  static std::string Oids(i16 n, Bool own) {
    std::string o = n < 0 || (n == 0 && !own) ? "" : std::to_string(n);
    o = std::string(3 - std::min<size_t>(3, o.size()), ' ') + o;
    return own || n <= 0 ? o : o + "+";
  }
  // the change against turn t0, only for the own ones: "(+1)"
  std::string OidDiff(i16 r) {
    if (!oid || r != uVPAData::v.player) {
      return "";
    }
    const i16 a = Planetoids(r, t), b = Planetoids(r, t0);
    if (a < 0 || b < 0) {
      return "";
    }
    rt::sassign(s, rt::sv(uStrF::NStrDiff(a - b, 2)));
    return std::string((const char*)rt::sv(s).d(), rt::sv(s).n);
  }
  void DrawFirst() {
    uptcgraph::ClearDevice();
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(uScreen::SRX + 1 - 176, 0, rt::PStr<255>(rt::lit("G A M E   S C O R E S")));
    uptcgraph::Line(uScreen::SRX + 1 - 176, 9, uScreen::SRX, 9);
    if (pbp) {
      rt::sassign(s, rt::lit("P.B.P."));
    } else if (!nu && rt::nn(uVPAData::v.TTurn)->IsPBP) {
      rt::sassign(s, rt::lit("PAL"));
    } else {
      s.len = 0;
    }
    // 4.1.73: A3 - PHost build points (UTIL.DAT 48)
    if (uVPAData::c.PHOST && !uVPAData::v.Addon.NU && uUtilExt::UtilXHaveScores() && rt::nn(uVPAData::v.TTurn)->turn == uVPAData::c.today) {
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::OutTextXY(272, 0, rt::PStr<255>(rt::lit("U - PHost scores")));
      uptcgraph::SetColor(uptcgraph::Yellow);
      uptcgraph::OutTextXY(272, 0, rt::PStr<255>(rt::lit("U")));
    }
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(4, 32, rt::cat(oid ? rt::lit("         Race name    Planets Planetoid Bases   Warships  Freight.  Score") : rt::lit("         Race name    Planets  Bases   Warships  Freight.  Score        "), rt::sv(s)));
    uptcgraph::Line(0, 24, uScreen::SRX, 24);
    uptcgraph::Line(0, 47, uScreen::SRX, 47);
    uptcgraph::Line(0, 24, 0, 63);
    uptcgraph::Line(CX1, 24, CX1, 55);
    uptcgraph::Line(CX2, 24, CX2, 55);
    if (pbp) {
      uptcgraph::Line(CX3, 24, CX3, 55);
    }
    uptcgraph::Line(uScreen::SRX, 24, uScreen::SRX, 55);
    if (uVPAData::v.Addon.NU && uNuGame::v.NuInfo) {
      // 4.1.20: Fight or Fail, win condition
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::OutTextXY(272, 0, rt::PStr<255>(rt::lit("N - planets.nu table")));
      // 4.1.24
      uptcgraph::SetColor(uptcgraph::Yellow);
      uptcgraph::OutTextXY(272, 0, rt::PStr<255>(rt::lit("N")));
      n1 = uNuGame::NuFofInfo(rt::nn(uVPAData::v.TTurn)->turn, rt::nn(uVPAData::v.TTurn)->score[uVPAData::v.player][1], rt::as<rt::PStr<255>>(s));
      if (n1 > 0) {
        switch (n1) {
        case 1: {
          uptcgraph::SetColor(uptcgraph::LightGreen);
          break;
        }
        case 2: {
          uptcgraph::SetColor(uptcgraph::Yellow);
          break;
        }
        case 3: {
          uptcgraph::SetColor(uptcgraph::LightRed);
          break;
        }
        }
        uptcgraph::OutTextXY(4, 13, rt::PStr<255>(rt::sv(s)));
      }
      uScores::NuWinLoad();
      rt::sassign(s, rt::sv(uNuGame::NuWinInfo(rt::nn(uVPAData::v.TTurn)->score[uVPAData::v.player][1])));
      uptcgraph::SetColor(uNuGame::v.NuWinColor);
      // 4.1.36: green - we hold, red - an enemy holds
      uptcgraph::OutTextXY(636 - s.len * 8, 13, rt::PStr<255>(rt::sv(s)));
    }
    uScores::DrawHistory();
  }
  void run() {
    uScreen::MouseOff();
    uMouse::c.MouseDisabled = true;
    mx = uMouse::v.MouseX;
    my = uMouse::v.MouseY;
    uVPAData::OpenData(f, rt::PStr<24>(rt::lit("RACE.NM")), uAuxF::Yes);
    rt::seek(f, 330);
    rt::iochk();
    rt::blockread(f, &RName, 220);
    rt::iochk();
    uVPAData::CloseData(f);
    DrawFirst();
    uScreen::c.helpscr = 7;
    t = uVPAData::v.TTurn;
    t0 = rt::nn(t)->prev;
    chh = 27;
    do {
      rt::sassign(s, rt::sv(uStrF::NStr(rt::nn(t)->turn)));
      uScreen::Clear(40, 0, 231, 7);
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(0, 0, rt::cat(rt::lit("Turn "), rt::sv(s)));
      if (t0 != nullptr) {
        uptcgraph::SetColor(uptcgraph::DarkGray);
        uptcgraph::OutTextXY(40 + (u8)s[0] * 8 + 8, 0, rt::cat(rt::lit("(compared to "), rt::sv(uStrF::NStr(rt::nn(t0)->turn)), rt::lit(")")));
      }
      sc.sc = rt::nn(t)->score;
      rt::fill(&sc.pbp, (int)sizeof(uVPAData::PBPList), (int)255);
      if (rt::nn(t)->IsPBP) {
        sc.pbp = rt::nn(t)->PBP;
      }
      uScores::ArrangeScores(sc);
      rt::fill(&sc0, (int)sizeof(uScores::Scor), (int)0);
      // 4.1.80: the first turn has none before it
      if (t0 != nullptr) {
        sc0.sc = rt::nn(t0)->score;
        rt::fill(&sc0.pbp, (int)sizeof(uVPAData::PBPList), (int)255);
        if (rt::nn(t0)->IsPBP) {
          sc0.pbp = rt::nn(t0)->PBP;
        }
        uScores::ArrangeScores(sc0);
        uScores::ReArrangeScores(sc, sc0);
      }
      n1 = 0;
      n2 = 0;
      n3 = 0;
      n4 = 0;
      n01 = 0;
      n02 = 0;
      n03 = 0;
      n04 = 0;
      i = 1;
      lnr = 1;
      while (i <= 11) {
        show = sc.sl[i][2] != 0 || sc0.sl[i][2] != 0;
        {
          n1 += sc.sc[i][1];
          n2 += sc.sc[i][4];
          n3 += sc.sc[i][2];
          n4 += sc.sc[i][3];
          rt::sassign(s, rt::sv(RName[sc.sl[i][1]]));
          uStrF::Trim(rt::as<rt::PStr<255>>(s));
          uStrF::LPad(rt::as<rt::PStr<255>>(s), 20);
          rt::sassign(s1, rt::sv(uStrF::NStrMax(sc.sc[i][1], 3, '+')));
          rt::sassign(s2, rt::sv(uStrF::NStrMax(sc.sc[i][4], 3, '+')));
          rt::sassign(s3, rt::sv(uStrF::NStrMax(sc.sc[i][2], 3, '+')));
          rt::sassign(s4, rt::sv(uStrF::NStrMax(sc.sc[i][3], 3, '+')));
          rt::sassign(s5, rt::sv(uStrF::NStrMax(sc.sl[i][2], 5, '+')));
          if (sc.pbp[i] != -1) {
            rt::sassign(s6, rt::sv(uStrF::NStrMax(sc.pbp[i], 3, '+')));
          } else {
            s6.len = 0;
          }
          uptcgraph::SetColor(uScores::pc.RaceColor[sc.sl[i][1]]);
          if (show) {
            uptcgraph::OutTextXY(4, 40 + lnr * 16, Row(rt::cat(rt::sv(s), rt::lit("  "), rt::sv(s1), rt::lit("    ")), Oids(oid ? Planetoids(sc.sl[i][1], t) : 0, sc.sl[i][1] == uVPAData::v.player), rt::cat(rt::lit(" "), rt::sv(s2), rt::lit("      "), rt::sv(s3), rt::lit("      "), rt::sv(s4), rt::lit("       "), rt::sv(s5), rt::lit("        "), rt::sv(s6))));
            // 12345678901234567890  PPP(+19)BBB(+11) CCC(+19) FFF(+19)  SSSSS(+111) PBP(-12)
            if (sc.sl[i][1] == uVPAData::v.player) {
              uptcgraph::Rectangle(2, 36 + lnr * 16, 637, 51 + lnr * 16);
            }
          }
        }
        if (t0 != nullptr) {
          n01 += sc0.sc[i][1];
          n02 += sc0.sc[i][4];
          n03 += sc0.sc[i][2];
          n04 += sc0.sc[i][3];
          rt::sassign(s1, rt::sv(uStrF::NStrDiff(sc.sc[i][1] - sc0.sc[i][1], 2)));
          rt::sassign(s2, rt::sv(uStrF::NStrDiff(sc.sc[i][4] - sc0.sc[i][4], 2)));
          rt::sassign(s3, rt::sv(uStrF::NStrDiff(sc.sc[i][2] - sc0.sc[i][2], 2)));
          rt::sassign(s4, rt::sv(uStrF::NStrDiff(sc.sc[i][3] - sc0.sc[i][3], 2)));
          rt::sassign(s5, rt::sv(uStrF::NStrDiff(sc.sl[i][2] - sc0.sl[i][2], 3)));
          if (sc.pbp[i] != -1 && sc0.pbp[i] != -1) {
            rt::sassign(s6, rt::sv(uStrF::NStrDiff(sc.pbp[i] - sc0.pbp[i], 2)));
          } else {
            s6.len = 0;
          }
          uptcgraph::SetColor(uptcgraph::DarkGray);
          if (show) {
            uptcgraph::OutTextXY(164, 40 + lnr * 16, Row(rt::cat(rt::lit("     "), rt::sv(s1), rt::lit("  ")), OidDiff(sc.sl[i][1]), rt::cat(rt::lit(" "), rt::sv(s2), rt::lit("    "), rt::sv(s3), rt::lit("    "), rt::sv(s4), rt::lit("       "), rt::sv(s5), rt::lit("     "), rt::sv(s6))));
          }
        }
        ++i;
        if (show) {
          ++lnr;
        }
      }
      i = 11;
      --lnr;
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::Line(0, 52, 0, 56 + lnr * 16);
      uptcgraph::Line(CX1, 52, CX1, 56 + lnr * 16);
      uptcgraph::Line(CX2, 52, CX2, 56 + lnr * 16);
      if (pbp) {
        uptcgraph::Line(CX3, 52, CX3, 56 + lnr * 16);
      }
      uptcgraph::Line(uScreen::SRX, 52, uScreen::SRX, 56 + lnr * 16);
      uptcgraph::Line(0, 56 + lnr * 16, uScreen::SRX, 56 + lnr * 16);
      uScreen::Clear(0, 56 + lnr * 16 + 1, uScreen::SRX, 247);
      rt::sassign(s1, rt::sv(uStrF::NStrMax(n1, 3, '+')));
      rt::sassign(s2, rt::sv(uStrF::NStrMax(n2, 3, '+')));
      rt::sassign(s3, rt::sv(uStrF::NStrMax(n3, 3, '+')));
      rt::sassign(s4, rt::sv(uStrF::NStrMax(n4, 3, '+')));
      rt::sassign(s5, rt::sv(uStrF::NStrMax(n3 + n4, 3, '+')));
      uptcgraph::OutTextXY(116, 40 + lnr * 16 + 24, Row(rt::cat(rt::lit("Total:  "), rt::sv(s1), rt::lit("    ")), "", rt::cat(rt::lit(" "), rt::sv(s2), rt::lit("      "), rt::sv(s3), rt::lit("      "), rt::sv(s4), oid ? rt::lit("     Ships:") : rt::lit("       Total ships: "), rt::sv(s5))));
      // Total:  PPP(+19)BBB(+11) CCC(+19) FFF(+19)  Total ships: AAA(+12)
      if (t0 != nullptr) {
        rt::sassign(s1, rt::sv(uStrF::NStrDiff(n1 - n01, 2)));
        rt::sassign(s2, rt::sv(uStrF::NStrDiff(n2 - n02, 2)));
        rt::sassign(s3, rt::sv(uStrF::NStrDiff(n3 - n03, 2)));
        rt::sassign(s4, rt::sv(uStrF::NStrDiff(n4 - n04, 2)));
        rt::sassign(s5, rt::sv(uStrF::NStrDiff(n3 + n4 - n03 - n04, 2)));
        uptcgraph::SetColor(uptcgraph::DarkGray);
        uptcgraph::OutTextXY(116, 40 + lnr * 16 + 24, Row(rt::cat(rt::lit("           "), rt::sv(s1), rt::lit("  ")), "", rt::cat(rt::lit(" "), rt::sv(s2), rt::lit("    "), rt::sv(s3), rt::lit("    "), rt::sv(s4), oid ? rt::lit("         ") : rt::lit("                  "), rt::sv(s5))));
      }
      if (uScores::pv.ScoreOpenNu) {
        uScores::pv.ScoreOpenNu = uAuxF::No;
        chh = 110;
      } else {
        chh = uKeyboard::ReadKey();
      }
      switch (chh) {
      case 110: case 78: {
        if (uVPAData::v.Addon.NU && uNuGame::v.NuInfo) {
          uScores::NuTable();
          if (uScores::pv.ScoreJump != 0) {
            chh = 27;
          } else {
            DrawFirst();
          }
        }
        break;
      }
      case 8192: {
        if (uVPAData::v.Addon.NU && uNuGame::v.NuInfo) {
          uScores::pv.ScoreJump = 8192;
          chh = 27;
        }
        break;
      }
      // 4.1.39: Alt-D
      case 45: case 95: {
        if ((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0) {
          if (rt::nn(t)->prev != nullptr) {
            t = rt::nn(t)->prev;
            if (t0 == t) {
              t0 = rt::nn(t0)->prev;
            }
            Clr();
          }
        } else if (t0 != nullptr && rt::nn(t0)->prev != nullptr) {
          t0 = rt::nn(t0)->prev;
          Clr();
        }
        break;
      }
      case 43: case 61: {
        if ((uKeyboard::KbdFlags() & uKeyboard::KbdShft) == 0) {
          if (rt::nn(t)->next != nullptr) {
            if (t0 == rt::nn(t)->prev) {
              t0 = t;
            }
            t = rt::nn(t)->next;
            Clr();
          }
        } else if (t0 != nullptr && rt::nn(t0)->next != nullptr && rt::nn(t0)->next != t) {
          t0 = rt::nn(t0)->next;
          Clr();
        }
        break;
      }
      case 36352: {
        if (t != uVPAData::c.TRoot) {
          t = uVPAData::c.TRoot;
          t0 = nullptr;
          Clr();
        }
        break;
      }
      case 36864: {
        if (t != uVPAData::c.TEnd) {
          if (t0 == rt::nn(t)->prev) {
            t0 = rt::nn(uVPAData::c.TEnd)->prev;
          }
          t = uVPAData::c.TEnd;
          Clr();
        }
        break;
      }
      case 15104: {
        uptcgraph::ClearDevice();
        uScreen::Help();
        DrawFirst();
        break;
      }
      case 117: case 85: {
        if (uVPAData::c.PHOST && !uVPAData::v.Addon.NU) {
          uUtilExt::UtilXScorePage();
          DrawFirst();
          Clr();
        }
        break;
      }
      }
    } while (!(chh == 27));
    uScreen::c.helpscr = 0;
    uScreen::DrawRightScreen();
    uScreen::MoveMouseTo(mx, my);
    uMouse::c.MouseDisabled = false;
    uScreen::MouseOn();
    uScreen::ResetMouse();
    if (uVPAData::c.lock != 0) {
      uVPAData::c.force = uVPAData::c.lock;
      uScreen::c.ForceKey = 13;
    }
    uScreen::c.ch = 2;
  }
};
void WriteScores() {
  WriteScores_F f_{};
  f_.run();
}

// 4.1.39: F10 and Alt-D; from one straight to the other
void ScoreScreens(u16 k) {
  do {
    uScores::pv.ScoreJump = 0;
    if (k == 8192) {
      uScores::NuDiplomacy();
    } else {
      uScores::pv.ScoreOpenNu = k == 78;
      // 4.1.66: N/F10 in Alt-D - back to the NU table
      uScores::WriteScores();
    }
    k = uScores::pv.ScoreJump;
  } while (!(k == 0));
}

// 4.1.23: the advantages a race can have (VPA64NU.INI: [RACEADV], [ADVINFO],
// [ADVANTAGES]). For the own race the active ones are marked; of the other
// players only the advantages that are part of the race are certain.
struct NuAdvList_F {
  i16 r0;
  rt::Arr<rt::Arr<Char,1,20>,1,11> RName;
  rt::File f;
  rt::Arr<rt::PStr<40>,1,300> name;
  rt::Arr<i16,1,300> val_;
  rt::Arr<u8,1,300> flag;
  rt::Arr<rt::AStr,1,300> desc;
  rt::Arr<i16,1,300> list;
  i16 n;
  i16 cur;
  i16 top;
  i16 r;
  i16 i;
  u16 k;
  static constexpr int MaxA = 300;
  static constexpr int PerPage = 24;
  void LoadAll() {
    rt::Text t;
    rt::AStr l;
    rt::AStr sec;
    rt::AStr a;
    i16 p;
    i16 id;
    i16 code;
    i16 i;
    u8 fm;
    for (rt::Up f7(i, 1, MaxA); f7.go; f7.next()) {
      name[i].len = 0;
      val_[i] = 0;
      flag[i] = 0;
      desc[i] = rt::lit("");
    }
    if (rt::ioresult() != 0) {
      ;
    }
    fm = rt::filemode;
    rt::filemode = 0;
    rt::assign(t, rt::sv(uNuGame::v.NuIniName));
    rt::iochk();
    rt::reset(t);
    rt::filemode = fm;
    if (rt::ioresult() != 0) {
      return;
    }
    sec = rt::lit("");
    while (!rt::eof(t)) {
      rt::rd(t, l); rt::readln(t);
      if (rt::ioresult() != 0) {
        break;
      }
      if (!rt::empty(l) && l[1] == '[') {
        sec = rt::sv(rt::upcases(rt::sv(rt::copya(rt::sv(l), 2, rt::pos(rt::lit("]"), rt::sv(l)) - 2))));
        continue;
      }
      if (rt::empty(l) || l[1] == ';') {
        continue;
      }
      if (rt::cmp(rt::sv(sec), rt::lit("ADVANTAGES")) != 0 && rt::cmp(rt::sv(sec), rt::lit("ADVINFO")) != 0) {
        continue;
      }
      p = rt::pos(rt::lit("="), rt::sv(l));
      if (p == 0) {
        continue;
      }
      a = rt::copya(rt::sv(l), 1, p - 1);
      while (!rt::empty(a) && a[rt::length(rt::sv(a))] == ' ') {
        rt::del(a, rt::length(rt::sv(a)), 1);
      }
      rt::val(rt::sv(a), id, code);
      if ((code != 0 || id < 1) || id > MaxA) {
        continue;
      }
      rt::del(l, 1, p);
      while (!rt::empty(l) && l[1] == ' ') {
        rt::del(l, 1, 1);
      }
      if (rt::cmp(rt::sv(sec), rt::lit("ADVANTAGES")) == 0) {
        // Yes / No ; name
        if (rt::cmp(rt::sv(rt::upcases(rt::sv(rt::copya(rt::sv(l), 1, 1)))), rt::lit("Y")) == 0) {
          flag[id] = flag[id] | 1;
        }
        p = rt::pos(rt::lit(";"), rt::sv(l));
        if (p > 0) {
          rt::del(l, 1, p);
          while (!rt::empty(l) && l[1] == ' ') {
            rt::del(l, 1, 1);
          }
          rt::sassign(name[id], rt::sv(rt::copya(rt::sv(l), 1, 40)));
        }
      } else {
        // points|B or -|description
        p = rt::pos(rt::lit("|"), rt::sv(l));
        rt::val(rt::sv(rt::copya(rt::sv(l), 1, p - 1)), val_[id], code);
        rt::del(l, 1, p);
        if (rt::cmp(rt::sv(rt::copya(rt::sv(l), 1, 1)), rt::lit("B")) == 0) {
          flag[id] = flag[id] | 2;
        }
        p = rt::pos(rt::lit("|"), rt::sv(l));
        rt::del(l, 1, p);
        desc[id] = l;
      }
    }
    rt::close(t);
    rt::iochk();
  }
  void LoadRace() {
    rt::Text t;
    rt::AStr l;
    rt::AStr sec;
    i16 p;
    i16 id;
    i16 code;
    i16 pass;
    i16 i;
    u8 fm;
    rt::Arr<i16,1,300> tmp;
    i16 m;
    n = 0;
    m = 0;
    if (rt::ioresult() != 0) {
      ;
    }
    fm = rt::filemode;
    rt::filemode = 0;
    rt::assign(t, rt::sv(uNuGame::v.NuIniName));
    rt::iochk();
    rt::reset(t);
    rt::filemode = fm;
    if (rt::ioresult() != 0) {
      return;
    }
    sec = rt::lit("");
    while (!rt::eof(t)) {
      rt::rd(t, l); rt::readln(t);
      if (rt::ioresult() != 0) {
        break;
      }
      if (!rt::empty(l) && l[1] == '[') {
        sec = rt::sv(rt::upcases(rt::sv(rt::copya(rt::sv(l), 2, rt::pos(rt::lit("]"), rt::sv(l)) - 2))));
        continue;
      }
      if ((rt::cmp(rt::sv(sec), rt::lit("RACEADV")) != 0 || rt::empty(l)) || l[1] == ';') {
        continue;
      }
      p = rt::pos(rt::lit("="), rt::sv(l));
      rt::val(rt::sv(rt::copya(rt::sv(l), 1, p - 2)), id, code);
      if (code != 0 || id != uVPAData::NuR(r)) {
        continue;
      }
      // 4.1.85
      rt::del(l, 1, p);
      l = rt::cata(rt::sv(l), rt::lit(","));
      while (!rt::empty(l)) {
        p = rt::pos(rt::lit(","), rt::sv(l));
        while (!rt::empty(l) && l[1] == ' ') {
          rt::del(l, 1, 1);
          --p;
        }
        rt::val(rt::sv(rt::copya(rt::sv(l), 1, p - 1)), id, code);
        if (code == 0 && id >= 1 && id <= MaxA && m < MaxA) {
          ++m;
          tmp[m] = id;
        }
        rt::del(l, 1, p);
      }
    }
    rt::close(t);
    rt::iochk();
    // active ones first, then those that belong to the race, then the rest
    for (rt::Up f8(pass, 1, 3); f8.go; f8.next()) {
      for (rt::Up f9(i, 1, m); f9.go; f9.next()) {
        id = tmp[i];
        if (((pass == 1 && r == uVPAData::v.player && (flag[id] & 1) != 0) || (pass == 2 && !(r == uVPAData::v.player && (flag[id] & 1) != 0) && (flag[id] & 2) != 0)) || (pass == 3 && !(r == uVPAData::v.player && (flag[id] & 1) != 0) && (flag[id] & 2) == 0)) {
          ++n;
          list[n] = id;
        }
      }
    }
  }
  void Draw() {
    i16 y;
    i16 j;
    i16 id;
    i16 sum;
    i16 p;
    i16 e;
    i16 b;
    i16 ln;
    rt::PStr<80> s;
    rt::AStr d;
    uptcgraph::ClearDevice();
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    rt::sassign(s, rt::sv(RName[r]));
    uStrF::Trim(rt::as<rt::PStr<255>>(s));
    uptcgraph::SetColor(uScores::pc.RaceColor[r]);
    uptcgraph::OutTextXY(0, 0, rt::PStr<255>(rt::sv(s)));
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(uScreen::SRX + 1 - 160, 0, rt::PStr<255>(rt::lit("A D V A N T A G E S")));
    uptcgraph::Line(uScreen::SRX + 1 - 160, 9, uScreen::SRX, 9);
    sum = 0;
    for (rt::Up f10(j, 1, n); f10.go; f10.next()) {
      if ((flag[list[j]] & 1) != 0) {
        sum += val_[list[j]];
      }
    }
    uptcgraph::SetColor(uptcgraph::LightGray);
    if (r == uVPAData::v.player) {
      uptcgraph::OutTextXY(0, 14, rt::cat(rt::lit("Your race. Active advantages: "), rt::sv(uStrF::NStr0(sum)), rt::lit(" points.   * = active   B = part of the race")));
    } else {
      uptcgraph::OutTextXY(0, 14, rt::PStr<255>(rt::lit("B = part of the race. Which of the others this player has is not in the turn data.")));
    }
    uptcgraph::Line(0, 26, uScreen::SRX, 26);
    if (n == 0) {
      uptcgraph::OutTextXY(4, 40, rt::PStr<255>(rt::lit("No data: it comes with the next turn fetched by c2nu.pl 0.4.26 or later.")));
    }
    for (rt::Up f11(j, top, uAuxF::Min(n, top + PerPage - 1)); f11.go; f11.next()) {
      id = list[j];
      y = 32 + (j - top) * 13;
      if (r == uVPAData::v.player && (flag[id] & 1) != 0) {
        uptcgraph::SetColor(uptcgraph::LightGreen);
        uptcgraph::OutTextXY(4, y, rt::PStr<255>(rt::lit("*")));
      } else if ((flag[id] & 2) != 0) {
        uptcgraph::SetColor(uptcgraph::LightCyan);
        uptcgraph::OutTextXY(4, y, rt::PStr<255>(rt::lit("B")));
      }
      if ((flag[id] & 3) != 0) {
        uptcgraph::SetColor(uptcgraph::White);
      } else {
        uptcgraph::SetColor(uptcgraph::LightGray);
      }
      if (r == uVPAData::v.player && (flag[id] & 1) == 0) {
        uptcgraph::SetColor(uptcgraph::DarkGray);
      }
      uptcgraph::OutTextXY(24, y, rt::PStr<255>(rt::sv(name[id])));
      uptcgraph::OutTextXY(400 - rt::length(uStrF::NStr0(val_[id])) * 8, y, rt::PStr<255>(rt::sv(uStrF::NStr0(val_[id]))));
      if (j == cur) {
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::Rectangle(2, y - 3, 400, y + 9);
      }
    }
    uptcgraph::SetColor(uptcgraph::DarkGray);
    uptcgraph::Line(0, 352, uScreen::SRX, 352);
    if (cur >= 1 && cur <= n) {
      d = desc[list[cur]];
      uptcgraph::SetColor(uptcgraph::Yellow);
      uptcgraph::OutTextXY(4, 358, rt::PStr<255>(rt::sv(name[list[cur]])));
      uptcgraph::SetColor(uptcgraph::LightGray);
      p = 1;
      ln = 0;
      while (p <= rt::length(rt::sv(d)) && ln < 8) {
        e = p + 77;
        if (e >= rt::length(rt::sv(d))) {
          e = rt::length(rt::sv(d));
        } else {
          b = e;
          while (b > p && d[b + 1] != ' ' && d[b] != ' ') {
            --b;
          }
          if (b > p) {
            e = b;
          }
        }
        uptcgraph::OutTextXY(4, 372 + ln * 10, rt::PStr<255>(rt::sv(rt::copya(rt::sv(d), p, e - p + 1))));
        ++ln;
        p = e + 1;
        while (p <= rt::length(rt::sv(d)) && d[p] == ' ') {
          ++p;
        }
      }
    }
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(0, 468, rt::PStr<255>(rt::lit("Up/Down - advantage  Left/Right - other race  Home - your race  F1 - help  Esc")));
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(0, 468, rt::PStr<255>(rt::lit("Up/Down              Left/Right               Home              F1         Esc")));
  }
  void SetRace(i16 nr) {
    if (nr < 1) {
      nr = 11;
    }
    if (nr > 11) {
      nr = 1;
    }
    r = nr;
    LoadRace();
    cur = 1;
    top = 1;
    Draw();
  }
  void run() {
    if (!(uVPAData::v.Addon.NU && uNuGame::v.NuInfo)) {
      return;
    }
    uVPAData::OpenData(f, rt::PStr<24>(rt::lit("RACE.NM")), uAuxF::Yes);
    rt::seek(f, 330);
    rt::iochk();
    rt::blockread(f, &RName, 220);
    rt::iochk();
    uVPAData::CloseData(f);
    LoadAll();
    if (r0 < 1 || r0 > 11) {
      r0 = uVPAData::v.player;
    }
    SetRace(r0);
    do {
      k = uKeyboard::ReadKey();
      switch (k) {
      case 18432: {
        if (cur > 1) {
          --cur;
          if (cur < top) {
            top = cur;
          }
          Draw();
        }
        break;
      }
      case 20480: {
        if (cur < n) {
          ++cur;
          if (cur >= top + PerPage) {
            top = cur - PerPage + 1;
          }
          Draw();
        }
        break;
      }
      case 18688: {
        cur = uAuxF::Max(1, cur - PerPage);
        top = uAuxF::Max(1, top - PerPage);
        Draw();
        break;
      }
      case 20736: {
        if (n > 0) {
          cur = uAuxF::Min(n, cur + PerPage);
          if (cur >= top + PerPage) {
            top = cur - PerPage + 1;
          }
          Draw();
        }
        break;
      }
      case 19200: {
        SetRace(r - 1);
        break;
      }
      case 19712: {
        SetRace(r + 1);
        break;
      }
      case 18176: {
        SetRace(uVPAData::v.player);
        break;
      }
      case 15104: {
        i = uScreen::c.helpscr;
        uScreen::c.helpscr = 19;
        uptcgraph::ClearDevice();
        uScreen::Help();
        uScreen::c.helpscr = i;
        Draw();
        break;
      }
      }
    } while (!(k == 27));
  }
};
void NuAdvList(i16 r0) {
  NuAdvList_F f_{r0};
  f_.run();
}

rt::PStr<255> PTrim(rt::PStr<255> s) {
  rt::PStr<255> PTrim_r;
  while (!rt::empty(s) && rt::in(s[1], {{' ',' '}, {0x09,0x09}})) {
    rt::del(s, 1, 1);
  }
  while (!rt::empty(s) && rt::in(s[s.len], {{' ',' '}, {0x09,0x09}, {0x0D,0x0D}})) {
    rt::del(s, s.len, 1);
  }
  rt::sassign(PTrim_r, rt::sv(s));
  return PTrim_r;
}

i32 PVal(rt::PStr<255> s) {
  i32 v_;
  i16 c_;
  i32 PVal_r;
  rt::val(rt::sv(uScores::PTrim(s)), v_, c_);
  if (c_ != 0) {
    v_ = 0;
  }
  PVal_r = v_;
  return PVal_r;
}

// days since 1.1.2000 of 'YYYY-MM-DD', -1 = no date
i32 PDay(rt::PStr<255> s) {
  i32 y;
  i32 m;
  i32 d;
  i32 r;
  i32 PDay_r;
  PDay_r = -1;
  if (s.len < 10 || s[5] != '-') {
    return PDay_r;
  }
  y = uScores::PVal(rt::copy(rt::sv(s), 1, 4));
  m = uScores::PVal(rt::copy(rt::sv(s), 6, 2));
  d = uScores::PVal(rt::copy(rt::sv(s), 9, 2));
  if ((y < 2000 || m < 1) || m > 12) {
    return PDay_r;
  }
  r = ((i64)y - 2000) * 365 + ((i64)y - 2000 + 3) / 4 + uScores::pc.PDay_cum[m] + d;
  if (m > 2 && y % 4 == 0) {
    ++r;
  }
  PDay_r = r;
  return PDay_r;
}

// 1.0.22: "3:5CM,7:2": games together with each of the other players of this game; C championship, M melee, T team
static std::array<std::string, 12> PKnows;

void PProfLoad() {
  rt::Text t;
  rt::PStr<255> l;
  rt::PStr<255> k;
  rt::PStr<255> v_;
  i16 sec;
  i16 p;
  u8 fm;
  rt::fill(&uScores::pv.PProf, 23903, (int)0);
  for (auto& a : PKnows) {
    a.clear();
  }
  uScores::pv.PProfOK = false;
  uScores::pv.PProfDate.len = 0;
  if (rt::ioresult() != 0) {
    ;
  }
  fm = rt::filemode;
  rt::filemode = 0;
  rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64PLAYERS.INI")));
  rt::iochk();
  rt::reset(t);
  rt::filemode = fm;
  if (rt::ioresult() != 0) {
    return;
  }
  uScores::pv.PProfOK = true;
  sec = -1;
  while (!rt::eof(t)) {
    rt::rd(t, l); rt::readln(t);
    rt::iochk();
    p = rt::pos(rt::lit(";"), rt::sv(l));
    if (p > 0 && rt::pos(rt::lit("="), rt::sv(l)) == 0) {
      rt::sassign(l, rt::sv(rt::copy(rt::sv(l), 1, p - 1)));
    }
    rt::sassign(l, rt::sv(uScores::PTrim(l)));
    if (rt::empty(l)) {
      continue;
    }
    if (l[1] == '[') {
      rt::sassign(k, rt::sv(rt::upcases(rt::sv(rt::copy(rt::sv(l), 2, rt::pos(rt::lit("]"), rt::sv(l)) - 2)))));
      if (rt::cmp(rt::sv(k), rt::lit("INFO")) == 0) {
        sec = 0;
      } else {
        sec = uScores::PVal(k);
        if (sec < 1 || sec > 11) {
          sec = -1;
        }
      }
      continue;
    }
    p = rt::pos(rt::lit("="), rt::sv(l));
    if (p == 0 || sec < 0) {
      continue;
    }
    rt::sassign(k, rt::sv(rt::upcases(rt::sv(uScores::PTrim(rt::copy(rt::sv(l), 1, p - 1))))));
    rt::sassign(v_, rt::sv(uScores::PTrim(rt::copy(rt::sv(l), p + 1, 255))));
    if (((rt::cmp(rt::sv(k), rt::lit("G1")) != 0 && k[1] != 'G') || rt::cmp(rt::sv(k), rt::lit("GAMES")) == 0) || rt::cmp(rt::sv(k), rt::lit("GAME")) == 0) {
      // a comment after a value
      p = rt::pos(rt::lit(" ;"), rt::sv(v_));
      if (p > 0) {
        rt::sassign(v_, rt::sv(uScores::PTrim(rt::copy(rt::sv(v_), 1, p - 1))));
      }
    }
    if (sec == 0) {
      if (rt::cmp(rt::sv(k), rt::lit("DATE")) == 0) {
        rt::sassign(uScores::pv.PProfDate, rt::sv(rt::copy(rt::sv(v_), 1, 10)));
      }
      continue;
    }
    {
      auto& w1 = uScores::pv.PProf[sec];
      w1.ok = true;
      if (rt::cmp(rt::sv(k), rt::lit("NAME")) == 0) {
        rt::sassign(w1.name, rt::sv(v_));
      } else if (rt::cmp(rt::sv(k), rt::lit("RACE")) == 0) {
        w1.race = uScores::PVal(v_);
      } else if (rt::cmp(rt::sv(k), rt::lit("COUNTRY")) == 0) {
        rt::sassign(w1.country, rt::sv(v_));
      } else if (rt::cmp(rt::sv(k), rt::lit("TZ")) == 0) {
        rt::sassign(w1.tz, rt::sv(v_));
      } else if (rt::cmp(rt::sv(k), rt::lit("JOINED")) == 0) {
        rt::sassign(w1.joined, rt::sv(rt::copy(rt::sv(v_), 1, 10)));
      } else if (rt::cmp(rt::sv(k), rt::lit("LASTSEEN")) == 0) {
        rt::sassign(w1.seen, rt::sv(rt::copy(rt::sv(v_), 1, 10)));
      } else if (rt::cmp(rt::sv(k), rt::lit("TURNS")) == 0) {
        w1.turns = uScores::PVal(v_);
      } else if (rt::cmp(rt::sv(k), rt::lit("MISSED")) == 0) {
        w1.missed = uScores::PVal(v_);
      } else if (rt::cmp(rt::sv(k), rt::lit("TITLE")) == 0) {
        rt::sassign(w1.title, rt::sv(v_));
      } else if (rt::cmp(rt::sv(k), rt::lit("GAMES")) == 0) {
        w1.games = uScores::PVal(v_);
      } else if (rt::cmp(rt::sv(k), rt::lit("FINISHED")) == 0) {
        w1.fin = uScores::PVal(v_);
      } else if (rt::cmp(rt::sv(k), rt::lit("DROPPED")) == 0) {
        w1.drop = uScores::PVal(v_);
      } else if (rt::cmp(rt::sv(k), rt::lit("RUNNING")) == 0) {
        w1.run_ = uScores::PVal(v_);
      } else if (rt::cmp(rt::sv(k), rt::lit("WINS")) == 0) {
        w1.wins = uScores::PVal(v_);
      } else if (rt::cmp(rt::sv(k), rt::lit("PODIUM")) == 0) {
        w1.podium = uScores::PVal(v_);
      } else if (rt::cmp(rt::sv(k), rt::lit("AVGPLACE")) == 0) {
        w1.avgp = uScores::PVal(v_);
      } else if (rt::cmp(rt::sv(k), rt::lit("RACEGAMES")) == 0) {
        w1.rgames = uScores::PVal(v_);
      } else if (rt::cmp(rt::sv(k), rt::lit("RACEFINISHED")) == 0) {
        w1.rfin = uScores::PVal(v_);
      } else if (rt::cmp(rt::sv(k), rt::lit("RACEBEST")) == 0) {
        w1.rbest = uScores::PVal(v_);
      } else if (rt::cmp(rt::sv(k), rt::lit("RACEWINS")) == 0) {
        w1.rwins = uScores::PVal(v_);
      } else if (rt::cmp(rt::sv(k), rt::lit("STARS")) == 0) {
        w1.stars = uScores::PVal(v_);
      } else if (rt::cmp(rt::sv(k), rt::lit("VERDICT")) == 0) {
        rt::sassign(w1.verdict, rt::sv(v_));
      } else if (rt::cmp(rt::sv(k), rt::lit("KNOWS")) == 0) {
        PKnows[sec].assign((const char*)&v_[1], v_.len);
      } else if (rt::cmp(rt::sv(k), rt::lit("ERROR")) == 0) {
        rt::sassign(w1.err, rt::sv(v_));
      } else if (k.len >= 2 && k[1] == 'T' && rt::in(k[2], {{'0','9'}})) {
        // 4.1.41
        if (w1.nt < 8) {
          ++w1.nt;
          rt::sassign(w1.tg[w1.nt], rt::sv(v_));
        }
      } else if (k.len >= 2 && k[1] == 'G' && rt::in(k[2], {{'0','9'}}) && w1.ng < 12) {
        ++w1.ng;
        rt::sassign(w1.g[w1.ng], rt::sv(v_));
      }
    }
  }
  rt::close(t);
  rt::iochk();
}

u8 PStarColor(i16 n) {
  u8 PStarColor_r;
  switch (n) {
  case 0 ... 2: {
    PStarColor_r = uptcgraph::LightGray;
    break;
  }
  case 3: {
    PStarColor_r = uptcgraph::White;
    break;
  }
  case 4: {
    PStarColor_r = uptcgraph::Yellow;
    break;
  }
  default: {
    PStarColor_r = uptcgraph::LightRed;
    break;
  }
  }
  return PStarColor_r;
}

// the stars: big as '*' 10 pixels apart, small as dots 6 pixels apart
void PStars(i16 x, i16 y, i16 n, Bool big) {
  i16 i;
  i16 c_;
  for (rt::Up f12(i, 1, 5); f12.go; f12.next()) {
    if (i <= n) {
      c_ = uScores::PStarColor(n);
    } else {
      c_ = uptcgraph::DarkGray;
    }
    uptcgraph::SetColor(c_);
    if (big) {
      if (i <= n) {
        uptcgraph::OutTextXY(x + (i - 1) * 10, y, rt::PStr<255>(rt::lit("*")));
      } else {
        uptcgraph::OutTextXY(x + (i - 1) * 10, y, rt::PStr<255>(rt::lit(".")));
      }
    } else if (i <= n) {
      uptcgraph::SetFillStyle(uptcgraph::SolidFill, c_);
      uptcgraph::Bar(x + (i - 1) * 6, y + 2, x + (i - 1) * 6 + 3, y + 5);
    } else {
      uptcgraph::PutPixel(x + (i - 1) * 6 + 1, y + 4, c_);
    }
  }
}

// the profile page of one player; PgUp/PgDn change the player in list
// 4.1.42: 1st 2nd 3rd 4th ..
rt::PStr<255> Place(i16 n) {
  rt::PStr<255> a;
  rt::PStr<255> Place_r;
  rt::str(rt::fi(n), a);
  if (n % 100 >= 11 && n % 100 <= 13) {
    rt::sassign(Place_r, rt::cat(rt::sv(a), rt::lit("th")));
  } else {
    switch (n % 10) {
    case 1: {
      rt::sassign(Place_r, rt::cat(rt::sv(a), rt::lit("st")));
      break;
    }
    case 2: {
      rt::sassign(Place_r, rt::cat(rt::sv(a), rt::lit("nd")));
      break;
    }
    case 3: {
      rt::sassign(Place_r, rt::cat(rt::sv(a), rt::lit("rd")));
      break;
    }
    default: {
      rt::sassign(Place_r, rt::cat(rt::sv(a), rt::lit("th")));
      break;
    }
    }
  }
  return Place_r;
}

rt::PStr<255> PadR(const rt::PStr<255>& a, i16 w) {
  rt::PStr<255> PadR_r;
  rt::sassign(PadR_r, rt::sv(rt::copy(rt::cat(rt::sv(a), rt::lit("                              ")), 1, w)));
  return PadR_r;
}

struct PProfPage_F {
  rt::Open<u8> list;
  i16 cnt;
  i16& cur;
  u16 k;
  i16 r;
  rt::PStr<255> Days(rt::PStr<255> d) {
    i32 n;
    rt::PStr<255> Days_r;
    Days_r.len = 0;
    n = uScores::PDay(d);
    if (n < 0 || uScores::PDay(rt::PStr<255>(rt::sv(uScores::pv.PProfDate))) < 0) {
      return Days_r;
    }
    n = (i64)uScores::PDay(rt::PStr<255>(rt::sv(uScores::pv.PProfDate))) - n;
    if (n <= 0) {
      rt::sassign(Days_r, rt::lit("today"));
    } else if (n == 1) {
      rt::sassign(Days_r, rt::lit("yesterday"));
    } else if (n < 730) {
      rt::sassign(Days_r, rt::cat(rt::sv(uStrF::NStr0(n)), rt::lit(" days ago")));
    } else {
      rt::sassign(Days_r, rt::cat(rt::sv(uStrF::NStr0(n / 365)), rt::lit(" years ago")));
    }
    return Days_r;
  }
  void Draw() {
    i16 y;
    i16 i;
    i16 p;
    i16 n;
    rt::PStr<255> s;
    rt::PStr<255> a;
    rt::PStr<255> gs;
    rt::Arr<rt::PStr<60>,1,7> fld;
    uptcgraph::ClearDevice();
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(0, 0, rt::cat(rt::lit("Turn "), rt::sv(uStrF::NStr(rt::nn(uVPAData::v.TTurn)->turn))));
    uptcgraph::OutTextXY(uScreen::SRX + 1 - 96, 0, rt::PStr<255>(rt::lit("P L A Y E R")));
    uptcgraph::Line(uScreen::SRX + 1 - 96, 9, uScreen::SRX, 9);
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(0, 14, rt::PStr<255>(rt::lit("PgUp/PgDn - other player   F1 - help   Esc - back")));
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(0, 14, rt::PStr<255>(rt::lit("PgUp/PgDn                  F1          Esc")));
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::Line(0, 28, uScreen::SRX, 28);
    r = list[cur - 1];
    if (!uScores::pv.PProfOK) {
      uptcgraph::SetColor(uptcgraph::LightRed);
      uptcgraph::OutTextXY(4, 44, rt::PStr<255>(rt::lit("No player profiles yet - the VPA64 Suite fetches them")));
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::OutTextXY(4, 58, rt::PStr<255>(rt::lit("from planets.nu (or: perl c2nu.pl players in the game folder).")));
      return;
    }
    {
      auto& w2 = uScores::pv.PProf[r];
      y = 40;
      uptcgraph::SetColor(uptcgraph::White);
      if (!rt::empty(w2.name)) {
        rt::sassign(s, rt::sv(w2.name));
      } else {
        rt::sassign(s, rt::sv(uNuGame::v.NuRel[r].name));
      }
      uptcgraph::OutTextXY(4, y, s);
      uptcgraph::SetColor(uScores::pc.RaceColor[r]);
      if (w2.race >= 1 && w2.race <= 12) {
        rt::sassign(a, rt::sv(uScores::pc.NuRaceShort[w2.race]));
      } else {
        a.len = 0;
      }
      uptcgraph::OutTextXY(4 + (s.len + 2) * 8, y, rt::cat(rt::lit("- "), rt::sv(a), rt::lit("  (player "), rt::sv(uStrF::NStr0(r)), rt::lit(")")));
      if (!w2.ok) {
        uptcgraph::SetColor(uptcgraph::LightRed);
        uptcgraph::OutTextXY(4, y + 16, rt::PStr<255>(rt::lit("No profile of this player in VPA64PLAYERS.INI.")));
        return;
      }
      if (!rt::empty(w2.err)) {
        uptcgraph::SetColor(uptcgraph::LightRed);
        uptcgraph::OutTextXY(4, y + 16, rt::cat(rt::lit("planets.nu: "), rt::sv(rt::copy(rt::sv(w2.err), 1, 64))));
        return;
      }
      y = y + 18;
      uptcgraph::SetColor(uptcgraph::LightGray);
      if (!rt::empty(w2.country)) {
        rt::sassign(s, rt::sv(w2.country));
      } else {
        rt::sassign(s, rt::lit("unknown"));
      }
      if (!rt::empty(w2.tz)) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" ("), rt::sv(w2.tz), rt::lit(")")));
      }
      uptcgraph::OutTextXY(4, y, rt::cat(rt::lit("Country:      "), rt::sv(s)));
      uptcgraph::SetColor(uptcgraph::DarkGray);
      uptcgraph::OutTextXY(4 + (14 + s.len + 2) * 8, y, rt::PStr<255>(rt::lit("flag in the profile")));
      uptcgraph::SetColor(uptcgraph::LightGray);
      y = y + 12;
      uptcgraph::OutTextXY(4, y, rt::cat(rt::lit("Member since: "), rt::sv(w2.joined), rt::lit("  ("), rt::sv(Days(rt::PStr<255>(rt::sv(w2.joined)))), rt::lit(")")));
      y = y + 12;
      uptcgraph::OutTextXY(4, y, rt::cat(rt::lit("Last seen:    "), rt::sv(w2.seen), rt::lit("  ("), rt::sv(Days(rt::PStr<255>(rt::sv(w2.seen)))), rt::lit(")")));
      y = y + 12;
      rt::sassign(s, rt::cat(rt::lit("Turns:        "), rt::sv(uStrF::NStr0(w2.turns)), rt::lit(" played, "), rt::sv(uStrF::NStr0(w2.missed)), rt::lit(" missed")));
      if (w2.turns > 0) {
        n = rt::idiv((i64)w2.missed * 1000 + w2.turns / 2, w2.turns);
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" ("), rt::sv(uStrF::NStr0(n / 10)), rt::lit("."), rt::sv(uStrF::NStr0(n % 10)), rt::lit("%)")));
      }
      uptcgraph::OutTextXY(4, y, s);
      y = y + 12;
      uptcgraph::OutTextXY(4, y, rt::cat(rt::lit("Rank:         "), rt::sv(w2.title)));
      y = y + 18;
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(4, y, rt::PStr<255>(rt::lit("Games")));
      uptcgraph::SetColor(uptcgraph::LightGray);
      y = y + 12;
      uptcgraph::OutTextXY(4, y, rt::cat(rt::sv(uStrF::NStr0(w2.games)), rt::lit(" in all: "), rt::sv(uStrF::NStr0(w2.fin)), rt::lit(" finished, "), rt::sv(uStrF::NStr0(w2.wins)), rt::lit(" won, "), rt::sv(uStrF::NStr0(w2.podium)), rt::lit(" on the podium, "), rt::sv(uStrF::NStr0(w2.drop)), rt::lit(" dropped, "), rt::sv(uStrF::NStr0(w2.run_)), rt::lit(" running")));
      y = y + 12;
      if (w2.fin > 0) {
        uptcgraph::OutTextXY(4, y, rt::cat(rt::lit("Average place: "), rt::sv(uStrF::NStr0(w2.avgp)), rt::lit("%  (100% = always first, 0% = always last)")));
      } else {
        uptcgraph::OutTextXY(4, y, rt::PStr<255>(rt::lit("No finished games yet.")));
      }
      y = y + 12;
      uptcgraph::SetColor(uScores::pc.RaceColor[r]);
      rt::sassign(s, rt::cat(rt::lit("With the "), rt::sv(a), rt::lit(": "), rt::sv(uStrF::NStr0(w2.rgames)), rt::lit(" games, "), rt::sv(uStrF::NStr0(w2.rfin)), rt::lit(" finished")));
      if (w2.rbest > 0) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit(", best place "), rt::sv(uStrF::NStr0(w2.rbest))));
      }
      if (w2.rwins > 0) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit(", "), rt::sv(uStrF::NStr0(w2.rwins)), rt::lit(" won")));
      }
      uptcgraph::OutTextXY(4, y, s);
      y = y + 18;
      if (w2.nt > 0) {
        // 4.1.41
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(4, y, rt::PStr<255>(rt::lit("Played with you")));
        uptcgraph::SetColor(uptcgraph::LightGray);
        uptcgraph::OutTextXY(132, y, rt::PStr<255>(rt::lit("(green: you ended better, red: he did, cyan: running)")));
        for (rt::Up f13(i, 1, w2.nt); f13.go; f13.next()) {
          rt::sassign(gs, rt::sv(w2.tg[i]));
          for (rt::Up f14(n, 1, 7); f14.go; f14.next()) {
            p = rt::pos(rt::lit(","), rt::sv(gs));
            if (p == 0) {
              p = gs.len + 1;
            }
            rt::sassign(fld[n % 7 + 1], rt::sv(rt::copy(rt::sv(gs), 1, p - 1)));
            // 2..7 = id,year,state,myrace,myrank,hisrace; 1 = hisrank
            rt::del(gs, 1, p);
          }
          // fields: 2 id, 3 year, 4 state, 5 my race, 6 my rank, 7 his race, 1 his rank; slots and name in gs
          p = rt::pos(rt::lit(","), rt::sv(gs));
          rt::sassign(a, rt::sv(rt::copy(rt::sv(gs), 1, p - 1)));
          rt::del(gs, 1, p);
          rt::sassign(s, rt::cat(rt::sv(fld[3]), rt::lit(" "), rt::sv(uScores::PadR(gs, 19)), rt::lit(" "), rt::sv(uScores::PadR(rt::cat(rt::sv(a), rt::lit(" pl")), 6))));
          n = uScores::PVal(rt::PStr<255>(rt::sv(fld[5])));
          if (n >= 1 && n <= 12) {
            rt::sassign(s, rt::cat(rt::sv(s), rt::lit("you: "), rt::sv(uScores::PadR(rt::PStr<255>(rt::sv(uScores::pc.NuRaceShort[n])), 10))));
          } else {
            rt::sassign(s, rt::cat(rt::sv(s), rt::lit("you: \?         ")));
          }
          if (uScores::PVal(rt::PStr<255>(rt::sv(fld[6]))) > 0) {
            rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" "), rt::sv(uScores::PadR(uScores::Place(uScores::PVal(rt::PStr<255>(rt::sv(fld[6])))), 5))));
          } else {
            rt::sassign(s, rt::cat(rt::sv(s), rt::lit("      ")));
          }
          n = uScores::PVal(rt::PStr<255>(rt::sv(fld[7])));
          if (n >= 1 && n <= 12) {
            rt::sassign(s, rt::cat(rt::sv(s), rt::lit("he: "), rt::sv(uScores::PadR(rt::PStr<255>(rt::sv(uScores::pc.NuRaceShort[n])), 10))));
          } else {
            rt::sassign(s, rt::cat(rt::sv(s), rt::lit("he: \?         ")));
          }
          if (uScores::PVal(rt::PStr<255>(rt::sv(fld[1]))) > 0) {
            rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" "), rt::sv(uScores::Place(uScores::PVal(rt::PStr<255>(rt::sv(fld[1])))))));
          }
          if (rt::cmp(rt::sv(fld[4]), rt::lit("running")) == 0) {
            uptcgraph::SetColor(uptcgraph::LightCyan);
            rt::sassign(s, rt::cat(rt::sv(s), rt::lit("  running")));
          } else if (uScores::PVal(rt::PStr<255>(rt::sv(fld[6]))) > 0 && uScores::PVal(rt::PStr<255>(rt::sv(fld[1]))) > 0 && uScores::PVal(rt::PStr<255>(rt::sv(fld[6]))) < uScores::PVal(rt::PStr<255>(rt::sv(fld[1])))) {
            uptcgraph::SetColor(uptcgraph::LightGreen);
          } else if (uScores::PVal(rt::PStr<255>(rt::sv(fld[6]))) > 0 && uScores::PVal(rt::PStr<255>(rt::sv(fld[1]))) > 0 && uScores::PVal(rt::PStr<255>(rt::sv(fld[6]))) > uScores::PVal(rt::PStr<255>(rt::sv(fld[1])))) {
            uptcgraph::SetColor(uptcgraph::LightRed);
          } else {
            uptcgraph::SetColor(uptcgraph::LightGray);
          }
          if (rt::cmp(rt::sv(fld[4]), rt::lit("idropped")) == 0) {
            rt::sassign(s, rt::cat(rt::sv(s), rt::lit("  you left")));
          } else if (rt::cmp(rt::sv(fld[4]), rt::lit("hedropped")) == 0) {
            rt::sassign(s, rt::cat(rt::sv(s), rt::lit("  he left")));
          }
          uptcgraph::OutTextXY(4, y + 12 * i, rt::copy(rt::sv(s), 1, 79));
        }
        y = y + 12 * w2.nt + 18;
        if (w2.ng > 10 - w2.nt) {
          w2.ng = 10 - w2.nt;
        }
      }
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(4, y, rt::PStr<255>(rt::lit("Last games")));
      uptcgraph::SetColor(uptcgraph::DarkGray);
      uptcgraph::OutTextXY(4, y + 12, rt::PStr<255>(rt::lit("Game                           Race        State     Place  Turn")));
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::Line(0, y + 22, uScreen::SRX, y + 22);
      y = y + 26;
      for (rt::Up f15(i, 1, w2.ng); f15.go; f15.next()) {
        rt::sassign(gs, rt::sv(w2.g[i]));
        for (rt::Up f16(n, 1, 6); f16.go; f16.next()) {
          p = rt::pos(rt::lit(","), rt::sv(gs));
          if (p == 0) {
            p = gs.len + 1;
          }
          rt::sassign(fld[n], rt::sv(rt::copy(rt::sv(gs), 1, p - 1)));
          rt::del(gs, 1, p);
        }
        rt::sassign(fld[7], rt::sv(gs));
        n = uScores::PVal(rt::PStr<255>(rt::sv(fld[2])));
        if (n >= 1 && n <= 12) {
          rt::sassign(a, rt::sv(uScores::pc.NuRaceShort[n]));
        } else {
          a.len = 0;
        }
        if (rt::cmp(rt::sv(fld[3]), rt::lit("running")) == 0) {
          uptcgraph::SetColor(uptcgraph::LightCyan);
        } else if (rt::cmp(rt::sv(fld[3]), rt::lit("dropped")) == 0) {
          uptcgraph::SetColor(uptcgraph::LightRed);
        } else if (uScores::PVal(rt::PStr<255>(rt::sv(fld[4]))) == 1) {
          uptcgraph::SetColor(uptcgraph::Yellow);
        } else {
          uptcgraph::SetColor(uptcgraph::LightGray);
        }
        rt::sassign(s, rt::cat(rt::sv(rt::copy(rt::cat(rt::sv(fld[7]), rt::lit("                              ")), 1, 30)), rt::lit(" "), rt::sv(rt::copy(rt::cat(rt::sv(a), rt::lit("            ")), 1, 12)), rt::sv(rt::copy(rt::cat(rt::sv(fld[3]), rt::lit("          ")), 1, 10))));
        if (uScores::PVal(rt::PStr<255>(rt::sv(fld[4]))) > 0) {
          rt::sassign(s, rt::cat(rt::sv(s), rt::sv(rt::copy(rt::cat(rt::sv(uStrF::NStr0(uScores::PVal(rt::PStr<255>(rt::sv(fld[4]))))), rt::lit("/"), rt::sv(fld[5]), rt::lit("       ")), 1, 7))));
        } else {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit("-      ")));
        }
        rt::sassign(s, rt::cat(rt::sv(s), rt::sv(fld[6])));
        uptcgraph::OutTextXY(4, y, s);
        y = y + 11;
      }
      y = 402;
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::Line(0, y - 6, uScreen::SRX, y - 6);
      uScores::PStars(4, y + 2, w2.stars, uAuxF::Yes);
      uptcgraph::SetColor(uScores::PStarColor(w2.stars));
      uptcgraph::OutTextXY(4, y + 14, rt::copy(rt::sv(w2.verdict), 1, 79));
      uptcgraph::SetColor(uptcgraph::DarkGray);
      uptcgraph::OutTextXY(4, y + 30, rt::PStr<255>(rt::lit("Stars: experience (turns), success (podium, wins), reliability.")));
      uptcgraph::OutTextXY(4, y + 42, rt::PStr<255>(rt::lit("A guess from the public profile only.")));
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::OutTextXY(4, y + 56, rt::PStr<255>(rt::lit("W: who knows whom")));
      uptcgraph::OutTextXY(uScreen::SRX - rt::length(rt::cat(rt::lit("Fetched "), rt::sv(uScores::pv.PProfDate))) * 8, 31, rt::cat(rt::lit("Fetched "), rt::sv(uScores::pv.PProfDate)));
    }
  }
  // all players against each other; 1.0.35: every pair can be opened, and those who have left are there too.
  // The idea of the matrix with its games and turns: Player Affinity Tool by derblondehans and Whisperer
  struct Who { std::string key, name; i16 race, left; };                    // left: turn in which he went, 0 = still here
  struct Both { std::string id, year, state, name; int ra, pa, rb, pb, slots, turn, both, last; };
  static void Say(i16 x, i16 y, const std::string& t) {
    uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::SV(t.data(), (i32)std::min<size_t>(t.size(), 255))));
  }
  static rt::AStr InGame(const char* name) {
    return rt::AStr(rt::cat(rt::sv(uVPAData::c.addir), rt::SV(name, (i32)std::strlen(name))));
  }
  static std::vector<std::string> Lines(const char* name) {
    std::vector<std::string> v;
    rt::Text t;
    rt::AStr l;
    if (rt::ioresult() != 0) {
      ;
    }
    const u8 fm = rt::filemode;
    rt::filemode = 0;
    rt::assign(t, InGame(name));
    rt::iochk();
    rt::reset(t);
    rt::filemode = fm;
    if (rt::ioresult() != 0) {
      return v;
    }
    while (!rt::eof(t)) {
      rt::rd(t, l);
      rt::readln(t);
      if (rt::ioresult() != 0) {
        break;
      }
      std::string q;
      for (i32 i = 1; i <= rt::length(rt::sv(l)); i++) {
        if (l[i] != '\r') {
          q += (char)l[i];
        }
      }
      v.push_back(q);
    }
    rt::close(t);
    rt::iochk();
    if (rt::ioresult() != 0) {
      ;
    }
    return v;
  }
  static std::string Low(std::string s) {
    for (char& ch : s) {
      ch = ch >= 'A' && ch <= 'Z' ? ch + 32 : ch;
    }
    return s;
  }
  static std::string Wide(std::string s, size_t n) {
    s.resize(n, ' ');
    return s;
  }
  // the games of two players, newest first
  static std::vector<Both> Games(const std::vector<std::string>& pairs, const Who& a, const Who& b) {
    std::vector<Both> v;
    for (const bool turned : {false, true}) {
      const std::string w = (turned ? b.key + "." + a.key : a.key + "." + b.key) + ".";
      for (const std::string& l : pairs) {
        const size_t p = l.find(" = ");
        if (l.rfind(w, 0) != 0 || p == std::string::npos) {
          continue;
        }
        std::string f[10];
        size_t n = 0;
        for (size_t i = p + 3; i < l.size(); i++) {
          if (n < 9 && l[i] == (n == 0 ? '|' : ',')) {
            n++;
          } else {
            f[n] += l[i];
          }
        }
        const auto z = [&f](int i) { return std::atoi(f[i].c_str()); };
        Both g{f[1], f[2], f[3], f[9], z(4), z(5), z(6), z(7), z(8), z(0), -1, 0};
        if (turned) {
          std::swap(g.ra, g.rb);
          std::swap(g.pa, g.pb);
          g.state = g.state == "idropped" ? "hedropped" : g.state == "hedropped" ? "idropped" : g.state;
        }
        v.insert(v.begin(), g);
      }
    }
    return v;
  }
  static void Turns(std::vector<Both>& v, const Who& a, const Who& b) {
    const std::string w[2] = {Low(a.name) + "." + Low(b.name) + ".", Low(b.name) + "." + Low(a.name) + "."};
    for (const std::string& l : Lines("VPA64TURNS.INI")) {
      for (const std::string& k : w) {
        if (l.rfind(k, 0) != 0) {
          continue;
        }
        const size_t p = l.find(" = ", k.size());
        for (Both& g : v) {
          if (p != std::string::npos && l.compare(k.size(), p - k.size(), g.id) == 0) {
            std::sscanf(l.c_str() + p + 3, "%d,%d", &g.both, &g.last);
          }
        }
      }
    }
  }
  // VPA has no network: the suite sees VPA64ASK.TMP, renames it to .RUN while c2nu works, and deletes it at the end
  static bool AskSuite(const Who& a, const Who& b) {
    const rt::AStr ask = InGame("VPA64ASK.TMP"), work = InGame("VPA64ASK.RUN");
    rt::Text t;
    rt::assign(t, ask);
    rt::iochk();
    rt::rewrite(t);
    if (rt::ioresult() != 0) {
      return false;
    }
    const std::string s = a.key + " " + b.key;
    rt::writeln(t, {rt::fs(rt::SV(s.data(), (i32)s.size()))});
    rt::close(t);
    rt::iochk();
    if (rt::ioresult() != 0) {
      ;
    }
    for (int i = 0; i < 1800; i++) {                                         // 3 minutes at most
      uAuxF::Delay(100);
      if (uKeyboard::KeyPressed() && uKeyboard::ReadKey() == 27) {
        break;
      }
      const bool waits = uSysUtils::FileExists(ask);
      if (!waits && !uSysUtils::FileExists(work)) {
        return true;
      }
      if (waits && i > 40) {                                                 // nobody there
        break;
      }
    }
    if (uSysUtils::FileExists(ask)) {
      rt::Text e;
      rt::assign(e, ask);
      rt::iochk();
      rt::erase(e);
      if (rt::ioresult() != 0) {
        ;
      }
      return false;
    }
    return true;
  }
  void PairPage(const std::vector<std::string>& pairs, const Who& a, const Who& b) {
    std::vector<Both> v = Games(pairs, a, b);
    Turns(v, a, b);
    const auto place = [](int r, int p) {
      std::string s = r >= 1 && r <= 12 ? std::string((const char*)&uScores::pc.NuRaceShort[r][1], uScores::pc.NuRaceShort[r].len) : "?";
      return Wide(s, 11) + Wide(p > 0 ? std::to_string(p) + "." : "-", 4);
    };
    const int page = 30;
    int top = 0;
    std::string note;
    for (;;) {
      uptcgraph::ClearDevice();
      scr::page(true, 854);                                                  // ClearDevice goes back to 640
      uptcgraph::SetColor(uptcgraph::White);
      Say(4, 4, a.name + " and " + b.name);
      uptcgraph::SetColor(uptcgraph::LightGray);
      int sum = 0, all = 0;
      for (const Both& g : v) {
        sum += g.both > 0 ? g.both : 0;
        all += g.both >= 0;
      }
      Say(4, 18, std::to_string(v.size()) + (v.size() == 1 ? " game" : " games") + " before or beside this one" + (all ? ", " + std::to_string(sum) + " turns together in " + std::to_string(all) + " of them" : ""));
      uptcgraph::SetColor(uptcgraph::DarkGray);
      Say(4, 40, Wide("Game", 34) + Wide("Year", 6) + Wide(a.name, 14) + " " + Wide(b.name, 14) + " " + Wide("State", 12) + Wide("Players", 9) + "Turns together");
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::Line(0, 52, uScreen::SRX, 52);
      for (int i = top; i < (int)v.size() && i < top + page; i++) {
        const Both& g = v[i];
        const bool won = g.pa > 0 && (g.pb == 0 || g.pa < g.pb), lost = g.pb > 0 && (g.pa == 0 || g.pb < g.pa);
        uptcgraph::SetColor(g.state == "running" ? uptcgraph::LightCyan : won ? uptcgraph::LightGreen : lost ? uptcgraph::LightRed : uptcgraph::LightGray);
        const std::string st = g.state == "idropped" ? "1st left" : g.state == "hedropped" ? "2nd left" : g.state;
        Say(4, 58 + 12 * (i - top), Wide(g.name, 33) + " " + Wide(g.year, 6) + place(g.ra, g.pa) + place(g.rb, g.pb) + Wide(st, 12) + Wide(std::to_string(g.slots), 9) + (g.both >= 0 ? std::to_string(g.both) + " of " + std::to_string(g.last) : g.turn > 0 ? "? of " + std::to_string(g.turn) : "?"));
      }
      uptcgraph::SetColor(uptcgraph::Yellow);
      Say(4, 442, note);
      uptcgraph::SetColor(uptcgraph::LightGray);
      Say(4, 460, std::string((int)v.size() > page ? "Up/Dn: scroll   " : "") + "T: fetch the turns together (one question per game)   Esc: back");
      const u16 q = uKeyboard::ReadKey();
      if (q == 27 || q == 13) {
        return;
      }
      if (q == 18432 || q == 18688) {
        top = std::max(0, top - (q == 18432 ? 1 : page));
      } else if (q == 20480 || q == 20736) {
        top = std::max(0, std::min(top + (q == 20480 ? 1 : page), (int)v.size() - page));
      } else if ((q == 't' || q == 'T') && !v.empty()) {
        uptcgraph::SetColor(uptcgraph::Black);
        uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Black);
        uptcgraph::Bar(0, 440, uScreen::SRX, 452);
        uptcgraph::SetColor(uptcgraph::Yellow);
        Say(4, 442, "Asking planets.nu, about " + std::to_string(std::max<int>(1, (int)(v.size() - all) * 2)) + " seconds. Esc: do not wait");
        const bool ok = AskSuite(a, b);
        Turns(v, a, b);
        const long now = std::count_if(v.begin(), v.end(), [](const Both& g) { return g.both >= 0; });
        note = !ok ? "No answer: this works when VPA64 has been started from the suite." : now == 0 ? "planets.nu gave no answer: see the log of the suite." : "";
      }
    }
  }
  void Knows() {
    scr::page(true, 854);
    const std::vector<std::string> pairs = Lines("VPA64PAIRS.INI");
    std::vector<Who> who;
    for (i16 c = 1; c <= 11; c++) {
      if (uScores::pv.PProf[c].ok) {
        const auto& nm = uScores::pv.PProf[c].name;
        who.push_back({std::to_string(c), std::string((const char*)&nm[1], nm.len), c, 0});
      }
    }
    for (const std::string& l : pairs) {                                     // "xN = successor,turn", names before
      int n, r, t;
      if (std::sscanf(l.c_str(), "x%d = %d,%d", &n, &r, &t) == 3 && l[0] == 'x') {
        Who w{"x" + std::to_string(n), "?", (i16)(r >= 1 && r <= 11 ? r : 0), (i16)t};
        for (const std::string& q : pairs) {
          if (const std::string k = "name." + w.key + " = "; q.rfind(k, 0) == 0) {
            w.name = q.substr(k.size());
          }
        }
        who.push_back(w);
      }
    }
    const int n = (int)who.size();
    Bool any = !pairs.empty();
    for (const auto& q : PKnows) {
      any = any || !q.empty();
    }
    const auto head = [](const Who& w) { return w.left > 0 ? "(" + std::to_string(w.race) + ")" : std::to_string(w.race); };
    const auto text = [&](int a, int c) -> std::string {
      if (a == c) {
        return "-";
      }
      if (who[a].left == 0 && who[c].left == 0) {
        const std::string l = "," + PKnows[who[a].race], w = "," + who[c].key + ":";
        const size_t p = l.find(w);
        return p == std::string::npos ? "." : l.substr(p + w.size(), l.find(',', p + 1) - p - w.size());
      }
      const size_t m = Games(pairs, who[a], who[c]).size();
      return m ? std::to_string(m) : ".";
    };
    std::vector<std::vector<std::string>> cell(n, std::vector<std::string>(n));
    for (int a = 0; a < n; a++) {
      for (int c = 0; c < n; c++) {
        cell[a][c] = text(a, c);
      }
    }
    int cy = 0, cx = n > 1 ? 1 : 0;
    const int dx = std::min(50, (uScreen::SRX - 178) / std::max(n, 1)), dy = n > 18 ? 360 / n : 18;
    for (;;) {
      uptcgraph::ClearDevice();
      scr::page(true, 854);                                                  // ClearDevice goes back to 640
      uptcgraph::SetColor(uptcgraph::White);
      Say(4, 4, "WHO KNOWS WHOM");
      uptcgraph::SetColor(uptcgraph::LightGray);
      Say(4, 18, "Games together before or beside this one. C championship, M melee, T team game. (n): has left this game.");
      uptcgraph::Line(0, 32, uScreen::SRX, 32);
      if (!any) {
        uptcgraph::SetColor(uptcgraph::Yellow);
        Say(4, 44, "Not in VPA64PLAYERS.INI yet: fetch the players again in the suite.");
      } else {
        for (int c = 0; c < n; c++) {
          uptcgraph::SetColor(who[c].race ? uScores::pc.RaceColor[who[c].race] : uptcgraph::DarkGray);
          Say(178 + c * dx, 42, head(who[c]));
        }
        for (int a = 0; a < n; a++) {
          const int y = 60 + a * dy;
          uptcgraph::SetColor(who[a].race ? uScores::pc.RaceColor[who[a].race] : uptcgraph::DarkGray);
          Say(4, y, (head(who[a]) + " " + who[a].name).substr(0, 21));
          for (int c = 0; c < n; c++) {
            const std::string& v = cell[a][c];
            const int m = std::atoi(v.c_str());
            uptcgraph::SetColor(m <= 0 ? uptcgraph::DarkGray : m >= 10 ? uptcgraph::LightRed : m >= 5 ? uptcgraph::Yellow : m >= 3 ? uptcgraph::White : uptcgraph::LightGray);
            Say(178 + c * dx, y, v);
          }
        }
        if (n > 1 && !pairs.empty()) {
          uptcgraph::SetColor(uptcgraph::White);
          uptcgraph::Rectangle(174 + cx * dx, 57 + cy * dy, 174 + cx * dx + dx - 4, 57 + cy * dy + 13);
          const Who &a = who[cy], &b = who[cx];
          const auto gone = [&](const Who& w) { return w.left > 0 ? w.name + " left in turn " + std::to_string(w.left) + "   " : std::string(); };
          Say(4, 430, cx == cy ? a.name : a.name + " and " + b.name + ": " + (cell[cy][cx] == "." ? "no game together" : cell[cy][cx]));
          uptcgraph::SetColor(uptcgraph::LightGray);
          Say(4, 442, gone(a) + (cx == cy ? "" : gone(b)));
        }
      }
      uptcgraph::SetColor(uptcgraph::LightGray);
      const bool list = any && n > 1 && !pairs.empty();
      Say(4, 460, list ? "Arrows: choose a pair   Enter: its games   Esc: back" : any ? "Esc: back   (the games of every pair: fetch the players again in the suite)" : "Esc: back");
      k = uKeyboard::ReadKey();
      if (list && k == 18432) {
        cy = (cy + n - 1) % n;
      } else if (list && k == 20480) {
        cy = (cy + 1) % n;
      } else if (list && k == 19200) {
        cx = (cx + n - 1) % n;
      } else if (list && k == 19712) {
        cx = (cx + 1) % n;
      } else if (list && k == 13) {
        if (cx != cy) {
          PairPage(pairs, who[cy], who[cx]);
        }
      } else if (k == 27 || k == 13 || k == 119 || k == 87) {
        break;
      }
    }
    k = 0;
    scr::page(true);
  }
  void run() {
    if (cnt <= 0) {
      return;
    }
    Draw();
    do {
      k = uKeyboard::ReadKey();
      switch (k) {
      case 18688: {
        if (cur > 1) {
          --cur;
        } else {
          cur = cnt;
        }
        Draw();
        break;
      }
      case 20736: {
        if (cur < cnt) {
          ++cur;
        } else {
          cur = 1;
        }
        Draw();
        break;
      }
      case 119: case 87: {
        Knows();
        Draw();
        break;
      }
      case 15104: {
        uScreen::c.helpscr = 21;
        uptcgraph::ClearDevice();
        uScreen::Help();
        uScreen::c.helpscr = 17;
        Draw();
        break;
      }
      }
    } while (!(k == 27));
  }
};
void PProfPage(rt::Open<u8> list, i16 cnt, i16& cur) {
  PProfPage_F f_{list, cnt, cur};
  f_.run();
}

// 1.0.17: "2026-12-23 13:39" from UTC (VPA64CHAT.TXT) to local time, as VPA64CHAT.SNT has it; else unchanged
static std::string LocalDate(const std::string& s) {
  int y, mo, d, h, mi;
  if (std::sscanf(s.c_str(), "%d-%d-%d %d:%d", &y, &mo, &d, &h, &mi) != 5) {
    return s;
  }
  const long a = (14 - mo) / 12, yy = y + 4800 - a, mm = mo + 12 * a - 3;        // days since 1970
  const long long day = d + (153 * mm + 2) / 5 + 365 * yy + yy / 4 - yy / 100 + yy / 400 - 32045 - 2440588;
  const std::time_t z = day * 86400 + h * 3600 + mi * 60;
  char b[24];
  const std::tm* l = std::localtime(&z);
  return l != nullptr && std::strftime(b, sizeof b, "%Y-%m-%d %H:%M", l) > 0 ? b : s;
}

// GodPlanets 1.0.17: who wrote last?  Per race: 0 = no message, 1 = his last private message has no answer yet,
// 2 = answered, 3 = only public ones.  Notes of the Diplomatic Council do not count.  VPA64CHAT.TXT has the own
// messages of the board without the receiver (0): VPA64CHAT.SNT or the copy in the turn messages (m...) tells it
static std::array<u8, 12> MailStates() {
  struct Line { long id; i16 turn, race; char dir; std::string date, key; bool council; };
  std::vector<Line> txt, snt;
  auto load = [](const rt::AStr& name, bool chat, std::vector<Line>& out) {
    rt::Text t;
    rt::AStr l;
    if (rt::ioresult() != 0) {
      ;
    }
    const u8 fm = rt::filemode;
    rt::filemode = 0;
    rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(name)));
    rt::iochk();
    rt::reset(t);
    rt::filemode = fm;
    if (rt::ioresult() != 0) {
      return;
    }
    while (!rt::eof(t)) {
      rt::rd(t, l);
      rt::readln(t);
      if (rt::ioresult() != 0) {
        break;
      }
      std::vector<std::string> f(1);
      for (i32 i = 1; i <= rt::length(rt::sv(l)); i++) {
        const char ch = (char)l[i];
        if (ch == '\t' && f.size() < 6) {
          f.emplace_back();
        } else if (ch != '\r') {
          f.back() += ch;
        }
      }
      Line x{};
      size_t k;
      if (chat) {                                     // id, turn, date, I/P/O, race, text
        if (f.size() < 6) {
          continue;
        }
        x.id = std::atol(f[0].c_str());               // m...: 0
        x.turn = std::atoi(f[1].c_str());
        x.date = f[2];
        x.dir = f[3].empty() ? ' ' : f[3][0];
        x.race = std::atoi(f[4].c_str());
        k = 5;
      } else {                                        // (D date,) turn, race, text
        k = f[0].size() > 1 && f[0][0] == 'D' ? 1 : 0;
        if (f.size() < k + 3) {
          continue;
        }
        if (k) {                                      // local time -> UTC as in the .TXT
          std::tm m{};
          if (std::sscanf(f[0].c_str() + 1, "%d-%d-%d %d:%d", &m.tm_year, &m.tm_mon, &m.tm_mday, &m.tm_hour, &m.tm_min) == 5) {
            m.tm_year -= 1900;
            m.tm_mon -= 1;
            m.tm_isdst = -1;
            const std::time_t z = std::mktime(&m);
            char b[24];
            if (const std::tm* u = std::gmtime(&z); u != nullptr && std::strftime(b, sizeof b, "%Y-%m-%d %H:%M", u) > 0) {
              x.date = b;
            }
          }
        }
        x.turn = std::atoi(f[k].c_str());
        x.race = std::atoi(f[k + 1].c_str());
        x.dir = 'O';
        k += 2;
      }
      for (size_t i = k; i < f.size(); i++) {
        for (char ch : f[i]) {
          ch = ch >= 'A' && ch <= 'Z' ? ch + 32 : ch;
          if (((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9')) && x.key.size() < 200) {
            x.key += ch;
          }
        }
      }
      x.council = x.key.rfind("diplomaticcouncil", 0) == 0;
      out.push_back(x);
    }
    rt::close(t);
    rt::iochk();
    if (rt::ioresult() != 0) {
      ;
    }
  };
  load(rt::AStr(rt::lit("VPA64CHAT.TXT")), true, txt);
  load(rt::AStr(rt::lit("VPA64CHAT.SNT")), false, snt);
  // the same text: the copy in the turn messages has a headline before it
  auto same = [](const Line& a, const Line& b) {
    const std::string x = a.key.substr(0, 40), y = b.key.substr(0, 40);
    return a.turn == b.turn && !x.empty() && !y.empty() && (x == y || a.key.find(y) != std::string::npos || b.key.find(x) != std::string::npos);
  };
  auto after = [](const Line& a, const Line& b) {     // a not before b
    if (a.id > 0 && b.id > 0) {
      return a.id > b.id;
    }
    return a.turn != b.turn ? a.turn > b.turn : a.date.empty() || b.date.empty() || a.date >= b.date;
  };
  std::array<u8, 12> res{};
  for (i16 r = 1; r <= 11; r++) {
    const Line* last = nullptr;
    for (const Line& x : txt) {
      if (x.race != r || r == uVPAData::v.player || x.council) {
        continue;
      }
      if (x.dir == 'P' && res[r] == 0) {
        res[r] = 3;
      }
      if (x.dir != 'I' || (x.id == 0 && std::any_of(txt.begin(), txt.end(), [&](const Line& y) { return y.id > 0 && y.dir != 'O' && y.race == r && same(x, y); }))) {
        continue;
      }
      if (last == nullptr || after(x, *last)) {
        last = &x;
      }
    }
    if (last == nullptr) {
      continue;
    }
    bool done = false;
    for (const Line& x : txt) {
      if (x.dir != 'O' || !after(x, *last)) {
        continue;
      }
      auto to_r = [&](const Line& y) { return y.dir == 'O' && y.id == 0 && y.race == r && same(x, y); };
      if (x.id > 0) {
        done = done || x.race == r || (x.race == 0 && (std::any_of(txt.begin(), txt.end(), to_r) || std::any_of(snt.begin(), snt.end(), to_r)));
      } else if (x.race == r) {                       // a turn message without its place in time: only if the board has it not
        done = done || std::none_of(txt.begin(), txt.end(), [&](const Line& y) { return y.dir == 'O' && y.id > 0 && same(x, y); });
      }
    }
    for (const Line& x : snt) {                       // sent, but not yet seen on the board
      done = done || (x.race == r && after(x, *last) && std::none_of(txt.begin(), txt.end(), [&](const Line& y) { return y.dir == 'O' && y.id > 0 && same(x, y); }));
    }
    rt::AStr s;
    for (i16 i = 1; i <= uMessages::ChatOutCount(); i++) {
      done = done || uMessages::ChatOutRead(i, s) == r;        // waits for the upload
    }
    res[r] = done ? 2 : 1;
  }
  return res;
}

struct NuDiplomacy_F {
  std::array<u8, 12> mail{};
  rt::Arr<rt::Arr<Char,1,20>,1,11> RName;
  rt::File f;
  rt::Arr<u8,1,11> row;
  i16 rows;
  i16 cur;
  i16 i;
  rt::Arr<rt::AStr,1,11> ChSeen;
  rt::Arr<i16,1,11> NewCnt;
  Bool SeenNew;
  u16 chh;
  i16 mx;
  i16 my;
  rt::PStr<80> msg;
  Bool canEdit;
  static constexpr int Y0 = 56;
  i16 Limit(i16 level) {
    i16 Limit_r;
    switch (level) {
    case 2: {
      Limit_r = uNuGame::NuSetInt(rt::AStr(rt::lit("maxsafepassage")));
      break;
    }
    case 3: {
      Limit_r = uNuGame::NuSetInt(rt::AStr(rt::lit("maxshareintel")));
      break;
    }
    case 4: {
      Limit_r = uNuGame::NuSetInt(rt::AStr(rt::lit("maxallies")));
      break;
    }
    default: {
      Limit_r = 99;
      break;
    }
    }
    return Limit_r;
  }
  // 4.1.49: new messages. The ids of the messages already read (Enter) are
  // kept in VPA64CHAT.SEE, one "race<tab>id" a line. Without the file, the
  // messages of earlier turns count as read.
  struct ChLine_F {
    NuDiplomacy_F& up;
    rt::AStr l;
    rt::AStr& id;
    i16& tu;
    i16& ra;
    i16 code;
    rt::AStr d;
    Bool ChLine_r;
    rt::AStr Fld() {
      i16 p;
      rt::AStr Fld_r;
      p = rt::pos(rt::lit("\011"), rt::sv(l));
      if (p == 0) {
        Fld_r = l;
        l = rt::lit("");
      } else {
        Fld_r = rt::copya(rt::sv(l), 1, p - 1);
        rt::del(l, 1, p);
      }
      return Fld_r;
    }
    Bool run() {
      id = Fld();
      rt::val(rt::sv(Fld()), tu, code);
      d = Fld();
      // date
      d = rt::cata(rt::sv(Fld()), rt::lit(" "));
      rt::val(rt::sv(Fld()), ra, code);
      ChLine_r = !rt::empty(id) && ra >= 1 && ra <= 11 && ra != uVPAData::v.player && rt::in(d[1], {{'I','I'}, {'P','P'}});
      return ChLine_r;
    }
  };
  Bool ChLine(rt::AStr l, rt::AStr& id, i16& tu, i16& ra) {
    ChLine_F f_{*this, l, id, tu, ra};
    return f_.run();
  }
  void ChSeenSave() {
    rt::Text t;
    i16 r;
    i16 p;
    rt::AStr s;
    if (rt::ioresult() != 0) {
      ;
    }
    rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64CHAT.SEE")));
    rt::iochk();
    rt::rewrite(t);
    if (rt::ioresult() != 0) {
      return;
    }
    for (rt::Up f17(r, 1, 11); f17.go; f17.next()) {
      s = rt::copya(rt::sv(ChSeen[r]), 2, rt::length(rt::sv(ChSeen[r])));
      while (!rt::empty(s)) {
        p = rt::pos(rt::lit("|"), rt::sv(s));
        if (p == 0) {
          p = (i64)rt::length(rt::sv(s)) + 1;
        }
        if (p > 1) {
          rt::writeln(t, {rt::fi(r), rt::fs(rt::lit("\011")), rt::fs(rt::sv(rt::copya(rt::sv(s), 1, p - 1)))});
          rt::iochk();
        }
        rt::del(s, 1, p);
      }
    }
    rt::close(t);
    rt::iochk();
    if (rt::ioresult() != 0) {
      ;
    }
  }
  // only: 0 = count the new ones of all players, r = mark those of r as read
  void ChScan(i16 only) {
    rt::Text t;
    rt::AStr l;
    rt::AStr id;
    i16 tu;
    i16 ra;
    i16 r;
    i16 code;
    i16 p;
    u8 fm;
    Bool chg;
    chg = uAuxF::No;
    if (only == 0) {
      for (rt::Up f18(r, 1, 11); f18.go; f18.next()) {
        ChSeen[r] = rt::lit("|");
        NewCnt[r] = 0;
      }
      SeenNew = uAuxF::No;
      if (rt::ioresult() != 0) {
        ;
      }
      fm = rt::filemode;
      rt::filemode = 0;
      rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64CHAT.SEE")));
      rt::iochk();
      rt::reset(t);
      rt::filemode = fm;
      if (rt::ioresult() != 0) {
        SeenNew = uAuxF::Yes;
      } else {
        while (!rt::eof(t)) {
          rt::rd(t, l); rt::readln(t);
          if (rt::ioresult() != 0) {
            break;
          }
          p = rt::pos(rt::lit("\011"), rt::sv(l));
          if (p == 0) {
            continue;
          }
          rt::val(rt::sv(rt::copya(rt::sv(l), 1, p - 1)), r, code);
          if (code == 0 && r >= 1 && r <= 11) {
            ChSeen[r] = rt::cata(rt::sv(ChSeen[r]), rt::sv(rt::copya(rt::sv(l), p + 1, 40)), rt::lit("|"));
          }
        }
        rt::close(t);
        rt::iochk();
      }
    } else {
      NewCnt[only] = 0;
    }
    if (rt::ioresult() != 0) {
      ;
    }
    fm = rt::filemode;
    rt::filemode = 0;
    rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64CHAT.TXT")));
    rt::iochk();
    rt::reset(t);
    rt::filemode = fm;
    if (rt::ioresult() != 0) {
      return;
    }
    while (!rt::eof(t)) {
      rt::rd(t, l); rt::readln(t);
      if (rt::ioresult() != 0) {
        break;
      }
      if (!ChLine(l, id, tu, ra)) {
        continue;
      }
      if (only != 0 && ra != only) {
        continue;
      }
      if (rt::pos(rt::sv(rt::cata(rt::lit("|"), rt::sv(id), rt::lit("|"))), rt::sv(ChSeen[ra])) > 0) {
        continue;
      }
      if (only != 0 || (SeenNew && tu < uVPAData::c.today)) {
        ChSeen[ra] = rt::cata(rt::sv(ChSeen[ra]), rt::sv(id), rt::lit("|"));
        chg = uAuxF::Yes;
      } else {
        ++NewCnt[ra];
      }
    }
    rt::close(t);
    rt::iochk();
    if (rt::ioresult() != 0) {
      ;
    }
    if (chg && uVPAData::c.RWMode) {
      ChSeenSave();
    }
  }
  // 1.0.20: the columns; the page is as wide as they need it: whole names, the envelope has a column of its own
  i16 LX[6], XE, XO, XM, NL;
  void Columns() {
    int nl = 6;
    for (i16 n = 1; n <= rows; n++) {
      nl = std::max(nl, (int)PlName(row[n]).len);
    }
    const int ex = uScores::pv.PProfOK ? 44 : 0;
    auto need = [&](int gap, int n) { return 144 + n * 8 + 12 + ex + 6 * gap + 4 + 104 + 12 + 20; };
    const int w = std::min(scr::LW, std::max(640, need(60, nl)));
    scr::page(true, w);
    while (nl > 10 && need(48, nl) > w) {
      --nl;
    }
    if (need(48, nl) > w) {                             // 640 columns: as before, a little to the left
      static const i16 x[6] = {260, 306, 344, 382, 420, 466};
      std::copy(x, x + 6, LX);
      NL = uScores::pv.PProfOK ? 10 : 14;
      XE = 226;
      XO = 512;
      XM = 619;
      return;
    }
    NL = nl;
    XM = w - 20;
    XO = XM - 12 - 104;
    const int l = 144 + nl * 8 + 12;
    XE = l;
    const int gap = std::min(72, (XO - 4 - l - ex) / 6);
    for (int k = 0; k < 6; k++) {
      LX[k] = l + ex + k * gap;
    }
  }
  // 1.0.17: his messages, read ones stay: 0 = new, 1 = read, no answer yet (open), 2 = answered (with an arrow), 3 = only to all (open)
  void MailSign(i16 x, i16 y, int state) {
    uptcgraph::SetColor(state == 2 ? uptcgraph::LightGreen : state == 3 ? uptcgraph::DarkGray : uptcgraph::Yellow);
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    if (state == 0) {
      Envelope(x, y);
    } else if (state == 2) {
      uptcgraph::Rectangle(x, y, x + 10, y + 8);
      uptcgraph::Line(x, y, x + 5, y + 5);
      uptcgraph::Line(x + 5, y + 5, x + 10, y);
      uptcgraph::Line(x + 12, y + 4, x + 17, y + 4);
      uptcgraph::Line(x + 15, y + 2, x + 17, y + 4);
      uptcgraph::Line(x + 15, y + 6, x + 17, y + 4);
    } else {
      uptcgraph::Rectangle(x, y + 3, x + 14, y + 10);
      uptcgraph::Line(x, y + 3, x + 7, y - 2);
      uptcgraph::Line(x + 7, y - 2, x + 14, y + 3);
      uptcgraph::Line(x, y + 3, x + 7, y + 7);
      uptcgraph::Line(x + 7, y + 7, x + 14, y + 3);
    }
  }
  void Envelope(i16 x, i16 y) {
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::Rectangle(x, y, x + 14, y + 8);
    uptcgraph::Line(x, y, x + 7, y + 5);
    uptcgraph::Line(x + 7, y + 5, x + 14, y);
  }
  rt::PStr<255> PlName(i16 r) {
    rt::PStr<255> PlName_r;
    if (!rt::empty(uNuGame::v.NuRel[r].name)) {
      rt::sassign(PlName_r, rt::sv(uNuGame::v.NuRel[r].name));
    } else {
      rt::sassign(PlName_r, rt::sv(uNuGame::v.NuPlName[r]));
    }
    return PlName_r;
  }
  void DrawRow(i16 n) {
    i16 r;
    i16 l;
    i16 y;
    rt::PStr<80> s;
    r = row[n];
    y = Y0 + (n - 1) * 16;
    uScreen::Clear(1, y - 4, uScreen::SRX - 1, y + 11);
    {
      auto& w3 = uNuGame::v.NuRel[r];
      rt::sassign(s, rt::sv(RName[r]));
      uStrF::Trim(rt::as<rt::PStr<255>>(s));
      uptcgraph::SetColor(uScores::pc.RaceColor[r]);
      uptcgraph::OutTextXY(4, y, rt::PStr<255>(rt::sv(s)));
      uptcgraph::SetColor(uptcgraph::LightGray);
      if (uScores::pv.PProfOK) {
        // 4.1.34: stars of the profile
        if (uScores::pv.PProf[r].nt > 0) {
          uptcgraph::SetColor(uptcgraph::White);
        }
        // 4.1.41: played together before
        uptcgraph::OutTextXY(144, y, rt::copy(rt::sv(PlName(r)), 1, NL));
        uptcgraph::SetColor(uptcgraph::LightGray);
        if (uScores::pv.PProf[r].ok && rt::empty(uScores::pv.PProf[r].err)) {
          uScores::PStars(XE, y, uScores::pv.PProf[r].stars, uAuxF::No);
        }
      } else {
        uptcgraph::OutTextXY(144, y, rt::copy(rt::sv(PlName(r)), 1, NL));
      }
      if (r == uVPAData::v.player) {
        // 4.1.35: own row - nothing to offer to oneself
        ;
      } else {
        for (rt::Up f19(l, -1, 4); f19.go; f19.next()) {
          if (l == w3.lnew) {
            if (w3.lnew != w3.lto) {
              uptcgraph::SetColor(uptcgraph::Yellow);
            } else {
              uptcgraph::SetColor(uptcgraph::White);
            }
            uptcgraph::OutTextXY(LX[l + 1], y, rt::PStr<255>(rt::lit("[X]")));
          } else if (l == w3.lto) {
            uptcgraph::SetColor(uptcgraph::DarkGray);
            uptcgraph::OutTextXY(LX[l + 1], y, rt::PStr<255>(rt::lit("(x)")));
          } else {
            uptcgraph::SetColor(uptcgraph::DarkGray);
            uptcgraph::OutTextXY(LX[l + 1] + 8, y, rt::PStr<255>(rt::lit(".")));
          }
        }
      }
      if (r != uVPAData::v.player) {
        if (w3.lfrom >= 4 && w3.lnew >= 4) {
          uptcgraph::SetColor(uptcgraph::LightCyan);
        } else if (w3.lfrom >= 2 && w3.lnew >= 2) {
          uptcgraph::SetColor(uptcgraph::LightGreen);
        } else if (w3.lfrom < 0) {
          uptcgraph::SetColor(uptcgraph::LightRed);
        } else {
          uptcgraph::SetColor(uptcgraph::LightGray);
        }
        if (uVPAData::c.Race[r] == 7) {
          uptcgraph::SetColor(uVPA2::NuWebColor(r));
        }
        // 4.1.80: Crystals - his web mines
        uptcgraph::OutTextXY(XO, y, uNuGame::NuRelName(w3.lfrom));
      }
      if (NewCnt[r] > 0) {
        // 4.1.49: new messages from him
        MailSign(XM, y - 1, 0);
      } else if (mail[r] > 0) {
        MailSign(XM, y - 1, mail[r]);
      }
    }
    if (n == cur) {
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::Rectangle(2, y - 4, uScreen::SRX - 2, y + 11);
    }
  }
  void DrawFoot() {
    i16 y;
    i16 l;
    rt::PStr<80> s;
    Bool crys;
    y = Y0 + rows * 16 + 8;
    uScreen::Clear(0, y, uScreen::SRX, y + 84);
    // 4.1.80: was y+71
    crys = uAuxF::No;
    // 4.1.80: a Crystal player other than us
    for (rt::Up f20(l, 1, rows); f20.go; f20.next()) {
      if (row[l] != uVPAData::v.player && uVPAData::c.Race[row[l]] == 7) {
        crys = uAuxF::Yes;
      }
    }
    if (crys) {
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::OutTextXY(4, y + 76, rt::PStr<255>(rt::lit("Crystal webs:       = safe         = hits      = hits + drain        = unknown")));
      uptcgraph::SetColor(uptcgraph::LightGreen);
      uptcgraph::OutTextXY(116, y + 76, rt::PStr<255>(rt::lit("green")));
      uptcgraph::SetColor(uptcgraph::Yellow);
      uptcgraph::OutTextXY(228, y + 76, rt::PStr<255>(rt::lit("yellow")));
      uptcgraph::SetColor(uptcgraph::LightRed);
      uptcgraph::OutTextXY(348, y + 76, rt::PStr<255>(rt::lit("red")));
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(508, y + 76, rt::PStr<255>(rt::lit("white")));
    }
    uptcgraph::SetColor(uptcgraph::LightGray);
    rt::sassign(s, rt::lit("Limits:"));
    for (rt::Up f21(l, 2, 4); f21.go; f21.next()) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit("  "), rt::sv(uNuGame::NuRelName(l)), rt::lit(" "), rt::sv(uStrF::NStr0(uNuGame::NuRelUsed(l, 0)))));
      if (Limit(l) < rows) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("/"), rt::sv(uStrF::NStr(Limit(l)))));
      }
    }
    uptcgraph::OutTextXY(4, y, rt::PStr<255>(rt::sv(s)));
    uptcgraph::SetColor(uptcgraph::DarkGray);
    uptcgraph::OutTextXY(4, y + 12, rt::PStr<255>(rt::lit("Share Intel also uses a Safe Passage slot, a Full Alliance one at each level.")));
    uptcgraph::SetColor(uptcgraph::LightGreen);
    uptcgraph::OutTextXY(4, y + 28, rt::PStr<255>(rt::lit("green")));
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(52, y + 28, rt::PStr<255>(rt::lit("= both offer Safe Passage or more (peace)")));
    uptcgraph::SetColor(uptcgraph::LightCyan);
    uptcgraph::OutTextXY(404, y + 28, rt::PStr<255>(rt::lit("cyan")));
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(444, y + 28, rt::PStr<255>(rt::lit("= allied")));
    uptcgraph::SetColor(uptcgraph::Yellow);
    uptcgraph::OutTextXY(4, y + 40, rt::PStr<255>(rt::lit("[X]")));
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(36, y + 40, rt::PStr<255>(rt::lit("= changed here, sent with the turn")));
    uptcgraph::SetColor(uptcgraph::DarkGray);
    uptcgraph::OutTextXY(332, y + 40, rt::PStr<255>(rt::lit("(x)")));
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(364, y + 40, rt::PStr<255>(rt::lit("= level the host has now")));
    if (uScores::pv.PProfOK && rt::empty(msg)) {
      // 4.1.41
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(4, y + 52, rt::PStr<255>(rt::lit("white name")));
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::OutTextXY(92, y + 52, rt::PStr<255>(rt::lit("= you have played with him before (P: the games)")));
    }
    if (rt::empty(msg)) {
      // 4.1.49
      // 1.0.17: read ones stay
      MailSign(4, y + 63, 0);
      MailSign(84, y + 63, 1);
      MailSign(284, y + 63, 2);
      MailSign(404, y + 63, 3);
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::OutTextXY(28, y + 64, rt::PStr<255>(rt::lit("= new")));
      uptcgraph::OutTextXY(108, y + 64, rt::PStr<255>(rt::lit("= read, not answered")));
      uptcgraph::OutTextXY(308, y + 64, rt::PStr<255>(rt::lit("= answered")));
      uptcgraph::OutTextXY(428, y + 64, rt::PStr<255>(rt::lit("= only to all, read")));
    }
    if (!rt::empty(msg)) {
      uptcgraph::SetColor(uptcgraph::LightRed);
      uptcgraph::OutTextXY(4, y + 56, rt::PStr<255>(rt::sv(msg)));
    }
  }
  void DrawAll() {
    i16 n;
    i16 l;
    mail = MailStates();
    uptcgraph::ClearDevice();
    Columns();
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(0, 0, rt::cat(rt::lit("Turn "), rt::sv(uStrF::NStr(rt::nn(uVPAData::v.TTurn)->turn))));
    uptcgraph::OutTextXY(uScreen::SRX + 1 - 144, 0, rt::PStr<255>(rt::lit("D I P L O M A C Y")));
    uptcgraph::Line(uScreen::SRX + 1 - 144, 9, uScreen::SRX, 9);
    uptcgraph::SetColor(uptcgraph::LightGray);
    if (canEdit) {
      uptcgraph::OutTextXY(0, 14, rt::PStr<255>(rt::lit("Up/Dn player  Left/Right level  Enter messages  A advantages  P profile  F1 Esc")));
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(0, 14, rt::PStr<255>(rt::lit("Up/Dn         Left/Right        Enter           A             P          F1 Esc")));
    } else {
      uptcgraph::OutTextXY(0, 14, rt::PStr<255>(rt::lit("View only.   Enter - messages   A - advantages   P - profile   Esc - leave")));
    }
    // 4.1.34
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(4, 36, rt::PStr<255>(rt::lit("Race")));
    uptcgraph::OutTextXY(144, 36, rt::PStr<255>(rt::lit("Player")));
    if (uScores::pv.PProfOK) {
      uptcgraph::OutTextXY(XE, 36, rt::PStr<255>(rt::lit("Exp")));
    }
    // 4.1.34
    for (rt::Up f22(l, -1, 4); f22.go; f22.next()) {
      uptcgraph::OutTextXY(LX[l + 1], 36, rt::PStr<255>(rt::sv(uScores::pc.NuDiplomacy_LN[l])));
    }
    uptcgraph::OutTextXY(XO, 36, rt::PStr<255>(rt::lit("they offer")));
    uptcgraph::Line(0, 28, uScreen::SRX, 28);
    uptcgraph::Line(0, 48, uScreen::SRX, 48);
    for (rt::Up f23(n, 1, rows); f23.go; f23.next()) {
      DrawRow(n);
    }
    DrawFoot();
  }
  // 4.1.22: the messages from and to one player (VPA64CHAT.TXT written by
  // c2nu), messages waiting to be sent (VPA64CHAT.OUT) and a note of one's own
  // (VPA64NOTE.INI)
  // 4.1.47: OutTextXY with readable capital Oe/Ue (CP437 $99/$9A)
  void ChatOut(i16 x, i16 y, const rt::PStr<255>& t) {
    i16 i;
    i16 a;
    i16 b;
    i16 c_;
    u8 g;
    uptcgraph::OutTextXY(x, y, t);
    c_ = uptcgraph::GetColor();
    for (rt::Up f24(i, 1, t.len); f24.go; f24.next()) {
      if (t[i] == 0x99 || t[i] == 0x9A) {
        uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Black);
        uptcgraph::Bar(x + (i - 1) * 8, y, x + i * 8 - 1, y + 7);
        for (rt::Up f25(a, 0, 7); f25.go; f25.next()) {
          if (t[i] == 0x99) {
            g = uScores::pc.ChatOut_GO[a];
          } else {
            g = uScores::pc.ChatOut_GU[a];
          }
          for (rt::Up f26(b, 0, 7); f26.go; f26.next()) {
            if (((i64)rt::shru(g, 7 - b) & 1) != 0) {
              uptcgraph::PutPixel(x + (i - 1) * 8 + b, y + a, c_);
            }
          }
        }
      }
    }
  }
  struct Chat_F {
    NuDiplomacy_F& up;
    i16 r;
    rt::Arr<uScores::TMsg,1,200> m;
    i16 n;
    i16 top;
    rt::PStr<60> note;
    u16 k;
    rt::AStr inp;
    rt::PStr<20> rs;
    i16 lbot;
    Bool toall;                                                // 1.0.53: A: a new message to all
    static constexpr int MaxM = 200;
    static constexpr int W = 52;
    // 4.1.72: lowest line of the list (the editor sits below)
    rt::AStr Field(rt::AStr& l) {
      i16 p;
      rt::AStr Field_r;
      p = rt::pos(rt::lit("\011"), rt::sv(l));
      if (p == 0) {
        p = (i64)rt::length(rt::sv(l)) + 1;
      }
      Field_r = rt::copya(rt::sv(l), 1, p - 1);
      rt::del(l, 1, p);
      return Field_r;
    }
    // 4.1.35: letters and digits only, small - to find the same text twice
    rt::AStr MKey(const rt::AStr& s) {
      i16 i;
      Char c_;
      rt::AStr k;
      rt::AStr MKey_r;
      k = rt::lit("");
      for (rt::Up f27(i, 1, rt::length(rt::sv(s))); f27.go; f27.next()) {
        c_ = rt::lowcase(s[i]);
        if (rt::in(c_, {{'a','z'}, {'0','9'}})) {
          k = rt::cata(rt::sv(k), rt::chs(c_));
        }
      }
      MKey_r = k;
      return MKey_r;
    }
    Char Side(const uScores::TMsg& x) {
      return Mine(x) ? (Char)'O' : x.dir;                      // 1.0.53: own ones to all are of the same side
    }
    Bool Mine(const uScores::TMsg& x) {
      Bool Mine_r;
      Mine_r = rt::in(x.dir, {{'O','O'}, {'Q','Q'}}) || (x.dir == 'P' && x.ra == uVPAData::v.player);
      return Mine_r;
    }
    Bool Before(const uScores::TMsg& a, const uScores::TMsg& b) {
      Bool Before_r;
      if ((a.dir == 'Q') != (b.dir == 'Q')) {
        Before_r = b.dir == 'Q';
      } else if (a.turn != b.turn) {
        Before_r = a.turn < b.turn;
      } else if (!rt::empty(a.date) && !rt::empty(b.date)) {
        Before_r = rt::cmp(rt::sv(a.date), rt::sv(b.date)) < 0;
      } else {
        Before_r = uAuxF::No;
      }
      return Before_r;
    }
    // one copy of each message (the board and the turn message of planets.nu,
    // a sent one and its copy that comes back), then in the order of time
    void Tidy() {
      i16 i;
      i16 j;
      rt::AStr ki;
      rt::AStr kj;
      rt::Arr<Bool,1,200> drop;
      Bool same;
      uScores::TMsg x;
      for (rt::Up f28(i, 1, n); f28.go; f28.next()) {
        drop[i] = uAuxF::No;
      }
      for (rt::Up f29(i, 1, n); f29.go; f29.next()) {
        if (drop[i]) {
          continue;
        }
        ki = MKey(m[i].txt);
        for (rt::Up f30(j, i + 1, n); f30.go; f30.next()) {
          if (((drop[j] || Side(m[j]) != Side(m[i])) || m[j].dir == 'Q') || m[i].dir == 'Q') {
            continue;
          }
          kj = MKey(m[j].txt);
          if (rt::length(rt::sv(ki)) < 12 || rt::length(rt::sv(kj)) < 12) {
            same = rt::cmp(rt::sv(ki), rt::sv(kj)) == 0 && m[i].turn == m[j].turn;
          } else if (rt::length(rt::sv(ki)) <= rt::length(rt::sv(kj))) {
            same = rt::pos(rt::sv(ki), rt::sv(kj)) > 0;
          } else {
            same = rt::pos(rt::sv(kj), rt::sv(ki)) > 0;
          }
          if (!same) {
            continue;
          }
          if (m[j].ra != m[i].ra) {
            m[i].ra = -1;
          }
          // one message to several players
          if ((rt::empty(m[i].date) && !rt::empty(m[j].date)) || rt::length(rt::sv(kj)) < rt::length(rt::sv(ki))) {
            // keep the one with date / without the headline
            if (rt::empty(m[j].date)) {
              rt::sassign(m[j].date, rt::sv(m[i].date));
            }
            // 4.1.66: the date stays
            m[j].ra = m[i].ra;
            m[i] = m[j];
            ki = kj;
          } else if (rt::empty(m[i].date)) {
            rt::sassign(m[i].date, rt::sv(m[j].date));
          }
          drop[j] = uAuxF::Yes;
        }
      }
      j = 0;
      for (rt::Up f31(i, 1, n); f31.go; f31.next()) {
        if (!drop[i]) {
          ++j;
          if (j != i) {
            m[j] = m[i];
          }
        }
      }
      n = j;
      for (rt::Up f32(i, 2, n); f32.go; f32.next()) {
        // stable insertion sort
        x = m[i];
        j = i - 1;
        while (j >= 1 && Before(x, m[j])) {
          m[j + 1] = m[j];
          --j;
        }
        m[j + 1] = x;
      }
    }
    void Load() {
      rt::Text t;
      rt::AStr l;
      rt::AStr a;
      Char d;
      i16 tu;
      i16 ra;
      i16 code;
      i16 pass;
      i16 i;
      rt::AStr oc;
      u8 fm;
      n = 0;
      for (rt::Up f33(pass, 1, 3); f33.go; f33.next()) {
        if (rt::ioresult() != 0) {
          ;
        }
        fm = rt::filemode;
        rt::filemode = 0;
        switch (pass) {
        case 1: {
          rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64CHAT.TXT")));
          rt::iochk();
          break;
        }
        case 2: {
          rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64CHAT.SNT")));
          rt::iochk();
          break;
        }
        case 3: {
          rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64CHAT.OUT")));
          rt::iochk();
          break;
        }
        }
        rt::reset(t);
        rt::filemode = fm;
        if (rt::ioresult() != 0) {
          continue;
        }
        while (!rt::eof(t)) {
          rt::rd(t, l); rt::readln(t);
          if (rt::ioresult() != 0) {
            break;
          }
          if (pass == 1) {
            a = Field(l);
            // id
            rt::val(rt::sv(Field(l)), tu, code);
            a = Field(l);
            // date
            {
              std::string u;
              for (i32 q = 1; q <= rt::length(rt::sv(a)); q++) {
                u += (char)a[q];
              }
              u = LocalDate(u);
              if ((i32)u.size() == rt::length(rt::sv(a))) {
                for (i32 q = 1; q <= (i32)u.size(); q++) {
                  a[q] = (Char)u[q - 1];
                }
              }
            }
            d = rt::cata(rt::sv(Field(l)), rt::lit(" "))[1];
          } else {
            a = rt::lit("");
            if (pass == 2 && rt::cmp(rt::sv(rt::copya(rt::sv(l), 1, 1)), rt::lit("D")) == 0) {
              a = Field(l);
              rt::del(a, 1, 1);
            }
            // 4.1.66: sent at
            rt::val(rt::sv(Field(l)), tu, code);
            if (pass == 2) {
              d = 'O';
            } else {
              d = 'Q';
            }
          }
          rt::val(rt::sv(Field(l)), ra, code);
          if (rt::empty(l) || n >= MaxM) {
            continue;
          }
          if (r == uVPAData::v.player) {
            // 4.1.35: own row - public ones and all one has sent
            if (!rt::in(d, {{'P','P'}, {'O','O'}, {'Q','Q'}})) {
              continue;
            }
          } else if (ra != r && !(ra == uVPAData::v.player && rt::in(d, {{'P','P'}, {'O','O'}}))) {
            continue;                                          // 1.0.53: what we wrote to all he got too
          }
          ++n;
          m[n].dir = d;
          m[n].turn = tu;
          m[n].ra = ra;
          rt::sassign(m[n].date, rt::sv(rt::copya(rt::sv(a), 1, 16)));
          m[n].txt = l;
        }
        rt::close(t);
        rt::iochk();
      }
      // 4.1.42: the outbox of this turn (written here or in the message editor)
      for (rt::Up f34(i, 1, uMessages::ChatOutCount()); f34.go; f34.next()) {
        if (n >= MaxM) {
          break;
        }
        ra = uMessages::ChatOutRead(i, oc);
        if ((rt::empty(oc) || ra < 1) || ra > 11) {
          continue;
        }
        if (r == uVPAData::v.player) {
          if (n > 0 && m[n].dir == 'Q' && rt::cmp(rt::sv(m[n].txt), rt::sv(oc)) == 0) {
            m[n].ra = -1;
            continue;
          }
        } else if (ra != r) {
          continue;
        }
        ++n;
        m[n].dir = 'Q';
        m[n].turn = uVPAData::c.today;
        m[n].ra = ra;
        m[n].date.len = 0;
        m[n].txt = oc;
      }
      Tidy();
    }
    void LoadNote() {
      rt::Text t;
      rt::PStr<255> l;
      i16 p;
      i16 ra;
      i16 code;
      u8 fm;
      note.len = 0;
      if (rt::ioresult() != 0) {
        ;
      }
      fm = rt::filemode;
      rt::filemode = 0;
      rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64NOTE.INI")));
      rt::iochk();
      rt::reset(t);
      rt::filemode = fm;
      if (rt::ioresult() != 0) {
        return;
      }
      while (!rt::eof(t)) {
        rt::rd(t, l); rt::readln(t);
        if (rt::ioresult() != 0) {
          break;
        }
        p = rt::pos(rt::lit("="), rt::sv(l));
        if (p == 0) {
          continue;
        }
        rt::val(rt::sv(rt::copy(rt::sv(l), 1, p - 1)), ra, code);
        if (code == 0 && ra == r) {
          rt::sassign(note, rt::sv(rt::copy(rt::sv(l), p + 1, 60)));
        }
      }
      rt::close(t);
      rt::iochk();
    }
    void SaveNote() {
      rt::Text t;
      rt::Text o;
      rt::PStr<255> l;
      i16 p;
      i16 ra;
      i16 code;
      Bool have;
      if (rt::ioresult() != 0) {
        ;
      }
      rt::assign(o, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64NOTE.NEW")));
      rt::iochk();
      rt::rewrite(o);
      if (rt::ioresult() != 0) {
        return;
      }
      have = uAuxF::No;
      rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64NOTE.INI")));
      rt::iochk();
      rt::reset(t);
      if (rt::ioresult() == 0) {
        while (!rt::eof(t)) {
          rt::rd(t, l); rt::readln(t);
          if (rt::ioresult() != 0) {
            break;
          }
          p = rt::pos(rt::lit("="), rt::sv(l));
          rt::val(rt::sv(rt::copy(rt::sv(l), 1, p - 1)), ra, code);
          if (p > 0 && code == 0 && ra == r) {
            if (!rt::empty(note)) {
              rt::writeln(o, {rt::fi(r), rt::fs(rt::lit("=")), rt::fs(rt::sv(note))});
              rt::iochk();
            }
            have = uAuxF::Yes;
          } else {
            rt::writeln(o, {rt::fs(rt::sv(l))});
            rt::iochk();
          }
        }
        rt::close(t);
        rt::iochk();
        rt::erase(t);
        if (rt::ioresult() != 0) {
          ;
        }
      }
      if (!have && !rt::empty(note)) {
        rt::writeln(o, {rt::fi(r), rt::fs(rt::lit("=")), rt::fs(rt::sv(note))});
        rt::iochk();
      }
      rt::close(o);
      rt::iochk();
      rt::rename(o, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64NOTE.INI")));
      if (rt::ioresult() != 0) {
        ;
      }
    }
    // line number "want" of the text, broken at blanks; the result of the
    // function is the number of lines of the text
    i16 Wrap(const rt::AStr& s, i16 want, rt::PStr<255>& res) {
      i16 p;
      i16 e;
      i16 cnt;
      i16 b;
      i16 Wrap_r;
      p = 1;
      cnt = 0;
      res.len = 0;
      while (p <= rt::length(rt::sv(s))) {
        e = p + W - 1;
        if (e >= rt::length(rt::sv(s))) {
          e = rt::length(rt::sv(s));
        } else {
          b = e;
          while (b > p && s[b + 1] != ' ' && s[b] != ' ') {
            --b;
          }
          if (b > p) {
            e = b;
          }
        }
        ++cnt;
        if (cnt == want) {
          rt::sassign(res, rt::sv(rt::copya(rt::sv(s), p, e - p + 1)));
        }
        p = e + 1;
        while (p <= rt::length(rt::sv(s)) && s[p] == ' ') {
          ++p;
        }
      }
      if (cnt == 0) {
        cnt = 1;
      }
      Wrap_r = cnt;
      return Wrap_r;
    }
    i16 Lines(const rt::AStr& s) {
      rt::PStr<255> dummy;
      i16 Lines_r;
      Lines_r = Wrap(s, 0, dummy);
      return Lines_r;
    }
    rt::PStr<255> RN(i16 x) {
      rt::PStr<255> q;
      rt::PStr<255> RN_r;
      if (x >= 1 && x <= 11) {
        rt::sassign(q, rt::sv(up.RName[x]));
        uStrF::Trim(q);
        rt::sassign(RN_r, rt::sv(q));
      } else {
        rt::sassign(RN_r, rt::lit("\?"));
      }
      return RN_r;
    }
    void Draw() {
      i16 i;
      i16 j;
      i16 y;
      i16 h;
      i16 x;
      i16 cnt;
      i16 first;
      rt::PStr<80> s;
      rt::PStr<255> wl;
      uptcgraph::ClearDevice();
      uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
      uptcgraph::SetColor(uScores::pc.RaceColor[r]);
      uptcgraph::OutTextXY(0, 0, rt::PStr<255>(rt::sv(rs)));
      uptcgraph::SetColor(uptcgraph::LightGray);
      if (r == uVPAData::v.player) {
        uptcgraph::OutTextXY((rs.len + 2) * 8, 0, rt::PStr<255>(rt::lit("(you) - public and sent messages")));
      } else {
        uptcgraph::OutTextXY((rs.len + 2) * 8, 0, rt::PStr<255>(rt::sv(uNuGame::v.NuRel[r].name)));
      }
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(uScreen::SRX + 1 - 128, 0, rt::PStr<255>(rt::lit("M E S S A G E S")));
      // 1.0.20: the turn of now, always
      const i16 left = (rs.len + 2 + (r == uVPAData::v.player ? 33 : uNuGame::v.NuRel[r].name.len) + 2) * 8;
      uptcgraph::SetColor(uptcgraph::Yellow);
      uptcgraph::OutTextXY(uAuxF::Max((uScreen::SRX + 1) / 2 - 28, left), 0, rt::cat(rt::lit("Turn "), rt::sv(uStrF::NStr0(uVPAData::c.today))));
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::Line(uScreen::SRX + 1 - 128, 9, uScreen::SRX, 9);
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::OutTextXY(0, 14, rt::PStr<255>(rt::lit("Note: ")));
      uptcgraph::SetColor(uptcgraph::Yellow);
      up.ChatOut(48, 14, rt::PStr<255>(rt::sv(note)));
      uptcgraph::SetColor(uptcgraph::DarkGray);
      uptcgraph::Line(0, 26, uScreen::SRX, 26);
      if (lbot >= 436) {
        uptcgraph::Line(0, 440, uScreen::SRX, 440);
      }
      // the newest messages that fit, counted back from "top"
      y = lbot;
      first = top + 1;
      for (rt::Down f35(i, top, 1); f35.go; f35.next()) {
        h = Lines(m[i].txt) * 10 + 14;
        if (y - h < 30) {
          break;
        }
        y -= h;
        first = i;
      }
      y = 30;
      for (rt::Up f36(i, first, top); f36.go; f36.next()) {
        cnt = Lines(m[i].txt);
        if (Mine(m[i])) {
          x = uScreen::SRX - 432;
        } else {
          x = 0;
        }
        // 4.1.35: own ones on the right
        switch (m[i].dir) {
        case 'O': {
          uptcgraph::SetColor(uptcgraph::LightGreen);
          break;
        }
        case 'Q': {
          uptcgraph::SetColor(uptcgraph::Yellow);
          break;
        }
        case 'P': {
          uptcgraph::SetColor(uptcgraph::DarkGray);
          break;
        }
        default: {
          uptcgraph::SetColor(uptcgraph::LightCyan);
          break;
        }
        }
        uptcgraph::Rectangle(x, y, x + 432 - 1, y + cnt * 10 + 11);
        rt::sassign(s, rt::cat(rt::lit("T"), rt::sv(uStrF::NStr0(m[i].turn))));
        const i16 head = s.len;
        if (!rt::empty(m[i].date)) {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit("  "), rt::sv(m[i].date)));
        }
        switch (m[i].dir) {
        case 'Q': {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit("  waiting for the upload")));
          break;
        }
        case 'P': {
          if (r == uVPAData::v.player && m[i].ra != uVPAData::v.player) {
            rt::sassign(s, rt::cat(rt::sv(s), rt::lit("  from "), rt::sv(RN(m[i].ra)), rt::lit(" to all")));
          } else {
            rt::sassign(s, rt::cat(rt::sv(s), rt::lit("  to all")));
          }
          break;
        }
        }
        if (r == uVPAData::v.player && rt::in(m[i].dir, {{'O','O'}, {'Q','Q'}})) {
          // 4.1.35: own row - to whom
          if (m[i].ra == uVPAData::v.player) {
            rt::sassign(s, rt::cat(rt::sv(s), rt::lit("  to all")));
          } else if (m[i].ra < 0) {
            rt::sassign(s, rt::cat(rt::sv(s), rt::lit("  to several")));
          } else {
            rt::sassign(s, rt::cat(rt::sv(s), rt::lit("  to "), rt::sv(RN(m[i].ra))));
          }
        }
        if (r != uVPAData::v.player && m[i].dir == 'O' && m[i].ra == uVPAData::v.player) {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit("  to all")));
        }
        // 1.0.20: how long ago
        const i16 ago = uVPAData::c.today - m[i].turn;
        if (m[i].turn > 0 && ago > 0) {
          std::string a = " (" + std::to_string(ago) + (ago == 1 ? " turn ago)" : " turns ago)");
          if (s.len + (int)a.size() > W) {
            a = " (-" + std::to_string(ago) + ")";
          }
          const std::string all = std::string((const char*)&s[1], s.len);
          const std::string t = all.substr(0, head) + a + all.substr(head);
          rt::sassign(s, rt::SV(t.data(), (i32)t.size()));
        }
        rt::sassign(s, rt::sv(rt::copy(rt::sv(s), 1, W)));
        up.ChatOut(x + 8, y + 2, rt::PStr<255>(rt::sv(s)));
        if (m[i].dir == 'P') {
          uptcgraph::SetColor(uptcgraph::LightGray);
        } else {
          uptcgraph::SetColor(uptcgraph::White);
        }
        for (rt::Up f37(j, 0, cnt - 1); f37.go; f37.next()) {
          Wrap(m[i].txt, j + 1, wl);
          up.ChatOut(x + 8, y + 11 + j * 10, wl);
        }
        y += cnt * 10 + 14;
      }
      if (n == 0) {
        uptcgraph::SetColor(uptcgraph::LightGray);
        uptcgraph::OutTextXY(8, 40, rt::PStr<255>(rt::lit("No messages.")));
      }
      if (lbot < 436) {
        return;
      }
      // 4.1.72: the editor is below
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::OutTextXY(0, 468, rt::PStr<255>(rt::lit("Enter - write   A - to all   N - note   PgUp/PgDn - scroll   F1 - help   Esc")));
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(0, 468, rt::PStr<255>(rt::lit("Enter           A            N          PgUp/PgDn            F1          Esc")));
      if (first > 1) {
        uptcgraph::SetColor(uptcgraph::DarkGray);
        uptcgraph::OutTextXY(uScreen::SRX + 1 - 88, 14, rt::PStr<255>(rt::lit("more: PgUp")));
      }
    }
    // 4.1.47: a message of up to 20 lines of 40 characters, written as it will be
    // sent (VGAP message lines): Enter starts a new line (paragraph); 4.1.74: Esc asks
    // "Save message? Y/N" as F3 does: Y/Enter into the outbox, N/Esc throws it away;
    // Ctrl-Enter is a new line like Enter.  #13 in inp = paragraph end
    struct Write1_F {
      Chat_F& up;
      u16 kk;
      uMessages::Msg mm;
      rt::Arr<i32,1,21> ls;
      rt::Arr<i32,1,21> ll;
      i32 nl;
      i32 cp;
      i32 i;
      i32 q;
      i32 col;
      i32 ln;
      Bool ok;
      Bool doSave;
      rt::AStr t;
      static constexpr int EY = 312;
      Bool all;                                                // 1.0.53: to every other player; Tab changes it
      Bool Wrap(const rt::AStr& s) {
        i32 p;
        i32 e;
        i32 k;
        i32 lim;
        Bool Wrap_r;
        Wrap_r = uAuxF::Yes;
        nl = 0;
        p = 1;
        do {
          e = p;
          while (e <= rt::length(rt::sv(s)) && s[e] != 0x0D) {
            ++e;
          }
          // paragraph p..e-1
          do {
            if (nl >= 15) {
              Wrap_r = uAuxF::No;
              return Wrap_r;
            }
            // 4.1.72
            ++nl;
            ls[nl] = p;
            if ((i64)e - p <= 40) {
              ll[nl] = (i64)e - p;
              p = e;
            } else {
              lim = (i64)p + 40;
              k = lim;
              while (k > p && s[k] != ' ') {
                --k;
              }
              if (k > p) {
                ll[nl] = (i64)k - p;
                p = (i64)k + 1;
              } else {
                ll[nl] = 40;
                p = (i64)p + 40;
              }
            }
          } while (!(p >= e));
          if (e > rt::length(rt::sv(s))) {
            break;
          }
          p = (i64)e + 1;
          if (p > rt::length(rt::sv(s))) {
            // ends with a new line: an empty last line
            if (nl >= 15) {
              Wrap_r = uAuxF::No;
              return Wrap_r;
            }
            // 4.1.72
            ++nl;
            ls[nl] = p;
            ll[nl] = 0;
            break;
          }
        } while (true);
        return Wrap_r;
      }
      void Where() {
        i32 k;
        ln = 1;
        for (rt::Up f38(k, 1, nl); f38.go; f38.next()) {
          if (ls[k] <= (i64)cp + 1) {
            ln = k;
          }
        }
        col = (i64)cp + 1 - ls[ln];
        if (col > ll[ln]) {
          col = ll[ln];
        }
      }
      void run() {
        up.inp = rt::lit("");
        cp = 0;
        doSave = uAuxF::No;
        // 1.0.53: an answer goes where his last message went: to all or only to us
        all = up.toall || up.r == uVPAData::v.player;
        for (i16 a = up.n; a >= 1 && !all; a--) {
          if (up.m[a].dir != 'Q' && !up.Mine(up.m[a])) {
            all = up.m[a].dir == 'P';
            break;
          }
        }
        // 4.1.74
        up.lbot = 296;
        up.Draw();
        // 4.1.72: the older messages move up above the editor
        do {
          Wrap(up.inp);
          Where();
          uScreen::Clear(0, 302, uScreen::SRX, 479);
          uptcgraph::SetColor(uptcgraph::DarkGray);
          uptcgraph::Rectangle(0, 306, 332, 463);
          for (rt::Up f39(i, 1, nl); f39.go; f39.next()) {
            uptcgraph::SetColor(uptcgraph::Yellow);
            up.up.ChatOut(4, EY + ((i64)i - 1) * 10, rt::PStr<255>(rt::sv(rt::copya(rt::sv(up.inp), ls[i], ll[i]))));
          }
          uptcgraph::SetColor(uptcgraph::White);
          uptcgraph::OutTextXY(4 + (i64)col * 8, EY + ((i64)ln - 1) * 10 + 2, rt::PStr<255>(rt::lit("_")));
          uptcgraph::SetColor(uptcgraph::LightGray);
          uptcgraph::OutTextXY(352, EY, rt::PStr<255>(rt::lit("To: ")));
          uptcgraph::SetColor(all ? uptcgraph::Yellow : uptcgraph::White);
          if (all) {
            uptcgraph::OutTextXY(384, EY, rt::PStr<255>(rt::lit("ALL players")));
          } else {
            uptcgraph::OutTextXY(384, EY, rt::copy(rt::sv(up.rs), 1, 20));
          }
          uptcgraph::SetColor(uptcgraph::LightGray);
          if (up.r != uVPAData::v.player) {
            uptcgraph::OutTextXY(352, 368, rt::cat(rt::lit("Tab        "), all ? rt::lit("only to ") : rt::lit("to all players"), all ? rt::sv(up.rs) : rt::sv(rt::PStr<20>(rt::lit("")))));
          }
          uptcgraph::OutTextXY(352, 332, rt::PStr<255>(rt::lit("Enter      new line")));
          uptcgraph::OutTextXY(352, 344, rt::PStr<255>(rt::lit("Esc        end: save\?")));
          // 4.1.74: no Ctrl-Enter
          uptcgraph::OutTextXY(352, 356, rt::PStr<255>(rt::lit("           Y outbox, N discard")));
          uptcgraph::OutTextXY(352, 388, rt::PStr<255>(rt::lit("It is a normal outgoing")));
          uptcgraph::OutTextXY(352, 400, rt::PStr<255>(rt::lit("message (F3): edit or")));
          uptcgraph::OutTextXY(352, 412, rt::PStr<255>(rt::lit("delete it there.")));
          uptcgraph::SetColor(uAuxF::IIF(nl >= 20, uptcgraph::LightRed, uptcgraph::DarkGray));
          uptcgraph::OutTextXY(352, 428, rt::cat(rt::sv(uStrF::NStr0(nl)), rt::lit(" of 15 lines")));
          kk = uKeyboard::ReadKey();
          switch (kk) {
          case 19200: {
            if (cp > 0) {
              --cp;
            }
            break;
          }
          case 19712: {
            if (cp < rt::length(rt::sv(up.inp))) {
              ++cp;
            }
            break;
          }
          case 18176: {
            cp = (i64)ls[ln] - 1;
            break;
          }
          case 20224: {
            cp = (i64)ls[ln] - 1 + ll[ln];
            break;
          }
          case 18432: {
            if (ln > 1) {
              cp = (i64)ls[(i64)ln - 1] - 1 + uAuxF::Min(col, ll[(i64)ln - 1]);
            }
            break;
          }
          case 20480: {
            if (ln < nl) {
              cp = (i64)ls[(i64)ln + 1] - 1 + uAuxF::Min(col, ll[(i64)ln + 1]);
            }
            break;
          }
          case 21248: {
            if (cp < rt::length(rt::sv(up.inp))) {
              rt::del(up.inp, (i64)cp + 1, 1);
            }
            break;
          }
          case 8: {
            if (cp > 0) {
              rt::del(up.inp, cp, 1);
              --cp;
            }
            break;
          }
          case 9: {
            // 1.0.53: Tab: to all or only to him
            if (up.r != uVPAData::v.player) {
              all = !all;
            }
            break;
          }
          case 10: case 13: {
            // 4.1.74: Ctrl-Enter (10) is a new line too
            t = up.inp;
            rt::ins(rt::lit("\015"), t, (i64)cp + 1);
            if (Wrap(t)) {
              up.inp = t;
              ++cp;
            }
            break;
          }
          case 27: {
            // 4.1.74: as F3: Save message? Y/N
            doSave = uAuxF::No;
            if (!rt::empty(up.inp)) {
              uScreen::Clear(352, 452, uScreen::SRX, 462);
              uptcgraph::SetColor(uptcgraph::LightGray);
              uptcgraph::OutTextXY(352, 452, rt::PStr<255>(rt::lit("Save message\? Y/N")));
              uptcgraph::SetColor(uptcgraph::Yellow);
              uptcgraph::OutTextXY(464, 452, rt::PStr<255>(rt::lit("Y N")));
              if (all) {
                uptcgraph::OutTextXY(504, 452, rt::PStr<255>(rt::lit("(to ALL)")));
              }
              do {
                q = uKeyboard::ReadKey();
              } while (!(((((((q == 13 || q == 27) || q == 121) || q == 89) || q == 106) || q == 74) || q == 110) || q == 78));
              doSave = (((q == 13 || q == 121) || q == 89) || q == 106) || q == 74;
            }
            break;
          }
          default: {
            if (kk >= 32 && kk <= 255 && kk != 127) {
              t = up.inp;
              rt::ins(rt::chs((Char)kk), t, (i64)cp + 1);
              if (Wrap(t)) {
                up.inp = t;
                ++cp;
              }
            }
            break;
          }
          }
        } while (!(kk == 27));
        if (doSave && !rt::empty(up.inp)) {
          // 4.1.42: as a normal outbox message; 4.1.74: Esc + Y
          Wrap(up.inp);
          mm.lines = 0;
          if (all) {                                           // 1.0.53: the mark of F3; c2nu sends it once to the public board
            mm.lines = 1;
            rt::sassign(mm.text[1], rt::lit("  <<< Universal Message >>>"));
          }
          for (rt::Up f40(i, 1, nl); f40.go; f40.next()) {
            ++mm.lines;
            rt::sassign(mm.text[mm.lines], rt::sv(rt::copya(rt::sv(up.inp), ls[i], ll[i])));
            while (!rt::empty(mm.text[mm.lines]) && mm.text[mm.lines][mm.text[mm.lines].len] == ' ') {
              rt::del(mm.text[mm.lines], mm.text[mm.lines].len, 1);
            }
          }
          while (mm.lines > 0 && rt::empty(mm.text[mm.lines])) {
            --mm.lines;
          }
          ok = uAuxF::No;
          for (rt::Up f41(i, all ? 2 : 1, mm.lines); f41.go; f41.next()) {
            if (!rt::empty(mm.text[i])) {
              ok = uAuxF::Yes;
            }
          }
          if (ok) {
            if (!all) {
              uMessages::ChatAddOut(up.r, mm);
            } else {
              for (rt::Up f42(q, 1, 11); f42.go; f42.next()) {
                // to every other player
                if (q != uVPAData::v.player && uNuGame::v.NuRel[q].known) {
                  uMessages::ChatAddOut(q, mm);
                }
              }
            }
          }
        }
      }
    };
    void Write1() {
      Write1_F f_{*this};
      f_.run();
    }
    void run() {
      rt::sassign(rs, rt::sv(up.RName[r]));
      uStrF::Trim(rt::as<rt::PStr<255>>(rs));
      lbot = 436;
      // 4.1.72
      Load();
      LoadNote();
      top = n;
      Draw();
      do {
        k = uKeyboard::ReadKey();
        switch (k) {
        case 18688: {
          if (top > 1) {
            --top;
            Draw();
          }
          break;
        }
        case 20736: {
          if (top < n) {
            ++top;
            Draw();
          }
          break;
        }
        case 13: case 65: case 97: {
          if (up.canEdit) {
            toall = k != 13;
            Write1();
            lbot = 436;
            Load();
            top = n;
            Draw();
          }
          break;
        }
        // 4.1.72: list back to full height
        case 15104: {
          uScreen::c.helpscr = 18;
          uptcgraph::ClearDevice();
          uScreen::Help();
          uScreen::c.helpscr = 17;
          Draw();
          break;
        }
        // 4.1.24
        case 17408: {
          uScores::pv.ScoreJump = 78;
          k = 27;
          break;
        }
        // 4.1.66: F10 - back to the NU table
        case 110: case 78: {
          uScreen::Clear(0, 12, uScreen::SRX, 24);
          uptcgraph::SetColor(uptcgraph::LightGray);
          uptcgraph::OutTextXY(0, 14, rt::PStr<255>(rt::lit("Note: ")));
          rt::sassign(note, rt::sv(uScreen::GetStrMore(48, 14, 40, rt::PStr<40>(rt::sv(rt::copy(rt::sv(note), 1, 40))))));
          SaveNote();
          Draw();
          break;
        }
        }
      } while (!(k == 27));
    }
  };
  void Chat(i16 r) {
    Chat_F f_{*this, r};
    f_.run();
  }
  void SetLevel(i16 r, i16 l) {
    i16 lv;
    u16 k;
    msg.len = 0;
    if (l < -1 || l > 4) {
      return;
    }
    {
      auto& w4 = uNuGame::v.NuRel[r];
      for (rt::Down f43(lv, 4, 2); f43.go; f43.next()) {
        // a higher level needs a free slot at every level below it
        if (l >= lv && w4.lnew < lv && uNuGame::NuRelUsed(lv, r) >= Limit(lv)) {
          if (Limit(lv) == 0) {
            rt::sassign(msg, rt::cat(rt::lit("This game allows no "), rt::sv(uNuGame::NuRelName(lv)), rt::lit(" offers.")));
          } else {
            rt::sassign(msg, rt::cat(rt::sv(uNuGame::NuRelName(lv)), rt::lit(" limit reached ("), rt::sv(uStrF::NStr(Limit(lv))), rt::lit("). Lower another offer first.")));
          }
          return;
        }
      }
      if (w4.lto >= 4 && w4.lnew >= 4 && l < 4) {
        rt::sassign(msg, rt::lit("Break the alliance\? The host announces this to all players.  Y - yes"));
        DrawFoot();
        k = uKeyboard::ReadKey();
        msg.len = 0;
        if (k != 121 && k != 89) {
          return;
        }
      }
      w4.lnew = l;
    }
  }
  void run() {
    if (uVPAData::SimBlock()) {
      return;
    }
    // 4.1.48
    if (!uVPAData::v.Addon.NU) {
      uPHDiplo::ClassicDiplomacy();
      return;
    }
    // 4.1.73: PHost / THost diplomacy
    if (!(uVPAData::v.Addon.NU && uNuGame::v.NuInfo)) {
      return;
    }
    uScreen::MouseOff();
    uMouse::c.MouseDisabled = true;
    mx = uMouse::v.MouseX;
    my = uMouse::v.MouseY;
    uVPAData::OpenData(f, rt::PStr<24>(rt::lit("RACE.NM")), uAuxF::Yes);
    rt::seek(f, 330);
    rt::iochk();
    rt::blockread(f, &RName, 220);
    rt::iochk();
    uVPAData::CloseData(f);
    rows = 0;
    for (rt::Up f44(i, 1, 11); f44.go; f44.next()) {
      if (uNuGame::v.NuRel[i].known || i == uVPAData::v.player) {
        ++rows;
        row[rows] = i;
      }
    }
    // 4.1.35: own row too
    canEdit = uVPAData::c.RWMode && uNuGame::v.NuHasRel;
    uNuGame::NuRelLoad(rt::AStr(rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64DIP.INI"))), rt::nn(uVPAData::v.TTurn)->turn);
    uScores::PProfLoad();
    // 4.1.34
    ChScan(0);
    // 4.1.49
    cur = 1;
    uScreen::c.helpscr = 17;
    // 4.1.24
    msg.len = 0;
    if (!uNuGame::v.NuHasRel) {
      rt::sassign(msg, rt::lit("No diplomacy data yet: it comes with the next turn fetched by c2nu.pl 0.4.22 or later."));
    }
    DrawAll();
    if (uScores::pv.NuChatJump > 0) {
      // 4.1.66: from the NU table: straight to the mail page
      for (rt::Up f45(i, 1, rows); f45.go; f45.next()) {
        if (row[i] == uScores::pv.NuChatJump) {
          cur = i;
        }
      }
      uScores::pv.NuChatJump = 0;
      DrawAll();
      if (row[cur] != uVPAData::v.player) {
        Chat(row[cur]);
        if (uScores::pv.ScoreJump == 0) {
          ChScan(row[cur]);
          DrawAll();
        }
      }
    }
    if (uScores::pv.ScoreJump != 0) {
      chh = 27;
    } else {
      do {
        chh = uKeyboard::ReadKey();
        if ((chh == 17408 || chh == 110) || chh == 78) {
          uScores::pv.ScoreJump = 78;
          chh = 27;
        }
        // 4.1.39: F10; 4.1.66: F10/N - the NU table
        if (rows > 0) {
          switch (chh) {
          case 18432: {
            if (cur > 1) {
              --cur;
              DrawRow(cur + 1);
              DrawRow(cur);
            }
            break;
          }
          case 20480: {
            if (cur < rows) {
              ++cur;
              DrawRow(cur - 1);
              DrawRow(cur);
            }
            break;
          }
          case 19200: {
            if (canEdit && row[cur] != uVPAData::v.player) {
              SetLevel(row[cur], (i64)uNuGame::v.NuRel[row[cur]].lnew - 1);
              DrawRow(cur);
              DrawFoot();
            }
            break;
          }
          case 19712: {
            if (canEdit && row[cur] != uVPAData::v.player) {
              SetLevel(row[cur], (i64)uNuGame::v.NuRel[row[cur]].lnew + 1);
              DrawRow(cur);
              DrawFoot();
            }
            break;
          }
          case 13: {
            Chat(row[cur]);
            if (uScores::pv.ScoreJump != 0) {
              chh = 27;
            } else {
              ChScan(row[cur]);
              DrawAll();
            }
            break;
          }
          // 4.1.22; 4.1.49 read; 4.1.66 F10
          case 97: case 65: {
            uScores::NuAdvList(row[cur]);
            DrawAll();
            break;
          }
          // 4.1.23
          case 112: case 80: {
            uScores::PProfPage(rt::open(row), rows, cur);
            uScreen::c.helpscr = 17;
            DrawAll();
            break;
          }
          // 4.1.34
          case 15104: {
            uptcgraph::ClearDevice();
            uScreen::Help();
            DrawAll();
            break;
          }
          }
        }
      } while (!(chh == 27));
    }
    if (canEdit) {
      uNuGame::NuRelSave(rt::AStr(rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64DIP.INI"))), rt::nn(uVPAData::v.TTurn)->turn);
    }
    uScreen::c.helpscr = 0;
    uScreen::DrawRightScreen();
    uScreen::MoveMouseTo(mx, my);
    uMouse::c.MouseDisabled = false;
    uScreen::MouseOn();
    uScreen::ResetMouse();
    if (uVPAData::c.lock != 0) {
      uVPAData::c.force = uVPAData::c.lock;
      uScreen::c.ForceKey = 13;
    }
    uScreen::c.ch = 2;
  }
};
void NuDiplomacy() {
  NuDiplomacy_F f_{};
  f_.run();
}

// 4.1.22: planets.nu score table - ship limit, build queue, priority points and
// the military score with its change for every player (c2nu 0.4.25, [SCORES])
struct NuTable_F {
  rt::Arr<rt::Arr<Char,1,20>,1,11> RName;
  rt::File f;
  rt::Arr<u8,1,11> row;
  i16 rows;
  i16 cur;
  i16 i;
  i16 j;
  i16 ships;
  i16 lim;
  i16 idle;
  i16 nb;
  u16 chh;
  rt::PStr<80> s;
  Bool again;
  i16 ht;
  rt::Arr<rt::Arr<i32,1,15>,1,12> svS;
  rt::Arr<i32,0,5> svB;
  void MakeRows() {
    i16 i;
    rows = 0;
    for (rt::Up f46(i, 1, 11); f46.go; f46.next()) {
      if (((uNuGame::v.NuScore[i][1] != 0 || uNuGame::v.NuScore[i][2] != 0) || uNuGame::v.NuScore[i][3] != 0) || uNuGame::v.NuScore[i][4] != 0) {
        ++rows;
        row[rows] = i;
        if (i == uVPAData::v.player) {
          cur = rows;
        }
      }
    }
    if (cur > rows) {
      cur = rows;
    }
    if (cur < 1) {
      cur = 1;
    }
  }
  // 4.1.66: the scores of turn t (the current one from memory, older ones
  // from the database); No if the database has none for it
  Bool LoadTurn(i16 t) {
    void* p;
    i32 size;
    Bool LoadTurn_r;
    LoadTurn_r = uAuxF::No;
    if (t == rt::nn(uVPAData::v.TTurn)->turn) {
      rt::move(&svS, &uNuGame::v.NuScore, 720);
      rt::move(&svB, &uNuGame::v.NuBonus, 24);
      LoadTurn_r = uAuxF::Yes;
      return LoadTurn_r;
    }
    if (!uVPAData::DBGetBlock(uVPAData::TSearch(t), uVPAData::NS_TAG, rt::PStr<255>(rt::lit("")), p, size)) {
      return LoadTurn_r;
    }
    if (size == 744) {
      rt::move(p, &uNuGame::v.NuScore, 720);
      rt::move(((Char*)p + 720), &uNuGame::v.NuBonus, 24);
      LoadTurn_r = uAuxF::Yes;
    }
    if (p != nullptr) {
      rt::freemem((void*)p);
    }
    return LoadTurn_r;
  }
  // the worth of a ship in the military score: megacredits + 5 x minerals
  i32 HullWorth(i16 h, Bool best) {
    i32 v_;
    i16 e;
    i16 w;
    i16 t;
    i32 HullWorth_r;
    v_ = (i32)uVPAData::v.Hulls[h].cost + 5 * ((i32)uVPAData::v.Hulls[h].T + uVPAData::v.Hulls[h].D + uVPAData::v.Hulls[h].M);
    if (best) {
      e = 9;
      w = 10;
      t = 10;
    } else {
      e = 1;
      w = 1;
      t = 1;
    }
    v_ = v_ + (i64)(i32)uVPAData::v.Hulls[h].engines * ((i32)uVPAData::v.Engines[e].cost + 5 * ((i32)uVPAData::v.Engines[e].T + uVPAData::v.Engines[e].D + uVPAData::v.Engines[e].M));
    if (best) {
      v_ = v_ + (i64)(i32)uVPAData::v.Hulls[h].weapons * ((i32)uVPAData::v.Beams[w].cost + 5 * ((i32)uVPAData::v.Beams[w].T + uVPAData::v.Beams[w].D + uVPAData::v.Beams[w].M));
      v_ = v_ + (i64)(i32)uVPAData::v.Hulls[h].launchers * ((i32)uVPAData::v.Torps[t].tcost + 5 * ((i32)uVPAData::v.Torps[t].T + uVPAData::v.Torps[t].D + uVPAData::v.Torps[t].M));
    }
    HullWorth_r = v_;
    return HullWorth_r;
  }
  void Guess(i16 r) {
    i32 d;
    i32 lo;
    i32 hi;
    i32 big;
    i16 k;
    i16 h;
    i16 cnt;
    rt::PStr<80> ss;
    rt::PStr<20> hn;
    uScreen::Clear(0, 272, uScreen::SRX, 322);
    d = uNuGame::v.NuScore[r][6];
    uptcgraph::SetColor(uptcgraph::LightGray);
    if (d <= 0) {
      if (d < 0) {
        uptcgraph::OutTextXY(4, 276, rt::cat(rt::lit("Military score fell by "), rt::sv(uStrF::NStr0(-(i64)d)), rt::lit(": ships or defense lost, or mines swept or decayed.")));
      } else {
        uptcgraph::OutTextXY(4, 276, rt::PStr<255>(rt::lit("Military score unchanged.")));
      }
      return;
    }
    uptcgraph::OutTextXY(4, 276, rt::cat(rt::lit("Military score rose by "), rt::sv(uStrF::NStr0(d)), rt::lit(". One new war ship of this size could be:")));
    ss.len = 0;
    cnt = 0;
    big = 0;
    for (rt::Up f47(k, 1, uVPAData::MAX_RH); f47.go; f47.next()) {
      // 4.1.74: was 20
      h = uVPAData::v.RaceHull[r][k];
      if (h < 1 || h > uVPAData::NUM_HULLS) {
        continue;
      }
      if (uVPAData::v.Hulls[h].weapons == 0 && uVPAData::v.Hulls[h].launchers == 0 && uVPAData::v.Hulls[h].bays == 0) {
        continue;
      }
      lo = HullWorth(h, uAuxF::No);
      hi = HullWorth(h, uAuxF::Yes);
      if (hi > big) {
        big = hi;
      }
      if (d >= lo && d <= hi && cnt < 4) {
        rt::sassign(hn, rt::sv(uVPAData::v.Hulls[h].name));
        uStrF::Trim(rt::as<rt::PStr<255>>(hn));
        if (!rt::empty(ss)) {
          rt::sassign(ss, rt::cat(rt::sv(ss), rt::lit(", ")));
        }
        rt::sassign(ss, rt::cat(rt::sv(ss), rt::sv(hn)));
        ++cnt;
      }
    }
    uptcgraph::SetColor(uptcgraph::White);
    if (!rt::empty(ss)) {
      uptcgraph::OutTextXY(4, 288, rt::copy(rt::sv(ss), 1, 78));
    } else if (d > big) {
      uptcgraph::OutTextXY(4, 288, rt::PStr<255>(rt::lit("more than one ship (or ships plus defense, fighters, torpedoes, mines)")));
    } else {
      uptcgraph::OutTextXY(4, 288, rt::PStr<255>(rt::lit("no hull fits - defense, fighters, torpedoes or mines")));
    }
    uptcgraph::SetColor(uptcgraph::DarkGray);
    uptcgraph::OutTextXY(4, 302, rt::PStr<255>(rt::lit("Estimate: megacredits + 5 x minerals of hull, engines and weapons. Defense,")));
    uptcgraph::OutTextXY(4, 312, rt::PStr<255>(rt::lit("base fighters and mine fields count half; torpedoes and fighters count too.")));
  }
  void DrawRow(i16 n) {
    i16 r;
    i16 y;
    i16 k;
    rt::PStr<20> s1;
    r = row[n];
    y = 92 + (n - 1) * 16;
    uScreen::Clear(1, y - 4, 638, y + 11);
    rt::sassign(s1, rt::sv(RName[r]));
    uStrF::Trim(rt::as<rt::PStr<255>>(s1));
    uptcgraph::SetColor(uScores::pc.RaceColor[r]);
    uptcgraph::OutTextXY(4, y, rt::PStr<255>(rt::sv(s1)));
    uptcgraph::SetColor(uAuxF::IIF(r == uVPAData::v.player, uptcgraph::White, uptcgraph::LightGray));
    for (rt::Up f48(k, 1, 5); f48.go; f48.next()) {
      uptcgraph::OutTextXY(uScores::pc.NuTable_RE[k] * 8 - rt::length(uStrF::NStr0(uNuGame::v.NuScore[r][k])) * 8, y, rt::PStr<255>(rt::sv(uStrF::NStr0(uNuGame::v.NuScore[r][k]))));
    }
    if (const i16 pn = ht == rt::nn(uVPAData::v.TTurn)->turn ? Planetoids(r) : 0; pn > 0) {    // 1.0.50: 59 (9); others as far as known
      uptcgraph::SetColor(uptcgraph::DarkGray);
      uptcgraph::OutTextXY(uScores::pc.NuTable_RE[1] * 8, y, Text("(" + std::to_string(pn) + (r == uVPAData::v.player ? ")" : "+)")));
    }
    if (uNuGame::v.NuScore[r][6] > 0) {
      uptcgraph::SetColor(uptcgraph::LightRed);
      rt::sassign(s1, rt::cat(rt::lit("+"), rt::sv(uStrF::NStr0(uNuGame::v.NuScore[r][6]))));
    } else if (uNuGame::v.NuScore[r][6] < 0) {
      uptcgraph::SetColor(uptcgraph::LightGreen);
      rt::sassign(s1, rt::sv(uStrF::NStr0(uNuGame::v.NuScore[r][6])));
    } else {
      uptcgraph::SetColor(uptcgraph::DarkGray);
      rt::sassign(s1, rt::lit("0"));
    }
    uptcgraph::OutTextXY(uScores::pc.NuTable_RE[6] * 8 - s1.len * 8, y, rt::PStr<255>(rt::sv(s1)));
    uptcgraph::SetColor(uAuxF::IIF(r == uVPAData::v.player, uptcgraph::White, uptcgraph::LightGray));
    uptcgraph::OutTextXY(uScores::pc.NuTable_RE[7] * 8 - rt::length(uStrF::NStr0(uNuGame::v.NuScore[r][9])) * 8, y, rt::PStr<255>(rt::sv(uStrF::NStr0(uNuGame::v.NuScore[r][9]))));
    // 4.1.23: score
    uptcgraph::OutTextXY(uScores::pc.NuTable_RE[8] * 8 - rt::length(uStrF::NStr0(uNuGame::v.NuScore[r][7])) * 8, y, rt::PStr<255>(rt::sv(uStrF::NStr0(uNuGame::v.NuScore[r][7]))));
    if (uNuGame::v.NuScore[r][8] != 0) {
      rt::sassign(s1, rt::sv(uStrF::NStr0(uNuGame::v.NuScore[r][8])));
      if (uNuGame::v.NuScore[r][8] > 0) {
        rt::sassign(s1, rt::cat(rt::lit("+"), rt::sv(s1)));
      }
      uptcgraph::SetColor(uptcgraph::DarkGray);
      uptcgraph::OutTextXY(uScores::pc.NuTable_RE[9] * 8 - s1.len * 8, y, rt::PStr<255>(rt::sv(s1)));
    }
    if (n == cur) {
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::Rectangle(2, y - 4, 637, y + 11);
    }
  }
  void run() {
    if (!(uVPAData::v.Addon.NU && uNuGame::v.NuInfo)) {
      return;
    }
    uVPAData::OpenData(f, rt::PStr<24>(rt::lit("RACE.NM")), uAuxF::Yes);
    rt::seek(f, 330);
    rt::iochk();
    rt::blockread(f, &RName, 220);
    rt::iochk();
    uVPAData::CloseData(f);
    rt::move(&uNuGame::v.NuScore, &svS, 720);
    rt::move(&uNuGame::v.NuBonus, &svB, 24);
    // 4.1.66
    ht = rt::nn(uVPAData::v.TTurn)->turn;
    rows = 0;
    ships = 0;
    cur = 1;
    for (rt::Up f49(i, 1, 11); f49.go; f49.next()) {
      if (((uNuGame::v.NuScore[i][1] != 0 || uNuGame::v.NuScore[i][2] != 0) || uNuGame::v.NuScore[i][3] != 0) || uNuGame::v.NuScore[i][4] != 0) {
        ++rows;
        row[rows] = i;
        if (i == uVPAData::v.player) {
          cur = rows;
        }
        ships += (i64)uNuGame::v.NuScore[i][3] + uNuGame::v.NuScore[i][4];
      }
    }
    idle = 0;
    nb = 0;
    {
      auto& w5 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      for (rt::Up f50(i, 1, uVPAData::NUM_PLANETS); f50.go; f50.next()) {
        if (w5.base[i] != nullptr && rt::nn(w5.base[i])->owner == uVPAData::v.player) {
          ++nb;
          if (rt::nn(w5.base[i])->cHl == 0) {
            ++idle;
          }
        }
      }
    }
    do {
      // 4.1.23: drawn again after the advantages list
      again = uAuxF::No;
      ships = 0;
      for (rt::Up f51(i, 1, rows); f51.go; f51.next()) {
        ships += (i64)uNuGame::v.NuScore[row[i]][3] + uNuGame::v.NuScore[row[i]][4];
      }
      uptcgraph::ClearDevice();
      uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
      uptcgraph::SetColor(uptcgraph::White);
      if (ht == rt::nn(uVPAData::v.TTurn)->turn) {
        uptcgraph::OutTextXY(0, 0, rt::cat(rt::lit("Turn "), rt::sv(uStrF::NStr(ht)), rt::lit("   +/- other turns")));
      } else {
        uptcgraph::SetColor(uptcgraph::Yellow);
        uptcgraph::OutTextXY(0, 0, rt::cat(rt::lit("Turn "), rt::sv(uStrF::NStr(ht)), rt::lit(" (history, + newer, - older)")));
        uptcgraph::SetColor(uptcgraph::White);
      }
      uptcgraph::OutTextXY(uScreen::SRX + 1 - 144, 0, rt::PStr<255>(rt::lit("N U   T A B L E")));
      uptcgraph::Line(uScreen::SRX + 1 - 144, 9, uScreen::SRX, 9);
      if (!uNuGame::v.NuHasScore) {
        uptcgraph::SetColor(uptcgraph::LightRed);
        uptcgraph::OutTextXY(4, 40, rt::PStr<255>(rt::lit("No score data yet: it comes with the next turn fetched by c2nu.pl 0.4.25 or later.")));
      } else {
        lim = uNuGame::NuSetInt(rt::AStr(rt::lit("shiplimit")));
        uptcgraph::SetColor(uptcgraph::LightGray);
        rt::sassign(s, rt::cat(rt::lit("Ships in the game: "), rt::sv(uStrF::NStr0(ships))));
        if (lim > 0) {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" of "), rt::sv(uStrF::NStr0(lim))));
        }
        uptcgraph::OutTextXY(4, 20, rt::PStr<255>(rt::sv(s)));
        if (lim > 0) {
          if (ships >= lim) {
            uptcgraph::SetColor(uptcgraph::Yellow);
            uptcgraph::OutTextXY((s.len + 3) * 8, 20, uNuGame::NuSetInt(rt::AStr(rt::lit("shiplimittype"))) != 0 ? rt::PStr<255>(rt::lit("SHIP LIMIT REACHED: no clones (own builds count per planet)")) : rt::PStr<255>(rt::lit("SHIP LIMIT REACHED")));
          } else {
            uptcgraph::SetColor(uptcgraph::LightGreen);
            uptcgraph::OutTextXY((s.len + 3) * 8, 20, rt::cat(rt::sv(uStrF::NStr0(lim - ships)), rt::lit(" to go")));
          }
        }
        uptcgraph::SetColor(uptcgraph::LightGray);
        if (uNuGame::NuSetOn(rt::AStr(rt::lit("planetaryproductionqueue")))) {
          rt::sassign(s, rt::lit("Queue: planetary production queue (PPQ)"));
        } else if (uNuGame::NuSetOn(rt::AStr(rt::lit("productionqueue")))) {
          rt::sassign(s, rt::lit("Queue: production queue (PQ)"));
        } else {
          rt::sassign(s, rt::lit("Queue: classic (priority build points)"));
        }
        uptcgraph::OutTextXY(4, 32, rt::cat(rt::sv(s), rt::lit("      Your points: "), rt::sv(uStrF::NStr0(uNuGame::v.NuMyPP))));
        if (ht != rt::nn(uVPAData::v.TTurn)->turn) {
          s.len = 0;
        } else {
          // 4.1.66: only the current turn
          rt::sassign(s, rt::cat(rt::lit("Your starbases: "), rt::sv(uStrF::NStr0(nb)), rt::lit(", without a build order: "), rt::sv(uStrF::NStr0(idle))));
        }
        if (!rt::empty(s) && uNuGame::NuSetOn(rt::AStr(rt::lit("productionqueue"))) && idle > 0 && uNuGame::NuSetInt(rt::AStr(rt::lit("productionstarbasereward"))) > 0) {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit("  (+"), rt::sv(uStrF::NStr0(uNuGame::NuSetInt(rt::AStr(rt::lit("productionstarbasereward"))))), rt::lit(" points each at the limit)")));
        }
        uptcgraph::OutTextXY(4, 44, rt::PStr<255>(rt::sv(s)));
        if (!uNuGame::NuSetOn(rt::AStr(rt::lit("productionqueue"))) && uNuGame::v.NuMyPP > 20) {
          uptcgraph::SetColor(uptcgraph::Yellow);
          uptcgraph::OutTextXY(4, 56, rt::PStr<255>(rt::lit("More than 20 points: give a base a PBx code, or the next in the queue gets them.")));
        }
        uptcgraph::SetColor(uptcgraph::LightGray);
        uptcgraph::OutTextXY(4, 72, rt::PStr<255>(rt::lit("Race            Planets Bases WarSh. Freight Military  change Score Points")));
        uptcgraph::Line(0, 66, uScreen::SRX, 66);
        uptcgraph::Line(0, 84, uScreen::SRX, 84);
        for (rt::Up f52(i, 1, rows); f52.go; f52.next()) {
          DrawRow(i);
        }
        if (rows > 0) {
          Guess(row[cur]);
        }
        // 4.1.23: the victory bonuses
        uptcgraph::SetColor(uptcgraph::LightGray);
        uptcgraph::Line(0, 326, uScreen::SRX, 326);
        uptcgraph::OutTextXY(4, 332, rt::PStr<255>(rt::lit("Bonus                        Owner                 Owner score    My score")));
        for (rt::Up f53(i, 1, 5); f53.go; f53.next()) {
          switch (i) {
          case 1: {
            rt::sassign(s, rt::lit("Technological Accumulator"));
            j = 11;
            break;
          }
          case 2: {
            rt::sassign(s, rt::lit("Biggest Stockpile"));
            j = 7;
            break;
          }
          case 3: {
            rt::sassign(s, rt::lit("Widest Reach"));
            j = 12;
            break;
          }
          case 4: {
            rt::sassign(s, rt::lit("Greatest Warrior"));
            j = 13;
            break;
          }
          case 5: {
            rt::sassign(s, rt::lit("Happy Beings"));
            j = 14;
            break;
          }
          }
          uptcgraph::SetColor(uptcgraph::LightGray);
          uptcgraph::OutTextXY(4, 334 + i * 10, rt::PStr<255>(rt::sv(s)));
          if (uNuGame::v.NuBonus[i] >= 1 && uNuGame::v.NuBonus[i] <= 11) {
            rt::sassign(s, rt::sv(RName[uNuGame::v.NuBonus[i]]));
            uStrF::Trim(rt::as<rt::PStr<255>>(s));
            uptcgraph::SetColor(uScores::pc.RaceColor[uNuGame::v.NuBonus[i]]);
            uptcgraph::OutTextXY(236, 334 + i * 10, rt::PStr<255>(rt::sv(s)));
            uptcgraph::SetColor(uptcgraph::LightGray);
            uptcgraph::OutTextXY(504 - rt::length(uStrF::NStr0(uNuGame::v.NuScore[uNuGame::v.NuBonus[i]][j])) * 8, 334 + i * 10, rt::PStr<255>(rt::sv(uStrF::NStr0(uNuGame::v.NuScore[uNuGame::v.NuBonus[i]][j]))));
          } else {
            uptcgraph::SetColor(uptcgraph::DarkGray);
            uptcgraph::OutTextXY(236, 334 + i * 10, rt::PStr<255>(rt::lit("nobody")));
          }
          uptcgraph::SetColor(uptcgraph::White);
          uptcgraph::OutTextXY(600 - rt::length(uStrF::NStr0(uNuGame::v.NuScore[uVPAData::v.player][j])) * 8, 334 + i * 10, rt::PStr<255>(rt::sv(uStrF::NStr0(uNuGame::v.NuScore[uVPAData::v.player][j]))));
        }
        uptcgraph::SetColor(uptcgraph::DarkGray);
        uptcgraph::OutTextXY(4, 396, rt::cat(rt::lit("Each bonus is worth "), rt::sv(uStrF::NStr0(uNuGame::v.NuBonus[0])), rt::lit(" victory points.")));
        // 4.1.23: the next goal
        if (!rt::empty(uNuGame::v.NuGoalName)) {
          uptcgraph::SetColor(uptcgraph::LightGray);
          uptcgraph::Line(0, 408, uScreen::SRX, 408);
          uptcgraph::OutTextXY(4, 414, rt::cat(rt::lit("Goal: "), rt::sv(uNuGame::v.NuGoalName), rt::lit(" (level "), rt::sv(uStrF::NStr0(uNuGame::v.NuGoal[1])), rt::lit(", "), rt::sv(uStrF::NStr0(uNuGame::v.NuGoal[3])), rt::lit(" achievement) - by turn "), rt::sv(uStrF::NStr0(uNuGame::v.NuGoal[2])), rt::lit(":")));
          j = 4;
          for (rt::Up f54(i, 4, 7); f54.go; f54.next()) {
            if (uNuGame::v.NuGoal[i] > 0) {
              switch (i) {
              case 4: {
                rt::sassign(s, rt::lit("planets "));
                ships = uNuGame::v.NuScore[uVPAData::v.player][1];
                break;
              }
              case 5: {
                rt::sassign(s, rt::lit("ships "));
                ships = (i64)uNuGame::v.NuScore[uVPAData::v.player][3] + uNuGame::v.NuScore[uVPAData::v.player][4];
                break;
              }
              case 6: {
                rt::sassign(s, rt::lit("starbases "));
                ships = uNuGame::v.NuScore[uVPAData::v.player][2];
                break;
              }
              case 7: {
                rt::sassign(s, rt::lit("military "));
                ships = uNuGame::v.NuScore[uVPAData::v.player][5];
                break;
              }
              }
              rt::sassign(s, rt::cat(rt::sv(s), rt::sv(uStrF::NStr0(ships)), rt::lit("/"), rt::sv(uStrF::NStr0(uNuGame::v.NuGoal[i]))));
              if (ships >= uNuGame::v.NuGoal[i]) {
                uptcgraph::SetColor(uptcgraph::LightGreen);
              } else {
                uptcgraph::SetColor(uptcgraph::Yellow);
              }
              uptcgraph::OutTextXY(j, 428, rt::PStr<255>(rt::sv(s)));
              j += (s.len + 3) * 8;
            }
          }
          if (uNuGame::v.NuGoal[8] > 0) {
            uptcgraph::SetColor(uptcgraph::LightGray);
            uptcgraph::OutTextXY(j, 428, rt::cat(rt::lit("battles won "), rt::sv(uStrF::NStr0(uNuGame::v.NuGoal[8]))));
          }
        }
        uptcgraph::SetColor(uptcgraph::LightGray);
        uptcgraph::OutTextXY(0, 468, rt::PStr<255>(rt::lit("Up/Down - player  Enter - mail  P - player  A - advantages  F1 - help  Esc")));
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(0, 468, rt::PStr<255>(rt::lit("Up/Down           Enter         P           A               F1         Esc")));
      }
      do {
        chh = uKeyboard::ReadKey();
        if (rows > 0) {
          switch (chh) {
          case 18432: {
            if (cur > 1) {
              --cur;
              DrawRow(cur + 1);
              DrawRow(cur);
              Guess(row[cur]);
            }
            break;
          }
          case 20480: {
            if (cur < rows) {
              ++cur;
              DrawRow(cur - 1);
              DrawRow(cur);
              Guess(row[cur]);
            }
            break;
          }
          case 97: case 65: {
            uScores::NuAdvList(row[cur]);
            chh = 0;
            again = uAuxF::Yes;
            break;
          }
          // 4.1.23
          case 15104: {
            uScreen::c.helpscr = 16;
            uptcgraph::ClearDevice();
            uScreen::Help();
            uScreen::c.helpscr = 7;
            chh = 0;
            again = uAuxF::Yes;
            break;
          }
          // 4.1.24
          case 13: {
            if (row[cur] != uVPAData::v.player) {
              uScores::pv.ScoreJump = 8192;
              uScores::pv.NuChatJump = row[cur];
              chh = 27;
            }
            break;
          }
          // 4.1.66: the mail page (Alt-D)
          case 45: case 95: {
            // 4.1.66: an older turn
            i = ht - 1;
            while (i > 0 && uVPAData::TSearch(i) != nullptr && !LoadTurn(i)) {
              --i;
            }
            if (i > 0 && uVPAData::TSearch(i) != nullptr) {
              ht = i;
              MakeRows();
            }
            chh = 0;
            again = uAuxF::Yes;
            break;
          }
          case 43: case 61: {
            // 4.1.66: a newer turn
            i = ht + 1;
            while (i < rt::nn(uVPAData::v.TTurn)->turn && !LoadTurn(i)) {
              ++i;
            }
            if (i <= rt::nn(uVPAData::v.TTurn)->turn) {
              if (i == rt::nn(uVPAData::v.TTurn)->turn) {
                LoadTurn(i);
              }
              ht = i;
              MakeRows();
            }
            chh = 0;
            again = uAuxF::Yes;
            break;
          }
          case 112: case 80: {
            uScores::PProfLoad();
            uScores::PProfPage(rt::open(row), rows, cur);
            uScreen::c.helpscr = 7;
            chh = 0;
            again = uAuxF::Yes;
            break;
          }
          }
        }
      } while (!(((chh == 27 || chh == 110) || chh == 78) || again));
    } while (!!again);
    rt::move(&svS, &uNuGame::v.NuScore, 720);
    rt::move(&svB, &uNuGame::v.NuBonus, 24);
  }
};
void NuTable() {
  NuTable_F f_{};
  f_.run();
}

void init_() {
}

void fini_() {
}
void reset_() {
  rt::reinit(pv);
  rt::reinit(pc);
}
}}
