// Part of GodPlanets. First version translated from vpa64/src/vpa/manager.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include "Manager.h"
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
namespace uManager {
C_ c;
struct TRules;
struct TFile;
struct TPlan;
struct TItem;
constexpr int MaxLook = 40;
constexpr int MgrVer = 2;
constexpr int HelpMgr = 24, HelpMgrN = 27, HelpMgrC = 28, HelpMgrB = 29, HelpMgrO = 30;     // 1.0.40: one page of help for each page
constexpr int MNow = 0;
constexpr int MMax = 1;
constexpr int MGrow = 2;
constexpr int MGrowP = 3;                                  // 1.0.22: growth+
constexpr int NPages = 5;
constexpr int RowY = 88;
constexpr int RowH = 18;
constexpr int NRow = 12;
#pragma pack(push,1)
struct TRules {
  Bool nTax, nEarly;
  i16 nLook, nGrow, nFull, nMax, nMin;
  Bool cTax;
  i32 cFrom;
  i16 cGrow, cFull, cMax;
  Bool bOn;
  i16 bF1, bM1, bD1;
  i16 bF, bD;
  i16 bMode;
  i16 bM, bT;
  i32 bLeave;
  Bool bSell;
  Bool fNew;
  rt::PStr<100> fList;
  u8 rv;
  Bool auto_;
  i16 nStart, nSM, nMeth;
  i16 cStart, cSM, cMeth;
  i16 bRich;
  i32 bSellN;
  i16 bbD, bbF;
  i16 bRF, bRM;                                            // 1.0.35: factories : mines, 0 = one after the other
  i16 xNat, xGov;                                          // 1.0.39: max money under so many thousand natives, under this government
  Bool xClim;                                              // and in desert and arctic
  rt::Arr<u8,1,31> free;
};
#pragma pack(pop)
static_assert(sizeof(TRules)==211);
#pragma pack(push,1)
struct TFile {
  rt::PStr<8> tag;
  i16 ver;
  uManager::TRules rules;
  i16 baseTurn;
  i16 setTurn;
  i16 codeTurn;
  rt::Arr<Bool,1,2047> keep;
  rt::Arr<i8,1,2047> baseN, baseC, setN, setC;
  i16 autoTurn;
  i16 autoN;
  rt::Arr<i16,1,2047> first;
  rt::Arr<i8,1,2047> meth;
  rt::Arr<i16,1,2047> baseF, baseM, baseD, setF, setM, setD;
  // GodPlanets 1.0.3: values set with K: 0 = automatic, 1 = stays as it is, n + 2 = the number n
  rt::Arr<rt::Arr<i16,1,2047>,1,5> want;
  // GodPlanets 1.0.22: tax rules of one planet, value + 1, 0 = the general rule; 1..4 natives, 5..8 colonists:
  // way to tax, happiness while they grow, at their limit, highest tax
  rt::Arr<rt::Arr<i8,1,2047>,1,8> own;
};
#pragma pack(pop)
static_assert(sizeof(TFile)==41172 + 20470 + 16376);
enum { wFac = 1, wMin, wDef, wNat, wCol };
constexpr int WAuto = -1;
constexpr int WStay = -2;
constexpr int WAll = 1000;
#pragma pack(push,1)
struct TPlan {
  i16 id;
  Bool kept, hand, sel, nat;
  i16 n0, n1, c0, c1;
  i16 nowN, nowC, nowF, nowM, nowD;
  i16 way;
  i16 startOf;
  i32 incC;
  i16 bd0, bd1, bf0, bf1;
  Bool redo, stay, own;
  i32 pT, pD, pM;
  i16 h0, h1, ch0, ch1;
  i32 inc0, inc1;
  i16 f0, m0, d0, f1, m1, d1;
  i32 sup, fund;
  Bool capped;
  Bool full;                                                 // a growth way at the limit: max money
  i16 look;
  rt::Arr<u8,1,40> path;
  rt::Arr<i16,1,40> mc;
  i16 eq;
  i32 eqMC;
  i16 cp1, cnK, cnT;
  i16 cway;                                                  // colonists: way to tax, -1 = none
  u8 lim;                                                    // max money instead of growth: see NoGrowth
  i32 send;                                                  // so many clans more could collect the tax
  Bool nown, cown;                                           // the way was set for this planet, it is not changed
};
#pragma pack(pop)
static_assert(sizeof(TPlan)==236);
using TPlans = rt::Arr<uManager::TPlan,1,2047>;
using TTab = rt::Arr<i32,0,100>;
using TDTab = rt::Arr<i16,0,100>;
using TKTab = rt::Arr<uManager::TTab,1,40>;
enum TKind : u8 { kTitle, kBool, kNum, kAll, kMode, kText, kInfo, kWay, kSell };
#pragma pack(push,1)
struct TItem {
  uManager::TKind kind;
  rt::PStr<60> cap;
  void* v_;
  i32 lo, hi, st;
  Bool big;
  rt::PStr<14> u;
  rt::PStr<78> h1, h2;
};
#pragma pack(pop)
static_assert(sizeof(TItem)==256);
rt::PStr<255> FName();
rt::PStr<255> ProgDir();
rt::PStr<255> DName();
void NewRules(uManager::TRules& r);
void Newer(uManager::TRules& r);
void DefaultRules(uManager::TRules& r);
Bool Sane(uManager::TRules& r);
Bool ReadRules();
void WriteDefaults();
void SaveF();
void LoadF();
void FindFirst();
void Import();
Bool OwnPlanet(i16 i);
void Lasting(i16 id);
void PlanBuild(uVPAData::PRec* p, i16 id, uManager::TPlan& q);
void Best(uManager::TTab& inc_, uManager::TDTab& dh, uManager::TTab& gr, double rate, double dsc, i16 h0, i16 look, i16 most, i16 least, i16 lvl, rt::Open<u8> path);
void Tables(uVPAData::PRec* p, i16 id, Bool nat, i16 ntaxNow, i16 look, uManager::TTab& inc_, uManager::TDTab& dh, uManager::TTab& gr);
void Results(uVPAData::PRec* p, uManager::TPlan& q);
i16 WayOf(i16 id, i16 k, i16 first_, i16 sm, i16 later, i16& start);
Bool AskTaxRules(i16 id, i16 x, i16 y);
void PlanOne(i16 id, uManager::TPlan& q);
Bool Changed_(uManager::TPlan& q);
Bool Open_(uManager::TPlan& q);
i16 Rank(uManager::TPlan& q);
void CountSums();
void MakePlans();
Bool Protected_(const uVPAData::fcstr& c_);
i16 CodesOpen();
Bool CodesDue();
void NewCodes();
void Apply();
void T(i16 x, i16 y, u8 c_, const rt::PStr<255>& s);
void TR(i16 x, i16 y, u8 c_, const rt::PStr<255>& s);
void Blue_(i16 y1, i16 y2);
void Head(i16 page);
void Box(i16 y1, i16 y2);
void Keys(i16 x, i16 y, const rt::PStr<255>& k, const rt::PStr<255>& s);
rt::PStr<255> Arr(i32 a, i32 b);
rt::PStr<255> WayName(i16 w, i16 start, i16 of_, Bool own);
void DrawPlanets(i16 top, i16 cur, i16 col, rt::PStr<255> note);
void AddI(uManager::TKind k, const rt::PStr<255>& t_, void* v_, i32 l, i32 h, i32 s, Bool b, const rt::PStr<255>& u_, const rt::PStr<255>& a, const rt::PStr<255>& c_);
void RaceInfo(Bool nat);
void Items(i16 page);
rt::PStr<255> ValStr(i16 i);
void Change_(i16 i, i16 d);
void DrawRules(i16 page, i16 cur, i32 before, const rt::PStr<255>& note);
void EditList();
#pragma pack(push,1)
struct PV {
  uManager::TFile MF;
  Bool Have;
  Bool Loaded;
  uManager::TPlans* PLA;
  i16 PN;
  i32 Sum0;
  i32 Sum1;
  Bool Rnd;
  Bool Resume;
  i16 ResTurn;
  i16 CurP;
  i16 Imported;
  rt::Arr<Bool,1,2047> Take;
  Bool Undone;
  uManager::TKTab* KT;
  uManager::TKTab KTab;
  Bool KGone;
  rt::Arr<uManager::TItem,1,20> It;
  i16 ItN;
  Bool ByK;                // the plan of one planet after K: what was built by hand stays
};
#pragma pack(pop)
static PV pv;

Bool AskWants(i16 id, i16 x, i16 y);
static const rt::PStr<8> WayShort[4] = {rt::PStr<8>(rt::lit("MC now")), rt::PStr<8>(rt::lit("max MC")), rt::PStr<8>(rt::lit("growth")), rt::PStr<8>(rt::lit("growth+"))};
static const rt::PStr<60> Why[4] = {rt::PStr<60>(), rt::PStr<60>(rt::lit("automatic: max money, desert/arctic")), rt::PStr<60>(rt::lit("automatic: max money, low government")), rt::PStr<60>(rt::lit("automatic: max money, few natives"))};
i16 Want(i16 id, i16 w) {
  return uManager::pv.MF.want[w][id] - 1 >= 0 ? (uManager::pv.MF.want[w][id] == 1 ? WStay : uManager::pv.MF.want[w][id] - 2) : WAuto;
}
void SetWant(i16 id, i16 w, i16 v) {
  uManager::pv.MF.want[w][id] = v == WAuto ? 0 : v == WStay ? 1 : v + 2;
}
// tax rule k of planet id, or the general one
i16 TaxRule(i16 id, i16 k, i16 general) {
  return uManager::pv.MF.own[k][id] > 0 ? uManager::pv.MF.own[k][id] - 1 : general;
}
void SetTaxRule(i16 id, i16 k, i16 v) {
  uManager::pv.MF.own[k][id] = v < 0 ? 0 : v + 1;
}
Bool HasTaxRule(i16 id) {
  for (i16 k = 1; k <= 8; k++) {
    if (k != 1 && k != 5 && uManager::pv.MF.own[k][id] > 0) {      // the way has a column of its own
      return true;
    }
  }
  return false;
}
// "f100 m d20 n10": what was set with K
rt::PStr<255> WantStr(i16 id, Bool blanks) {
  std::string a;
  for (i16 w = 1; w <= 5; w++) {
    i16 v = Want(id, w);
    if (v != WAuto) {
      if (blanks && !a.empty()) a += ' ';
      a += " fmdnc"[w];
      a += v == WStay ? "=" : v == WAll ? "" : std::to_string(v) + (w > 3 ? "%" : "");
    }
  }
  return rt::PStr<255>(rt::SV(a.data(), (i32)a.size()));
}
#pragma pack(push,1)
struct PC {
  rt::PStr<8> MgrTag = rt::PStr<8>(rt::lit("VPA64MGR"));
  rt::Arr<double,0,2> Disc = {{0.9, 1.0, 1.0}};
  rt::Arr<rt::PStr<10>,1,5> PName = {{rt::PStr<10>(rt::lit("Planets")), rt::PStr<10>(rt::lit("Natives")), rt::PStr<10>(rt::lit("Colonists")), rt::PStr<10>(rt::lit("Buildings")), 
        rt::PStr<10>(rt::lit("Codes"))}};
  rt::Arr<rt::PStr<12>,0,3> Way_ = {{rt::PStr<12>(rt::lit("money now")), rt::PStr<12>(rt::lit("max money")), rt::PStr<12>(rt::lit("growth")), rt::PStr<12>(rt::lit("growth+"))}};
  rt::Arr<rt::PStr<14>,0,3> ValStr_Mode = {{rt::PStr<14>(rt::lit("none")), rt::PStr<14>(rt::lit("a number")), rt::PStr<14>(rt::lit("all")), rt::PStr<14>(rt::lit("empty by turn"))}};
};
#pragma pack(pop)
static PC pc;

// Cyborg: money by turn
// --------------------------------------------------------------- file
rt::PStr<255> FName() {
  rt::PStr<255> FName_r;
  rt::sassign(FName_r, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64MGR"), rt::sv(uVPAData::v.plstr), rt::lit(".DB")));
  return FName_r;
}

rt::PStr<255> ProgDir() {
  rt::PStr<255> s;
  rt::PStr<255> ProgDir_r;
  rt::sassign(s, rt::sv(rt::paramstr(0)));
  while (!rt::empty(s) && !rt::in(s[s.len], {{'\\','\\'}, {':',':'}, {'/','/'}})) {
    rt::del(s, s.len, 1);
  }
  rt::sassign(ProgDir_r, rt::sv(s));
  return ProgDir_r;
}

rt::PStr<255> DName() {
  rt::PStr<255> DName_r;
  rt::sassign(DName_r, rt::cat(rt::sv(uManager::ProgDir()), rt::lit("VPA64MGR.DEF")));
  return DName_r;
}

void NewRules(uManager::TRules& r) {
  {
    r.rv = 2;
    r.xNat = 1000;
    r.xGov = 80;
    r.xClim = uAuxF::Yes;
    r.auto_ = uAuxF::Yes;
    r.nStart = 15;
    r.nSM = uManager::MNow;
    r.nMeth = uManager::MMax;
    r.cStart = 15;
    r.cSM = uManager::MMax;
    r.cMeth = uManager::MMax;
    // taxes slow down the growth, clans are worth more at first
    r.bRich = 170;
    if (r.bSell) {
      r.bSellN = 0;
    } else {
      r.bSellN = -1;
    }
    r.bbD = 0;
    r.bbF = 0;
  }
}

// rules saved before 1.0.39
void Newer(uManager::TRules& r) {
  if (r.rv < 2) {
    r.rv = 2;
    r.xNat = 1000;
    r.xGov = 80;
    r.xClim = uAuxF::Yes;
  }
}
void DefaultRules(uManager::TRules& r) {
  rt::fill(&r, (int)sizeof(uManager::TRules), (int)0);
  {
    r.nTax = uAuxF::Yes;
    r.nEarly = uAuxF::Yes;
    r.nLook = 12;
    r.nGrow = 70;                                          // 1.0.32: was 40
    r.nFull = 70;                                          // 1.0.33: was 40
    r.nMax = 100;
    r.nMin = 1;
    r.cTax = uAuxF::Yes;
    r.cFrom = 1000;
    r.cGrow = 70;
    r.cFull = 70;                                          // 1.0.33: was 40
    r.cMax = 100;
    r.bOn = uAuxF::Yes;
    r.bF1 = 15;
    r.bM1 = 20;
    r.bD1 = 16;                                            // 1.0.33: was 15
    r.bF = -1;
    r.bD = 21;
    r.bMode = 3;
    r.bM = 100;
    r.bT = 60;
    r.bLeave = 0;
    r.bSell = uAuxF::No;
    r.fNew = uAuxF::Yes;
    rt::sassign(r.fList, rt::lit("NUK ATT PB\? mf\? bum dmp con noc NTP HYP lfm gs\? bd\? ###"));
  }
  uManager::NewRules(r);
  r.nSM = r.nMeth = r.cSM = r.cMeth = uManager::MGrowP;      // 1.0.22: new games
}

Bool Sane(uManager::TRules& r) {
  Bool Sane_r;
  {
    Sane_r = rt::in(r.nLook, {{1,uManager::MaxLook}}) && rt::in(r.nGrow, {{0,100}}) && rt::in(r.nFull, {{0,100}}) && rt::in(r.nMax, {{0,100}}) && r.nMin >= 0 && rt::in(r.cGrow, {{0,100}}) && rt::in(r.cFull, {{0,100}}) && rt::in(r.cMax, {{0,100}}) && rt::in(r.bMode, {{0,3}}) && r.fList.len <= 100 && rt::in(r.nSM, {{0,3}}) && rt::in(r.nMeth, {{0,3}}) && rt::in(r.cSM, {{0,3}}) && rt::in(r.cMeth, {{0,3}}) && r.nStart >= 0 && r.cStart >= 0 && r.bRich >= 0 && r.bSellN >= -1 && r.bbD >= 0 && r.bbF >= 0 && rt::in(r.bRF, {{0,9}}) && rt::in(r.bRM, {{0,9}}) && rt::in(r.xNat, {{0,30000}}) && rt::in(r.xGov, {{0,200}});
  }
  return Sane_r;
}

Bool ReadRules() {
  rt::File g;
  uManager::TRules r;
  i32 n;
  rt::PStr<8> t;
  Bool ok;
  Bool ReadRules_r;
  ReadRules_r = uAuxF::No;
  uManager::DefaultRules(uManager::pv.MF.rules);
  rt::assign(g, rt::sv(uManager::DName()));
  rt::filemode = 0;
  rt::reset(g, 1);
  if (rt::ioresult() != 0) {
    return ReadRules_r;
  }
  if (rt::filesize(g) == 220) {
    rt::blockread(g, &t, 9, n);
    rt::blockread(g, &r, (int)sizeof(uManager::TRules), n);
    ok = rt::ioresult() == 0 && rt::cmp(rt::sv(t), rt::sv(uManager::pc.MgrTag)) == 0;
    if (ok && r.rv == 0) {
      uManager::NewRules(r);
    }
    Newer(r);
    if (ok && uManager::Sane(r)) {
      uManager::pv.MF.rules = r;
      ReadRules_r = uAuxF::Yes;
    }
  }
  rt::close(g);
  if (rt::ioresult() == 0) {
    ;
  }
  return ReadRules_r;
}

void WriteDefaults() {
  rt::File g;
  rt::PStr<8> t;
  rt::assign(g, rt::sv(uManager::DName()));
  rt::filemode = 2;
  rt::rewrite(g, 1);
  if (rt::ioresult() != 0) {
    return;
  }
  rt::sassign(t, rt::sv(uManager::pc.MgrTag));
  rt::blockwrite(g, &t, 9);
  rt::blockwrite(g, &uManager::pv.MF.rules, (int)sizeof(uManager::TRules));
  rt::close(g);
  if (rt::ioresult() == 0) {
    ;
  }
}

void SaveF() {
  rt::File g;
  rt::File o;
  Bool ok;
  if (!uVPAData::c.RWMode) {
    return;
  }
  rt::sassign(uManager::pv.MF.tag, rt::sv(uManager::pc.MgrTag));
  uManager::pv.MF.ver = uManager::MgrVer;
  rt::assign(g, rt::cat(rt::sv(uManager::FName()), rt::lit(".new")));
  rt::filemode = 2;
  rt::rewrite(g, 1);
  if (rt::ioresult() != 0) {
    return;
  }
  rt::blockwrite(g, &uManager::pv.MF, (int)sizeof(uManager::TFile));
  ok = rt::ioresult() == 0;
  rt::close(g);
  if (rt::ioresult() != 0) {
    ok = uAuxF::No;
  }
  if (!ok) {
    rt::erase(g);
    if (rt::ioresult() == 0) {
      ;
    }
    return;
  }
  rt::assign(o, rt::sv(uManager::FName()));
  rt::erase(o);
  if (rt::ioresult() == 0) {
    ;
  }
  rt::rename(g, rt::sv(uManager::FName()));
  if (rt::ioresult() == 0) {
    uManager::pv.Have = uAuxF::Yes;
  }
}

void LoadF() {
  rt::File g;
  i32 n;
  i32 old;
  i16 i;
  if (uManager::pv.Loaded) {
    return;
  }
  uManager::pv.Loaded = uAuxF::Yes;
  uManager::pv.Have = uAuxF::No;
  uManager::pv.Imported = -1;
  rt::fill(&uManager::pv.MF, (int)sizeof(uManager::TFile), (int)0);
  rt::assign(g, rt::sv(uManager::FName()));
  rt::filemode = 0;
  rt::reset(g, 1);
  if (rt::ioresult() == 0) {
    old = (i64)((Char*)&uManager::pv.MF.autoTurn - (Char*)&uManager::pv.MF);
    // the file of 4.1.82 ends here, that of 4.1.83 to GodPlanets 1.0.2 before the values set with K
    if (rt::filesize(g) == (int)sizeof(uManager::TFile) || rt::filesize(g) == 41172 + 20470 || rt::filesize(g) == 41172 || rt::filesize(g) == old) {
      n = rt::filesize(g);
      rt::blockread(g, &uManager::pv.MF, n, n);
      uManager::pv.Have = rt::ioresult() == 0 && rt::cmp(rt::sv(uManager::pv.MF.tag), rt::sv(uManager::pc.MgrTag)) == 0 && rt::in(uManager::pv.MF.ver, {{1,1}, {uManager::MgrVer,uManager::MgrVer}});
      if (uManager::pv.Have && uManager::pv.MF.ver == 1) {
        uManager::NewRules(uManager::pv.MF.rules);
        for (rt::Up f1(i, 1, uVPAData::NUM_PLANETS); f1.go; f1.next()) {
          uManager::pv.MF.baseF[i] = -1;
          uManager::pv.MF.baseM[i] = -1;
          uManager::pv.MF.baseD[i] = -1;
          uManager::pv.MF.setF[i] = -1;
          uManager::pv.MF.setM[i] = -1;
          uManager::pv.MF.setD[i] = -1;
        }
        uManager::pv.MF.ver = uManager::MgrVer;
      }
      if (uManager::pv.Have && n != (int)sizeof(uManager::TFile)) {
        for (i = 1; i <= uVPAData::NUM_PLANETS; i++) {       // the way set with G was one for both
          uManager::pv.MF.own[1][i] = uManager::pv.MF.meth[i];
          uManager::pv.MF.own[5][i] = uManager::pv.MF.meth[i];
          uManager::pv.MF.meth[i] = 0;
        }
      }
      if (uManager::pv.Have) {
        Newer(uManager::pv.MF.rules);
        uManager::pv.Have = uManager::Sane(uManager::pv.MF.rules);
      }
    }
    rt::close(g);
    if (rt::ioresult() == 0) {
      ;
    }
  }
  if (!uManager::pv.Have) {
    rt::fill(&uManager::pv.MF, (int)sizeof(uManager::TFile), (int)0);
    if (uManager::ReadRules()) {
      ;
    }
  }
}

void MgrTurnStart() {
  uVPAData::CloneKeep keep;
  i16 i;
  uVPAData::PRec* p;
  uManager::LoadF();
  if ((uVPAData::c.TEnd == nullptr || rt::nn(uVPAData::c.TEnd)->data == nullptr) || uManager::pv.MF.baseTurn == uVPAData::c.today) {
    return;
  }
  uManager::pv.MF.baseTurn = uVPAData::c.today;
  for (rt::Up f2(i, 1, uVPAData::NUM_PLANETS); f2.go; f2.next()) {
    p = rt::nn(rt::nn(uVPAData::c.TEnd)->data)->planet[i];
    uManager::pv.MF.baseN[i] = -1;
    uManager::pv.MF.baseC[i] = -1;
    uManager::pv.MF.baseF[i] = -1;
    uManager::pv.MF.baseM[i] = -1;
    uManager::pv.MF.baseD[i] = -1;
    if (p != nullptr) {
      if (rt::nn(p)->owner == uVPAData::v.player && rt::nn(p)->when == uVPAData::c.today) {
        uManager::pv.MF.baseN[i] = rt::nn(p)->Ntax;
        uManager::pv.MF.baseC[i] = rt::nn(p)->Ctax;
        uManager::pv.MF.baseF[i] = rt::nn(p)->factories;
        uManager::pv.MF.baseM[i] = rt::nn(p)->mines;
        uManager::pv.MF.baseD[i] = rt::nn(p)->defense;
        if (uManager::pv.MF.first[i] == 0 && uManager::pv.MF.autoTurn > 0) {
          uManager::pv.MF.first[i] = uVPAData::c.today;
        }
        continue;
      }
    }
    uManager::pv.MF.first[i] = 0;
    uManager::pv.MF.meth[i] = 0;
    for (i16 k = 1; k <= 8; k++) {
      uManager::pv.MF.own[k][i] = 0;
    }
  }
  if (uManager::pv.Have) {
    uManager::SaveF();
  }
}

// 4.1.83: how long the planets are ours, from the turns in the database (once in a game)
void FindFirst() {
  i16 i;
  i16 t;
  uVPAData::TRec* r;
  Bool had;
  rt::Arr<Bool,1,2047> open_;
  Bool some;
  for (rt::Up f3(i, 1, uVPAData::NUM_PLANETS); f3.go; f3.next()) {
    open_[i] = uAuxF::No;
    if (uManager::pv.MF.first[i] == 0 && rt::nn(rt::nn(uVPAData::c.TEnd)->data)->planet[i] != nullptr) {
      {
        auto& w1 = (*rt::nn(rt::nn(rt::nn(uVPAData::c.TEnd)->data)->planet[i]));
        open_[i] = w1.owner == uVPAData::v.player && w1.when == uVPAData::c.today;
      }
    }
    if (open_[i]) {
      uManager::pv.MF.first[i] = uVPAData::c.today;
    }
  }
  t = uVPAData::c.today;
  do {
    --t;
    r = uVPAData::TSearch(t);
    if (r == nullptr || uVPAData::c.today - t > 40) {
      break;
    }
    had = rt::nn(r)->data != nullptr;
    if (!had) {
      if (!uVPAData::LoadTurnData(r)) {
        break;
      }
    }
    some = uAuxF::No;
    for (rt::Up f4(i, 1, uVPAData::NUM_PLANETS); f4.go; f4.next()) {
      if (open_[i]) {
        open_[i] = uAuxF::No;
        if (rt::nn(rt::nn(r)->data)->planet[i] != nullptr) {
          if (rt::nn(rt::nn(rt::nn(r)->data)->planet[i])->owner == uVPAData::v.player && rt::nn(rt::nn(rt::nn(r)->data)->planet[i])->when == t) {
            open_[i] = uAuxF::Yes;
            uManager::pv.MF.first[i] = t;
            some = uAuxF::Yes;
          }
        }
      }
    }
    if (!had) {
      uVPAData::DisposeTurnData(r);
    }
  } while (!!some);
}

Bool MgrOn() {
  Bool MgrOn_r;
  uManager::LoadF();
  MgrOn_r = uManager::pv.Have;
  return MgrOn_r;
}

Bool MgrKept(i16 pid) {
  Bool MgrKept_r;
  MgrKept_r = pid >= 1 && pid <= uVPAData::NUM_PLANETS && uManager::pv.MF.keep[pid];
  return MgrKept_r;
}

rt::PStr<255> MgrWants(i16 pid) {
  return pid >= 1 && pid <= uVPAData::NUM_PLANETS && !uManager::pv.MF.keep[pid] ? WantStr(pid, uAuxF::No) : rt::PStr<255>(rt::lit(""));   // the first 12 fit beside the K
}

rt::PStr<255> MgrWord(i16 pid) {
  rt::PStr<255> MgrWord_r;
  if (!uManager::pv.MF.rules.auto_) {
    rt::sassign(MgrWord_r, rt::lit("all manual"));
  } else if (uManager::MgrKept(pid)) {
    rt::sassign(MgrWord_r, rt::lit("manual"));
  } else {
    rt::sassign(MgrWord_r, rt::lit("automatic"));
  }
  return MgrWord_r;
}

// --------------------------------------------------------------- randmax.ini
struct Import_F {
  rt::Text t;
  rt::AStr line;
  rt::AStr o;
  rt::AStr r;
  i16 sec;
  i16 i;
  i16 k;
  i16 id;
  i16 cnt;
  rt::PStr<255> w;
  Bool first;
  rt::PStr<255> list;
  rt::PStr<255> list3;
  rt::PStr<255> NextWord(rt::AStr& a) {
    i16 j;
    rt::PStr<255> NextWord_r;
    while (!rt::empty(a) && rt::in(a[1], {{' ',' '}, {0x09,0x09}})) {
      rt::del(a, 1, 1);
    }
    j = 1;
    while (j <= rt::length(rt::sv(a)) && !rt::in(a[j], {{' ',' '}, {0x09,0x09}})) {
      ++j;
    }
    rt::sassign(NextWord_r, rt::sv(rt::copya(rt::sv(a), 1, j - 1)));
    rt::del(a, 1, j - 1);
    return NextWord_r;
  }
  i16 Num(const rt::PStr<255>& s, i16 def) {
    i16 v_;
    i16 c_;
    i16 Num_r;
    rt::val(rt::sv(s), v_, c_);
    if (rt::empty(s) || c_ != 0) {
      Num_r = def;
    } else {
      Num_r = v_;
    }
    return Num_r;
  }
  void Orders(rt::AStr a) {
    Bool fSeen;
    Bool mSeen;
    Bool dSeen;
    i16 v_;
    fSeen = uAuxF::No;
    mSeen = uAuxF::No;
    dSeen = uAuxF::No;
    {
      auto& w2 = uManager::pv.MF.rules;
      w2.nTax = uAuxF::No;
      w2.cTax = uAuxF::No;
      w2.bF1 = 0;
      w2.bM1 = 0;
      w2.bD1 = 0;
      w2.bF = 0;
      w2.bMode = 0;
      w2.bD = 0;
      do {
        rt::sassign(w, rt::sv(NextWord(a)));
        if (rt::empty(w)) {
          break;
        }
        v_ = Num(rt::copy(rt::sv(w), 2, 9), -1);
        switch (w[1]) {
        case 'f': {
          if (fSeen || v_ < 0) {
            w2.bF = v_;
          } else {
            w2.bF1 = v_;
          }
          fSeen = uAuxF::Yes;
          break;
        }
        case 'm': {
          if (mSeen || v_ < 0) {
            if (v_ < 0) {
              w2.bMode = 2;
            } else {
              w2.bMode = 1;
              w2.bM = v_;
            }
          } else {
            w2.bM1 = v_;
          }
          mSeen = uAuxF::Yes;
          break;
        }
        case 'd': {
          if (dSeen || v_ < 0) {
            w2.bD = v_;
          } else {
            w2.bD1 = v_;
          }
          dSeen = uAuxF::Yes;
          break;
        }
        case 'n': case 't': {
          w2.nTax = uAuxF::Yes;
          w2.nSM = w2.nMeth = w[1] == 'n' ? uManager::MGrowP : uManager::MNow;
          if (rt::in(v_, {{0,100}})) {
            w2.nFull = v_;
          }
          break;
        }
        case 'c': case 'a': {
          w2.cTax = uAuxF::Yes;
          w2.cSM = w2.cMeth = w[1] == 'c' ? uManager::MGrowP : uManager::MNow;
          if (rt::in(v_, {{0,100}})) {
            w2.cFull = v_;
          }
          break;
        }
        case 's': {
          w2.bSellN = uAuxF::MaxL(v_, 0);
          break;
        }
        case 'b': {
          v_ = Num(rt::copy(rt::sv(w), 3, 9), -1);
          if (w[2] == 'd') {
            if (v_ < 0) {
              w2.bbD = 200;
            } else {
              w2.bbD = v_;
            }
          } else if (w[2] == 'f') {
            if (v_ < 0) {
              w2.bbF = 60;
            } else {
              w2.bbF = v_;
            }
          }
          break;
        }
        }
      } while (true);
      if (w2.bF == 0) {
        w2.bF = w2.bF1;
      }
      if (w2.bD == 0) {
        w2.bD = w2.bD1;
      }
      if (w2.bMode == 0 && w2.bM1 > 0) {
        w2.bMode = 1;
        w2.bM = w2.bM1;
      }
    }
  }
  // a line with "keep": its factories, mines and defense posts are set as with K; a line without them = all by hand
  void Fixed(rt::AStr a) {
    Bool some = uAuxF::No;
    rt::Arr<i16,1,5> v{};
    v[wFac] = v[wMin] = v[wDef] = WStay;
    v[wNat] = v[wCol] = WStay;
    do {
      rt::sassign(w, rt::sv(NextWord(a)));
      if (rt::empty(w)) {
        break;
      }
      i16 n = Num(rt::copy(rt::sv(w), 2, 9), WAll);
      i16 x = w[1] == 'f' ? wFac : w[1] == 'm' ? wMin : w[1] == 'd' ? wDef : 0;
      if (x > 0 && n >= 0) {
        v[x] = uAuxF::Min(n, WAll);
        some = uAuxF::Yes;
      } else if (w[1] == 'n' || w[1] == 't') {
        v[wNat] = WAuto;
      } else if (w[1] == 'c' || w[1] == 'a') {
        v[wCol] = WAuto;
      }
    } while (true);
    uManager::pv.MF.keep[id] = !some;
    for (i16 x = 1; x <= 5; x++) {
      SetWant(id, x, some ? v[x] : (i16)WAuto);
    }
  }
  // 1.0.22: tax orders of one planet: n c = growth method and the happiness at the limit, t a = fixed tax to a
  // happiness, ntn ntc = no tax
  Bool Taxes(rt::AStr a) {
    Bool some = uAuxF::No;
    while (true) {
      rt::sassign(w, rt::lowers(rt::sv(NextWord(a))));
      if (rt::empty(w)) {
        return some;
      }
      const Bool ntn = rt::cmp(rt::sv(w), rt::lit("ntn")) == 0, ntc = rt::cmp(rt::sv(w), rt::lit("ntc")) == 0;
      if (ntn || ntc) {
        SetTaxRule(id, ntn ? 4 : 8, 0);
        some = uAuxF::Yes;
        continue;
      }
      const i16 v = Num(rt::copy(rt::sv(w), 2, 9), -1);
      const Char c = w[1];
      if ((c != 'n' && c != 't' && c != 'c' && c != 'a') || (w.len > 1 && !rt::in(v, {{0,100}}))) {
        continue;
      }
      const i16 o = c == 'n' || c == 't' ? 0 : 4;
      const Bool fix = c == 't' || c == 'a';
      SetTaxRule(id, o + 1, fix ? uManager::MNow : uManager::MGrowP);
      if (v >= 0) {
        SetTaxRule(id, o + 3, v);
        if (fix) {
          SetTaxRule(id, o + 2, v);
        }
      }
      some = uAuxF::Yes;
    }
  }
  void run() {
    uManager::pv.Imported = -1;
    rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("randmax.ini")));
    rt::filemode = 0;
    rt::reset(t);
    if (rt::ioresult() != 0) {
      return;
    }
    cnt = 0;
    sec = 1;
    first = uAuxF::Yes;
    list.len = 0;
    while (!rt::eof(t)) {
      rt::rd(t, line); rt::readln(t);
      if (rt::ioresult() != 0) {
        break;
      }
      if (rt::cmp(rt::sv(rt::copya(rt::sv(line), 1, 3)), rt::lit("***")) == 0) {
        ++sec;
        continue;
      }
      o = line;
      r = rt::lit("");
      i = rt::pos(rt::lit("#"), rt::sv(o));
      k = rt::pos(rt::lit(";"), rt::sv(o));
      if (i == 0 || (k > 0 && k < i)) {
        i = k;
      }
      if (i > 0) {
        r = rt::copya(rt::sv(o), i + 1, 255);
        o = rt::copya(rt::sv(o), 1, i - 1);
      }
      while (!rt::empty(r) && rt::in(r[1], {{' ',' '}, {0x09,0x09}})) {
        rt::del(r, 1, 1);
      }
      switch (sec) {
      case 1: {
        rt::sassign(w, rt::sv(NextWord(o)));
        if (rt::empty(w)) {
          continue;
        }
        ++cnt;
        if (rt::cmp(rt::sv(rt::lowers(rt::sv(w))), rt::lit("default")) == 0) {
          rt::sassign(w, rt::lit("NUK ATT PB\? mf\? bum dmp con noc ###"));
        }
        if (list.len + w.len + 1 <= 100) {
          if (!rt::empty(list)) {
            rt::sassign(list, rt::cat(rt::sv(list), rt::lit(" ")));
          }
          rt::sassign(list, rt::cat(rt::sv(list), rt::sv(w)));
        }
        break;
      }
      case 2: {
        rt::sassign(w, rt::sv(NextWord(o)));
        if (rt::empty(w)) {
          continue;
        }
        id = Num(w, -1);
        if (id == 0) {
          Orders(o);
          ++cnt;
        } else if (id >= 1 && id <= uVPAData::NUM_PLANETS) {
          if (rt::cmp(rt::sv(rt::lowers(rt::sv(rt::copya(rt::sv(r), 1, 4)))), rt::lit("keep")) == 0 || rt::cmp(rt::sv(rt::lowers(rt::sv(rt::copya(rt::sv(r), 1, 4)))), rt::lit("fest")) == 0) {
            Fixed(o);
            ++cnt;
          } else if (Taxes(o)) {
            ++cnt;
          }
        }
        break;
      }
      case 3: {
        rt::sassign(w, rt::sv(rt::lowers(rt::sv(NextWord(o)))));
        rt::sassign(list3, rt::sv(rt::lowers(rt::sv(NextWord(o)))));
        i = Num(list3, -1);
        {
          auto& w3 = uManager::pv.MF.rules;
          k = cnt;
          ++cnt;
          if (rt::cmp(rt::sv(w), rt::lit("nth")) == 0 && rt::in(i, {{0,100}})) {
            w3.nFull = i;
          } else if (rt::cmp(rt::sv(w), rt::lit("cth")) == 0 && rt::in(i, {{0,100}})) {
            w3.cFull = i;
          } else if (rt::cmp(rt::sv(w), rt::lit("mnt")) == 0 && rt::in(i, {{0,100}})) {
            w3.nMax = i;
          } else if (rt::cmp(rt::sv(w), rt::lit("mct")) == 0 && rt::in(i, {{0,100}})) {
            w3.cMax = i;
          } else if ((rt::cmp(rt::sv(w), rt::lit("ctx")) == 0 || rt::cmp(rt::sv(w), rt::lit("cts")) == 0) && i > 0) {
            w3.cFrom = (i64)(uAuxF::IIF(i <= 10, 1, 0) * (i32)i) * 10000 + uAuxF::IIF(i <= 10, 0, 1) * (i32)i;
          } else if ((rt::cmp(rt::sv(w), rt::lit("mcc")) == 0 || rt::cmp(rt::sv(w), rt::lit("cmp")) == 0) && i > 0) {
            w3.cFrom = i;
          } else if (rt::cmp(rt::sv(w), rt::lit("not")) == 0 && rt::cmp(rt::sv(list3), rt::lit("no")) == 0) {
            w3.nMeth = uAuxF::Min(w3.nMeth, uManager::MGrow);
            w3.nSM = uAuxF::Min(w3.nSM, uManager::MGrow);
          } else if (rt::cmp(rt::sv(w), rt::lit("cot")) == 0 && rt::cmp(rt::sv(list3), rt::lit("no")) == 0) {
            w3.cMeth = uAuxF::Min(w3.cMeth, uManager::MGrow);
            w3.cSM = uAuxF::Min(w3.cSM, uManager::MGrow);
          } else if (rt::cmp(rt::sv(w), rt::lit("mnm")) == 0 && i >= 0 && i <= 50) {
            w3.nMin = i;
          } else if (rt::cmp(rt::sv(w), rt::lit("rno")) == 0 && rt::cmp(rt::sv(list3), rt::lit("no")) != 0) {
            w3.fNew = uAuxF::No;
          } else if (rt::cmp(rt::sv(w), rt::lit("ssp")) == 0 && rt::cmp(rt::sv(list3), rt::lit("no")) != 0) {
            w3.bSellN = uAuxF::MaxL(i, 0);
          } else {
            cnt = k;
          }
        }
        break;
      }
      }
    }
    rt::close(t);
    if (rt::ioresult() == 0) {
      ;
    }
    if (!rt::empty(list)) {
      rt::sassign(uManager::pv.MF.rules.fList, rt::sv(list));
    }
    uManager::pv.Imported = cnt;
  }
};
void Import() {
  Import_F f_{};
  f_.run();
}

// --------------------------------------------------------------- the plan
Bool OwnPlanet(i16 i) {
  uVPAData::PRec* p;
  Bool OwnPlanet_r;
  OwnPlanet_r = uAuxF::No;
  p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[i];
  if (p == nullptr) {
    return OwnPlanet_r;
  }
  {
    auto& w4 = (*rt::nn(p));
    OwnPlanet_r = w4.owner == uVPAData::v.player && w4.when == uVPAData::c.today && w4.colonists > 0 && w4.Ctax >= 0 && w4.Cstat >= 0 && w4.mines >= 0 && w4.factories >= 0 && w4.defense >= 0 && w4.supplies >= 0 && w4.funds >= 0 && w4.climate >= 0 && w4.climate <= 100;
  }
  return OwnPlanet_r;
}

// only what lasts: ships that lower the happiness once (pillage, ground attack) are left out
void Lasting(i16 id) {
  if (uVPAData::GetShipsOverPlanet(id, 2) == 0) {
    ;
  }
  uVPAData::v.GSOP[4] = 0;
  uVPAData::v.GSOP[5] = 0;
}

// "all manual" and K: only the values set there are carried out
Bool OnlyWants() {
  return uManager::pv.ByK && !uManager::pv.MF.rules.auto_;
}

struct PlanBuild_F {
  uVPAData::PRec* p;
  i16 id;
  uManager::TPlan& q;
  i16 f;
  i16 m;
  i16 d;
  i16 k;
  i16 need;
  i16 turns;
  i32 su;
  i32 fu;
  Bool big;
  i32 room;
  i32 leave = uManager::pv.MF.rules.bLeave;                // megacredits that stay
  i32 food = 0;                                            // supplies that stay: planetoids
  // 4.1.83: factories and mines that cost no tax
  void Buy(i16& cur, i16 want, i16 most, i16 cost, Bool limited) {
    i32 n;
    if (want < 0) {
      n = most;
    } else {
      n = uAuxF::Min(want, most);
    }
    n = (i64)n - cur;
    if (limited) {
      n = uAuxF::MinL(n, room);
    }
    if (n <= 0) {
      return;
    }
    if (uVPAData::v.Addon.NUNS) {
      n = uAuxF::MinL(n, rt::idiv((i64)fu - leave, cost + 1));
    } else {
      n = uAuxF::MinL(uAuxF::MinL(n, su - food), rt::idiv((i64)fu + su - food - leave, cost + 1));
    }
    if (n <= 0) {
      return;
    }
    if (uVPAData::v.Addon.NUNS) {
      fu = fu - (i64)n * (cost + 1);
    } else {
      su = (i64)su - n;
      fu = fu - (i64)n * cost;
      if (fu < 0) {
        su = (i64)su + fu;
        fu = 0;
      }
    }
    cur = (i64)cur + n;
    if (limited) {
      room = (i64)room - n;
    }
  }
  struct RichRoom_F {
    PlanBuild_F& up;
    uVPAData::PRec sv;
    i16 e;
    i16 j;
    i32 a;
    i32 b;
    i32 RichRoom_r;
    i16 Steady(i16 n) {
      i16 t;
      i16 Steady_r;
      rt::nn(up.p)->factories = n;
      rt::nn(up.p)->mines = 0;
      t = uManager::pv.MF.rules.nMax;
      do {
        rt::nn(up.p)->Ntax = t;
        if (t == 0 || uVPAData::NHappyChange(up.id, uAuxF::No) >= 0) {
          break;
        }
        --t;
      } while (true);
      Steady_r = t;
      return Steady_r;
    }
    i32 run() {
      RichRoom_r = 30000;
      if (((!up.q.nat || uManager::pv.MF.rules.bRich == 0) || !uManager::pv.MF.rules.nTax) || uVPAData::c.Race[uVPAData::v.player] == 6) {
        return RichRoom_r;
      }
      sv = (*rt::nn(up.p));
      uManager::Lasting(up.id);
      rt::nn(up.p)->Nstat = 50;
      e = Steady(up.f + up.m);
      if (e > 0) {
        rt::nn(up.p)->Nstat = 200;
        rt::nn(up.p)->Cstat = 200;
        rt::nn(up.p)->Ctax = 0;
        rt::nn(up.p)->Ntax = e;
        a = uVPAData::PlanetIncome(up.p, up.id, uAuxF::No);
        rt::nn(up.p)->Ntax = e - 1;
        b = uVPAData::PlanetIncome(up.p, up.id, uAuxF::No);
        if ((i64)a - b >= uManager::pv.MF.rules.bRich) {
          rt::nn(up.p)->Nstat = 50;
          j = 0;
          while (j < 700 && Steady(up.f + up.m + j + 1) >= e) {
            ++j;
          }
          RichRoom_r = j;
        }
      }
      (*rt::nn(up.p)) = sv;
      uVPAData::v.GSOP[1] = 0;
      return RichRoom_r;
    }
  };
  i32 RichRoom() {
    RichRoom_F f_{*this};
    return f_.run();
  }
  void Pay(i32 n, i32 cost) {
    fu = fu - (i64)n * cost;
    if (fu < 0) {
      su = (i64)su + fu;
      fu = 0;
    }
  }
  void BuildBase() {
    uVPAData::BRec* b;
    uVPAData::TFullPrice c_;
    i32 n;
    i32 mo;
    b = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[id];
    if (b == nullptr) {
      return;
    }
    if (rt::nn(b)->owner != uVPAData::v.player) {
      return;
    }
    {
      auto& w5 = uManager::pv.MF.rules;
      n = uAuxF::Min(w5.bbD, uVPAData::NuMaxBaseDef(id, uVPAData::v.player)) - rt::nn(b)->defense;
      mo = fu;
      if (!uVPAData::v.Addon.NUNS) {
        mo = (i64)mo + su;
      }
      n = uAuxF::MinL(uAuxF::MinL(n, q.pD), rt::idiv((i64)mo - w5.bLeave, uVPAData::c.mfdCost[uVPAData::_Defense]));
      if (n > 0) {
        q.bd1 = (i64)rt::nn(b)->defense + n;
        q.pD = (i64)q.pD - n;
        Pay(n, uVPAData::c.mfdCost[uVPAData::_Defense]);
      }
      uVPAData::GetFighterCost(uVPAData::v.player, c_);
      n = uAuxF::Min(w5.bbF, uVPAData::NuMaxBaseFig(id, uVPAData::v.player)) - rt::nn(b)->fighters;
      mo = fu;
      if (!uVPAData::v.Addon.NUNS) {
        mo = (i64)mo + su;
      }
      if (c_.MC > 0) {
        n = uAuxF::MinL(n, rt::idiv((i64)mo - w5.bLeave, c_.MC));
      }
      if (c_.Tri > 0) {
        n = uAuxF::MinL(n, rt::idiv(q.pT, c_.Tri));
      }
      if (c_.Dur > 0) {
        n = uAuxF::MinL(n, rt::idiv(q.pD, c_.Dur));
      }
      if (c_.Mol > 0) {
        n = uAuxF::MinL(n, rt::idiv(q.pM, c_.Mol));
      }
      if (c_.Supplies > 0) {
        n = 0;
      }
      if (n > 0) {
        q.bf1 = (i64)rt::nn(b)->fighters + n;
        Pay(n, c_.MC);
        q.pT = q.pT - (i64)n * c_.Tri;
        q.pD = q.pD - (i64)n * c_.Dur;
        q.pM = q.pM - (i64)n * c_.Mol;
      }
    }
  }
  i16 Need1(i32 core, i16 dens) {
    i16 k;
    i16 m0;
    i32 r;
    i16 Need1_r;
    Need1_r = 0;
    if (core <= 0 || dens <= 0) {
      return Need1_r;
    }
    m0 = rt::nn(p)->mines;
    k = 0;
    do {
      ++k;
      rt::nn(p)->mines = k;
      r = (i32)uVPAData::MiningRate(p, 1000000000, dens, nullptr) * turns;
    } while (!(r >= core || k >= uVPAData::MaxPlanetStruct(p, 200)));
    rt::nn(p)->mines = m0;
    Need1_r = k;
    return Need1_r;
  }
  // a value set with K: that many, those of this turn are taken back if they are too many
  void Fixed(i16 w, i16& cur, i16 start, i16 most, i16 cost) {
    i16 v = Want(id, w);
    if (v < 0) {
      return;
    }
    i16 n = cur - uAuxF::Max(v, start);
    if (n > 0) {
      cur = cur - n;
      if (uVPAData::v.Addon.NUNS) {
        fu = (i64)fu + (i32)n * (cost + 1);
      } else {
        su = (i64)su + n;
        fu = (i64)fu + (i32)n * cost;
      }
    }
    Buy(cur, v >= WAll ? -1 : v, most, cost, uAuxF::No);
  }
  // 1.0.35: factories and mines by turns, a : b.  False: the money was not enough
  Bool Both(i16 a, i16 b, const uManager::TRules& w) {
    const i16 topF = uVPAData::MaxPlanetStruct(p, 100), topM = uVPAData::MaxPlanetStruct(p, 200);
    i16 wF = w.bF < 0 ? topF : uAuxF::Min(w.bF, topF), wM = topM;
    if (w.bMode == 0) {
      wM = m;
    } else if (w.bMode == 1) {
      wM = uAuxF::Min(w.bM, topM);
    } else if (w.bMode == 3) {
      turns = uAuxF::Max(1, w.bT - uVPAData::c.today);
      wM = uAuxF::Min(topM, uAuxF::Max(uAuxF::Max(Need1(rt::nn(p)->Nc, rt::nn(p)->Nm), Need1(rt::nn(p)->Tc, rt::nn(p)->Tm)), uAuxF::Max(Need1(rt::nn(p)->Dc, rt::nn(p)->Dm), Need1(rt::nn(p)->Mc, rt::nn(p)->Mm))));
    }
    while (f < wF || m < wM) {
      const Bool fac = m >= wM || (f < wF && (i32)f * b <= (i32)m * a);
      const i32 r0 = room;
      i16& cur = fac ? f : m;
      const i16 was = cur;
      Buy(cur, was + 1, fac ? topF : topM, uVPAData::c.mfdCost[fac ? uVPAData::_Factory : uVPAData::_Mine], uAuxF::Yes);
      if (cur == was) {
        return r0 <= 0;                                    // the limit by the taxes of the natives is no lack of money
      }
    }
    return true;
  }
  void run() {
    f = rt::nn(p)->factories;
    m = rt::nn(p)->mines;
    d = rt::nn(p)->defense;
    su = rt::nn(p)->supplies;
    fu = rt::nn(p)->funds;
    room = 30000;
    big = uAuxF::Yes;
    Bool disk = uAuxF::No;
    i32 lim = 0;
    q.bd0 = 0;
    q.bf0 = 0;
    if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[id] != nullptr) {
      {
        auto& w6 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[id]));
        if (w6.owner == uVPAData::v.player) {
          q.bd0 = w6.defense;
          q.bf0 = w6.fighters;
        }
      }
    }
    q.bd1 = q.bd0;
    q.bf1 = q.bf0;
    q.pT = rt::nn(p)->T;
    q.pD = rt::nn(p)->D;
    q.pM = rt::nn(p)->M;
    if (q.redo) {
      // 4.1.83: plan from the start of the turn, take back what was built
      if (uVPAData::v.Addon.NUNS) {
        fu = (i64)fu + (i32)(f - q.f0) * (uVPAData::c.mfdCost[uVPAData::_Factory] + 1) + (i32)(m - q.m0) * (uVPAData::c.mfdCost[uVPAData::_Mine] + 1) + (i32)(d - q.d0) * (uVPAData::c.mfdCost[uVPAData::_Defense] + 1);
      } else {
        su = (i64)su + (f - q.f0) + (m - q.m0) + (d - q.d0);
        fu = (i64)fu + (i32)(f - q.f0) * uVPAData::c.mfdCost[uVPAData::_Factory] + (i32)(m - q.m0) * uVPAData::c.mfdCost[uVPAData::_Mine] + (i32)(d - q.d0) * uVPAData::c.mfdCost[uVPAData::_Defense];
      }
      f = q.f0;
      m = q.m0;
      d = q.d0;
    }
    if (!q.stay) {
      Fixed(wFac, f, q.f0, uVPAData::MaxPlanetStruct(p, 100), uVPAData::c.mfdCost[uVPAData::_Factory]);
      Fixed(wMin, m, q.m0, uVPAData::MaxPlanetStruct(p, 200), uVPAData::c.mfdCost[uVPAData::_Mine]);
      Fixed(wDef, d, q.d0, uVPAData::MaxPlanetStruct(p, 50), uVPAData::c.mfdCost[uVPAData::_Defense]);
    }
    if (!q.stay && !OnlyWants()) {
      const Bool aF = Want(id, wFac) == WAuto, aM = Want(id, wMin) == WAuto, aD = Want(id, wDef) == WAuto;
      if (uManager::pv.MF.rules.bOn) {
        if (uVPAData::v.Addon.NU) {
          if (uVPAData::NuPlanetoid(id)) {
            disk = uAuxF::Yes;
            lim = uVPAData::NuPlanetoidMaxFor(id, uVPAData::c.Race[uVPAData::v.player]);
            big = rt::nn(p)->colonists <= lim;
          }
        }
        if (disk) {
          // 1.0.50: planetoid in a debris disk: the aim is a mining station.  All money and supplies go into factories, then
          // mines, then 15 defense posts, whatever the rules for planets say.  Mines and posts leave what the clans need to live
          leave = 0;
          // supplies in stock after the production that feed all clans: the last number NuOverpop lets nobody die with
          i32 all = 0, die = 0, eat = 0;
          while (uVPAData::NuOverpop(rt::nn(p)->colonists, lim, all, die, eat), die > 0) ++all;
          auto stock = [&] { return (i32)su + uAuxF::MinL(f, rt::nn(p)->colonists); };
          for (i16 was = -1; aF && f != was;) {
            const i16 f0 = f;
            const i32 su0 = su, fu0 = fu, st0 = stock();
            was = f;
            Buy(f, f + 1, uVPAData::MaxPlanetStruct(p, 100), uVPAData::c.mfdCost[uVPAData::_Factory], uAuxF::No);
            if (stock() < st0 && st0 >= all && stock() < all) {      // paid with food: only while there is enough
              f = f0;
              su = su0;
              fu = fu0;
            }
          }
          food = uVPAData::v.Addon.NUNS ? 0 : uAuxF::MaxL(0, all - uAuxF::MinL(f, rt::nn(p)->colonists));
          if (aM) Buy(m, -1, uVPAData::MaxPlanetStruct(p, 200), uVPAData::c.mfdCost[uVPAData::_Mine], uAuxF::No);
          if (aD) Buy(d, 15, uVPAData::MaxPlanetStruct(p, 50), uVPAData::c.mfdCost[uVPAData::_Defense], uAuxF::No);
        } else {
          {
            auto& w7 = uManager::pv.MF.rules;
            if (aF) Buy(f, w7.bF1, uVPAData::MaxPlanetStruct(p, 100), uVPAData::c.mfdCost[uVPAData::_Factory], uAuxF::No);
            if (aM) Buy(m, w7.bM1, uVPAData::MaxPlanetStruct(p, 200), uVPAData::c.mfdCost[uVPAData::_Mine], uAuxF::No);
            if (aD) Buy(d, w7.bD1, uVPAData::MaxPlanetStruct(p, 50), uVPAData::c.mfdCost[uVPAData::_Defense], uAuxF::No);
            room = RichRoom();
            if (w7.bRF > 0 && aF && aM) {                  // 1.0.35, idea of Leonce (Economy Management): both in proportion
              if (!Both(w7.bRF, uAuxF::Max(1, w7.bRM), w7)) {
                goto enough;                               // no money for both aims: nothing of less rank is built
              }
            } else {
            if (aF) Buy(f, w7.bF, uVPAData::MaxPlanetStruct(p, 100), uVPAData::c.mfdCost[uVPAData::_Factory], uAuxF::Yes);
            switch (w7.bMode) {
            case 1: {
              if (aM) Buy(m, w7.bM, uVPAData::MaxPlanetStruct(p, 200), uVPAData::c.mfdCost[uVPAData::_Mine], uAuxF::Yes);
              break;
            }
            case 2: {
              if (aM) Buy(m, -1, uVPAData::MaxPlanetStruct(p, 200), uVPAData::c.mfdCost[uVPAData::_Mine], uAuxF::Yes);
              break;
            }
            case 3: {
              turns = uAuxF::Max(1, w7.bT - uVPAData::c.today);
              need = uAuxF::Max(uAuxF::Max(Need1(rt::nn(p)->Nc, rt::nn(p)->Nm), Need1(rt::nn(p)->Tc, rt::nn(p)->Tm)), uAuxF::Max(Need1(rt::nn(p)->Dc, rt::nn(p)->Dm), Need1(rt::nn(p)->Mc, rt::nn(p)->Mm)));
              if (aM) Buy(m, need, uVPAData::MaxPlanetStruct(p, 200), uVPAData::c.mfdCost[uVPAData::_Mine], uAuxF::Yes);
              break;
            }
            }
            }
            if (aD) Buy(d, w7.bD, uVPAData::MaxPlanetStruct(p, 50), uVPAData::c.mfdCost[uVPAData::_Defense], uAuxF::No);
          }
          enough:;
        }
      }
      if (uManager::pv.MF.rules.bbD > 0 || uManager::pv.MF.rules.bbF > 0) {
        BuildBase();
      }
      {
        auto& w8 = uManager::pv.MF.rules;
        if (big && w8.bSellN >= 0 && su > w8.bSellN && !uVPAData::v.Addon.NUNS) {
          fu = (i64)fu + su - w8.bSellN;
          su = w8.bSellN;
        }
      }
    }
    q.f1 = f;
    q.m1 = m;
    q.d1 = d;
    q.sup = su;
    q.fund = fu;
  }
};
void PlanBuild(uVPAData::PRec* p, i16 id, uManager::TPlan& q) {
  PlanBuild_F f_{p, id, q};
  f_.run();
}

// 1.0.45: who is at riot (under 40) pays nothing, whatever the plan says, and no tax leads there: the turns it takes to climb
// out are longer with it, factories and mines burn, and up to 30 nobody pays at all
constexpr i16 RiotUnder = 40;
static Bool NoRiot(i16 now, i16 change) {
  return now >= RiotUnder && now + change >= RiotUnder;
}

// best taxes for the next turns: inc_ = money, dh = change of the happiness, gr = growth in
// clans by tax; rate = money one clan more brings in a turn, lvl = lowest happiness,
// dsc = worth of money one turn later; KT = money by turn, where the natives vanish
void Best(uManager::TTab& inc_, uManager::TDTab& dh, uManager::TTab& gr, double rate, double dsc, i16 h0, i16 look, i16 most, i16 least, i16 lvl, rt::Open<u8> path) {
  rt::Arr<double,0,100> V_;
  rt::Arr<double,0,100> W;
  rt::Arr<rt::Arr<u8,0,100>,1,40> A;
  rt::Arr<i16,1,101> cand;
  i16 cn;
  i16 k;
  i16 h;
  i16 h2;
  i16 t;
  i16 i;
  i16 bt;
  double x;
  double bv;
  i32 money;
  Bool ok;
  cn = 0;
  for (rt::Up f7(t, 0, most); f7.go; f7.next()) {
    ok = t == 0 || inc_[t] >= (i32)least * t;
    if (ok && t > 0) {
      // more money than every lower tax, else it is of no use
      for (rt::Up f8(i, 1, cn); f8.go; f8.next()) {
        if (cand[i] > 0 && inc_[cand[i]] >= inc_[t]) {
          ok = uAuxF::No;
        }
      }
    }
    if (ok && t > 0 && inc_[t] <= 0) {
      ok = uAuxF::No;
    }
    if (ok) {
      ++cn;
      cand[cn] = t;
    }
  }
  // of the taxes with the same change of the happiness the highest money is enough (tax 0 stays: growth)
  for (rt::Down f9(i, cn - 1, 2); f9.go; f9.next()) {
    if (dh[cand[i]] == dh[cand[i + 1]]) {
      for (rt::Up f10(k, i, cn - 1); f10.go; f10.next()) {
        cand[k] = cand[k + 1];
      }
      --cn;
    }
  }
  for (rt::Up f11(h, 0, 100); f11.go; f11.next()) {
    V_[h] = 0.0;
  }
  for (rt::Down f12(k, look, 1); f12.go; f12.next()) {
    for (rt::Up f13(h, 0, 100); f13.go; f13.next()) {
      bv = -1.0;
      bt = 0;
      for (rt::Up f14(i, 1, cn); f14.go; f14.next()) {
        t = cand[i];
        if (t > 0 && !NoRiot(h, dh[t])) {
          continue;
        }
        // no taxes from the unhappy
        h2 = uAuxF::Min(100, h + dh[t]);
        if (h2 < lvl && (t > 0 && h2 <= h)) {
          continue;
        }
        if (h2 < 0) {
          h2 = 0;
        }
        x = dsc * V_[h2];
        if (uManager::pv.KT != nullptr) {
          money = (*rt::nn(uManager::pv.KT))[k][t];
        } else {
          money = inc_[t];
        }
        if (h2 >= 31) {
          x = x + (double)money;
        }
        if (h2 >= 70) {
          x = x + (double)gr[t] * rate * (double)(look - k);
        }
        if (x > bv + 0.001) {
          bv = x;
          bt = t;
        }
      }
      W[h] = bv;
      A[k][h] = bt;
    }
    V_ = W;
  }
  h = uAuxF::Max(0, uAuxF::Min(100, h0));
  for (rt::Up f15(k, 1, look); f15.go; f15.next()) {
    path[k - 1] = A[k][h];
    h = uAuxF::Max(0, uAuxF::Min(100, h + dh[A[k][h]]));
  }
}

// 1.0.22: the growth ways: no tax until the happiness is 100, then so much that it falls to low (70, or the rule if
// higher).  1.0.32: growth+ does not wait for the 100: it taxes in the turn that would reach 100 (1.0.39: reach, not go over), and
// goes under low by what it climbs in one turn without tax: the next turn is at low again; never under 40
void Wave(uManager::TTab& inc_, uManager::TDTab& dh, i16 h0, i16 look, i16 most, i16 least, i16 low, Bool plus, rt::Open<u8> path) {
  const i16 up = dh[0];
  if (plus && up > 0) {
    low = uAuxF::Max(uAuxF::Min(low, RiotUnder), low - up);
  }
  i16 h = uAuxF::Max(0, uAuxF::Min(100, h0));
  for (i16 k = 1; k <= look; k++) {
    i16 bt = 0;
    if (h >= RiotUnder && (up <= 0 || h >= 100 || (plus && h + up >= 100))) {
      for (i16 t = 1; t <= most; t++) {
        if (NoRiot(h, dh[t]) && uAuxF::Min(100, h + dh[t]) >= low && inc_[t] >= (i32)least * t && inc_[t] > inc_[bt]) {
          bt = t;
        }
      }
      // 1.0.35, idea of Leonce (Economy Management): the last percent brings less than it gives away, because there are too
      // few clans to collect it, and the natives like one percent less better
      while (bt > 1 && 2 * (inc_[bt] - inc_[bt - 1]) < inc_[1] && uAuxF::Min(100, h + dh[bt - 1]) > uAuxF::Min(100, h + dh[bt])) {
        --bt;
      }
    }
    path[k - 1] = bt;
    h = uAuxF::Max(0, uAuxF::Min(100, h + dh[bt]));
  }
}

// 1.0.39: planets that do not pay to be grown: money instead of growth.  The others stay near 100 and get more clans.
// 0 = grow, 1 = desert or arctic with room for too few clans, 2 = low government, 3 = few natives
u8 NoGrowth(uVPAData::PRec* p, i16 id, i32 need) {
  const auto& r = uManager::pv.MF.rules;
  const i16 temp = 100 - p->climate;
  if (r.xClim && p->climate >= 0 && (temp < 15 || temp > 84) && uExtFeat::CPopulationLimit(p) < need) {
    return 1;
  }
  if (uVPAData::NatPct(id, p->Ngovt) < r.xGov) {
    return 2;
  }
  return p->natives / 10 < r.xNat ? 3 : 0;
}
// clans that collect the high tax of a growth way, or the tax that does not change the happiness
i32 ClansFor(uVPAData::PRec* p, i16 id, uManager::TDTab& dh, i16 most, i16 low, Bool plus, Bool steady) {
  if (plus && dh[0] > 0) {
    low = uAuxF::Max(uAuxF::Min(low, 40), low - dh[0]);
  }
  i16 t = 0;
  while (t < most && (steady ? dh[t + 1] >= 0 : 100 + dh[t + 1] >= low)) {
    ++t;
  }
  const uVPAData::PRec sv = *p;
  p->Nstat = 200;
  p->Cstat = 200;
  p->Ctax = 0;
  const auto money = [&](i32 clans) {
    p->colonists = clans;
    p->Ntax = 0;
    const i32 l0 = uVPAData::PlanetIncome(p, id, uAuxF::No);
    p->Ntax = t;
    return uVPAData::PlanetIncome(p, id, uAuxF::No) - l0;
  };
  i32 lo = 1, hi = 100000;
  const i32 all = money(hi);
  while (lo < hi) {
    const i32 m = (lo + hi) / 2;
    if (money(m) >= all) {
      hi = m;
    } else {
      lo = m + 1;
    }
  }
  *p = sv;
  return hi;
}

// no natives left at the end
void Tables(uVPAData::PRec* p, i16 id, Bool nat, i16 ntaxNow, i16 look, uManager::TTab& inc_, uManager::TDTab& dh, uManager::TTab& gr) {
  i16 t;
  i16 k;
  i32 n;
  i32 c_;
  i32 a;
  i32 l0;
  i32 tmp;
  uVPAData::PRec sv;
  sv = (*rt::nn(p));
  uManager::Lasting(id);
  rt::nn(p)->Nstat = 50;
  rt::nn(p)->Cstat = 50;
  for (rt::Up f16(t, 0, 100); f16.go; f16.next()) {
    if (nat) {
      rt::nn(p)->Ntax = t;
      dh[t] = uVPAData::NHappyChange(id, uAuxF::No);
    } else {
      rt::nn(p)->Ctax = t;
      dh[t] = uVPAData::CHappyChange(id, uAuxF::No);
    }
  }
  (*rt::nn(p)) = sv;
  rt::nn(p)->Nstat = 200;
  rt::nn(p)->Cstat = 200;
  // money without the limit of the happiness
  if (nat) {
    rt::nn(p)->Ntax = 0;
    rt::nn(p)->Ctax = 0;
  } else {
    rt::nn(p)->Ntax = ntaxNow;
    rt::nn(p)->Ctax = 0;
  }
  l0 = uVPAData::PlanetIncome(p, id, uAuxF::No);
  for (rt::Up f17(t, 0, 100); f17.go; f17.next()) {
    if (nat) {
      rt::nn(p)->Ntax = t;
    } else {
      rt::nn(p)->Ctax = t;
    }
    inc_[t] = (i64)uVPAData::PlanetIncome(p, id, uAuxF::No) - l0;
  }
  uManager::pv.KT = nullptr;
  uManager::pv.KGone = uAuxF::No;
  if (uVPAData::c.Race[uVPAData::v.player] == 6 && sv.Nrace > 0 && sv.Nrace != 5 && sv.natives > 0) {
    // 4.1.83: assimilation
    uManager::pv.KT = &uManager::pv.KTab;
    n = sv.natives;
    c_ = sv.colonists;
    for (rt::Up f18(t, 0, 100); f18.go; f18.next()) {
      inc_[t] = 0;
    }
    for (rt::Up f19(k, 1, look); f19.go; f19.next()) {
      rt::nn(p)->natives = n;
      rt::nn(p)->colonists = c_;
      if (nat) {
        rt::nn(p)->Ntax = 0;
      } else {
        rt::nn(p)->Ctax = 0;
      }
      l0 = uVPAData::PlanetIncome(p, id, uAuxF::No);
      for (rt::Up f20(t, 0, 100); f20.go; f20.next()) {
        if (nat) {
          rt::nn(p)->Ntax = t;
        } else {
          rt::nn(p)->Ctax = t;
        }
        uManager::pv.KTab[k][t] = (i64)uVPAData::PlanetIncome(p, id, uAuxF::No) - l0;
        inc_[t] = (i64)inc_[t] + uManager::pv.KTab[k][t];
      }
      a = uAuxF::MinL((i64)c_ * uVPAData::c.AssimilationRate / 100, n);
      n = (i64)n - a;
      c_ = (i64)c_ + a;
    }
    uManager::pv.KGone = n <= 0;
  }
  (*rt::nn(p)) = sv;
  rt::nn(p)->Nstat = 100;
  rt::nn(p)->Cstat = 100;
  if (nat) {
    rt::nn(p)->Ctax = 0;
  } else {
    rt::nn(p)->Ntax = 0;
  }
  uExtFeat::c.CGPlanId = id;
  for (rt::Up f21(t, 0, 100); f21.go; f21.next()) {
    if (nat) {
      rt::nn(p)->Ntax = t;
      gr[t] = uExtFeat::NativeGrowth(p, id);
    } else {
      rt::nn(p)->Ctax = t;
      gr[t] = uExtFeat::ColonistGrowth(p, id, tmp);
    }
    if (gr[t] < 0) {
      gr[t] = 0;
    }
  }
  uExtFeat::c.CGPlanId = 0;
  (*rt::nn(p)) = sv;
  uVPAData::v.GSOP[1] = 0;
}

struct Results_F {
  uVPAData::PRec* p;
  uManager::TPlan& q;
  uVPAData::PRec sv;
  void Put(i16 n, i16 c_, i16 f, i16 m, i16 d) {
    rt::nn(p)->Ntax = n;
    rt::nn(p)->Ctax = c_;
    rt::nn(p)->factories = f;
    rt::nn(p)->mines = m;
    rt::nn(p)->defense = d;
  }
  void run() {
    sv = (*rt::nn(p));
    q.incC = uAuxF::MaxL(uVPAData::PlanetIncome(p, q.id, uAuxF::No), 0);
    q.h0 = rt::nn(p)->Nstat;
    q.ch0 = rt::nn(p)->Cstat;
    Put(q.n0, q.c0, q.f0, q.m0, q.d0);
    q.inc0 = uAuxF::MaxL(uVPAData::PlanetIncome(p, q.id, uAuxF::No), 0);
    Put(q.n1, q.c1, q.f1, q.m1, q.d1);
    q.inc1 = uAuxF::MaxL(uVPAData::PlanetIncome(p, q.id, uAuxF::No), 0);
    q.h1 = uAuxF::Min(100, rt::nn(p)->Nstat + uVPAData::NHappyChange(q.id, uAuxF::No));
    q.ch1 = uAuxF::Min(100, rt::nn(p)->Cstat + uVPAData::CHappyChange(q.id, uAuxF::No));
    (*rt::nn(p)) = sv;
  }
};
void Results(uVPAData::PRec* p, uManager::TPlan& q) {
  Results_F f_{p, q};
  f_.run();
}

i16 WayOf(i16 id, i16 k, i16 first_, i16 sm, i16 later, i16& start) {
  i16 WayOf_r;
  start = 0;
  if (uManager::pv.MF.first[id] > 0 && uVPAData::c.today - uManager::pv.MF.first[id] < first_) {
    start = uVPAData::c.today - uManager::pv.MF.first[id] + 1;
  }
  if (uManager::pv.MF.own[k][id] > 0) {
    WayOf_r = uManager::pv.MF.own[k][id] - 1;
  } else if (start > 0) {
    WayOf_r = sm;
  } else {
    WayOf_r = later;
  }
  return WayOf_r;
}

void PlanOne(i16 id, uManager::TPlan& q) {
  uVPAData::PRec* p;
  uVPAData::PRec sv;
  uManager::TTab IN_;
  uManager::TTab IC;
  uManager::TTab GN;
  uManager::TTab GC;
  uManager::TDTab DN;
  uManager::TDTab DC;
  i16 k;
  i16 t;
  i16 lvl;
  i16 w;
  i16 cs;
  i16 hh;
  double rate;
  double add;
  Bool st;
  rt::Arr<u8,1,40> cp;
  p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[id];
  rt::fill(&q, (int)sizeof(uManager::TPlan), (int)0);
  q.id = id;
  q.kept = uManager::pv.MF.keep[id];
  q.look = uManager::pv.MF.rules.nLook;
  const auto& R = uManager::pv.MF.rules;
  const i16 nGrow = uAuxF::Max(RiotUnder, TaxRule(id, 2, R.nGrow)), nFull = uAuxF::Max(RiotUnder, TaxRule(id, 3, R.nFull)), nMax = TaxRule(id, 4, R.nMax);
  const i16 cGrow = uAuxF::Max(RiotUnder, TaxRule(id, 6, R.cGrow)), cFull = uAuxF::Max(RiotUnder, TaxRule(id, 7, R.cFull)), cMax = TaxRule(id, 8, R.cMax);
  {
    auto& w9 = (*rt::nn(p));
    q.nat = w9.Nrace > 0 && w9.Nrace != 5 && w9.natives > 0 && w9.Ntax >= 0 && w9.Nstat >= 0 && w9.Ngovt >= 0;
    q.n0 = uAuxF::Max(w9.Ntax, 0);
    q.c0 = w9.Ctax;
    q.f0 = w9.factories;
    q.m0 = w9.mines;
    q.d0 = w9.defense;
    q.nowN = q.n0;
    q.nowC = q.c0;
    q.nowF = q.f0;
    q.nowM = q.m0;
    q.nowD = q.d0;
    if (uManager::pv.MF.baseTurn == uVPAData::c.today && !uVPAData::v.SimActive) {
      if (uManager::pv.MF.baseN[id] >= 0) {
        q.n0 = uManager::pv.MF.baseN[id];
      }
      if (uManager::pv.MF.baseC[id] >= 0) {
        q.c0 = uManager::pv.MF.baseC[id];
      }
      if (uManager::pv.MF.baseF[id] >= 0) {
        q.f0 = uManager::pv.MF.baseF[id];
        q.m0 = uManager::pv.MF.baseM[id];
        q.d0 = uManager::pv.MF.baseD[id];
      }
      st = uManager::pv.MF.setTurn == uVPAData::c.today;
      q.hand = (((q.n0 != q.nowN || q.c0 != q.nowC) || q.f0 != q.nowF) || q.m0 != q.nowM) || q.d0 != q.nowD;
      if (q.hand && st && q.nowN == uManager::pv.MF.setN[id] && q.nowC == uManager::pv.MF.setC[id] && (uManager::pv.MF.setF[id] < 0 || (q.nowF == uManager::pv.MF.setF[id] && q.nowM == uManager::pv.MF.setM[id] && q.nowD == uManager::pv.MF.setD[id]))) {
        q.hand = uAuxF::No;
      }
      if (st && uManager::pv.MF.setN[id] == -2) {
        q.hand = uAuxF::Yes;
      }
      q.redo = q.nowF >= q.f0 && q.nowM >= q.m0 && q.nowD >= q.d0;
    }
  }
  q.stay = q.kept || (q.hand && !uManager::pv.Take[id]);
  if (q.stay || (q.hand && uManager::pv.ByK)) {
    q.redo = uAuxF::No;
  }
  q.n1 = q.nowN;
  q.c1 = q.nowC;
  if (!q.stay && !OnlyWants() && R.nTax && p->Nrace == 5 && p->Ntax > 0) {
    q.n1 = 0;                                              // 1.0.45: Amorphous never pay, a tax only makes them angry
  }
  uManager::PlanBuild(p, id, q);
  q.nown = uManager::pv.MF.own[1][id] > 0;
  q.cown = uManager::pv.MF.own[5][id] > 0;
  q.cway = -1;
  q.way = uManager::WayOf(id, 1, uManager::pv.MF.rules.nStart, uManager::pv.MF.rules.nSM, uManager::pv.MF.rules.nMeth, q.startOf);
  // the tax set with K, or -1
  i16 fixN = q.stay || !q.nat ? -1 : Want(id, wNat) >= 0 ? Want(id, wNat) : Want(id, wNat) == WStay || OnlyWants() ? q.nowN : -1;
  i16 fixC = q.stay ? -1 : Want(id, wCol) >= 0 ? Want(id, wCol) : Want(id, wCol) == WStay || OnlyWants() ? q.nowC : -1;
  if (fixN > 0 && p->Nstat < RiotUnder && (Want(id, wNat) >= 0 || !OnlyWants())) {      // 1.0.45: also a tax set for good waits
    fixN = 0;
  }
  if (fixC > 0 && p->Cstat < RiotUnder && (Want(id, wCol) >= 0 || !OnlyWants())) {
    fixC = 0;
  }
  if (q.nat || !q.kept) {
    sv = (*rt::nn(p));
    rt::nn(p)->factories = q.f1;
    rt::nn(p)->mines = q.m1;
    rt::nn(p)->defense = q.d1;
    if (q.nat) {
      uManager::Tables(p, id, uAuxF::Yes, 0, q.look, IN_, DN, GN);
      q.eq = 0;
      for (rt::Up f22(t, 0, nMax); f22.go; f22.next()) {
        if (DN[t] >= 0 && IN_[t] > IN_[q.eq]) {
          q.eq = t;
        }
      }
      q.capped = uManager::pv.KT == nullptr && IN_[uAuxF::Min(100, q.eq + 1)] == IN_[q.eq] && IN_[q.eq] > 0;
      if ((GN[0] <= 0 && !(q.nown && q.way >= uManager::MGrow)) || uManager::pv.KT != nullptr) {
        q.full = q.way >= uManager::MGrow;                   // no growth (left): the most money
        if (q.full) {
          q.way = uManager::MMax;
          if (uManager::pv.KT == nullptr) {
            const i32 need = ClansFor(p, id, DN, nMax, 0, uAuxF::No, uAuxF::Yes);
            const i32 most = uAuxF::MinL(need, uExtFeat::CPopulationLimit(p));
            q.send = most - p->colonists > need / 10 ? most - p->colonists : 0;
          }
        }
        lvl = GN[0] <= 0 ? nFull : nGrow;
      } else if (q.way >= uManager::MGrow) {
        lvl = uAuxF::Max(70, nGrow);
        const i32 need = ClansFor(p, id, DN, nMax, lvl, q.way == uManager::MGrowP, uAuxF::No);
        const i32 most = uAuxF::MinL(need, uExtFeat::CPopulationLimit(p));
        q.send = most - p->colonists > need / 10 ? most - p->colonists : 0;
        if (q.nown) {
          ;                                                // 1.0.39: set for this planet: it stays so
        } else if ((q.lim = NoGrowth(p, id, need)) > 0) {
          q.way = uManager::MMax;
        } else if (DN[0] > 0 && rt::nn(p)->Nstat + DN[0] < 70) {
          q.way = uManager::MMax;                          // 1.0.32: too unhappy to grow anyway: the most money
        }
      } else {
        lvl = nGrow;
      }
      if (q.capped || uManager::pv.KT != nullptr) {
        rate = 0.0;
      } else {
        rate = rt::fdiv((double)IN_[q.eq], (double)rt::nn(p)->natives);
      }
      if (uManager::pv.MF.rules.nTax && !q.kept) {
        if (q.way >= uManager::MGrow) {
          uManager::Wave(IN_, DN, rt::nn(p)->Nstat, q.look, nMax, uManager::pv.MF.rules.nMin, lvl, q.way == uManager::MGrowP, rt::open(q.path));
        } else {
          uManager::Best(IN_, DN, GN, rate, q.lim ? 0.95 : uManager::pc.Disc[q.way], rt::nn(p)->Nstat, q.look, nMax, uManager::pv.MF.rules.nMin, lvl, rt::open(q.path));
        }
        if (!q.stay) {
          q.n1 = q.path[1];
        }
      } else if (!q.stay) {
        q.n1 = 0;
      } else {
        for (rt::Up f23(k, 1, q.look); f23.go; f23.next()) {
          q.path[k] = q.nowN;
        }
      }
      if (fixN >= 0) {
        q.n1 = fixN;
        for (k = 1; k <= q.look; ++k) {
          q.path[k] = fixN;
        }
      }
      if (uManager::pv.KT != nullptr) {
        for (rt::Up f24(k, 1, q.look); f24.go; f24.next()) {
          q.mc[k] = uAuxF::MinL((*rt::nn(uManager::pv.KT))[k][q.path[k]], 30000);
        }
        q.eqMC = IN_[q.eq];
      } else {
        // with the money of the clans that grow meanwhile
        hh = rt::nn(p)->Nstat;
        add = 0.0;
        q.eqMC = 0;
        for (rt::Up f25(k, 1, q.look); f25.go; f25.next()) {
          t = q.path[k];
          if (t > 0) {
            q.mc[k] = IN_[t] + rt::round_(add);
          } else {
            q.mc[k] = 0;
          }
          hh = uAuxF::Min(100, hh + DN[t]);
          if (hh >= 70) {
            add = add + (double)GN[t] * rate;
          }
        }
        hh = rt::nn(p)->Nstat;
        add = 0.0;
        for (rt::Up f26(k, 1, q.look); f26.go; f26.next()) {
          q.eqMC = (i64)q.eqMC + IN_[q.eq] + rt::round_(add);
          if (hh + DN[q.eq] >= 70) {
            add = add + (double)GN[q.eq] * rate;
          }
        }
      }
    }
    if (!q.kept) {
      if (uManager::pv.MF.rules.cTax && rt::nn(p)->colonists >= uManager::pv.MF.rules.cFrom) {
        uManager::Tables(p, id, uAuxF::No, q.n1, q.look, IC, DC, GC);
        w = uManager::WayOf(id, 5, uManager::pv.MF.rules.cStart, uManager::pv.MF.rules.cSM, uManager::pv.MF.rules.cMeth, cs);
        if (GC[0] <= 0 && !(q.cown && w >= uManager::MGrow)) {
          w = w >= uManager::MGrow ? uManager::MMax : w;
          lvl = cFull;
        } else if (w >= uManager::MGrow) {
          lvl = uAuxF::Max(70, cGrow);
          if (!q.cown && DC[0] > 0 && rt::nn(p)->Cstat + DC[0] < 70) {
            w = uManager::MMax;
          }
        } else {
          lvl = cGrow;
        }
        q.cway = w;
        t = 0;
        for (rt::Up f27(k, 0, cMax); f27.go; f27.next()) {
          if (DC[k] >= 0 && IC[k] > IC[t]) {
            t = k;
          }
        }
        rate = rt::fdiv((double)IC[t], (double)rt::nn(p)->colonists);
        if (uManager::pv.KT != nullptr) {
          rate = rt::fdiv(rate, (double)q.look);
        }
        if (q.nat && q.capped) {
          rate = rate + 1.0;
        }
        // a clan more collects one megacredit more
        if (w >= uManager::MGrow) {
          uManager::Wave(IC, DC, rt::nn(p)->Cstat, q.look, cMax, uManager::pv.MF.rules.nMin, lvl, w == uManager::MGrowP, rt::open(cp));
        } else {
          uManager::Best(IC, DC, GC, rate, uManager::pc.Disc[w], rt::nn(p)->Cstat, q.look, cMax, uManager::pv.MF.rules.nMin, lvl, rt::open(cp));
        }
        if (!q.stay) {
          q.c1 = cp[1];
        }
        k = 2;
        while (k <= q.look && cp[k] == cp[1]) {
          ++k;
        }
        q.cp1 = cp[1];
        if (k <= q.look) {
          q.cnK = k - 1;
          q.cnT = cp[k];
        }
      } else if (!q.stay) {
        q.c1 = 0;
      }
      if (fixC >= 0) {
        q.c1 = fixC;
        q.cp1 = fixC;
        q.cnK = 0;
      }
    }
    (*rt::nn(p)) = sv;
    uVPAData::v.GSOP[1] = 0;
  }
  uManager::Results(p, q);
}

Bool Changed_(uManager::TPlan& q) {
  Bool Changed__r;
  {
    Changed__r = (((((q.n0 != q.n1 || q.c0 != q.c1) || q.f0 != q.f1) || q.m0 != q.m1) || q.d0 != q.d1) || q.bd0 != q.bd1) || q.bf0 != q.bf1;
  }
  return Changed__r;
}

Bool Open_(uManager::TPlan& q) {
  Bool Open__r;
  {
    Open__r = (((((((q.nowN != q.n1 || q.nowC != q.c1) || q.nowF != q.f1) || q.nowM != q.m1) || q.nowD != q.d1) || q.bd0 != q.bd1) || q.bf0 != q.bf1) || q.sup != rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[q.id])->supplies) || q.fund != rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[q.id])->funds;
  }
  return Open__r;
}

i16 Rank(uManager::TPlan& q) {
  i16 Rank_r;
  if (q.kept) {
    Rank_r = 3;
  } else if (uManager::Open_(q)) {
    Rank_r = 1;
  } else if (uManager::Changed_(q)) {
    Rank_r = 2;
  } else {
    Rank_r = 4;
  }
  return Rank_r;
}

void CountSums() {
  i16 i;
  uManager::pv.Sum0 = 0;
  uManager::pv.Sum1 = 0;
  for (rt::Up f28(i, 1, uManager::pv.PN); f28.go; f28.next()) {
    {
      auto& w10 = (*rt::nn(uManager::pv.PLA))[i];
      uManager::pv.Sum0 = (i64)uManager::pv.Sum0 + w10.inc0;
      if (w10.sel) {
        uManager::pv.Sum1 = (i64)uManager::pv.Sum1 + w10.inc1;
      } else {
        uManager::pv.Sum1 = (i64)uManager::pv.Sum1 + w10.incC;
      }
    }
  }
}

// 1.0.40: Enter shows the planet on the map; what is changed there must not be written over with the old plan
static std::vector<uVPAData::PRec> LeftP;
static std::vector<std::pair<i16, i16>> LeftB;
static std::pair<i16, i16> BaseOf(i16 id) {
  const uVPAData::BRec* b = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[id];
  return b == nullptr ? std::pair<i16, i16>{-1, -1} : std::pair<i16, i16>{(i16)b->defense, (i16)b->fighters};
}
void Leave() {
  LeftP.clear();
  LeftB.clear();
  for (i16 i = 1; i <= uManager::pv.PN; ++i) {
    const i16 id = (*rt::nn(uManager::pv.PLA))[i].id;
    LeftP.push_back(*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[id]));
    LeftB.push_back(BaseOf(id));
  }
}
Bool BackAgain() {
  if ((i32)LeftP.size() != uManager::pv.PN) {
    return uAuxF::No;
  }
  for (i16 i = 1; i <= uManager::pv.PN; ++i) {
    auto& q = (*rt::nn(uManager::pv.PLA))[i];
    if (!uManager::OwnPlanet(q.id)) {
      return uAuxF::No;
    }
    if (memcmp(&LeftP[i - 1], rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[q.id], sizeof(uVPAData::PRec)) != 0 || LeftB[i - 1] != BaseOf(q.id)) {
      uManager::pv.Take[q.id] = uAuxF::No;
      const i16 id = q.id;
      uManager::PlanOne(id, q);
      q.sel = uManager::Open_(q) && !q.stay;
    }
  }
  uManager::CountSums();
  return uAuxF::Yes;
}

void MakePlans() {
  i16 i;
  i16 j;
  uManager::TPlan x;
  i32 a;
  i32 b;
  if (uManager::pv.PLA == nullptr) {
    rt::new_(uManager::pv.PLA);
  }
  uManager::pv.PN = 0;
  for (rt::Up f29(i, 1, uVPAData::NUM_PLANETS); f29.go; f29.next()) {
    if (uManager::OwnPlanet(i)) {
      ++uManager::pv.PN;
      uManager::PlanOne(i, (*rt::nn(uManager::pv.PLA))[uManager::pv.PN]);
      {
        auto& w11 = (*rt::nn(uManager::pv.PLA))[uManager::pv.PN];
        w11.sel = uManager::Open_((*rt::nn(uManager::pv.PLA))[uManager::pv.PN]) && !w11.stay;
      }
    }
  }
  for (rt::Up f30(i, 2, uManager::pv.PN); f30.go; f30.next()) {
    // changes first, the most money on top
    x = (*rt::nn(uManager::pv.PLA))[i];
    a = (i64)(i32)uManager::Rank(x) * 1000000 - ((i64)x.inc1 - x.inc0);
    j = i - 1;
    while (j >= 1) {
      b = (i64)(i32)uManager::Rank((*rt::nn(uManager::pv.PLA))[j]) * 1000000 - ((i64)(*rt::nn(uManager::pv.PLA))[j].inc1 - (*rt::nn(uManager::pv.PLA))[j].inc0);
      if (b <= a) {
        break;
      }
      (*rt::nn(uManager::pv.PLA))[j + 1] = (*rt::nn(uManager::pv.PLA))[j];
      --j;
    }
    (*rt::nn(uManager::pv.PLA))[j + 1] = x;
  }
  uManager::CountSums();
}

// --------------------------------------------------------------- friendly codes
Bool Protected_(const uVPAData::fcstr& c_) {
  rt::PStr<255> l;
  rt::PStr<8> w;
  i16 i;
  rt::PStr<3> u;
  Bool hit;
  Bool Protected__r;
  Protected__r = uAuxF::Yes;
  if (uPHDiplo::FCIsSpecial(rt::PStr<255>(rt::sv(c_)))) {
    return Protected__r;
  }
  if (uVPAData::v.Addon.NU) {
    rt::sassign(u, rt::sv(c_));
    for (rt::Up f31(i, 1, 3); f31.go; f31.next()) {
      u[i] = rt::upcase(u[i]);
    }
    if (uPHDiplo::FCIsSpecial(rt::PStr<255>(rt::sv(u)))) {
      return Protected__r;
    }
    for (rt::Up f32(i, 1, 3); f32.go; f32.next()) {
      if (rt::in(u[i], {{'A','Z'}})) {
        u[i] = (Char)(u[i] + 32);
      }
    }
    if (uPHDiplo::FCIsSpecial(rt::PStr<255>(rt::sv(u)))) {
      return Protected__r;
    }
  }
  rt::sassign(l, rt::cat(rt::sv(uManager::pv.MF.rules.fList), rt::lit(" ")));
  while (rt::pos(rt::lit(" "), rt::sv(l)) > 0) {
    rt::sassign(w, rt::sv(rt::copy(rt::sv(l), 1, rt::pos(rt::lit(" "), rt::sv(l)) - 1)));
    rt::del(l, 1, rt::pos(rt::lit(" "), rt::sv(l)));
    if (w.len != 3) {
      continue;
    }
    hit = uAuxF::Yes;
    for (rt::Up f33(i, 1, 3); f33.go; f33.next()) {
      if (!((w[i] == '?' || (w[i] == '#' && rt::in(c_[i], {{'0','9'}}))) || rt::upcase(w[i]) == rt::upcase(c_[i]))) {
        hit = uAuxF::No;
      }
    }
    if (hit) {
      return Protected__r;
    }
  }
  Protected__r = uAuxF::No;
  return Protected__r;
}

// 1.0.33: codes for all planets, or only for those just taken?
static Bool CodesAll() {
  return uManager::pv.Rnd || (uManager::pv.MF.rules.fNew && (uManager::pv.MF.codeTurn != uVPAData::c.today || uVPAData::v.SimActive));
}

// 1.0.33: the code a planet just taken came with: "###" of the list is meant for own numbers, not for that one
static Bool CodeStays(i16 id) {
  const uVPAData::fcstr& fc = uVPAData::v.TTurn->data->planet[id]->fcode;
  if (uVPAData::OldCode(id) && rt::in(fc[1], {{'0','9'}}) && rt::in(fc[2], {{'0','9'}}) && rt::in(fc[3], {{'0','9'}})) {
    return false;
  }
  return uManager::Protected_(fc);
}

i16 CodesOpen() {
  i16 i;
  i16 n;
  i16 CodesOpen_r;
  n = 0;
  const Bool all = CodesAll() || !uManager::CodesDue();
  for (rt::Up f34(i, 1, uManager::pv.PN); f34.go; f34.next()) {
    if (!(*rt::nn(uManager::pv.PLA))[i].kept && (all || uVPAData::OldCode((*rt::nn(uManager::pv.PLA))[i].id))) {
      if (!CodeStays((*rt::nn(uManager::pv.PLA))[i].id)) {
        ++n;
      }
    }
  }
  CodesOpen_r = n;
  return CodesOpen_r;
}

Bool CodesDue() {
  Bool CodesDue_r;
  for (i16 i = 1; i <= uManager::pv.PN && !uManager::pv.Rnd; ++i) {      // 1.0.33: the first code of a planet just taken, in any case
    const auto& q = (*rt::nn(uManager::pv.PLA))[i];
    if (!q.kept && uVPAData::OldCode(q.id) && !CodeStays(q.id)) {
      return true;
    }
  }
  CodesDue_r = CodesAll();
  return CodesDue_r;
}

void NewCodes() {
  i16 i;
  i16 n;
  uVPAData::PRec* p;
  const Bool all = CodesAll();
  for (rt::Up f35(i, 1, uManager::pv.PN); f35.go; f35.next()) {
    if (!(*rt::nn(uManager::pv.PLA))[i].kept && (all || uVPAData::OldCode((*rt::nn(uManager::pv.PLA))[i].id))) {
      p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[(*rt::nn(uManager::pv.PLA))[i].id];
      if (!CodeStays((*rt::nn(uManager::pv.PLA))[i].id)) {
        n = 0;
        do {
          uVPAData::RandomFCode(rt::nn(p)->fcode);
          ++n;
        } while (!(!uManager::Protected_(rt::nn(p)->fcode) || n > 50));
        uVPAData::ChangeData(uVPAData::Pl, (*rt::nn(uManager::pv.PLA))[i].id);
      }
    }
  }
  if (all && !uVPAData::v.SimActive) {
    uManager::pv.MF.codeTurn = uVPAData::c.today;
  }
  uManager::pv.Rnd = uAuxF::No;
}

void ApplyStart() {
  i16 i;
  if (uManager::pv.MF.setTurn != uVPAData::c.today && !uVPAData::v.SimActive) {
    uManager::pv.MF.setTurn = uVPAData::c.today;
    for (rt::Up f36(i, 1, uVPAData::NUM_PLANETS); f36.go; f36.next()) {
      uManager::pv.MF.setN[i] = -1;
      uManager::pv.MF.setC[i] = -1;
      uManager::pv.MF.setF[i] = -1;
      uManager::pv.MF.setM[i] = -1;
      uManager::pv.MF.setD[i] = -1;
    }
  }
}

void ApplyPlan(uManager::TPlan& w12) {
  uVPAData::PRec* p;
  {
    {
      if (w12.sel) {
        p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[w12.id];
        if (w12.nat || w12.n1 != w12.nowN) {
          rt::nn(p)->Ntax = w12.n1;
        }
        rt::nn(p)->Ctax = w12.c1;
        rt::nn(p)->factories = w12.f1;
        rt::nn(p)->mines = w12.m1;
        rt::nn(p)->defense = w12.d1;
        rt::nn(p)->supplies = w12.sup;
        rt::nn(p)->funds = w12.fund;
        if (w12.bd1 != w12.bd0 || w12.bf1 != w12.bf0) {
          rt::nn(p)->T = w12.pT;
          rt::nn(p)->D = w12.pD;
          rt::nn(p)->M = w12.pM;
          {
            auto& w13 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[w12.id]));
            w13.defense = w12.bd1;
            w13.fighters = w12.bf1;
          }
          uVPAData::ChangeData(uVPAData::Ba, w12.id);
        }
        uVPAData::ChangeData(uVPAData::Pl, w12.id);
      }
      if ((w12.sel || !w12.stay) && !uVPAData::v.SimActive) {
        uManager::pv.MF.setN[w12.id] = w12.n1;
        uManager::pv.MF.setC[w12.id] = w12.c1;
        uManager::pv.MF.setF[w12.id] = w12.f1;
        uManager::pv.MF.setM[w12.id] = w12.m1;
        uManager::pv.MF.setD[w12.id] = w12.d1;
        if (!w12.nat && !w12.sel) {
          uManager::pv.MF.setN[w12.id] = w12.nowN;
        }
        if (w12.own || !(w12.sel || !uManager::Open_(w12))) {
          uManager::pv.MF.setN[w12.id] = -2;
        }
      }
    }
  }
}

void Apply() {
  ApplyStart();
  for (i16 i = 1; i <= uManager::pv.PN; ++i) {
    ApplyPlan((*rt::nn(uManager::pv.PLA))[i]);
  }
  if (uManager::CodesDue()) {
    uManager::NewCodes();
  }
  uVPAData::v.GSOP[1] = 0;
  rt::fill(&uManager::pv.Take, 2047, (int)0);
  uManager::SaveF();
}

// 4.1.83: the automatic mode: once in a turn, when VPA is started.  In a game where the
// manager was never used it begins with the next new turn, a turn already played stays.
void MgrAuto() {
  uVPAData::CloneKeep keep;
  i16 i;
  i16 a;
  i16 b;
  Bool due;
  Bool run_;
  rt::PStr<255> s;
  if (((!uVPAData::c.RWMode || uVPAData::v.SimActive) || uVPAData::v.TTurn == nullptr) || uVPAData::c.Race[uVPAData::v.player] == 12) {
    return;
  }
  if (rt::nn(uVPAData::v.TTurn)->data == nullptr || uVPAData::v.turn != uVPAData::c.today) {
    return;
  }
  uManager::LoadF();
  due = uManager::pv.MF.autoTurn != uVPAData::c.today;
  run_ = uManager::pv.MF.rules.auto_ && (uManager::c.MgrFresh || uManager::pv.MF.autoTurn > 0);
  if (!due && run_ && uManager::pv.MF.autoN > 0 && uManager::pv.MF.setTurn == uVPAData::c.today) {
    // left without saving: again
    a = 0;
    b = 0;
    for (rt::Up f38(i, 1, uVPAData::NUM_PLANETS); f38.go; f38.next()) {
      if (uManager::OwnPlanet(i) && uManager::pv.MF.baseN[i] >= 0 && uManager::pv.MF.setN[i] >= 0) {
        if ((((uManager::pv.MF.setN[i] != uManager::pv.MF.baseN[i] || uManager::pv.MF.setC[i] != uManager::pv.MF.baseC[i]) || uManager::pv.MF.setF[i] != uManager::pv.MF.baseF[i]) || uManager::pv.MF.setM[i] != uManager::pv.MF.baseM[i]) || uManager::pv.MF.setD[i] != uManager::pv.MF.baseD[i]) {
          ++a;
          {
            auto& w14 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[i]));
            if (uAuxF::Max(w14.Ntax, 0) == uManager::pv.MF.baseN[i] && w14.Ctax == uManager::pv.MF.baseC[i] && w14.factories == uManager::pv.MF.baseF[i] && w14.mines == uManager::pv.MF.baseM[i] && w14.defense == uManager::pv.MF.baseD[i]) {
              ++b;
            }
          }
        }
      }
    }
    if (a > 0 && a == b) {
      due = uAuxF::Yes;
      uManager::pv.MF.codeTurn = 0;
      uManager::pv.MF.setTurn = 0;
    }
  }
  if (!due) {
    return;
  }
  if (!uManager::pv.Have) {
    uManager::Import();
  }
  if (uManager::pv.MF.autoTurn == 0) {
    uManager::FindFirst();
  }
  uManager::pv.MF.autoN = 0;
  if (run_) {
    rt::fill(&uManager::pv.Take, 2047, (int)0);
    uManager::MakePlans();
    for (rt::Up f39(i, 1, uManager::pv.PN); f39.go; f39.next()) {
      if ((*rt::nn(uManager::pv.PLA))[i].sel) {
        ++uManager::pv.MF.autoN;
      }
    }
    uManager::Apply();
    rt::freemem((void*)uManager::pv.PLA);
    uManager::pv.PLA = nullptr;
    uManager::pv.PN = 0;
  }
  uManager::pv.MF.autoTurn = uVPAData::c.today;
  uManager::SaveF();
  uManager::pv.Imported = -1;
  if (uManager::pv.MF.autoN > 0) {
    uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
    uptcgraph::SetColor(uptcgraph::Yellow);
    rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(uManager::pv.MF.autoN)), rt::lit(" planets: Alt-R")));
    uptcgraph::OutTextXY(uScreen::MX0 + (uScreen::SRX + 1 - uScreen::MX0 - s.len * 8) / 2, 358, s);
  }
}

void T(i16 x, i16 y, u8 c_, const rt::PStr<255>& s) {
  uptcgraph::SetColor(c_);
  uptcgraph::OutTextXY(x, y, s);
}

void TR(i16 x, i16 y, u8 c_, const rt::PStr<255>& s) {
  uManager::T(x - s.len * 8, y, c_, s);
}

void Blue_(i16 y1, i16 y2) {
  uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Blue);
  uptcgraph::Bar(8, y1, 631, y2);
}

void Head(i16 page) {
  i16 i;
  i16 x;
  rt::PStr<255> s;
  uScreen::Clear(0, 0, uScreen::SRX, 479);
  x = 12;
  for (rt::Up f40(i, 1, uManager::NPages); f40.go; f40.next()) {
    if (i == page) {
      uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::White);
      uptcgraph::Bar(x - 4, 8, x + uManager::pc.PName[i].len * 8 + 3, 23);
      uManager::T(x, 12, uptcgraph::Black, rt::PStr<255>(rt::sv(uManager::pc.PName[i])));
    } else {                                               // 1.0.40: P N C B o, the letter is bright as everywhere
      const i16 at = i == 5 ? 2 : 1;
      uManager::T(x, 12, uptcgraph::LightGray, rt::PStr<255>(rt::sv(uManager::pc.PName[i])));
      uScreen::Clear(x + (at - 1) * 8, 12, x + at * 8 - 1, 19);
      uManager::T(x + (at - 1) * 8, 12, uptcgraph::White, rt::copy(rt::sv(uManager::pc.PName[i]), at, 1));
    }
    x = x + (uManager::pc.PName[i].len + 3) * 8;
  }
  rt::sassign(s, rt::cat(rt::lit("turn "), rt::sv(uStrF::NStr0(uVPAData::v.turn))));
  if (uVPAData::v.SimActive) {
    rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" SIM")));
  }
  if (s.len + 12 <= 16) {
    rt::sassign(s, rt::cat(rt::sv(uVPAData::v.RaceName[uVPAData::v.player]), rt::lit("  "), rt::sv(s)));
  }
  uManager::TR(628, 12, uptcgraph::Yellow, s);
  uptcgraph::SetColor(uptcgraph::LightGray);
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
  uptcgraph::Line(8, 32, 631, 32);
  uptcgraph::Line(8, 56, 631, 56);
}

void Box(i16 y1, i16 y2) {
  uptcgraph::SetColor(uptcgraph::LightGray);
  uptcgraph::Rectangle(8, y1, 631, y2);
}

void Keys(i16 x, i16 y, const rt::PStr<255>& k, const rt::PStr<255>& s) {
  uManager::T(x, y, uptcgraph::White, k);
  uManager::T(x + (k.len + 1) * 8, y, uptcgraph::LightGray, s);
}

rt::PStr<255> Arr(i32 a, i32 b) {
  rt::PStr<255> Arr_r;
  rt::sassign(Arr_r, rt::cat(rt::sv(uStrF::NStr0(a)), rt::lit(" \032 "), rt::sv(uStrF::NStr0(b))));
  return Arr_r;
}

rt::PStr<255> WayName(i16 w, i16 start, i16 of_, Bool own) {
  rt::PStr<255> a;
  rt::PStr<255> WayName_r;
  rt::sassign(a, rt::sv(uManager::pc.Way_[w]));
  if (own) {
    rt::sassign(a, rt::cat(rt::sv(a), rt::lit(", set for this planet")));
  } else if (start > 0) {
    rt::sassign(a, rt::cat(rt::sv(a), rt::lit(", turn "), rt::sv(uStrF::NStr0(start)), rt::lit(" of "), rt::sv(uStrF::NStr0(of_))));
  }
  rt::sassign(WayName_r, rt::sv(a));
  return WayName_r;
}

void DrawPlanets(i16 top, i16 cur, i16 col, rt::PStr<255> note) {
  i16 i;
  i16 y;
  i16 k;
  i16 n;
  i16 nk;
  i16 mx;
  i16 h;
  i16 x;
  i16 e;
  u8 c_;
  u8 cc;
  rt::PStr<255> s;
  rt::PStr<255> s2;
  uVPAData::PRec* p;
  i32 tot;
  uManager::Head(1);
  n = 0;
  nk = 0;
  for (rt::Up f41(i, 1, uManager::pv.PN); f41.go; f41.next()) {
    {
      auto& w15 = (*rt::nn(uManager::pv.PLA))[i];
      if (w15.sel) {
        ++n;
      }
      if (w15.kept || w15.hand) {
        ++nk;
      }
    }
  }
  uManager::T(12, 41, uptcgraph::LightGray, rt::PStr<255>(rt::lit("Income")));
  uManager::T(68, 41, uptcgraph::White, rt::cat(rt::sv(uStrF::NStr0(uManager::pv.Sum0)), rt::lit(" \032 ")));
  uManager::T(68 + (rt::length(uStrF::NStr0(uManager::pv.Sum0)) + 3) * 8, 41, uptcgraph::LightGreen, rt::cat(rt::sv(uStrF::NStr0(uManager::pv.Sum1)), rt::lit(" MC")));
  if (uManager::pv.Sum1 >= uManager::pv.Sum0) {
    rt::sassign(s, rt::cat(rt::lit("+"), rt::sv(uStrF::NStr0((i64)uManager::pv.Sum1 - uManager::pv.Sum0))));
  } else {
    rt::sassign(s, rt::sv(uStrF::NStr0((i64)uManager::pv.Sum1 - uManager::pv.Sum0)));
  }
  uManager::T(248, 41, uAuxF::IIF(uManager::pv.Sum1 >= uManager::pv.Sum0, uptcgraph::LightGreen, uptcgraph::LightRed), rt::cat(rt::sv(s), rt::lit(" MC next turn")));
  uManager::TR(544, 41, uptcgraph::LightGray, rt::cat(rt::sv(uStrF::NStr0(n)), rt::lit(" open, "), rt::sv(uStrF::NStr0(nk)), rt::lit(" by hand")));
  if (uManager::pv.MF.rules.auto_) {
    uManager::TR(628, 41, uptcgraph::LightGreen, rt::PStr<255>(rt::lit("AUTOMATIC")));
  } else {
    uManager::TR(628, 41, uptcgraph::Yellow, rt::PStr<255>(rt::lit("MANUAL")));
  }
  uManager::T(32, 70, uptcgraph::LightGray, rt::PStr<255>(rt::lit("ID Planet")));
  uManager::T(196, 70, uptcgraph::LightGray, rt::PStr<255>(rt::lit("Natives")));
  uManager::T(284, 70, uptcgraph::LightGray, rt::PStr<255>(rt::lit("Happy")));
  uManager::T(346, 70, uAuxF::IIF(col == 1, uptcgraph::White, uptcgraph::LightGray), rt::PStr<255>(rt::lit("Tax N")));
  uManager::T(398, 70, uAuxF::IIF(col == 2, uptcgraph::White, uptcgraph::LightGray), rt::PStr<255>(rt::lit("Tax C")));
  uManager::T(450, 70, uptcgraph::White, col == 1 ? rt::PStr<255>(rt::lit("Way N")) : rt::PStr<255>(rt::lit("Way C")));
  uManager::T(512, 70, uptcgraph::LightGray, rt::PStr<255>(rt::lit("MC")));
  uManager::T(592, 70, uptcgraph::LightGray, rt::PStr<255>(rt::lit("Build")));
  for (rt::Up f42(i, top, uAuxF::Min(uManager::pv.PN, top + uManager::NRow - 1)); f42.go; f42.next()) {
    {
      auto& w16 = (*rt::nn(uManager::pv.PLA))[i];
      y = uManager::RowY + (i - top) * uManager::RowH;
      p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[w16.id];
      if (i == cur) {
        uManager::Blue_(y - 5, y + 12);
      }
      c_ = uptcgraph::LightGray;
      if (w16.kept || w16.hand) {
        c_ = uptcgraph::Yellow;
      } else if (i == cur) {
        c_ = uptcgraph::White;
      }
      if (w16.kept) {
        uManager::T(12, y, uptcgraph::Yellow, rt::PStr<255>(rt::lit("K")));
      } else if (w16.sel) {
        uManager::T(12, y, uptcgraph::LightGreen, rt::PStr<255>(rt::lit("\373")));
      } else if (w16.hand) {
        uManager::T(12, y, uptcgraph::Yellow, rt::PStr<255>(rt::lit("h")));
      } else if (uManager::Open_((*rt::nn(uManager::pv.PLA))[i])) {
        uManager::T(12, y, uptcgraph::LightGray, rt::PStr<255>(rt::lit("-")));
      } else if (uManager::Changed_((*rt::nn(uManager::pv.PLA))[i])) {
        uManager::T(12, y, uptcgraph::DarkGray, rt::PStr<255>(rt::lit("\373")));
      }
      rt::sassign(s, rt::sv(uStrF::NStr0(w16.id)));
      while (s.len < 4) {
        rt::sassign(s, rt::cat(rt::lit(" "), rt::sv(s)));
      }
      uManager::T(20, y, c_, s);
      rt::sassign(s, rt::sv(uVPAData::PlName(w16.id, uAuxF::No)));
      uManager::T(60, y, c_, rt::copy(rt::sv(s), 1, 15));
      if (HasTaxRule(w16.id)) {
        uManager::T(184, y, uptcgraph::Yellow, rt::PStr<255>(rt::lit("*")));      // 1.0.22: own tax rules
      }
      if (w16.nat || rt::nn(p)->Nrace == 5) {
        rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(rt::nn(p)->natives / 10)), rt::lit("K "), rt::sv(rt::copy(rt::sv(uVPAData::c.NatRace[rt::nn(p)->Nrace]), 1, 4))));
        uManager::TR(276, y, c_, s);
        if (w16.h0 != w16.h1) {
          uManager::T(284, y, uAuxF::IIF(w16.h1 < 40, uptcgraph::LightRed, c_), rt::cat(rt::sv(uStrF::NStr0(w16.h0)), rt::lit("\032"), rt::sv(uStrF::NStr0(w16.h1))));
        } else {
          uManager::T(284, y, c_, rt::PStr<255>(rt::sv(uStrF::NStr0(w16.h0))));
        }
      } else if (w16.ch0 != w16.ch1) {
        uManager::T(284, y, uAuxF::IIF(w16.ch1 < 40, uptcgraph::LightRed, c_), rt::cat(rt::sv(uStrF::NStr0(w16.ch0)), rt::lit("\032"), rt::sv(uStrF::NStr0(w16.ch1))));
      } else {
        uManager::T(284, y, c_, rt::PStr<255>(rt::sv(uStrF::NStr0(w16.ch0))));
      }
      cc = c_;
      if (w16.n0 != w16.n1) {
        cc = uptcgraph::LightGreen;
      }
      if (w16.nat) {
        if (w16.n0 != w16.n1) {
          uManager::T(346, y, cc, rt::cat(rt::sv(uStrF::NStr0(w16.n0)), rt::lit("\032"), rt::sv(uStrF::NStr0(w16.n1))));
        } else {
          uManager::T(346, y, cc, rt::PStr<255>(rt::sv(uStrF::NStr0(w16.n0))));
        }
      }
      cc = c_;
      if (w16.c0 != w16.c1) {
        cc = uptcgraph::LightGreen;
      }
      if (col == 1 ? (Bool)w16.nat : w16.cway >= 0) {       // 1.0.39: the way to tax, yellow = set for this planet
        const Bool own = col == 1 ? w16.nown : w16.cown;
        uManager::T(450, y, own ? uptcgraph::Yellow : i == cur ? uptcgraph::White : uptcgraph::LightGray, rt::PStr<255>(rt::sv(WayShort[col == 1 ? w16.way : w16.cway])));
      }
      if (w16.c0 != w16.c1) {
        uManager::T(398, y, cc, rt::cat(rt::sv(uStrF::NStr0(w16.c0)), rt::lit("\032"), rt::sv(uStrF::NStr0(w16.c1))));
      } else {
        uManager::T(398, y, cc, rt::PStr<255>(rt::sv(uStrF::NStr0(w16.c0))));
      }
      if (w16.inc0 != w16.inc1) {
        uManager::T(512, y, uAuxF::IIF(w16.inc1 > w16.inc0, uptcgraph::LightGreen, uptcgraph::LightRed), rt::cat(rt::sv(uStrF::NStr0(w16.inc0)), rt::lit("\032"), rt::sv(uStrF::NStr0(w16.inc1))));
      } else {
        uManager::T(512, y, c_, rt::PStr<255>(rt::sv(uStrF::NStr0(w16.inc0))));
      }
      s.len = 0;
      if (w16.f1 != w16.f0) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("f"), rt::sv(uStrF::NStr0(w16.f1 - w16.f0))));
      }
      if (w16.m1 != w16.m0) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("m"), rt::sv(uStrF::NStr0(w16.m1 - w16.m0))));
      }
      if (w16.d1 != w16.d0) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("d"), rt::sv(uStrF::NStr0(w16.d1 - w16.d0))));
      }
      if (w16.bd1 != w16.bd0) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("D"), rt::sv(uStrF::NStr0(w16.bd1 - w16.bd0))));
      }
      if (w16.bf1 != w16.bf0) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("F"), rt::sv(uStrF::NStr0(w16.bf1 - w16.bf0))));
      }
      if (!w16.kept && (Want(w16.id, wFac) != WAuto || Want(w16.id, wMin) != WAuto || Want(w16.id, wDef) != WAuto)) {
        c_ = uptcgraph::Yellow;
        if (rt::empty(s)) {
          rt::sassign(s, rt::lit("="));
        }
      }
      if (s.len > 5) {
        uptcgraph::SetTextStyle(uptcgraph::SmallFont, uptcgraph::HorizDir, 4);
        uManager::T(uAuxF::Min(592, 630 - s.len * 9 / 2), y - 1, c_, s);
        uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
      } else {
        uManager::T(592, y, c_, s);
      }
    }
  }
  if (uManager::pv.PN > uManager::NRow) {
    uManager::TR(628, 70, uptcgraph::LightGray, rt::PStr<255>(rt::lit("")));
  }
  if (uManager::pv.PN == 0) {
    uManager::T(12, uManager::RowY, uptcgraph::Yellow, rt::PStr<255>(rt::lit("No own planets in this turn.")));
  }
  // why
  uManager::Box(316, 428);
  if (cur >= 1 && cur <= uManager::pv.PN) {
    {
      auto& w17 = (*rt::nn(uManager::pv.PLA))[cur];
      p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[w17.id];
      rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(w17.id)), rt::lit(" "), rt::sv(uVPAData::PlName(w17.id, uAuxF::No))));
      if (w17.nat) {
        uManager::TR(624, 324, uptcgraph::LightGray, w17.full ? (w17.send > 0 ? rt::cat(rt::lit("max money, no growth left - send "), rt::sv(uStrF::NStr0(w17.send)), rt::lit(" clans")) : rt::PStr<255>(rt::lit("automatic: max money, no growth left"))) : w17.lim > 0 ? rt::PStr<255>(rt::sv(Why[w17.lim])) : w17.way >= uManager::MGrow && w17.send > 0 ? rt::cat(rt::sv(uManager::WayName(w17.way, 0, 0, w17.nown)), rt::lit(" - send "), rt::sv(uStrF::NStr0(w17.send)), rt::lit(" clans more")) : uManager::WayName(w17.way, w17.startOf, uManager::pv.MF.rules.nStart, w17.nown));
      }
      if (w17.kept) {
        uManager::T(16, 324, uptcgraph::White, rt::cat(rt::sv(s), rt::lit(" - by hand")));
      } else if (w17.nat) {
        uManager::T(16, 324, uptcgraph::White, rt::cat(rt::sv(s), rt::lit(" - why "), rt::sv(uStrF::NStr0(w17.n1)), rt::lit("%\?")));
      } else {
        uManager::T(16, 324, uptcgraph::White, s);
      }
      if (w17.kept) {
        uManager::T(16, 340, uptcgraph::LightGray, rt::PStr<255>(rt::lit("Stays as it is, also in the next turns. \033 \032 sets the tax, K: other values.")));
      } else if (w17.nat) {
        tot = 0;
        for (rt::Up f43(k, 1, w17.look); f43.go; f43.next()) {
          tot = (i64)tot + w17.mc[k];
        }
        if (w17.n1 != w17.path[1]) {
          uManager::T(16, 340, uptcgraph::Yellow, rt::cat(rt::lit("Your tax. The plan says "), rt::sv(uStrF::NStr0(w17.path[1])), rt::lit("%, Space takes it.")));
        } else if (w17.n1 == 0) {
          k = 1;
          while (k <= w17.look && w17.path[k] == 0) {
            ++k;
          }
          if (!uManager::pv.MF.rules.nTax) {
            uManager::T(16, 340, uptcgraph::LightGray, rt::PStr<255>(rt::lit("The rules say: no tax for natives (page N).")));
          } else if (w17.h0 < RiotUnder) {                 // 1.0.45
            uManager::T(16, 340, uptcgraph::LightRed, k <= w17.look ? rt::PStr<255>(rt::cat(rt::lit("Riots (under 40): no tax until turn "), rt::sv(uStrF::NStr0(uVPAData::v.turn + k - 1)), rt::lit("."))) : rt::PStr<255>(rt::lit("Riots (under 40): no tax before it is 40 again.")));
          } else if (k <= w17.look) {
            if (w17.h0 < 70) {
              rt::sassign(s, rt::cat(rt::lit("Happiness "), rt::sv(uStrF::NStr0(w17.h0)), rt::lit(" is low")));
            } else {
              rt::sassign(s, w17.way >= uManager::MGrow ? rt::PStr<255>(rt::lit("They grow")) : rt::PStr<255>(rt::lit("Waiting brings more here")));
            }
            uManager::T(16, 340, uptcgraph::LightGray, rt::cat(rt::sv(s), rt::lit(": no tax until turn "), rt::sv(uStrF::NStr0(uVPAData::v.turn + k - 1)), rt::lit(".")));
          } else {
            uManager::T(16, 340, uptcgraph::LightGray, rt::PStr<255>(rt::lit("No tax brings anything here.")));
          }
        } else if (w17.capped && w17.mc[1] >= w17.mc[w17.look]) {
          uManager::T(16, 340, uptcgraph::LightGray, rt::cat(rt::sv(uStrF::NStr0(rt::nn(p)->colonists)), rt::lit(" clan(s) collect "), rt::sv(uStrF::NStr0(w17.mc[1])), rt::lit(" MC at most, "), rt::sv(uStrF::NStr0(w17.n1)), rt::lit("% is enough.")));
        } else {
          switch (w17.way) {
          case uManager::MNow: {
            rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(w17.n1)), rt::lit("% brings money now; over "), rt::sv(uStrF::NStr0(w17.look)), rt::lit(" turns: ")));
            break;
          }
          case uManager::MGrow: case uManager::MGrowP: {
            rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(w17.n1)), rt::lit("% lets them grow; over "), rt::sv(uStrF::NStr0(w17.look)), rt::lit(" turns: ")));
            break;
          }
          default: {
            rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(w17.n1)), rt::lit("% is the most over the next "), rt::sv(uStrF::NStr0(w17.look)), rt::lit(" turns: ")));
            break;
          }
          }
          uManager::T(16, 340, uptcgraph::LightGray, s);
          uManager::T(16 + s.len * 8, 340, uptcgraph::LightGreen, rt::cat(rt::sv(uStrF::NStr0(tot)), rt::lit(" MC")));
          rt::sassign(s2, rt::cat(rt::lit("  ("), rt::sv(uStrF::NStr0(w17.eq)), rt::lit("% steady: "), rt::sv(uStrF::NStr0(w17.eqMC)), rt::lit(")")));
          uManager::T(16 + (s.len + rt::length(uStrF::NStr0(tot)) + 3) * 8, 340, uptcgraph::LightGray, s2);
        }
        k = 2;
        while (k <= w17.look && w17.path[k] == w17.path[1]) {
          ++k;
        }
        if (k <= w17.look && w17.n1 == w17.path[1]) {
          uManager::T(16, 355, uptcgraph::LightGray, rt::cat(rt::lit("Then "), rt::sv(uStrF::NStr0(w17.path[k])), rt::lit("%, set in turn "), rt::sv(uStrF::NStr0(uVPAData::v.turn + k - 1)), rt::lit(". Planned again every turn.")));
        } else {
          uManager::T(16, 355, uptcgraph::LightGray, rt::PStr<255>(rt::lit("Planned again every turn.")));
        }
      } else if (rt::nn(p)->Nrace == 5) {
        uManager::T(16, 340, uptcgraph::LightGray, rt::PStr<255>(rt::lit("Amorphous natives pay no tax.")));
      } else {
        uManager::T(16, 340, uptcgraph::LightGray, rt::PStr<255>(rt::lit("No natives.")));
      }
      if (!w17.kept && !rt::empty(WantStr(w17.id, uAuxF::Yes))) {
        uScreen::Clear(12, 355, 628, 363);
        rt::sassign(s, rt::cat(rt::lit("Set with K: "), rt::sv(WantStr(w17.id, uAuxF::Yes)), rt::lit(".")));
        uManager::T(16, 355, uptcgraph::Yellow, s);
        uManager::T(16 + (s.len + 1) * 8, 355, uptcgraph::LightGray, rt::PStr<255>(rt::lit("The rest is planned every turn.")));
      }
      if (!w17.kept) {
        rt::sassign(s, rt::cat(rt::lit("Colonists: tax "), rt::sv(uStrF::NStr0(w17.c1)), rt::lit("%, happiness "), rt::sv(uManager::Arr(w17.ch0, w17.ch1)), rt::lit(".")));
        if (rt::nn(p)->colonists < uManager::pv.MF.rules.cFrom && uManager::pv.MF.rules.cTax) {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" Under "), rt::sv(uStrF::NStr0(uManager::pv.MF.rules.cFrom)), rt::lit(" clans: no tax.")));
        } else if (w17.cnK > 0 && w17.c1 == w17.cp1) {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" Then "), rt::sv(uStrF::NStr0(w17.cnT)), rt::lit("%, set in turn "), rt::sv(uStrF::NStr0(uVPAData::v.turn + w17.cnK)), rt::lit(".")));
        }
        uManager::T(16, 370, uptcgraph::LightGray, rt::copy(rt::sv(s), 1, 76));
      }
      if (w17.nat && !w17.kept) {
        mx = 1;
        for (rt::Up f44(k, 1, w17.look); f44.go; f44.next()) {
          if (w17.mc[k] > mx) {
            mx = w17.mc[k];
          }
        }
        uManager::T(16, 404, uptcgraph::LightGray, rt::PStr<255>(rt::lit("MC")));
        uManager::T(16, 416, uptcgraph::LightGray, rt::cat(rt::lit("turn "), rt::sv(uStrF::NStr0(uVPAData::v.turn + 1))));
        e = rt::idiv(496, w17.look);
        for (rt::Up f45(k, 1, w17.look); f45.go; f45.next()) {
          h = rt::idiv((i32)w17.mc[k] * 24, mx);
          x = 104 + (k - 1) * e;
          uptcgraph::SetFillStyle(uptcgraph::SolidFill, uAuxF::IIF(w17.mc[k] == mx, uptcgraph::LightGreen, uptcgraph::Green));
          if (h > 0) {
            uptcgraph::Bar(x, 411 - h, x + e - 3, 411);
          }
        }
        uManager::TR(628, 416, uptcgraph::LightGray, rt::cat(rt::lit("turn "), rt::sv(uStrF::NStr0(uVPAData::v.turn + w17.look))));
      }
    }
  }
  uManager::Keys(12, 436, rt::PStr<255>(rt::lit("\030\031")), rt::PStr<255>(rt::lit("planet")));
  uManager::Keys(100, 436, rt::PStr<255>(rt::lit("\033\032")), rt::PStr<255>(rt::lit("tax")));
  uManager::Keys(164, 436, rt::PStr<255>(rt::lit("Tab")), rt::PStr<255>(rt::lit("natives/colonists")));
  // 1.0.40: changed by hand in this turn (h): Space gives the planet back
  const Bool back = uManager::pv.PN > 0 && (*rt::nn(uManager::pv.PLA))[cur].hand && !(*rt::nn(uManager::pv.PLA))[cur].sel && !(*rt::nn(uManager::pv.PLA))[cur].kept;
  uManager::Keys(348, 436, rt::PStr<255>(rt::lit("Space")), back ? rt::PStr<255>(rt::lit("automatic")) : rt::PStr<255>(rt::lit("take/skip")));
  uManager::Keys(484, 436, rt::PStr<255>(rt::lit("K")), rt::PStr<255>(rt::lit("set this planet")));
  uManager::Keys(12, 450, rt::PStr<255>(rt::lit("A")), rt::PStr<255>(rt::lit("automatic/manual")));
  uManager::Keys(172, 450, rt::PStr<255>(rt::lit("Enter")), rt::PStr<255>(rt::lit("to the planet")));
  uManager::Keys(340, 450, rt::PStr<255>(rt::lit("N C B o")), rt::PStr<255>(rt::lit("rules")));
  uManager::Keys(464, 450, rt::PStr<255>(rt::lit("F1")), rt::PStr<255>(rt::lit("help")));
  uManager::Keys(540, 450, rt::PStr<255>(rt::lit("Esc")), rt::PStr<255>(rt::lit("leave")));
  uManager::T(12, 464, uptcgraph::LightGreen, rt::PStr<255>(rt::lit("S")));
  if (n > 0) {
    uManager::T(28, 464, uptcgraph::LightGray, rt::PStr<255>(rt::lit("save, all \373")));
  } else {
    uManager::T(28, 464, uptcgraph::LightGray, rt::PStr<255>(rt::lit("save      ")));
  }
  if (uManager::CodesDue()) {
    uManager::T(156, 464, uptcgraph::LightGray, rt::cat(rt::lit("and new friendly codes for "), rt::sv(uStrF::NStr0(uManager::CodesOpen())), rt::lit(" planets")));
  }
  if (!rt::empty(note)) {
    uScreen::Clear(12, 464, 631, 471);
    uManager::T(12, 464, uptcgraph::Yellow, rt::copy(rt::sv(note), 1, 77));
  }
}

void AddI(uManager::TKind k, const rt::PStr<255>& t_, void* v_, i32 l, i32 h, i32 s, Bool b, const rt::PStr<255>& u_, const rt::PStr<255>& a, const rt::PStr<255>& c_) {
  ++uManager::pv.ItN;
  {
    auto& w18 = uManager::pv.It[uManager::pv.ItN];
    w18.kind = k;
    rt::sassign(w18.cap, rt::sv(t_));
    w18.v_ = v_;
    w18.lo = l;
    w18.hi = h;
    w18.st = s;
    w18.big = b;
    rt::sassign(w18.u, rt::sv(u_));
    rt::sassign(w18.h1, rt::sv(a));
    rt::sassign(w18.h2, rt::sv(c_));
  }
}

void RaceInfo(Bool nat) {
  i16 n;
  if (uVPAData::v.PHOSTver[1] > '2') {
    if (nat) {
      n = uVPAData::c.TaxNRate[uVPAData::v.player];
    } else {
      n = uVPAData::c.TaxCRate[uVPAData::v.player];
    }
  } else {
    n = uVPAData::c.TaxRate[uVPAData::v.player];
  }
  if (n != 100) {
    uManager::AddI(uManager::kInfo, rt::PStr<255>(rt::lit("Tax rate of your race")), nullptr, 0, 0, 0, uAuxF::No, rt::cat(rt::sv(uStrF::NStr0(n)), rt::lit("%")), rt::PStr<255>(rt::lit("From the host settings, counted in every plan.")), rt::PStr<255>(rt::lit("")));
  }
  if (nat && !uVPAData::c.PHOST && uVPAData::c.TaxNBound[uVPAData::v.player] < 100) {
    uManager::AddI(uManager::kInfo, rt::PStr<255>(rt::lit("Natives pay you at most")), nullptr, 0, 0, 0, uAuxF::No, rt::cat(rt::sv(uStrF::NStr0(uVPAData::c.TaxNBound[uVPAData::v.player])), rt::lit("%")), rt::PStr<255>(rt::lit("A rule of the host for the Cyborg, counted in every plan.")), rt::PStr<255>(rt::lit("")));
  }
  if (uVPAData::c.Race[uVPAData::v.player] == 6) {
    uManager::AddI(uManager::kInfo, rt::PStr<255>(rt::lit("Assimilation")), nullptr, 0, 0, 0, uAuxF::No, rt::cat(rt::sv(uStrF::NStr0(uVPAData::c.AssimilationRate)), rt::lit("%")), rt::PStr<255>(rt::lit("The plan counts how the natives vanish and your clans grow:")), rt::PStr<255>(rt::lit("tax the natives while they are there, down to happiness 31 at the end.")));
  }
  if (!nat && uVPAData::c.Race[uVPAData::v.player] == 7 && uVPAData::c.CrystalsLikeDesert) {
    uManager::AddI(uManager::kInfo, rt::PStr<255>(rt::lit("Crystals like desert")), nullptr, 0, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("yes")), rt::PStr<255>(rt::lit("From the host settings: growth, limit and happiness count it.")), rt::PStr<255>(rt::lit("")));
  }
}

void Items(i16 page) {
  constexpr rt::SV W1 = rt::lit("Money now: tax at once. Max money: the most over the turns looked ahead.");
  constexpr rt::SV W2 = rt::lit("Growth: 0% up to 100, then to 70; growth+: when it would reach 100.");
  uManager::pv.ItN = 0;
  {
    auto& w19 = uManager::pv.MF.rules;
    switch (page) {
    case 2: {
      uManager::AddI(uManager::kTitle, rt::PStr<255>(rt::lit("TAX NATIVES")), nullptr, 0, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kBool, rt::PStr<255>(rt::lit("Tax natives")), &w19.nTax, 0, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("No: the natives pay nothing.")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("Start phase of every new planet")), &w19.nStart, 0, 100, 1, uAuxF::No, rt::PStr<255>(rt::lit(" turns")), rt::PStr<255>(rt::lit("Counted from the turn the planet became yours. 0 = no start phase.")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kWay, rt::PStr<255>(rt::lit("Way to tax in the start phase")), &w19.nSM, 0, 3, 1, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(W1), rt::PStr<255>(W2));
      uManager::AddI(uManager::kWay, rt::PStr<255>(rt::lit("Way to tax later")), &w19.nMeth, 0, 3, 1, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(W1), rt::PStr<255>(W2));
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("Look ahead")), &w19.nLook, 3, uManager::MaxLook, 1, uAuxF::No, rt::PStr<255>(rt::lit(" turns")), rt::PStr<255>(rt::lit("The manager tries every tax for this many turns and keeps the best plan.")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kTitle, rt::PStr<255>(rt::lit("HAPPINESS NEVER BELOW")), nullptr, 0, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("Natives that still grow")), &w19.nGrow, 40, 100, 5, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("Natives grow only at 70 or more; the plan counts what this growth brings.")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("Natives at their limit")), &w19.nFull, 40, 100, 5, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("They do not grow any more. Under 40 (riots) nobody is taxed.")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kTitle, rt::PStr<255>(rt::lit("MAX MONEY INSTEAD OF GROWTH")), nullptr, 0, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kBool, rt::PStr<255>(rt::lit("In desert and arctic")), &w19.xClim, 0, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("Too few clans can live there to collect a high tax.")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("Government under")), &w19.xGov, 0, 200, 20, uAuxF::No, rt::PStr<255>(rt::lit("%")), rt::PStr<255>(rt::lit("Other planets stay near 100; the box on page P says how many clans to send.")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("Natives under")), &w19.xNat, 0, 30000, 100, uAuxF::No, rt::PStr<255>(rt::lit("K")), rt::PStr<255>(rt::lit("0 = never for this reason.")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kTitle, rt::PStr<255>(rt::lit("LIMITS")), nullptr, 0, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("Highest tax")), &w19.nMax, 0, 100, 5, uAuxF::No, rt::PStr<255>(rt::lit("%")), rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("Each percent must bring at least")), &w19.nMin, 0, 50, 1, uAuxF::No, rt::PStr<255>(rt::lit(" MC")), rt::PStr<255>(rt::lit("For natives and colonists. 1 = every megacredit counts.")), rt::PStr<255>(rt::lit("")));
      uManager::RaceInfo(uAuxF::Yes);
      break;
    }
    case 3: {
      uManager::AddI(uManager::kTitle, rt::PStr<255>(rt::lit("TAX COLONISTS")), nullptr, 0, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kBool, rt::PStr<255>(rt::lit("Tax colonists")), &w19.cTax, 0, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("No: the colonists pay nothing.")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("Only planets with at least")), &w19.cFrom, 0, 100000, 100, uAuxF::Yes, rt::PStr<255>(rt::lit(" clans")), rt::PStr<255>(rt::lit("Small colonies pay little and should grow.")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("Start phase of every new planet")), &w19.cStart, 0, 100, 1, uAuxF::No, rt::PStr<255>(rt::lit(" turns")), rt::PStr<255>(rt::lit("Counted from the turn the planet became yours. 0 = no start phase.")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kWay, rt::PStr<255>(rt::lit("Way to tax in the start phase")), &w19.cSM, 0, 3, 1, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(W1), rt::PStr<255>(rt::lit("Growth: 0% up to 100, then to 70; growth+: when it would reach 100.")));
      uManager::AddI(uManager::kWay, rt::PStr<255>(rt::lit("Way to tax later")), &w19.cMeth, 0, 3, 1, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(W1), rt::PStr<255>(rt::lit("Growth: 0% up to 100, then to 70; growth+: when it would reach 100.")));
      uManager::AddI(uManager::kTitle, rt::PStr<255>(rt::lit("HAPPINESS NEVER BELOW")), nullptr, 0, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("Colonists that still grow")), &w19.cGrow, 40, 100, 5, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("Colonists grow only at 70 or more.")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("Colonists at their limit")), &w19.cFull, 40, 100, 5, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("They do not grow any more. Under 40 (riots) nobody is taxed.")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kTitle, rt::PStr<255>(rt::lit("LIMITS")), nullptr, 0, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("Highest tax")), &w19.cMax, 0, 100, 5, uAuxF::No, rt::PStr<255>(rt::lit("%")), rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")));
      uManager::RaceInfo(uAuxF::No);
      break;
    }
    case 4: {
      uManager::AddI(uManager::kTitle, rt::PStr<255>(rt::lit("PLANET")), nullptr, 0, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kBool, rt::PStr<255>(rt::lit("Build factories, mines and defense posts")), &w19.bOn, 0, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("No: nothing is built.")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("First: factories")), &w19.bF1, 0, 250, 5, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("The first buildings of a colony, in this order.")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("       mines")), &w19.bM1, 0, 250, 5, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("The first buildings of a colony, in this order.")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("       defense posts")), &w19.bD1, 0, 100, 1, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("15 hide the planet from sensor sweeps, 20 also from bioscans.")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kAll, rt::PStr<255>(rt::lit("Then:  factories")), &w19.bF, 0, 250, 5, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kMode, rt::PStr<255>(rt::lit("       mines")), &w19.bMode, 0, 3, 1, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("Empty by turn: only as many mines as the minerals need until then.")), rt::PStr<255>(rt::lit("")));
      if (w19.bMode == 3) {
        uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("       empty by turn")), &w19.bT, 1, 999, 5, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")));
      } else if (w19.bMode == 1) {
        uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("       number of mines")), &w19.bM, 0, 250, 5, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")));
      }
      uManager::AddI(uManager::kAll, rt::PStr<255>(rt::lit("       defense posts")), &w19.bD, 0, 100, 1, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("In proportion: factories")), &w19.bRF, 0, 9, 1, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("0 = first the factories, then the mines. 2 and 1: two factories per mine.")), rt::PStr<255>(rt::lit("Without the money for both, no more defense posts are built.")));
      if (w19.bRF > 0) {
        uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("               mines")), &w19.bRM, 1, 9, 1, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")));
      }
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("Few of them where natives pay for 1% at least")), &w19.bRich, 0, 1000, 10, uAuxF::No, rt::PStr<255>(rt::lit(" MC")), rt::PStr<255>(rt::lit("200 factories and mines cost about 1% tax. From this money on only as many are")), rt::PStr<255>(rt::lit("built (after \"First\") as cost no percent. 0 = off.")));
      uManager::AddI(uManager::kTitle, rt::PStr<255>(rt::lit("MONEY")), nullptr, 0, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("Leave on the planet at least")), &w19.bLeave, 0, 30000, 50, uAuxF::Yes, rt::PStr<255>(rt::lit(" MC")), rt::PStr<255>(rt::lit("Money and supplies together. Keep something for ships.")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kSell, rt::PStr<255>(rt::lit("Sell supplies")), &w19.bSellN, 0, 2000, 10, uAuxF::Yes, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("After building. Above N: this many supplies stay on the planet.")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kTitle, rt::PStr<255>(rt::lit("STARBASE")), nullptr, 0, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("Defense posts up to")), &w19.bbD, 0, 300, 10, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("10 MC and 1 duranium each. 0 = none.")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kNum, rt::PStr<255>(rt::lit("Fighters up to")), &w19.bbF, 0, 120, 5, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("They cost minerals that ships may need. 0 = none.")), rt::PStr<255>(rt::lit("")));
      break;
    }
    case 5: {
      uManager::AddI(uManager::kTitle, rt::PStr<255>(rt::lit("FRIENDLY CODES")), nullptr, 0, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")));
      uManager::AddI(uManager::kBool, rt::PStr<255>(rt::lit("New random codes each turn")), &w19.fNew, 0, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("Once a turn: automatic at the start, manual with S (save).")), rt::PStr<255>(rt::lit("Planets by hand keep their code.")));
      uManager::AddI(uManager::kText, rt::PStr<255>(rt::lit("Never change")), &w19.fList, 0, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("Enter: edit. \? = any sign, # = any digit, blanks between the codes.")), rt::PStr<255>(rt::lit("Special codes (FCODES.TXT) are never changed or made anyway.")));
      uManager::AddI(uManager::kInfo, rt::PStr<255>(rt::lit("Planets that get a new code")), nullptr, 0, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("")));
      break;
    }
    }
  }
}

rt::PStr<255> ValStr(i16 i) {
  i32 n;
  rt::PStr<255> ValStr_r;
  ValStr_r.len = 0;
  {
    auto& w20 = uManager::pv.It[i];
    if (w20.kind == uManager::kInfo) {
      if (!rt::empty(w20.u)) {
        rt::sassign(ValStr_r, rt::sv(w20.u));
      } else {
        rt::sassign(ValStr_r, rt::cat(rt::sv(uStrF::NStr0(uManager::CodesOpen())), rt::lit(" of "), rt::sv(uStrF::NStr0(uManager::pv.PN))));
      }
      return ValStr_r;
    }
    if (w20.v_ == nullptr || w20.kind == uManager::kText) {
      return ValStr_r;
    }
    if (w20.kind == uManager::kBool) {
      if ((*(Bool*)w20.v_)) {
        rt::sassign(ValStr_r, rt::lit("yes"));
      } else {
        rt::sassign(ValStr_r, rt::lit("no"));
      }
      return ValStr_r;
    }
    if (w20.big) {
      n = (*(i32*)w20.v_);
    } else {
      n = (*(i16*)w20.v_);
    }
    switch (w20.kind) {
    case uManager::kNum: {
      rt::sassign(ValStr_r, rt::cat(rt::sv(uStrF::NStr0(n)), rt::sv(w20.u)));
      break;
    }
    case uManager::kAll: {
      if (n < 0) {
        rt::sassign(ValStr_r, rt::lit("all"));
      } else {
        rt::sassign(ValStr_r, rt::cat(rt::sv(uStrF::NStr0(n)), rt::sv(w20.u)));
      }
      break;
    }
    case uManager::kMode: {
      rt::sassign(ValStr_r, rt::sv(uManager::pc.ValStr_Mode[n]));
      break;
    }
    case uManager::kWay: {
      rt::sassign(ValStr_r, rt::sv(uManager::pc.Way_[n]));
      break;
    }
    case uManager::kSell: {
      if (n < 0) {
        rt::sassign(ValStr_r, rt::lit("no"));
      } else {
        rt::sassign(ValStr_r, rt::cat(rt::lit("above "), rt::sv(uStrF::NStr0(n))));
      }
      break;
    }
    }
  }
  return ValStr_r;
}

void Change_(i16 i, i16 d) {
  i32 n;
  {
    auto& w21 = uManager::pv.It[i];
    if (w21.v_ == nullptr) {
      return;
    }
    if (w21.kind == uManager::kBool) {
      (*(Bool*)w21.v_) = !(*(Bool*)w21.v_);
      return;
    }
    if (w21.kind == uManager::kText) {
      return;
    }
    if (w21.big) {
      n = (*(i32*)w21.v_);
    } else {
      n = (*(i16*)w21.v_);
    }
    switch (w21.kind) {
    case uManager::kNum: {
      if (d > 0 && rt::imod(n, w21.st) != 0 && n > 0) {
        n = (rt::idiv(n, w21.st) + 1) * w21.st;
      } else if (d < 0 && rt::imod(n, w21.st) != 0 && n > 0) {
        n = rt::idiv(n, w21.st) * w21.st;
      } else {
        n = n + (i64)d * w21.st;
      }
      if (n < w21.lo) {
        n = w21.lo;
      }
      if (n > w21.hi) {
        n = w21.hi;
      }
      break;
    }
    case uManager::kAll: case uManager::kSell: {
      if (n < 0) {
        if (d < 0) {
          n = w21.hi;
        } else {
          n = w21.lo;
        }
      } else {
        n = n + (i64)d * w21.st;
        if (n > w21.hi || n < w21.lo) {
          n = -1;
        }
      }
      break;
    }
    case uManager::kMode: {
      n = ((i64)n + d + 4) % 4;
      break;
    }
    case uManager::kWay: {
      n = ((i64)n + d + 4) % 4;
      break;
    }
    }
    if (w21.big) {
      (*(i32*)w21.v_) = n;
    } else {
      (*(i16*)w21.v_) = n;
    }
  }
}

void DrawRules(i16 page, i16 cur, i32 before, const rt::PStr<255>& note) {
  i16 i;
  i16 y;
  i16 rh;
  rt::PStr<255> s;
  uManager::Head(page);
  rh = 20;
  if (uManager::pv.ItN > 13) {
    rh = uAuxF::IIF(uManager::pv.ItN > 16, 16, 17);
  }
  rt::sassign(s, rt::lit("Income with these rules  "));
  uManager::T(12, 41, uptcgraph::LightGray, s);
  uManager::T(12 + s.len * 8, 41, uptcgraph::LightGreen, rt::cat(rt::sv(uStrF::NStr0(uManager::pv.Sum1)), rt::lit(" MC")));
  uManager::TR(628, 41, uptcgraph::White, rt::cat(rt::sv(uStrF::NStr0(before)), rt::lit(" MC")));
  uManager::TR(628 - (rt::length(uStrF::NStr0(before)) + 4) * 8, 41, uptcgraph::LightGray, rt::PStr<255>(rt::lit("before")));
  y = 72;
  for (rt::Up f46(i, 1, uManager::pv.ItN); f46.go; f46.next()) {
    {
      auto& w22 = uManager::pv.It[i];
      if (w22.kind == uManager::kTitle) {
        if (i > 1) {
          y = y + uAuxF::IIF(rh < 20, 6, 10);
        }
        uManager::T(12, y, uptcgraph::White, rt::PStr<255>(rt::sv(w22.cap)));
        y = y + rh;
      } else {
        if (i == cur) {
          uManager::Blue_(y - uAuxF::IIF(rh < 20, 4, 5), y + uAuxF::IIF(rh < 20, 11, 12));
        }
        uManager::T(12, y, uAuxF::IIF(i == cur, uptcgraph::White, uptcgraph::LightGray), rt::PStr<255>(rt::sv(w22.cap)));
        if (w22.kind == uManager::kText) {
          y = y + 16;
          uManager::T(28, y, uptcgraph::LightGreen, rt::copy(rt::sv((*(rt::PStr<255>*)w22.v_)), 1, 75));
          if ((*(rt::PStr<255>*)w22.v_).len > 75) {
            y = y + 12;
            uManager::T(28, y, uptcgraph::LightGreen, rt::copy(rt::sv((*(rt::PStr<255>*)w22.v_)), 76, 75));
          }
        } else {
          rt::sassign(s, rt::sv(uManager::ValStr(i)));
          if (i == cur && w22.kind != uManager::kInfo) {
            rt::sassign(s, rt::cat(rt::lit("\021 "), rt::sv(s), rt::lit(" \020")));
          }
          uManager::TR(628, y, uAuxF::IIF(i == cur, uptcgraph::White, uAuxF::IIF(w22.kind == uManager::kInfo, uptcgraph::LightGray, uptcgraph::LightGreen)), s);
        }
        y = y + rh;
      }
    }
  }
  uManager::Box(388, 428);
  if (cur >= 1 && cur <= uManager::pv.ItN) {
    uManager::T(16, 396, uptcgraph::LightGray, rt::PStr<255>(rt::sv(uManager::pv.It[cur].h1)));
    uManager::T(16, 411, uptcgraph::LightGray, rt::PStr<255>(rt::sv(uManager::pv.It[cur].h2)));
  }
  uManager::Keys(12, 436, rt::PStr<255>(rt::lit("\030\031")), rt::PStr<255>(rt::lit("line")));
  uManager::Keys(84, 436, rt::PStr<255>(rt::lit("\033\032")), rt::PStr<255>(rt::lit("change")));
  uManager::Keys(172, 436, rt::PStr<255>(rt::lit("P N C B o")), rt::PStr<255>(rt::lit("page")));
  uManager::Keys(300, 436, rt::PStr<255>(rt::lit("D")), rt::PStr<255>(rt::lit("use for new games")));
  uManager::Keys(468, 436, rt::PStr<255>(rt::lit("I")), rt::PStr<255>(rt::lit("import randmax.ini")));
  if (page == 5) {
    uManager::Keys(12, 450, rt::PStr<255>(rt::lit("R")), rt::PStr<255>(rt::lit("new codes with the next S (save)")));
  }
  uManager::T(12, 464, uptcgraph::LightGreen, rt::PStr<255>(rt::lit("Enter")));
  uManager::T(60, 464, uptcgraph::LightGray, rt::PStr<255>(rt::lit("to the planets")));
  uManager::Keys(204, 464, rt::PStr<255>(rt::lit("Esc")), rt::PStr<255>(rt::lit("leave, nothing changed")));
  uManager::Keys(436, 464, rt::PStr<255>(rt::lit("S")), rt::PStr<255>(rt::lit("save")));
  uManager::Keys(516, 464, rt::PStr<255>(rt::lit("F1")), rt::PStr<255>(rt::lit("help")));
  if (!rt::empty(note)) {
    uScreen::Clear(12, 464, 631, 471);
    uManager::T(12, 464, uptcgraph::Yellow, rt::copy(rt::sv(note), 1, 77));
  }
}

void EditList() {
  rt::PStr<255> s;
  u16 k;
  rt::sassign(s, rt::sv(uManager::pv.MF.rules.fList));
  do {
    uScreen::Clear(12, 436, 631, 471);
    uManager::T(12, 440, uptcgraph::Yellow, rt::PStr<255>(rt::lit("Never change these codes (Enter = take, Esc = as before):")));
    if (rt::as<u8>(s) <= 74) {
      uManager::T(12, 456, uptcgraph::White, rt::cat(rt::sv(s), rt::lit("_")));
    } else {
      uManager::T(12, 456, uptcgraph::White, rt::cat(rt::sv(rt::copy(rt::sv(s), rt::as<u8>(s) - 73, 74)), rt::lit("_")));
    }
    k = uKeyboard::ReadKey();
    if (k == 8) {
      if (rt::as<u8>(s) > 0) {
        --rt::as<u8>(s);
      }
    } else if (k >= 32 && k < 127 && rt::as<u8>(s) < 100) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::chs((Char)k)));
    }
  } while (!(k == 13 || k == 27));
  if (k == 13) {
    uStrF::Trim(s);
    rt::sassign(uManager::pv.MF.rules.fList, rt::sv(s));
  }
}

struct ManagerPages_F {
  i16 page;
  i16 top;
  i16 cur;
  i16 col;
  i16 rc;
  i16 i;
  u16 k;
  Bool done;
  uManager::TFile sv;
  i32 before;
  rt::PStr<255> note;
  Bool new_;
  void ReTax(i16 d) {
    {
      auto& w23 = (*rt::nn(uManager::pv.PLA))[cur];
      if (col == 1 && w23.nat) {
        w23.n1 = uAuxF::Max(0, uAuxF::Min(100, w23.n1 + d));
      } else {
        w23.c1 = uAuxF::Max(0, uAuxF::Min(100, w23.c1 + d));
      }
      uManager::Results(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[w23.id], (*rt::nn(uManager::pv.PLA))[cur]);
      w23.own = (w23.nat && w23.n1 != w23.path[1]) || w23.c1 != w23.cp1;
      w23.sel = uManager::Open_((*rt::nn(uManager::pv.PLA))[cur]);
      uManager::CountSums();
    }
  }
  void First() {
    rc = 1;
    while (rc < uManager::pv.ItN && uManager::pv.It[rc].kind == uManager::kTitle) {
      ++rc;
    }
  }
  void Again() {
    i16 id;
    i16 j;
    id = 0;
    if (cur >= 1 && cur <= uManager::pv.PN) {
      id = (*rt::nn(uManager::pv.PLA))[cur].id;
    }
    uManager::MakePlans();
    for (rt::Up f47(j, 1, uManager::pv.PN); f47.go; f47.next()) {
      if ((*rt::nn(uManager::pv.PLA))[j].id == id) {
        cur = j;
      }
    }
    if (cur > uManager::pv.PN) {
      cur = uManager::pv.PN;
    }
    if (cur < 1) {
      cur = 1;
    }
  }
  void run() {
    if (uVPAData::v.TTurn == nullptr || rt::nn(uVPAData::v.TTurn)->data == nullptr) {
      return;
    }
    if (uVPAData::v.turn != uVPAData::c.today || !uVPAData::c.RWMode) {
      uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
      uScreen::Clear(0, 468, uScreen::SMX, 479);
      uManager::T(0, 468, uptcgraph::LightRed, rt::PStr<255>(rt::lit("The planet manager works only in the current turn.")));
      uKeyboard::ReadKey();
      uScreen::Clear(0, 468, uScreen::SMX, 479);
      return;
    }
    if (uVPAData::c.Race[uVPAData::v.player] == 12) {
      uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
      uScreen::Clear(0, 468, uScreen::SMX, 479);
      uManager::T(0, 468, uptcgraph::LightRed, rt::PStr<255>(rt::lit("The Horwasp have no taxes: no planet manager.")));
      uKeyboard::ReadKey();
      uScreen::Clear(0, 468, uScreen::SMX, 479);
      return;
    }
    uManager::LoadF();
    uScreen::MouseOff();
    uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
    if (!uManager::pv.Resume) {
      rt::fill(&uManager::pv.Take, 2047, (int)0);
    }
    note.len = 0;
    new_ = !uManager::pv.Have;
    sv = uManager::pv.MF;
    if (new_ && !uVPAData::v.SimActive) {
      uManager::Import();
      if (uManager::pv.Imported >= 0) {
        rt::sassign(note, rt::cat(rt::lit("randmax.ini: "), rt::sv(uStrF::NStr0(uManager::pv.Imported)), rt::lit(" lines taken over.")));
        uManager::pv.Imported = -1;
      }
    }
    page = 1;
    col = 1;
    top = 1;
    rc = 1;
    if (!(uManager::pv.Resume && uManager::pv.ResTurn == uVPAData::v.turn && uManager::pv.PLA != nullptr && uManager::pv.PN > 0 && BackAgain())) {
      uManager::MakePlans();
      uManager::pv.CurP = 1;
    }
    cur = uAuxF::Max(1, uAuxF::Min(uManager::pv.CurP, uManager::pv.PN));
    uManager::pv.Resume = uAuxF::No;
    before = uManager::pv.Sum1;
    done = uAuxF::No;
    do {
      if (cur < top) {
        top = cur;
      }
      if (cur > top + uManager::NRow - 1) {
        top = cur - uManager::NRow + 1;
      }
      uMouse::LockScreen();
      if (page == 1) {
        uManager::DrawPlanets(top, cur, col, note);
      } else {
        uManager::Items(page);
        if (rc > uManager::pv.ItN) {
          rc = uManager::pv.ItN;
        }
        uManager::DrawRules(page, rc, before, note);
      }
      uMouse::UnlockScreen();
      note.len = 0;
      k = uKeyboard::ReadKey();
      switch (k) {                                         // 1.0.40: letters for the pages, the numbers still work
      case 112: case 80: k = 49; break;
      case 110: case 78: k = 50; break;
      case 99: case 67: k = 51; break;
      case 98: case 66: k = 52; break;
      case 111: case 79: k = 53; break;
      }
      switch (k) {
      case 27: {
        uManager::pv.MF = sv;
        uManager::pv.Rnd = uAuxF::No;
        done = uAuxF::Yes;
        break;
      }
      case 115: case 83: {
        uManager::Apply();
        done = uAuxF::Yes;
        break;
      }
      case 49 ... 53: {
        page = k - 48;
        uManager::Items(page);
        if (page > 1) {
          First();
        }
        before = uManager::pv.Sum1;
        break;
      }
      case 15104: {
        i = uScreen::c.helpscr;
        switch (page) {
        case 2: uScreen::c.helpscr = uManager::HelpMgrN; break;
        case 3: uScreen::c.helpscr = uManager::HelpMgrC; break;
        case 4: uScreen::c.helpscr = uManager::HelpMgrB; break;
        case 5: uScreen::c.helpscr = uManager::HelpMgrO; break;
        default: uScreen::c.helpscr = uManager::HelpMgr; break;
        }
        uptcgraph::ClearDevice();
        uScreen::Help();
        uScreen::c.helpscr = i;
        uptcgraph::ClearDevice();
        break;
      }
      default: {
        if (page == 1) {
          switch (k) {
          case 18432: {
            if (cur > 1) {
              --cur;
            }
            break;
          }
          case 20480: {
            if (cur < uManager::pv.PN) {
              ++cur;
            }
            break;
          }
          case 18688: {
            cur = uAuxF::Max(1, cur - uManager::NRow);
            break;
          }
          case 20736: {
            cur = uAuxF::Max(1, uAuxF::Min(uManager::pv.PN, cur + uManager::NRow));
            break;
          }
          case 18176: {
            cur = 1;
            break;
          }
          case 20224: {
            cur = uAuxF::Max(1, uManager::pv.PN);
            break;
          }
          case 9: {
            col = 3 - col;
            break;
          }
          case 19200: {
            if (uManager::pv.PN > 0) {
              ReTax(-1);
            }
            break;
          }
          case 19712: {
            if (uManager::pv.PN > 0) {
              ReTax(1);
            }
            break;
          }
          case 32: {
            if (uManager::pv.PN > 0) {
              if ((*rt::nn(uManager::pv.PLA))[cur].kept) {
                rt::sassign(note, rt::lit("By hand: K, K, Enter, then S gives the planet back to the automatic."));
              } else {
                i = (*rt::nn(uManager::pv.PLA))[cur].id;
                if ((*rt::nn(uManager::pv.PLA))[cur].hand && !(*rt::nn(uManager::pv.PLA))[cur].sel) {
                  uManager::pv.Take[i] = uAuxF::Yes;
                  uManager::PlanOne(i, (*rt::nn(uManager::pv.PLA))[cur]);
                  (*rt::nn(uManager::pv.PLA))[cur].sel = uManager::Open_((*rt::nn(uManager::pv.PLA))[cur]);
                } else if ((*rt::nn(uManager::pv.PLA))[cur].hand) {
                  uManager::pv.Take[i] = uAuxF::No;
                  uManager::PlanOne(i, (*rt::nn(uManager::pv.PLA))[cur]);
                } else if (!uManager::Open_((*rt::nn(uManager::pv.PLA))[cur])) {
                  rt::sassign(note, rt::lit("Nothing open here. \033 \032 sets another tax, K: factories, mines ..."));
                } else {
                  (*rt::nn(uManager::pv.PLA))[cur].sel = !(*rt::nn(uManager::pv.PLA))[cur].sel;
                }
                uManager::CountSums();
                if (cur < uManager::pv.PN) {
                  ++cur;
                }
              }
            }
            break;
          }
          case 103: case 71: case 116: case 84:             // 1.0.39: G and T are in the window of K now
          case 107: case 75: {
            if (uManager::pv.PN > 0) {
              auto& w24 = (*rt::nn(uManager::pv.PLA))[cur];
              if (AskWants(w24.id, 122, 120)) {
                uManager::pv.Take[w24.id] = uAuxF::Yes;
                uManager::PlanOne(w24.id, w24);
                w24.sel = uManager::Open_(w24) && !w24.stay;
                uManager::CountSums();
              }
            }
            break;
          }
          case 97: case 65: {
            uManager::pv.MF.rules.auto_ = !uManager::pv.MF.rules.auto_;
            if (uManager::pv.MF.rules.auto_) {
              rt::sassign(note, rt::lit("Automatic: every new turn all planets are set at the start (not those by hand)."));
            } else {
              rt::sassign(note, rt::lit("Manual: nothing is set at the start, all planets stay as they are."));
            }
            break;
          }
          case 109: case 77: case 13: {                     // 1.0.40: Enter goes to the planet, S saves
            if (uManager::pv.PN > 0) {
              if (!uVPAData::v.SimActive) {
                uManager::SaveF();                         // what was set with K or in the rules
              }
              Leave();
              uManager::pv.Resume = uAuxF::Yes;
              uManager::pv.ResTurn = uVPAData::v.turn;
              uManager::pv.CurP = cur;
              uVPAData::c.force = (*rt::nn(uManager::pv.PLA))[cur].id | uVPAData::LockP;
              uScreen::c.ForceKey = 13;
              done = uAuxF::Yes;
            }
            break;
          }
          }
        } else {
          switch (k) {
          case 18432: {
            do {
              if (rc > 1) {
                --rc;
              } else {
                rc = uManager::pv.ItN;
              }
            } while (!(uManager::pv.It[rc].kind != uManager::kTitle));
            break;
          }
          case 20480: {
            do {
              if (rc < uManager::pv.ItN) {
                ++rc;
              } else {
                rc = 1;
              }
            } while (!(uManager::pv.It[rc].kind != uManager::kTitle));
            break;
          }
          case 19200: case 19712: {
            if (k == 19712) {
              uManager::Change_(rc, 1);
            } else {
              uManager::Change_(rc, -1);
            }
            Again();
            break;
          }
          case 13: {
            if (uManager::pv.It[rc].kind == uManager::kText) {
              uManager::EditList();
              Again();
            } else {
              page = 1;
            }
            break;
          }
          case 114: case 82: {
            if (page == 5) {
              uManager::pv.Rnd = uAuxF::Yes;
              rt::sassign(note, rt::cat(rt::lit("New codes for "), rt::sv(uStrF::NStr0(uManager::CodesOpen())), rt::lit(" planets with S (save).")));
            }
            break;
          }
          case 100: case 68: {
            uManager::WriteDefaults();
            rt::sassign(note, rt::lit("These rules are the start for new games now."));
            break;
          }
          case 105: case 73: {
            uManager::Import();
            if (uManager::pv.Imported < 0) {
              rt::sassign(note, rt::lit("There is no randmax.ini in this game."));
            } else {
              rt::sassign(note, rt::cat(rt::lit("randmax.ini: "), rt::sv(uStrF::NStr0(uManager::pv.Imported)), rt::lit(" lines taken over.")));
            }
            Again();
            break;
          }
          }
        }
        break;
      }
      }
    } while (!done);
    if (uManager::pv.Resume) {
      ;
    } else {
      uManager::pv.CurP = 1;
      if (uManager::pv.PLA != nullptr) {
        rt::freemem((void*)uManager::pv.PLA);
        uManager::pv.PLA = nullptr;
      }
      uManager::pv.PN = 0;
    }
    uptcgraph::ClearDevice();
    uScreen::DrawRightScreen();
    if (uScreen::c.ForceKey != 13 && uVPAData::c.lock != 0) {
      uVPAData::c.force = uVPAData::c.lock;                // 1.0.39: the planet or ship at the right again, all of it
      uScreen::c.ForceKey = 13;
    }
    uScreen::c.ch = 2;
    uScreen::MouseOn();
  }
};
void ManagerPages() {
  uVPAData::CloneKeep keep;
  ManagerPages_F f_{};
  f_.run();
}

// --------------------------------------------------------------- T: tax rules of one planet
Bool AskTaxRules(i16 id, i16 x, i16 y) {
  constexpr int BW = 412, BH = 200;
  static const char* const Name[5] = {"", "Way to tax", "Happiness, growing", "Happiness, at limit", "Highest tax"};
  const auto& R = uManager::pv.MF.rules;
  i16 st, v[9];
  const i16 first = uManager::pv.MF.first[id];
  auto start = [&](i16 n) { return first > 0 && uVPAData::c.today - first < n; };
  const i16 gen[9] = {0, start(R.nStart) ? R.nSM : R.nMeth, R.nGrow, R.nFull, R.nMax, start(R.cStart) ? R.cSM : R.cMeth, R.cGrow, R.cFull, R.cMax};
  for (i16 k = 1; k <= 8; k++) v[k] = TaxRule(id, k, -1);
  auto str = [](const std::string& a) { return rt::PStr<255>(rt::SV(a.data(), (i32)a.size())); };
  auto val = [&](i16 k, i16 n) { return k % 4 == 1 ? rt::PStr<255>(rt::sv(uManager::pc.Way_[n])) : str(std::to_string(n) + (k % 4 == 0 ? "%" : "")); };
  i16 cur = 1;
  Bool typing = uAuxF::No;
  while (true) {
    uMouse::LockScreen();
    uScreen::Clear(x, y, x + BW, y + BH);
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::SetWriteMode(uptcgraph::NormalPut);
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::Rectangle(x, y, x + BW, y + BH);
    T(x + 8, y + 8, uptcgraph::White, rt::copy(rt::cat(rt::lit("Tax rules only for "), rt::sv(str(std::to_string(id))), rt::lit(" "), rt::sv(uVPAData::PlName(id, uAuxF::No))), 1, 49));
    TR(x + 280, y + 24, uptcgraph::LightGray, rt::PStr<255>(rt::lit("general")));
    T(x + 304, y + 24, uptcgraph::LightGray, rt::PStr<255>(rt::lit("here")));
    for (i16 k = 1; k <= 8; k++) {
      const i16 ly = y + 24 + k * 14 + (k > 4 ? 8 : 0);
      if (k == cur) {
        uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Blue);
        uptcgraph::Bar(x + 4, ly - 3, x + BW - 4, ly + 9);
      }
      if (k % 4 == 1) T(x + 8, ly, uptcgraph::White, k == 1 ? rt::PStr<255>(rt::lit("Natives")) : rt::PStr<255>(rt::lit("Colon.")));
      T(x + 72, ly, uptcgraph::LightGray, str(Name[(k - 1) % 4 + 1]));
      TR(x + 296, ly, uptcgraph::LightGray, val(k, gen[k]));
      if (v[k] < 0) T(x + 304, ly, uptcgraph::DarkGray, rt::PStr<255>(rt::lit("=")));
      else T(x + 304, ly, uptcgraph::Yellow, rt::cat(rt::sv(val(k, v[k])), typing && k == cur ? rt::PStr<1>(rt::lit("_")) : rt::PStr<1>()));
    }
    Keys(x + 8, y + 162, rt::PStr<255>(rt::lit("\033\032 0-9")), rt::PStr<255>(rt::lit("value")));
    Keys(x + 136, y + 162, rt::PStr<255>(rt::lit("Del")), rt::PStr<255>(rt::lit("as general")));
    Keys(x + 264, y + 162, rt::PStr<255>(rt::lit("R")), rt::PStr<255>(rt::lit("all as general")));
    T(x + 8, y + 180, uptcgraph::LightGreen, rt::PStr<255>(rt::lit("Enter")));
    T(x + 56, y + 180, uptcgraph::LightGray, rt::PStr<255>(rt::lit("take it, for all turns")));
    Keys(x + 264, y + 180, rt::PStr<255>(rt::lit("Esc")), rt::PStr<255>(rt::lit("no change")));
    uMouse::UnlockScreen();
    const u16 k = uKeyboard::ReadKey();
    const Bool was = typing;
    typing = uAuxF::No;
    const i16 now = v[cur] < 0 ? gen[cur] : v[cur];
    const Bool way = cur % 4 == 1;
    switch (k) {
    case 27: return uAuxF::No;
    case 13: {
      Bool chg = uAuxF::No;
      for (i16 n = 1; n <= 8; n++) {
        chg = chg || v[n] != TaxRule(id, n, -1);
        SetTaxRule(id, n, v[n]);
      }
      return chg;
    }
    case 18432: cur = cur > 1 ? cur - 1 : 8; break;
    case 20480: case 9: cur = cur < 8 ? cur + 1 : 1; break;
    case 19200: v[cur] = way ? (now + 3) % 4 : uAuxF::Max(0, now - (cur % 4 == 0 ? 1 : 5)); break;
    case 19712: v[cur] = way ? (now + 1) % 4 : uAuxF::Min(100, now + (cur % 4 == 0 ? 1 : 5)); break;
    case 8: case 21248: v[cur] = -1; break;
    case 114: case 82: for (i16 n = 1; n <= 8; n++) v[n] = -1; break;
    default:
      if (k >= 48 && k <= 57 && !way) {
        v[cur] = uAuxF::Min(100, (was && v[cur] >= 0 ? v[cur] * 10 : 0) + k - 48);
        typing = uAuxF::Yes;
      }
    }
  }
}

// --------------------------------------------------------------- K: one planet
// what the automatic does on this planet and what stays as you say; Yes = something was changed
Bool AskWants(i16 id, i16 x, i16 y) {
  // 1.0.39: also the way to tax (rows 6 and 7): one window for all, the same on page 1 of Alt-R and at the planet
  constexpr int BW = 396, BH = 200, WN = 6, WC = 7;
  static const char* const Name[8] = {"", "Factories", "Mines", "Defense posts", "Tax natives", "Tax colonists", "Way to tax natives", "Way to tax colonists"};
  static const i8 Next[5] = {4, 0, 1, 2, 3}, Prev[5] = {1, 2, 3, 4, 0};      // 0 = automatic, 4 growth+, 3 growth, 2 max MC, 1 MC now
  i8 before[9];
  for (i16 k = 1; k <= 8; ++k) before[k] = uManager::pv.MF.own[k][id];
  i16 autoWay[2];                                          // what the automatic takes now
  {
    uManager::TPlan q;
    const i8 a = before[1], c = before[5];
    uManager::pv.MF.own[1][id] = uManager::pv.MF.own[5][id] = 0;
    uManager::PlanOne(id, q);
    uManager::pv.MF.own[1][id] = a;
    uManager::pv.MF.own[5][id] = c;
    autoWay[0] = q.nat ? q.way : -1;
    autoWay[1] = q.cway;
  }
  uVPAData::PRec* p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[id];
  i16 v[6], now[6], most[6];
  Bool keep = uManager::pv.MF.keep[id];
  const Bool nat = p->Nrace > 0 && p->Nrace != 5 && p->natives > 0 && p->Ntax >= 0;
  now[wFac] = p->factories; now[wMin] = p->mines; now[wDef] = p->defense; now[wNat] = uAuxF::Max(p->Ntax, 0); now[wCol] = p->Ctax;
  most[wFac] = uVPAData::MaxPlanetStruct(p, 100); most[wMin] = uVPAData::MaxPlanetStruct(p, 200); most[wDef] = uVPAData::MaxPlanetStruct(p, 50);
  most[wNat] = most[wCol] = 100;
  for (i16 w = 1; w <= 5; ++w) v[w] = Want(id, w);
  auto str = [](const std::string& a) { return rt::PStr<255>(rt::SV(a.data(), (i32)a.size())); };
  auto num = [&](i16 n) { return str(std::to_string(n)); };
  i16 cur = 1;
  Bool typing = uAuxF::No;
  while (true) {
    uMouse::LockScreen();
    uScreen::Clear(x, y, x + BW, y + BH);
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::SetWriteMode(uptcgraph::NormalPut);
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::Rectangle(x, y, x + BW, y + BH);
    T(x + 8, y + 8, uptcgraph::White, rt::copy(rt::cat(rt::sv(num(id)), rt::lit(" "), rt::sv(uVPAData::PlName(id, uAuxF::No))), 1, 28));
    if (!uManager::pv.MF.rules.auto_) TR(x + BW - 8, y + 8, uptcgraph::Yellow, rt::PStr<255>(rt::lit("all manual")));
    else if (keep) TR(x + BW - 8, y + 8, uptcgraph::Yellow, rt::PStr<255>(rt::lit("by hand")));
    else TR(x + BW - 8, y + 8, uptcgraph::LightGreen, rt::PStr<255>(rt::lit("automatic")));
    TR(x + 176, y + 24, uptcgraph::LightGray, rt::PStr<255>(rt::lit("now")));
    TR(x + 216, y + 24, uptcgraph::LightGray, rt::PStr<255>(rt::lit("max")));
    T(x + 232, y + 24, uptcgraph::LightGray, rt::PStr<255>(rt::lit("shall be")));
    for (i16 w = 1; w <= 5; ++w) {
      const i16 ly = y + 24 + w * 14;
      if (w == cur) {
        uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Blue);
        uptcgraph::Bar(x + 4, ly - 3, x + BW - 4, ly + 9);
      }
      const u8 c_ = w == wNat && !nat ? uptcgraph::DarkGray : keep ? uptcgraph::LightGray : uptcgraph::White;
      T(x + 8, ly, c_, str(Name[w]));
      if (w == wNat && !nat) {
        T(x + 232, ly, c_, rt::PStr<255>(rt::lit("no natives")));
        continue;
      }
      TR(x + 176, ly, c_, num(now[w]));
      TR(x + 216, ly, c_, num(most[w]));
      if (keep || v[w] == WStay) T(x + 232, ly, uptcgraph::Yellow, rt::PStr<255>(rt::lit("as it is")));
      else if (v[w] == WAuto) T(x + 232, ly, uptcgraph::LightGreen, rt::PStr<255>(rt::lit("automatic")));
      else if (v[w] == WAll) T(x + 232, ly, uptcgraph::Yellow, rt::PStr<255>(rt::lit("all")));
      else T(x + 232, ly, uptcgraph::Yellow, str(std::to_string(v[w]) + (w > 3 ? "%" : "") + (typing && w == cur ? "_" : "")));
    }
    for (i16 w = WN; w <= WC; ++w) {
      const i16 ly = y + 24 + w * 14;
      if (w == cur) {
        uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Blue);
        uptcgraph::Bar(x + 4, ly - 3, x + BW - 4, ly + 9);
      }
      const i16 own = uManager::pv.MF.own[w == WN ? 1 : 5][id], a = autoWay[w - WN];
      const Bool idle = (w == WN && !nat) || keep || v[w == WN ? wNat : wCol] != WAuto;      // the tax is fixed
      T(x + 8, ly, idle ? uptcgraph::DarkGray : uptcgraph::White, str(Name[w]));
      if (w == WN && !nat) T(x + 232, ly, uptcgraph::DarkGray, rt::PStr<255>(rt::lit("no natives")));
      else if (idle) T(x + 232, ly, uptcgraph::DarkGray, rt::PStr<255>(rt::lit("tax is fixed")));
      else if (own > 0) T(x + 232, ly, uptcgraph::Yellow, rt::PStr<255>(rt::sv(WayShort[own - 1])));
      else {
        T(x + 232, ly, uptcgraph::LightGreen, rt::PStr<255>(rt::lit("automatic")));
        if (a >= 0) T(x + 312, ly, uptcgraph::LightGray, rt::PStr<255>(rt::sv(WayShort[a])));
      }
    }
    Keys(x + 8, y + 142, rt::PStr<255>(rt::lit("0-9 \033\032")), rt::PStr<255>(rt::lit("change")));
    Keys(x + 136, y + 142, rt::PStr<255>(rt::lit("A")), rt::PStr<255>(rt::lit("automatic")));
    Keys(x + 256, y + 142, rt::PStr<255>(rt::lit("S")), rt::PStr<255>(rt::lit("stays as it is")));
    Keys(x + 8, y + 156, rt::PStr<255>(rt::lit("M")), rt::PStr<255>(rt::lit("maximum")));
    Keys(x + 136, y + 156, rt::PStr<255>(rt::lit("K")), rt::PStr<255>(rt::lit("all by hand")));
    Keys(x + 256, y + 156, rt::PStr<255>(rt::lit("T")), rt::PStr<255>(rt::lit("more tax rules")));
    T(x + 8, y + 180, uptcgraph::LightGreen, rt::PStr<255>(rt::lit("Enter")));
    T(x + 56, y + 180, uptcgraph::LightGray, rt::PStr<255>(rt::lit("take it, for all turns")));
    Keys(x + 256, y + 180, rt::PStr<255>(rt::lit("Esc")), rt::PStr<255>(rt::lit("no change")));
    uMouse::UnlockScreen();
    const u16 k = uKeyboard::ReadKey();
    const Bool was = typing;
    typing = uAuxF::No;
    auto set = [&](i16 n) {
      if (cur == wNat && !nat) return;
      if (keep) {                                  // one value set: the others go on as they are
        keep = uAuxF::No;
        for (i16 w = 1; w <= 5; ++w) v[w] = WStay;
      }
      v[cur] = n;
    };
    auto way = [&](i16 n) {                                // a way set here: the tax itself is automatic then
      if (cur == WN && !nat) return;
      const i16 tax = cur == WN ? wNat : wCol;
      if (keep) {
        keep = uAuxF::No;
        for (i16 w = 1; w <= 5; ++w) v[w] = WStay;
      }
      v[tax] = WAuto;
      uManager::pv.MF.own[cur == WN ? 1 : 5][id] = (i8)n;
    };
    if (cur >= WN) {
      const i8 o = uAuxF::Max(0, uAuxF::Min(4, uManager::pv.MF.own[cur == WN ? 1 : 5][id]));
      const Bool idle = keep || v[cur == WN ? wNat : wCol] != WAuto;
      if (k == 19712 || k == 19200) {
        way(idle ? o : k == 19712 ? Next[o] : Prev[o]);
        continue;
      }
      if (k == 97 || k == 65 || k == 21248 || k == 8) {
        way(0);
        continue;
      }
      if (k == 115 || k == 83 || (k >= 48 && k <= 57)) {
        continue;
      }
    }
    const i16 val = cur > 5 ? 0 : keep || v[cur] == WAuto || v[cur] == WStay ? now[cur] : v[cur] == WAll ? most[cur] : v[cur];
    switch (k) {
    case 27:
      for (i16 n = 1; n <= 8; ++n) uManager::pv.MF.own[n][id] = before[n];
      return uAuxF::No;
    case 116: case 84: AskTaxRules(id, uAuxF::Max(4, x - 8), y); break;
    case 13: {
      Bool chg = keep != (Bool)uManager::pv.MF.keep[id];
      for (i16 n = 1; n <= 8; ++n) chg = chg || uManager::pv.MF.own[n][id] != before[n];
      uManager::pv.MF.keep[id] = keep;
      for (i16 w = 1; w <= 5; ++w) {
        const i16 n = keep ? (i16)WAuto : v[w];
        if (n != Want(id, w)) chg = uAuxF::Yes;
        SetWant(id, w, n);
      }
      return chg;
    }
    case 18432: cur = cur > 1 ? cur - 1 : WC; break;
    case 20480: case 9: cur = cur < WC ? cur + 1 : 1; break;
    case 19200: set(uAuxF::Max(0, val - 1)); break;
    case 19712: set(uAuxF::Min(cur > 3 ? 100 : 999, val + 1)); break;
    case 8: if (was && v[cur] >= 10) { v[cur] /= 10; typing = uAuxF::Yes; } else set(WAuto); break;
    case 97: case 65: case 21248: set(WAuto); break;
    case 115: case 83: set(WStay); break;
    case 109: case 77: if (cur <= 3) set(WAll); break;
    case 107: case 75:
      keep = !keep;
      for (i16 w = 1; w <= 5; ++w) v[w] = WAuto;
      break;
    default:
      if (k >= 48 && k <= 57) {
        const i32 n = (was && v[cur] >= 0 ? v[cur] * 10 : 0) + k - 48;
        set(uAuxF::Min((i16)uAuxF::MinL(n, 999), cur > 3 ? 100 : 999));
        typing = uAuxF::Yes;
      }
    }
  }
}

// K on the planet screen: sets the values and carries them out at once
// for the planet screen: the way natives are taxed here; own = set for this planet.  Empty = no natives, or nothing is planned
rt::PStr<255> MgrWay(i16 pid, Bool& own) {
  own = uAuxF::No;
  if (pid < 1 || pid > uVPAData::NUM_PLANETS || uVPAData::v.turn != uVPAData::c.today || uVPAData::v.SimActive || uVPAData::c.Race[uVPAData::v.player] == 12 || !uManager::MgrOn() || !uManager::OwnPlanet(pid)) {
    return rt::PStr<255>(rt::lit(""));
  }
  if (uManager::pv.MF.keep[pid] || !uManager::pv.MF.rules.auto_) {
    return rt::PStr<255>(rt::lit("by hand"));
  }
  if (!uManager::pv.MF.rules.nTax) {
    return rt::PStr<255>(rt::lit(""));
  }
  uManager::TPlan q;
  uManager::PlanOne(pid, q);
  own = q.nown;
  return q.nat ? rt::PStr<255>(rt::sv(WayShort[q.way])) : rt::PStr<255>(rt::lit(""));
}
void MgrEdit(i16 pid) {
  uVPAData::CloneKeep keep;
  if ((pid < 1 || pid > uVPAData::NUM_PLANETS) || uVPAData::SimBlock() || uVPAData::c.Race[uVPAData::v.player] == 12) {
    return;
  }
  uManager::LoadF();
  if (!uManager::OwnPlanet(pid)) {
    return;
  }
  uMouse::c.MouseDisabled = true;
  const Bool chg = AskWants(pid, uAuxF::Max(4, uScreen::SCX - 198), 130);
  uMouse::c.MouseDisabled = false;
  if (!chg) {
    return;
  }
  if (!uManager::pv.MF.keep[pid]) {
    uManager::TPlan q;
    uManager::pv.ByK = uAuxF::Yes;
    uManager::pv.Take[pid] = uAuxF::Yes;
    uManager::PlanOne(pid, q);
    q.sel = uManager::Open_(q);
    ApplyStart();
    ApplyPlan(q);
    uManager::pv.ByK = uAuxF::No;
    uManager::pv.Take[pid] = uAuxF::No;
    uVPAData::v.GSOP[1] = 0;
  }
  uManager::SaveF();
}

// --------------------------------------------------------------- map layer R
// 4.1.83: what was changed in this turn; yellow = by the player
void MgrDrawLayer() {
  i16 i;
  i16 xx;
  i16 yy;
  Bool mgr;
  rt::PStr<40> s;
  if (((uVPAData::v.TTurn == nullptr || rt::nn(uVPAData::v.TTurn)->data == nullptr) || uVPAData::v.turn != uVPAData::c.today) || uVPAData::v.SimActive) {
    return;
  }
  if (uVPAData::c.Race[uVPAData::v.player] == 12) {
    return;
  }
  uManager::LoadF();
  if (uManager::pv.MF.baseTurn != uVPAData::c.today) {
    return;
  }
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
  for (rt::Up f48(i, 1, uVPAData::NUM_PLANETS); f48.go; f48.next()) {
    if (uManager::OwnPlanet(i) && uManager::pv.MF.baseN[i] >= 0 && uManager::pv.MF.baseF[i] >= 0) {
      {
        auto& w26 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[i]));
        s.len = 0;
        if (w26.Nrace > 0 && w26.Ntax >= 0 && w26.Ntax != uManager::pv.MF.baseN[i]) {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" "), rt::sv(uStrF::NStr0(uManager::pv.MF.baseN[i])), rt::lit(">"), rt::sv(uStrF::NStr0(w26.Ntax)), rt::lit("%")));
        }
        if (w26.Ctax != uManager::pv.MF.baseC[i]) {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" c"), rt::sv(uStrF::NStr0(uManager::pv.MF.baseC[i])), rt::lit(">"), rt::sv(uStrF::NStr0(w26.Ctax)), rt::lit("%")));
        }
        if (w26.factories > uManager::pv.MF.baseF[i]) {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" f"), rt::sv(uStrF::NStr0(w26.factories - uManager::pv.MF.baseF[i]))));
        }
        if (w26.mines > uManager::pv.MF.baseM[i]) {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" m"), rt::sv(uStrF::NStr0(w26.mines - uManager::pv.MF.baseM[i]))));
        }
        if (w26.defense > uManager::pv.MF.baseD[i]) {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" d"), rt::sv(uStrF::NStr0(w26.defense - uManager::pv.MF.baseD[i]))));
        }
        if (rt::empty(s)) {
          continue;
        }
        mgr = uManager::pv.MF.setTurn == uVPAData::c.today && uAuxF::Max(w26.Ntax, 0) == uManager::pv.MF.setN[i] && w26.Ctax == uManager::pv.MF.setC[i] && (uManager::pv.MF.setF[i] < 0 || (w26.factories == uManager::pv.MF.setF[i] && w26.mines == uManager::pv.MF.setM[i] && w26.defense == uManager::pv.MF.setD[i]));
        if (uScreen::Abs2Scr(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][1], rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][2], xx, yy)) {
          if (mgr) {
            uptcgraph::SetColor(uptcgraph::LightGreen);
          } else {
            uptcgraph::SetColor(uptcgraph::Yellow);
          }
          uptcgraph::Circle(xx, yy, 6);
          if (uScreen::c.ratioN >= uScreen::PNRatio) {
            uptcgraph::SetTextStyle(uptcgraph::SmallFont, uptcgraph::HorizDir, 4);
            uptcgraph::OutTextXY(xx + 9, yy - 4, rt::copy(rt::sv(s), 2, 39));
            uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
          }
        }
      }
    }
  }
}

void init_() {
}

void fini_() {
}
void reset_() {
  rt::reinit(c);
  rt::reinit(pv);
  rt::reinit(pc);
}
}}
