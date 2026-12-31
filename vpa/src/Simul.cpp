// Part of GodPlanets. First version translated from vpa64/src/vpa/simul.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include <algorithm>
#include <cmath>
#include "Simul.h"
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
#include "AiHints.h"
#include "NuRules.h"
#include "VPA3.h"
#include "VPA4.h"
#include "VPACC.h"
#include "VPAData.h"
#include "VPAExit.h"
#include "VPAInit.h"
namespace GodPlanet {
namespace uSimul {
V_ v;
struct TSimT;
struct TGlob;
struct TowNote_e;
struct TRow;
struct HostStep_tEnd_e;
constexpr int SimMax = 99;
constexpr int SimVer = 3;
constexpr int NoRisk = -1;
constexpr int HelpSimPage = 22;
constexpr int MaxNote = 500;
constexpr int MaxRows = 4000;
using PRisk = uVPAData::SimRiskArr*;
#pragma pack(push,1)
struct TSimT {
  uVPAData::TurnData* S, *E;
  uVPAData::SimRiskArr* R;
};
#pragma pack(pop)
static_assert(sizeof(TSimT)==24);
using TPtrArr = rt::Arr<void*,0,4095>;
using PPtrArr = uSimul::TPtrArr*;
using TBoolS = rt::Arr<Bool,1,2047>;
using TBoolP = rt::Arr<Bool,1,2047>;
#pragma pack(push,1)
struct TGlob {
  uVPAData::TurnData* data;
  i16 tendturn, today_, turn_;
  uVPAData::TRec* tturn, *tprev;
  uVPAData::PRec* lplan_;
  uVPAData::BRec* lbase_;
  uVPAData::SRec* lship_;
  i16 ltype_, lock_;
};
#pragma pack(pop)
static_assert(sizeof(TGlob)==58);
using TNote = rt::PStr<32>;
#pragma pack(push,1)
struct TowNote_e {
  i16 t, id;
  u8 c_;
  rt::PStr<32> s;
};
#pragma pack(pop)
static_assert(sizeof(TowNote_e)==38);
#pragma pack(push,1)
struct TRow {
  u8 kind;
  i16 id;
  i32 score;
  Bool orders;
  Bool sel;
  u8 part;                           // 1.0.36: 1 plan, 2 proposals of the AI, 3 changes
  rt::PStr<250> txt;
};
#pragma pack(pop)
using TRows = rt::Arr<uSimul::TRow,1,4000>;
#pragma pack(push,1)
struct HostStep_tEnd_e {
  i16 x, y, warp, wx, wy;
};
#pragma pack(pop)
static_assert(sizeof(HostStep_tEnd_e)==10);
void Log(const rt::PStr<255>& s);
rt::PStr<255> IIFS(Bool b, const rt::PStr<255>& a1, const rt::PStr<255>& a2);
Bool SameFC(const uVPAData::fcstr& a, const uVPAData::fcstr& b);
rt::PStr<255> ShipName(uVPAData::SRec* s);
rt::PStr<255> PlName(i16 p);
rt::PStr<255> SimFileName(i16 tno);
Bool FileThere(const rt::PStr<255>& fn);
i16 PlanetAt(uVPAData::TurnData* d, i16 x, i16 y);
i16 WellPlanet(uVPAData::TurnData* d, i16 x, i16 y);
i16 MyRaceRow();
uVPAData::TurnData* CopyTD(uVPAData::TurnData* src);
void FreeTD(uVPAData::TurnData*& p);
void FreeRisk(uVPAData::SimRiskArr*& r);
i32 HashTD(uVPAData::TurnData* p);
void WrPtrs(rt::File& f, void* arr, i16 lo, i16 hi, u16 size);
Bool RdPtrs(rt::File& f, void* arr, i16 lo, i16 hi, u16 size);
void WrTD(rt::File& f, uVPAData::TurnData* p);
Bool RdBasesOld(rt::File& f, void* arr);
uVPAData::TurnData* RdTD(rt::File& f);
void TakeRealExtras(uVPAData::TurnData* p);
void SaveDB(i16 tno, i16 n, i16 dirty, rt::Open<uSimul::TSimT> arr);
Bool LoadDB(i16 tno, rt::Open<uSimul::TSimT> arr, i16 maxn, i16& n, i16& dirty);
void SaveGlob(uSimul::TGlob& g);
void RestGlob(const uSimul::TGlob& g);
void UseData(uVPAData::TurnData* p, i16 tno);
uVPAData::fcstr RandFC();
void MoveBy(i16& x, i16& y, i16 heading, i16 warp);
Bool NuPlanetImmune(i16 hull);
void RateFights(uVPAData::TurnData* w, uVPAData::SimRiskArr* r);
void LayMines(uVPAData::TurnData* src, uVPAData::TurnData* w);
void BaseOrders(uVPAData::TurnData* w);
void BuildShips(uVPAData::TurnData* w, i16 tno);
Bool ForeignHeld(i16 i, i16& px, i16& py);
void ForeignMoveD(uVPAData::TurnData* w, i16 i, i16& x, i16& y, i16& dx, i16& dy);
void ForeignMove(uVPAData::TurnData* w, i16 i, i16& x, i16& y);
void NoteTow(i16 tno, i16 id, u8 c_, const rt::PStr<32>& s, const rt::PStr<255>& long_);
void ClearNotes(i16 tno);
Bool IntMission(i16 m);
uVPAData::TurnData* HostStep(uVPAData::TurnData* src, i16 tno, uVPAData::SimRiskArr* risk);
Bool Pay(uVPAData::PRec* p, i32 mc, i32 tno, i32 d, i32 m);
Bool ShipOrdersDiffer(uVPAData::SRec* a, uVPAData::SRec* b);
Bool PlanOrdersDiffer(uVPAData::PRec* a, uVPAData::PRec* b, uVPAData::BRec* ba, uVPAData::BRec* bb);
i32 ShipF(uVPAData::SRec* s, i16 k);
i32 ShipAll(uVPAData::SRec* s, i16 k);
void ShipAdd(uVPAData::SRec* s, i16 k, i32 v_);
i32 PlanF(uVPAData::PRec* p, i16 k);
void PlanAdd(uVPAData::PRec* p, i16 k, i32 v_);
i32 FreeRoom(uVPAData::SRec* s, i16 k);
void Touch(uVPAData::xtype xt, i16 n);
void ApplyOrders(uVPAData::TurnData* a0, uVPAData::TurnData* b0, uVPAData::TurnData* d0, i16 tno);
void SetDis(i16 k);
Bool SimBDis(i16 id, uVPAData::BRec& b);
void Compute(i16 j);
void Ensure(i16 k);
void NoteEdits();
void LeaveData();
void SaveSim();
void SimLeaveNow();
void SimSaveNow();
void Redraw();
void Show(i16 k);
void SimDrawMap();
void Busy();
void AddRow(u8 kind, i16 id, i32 score, Bool orders, const rt::PStr<255>& txt);
rt::PStr<255> Sgn(i32 v_);
void BuildRows();
void BuildChanges(uVPAData::TurnData* now, uVPAData::TurnData* old, i16 first);
void DoTakeover(Bool all);
#pragma pack(push,1)
struct PV {
  rt::Arr<uSimul::TSimT,1,99> ST;
  i16 SimN;
  i16 SimDirty;
  i16 SimT0;
  uSimul::TSimT PV;
  Bool PVHave;
  uVPAData::TurnData* RealData;
  uVPAData::TurnData* RealStart;
  rt::Arr<rt::Arr<u8,0,256>,0,2> RealChg;
  Bool RealDataChg;
  i32 RealHash;
  uVPAData::PDArr* PDisReal;
  uVPAData::BDArr* BDisReal;
  Bool SimReady;
  rt::Arr<rt::PStr<78>,1,300> SimLog;
  i16 SimLogN;
  Bool UseSel;
  uSimul::TBoolS* SelS;
  uSimul::TBoolP* SelP;
  Bool Takeover;
  i16 SimTookS;
  i16 SimTookP;
  rt::Arr<uSimul::TowNote_e,1,500> TowNote;
  i16 TowNoteN;
  uSimul::TRows* Rows;
  i16 NRows;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  rt::PStr<8> SimTag = rt::PStr<8>(rt::lit("VPA64SIM"));
  i16 SimBPl = 0;
  rt::Arr<rt::PStr<9>,1,7> FName = {{rt::PStr<9>(rt::lit("fuel")), rt::PStr<9>(rt::lit("tritanium")), rt::PStr<9>(rt::lit("duranium")), rt::PStr<9>(rt::lit("molybden")), 
        rt::PStr<9>(rt::lit("supplies")), rt::PStr<9>(rt::lit("clans")), rt::PStr<9>(rt::lit("MC"))}};
};
#pragma pack(pop)
static PC pc;

// objects with orders taken over
// ---------------------------------------------------------------------
// helpers
void Log(const rt::PStr<255>& s) {
  if (uSimul::pv.SimLogN < 300) {
    ++uSimul::pv.SimLogN;
    rt::sassign(uSimul::pv.SimLog[uSimul::pv.SimLogN], rt::sv(rt::copy(rt::sv(s), 1, 78)));
  }
}

rt::PStr<255> IIFS(Bool b, const rt::PStr<255>& a1, const rt::PStr<255>& a2) {
  rt::PStr<255> IIFS_r;
  if (b) {
    rt::sassign(IIFS_r, rt::sv(a1));
  } else {
    rt::sassign(IIFS_r, rt::sv(a2));
  }
  return IIFS_r;
}

Bool SameFC(const uVPAData::fcstr& a, const uVPAData::fcstr& b) {
  Bool SameFC_r;
  SameFC_r = a[1] == b[1] && a[2] == b[2] && a[3] == b[3];
  return SameFC_r;
}

rt::PStr<255> ShipName(uVPAData::SRec* s) {
  rt::PStr<20> n;
  i16 i;
  rt::PStr<255> ShipName_r;
  n.len = 0;
  if (s != nullptr) {
    for (rt::Up f1(i, 1, 20); f1.go; f1.next()) {
      if (rt::in(rt::nn(s)->name[i], {{' ','~'}})) {
        rt::sassign(n, rt::cat(rt::sv(n), rt::chs(rt::nn(s)->name[i])));
      }
    }
  }
  while (!rt::empty(n) && n[n.len] == ' ') {
    rt::del(n, n.len, 1);
  }
  if (s != nullptr && uVPA2::HiddenName(rt::PStr<255>(rt::sv(n))) && s->hull >= 1 && s->hull <= uVPAData::NUM_HULLS) {      // 1.0.52
    return uVPA2::HullTitle(s->hull);
  }
  rt::sassign(ShipName_r, rt::sv(n));
  return ShipName_r;
}

rt::PStr<255> PlName(i16 p) {
  rt::PStr<20> n;
  i16 i;
  rt::PStr<255> PlName_r;
  n.len = 0;
  if (uVPAData::v.PlanName != nullptr && p >= 1 && p <= uVPAData::NUM_PLANETS) {
    for (rt::Up f2(i, 1, 20); f2.go; f2.next()) {
      if (rt::in((*rt::nn(uVPAData::v.PlanName))[p][i], {{' ','~'}})) {
        rt::sassign(n, rt::cat(rt::sv(n), rt::chs((*rt::nn(uVPAData::v.PlanName))[p][i])));
      }
    }
  }
  while (!rt::empty(n) && n[n.len] == ' ') {
    rt::del(n, n.len, 1);
  }
  rt::sassign(PlName_r, rt::sv(n));
  return PlName_r;
}

rt::PStr<255> SimFileName(i16 tno) {
  rt::PStr<5> s;
  rt::PStr<255> SimFileName_r;
  rt::str(rt::fi(tno), s);
  while (s.len < 3) {
    rt::sassign(s, rt::cat(rt::lit("0"), rt::sv(s)));
  }
  rt::sassign(SimFileName_r, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64SIM"), rt::sv(uVPAData::v.plstr), rt::lit("_"), rt::sv(s), rt::lit(".DB")));
  return SimFileName_r;
}

Bool FileThere(const rt::PStr<255>& fn) {
  rt::File f;
  Bool FileThere_r;
  if (rt::ioresult() != 0) {
    ;
  }
  rt::assign(f, rt::sv(fn));
  rt::filemode = 64;
  rt::reset(f, 1);
  rt::filemode = 66;
  FileThere_r = rt::ioresult() == 0;
  rt::close(f);
  if (rt::ioresult() != 0) {
    ;
  }
  return FileThere_r;
}

// the planet at a place (of the given data)
i16 PlanetAt(uVPAData::TurnData* d, i16 x, i16 y) {
  i16 i;
  i16 PlanetAt_r;
  PlanetAt_r = 0;
  {
    auto& w1 = (*rt::nn(d));
    for (rt::Up f3(i, 1, uVPAData::NUM_PLANETS); f3.go; f3.next()) {
      if (w1.xyplan[i][1] == x && w1.xyplan[i][2] == y && x != -1) {
        PlanetAt_r = i;
        return PlanetAt_r;
      }
    }
  }
  return PlanetAt_r;
}

// a planet within 3 ly (its gravity well)
i16 WellPlanet(uVPAData::TurnData* d, i16 x, i16 y) {
  i16 i;
  i16 WellPlanet_r;
  WellPlanet_r = 0;
  {
    auto& w2 = (*rt::nn(d));
    for (rt::Up f4(i, 1, uVPAData::NUM_PLANETS); f4.go; f4.next()) {
      if (w2.xyplan[i][1] != -1 && rt::abs64(w2.xyplan[i][1] - x) <= 3 && rt::abs64(w2.xyplan[i][2] - y) <= 3 && rt::fsqr(1.0f * (float)(w2.xyplan[i][1] - x)) + rt::fsqr(1.0f * (float)(w2.xyplan[i][2] - y)) <= 9.0f) {
        WellPlanet_r = i;
        return WellPlanet_r;
      }
    }
  }
  return WellPlanet_r;
}

i16 MyRaceRow() {
  i16 MyRaceRow_r;
  if (uVPAData::c.TrueHullByRace) {
    MyRaceRow_r = uVPAData::c.Race[uVPAData::v.player];
  } else {
    MyRaceRow_r = uVPAData::v.player;
  }
  return MyRaceRow_r;
}

// ---------------------------------------------------------------------
// turn data: copy, free, hash, file
uVPAData::TurnData* CopyTD(uVPAData::TurnData* src) {
  uVPAData::TurnData* d;
  i16 i;
  uVPAData::TurnData* CopyTD_r;
  CopyTD_r = nullptr;
  if (src == nullptr) {
    return CopyTD_r;
  }
  rt::new_(d);
  (*rt::nn(d)) = (*rt::nn(src));
  {
    auto& w3 = (*rt::nn(d));
    for (rt::Up f5(i, 1, uVPAData::NUM_PLANETS); f5.go; f5.next()) {
      if (w3.planet[i] != nullptr) {
        rt::new_(w3.planet[i]);
        (*rt::nn(w3.planet[i])) = (*rt::nn(rt::nn(src)->planet[i]));
      }
      if (w3.base[i] != nullptr) {
        rt::new_(w3.base[i]);
        (*rt::nn(w3.base[i])) = (*rt::nn(rt::nn(src)->base[i]));
      }
    }
    for (rt::Up f6(i, 1, uVPAData::NUM_SHIPS); f6.go; f6.next()) {
      if (w3.ship[i] != nullptr) {
        rt::new_(w3.ship[i]);
        (*rt::nn(w3.ship[i])) = (*rt::nn(rt::nn(src)->ship[i]));
      }
    }
    for (rt::Up f7(i, 1, uVPAData::NUM_MINES); f7.go; f7.next()) {
      if (w3.mines[i] != nullptr) {
        rt::new_(w3.mines[i]);
        (*rt::nn(w3.mines[i])) = (*rt::nn(rt::nn(src)->mines[i]));
      }
    }
    for (rt::Up f8(i, 1, 50); f8.go; f8.next()) {
      if (w3.ion[i] != nullptr) {
        rt::new_(w3.ion[i]);
        (*rt::nn(w3.ion[i])) = (*rt::nn(rt::nn(src)->ion[i]));
      }
    }
    for (rt::Up f9(i, 0, 199); f9.go; f9.next()) {
      if (w3.worm[i] != nullptr) {
        rt::new_(w3.worm[i]);
        (*rt::nn(w3.worm[i])) = (*rt::nn(rt::nn(src)->worm[i]));
      }
    }
    for (rt::Up f10(i, 1, 100); f10.go; f10.next()) {
      if (w3.ufo[i] != nullptr) {
        rt::new_(w3.ufo[i]);
        (*rt::nn(w3.ufo[i])) = (*rt::nn(rt::nn(src)->ufo[i]));
      }
    }
    if (w3.mark != nullptr && w3.nmark > 0) {
      rt::getmem(w3.mark, w3.nmark * (int)sizeof(uVPAData::MapMark));
      rt::move((rt::nn(src)->mark), w3.mark, w3.nmark * (int)sizeof(uVPAData::MapMark));
    } else {
      w3.mark = nullptr;
      w3.nmark = 0;
    }
    if (w3.mtext != nullptr && w3.mtsize > 0) {
      rt::getmem(w3.mtext, w3.mtsize);
      rt::move((rt::nn(src)->mtext), w3.mtext, w3.mtsize);
    } else {
      w3.mtext = nullptr;
      w3.mtsize = 0;
    }
    if (w3.shipexp != nullptr) {
      rt::new_(w3.shipexp);
      (*rt::nn(w3.shipexp)) = (*rt::nn(rt::nn(src)->shipexp));
    }
    if (w3.planetexp != nullptr) {
      rt::new_(w3.planetexp);
      (*rt::nn(w3.planetexp)) = (*rt::nn(rt::nn(src)->planetexp));
    }
    if (w3.buildQ != nullptr) {
      rt::new_(w3.buildQ);
      (*rt::nn(w3.buildQ)) = (*rt::nn(rt::nn(src)->buildQ));
    }
    if (w3.repair != nullptr && w3.repnum > 0) {
      // 4.1.71
      rt::getmem(w3.repair, (i32)w3.repnum * (int)sizeof(uVPAData::RepairRec));
      rt::move((rt::nn(src)->repair), w3.repair, (i32)w3.repnum * (int)sizeof(uVPAData::RepairRec));
    } else {
      w3.repair = nullptr;
      w3.repnum = 0;
    }
    w3.passage = nullptr;                                  // 1.0.31: not needed in the simulation
    w3.passnum = 0;
  }
  CopyTD_r = d;
  return CopyTD_r;
}

void FreeTD(uVPAData::TurnData*& p) {
  i16 i;
  if (p == nullptr) {
    return;
  }
  {
    auto& w4 = (*rt::nn(p));
    for (rt::Up f11(i, 1, uVPAData::NUM_PLANETS); f11.go; f11.next()) {
      if (w4.planet[i] != nullptr) {
        rt::freemem((void*)w4.planet[i]);
      }
      if (w4.base[i] != nullptr) {
        rt::freemem((void*)w4.base[i]);
      }
    }
    for (rt::Up f12(i, 1, uVPAData::NUM_SHIPS); f12.go; f12.next()) {
      if (w4.ship[i] != nullptr) {
        rt::freemem((void*)w4.ship[i]);
      }
    }
    for (rt::Up f13(i, 1, uVPAData::NUM_MINES); f13.go; f13.next()) {
      if (w4.mines[i] != nullptr) {
        rt::freemem((void*)w4.mines[i]);
      }
    }
    for (rt::Up f14(i, 1, 50); f14.go; f14.next()) {
      if (w4.ion[i] != nullptr) {
        rt::freemem((void*)w4.ion[i]);
      }
    }
    for (rt::Up f15(i, 0, 199); f15.go; f15.next()) {
      if (w4.worm[i] != nullptr) {
        rt::freemem((void*)w4.worm[i]);
      }
    }
    for (rt::Up f16(i, 1, 100); f16.go; f16.next()) {
      if (w4.ufo[i] != nullptr) {
        rt::freemem((void*)w4.ufo[i]);
      }
    }
    if (w4.mark != nullptr) {
      rt::freemem((void*)w4.mark);
    }
    if (w4.mtext != nullptr) {
      rt::freemem((void*)w4.mtext);
    }
    if (w4.shipexp != nullptr) {
      rt::freemem((void*)w4.shipexp);
    }
    if (w4.planetexp != nullptr) {
      rt::freemem((void*)w4.planetexp);
    }
    if (w4.buildQ != nullptr) {
      rt::freemem((void*)w4.buildQ);
    }
    if (w4.repair != nullptr) {
      rt::freemem((void*)w4.repair);
    }
  }
  rt::freemem((void*)p);
  p = nullptr;
}

void FreeRisk(uVPAData::SimRiskArr*& r) {
  if (r != nullptr) {
    rt::freemem((void*)r);
  }
  r = nullptr;
}

// the own objects, to see whether the real turn was changed
struct HashTD_F {
  uVPAData::TurnData* p;
  i32 h;
  i16 i;
  i32 HashTD_r;
  void Add(void* buf, i16 n) {
    i16 k;
    for (rt::Up f17(k, 0, n - 1); f17.go; f17.next()) {
      h = rt::shls(h, 5) ^ rt::shrs(h, 27) ^ (*(rt::Arr<u8,0,999>*)buf)[k];
    }
  }
  i32 run() {
    h = 0;
    {
      auto& w5 = (*rt::nn(p));
      for (rt::Up f18(i, 1, uVPAData::NUM_SHIPS); f18.go; f18.next()) {
        if (w5.ship[i] != nullptr && rt::nn(w5.ship[i])->owner == uVPAData::v.player) {
          Add((void*)&i, 2);
          Add((void*)(w5.ship[i]), (int)sizeof(uVPAData::SRec));
        }
      }
      for (rt::Up f19(i, 1, uVPAData::NUM_PLANETS); f19.go; f19.next()) {
        if (w5.planet[i] != nullptr && rt::nn(w5.planet[i])->owner == uVPAData::v.player) {
          Add((void*)&i, 2);
          Add((void*)(w5.planet[i]), (int)sizeof(uVPAData::PRec));
        }
        if (w5.base[i] != nullptr && rt::nn(w5.base[i])->owner == uVPAData::v.player) {
          Add((void*)&i, 2);
          Add((void*)(w5.base[i]), (int)sizeof(uVPAData::BRec));
        }
      }
    }
    HashTD_r = h;
    return HashTD_r;
  }
};
i32 HashTD(uVPAData::TurnData* p) {
  HashTD_F f_{p};
  return f_.run();
}

void WrPtrs(rt::File& f, void* arr, i16 lo, i16 hi, u16 size) {
  uSimul::TPtrArr* a;
  i16 i;
  i16 n;
  a = (uSimul::TPtrArr*)arr;
  n = 0;
  for (rt::Up f20(i, lo, hi); f20.go; f20.next()) {
    if ((*rt::nn(a))[i - lo] != nullptr) {
      ++n;
    }
  }
  rt::blockwrite(f, &n, 2);
  for (rt::Up f21(i, lo, hi); f21.go; f21.next()) {
    if ((*rt::nn(a))[i - lo] != nullptr) {
      rt::blockwrite(f, &i, 2);
      rt::blockwrite(f, (*rt::nn(a))[i - lo], size);
    }
  }
}

Bool RdPtrs(rt::File& f, void* arr, i16 lo, i16 hi, u16 size) {
  uSimul::TPtrArr* a;
  i16 i;
  i16 n;
  i16 k;
  Bool RdPtrs_r;
  RdPtrs_r = uAuxF::No;
  a = (uSimul::TPtrArr*)arr;
  for (rt::Up f22(i, lo, hi); f22.go; f22.next()) {
    (*rt::nn(a))[i - lo] = nullptr;
  }
  rt::blockread(f, &n, 2);
  if ((rt::ioresult() != 0 || n < 0) || n > hi - lo + 1) {
    return RdPtrs_r;
  }
  for (rt::Up f23(k, 1, n); f23.go; f23.next()) {
    rt::blockread(f, &i, 2);
    if ((rt::ioresult() != 0 || i < lo) || i > hi) {
      return RdPtrs_r;
    }
    rt::getmem((*rt::nn(a))[i - lo], size);
    rt::blockread(f, (*rt::nn(a))[i - lo], size);
    if (rt::ioresult() != 0) {
      return RdPtrs_r;
    }
  }
  RdPtrs_r = uAuxF::Yes;
  return RdPtrs_r;
}

void WrTD(rt::File& f, uVPAData::TurnData* p) {
  {
    auto& w6 = (*rt::nn(p));
    rt::blockwrite(f, &w6.eplan, 8188);
    rt::blockwrite(f, &w6.newplan, 2047);
    rt::blockwrite(f, &w6.xyplan, 8188);
    uSimul::WrPtrs(f, (void*)&w6.planet, 1, uVPAData::NUM_PLANETS, (int)sizeof(uVPAData::PRec));
    uSimul::WrPtrs(f, (void*)&w6.base, 1, uVPAData::NUM_PLANETS, (int)sizeof(uVPAData::BRec));
    uSimul::WrPtrs(f, (void*)&w6.ship, 1, uVPAData::NUM_SHIPS, (int)sizeof(uVPAData::SRec));
    uSimul::WrPtrs(f, (void*)&w6.mines, 1, uVPAData::NUM_MINES, (int)sizeof(uVPAData::MRec));
    uSimul::WrPtrs(f, (void*)&w6.ion, 1, 50, (int)sizeof(uVPAData::IRec));
    uSimul::WrPtrs(f, (void*)&w6.worm, 0, 199, (int)sizeof(uVPAData::WRec));
    uSimul::WrPtrs(f, (void*)&w6.ufo, 1, 100, (int)sizeof(uVPAData::URec));
  }
}

// 4.1.75: hull places of the base records in the file, 0 = SizeOf(BRec) (was SimOldB)
Bool RdBasesOld(rt::File& f, void* arr) {
  uSimul::TPtrArr* a;
  i16 i;
  i16 n;
  i16 k;
  rt::Arr<u8,1,628> ob;
  Bool RdBasesOld_r;
  RdBasesOld_r = uAuxF::No;
  a = (uSimul::TPtrArr*)arr;
  for (rt::Up f24(i, 1, uVPAData::NUM_PLANETS); f24.go; f24.next()) {
    (*rt::nn(a))[i - 1] = nullptr;
  }
  rt::blockread(f, &n, 2);
  if ((rt::ioresult() != 0 || n < 0) || n > uVPAData::NUM_PLANETS) {
    return RdBasesOld_r;
  }
  for (rt::Up f25(k, 1, n); f25.go; f25.next()) {
    rt::blockread(f, &i, 2);
    if ((rt::ioresult() != 0 || i < 1) || i > uVPAData::NUM_PLANETS) {
      return RdBasesOld_r;
    }
    rt::blockread(f, &ob, uVPAData::OldBRecSize + (uSimul::pc.SimBPl - 20) * 2);
    // 4.1.75
    if (rt::ioresult() != 0) {
      return RdBasesOld_r;
    }
    rt::getmem((*rt::nn(a))[i - 1], (int)sizeof(uVPAData::BRec));
    uVPAData::BaseFromN((void*)&ob, uSimul::pc.SimBPl, (*rt::nn((uVPAData::BRec*)(*rt::nn(a))[i - 1])));
  }
  RdBasesOld_r = uAuxF::Yes;
  return RdBasesOld_r;
}

// the rest (messages, marks, ...) is taken from the real turn
uVPAData::TurnData* RdTD(rt::File& f) {
  uVPAData::TurnData* p;
  Bool ok;
  uVPAData::TurnData* RdTD_r;
  RdTD_r = nullptr;
  rt::new_(p);
  rt::fill(p, (int)sizeof(uVPAData::TurnData), (int)0);
  {
    auto& w7 = (*rt::nn(p));
    rt::blockread(f, &w7.eplan, 8188);
    rt::blockread(f, &w7.newplan, 2047);
    rt::blockread(f, &w7.xyplan, 8188);
    ok = rt::ioresult() == 0 && uSimul::RdPtrs(f, (void*)&w7.planet, 1, uVPAData::NUM_PLANETS, (int)sizeof(uVPAData::PRec)) && ((uSimul::pc.SimBPl > 0 && uSimul::RdBasesOld(f, (void*)&w7.base)) || (uSimul::pc.SimBPl == 0 && uSimul::RdPtrs(f, (void*)&w7.base, 1, uVPAData::NUM_PLANETS, (int)sizeof(uVPAData::BRec)))) && uSimul::RdPtrs(f, (void*)&w7.ship, 1, uVPAData::NUM_SHIPS, (int)sizeof(uVPAData::SRec)) && uSimul::RdPtrs(f, (void*)&w7.mines, 1, uVPAData::NUM_MINES, (int)sizeof(uVPAData::MRec)) && uSimul::RdPtrs(f, (void*)&w7.ion, 1, 50, (int)sizeof(uVPAData::IRec)) && uSimul::RdPtrs(f, (void*)&w7.worm, 0, 199, (int)sizeof(uVPAData::WRec)) && uSimul::RdPtrs(f, (void*)&w7.ufo, 1, 100, (int)sizeof(uVPAData::URec));
  }
  if (!ok) {
    uSimul::FreeTD(p);
    return RdTD_r;
  }
  RdTD_r = p;
  return RdTD_r;
}

// messages, marks and the like of the real turn into simulated data
void TakeRealExtras(uVPAData::TurnData* p) {
  uVPAData::TurnData* r;
  r = uSimul::pv.RealData;
  if (r == nullptr) {
    r = rt::nn(uVPAData::c.TEnd)->data;
  }
  if (p == nullptr || r == nullptr) {
    return;
  }
  {
    auto& w8 = (*rt::nn(p));
    w8.ipos = rt::nn(r)->ipos;
    w8.opos = rt::nn(r)->opos;
    w8.vpos = rt::nn(r)->vpos;
    w8.inum = rt::nn(r)->inum;
    w8.onum = rt::nn(r)->onum;
    w8.vnum = rt::nn(r)->vnum;
    w8.mopos = rt::nn(r)->mopos;
    if (w8.mark != nullptr) {
      rt::freemem((void*)w8.mark);
    }
    w8.mark = nullptr;
    w8.nmark = 0;
    if (rt::nn(r)->mark != nullptr && rt::nn(r)->nmark > 0) {
      w8.nmark = rt::nn(r)->nmark;
      rt::getmem(w8.mark, w8.nmark * (int)sizeof(uVPAData::MapMark));
      rt::move((rt::nn(r)->mark), w8.mark, w8.nmark * (int)sizeof(uVPAData::MapMark));
    }
    if (w8.mtext != nullptr) {
      rt::freemem((void*)w8.mtext);
    }
    w8.mtext = nullptr;
    w8.mtsize = 0;
    if (rt::nn(r)->mtext != nullptr && rt::nn(r)->mtsize > 0) {
      w8.mtsize = rt::nn(r)->mtsize;
      rt::getmem(w8.mtext, w8.mtsize);
      rt::move((rt::nn(r)->mtext), w8.mtext, w8.mtsize);
    }
    if (w8.shipexp == nullptr && rt::nn(r)->shipexp != nullptr) {
      rt::new_(w8.shipexp);
      (*rt::nn(w8.shipexp)) = (*rt::nn(rt::nn(r)->shipexp));
    }
    if (w8.planetexp == nullptr && rt::nn(r)->planetexp != nullptr) {
      rt::new_(w8.planetexp);
      (*rt::nn(w8.planetexp)) = (*rt::nn(rt::nn(r)->planetexp));
    }
  }
}

void SaveDB(i16 tno, i16 n, i16 dirty, rt::Open<uSimul::TSimT> arr) {
  rt::File f;
  i16 k;
  u8 b;
  rt::PStr<8> s8;
  if (rt::ioresult() != 0) {
    ;
  }
  rt::assign(f, rt::sv(uSimul::SimFileName(tno)));
  rt::rewrite(f, 1);
  if (rt::ioresult() != 0) {
    return;
  }
  rt::sassign(s8, rt::sv(uSimul::pc.SimTag));
  rt::blockwrite(f, &s8[1], 8);
  k = uSimul::SimVer;
  rt::blockwrite(f, &k, 2);
  k = uVPAData::v.player;
  rt::blockwrite(f, &k, 2);
  rt::blockwrite(f, &tno, 2);
  rt::blockwrite(f, &n, 2);
  rt::blockwrite(f, &dirty, 2);
  for (rt::Up f26(k, 1, n); f26.go; f26.next()) {
    uSimul::WrTD(f, arr[k - 1].S);
    uSimul::WrTD(f, arr[k - 1].E);
    b = uAuxF::IIF(arr[k - 1].R != nullptr, 1, 0);
    rt::blockwrite(f, &b, 1);
    if (b == 1) {
      rt::blockwrite(f, (arr[k - 1].R), (int)sizeof(uVPAData::SimRiskArr));
    }
  }
  rt::close(f);
  if (rt::ioresult() != 0) {
    ;
  }
}

// maxn: how many turns to keep (the others are read over)
Bool LoadDB(i16 tno, rt::Open<uSimul::TSimT> arr, i16 maxn, i16& n, i16& dirty) {
  rt::File f;
  i16 k;
  i16 v_;
  i16 pl;
  i16 tt;
  i16 nn;
  u8 b;
  rt::Arr<Char,1,8> s8;
  uVPAData::TurnData* S;
  uVPAData::TurnData* E;
  uVPAData::SimRiskArr* R;
  Bool LoadDB_r;
  LoadDB_r = uAuxF::No;
  n = 0;
  dirty = 1;
  if (rt::ioresult() != 0) {
    ;
  }
  rt::assign(f, rt::sv(uSimul::SimFileName(tno)));
  rt::filemode = 64;
  rt::reset(f, 1);
  rt::filemode = 66;
  if (rt::ioresult() != 0) {
    return LoadDB_r;
  }
  rt::blockread(f, &s8, 8);
  rt::blockread(f, &v_, 2);
  rt::blockread(f, &pl, 2);
  rt::blockread(f, &tt, 2);
  rt::blockread(f, &nn, 2);
  rt::blockread(f, &dirty, 2);
  if ((((((rt::ioresult() != 0 || rt::cmp(rt::sv(s8), rt::lit("VPA64SIM")) != 0) || (v_ != uSimul::SimVer && v_ != 1 && v_ != 2)) || pl != uVPAData::v.player) || tt != tno) || nn < 0) || nn > uSimul::SimMax) {
    rt::close(f);
    if (rt::ioresult() != 0) {
      ;
    }
    return LoadDB_r;
  }
  if (v_ == 1) {
    uSimul::pc.SimBPl = 20;
  } else if (v_ == 2) {
    uSimul::pc.SimBPl = 48;
  } else {
    uSimul::pc.SimBPl = 0;
  }
  // 4.1.74: bases with 20 hull places; 4.1.75: 48 (4.1.74)
  for (rt::Up f27(k, 1, nn); f27.go; f27.next()) {
    S = uSimul::RdTD(f);
    E = nullptr;
    R = nullptr;
    if (S != nullptr) {
      E = uSimul::RdTD(f);
    }
    rt::blockread(f, &b, 1);
    if (rt::ioresult() == 0 && b == 1) {
      rt::new_(R);
      rt::blockread(f, R, (int)sizeof(uVPAData::SimRiskArr));
    }
    if ((S == nullptr || E == nullptr) || rt::ioresult() != 0) {
      uSimul::FreeTD(S);
      uSimul::FreeTD(E);
      uSimul::FreeRisk(R);
      break;
    }
    if (k <= maxn) {
      uSimul::TakeRealExtras(S);
      uSimul::TakeRealExtras(E);
      arr[k - 1].S = S;
      arr[k - 1].E = E;
      arr[k - 1].R = R;
      n = k;
    } else {
      uSimul::FreeTD(S);
      uSimul::FreeTD(E);
      uSimul::FreeRisk(R);
    }
  }
  rt::close(f);
  uSimul::pc.SimBPl = 0;
  // 4.1.74; 4.1.75
  if (rt::ioresult() != 0) {
    ;
  }
  if (dirty < 1) {
    dirty = 1;
  }
  LoadDB_r = uAuxF::Yes;
  return LoadDB_r;
}

void SaveGlob(uSimul::TGlob& g) {
  g.data = rt::nn(uVPAData::c.TEnd)->data;
  g.tendturn = rt::nn(uVPAData::c.TEnd)->turn;
  g.today_ = uVPAData::c.today;
  g.turn_ = uVPAData::v.turn;
  g.tturn = uVPAData::v.TTurn;
  g.tprev = uVPAData::v.TPrev;
  g.lplan_ = uVPAData::v.lplan;
  g.lbase_ = uVPAData::v.lbase;
  g.lship_ = uVPAData::v.lship;
  g.ltype_ = uVPAData::c.ltype;
  g.lock_ = uVPAData::c.lock;
}

void RestGlob(const uSimul::TGlob& g) {
  rt::nn(uVPAData::c.TEnd)->data = g.data;
  rt::nn(uVPAData::c.TEnd)->turn = g.tendturn;
  uVPAData::c.today = g.today_;
  uVPAData::v.turn = g.turn_;
  uVPAData::v.TTurn = g.tturn;
  uVPAData::v.TPrev = g.tprev;
  uVPAData::v.lplan = g.lplan_;
  uVPAData::v.lbase = g.lbase_;
  uVPAData::v.lship = g.lship_;
  uVPAData::c.ltype = g.ltype_;
  uVPAData::c.lock = g.lock_;
  uVPAData::v.GSOP[1] = -1;
}

// make p the data of turn tno for VPA's routines
void UseData(uVPAData::TurnData* p, i16 tno) {
  rt::nn(uVPAData::c.TEnd)->data = p;
  rt::nn(uVPAData::c.TEnd)->turn = tno;
  uVPAData::c.today = tno;
  uVPAData::v.turn = tno;
  uVPAData::v.TTurn = uVPAData::c.TEnd;
  uVPAData::v.TPrev = nullptr;
  uVPAData::v.GSOP[1] = -1;
}

// ---------------------------------------------------------------------
// the host: one turn
uVPAData::fcstr RandFC() {
  uVPAData::fcstr f;
  i16 i;
  uVPAData::fcstr RandFC_r;
  for (rt::Up f28(i, 1, 3); f28.go; f28.next()) {
    f[i] = (Char)(97 + rt::random32(26));
  }
  RandFC_r = f;
  return RandFC_r;
}

void MoveBy(i16& x, i16& y, i16 heading, i16 warp) {
  i32 d;
  if ((warp <= 0 || heading < 0) || heading > 360) {
    return;
  }
  d = (i32)warp * warp;
  x = x + rt::round_(rt::sin_((double)heading * 3.141592653589793 / 180.0) * (double)d);
  y = y + rt::round_(rt::cos_((double)heading * 3.141592653589793 / 180.0) * (double)d);
}

// 4.1.78: planets.nu client HasPlanetImmunity: planets with ATT/NUK do not fire on hull 69,
// on squadrons and - setting scoutsplanetimmunity - on scouts and gunboats
Bool NuPlanetImmune(i16 hull) {
  Bool NuPlanetImmune_r;
  NuPlanetImmune_r = uAuxF::No;
  if ((!uVPAData::v.Addon.NU || hull < 1) || hull > uNuGame::NuMaxHull) {
    return NuPlanetImmune_r;
  }
  switch (uNuGame::NuHullOf(hull)) {
  case 69: case 1065: case 1071: case 2065: case 2071: {
    NuPlanetImmune_r = uAuxF::Yes;
    break;
  }
  case 1: case 27: case 57: case 65: case 71: case 73: case 91: case 98: case 2085: {
    NuPlanetImmune_r = uNuGame::NuSetOn(rt::AStr(rt::lit("scoutsplanetimmunity")));
    break;
  }
  }
  return NuPlanetImmune_r;
}

// % of fights an own ship loses: against foreign ships at its place and a
// foreign planet with defence or base there
void RateFights(uVPAData::TurnData* w, uVPAData::SimRiskArr* r) {
  i16 i;
  i16 j;
  i16 p;
  i16 loss;
  double keep;
  uVPAData::SRec* sh;
  uVPAData::SRec* e;
  Bool armed;
  for (rt::Up f29(i, 1, uVPAData::NUM_SHIPS); f29.go; f29.next()) {
    (*rt::nn(r))[i] = uSimul::NoRisk;
  }
  {
    auto& w9 = (*rt::nn(w));
    for (rt::Up f30(i, 1, uVPAData::NUM_SHIPS); f30.go; f30.next()) {
      sh = w9.ship[i];
      if ((sh == nullptr || rt::nn(sh)->owner != uVPAData::v.player) || rt::nn(sh)->hull < 1) {
        continue;
      }
      keep = 1.0;
      armed = (rt::nn(sh)->weapons > 0 || rt::nn(sh)->bays > 0) || rt::nn(sh)->launchers > 0;
      for (rt::Up f31(j, 1, uVPAData::NUM_SHIPS); f31.go; f31.next()) {
        e = w9.ship[j];
        if ((((j == i || e == nullptr) || rt::nn(e)->owner == uVPAData::v.player) || rt::nn(e)->owner < 1) || rt::nn(e)->owner > uVPAData::NUM_RACES) {
          continue;
        }
        if (((rt::nn(e)->x != rt::nn(sh)->x || rt::nn(e)->y != rt::nn(sh)->y) || rt::nn(e)->hull < 1) || rt::nn(e)->when < uVPAData::v.turn) {
          continue;
        }
        if (uVPAData::IsAllied(2, uVPAData::v.player, rt::nn(e)->owner)) {
          continue;
        }
        if (!(((rt::nn(e)->weapons != 0 || rt::nn(e)->bays != 0) || rt::nn(e)->launchers != 0) || armed)) {
          continue;
        }
        // 1.0.22: planets.nu: equal codes do not fight, but with Harmonic Weapon Modulation
        if (uVPAData::v.Addon.NU && uSimul::SameFC(sh->fcode, e->fcode) && (u8)e->fcode[1] != 255 && e->fcode[1] != '?' && !uNuRules::HarmonicFight(*sh, *e)) {
          continue;
        }
        loss = uVCS::SimLossPct(sh, e, nullptr, nullptr, 24);
        keep = keep * (double)(1.0f - (float)loss / 100.0f);
      }
      p = uSimul::PlanetAt(w, rt::nn(sh)->x, rt::nn(sh)->y);
      if (p > 0 && w9.planet[p] != nullptr && rt::nn(w9.planet[p])->owner > 0 && rt::nn(w9.planet[p])->owner != uVPAData::v.player && rt::nn(w9.planet[p])->owner <= uVPAData::NUM_RACES && !uVPAData::IsAllied(2, uVPAData::v.player, rt::nn(w9.planet[p])->owner)) {
        if (((rt::nn(w9.planet[p])->defense > 0 || w9.base[p] != nullptr) || (rt::nn(w9.planet[p])->defense < 0 && rt::nn(w9.planet[p])->colonists > 0)) && ((rt::nn(sh)->mission == 4 || rt::nn(sh)->enemy == rt::nn(w9.planet[p])->owner) || ((uVPAData::FCEq(rt::nn(w9.planet[p])->fcode, rt::lit("ATT")) || uVPAData::FCEq(rt::nn(w9.planet[p])->fcode, rt::lit("NUK"))) && !uSimul::NuPlanetImmune(rt::nn(sh)->hull)))) {
          // 4.1.78
          // the planet fights: kill mission, primary enemy or its code
          loss = uVCS::SimLossPct(sh, nullptr, w9.planet[p], w9.base[p], 24);
          keep = keep * (double)(1.0f - (float)loss / 100.0f);
        }
      }
      if (keep < 0.995) {
        (*rt::nn(r))[i] = rt::round_((1.0 - keep) * 100.0);
      }
    }
  }
}

// the own ships lay mines (before they move)
void LayMines(uVPAData::TurnData* src, uVPAData::TurnData* w) {
  i16 i;
  i16 j;
  i16 best;
  i16 free;
  i16 anz;
  i16 tweb;
  uVPAData::SRec* s;
  uVPAData::MRec* m;
  double d;
  double bd;
  i32 units;
  for (rt::Up f32(i, 1, uVPAData::NUM_SHIPS); f32.go; f32.next()) {
    s = rt::nn(src)->ship[i];
    if ((s == nullptr || rt::nn(s)->owner != uVPAData::v.player) || rt::nn(w)->ship[i] == nullptr) {
      continue;
    }
    if ((((rt::nn(s)->launchers <= 0 || rt::nn(s)->fuel <= 0) || rt::nn(s)->TFnum <= 0) || rt::nn(s)->Tl < 1) || rt::nn(s)->Tl > 11) {
      continue;
    }
    tweb = -1;
    const Bool hidden = rt::nn(s)->mission == 29 && uNuRules::Adv(85);      // 1.0.22
    if (hidden || rt::nn(s)->mission == 3) {
      tweb = 0;
    } else if (uVPAData::c.Race[uVPAData::v.player] == 7 && rt::in(rt::nn(s)->mission, {{9,9}, {uVPAData::c.ExtMissionsStartAt + 11,uVPAData::c.ExtMissionsStartAt + 11}})) {
      tweb = 1;
    }
    if (tweb < 0) {
      continue;
    }
    anz = rt::nn(s)->TFnum;
    if (uVPAData::FCEq(rt::nn(s)->fcode, rt::lit("mdq"))) {
      anz = rt::nn(s)->TFnum / 4;
    }
    if (uVPAData::FCEq(rt::nn(s)->fcode, rt::lit("mdh"))) {
      anz = rt::nn(s)->TFnum / 2;
    }
    if (uVPAData::FCPre(rt::nn(s)->fcode, 'm', 'd') && rt::in(rt::nn(s)->fcode[3], {{'1','9'}})) {
      anz = uAuxF::Min((rt::nn(s)->fcode[3] - 48) * 10, rt::nn(s)->TFnum);
    }
    if (uVPAData::FCEq(rt::nn(s)->fcode, rt::lit("md0"))) {
      anz = uAuxF::Min(100, rt::nn(s)->TFnum);
    }
    if (anz <= 0) {
      continue;
    }
    units = rt::round_((double)((float)((i64)((i32)anz * rt::nn(s)->Tl) * rt::nn(s)->Tl * uVPAData::c.UnitsPerTorpRate[uVPAData::v.player]) / 100.0f)) / (hidden ? 2 : 1);
    best = 0;
    free = 0;
    bd = 1000000000.0;
    i16 lx = rt::nn(s)->x, ly = rt::nn(s)->y;
    uNuRules::GroupMoved(i, lx, ly);                       // 1.0.35: with a Command Ship they move first
    for (rt::Up f33(j, 1, uVPAData::NUM_MINES); f33.go; f33.next()) {
      m = rt::nn(w)->mines[j];
      if (m == nullptr) {
        if (free == 0) {
          free = j;
        }
        continue;
      }
      if (rt::nn(m)->owner != uVPAData::v.player || (rt::nn(m)->web & 1) != tweb) {
        continue;
      }
      d = (double)rt::sqrt_(rt::fsqr(1.0f * (float)(rt::nn(m)->x - lx)) + rt::fsqr(1.0f * (float)(rt::nn(m)->y - ly)));
      // 1.0.35: planets.nu takes the field with the nearest centre, and only if the ship is inside of that one
      if ((uVPAData::v.Addon.NU || d <= (double)rt::sqrt_(1.0f * (float)rt::nn(m)->units)) && d < bd) {
        best = j;
        bd = d;
      }
    }
    if (uVPAData::v.Addon.NU && best > 0 && bd > std::sqrt(uNuRules::FieldR2(w->mines[best]->units, tweb))) {
      best = 0;
    }
    if (best == 0) {
      if (free == 0) {
        continue;
      }
      rt::new_(rt::nn(w)->mines[free]);
      best = free;
      {
        auto& w10 = (*rt::nn(rt::nn(w)->mines[best]));
        w10.when = uVPAData::v.turn;
        w10.x = lx;
        w10.y = ly;
        w10.owner = uVPAData::v.player;
        w10.units = 0;
        w10.web = tweb;
      }
    }
    rt::nn(rt::nn(w)->mines[best])->units += units;
    rt::nn(rt::nn(w)->mines[best])->when = uVPAData::v.turn;
    rt::nn(rt::nn(w)->ship[i])->TFnum -= anz;
    if (rt::nn(rt::nn(w)->ship[i])->TFnum < 0) {
      rt::nn(rt::nn(w)->ship[i])->TFnum = 0;
    }
  }
}

// refuel, load torpedoes, repair base, force a surrender (Maximize Defense
// and Unload Freighters are in RunHost)
void BaseOrders(uVPAData::TurnData* w) {
  i16 p;
  i16 i;
  i16 x;
  i16 y;
  uVPAData::BRec* b;
  uVPAData::PRec* pl;
  uVPAData::SRec* s;
  i32 amt;
  if (uNuRules::Game() || uNuRules::TradeThere()) {        // 1.0.22: money between the bases, all at once
    uVPAData::TurnData* old = uVPAData::v.TTurn->data;
    uVPAData::v.TTurn->data = w;
    std::vector<i32> move(uVPAData::NUM_PLANETS + 1, 0);
    for (p = 1; p <= uVPAData::NUM_PLANETS; p++) {
      move[p] = w->planet[p] == nullptr ? 0 : uNuRules::MoneyMove(p, w->planet[p]->funds);
    }
    for (p = 1; p <= uVPAData::NUM_PLANETS; p++) {
      if (move[p] != 0) {
        w->planet[p]->funds += move[p];
      }
    }
    uVPAData::v.TTurn->data = old;
  }
  for (rt::Up f34(p, 1, uVPAData::NUM_PLANETS); f34.go; f34.next()) {
    b = rt::nn(w)->base[p];
    pl = rt::nn(w)->planet[p];
    if (((b == nullptr || pl == nullptr) || rt::nn(b)->owner != uVPAData::v.player) || rt::nn(pl)->owner != uVPAData::v.player) {
      continue;
    }
    if (!rt::in(rt::nn(b)->order, {{1,1}, {3,3}, {5,5}, {6,6}})) {
      continue;
    }
    x = rt::nn(w)->xyplan[p][1];
    y = rt::nn(w)->xyplan[p][2];
    if (rt::nn(b)->order == 5) {
      rt::nn(b)->damage = 0;
      continue;
    }
    for (rt::Up f35(i, 1, uVPAData::NUM_SHIPS); f35.go; f35.next()) {
      s = rt::nn(w)->ship[i];
      if ((((s == nullptr || rt::nn(s)->x != x) || rt::nn(s)->y != y) || rt::nn(s)->hull < 1) || rt::nn(s)->hull > uVPAData::NUM_HULLS) {
        continue;
      }
      switch (rt::nn(b)->order) {
      case 1: {
        if (rt::nn(s)->owner == uVPAData::v.player && rt::nn(s)->fuel >= 0) {
          amt = uAuxF::MinL(uVPAData::v.Hulls[rt::nn(s)->hull].fuel - rt::nn(s)->fuel, rt::nn(pl)->N);
          if (amt > 0) {
            rt::nn(s)->fuel += amt;
            rt::nn(pl)->N -= amt;
            uVPAData::SetShipMass((*rt::nn(s)));
          }
        }
        break;
      }
      case 3: {
        if (rt::nn(s)->owner == uVPAData::v.player && rt::nn(s)->launchers > 0 && rt::in(rt::nn(s)->Tl, {{1,11}}) && rt::nn(s)->TFnum >= 0) {
          amt = uAuxF::MinL(rt::nn(b)->TT[rt::nn(s)->Tl], (i32)uVPAData::v.Hulls[rt::nn(s)->hull].cargo - rt::nn(s)->T - rt::nn(s)->D - rt::nn(s)->M - rt::nn(s)->Sup - rt::nn(s)->colonists - rt::nn(s)->TFnum);
          if (amt > 0) {
            rt::nn(s)->TFnum += amt;
            rt::nn(b)->TT[rt::nn(s)->Tl] -= amt;
            uVPAData::SetShipMass((*rt::nn(s)));
          }
        }
        break;
      }
      case 6: {
        if (rt::nn(s)->owner > 0 && rt::nn(s)->owner != uVPAData::v.player && !uVPAData::IsAllied(2, uVPAData::v.player, rt::nn(s)->owner) && (rt::nn(s)->fuel == 0 || uSimul::SameFC(rt::nn(s)->fcode, rt::nn(pl)->fcode))) {
          rt::nn(s)->owner = uVPAData::v.player;
          uSimul::Log(rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(i)), rt::lit(" surrenders at "), rt::sv(uSimul::PlName(p))));
        }
        break;
      }
      }
    }
  }
}

// a ship from the build order of a base
void BuildShips(uVPAData::TurnData* w, i16 tno) {
  i16 p;
  i16 h;
  i16 id;
  i16 k;
  uVPAData::BRec* b;
  uVPAData::SRec* s;
  Bool ok;
  for (rt::Up f36(p, 1, uVPAData::NUM_PLANETS); f36.go; f36.next()) {
    b = rt::nn(w)->base[p];
    if (((b == nullptr || rt::nn(b)->owner != uVPAData::v.player) || rt::nn(b)->cHl < 1) || rt::nn(b)->cHl > uVPAData::MAX_RH) {
      continue;
    }
    // 4.1.74: was 20
    if (rt::nn(w)->planet[p] == nullptr || rt::nn(rt::nn(w)->planet[p])->owner != uVPAData::v.player) {
      continue;
    }
    h = uVPAData::v.RaceHull[uSimul::MyRaceRow()][rt::nn(b)->cHl];
    if (h < 1 || h > uVPAData::NUM_HULLS) {
      continue;
    }
    ok = rt::nn(b)->HH[rt::nn(b)->cHl] >= 1 && rt::nn(b)->cEl >= 1 && rt::nn(b)->cEl <= 9 && rt::nn(b)->EE[rt::nn(b)->cEl] >= uVPAData::v.Hulls[h].engines;
    if (ok && rt::nn(b)->cWn > 0) {
      ok = rt::nn(b)->cWl >= 1 && rt::nn(b)->cWl <= 10 && rt::nn(b)->WW[rt::nn(b)->cWl] >= rt::nn(b)->cWn;
    }
    if (ok && rt::nn(b)->cTn > 0) {
      ok = rt::nn(b)->cTl >= 1 && rt::nn(b)->cTl <= 11 && rt::nn(b)->LL[rt::nn(b)->cTl] >= rt::nn(b)->cTn;
    }
    if (!ok) {
      continue;
    }
    id = 0;
    for (rt::Up f37(k, 1, uVPAData::NUM_SHIPS); f37.go; f37.next()) {
      if (rt::nn(w)->ship[k] == nullptr) {
        id = k;
        break;
      }
    }
    if (id == 0) {
      continue;
    }
    --rt::nn(b)->HH[rt::nn(b)->cHl];
    rt::nn(b)->EE[rt::nn(b)->cEl] -= uVPAData::v.Hulls[h].engines;
    if (rt::nn(b)->cWn > 0) {
      rt::nn(b)->WW[rt::nn(b)->cWl] -= rt::nn(b)->cWn;
    }
    if (rt::nn(b)->cTn > 0) {
      rt::nn(b)->LL[rt::nn(b)->cTl] -= rt::nn(b)->cTn;
    }
    rt::new_(s);
    rt::fill(s, (int)sizeof(uVPAData::SRec), (int)0);
    {
      auto& w11 = (*rt::nn(s));
      w11.when = tno;
      w11.owner = uVPAData::v.player;
      w11.fcode = uSimul::RandFC();
      w11.warp = 0;
      w11.wx = 0;
      w11.wy = 0;
      w11.x = rt::nn(w)->xyplan[p][1];
      w11.y = rt::nn(w)->xyplan[p][2];
      w11.El = rt::nn(b)->cEl;
      w11.hull = h;
      w11.Wl = uAuxF::IIF(rt::nn(b)->cWn > 0, rt::nn(b)->cWl, 0);
      w11.weapons = rt::nn(b)->cWn;
      w11.bays = uVPAData::v.Hulls[h].bays;
      w11.Tl = uAuxF::IIF(rt::nn(b)->cTn > 0, rt::nn(b)->cTl, 0);
      w11.launchers = rt::nn(b)->cTn;
      w11.TFnum = 0;
      w11.mission = 0;
      w11.enemy = 0;
      w11.tow_ship = 0;
      w11.damage = 0;
      w11.crew = uVPAData::v.Hulls[h].crew;
      w11.colonists = 0;
      rt::fill(&w11.name, 20, ' ');
      rt::move(&uVPAData::v.Hulls[h].name[1], &w11.name[1], 18);
      w11.fuel = 0;
      w11.T = 0;
      w11.D = 0;
      w11.M = 0;
      w11.Sup = 0;
      w11.intr_ship = 0;
      w11.credits = 0;
      rt::fill(&w11.px1, 8, (int)255);
      w11.ship_id = id;
    }
    uVPAData::SetShipMass((*rt::nn(s)));
    rt::nn(w)->ship[id] = s;
    rt::nn(b)->cHl = 0;
    rt::nn(b)->cEl = 0;
    rt::nn(b)->cWl = 0;
    rt::nn(b)->cWn = 0;
    rt::nn(b)->cTl = 0;
    rt::nn(b)->cTn = 0;
    rt::nn(b)->cBn = 0;
    uSimul::Log(rt::cat(rt::lit("New ship "), rt::sv(uStrF::NStr0(id)), rt::lit(" at "), rt::sv(uSimul::PlName(p))));
  }
}

// the start of turn tno+1 from the data of turn tno (src stays as it is)
// 4.1.62: a foreign ship (current data) in the field of an own interdictor,
// lighter than its strength, whose move (heading, warp) leads away: held
Bool ForeignHeld(i16 i, i16& px, i16& py) {
  const uVPAData::SRec* s = rt::nn(uVPAData::v.TTurn->data)->ship[i];
  if (s == nullptr || s->hull < 1 || s->hull > uVPAData::NUM_HULLS || s->warp <= 0 || s->enemy < 0) {
    return uAuxF::No;
  }
  i16 by, tx = s->x, ty = s->y;
  uSimul::MoveBy(tx, ty, s->enemy, s->warp);
  return uVPAData::InterdictStop(i, s->owner, uVPAData::v.Hulls[s->hull].mass, s->x, s->y, tx, ty, uAuxF::Yes, px, py, by);
}

// 4.1.79: the move of foreign ship i (seen in this turn) of the data w from x,y; dx,dy = the
// part of a known waypoint
void ForeignMoveD(uVPAData::TurnData* w, i16 i, i16& x, i16& y, i16& dx, i16& dy) {
  uVPAData::SRec* s;
  i16 p;
  s = rt::nn(w)->ship[i];
  dx = 0;
  dy = 0;
  if (rt::nn(s)->mission == -1) {
    i16 hx, hy;
    if (!uSimul::ForeignHeld(i, hx, hy)) {
      uSimul::MoveBy(x, y, rt::nn(s)->enemy, rt::nn(s)->warp);
    } else {
      const uVPAData::SRec* o = rt::nn(uVPAData::v.TTurn->data)->ship[i];
      x += hx - o->x;
      y += hy - o->y;
    }
    // 4.1.62: held by an own field
    p = uSimul::WellPlanet(w, x, y);
    // the gravity well pulls it to the planet
    if (p > 0 && rt::nn(s)->warp > 1) {
      x = rt::nn(w)->xyplan[p][1];
      y = rt::nn(w)->xyplan[p][2];
    }
  } else if (rt::nn(s)->warp > 0 && (rt::nn(s)->wx != 0 || rt::nn(s)->wy != 0)) {
    dx = rt::nn(s)->wx;
    dy = rt::nn(s)->wy;
    if (rt::sqrt_(rt::fsqr(1.0f * (float)dx) + rt::fsqr(1.0f * (float)dy)) > (float)((i32)rt::nn(s)->warp * rt::nn(s)->warp)) {
      dx = rt::round_((double)rt::fdiv((float)((i64)(dx * (i32)rt::nn(s)->warp) * rt::nn(s)->warp), rt::sqrt_(rt::fsqr(1.0f * (float)rt::nn(s)->wx) + rt::fsqr(1.0f * (float)rt::nn(s)->wy))));
      dy = rt::round_((double)rt::fdiv((float)((i64)(dy * (i32)rt::nn(s)->warp) * rt::nn(s)->warp), rt::sqrt_(rt::fsqr(1.0f * (float)rt::nn(s)->wx) + rt::fsqr(1.0f * (float)rt::nn(s)->wy))));
    }
    x += dx;
    y += dy;
  }
}

void ForeignMove(uVPAData::TurnData* w, i16 i, i16& x, i16& y) {
  i16 dx;
  i16 dy;
  uSimul::ForeignMoveD(w, i, x, y, dx, dy);
}

void NoteTow(i16 tno, i16 id, u8 c_, const rt::PStr<32>& s, const rt::PStr<255>& long_) {
  uSimul::Log(rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(id)), rt::sv(long_)));
  if (rt::empty(s) || uSimul::pv.TowNoteN >= uSimul::MaxNote) {
    return;
  }
  ++uSimul::pv.TowNoteN;
  uSimul::pv.TowNote[uSimul::pv.TowNoteN].t = tno;
  uSimul::pv.TowNote[uSimul::pv.TowNoteN].id = id;
  uSimul::pv.TowNote[uSimul::pv.TowNoteN].c_ = c_;
  rt::sassign(uSimul::pv.TowNote[uSimul::pv.TowNoteN].s, rt::sv(s));
}

void ClearNotes(i16 tno) {
  i16 i;
  i16 n;
  n = 0;
  for (rt::Up f39(i, 1, uSimul::pv.TowNoteN); f39.go; f39.next()) {
    if (uSimul::pv.TowNote[i].t != tno) {
      ++n;
      uSimul::pv.TowNote[n] = uSimul::pv.TowNote[i];
    }
  }
  uSimul::pv.TowNoteN = n;
}

rt::PStr<255> SimTowNote(i16 id, u8& c_) {
  i16 i;
  rt::PStr<255> SimTowNote_r;
  SimTowNote_r.len = 0;
  c_ = uptcgraph::LightRed;
  if (!uVPAData::v.SimActive || uVPAData::v.turn != uVPAData::c.today) {
    return SimTowNote_r;
  }
  for (rt::Up f40(i, 1, uSimul::pv.TowNoteN); f40.go; f40.next()) {
    // the last one: the end of the order after an early stop
    if (uSimul::pv.TowNote[i].t == uVPAData::c.today && uSimul::pv.TowNote[i].id == id) {
      rt::sassign(SimTowNote_r, rt::sv(uSimul::pv.TowNote[i].s));
      c_ = uSimul::pv.TowNote[i].c_;
    }
  }
  return SimTowNote_r;
}

// 4.1.81: missions that follow a ship: Intercept, planets.nu Cloak and Intercept of the Bird Men
Bool IntMission(i16 m) {
  Bool IntMission_r;
  IntMission_r = m == 8 || (uVPAData::v.Addon.NU && m == 21 && (uVPAData::c.Race[uVPAData::v.player] == 3 || uVPAData::NuAdvOn(63)));
  return IntMission_r;
}

struct HostStep_F {
  uVPAData::TurnData* src;
  i16 tno;
  uVPAData::SimRiskArr* risk;
  uSimul::TGlob g;
  rt::Arr<u8,1,2047> tRes;
  rt::Arr<u8,1,2047> tStop;
  rt::Arr<i16,1,2047> tBy;
  rt::Arr<uSimul::HostStep_tEnd_e,1,2047> tEnd;
  rt::Arr<Bool,1,2047> towoff;
  struct TCut { i16 ship, x, y; };
  std::vector<TCut> cuts;            // 1.0.15: towed ships left at the edge of a field
  uVPAData::TurnData* w;
  uBuilding::shipTable* buf;
  uBuilding::shipTable* pre;
  uSimul::TBoolS* endp;
  rt::Arr<i16,1,2047> endpl;
  rt::Arr<i16,1,2047> startpl;
  uSimul::TBoolP* inP;
  i16 i;
  i16 j;
  i16 p;
  i16 q;
  uVPAData::PRec orig;
  uVPAData::BRec origB;
  Bool hadB;
  uVPAData::SRec* s;
  uVPAData::SRec* e;
  uVPAData::TIonDrag idr;
  i16 ic1;
  i16 ic2;
  i16 tx;
  i16 ty;
  uVPAData::TurnData* HostStep_r;
  Bool OwnInt(i16 n) {
    i16 t;
    Bool OwnInt_r;
    OwnInt_r = uAuxF::No;
    if (n < 1 || n > uVPAData::NUM_SHIPS) {
      return OwnInt_r;
    }
    if ((*rt::nn(pre))[n] == nullptr) {
      return OwnInt_r;
    }
    if (rt::nn((*rt::nn(pre))[n])->owner != uVPAData::v.player || !uSimul::IntMission(rt::nn((*rt::nn(pre))[n])->mission)) {
      return OwnInt_r;
    }
    // 4.1.81
    t = rt::nn((*rt::nn(pre))[n])->intr_ship;
    if (t >= 1 && t <= uVPAData::NUM_SHIPS) {
      OwnInt_r = (*rt::nn(pre))[t] != nullptr;
    }
    return OwnInt_r;
  }
  void Fill() {
    i16 k;
    for (rt::Up f41(k, 1, uVPAData::NUM_SHIPS); f41.go; f41.next()) {
      if ((*rt::nn(buf))[k] != nullptr) {
        (*rt::nn((*rt::nn(buf))[k])) = (*rt::nn((*rt::nn(pre))[k]));
      }
    }
  }
  void DecayFields() {
    for (i16 k = 1; k <= uVPAData::NUM_MINES; k++) {
      uVPAData::MRec*& m = rt::nn(w)->mines[k];
      if (m == nullptr) {
        continue;
      }
      m->units = uAuxF::MaxL(uExtFeat::DecayMineUnits(m->units, (m->web & 1) == 1, m->x, m->y), 0);
      if (m->units <= 0) {
        rt::freemem((void*)m);
        m = nullptr;
      }
    }
  }
  void TakeTows(i16 p) {
    i16 k;
    i16 t;
    for (rt::Up f42(k, 1, uVPAData::NUM_SHIPS); f42.go; f42.next()) {
      if ((*rt::nn(pre))[k] != nullptr) {
        if (rt::nn((*rt::nn(pre))[k])->owner == uVPAData::v.player && uBuilding::v.TowTgt[k] != 0 && (p == 0 || startpl[k] == p)) {
          t = uBuilding::v.TowTgt[k];
          if (tBy[t] == k) {
            tBy[t] = 0;
          }
        }
      }
    }
    for (rt::Up f43(k, 1, uVPAData::NUM_SHIPS); f43.go; f43.next()) {
      if ((*rt::nn(pre))[k] != nullptr) {
        if (rt::nn((*rt::nn(pre))[k])->owner == uVPAData::v.player && uBuilding::v.TowTgt[k] != 0 && (p == 0 || startpl[k] == p)) {
          tRes[k] = uBuilding::v.TowRes[k];
          tStop[k] = uBuilding::v.TowStop[k];
          t = uBuilding::v.TowTgt[k];
          if (rt::in(tRes[k], {{uBuilding::trHold,uBuilding::trFree}}) && (*rt::nn(buf))[t] != nullptr) {
            tBy[t] = k;
            tEnd[t].x = rt::nn((*rt::nn(buf))[t])->x;
            tEnd[t].y = rt::nn((*rt::nn(buf))[t])->y;
            tEnd[t].warp = rt::nn((*rt::nn(buf))[t])->warp;
            tEnd[t].wx = rt::nn((*rt::nn(buf))[t])->wx;
            tEnd[t].wy = rt::nn((*rt::nn(buf))[t])->wy;
          }
        }
      }
    }
  }
  struct SayTow_F {
    HostStep_F& up;
    i16 i;
    i16 j;
    rt::PStr<12> b;
    rt::PStr<24> t;
    void Fail(const rt::PStr<32>& s, const rt::PStr<255>& l) {
      uSimul::NoteTow(up.tno + 1, i, uptcgraph::LightRed, s, l);
    }
    void run() {
      rt::sassign(b, rt::sv(uStrF::NStr0(j)));
      rt::sassign(t, rt::cat(rt::lit(": tow of "), rt::sv(b)));
      switch (up.tRes[i]) {
      case uBuilding::trAssume: {
        uSimul::NoteTow(up.tno + 1, i, 0, rt::PStr<32>(rt::lit("")), rt::cat(rt::lit(" tows "), rt::sv(b), rt::lit(" (foreign, data unknown: assumed to hold)")));
        break;
      }
      case uBuilding::trFree: {
        Fail(rt::PStr<32>(rt::cat(rt::lit("no fuel left: "), rt::sv(b), rt::lit(" broke free"))), rt::cat(rt::lit(": no fuel left, "), rt::sv(b), rt::lit(" breaks free and flies on")));
        break;
      }
      case uBuilding::trWarp: {
        Fail(rt::PStr<32>(rt::cat(rt::lit("tow of "), rt::sv(b), rt::lit(" broke: its warp "), rt::sv(uStrF::NStr0(rt::nn((*rt::nn(up.pre))[j])->warp)))), rt::cat(rt::sv(t), rt::lit(" breaks: its warp "), rt::sv(uStrF::NStr0(rt::nn((*rt::nn(up.pre))[j])->warp)), rt::lit(", far waypoint")));
        break;
      }
      case uBuilding::trStrong: {
        Fail(rt::PStr<32>(rt::cat(rt::lit("tow of "), rt::sv(b), rt::lit(" broke: too strong"))), rt::cat(rt::sv(t), rt::lit(" breaks: it is not weaker")));
        break;
      }
      case uBuilding::trEngine: {
        Fail(rt::PStr<32>(rt::lit("tow failed: one engine")), rt::PStr<255>(rt::lit(": one engine, cannot tow")));
        break;
      }
      case uBuilding::trFuel: {
        Fail(rt::PStr<32>(rt::lit("tow failed: no fuel")), rt::PStr<255>(rt::lit(": no fuel, cannot tow")));
        break;
      }
      case uBuilding::trLost: {
        Fail(rt::PStr<32>(rt::cat(rt::lit("tow of "), rt::sv(b), rt::lit(" lost: other tower"))), rt::cat(rt::sv(t), rt::lit(" lost: another ship tows it")));
        break;
      }
      case uBuilding::trSelf: {
        Fail(rt::PStr<32>(rt::lit("tow failed: is towed itself")), rt::cat(rt::lit(": is towed itself, does not tow "), rt::sv(b)));
        break;
      }
      case uBuilding::trHere: {
        Fail(rt::PStr<32>(rt::cat(rt::lit("tow failed: "), rt::sv(b), rt::lit(" not here"))), rt::cat(rt::lit(": ship "), rt::sv(b), rt::lit(" not here, no tow")));
        break;
      }
      case uBuilding::trHull: {
        Fail(rt::PStr<32>(rt::cat(rt::sv(b), rt::lit(" cannot be towed"))), rt::cat(rt::lit(": ship "), rt::sv(b), rt::lit(" cannot be towed")));
        break;
      }
      case uBuilding::trHyp: {
        Fail(rt::PStr<32>(rt::lit("tow failed: hyperjump")), rt::cat(rt::lit(": hyperjump, does not tow "), rt::sv(b)));
        break;
      }
      case uBuilding::trCloak: {
        Fail(rt::PStr<32>(rt::cat(rt::lit("tow failed: "), rt::sv(b), rt::lit(" cloaks"))), rt::cat(rt::lit(": ship "), rt::sv(b), rt::lit(" cloaks, no tow")));
        break;
      }
      case uBuilding::trLoop: {
        Fail(rt::PStr<32>(rt::lit("tow failed: ring of tows")), rt::cat(rt::sv(t), rt::lit(" fails: that ship tows in a ring")));
        break;
      }
      }
      if (up.tStop[i] == 1) {
        uSimul::NoteTow(up.tno + 1, i, uptcgraph::Yellow, rt::PStr<32>(rt::lit("tow stopped: debris disk")), rt::PStr<255>(rt::lit(": tow stops before the debris disk")));
      }
      if (up.tStop[i] == 2) {
        uSimul::NoteTow(up.tno + 1, i, uptcgraph::Yellow, rt::PStr<32>(rt::lit("tow stopped: star cluster")), rt::PStr<255>(rt::lit(": tow stops before the star cluster")));
      }
    }
  };
  void SayTow(i16 i, i16 j) {
    SayTow_F f_{*this, i, j};
    f_.run();
  }
  uVPAData::TurnData* run() {
    uSimul::SaveGlob(g);
    w = uSimul::CopyTD(src);
    uSimul::UseData(w, tno);
    uVPAData::SetSPlan();
    uVPAData::v.turn = tno + 1;
    uVPAData::c.ltype = uVPAData::LockP;
    uVPAData::c.lock = 0;
    uVPAData::v.lship = nullptr;
    rt::new_(buf);
    rt::new_(pre);
    rt::new_(endp);
    rt::new_(inP);
    rt::fill(endp, (int)sizeof(uSimul::TBoolS), (int)0);
    rt::fill(inP, (int)sizeof(uSimul::TBoolP), (int)0);
    rt::fill(&endpl, 4094, (int)0);
    rt::fill(&startpl, 4094, (int)0);
    rt::fill(&tRes, 2047, (int)0);
    rt::fill(&tStop, 2047, (int)0);
    rt::fill(&tBy, 4094, (int)0);
    // 4.1.81
    uSimul::ClearNotes(tno + 1);
    uBuilding::v.SimRun = uAuxF::Yes;
    // the ships as the host gets them
    for (rt::Up f44(i, 1, uVPAData::NUM_SHIPS); f44.go; f44.next()) {
      if (rt::nn(src)->ship[i] == nullptr) {
        (*rt::nn(buf))[i] = nullptr;
        (*rt::nn(pre))[i] = nullptr;
      } else {
        rt::new_((*rt::nn(buf))[i]);
        rt::new_((*rt::nn(pre))[i]);
        (*rt::nn((*rt::nn(pre))[i])) = (*rt::nn(rt::nn(src)->ship[i]));
        {
          auto& w12 = (*rt::nn((*rt::nn(pre))[i]));
          if (w12.owner == uVPAData::v.player && w12.mission >= 900) {
            // planets.nu: megacredits unloaded (they are off the ship already)
            p = uSimul::PlanetAt(w, w12.x, w12.y);
            if (p > 0 && rt::nn(w)->planet[p] != nullptr && rt::nn(rt::nn(w)->planet[p])->funds >= 0) {
              rt::nn(rt::nn(w)->planet[p])->funds += w12.tow_ship;
            }
            w12.mission -= 900;
            w12.tow_ship = 0;
          }
          if (w12.when == tno) {
            w12.when = tno + 1;
          }
        }
      }
    }
    // intercept: the waypoint to where the target will be
    for (rt::Up f45(i, 1, uVPAData::NUM_SHIPS); f45.go; f45.next()) {
      s = (*rt::nn(pre))[i];
      if ((s == nullptr || rt::nn(s)->owner != uVPAData::v.player) || !uSimul::IntMission(rt::nn(s)->mission)) {
        continue;
      }
      // 4.1.81: 21 too
      j = rt::nn(s)->intr_ship;
      if ((j < 1 || j > uVPAData::NUM_SHIPS) || rt::nn(src)->ship[j] == nullptr) {
        continue;
      }
      e = rt::nn(src)->ship[j];
      tx = rt::nn(e)->x;
      ty = rt::nn(e)->y;
      if (rt::nn(e)->owner == uVPAData::v.player) {
        // 4.1.79: RunHost sets the place after the move (Building.SimIntercept)
        if (rt::nn(e)->warp > 0 && (rt::nn(e)->wx != 0 || rt::nn(e)->wy != 0)) {
          tx = rt::nn(e)->x + rt::nn(e)->wx;
          ty = rt::nn(e)->y + rt::nn(e)->wy;
        }
      } else if (rt::nn(e)->when == tno) {
        uSimul::ForeignMove(w, j, tx, ty);
      }
      // 4.1.79: as the foreign ship itself is moved below
      rt::nn(s)->wx = tx - rt::nn(s)->x;
      rt::nn(s)->wy = ty - rt::nn(s)->y;
    }
    // 4.1.62: planets.nu interdiction fields - a held own ship stays where it
    // is, a tow inside a field does not work (the towed ship stays too)
    rt::fill(&towoff, 2047, (int)0);
    cuts.clear();
    i16 hx, hy;
    for (rt::Up f46(i, 1, uVPAData::NUM_SHIPS); f46.go; f46.next()) {
      s = (*rt::nn(pre))[i];
      if (s == nullptr || rt::nn(s)->owner != uVPAData::v.player) {
        continue;
      }
      if (uVPAData::HeldBy(i, j, hx, hy)) {
        rt::nn(s)->wx = hx - rt::nn(s)->x;
        rt::nn(s)->wy = hy - rt::nn(s)->y;
        uSimul::Log(rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(i)), rt::lit(" held by the interdictor "), rt::sv(uStrF::NStr0(j))));
      }
      if (uVPAData::TowBlockedBy(i) > 0) {
        towoff[i] = uAuxF::Yes;
        rt::nn(s)->mission = 0;
        uSimul::NoteTow(tno + 1, i, uptcgraph::LightRed, rt::PStr<32>(rt::cat(rt::lit("tow failed: interdictor "), rt::sv(uStrF::NStr0(uVPAData::TowBlockedBy(i))))), rt::cat(rt::lit(": tow blocked by the field of "), rt::sv(uStrF::NStr0(uVPAData::TowBlockedBy(i)))));
      } else if (const i16 c_ = uVPAData::TowCutBy(i, hx, hy); c_ > 0) {
        const i16 t = rt::nn(s)->tow_ship;
        if (t <= uVPAData::NUM_SHIPS && (*rt::nn(pre))[t] != nullptr && (*rt::nn(pre))[t]->x == rt::nn(s)->x && (*rt::nn(pre))[t]->y == rt::nn(s)->y) {
          towoff[i] = uAuxF::Yes;
          rt::nn(s)->mission = 0;
          cuts.push_back({t, hx, hy});
          uSimul::NoteTow(tno + 1, i, uptcgraph::LightRed, rt::PStr<32>(rt::cat(rt::lit("tow breaks: interdictor "), rt::sv(uStrF::NStr0(c_)))), rt::cat(rt::lit(": tow breaks at the edge of the field of "), rt::sv(uStrF::NStr0(c_))));
        }
      }
    }
    for (const TCut& c_ : cuts) {
      if ((*rt::nn(pre))[c_.ship]->owner == uVPAData::v.player) {
        (*rt::nn(pre))[c_.ship]->wx = 0;       // its own move is off
        (*rt::nn(pre))[c_.ship]->wy = 0;
      }
    }
    // 4.1.79: own interceptors: RunHost moves them after the other ships, to the place where
    // their own target is then.  Not certain, so the waypoint above stays: THost with an own
    // interceptor as target, planets.nu when its settings are not known
    for (rt::Up f47(i, 1, uVPAData::NUM_SHIPS); f47.go; f47.next()) {
      uBuilding::v.SimInt[i] = 0;
      uBuilding::v.SimAim[i] = uAuxF::No;
      if (OwnInt(i)) {
        j = rt::nn((*rt::nn(pre))[i])->intr_ship;
        if (j == i) {
          continue;
        }
        if (uVPAData::HeldBy(i, p)) {
          continue;
        }
        // 4.1.81: stays where it is, also if its target is towed
        uBuilding::v.SimInt[i] = j;
        uBuilding::v.SimWx[i] = rt::nn(rt::nn(src)->ship[i])->wx;
        uBuilding::v.SimWy[i] = rt::nn(rt::nn(src)->ship[i])->wy;
        // 4.1.81: for the tow
        if (rt::nn((*rt::nn(pre))[j])->owner == uVPAData::v.player && !uVPAData::HeldBy(i, p)) {
          uBuilding::v.SimAim[i] = (!OwnInt(j) || (uVPAData::v.Addon.NU && uNuGame::v.NuInfo)) || (uVPAData::c.PHOST && !uVPAData::v.Addon.NU);
        }
      }
    }
    // mines are laid and swept before the ships move
    const Bool phFirst = uVPAData::c.PHOST && !uVPAData::v.Addon.NU;         // PHost: the decay comes first
    if (phFirst) {
      DecayFields();
    }
    uSimul::LayMines(src, w);
    if (uNuRules::Adv(39)) {                               // 1.0.22: Campaign: also the bases
      uVPAData::TurnData* old = uVPAData::v.TTurn->data;
      uVPAData::v.TTurn->data = w;
      uNuRules::BaseLay(w->mines, uAuxF::Yes);
      uVPAData::v.TTurn->data = old;
    }
    uVPA2::SimSweep(src, tno, w->mines);                        // 1.0.36
    for (rt::Up f48(i, 1, uVPAData::NUM_SHIPS); f48.go; f48.next()) {
      if ((*rt::nn(pre))[i] != nullptr && rt::nn(w)->ship[i] != nullptr) {
        rt::nn((*rt::nn(pre))[i])->TFnum = rt::nn(rt::nn(w)->ship[i])->TFnum;
      }
    }
    // run A: the ships alone
    uVPAData::v.lplan = nullptr;
    uVPAData::v.lbase = nullptr;
    Fill();
    uBuilding::RunHost(0, buf);
    for (rt::Up f49(i, 1, uVPAData::NUM_SHIPS); f49.go; f49.next()) {
      if ((*rt::nn(buf))[i] != nullptr && rt::nn(rt::nn(src)->ship[i])->owner == uVPAData::v.player && rt::nn(w)->ship[i] != nullptr) {
        (*rt::nn(rt::nn(w)->ship[i])) = (*rt::nn((*rt::nn(buf))[i]));
        p = uSimul::PlanetAt(w, rt::nn((*rt::nn(buf))[i])->x, rt::nn((*rt::nn(buf))[i])->y);
        endpl[i] = p;
        if (p > 0) {
          (*rt::nn(inP))[p] = uAuxF::Yes;
        }
        q = uSimul::PlanetAt(w, rt::nn(rt::nn(src)->ship[i])->x, rt::nn(rt::nn(src)->ship[i])->y);
        startpl[i] = q;
        if (q > 0) {
          (*rt::nn(inP))[q] = uAuxF::Yes;
        }
      }
    }
    TakeTows(0);
    // 4.1.81
    for (rt::Up f50(p, 1, uVPAData::NUM_PLANETS); f50.go; f50.next()) {
      if (rt::nn(w)->planet[p] != nullptr && rt::nn(rt::nn(w)->planet[p])->owner == uVPAData::v.player) {
        (*rt::nn(inP))[p] = uAuxF::Yes;
      }
    }
    // 1.0.32: clans dropped on a planet nobody has a record of: a free one, or one of somebody whose clans are not known
    for (i = 1; i <= uVPAData::NUM_SHIPS; i++) {
      const uVPAData::SRec* t = src->ship[i];
      if (t != nullptr && t->owner == uVPAData::v.player && t->CC > 0 && t->CPl >= 1 && t->CPl <= uVPAData::NUM_PLANETS && w->planet[t->CPl] == nullptr) {
        uVPAData::PRec*& q0 = w->planet[t->CPl];
        rt::new_(q0);
        rt::fill(q0, (int)sizeof(uVPAData::PRec), (int)255);
        rt::cassign(q0->fcode, rt::lit("???"));
        q0->owner = 0;
        q0->when = q0->when0 = tno;
        q0->Nrace = q0->natives = q0->Ngovt = q0->Ctax = q0->Ntax = q0->build = 0;
        q0->climate = 50;                                  // not known
      }
    }
    // one run for every planet of interest
    for (rt::Up f51(p, 1, uVPAData::NUM_PLANETS); f51.go; f51.next()) {
      if (!(*rt::nn(inP))[p] || rt::nn(w)->planet[p] == nullptr) {
        continue;
      }
      orig = (*rt::nn(rt::nn(w)->planet[p]));
      hadB = rt::nn(w)->base[p] != nullptr;
      if (hadB) {
        origB = (*rt::nn(rt::nn(w)->base[p]));
      }
      {
        auto& w13 = (*rt::nn(rt::nn(w)->planet[p]));
        if (w13.owner <= 0 && w->eplan[p].owner >= 1 && w->eplan[p].owner <= 12) {      // 1.0.32: somebody's, the clans not known
          w13.owner = w->eplan[p].owner;
          w13.colonists = -1;
        }
        if (w13.owner > 0 && w13.owner != uVPAData::v.player) {
          if (w13.colonists <= 0) {
            w13.colonists = 20000000;                      // not to be taken in the simulation
          } else if (w13.defense < 0) {
            w13.defense = uNuRules::MostDefense(w13.colonists);
          }
        }
        if (w13.owner != uVPAData::v.player && w13.natives <= 0) {
          w13.natives = 0;
          w13.Nrace = w13.Ngovt = w13.Ntax = 0;
          w13.Nstat = 100;                                 // 1.0.32: -1 = not known, no civil war
        }
        if (w13.climate < 0 || w13.climate > 100) {
          w13.climate = 50;                                // 1.0.32: not known; the clans that land must not die of it
        }
        if (w13.owner != uVPAData::v.player) {
          if (w13.N < 0) {
            w13.N = 0;
          }
          if (w13.T < 0) {
            w13.T = 0;
          }
          if (w13.D < 0) {
            w13.D = 0;
          }
          if (w13.M < 0) {
            w13.M = 0;
          }
          if (w13.supplies < 0) {
            w13.supplies = 0;
          }
          if (w13.funds < 0) {
            w13.funds = 0;
          }
          if (w13.colonists < 0) {
            w13.colonists = 0;
          }
          if (w13.Nc < 0) {
            w13.Nc = 0;
          }
          if (w13.Tc < 0) {
            w13.Tc = 0;
          }
          if (w13.Dc < 0) {
            w13.Dc = 0;
          }
          if (w13.Mc < 0) {
            w13.Mc = 0;
          }
          if (w13.Nm < 0) {
            w13.Nm = 0;
          }
          if (w13.Tm < 0) {
            w13.Tm = 0;
          }
          if (w13.Dm < 0) {
            w13.Dm = 0;
          }
          if (w13.Mm < 0) {
            w13.Mm = 0;
          }
          if (w13.mines < 0) {
            w13.mines = 0;
          }
          if (w13.factories < 0) {
            w13.factories = 0;
          }
          if (w13.defense < 0) {
            w13.defense = 0;
          }
        }
      }
      uVPAData::v.lplan = rt::nn(w)->planet[p];
      uVPAData::v.lbase = rt::nn(w)->base[p];
      Fill();
      uBuilding::RunHost(p, buf);
      if (const i16 now = w->planet[p]->owner; now != orig.owner) {      // 1.0.32: the clans have landed
        if (now >= 0) {
          w->eplan[p].owner = (u8)now;
          w->eplan[p].when = tno + 1;
          if (now == 0) {
            w->eplan[p].activity &= ~uVPAData::EP_Base;
          }
        }
        if (now == uVPAData::v.player) {
          uSimul::Log(rt::cat(rt::sv(uSimul::PlName(p)), orig.owner > 0 ? rt::lit(": taken from ") : rt::lit(": new colony"), orig.owner > 0 ? rt::sv(uVPAData::v.RaceName[orig.owner]) : rt::lit("")));
        } else if (now == 0 && orig.owner > 0) {
          uSimul::Log(rt::cat(rt::sv(uSimul::PlName(p)), rt::lit(": ground combat ends in a tie")));
          if (w->base[p] != nullptr) {
            rt::freemem((void*)w->base[p]);
            w->base[p] = nullptr;
          }
          orig.owner = 0;
        }
      }
      // the ship as the run of its starting planet leaves it: what the planet
      // gives or takes before the move (gather, dump, ...) is in it
      for (rt::Up f52(i, 1, uVPAData::NUM_SHIPS); f52.go; f52.next()) {
        if (startpl[i] == p && (*rt::nn(buf))[i] != nullptr && rt::nn(w)->ship[i] != nullptr) {
          (*rt::nn(rt::nn(w)->ship[i])) = (*rt::nn((*rt::nn(buf))[i]));
        }
      }
      TakeTows(p);
      // 4.1.81
      if (rt::nn(rt::nn(w)->planet[p])->owner != uVPAData::v.player && orig.owner != uVPAData::v.player && orig.owner != 0) {
        const i32 left = w->planet[p]->colonists;
        Bool fought = false;                               // 1.0.32: the losses stay
        for (i = 1; i <= uVPAData::NUM_SHIPS; i++) {
          fought = fought || (src->ship[i] != nullptr && src->ship[i]->owner == uVPAData::v.player && src->ship[i]->CC > 0 && src->ship[i]->CPl == p);
        }
        (*rt::nn(rt::nn(w)->planet[p])) = orig;
        if (fought && orig.colonists > 0) {
          w->planet[p]->colonists = std::min<i32>(orig.colonists, left);
          uSimul::Log(rt::cat(rt::sv(uSimul::PlName(p)), rt::lit(": ground combat lost")));
        } else if (fought) {
          uSimul::Log(rt::cat(rt::sv(uSimul::PlName(p)), rt::lit(": ground combat, clans not known")));
        }
        if (hadB) {
          (*rt::nn(rt::nn(w)->base[p])) = origB;
        }
      } else {
        {
          auto& w14 = (*rt::nn(rt::nn(w)->planet[p]));
          w14.when = tno + 1;
          rt::nn(w)->newplan[p] = uVPAData::NP_See_It;
          if (w14.build == 1 && rt::nn(w)->base[p] == nullptr && w14.owner == uVPAData::v.player) {
            // the base ordered last turn is there
            rt::new_(rt::nn(w)->base[p]);
            rt::fill((rt::nn(w)->base[p]), (int)sizeof(uVPAData::BRec), (int)0);
            {
              auto& w15 = (*rt::nn(rt::nn(w)->base[p]));
              w15.owner = uVPAData::v.player;
              w15.El = 1;
              w15.Hl = 1;
              w15.Wl = 1;
              w15.Tl = 1;
            }
            w14.build = 0;
          }
        }
      }
    }
    if (uVPAData::v.Addon.NUNS) {
      // 4.1.67: no supplies in this game - NU pays MC
      for (rt::Up f53(p, 1, uVPAData::NUM_PLANETS); f53.go; f53.next()) {
        if (rt::nn(w)->planet[p] != nullptr && rt::nn(rt::nn(w)->planet[p])->owner == uVPAData::v.player) {
          {
            auto& w16 = (*rt::nn(rt::nn(w)->planet[p]));
            if (w16.supplies > 0) {
              w16.funds += w16.supplies;
              w16.supplies = 0;
            }
          }
        }
      }
      for (rt::Up f54(i, 1, uVPAData::NUM_SHIPS); f54.go; f54.next()) {
        if (rt::nn(w)->ship[i] != nullptr && rt::nn(rt::nn(w)->ship[i])->owner == uVPAData::v.player) {
          {
            auto& w17 = (*rt::nn(rt::nn(w)->ship[i]));
            if (w17.Sup > 0) {
              w17.credits += w17.Sup;
              w17.Sup = 0;
            }
          }
        }
      }
    }
    // the own ships after the turn
    for (rt::Up f55(i, 1, uVPAData::NUM_SHIPS); f55.go; f55.next()) {
      s = rt::nn(w)->ship[i];
      if ((s == nullptr || rt::nn(src)->ship[i] == nullptr) || rt::nn(rt::nn(src)->ship[i])->owner != uVPAData::v.player) {
        continue;
      }
      p = endpl[i];
      if (rt::nn((*rt::nn(pre))[i])->mission == 6 && p > 0 && rt::nn(w)->planet[p] != nullptr && rt::in(rt::nn(rt::nn(w)->planet[p])->owner, {{0,0}, {uVPAData::v.player,uVPAData::v.player}})) {
        // colonised / taken apart over the planet
        rt::freemem((void*)rt::nn(w)->ship[i]);
        rt::nn(w)->ship[i] = nullptr;
        uSimul::Log(rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(i)), rt::lit(" colonises "), rt::sv(uSimul::PlName(p))));
        continue;
      }
      q = startpl[i];
      if (q > 0 && rt::nn(src)->base[q] != nullptr && rt::nn(rt::nn(src)->base[q])->owner == uVPAData::v.player && rt::nn(rt::nn(src)->base[q])->fOp == 2 && rt::nn(rt::nn(src)->base[q])->fShip == i) {
        // recycled
        rt::freemem((void*)rt::nn(w)->ship[i]);
        rt::nn(w)->ship[i] = nullptr;
        continue;
      }
      if (p > 0 && p != startpl[i] && rt::nn(w)->base[p] != nullptr && rt::nn(rt::nn(w)->base[p])->owner == uVPAData::v.player && rt::nn(rt::nn(w)->base[p])->order == 4 && rt::nn(rt::nn(w)->planet[p])->owner == uVPAData::v.player && rt::nn(s)->weapons + rt::nn(s)->launchers + rt::nn(s)->bays == 0) {
        {
          auto& w18 = (*rt::nn(s));
          w18.T = 0;
          w18.D = 0;
          w18.M = 0;
          w18.credits = 0;
          w18.Sup = 0;
        }
      }
      // unloaded there (base order 4)
      {
        auto& w19 = (*rt::nn(s));
        w19.CN = 0;
        w19.CT = 0;
        w19.CD = 0;
        w19.CM = 0;
        w19.CC = 0;
        w19.CS = 0;
        w19.CPl = 0;
        w19.TN = 0;
        w19.TT = 0;
        w19.TD = 0;
        w19.TM = 0;
        w19.TC = 0;
        w19.TS = 0;
        w19.TSh = 0;
        w19.when = tno + 1;
      }
      // ion storm drag
      uSimul::UseData(src, tno);
      if (!uNuRules::IonSafe(i) && uVPAData::IonDragAt(rt::nn(rt::nn(src)->ship[i])->x, rt::nn(rt::nn(src)->ship[i])->y, 1, idr) && (idr.prob >= 50 || !uVPAData::v.Addon.NU)) {
        // 4.1.71: THost/PHost always
        rt::nn(s)->x += idr.dx;
        rt::nn(s)->y += idr.dy;
      }
      uSimul::UseData(w, tno);
    }
    // 4.1.62: a tow that failed in a field stays ordered for the next turn
    for (rt::Up f56(i, 1, uVPAData::NUM_SHIPS); f56.go; f56.next()) {
      if (towoff[i] && (*rt::nn(pre))[i] != nullptr) {
        rt::nn((*rt::nn(pre))[i])->mission = 7;
        if (rt::nn(w)->ship[i] != nullptr) {
          rt::nn(rt::nn(w)->ship[i])->mission = 7;
        }
      }
    }
    // 4.1.81: towing: the order stays while the tow holds; the towed ship has warp 0 and its place
    // as waypoint, as the hosts leave it (before: its own waypoint and warp)
    for (rt::Up f57(i, 1, uVPAData::NUM_SHIPS); f57.go; f57.next()) {
      if (((*rt::nn(pre))[i] == nullptr || rt::nn((*rt::nn(pre))[i])->owner != uVPAData::v.player) || rt::nn((*rt::nn(pre))[i])->mission != 7) {
        continue;
      }
      j = rt::nn((*rt::nn(pre))[i])->tow_ship;
      if (tRes[i] != uBuilding::trNone && j >= 1 && j <= uVPAData::NUM_SHIPS) {
        SayTow(i, j);
      }
      if (rt::nn(w)->ship[i] == nullptr) {
        continue;
      }
      {
        auto& w20 = (*rt::nn(rt::nn(w)->ship[i]));
        w20.mission = 7;
        if (rt::in(tRes[i], {{uBuilding::trNone,uBuilding::trFree}, {uBuilding::trFuel,uBuilding::trFuel}}) && tBy[i] == 0) {
          w20.tow_ship = j;
        } else {
          w20.tow_ship = 0;
        }
        if (uVPAData::v.Addon.NU && rt::in(tRes[i], {{uBuilding::trHold,uBuilding::trAssume}}) && w20.fuel <= 0 && uVPAData::c.Race[w20.owner] != 12 && !uNuGame::NuSetOn(rt::AStr(rt::lit("unlimitedfuel")))) {
          // client MoveShip
          w20.warp = 0;
          w20.mission = 1;
          w20.tow_ship = 0;
          uSimul::NoteTow(tno + 1, i, uptcgraph::LightRed, rt::PStr<32>(rt::lit("no fuel left: tow order ended")), rt::PStr<255>(rt::lit(": no fuel left, the tow order ends")));
        }
      }
    }
    // the primary orders of the own starbases (after the move)
    uSimul::BaseOrders(w);
    // a base fixing or recycling a ship of the same planet: fShip goes
    for (rt::Up f58(p, 1, uVPAData::NUM_PLANETS); f58.go; f58.next()) {
      if (rt::nn(w)->base[p] != nullptr && rt::nn(rt::nn(w)->base[p])->owner == uVPAData::v.player) {
        {
          auto& w21 = (*rt::nn(rt::nn(w)->base[p]));
          w21.fOp = 0;
          w21.fShip = 0;
        }
      }
    }
    // foreign ships go on along their course
    uSimul::UseData(w, tno);
    // 4.1.62: ForeignHeld reads the current data
    for (rt::Up f59(i, 1, uVPAData::NUM_SHIPS); f59.go; f59.next()) {
      s = rt::nn(w)->ship[i];
      if ((s == nullptr || rt::nn(src)->ship[i] == nullptr) || rt::nn(rt::nn(src)->ship[i])->owner == uVPAData::v.player) {
        continue;
      }
      if (rt::nn(rt::nn(src)->ship[i])->when != tno) {
        continue;
      }
      if (tBy[i] != 0) {
        // 4.1.81: towed by an own ship: where the tower is
        if (rt::nn(w)->ship[tBy[i]] != nullptr) {
          rt::nn(s)->x = tEnd[i].x;
          rt::nn(s)->y = tEnd[i].y;
          rt::nn(s)->warp = tEnd[i].warp;
          rt::nn(s)->wx = tEnd[i].wx;
          rt::nn(s)->wy = tEnd[i].wy;
          if (tRes[tBy[i]] != uBuilding::trFree && tBy[tBy[i]] == 0) {
            rt::nn(s)->x = rt::nn(rt::nn(w)->ship[tBy[i]])->x;
            rt::nn(s)->y = rt::nn(rt::nn(w)->ship[tBy[i]])->y;
          }
          // + ion storm drag
          if (rt::nn(s)->mission == 7) {
            rt::nn(s)->tow_ship = 0;
          }
          rt::nn(s)->when = tno + 1;
          continue;
        }
      }
      {
        auto& w22 = (*rt::nn(s));
        uSimul::ForeignMoveD(w, i, w22.x, w22.y, tx, ty);
        // 4.1.79: was here
        w22.wx -= tx;
        w22.wy -= ty;
        w22.when = tno + 1;
      }
    }
    for (const TCut& c_ : cuts) {
      if (uVPAData::SRec* t = rt::nn(w)->ship[c_.ship]; t != nullptr) {
        t->x = c_.x;
        t->y = c_.y;
        t->wx = 0;
        t->wy = 0;
      }
    }
    // ion storms
    for (rt::Up f60(i, 1, 50); f60.go; f60.next()) {
      if (rt::nn(w)->ion[i] != nullptr) {
        {
          auto& w23 = (*rt::nn(rt::nn(w)->ion[i]));
          if (!uVPAData::v.Addon.NU) {
            w23.warp = uVPAData::IonWarpRange(rt::nn(w)->ion[i], ic1, ic2);
          }
          // 4.1.71: THost/PHost speed rules
          uSimul::MoveBy(w23.x, w23.y, w23.heading, w23.warp);
        }
      }
    }
    if (!phFirst) {
      DecayFields();
    }
    // 1.0.36: every field is one turn on, so what was seen now is still known (Alt-E, sweeping) and decays only once
    for (i = 1; i <= uVPAData::NUM_MINES; i++) {
      if (uVPAData::MRec* m = rt::nn(w)->mines[i]; m != nullptr) {
        m->when = m->owner == uVPAData::v.player ? tno + 1 : m->when + 1;
      }
    }
    // new ships
    uSimul::BuildShips(w, tno + 1);
    // fights
    uVPAData::v.turn = tno + 1;
    if (risk != nullptr) {
      uSimul::RateFights(w, risk);
    }
    for (rt::Up f62(i, 1, uVPAData::NUM_SHIPS); f62.go; f62.next()) {
      if ((*rt::nn(buf))[i] != nullptr) {
        rt::freemem((void*)(*rt::nn(buf))[i]);
      }
      if ((*rt::nn(pre))[i] != nullptr) {
        rt::freemem((void*)(*rt::nn(pre))[i]);
      }
    }
    rt::freemem((void*)buf);
    rt::freemem((void*)pre);
    rt::freemem((void*)endp);
    rt::freemem((void*)inP);
    uBuilding::v.SimRun = uAuxF::No;
    uSimul::RestGlob(g);
    uVPAData::SetSPlan();
    HostStep_r = w;
    return HostStep_r;
  }
};
uVPAData::TurnData* HostStep(uVPAData::TurnData* src, i16 tno, uVPAData::SimRiskArr* risk) {
  uBuilding::SimClone = tno == uSimul::pv.SimT0;
  HostStep_F f_{src, tno, risk};
  return f_.run();
}

// ---------------------------------------------------------------------
// orders: what differs between S and E is applied to other data
Bool Pay(uVPAData::PRec* p, i32 mc, i32 tno, i32 d, i32 m) {
  Bool Pay_r;
  Pay_r = uAuxF::No;
  if ((((i64)rt::nn(p)->funds + rt::nn(p)->supplies < mc || rt::nn(p)->T < tno) || rt::nn(p)->D < d) || rt::nn(p)->M < m) {
    return Pay_r;
  }
  rt::nn(p)->funds -= mc;
  if (rt::nn(p)->funds < 0) {
    rt::nn(p)->supplies += rt::nn(p)->funds;
    rt::nn(p)->funds = 0;
  }
  rt::nn(p)->T -= tno;
  rt::nn(p)->D -= d;
  rt::nn(p)->M -= m;
  Pay_r = uAuxF::Yes;
  return Pay_r;
}

Bool ShipOrdersDiffer(uVPAData::SRec* a, uVPAData::SRec* b) {
  Bool ShipOrdersDiffer_r;
  ShipOrdersDiffer_r = uAuxF::Yes;
  if (a == nullptr || b == nullptr) {
    ShipOrdersDiffer_r = a != b;
    return ShipOrdersDiffer_r;
  }
  if (!uSimul::SameFC(rt::nn(a)->fcode, rt::nn(b)->fcode)) {
    return ShipOrdersDiffer_r;
  }
  if (rt::nn(a)->warp != rt::nn(b)->warp) {
    return ShipOrdersDiffer_r;
  }
  if (rt::nn(a)->x + rt::nn(a)->wx != rt::nn(b)->x + rt::nn(b)->wx || rt::nn(a)->y + rt::nn(a)->wy != rt::nn(b)->y + rt::nn(b)->wy) {
    return ShipOrdersDiffer_r;
  }
  if (((rt::nn(a)->mission != rt::nn(b)->mission || rt::nn(a)->enemy != rt::nn(b)->enemy) || rt::nn(a)->tow_ship != rt::nn(b)->tow_ship) || rt::nn(a)->intr_ship != rt::nn(b)->intr_ship) {
    return ShipOrdersDiffer_r;
  }
  if (((((((rt::nn(a)->fuel != rt::nn(b)->fuel || rt::nn(a)->T != rt::nn(b)->T) || rt::nn(a)->D != rt::nn(b)->D) || rt::nn(a)->M != rt::nn(b)->M) || rt::nn(a)->Sup != rt::nn(b)->Sup) || rt::nn(a)->colonists != rt::nn(b)->colonists) || rt::nn(a)->credits != rt::nn(b)->credits) || rt::nn(a)->TFnum != rt::nn(b)->TFnum) {
    return ShipOrdersDiffer_r;
  }
  if (((((((((((rt::nn(a)->CN != rt::nn(b)->CN || rt::nn(a)->CT != rt::nn(b)->CT) || rt::nn(a)->CD != rt::nn(b)->CD) || rt::nn(a)->CM != rt::nn(b)->CM) || rt::nn(a)->CC != rt::nn(b)->CC) || rt::nn(a)->CS != rt::nn(b)->CS) || rt::nn(a)->TN != rt::nn(b)->TN) || rt::nn(a)->TT != rt::nn(b)->TT) || rt::nn(a)->TD != rt::nn(b)->TD) || rt::nn(a)->TM != rt::nn(b)->TM) || rt::nn(a)->TC != rt::nn(b)->TC) || rt::nn(a)->TS != rt::nn(b)->TS) {
    return ShipOrdersDiffer_r;
  }
  if (rt::cmp(rt::sv(rt::nn(a)->name), rt::sv(rt::nn(b)->name)) != 0) {
    return ShipOrdersDiffer_r;
  }
  ShipOrdersDiffer_r = uAuxF::No;
  return ShipOrdersDiffer_r;
}

Bool PlanOrdersDiffer(uVPAData::PRec* a, uVPAData::PRec* b, uVPAData::BRec* ba, uVPAData::BRec* bb) {
  Bool PlanOrdersDiffer_r;
  PlanOrdersDiffer_r = uAuxF::Yes;
  if (a == nullptr || b == nullptr) {
    PlanOrdersDiffer_r = a != b;
    return PlanOrdersDiffer_r;
  }
  if (!uSimul::SameFC(rt::nn(a)->fcode, rt::nn(b)->fcode)) {
    return PlanOrdersDiffer_r;
  }
  if ((rt::nn(a)->mines != rt::nn(b)->mines || rt::nn(a)->factories != rt::nn(b)->factories) || rt::nn(a)->defense != rt::nn(b)->defense) {
    return PlanOrdersDiffer_r;
  }
  if ((rt::nn(a)->Ctax != rt::nn(b)->Ctax || rt::nn(a)->Ntax != rt::nn(b)->Ntax) || rt::nn(a)->build != rt::nn(b)->build) {
    return PlanOrdersDiffer_r;
  }
  if (ba != nullptr && bb != nullptr) {
    if (rt::cmpbyte(ba, bb, (int)sizeof(uVPAData::BRec)) != 0) {
      return PlanOrdersDiffer_r;
    }
  }
  PlanOrdersDiffer_r = uAuxF::No;
  return PlanOrdersDiffer_r;
}

// field of a ship / planet by number: 1 fuel/N, 2 T, 3 D, 4 M, 5 supplies,
// 6 colonists, 7 credits/funds
i32 ShipF(uVPAData::SRec* s, i16 k) {
  i32 ShipF_r;
  switch (k) {
  case 1: {
    ShipF_r = rt::nn(s)->fuel;
    break;
  }
  case 2: {
    ShipF_r = rt::nn(s)->T;
    break;
  }
  case 3: {
    ShipF_r = rt::nn(s)->D;
    break;
  }
  case 4: {
    ShipF_r = rt::nn(s)->M;
    break;
  }
  case 5: {
    ShipF_r = rt::nn(s)->Sup;
    break;
  }
  case 6: {
    ShipF_r = rt::nn(s)->colonists;
    break;
  }
  case 7: {
    ShipF_r = rt::nn(s)->credits + uAuxF::IIF(rt::nn(s)->mission >= 900, rt::nn(s)->tow_ship, 0);
    break;
  }
  default: {
    ShipF_r = 0;
    break;
  }
  }
  return ShipF_r;
}

// what the ship holds including what it gives away this turn
i32 ShipAll(uVPAData::SRec* s, i16 k) {
  i32 ShipAll_r;
  switch (k) {
  case 1: {
    ShipAll_r = (i32)rt::nn(s)->fuel + rt::nn(s)->CN + rt::nn(s)->TN;
    break;
  }
  case 2: {
    ShipAll_r = (i32)rt::nn(s)->T + rt::nn(s)->CT + rt::nn(s)->TT;
    break;
  }
  case 3: {
    ShipAll_r = (i32)rt::nn(s)->D + rt::nn(s)->CD + rt::nn(s)->TD;
    break;
  }
  case 4: {
    ShipAll_r = (i32)rt::nn(s)->M + rt::nn(s)->CM + rt::nn(s)->TM;
    break;
  }
  case 5: {
    ShipAll_r = (i32)rt::nn(s)->Sup + rt::nn(s)->CS + rt::nn(s)->TS;
    break;
  }
  case 6: {
    ShipAll_r = (i32)rt::nn(s)->colonists + rt::nn(s)->CC + rt::nn(s)->TC;
    break;
  }
  case 7: {
    ShipAll_r = uSimul::ShipF(s, 7);
    break;
  }
  default: {
    ShipAll_r = 0;
    break;
  }
  }
  return ShipAll_r;
}

void ShipAdd(uVPAData::SRec* s, i16 k, i32 v_) {
  switch (k) {
  case 1: {
    rt::nn(s)->fuel += v_;
    break;
  }
  case 2: {
    rt::nn(s)->T += v_;
    break;
  }
  case 3: {
    rt::nn(s)->D += v_;
    break;
  }
  case 4: {
    rt::nn(s)->M += v_;
    break;
  }
  case 5: {
    rt::nn(s)->Sup += v_;
    break;
  }
  case 6: {
    rt::nn(s)->colonists += v_;
    break;
  }
  case 7: {
    rt::nn(s)->credits += v_;
    break;
  }
  }
}

i32 PlanF(uVPAData::PRec* p, i16 k) {
  i32 PlanF_r;
  switch (k) {
  case 1: {
    PlanF_r = rt::nn(p)->N;
    break;
  }
  case 2: {
    PlanF_r = rt::nn(p)->T;
    break;
  }
  case 3: {
    PlanF_r = rt::nn(p)->D;
    break;
  }
  case 4: {
    PlanF_r = rt::nn(p)->M;
    break;
  }
  case 5: {
    PlanF_r = rt::nn(p)->supplies;
    break;
  }
  case 6: {
    PlanF_r = rt::nn(p)->colonists;
    break;
  }
  case 7: {
    PlanF_r = rt::nn(p)->funds;
    break;
  }
  default: {
    PlanF_r = 0;
    break;
  }
  }
  return PlanF_r;
}

void PlanAdd(uVPAData::PRec* p, i16 k, i32 v_) {
  switch (k) {
  case 1: {
    rt::nn(p)->N += v_;
    break;
  }
  case 2: {
    rt::nn(p)->T += v_;
    break;
  }
  case 3: {
    rt::nn(p)->D += v_;
    break;
  }
  case 4: {
    rt::nn(p)->M += v_;
    break;
  }
  case 5: {
    rt::nn(p)->supplies += v_;
    break;
  }
  case 6: {
    rt::nn(p)->colonists += v_;
    break;
  }
  case 7: {
    rt::nn(p)->funds += v_;
    break;
  }
  }
}

i32 FreeRoom(uVPAData::SRec* s, i16 k) {
  i32 FreeRoom_r;
  if (rt::nn(s)->hull < 1 || rt::nn(s)->hull > uVPAData::NUM_HULLS) {
    FreeRoom_r = 0;
    return FreeRoom_r;
  }
  switch (k) {
  case 1: {
    FreeRoom_r = uVPAData::v.Hulls[rt::nn(s)->hull].fuel - rt::nn(s)->fuel;
    break;
  }
  case 7: {
    FreeRoom_r = 10000 - rt::nn(s)->credits;
    break;
  }
  default: {
    FreeRoom_r = (i32)uVPAData::v.Hulls[rt::nn(s)->hull].cargo - rt::nn(s)->T - rt::nn(s)->D - rt::nn(s)->M - rt::nn(s)->Sup - rt::nn(s)->colonists - uAuxF::IIF(rt::nn(s)->TFnum > 0, rt::nn(s)->TFnum, 0);
    break;
  }
  }
  return FreeRoom_r;
}

void Touch(uVPAData::xtype xt, i16 n) {
  if (uSimul::pv.Takeover) {
    uVPAData::ChangeData(xt, n);
  }
}

// the orders between a (start) and b (with the orders), applied to d.
// The real host counts what a planet buys before the ships load.
struct ApplyOrders_F {
  uVPAData::TurnData* a0;
  uVPAData::TurnData* b0;
  uVPAData::TurnData* d0;
  i16 tno;
  uSimul::TGlob g;
  i16 i;
  i16 p;
  i16 k;
  i16 lv;
  i16 x;
  uVPAData::SRec* a;
  uVPAData::SRec* b;
  uVPAData::SRec* d;
  uVPAData::PRec* pa;
  uVPAData::PRec* pb;
  uVPAData::PRec* pd;
  uVPAData::BRec* bsA;
  uVPAData::BRec* bsB;
  uVPAData::BRec* bsD;
  i32 delta;
  i32 amt;
  i32 want;
  rt::Arr<rt::Arr<i32,1,7>,1,2047> net;
  Bool selS_;
  Bool selP_;
  uVPAData::TFullPrice c_;
  i16 h;
  i16 lvl0;
  i16 oldtax;
  uVPAData::SRec* tow;
  uVPAData::SRec tsh;
  Bool SOk(i16 i) {
    Bool SOk_r;
    SOk_r = !uSimul::pv.UseSel || (*rt::nn(uSimul::pv.SelS))[i];
    return SOk_r;
  }
  Bool POk(i16 p) {
    Bool POk_r;
    POk_r = !uSimul::pv.UseSel || (*rt::nn(uSimul::pv.SelP))[p];
    return POk_r;
  }
  i16 Partner(uVPAData::SRec* s) {
    i16 q;
    i16 Partner_r;
    Partner_r = 0;
    q = uSimul::PlanetAt(d0, rt::nn(s)->x, rt::nn(s)->y);
    if (q > 0 && rt::nn(d0)->planet[q] != nullptr && rt::nn(rt::nn(d0)->planet[q])->owner == uVPAData::v.player) {
      Partner_r = q;
    }
    return Partner_r;
  }
  void run() {
    uSimul::SaveGlob(g);
    uSimul::UseData(d0, tno);
    rt::fill(&net, 57316, (int)0);
    // 1. what each ship gives or takes; unloading first
    for (rt::Up f63(i, 1, uVPAData::NUM_SHIPS); f63.go; f63.next()) {
      a = rt::nn(a0)->ship[i];
      b = rt::nn(b0)->ship[i];
      d = rt::nn(d0)->ship[i];
      if ((((a == nullptr || b == nullptr) || rt::nn(a)->owner != uVPAData::v.player) || rt::nn(b)->owner != uVPAData::v.player) || !SOk(i)) {
        continue;
      }
      if (!uSimul::ShipOrdersDiffer(a, b)) {
        continue;
      }
      if (d == nullptr || rt::nn(d)->owner != uVPAData::v.player) {
        uSimul::Log(rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(i)), rt::lit(" "), rt::sv(uSimul::ShipName(b)), rt::lit(": no longer yours - skipped")));
        continue;
      }
      for (rt::Up f64(k, 1, 7); f64.go; f64.next()) {
        net[i][k] = (i64)uSimul::ShipAll(b, k) - uSimul::ShipAll(a, k);
      }
      p = Partner(d);
      for (rt::Up f65(k, 1, 7); f65.go; f65.next()) {
        if (net[i][k] < 0) {
          if (p == 0) {
            uSimul::Log(rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(i)), rt::lit(": no own planet here, "), rt::sv(uSimul::pc.FName[k]), rt::lit(" not unloaded")));
            net[i][k] = 0;
            continue;
          }
          amt = uAuxF::MinL(-(i64)net[i][k], (i64)uSimul::ShipF(d, k) - uAuxF::IIF(k == 7, uAuxF::IIF(rt::nn(d)->mission >= 900, rt::nn(d)->tow_ship, 0), 0));
          if (amt < 0) {
            amt = 0;
          }
          if (amt < -(i64)net[i][k]) {
            uSimul::Log(rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(i)), rt::lit(": only "), rt::sv(uStrF::NStr0(amt)), rt::lit(" "), rt::sv(uSimul::pc.FName[k]), rt::lit(" unloaded")));
          }
          uSimul::ShipAdd(d, k, -(i64)amt);
          uSimul::PlanAdd(rt::nn(d0)->planet[p], k, amt);
          uSimul::Touch(uVPAData::Sh, i);
          uSimul::Touch(uVPAData::Pl, p);
          net[i][k] = 0;
        }
      }
    }
    // 2. planets and bases
    for (rt::Up f66(p, 1, uVPAData::NUM_PLANETS); f66.go; f66.next()) {
      pa = rt::nn(a0)->planet[p];
      pb = rt::nn(b0)->planet[p];
      pd = rt::nn(d0)->planet[p];
      bsA = rt::nn(a0)->base[p];
      bsB = rt::nn(b0)->base[p];
      bsD = rt::nn(d0)->base[p];
      if ((((pa == nullptr || pb == nullptr) || rt::nn(pa)->owner != uVPAData::v.player) || rt::nn(pb)->owner != uVPAData::v.player) || !POk(p)) {
        continue;
      }
      if (!uSimul::PlanOrdersDiffer(pa, pb, bsA, bsB)) {
        continue;
      }
      if (pd == nullptr || rt::nn(pd)->owner != uVPAData::v.player) {
        uSimul::Log(rt::cat(rt::lit("Planet "), rt::sv(uStrF::NStr0(p)), rt::lit(" "), rt::sv(uSimul::PlName(p)), rt::lit(": no longer yours - skipped")));
        continue;
      }
      uSimul::Touch(uVPAData::Pl, p);
      ++uSimul::pv.SimTookP;
      if (!uSimul::SameFC(rt::nn(pa)->fcode, rt::nn(pb)->fcode)) {
        rt::nn(pd)->fcode = rt::nn(pb)->fcode;
      }
      // structures
      for (rt::Up f67(k, 1, 3); f67.go; f67.next()) {
        switch (k) {
        case 1: {
          delta = rt::nn(pb)->mines - rt::nn(pa)->mines;
          want = uVPAData::MaxPlanetStruct(pd, 200) - rt::nn(pd)->mines;
          x = 4;
          break;
        }
        case 2: {
          delta = rt::nn(pb)->factories - rt::nn(pa)->factories;
          want = uVPAData::MaxPlanetStruct(pd, 100) - rt::nn(pd)->factories;
          x = 3;
          break;
        }
        default: {
          {
            delta = rt::nn(pb)->defense - rt::nn(pa)->defense;
            want = uVPAData::MaxPlanetStruct(pd, 50) - rt::nn(pd)->defense;
            x = 10;
          }
          break;
        }
        }
        if (delta <= 0) {
          continue;
        }
        amt = uAuxF::MinL(delta, want);
        while (amt > 0 && ((i64)rt::nn(pd)->funds + rt::nn(pd)->supplies < (i64)amt * x + amt || rt::nn(pd)->supplies < amt)) {
          --amt;
        }
        if (amt > 0) {
          uSimul::Pay(pd, (i64)amt * x, 0, 0, 0);
          rt::nn(pd)->supplies -= amt;
          switch (k) {
          case 1: {
            rt::nn(pd)->mines += amt;
            break;
          }
          case 2: {
            rt::nn(pd)->factories += amt;
            break;
          }
          case 3: {
            rt::nn(pd)->defense += amt;
            break;
          }
          }
        }
        if (amt < delta) {
          uSimul::Log(rt::cat(rt::lit("Planet "), rt::sv(uStrF::NStr0(p)), rt::lit(": only "), rt::sv(uStrF::NStr0(amt)), rt::lit(" of "), rt::sv(uStrF::NStr0(delta)), rt::lit(" "), rt::sv(uSimul::IIFS(k == 1, rt::PStr<255>(rt::lit("mines")), uSimul::IIFS(k == 2, rt::PStr<255>(rt::lit("factories")), rt::PStr<255>(rt::lit("defence posts"))))), rt::lit(" built")));
        }
      }
      // a new base
      if (rt::nn(pb)->build == 1 && rt::nn(pa)->build != 1 && bsD == nullptr && rt::nn(pd)->build != 1) {
        if (uVPAData::v.Addon.NU && uVPAData::NuPlanetoid(p)) {
          uVPAData::PlanetoidBaseCost(pd, c_);
        } else {
          uVPAData::GetBaseCost(uVPAData::v.player, c_);
        }
        if (uSimul::Pay(pd, c_.MC, c_.Tri, c_.Dur, c_.Mol)) {
          rt::nn(pd)->build = 1;
        } else {
          uSimul::Log(rt::cat(rt::lit("Planet "), rt::sv(uStrF::NStr0(p)), rt::lit(": starbase not affordable - not ordered")));
        }
      }
      // the base
      if (bsA != nullptr && bsB != nullptr && bsD != nullptr && rt::nn(bsD)->owner == uVPAData::v.player) {
        uSimul::Touch(uVPAData::Ba, p);
        // tech
        for (rt::Up f68(lv, 1, 4); f68.go; f68.next()) {
          switch (lv) {
          case 1: {
            lvl0 = rt::nn(bsA)->El;
            h = rt::nn(bsB)->El;
            break;
          }
          case 2: {
            lvl0 = rt::nn(bsA)->Hl;
            h = rt::nn(bsB)->Hl;
            break;
          }
          case 3: {
            lvl0 = rt::nn(bsA)->Wl;
            h = rt::nn(bsB)->Wl;
            break;
          }
          default: {
            {
              lvl0 = rt::nn(bsA)->Tl;
              h = rt::nn(bsB)->Tl;
            }
            break;
          }
          }
          if (h <= lvl0) {
            continue;
          }
          switch (lv) {
          case 1: {
            x = rt::nn(bsD)->El;
            break;
          }
          case 2: {
            x = rt::nn(bsD)->Hl;
            break;
          }
          case 3: {
            x = rt::nn(bsD)->Wl;
            break;
          }
          default: {
            x = rt::nn(bsD)->Tl;
            break;
          }
          }
          while (x < h && uSimul::Pay(pd, (i32)x * 100, 0, 0, 0)) {
            ++x;
          }
          switch (lv) {
          case 1: {
            rt::nn(bsD)->El = x;
            break;
          }
          case 2: {
            rt::nn(bsD)->Hl = x;
            break;
          }
          case 3: {
            rt::nn(bsD)->Wl = x;
            break;
          }
          default: {
            rt::nn(bsD)->Tl = x;
            break;
          }
          }
          if (x < h) {
            uSimul::Log(rt::cat(rt::lit("Base "), rt::sv(uStrF::NStr0(p)), rt::lit(": tech "), rt::sv(uSimul::IIFS(lv == 1, rt::PStr<255>(rt::lit("engines")), uSimul::IIFS(lv == 2, rt::PStr<255>(rt::lit("hulls")), uSimul::IIFS(lv == 3, rt::PStr<255>(rt::lit("beams")), rt::PStr<255>(rt::lit("torpedoes")))))), rt::lit(" only to "), rt::sv(uStrF::NStr0(x)), rt::lit(" (money)")));
          }
        }
        // parts
        for (rt::Up f69(k, 1, 9); f69.go; f69.next()) {
          delta = rt::nn(bsB)->EE[k] - rt::nn(bsA)->EE[k];
          amt = 0;
          while (amt < delta && uVPAData::v.Engines[k].tech <= rt::nn(bsD)->El && uSimul::Pay(pd, uVPAData::v.Engines[k].cost, uVPAData::v.Engines[k].T, uVPAData::v.Engines[k].D, uVPAData::v.Engines[k].M)) {
            ++amt;
          }
          rt::nn(bsD)->EE[k] += amt;
          if (amt < delta) {
            uSimul::Log(rt::cat(rt::lit("Base "), rt::sv(uStrF::NStr0(p)), rt::lit(": "), rt::sv(uStrF::NStr0(amt)), rt::lit(" of "), rt::sv(uStrF::NStr0(delta)), rt::lit(" engines "), rt::sv(uStrF::NStr0(k)), rt::lit(" bought")));
          }
        }
        for (rt::Up f70(k, 1, uVPAData::MAX_RH); f70.go; f70.next()) {
          // 4.1.74: was 20
          delta = rt::nn(bsB)->HH[k] - rt::nn(bsA)->HH[k];
          h = uVPAData::v.RaceHull[uSimul::MyRaceRow()][k];
          if ((delta <= 0 || h < 1) || h > uVPAData::NUM_HULLS) {
            continue;
          }
          amt = 0;
          while (amt < delta && uVPAData::v.Hulls[h].tech <= rt::nn(bsD)->Hl && uSimul::Pay(pd, uVPAData::v.Hulls[h].cost, uVPAData::v.Hulls[h].T, uVPAData::v.Hulls[h].D, uVPAData::v.Hulls[h].M)) {
            ++amt;
          }
          rt::nn(bsD)->HH[k] += amt;
          if (amt < delta) {
            uSimul::Log(rt::cat(rt::lit("Base "), rt::sv(uStrF::NStr0(p)), rt::lit(": "), rt::sv(uStrF::NStr0(amt)), rt::lit(" of "), rt::sv(uStrF::NStr0(delta)), rt::lit(" hulls bought")));
          }
        }
        for (rt::Up f71(k, 1, 10); f71.go; f71.next()) {
          delta = rt::nn(bsB)->WW[k] - rt::nn(bsA)->WW[k];
          amt = 0;
          while (amt < delta && uVPAData::v.Beams[k].tech <= rt::nn(bsD)->Wl && uSimul::Pay(pd, uVPAData::v.Beams[k].cost, uVPAData::v.Beams[k].T, uVPAData::v.Beams[k].D, uVPAData::v.Beams[k].M)) {
            ++amt;
          }
          rt::nn(bsD)->WW[k] += amt;
          if (amt < delta) {
            uSimul::Log(rt::cat(rt::lit("Base "), rt::sv(uStrF::NStr0(p)), rt::lit(": "), rt::sv(uStrF::NStr0(amt)), rt::lit(" of "), rt::sv(uStrF::NStr0(delta)), rt::lit(" beams bought")));
          }
        }
        for (rt::Up f72(k, 1, 11); f72.go; f72.next()) {
          delta = rt::nn(bsB)->LL[k] - rt::nn(bsA)->LL[k];
          amt = 0;
          while (amt < delta && uVPAData::v.Torps[k].tech <= rt::nn(bsD)->Tl && uSimul::Pay(pd, uVPAData::v.Torps[k].tcost, uVPAData::v.Torps[k].T, uVPAData::v.Torps[k].D, uVPAData::v.Torps[k].M)) {
            ++amt;
          }
          rt::nn(bsD)->LL[k] += amt;
          if (amt < delta) {
            uSimul::Log(rt::cat(rt::lit("Base "), rt::sv(uStrF::NStr0(p)), rt::lit(": "), rt::sv(uStrF::NStr0(amt)), rt::lit(" of "), rt::sv(uStrF::NStr0(delta)), rt::lit(" launchers bought")));
          }
        }
        // defence, fighters, torpedoes: what was bought (minus what ships loaded)
        delta = rt::nn(bsB)->defense - rt::nn(bsA)->defense;
        amt = 0;
        while (amt < delta && (i64)rt::nn(bsD)->defense + amt < uVPAData::GetMaxDefenseOnBase(uVPAData::v.player) && uSimul::Pay(pd, 10, 0, 1, 0)) {
          ++amt;
        }
        rt::nn(bsD)->defense += amt;
        if (amt < delta) {
          uSimul::Log(rt::cat(rt::lit("Base "), rt::sv(uStrF::NStr0(p)), rt::lit(": defence +"), rt::sv(uStrF::NStr0(amt)), rt::lit(" of "), rt::sv(uStrF::NStr0(delta))));
        }
        delta = rt::nn(bsB)->fighters - rt::nn(bsA)->fighters;
        for (rt::Up f73(i, 1, uVPAData::NUM_SHIPS); f73.go; f73.next()) {
          if (rt::nn(a0)->ship[i] != nullptr && rt::nn(b0)->ship[i] != nullptr && rt::nn(rt::nn(a0)->ship[i])->owner == uVPAData::v.player && uSimul::PlanetAt(a0, rt::nn(rt::nn(a0)->ship[i])->x, rt::nn(rt::nn(a0)->ship[i])->y) == p && rt::nn(rt::nn(a0)->ship[i])->bays > 0) {
            delta += rt::nn(rt::nn(b0)->ship[i])->TFnum - rt::nn(rt::nn(a0)->ship[i])->TFnum;
          }
        }
        uVPAData::GetFighterCost(uVPAData::v.player, c_);
        amt = 0;
        while (amt < delta && (i64)rt::nn(bsD)->fighters + amt < uVPAData::GetMaxFightersOnBase(uVPAData::v.player) && uSimul::Pay(pd, c_.MC, c_.Tri, c_.Dur, c_.Mol)) {
          if (c_.Supplies > 0) {
            if (rt::nn(pd)->supplies < c_.Supplies) {
              rt::nn(pd)->funds += c_.MC;
              rt::nn(pd)->T += c_.Tri;
              rt::nn(pd)->D += c_.Dur;
              rt::nn(pd)->M += c_.Mol;
              break;
            }
            rt::nn(pd)->supplies -= c_.Supplies;
          }
          ++amt;
        }
        rt::nn(bsD)->fighters += amt;
        if (amt < delta) {
          uSimul::Log(rt::cat(rt::lit("Base "), rt::sv(uStrF::NStr0(p)), rt::lit(": "), rt::sv(uStrF::NStr0(amt)), rt::lit(" of "), rt::sv(uStrF::NStr0(delta)), rt::lit(" fighters bought")));
        }
        for (rt::Up f74(k, 1, 11); f74.go; f74.next()) {
          delta = rt::nn(bsB)->TT[k] - rt::nn(bsA)->TT[k];
          for (rt::Up f75(i, 1, uVPAData::NUM_SHIPS); f75.go; f75.next()) {
            if (rt::nn(a0)->ship[i] != nullptr && rt::nn(b0)->ship[i] != nullptr && rt::nn(rt::nn(a0)->ship[i])->owner == uVPAData::v.player && uSimul::PlanetAt(a0, rt::nn(rt::nn(a0)->ship[i])->x, rt::nn(rt::nn(a0)->ship[i])->y) == p && rt::nn(rt::nn(a0)->ship[i])->launchers > 0 && rt::nn(rt::nn(a0)->ship[i])->Tl == k) {
              delta += rt::nn(rt::nn(b0)->ship[i])->TFnum - rt::nn(rt::nn(a0)->ship[i])->TFnum;
            }
          }
          amt = 0;
          while (amt < delta && uSimul::Pay(pd, uVPAData::v.Torps[k].cost, 1, 1, 1)) {
            ++amt;
          }
          rt::nn(bsD)->TT[k] += amt;
          if (amt < delta) {
            uSimul::Log(rt::cat(rt::lit("Base "), rt::sv(uStrF::NStr0(p)), rt::lit(": "), rt::sv(uStrF::NStr0(amt)), rt::lit(" of "), rt::sv(uStrF::NStr0(delta)), rt::lit(" torpedoes "), rt::sv(uStrF::NStr0(k)), rt::lit(" bought")));
          }
        }
        // build order, mission, fix/recycle
        if (((((rt::nn(bsB)->cHl != rt::nn(bsA)->cHl || rt::nn(bsB)->cEl != rt::nn(bsA)->cEl) || rt::nn(bsB)->cWl != rt::nn(bsA)->cWl) || rt::nn(bsB)->cWn != rt::nn(bsA)->cWn) || rt::nn(bsB)->cTl != rt::nn(bsA)->cTl) || rt::nn(bsB)->cTn != rt::nn(bsA)->cTn) {
          h = 0;
          if (rt::nn(bsB)->cHl >= 1 && rt::nn(bsB)->cHl <= uVPAData::MAX_RH) {
            h = uVPAData::v.RaceHull[uSimul::MyRaceRow()][rt::nn(bsB)->cHl];
          }
          // 4.1.74: was 20
          if (rt::nn(bsB)->cHl == 0 || (h > 0 && rt::nn(bsD)->HH[rt::nn(bsB)->cHl] >= 1 && rt::in(rt::nn(bsB)->cEl, {{1,9}}) && rt::nn(bsD)->EE[rt::nn(bsB)->cEl] >= uVPAData::v.Hulls[h].engines && (rt::nn(bsB)->cWn == 0 || (rt::in(rt::nn(bsB)->cWl, {{1,10}}) && rt::nn(bsD)->WW[rt::nn(bsB)->cWl] >= rt::nn(bsB)->cWn)) && (rt::nn(bsB)->cTn == 0 || (rt::in(rt::nn(bsB)->cTl, {{1,11}}) && rt::nn(bsD)->LL[rt::nn(bsB)->cTl] >= rt::nn(bsB)->cTn)))) {
            rt::nn(bsD)->cHl = rt::nn(bsB)->cHl;
            rt::nn(bsD)->cEl = rt::nn(bsB)->cEl;
            rt::nn(bsD)->cWl = rt::nn(bsB)->cWl;
            rt::nn(bsD)->cWn = rt::nn(bsB)->cWn;
            rt::nn(bsD)->cTl = rt::nn(bsB)->cTl;
            rt::nn(bsD)->cTn = rt::nn(bsB)->cTn;
            rt::nn(bsD)->cBn = rt::nn(bsB)->cBn;
          } else {
            uSimul::Log(rt::cat(rt::lit("Base "), rt::sv(uStrF::NStr0(p)), rt::lit(": ship not affordable - build order not set")));
          }
        }
        if (rt::nn(bsB)->order != rt::nn(bsA)->order) {
          rt::nn(bsD)->order = rt::nn(bsB)->order;
        }
        if (rt::nn(bsB)->fOp != rt::nn(bsA)->fOp || rt::nn(bsB)->fShip != rt::nn(bsA)->fShip) {
          if (rt::nn(bsB)->fOp == 0 || (rt::nn(bsB)->fShip >= 1 && rt::nn(bsB)->fShip <= uVPAData::NUM_SHIPS && rt::nn(d0)->ship[rt::nn(bsB)->fShip] != nullptr && uSimul::PlanetAt(d0, rt::nn(rt::nn(d0)->ship[rt::nn(bsB)->fShip])->x, rt::nn(rt::nn(d0)->ship[rt::nn(bsB)->fShip])->y) == p)) {
            rt::nn(bsD)->fOp = rt::nn(bsB)->fOp;
            rt::nn(bsD)->fShip = rt::nn(bsB)->fShip;
          } else {
            uSimul::Log(rt::cat(rt::lit("Base "), rt::sv(uStrF::NStr0(p)), rt::lit(": ship "), rt::sv(uStrF::NStr0(rt::nn(bsB)->fShip)), rt::lit(" not here - no fix/recycle")));
          }
        }
      }
      // taxes: not into riots
      if (rt::nn(pb)->Ctax != rt::nn(pa)->Ctax) {
        rt::nn(pd)->Ctax = rt::nn(pb)->Ctax;
        uVPAData::v.GSOP[1] = -1;
        if (rt::nn(pd)->colonists > 0 && (rt::nn(pd)->Cstat < 40 || rt::nn(pd)->Cstat + uVPAData::CHappyChange(p, uAuxF::Yes) < 40)) {      // 1.0.45: also who is at riot now
          oldtax = rt::nn(pd)->Ctax;
          while (rt::nn(pd)->Ctax > 0 && (rt::nn(pd)->Cstat < 40 || rt::nn(pd)->Cstat + uVPAData::CHappyChange(p, uAuxF::Yes) < 40)) {
            --rt::nn(pd)->Ctax;
          }
          if (rt::nn(pd)->Ctax != oldtax) {
            uSimul::Log(rt::cat(rt::lit("Planet "), rt::sv(uStrF::NStr0(p)), rt::lit(": colonist tax "), rt::sv(uStrF::NStr0(oldtax)), rt::lit("% -> "), rt::sv(uStrF::NStr0(rt::nn(pd)->Ctax)), rt::lit("% (riots)")));
          }
        }
      }
      if (rt::nn(pb)->Ntax != rt::nn(pa)->Ntax) {
        rt::nn(pd)->Ntax = rt::nn(pb)->Ntax;
        uVPAData::v.GSOP[1] = -1;
        if (rt::nn(pd)->natives > 0 && (rt::nn(pd)->Nstat < 40 || rt::nn(pd)->Nstat + uVPAData::NHappyChange(p, uAuxF::Yes) < 40)) {
          oldtax = rt::nn(pd)->Ntax;
          while (rt::nn(pd)->Ntax > 0 && (rt::nn(pd)->Nstat < 40 || rt::nn(pd)->Nstat + uVPAData::NHappyChange(p, uAuxF::Yes) < 40)) {
            --rt::nn(pd)->Ntax;
          }
          if (rt::nn(pd)->Ntax != oldtax) {
            uSimul::Log(rt::cat(rt::lit("Planet "), rt::sv(uStrF::NStr0(p)), rt::lit(": native tax "), rt::sv(uStrF::NStr0(oldtax)), rt::lit("% -> "), rt::sv(uStrF::NStr0(rt::nn(pd)->Ntax)), rt::lit("% (riots)")));
          }
        }
      }
    }
    // 3. ships load and get their orders
    for (rt::Up f76(i, 1, uVPAData::NUM_SHIPS); f76.go; f76.next()) {
      a = rt::nn(a0)->ship[i];
      b = rt::nn(b0)->ship[i];
      d = rt::nn(d0)->ship[i];
      if ((((((a == nullptr || b == nullptr) || d == nullptr) || rt::nn(a)->owner != uVPAData::v.player) || rt::nn(b)->owner != uVPAData::v.player) || rt::nn(d)->owner != uVPAData::v.player) || !SOk(i)) {
        continue;
      }
      if (!uSimul::ShipOrdersDiffer(a, b)) {
        continue;
      }
      uSimul::Touch(uVPAData::Sh, i);
      ++uSimul::pv.SimTookS;
      p = Partner(d);
      for (rt::Up f77(k, 1, 7); f77.go; f77.next()) {
        if (net[i][k] > 0) {
          if (p == 0) {
            uSimul::Log(rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(i)), rt::lit(": no own planet here, "), rt::sv(uSimul::pc.FName[k]), rt::lit(" not loaded")));
            continue;
          }
          amt = uAuxF::MinL(net[i][k], uAuxF::MinL(uSimul::PlanF(rt::nn(d0)->planet[p], k), uSimul::FreeRoom(d, k)));
          if (amt < 0) {
            amt = 0;
          }
          if (amt < net[i][k]) {
            uSimul::Log(rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(i)), rt::lit(": only "), rt::sv(uStrF::NStr0(amt)), rt::lit(" of "), rt::sv(uStrF::NStr0(net[i][k])), rt::lit(" "), rt::sv(uSimul::pc.FName[k]), rt::lit(" loaded")));
          }
          uSimul::ShipAdd(d, k, amt);
          uSimul::PlanAdd(rt::nn(d0)->planet[p], k, -(i64)amt);
          uSimul::Touch(uVPAData::Pl, p);
        }
      }
      // torpedoes / fighters from the base
      delta = (i32)rt::nn(b)->TFnum - rt::nn(a)->TFnum;
      if (delta != 0 && p > 0 && rt::nn(d0)->base[p] != nullptr && rt::nn(d)->TFnum >= 0) {
        bsD = rt::nn(d0)->base[p];
        if (delta > 0) {
          if (rt::nn(d)->bays > 0) {
            amt = uAuxF::MinL(delta, uAuxF::MinL(rt::nn(bsD)->fighters, uSimul::FreeRoom(d, 2)));
          } else if (rt::nn(d)->launchers > 0 && rt::in(rt::nn(d)->Tl, {{1,11}})) {
            amt = uAuxF::MinL(delta, uAuxF::MinL(rt::nn(bsD)->TT[rt::nn(d)->Tl], uSimul::FreeRoom(d, 2)));
          } else {
            amt = 0;
          }
          if (amt < 0) {
            amt = 0;
          }
          if (amt < delta) {
            uSimul::Log(rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(i)), rt::lit(": only "), rt::sv(uStrF::NStr0(amt)), rt::lit(" of "), rt::sv(uStrF::NStr0(delta)), rt::lit(" torpedoes/fighters loaded")));
          }
          rt::nn(d)->TFnum += amt;
          if (rt::nn(d)->bays > 0) {
            rt::nn(bsD)->fighters -= amt;
          } else if (rt::in(rt::nn(d)->Tl, {{1,11}})) {
            rt::nn(bsD)->TT[rt::nn(d)->Tl] -= amt;
          }
        } else {
          amt = uAuxF::MinL(-(i64)delta, rt::nn(d)->TFnum);
          rt::nn(d)->TFnum -= amt;
          if (rt::nn(d)->bays > 0) {
            rt::nn(bsD)->fighters += amt;
          } else if (rt::in(rt::nn(d)->Tl, {{1,11}})) {
            rt::nn(bsD)->TT[rt::nn(d)->Tl] += amt;
          }
        }
        uSimul::Touch(uVPAData::Ba, p);
      }
      // orders
      if (!uSimul::SameFC(rt::nn(a)->fcode, rt::nn(b)->fcode)) {
        rt::nn(d)->fcode = rt::nn(b)->fcode;
      }
      if (rt::cmp(rt::sv(rt::nn(a)->name), rt::sv(rt::nn(b)->name)) != 0) {
        rt::nn(d)->name = rt::nn(b)->name;
      }
      if (rt::nn(a)->x + rt::nn(a)->wx != rt::nn(b)->x + rt::nn(b)->wx || rt::nn(a)->y + rt::nn(a)->wy != rt::nn(b)->y + rt::nn(b)->wy) {
        rt::nn(d)->wx = rt::nn(b)->x + rt::nn(b)->wx - rt::nn(d)->x;
        rt::nn(d)->wy = rt::nn(b)->y + rt::nn(b)->wy - rt::nn(d)->y;
      }
      if (rt::nn(b)->warp != rt::nn(a)->warp) {
        rt::nn(d)->warp = rt::nn(b)->warp;
      }
      if (((rt::nn(a)->mission != rt::nn(b)->mission || rt::nn(a)->enemy != rt::nn(b)->enemy) || rt::nn(a)->tow_ship != rt::nn(b)->tow_ship) || rt::nn(a)->intr_ship != rt::nn(b)->intr_ship) {
        rt::nn(d)->enemy = rt::nn(b)->enemy;
        if (rt::nn(b)->mission >= 900) {
          // planets.nu: megacredits to unload
          amt = uAuxF::MinL(rt::nn(b)->tow_ship, rt::nn(d)->credits);
          rt::nn(d)->credits -= amt;
          rt::nn(d)->mission = rt::nn(b)->mission;
          rt::nn(d)->tow_ship = amt;
        } else {
          rt::nn(d)->mission = rt::nn(b)->mission;
          rt::nn(d)->tow_ship = rt::nn(b)->tow_ship;
          rt::nn(d)->intr_ship = rt::nn(b)->intr_ship;
        }
        if (rt::nn(b)->mission == 8 && ((rt::nn(b)->intr_ship < 1 || rt::nn(b)->intr_ship > uVPAData::NUM_SHIPS) || rt::nn(d0)->ship[rt::nn(b)->intr_ship] == nullptr || uMessages::AssumedShip(*rt::nn(rt::nn(d0)->ship[rt::nn(b)->intr_ship])))) {
          if (rt::nn(b)->intr_ship >= 1 && rt::nn(b)->intr_ship <= uVPAData::NUM_SHIPS && rt::nn(b0)->ship[rt::nn(b)->intr_ship] != nullptr) {
            rt::nn(d)->wx = rt::nn(rt::nn(b0)->ship[rt::nn(b)->intr_ship])->x - rt::nn(d)->x;
            rt::nn(d)->wy = rt::nn(rt::nn(b0)->ship[rt::nn(b)->intr_ship])->y - rt::nn(d)->y;
          }
          rt::nn(d)->mission = 0;
          rt::nn(d)->intr_ship = 0;
          uSimul::Log(rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(i)), rt::lit(": intercept target gone - waypoint to its last place")));
        }
        if (rt::nn(b)->mission == 7 && ((((rt::nn(b)->tow_ship < 1 || rt::nn(b)->tow_ship > uVPAData::NUM_SHIPS) || rt::nn(d0)->ship[rt::nn(b)->tow_ship] == nullptr) || rt::nn(rt::nn(d0)->ship[rt::nn(b)->tow_ship])->x != rt::nn(d)->x) || rt::nn(rt::nn(d0)->ship[rt::nn(b)->tow_ship])->y != rt::nn(d)->y)) {
          rt::nn(d)->mission = 0;
          rt::nn(d)->tow_ship = 0;
          uSimul::Log(rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(i)), rt::lit(": ship to tow not here - no tow")));
        }
      }
      // unload to a foreign planet / give to a ship
      if (((((rt::nn(b)->CN != rt::nn(a)->CN || rt::nn(b)->CT != rt::nn(a)->CT) || rt::nn(b)->CD != rt::nn(a)->CD) || rt::nn(b)->CM != rt::nn(a)->CM) || rt::nn(b)->CC != rt::nn(a)->CC) || rt::nn(b)->CS != rt::nn(a)->CS) {
        amt = uAuxF::MinL(rt::nn(b)->CN, rt::nn(d)->fuel);
        rt::nn(d)->fuel -= amt;
        rt::nn(d)->CN = amt;
        amt = uAuxF::MinL(rt::nn(b)->CT, rt::nn(d)->T);
        rt::nn(d)->T -= amt;
        rt::nn(d)->CT = amt;
        amt = uAuxF::MinL(rt::nn(b)->CD, rt::nn(d)->D);
        rt::nn(d)->D -= amt;
        rt::nn(d)->CD = amt;
        amt = uAuxF::MinL(rt::nn(b)->CM, rt::nn(d)->M);
        rt::nn(d)->M -= amt;
        rt::nn(d)->CM = amt;
        amt = uAuxF::MinL(rt::nn(b)->CC, rt::nn(d)->colonists);
        rt::nn(d)->colonists -= amt;
        rt::nn(d)->CC = amt;
        amt = uAuxF::MinL(rt::nn(b)->CS, rt::nn(d)->Sup);
        rt::nn(d)->Sup -= amt;
        rt::nn(d)->CS = amt;
        rt::nn(d)->CPl = rt::nn(b)->CPl;
      }
      if (((((rt::nn(b)->TN != rt::nn(a)->TN || rt::nn(b)->TT != rt::nn(a)->TT) || rt::nn(b)->TD != rt::nn(a)->TD) || rt::nn(b)->TM != rt::nn(a)->TM) || rt::nn(b)->TC != rt::nn(a)->TC) || rt::nn(b)->TS != rt::nn(a)->TS) {
        if (rt::nn(b)->TSh >= 1 && rt::nn(b)->TSh <= uVPAData::NUM_SHIPS && rt::nn(d0)->ship[rt::nn(b)->TSh] != nullptr && rt::nn(rt::nn(d0)->ship[rt::nn(b)->TSh])->x == rt::nn(d)->x && rt::nn(rt::nn(d0)->ship[rt::nn(b)->TSh])->y == rt::nn(d)->y) {
          amt = uAuxF::MinL(rt::nn(b)->TN, rt::nn(d)->fuel);
          rt::nn(d)->fuel -= amt;
          rt::nn(d)->TN = amt;
          amt = uAuxF::MinL(rt::nn(b)->TT, rt::nn(d)->T);
          rt::nn(d)->T -= amt;
          rt::nn(d)->TT = amt;
          amt = uAuxF::MinL(rt::nn(b)->TD, rt::nn(d)->D);
          rt::nn(d)->D -= amt;
          rt::nn(d)->TD = amt;
          amt = uAuxF::MinL(rt::nn(b)->TM, rt::nn(d)->M);
          rt::nn(d)->M -= amt;
          rt::nn(d)->TM = amt;
          amt = uAuxF::MinL(rt::nn(b)->TC, rt::nn(d)->colonists);
          rt::nn(d)->colonists -= amt;
          rt::nn(d)->TC = amt;
          amt = uAuxF::MinL(rt::nn(b)->TS, rt::nn(d)->Sup);
          rt::nn(d)->Sup -= amt;
          rt::nn(d)->TS = amt;
          rt::nn(d)->TSh = rt::nn(b)->TSh;
        } else {
          uSimul::Log(rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(i)), rt::lit(": ship "), rt::sv(uStrF::NStr0(rt::nn(b)->TSh)), rt::lit(" not here - nothing handed over")));
        }
      }
      uVPAData::SetShipMass((*rt::nn(d)));
      // fuel: a warp that the tank allows
      if (rt::nn(d)->warp > 0 && (rt::nn(d)->wx != 0 || rt::nn(d)->wy != 0)) {
        tow = nullptr;
        if (rt::nn(d)->mission == 7 && rt::nn(d)->tow_ship >= 1 && rt::nn(d)->tow_ship <= uVPAData::NUM_SHIPS) {
          tow = rt::nn(d0)->ship[rt::nn(d)->tow_ship];
        }
        tsh = (*rt::nn(d));
        uVPAData::CalcMove(tsh, tow, uAuxF::No);
        if (tsh.fuel < 0) {
          x = rt::nn(d)->warp;
          do {
            --rt::nn(d)->warp;
            tsh = (*rt::nn(d));
            if (rt::nn(d)->warp > 0) {
              uVPAData::CalcMove(tsh, tow, uAuxF::No);
            }
          } while (!(rt::nn(d)->warp <= 0 || tsh.fuel >= 0));
          if (rt::nn(d)->warp < 0) {
            rt::nn(d)->warp = 0;
          }
          uSimul::Log(rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(i)), rt::lit(": fuel - warp "), rt::sv(uStrF::NStr0(x)), rt::lit(" -> "), rt::sv(uStrF::NStr0(rt::nn(d)->warp))));
        }
      }
    }
    uSimul::RestGlob(g);
  }
};
void ApplyOrders(uVPAData::TurnData* a0, uVPAData::TurnData* b0, uVPAData::TurnData* d0, i16 tno) {
  ApplyOrders_F f_{a0, b0, d0, tno};
  f_.run();
}

// ---------------------------------------------------------------------
// the simulation
void SetDis(i16 k) {
  i16 i;
  i16 id;
  i16 j;
  i16 q;
  uVPAData::TurnData* S;
  if (uVPAData::c.PDis == nullptr && uVPAData::c.BDis == nullptr) {
    return;
  }
  if (k == 0) {
    if (uVPAData::c.PDis != nullptr && uSimul::pv.PDisReal != nullptr) {
      rt::move(uSimul::pv.PDisReal, uVPAData::c.PDis, uVPAData::c.PDisN * (int)sizeof(uVPAData::PDRec));
    }
    if (uVPAData::c.BDis != nullptr && uSimul::pv.BDisReal != nullptr) {
      rt::move(uSimul::pv.BDisReal, uVPAData::c.BDis, uVPAData::c.BDisN * (int)sizeof(uVPAData::BDRec));
    }
    return;
  }
  S = uSimul::pv.ST[k].S;
  if (uVPAData::c.PDis != nullptr) {
    for (rt::Up f78(i, 1, uVPAData::c.PDisN); f78.go; f78.next()) {
      id = (*rt::nn(uVPAData::c.PDis))[i].id;
      if ((id < 1 || id > uVPAData::NUM_PLANETS) || rt::nn(S)->planet[id] == nullptr) {
        continue;
      }
      (*rt::nn(uVPAData::c.PDis))[i].mines = rt::nn(rt::nn(S)->planet[id])->mines;
      (*rt::nn(uVPAData::c.PDis))[i].factories = rt::nn(rt::nn(S)->planet[id])->factories;
      (*rt::nn(uVPAData::c.PDis))[i].defense = rt::nn(rt::nn(S)->planet[id])->defense;
      (*rt::nn(uVPAData::c.PDis))[i].supplies = rt::nn(rt::nn(S)->planet[id])->supplies;
      for (rt::Up f79(j, 1, uVPAData::NUM_SHIPS); f79.go; f79.next()) {
        if (rt::nn(S)->ship[j] != nullptr && rt::nn(rt::nn(S)->ship[j])->owner == uVPAData::v.player && rt::nn(rt::nn(S)->ship[j])->x == rt::nn(S)->xyplan[id][1] && rt::nn(rt::nn(S)->ship[j])->y == rt::nn(S)->xyplan[id][2]) {
          (*rt::nn(uVPAData::c.PDis))[i].supplies += rt::nn(rt::nn(S)->ship[j])->Sup;
        }
      }
    }
  }
  if (uVPAData::c.BDis != nullptr) {
    for (rt::Up f80(i, 1, uVPAData::c.BDisN); f80.go; f80.next()) {
      id = (*rt::nn(uVPAData::c.BDis))[i].id;
      if ((id < 1 || id > uVPAData::NUM_PLANETS) || rt::nn(S)->base[id] == nullptr) {
        continue;
      }
      (*rt::nn(uVPAData::c.BDis))[i].TF[0] = rt::nn(rt::nn(S)->base[id])->fighters;
      for (rt::Up f81(q, 1, 11); f81.go; f81.next()) {
        (*rt::nn(uVPAData::c.BDis))[i].TF[q] = rt::nn(rt::nn(S)->base[id])->TT[q];
      }
      for (rt::Up f82(j, 1, uVPAData::NUM_SHIPS); f82.go; f82.next()) {
        if (rt::nn(S)->ship[j] != nullptr && rt::nn(rt::nn(S)->ship[j])->owner == uVPAData::v.player && rt::nn(rt::nn(S)->ship[j])->x == rt::nn(S)->xyplan[id][1] && rt::nn(rt::nn(S)->ship[j])->y == rt::nn(S)->xyplan[id][2] && rt::nn(rt::nn(S)->ship[j])->TFnum > 0) {
          if (rt::nn(rt::nn(S)->ship[j])->bays > 0) {
            (*rt::nn(uVPAData::c.BDis))[i].TF[0] += rt::nn(rt::nn(S)->ship[j])->TFnum;
          } else if (rt::in(rt::nn(rt::nn(S)->ship[j])->Tl, {{1,11}})) {
            (*rt::nn(uVPAData::c.BDis))[i].TF[rt::nn(rt::nn(S)->ship[j])->Tl] += rt::nn(rt::nn(S)->ship[j])->TFnum;
          }
        }
      }
    }
  }
}

Bool SimBDis(i16 id, uVPAData::BRec& b) {
  Bool SimBDis_r;
  SimBDis_r = uAuxF::No;
  if (((!uVPAData::v.SimActive || uVPAData::v.SimK < 1) || uVPAData::v.SimK > uSimul::pv.SimN) || uSimul::pv.ST[uVPAData::v.SimK].S == nullptr) {
    return SimBDis_r;
  }
  if ((id < 1 || id > uVPAData::NUM_PLANETS) || rt::nn(uSimul::pv.ST[uVPAData::v.SimK].S)->base[id] == nullptr) {
    return SimBDis_r;
  }
  b = (*rt::nn(rt::nn(uSimul::pv.ST[uVPAData::v.SimK].S)->base[id]));
  SimBDis_r = uAuxF::Yes;
  return SimBDis_r;
}

// turn j (1..) from the data before it; the orders of the old pair stay
void Compute(i16 j) {
  uVPAData::TurnData* src;
  uVPAData::TurnData* S;
  uVPAData::TurnData* E;
  uVPAData::SimRiskArr* R;
  if (j == 1) {
    src = uSimul::pv.RealData;
  } else {
    src = uSimul::pv.ST[j - 1].E;
  }
  rt::new_(R);
  S = uSimul::HostStep(src, uSimul::pv.SimT0 + j - 1, R);
  E = uSimul::CopyTD(S);
  if (j <= uSimul::pv.SimN && uSimul::pv.ST[j].S != nullptr && uSimul::pv.ST[j].E != nullptr) {
    uSimul::pv.Takeover = uAuxF::No;
    uSimul::pv.UseSel = uAuxF::No;
    uSimul::ApplyOrders(uSimul::pv.ST[j].S, uSimul::pv.ST[j].E, E, uSimul::pv.SimT0 + j);
  }
  if (j <= uSimul::pv.SimN) {
    uSimul::FreeTD(uSimul::pv.ST[j].S);
    uSimul::FreeTD(uSimul::pv.ST[j].E);
    uSimul::FreeRisk(uSimul::pv.ST[j].R);
  }
  uSimul::pv.ST[j].S = S;
  uSimul::pv.ST[j].E = E;
  uSimul::pv.ST[j].R = R;
  if (j > uSimul::pv.SimN) {
    uSimul::pv.SimN = j;
  }
}

void Ensure(i16 k) {
  uSimul::TGlob g;
  uSimul::SaveGlob(g);
  if (uSimul::pv.RealData == nullptr) {
    uSimul::pv.RealData = rt::nn(uVPAData::c.TEnd)->data;
  }
  while (uSimul::pv.SimDirty <= uSimul::pv.SimN && uSimul::pv.SimDirty <= k) {
    uSimul::Compute(uSimul::pv.SimDirty);
    ++uSimul::pv.SimDirty;
  }
  while (uSimul::pv.SimN < k) {
    uSimul::Compute(uSimul::pv.SimN + 1);
    if (uSimul::pv.SimDirty <= uSimul::pv.SimN) {
      uSimul::pv.SimDirty = uSimul::pv.SimN + 1;
    }
  }
  uSimul::RestGlob(g);
}

void NoteEdits() {
  if (uVPAData::v.SimActive && uVPAData::c.DataChg) {
    if (uSimul::pv.SimDirty > uVPAData::v.SimK + 1) {
      uSimul::pv.SimDirty = uVPAData::v.SimK + 1;
    }
    uVPAData::c.DataChg = uAuxF::No;
  }
  if (uVPAData::v.SimActive) {
    rt::fill(&uVPAData::v.Changed, 771, (int)0);
  }
}

// the data back to the real turn, nothing drawn (also from SaveAll)
void LeaveData() {
  if (!uVPAData::v.SimActive) {
    return;
  }
  uSimul::NoteEdits();
  rt::nn(uVPAData::c.TEnd)->data = uSimul::pv.RealData;
  rt::nn(uVPAData::c.TEnd)->turn = uSimul::pv.SimT0;
  uVPAData::c.today = uSimul::pv.SimT0;
  rt::move(&uSimul::pv.RealChg, &uVPAData::v.Changed, 771);
  uVPAData::c.DataChg = uSimul::pv.RealDataChg;
  uSimul::SetDis(0);
  uVPAData::v.SimActive = uAuxF::No;
  uVPAData::v.SimK = 0;
  uVPAData::v.SimRisk = nullptr;
  uVPAData::SetTurn(uVPAData::c.today);
  uVPAData::v.lship = nullptr;
  uVPAData::v.lplan = nullptr;
  uVPAData::v.lbase = nullptr;
}

void SaveSim() {
  if (uSimul::pv.SimN < 1) {
    return;
  }
  uSimul::SaveDB(uSimul::pv.SimT0, uSimul::pv.SimN, uSimul::pv.SimDirty, rt::open(uSimul::pv.ST));
}

void SimLeaveNow() {
  if (!uVPAData::v.SimActive) {
    return;
  }
  uSimul::LeaveData();
  uSimul::SaveSim();
}

// 1.0.52: what has been taken over is no plan any more: cargo is added, a second time it would be loaded twice.  Kept with the turn
static Bool PlanTaken = false;
static void NoPlan(i16 plan, i16 ship) {
  uVPAData::TurnData* S = uSimul::pv.PV.S;
  uVPAData::TurnData* E = uSimul::pv.PV.E;
  if (S == nullptr || E == nullptr) {
    return;
  }
  if (ship > 0 && S->ship[ship] != nullptr && E->ship[ship] != nullptr) {
    *S->ship[ship] = *E->ship[ship];
  } else if (plan > 0 && S->planet[plan] != nullptr && E->planet[plan] != nullptr) {
    *S->planet[plan] = *E->planet[plan];
    if (S->base[plan] != nullptr && E->base[plan] != nullptr) {
      *S->base[plan] = *E->base[plan];
    }
  }
  PlanTaken = true;
}

// SaveAll: the plan follows the final orders of the real turn
void SimSaveNow() {
  uSimul::TGlob g;
  if (PlanTaken && uSimul::pv.PVHave) {
    rt::Arr<uSimul::TSimT,1,1> last;
    last[1] = uSimul::pv.PV;
    uSimul::SaveDB(uSimul::pv.SimT0 - 1, 1, 0, rt::open(last));
    PlanTaken = false;
  }
  if ((uVPAData::v.SimActive || uSimul::pv.SimN < 1) || (uSimul::pv.RealData == nullptr && uVPAData::c.TEnd == nullptr)) {
    return;
  }
  if (!uSimul::pv.SimReady) {
    return;
  }
  uSimul::SaveGlob(g);
  uSimul::pv.RealData = rt::nn(uVPAData::c.TEnd)->data;
  if (uSimul::HashTD(uSimul::pv.RealData) != uSimul::pv.RealHash) {
    uSimul::pv.SimDirty = 1;
    uSimul::pv.RealHash = uSimul::HashTD(uSimul::pv.RealData);
  }
  uSimul::Ensure(uSimul::pv.SimN);
  uSimul::RestGlob(g);
  uSimul::SaveSim();
}

void Redraw() {
  i16 l;
  l = uVPAData::c.lock;
  uScreen::DrawRightScreen();
  uVPA3::TimeShift(0);
  if (l == 0) {
    uScreen::ClearInfo();
  }
}

void Show(i16 k) {
  uVPAData::v.SimK = k;
  uSimul::UseData(uSimul::pv.ST[k].E, uSimul::pv.SimT0 + k);
  uVPAData::v.SimRisk = uSimul::pv.ST[k].R;
  uSimul::SetDis(k);
  uVPAData::c.DataChg = uAuxF::No;
  rt::fill(&uVPAData::v.Changed, 771, (int)0);
  uVPAData::SetTurn(uVPAData::c.today);
}

// the shown simulated turn on the map: a note and the ships at risk
void SimDrawMap() {
  i16 i;
  i16 xx;
  i16 yy;
  uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
  uptcgraph::SetColor(uptcgraph::LightRed);
  uptcgraph::OutTextXY(359, 24, rt::cat(rt::lit("SIMULATION T+"), rt::sv(uStrF::NStr0(uVPAData::v.SimK))));
  if (uVPAData::v.SimRisk != nullptr) {
    {
      auto& w25 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      for (rt::Up f83(i, 1, uVPAData::NUM_SHIPS); f83.go; f83.next()) {
        if ((*rt::nn(uVPAData::v.SimRisk))[i] > 0 && w25.ship[i] != nullptr) {
          if (uScreen::Abs2Scr(rt::nn(w25.ship[i])->x, rt::nn(w25.ship[i])->y, xx, yy)) {
            uptcgraph::Line(xx - 4, yy - 4, xx + 4, yy + 4);
            uptcgraph::Line(xx - 4, yy + 4, xx + 4, yy - 4);
            uptcgraph::OutTextXY(xx + 6, yy - 3, rt::cat(rt::sv(uStrF::NStr0((*rt::nn(uVPAData::v.SimRisk))[i])), rt::lit("%")));
          }
        }
      }
    }
  }
  uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
}

void Busy() {
  uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
  uScreen::Clear(0, 236, uScreen::SMX, 251);
  uptcgraph::SetColor(uptcgraph::LightRed);
  uptcgraph::OutTextXY(144, 240, rt::PStr<255>(rt::lit("simulating ...")));
}

i16 SimEducators(i16 id) {
  i16 n = 0;
  if (!uNuGame::v.NuEduHull || !uSimul::pv.SimReady) {
    return n;
  }
  for (i16 k = 1; k <= uSimul::pv.SimN && k <= uVPAData::c.today - uSimul::pv.SimT0; k++) {
    n += uVPAData::EducatorsAt(uSimul::pv.ST[k].S, id, uAuxF::No);
  }
  return n;
}

void SimKey(i16 dir) {
  i16 k;
  if (!uSimul::pv.SimReady) {
    return;
  }
  if (!uVPAData::v.SimActive) {
    if (dir != 1) {
      return;
    }
    if (uVPAData::v.turn != uVPAData::c.today) {
      return;
    }
    uSimul::v.SimWas = true;
    // 4.1.55
    uSimul::pv.RealData = rt::nn(uVPAData::c.TEnd)->data;
    rt::move(&uVPAData::v.Changed, &uSimul::pv.RealChg, 771);
    uSimul::pv.RealDataChg = uVPAData::c.DataChg;
    if (uSimul::HashTD(uSimul::pv.RealData) != uSimul::pv.RealHash) {
      uSimul::pv.SimDirty = 1;
      uSimul::pv.RealHash = uSimul::HashTD(uSimul::pv.RealData);
    }
    if (uVPAData::c.PDis != nullptr) {
      if (uSimul::pv.PDisReal == nullptr) {
        rt::getmem(uSimul::pv.PDisReal, uVPAData::c.PDisN * (int)sizeof(uVPAData::PDRec));
      }
      rt::move(uVPAData::c.PDis, uSimul::pv.PDisReal, uVPAData::c.PDisN * (int)sizeof(uVPAData::PDRec));
    }
    if (uVPAData::c.BDis != nullptr) {
      if (uSimul::pv.BDisReal == nullptr) {
        rt::getmem(uSimul::pv.BDisReal, uVPAData::c.BDisN * (int)sizeof(uVPAData::BDRec));
      }
      rt::move(uVPAData::c.BDis, uSimul::pv.BDisReal, uVPAData::c.BDisN * (int)sizeof(uVPAData::BDRec));
    }
    uSimul::Busy();
    uSimul::Ensure(1);
    uVPAData::v.SimActive = uAuxF::Yes;
    uSimul::Show(1);
    uSimul::Redraw();
    return;
  }
  uSimul::NoteEdits();
  if (dir == 0) {
    uSimul::LeaveData();
    uSimul::SaveSim();
    uSimul::Redraw();
    return;
  }
  k = uVPAData::v.SimK + dir;
  if (k < 1) {
    uSimul::LeaveData();
    uSimul::SaveSim();
    uSimul::Redraw();
    return;
  }
  if (k > uSimul::SimMax) {
    return;
  }
  if (k > uSimul::pv.SimN || uSimul::pv.SimDirty <= k) {
    uSimul::Busy();
    uSimul::UseData(uSimul::pv.RealData, uSimul::pv.SimT0);
    uSimul::Ensure(k);
  }
  uSimul::Show(k);
  uSimul::Redraw();
}

// GodPlanets 1.0.11: the kept orders of the simulated turns
Bool HavePlan() {
  for (i16 k = 1; k <= uSimul::pv.SimN; k++) {
    uVPAData::TurnData* S = uSimul::pv.ST[k].S;
    uVPAData::TurnData* E = uSimul::pv.ST[k].E;
    if (S == nullptr || E == nullptr) {
      continue;
    }
    for (i16 i = 1; i <= uVPAData::NUM_SHIPS; i++) {
      if (S->ship[i] != nullptr && E->ship[i] != nullptr && S->ship[i]->owner == uVPAData::v.player && uSimul::ShipOrdersDiffer(S->ship[i], E->ship[i])) {
        return true;
      }
    }
    for (i16 p = 1; p <= uVPAData::NUM_PLANETS; p++) {
      if (S->planet[p] != nullptr && E->planet[p] != nullptr && S->planet[p]->owner == uVPAData::v.player && uSimul::PlanOrdersDiffer(S->planet[p], E->planet[p], S->base[p], E->base[p])) {
        return true;
      }
    }
  }
  return false;
}

void DropPlan() {
  const i16 shown = uVPAData::v.SimActive ? uVPAData::v.SimK : 0;
  if (!uSimul::pv.SimReady) {
    return;
  }
  uSimul::LeaveData();
  for (i16 k = 1; k <= uSimul::pv.SimN; k++) {
    uSimul::FreeTD(uSimul::pv.ST[k].S);
    uSimul::FreeTD(uSimul::pv.ST[k].E);
    uSimul::FreeRisk(uSimul::pv.ST[k].R);
  }
  uSimul::pv.SimN = 0;
  uSimul::pv.SimDirty = 1;
  // the empty file stays: without it the next start takes the orders of the turn before
  uSimul::SaveDB(uSimul::pv.SimT0, 0, 1, rt::open(uSimul::pv.ST));
  for (i16 k = 1; k <= shown; k++) {
    uSimul::SimKey(1);
  }
}

std::vector<std::string> PlanNote(i16 plan, i16 ship, int width) {
  std::vector<std::string> out;
  const i16 t = uVPAData::v.SimK;
  if (!uVPAData::v.SimActive || t < 1 || t > uSimul::pv.SimN) {
    return out;
  }
  uVPAData::TurnData* S = uSimul::pv.ST[t].S;
  uVPAData::TurnData* E = uSimul::pv.ST[t].E;
  if (S == nullptr || E == nullptr) {
    return out;
  }
  static const char* const unit[8] = {"", "Ne", "Tr", "Du", "Mo", "Sup", "clans", "MC"};
  static const int order[7] = {7, 6, 5, 1, 2, 3, 4};
  auto say = [&](std::string head, const std::vector<std::string>& w) {      // "head a, b, c" in lines of this width
    if (w.empty()) {
      return;
    }
    std::string l = head;
    for (size_t i = 0; i < w.size(); i++) {
      const std::string s = " " + w[i] + (i + 1 < w.size() ? "," : "");
      if ((int)(l.size() + s.size()) > width && l.size() > 2) {
        out.push_back(l);
        l = " ";
      }
      l += s;
    }
    out.push_back(l);
  };
  i32 taken = 0;                     // MC and supplies the ships load here
  auto cargo = [&](i16 i, const std::string& up, const std::string& down) {
    std::vector<std::string> a, b;
    for (int k : order) {
      const i32 n = uSimul::ShipAll(E->ship[i], k) - uSimul::ShipAll(S->ship[i], k);
      if (n != 0) {
        (n > 0 ? a : b).push_back(std::to_string(n > 0 ? n : -n) + " " + unit[k]);
      }
      if (k == 5 || k == 7) {
        taken += n;
      }
    }
    say(up, a);
    say(down, b);
  };
  auto own = [&](i16 i) {
    return S->ship[i] != nullptr && E->ship[i] != nullptr && S->ship[i]->owner == uVPAData::v.player && E->ship[i]->owner == uVPAData::v.player;
  };
  if (ship > 0 && ship <= uVPAData::NUM_SHIPS) {
    if (!own(ship)) {
      return out;
    }
    cargo(ship, "Loads", "Unloads");
    const uVPAData::SRec& a = *S->ship[ship];
    const uVPAData::SRec& b = *E->ship[ship];
    std::vector<std::string> w;
    if (a.x + a.wx != b.x + b.wx || a.y + a.wy != b.y + b.wy) w.push_back("course");
    if (a.warp != b.warp) w.push_back("warp");
    if (a.mission != b.mission || a.tow_ship != b.tow_ship || a.intr_ship != b.intr_ship) w.push_back("mission");
    if (a.enemy != b.enemy) w.push_back("enemy");
    if (!uSimul::SameFC(a.fcode, b.fcode)) w.push_back("FCode");
    say("New:", w);
    return out;
  }
  if (plan < 1 || plan > uVPAData::NUM_PLANETS || S->planet[plan] == nullptr || E->planet[plan] == nullptr) {
    return out;
  }
  for (i16 i = 1; i <= uVPAData::NUM_SHIPS; i++) {
    if (own(i) && uSimul::PlanetAt(E, S->ship[i]->x, S->ship[i]->y) == plan) {
      const std::string id = " ship " + std::to_string(i) + ":";
      cargo(i, "To" + id, "From" + id);
    }
  }
  const uVPAData::PRec& a = *S->planet[plan];
  const uVPAData::PRec& b = *E->planet[plan];
  if (a.owner != uVPAData::v.player) {
    return out;
  }
  std::vector<std::string> w;
  auto more = [&](const char* s, i32 n) {
    if (n != 0) {
      w.push_back(std::string(s) + (n > 0 ? " +" : " ") + std::to_string(n));
    }
  };
  more("mines", b.mines - a.mines);
  more("factories", b.factories - a.factories);
  more("defense", b.defense - a.defense);
  if (a.Ntax != b.Ntax || a.Ctax != b.Ctax) w.push_back("taxes");
  if (!uSimul::SameFC(a.fcode, b.fcode)) w.push_back("FCode");
  if (a.build != b.build) w.push_back("starbase");
  if (S->base[plan] != nullptr && E->base[plan] != nullptr && rt::cmpbyte(S->base[plan], E->base[plan], (int)sizeof(uVPAData::BRec)) != 0) w.push_back("base orders");
  say("New:", w);
  const i32 spent = a.funds + a.supplies - b.funds - b.supplies - taken;
  if (spent > 0) {
    say("Spent:", {std::to_string(spent) + (uVPAData::v.Addon.NUNS ? " MC" : " MC/Sup")});
  }
  return out;
}

rt::PStr<255> PlanText(i16 plan, i16 ship);
// 1.0.52: the last simulation has orders for this ship or planet that are not given yet and can still be carried out
static Bool TodayOpen(i16 plan, i16 ship, Bool doit) {
  if (uVPAData::v.SimActive || uVPAData::v.turn != uVPAData::c.today || !uSimul::pv.PVHave || uSimul::pv.PV.S == nullptr || uSimul::pv.PV.E == nullptr || uVPAData::c.TEnd == nullptr || uVPAData::c.TEnd->data == nullptr) {
    return false;
  }
  uVPAData::TurnData* S = uSimul::pv.PV.S;
  uVPAData::TurnData* E = uSimul::pv.PV.E;
  uVPAData::TurnData* now = uVPAData::c.TEnd->data;
  if (ship > 0) {
    if (ship > uVPAData::NUM_SHIPS || now->ship[ship] == nullptr || now->ship[ship]->owner != uVPAData::v.player || now->ship[ship]->when != uVPAData::c.today || S->ship[ship] == nullptr || E->ship[ship] == nullptr || !uSimul::ShipOrdersDiffer(S->ship[ship], E->ship[ship])) {
      return false;
    }
  } else if (plan < 1 || plan > uVPAData::NUM_PLANETS || now->planet[plan] == nullptr || now->planet[plan]->owner != uVPAData::v.player || now->planet[plan]->when != uVPAData::c.today || S->planet[plan] == nullptr || E->planet[plan] == nullptr || !uSimul::PlanOrdersDiffer(S->planet[plan], E->planet[plan], S->base[plan], E->base[plan])) {
    return false;
  }
  uVPAData::TurnData* t = doit ? now : uSimul::CopyTD(now);
  const auto lines = uSimul::pv.SimLogN;
  const auto ships = uSimul::pv.SimTookS;
  const auto plans = uSimul::pv.SimTookP;
  rt::new_(uSimul::pv.SelS);
  rt::new_(uSimul::pv.SelP);
  rt::fill(uSimul::pv.SelS, (int)sizeof(uSimul::TBoolS), (int)0);
  rt::fill(uSimul::pv.SelP, (int)sizeof(uSimul::TBoolP), (int)0);
  if (ship > 0) {
    (*rt::nn(uSimul::pv.SelS))[ship] = uAuxF::Yes;
  } else {
    (*rt::nn(uSimul::pv.SelP))[plan] = uAuxF::Yes;
  }
  uSimul::pv.UseSel = uAuxF::Yes;
  uSimul::pv.Takeover = doit;
  uSimul::ApplyOrders(S, E, t, uVPAData::c.today);
  uSimul::pv.Takeover = uAuxF::No;
  uSimul::pv.UseSel = uAuxF::No;
  rt::freemem((void*)uSimul::pv.SelS);
  rt::freemem((void*)uSimul::pv.SelP);
  uSimul::pv.SelS = nullptr;
  uSimul::pv.SelP = nullptr;
  uSimul::pv.SimLogN = lines;
  uSimul::pv.SimTookS = ships;
  uSimul::pv.SimTookP = plans;
  if (doit) {
    NoPlan(plan, ship);
    uSimul::pv.SimDirty = 1;
    return true;
  }
  const Bool open = ship > 0 ? uSimul::ShipOrdersDiffer(now->ship[ship], t->ship[ship]) : uSimul::PlanOrdersDiffer(now->planet[plan], t->planet[plan], now->base[plan], t->base[plan]);
  uSimul::FreeTD(t);
  return open;
}

// these orders in lines of this width; empty = nothing to take over
std::vector<std::string> PlanToday(i16 plan, i16 ship, int width) {
  std::vector<std::string> out;
  if (!TodayOpen(plan, ship, false)) {
    return out;
  }
  const rt::PStr<255> p = uSimul::PlanText(plan, ship);
  std::string t((const char*)p.s, p.len);
  while (!t.empty()) {
    size_t n = t.size();
    if ((int)n > width) {
      n = t.rfind(' ', (size_t)width);
      n = n == std::string::npos || n == 0 ? (size_t)width : n;
    }
    out.push_back(t.substr(0, n));
    t.erase(0, n < t.size() && t[n] == ' ' ? n + 1 : n);
  }
  return out;
}

Bool PlanTake(i16 plan, i16 ship) {
  return TodayOpen(plan, ship, false) && TodayOpen(plan, ship, true);
}

// where the plan sends this ship, for the map.  Only the waypoint counts here: the line is drawn twice to take it away
Bool PlanTarget(i16 ship, i16& x, i16& y) {
  if (uVPAData::v.SimActive || uVPAData::v.turn != uVPAData::c.today || !uSimul::pv.PVHave || ship < 1 || ship > uVPAData::NUM_SHIPS || uSimul::pv.PV.S == nullptr || uSimul::pv.PV.E == nullptr) {
    return false;
  }
  const uVPAData::SRec* a = uSimul::pv.PV.S->ship[ship];
  const uVPAData::SRec* b = uSimul::pv.PV.E->ship[ship];
  const uVPAData::SRec* h = uVPAData::c.TEnd->data->ship[ship];
  if (a == nullptr || b == nullptr || h == nullptr || h->owner != uVPAData::v.player || h->when != uVPAData::c.today || (a->x + a->wx == b->x + b->wx && a->y + a->wy == b->y + b->wy)) {
    return false;
  }
  x = b->x + b->wx;
  y = b->y + b->wy;
  return (x != h->x || y != h->y) && (x != h->x + h->wx || y != h->y + h->wy);
}

template<class T> static std::string Plain(const T& a) {
  rt::PStr<255> t;
  rt::sassign(t, rt::sv(a));
  uStrF::Trim(t);
  return std::string((const char*)t.s, t.len);
}
// 1.0.36: the orders of the plan for one ship or planet in words, for the page of Alt-S
rt::PStr<255> PlanText(i16 plan, i16 ship) {
  const uVPAData::TurnData* S = uSimul::pv.PV.S;
  const uVPAData::TurnData* E = uSimul::pv.PV.E;
  static const char* const unit[8] = {"", "Ne", "Tr", "Du", "Mo", "Sup", "clans", "MC"};
  std::string o;
  const auto add = [&](const std::string& t) { o += (o.empty() ? "" : ", ") + t; };
  const auto more = [&](const std::string& n, i32 d) {
    if (d != 0) {
      add(n + (d > 0 ? " +" : " ") + std::to_string(d));
    }
  };
  const auto str = [](rt::SV v) { return std::string((const char*)v.p, (size_t)v.n); };
  const auto code = [](const uVPAData::fcstr& f) { return std::string{(char)f[1], (char)f[2], (char)f[3]}; };
  if (ship > 0) {
    uVPAData::SRec& a = *S->ship[ship];
    uVPAData::SRec& b = *E->ship[ship];
    if (a.x + a.wx != b.x + b.wx || a.y + a.wy != b.y + b.wy) {
      const i16 x = b.x + b.wx, y = b.y + b.wy, p = uSimul::PlanetAt(uSimul::pv.PV.E, x, y);
      add(b.wx == 0 && b.wy == 0 ? "stay" : p > 0 ? "to " + str(rt::sv(uSimul::PlName(p))) : "to (" + std::to_string(x) + "," + std::to_string(y) + ")");
    }
    if (a.warp != b.warp) {
      add("warp " + std::to_string(b.warp));
    }
    if (a.mission != b.mission || a.tow_ship != b.tow_ship || a.intr_ship != b.intr_ship) {
      add(b.mission >= 900 ? "unload " + std::to_string(b.tow_ship) + " MC" : uAiHints::MissionText(b.mission, ship) + (b.mission == 7 ? " " + std::to_string(b.tow_ship) : b.mission == 8 ? " " + std::to_string(b.intr_ship) : ""));
    }
    if (a.enemy != b.enemy) {
      add("enemy " + (b.enemy >= 1 && b.enemy <= 12 ? Plain(uVPAData::v.RaceName[b.enemy]) : "none"));
    }
    if (!uSimul::SameFC(a.fcode, b.fcode)) {
      add("FCode " + code(b.fcode));
    }
    for (int k : {6, 7, 5, 1, 2, 3, 4}) {
      more(unit[k], uSimul::ShipF(&b, k) - uSimul::ShipF(&a, k));
    }
    more(b.bays > 0 ? "fighters" : "torps", b.TFnum - a.TFnum);
    if (rt::cmp(rt::sv(a.name), rt::sv(b.name)) != 0) {
      add("name");
    }
  } else {
    const uVPAData::PRec& a = *S->planet[plan];
    const uVPAData::PRec& b = *E->planet[plan];
    more("mines", b.mines - a.mines);
    more("factories", b.factories - a.factories);
    more("defense", b.defense - a.defense);
    if (a.Ntax != b.Ntax) {
      add("native tax " + std::to_string(b.Ntax) + "%");
    }
    if (a.Ctax != b.Ctax) {
      add("colonist tax " + std::to_string(b.Ctax) + "%");
    }
    if (!uSimul::SameFC(a.fcode, b.fcode)) {
      add("FCode " + code(b.fcode));
    }
    if (a.build != b.build && b.build == 1) {
      add("build a starbase");
    }
    const uVPAData::BRec* c = S->base[plan];
    const uVPAData::BRec* d = E->base[plan];
    if (c != nullptr && d != nullptr && rt::cmpbyte(c, d, (int)sizeof(uVPAData::BRec)) != 0) {
      if (d->cHl != c->cHl && d->cHl >= 1 && d->cHl <= uVPAData::MAX_RH) {
        const i16 h = uVPAData::v.RaceHull[uSimul::MyRaceRow()][d->cHl];
        if (h >= 1 && h <= uVPAData::NUM_HULLS) {
          add("build " + Plain(uVPAData::v.Hulls[h].name));
        }
      }
      if (d->El != c->El || d->Hl != c->Hl || d->Wl != c->Wl || d->Tl != c->Tl) {
        add("tech " + std::to_string(d->El) + "/" + std::to_string(d->Hl) + "/" + std::to_string(d->Wl) + "/" + std::to_string(d->Tl));
      }
      more("base defense", d->defense - c->defense);
      more("fighters", d->fighters - c->fighters);
      if (d->order != c->order) {
        add("base mission");
      }
      if (d->fOp != c->fOp || d->fShip != c->fShip) {
        add(d->fOp == 1 ? "fix ship " + std::to_string(d->fShip) : d->fOp == 2 ? "recycle ship " + std::to_string(d->fShip) : "no fix");
      }
      if (o.empty()) {
        add("base orders");
      }
    }
  }
  return rt::PStr<255>(rt::SV(o.data(), (i32)std::min<size_t>(o.size(), 255)));
}

static u8 RowPart = 1;
void AddRow(u8 kind, i16 id, i32 score, Bool orders, const rt::PStr<255>& txt) {
  if (uSimul::pv.NRows >= uSimul::MaxRows) {
    return;
  }
  ++uSimul::pv.NRows;
  (*rt::nn(uSimul::pv.Rows))[uSimul::pv.NRows].kind = kind;
  (*rt::nn(uSimul::pv.Rows))[uSimul::pv.NRows].id = id;
  (*rt::nn(uSimul::pv.Rows))[uSimul::pv.NRows].score = score;
  (*rt::nn(uSimul::pv.Rows))[uSimul::pv.NRows].orders = orders;
  (*rt::nn(uSimul::pv.Rows))[uSimul::pv.NRows].sel = orders;
  (*rt::nn(uSimul::pv.Rows))[uSimul::pv.NRows].part = RowPart;
  rt::sassign((*rt::nn(uSimul::pv.Rows))[uSimul::pv.NRows].txt, rt::sv(txt));
}

rt::PStr<255> Sgn(i32 v_) {
  rt::PStr<255> Sgn_r;
  if (v_ > 0) {
    rt::sassign(Sgn_r, rt::cat(rt::lit("+"), rt::sv(uStrF::NStr0(v_))));
  } else {
    rt::sassign(Sgn_r, rt::sv(uStrF::NStr0(v_)));
  }
  return Sgn_r;
}

void BuildRows() {
  i16 i;
  i16 p;
  uVPAData::SRec* a;
  uVPAData::SRec* r;
  uVPAData::PRec* pa;
  uVPAData::PRec* pr;
  i32 dpos;
  i32 dfuel;
  i32 dcargo;
  i32 ddam;
  i32 score;
  rt::PStr<255> s;
  Bool ord_;
  uSimul::pv.NRows = 0;
  for (rt::Up f84(i, 1, uVPAData::NUM_SHIPS); f84.go; f84.next()) {
    a = rt::nn(uSimul::pv.PV.S)->ship[i];
    r = rt::nn(uSimul::pv.RealStart)->ship[i];
    if ((a == nullptr || rt::nn(a)->owner != uVPAData::v.player) && (r == nullptr || rt::nn(r)->owner != uVPAData::v.player)) {
      continue;
    }
    ord_ = a != nullptr && rt::nn(a)->owner == uVPAData::v.player && uSimul::ShipOrdersDiffer(a, rt::nn(uSimul::pv.PV.E)->ship[i]);
    if (a == nullptr || rt::nn(a)->owner != uVPAData::v.player) {
      uSimul::AddRow(1, i, 500, uAuxF::No, rt::PStr<255>(rt::lit("new ship (not in the plan)")));
      continue;
    }
    if (r == nullptr || rt::nn(r)->owner != uVPAData::v.player) {
      uSimul::AddRow(1, i, 1000, ord_, rt::PStr<255>(rt::lit("lost (planned as there)")));
      continue;
    }
    dpos = rt::round_((double)rt::sqrt_(rt::fsqr(1.0f * (float)(rt::nn(a)->x - rt::nn(r)->x)) + rt::fsqr(1.0f * (float)(rt::nn(a)->y - rt::nn(r)->y))));
    dfuel = (i32)rt::nn(r)->fuel - rt::nn(a)->fuel;
    dcargo = (i32)rt::nn(r)->T + rt::nn(r)->D + rt::nn(r)->M + rt::nn(r)->Sup + rt::nn(r)->colonists - ((i32)rt::nn(a)->T + rt::nn(a)->D + rt::nn(a)->M + rt::nn(a)->Sup + rt::nn(a)->colonists);
    ddam = (i32)rt::nn(r)->damage - rt::nn(a)->damage;
    score = (i64)dpos * 10 + rt::abs32(dfuel) + rt::abs32(dcargo) + (i64)rt::abs32(ddam) * 5;
    if (score < 5 && !ord_) {
      continue;
    }
    s.len = 0;
    if (dpos != 0) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(uStrF::NStr0(dpos)), rt::lit("ly off ")));
    }
    if (dfuel != 0) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit("fuel "), rt::sv(uSimul::Sgn(dfuel)), rt::lit(" ")));
    }
    if (dcargo != 0) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit("cargo "), rt::sv(uSimul::Sgn(dcargo)), rt::lit(" ")));
    }
    if (ddam != 0) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit("damage "), rt::sv(uSimul::Sgn(ddam)), rt::lit(" ")));
    }
    if (ord_) {                                            // 1.0.37: the orders first, then what the turn brought instead
      rt::PStr<255> t = uSimul::PlanText(0, i);
      if (!rt::empty(s)) {
        rt::sassign(t, rt::cat(rt::sv(t), rt::lit("   (against the plan: "), rt::sv(rt::copy(rt::sv(s), 1, s.len - 1)), rt::lit(")")));
      }
      s = t;
    }
    uSimul::AddRow(1, i, score, ord_, s);
  }
  for (rt::Up f85(p, 1, uVPAData::NUM_PLANETS); f85.go; f85.next()) {
    pa = rt::nn(uSimul::pv.PV.S)->planet[p];
    pr = rt::nn(uSimul::pv.RealStart)->planet[p];
    if ((pa == nullptr || rt::nn(pa)->owner != uVPAData::v.player) && (pr == nullptr || rt::nn(pr)->owner != uVPAData::v.player)) {
      continue;
    }
    ord_ = pa != nullptr && rt::nn(pa)->owner == uVPAData::v.player && uSimul::PlanOrdersDiffer(pa, rt::nn(uSimul::pv.PV.E)->planet[p], rt::nn(uSimul::pv.PV.S)->base[p], rt::nn(uSimul::pv.PV.E)->base[p]);
    if (pa == nullptr || rt::nn(pa)->owner != uVPAData::v.player) {
      uSimul::AddRow(2, p, 500, uAuxF::No, rt::PStr<255>(rt::lit("new planet (not in the plan)")));
      continue;
    }
    if (pr == nullptr || rt::nn(pr)->owner != uVPAData::v.player) {
      uSimul::AddRow(2, p, 1000, ord_, rt::PStr<255>(rt::lit("lost (planned as yours)")));
      continue;
    }
    dpos = (i64)(i32)rt::nn(pr)->colonists - rt::nn(pa)->colonists;
    dfuel = (i64)(i32)rt::nn(pr)->funds - rt::nn(pa)->funds;
    dcargo = (i64)(i32)rt::nn(pr)->N + rt::nn(pr)->T + rt::nn(pr)->D + rt::nn(pr)->M - ((i64)(i32)rt::nn(pa)->N + rt::nn(pa)->T + rt::nn(pa)->D + rt::nn(pa)->M);
    ddam = (i32)rt::nn(pr)->mines + rt::nn(pr)->factories + rt::nn(pr)->defense - ((i32)rt::nn(pa)->mines + rt::nn(pa)->factories + rt::nn(pa)->defense);
    score = (i64)(rt::abs32(dpos) / 10 + rt::abs32(dfuel) / 10 + rt::abs32(dcargo) / 10) + rt::abs32(ddam) + rt::abs64((i32)rt::nn(pr)->Cstat - rt::nn(pa)->Cstat) * 2;
    if (score < 5 && !ord_) {
      continue;
    }
    s.len = 0;
    if (dpos != 0) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit("clans "), rt::sv(uSimul::Sgn(dpos)), rt::lit(" ")));
    }
    if (dfuel != 0) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit("MC "), rt::sv(uSimul::Sgn(dfuel)), rt::lit(" ")));
    }
    if (dcargo != 0) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit("min. "), rt::sv(uSimul::Sgn(dcargo)), rt::lit(" ")));
    }
    if (ddam != 0) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit("struct. "), rt::sv(uSimul::Sgn(ddam)), rt::lit(" ")));
    }
    if (rt::nn(pr)->Cstat != rt::nn(pa)->Cstat) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit("happy "), rt::sv(uSimul::Sgn((i32)rt::nn(pr)->Cstat - rt::nn(pa)->Cstat)), rt::lit(" ")));
    }
    if (ord_) {                                            // 1.0.37: the orders first, then what the turn brought instead
      rt::PStr<255> t = uSimul::PlanText(p, 0);
      if (!rt::empty(s)) {
        rt::sassign(t, rt::cat(rt::sv(t), rt::lit("   (against the plan: "), rt::sv(rt::copy(rt::sv(s), 1, s.len - 1)), rt::lit(")")));
      }
      s = t;
    }
    uSimul::AddRow(2, p, score, ord_, s);
  }
}

// 4.1.64: the changes of the real turn against the turn before
struct BuildChanges_F {
  uVPAData::TurnData* now;
  uVPAData::TurnData* old;
  i16 first;
  i16 i;
  i16 p;
  i16 j;
  uVPAData::SRec* a;
  uVPAData::SRec* r;
  uVPAData::PRec* pa;
  uVPAData::PRec* pr;
  uVPAData::MRec* ma;
  uVPAData::MRec* mr;
  i32 d;
  i32 score;
  rt::PStr<255> s;
  uSimul::TRow tmp;
  void Add(rt::PStr<255>& s, const rt::PStr<255>& what, i32 v_) {
    if (v_ != 0) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(what), rt::lit(" "), rt::sv(uSimul::Sgn(v_)), rt::lit(" ")));
    }
  }
  void run() {
    for (rt::Up f88(i, 1, uVPAData::NUM_SHIPS); f88.go; f88.next()) {
      a = rt::nn(old)->ship[i];
      r = rt::nn(now)->ship[i];
      if (a != nullptr && (rt::nn(a)->owner != uVPAData::v.player || rt::nn(a)->when != uVPAData::c.today - 1)) {
        a = nullptr;
      }
      if (r != nullptr && (rt::nn(r)->owner != uVPAData::v.player || rt::nn(r)->when != uVPAData::c.today)) {
        r = nullptr;
      }
      if (a == nullptr && r == nullptr) {
        continue;
      }
      if (a == nullptr) {
        uSimul::AddRow(1, i, 800, uAuxF::No, rt::PStr<255>(rt::lit("new ship")));
        continue;
      }
      if (r == nullptr) {
        uSimul::AddRow(1, i, 1000, uAuxF::No, rt::PStr<255>(rt::lit("gone")));
        continue;
      }
      s.len = 0;
      d = rt::round_((double)rt::sqrt_(rt::fsqr(1.0f * (float)(rt::nn(r)->x - rt::nn(a)->x)) + rt::fsqr(1.0f * (float)(rt::nn(r)->y - rt::nn(a)->y))));
      if (d != 0) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("moved "), rt::sv(uStrF::NStr0(d)), rt::lit("ly ")));
      }
      score = d;
      Add(s, rt::PStr<255>(rt::lit("fuel")), (i32)rt::nn(r)->fuel - rt::nn(a)->fuel);
      score += rt::abs64((i32)rt::nn(r)->fuel - rt::nn(a)->fuel);
      Add(s, rt::PStr<255>(rt::lit("Tr")), (i32)rt::nn(r)->T - rt::nn(a)->T);
      score += rt::abs64((i32)rt::nn(r)->T - rt::nn(a)->T);
      Add(s, rt::PStr<255>(rt::lit("Du")), (i32)rt::nn(r)->D - rt::nn(a)->D);
      score += rt::abs64((i32)rt::nn(r)->D - rt::nn(a)->D);
      Add(s, rt::PStr<255>(rt::lit("Mo")), (i32)rt::nn(r)->M - rt::nn(a)->M);
      score += rt::abs64((i32)rt::nn(r)->M - rt::nn(a)->M);
      Add(s, rt::PStr<255>(rt::lit("sup")), (i32)rt::nn(r)->Sup - rt::nn(a)->Sup);
      score += rt::abs64((i32)rt::nn(r)->Sup - rt::nn(a)->Sup);
      Add(s, rt::PStr<255>(rt::lit("clans")), (i32)rt::nn(r)->colonists - rt::nn(a)->colonists);
      score += rt::abs64((i32)rt::nn(r)->colonists - rt::nn(a)->colonists);
      Add(s, rt::PStr<255>(rt::lit("MC")), (i32)rt::nn(r)->credits - rt::nn(a)->credits);
      score += rt::abs64((i32)rt::nn(r)->credits - rt::nn(a)->credits) / 10;
      if (rt::nn(r)->TFnum >= 0 && rt::nn(a)->TFnum >= 0) {
        Add(s, uSimul::IIFS(rt::nn(r)->bays > 0, rt::PStr<255>(rt::lit("ftr")), rt::PStr<255>(rt::lit("torps"))), (i32)rt::nn(r)->TFnum - rt::nn(a)->TFnum);
        score += rt::abs64((i32)rt::nn(r)->TFnum - rt::nn(a)->TFnum);
      }
      Add(s, rt::PStr<255>(rt::lit("damage")), (i32)rt::nn(r)->damage - rt::nn(a)->damage);
      score += rt::abs64((i32)rt::nn(r)->damage - rt::nn(a)->damage) * 5;
      Add(s, rt::PStr<255>(rt::lit("crew")), (i32)rt::nn(r)->crew - rt::nn(a)->crew);
      score += rt::abs64((i32)rt::nn(r)->crew - rt::nn(a)->crew) / 10;
      if (rt::empty(s)) {
        continue;
      }
      uSimul::AddRow(1, i, score, uAuxF::No, s);
    }
    for (rt::Up f89(p, 1, uVPAData::NUM_PLANETS); f89.go; f89.next()) {
      pa = rt::nn(old)->planet[p];
      pr = rt::nn(now)->planet[p];
      if (pa != nullptr && (rt::nn(pa)->owner != uVPAData::v.player || rt::nn(pa)->when != uVPAData::c.today - 1)) {
        pa = nullptr;
      }
      if (pr != nullptr && (rt::nn(pr)->owner != uVPAData::v.player || rt::nn(pr)->when != uVPAData::c.today)) {
        pr = nullptr;
      }
      if (pa == nullptr && pr == nullptr) {
        continue;
      }
      if (pa == nullptr) {
        uSimul::AddRow(2, p, 800, uAuxF::No, rt::PStr<255>(rt::lit("new planet")));
        continue;
      }
      if (pr == nullptr) {
        uSimul::AddRow(2, p, 1000, uAuxF::No, rt::PStr<255>(rt::lit("lost")));
        continue;
      }
      s.len = 0;
      Add(s, rt::PStr<255>(rt::lit("clans")), (i64)(i32)rt::nn(pr)->colonists - rt::nn(pa)->colonists);
      score = rt::abs64((i64)(i32)rt::nn(pr)->colonists - rt::nn(pa)->colonists) / 10;
      Add(s, rt::PStr<255>(rt::lit("MC")), (i64)(i32)rt::nn(pr)->funds - rt::nn(pa)->funds);
      score += rt::abs64((i64)(i32)rt::nn(pr)->funds - rt::nn(pa)->funds) / 10;
      Add(s, rt::PStr<255>(rt::lit("sup")), (i64)(i32)rt::nn(pr)->supplies - rt::nn(pa)->supplies);
      score += rt::abs64((i64)(i32)rt::nn(pr)->supplies - rt::nn(pa)->supplies) / 10;
      Add(s, rt::PStr<255>(rt::lit("N")), (i64)(i32)rt::nn(pr)->N - rt::nn(pa)->N);
      score += rt::abs64((i64)(i32)rt::nn(pr)->N - rt::nn(pa)->N) / 10;
      Add(s, rt::PStr<255>(rt::lit("T")), (i64)(i32)rt::nn(pr)->T - rt::nn(pa)->T);
      score += rt::abs64((i64)(i32)rt::nn(pr)->T - rt::nn(pa)->T) / 10;
      Add(s, rt::PStr<255>(rt::lit("D")), (i64)(i32)rt::nn(pr)->D - rt::nn(pa)->D);
      score += rt::abs64((i64)(i32)rt::nn(pr)->D - rt::nn(pa)->D) / 10;
      Add(s, rt::PStr<255>(rt::lit("M")), (i64)(i32)rt::nn(pr)->M - rt::nn(pa)->M);
      score += rt::abs64((i64)(i32)rt::nn(pr)->M - rt::nn(pa)->M) / 10;
      d = (i32)rt::nn(pr)->mines + rt::nn(pr)->factories + rt::nn(pr)->defense - ((i32)rt::nn(pa)->mines + rt::nn(pa)->factories + rt::nn(pa)->defense);
      Add(s, rt::PStr<255>(rt::lit("struct.")), d);
      score += rt::abs32(d);
      Add(s, rt::PStr<255>(rt::lit("happy")), (i32)rt::nn(pr)->Cstat - rt::nn(pa)->Cstat);
      score += rt::abs64((i32)rt::nn(pr)->Cstat - rt::nn(pa)->Cstat) * 2;
      if (rt::nn(pr)->natives >= 0 && rt::nn(pa)->natives >= 0) {
        Add(s, rt::PStr<255>(rt::lit("natives")), (i64)(i32)rt::nn(pr)->natives - rt::nn(pa)->natives);
        score += rt::abs64((i64)(i32)rt::nn(pr)->natives - rt::nn(pa)->natives) / 10;
      }
      if (rt::empty(s)) {
        continue;
      }
      uSimul::AddRow(2, p, score, uAuxF::No, s);
    }
    for (rt::Up f90(i, 1, uVPAData::NUM_MINES); f90.go; f90.next()) {
      ma = rt::nn(old)->mines[i];
      mr = rt::nn(now)->mines[i];
      if (ma != nullptr && rt::nn(ma)->when != uVPAData::c.today - 1) {
        ma = nullptr;
      }
      if (mr != nullptr && rt::nn(mr)->when != uVPAData::c.today) {
        mr = nullptr;
      }
      if (ma == nullptr && mr == nullptr) {
        continue;
      }
      if (ma != nullptr && mr != nullptr && rt::nn(ma)->owner != rt::nn(mr)->owner) {
        ma = nullptr;
      }
      if (ma == nullptr) {
        if (rt::nn(mr)->owner == uVPAData::v.player) {
          uSimul::AddRow(3, i, 300, uAuxF::No, rt::cat(rt::lit("new, "), rt::sv(uStrF::NStr0(rt::nn(mr)->units)), rt::lit(" units")));
        } else {
          uSimul::AddRow(3, i, 600, uAuxF::No, rt::cat(rt::lit("new, "), rt::sv(uStrF::NStr0(rt::nn(mr)->units)), rt::lit(" units ("), rt::sv(uSimul::IIFS((rt::nn(mr)->web & 1) == 1, rt::PStr<255>(rt::lit("web")), rt::PStr<255>(rt::lit("mines")))), rt::lit(")")));
        }
        continue;
      }
      if (mr == nullptr) {
        if (rt::nn(rt::nn(old)->mines[i])->owner == uVPAData::v.player) {
          uSimul::AddRow(3, i, 300, uAuxF::No, rt::PStr<255>(rt::lit("gone")));
        } else {
          uSimul::AddRow(3, i, 100, uAuxF::No, rt::PStr<255>(rt::lit("not seen any more")));
        }
        continue;
      }
      d = (i64)rt::nn(mr)->units - rt::nn(ma)->units;
      if (d == 0) {
        continue;
      }
      uSimul::AddRow(3, i, rt::abs32(d) / 20, uAuxF::No, rt::cat(rt::lit("units "), rt::sv(uSimul::Sgn(d)), rt::lit(" ("), rt::sv(uStrF::NStr0(rt::nn(mr)->units)), rt::lit(", r "), rt::sv(uStrF::NStr0(rt::trunc_((double)rt::sqrt_(1.0f * (float)rt::nn(mr)->units)))), rt::lit(")")));
    }
  }
};
void BuildChanges(uVPAData::TurnData* now, uVPAData::TurnData* old, i16 first) {
  BuildChanges_F f_{now, old, first};
  f_.run();
}

static uVPAData::TurnData* AiS = nullptr;                   // 1.0.36: the turn as it is and with all proposals of the AI
static uVPAData::TurnData* AiE = nullptr;
// all = the whole plan; else what is selected.  Of the AI only what is selected, after the plan
void DoTakeover(Bool all) {
  uSimul::pv.SimLogN = 0;
  uSimul::pv.SimTookS = 0;
  uSimul::pv.SimTookP = 0;
  for (const u8 part : {1, 2}) {
    uVPAData::TurnData* a = part == 1 ? uSimul::pv.PV.S : AiS;
    uVPAData::TurnData* b = part == 1 ? uSimul::pv.PV.E : AiE;
    if (part == 1 && !uSimul::pv.PVHave) {
      continue;
    }
    if (a == nullptr || b == nullptr) {
      continue;
    }
    rt::new_(uSimul::pv.SelS);
    rt::new_(uSimul::pv.SelP);
    rt::fill(uSimul::pv.SelS, (int)sizeof(uSimul::TBoolS), (int)0);
    rt::fill(uSimul::pv.SelP, (int)sizeof(uSimul::TBoolP), (int)0);
    i16 n = 0;
    for (i16 i = 1; i <= uSimul::pv.NRows; i++) {
      const uSimul::TRow& r = (*rt::nn(uSimul::pv.Rows))[i];
      if (r.part == part && r.orders && (r.sel || (all && part == 1))) {
        ++n;
        if (r.kind == 1) {
          (*rt::nn(uSimul::pv.SelS))[r.id] = uAuxF::Yes;
        } else if (r.kind == 2) {
          (*rt::nn(uSimul::pv.SelP))[r.id] = uAuxF::Yes;
        }
      }
    }
    if (n > 0) {
      uSimul::pv.UseSel = uAuxF::Yes;
      uSimul::pv.Takeover = uAuxF::Yes;
      uSimul::ApplyOrders(a, b, rt::nn(uVPAData::c.TEnd)->data, uVPAData::c.today);
      for (i16 i = 1; part == 1 && i <= uSimul::pv.NRows; i++) {
        const uSimul::TRow& r = (*rt::nn(uSimul::pv.Rows))[i];
        if (r.part == part && r.orders && (r.sel || all)) {
          NoPlan(r.kind == 2 ? r.id : 0, r.kind == 1 ? r.id : 0);
        }
      }
      uSimul::pv.Takeover = uAuxF::No;
      uSimul::pv.UseSel = uAuxF::No;
    }
    rt::freemem((void*)uSimul::pv.SelS);
    rt::freemem((void*)uSimul::pv.SelP);
    uSimul::pv.SelS = nullptr;
    uSimul::pv.SelP = nullptr;
  }
  uSimul::pv.SimDirty = 1;
}

// 1.0.36: a ship built in the simulation has the first free number there, the host gave another one.  In the plan it gets
// the real number: the same hull at the same place, new for us in this turn.
static void RenumberBuilt(uVPAData::TurnData* old, uVPAData::TurnData* now, uSimul::TSimT* t, i16 n) {
  const i16 me = uVPAData::v.player;
  const auto mine = [&](const uVPAData::TurnData* d, i16 i) { return d->ship[i] != nullptr && d->ship[i]->owner == me; };
  uVPAData::TurnData* S = t[0].S;
  if (S == nullptr) {
    return;
  }
  for (i16 i = 1; i <= uVPAData::NUM_SHIPS; i++) {
    if (!mine(S, i) || mine(old, i) || mine(now, i)) {
      continue;
    }
    for (i16 j = 1; j <= uVPAData::NUM_SHIPS; j++) {
      if (!mine(now, j) || mine(old, j) || mine(S, j) || now->ship[j]->when != uVPAData::c.today || now->ship[j]->hull != S->ship[i]->hull || now->ship[j]->x != S->ship[i]->x || now->ship[j]->y != S->ship[i]->y) {
        continue;
      }
      for (i16 k = 0; k < n; k++) {
        for (uVPAData::TurnData* d : {t[k].S, t[k].E}) {
          if (d == nullptr) {
            continue;
          }
          std::swap(d->ship[i], d->ship[j]);
          const auto turn = [&](i16& q) { q = q == i ? j : q == j ? i : q; };
          for (i16 q = 1; q <= uVPAData::NUM_SHIPS; q++) {
            if (uVPAData::SRec* s = d->ship[q]; s != nullptr && s->owner == me) {
              if (q == i || q == j) {
                s->ship_id = q;
              }
              if (s->mission == 7) {
                turn(s->tow_ship);
              }
              if (s->mission == 8 || s->mission == 21) {
                turn(s->intr_ship);
              }
              turn(s->TSh);
            }
          }
          for (i16 p = 1; p <= uVPAData::NUM_PLANETS; p++) {
            if (d->base[p] != nullptr && d->base[p]->owner == me) {
              turn(d->base[p]->fShip);
            }
          }
        }
      }
      break;
    }
  }
}

// ---------------------------------------------------------------------
// 1.0.37: the last part of the page: the turn before is simulated with the orders that were given, and the result stands
// against what the host sent (the files *.DIS, before anything was done in this turn).  A planet is counted together with the
// own ships there, so moved cargo is no difference.  For the player and for finding mistakes of the simulation.
struct RealTurn {
  Bool host = false;                 // from the files of the host
  std::vector<uVPAData::SRec> ship;  // index = number, owner 0 = not ours
  std::vector<uVPAData::PRec> planet;
  std::vector<uVPAData::BRec> base;
};
static RealTurn ReadReal(const uVPAData::TurnData* now) {
  RealTurn r;
  uVPAData::SRec s0;
  uVPAData::PRec p0;
  uVPAData::BRec b0;
  rt::fill(&s0, (int)sizeof(s0), (int)0);
  rt::fill(&p0, (int)sizeof(p0), (int)0);
  rt::fill(&b0, (int)sizeof(b0), (int)0);
  r.ship.assign(uVPAData::NUM_SHIPS + 1, s0);
  r.planet.assign(uVPAData::NUM_PLANETS + 1, p0);
  r.base.assign(uVPAData::NUM_PLANETS + 1, b0);
  rt::File f;
  const i16 me = uVPAData::v.player;
  const auto open = [&](uVPAData::xtype x) { return uVPAData::OpenRW(f, rt::PStr<24>(rt::cat(rt::sv(uVPAData::c.xFName[x]), rt::sv(uVPAData::v.plstr), rt::lit(".DIS"))), uAuxF::No); };
  i16 n = 0, id = 0;
  i32 got = 0;
  if (uVPAData::c.RWMode && open(uVPAData::Sh)) {
    rt::blockread(f, &n, 2);
    for (i16 i = 1; i <= n && rt::ioresult() == 0; i++) {
      uVPAData::SRec h = s0;
      rt::blockread(f, &h, uVPAData::SRecordSize);
      if (h.owner == me && h.when >= 1 && h.when <= uVPAData::NUM_SHIPS) {      // when = the number here
        r.ship[h.when] = h;
        ++got;
      }
    }
    uVPAData::CloseData(f);
    if (open(uVPAData::Pl)) {
      rt::blockread(f, &n, 2);
      for (i16 i = 1; i <= n && rt::ioresult() == 0; i++) {
        uVPAData::PRec p = p0;
        rt::blockread(f, &p.owner, 2);
        rt::blockread(f, &id, 2);
        rt::blockread(f, &p.fcode, 81);
        if (p.owner == me && id >= 1 && id <= uVPAData::NUM_PLANETS) {
          r.planet[id] = p;
          ++got;
        }
      }
      uVPAData::CloseData(f);
    }
    if (open(uVPAData::Ba)) {
      rt::blockread(f, &n, 2);
      for (i16 i = 1; i <= n && rt::ioresult() == 0; i++) {
        uVPAData::BRec b = b0;
        rt::blockread(f, &id, 2);
        uVPAData::ReadBaseDat(f, b);
        if (id >= 1 && id <= uVPAData::NUM_PLANETS) {
          uVPAData::Base11Get(uAuxF::Yes, id, b.LL[11], b.TT[11]);
          b.owner = me;
          r.base[id] = b;
        }
      }
      uVPAData::CloseData(f);
    }
  }
  r.host = got > 0;
  if (!r.host) {
    for (i16 i = 1; i <= uVPAData::NUM_SHIPS; i++) {
      if (now->ship[i] != nullptr && now->ship[i]->owner == me && now->ship[i]->when == uVPAData::c.today) {
        r.ship[i] = *now->ship[i];
      }
    }
    for (i16 i = 1; i <= uVPAData::NUM_PLANETS; i++) {
      if (now->planet[i] != nullptr && now->planet[i]->owner == me) {
        r.planet[i] = *now->planet[i];
        if (now->base[i] != nullptr) {
          r.base[i] = *now->base[i];
        }
      }
    }
  }
  return r;
}

// the columns of the numbers: width of each, and where the text behind them begins
static constexpr int CmpW[13] = {6, 6, 6, 6, 6, 6, 6, 4, 4, 4, 4, 4, 7};
static constexpr int CmpEnd = 69;
static std::string CmpLine(const i32 (&d)[13], const std::string& more) {
  std::string o;
  for (int k = 0; k < 13; k++) {
    std::string c = d[k] == 0 ? "" : (d[k] > 0 ? "+" : "") + std::to_string(d[k]);
    if ((int)c.size() > CmpW[k]) {
      c = std::string(CmpW[k] - 1, d[k] > 0 ? '+' : '-');
    }
    o += std::string(CmpW[k] - c.size(), ' ') + c;
  }
  return more.empty() ? o : o + " " + more;
}
static void CmpRow(u8 kind, i16 id, i32 score, const std::string& t) {
  uSimul::AddRow(kind, id, score, uAuxF::No, rt::PStr<255>(rt::SV(t.data(), (i32)std::min<size_t>(t.size(), 250))));
}

static void BuildCompare(uVPAData::TurnData* now, uVPAData::TurnData* old) {
  const i16 me = uVPAData::v.player;
  const i16 t0 = uSimul::pv.SimT0;
  uSimul::pv.SimT0 = uVPAData::c.today - 1;
  uVPAData::TurnData* S = uSimul::HostStep(old, uVPAData::c.today - 1, nullptr);
  uSimul::pv.SimT0 = t0;
  uSimul::ClearNotes(uVPAData::c.today);
  uSimul::TSimT one{S, nullptr, nullptr};
  RenumberBuilt(old, now, &one, 1);
  const RealTurn R = ReadReal(now);
  uSimul::AddRow(0, 0, 0, uAuxF::No, rt::cat(rt::lit("simulation of T"), rt::sv(uStrF::NStr0(uVPAData::c.today - 1)), rt::lit(" against the real turn: more (+) or less (-) than simulated"), R.host ? rt::lit("") : rt::lit(", with the orders of today")));
  const i16 head = uSimul::pv.NRows;
  uSimul::AddRow(5, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("    Ne    Tr    Du    Mo   Sup Clans    MC Min Fac Def Hap NHp Native")));
  const auto sum = [](i32 (&d)[13], const uVPAData::SRec& s, i32 f) {
    for (int k = 1; k <= 7; k++) {
      d[k <= 5 ? k - 1 : k - 1] += f * ((k == 7 && s.mission < 900 ? s.credits : uSimul::ShipAll(const_cast<uVPAData::SRec*>(&s), k)));
    }
  };
  const auto any = [](const i32 (&d)[13]) { return std::any_of(d, d + 13, [](i32 v) { return v != 0; }); };
  const auto size = [](const i32 (&d)[13]) {
    i32 m = 0;
    for (i32 v : d) {
      m = std::max(m, rt::abs32(v));
    }
    return m;
  };
  i32 all[13] = {};
  struct Part {
    i32 d[13] = {};
    std::string more;
    i16 ship = 0;
  };
  std::vector<Part> pl(uVPAData::NUM_PLANETS + 1);
  std::vector<std::pair<i16, Part>> alone;
  const auto say = [](std::string& o, const std::string& t) { o += (o.empty() ? "" : ", ") + t; };
  const auto was = [&](std::string& o, const char* n, i32 a, i32 b) {
    if (a != b) {
      say(o, std::string(n) + " " + std::to_string(a) + ">" + std::to_string(b));
    }
  };
  for (i16 i = 1; i <= uVPAData::NUM_SHIPS; i++) {
    const uVPAData::SRec* a = S->ship[i] != nullptr && S->ship[i]->owner == me ? S->ship[i] : nullptr;
    const uVPAData::SRec* b = R.ship[i].owner == me ? &R.ship[i] : nullptr;
    if (a == nullptr && b == nullptr) {
      continue;
    }
    if (a != nullptr && b != nullptr) {                    // the sum: only what is ours in both
      sum(all, *a, -1);
      sum(all, *b, 1);
    }
    Part x;
    x.ship = i;
    if (a == nullptr || b == nullptr) {
      x.more = a == nullptr ? "not in the simulation" : "gone, not so in the simulation";
      alone.push_back({i, x});
      continue;
    }
    if (a->x != b->x || a->y != b->y) {
      say(x.more, std::to_string(std::lround(std::hypot((double)(a->x - b->x), (double)(a->y - b->y)))) + "ly off, expected (" + std::to_string(a->x) + "," + std::to_string(a->y) + ")");
    }
    was(x.more, "damage", a->damage, b->damage);
    was(x.more, "crew", a->crew, b->crew);
    const i16 p = a->x == b->x && a->y == b->y ? uSimul::PlanetAt(S, b->x, b->y) : 0;
    if (p > 0 && R.planet[p].owner == me && S->planet[p] != nullptr && S->planet[p]->owner == me) {
      sum(pl[p].d, *a, -1);
      sum(pl[p].d, *b, 1);
      const i32 t = b->TFnum - a->TFnum;
      if (t != 0 && R.base[p].owner != me) {
        was(x.more, b->bays > 0 ? "fighters" : "torps", a->TFnum, b->TFnum);
      }
    } else {
      sum(x.d, *a, -1);
      sum(x.d, *b, 1);
      was(x.more, b->bays > 0 ? "fighters" : "torps", a->TFnum, b->TFnum);
    }
    if (any(x.d) || !x.more.empty()) {
      alone.push_back({i, x});
    }
  }
  for (const auto& q : alone) {
    CmpRow(1, q.first, q.second.more.empty() ? size(q.second.d) : std::max<i32>(size(q.second.d), 20), CmpLine(q.second.d, q.second.more));
  }
  for (i16 p = 1; p <= uVPAData::NUM_PLANETS; p++) {
    const uVPAData::PRec* a = S->planet[p] != nullptr && S->planet[p]->owner == me ? S->planet[p] : nullptr;
    const uVPAData::PRec* b = R.planet[p].owner == me ? &R.planet[p] : nullptr;
    if (a == nullptr && b == nullptr) {
      continue;
    }
    Part& x = pl[p];
    const i32 d[13] = {b != nullptr ? b->N : 0, b != nullptr ? b->T : 0, b != nullptr ? b->D : 0, b != nullptr ? b->M : 0, b != nullptr ? b->supplies : 0, b != nullptr ? b->colonists : 0, b != nullptr ? b->funds : 0};
    const i32 e[13] = {a != nullptr ? a->N : 0, a != nullptr ? a->T : 0, a != nullptr ? a->D : 0, a != nullptr ? a->M : 0, a != nullptr ? a->supplies : 0, a != nullptr ? a->colonists : 0, a != nullptr ? a->funds : 0};
    for (int k = 0; k < 7; k++) {
      all[k] += a != nullptr && b != nullptr ? d[k] - e[k] : 0;
      x.d[k] += d[k] - e[k];
    }
    if (a == nullptr || b == nullptr) {
      Part y;
      CmpRow(2, p, 500, CmpLine(y.d, a == nullptr ? "ours, not so in the simulation" : "lost, not so in the simulation"));
      continue;
    }
    x.d[7] = b->mines - a->mines;
    x.d[8] = b->factories - a->factories;
    x.d[9] = b->defense - a->defense;
    x.d[10] = b->Cstat - a->Cstat;
    if (a->natives > 0 || b->natives > 0) {
      x.d[11] = b->Nstat - a->Nstat;
      x.d[12] = b->natives - a->natives;
    }
    const uVPAData::BRec* c = S->base[p] != nullptr && S->base[p]->owner == me ? S->base[p] : nullptr;
    const uVPAData::BRec* g = R.base[p].owner == me ? &R.base[p] : nullptr;
    if ((c == nullptr) != (g == nullptr)) {
      say(x.more, g != nullptr ? "base not in the simulation" : "no base");
    } else if (c != nullptr) {
      i32 fa = c->fighters, fb = g->fighters, ta = 0, tb = 0;
      for (int k = 1; k <= 11; k++) {
        ta += c->TT[k];
        tb += g->TT[k];
      }
      for (i16 i = 1; i <= uVPAData::NUM_SHIPS; i++) {
        const uVPAData::SRec* u = S->ship[i];
        const uVPAData::SRec& w = R.ship[i];
        if (u != nullptr && u->owner == me && w.owner == me && u->x == w.x && u->y == w.y && uSimul::PlanetAt(S, w.x, w.y) == p) {
          (w.bays > 0 ? fa : ta) += u->TFnum;
          (w.bays > 0 ? fb : tb) += w.TFnum;
        }
      }
      was(x.more, "fighters", fa, fb);
      was(x.more, "torps", ta, tb);
      was(x.more, "base def", c->defense, g->defense);
      was(x.more, "base dmg", c->damage, g->damage);
    }
    if (any(x.d)) {
      CmpRow(2, p, size(x.d), CmpLine(x.d, ""));
    }
    if (!x.more.empty()) {                                 // a line of its own: the columns take the whole width
      CmpRow(2, p, 20, CmpLine(Part().d, x.more));
    }
  }
  if (any(all)) {
    CmpRow(5, 1, size(all), CmpLine(all, ""));
  }
  // foreign ships that were seen in both turns: the simulation lets them fly on along their course
  for (i16 i = 1; i <= uVPAData::NUM_SHIPS; i++) {
    const uVPAData::SRec *o = old->ship[i], *a = S->ship[i], *b = now->ship[i];
    if (o == nullptr || a == nullptr || b == nullptr || o->owner == me || b->owner == me || o->owner != b->owner || o->when != uVPAData::c.today - 1 || b->when != uVPAData::c.today) {
      continue;
    }
    if (const long d = std::lround(std::hypot((double)(a->x - b->x), (double)(a->y - b->y))); d > 0) {
      CmpRow(6, i, d, "is " + std::to_string(d) + "ly beside its seen course, expected (" + std::to_string(a->x) + "," + std::to_string(a->y) + "), now (" + std::to_string(b->x) + "," + std::to_string(b->y) + ")");
    }
  }
  // mine fields: by owner and centre, a new one may have another number
  std::vector<Bool> used(uVPAData::NUM_MINES + 1, false);
  const i16 T = uVPAData::c.today;
  for (i16 i = 1; i <= uVPAData::NUM_MINES; i++) {
    const uVPAData::MRec* a = S->mines[i];
    if (a == nullptr || a->when != T) {
      continue;
    }
    i16 j = 0;
    for (i16 k = 1; k <= uVPAData::NUM_MINES && j == 0; k++) {
      const uVPAData::MRec* b = now->mines[k];
      j = b != nullptr && !used[k] && b->when == T && b->owner == a->owner && b->x == a->x && b->y == a->y && ((b->web ^ a->web) & 1) == 0 ? k : 0;
    }
    if (j == 0) {
      if (a->owner == me) {
        CmpRow(3, i, 100, "gone, " + std::to_string(a->units) + " units in the simulation");
      }
      continue;
    }
    used[j] = true;
    const i32 u = now->mines[j]->units;
    if (u != a->units) {
      CmpRow(3, j, rt::abs32(u - a->units), std::to_string(a->units) + " units simulated, " + std::to_string(u) + " real: " + (u > a->units ? "+" : "") + std::to_string(u - a->units));
    }
  }
  for (i16 k = 1; k <= uVPAData::NUM_MINES; k++) {
    if (const uVPAData::MRec* b = now->mines[k]; b != nullptr && !used[k] && b->when == T && b->units > 0) {
      const Bool known = old->mines[k] != nullptr && old->mines[k]->x == b->x && old->mines[k]->y == b->y;
      CmpRow(3, k, 0, (known ? "seen again, " : b->owner == me ? "ours, not in the simulation, " : "new, ") + std::to_string(b->units) + " units");
    }
  }
  // ion storms: strength, size, new and gone ones are chance - one line; a wrong place is a difference
  i16 force = 0, fresh = 0, gone = 0;
  for (i16 i = 1; i <= 50; i++) {
    const uVPAData::IRec *a = S->ion[i], *b = now->ion[i];
    const Bool x = a != nullptr && a->radius > 0, y = b != nullptr && b->radius > 0;
    gone += x && !y;
    fresh += y && !x;
    if (x && y) {
      force += a->voltage != b->voltage || a->radius != b->radius;
      if (const long d = std::lround(std::hypot((double)(a->x - b->x), (double)(a->y - b->y))); d > 0) {
        CmpRow(4, i, 20, std::to_string(d) + "ly off, expected (" + std::to_string(a->x) + "," + std::to_string(a->y) + "), now (" + std::to_string(b->x) + "," + std::to_string(b->y) + ")");
      }
    }
  }
  if (force + fresh + gone > 0) {
    std::string o;
    if (force > 0) say(o, std::to_string(force) + " with another strength or size");
    if (fresh > 0) say(o, std::to_string(fresh) + " new");
    if (gone > 0) say(o, std::to_string(gone) + " gone");
    CmpRow(4, 0, 0, o + " (chance, not in the simulation)");
  }
  if (uSimul::pv.NRows == head + 1) {
    uSimul::pv.NRows = head;
    CmpRow(5, 2, 0, "everything as simulated");
  }
  uSimul::FreeTD(S);
}

struct SimComparePage_F {
  Bool auto_;
  i16 top;
  i16 cur;
  i16 i;
  i16 n;
  u16 k;
  Bool done;
  Bool took;
  rt::PStr<255> s;
  uVPAData::TurnData* nowD;
  uVPAData::TurnData* oldD;
  uVPAData::TRec* tp;
  Bool plan;
  Bool ai;
  i16 nplan;
  static constexpr int Y0 = 40;
  static constexpr int LH = 10;
  static constexpr int NV = 38;
  void KeyHelp(i16 x, i16 y, const rt::PStr<255>& k, const rt::PStr<255>& t) {
    uptcgraph::SetColor(uptcgraph::Yellow);
    uptcgraph::OutTextXY(x, y, k);
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(x + (k.len + 1) * 8, y, rt::cat(rt::lit("- "), rt::sv(t)));
  }
  void Draw() {
    i16 i;
    i16 y;
    uScreen::Clear(0, 0, uScreen::SRX, 479);
    scr::page(true, 854);                                  // 1.0.36: the whole width (Clear goes back to 640)
    uptcgraph::SetColor(uptcgraph::White);
    if (plan || ai) {
      uptcgraph::OutTextXY(0, 0, rt::cat(rt::lit("C H E C K   turn "), rt::sv(uStrF::NStr0(uVPAData::c.today)), plan ? rt::lit(" against the simulation") : rt::lit(""), plan && ai ? rt::lit(",") : rt::lit(""), ai ? rt::lit(" with the proposals of the AI") : rt::lit("")));
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::OutTextXY(0, 14, rt::PStr<255>(rt::lit("Ships, then planets, each by number.  [x] = take over; nothing is changed before T or A.")));
    } else {
      uptcgraph::OutTextXY(0, 0, rt::cat(rt::lit("C H A N G E S   turn "), rt::sv(uStrF::NStr0(uVPAData::c.today)), rt::lit(" against turn "), rt::sv(uStrF::NStr0(uVPAData::c.today - 1))));
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::OutTextXY(0, 14, rt::PStr<255>(rt::lit("No plan of the turn before. Ships, then planets, each by number.")));
    }
    uptcgraph::SetColor(uptcgraph::DarkGray);
    uptcgraph::OutTextXY(0, 26, rt::PStr<255>(rt::lit("    object                         difference")));
    for (rt::Up f94(i, 0, NV - 1); f94.go; f94.next()) {
      if (top + i > uSimul::pv.NRows) {
        break;
      }
      y = Y0 + i * LH;
      {
        auto& w26 = (*rt::nn(uSimul::pv.Rows))[top + i];
        if (w26.kind == 0) {
          // 4.1.64: the line between plan and changes
          if (top + i == cur) {
            uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Blue);
            uptcgraph::Bar(0, y - 1, uScreen::SRX, y + 8);
          }
          uptcgraph::SetColor(uptcgraph::DarkGray);
          uptcgraph::Line(0, y + 4, 30, y + 4);
          uptcgraph::Line(40 + w26.txt.len * 8, y + 4, uScreen::SRX, y + 4);
          uptcgraph::SetColor(uptcgraph::LightGray);
          uptcgraph::OutTextXY(36, y, rt::PStr<255>(rt::sv(w26.txt)));
        } else {
          if (top + i == cur) {
            uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Blue);
            uptcgraph::Bar(0, y - 1, uScreen::SRX, y + 8);
          }
          if (w26.orders) {
            uptcgraph::SetColor(uptcgraph::Yellow);
            if (w26.sel) {
              uptcgraph::OutTextXY(0, y, rt::PStr<255>(rt::lit("[x]")));
            } else {
              uptcgraph::OutTextXY(0, y, rt::PStr<255>(rt::lit("[ ]")));
            }
          }
          static constexpr u8 kc[7] = {uptcgraph::White, uptcgraph::LightCyan, uptcgraph::LightGreen, uptcgraph::LightMagenta, uptcgraph::Yellow, uptcgraph::White, uptcgraph::LightRed};
          uptcgraph::SetColor(kc[w26.kind]);
          if (w26.kind == 1) {
            rt::sassign(s, rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(w26.id)), rt::lit(" "), rt::sv(uSimul::ShipName(rt::nn(nowD)->ship[w26.id]))));
          } else if (w26.kind == 2) {
            rt::sassign(s, rt::cat(rt::lit("Planet "), rt::sv(uStrF::NStr0(w26.id)), rt::lit(" "), rt::sv(uSimul::PlName(w26.id))));
          } else if (w26.kind == 3) {
            rt::sassign(s, rt::cat(rt::lit("Mines "), rt::sv(uStrF::NStr0(w26.id))));
          } else if (w26.kind == 4) {
            rt::sassign(s, w26.id == 0 ? rt::PStr<255>(rt::lit("Ion storms")) : rt::PStr<255>(rt::cat(rt::lit("Ion storm "), rt::sv(uStrF::NStr0(w26.id)))));
          } else if (w26.kind == 6) {
            rt::sassign(s, rt::cat(rt::lit("Foreign "), rt::sv(uStrF::NStr0(w26.id)), rt::lit(" "), rt::sv(uSimul::ShipName(rt::nn(uVPAData::c.TEnd)->data->ship[w26.id]))));
          } else {
            rt::sassign(s, w26.id == 1 ? rt::lit("all planets and ships") : rt::lit(""));
          }
          if (w26.kind == 1 && rt::cmp(rt::sv(s), rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(w26.id)), rt::lit(" "))) == 0 && plan && rt::nn(uSimul::pv.PV.S)->ship[w26.id] != nullptr) {
            rt::sassign(s, rt::cat(rt::sv(s), rt::sv(uSimul::ShipName(rt::nn(uSimul::pv.PV.S)->ship[w26.id]))));
          }
          if (w26.kind == 1 && rt::cmp(rt::sv(s), rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(w26.id)), rt::lit(" "))) == 0 && oldD != nullptr) {
            rt::sassign(s, rt::cat(rt::sv(s), rt::sv(uSimul::ShipName(rt::nn(oldD)->ship[w26.id]))));
          }
          uptcgraph::OutTextXY(32, y, rt::copy(rt::sv(s), 1, 30));
          if (w26.part == 2) {
            uptcgraph::SetColor(w26.orders ? uptcgraph::White : uptcgraph::DarkGray);
          } else if (w26.part == 3) {
            uptcgraph::SetColor(uAuxF::IIF(w26.score >= 600, uptcgraph::LightRed, uAuxF::IIF(w26.score >= 100, uptcgraph::Yellow, uptcgraph::LightGray)));
          } else {
            uptcgraph::SetColor(uAuxF::IIF(w26.score >= 100, uptcgraph::LightRed, uAuxF::IIF(w26.score >= 20, uptcgraph::Yellow, uptcgraph::LightGray)));
          }
          if (w26.part == 4 && (w26.kind == 1 || w26.kind == 2 || (w26.kind == 5 && w26.id == 1))) {
            // 1.0.37: the differences in columns, + green, - red, one or two units dark
            for (int k = 0, x = 0; k < 13; x += CmpW[k++]) {
              const std::string c((const char*)w26.txt.s + x, (size_t)CmpW[k]);
              const size_t q = c.find_first_of("+-");
              if (q == std::string::npos) {
                continue;
              }
              const int n = std::abs(atoi(c.c_str() + q));
              uptcgraph::SetColor(n > 0 && n <= 2 ? uptcgraph::DarkGray : c[q] == '+' ? uptcgraph::LightGreen : uptcgraph::LightRed);
              uptcgraph::OutTextXY(280 + x * 8, y, rt::PStr<255>(rt::SV(c.data(), (i32)c.size())));
            }
            if (w26.txt.len > CmpEnd) {                    // the text stands in front of the empty columns, else behind them
              const std::string c((const char*)w26.txt.s, CmpEnd), t((const char*)w26.txt.s + CmpEnd + 1, (size_t)(w26.txt.len - CmpEnd - 1));
              const Bool empty = c.find_first_not_of(' ') == std::string::npos;
              const i16 x = empty ? 280 : 280 + 42 * 8 + 8;
              uptcgraph::SetColor(uptcgraph::Yellow);
              uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::SV(t.data(), (i32)std::min<size_t>(t.size(), (size_t)((uScreen::SRX - x) / 8)))));
            }
          } else {
            if (w26.part == 4) {
              uptcgraph::SetColor(w26.kind == 5 ? uptcgraph::DarkGray : w26.score >= 20 ? uptcgraph::Yellow : uptcgraph::LightGray);
            }
            uptcgraph::OutTextXY(280, y, rt::copy(rt::sv(w26.txt), 1, (uScreen::SRX - 280) / 8));
          }
        }
      }
    }
    if (cur >= 1 && cur <= uSimul::pv.NRows && (*rt::nn(uSimul::pv.Rows))[cur].txt.len > (uScreen::SRX - 280) / 8) {
      // the whole text of the line, when it is longer
      const auto& r = (*rt::nn(uSimul::pv.Rows))[cur];
      const i16 w = (uScreen::SRX + 1) / 8;
      uptcgraph::SetColor(uptcgraph::DarkGray);
      uptcgraph::Line(0, 422, uScreen::SRX, 422);
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(0, 428, rt::copy(rt::sv(r.txt), 1, w));
      uptcgraph::OutTextXY(0, 438, rt::copy(rt::sv(r.txt), w + 1, w));
    }
    if (uSimul::pv.NRows == 0) {
      uptcgraph::SetColor(uptcgraph::LightGreen);
      if (plan) {
        uptcgraph::OutTextXY(32, Y0, rt::PStr<255>(rt::lit("Everything as planned, no orders to take over.")));
      } else {
        uptcgraph::OutTextXY(32, Y0, rt::PStr<255>(rt::lit("No changes.")));
      }
    }
    if (plan || ai) {
      KeyHelp(0, 456, rt::PStr<255>(rt::lit("Space")), rt::PStr<255>(rt::lit("select")));
      if (plan) {
        KeyHelp(648, 456, rt::PStr<255>(rt::lit("A")), rt::PStr<255>(rt::lit("take the whole plan")));
      }
      KeyHelp(240, 456, rt::PStr<255>(rt::lit("T")), rt::PStr<255>(rt::lit("take the selected")));
      KeyHelp(448, 456, rt::PStr<255>(rt::lit("N/Esc")), rt::PStr<255>(rt::lit("nothing")));
    } else {
      KeyHelp(0, 456, rt::PStr<255>(rt::lit("Esc")), rt::PStr<255>(rt::lit("back")));
    }
    KeyHelp(0, 468, rt::PStr<255>(rt::lit("Up/Down PgUp/PgDn")), rt::PStr<255>(rt::lit("move")));
    KeyHelp(240, 468, rt::PStr<255>(rt::lit("Enter")), rt::PStr<255>(rt::lit("go to it")));
    KeyHelp(416, 468, rt::PStr<255>(rt::lit("F1")), rt::PStr<255>(rt::lit("help")));
  }
  void ShowLog() {
    i16 i;
    uScreen::Clear(0, 0, uScreen::SRX, 479);
    scr::page(true, 854);
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(0, 0, rt::PStr<255>(rt::lit("O R D E R S   taken over")));
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(0, 14, rt::cat(rt::lit("Orders of "), rt::sv(uStrF::NStr0(uSimul::pv.SimTookS)), rt::sv(uSimul::IIFS(uSimul::pv.SimTookS == 1, rt::PStr<255>(rt::lit(" ship")), rt::PStr<255>(rt::lit(" ships")))), rt::lit(" and "), rt::sv(uStrF::NStr0(uSimul::pv.SimTookP)), rt::sv(uSimul::IIFS(uSimul::pv.SimTookP == 1, rt::PStr<255>(rt::lit(" planet")), rt::PStr<255>(rt::lit(" planets")))), rt::lit(" taken over.")));
    if (uSimul::pv.SimLogN == 0) {
      uptcgraph::OutTextXY(0, 24, rt::PStr<255>(rt::lit("Nothing had to be adapted.")));
    } else {
      uptcgraph::OutTextXY(0, 24, rt::PStr<255>(rt::lit("What did not fit any more was adapted:")));
    }
    uptcgraph::SetColor(uptcgraph::Yellow);
    for (rt::Up f95(i, 1, uAuxF::Min(uSimul::pv.SimLogN, 40)); f95.go; f95.next()) {
      uptcgraph::OutTextXY(0, 32 + i * 10, rt::PStr<255>(rt::sv(uSimul::pv.SimLog[i])));
    }
    if (uSimul::pv.SimLogN > 40) {
      uptcgraph::OutTextXY(0, 442, rt::cat(rt::lit("... and "), rt::sv(uStrF::NStr0(uSimul::pv.SimLogN - 40)), rt::lit(" more")));
    }
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(0, 468, rt::PStr<255>(rt::lit("Save with F2 as always. Any key ...")));
    uKeyboard::ReadKey();
  }
  void run() {
    if (uVPAData::v.SimActive) {
      uSimul::SimKey(0);
    }
    plan = uSimul::pv.PVHave && uSimul::pv.PV.S != nullptr && uSimul::pv.PV.E != nullptr && uSimul::pv.RealStart != nullptr;
    if (plan) {
      nowD = uSimul::pv.RealStart;
    } else {
      nowD = rt::nn(uVPAData::c.TEnd)->data;
    }
    oldD = nullptr;
    tp = uVPAData::TSearch(uVPAData::c.today - 1);
    if (tp != nullptr && (rt::nn(tp)->data != nullptr || uVPAData::LoadTurnData(tp))) {
      oldD = rt::nn(tp)->data;
    }
    ai = uAiHints::Load();
    if (ai) {
      uAiHints::Place();
    }
    if (!plan && !ai && oldD == nullptr) {
      if (!auto_) {
        uScreen::Clear(0, 468, uScreen::SMX, 479);
        uptcgraph::SetColor(uptcgraph::LightRed);
        uptcgraph::OutTextXY(0, 468, rt::PStr<255>(rt::lit("No turn before to compare with.")));
        uKeyboard::ReadKey();
        uScreen::Clear(0, 468, uScreen::SMX, 479);
      }
      return;
    }
    uScreen::MouseOff();
    uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
    uptcgraph::ClearDevice();
    scr::page(true, 854);                                  // 1.0.36: the whole width
    rt::new_(uSimul::pv.Rows);
    uSimul::pv.NRows = 0;
    RowPart = 1;
    if (plan) {
      // 1.0.37: only orders that can be carried out: they are tried on a copy, what changes nothing there does not stand here
      // (lost, no longer possible or given already).  What the turn brought stands in the last part
      uSimul::BuildRows();
      uVPAData::TurnData* now = rt::nn(uVPAData::c.TEnd)->data;
      uVPAData::TurnData* t = uSimul::CopyTD(now);
      uSimul::pv.UseSel = uAuxF::No;
      uSimul::pv.Takeover = uAuxF::No;
      uSimul::ApplyOrders(uSimul::pv.PV.S, uSimul::pv.PV.E, t, uVPAData::c.today);
      std::vector<uSimul::TRow> keep;
      i16 set = 0;
      for (i16 q = 1; q <= uSimul::pv.NRows; q++) {
        const uSimul::TRow r = (*rt::nn(uSimul::pv.Rows))[q];
        if (!r.orders) {
          continue;
        }
        if (r.kind == 1 ? now->ship[r.id] != nullptr && uSimul::ShipOrdersDiffer(now->ship[r.id], t->ship[r.id]) : now->planet[r.id] != nullptr && uSimul::PlanOrdersDiffer(now->planet[r.id], t->planet[r.id], now->base[r.id], t->base[r.id])) {
          keep.push_back(r);
        } else {
          ++set;
        }
      }
      uSimul::FreeTD(t);
      uSimul::pv.NRows = 0;
      uSimul::AddRow(0, 0, 0, uAuxF::No, rt::cat(rt::lit("execute last simulation T"), rt::sv(uStrF::NStr0(uVPAData::c.today - 1)), !keep.empty() ? rt::lit("") : set > 0 ? rt::lit(": all given already or no longer possible") : rt::lit(": no orders planned")));
      for (const uSimul::TRow& r : keep) {
        (*rt::nn(uSimul::pv.Rows))[++uSimul::pv.NRows] = r;
      }
    }
    nplan = uSimul::pv.NRows;
    if (ai) {
      RowPart = 2;
      uSimul::AddRow(0, 0, 0, uAuxF::No, rt::cat(rt::lit("proposals of the AI: "), rt::copy(rt::SV(uAiHints::File.data(), (i32)uAiHints::File.size()), 1, 60)));
      AiS = uSimul::CopyTD(rt::nn(uVPAData::c.TEnd)->data);
      AiE = uSimul::CopyTD(AiS);
      const std::vector<uAiHints::Row> v = uAiHints::Propose(AiS, AiE);
      for (const uAiHints::Row& r : v) {
        uSimul::AddRow(r.kind, r.id, 0, r.ok, rt::PStr<255>(rt::SV(r.txt.data(), (i32)std::min<size_t>(r.txt.size(), 250))));
        (*rt::nn(uSimul::pv.Rows))[uSimul::pv.NRows].sel = uAuxF::No;        // the player decides
      }
      if (v.empty()) {
        uSimul::AddRow(0, 0, 0, uAuxF::No, rt::PStr<255>(rt::lit("no orders proposed: the hints are markers and notes")));
      }
    }
    RowPart = 3;
    if (oldD != nullptr) {
      if (plan || ai) {
        uSimul::AddRow(0, 0, 0, uAuxF::No, rt::cat(rt::lit("changes since turn "), rt::sv(uStrF::NStr0(uVPAData::c.today - 1))));
      }
      uSimul::BuildChanges(nowD, oldD, uSimul::pv.NRows + 1);
      RowPart = 4;
      BuildCompare(rt::nn(uVPAData::c.TEnd)->data, oldD);
    }
    top = 1;
    cur = uSimul::pv.NRows > 1 && (*rt::nn(uSimul::pv.Rows))[1].kind == 0 ? 2 : 1;
    done = uAuxF::No;
    took = uAuxF::No;
    do {
      if (cur < top) {
        top = cur;
      }
      if (cur > top + NV - 1) {
        top = cur - NV + 1;
      }
      Draw();
      k = uKeyboard::ReadKey();
      switch (k) {
      case 18432: {
        if (cur > 1) {
          --cur;
        }
        break;
      }
      case 20480: {
        if (cur < uSimul::pv.NRows) {
          ++cur;
        }
        break;
      }
      case 18688: {
        cur = uAuxF::Max(1, cur - NV);
        break;
      }
      case 20736: {
        cur = uAuxF::Max(1, uAuxF::Min(uSimul::pv.NRows, cur + NV));
        break;
      }
      case 32: {
        if (uSimul::pv.NRows > 0 && (*rt::nn(uSimul::pv.Rows))[cur].orders) {
          (*rt::nn(uSimul::pv.Rows))[cur].sel = !(*rt::nn(uSimul::pv.Rows))[cur].sel;
          if (cur < uSimul::pv.NRows) {
            ++cur;
          }
        }
        break;
      }
      case 97: case 65: {
        if (plan) {
          uSimul::DoTakeover(uAuxF::Yes);
          took = uAuxF::Yes;
          done = uAuxF::Yes;
        }
        break;
      }
      case 116: case 84: {
        if (plan || ai) {
          n = 0;
          for (rt::Up f96(i, 1, uSimul::pv.NRows); f96.go; f96.next()) {
            if ((*rt::nn(uSimul::pv.Rows))[i].sel && (*rt::nn(uSimul::pv.Rows))[i].orders) {
              ++n;
            }
          }
          if (n > 0) {
            uSimul::DoTakeover(uAuxF::No);
            took = uAuxF::Yes;
          }
          done = uAuxF::Yes;
        }
        break;
      }
      case 13: {
        if (uSimul::pv.NRows > 0) {
          // 4.1.64: to the object
          {
            auto& w27 = (*rt::nn(uSimul::pv.Rows))[cur];
            if ((w27.kind == 1 || w27.kind == 6) && rt::nn(rt::nn(uVPAData::c.TEnd)->data)->ship[w27.id] != nullptr) {
              uVPAData::c.force = w27.id | uVPAData::LockS;
              uScreen::c.ForceKey = 13;
              done = uAuxF::Yes;
            } else if (w27.kind == 2 && rt::nn(rt::nn(uVPAData::c.TEnd)->data)->planet[w27.id] != nullptr) {
              uVPAData::c.force = w27.id | uVPAData::LockP;
              uScreen::c.ForceKey = 13;
              done = uAuxF::Yes;
            } else if (w27.kind == 4 && w27.id > 0 && rt::nn(rt::nn(uVPAData::c.TEnd)->data)->ion[w27.id] != nullptr) {
              uVPAData::c.force = w27.id | uVPAData::LockI;
              uScreen::c.ForceKey = 13;
              done = uAuxF::Yes;
            } else if (w27.kind == 3 && rt::nn(rt::nn(uVPAData::c.TEnd)->data)->mines[w27.id] != nullptr) {
              uVPAData::c.force = w27.id | uVPAData::LockM;
              uScreen::c.ForceKey = 13;
              done = uAuxF::Yes;
            }
          }
        }
        break;
      }
      case 110: case 78: case 27: {
        done = uAuxF::Yes;
        break;
      }
      case 15104: {
        i = uScreen::c.helpscr;
        uScreen::c.helpscr = uSimul::HelpSimPage;
        uptcgraph::ClearDevice();
        uScreen::Help();
        uScreen::c.helpscr = i;
        uptcgraph::ClearDevice();
        scr::page(true, 854);
        Draw();
        break;
      }
      }
    } while (!done);
    if (took) {
      ShowLog();
    }
    rt::freemem((void*)uSimul::pv.Rows);
    if (ai) {
      uSimul::FreeTD(AiS);
      uSimul::FreeTD(AiE);
      AiS = AiE = nullptr;
    }
    scr::page(true);
    uptcgraph::ClearDevice();
    uScreen::DrawRightScreen();
    if (uScreen::c.ForceKey != 13 && uVPAData::c.lock != 0) {
      uVPAData::c.force = uVPAData::c.lock;                // 1.0.39: as after Alt-R
      uScreen::c.ForceKey = 13;
    }
    uScreen::c.ch = 2;
    uScreen::MouseOn();
  }
};
void SimComparePage(Bool auto_) {
  SimComparePage_F f_{auto_};
  f_.run();
}

// 1.0.38: the orders in the answer of an AI, tried on a copy like on the page of Alt-S.  Besides that: is the cargo there, does
// it fit, does the ship move at all?
void AiCheck(std::string& out) {
  out += "\n## CHECK OF THE ANSWER\n";
  if (!uAiHints::Load()) {
    out += "all: the ships and planets in it are not ours, or turn and player are wrong\n";
    return;
  }
  uVPAData::TurnData* s = uSimul::CopyTD(rt::nn(uVPAData::c.TEnd)->data);
  uVPAData::TurnData* e = uSimul::CopyTD(s);
  const i16 me = uVPAData::v.player;
  static const char* const nm[7] = {"Ne", "Tri", "Dur", "Mol", "Sup", "clans", "MC"};
  const auto load = [](const uVPAData::SRec& r, int k) -> i32 {
    switch (k) {
    case 0: return r.fuel;
    case 1: return r.T;
    case 2: return r.D;
    case 3: return r.M;
    case 4: return r.Sup;
    case 5: return r.colonists;
    default: return r.credits;
    }
  };
  for (const uAiHints::Row& r : uAiHints::Propose(s, e)) {
    if (!r.ok && r.txt != "is so already") {
      out += (r.kind == 1 ? "S" : "P") + std::to_string(r.id) + ": " + r.txt + "\n";
    }
  }
  std::vector<std::pair<i16, i16>> done;                   // the places seen
  for (i16 i = 1; i <= uVPAData::NUM_SHIPS; i++) {
    const uVPAData::SRec *a = s->ship[i], *b = e->ship[i];
    if (a == nullptr || b == nullptr || a->owner != me || a->when != uVPAData::c.today) {
      continue;
    }
    const std::string id = "S" + std::to_string(i) + ": ";
    if ((b->wx != a->wx || b->wy != a->wy) && (b->wx != 0 || b->wy != 0) && b->warp == 0) {
      out += id + "gets a course but has warp 0\n";
    }
    Bool more = false;
    i32 old = std::max<i32>(a->TFnum, 0), sum = std::max<i32>(b->TFnum, 0);
    for (int k = 0; k < 7; k++) {
      more = more || load(*a, k) != load(*b, k);
      if (k >= 1 && k <= 5) {
        old += load(*a, k);
        sum += load(*b, k);
      }
    }
    if (b->hull >= 1 && b->hull <= uVPAData::NUM_HULLS && sum > uVPAData::v.Hulls[b->hull].cargo && sum > old) {
      out += id + "cargo " + std::to_string(sum) + ", room for " + std::to_string(uVPAData::v.Hulls[b->hull].cargo) + "\n";
    }
    const std::pair<i16, i16> here{a->x, a->y};
    if (!more || std::find(done.begin(), done.end(), here) != done.end()) {
      continue;
    }
    done.push_back(here);
    const i16 p = uSimul::PlanetAt(s, a->x, a->y);         // ships may give to each other: the place counts as a whole
    const uVPAData::PRec* q = p > 0 && s->planet[p] != nullptr && s->planet[p]->owner == me ? s->planet[p] : nullptr;
    const i32 have[7] = {q ? q->N : 0, q ? q->T : 0, q ? q->D : 0, q ? q->M : 0, q ? q->supplies : 0, q ? q->colonists : 0, q ? q->funds : 0};
    for (int k = 0; k < 7; k++) {
      i32 d = 0;
      for (i16 j = 1; j <= uVPAData::NUM_SHIPS; j++) {
        const uVPAData::SRec *x = s->ship[j], *y = e->ship[j];
        if (x != nullptr && y != nullptr && x->owner == me && x->x == a->x && x->y == a->y) {
          d += load(*y, k) - load(*x, k);
        }
      }
      if (d > std::max(have[k], 0)) {
        out += id + "loads " + std::to_string(d) + " " + nm[k] + ", " + (q ? "P" + std::to_string(p) + " has " + std::to_string(have[k]) : std::string("no planet of ours is here")) + "\n";
      }
    }
  }
  uSimul::FreeTD(s);
  uSimul::FreeTD(e);
}

void AiChanges(std::string& out) {
  uVPAData::TRec* tp = uVPAData::TSearch(uVPAData::c.today - 1);
  if (tp == nullptr || (tp->data == nullptr && !uVPAData::LoadTurnData(tp))) {
    return;
  }
  uVPAData::TurnData* now = rt::nn(uVPAData::c.TEnd)->data;
  rt::new_(uSimul::pv.Rows);
  for (int part = 3; part <= 4; part++) {
    uSimul::pv.NRows = 0;
    RowPart = part;
    if (part == 3) {
      out += "\n## CHANGES SINCE THE TURN BEFORE\n";
      uSimul::BuildChanges(now, tp->data, 1);
    } else {
      out += "\n## REAL TURN AGAINST WHAT WAS EXPECTED\n";
      BuildCompare(now, tp->data);
    }
    for (i16 i = part == 4 ? 2 : 1; i <= uSimul::pv.NRows; i++) {
      const uSimul::TRow& r = (*rt::nn(uSimul::pv.Rows))[i];
      static const char* const kind[7] = {"", "S", "P", "M", "I", "", "foreign S"};
      std::string t((const char*)r.txt.s, r.txt.len);
      if (part == 4 && (r.kind == 1 || r.kind == 2 || (r.kind == 5 && r.id == 1)) && r.txt.len >= CmpEnd) {      // the columns with their names
        static const char* const col[13] = {"Ne", "Tri", "Dur", "Mol", "Sup", "clans", "MC", "mines", "factories", "defense", "happy", "nat. happy", "natives"};
        std::string o;
        for (int k = 0, x = 0; k < 13; x += CmpW[k++]) {
          const std::string c = t.substr(x, CmpW[k]);
          if (const size_t q = c.find_first_of("+-"); q != std::string::npos) {
            o += std::string(o.empty() ? "" : ", ") + col[k] + " " + c.substr(q);
          }
        }
        if (t.size() > (size_t)CmpEnd) {
          o += (o.empty() ? "" : ", ") + t.substr(CmpEnd + 1);
        }
        t = o;
      } else if (r.kind == 5) {
        continue;
      }
      out += std::string(kind[r.kind]) + (r.kind == 5 ? "all" : r.id > 0 ? std::to_string(r.id) : "") + ": " + t + "\n";
    }
  }
  rt::freemem((void*)uSimul::pv.Rows);
}

// ---------------------------------------------------------------------
void DrawStartHint() {
  if (uSimul::v.StartHint == 0) {
    return;
  }
  uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
  uptcgraph::SetColor(uptcgraph::Yellow);
  // 4.1.67: centred, below the credits
  if (uSimul::v.StartHint == 1) {
    uptcgraph::OutTextXY(uScreen::MX0 + (uScreen::SRX + 1 - uScreen::MX0 - 120) / 2, 346, rt::PStr<255>(rt::lit("Sim plan: Alt-S")));
  } else if (uSimul::v.StartHint == 3) {
    uptcgraph::OutTextXY(uScreen::MX0 + (uScreen::SRX + 1 - uScreen::MX0 - 128) / 2, 346, rt::PStr<255>(rt::lit("AI hints: Alt-S")));
  } else {
    uptcgraph::OutTextXY(uScreen::MX0 + (uScreen::SRX + 1 - uScreen::MX0 - 112) / 2, 346, rt::PStr<255>(rt::lit("Changes: Alt-S")));
  }
}

// 4.1.68: planets.nu says the game is finished, the win condition "all
// planets" is reached, or (every host) all the others have neither planets
// nor ships left while they had some at the start: the final standings,
// with a cup for the winner
struct GameOverScreen_F {
  i16 r;
  i16 i;
  i16 j;
  i16 n;
  i16 np;
  i16 cx;
  i16 cy;
  i16 y;
  rt::Arr<i32,1,11> pl;
  rt::Arr<i32,1,11> sh;
  rt::Arr<i32,1,11> ml;
  rt::Arr<i16,1,11> ord_;
  rt::Arr<Bool,1,11> alive;
  Bool won;
  Bool over;
  Bool others;
  rt::PStr<255> s;
  rt::PStr<255> t;
  u16 kk;
  Bool GameOverScreen_r;
  rt::PStr<255> Pad(const rt::PStr<255>& a, i16 w) {
    rt::PStr<255> b;
    rt::PStr<255> Pad_r;
    rt::sassign(b, rt::sv(a));
    while (b.len < w) {
      rt::sassign(b, rt::cat(rt::sv(b), rt::lit(" ")));
    }
    rt::sassign(Pad_r, rt::sv(b));
    return Pad_r;
  }
  i16 Win(i16 r) {
    i16 Win_r;
    Win_r = 0;
    if (uVPAData::v.Addon.NU && !rt::empty(uNuGame::v.NuWinners) && rt::pos(rt::cat(rt::lit(","), rt::sv(uStrF::NStr0(r)), rt::lit(",")), rt::sv(uNuGame::v.NuWinners)) > 0) {
      Win_r = 1;
    }
    return Win_r;
  }
  rt::PStr<255> LPad(const rt::PStr<255>& a, i16 w) {
    rt::PStr<255> b;
    rt::PStr<255> LPad_r;
    rt::sassign(b, rt::sv(a));
    while (b.len < w) {
      rt::sassign(b, rt::cat(rt::lit(" "), rt::sv(b)));
    }
    rt::sassign(LPad_r, rt::sv(b));
    return LPad_r;
  }
  Bool run() {
    GameOverScreen_r = uAuxF::No;
    if (((uVPAData::v.TTurn == nullptr || uVPAData::c.TRoot == nullptr) || uVPAData::v.player < 1) || uVPAData::v.player > 11) {
      return GameOverScreen_r;
    }
    for (rt::Up f97(r, 1, 11); f97.go; f97.next()) {
      if (uVPAData::v.Addon.NU && uNuGame::v.NuHasScore) {
        pl[r] = uNuGame::v.NuScore[r][1];
        sh[r] = (i64)uNuGame::v.NuScore[r][3] + uNuGame::v.NuScore[r][4];
        ml[r] = uNuGame::v.NuScore[r][5];
      } else {
        pl[r] = rt::nn(uVPAData::v.TTurn)->score[r][1];
        sh[r] = rt::nn(uVPAData::v.TTurn)->score[r][2] + rt::nn(uVPAData::v.TTurn)->score[r][3];
        ml[r] = 0;
      }
      alive[r] = (rt::nn(uVPAData::c.TRoot)->score[r][1] > 0 || pl[r] > 0) || sh[r] > 0;
    }
    over = uAuxF::No;
    if (uVPAData::v.Addon.NU && uNuGame::v.NuInfo) {
      if (uNuGame::v.NuStatus == 3) {
        over = uAuxF::Yes;
      }
      np = uNuGame::NuSetInt(rt::AStr(rt::lit("numplanets")));
      if (uNuGame::v.NuWinCond == 5 && np > 0 && pl[uVPAData::v.player] >= np) {
        over = uAuxF::Yes;
      }
    }
    others = uAuxF::No;
    for (rt::Up f98(r, 1, 11); f98.go; f98.next()) {
      if (r != uVPAData::v.player && rt::nn(uVPAData::c.TRoot)->score[r][1] > 0) {
        others = uAuxF::Yes;
      }
    }
    if (others && (pl[uVPAData::v.player] > 0 || sh[uVPAData::v.player] > 0)) {
      j = 0;
      for (rt::Up f99(r, 1, 11); f99.go; f99.next()) {
        if (r != uVPAData::v.player && (pl[r] > 0 || sh[r] > 0)) {
          ++j;
        }
      }
      if (j == 0) {
        over = uAuxF::Yes;
      }
    }
    if (!over) {
      return GameOverScreen_r;
    }
    n = 0;
    for (rt::Up f100(r, 1, 11); f100.go; f100.next()) {
      if (alive[r]) {
        ++n;
        ord_[n] = r;
      }
    }
    for (rt::Up f101(i, 1, n - 1); f101.go; f101.next()) {
      for (rt::Up f102(j, i + 1, n); f102.go; f102.next()) {
        if (Win(ord_[j]) > Win(ord_[i]) || (Win(ord_[j]) == Win(ord_[i]) && (pl[ord_[j]] > pl[ord_[i]] || (pl[ord_[j]] == pl[ord_[i]] && (i64)ml[ord_[j]] + sh[ord_[j]] > (i64)ml[ord_[i]] + sh[ord_[i]])))) {
          r = ord_[i];
          ord_[i] = ord_[j];
          ord_[j] = r;
        }
      }
    }
    if (uVPAData::v.Addon.NU && !rt::empty(uNuGame::v.NuWinners)) {
      won = rt::pos(rt::cat(rt::lit(","), rt::sv(uStrF::NStr0(uVPAData::v.player)), rt::lit(",")), rt::sv(uNuGame::v.NuWinners)) > 0;
    } else {
      won = n > 0 && ord_[1] == uVPAData::v.player;
    }
    uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
    uScreen::Clear(0, 0, uScreen::SRX, 479);
    cx = 320;
    cy = 24;
    if (won) {
      // the cup: bowl, handles, stem, foot, laurel
      uptcgraph::SetColor(uptcgraph::Yellow);
      uptcgraph::Ellipse(cx, cy + 6, 0, 360, 44, 7);
      uptcgraph::Line(cx - 44, cy + 6, cx - 36, cy + 50);
      uptcgraph::Line(cx + 44, cy + 6, cx + 36, cy + 50);
      uptcgraph::Ellipse(cx, cy + 50, 180, 360, 36, 26);
      uptcgraph::Ellipse(cx - 44, cy + 26, 90, 270, 14, 16);
      uptcgraph::Ellipse(cx + 44, cy + 26, 270, 360, 14, 16);
      uptcgraph::Ellipse(cx + 44, cy + 26, 0, 90, 14, 16);
      uptcgraph::Line(cx - 6, cy + 76, cx - 6, cy + 96);
      uptcgraph::Line(cx + 6, cy + 76, cx + 6, cy + 96);
      uptcgraph::Line(cx - 26, cy + 96, cx + 26, cy + 96);
      uptcgraph::Line(cx - 30, cy + 108, cx + 30, cy + 108);
      uptcgraph::Line(cx - 26, cy + 96, cx - 30, cy + 108);
      uptcgraph::Line(cx + 26, cy + 96, cx + 30, cy + 108);
      uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Yellow);
      uptcgraph::FloodFill(cx, cy + 40, uptcgraph::Yellow);
      uptcgraph::SetColor(uptcgraph::Green);
      for (rt::Up f103(i, 0, 5); f103.go; f103.next()) {
        uptcgraph::Ellipse(cx - 74 - i * 3, cy + 90 - i * 16, 0, 360, 7, 4);
        uptcgraph::Ellipse(cx + 74 + i * 3, cy + 90 - i * 16, 0, 360, 7, 4);
      }
      uptcgraph::SetColor(uptcgraph::LightGreen);
      uptcgraph::Arc(cx - 20, cy + 60, 110, 230, 80);
      uptcgraph::Arc(cx + 20, cy + 60, 310, 360, 80);
      uptcgraph::Arc(cx + 20, cy + 60, 0, 70, 80);
    }
    uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 3);
    if (won) {
      uptcgraph::SetColor(uptcgraph::Yellow);
      rt::sassign(t, rt::lit("VICTORY IS YOURS!"));
    } else {
      uptcgraph::SetColor(uptcgraph::LightRed);
      rt::sassign(t, rt::lit("GAME OVER"));
    }
    uptcgraph::OutTextXY(cx - t.len * 12, 150, t);
    uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
    uptcgraph::SetColor(uptcgraph::White);
    if (won) {
      rt::sassign(t, rt::lit("Congratulations - you have won this game!"));
    } else {
      rt::sassign(s, rt::sv(uVPAData::v.RaceName[ord_[1]]));
      uStrF::Trim(s);
      rt::sassign(t, rt::cat(rt::lit("The winner: "), rt::sv(s)));
    }
    uptcgraph::OutTextXY(cx - t.len * 4, 188, t);
    uptcgraph::SetColor(uptcgraph::LightGray);
    rt::sassign(t, rt::cat(rt::lit("Turn "), rt::sv(uStrF::NStr0(rt::nn(uVPAData::v.TTurn)->turn)), rt::lit(" - final standings")));
    uptcgraph::OutTextXY(cx - t.len * 4, 202, t);
    y = 230;
    uptcgraph::SetColor(uptcgraph::Cyan);
    if (uVPAData::v.Addon.NU && uNuGame::v.NuHasScore) {
      rt::sassign(t, rt::cat(rt::sv(Pad(rt::PStr<255>(rt::lit("Rank")), 6)), rt::sv(Pad(rt::PStr<255>(rt::lit("Race")), 22)), rt::sv(LPad(rt::PStr<255>(rt::lit("Planets")), 8)), rt::sv(LPad(rt::PStr<255>(rt::lit("Military")), 12))));
    } else {
      rt::sassign(t, rt::cat(rt::sv(Pad(rt::PStr<255>(rt::lit("Rank")), 6)), rt::sv(Pad(rt::PStr<255>(rt::lit("Race")), 22)), rt::sv(LPad(rt::PStr<255>(rt::lit("Planets")), 8)), rt::sv(LPad(rt::PStr<255>(rt::lit("Ships")), 12))));
    }
    uptcgraph::OutTextXY(cx - 192, y, t);
    uptcgraph::Line(cx - 192, y + 10, cx + 192, y + 10);
    for (rt::Up f104(i, 1, n); f104.go; f104.next()) {
      r = ord_[i];
      y = y + 16;
      if (y > 440) {
        break;
      }
      if (r == uVPAData::v.player) {
        uptcgraph::SetColor(uptcgraph::White);
      } else {
        uptcgraph::SetColor(uptcgraph::LightGray);
      }
      rt::sassign(s, rt::sv(uVPAData::v.RaceName[r]));
      uStrF::Trim(s);
      if (uVPAData::v.Addon.NU && uNuGame::v.NuHasScore) {
        rt::sassign(t, rt::cat(rt::sv(Pad(rt::PStr<255>(rt::sv(uStrF::NStr0(i))), 6)), rt::sv(Pad(rt::copy(rt::sv(s), 1, 21), 22)), rt::sv(LPad(rt::PStr<255>(rt::sv(uStrF::NStr0(pl[r]))), 8)), rt::sv(LPad(rt::PStr<255>(rt::sv(uStrF::NStr0(ml[r]))), 12))));
      } else {
        rt::sassign(t, rt::cat(rt::sv(Pad(rt::PStr<255>(rt::sv(uStrF::NStr0(i))), 6)), rt::sv(Pad(rt::copy(rt::sv(s), 1, 21), 22)), rt::sv(LPad(rt::PStr<255>(rt::sv(uStrF::NStr0(pl[r]))), 8)), rt::sv(LPad(rt::PStr<255>(rt::sv(uStrF::NStr0(sh[r]))), 12))));
      }
      uptcgraph::OutTextXY(cx - 192, y, t);
    }
    uptcgraph::SetColor(uptcgraph::DarkGray);
    rt::sassign(t, rt::lit("Press any key"));
    uptcgraph::OutTextXY(cx - t.len * 4, 462, t);
    kk = uKeyboard::ReadKey();
    uScreen::Clear(0, 0, uScreen::SRX, 479);
    uScreen::DrawRightScreen();
    uVPA2::DrawMap(uAuxF::Yes);
    GameOverScreen_r = uAuxF::Yes;
    return GameOverScreen_r;
  }
};
Bool GameOverScreen() {
  GameOverScreen_F f_{};
  return f_.run();
}

static Bool SimStart0() {
  i16 n;
  i16 dirty;
  i16 k;
  rt::Arr<uSimul::TSimT,1,99> arr;
  Bool havecur;
  Bool SimStart_r;
  SimStart_r = uAuxF::No;
  uSimul::pv.SimReady = uAuxF::No;
  uSimul::pv.SimN = 0;
  uSimul::pv.SimDirty = 1;
  uSimul::pv.PVHave = uAuxF::No;
  rt::fill(&uSimul::pv.ST, 2376, (int)0);
  rt::fill(&uSimul::pv.PV, (int)sizeof(uSimul::TSimT), (int)0);
  if ((uVPAData::c.TEnd == nullptr || rt::nn(uVPAData::c.TEnd)->data == nullptr) || uVPAData::c.Batch) {
    return SimStart_r;
  }
  uVPAData::v.SimLeaveHook = &uSimul::SimLeaveNow;
  uVPAData::v.SimSaveHook = &uSimul::SimSaveNow;
  uVPAData::v.SimBDisHook = &uSimul::SimBDis;
  uVPAData::v.SimDrawHook = &uSimul::SimDrawMap;
  uSimul::pv.SimT0 = uVPAData::c.today;
  uSimul::pv.RealData = rt::nn(uVPAData::c.TEnd)->data;
  uSimul::pv.RealHash = uSimul::HashTD(uSimul::pv.RealData) ^ 23130;
  // compute at the first +
  uSimul::pv.SimReady = uAuxF::Yes;
  havecur = uSimul::FileThere(uSimul::SimFileName(uSimul::pv.SimT0));
  if (havecur) {
    uSimul::LoadDB(uSimul::pv.SimT0, rt::open(uSimul::pv.ST), uSimul::SimMax, uSimul::pv.SimN, uSimul::pv.SimDirty);
    uSimul::pv.SimDirty = 1;
  }
  if (havecur) {
    if (!uSimul::FileThere(uSimul::SimFileName(uSimul::pv.SimT0 - 1))) {
      return SimStart_r;
    }
  } else if (!uSimul::FileThere(uSimul::SimFileName(uSimul::pv.SimT0 - 1))) {
    // 4.1.66: only the hint in the start screen
    if (uVPAData::TSearch(uVPAData::c.today - 1) != nullptr) {
      uSimul::v.StartHint = 2;
    }
    return SimStart_r;
  }
  if (uVPAData::TSearch(uVPAData::c.today - 1) != nullptr) {
    uSimul::v.StartHint = 2;
  }
  rt::fill(&arr, 2376, (int)0);
  if (!uSimul::LoadDB(uSimul::pv.SimT0 - 1, rt::open(arr), uSimul::SimMax, n, dirty)) {
    return SimStart_r;
  }
  if (n < 1) {
    return SimStart_r;
  }
  if (uVPAData::TRec* tp = uVPAData::TSearch(uVPAData::c.today - 1); tp != nullptr && (rt::nn(tp)->data != nullptr || uVPAData::LoadTurnData(tp))) {
    RenumberBuilt(rt::nn(tp)->data, rt::nn(uVPAData::c.TEnd)->data, &arr[1], n);
  }
  uSimul::pv.PV = arr[1];
  uSimul::pv.PVHave = uAuxF::Yes;
  if (!havecur) {
    uSimul::v.StartHint = 1;
  }
  uSimul::pv.RealStart = uSimul::CopyTD(rt::nn(uVPAData::c.TEnd)->data);
  if (havecur) {
    for (rt::Up f105(k, 2, n); f105.go; f105.next()) {
      uSimul::FreeTD(arr[k].S);
      uSimul::FreeTD(arr[k].E);
      uSimul::FreeRisk(arr[k].R);
    }
    return SimStart_r;
  }
  // the new simulation takes the orders of the old one
  for (rt::Up f106(k, 2, n); f106.go; f106.next()) {
    uSimul::pv.ST[k - 1] = arr[k];
  }
  uSimul::pv.SimN = n - 1;
  uSimul::pv.SimDirty = 1;
  SimStart_r = uAuxF::Yes;
  // 4.1.66: the page waits for Alt-S
  uSimul::SaveDB(uSimul::pv.SimT0, uSimul::pv.SimN, 1, rt::open(uSimul::pv.ST));
  if (uSimul::pv.SimN == 0) {
    uSimul::SaveDB(uSimul::pv.SimT0, 0, 1, rt::open(uSimul::pv.ST));
  }
  return SimStart_r;
}

Bool SimStart() {
  const Bool r = SimStart0();
  if (uVPAData::c.TEnd != nullptr && rt::nn(uVPAData::c.TEnd)->data != nullptr && !uVPAData::c.Batch) {
    if (uAiHints::Load()) {                                // 1.0.36
      uSimul::v.StartHint = 3;
    }
    uAiHints::Place();                                     // also without a file: the hints of the turn before go
  }
  return r;
}

void init_() {
}

void fini_() {
}
void reset_() {
  rt::reinit(v);
  rt::reinit(pv);
  rt::reinit(pc);
}
}}
