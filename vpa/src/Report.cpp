// Part of GodPlanets. First version translated from vpa64/src/vpa/report.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include "Report.h"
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
namespace uReport {
constexpr int MaxKeyLen = 10;
using strg = rt::PStr<30>;
enum Section : u8 { _General, _Scores, _Planets, _Bases, _Ships, _Fleet, _Enemies, _Unknown };
enum KeyWord : u8 { Count, gTurn, gRace, cRace, cScore, cPlanets, cBases, cCapShips, cFrShips, cAllShips, cPBP, pID, pBase, pName, pFCode, pPop, pHappy, pTaxes, pMines, pMaxMines, pFact, pMaxFact, pDef, pMaxDef, pSupp, pFunds, pIncome, pN, pT, pD, pM, pCN, pCT, pCD, pCM, pMN, pDN, pMT, pDT, pMD, pDD, pMM, pDM, pTemp, pClimate, pNRace, pNRatio, pNPop, pNTaxes, pNHappy, bID, bName, bDefense, bDamage, bFighters, bEL, bHL, bWL, bTL, bOrder, bFixRec, bBldHull, bBldEL, bBldWeaps, bBldWName, bBldWL, bBldTubes, bBldTName, bBldTL, sID, sHull, sName, sLocation, sWayPoint, sDistance, sWarp, sTime, sFTM, sFuel, sMaxFuel, sMass, sCrew, sDamage, sFCode, sMission, sEnemy, sEL, sWeapons, sWName, sWL, sTubes, sTName, sTL, sBays, sFish, sT, sD, sM, sSupp, sClans, sMoney, fHull, fNumber, eID, eRace, eHull, eName, eLocation, eWarp, eMass, eLoad };
using cptr = uScores::Scor*;
#pragma pack(push,1)
struct PC {
  rt::Arr<Char,1,50> Sections = rt::tochars<rt::Arr<Char,1,50>>(rt::lit("GENERAL SCORES PLANETS BASES SHIPS FLEET ENEMIES  "));
  rt::Arr<rt::Arr<uReport::KeyWord,1,2>,0,7> SecKeys = {{{{uReport::gTurn, uReport::gRace}}, {{uReport::cRace, uReport::cPBP}}, {{uReport::pID, uReport::pNHappy}}, {{uReport::bID, uReport::bBldTL}}, 
        {{uReport::sID, uReport::sMoney}}, {{uReport::fHull, uReport::fNumber}}, {{uReport::eID, uReport::eLoad}}, {{uReport::gTurn, uReport::gTurn}}}};
  rt::Arr<rt::Arr<Char,1,50>,1,13> KeyWords = {{rt::tochars<rt::Arr<Char,1,50>>(rt::lit("COUNT TURN RACE RACE SCORE PLANETS BASES CAPSHIPS ")), 
        rt::tochars<rt::Arr<Char,1,50>>(rt::lit("FRSHIPS ALLSHIPS PBP ID BASE NAME FCODE POP HAPPY ")), 
        rt::tochars<rt::Arr<Char,1,50>>(rt::lit("TAXES MINES MAXMINES FACT MAXFACT DEF MAXDEF SUPP ")), 
        rt::tochars<rt::Arr<Char,1,50>>(rt::lit("FUNDS INCOME N T D M CN CT CD CM MN DN MT DT MD DD")), 
        rt::tochars<rt::Arr<Char,1,50>>(rt::lit(" MM DM TEMP CLIMATE NRACE NRATIO NPOP NTAXES NHAPP")), 
        rt::tochars<rt::Arr<Char,1,50>>(rt::lit("Y ID NAME DEFENSE DAMAGE FIGHTERS EL HL WL TL ORDE")), 
        rt::tochars<rt::Arr<Char,1,50>>(rt::lit("R FIXREC BLDHULL BLDEL BLDWEAPONS BLDWNAME BLDWL B")), 
        rt::tochars<rt::Arr<Char,1,50>>(rt::lit("LDTUBES BLDTNAME BLDTL ID HULL NAME LOCATION WAYPO")), 
        rt::tochars<rt::Arr<Char,1,50>>(rt::lit("INT DISTANCE WARP TIME FUELTOMOVE FUEL MAXFUEL MAS")), 
        rt::tochars<rt::Arr<Char,1,50>>(rt::lit("S CREW DAMAGE FCODE MISSION ENEMY EL WEAPONS WNAME")), 
        rt::tochars<rt::Arr<Char,1,50>>(rt::lit(" WL TUBES TNAME TL BAYS FISH T D M SUPP CLANS MONE")), 
        rt::tochars<rt::Arr<Char,1,50>>(rt::lit("Y HULL NUMBER ID RACE HULL NAME LOCATION WARP MASS")), 
        rt::tochars<rt::Arr<Char,1,50>>(rt::lit(" LOAD                                             "))}};
};
#pragma pack(pop)
static PC pc;

struct WriteReport_F {
  rt::PStr<79> frmname;
  rt::PStr<79> rptname;
  rt::Text frm;
  rt::Text rpt;
  rt::PStr<255> format;
  rt::PStr<255> values;
  uReport::Section sect;
  u16 pnn;
  u16 rnn;
  void* p;
  void* p0;
  uScores::Scor sc;
  uScores::Scor sc0;
  i32 nnn;
  rt::PStr<30> ss;
  Bool grmode;
  i16 CountHull(u16 hull) {
    i16 i;
    i16 n;
    uVPAData::SRec* h;
    i16 CountHull_r;
    n = 0;
    for (rt::Up f1(i, 1, uVPAData::NUM_SHIPS); f1.go; f1.next()) {
      h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
      if (h != nullptr && rt::nn(h)->when == uVPAData::v.turn && rt::nn(h)->owner == uVPAData::v.player && rt::nn(h)->hull == hull) {
        ++n;
      }
    }
    CountHull_r = n;
    return CountHull_r;
  }
  void InitData() {
    uVPAData::TRec* t;
    rt::fill(&sc, (int)sizeof(uScores::Scor), (int)0);
    t = uVPAData::TSearch(uVPAData::v.turn);
    if (t != nullptr) {
      sc.sc = rt::nn(t)->score;
      rt::fill(&sc.pbp, (int)sizeof(uVPAData::PBPList), (int)255);
      if (rt::nn(t)->IsPBP) {
        sc.pbp = rt::nn(t)->PBP;
      }
      uScores::ArrangeScores(sc);
    }
    t = uVPAData::TSearch(uVPAData::v.turn - 1);
    if (t != nullptr) {
      sc0.sc = rt::nn(t)->score;
      rt::fill(&sc0.pbp, (int)sizeof(uVPAData::PBPList), (int)255);
      if (rt::nn(t)->IsPBP) {
        sc0.pbp = rt::nn(t)->PBP;
      }
      uScores::ArrangeScores(sc0);
      uScores::ReArrangeScores(sc, sc0);
    } else {
      rt::move(&sc, &sc0, (int)sizeof(uScores::Scor));
    }
  }
  Bool NextObject() {
    Bool NextObject_r;
    NextObject_r = uAuxF::No;
    p = nullptr;
    p0 = nullptr;
    switch (sect) {
    case uReport::_General: {
      NextObject_r = uAuxF::Yes;
      break;
    }
    case uReport::_Scores: {
      ++pnn;
      p = &sc;
      p0 = &sc0;
      NextObject_r = pnn <= 11 && (sc.sl[pnn][2] > 0 || sc0.sl[pnn][2] > 0);
      break;
    }
    case uReport::_Planets: {
      do {
        ++pnn;
        p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[pnn];
        if (uVPAData::v.TPrev != nullptr && rt::nn(uVPAData::v.TPrev)->data != nullptr) {
          p0 = rt::nn(rt::nn(uVPAData::v.TPrev)->data)->planet[pnn];
        }
        if (p0 != nullptr && (rt::nn((uVPAData::PRec*)p0)->owner != uVPAData::v.player || rt::nn((uVPAData::PRec*)p0)->when != uVPAData::v.turn - 1)) {
          p0 = nullptr;
        }
      } while (!(pnn > uVPAData::NUM_PLANETS || (p != nullptr && rt::nn((uVPAData::PRec*)p)->owner == uVPAData::v.player && rt::nn((uVPAData::PRec*)p)->when == uVPAData::v.turn)));
      NextObject_r = pnn <= uVPAData::NUM_PLANETS;
      break;
    }
    case uReport::_Bases: {
      do {
        ++pnn;
        p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[pnn];
        if (uVPAData::v.TPrev != nullptr && rt::nn(uVPAData::v.TPrev)->data != nullptr) {
          p0 = rt::nn(rt::nn(uVPAData::v.TPrev)->data)->base[pnn];
        }
      } while (!(pnn > uVPAData::NUM_PLANETS || p != nullptr));
      NextObject_r = pnn <= uVPAData::NUM_PLANETS;
      break;
    }
    case uReport::_Ships: {
      do {
        ++pnn;
        p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[pnn];
        if (uVPAData::v.TPrev != nullptr && rt::nn(uVPAData::v.TPrev)->data != nullptr) {
          p0 = rt::nn(rt::nn(uVPAData::v.TPrev)->data)->ship[pnn];
        }
        if (p0 != nullptr && (rt::nn((uVPAData::SRec*)p0)->owner != uVPAData::v.player || rt::nn((uVPAData::SRec*)p0)->when != uVPAData::v.turn - 1)) {
          p0 = nullptr;
        }
      } while (!(pnn > uVPAData::NUM_SHIPS || (p != nullptr && rt::nn((uVPAData::SRec*)p)->owner == uVPAData::v.player && rt::nn((uVPAData::SRec*)p)->when == uVPAData::v.turn)));
      NextObject_r = pnn <= uVPAData::NUM_SHIPS;
      break;
    }
    case uReport::_Fleet: {
      do {
        ++pnn;
      } while (!(pnn > uVPAData::NUM_HULLS || CountHull(pnn) > 0));
      NextObject_r = pnn <= uVPAData::NUM_HULLS;
      break;
    }
    case uReport::_Enemies: {
      do {
        do {
          ++pnn;
          p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[pnn];
          if (uVPAData::v.TPrev != nullptr && rt::nn(uVPAData::v.TPrev)->data != nullptr) {
            p0 = rt::nn(rt::nn(uVPAData::v.TPrev)->data)->ship[pnn];
          }
          if (p0 != nullptr && (rt::nn((uVPAData::SRec*)p0)->owner != uVPAData::v.player || rt::nn((uVPAData::SRec*)p0)->when != uVPAData::v.turn - 1)) {
            p0 = nullptr;
          }
        } while (!(pnn > uVPAData::NUM_SHIPS || (p != nullptr && rt::nn((uVPAData::SRec*)p)->owner == rnn && rt::nn((uVPAData::SRec*)p)->when == uVPAData::v.turn)));
        if (pnn > uVPAData::NUM_SHIPS) {
          ++rnn;
          if (rnn == uVPAData::v.player) {
            ++rnn;
          }
          pnn = 0;
        }
      } while (!(rnn > 11 || (p != nullptr && rt::nn((uVPAData::SRec*)p)->owner == rnn && rt::nn((uVPAData::SRec*)p)->when == uVPAData::v.turn)));
      NextObject_r = rnn <= 11 && pnn <= uVPAData::NUM_SHIPS;
      break;
    }
    }
    if (p0 == nullptr) {
      p0 = p;
    }
    return NextObject_r;
  }
  void FormatNNN(u8 len, Bool plus) {
    if (nnn == 0) {
      rt::sassign(ss, rt::lit("0"));
    } else {
      rt::str(rt::fi(nnn), ss);
      if (plus && nnn > 0) {
        rt::sassign(ss, rt::cat(rt::lit("+"), rt::sv(ss)));
      }
    }
    if (rt::as<u8>(ss) > len) {
      if (nnn > 0) {
        ss[1] = '+';
      } else {
        ss[1] = '-';
      }
      rt::as<u8>(ss) = 1;
      while (rt::as<u8>(ss) < len) {
        rt::sassign(ss, rt::cat(rt::sv(ss), rt::chs(ss[1])));
      }
    } else {
      while (rt::as<u8>(ss) < len) {
        rt::sassign(ss, rt::cat(rt::lit(" "), rt::sv(ss)));
      }
    }
  }
  i32 GetValue(void* pntr, uReport::KeyWord k) {
    float d;
    i16 i;
    i16 e;
    i32 GetValue_r;
    GetValue_r = nnn;
    rt::as<u8>(ss) = 0;
    nnn = 0;
    switch (k) {
    case uReport::Count: {
      nnn = 1;
      break;
    }
    case uReport::gTurn: {
      rt::str(rt::fi(uVPAData::v.turn), ss);
      break;
    }
    case uReport::gRace: {
      rt::sassign(ss, rt::sv(uVPAData::v.RaceFull[uVPAData::v.player]));
      break;
    }
    case uReport::cRace: {
      rt::sassign(ss, rt::sv(uVPAData::v.RaceName[rt::nn(rt::as<uScores::Scor*>(pntr))->sl[pnn][1]]));
      break;
    }
    case uReport::cScore: {
      nnn = rt::nn(rt::as<uScores::Scor*>(pntr))->sl[pnn][2];
      break;
    }
    case uReport::cPlanets: {
      nnn = rt::nn(rt::as<uScores::Scor*>(pntr))->sc[pnn][1];
      break;
    }
    case uReport::cBases: {
      nnn = rt::nn(rt::as<uScores::Scor*>(pntr))->sc[pnn][4];
      break;
    }
    case uReport::cCapShips: {
      nnn = rt::nn(rt::as<uScores::Scor*>(pntr))->sc[pnn][2];
      break;
    }
    case uReport::cFrShips: {
      nnn = rt::nn(rt::as<uScores::Scor*>(pntr))->sc[pnn][3];
      break;
    }
    case uReport::cAllShips: {
      nnn = rt::nn(rt::as<uScores::Scor*>(pntr))->sc[pnn][2] + rt::nn(rt::as<uScores::Scor*>(pntr))->sc[pnn][3];
      break;
    }
    case uReport::cPBP: {
      nnn = uAuxF::Max(rt::nn(rt::as<uScores::Scor*>(pntr))->pbp[pnn], 0);
      break;
    }
    case uReport::pID: {
      nnn = pnn;
      break;
    }
    case uReport::pBase: {
      if ((rt::nn(rt::as<uVPAData::PRec*>(pntr))->when == uVPAData::v.turn && (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->eplan[pnn].activity & 128) != 0) || (rt::nn(rt::as<uVPAData::PRec*>(pntr))->when == uVPAData::v.turn - 1 && (rt::nn(rt::nn(uVPAData::v.TPrev)->data)->eplan[pnn].activity & 128) != 0)) {
        rt::sassign(ss, rt::lit("*"));
      } else if (uVPAData::PlanetCanBuildBase(rt::as<uVPAData::PRec*>(pntr))) {
        rt::sassign(ss, rt::lit("."));
      }
      break;
    }
    case uReport::pName: {
      rt::sassign(ss, rt::sv((*rt::nn(uVPAData::v.PlanName))[pnn]));
      break;
    }
    case uReport::pFCode: {
      rt::sassign(ss, rt::sv(rt::nn(rt::as<uVPAData::PRec*>(pntr))->fcode));
      break;
    }
    case uReport::pPop: {
      nnn = (i64)rt::nn(rt::as<uVPAData::PRec*>(pntr))->colonists * 100;
      break;
    }
    case uReport::pHappy: {
      nnn = rt::nn(rt::as<uVPAData::PRec*>(pntr))->Cstat;
      break;
    }
    case uReport::pTaxes: {
      nnn = rt::nn(rt::as<uVPAData::PRec*>(pntr))->Ctax;
      break;
    }
    case uReport::pMines: {
      nnn = rt::nn(rt::as<uVPAData::PRec*>(pntr))->mines;
      break;
    }
    case uReport::pMaxMines: {
      nnn = uAuxF::IIF((i64)rt::nn(rt::as<uVPAData::PRec*>(pntr))->Nc + rt::nn(rt::as<uVPAData::PRec*>(pntr))->Tc + rt::nn(rt::as<uVPAData::PRec*>(pntr))->Dc + rt::nn(rt::as<uVPAData::PRec*>(pntr))->Mc == 0, 0, uVPAData::MaxPlanetStruct(rt::as<uVPAData::PRec*>(pntr), 200));
      break;
    }
    case uReport::pFact: {
      nnn = rt::nn(rt::as<uVPAData::PRec*>(pntr))->factories;
      break;
    }
    case uReport::pMaxFact: {
      nnn = uVPAData::MaxPlanetStruct(rt::as<uVPAData::PRec*>(pntr), 100);
      break;
    }
    case uReport::pDef: {
      nnn = rt::nn(rt::as<uVPAData::PRec*>(pntr))->defense;
      break;
    }
    case uReport::pMaxDef: {
      nnn = uVPAData::MaxPlanetStruct(rt::as<uVPAData::PRec*>(pntr), 50);
      break;
    }
    case uReport::pSupp: {
      nnn = rt::nn(rt::as<uVPAData::PRec*>(pntr))->supplies;
      break;
    }
    case uReport::pFunds: {
      nnn = rt::nn(rt::as<uVPAData::PRec*>(pntr))->funds;
      break;
    }
    case uReport::pIncome: {
      nnn = uVPAData::PlanetIncome(rt::as<uVPAData::PRec*>(pntr), pnn, true);
      break;
    }
    // Quapla speed break - incl. Movement
    case uReport::pN: {
      nnn = rt::nn(rt::as<uVPAData::PRec*>(pntr))->N;
      break;
    }
    case uReport::pT: {
      nnn = rt::nn(rt::as<uVPAData::PRec*>(pntr))->T;
      break;
    }
    case uReport::pD: {
      nnn = rt::nn(rt::as<uVPAData::PRec*>(pntr))->D;
      break;
    }
    case uReport::pM: {
      nnn = rt::nn(rt::as<uVPAData::PRec*>(pntr))->M;
      break;
    }
    case uReport::pCN: {
      nnn = rt::nn(rt::as<uVPAData::PRec*>(pntr))->Nc;
      break;
    }
    case uReport::pCT: {
      nnn = rt::nn(rt::as<uVPAData::PRec*>(pntr))->Tc;
      break;
    }
    case uReport::pCD: {
      nnn = rt::nn(rt::as<uVPAData::PRec*>(pntr))->Dc;
      break;
    }
    case uReport::pCM: {
      nnn = rt::nn(rt::as<uVPAData::PRec*>(pntr))->Mc;
      break;
    }
    case uReport::pDN: {
      nnn = uAuxF::IIF(rt::nn(rt::as<uVPAData::PRec*>(pntr))->Nc == 0, 0, rt::nn(rt::as<uVPAData::PRec*>(pntr))->Nm);
      break;
    }
    case uReport::pDT: {
      nnn = uAuxF::IIF(rt::nn(rt::as<uVPAData::PRec*>(pntr))->Tc == 0, 0, rt::nn(rt::as<uVPAData::PRec*>(pntr))->Tm);
      break;
    }
    case uReport::pDD: {
      nnn = uAuxF::IIF(rt::nn(rt::as<uVPAData::PRec*>(pntr))->Dc == 0, 0, rt::nn(rt::as<uVPAData::PRec*>(pntr))->Dm);
      break;
    }
    case uReport::pDM: {
      nnn = uAuxF::IIF(rt::nn(rt::as<uVPAData::PRec*>(pntr))->Mc == 0, 0, rt::nn(rt::as<uVPAData::PRec*>(pntr))->Mm);
      break;
    }
    case uReport::pMN: {
      nnn = uVPAData::MiningRate(rt::as<uVPAData::PRec*>(pntr), rt::nn(rt::as<uVPAData::PRec*>(pntr))->Nc, rt::nn(rt::as<uVPAData::PRec*>(pntr))->Nm, nullptr);
      break;
    }
    case uReport::pMT: {
      nnn = uVPAData::MiningRate(rt::as<uVPAData::PRec*>(pntr), rt::nn(rt::as<uVPAData::PRec*>(pntr))->Tc, rt::nn(rt::as<uVPAData::PRec*>(pntr))->Tm, nullptr);
      break;
    }
    case uReport::pMD: {
      nnn = uVPAData::MiningRate(rt::as<uVPAData::PRec*>(pntr), rt::nn(rt::as<uVPAData::PRec*>(pntr))->Dc, rt::nn(rt::as<uVPAData::PRec*>(pntr))->Dm, nullptr);
      break;
    }
    case uReport::pMM: {
      nnn = uVPAData::MiningRate(rt::as<uVPAData::PRec*>(pntr), rt::nn(rt::as<uVPAData::PRec*>(pntr))->Mc, rt::nn(rt::as<uVPAData::PRec*>(pntr))->Mm, nullptr);
      break;
    }
    case uReport::pTemp: {
      nnn = 100 - rt::nn(rt::as<uVPAData::PRec*>(pntr))->climate;
      break;
    }
    case uReport::pClimate: {
      rt::sassign(ss, rt::sv(uVPAData::c.ClimStr[uVPAData::ClimateType(rt::nn(rt::as<uVPAData::PRec*>(pntr))->climate)]));
      break;
    }
    case uReport::pNRace: {
      rt::sassign(ss, rt::sv(uVPAData::c.NatRace[rt::nn(rt::as<uVPAData::PRec*>(pntr))->Nrace]));
      break;
    }
    case uReport::pNRatio: {
      nnn = uVPAData::NatPct(pnn, rt::nn(rt::as<uVPAData::PRec*>(pntr))->Ngovt);
      break;
    }
    case uReport::pNPop: {
      nnn = (i64)rt::nn(rt::as<uVPAData::PRec*>(pntr))->natives * 100;
      break;
    }
    case uReport::pNTaxes: {
      nnn = rt::nn(rt::as<uVPAData::PRec*>(pntr))->Ntax;
      break;
    }
    case uReport::pNHappy: {
      nnn = rt::nn(rt::as<uVPAData::PRec*>(pntr))->Nstat;
      break;
    }
    case uReport::bID: {
      nnn = pnn;
      break;
    }
    case uReport::bName: {
      rt::sassign(ss, rt::sv((*rt::nn(uVPAData::v.PlanName))[pnn]));
      break;
    }
    case uReport::bDefense: {
      nnn = rt::nn(rt::as<uVPAData::BRec*>(pntr))->defense;
      break;
    }
    case uReport::bDamage: {
      nnn = rt::nn(rt::as<uVPAData::BRec*>(pntr))->damage;
      break;
    }
    case uReport::bFighters: {
      nnn = rt::nn(rt::as<uVPAData::BRec*>(pntr))->fighters;
      break;
    }
    case uReport::bEL: {
      nnn = rt::nn(rt::as<uVPAData::BRec*>(pntr))->El;
      break;
    }
    case uReport::bHL: {
      nnn = rt::nn(rt::as<uVPAData::BRec*>(pntr))->Hl;
      break;
    }
    case uReport::bWL: {
      nnn = rt::nn(rt::as<uVPAData::BRec*>(pntr))->Wl;
      break;
    }
    case uReport::bTL: {
      nnn = rt::nn(rt::as<uVPAData::BRec*>(pntr))->Tl;
      break;
    }
    case uReport::bOrder: {
      rt::sassign(ss, rt::sv(uVPAData::BaseOrdName(rt::nn(rt::as<uVPAData::BRec*>(pntr))->order)));
      break;
    }
    // 4.0a8
    case uReport::bFixRec: {
      if (rt::nn(rt::as<uVPAData::BRec*>(pntr))->fOp != 0) {
        rt::str(rt::fi(rt::nn(rt::as<uVPAData::BRec*>(pntr))->fShip), ss);
        if (rt::nn(rt::as<uVPAData::BRec*>(pntr))->fOp == 1) {
          rt::sassign(ss, rt::cat(rt::lit("Fix #"), rt::sv(ss)));
        }
        if (rt::nn(rt::as<uVPAData::BRec*>(pntr))->fOp == 2) {
          rt::sassign(ss, rt::cat(rt::lit("Recycle #"), rt::sv(ss)));
        }
      }
      break;
    }
    case uReport::bBldHull: {
      if (rt::nn(rt::as<uVPAData::BRec*>(pntr))->cHl != 0) {
        rt::sassign(ss, rt::sv(uVPAData::v.Hulls[uVPAData::v.RaceHull[uAuxF::IIF(uVPAData::c.TrueHullByRace, uVPAData::c.Race[rt::nn(rt::as<uVPAData::BRec*>(pntr))->owner], rt::nn(rt::as<uVPAData::BRec*>(pntr))->owner)][rt::nn(rt::as<uVPAData::BRec*>(pntr))->cHl]].name));
      }
      break;
    }
    case uReport::bBldEL: {
      nnn = rt::nn(rt::as<uVPAData::BRec*>(pntr))->cEl;
      break;
    }
    case uReport::bBldWeaps: {
      nnn = rt::nn(rt::as<uVPAData::BRec*>(pntr))->cWn;
      break;
    }
    case uReport::bBldWName: {
      if (rt::nn(rt::as<uVPAData::BRec*>(pntr))->cWl != 0) {
        rt::sassign(ss, rt::sv(uVPAData::v.Beams[rt::nn(rt::as<uVPAData::BRec*>(pntr))->cWl].name));
      }
      break;
    }
    case uReport::bBldWL: {
      nnn = rt::nn(rt::as<uVPAData::BRec*>(pntr))->cWl;
      break;
    }
    case uReport::bBldTubes: {
      nnn = rt::nn(rt::as<uVPAData::BRec*>(pntr))->cTn;
      break;
    }
    case uReport::bBldTName: {
      if (rt::nn(rt::as<uVPAData::BRec*>(pntr))->cTl != 0) {
        rt::sassign(ss, rt::sv(uVPAData::v.Torps[rt::nn(rt::as<uVPAData::BRec*>(pntr))->cTl].name));
      }
      break;
    }
    case uReport::bBldTL: {
      nnn = rt::nn(rt::as<uVPAData::BRec*>(pntr))->cTl;
      break;
    }
    case uReport::sID: {
      nnn = pnn;
      break;
    }
    case uReport::sHull: {
      if (rt::nn(rt::as<uVPAData::SRec*>(pntr))->hull != -1) {
        rt::sassign(ss, rt::sv(uVPAData::v.Hulls[rt::nn(rt::as<uVPAData::SRec*>(pntr))->hull].name));
      }
      break;
    }
    case uReport::sName: {
      rt::sassign(ss, rt::sv(rt::nn(rt::as<uVPAData::SRec*>(pntr))->name));
      break;
    }
    case uReport::sLocation: {
      rt::sassign(ss, rt::sv(uVPAData::Location(rt::nn(rt::as<uVPAData::SRec*>(pntr))->x, rt::nn(rt::as<uVPAData::SRec*>(pntr))->y)));
      break;
    }
    case uReport::sWayPoint: {
      if (rt::nn(rt::as<uVPAData::SRec*>(pntr))->warp != 0 && (rt::nn(rt::as<uVPAData::SRec*>(pntr))->wx | rt::nn(rt::as<uVPAData::SRec*>(pntr))->wy) != 0) {
        rt::sassign(ss, rt::sv(uVPAData::Location(rt::nn(rt::as<uVPAData::SRec*>(pntr))->x + rt::nn(rt::as<uVPAData::SRec*>(pntr))->wx, rt::nn(rt::as<uVPAData::SRec*>(pntr))->y + rt::nn(rt::as<uVPAData::SRec*>(pntr))->wy)));
      }
      break;
    }
    case uReport::sDistance: {
      if (rt::nn(rt::as<uVPAData::SRec*>(pntr))->warp != 0 && (rt::nn(rt::as<uVPAData::SRec*>(pntr))->wx | rt::nn(rt::as<uVPAData::SRec*>(pntr))->wy) != 0) {
        d = (float)rt::sqrt_((double)uVPAData::Distance2(0, 0, rt::nn(rt::as<uVPAData::SRec*>(pntr))->wx, rt::nn(rt::as<uVPAData::SRec*>(pntr))->wy));
        rt::str(rt::frs(d, 3, 1), ss);
      }
      break;
    }
    case uReport::sWarp: {
      if ((rt::nn(rt::as<uVPAData::SRec*>(pntr))->wx | rt::nn(rt::as<uVPAData::SRec*>(pntr))->wy) != 0) {
        nnn = rt::nn(rt::as<uVPAData::SRec*>(pntr))->warp;
      }
      break;
    }
    case uReport::sTime: {
      uVPAData::CalcMovement(rt::as<uVPAData::SRec*>(pntr), uVPAData::StdTowPtr((*rt::nn(rt::as<uVPAData::SRec*>(pntr)))), i, e);
      nnn = e;
      break;
    }
    case uReport::sFTM: {
      uVPAData::CalcMovement(rt::as<uVPAData::SRec*>(pntr), uVPAData::StdTowPtr((*rt::nn(rt::as<uVPAData::SRec*>(pntr)))), i, e);
      nnn = i;
      break;
    }
    case uReport::sFuel: {
      nnn = rt::nn(rt::as<uVPAData::SRec*>(pntr))->fuel;
      break;
    }
    case uReport::sMaxFuel: {
      if (rt::nn(rt::as<uVPAData::SRec*>(pntr))->hull != -1) {
        nnn = uVPAData::v.Hulls[rt::nn(rt::as<uVPAData::SRec*>(pntr))->hull].fuel;
      }
      break;
    }
    case uReport::sMass: {
      nnn = rt::nn(rt::as<uVPAData::SRec*>(pntr))->mass;
      break;
    }
    case uReport::sCrew: {
      nnn = rt::nn(rt::as<uVPAData::SRec*>(pntr))->crew;
      break;
    }
    case uReport::sDamage: {
      nnn = rt::nn(rt::as<uVPAData::SRec*>(pntr))->damage;
      break;
    }
    case uReport::sFCode: {
      rt::sassign(ss, rt::sv(rt::nn(rt::as<uVPAData::SRec*>(pntr))->fcode));
      break;
    }
    case uReport::sMission: {
      if (rt::nn(rt::as<uVPAData::SRec*>(pntr))->mission < 0 || rt::nn(rt::as<uVPAData::SRec*>(pntr))->mission > 15) {
        rt::sassign(ss, rt::cat(rt::lit("Misn."), rt::sv(uStrF::NStr(rt::nn(rt::as<uVPAData::SRec*>(pntr))->mission))));
        if (rt::nn(rt::as<uVPAData::SRec*>(pntr))->intr_ship != 0) {
          rt::sassign(ss, rt::cat(rt::sv(ss), rt::lit(" I:"), rt::sv(uStrF::NStr(rt::nn(rt::as<uVPAData::SRec*>(pntr))->intr_ship))));
        }
        if (rt::nn(rt::as<uVPAData::SRec*>(pntr))->tow_ship != 0) {
          rt::sassign(ss, rt::cat(rt::sv(ss), rt::lit(" T:"), rt::sv(uStrF::NStr(rt::nn(rt::as<uVPAData::SRec*>(pntr))->tow_ship))));
        }
      } else {
        if (rt::in(rt::nn(rt::as<uVPAData::SRec*>(pntr))->mission, {{7,7}, {8,8}})) {
          rt::str(rt::fi(uAuxF::IIF(rt::nn(rt::as<uVPAData::SRec*>(pntr))->mission == 7, rt::nn(rt::as<uVPAData::SRec*>(pntr))->tow_ship, rt::nn(rt::as<uVPAData::SRec*>(pntr))->intr_ship)), ss);
        } else {
          ss.len = 0;
        }
        if (rt::nn(rt::as<uVPAData::SRec*>(pntr))->mission != 9) {
          rt::sassign(ss, rt::cat(rt::sv(uVPAData::c.Missions[rt::nn(rt::as<uVPAData::SRec*>(pntr))->mission]), rt::lit(" "), rt::sv(ss)));
        } else {
          rt::sassign(ss, rt::sv(uVPAData::c.SpecMisn[uVPAData::c.Race[uVPAData::RealShipOwner(pnn)]]));
        }
      }
      break;
    }
    case uReport::sEnemy: {
      rt::sassign(ss, rt::sv(uVPAData::v.RaceName[rt::nn(rt::as<uVPAData::SRec*>(pntr))->enemy]));
      break;
    }
    case uReport::sEL: {
      nnn = rt::nn(rt::as<uVPAData::SRec*>(pntr))->El;
      break;
    }
    case uReport::sWeapons: {
      nnn = rt::nn(rt::as<uVPAData::SRec*>(pntr))->weapons;
      break;
    }
    case uReport::sWName: {
      if (rt::nn(rt::as<uVPAData::SRec*>(pntr))->Wl != 0) {
        rt::sassign(ss, rt::sv(uVPAData::v.Beams[rt::nn(rt::as<uVPAData::SRec*>(pntr))->Wl].name));
      }
      break;
    }
    case uReport::sWL: {
      nnn = rt::nn(rt::as<uVPAData::SRec*>(pntr))->Wl;
      break;
    }
    case uReport::sTubes: {
      nnn = rt::nn(rt::as<uVPAData::SRec*>(pntr))->launchers;
      break;
    }
    case uReport::sTName: {
      if (rt::nn(rt::as<uVPAData::SRec*>(pntr))->Tl != 0) {
        rt::sassign(ss, rt::sv(uVPAData::v.Torps[rt::nn(rt::as<uVPAData::SRec*>(pntr))->Tl].name));
      }
      break;
    }
    case uReport::sTL: {
      nnn = rt::nn(rt::as<uVPAData::SRec*>(pntr))->Tl;
      break;
    }
    case uReport::sBays: {
      nnn = rt::nn(rt::as<uVPAData::SRec*>(pntr))->bays;
      break;
    }
    case uReport::sFish: {
      nnn = rt::nn(rt::as<uVPAData::SRec*>(pntr))->TFnum;
      break;
    }
    case uReport::sT: {
      nnn = rt::nn(rt::as<uVPAData::SRec*>(pntr))->T;
      break;
    }
    case uReport::sD: {
      nnn = rt::nn(rt::as<uVPAData::SRec*>(pntr))->D;
      break;
    }
    case uReport::sM: {
      nnn = rt::nn(rt::as<uVPAData::SRec*>(pntr))->M;
      break;
    }
    case uReport::sSupp: {
      nnn = rt::nn(rt::as<uVPAData::SRec*>(pntr))->Sup;
      break;
    }
    case uReport::sClans: {
      nnn = rt::nn(rt::as<uVPAData::SRec*>(pntr))->colonists;
      break;
    }
    case uReport::sMoney: {
      nnn = rt::nn(rt::as<uVPAData::SRec*>(pntr))->credits;
      break;
    }
    case uReport::fHull: {
      rt::sassign(ss, rt::sv(uVPAData::v.Hulls[pnn].name));
      break;
    }
    case uReport::fNumber: {
      nnn = CountHull(pnn);
      break;
    }
    case uReport::eID: {
      nnn = pnn;
      break;
    }
    case uReport::eRace: {
      rt::sassign(ss, rt::sv(uVPAData::v.RaceName[rt::nn(rt::as<uVPAData::SRec*>(pntr))->owner]));
      break;
    }
    case uReport::eHull: {
      if (rt::nn(rt::as<uVPAData::SRec*>(pntr))->hull != -1) {
        rt::sassign(ss, rt::sv(uVPAData::v.Hulls[rt::nn(rt::as<uVPAData::SRec*>(pntr))->hull].name));
      }
      break;
    }
    case uReport::eName: {
      rt::sassign(ss, rt::sv(rt::nn(rt::as<uVPAData::SRec*>(pntr))->name));
      break;
    }
    case uReport::eLocation: {
      rt::sassign(ss, rt::sv(uVPAData::Location(rt::nn(rt::as<uVPAData::SRec*>(pntr))->x, rt::nn(rt::as<uVPAData::SRec*>(pntr))->y)));
      break;
    }
    case uReport::eWarp: {
      if (rt::nn(rt::as<uVPAData::SRec*>(pntr))->warp != -1) {
        nnn = rt::nn(rt::as<uVPAData::SRec*>(pntr))->warp;
      }
      break;
    }
    case uReport::eMass: {
      if (rt::nn(rt::as<uVPAData::SRec*>(pntr))->mass != 0) {
        nnn = rt::nn(rt::as<uVPAData::SRec*>(pntr))->mass;
      }
      break;
    }
    case uReport::eLoad: {
      if (rt::nn(rt::as<uVPAData::SRec*>(pntr))->hull != -1 && rt::nn(rt::as<uVPAData::SRec*>(pntr))->mass != 0) {
        rt::sassign(ss, rt::sv(uVPAData::FuelCargoMass(rt::as<uVPAData::SRec*>(pntr))));
      }
      break;
    }
    }
    return GetValue_r;
  }
  void FormatPrint() {
    u8 fi;
    u8 vi;
    u8 fs;
    u8 fl;
    u8 vs;
    u8 vl;
    rt::PStr<255> s;
    rt::PStr<10> key;
    rt::PStr<10> ks;
    uReport::KeyWord k;
    uReport::KeyWord k2;
    Bool sum;
    Bool dif;
    i32 nnn1;
    i16 pnn1;
    i16 rnn1;
    rt::sassign(s, rt::sv(format));
    // output string
    fi = 1;
    // format string index
    vi = 1;
    // value list index
    do {
      if (uStrF::RLen(format) == 0 || uStrF::RLen(values) == 0) {
        break;
      }
      while (fi <= rt::as<u8>(format) && format[fi] != '#') {
        ++fi;
      }
      fs = fi;
      // field start
      while (fi <= rt::as<u8>(format) && format[fi] == '#') {
        ++fi;
      }
      fl = fi - fs;
      // field length
      while (vi <= rt::as<u8>(values) && rt::in(values[vi], {{' ',' '}, {0x09,0x09}})) {
        ++vi;
      }
      sum = uAuxF::No;
      dif = uAuxF::No;
      if (values[vi] == '*') {
        sum = uAuxF::Yes;
        ++vi;
      }
      if (values[vi] == '+') {
        dif = uAuxF::Yes;
        ++vi;
      }
      vs = vi;
      // value start
      while (vi <= rt::as<u8>(values) && values[vi] != ',') {
        ++vi;
      }
      vl = vi - vs;
      // field start
      ++vi;
      if (fl != 0 && vl != 0) {
        rt::sassign(key, rt::sv(rt::copy(rt::sv(values), vs, vl)));
        while (rt::as<u8>(key) > 0 && rt::in(key[rt::as<u8>(key)], {{' ',' '}, {0x09,0x09}})) {
          --rt::as<u8>(key);
        }
        if (uStrF::ItemPos(rt::as<rt::PStr<255>>(key), (void*)&uReport::pc.KeyWords) == 0) {
          k = uReport::Count;
          k2 = uReport::Count;
        } else {
          k2 = uReport::pc.SecKeys[sect][2];
          k = uReport::pc.SecKeys[sect][1];
          while (k <= k2) {
            uStrF::ItemStr((void*)&uReport::pc.KeyWords, (u16)k, rt::as<rt::PStr<255>>(ks));
            if (rt::cmp(rt::sv(key), rt::sv(ks)) == 0) {
              break;
            }
            rt::inc(k, 1);
          }
        }
        rt::as<u8>(ss) = 0;
        if (k > k2) {
          while (rt::as<u8>(ss) < fl) {
            rt::sassign(ss, rt::cat(rt::sv(ss), rt::lit("\?")));
          }
        } else {
          if (sum) {
            pnn1 = pnn;
            rnn1 = rnn;
            pnn = 0;
            rnn = 0;
            nnn1 = 0;
            while (NextObject()) {
              GetValue(p, k);
              if (dif) {
                nnn = (i64)GetValue(p0, k) - nnn;
              }
              nnn1 += nnn;
            }
            nnn = nnn1;
            pnn = pnn1;
          } else {
            GetValue(p, k);
            if (dif) {
              nnn = (i64)GetValue(p0, k) - nnn;
            }
          }
        }
        if (nnn != 0 || (rt::in(k, {{uReport::pHappy,uReport::pHappy}, {uReport::pNHappy,uReport::pNHappy}, {uReport::pTemp,uReport::pTemp}}) && !dif)) {
          FormatNNN(fl, dif);
        } else {
          while (rt::as<u8>(ss) < fl) {
            rt::sassign(ss, rt::cat(rt::sv(ss), rt::lit(" ")));
          }
        }
        rt::move(&ss[1], &s[fs], fl);
        uStrF::LTrim(rt::as<rt::PStr<255>>(ss));
        if (rt::as<u8>(ss) == 0 && s[fs + fl] == '%') {
          s[fs + fl] = ' ';
        }
        if (rt::as<u8>(ss) == 0 && s[fs + fl] == 'x') {
          s[fs + fl] = ' ';
        }
        if (rt::as<u8>(ss) == 0 && s[fs + fl + 1] == 'x') {
          s[fs + fl + 1] = ' ';
        }
        if (rt::as<u8>(ss) == 0 && s[fs - 1] == '/' && s[fs - 2] == ' ') {
          s[fs - 1] = ' ';
        }
        if (s[fs - 1] == '(' && s[fs + fl] == ')') {
          if (rt::as<u8>(ss) == 0) {
            s[fs - 1] = ' ';
            s[fs + fl] = ' ';
          } else if (rt::as<u8>(ss) < fl) {
            s[fs - 1 + fl - rt::as<u8>(ss)] = '(';
            s[fs - 1] = ' ';
          }
        }
      }
    } while (!(fi > rt::as<u8>(format)));
    rt::writeln(rpt, {rt::fs(rt::sv(s))});
  }
  void MakeReport() {
    uReport::Section e;
    rt::PStr<255> s;
    i16 l;
    i32 lnum;
    InitData();
    sect = uReport::_General;
    l = 104;
    lnum = 0;
    while (!rt::eof(frm)) {
      rt::rd(frm, s); rt::readln(frm);
      ++lnum;
      if (s[1] != '~') {
        rt::writeln(rpt, {rt::fs(rt::sv(s))});
      } else {
        rt::sassign(s, rt::sv(rt::copy(rt::sv(s), 2, 7)));
        uStrF::Upper(s);
        if (rt::cmp(rt::sv(s), rt::lit("FORMAT")) == 0) {
          rt::rd(frm, s); rt::readln(frm);
          rt::sassign(format, rt::sv(s));
        } else if (rt::cmp(rt::sv(s), rt::lit("PRINT")) == 0) {
          rt::rd(frm, s); rt::readln(frm);
          uStrF::Upper(s);
          rt::sassign(values, rt::cat(rt::sv(s), rt::lit(",")));
          NextObject();
          FormatPrint();
        } else if (rt::cmp(rt::sv(s), rt::lit("CYCLE")) == 0) {
          rt::rd(frm, s); rt::readln(frm);
          uStrF::Upper(s);
          rt::sassign(values, rt::cat(rt::sv(s), rt::lit(",")));
          while (NextObject()) {
            FormatPrint();
          }
        } else {
          e = (uReport::Section)uStrF::ItemPos(s, (void*)&uReport::pc.Sections);
          if (e < uReport::_Unknown) {
            if (grmode) {
              uptcgraph::OutTextXY(uScreen::MX0 + 8, l, rt::cat(rt::sv(s), rt::lit("...")));
              l += 8;
            } else {
              rt::writeln(rt::Output, {rt::fs(rt::cat(rt::sv(s), rt::lit("...")))});
            }
            sect = e;
            pnn = 0;
            rnn = 0;
          } else {
            rt::writeln(rpt, {rt::fs(rt::lit("~")), rt::fs(rt::sv(s)), rt::fs(rt::lit(" -- ERROR: Invalid keyword"))});
            if (!grmode) {
              rt::writeln(rt::Output, {rt::fs(rt::lit("ERROR: Invalid keyword ~")), rt::fs(rt::sv(s)), rt::fs(rt::lit(" in line ")), rt::fi(lnum), rt::fs(rt::lit(" of ")), rt::fs(rt::sv(rptname))});
              uVPAData::c.GPause = uAuxF::Yes;
            }
            sect = uReport::_General;
          }
        }
      }
    }
    if (grmode) {
      uptcgraph::OutTextXY(uScreen::MX0, l + 16, rt::PStr<255>(rt::lit("Finished.")));
    } else {
      rt::writeln(rt::Output, {rt::fs(rt::lit("Finished.\015\012"))});
    }
  }
  void CreateReport() {
    uDos::SearchRec sr;
    i16 i;
    if (grmode) {
      uScreen::NewMenu();
      uVPAData::UnLockReservedMemory(uScreen::MenuSize(uScreen::MX0 + 8, 96, uScreen::SRX - 8, 10, uAuxF::Yes));
      i = 0;
      uDos::FindFirst(rt::PStr<255>(rt::lit("*.frm")), uDos::Archive, sr);
      while (uDos::v.DosError == 0) {
        ++i;
        uScreen::AddMenuItem(rt::PStr<50>(rt::sv(sr.Name)), uptcgraph::LightGray, uAuxF::No);
        uDos::FindNext(sr);
      }
      uptcgraph::SetColor(uptcgraph::White);
      if (i == 0) {
        uptcgraph::OutTextXY(uScreen::MX0, 80, rt::PStr<255>(rt::lit("No FRM files found")));
        uptcgraph::OutTextXY(uScreen::MX0, 96, rt::PStr<255>(rt::lit("Can't write report")));
        uScreen::NewMenu();
        uVPAData::LockReservedMemory();
        return;
      }
      uptcgraph::OutTextXY(uScreen::MX0, 80, rt::PStr<255>(rt::lit("Choose report form")));
      uScreen::ChooseMenu(uScreen::MX0 + 8, 96, uScreen::MX0 + 16, uScreen::SRX - 8, 10, uptcgraph::LightGray, uptcgraph::Yellow, 1, uAuxF::No, uAuxF::Yes, -1);
      uScreen::NewMenu();
      uVPAData::LockReservedMemory();
      uScreen::Clear(uScreen::MX0, 80, uScreen::SRX, 87);
      if (uScreen::v.MenuKey == 27) {
        return;
      }
      rt::sassign(frmname, rt::sv(uScreen::v.MenuString));
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(uScreen::MX0, 80, rt::PStr<255>(rt::lit("Report file name:")));
      rt::sassign(rptname, rt::sv(uScreen::GetStr(uScreen::MX0, 88, 18)));
      uScreen::Clear(uScreen::MX0, 80, uScreen::SRX, 95);
      if (rptname[0] == 0x00) {
        return;
      }
    } else {
      rt::writeln(rt::Output, {rt::fs(rt::lit("\015\012VPA Report Generator started"))});
    }
    rt::assign(frm, rt::sv(frmname));
    rt::filemode = 64;
    // PORT: allow shared open
    rt::reset(frm);
    if (rt::ioresult() != 0) {
      if (grmode) {
        uptcgraph::SetColor(uptcgraph::LightRed);
        uptcgraph::OutTextXY(uScreen::MX0, 80, rt::PStr<255>(rt::lit("Can't read file")));
        uptcgraph::OutTextXY(uScreen::MX0, 92, rt::PStr<255>(rt::sv(uScreen::v.MenuString)));
        return;
      } else {
        rt::writeln(rt::Output, {rt::fs(rt::lit("ERROR: Can't read form file ")), rt::fs(rt::sv(frmname)), rt::fs(rt::lit("\015\012"))});
        uVPAData::c.GPause = uAuxF::Yes;
        return;
      }
    }
    rt::assign(rpt, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(rptname)));
    rt::rewrite(rpt);
    if (rt::ioresult() != 0) {
      if (grmode) {
        uptcgraph::SetColor(uptcgraph::LightRed);
        uptcgraph::OutTextXY(uScreen::MX0, 80, rt::PStr<255>(rt::lit("Can't write file")));
        uptcgraph::OutTextXY(uScreen::MX0, 92, rt::PStr<255>(rt::sv(rptname)));
      } else {
        rt::writeln(rt::Output, {rt::fs(rt::lit("ERROR: Can't write report file ")), rt::fs(rt::sv(rptname)), rt::fs(rt::lit("\015\012"))});
        uVPAData::c.GPause = uAuxF::Yes;
      }
      rt::close(frm);
      return;
    }
    if (grmode) {
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(uScreen::MX0, 80, rt::PStr<255>(rt::lit("Creating report")));
      uptcgraph::OutTextXY(uScreen::MX0, 88, rt::cat(rt::lit("file "), rt::sv(rptname), rt::lit(":")));
    } else {
      rt::writeln(rt::Output, {rt::fs(rt::lit("Creating report ")), rt::fs(rt::sv(rptname)), rt::fs(rt::lit(" using form ")), rt::fs(rt::sv(frmname)), rt::fs(rt::lit("..."))});
    }
    MakeReport();
    rt::close(frm);
    rt::close(rpt);
  }
  void run() {
    uVPAData::v.TPrev = uVPAData::TSearch(uVPAData::v.turn - 1);
    if (uVPAData::v.TPrev != nullptr) {
      uVPAData::LoadTurnData(uVPAData::v.TPrev);
      if (rt::nn(uVPAData::v.TPrev)->data == nullptr) {
        uVPAData::v.TPrev = nullptr;
      }
    }
    grmode = frmname[0] == 0x00;
    if (grmode) {
      uScreen::WriteFreeMem();
      uScreen::MouseOff();
      uMouse::c.MouseDisabled = true;
      uScreen::Clear(uScreen::MX0, 72, uScreen::SRX, 479);
    }
    CreateReport();
    if (grmode) {
      uScreen::NewMenu();
      uMouse::c.MouseDisabled = false;
      uScreen::MouseOn();
      uScreen::c.ch = 1;
    }
  }
};
void WriteReport(rt::PStr<79> frmname, rt::PStr<79> rptname) {
  WriteReport_F f_{frmname, rptname};
  f_.run();
}

void init_() {
}

void fini_() {
}
void reset_() {
  rt::reinit(pc);
}
}}
