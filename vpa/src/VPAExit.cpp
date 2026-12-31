// Part of GodPlanets. First version translated from vpa64/src/vpa/vpaexit.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include "VPAExit.h"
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
#include "VPACC.h"
#include "VPAData.h"
#include "VPAInit.h"
namespace GodPlanet {
namespace uVPAExit {
constexpr int KnownTagN = 26;
void SaveData();
void SaveGameData();
void Greets();
void WriteGreeting();
void SaveScr();
void SaveActList();
#pragma pack(push,1)
struct PC {
  Bool CreatedNewBase = uAuxF::No;
  rt::Arr<i32,-3,26> KnownTag = {{uVPAData::T_TAG, uVPAData::V_TAG, uVPAData::IM_TAG, uVPAData::MO_TAG, uVPAData::P_TAG, uVPAData::B_TAG, uVPAData::S_TAG, uVPAData::M_TAG, 
        uVPAData::I_TAG, uVPAData::U_TAG, uVPAData::W_TAG, uVPAData::E_TAG, uVPAData::N_TAG, uVPAData::XY_TAG, uVPAData::A_TAG, uVPAData::OM_TAG, 
        uVPAData::PP_TAG, uVPAData::VE_TAG, uVPAData::PH_TAG, uVPAData::PW_TAG, uVPAData::SC_TAG, uVPAData::RE_TAG, uVPAData::SEXP_TAG, uVPAData::PEXP_TAG, 
        uVPAData::BQ_TAG, uVPAData::NS_TAG, uVPAData::FL_TAG, uVPAData::RP_TAG, uVPAData::HX_TAG, uVPAData::MP_TAG}};
};
#pragma pack(pop)
static PC pc;

// 4.1.74: HULX
// 4.1.66: NUSC, FILE; 4.1.71: REPR
void SaveData() {
  uVPAData::TBlock tb;
  uVPAData::DBlock b;
  i32 fp0;
  i32 fp1;
  i32 fp2;
  i32 l;
  i16 i;
  i16 pn;
  i16 bn;
  i16 sn;
  i16 mn;
  i16 isn;
  i16 un;
  i16 wn;
  rt::File f;
  rt::File g;
  uMessages::Msg m;
  rt::PStr<255> fnm;
  uVPAData::OldBRec ob;
  i16 hn;
  i16 hm;
  i16 hk;
  if (uVPAData::c.ResMem == nullptr) {
    rt::runerror(251);
  }
  if (rt::nn(uVPAData::c.TEnd)->fpos == 0) {
    rt::writeln(rt::Output, {rt::fs(rt::lit("Creating VPA database..."))});
    uVPAData::OpenW(f, uVPAData::v.dbname, uAuxF::Yes);
    rt::blockwrite(f, &uVPAData::c.DBHeader, 14);
    rt::blockwrite(f, &uVPAData::c.DBVersion, 1);
    // 4.1.71: VPA-Linux e43c6d5
    uVPAData::CloseData(f);
    rt::nn(uVPAData::c.TEnd)->fpos = uVPAData::DBHeadLen;
    uVPAExit::pc.CreatedNewBase = uAuxF::Yes;
  } else {
    rt::writeln(rt::Output, {rt::fs(rt::lit("Updating VPA database..."))});
  }
  uVPAData::OpenRW(f, uVPAData::v.dbname, uAuxF::Yes);
  rt::seek(f, 14);
  // 4.1.0: a version 7 file becomes version 8 with the first save
  rt::blockwrite(f, &uVPAData::c.DBVersion, 1);
  rt::seek(f, rt::nn(uVPAData::c.TEnd)->fpos);
  tb.tag = uVPAData::T_TAG;
  tb.number = uVPAData::c.today;
  tb.stamp = uVPAData::c.Stamp;
  tb.score = rt::nn(uVPAData::c.TEnd)->score;
  rt::blockwrite(f, &tb, (int)sizeof(uVPAData::TBlock));
  if (rt::ioresult() != 0) {
    rt::runerror(252);
  }
  fp0 = rt::filepos(f);
  fp1 = rt::filepos(f);
  if (!uVPAData::c.NewTurn && (rt::nn(uVPAData::c.TEnd)->unk || (rt::nn(rt::nn(uVPAData::c.TEnd)->data)->ipos | rt::nn(rt::nn(uVPAData::c.TEnd)->data)->vpos) != 0)) {
    do {
      rt::blockread(f, &b, (int)sizeof(uVPAData::DBlock));
      if (rt::ioresult() != 0) {
        rt::runerror(253);
      }
      if (b.tag == uVPAData::T_TAG) {
        break;
      }
      i = 1;
      while (i <= uVPAExit::KnownTagN && b.tag != uVPAExit::pc.KnownTag[i]) {
        ++i;
      }
      if (i <= uVPAExit::KnownTagN) {
        rt::seek(f, rt::filepos(f) + b.size);
      } else {
        fp2 = rt::filepos(f);
        rt::seek(f, fp1);
        rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
        if (rt::ioresult() != 0) {
          rt::runerror(252);
        }
        fp1 = rt::filepos(f);
        rt::seek(f, fp2);
        while (b.size > 0) {
          l = uAuxF::MinL(b.size, uVPAData::ReservedMemory);
          b.size -= l;
          rt::blockread(f, uVPAData::c.ResMem, l);
          if (rt::ioresult() != 0) {
            rt::runerror(253);
          }
          fp2 = rt::filepos(f);
          rt::seek(f, fp1);
          rt::blockwrite(f, uVPAData::c.ResMem, l);
          if (rt::ioresult() != 0) {
            rt::runerror(252);
          }
          fp1 = rt::filepos(f);
          rt::seek(f, fp2);
        }
      }
    } while (!rt::eof(f));
    // or T_TAG
    rt::seek(f, fp1);
  }
  if (rt::nn(uVPAData::c.TEnd)->IsPBP) {
    b.tag = uVPAData::PP_TAG;
    b.size = (int)sizeof(uVPAData::PBPList);
    b.number = 0;
    rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
    rt::blockwrite(f, &rt::nn(uVPAData::c.TEnd)->PBP, (int)sizeof(uVPAData::PBPList));
    if (rt::ioresult() != 0) {
      rt::runerror(252);
    }
  }
  {
    auto& w1 = (*rt::nn(rt::nn(uVPAData::c.TEnd)->data));
    pn = 0;
    bn = 0;
    sn = 0;
    mn = 0;
    isn = 0;
    un = 0;
    wn = 0;
    for (rt::Up f1(i, 0, uVPAData::NUM_SHIPS); f1.go; f1.next()) {
      if (i >= 1 && i <= uVPAData::NUM_PLANETS) {
        if (w1.planet[i] != nullptr) {
          ++pn;
        }
        if (w1.base[i] != nullptr) {
          ++bn;
        }
        if (w1.mines[i] != nullptr) {
          ++mn;
        }
      }
      if (i >= 1 && i <= uVPAData::NUM_SHIPS) {
        if (w1.ship[i] != nullptr) {
          ++sn;
        }
      }
      if (i >= 1 && i <= 50 && w1.ion[i] != nullptr) {
        ++isn;
      }
      if (i >= 1 && i <= 100 && w1.ufo[i] != nullptr) {
        ++un;
      }
      if (i >= 0 && i <= 199 && w1.worm[i] != nullptr) {
        ++wn;
      }
    }
    if (pn > 0) {
      b.tag = uVPAData::P_TAG;
      b.size = (i32)pn * 89;
      b.number = pn;
      rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
      for (rt::Up f2(i, 1, uVPAData::NUM_PLANETS); f2.go; f2.next()) {
        if (w1.planet[i] != nullptr) {
          rt::blockwrite(f, &i, 2);
          rt::blockwrite(f, (w1.planet[i]), (int)sizeof(uVPAData::PRec));
        }
      }
      if (rt::ioresult() != 0) {
        rt::runerror(252);
      }
    }
    if (bn > 0) {
      b.tag = uVPAData::B_TAG;
      b.size = (i32)bn * 160;
      // 4.1.74: the layout of 4.1.73 (20 hull places), readable by older versions
      b.number = bn;
      rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
      for (rt::Up f3(i, 1, uVPAData::NUM_PLANETS); f3.go; f3.next()) {
        if (w1.base[i] != nullptr) {
          rt::blockwrite(f, &i, 2);
          uVPAData::BaseToOld((*rt::nn(w1.base[i])), ob);
          rt::blockwrite(f, &ob, uVPAData::OldBRecSize);
        }
      }
      if (rt::ioresult() != 0) {
        rt::runerror(252);
      }
      hn = 0;
      hm = 20;
      // 4.1.74: hull places 21..MAX_RH in a block of their own
      for (rt::Up f4(i, 1, uVPAData::NUM_PLANETS); f4.go; f4.next()) {
        if (w1.base[i] != nullptr && uVPAData::BaseHas48((*rt::nn(w1.base[i])))) {
          ++hn;
          for (rt::Down f5(hk, uVPAData::MAX_RH, 21); f5.go; f5.next()) {
            // 4.1.75: only the places 21..hm, hm = highest place in use
            if (rt::nn(w1.base[i])->HH[hk] != 0) {
              if (hk > hm) {
                hm = hk;
              }
              break;
            }
          }
        }
      }
      if (hn > 0) {
        b.tag = uVPAData::HX_TAG;
        b.size = (i64)(i32)hn * (2 + (hm - 20) * 2);
        // 4.1.75: was MAX_RH-20 (28) places; 4.1.74 reads 21..48 of any size
        b.number = hn;
        rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
        for (rt::Up f6(i, 1, uVPAData::NUM_PLANETS); f6.go; f6.next()) {
          if (w1.base[i] != nullptr && uVPAData::BaseHas48((*rt::nn(w1.base[i])))) {
            rt::blockwrite(f, &i, 2);
            rt::blockwrite(f, &rt::nn(w1.base[i])->HH[21], (hm - 20) * 2);
          }
        }
        if (rt::ioresult() != 0) {
          rt::runerror(252);
        }
      }
    }
    if (sn > 0) {
      b.tag = uVPAData::S_TAG;
      b.size = (i32)sn * 123;
      b.number = sn;
      rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
      for (rt::Up f7(i, 1, uVPAData::NUM_SHIPS); f7.go; f7.next()) {
        if (w1.ship[i] != nullptr) {
          rt::blockwrite(f, &i, 2);
          rt::blockwrite(f, (w1.ship[i]), 121);
        }
      }
      if (rt::ioresult() != 0) {
        rt::runerror(252);
      }
    }
    if (mn > 0) {
      b.tag = uVPAData::M_TAG;
      b.size = (i32)mn * 16;
      b.number = mn;
      rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
      for (rt::Up f8(i, 1, uVPAData::NUM_MINES); f8.go; f8.next()) {
        // 4.0: must match the count taken above
        if (w1.mines[i] != nullptr) {
          rt::blockwrite(f, &i, 2);
          rt::blockwrite(f, (w1.mines[i]), (int)sizeof(uVPAData::MRec));
        }
      }
      if (rt::ioresult() != 0) {
        rt::runerror(252);
      }
    }
    if (isn > 0) {
      b.tag = uVPAData::I_TAG;
      b.size = (i32)isn * 22;
      b.number = isn;
      rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
      for (rt::Up f9(i, 1, 50); f9.go; f9.next()) {
        if (w1.ion[i] != nullptr) {
          rt::blockwrite(f, &i, 2);
          rt::blockwrite(f, (w1.ion[i]), (int)sizeof(uVPAData::IRec));
        }
      }
      if (rt::ioresult() != 0) {
        rt::runerror(252);
      }
    }
    if (un > 0) {
      b.tag = uVPAData::U_TAG;
      b.size = (i32)un * 90;
      b.number = un;
      rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
      for (rt::Up f10(i, 1, 100); f10.go; f10.next()) {
        if (w1.ufo[i] != nullptr) {
          rt::blockwrite(f, &i, 2);
          rt::blockwrite(f, (w1.ufo[i]), (int)sizeof(uVPAData::URec));
        }
      }
      if (rt::ioresult() != 0) {
        rt::runerror(252);
      }
    }
    if (wn > 0) {
      b.tag = uVPAData::W_TAG;
      b.size = (i32)wn * 12;
      b.number = wn;
      rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
      for (rt::Up f11(i, 0, 199); f11.go; f11.next()) {
        if (w1.worm[i] != nullptr) {
          rt::blockwrite(f, &i, 2);
          rt::blockwrite(f, (w1.worm[i]), (int)sizeof(uVPAData::WRec));
        }
      }
      if (rt::ioresult() != 0) {
        rt::runerror(252);
      }
    }
    b.tag = uVPAData::E_TAG;
    b.size = 8188;
    b.number = uVPAData::NUM_PLANETS;
    rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
    rt::blockwrite(f, &w1.eplan, 8188);
    if (rt::ioresult() != 0) {
      rt::runerror(252);
    }
    b.tag = uVPAData::N_TAG;
    b.size = 2047;
    b.number = uVPAData::NUM_PLANETS;
    rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
    rt::blockwrite(f, &w1.newplan, 2047);
    if (rt::ioresult() != 0) {
      rt::runerror(252);
    }
    b.tag = uVPAData::XY_TAG;
    b.size = 8188;
    b.number = uVPAData::NUM_PLANETS;
    rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
    rt::blockwrite(f, &w1.xyplan, 8188);
    if (rt::ioresult() != 0) {
      rt::runerror(252);
    }
    if (w1.shipexp != nullptr) {
      b.tag = uVPAData::SEXP_TAG;
      b.size = (int)sizeof(uVPAData::ShipExpData);
      b.number = uVPAData::NUM_SHIPS;
      rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
      rt::blockwrite(f, w1.shipexp, (int)sizeof(uVPAData::ShipExpData));
      if (rt::ioresult() != 0) {
        rt::runerror(252);
      }
    }
    if (w1.planetexp != nullptr) {
      b.tag = uVPAData::PEXP_TAG;
      b.size = (int)sizeof(uVPAData::PlanetExpData);
      b.number = uVPAData::NUM_PLANETS;
      rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
      rt::blockwrite(f, w1.planetexp, (int)sizeof(uVPAData::PlanetExpData));
      if (rt::ioresult() != 0) {
        rt::runerror(252);
      }
    }
    if (w1.buildQ != nullptr) {
      b.tag = uVPAData::BQ_TAG;
      b.size = (int)sizeof(uVPAData::BuildQData);
      b.number = 2048;
      rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
      rt::blockwrite(f, w1.buildQ, (int)sizeof(uVPAData::BuildQData));
      if (rt::ioresult() != 0) {
        rt::runerror(252);
      }
    }
    if (w1.repnum > 0 && w1.repair != nullptr) {
      // 4.1.71: repair reports, as in VPA-Linux 56d6239
      b.tag = uVPAData::RP_TAG;
      b.size = (i32)w1.repnum * (int)sizeof(uVPAData::RepairRec);
      b.number = w1.repnum;
      rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
      rt::blockwrite(f, w1.repair, b.size);
      if (rt::ioresult() != 0) {
        rt::runerror(252);
      }
    }
    if (w1.passnum > 0 && w1.passage != nullptr) {         // 1.0.31
      b.tag = uVPAData::MP_TAG;
      b.size = (i32)w1.passnum * (int)sizeof(uVPAData::PassageRec);
      b.number = w1.passnum;
      rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
      rt::blockwrite(f, w1.passage, b.size);
      if (rt::ioresult() != 0) {
        rt::runerror(252);
      }
    }
    while (w1.nmark > 0 && (*rt::nn(w1.mark))[w1.nmark].mtype == uVPAData::mrkNone) {
      --w1.nmark;
    }
    if (w1.nmark > 0) {
      b.tag = uVPAData::A_TAG;
      b.number = w1.nmark;
      b.size = (i32)b.number * (int)sizeof(uVPAData::MapMark) + w1.mtsize;
      rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
      for (rt::Up f12(i, 1, w1.nmark); f12.go; f12.next()) {
        rt::blockwrite(f, &(*rt::nn(w1.mark))[i], (int)sizeof(uVPAData::MapMark));
      }
      if (w1.mtsize > 0) {
        rt::blockwrite(f, w1.mtext, w1.mtsize);
      }
      if (rt::ioresult() != 0) {
        rt::runerror(252);
      }
    }
  }
  if (uMsgRead::c.keepmsg != nullptr && (*rt::nn(uMsgRead::c.keepmsg))[1] > 0) {
    b.tag = uVPAData::IM_TAG;
    b.size = (i32)(*rt::nn(uMsgRead::c.keepmsg))[1] * 6;
    b.number = (*rt::nn(uMsgRead::c.keepmsg))[1];
    rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
    l = rt::filepos(f);
    rt::seek(f, (i64)l + b.size);
    l -= 2;
    uVPAData::OpenRW(g, rt::PStr<24>(rt::cat(rt::lit("MDATA"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::Yes);
    for (rt::Up f13(i, 1, (*rt::nn(uMsgRead::c.keepmsg))[1]); f13.go; f13.next()) {
      b.size += uMessages::WriteMessage(f, i, m, l, rt::filepos(f) - l, uAuxF::Yes, uMessages::ReadMessage(g, (*rt::nn(uMsgRead::c.keepmsg))[1 + i], m, 0, uAuxF::Yes));
      if (rt::ioresult() != 0) {
        rt::runerror(252);
      }
    }
    uVPAData::CloseData(g);
    fp2 = rt::filepos(f);
    rt::seek(f, (i64)l - 8);
    rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
    rt::seek(f, fp2);
    if (rt::ioresult() != 0) {
      rt::runerror(252);
    }
    if (uVPAData::OpenRW(g, rt::PStr<24>(rt::cat(rt::lit("VPA64MSG"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::No)) {
      b.tag = uVPAData::MO_TAG;
      b.size = (i32)(*rt::nn(uMsgRead::c.keepmsg))[1] * 4;
      b.number = (*rt::nn(uMsgRead::c.keepmsg))[1];
      rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
      for (rt::Up f14(i, 1, (*rt::nn(uMsgRead::c.keepmsg))[1]); f14.go; f14.next()) {
        rt::seek(g, ((*rt::nn(uMsgRead::c.keepmsg))[1 + i] - 1) * 4);
        rt::blockread(g, &l, 4);
        rt::blockwrite(f, &l, 4);
        if (rt::ioresult() != 0) {
          rt::runerror(252);
        }
      }
      uVPAData::CloseData(g);
      if (rt::ioresult() != 0) {
        rt::runerror(252);
      }
    }
  }
  mn = uMessages::c.nmsg[uMessages::m_Out] - uAuxF::IIF(uMessages::c.PHOSTmn == 0, 0, 1);
  if (mn > 0) {
    b.tag = uVPAData::OM_TAG;
    b.number = mn;
    b.size = (i32)mn * 10;
    rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
    l = rt::filepos(f);
    rt::seek(f, (i64)l + b.size);
    l -= 2;
    uVPAData::OpenRW(g, rt::PStr<24>(rt::cat(rt::lit("MESS"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::Yes);
    for (rt::Up f15(i, 1, mn + uAuxF::IIF(uMessages::c.PHOSTmn == 0, 0, 1)); f15.go; f15.next()) {
      if (i != uMessages::c.PHOSTmn) {
        b.size += uMessages::WriteMessage(f, i - uAuxF::IIF(uMessages::c.PHOSTmn == 0, 0, uAuxF::IIF(i > uMessages::c.PHOSTmn, 1, 0)), m, l, rt::filepos(f) - l, uAuxF::No, uMessages::ReadMessage(g, i, m, 0, uAuxF::No));
        if (rt::ioresult() != 0) {
          rt::runerror(252);
        }
      }
    }
    uVPAData::CloseData(g);
    fp2 = rt::filepos(f);
    rt::seek(f, (i64)l - 8);
    rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
    rt::seek(f, fp2);
    if (rt::ioresult() != 0) {
      rt::runerror(252);
    }
  }
  if (uMessages::c.nmsg[uMessages::m_VCR] > 0 && (uVPAData::c.NewTurn || rt::nn(rt::nn(uVPAData::c.TEnd)->data)->vpos == 0)) {
    b.tag = uVPAData::V_TAG;
    b.size = (i32)uMessages::c.nmsg[uMessages::m_VCR] * (int)sizeof(uVPAData::VCRData);
    b.number = uMessages::c.nmsg[uMessages::m_VCR];
    rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
    uVPAData::OpenRW(g, rt::PStr<24>(rt::cat(rt::lit("VCR"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::Yes);
    rt::blockread(g, &i, 2);
    for (rt::Up f16(i, 1, uMessages::c.nmsg[uMessages::m_VCR]); f16.go; f16.next()) {
      rt::blockread(g, &m, (int)sizeof(uVPAData::VCRData));
      rt::blockwrite(f, &m, (int)sizeof(uVPAData::VCRData));
    }
    if (rt::ioresult() != 0) {
      rt::runerror(252);
    }
    uVPAData::CloseData(g);
  }
  if (rt::cmp(rt::sv(uVPAData::v.Password), rt::sv(uVPAData::c.NoPassword)) != 0) {
    b.tag = uVPAData::PW_TAG;
    b.size = 20;
    b.number = 0;
    rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
    for (rt::Up f17(i, 1, 10); f17.go; f17.next()) {
      pn = uAuxF::IIF(i > (u8)uVPAData::v.Password[0], 0, (u8)uVPAData::v.Password[i]);
      rt::as<rt::Arr<rt::Arr<u8,1,10>,1,2>>(m)[1][i] = rt::random32(256);
      rt::as<rt::Arr<rt::Arr<u8,1,10>,1,2>>(m)[2][11 - i] = rt::as<rt::Arr<rt::Arr<u8,1,10>,1,2>>(m)[1][i] + 32 - (u8)pn;
    }
    rt::blockwrite(f, &rt::as<rt::Arr<rt::Arr<u8,1,10>,1,2>>(m), 20);
    if (rt::ioresult() != 0) {
      rt::runerror(252);
    }
  }
  if (uNuGame::v.NuHasScore) {
    // 4.1.66: the NU table of this turn, for the history
    b.tag = uVPAData::NS_TAG;
    b.size = 744;
    b.number = 1;
    rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
    rt::blockwrite(f, &uNuGame::v.NuScore, 720);
    rt::blockwrite(f, &uNuGame::v.NuBonus, 24);
    if (rt::ioresult() != 0) {
      rt::runerror(252);
    }
  }
  for (rt::Up f18(i, 1, uVPAData::DBFileN); f18.go; f18.next()) {
    // 4.1.66: the working files of this turn
    if (uVPAData::DBFileThere(rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uVPAData::DBFileName(i))))) {
      rt::assign(g, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uVPAData::DBFileName(i))));
      rt::reset(g, 1);
      if (rt::ioresult() == 0) {
        l = rt::filesize(g);
        b.tag = uVPAData::FL_TAG;
        b.size = (i64)(1 + rt::length(uVPAData::DBFileName(i))) + l;
        b.number = i;
        rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
        rt::iochk();
        rt::sassign(fnm, rt::sv(uVPAData::DBFileName(i)));
        rt::blockwrite(f, &fnm, 1 + fnm.len);
        rt::iochk();
        while (l > 0) {
          fp2 = uAuxF::MinL(l, uVPAData::ReservedMemory);
          rt::blockread(g, uVPAData::c.ResMem, fp2);
          rt::iochk();
          rt::blockwrite(f, uVPAData::c.ResMem, fp2);
          rt::iochk();
          l -= fp2;
        }
        rt::close(g);
        rt::iochk();
        if (rt::ioresult() != 0) {
          rt::runerror(252);
        }
      }
    }
  }
  b.tag = uVPAData::VE_TAG;
  b.size = 0;
  b.number = uVPAData::VerNum;
  rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
  rt::iochk();
  if (rt::ioresult() != 0) {
    rt::runerror(252);
  }
  if (uVPAData::c.PHOST) {
    b.tag = uVPAData::PH_TAG;
    b.size = (u8)uVPAData::v.PHOSTver[0];
    b.number = 0;
    rt::blockwrite(f, &b, (int)sizeof(uVPAData::DBlock));
    rt::iochk();
    rt::blockwrite(f, &uVPAData::v.PHOSTver[1], b.size);
    rt::iochk();
    if (rt::ioresult() != 0) {
      rt::runerror(252);
    }
  }
  fp1 = rt::filepos(f);
  tb.size = (i64)fp1 - fp0;
  rt::seek(f, (i64)fp0 - (int)sizeof(uVPAData::ScoreList) - (int)sizeof(uVPAData::TimeStamp) - 6);
  rt::iochk();
  rt::blockwrite(f, &tb.size, 4);
  rt::iochk();
  rt::seek(f, fp1);
  rt::iochk();
  rt::truncate(f);
  rt::iochk();
  rt::close(f);
  rt::iochk();
}

struct SaveGameData_F {
  Bool really;
  uVPAData::xtype xt;
  rt::File f;
  rt::File ctrl1;
  rt::File ctrl2;
  i16 i;
  i16 n;
  i16 k;
  i16 j;
  i32 fp;
  i32 isum;
  void* p;
  static constexpr int sChanged = 771;
  void OpenCtrl(rt::File& ctrl, rt::PStr<20> cn) {
    if (!uVPAData::OpenRW(ctrl, rt::PStr<24>(rt::sv(cn)), uAuxF::No)) {
      uVPAData::OpenW(ctrl, rt::PStr<24>(rt::sv(cn)), uAuxF::Yes);
    }
  }
  void WriteNewPassword() {
    i16 i;
    rt::File f;
    rt::sassign(uVPAData::v.Password, rt::sv(uVPAData::c.NewPassword));
    rt::writeln(rt::Output, {rt::fs(rt::lit("Saving new password..."))});
    rt::iochk();
    uVPAData::OpenRW(f, rt::PStr<24>(rt::cat(rt::lit("GEN"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::Yes);
    rt::seek(f, 141);
    rt::iochk();
    i = 13;
    rt::blockwrite(f, &i, 2);
    rt::iochk();
    for (rt::Up f19(i, 1, 10); f19.go; f19.next()) {
      if (i > (u8)uVPAData::c.NewPassword[0]) {
        uVPAData::c.NewPassword[i] = 0x00;
      }
      rt::as<u8>(uVPAData::c.NewPassword[i]) += 50;
    }
    rt::blockwrite(f, &uVPAData::c.NewPassword[1], 10);
    rt::iochk();
    uVPAData::CloseData(f);
  }
  i32 ReadAndSum(rt::File& f, i32 size) {
    i32 sum;
    i16 n;
    i16 i;
    i32 ReadAndSum_r;
    sum = 0;
    do {
      n = uAuxF::MinL(size, uVPAData::ReservedMemory);
      rt::blockread(f, (rt::as<uAuxF::ByteArr*>(uVPAData::c.ResMem)), n);
      rt::iochk();
      size -= n;
      for (rt::Up f20(i, 1, n); f20.go; f20.next()) {
        sum += (*rt::nn(rt::as<uAuxF::ByteArr*>(uVPAData::c.ResMem)))[i];
      }
    } while (!(size == 0));
    ReadAndSum_r = sum;
    return ReadAndSum_r;
  }
  void run() {
    if (uVPAData::c.NewPassword[0] != 0x00) {
      WriteNewPassword();
    }
    uPHostM::SavePHostCommands();
    really = uAuxF::No;
    really = uTPCompat::AnyNonZero((void*)&uVPAData::v.Changed, 770);
    // PORT: as the DOS code, the last byte is not looked at
    if (!really) {
      return;
    }
    rt::writeln(rt::Output, {rt::fs(rt::lit("Updating game data... "))});
    rt::iochk();
    OpenCtrl(ctrl1, rt::PStr<20>(rt::lit("CONTROL.DAT")));
    OpenCtrl(ctrl2, rt::PStr<20>(rt::cat(rt::lit("CONTRL"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))));
    for (rt::Up f21(xt, uVPAData::Sh, uVPAData::Ba); f21.go; f21.next()) {
      uVPAData::OpenRW(f, rt::PStr<24>(rt::cat(rt::sv(uVPAData::c.xFName[xt]), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::Yes);
      rt::blockread(f, &n, 2);
      rt::iochk();
      for (rt::Up f22(i, 1, n); f22.go; f22.next()) {
        fp = rt::filepos(f);
        isum = ReadAndSum(f, uVPAData::c.xISize[xt]);
        k = (*rt::nn(rt::as<uAuxF::IntArr*>(uVPAData::c.ResMem)))[uVPAData::c.xINum[xt]];
        if (k < 1 || k > (xt == uVPAData::Sh ? uVPAData::NUM_SHIPS : uVPAData::NUM_PLANETS)) {
          continue;                                        // 1.0.51: it was not read either
        }
        if (uVPAData::IfChanged(xt, k)) {
          {
            auto& w2 = (*rt::nn(rt::nn(uVPAData::c.TEnd)->data));
            rt::seek(f, (i64)fp + 4);
            rt::iochk();
            switch (xt) {
            case uVPAData::Sh: {
              p = &rt::nn(w2.ship[k])->fcode;
              break;
            }
            case uVPAData::Pl: {
              p = &rt::nn(w2.planet[k])->fcode;
              break;
            }
            case uVPAData::Ba: {
              p = &rt::nn(w2.base[k])->defense;
              break;
            }
            }
            if (xt == uVPAData::Ba) {
              // 4.1.0: BRec is no longer the file layout
              uVPAData::BaseToDat((*rt::nn(w2.base[k])), uVPAData::v.BaseDatBuf);
              rt::blockwrite(f, &uVPAData::v.BaseDatBuf[3], 152);
              rt::iochk();
            } else {
              rt::blockwrite(f, p, uVPAData::c.xISize[xt] - 4);
              rt::iochk();
            }
            rt::seek(f, fp);
            rt::iochk();
            isum = ReadAndSum(f, uVPAData::c.xISize[xt]);
          }
        }
        fp = uVPAData::ControlPosition(xt, k);
        rt::seek(ctrl1, fp);
        rt::iochk();
        rt::blockwrite(ctrl1, &isum, 4);
        rt::iochk();
        rt::seek(ctrl2, fp);
        rt::iochk();
        rt::blockwrite(ctrl2, &isum, 4);
        rt::iochk();
      }
      rt::seek(f, 0);
      rt::iochk();
      isum = ReadAndSum(f, rt::filesize(f));
      uVPAData::CloseData(f);
      uVPAData::OpenRW(f, rt::PStr<24>(rt::cat(rt::sv(uVPAData::c.xFName[xt]), rt::sv(uVPAData::v.plstr), rt::lit(".DIS"))), uAuxF::Yes);
      isum += ReadAndSum(f, rt::filesize(f));
      uVPAData::CloseData(f);
      uVPAData::OpenRW(f, rt::PStr<24>(rt::cat(rt::lit("GEN"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::Yes);
      rt::seek(f, 129 + (u8)xt * 4);
      rt::iochk();
      rt::blockwrite(f, &isum, 4);
      rt::iochk();
      uVPAData::CloseData(f);
      isum += uVPAData::c.xFizz[xt];
      uVPAData::OpenRW(f, rt::PStr<24>(rt::sv(uVPAData::c.FIZZ_BIN)), uAuxF::Yes);
      rt::seek(f, (i16)(uVPAData::v.player - 1) * 12 + (u8)xt * 4);
      rt::iochk();
      rt::blockwrite(f, &isum, 4);
      rt::iochk();
      uVPAData::CloseData(f);
    }
    uVPAData::CloseData(ctrl1);
    uVPAData::CloseData(ctrl2);
    uVPAData::Base11Save();
  }
};
void SaveGameData() {
  SaveGameData_F f_{};
  f_.run();
}

void Greets() {
}

// PORT
struct WriteGreeting_F {
  void* p;
  u16 l;
  u16 n;
  u16 i;
  rt::PStr<255> s;
  rt::PStr<50> rs;
  rt::File f;
  void GetGreetStr(u16 k) {
    u8 i;
    uStrF::ItemStr((void*)p, k, s);
    for (rt::Up f23(i, 1, rt::as<u8>(s)); f23.go; f23.next()) {
      s[i] = (Char)((u8)s[i] ^ 64);
    }
  }
  void run() {
    if (!uVPAExit::pc.CreatedNewBase && rt::random32(100) > 20) {
      return;
    }
    return;
    // PORT: the greetings table (greets.asm) is not ported yet
    rt::sassign(rs, rt::sv(uVPAData::c.PlanetsRegInfo[1]));
    if (rt::pos(rt::lit("WINPLAN"), rt::sv(uVPAData::c.PlanetsRegInfo[2])) != 0 && uVPAData::OpenData(f, rt::PStr<24>(rt::lit("REG.KEY")), uAuxF::No)) {
      rt::blockread(f, &rs[1], 50);
      rt::iochk();
      rt::as<u8>(rs) = 50;
      for (rt::Up f24(i, 1, 50); f24.go; f24.next()) {
        rt::as<u8>(rs[i]) -= 13;
      }
    }
    uStrF::Trim(rt::as<rt::PStr<255>>(rs));
    uStrF::Upper(rt::as<rt::PStr<255>>(rs));
    for (rt::Up f25(i, 1, n); f25.go; f25.next()) {
      GetGreetStr(i * 2 - 2);
      if (rt::cmp(rt::sv(s), rt::sv(rs)) == 0) {
        GetGreetStr(i * 2 - 1);
        rt::writeln(rt::Output, {rt::fs(rt::lit("\015\012")), rt::fs(rt::sv(s))});
        rt::iochk();
      }
    }
  }
};
void WriteGreeting() {
  WriteGreeting_F f_{};
  f_.run();
}

void SaveScr() {
  rt::File f;
  if ((u8)uScreen::c.VPASCR_INI[0] == 0) {
    return;
  }
  if (!uVPAData::OpenRW(f, uScreen::c.VPASCR_INI, uAuxF::No)) {
    rt::rewrite(f, 1);
    rt::iochk();
  }
  if (rt::ioresult() != 0) {
    return;
  }
  uScreen::ScrToBuf();
  rt::blockwrite(f, &uScreen::v.ScrBuf, 25);
  rt::iochk();
  // 4.1.63
  rt::blockwrite(f, &uVPAData::c.lock, 2);
  rt::iochk();
  rt::blockwrite(f, &uScreen::v.ScreenPos, 270);
  rt::iochk();
  uVPAData::CloseData(f);
}

void SaveActList() {
  rt::File f;
  u16 i;
  for (rt::Up f26(i, 1, uVPAData::NUM_MAX); f26.go; f26.next()) {
    if (uVPAData::v.actlist[i] != 0) {
      if (!uVPAData::OpenRW(f, uVPAInit::c.VPACTLIST_INI, uAuxF::No)) {
        rt::rewrite(f, 1);
        rt::iochk();
      }
      if (rt::ioresult() != 0) {
        return;
      }
      rt::blockwrite(f, &uVPAData::v.actlist, 4096);
      rt::iochk();
      uVPAData::CloseData(f);
      return;
    }
  }
}

void SaveAll() {
  uVPAData::CloneRelease();            // 1.0.18: closed inside a dialog: the file has all
  if (uVPAData::v.SimActive && uVPAData::v.SimLeaveHook != nullptr) {
    uVPAData::v.SimLeaveHook();
  }
  // 4.1.48: a crash in a simulated turn
  if (uVPAData::v.SimActive) {
    return;
  }
  if (uVPAData::c.ResMem == nullptr) {
    uVPAData::LockReservedMemory();
  }
  // 4.1.71 (VPA-Linux 1146a54): a crash inside a menu freed it - the turn was lost
  if (uVPAData::c.RWMode) {
    if (!uVPAData::c.Batch) {
      uVPAExit::SaveScr();
    }
    if (uVPAData::c.MaySave && (uVPAData::c.NewTurn || uVPAData::c.DataChg)) {
      uVPAData::MassSwap();
      // 4.1.84
      if (uVPAData::c.DataChg) {
        uVPAExit::SaveGameData();
      }
      uVPAExit::SaveData();
      uVPAData::MassSwap();
      uMessages::StoreWinPlanMess();
      uRST_TRN::MakeTRN();
      uVPAData::c.NewTurn = uAuxF::No;
      uVPAData::c.DataChg = uAuxF::No;
    }
    if (uVPAData::c.MaySave) {
      uExtFeat::ExtFeatSaveAllHook();
    }
    if (uConfig::c.HConfChg) {
      uConfig::WriteHConfig();
    }
    uVPAExit::SaveActList();
    if (uVPAData::v.SimSaveHook != nullptr) {
      uVPAData::v.SimSaveHook();
    }
  }
}

void SaveChanges() {
  if (uVPAData::SimBlock()) {
    uScreen::c.ch = 2;
    return;
  }
  // 4.1.48
  uScreen::HalfPage();
  // PORT: BIOS cursor home removed
  uVPAExit::SaveAll();
  uScreen::c.ch = 2;
}

void QuitVPA() {
  Bool save;
  uVPAData::MITmisn* m;
  uVPAData::MITmisn* m1;
  save = (uKeyboard::KbdFlags() & uKeyboard::KbdCtrl) == 0;
  if (!uVPAData::c.Batch) {
    uScreen::CloseGraphics();
    uVPAData::CloseData(uScreen::v.helpfile);
    if (!save && uVPAData::c.MaySave && (uVPAData::c.NewTurn || uVPAData::c.DataChg)) {
      rt::write(rt::Output, {rt::fs(rt::lit("No changes will be saved. Are you sure (y/n)\? "))});
      rt::iochk();
      save = !uScreen::YesNo();
      rt::writeln(rt::Output);
      rt::iochk();
    }
  }
  if (save) {
    uVPAExit::SaveAll();
  }
  uExtFeat::ExtFeatQuitVPAHook();
  rt::freemem((void*)uVPAData::v.PlanName);
  // von VPAinit - wird nicht mehr benötigt
  rt::freemem((void*)uVPAData::v.StormName);
  m = uVPAData::c.MIT;
  while (m != nullptr) {
    // Dispose Heap Memory, Quapla 19.2.23
    m1 = m;
    m = rt::nn(m)->next;
    rt::freemem((void*)m1);
  }
  uVPAData::c.MIT = nullptr;
  // Pointer disposed
  uVPAExit::WriteGreeting();
}

void init_() {
}

void fini_() {
}
void reset_() {
  rt::reinit(pc);
}
}}
