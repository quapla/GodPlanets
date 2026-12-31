// Part of GodPlanets. First version translated from vpa64/src/vpa/messages.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include <algorithm>
#include <map>
#include <regex>
#include <cmath>
#include <cstring>
#include <vector>
#include <string>
#include <cctype>
#include <cstdio>
#include "Messages.h"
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
namespace uMessages {
V_ v;
C_ c;
struct OMsgH;
struct WPMsgH;
struct TKillfile;
struct CMessageConfigIO;
constexpr int IOMX = 0;
constexpr int MLX = 170;
constexpr int MsgX = 1;
constexpr int MsgY = 6;
constexpr int KeyY = 426;
constexpr int PVEX = 0;
constexpr int PVEY = 28;
constexpr rt::SV PVCR_EXE = rt::lit("PVCR.EXE");
using str39 = rt::PStr<39>;
#pragma pack(push,1)
struct OMsgH {
  i32 offs;
  i16 len, fr_, to_;
};
#pragma pack(pop)
static_assert(sizeof(OMsgH)==10);
#pragma pack(push,1)
struct WPMsgH {
  i16 word0;
  rt::Arr<Char,1,12> races;
  i16 len;
};
#pragma pack(pop)
static_assert(sizeof(WPMsgH)==16);
using PKillfile = uMessages::TKillfile*;
#pragma pack(push,1)
struct TKillfile {
  uMessages::TKillfile* Next;
  rt::PStr<40> Head;
};
#pragma pack(pop)
static_assert(sizeof(TKillfile)==49);
using TByteArray = rt::Arr<u8,0,32767>;
using PByteArray = uMessages::TByteArray*;
struct CMessageConfigIO : uConfigIO::CConfigIO {
  virtual Bool Match(const rt::PStr<255>& s);
  virtual void Assign(const rt::PStr<255>& s);
  virtual void Write(rt::Text& p, Bool anew);
};
void GetMessage(u16 n, uMessages::Msg& m, uMessages::MsgType io);
uMessages::TKillfile* IsKilled(const rt::PStr<255>& Subject);
Bool AddKillfile(const rt::PStr<255>& Subject);
Bool RemoveKillfile(const rt::PStr<255>& Subject);
Bool MessageIsKilled(uMessages::MsgType typ, i16 index);
rt::PStr<255> MessageSubject(uMessages::Msg& m);
Bool GenerateKillfile(i16 action);
u8 DetermineSender(uMessages::Msg& m);
i16 PackMessage(uMessages::Msg& m, uMessages::MsgBuf& buf);
void OpenMsgFile();
i32 MsgSpace(i32 offs);
void DrawMsgMark(uMessages::MsgType io, u16 i, u8 c_);
rt::PStr<39> NNStr(u16 a, rt::PStr<39> ss);
void WriteMsgLine(uMessages::MsgType io);
void DrawMsgScreen();
void ClearKeyArea();
void ClearMsgArea();
void WriteFName();
Bool AskYN(Char ykey, Char nkey);
void WriteLine(u8 y, rt::PStr<40> s);
void WriteOMsgHeader(uMessages::MsgRaces r);
void DrawMessage(uMessages::Msg& m);
Bool EditMessage(uMessages::Msg& m);
void SaveMessage(i16 n, uMessages::Msg& m);
Bool LoadMessage(uMessages::Msg& m, u8 height);
void NewMessage(uMessages::Msg& m, u8 msgtype);
void DeleteMessage(i16 n);
void FileMessage(uMessages::Msg& m);
void GetVCR(u16 n, uVPAData::VCRData& vcr);
void NuVcrRules(u16 n, uVPAData::VCRData& vcr);
void GetVCRMessage(u16 n, uMessages::Msg& m);
void GetRptMessage(u16 n, uMessages::Msg& m);
i16 CheckObj();
void ViewVCR(u16 n);
void CheckPVCR();
rt::PStr<255> Trim2(const rt::PStr<255>& a);
#pragma pack(push,1)
struct PV {
  rt::Arr<i16,0,3> iodx10;
  u8 m_to;
  i16 omsg1;
  i32 ooffs1;
  i32 offs0;
  u16 ynkey;
  rt::File f;
  rt::File g;
  Bool ObjFile;
  i32 objoffs;
  i16 msgobj;
  i16 msgvcr;
  rt::Arr<i16,0,3> nm;
  rt::Arr<i16,0,3> nm1;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  rt::Arr<u8,0,3> IOMY = {{0, 22, 44, 66}};
  rt::Arr<Char,0,3> CRChar = rt::tochars<rt::Arr<Char,0,3>>(rt::lit("mevm"));
  rt::Arr<rt::PStr<8>,0,3> MHStr = {{rt::PStr<8>(rt::lit("INCOMING")), rt::PStr<8>(rt::lit("OUTGOING")), rt::PStr<8>(rt::lit("VCR")), rt::PStr<8>(rt::lit("HOST"))}};
  rt::Arr<rt::PStr<7>,0,3> MVStr = {{rt::PStr<7>(rt::lit("MESSAGE")), rt::PStr<7>(rt::lit("MESSAGE")), rt::PStr<7>(rt::lit("RECORD")), rt::PStr<7>(rt::lit("REPORT"))}};
  rt::Arr<rt::PStr<8>,1,4> CRStr = {{rt::PStr<8>(rt::lit("write")), rt::PStr<8>(rt::lit("forward")), rt::PStr<8>(rt::lit("reply")), rt::PStr<8>(rt::lit("load"))}};
  rt::Arr<Char,1,17> SSMStr = rt::tochars<rt::Arr<Char,1,17>>(rt::lit("Sub Space Message"));
  rt::PStr<10> ClStr = rt::PStr<10>(rt::lit("client VPA"));
  Bool pvcrlast = uAuxF::No;
  Bool pvcr = uAuxF::No;
  Bool pvcrexe = uAuxF::No;
  uMessages::TByteArray* kill_bits = nullptr;
  i16 kill_count = 0;
  i16 kill_turn = 0;
  uMessages::TKillfile* Killfile = nullptr;
};
#pragma pack(pop)
static PC pc;

// TRUE iff the specified subject is killfiled
uMessages::TKillfile* IsKilled(const rt::PStr<255>& Subject) {
  uMessages::TKillfile* pk;
  uMessages::TKillfile* IsKilled_r;
  pk = uMessages::pc.Killfile;
  while (pk != nullptr && rt::cmp(rt::sv(rt::nn(pk)->Head), rt::sv(Subject)) != 0) {
    pk = rt::nn(pk)->Next;
  }
  IsKilled_r = pk;
  return IsKilled_r;
}

// Add subject to killfile. Returns true iff successful.
Bool AddKillfile(const rt::PStr<255>& Subject) {
  uMessages::TKillfile* pk;
  Bool AddKillfile_r;
  if (uMessages::IsKilled(Subject) != nullptr) {
    AddKillfile_r = false;
    return AddKillfile_r;
  }
  if (uTPCompat::MaxAvail() < (int)sizeof(uMessages::TKillfile)) {
    // message?
    AddKillfile_r = false;
    return AddKillfile_r;
  }
  rt::new_(pk);
  rt::nn(pk)->Next = uMessages::pc.Killfile;
  rt::sassign(rt::nn(pk)->Head, rt::sv(Subject));
  uMessages::pc.Killfile = pk;
  AddKillfile_r = true;
  return AddKillfile_r;
}

// Remove a subject from the killfile
Bool RemoveKillfile(const rt::PStr<255>& Subject) {
  uMessages::TKillfile* pk;
  uMessages::TKillfile* p;
  Bool RemoveKillfile_r;
  pk = uMessages::IsKilled(Subject);
  if (pk == nullptr) {
    RemoveKillfile_r = false;
    return RemoveKillfile_r;
  }
  if (pk == uMessages::pc.Killfile) {
    uMessages::pc.Killfile = rt::nn(pk)->Next;
  } else {
    p = uMessages::pc.Killfile;
    while (rt::nn(p)->Next != pk) {
      p = rt::nn(p)->Next;
    }
    rt::nn(p)->Next = rt::nn(pk)->Next;
  }
  rt::freemem((void*)pk);
  RemoveKillfile_r = true;
  return RemoveKillfile_r;
}

Bool MessageIsKilled(uMessages::MsgType typ, i16 index) {
  Bool MessageIsKilled_r;
  MessageIsKilled_r = typ == uMessages::m_In && index <= uMessages::pc.kill_count && ((*rt::nn(uMessages::pc.kill_bits))[index / 8] & rt::shls(1, index & 7)) != 0;
  return MessageIsKilled_r;
}

rt::PStr<255> MessageSubject(uMessages::Msg& m) {
  rt::PStr<40> s;
  rt::PStr<15> s1;
  i16 i;
  rt::PStr<255> MessageSubject_r;
  // cut&paste from PCC
  rt::sassign(s, rt::sv(m.text[1]));
  if (s.len < 5) {
    rt::sassign(MessageSubject_r, rt::lit("(  ) Unknown"));
    return MessageSubject_r;
  }
  if (rt::upcase(s[2]) == 'O' && s[1] == '(') {
    rt::sassign(MessageSubject_r, rt::lit("(oX) Message from earlier turn"));
    return MessageSubject_r;
  }
  if (s[1] != '(') {
    s1.len = 0;
    goto L_oldmessage;
  }
  if (rt::upcase(s[3]) == 'R') {
    i = rt::pos(rt::chs(rt::upcase(s[4])), rt::lit("123456789AB"));
    s[4] = ')';
    s[0] = 0x04;
    if (i == 0) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" Anonymous Message")));
    } else {
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" "), rt::sv(uVPAData::v.MsgRaceFull[i])));
    }
    rt::sassign(MessageSubject_r, rt::sv(s));
  } else {
    i = rt::pos(rt::lit(")"), rt::sv(s));
    // "(-x####) <<<  >>>"
    if (i > 4) {
      rt::del(s, 4, i - 4);
    }
    rt::sassign(s1, rt::sv(rt::copy(rt::sv(s), 1, 4)));
    switch (rt::upcase(s1[3])) {
    case 'D': {
      rt::sassign(MessageSubject_r, rt::cat(rt::sv(s1), rt::lit(" Starbase Message")));
      break;
    }
    case 'L': {
      rt::sassign(MessageSubject_r, rt::cat(rt::sv(s1), rt::lit(" Minefield laid")));
      break;
    }
    // 'Z':MessageSubject := S1+' Scanner';
    case 'I': {
      rt::sassign(MessageSubject_r, rt::cat(rt::sv(s1), rt::lit(" Ion Storm")));
      break;
    }
    case 'G': {
      rt::sassign(MessageSubject_r, rt::cat(rt::sv(s1), rt::lit(" HConfig")));
      break;
    }
    default: {
      rt::del(s, 1, 4);
      rt::sassign(s1, rt::cat(rt::sv(s1), rt::lit(" ")));
      L_oldmessage:;
      for (rt::Down f1(i, s.len, 1); f1.go; f1.next()) {
        switch (s[i]) {
        case '<': case '>': {
          rt::del(s, i, 1);
          break;
        }
        case 'A' ... 'Z': {
          if (i > 1 && s[i - 1] >= 'A') {
            s[i] += 32;
          }
          break;
        }
        }
      }
      uStrF::Trim(rt::as<rt::PStr<255>>(s));
      rt::sassign(MessageSubject_r, rt::cat(rt::sv(s1), rt::sv(s)));
      break;
    }
    }
  }
  return MessageSubject_r;
}

// Regenerate the killfile cache (kill_bits).
// action is 0 (message was un-killed), 1 (message was killed),
// -1 (regenerate cache on entry of message viewer)
// returns true if it did something.
Bool GenerateKillfile(i16 action) {
  i16 i;
  i16 j;
  i16 k;
  u8 mask;
  Bool plonk;
  uMessages::Msg m;
  Bool GenerateKillfile_r;
  if (action < 0 && uMessages::pc.kill_count == uMessages::pv.nm1[uMessages::m_In] && uMessages::pc.kill_turn == uVPAData::v.turn) {
    GenerateKillfile_r = false;
    return GenerateKillfile_r;
  }
  if (uMessages::pc.kill_count != uMessages::pv.nm1[uMessages::m_In] || uMessages::pc.kill_turn != uVPAData::v.turn) {
    if (uMessages::pc.kill_count != 0) {
      rt::freemem((void*)uMessages::pc.kill_bits);
    }
    i = 1 + uMessages::pv.nm1[uMessages::m_In] / 8;
    if (uTPCompat::MaxAvail() < i) {
      // FIXME: error message
      uMessages::pc.kill_count = 0;
      GenerateKillfile_r = true;
      return GenerateKillfile_r;
    }
    rt::getmem(uMessages::pc.kill_bits, i);
    uMessages::pc.kill_count = uMessages::pv.nm1[uMessages::m_In];
    uMessages::pc.kill_turn = uVPAData::v.turn;
    action = -1;
  }
  for (rt::Up f2(i, 1, uMessages::pc.kill_count); f2.go; f2.next()) {
    plonk = false;
    mask = rt::shls(1, i & 7);
    if (uMessages::pc.Killfile != nullptr) {
      // shortcut: if we're killing a message, but this one is already
      // killed, or we're un-killing one and this one is already shown,
      // do not process it.
      if ((action == 0 && ((*rt::nn(uMessages::pc.kill_bits))[i / 8] & mask) == 0) || (action == 1 && ((*rt::nn(uMessages::pc.kill_bits))[i / 8] & mask) != 0)) {
        continue;
      }
      uMessages::GetMessage(i, m, uMessages::m_In);
      plonk = uMessages::IsKilled(uMessages::MessageSubject(m)) != nullptr;
    }
    if (plonk) {
      (*rt::nn(uMessages::pc.kill_bits))[i / 8] = (*rt::nn(uMessages::pc.kill_bits))[i / 8] | mask;
    } else {
      (*rt::nn(uMessages::pc.kill_bits))[i / 8] = (*rt::nn(uMessages::pc.kill_bits))[i / 8] & (u8)~mask;
    }
  }
  GenerateKillfile_r = true;
  return GenerateKillfile_r;
}

Bool CMessageConfigIO::Match(const rt::PStr<255>& s) {
  rt::PStr<7> s7;
  Bool Match_r;
  rt::sassign(s7, rt::sv(s));
  uStrF::Upper(rt::as<rt::PStr<255>>(s7));
  Match_r = rt::cmp(rt::sv(s7), rt::lit("FILTER")) == 0;
  return Match_r;
}

void CMessageConfigIO::Assign(const rt::PStr<255>& s) {
  uMessages::AddKillfile(s);
}

void CMessageConfigIO::Write(rt::Text& p, Bool anew) {
  i16 i;
  i16 j;
  uMessages::TKillfile* pk;
  if (anew) {
    rt::writeln(p, {rt::fs(rt::lit("# VPA Message Configuration File"))});
  }
  pk = uMessages::pc.Killfile;
  while (pk != nullptr) {
    rt::writeln(p, {rt::fs(rt::lit("Filter=")), rt::fs(rt::sv(rt::nn(pk)->Head))});
    pk = rt::nn(pk)->Next;
  }
}

// Load killfile. This is the same file as used by PCC 1.1.5 and PCC II
void ReadKillFile() {
  uMessages::CMessageConfigIO mio;
  mio.Init(rt::cat(rt::lit("msg"), rt::sv(uVPAData::v.plstr), rt::lit(".ini")));
  mio.ReadConfig();
}

// Write killfile. For forward-compatibility, don't blindly overwrite it.
// PCC also uses it for the signature, maybe we have something to say, too,
// someday.
void WriteKillfile() {
  uMessages::CMessageConfigIO mio;
  mio.Init(rt::cat(rt::lit("msg"), rt::sv(uVPAData::v.plstr), rt::lit(".ini")));
  mio.WriteConfig();
}

u8 DetermineSender(uMessages::Msg& m) {
  u8 m_to;
  rt::Arr<Char,1,30> s;
  u8 DetermineSender_r;
  m_to = 0;
  {
    if (m.text[1][1] == '(' && m.text[1][3] == 'r') {
      m_to = rt::pos(rt::chs(m.text[1][4]), rt::lit("123456789AB"));
    } else {
      if (m.lines >= 3 && rt::cmp(rt::sv(rt::copy(rt::sv(m.text[2]), 1, 4)), rt::lit("FROM")) == 0 && rt::cmp(rt::sv(rt::copy(rt::sv(m.text[3]), 1, 2)), rt::lit("TO")) == 0) {
        rt::move(&m.text[2][7], &s, 30);
        m_to = 11;
        while (m_to > 0) {
          if (rt::cmp(rt::sv(s), rt::sv(uVPAData::v.MsgRaceFull[m_to])) == 0) {
            break;
          }
          --m_to;
        }
      }
    }
  }
  DetermineSender_r = m_to;
  return DetermineSender_r;
}

u8 ReadMessage(rt::File& f, i16 i, uMessages::Msg& m, i32 ofs0, Bool incoming) {
  rt::Arr<u16,1,5> buf;
  uMessages::MsgBuf msgb;
  i16 l;
  i16 j;
  u8 ReadMessage_r;
  if (i <= 0) {
    return ReadMessage_r;
  }
  l = uAuxF::IIF(incoming, 6, 10);
  rt::seek(f, (i64)ofs0 + 2 + (i32)(i - 1) * l);
  rt::blockread(f, &buf, l);
  if (!incoming) {
    ReadMessage_r = buf[5];
  }
  rt::seek(f, (i64)ofs0 + rt::as<rt::Arr<i32,1,2>>(buf)[1] - 1);
  l = uAuxF::Min(buf[3], (int)sizeof(uMessages::MsgBuf));
  rt::blockread(f, &msgb, l);
  {
    m.lines = 1;
    m.text[1].len = 0;
    for (rt::Up f3(j, 1, l); f3.go; f3.next()) {
      if (msgb[j] != 26) {
        if (msgb[j] != 23) {
          rt::sassign(m.text[m.lines], rt::cat(rt::sv(m.text[m.lines]), rt::chs((Char)(msgb[j] - 13))));
        }
      } else {
        uStrF::RTrim(rt::as<rt::PStr<255>>(m.text[m.lines]));
        if (m.lines < 20) {
          ++m.lines;
          m.text[m.lines].len = 0;
        }
      }
    }
    while (m.lines > 0 && rt::empty(m.text[m.lines])) {
      --m.lines;
    }
  }
  if (rt::ioresult() == 0) {
    ;
  }
  if (incoming) {
    ReadMessage_r = uMessages::DetermineSender(m);
  }
  return ReadMessage_r;
}

i16 PackMessage(uMessages::Msg& m, uMessages::MsgBuf& buf) {
  i16 i;
  i16 j;
  i16 k;
  i16 PackMessage_r;
  j = 0;
  {
    for (rt::Up f4(k, 1, uAuxF::IIF(uVPAData::v.Addon.NU, 20, uAuxF::Max(m.lines, 1))); f4.go; f4.next()) {
      // 4.1.73: THost/PHost - only the lines used, each ends with 26 (as PCC2ng)
      if (k <= m.lines) {
        for (rt::Up f5(i, 1, (u8)m.text[k][0]); f5.go; f5.next()) {
          ++j;
          buf[j] = (u8)m.text[k][i] + 13;
        }
      }
      ++j;
      buf[j] = 26;
    }
  }
  PackMessage_r = j;
  return PackMessage_r;
}

i16 WriteMessage(rt::File& f, i16 i, uMessages::Msg& m, i32 ofs0, i32 ofsm, Bool incoming, u8 _to) {
  rt::Arr<u16,1,5> buf;
  uMessages::MsgBuf msgb;
  i16 l;
  i16 WriteMessage_r;
  if (i <= 0) {
    return WriteMessage_r;
  }
  rt::as<rt::Arr<i32,1,2>>(buf)[1] = (i64)ofsm + 1;
  buf[3] = uMessages::PackMessage(m, msgb);
  buf[4] = uVPAData::v.player;
  buf[5] = _to;
  l = uAuxF::IIF(incoming, 6, 10);
  rt::seek(f, (i64)ofs0 + 2 + (i32)(i - 1) * l);
  rt::blockwrite(f, &buf, l);
  rt::seek(f, (i64)ofs0 + ofsm);
  rt::blockwrite(f, &msgb, buf[3]);
  if (rt::ioresult() == 0) {
    ;
  }
  WriteMessage_r = buf[3];
  return WriteMessage_r;
}

void OpenMsgFile() {
  if (uMessages::c.msgt == uMessages::m_Rpt) {
    return;
  }
  // 4.1.71: the reports are in memory (TurnData)
  if (uVPAData::c.DFiles && uVPAData::v.turn == uVPAData::c.today) {
    switch (uMessages::c.msgt) {
    case uMessages::m_In: {
      uVPAData::OpenRW(uMessages::pv.f, rt::PStr<24>(rt::cat(rt::lit("MDATA"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::Yes);
      break;
    }
    case uMessages::m_Out: {
      uVPAData::OpenRW(uMessages::pv.f, rt::PStr<24>(rt::cat(rt::lit("MESS"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::Yes);
      break;
    }
    case uMessages::m_VCR: {
      uVPAData::OpenRW(uMessages::pv.f, rt::PStr<24>(rt::cat(rt::lit("VCR"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::Yes);
      break;
    }
    }
    uMessages::pv.offs0 = 0;
  } else {
    uVPAData::OpenRW(uMessages::pv.f, uVPAData::v.dbname, uAuxF::Yes);
    switch (uMessages::c.msgt) {
    case uMessages::m_In: {
      uMessages::pv.offs0 = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ipos;
      break;
    }
    case uMessages::m_Out: {
      uMessages::pv.offs0 = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->opos;
      break;
    }
    case uMessages::m_VCR: {
      uMessages::pv.offs0 = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->vpos;
      break;
    }
    }
  }
}

i32 MsgSpace(i32 offs) {
  i16 i;
  uMessages::OMsgH a;
  i32 noffs;
  i32 MsgSpace_r;
  noffs = rt::filesize(uMessages::pv.f) + 1000;
  rt::seek(uMessages::pv.f, 2);
  for (rt::Up f6(i, 1, uMessages::pv.nm[uMessages::m_Out]); f6.go; f6.next()) {
    rt::blockread(uMessages::pv.f, &a, (int)sizeof(uMessages::OMsgH));
    if (a.offs > offs && a.offs < noffs) {
      noffs = a.offs;
    }
  }
  if (rt::ioresult() == 0) {
    ;
  }
  MsgSpace_r = (i64)noffs - offs;
  return MsgSpace_r;
}

void Find1stOMsg() {
  i16 i;
  uMessages::OMsgH a;
  uVPAData::OpenRW(uMessages::pv.f, rt::PStr<24>(rt::cat(rt::lit("MESS"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::Yes);
  rt::blockread(uMessages::pv.f, &uMessages::pv.nm[uMessages::m_Out], 2);
  uMessages::pv.ooffs1 = 1000000;
  for (rt::Up f7(i, 1, uMessages::pv.nm[uMessages::m_Out]); f7.go; f7.next()) {
    rt::blockread(uMessages::pv.f, &a, (int)sizeof(uMessages::OMsgH));
    if (a.offs < uMessages::pv.ooffs1) {
      uMessages::pv.ooffs1 = a.offs;
      uMessages::pv.omsg1 = i;
    }
  }
  uVPAData::CloseData(uMessages::pv.f);
  uMessages::OpenMsgFile();
}

void DrawMsgMark(uMessages::MsgType io, u16 i, u8 c_) {
  if (uMessages::pv.nm1[io] == 0) {
    return;
  }
  if (c_ == uptcgraph::Black) {
    if (uMessages::MessageIsKilled(io, i)) {
      c_ = uScreen::c.cMsgKilled;
    } else {
      c_ = uScreen::c.cMsg;
    }
  }
  uptcgraph::SetColor(c_);
  uptcgraph::OutTextXY(uMessages::MLX + (i - 1) * uMessages::pv.iodx10[io] / 10, uMessages::pc.IOMY[io], rt::PStr<255>(rt::lit(".")));
  if (c_ != uptcgraph::White) {
    uptcgraph::SetColor(uptcgraph::Black);
  }
  uptcgraph::SetTextJustify(uptcgraph::CenterText, uptcgraph::TopText);
  uptcgraph::OutTextXY(uMessages::MLX + (i - 1) * uMessages::pv.iodx10[io] / 10 + 3, uMessages::pc.IOMY[io] + 9, rt::PStr<255>(rt::sv(uStrF::NStr(i))));
  uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
}

rt::PStr<39> NNStr(u16 a, rt::PStr<39> ss) {
  rt::PStr<39> s;
  rt::PStr<39> NNStr_r;
  if (a == 0) {
    rt::sassign(s, rt::lit("NO"));
  } else {
    rt::str(rt::fi(a), s);
  }
  rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" "), rt::sv(ss)));
  if (a != 1) {
    rt::sassign(s, rt::cat(rt::sv(s), rt::lit("S")));
  }
  rt::sassign(NNStr_r, rt::sv(s));
  return NNStr_r;
}

void WriteMsgLine(uMessages::MsgType io) {
  u16 i;
  uScreen::Clear(uMessages::IOMX, uMessages::pc.IOMY[io], 479, uMessages::pc.IOMY[io] + 7);
  uptcgraph::SetColor(uScreen::c.cMsg);
  uptcgraph::OutTextXY(uMessages::IOMX, uMessages::pc.IOMY[io], rt::PStr<255>(rt::sv(uMessages::NNStr(uMessages::pv.nm1[io], rt::PStr<39>(rt::cat(rt::sv(uMessages::pc.MHStr[io]), rt::lit(" "), rt::sv(uMessages::pc.MVStr[io])))))));
  if (uMessages::pv.nm1[io] > 0) {
    i = uAuxF::Max(uAuxF::Min(rt::idiv(2900, uMessages::pv.nm1[io]), 200), 1);
    if (i > 10) {
      i = i / 10 * 10;
    }
    uMessages::pv.iodx10[io] = i;
    for (rt::Up f8(i, 1, uMessages::pv.nm1[io]); f8.go; f8.next()) {
      uMessages::DrawMsgMark(io, i, 0);
    }
  }
}

void DrawMsgRectangle() {
  uptcgraph::SetColor(uScreen::c.cMsg);
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
  uptcgraph::Rectangle(4, 92, 331, 419);
}

void DrawMsgScreen() {
  uMessages::MsgType ii;
  uScreen::HalfPage();
  for (rt::Up f9(ii, uMessages::m_In, uMessages::m_Rpt); f9.go; f9.next()) {
    uMessages::WriteMsgLine(ii);
  }
  if ((uMessages::pv.nm1[uMessages::m_In] | uMessages::pv.nm1[uMessages::m_Out] | uMessages::pv.nm1[uMessages::m_VCR] | uMessages::pv.nm1[uMessages::m_Rpt]) != 0) {
    uMessages::DrawMsgRectangle();
  }
}

void ClearKeyArea() {
  uScreen::Clear(8, uMessages::KeyY, 327, 441);
}

void ClearMsgArea() {
  uScreen::Clear(8, 96, 327, 415);
  uMessages::ClearKeyArea();
}

void WriteFName() {
  uMessages::ClearKeyArea();
  uptcgraph::SetColor(uptcgraph::LightGray);
  uptcgraph::OutTextXY(8, 434, rt::PStr<255>(rt::sv(uMessages::c.msgfn)));
}

Bool AskYN(Char ykey, Char nkey) {
  Bool AskYN_r;
  do {
    uMessages::pv.ynkey = uKeyboard::ReadKey();
  } while (!rt::in(uMessages::pv.ynkey, {{13,13}, {27,27}, {(u8)ykey,(u8)ykey}, {(u8)nkey,(u8)nkey}}));
  AskYN_r = rt::in(uMessages::pv.ynkey, {{13,13}, {(u8)ykey,(u8)ykey}});
  return AskYN_r;
}

struct WriteLine_F {
  u8 y;
  rt::PStr<40> s;
  rt::PStr<40> sa;
  rt::PStr<80> ss;
  u8 i;
  void HighLight(Char c_, u8 a) {
    u8 i;
    u8 k;
    k = 0;
    for (rt::Up f10(i, 1, rt::as<u8>(s)); f10.go; f10.next()) {
      if (s[i] == c_) {
        if (k == 0) {
          k = i;
        } else {
          rt::fill(&sa[k], i - k + 1, (int)a);
          k = 0;
        }
      }
    }
  }
  void run() {
    rt::fill(&sa[1], rt::as<u8>(s), (int)uAuxF::IIF(s[1] == '>', uptcgraph::LightGray, uScreen::c.TextAttr));
    HighLight('/', uScreen::c.cMsgHL1);
    HighLight('_', uScreen::c.cMsgHL2);
    HighLight('*', uScreen::c.cMsgHL3);
    rt::as<u8>(ss) = 0;
    for (rt::Up f11(i, 1, rt::as<u8>(s)); f11.go; f11.next()) {
      rt::sassign(ss, rt::cat(rt::sv(ss), rt::chs(s[i]), rt::chs(sa[i])));
    }
    uScreen::WriteXYAttr(uMessages::MsgX, uMessages::MsgY + y - 1, rt::as<rt::PStr<255>>(ss));
  }
};
void WriteLine(u8 y, rt::PStr<40> s) {
  WriteLine_F f_{y, s};
  f_.run();
}

void WriteOMsgHeader(uMessages::MsgRaces r) {
  rt::PStr<39> s;
  u8 i;
  u8 j;
  uScreen::c.TextAttr = uScreen::c.cMsg ^ 8;
  uMessages::WriteLine(1, rt::PStr<40>(rt::cat(rt::lit("<< "), rt::sv(uMessages::pc.SSMStr), rt::lit(" >>"))));
  uMessages::WriteLine(2, rt::PStr<40>(rt::cat(rt::lit("FROM: "), rt::sv(uVPAData::v.MsgRaceFull[uVPAData::v.player]))));
  rt::sassign(s, rt::lit("Races "));
  for (rt::Up f12(i, 1, 12); f12.go; f12.next()) {
    if (r[i]) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::sv(uStrF::NStr(i)), rt::lit(",")));
      j = i;
    }
  }
  --rt::as<u8>(s);
  if (rt::as<u8>(s) < 9) {
    rt::sassign(s, rt::sv(uVPAData::v.MsgRaceFull[j]));
  } else if (r[12]) {
    rt::as<u8>(s) -= 3;
    if (rt::pos(rt::lit(","), rt::sv(s)) == 0) {
      rt::del(s, 5, 1);
    }
    rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" and the Host")));
  }
  uMessages::WriteLine(3, rt::PStr<40>(rt::cat(rt::lit("TO: "), rt::sv(s))));
}

struct DrawMessage_F {
  uMessages::Msg& m;
  i16 i;
  i16 di;
  i16 j;
  uMessages::MsgRaces r;
  rt::PStr<39> s;
  rt::PStr<39> s1;
  i16 kx;
  void WriteKey(rt::PStr<8> s) {
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(kx, uMessages::KeyY, rt::PStr<255>(rt::chs(s[1])));
    uptcgraph::SetColor(uScreen::c.cMsg);
    uptcgraph::OutTextXY(kx, uMessages::KeyY, rt::PStr<255>(rt::sv(s)));
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(kx, uMessages::KeyY, rt::PStr<255>(rt::chs(s[1])));
    kx += (rt::as<u8>(s) + 2) * 8;
  }
  void run() {
    uMessages::ClearMsgArea();
    {
      j = 1;
      switch (uMessages::c.msgt) {
      case uMessages::m_In: {
        uScreen::c.TextAttr = uScreen::c.cMsg ^ 8;
        uMessages::WriteLine(1, m.text[1]);
        j = 2;
        if (rt::cmp(rt::sv(rt::copy(rt::sv(m.text[2]), 1, 6)), rt::lit("FROM: ")) == 0 && rt::cmp(rt::sv(rt::copy(rt::sv(m.text[3]), 1, 2)), rt::lit("TO")) == 0) {
          uMessages::WriteLine(2, m.text[2]);
          uMessages::WriteLine(3, m.text[3]);
          j = 4;
        }
        di = 0;
        break;
      }
      case uMessages::m_Out: {
        rt::fill(&r, (int)sizeof(uMessages::MsgRaces), (int)0);
        r[uMessages::pv.m_to] = uAuxF::Yes;
        uMessages::WriteOMsgHeader(r);
        di = 4;
        break;
      }
      case uMessages::m_VCR: {
        uScreen::c.TextAttr = uScreen::c.cMsg ^ 8;
        uMessages::WriteLine(1, rt::PStr<40>(rt::lit("<<< Visual Combat Recording >>>")));
        di = 2;
        break;
      }
      case uMessages::m_Rpt: {
        // 4.1.71
        uScreen::c.TextAttr = uScreen::c.cMsg ^ 8;
        uMessages::WriteLine(1, m.text[1]);
        j = 2;
        di = 0;
        break;
      }
      }
      uScreen::c.TextAttr = uScreen::c.cMsg;
      for (rt::Up f13(i, j, m.lines); f13.go; f13.next()) {
        if (di + i <= 20) {
          uMessages::WriteLine(di + i, m.text[i]);
        }
      }
      kx = 8;
      if ((uMessages::pv.msgobj & uVPAData::LockHi) == uVPAData::LockP && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[uMessages::pv.msgobj & uVPAData::LockLo][1] == -1) {
        uMessages::pv.msgobj = 0;
      }
      if (uMessages::pv.msgobj != 0) {
        WriteKey(rt::PStr<8>(rt::lit("Map")));
      }
      if (uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today) {
        WriteKey(rt::PStr<8>(rt::lit("New")));
      }
      WriteKey(rt::PStr<8>(rt::lit("Save")));
      if (uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today) {
        WriteKey(rt::PStr<8>(rt::lit("Load")));
        if (uMessages::c.msgt == uMessages::m_In && uMessages::pv.m_to > 0) {
          WriteKey(rt::PStr<8>(rt::lit("Reply")));
        }
        if (uMessages::c.msgt == uMessages::m_Out) {
          WriteKey(rt::PStr<8>(rt::lit("Edit")));
          WriteKey(rt::PStr<8>(rt::lit("Delete")));
        }
        WriteKey(rt::PStr<8>(rt::lit("Forward")));
        if (uVPAData::c.PHOST && !uVPAData::v.Addon.NU) {
          WriteKey(rt::PStr<8>(rt::lit("Cmds")));
        }
      }
      if (uMessages::c.msgt == uMessages::m_In) {
        if (uMessages::MessageIsKilled(uMessages::m_In, uMessages::c.msgn[uMessages::m_In])) {
          WriteKey(rt::PStr<8>(rt::lit("Unkill")));
        } else {
          WriteKey(rt::PStr<8>(rt::lit("Kill")));
        }
      }
      if (uMessages::pv.msgvcr != 0) {
        WriteKey(rt::PStr<8>(rt::lit("View")));
      }
    }
  }
};
void DrawMessage(uMessages::Msg& m) {
  DrawMessage_F f_{m};
  f_.run();
}

struct EditMessage_F {
  uMessages::Msg& m;
  i16 i;
  u8 x;
  u8 y;
  u8 x1;
  u8 y1;
  Bool cur;
  i32 t0;
  u16 ch;
  Char c_;
  i16 msize;
  Bool EditMessage_r;
  void DrawCursor() {
    uptcgraph::SetWriteMode(uptcgraph::XORPut);
    uptcgraph::SetColor(uScreen::c.cMsg);
    uptcgraph::Rectangle((uMessages::MsgX + x - 1) * 8, (9 + y) * 16 + 14, (uMessages::MsgX + x - 1) * 8 + 7, (9 + y) * 16 + 15);
    uptcgraph::SetWriteMode(uptcgraph::NormalPut);
    cur = !cur;
  }
  void WrLine(u8 y) {
    uMessages::WriteLine(y + 4, m.text[y]);
  }
  void CutLine() {
    u8 i;
    if (y < 16) {
      {
        for (rt::Down f14(i, 16, y + 2); f14.go; f14.next()) {
          rt::sassign(m.text[i], rt::sv(m.text[i - 1]));
          WrLine(i);
        }
        rt::sassign(m.text[y + 1], rt::sv(rt::copy(rt::sv(m.text[y]), x, 40)));
        uStrF::LTrim(rt::as<rt::PStr<255>>(m.text[y + 1]));
        uStrF::RPad(rt::as<rt::PStr<255>>(m.text[y + 1]), 40);
        m.text[y][0] = (Char)(x - 1);
        uStrF::RPad(rt::as<rt::PStr<255>>(m.text[y]), 40);
        WrLine(y);
        ++y;
        x = 1;
      }
    }
  }
  void DeleteLine() {
    u8 i;
    {
      for (rt::Up f15(i, y, 16); f15.go; f15.next()) {
        rt::sassign(m.text[i], rt::sv(m.text[i + 1]));
      }
      m.text[16][0] = 0x00;
      uStrF::RPad(rt::as<rt::PStr<255>>(m.text[16]), 40);
    }
    for (rt::Up f16(i, y, 16); f16.go; f16.next()) {
      WrLine(i);
    }
  }
  Bool run() {
    uMessages::ClearKeyArea();
    uptcgraph::SetColor(uScreen::c.cMsg);
    uptcgraph::OutTextXY(8, uMessages::KeyY, rt::PStr<255>(rt::lit("Edit the message text")));
    uptcgraph::OutTextXY(8, 434, rt::PStr<255>(rt::lit("Press Esc when done")));
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(56, 434, rt::PStr<255>(rt::lit("Esc")));
    uScreen::c.TextAttr = uScreen::c.cMsg;
    {
      for (rt::Up f17(i, 1, 16); f17.go; f17.next()) {
        if (i > m.lines) {
          m.text[i][0] = 0x00;
        }
        uStrF::RPad(rt::as<rt::PStr<255>>(m.text[i]), 40);
        WrLine(i);
      }
      x = 1;
      y = uAuxF::IIF(rt::pos(rt::lit("<<<"), rt::sv(m.text[1])) == 0, 1, 2);
      cur = uAuxF::Off;
      t0 = uAuxF::Timer();
      do {
        msize = -2;
        // last CR/LF may be omitted
        if (uMessages::c.WPMess) {
          i = 16;
          while (i > 0 && uStrF::RLen(rt::PStr<255>(rt::sv(m.text[i]))) == 0) {
            --i;
          }
          while (i > 0) {
            msize += uStrF::RLen(rt::PStr<255>(rt::sv(m.text[i]))) + 2;
            --i;
          }
        }
        if (uMessages::c.WPMess && !uVPAData::v.Addon.NU) {
          // 4.1.73: WinPlan takes at most 600 characters a message
          uScreen::Clear(216, 434, 384, 441);
          if (msize > uMessages::WPMax) {
            uptcgraph::SetColor(uptcgraph::LightRed);
          } else {
            uptcgraph::SetColor(uScreen::c.cMsg);
          }
          uptcgraph::OutTextXY(216, 434, rt::cat(rt::lit("WinPlan "), rt::sv(uStrF::NStr(uAuxF::Max(msize, 0))), rt::lit("/"), rt::sv(uStrF::NStr(uMessages::WPMax))));
        }
        while (!uKeyboard::KeyPressed()) {
          if (uAuxF::Timer() > (i64)t0 + 1) {
            DrawCursor();
            t0 = uAuxF::Timer();
          }
        }
        if (cur) {
          DrawCursor();
        }
        ch = uKeyboard::ReadKey();
        switch (ch) {
        // Left
        case 19200: {
          if (x > 1) {
            --x;
          }
          break;
        }
        // Right
        case 19712: {
          if (x < 41) {
            ++x;
          }
          break;
        }
        // Up
        case 18432: {
          if (y > 1) {
            --y;
          }
          break;
        }
        // Down
        case 20480: {
          if (y < 16) {
            ++y;
          }
          break;
        }
        // Home
        case 18176: {
          x = 1;
          break;
        }
        // End
        case 20224: {
          x = uStrF::RLen(rt::PStr<255>(rt::sv(m.text[y]))) + 1;
          break;
        }
        // PgUp
        case 18688: {
          y = 1;
          break;
        }
        // PgDn
        case 20736: {
          y = 16;
          break;
        }
        // Del
        case 21248: {
          y1 = uStrF::RLen(rt::PStr<255>(rt::sv(m.text[y])));
          if (x <= y1) {
            rt::del(m.text[y], x, 1);
            rt::sassign(m.text[y], rt::cat(rt::sv(m.text[y]), rt::lit(" ")));
          } else if (y < 16) {
            x1 = 40 - y1 - 1 + 1;
            while (x1 > 0 && m.text[y + 1][x1] != ' ') {
              --x1;
            }
            rt::sassign(m.text[y], rt::cat(rt::sv(rt::copy(rt::sv(m.text[y]), 1, y1)), rt::lit(" "), rt::sv(rt::copy(rt::sv(m.text[y + 1]), 1, x1))));
            uStrF::RPad(rt::as<rt::PStr<255>>(m.text[y]), 40);
            rt::del(m.text[y + 1], 1, x1);
            uStrF::RPad(rt::as<rt::PStr<255>>(m.text[y + 1]), 40);
            if (uStrF::RLen(rt::PStr<255>(rt::sv(m.text[y + 1]))) == 0) {
              ++y;
              DeleteLine();
              --y;
            } else {
              WrLine(y + 1);
            }
          }
          break;
        }
        // BkSp
        case 8: {
          if (x > 1) {
            rt::del(m.text[y], x - 1, 1);
            rt::sassign(m.text[y], rt::cat(rt::sv(m.text[y]), rt::lit(" ")));
            --x;
          }
          break;
        }
        // chars
        case 32 ... 254: {
          // if msize<WPMax then
          // WinPlan...
          x1 = x;
          y1 = y;
          if (x == 41 || m.text[y][40] != ' ') {
            x = 40;
            if (x1 == 41 && ch == 32) {
              ch = 0;
            } else {
              while (x > 0 && m.text[y][x] != ' ') {
                --x;
              }
            }
            if (x < x1) {
              x1 = x1 - x;
              if (y1 < 16) {
                ++y1;
              }
            }
            ++x;
            if (x == 1) {
              x = 41;
              x1 = 1;
            }
            CutLine();
            x = x1;
            if (y != y1) {
              WrLine(y);
              y = y1;
            }
          }
          if (ch != 0) {
            rt::ins(rt::chs((Char)ch), m.text[y], x);
            ++x;
          }
          break;
        }
        // Enter
        case 13: {
          CutLine();
          break;
        }
        // ^Y
        case 25: {
          DeleteLine();
          break;
        }
        }
        WrLine(y);
      } while (!((ch == 27 || ch == 15360) || ch == 17408));
      for (rt::Up f18(i, 1, 16); f18.go; f18.next()) {
        uStrF::RTrim(rt::as<rt::PStr<255>>(m.text[i]));
      }
      i = 16;
      while (i > 0 && m.text[i][0] == 0x00) {
        --i;
      }
      m.lines = i;
    }
    uMessages::ClearKeyArea();
    uptcgraph::SetColor(uScreen::c.cMsg);
    uptcgraph::OutTextXY(8, uMessages::KeyY, rt::PStr<255>(rt::lit("Save message(s)\? Y/N")));
    uptcgraph::SetColor(uptcgraph::Yellow);
    uptcgraph::OutTextXY(144, uMessages::KeyY, rt::PStr<255>(rt::lit("Y N")));
    EditMessage_r = uMessages::AskYN('y', 'n');
    return EditMessage_r;
  }
};
Bool EditMessage(uMessages::Msg& m) {
  EditMessage_F f_{m};
  return f_.run();
}

struct ChooseRaces_F {
  uMessages::MsgRaces& r;
  rt::PStr<8> cstr;
  u8 i;
  u8 i0;
  u8 im;
  u16 ch;
  uMessages::MsgRaces alive;
  rt::Arr<i32,1,2> sco;
  Bool ChooseRaces_r;
  void DrawRace(Bool highlight) {
    uScreen::c.TextAttr = uAuxF::IIF(i >= 13 || alive[i], uAuxF::IIF(highlight, uptcgraph::Yellow, uScreen::c.cMsg), uptcgraph::DarkGray);
    if (i < 13) {
      uScreen::WriteXY(5, 7 + i, rt::PStr<255>(rt::chs((Char)uAuxF::IIF(r[i], 42, 32))));
      uScreen::WriteXY(7, 7 + i, rt::PStr<255>(rt::sv(uVPAData::v.MsgRaceFull[i])));
    } else if (i == 13) {
      uScreen::WriteXY(7, 20, rt::PStr<255>(rt::lit("Universal Message")));
    } else {
      uScreen::WriteXY(7, 21, rt::PStr<255>(rt::lit("Team Message")));
    }
  }
  Bool run() {
    uMessages::ClearMsgArea();
    uScreen::c.TextAttr = uScreen::c.cMsg;
    uScreen::WriteXY(5, uMessages::MsgY, rt::cat(rt::lit("Select races to "), rt::sv(cstr), rt::lit(" message to:")));
    uScreen::WriteXY(5, 23, rt::PStr<255>(rt::lit("Use Spacebar to select/deselect")));
    uScreen::WriteXY(5, 24, rt::PStr<255>(rt::lit("    Enter to finish selection")));
    uScreen::WriteXY(5, 25, rt::PStr<255>(rt::lit("    Esc to cancel message")));
    uScreen::c.TextAttr = uptcgraph::White;
    uScreen::WriteXY(9, 23, rt::PStr<255>(rt::lit("Spacebar")));
    uScreen::WriteXY(9, 24, rt::PStr<255>(rt::lit("Enter")));
    uScreen::WriteXY(9, 25, rt::PStr<255>(rt::lit("Esc")));
    im = 13;
    for (rt::Up f19(i, 1, 11); f19.go; f19.next()) {
      if (uVPAData::c.IsData[i]) {
        im = 14;
        break;
      }
    }
    alive[12] = uAuxF::Yes;
    for (rt::Up f20(i, 1, im); f20.go; f20.next()) {
      if (i < 12) {
        if (uMessages::c.BlankDeadRaces) {
          rt::move(&rt::nn(uVPAData::v.TTurn)->score[i], &sco, 8);
          alive[i] = (sco[1] | sco[2]) != 0;
        } else {
          alive[i] = uAuxF::Yes;
        }
      }
      DrawRace(uAuxF::No);
    }
    i = 1;
    while (i <= 11 && !r[i]) {
      ++i;
    }
    if (i > 11) {
      i = 1;
      while (i <= 11 && !alive[i]) {
        ++i;
      }
    }
    ChooseRaces_r = uAuxF::No;
    do {
      DrawRace(uAuxF::Yes);
      ch = uKeyboard::ReadKey();
      DrawRace(uAuxF::No);
      switch (ch) {
      case 18432: {
        do {
          i = uAuxF::IIF(i == 1, im, i - 1);
        } while (!(i >= 12 || alive[i]));
        break;
      }
      case 20480: {
        do {
          i = uAuxF::IIF(i == im, 1, i + 1);
        } while (!(i >= 12 || alive[i]));
        break;
      }
      case 32: {
        if (i < 13) {
          r[i] = !r[i];
        } else {
          if (i == 13) {
            r = alive;
            r[12] = uAuxF::No;
          } else {
            rt::move(&uVPAData::c.IsData[1], &r, 11);
          }
          ch = 13;
          ChooseRaces_r = uAuxF::Yes;
        }
        break;
      }
      case 13: {
        if (i < 13) {
          i0 = i;
          i = 1;
          while (i <= 12 && r[i] == uAuxF::No) {
            ++i;
          }
          if (i > 12) {
            r[i0] = uAuxF::Yes;
          }
        } else {
          if (i == 13) {
            r = alive;
            r[12] = uAuxF::No;
          } else {
            rt::move(&uVPAData::c.IsData[1], &r, 11);
          }
          ChooseRaces_r = uAuxF::Yes;
        }
        break;
      }
      case 27: {
        rt::fill(&r, (int)sizeof(uMessages::MsgRaces), (int)uAuxF::No);
        break;
      }
      }
    } while (!rt::in(ch, {{13,13}, {27,27}}));
    return ChooseRaces_r;
  }
};
Bool ChooseRaces(uMessages::MsgRaces& r, rt::PStr<8> cstr) {
  ChooseRaces_F f_{r, cstr};
  return f_.run();
}

void AddMessage(u8 race, uMessages::Msg& m) {
  uMessages::MsgBuf buf;
  uMessages::OMsgH a;
  i32 fs;
  i32 hp;
  if (uVPAData::SimBlock()) {
    return;
  }
  // 4.1.48: not in a simulated turn
  ++uMessages::pv.nm[uMessages::m_Out];
  ++uMessages::pv.nm1[uMessages::m_Out];
  ++uMessages::c.nmsg[uMessages::m_Out];
  fs = rt::filesize(uMessages::pv.f);
  rt::seek(uMessages::pv.f, 0);
  rt::blockwrite(uMessages::pv.f, &uMessages::pv.nm[uMessages::m_Out], 2);
  if (uMessages::pv.nm[uMessages::m_Out] == 1) {
    rt::fill(&buf, 500, (int)0);
    rt::blockwrite(uMessages::pv.f, &buf, 500);
    fs = 502;
  } else if (uMessages::pv.ooffs1 <= 2 + uMessages::pv.nm[uMessages::m_Out] * 10) {
    // relocate 1st message if needed
    hp = 2 + (i32)(uMessages::pv.omsg1 - 1) * 10;
    rt::seek(uMessages::pv.f, hp);
    rt::blockread(uMessages::pv.f, &a, 10);
    a.offs = (i64)fs + 1;
    rt::seek(uMessages::pv.f, hp);
    rt::blockwrite(uMessages::pv.f, &a, 10);
    rt::seek(uMessages::pv.f, (i64)uMessages::pv.ooffs1 - 1);
    rt::blockread(uMessages::pv.f, &buf, a.len);
    rt::seek(uMessages::pv.f, fs);
    rt::blockwrite(uMessages::pv.f, &buf, a.len);
    fs += a.len;
  }
  uMessages::WriteMessage(uMessages::pv.f, uMessages::pv.nm[uMessages::m_Out], m, 0, fs, uAuxF::No, race);
  uVPAData::CloseData(uMessages::pv.f);
  uVPAData::c.DataChg = uAuxF::Yes;
  uMessages::Find1stOMsg();
}

void SaveMessage(i16 n, uMessages::Msg& m) {
  uMessages::MsgBuf buf;
  uMessages::OMsgH a;
  i16 l;
  i32 hp;
  if (uVPAData::SimBlock()) {
    return;
  }
  // 4.1.48
  hp = 2 + (i32)(n - 1) * 10;
  rt::seek(uMessages::pv.f, hp);
  rt::blockread(uMessages::pv.f, &a, 10);
  l = uMessages::PackMessage(m, buf);
  if (l > a.len && l > uMessages::MsgSpace(a.offs)) {
    a.offs = rt::filesize(uMessages::pv.f) + 1;
  }
  a.len = l;
  rt::seek(uMessages::pv.f, hp);
  rt::blockwrite(uMessages::pv.f, &a, 10);
  rt::seek(uMessages::pv.f, (i64)a.offs - 1);
  rt::blockwrite(uMessages::pv.f, &buf, a.len);
  if (rt::ioresult() == 0) {
    ;
  }
  uVPAData::c.DataChg = uAuxF::Yes;
}

struct LoadMessage_F {
  uMessages::Msg& m;
  u8 height;
  rt::PStr<40> s;
  rt::File g;
  u8 i;
  u8 x0;
  i16 k;
  i16 nk;
  i16 j;
  i32 fp0;
  uMessages::MsgBuf buf;
  Bool refresh;
  u16 ch;
  Bool LoadMessage_r;
  void ReadBlock() {
    rt::blockread(g, &buf, (int)sizeof(uMessages::MsgBuf), nk);
    if (rt::ioresult() == 0) {
      ;
    }
    k = 0;
  }
  Char ReadChar() {
    Char ReadChar_r;
    ++k;
    if (k > nk) {
      if (nk == (int)sizeof(uMessages::MsgBuf)) {
        ReadBlock();
        if (nk == 0) {
          ReadChar_r = 0x0A;
          return ReadChar_r;
        }
        ++k;
      } else {
        --k;
        ReadChar_r = 0x0A;
        return ReadChar_r;
      }
    }
    ReadChar_r = (Char)buf[k];
    return ReadChar_r;
  }
  void ReadTextWindow() {
    u8 i;
    u8 j;
    rt::seek(g, fp0);
    ReadBlock();
    uScreen::c.TextAttr = uScreen::c.cMsg;
    {
      for (rt::Up f21(i, 1, height); f21.go; f21.next()) {
        m.text[i][0] = 0x00;
        for (rt::Up f22(j, 1, x0 - 1); f22.go; f22.next()) {
          if (rt::in(ReadChar(), {{0x0D,0x0D}, {0x0A,0x0A}})) {
            break;
          }
        }
        for (rt::Up f23(j, 1, 40); f23.go; f23.next()) {
          rt::sassign(m.text[i], rt::cat(rt::sv(m.text[i]), rt::chs(ReadChar())));
          if (rt::in(m.text[i][j], {{0x0D,0x0D}, {0x0A,0x0A}})) {
            --m.text[i][0];
            break;
          }
        }
        if (m.text[i][j] != 0x0A) {
          while (nk > 0 && ReadChar() != 0x0A) {
            ;
          }
        }
        uStrF::RPad(rt::as<rt::PStr<255>>(m.text[i]), 40);
        uMessages::WriteLine(4 + i, m.text[i]);
      }
    }
  }
  Bool run() {
    LoadMessage_r = uAuxF::No;
    uMessages::WriteFName();
    uptcgraph::SetColor(uScreen::c.cMsg);
    uptcgraph::OutTextXY(8, uMessages::KeyY, rt::PStr<255>(rt::lit("Enter file name to load message from:")));
    rt::sassign(s, rt::sv(uScreen::GetStr(8, 434, 40)));
    if (uScreen::v.GetStrKey == 27) {
      return LoadMessage_r;
    }
    if (rt::as<u8>(s) == 0 && uScreen::v.GetStrKey == 13) {
      rt::sassign(s, rt::sv(uMessages::c.msgfn));
    } else {
      rt::sassign(uMessages::c.msgfn, rt::sv(s));
    }
    rt::assign(g, rt::sv(uMessages::c.msgfn));
    rt::reset(g, 1);
    if (rt::ioresult() != 0) {
      uMessages::WriteFName();
      uptcgraph::SetColor(uptcgraph::LightRed);
      uptcgraph::OutTextXY(8, uMessages::KeyY, rt::PStr<255>(rt::lit("Can't read file. Press any key...")));
      uKeyboard::ReadKey();
      return LoadMessage_r;
    }
    uMessages::ClearKeyArea();
    uptcgraph::SetColor(uScreen::c.cMsg);
    uptcgraph::OutTextXY(8, uMessages::KeyY, rt::PStr<255>(rt::lit("Use arrow keys to navigate text window,")));
    uptcgraph::OutTextXY(8, 434, rt::PStr<255>(rt::lit("Enter to finish selection, Esc to cancel")));
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(8, uMessages::KeyY, rt::PStr<255>(rt::lit("    arrow keys")));
    uptcgraph::OutTextXY(8, 434, rt::PStr<255>(rt::lit("Enter                      Esc")));
    m.lines = height;
    fp0 = 0;
    x0 = 1;
    refresh = uAuxF::Yes;
    do {
      if (refresh) {
        ReadTextWindow();
        refresh = uAuxF::No;
      }
      ch = uKeyboard::ReadKey();
      {
        switch (ch) {
        case 19200: {
          if (x0 > 1) {
            --x0;
            refresh = uAuxF::Yes;
          }
          break;
        }
        case 19712: {
          for (rt::Up f24(i, 1, height); f24.go; f24.next()) {
            if (uStrF::RLen(rt::PStr<255>(rt::sv(m.text[i]))) > 1) {
              ++x0;
              refresh = uAuxF::Yes;
              break;
            }
          }
          break;
        }
        case 18432: {
          if (fp0 > 0) {
            fp0 -= (int)sizeof(uMessages::MsgBuf);
            j = 839;
            if (fp0 < 0) {
              j = (i64)j + fp0;
              fp0 = 0;
            }
            rt::seek(g, fp0);
            ReadBlock();
            k = j;
            while (k > 0 && buf[k] != 10) {
              --k;
            }
            fp0 += k;
            refresh = uAuxF::Yes;
          }
          break;
        }
        case 20480: {
          rt::seek(g, fp0);
          ReadBlock();
          do {
            ++k;
          } while (!(k > nk || buf[k] == 10));
          if (k <= nk) {
            fp0 += k;
            refresh = uAuxF::Yes;
          }
          break;
        }
        }
      }
    } while (!rt::in(ch, {{13,13}, {27,27}}));
    rt::close(g);
    LoadMessage_r = ch == 13;
    return LoadMessage_r;
  }
};
Bool LoadMessage(uMessages::Msg& m, u8 height) {
  LoadMessage_F f_{m, height};
  return f_.run();
}

// 1.0.53: a message that went to all players: "To  : all players" (planets.nu) or the mark of a universal message
static Bool WentToAll(const uMessages::Msg& m) {
  for (i16 i = 1; i <= m.lines && i <= 7; i++) {
    const std::string s((const char*)&m.text[i][1], m.text[i].len);
    if (s.find("<<< Universal Message >>>") != std::string::npos || s == "To  : all players") {
      return uAuxF::Yes;
    }
  }
  return uAuxF::No;
}

// 1.0.53: every other player who is still in the game
static void AllOthers(uMessages::MsgRaces& r) {
  for (i16 i = 1; i <= 11; i++) {
    i32 sco[2] = {1, 0};
    if (uVPAData::v.Addon.NU) {
      sco[0] = uNuGame::v.NuRel[i].known;
    } else if (uMessages::c.BlankDeadRaces) {
      rt::move(&rt::nn(uVPAData::v.TTurn)->score[i], &sco, 8);
    }
    r[i] = i != uVPAData::v.player && (sco[0] | sco[1]) != 0;
  }
}

void NewMessage(uMessages::Msg& m, u8 msgtype) {
  i16 i;
  i16 j;
  Bool univ;
  Bool toall = uAuxF::No;
  if (rt::in(msgtype, {{2,2}, {3,3}}) && uMessages::c.msgn[uMessages::c.msgt] == 0) {
    return;
  }
  rt::fill(&uMessages::c.msgr, (int)sizeof(uMessages::MsgRaces), (int)uAuxF::No);
  if (msgtype == 3) {
    if (uMessages::c.msgt != uMessages::m_In || uMessages::pv.m_to == 0) {
      return;
    }
    uMessages::c.msgr[uMessages::pv.m_to] = uAuxF::Yes;
    univ = uAuxF::No;
    if (WentToAll(m)) {
      uMessages::ClearKeyArea();
      uptcgraph::SetColor(uScreen::c.cMsg);
      uptcgraph::OutTextXY(8, uMessages::KeyY, rt::PStr<255>(rt::lit("Reply to all players\? Y/N")));
      uptcgraph::SetColor(uptcgraph::Yellow);
      uptcgraph::OutTextXY(184, uMessages::KeyY, rt::PStr<255>(rt::lit("Y N")));
      toall = uMessages::AskYN('y', 'n');
      if (uMessages::pv.ynkey == 27) {
        rt::fill(&uMessages::c.msgr, (int)sizeof(uMessages::MsgRaces), (int)uAuxF::No);
      } else if (toall) {
        AllOthers(uMessages::c.msgr);
        univ = uAuxF::Yes;
      }
    }
  } else {
    univ = uMessages::ChooseRaces(uMessages::c.msgr, uMessages::pc.CRStr[msgtype]);
  }
  i = 1;
  while (i <= 12 && uMessages::c.msgr[i] == uAuxF::No) {
    ++i;
  }
  if (i > 12) {
    return;
  }
  uMessages::ClearMsgArea();
  uMessages::WriteOMsgHeader(uMessages::c.msgr);
  {
    switch (msgtype) {
    case 1: {
      for (rt::Up f25(i, 1, 16); f25.go; f25.next()) {
        m.text[i][0] = 0x00;
      }
      m.lines = 16;
      break;
    }
    case 2: {
      if (m.lines < 16) {
        rt::sassign(m.text[m.lines + 1], rt::lit(">>>>>>>>>>>>>>>>> END <<<<<<<<<<<<<<<<<"));
        for (rt::Up f26(i, m.lines + 2, 16); f26.go; f26.next()) {
          m.text[i][0] = 0x00;
        }
      }
      m.lines = 16;
      for (rt::Down f27(i, 16, 2); f27.go; f27.next()) {
        rt::sassign(m.text[i], rt::sv(m.text[i - 1]));
      }
      rt::sassign(m.text[1], rt::lit(">>>>>>>>>> FORWARDED MESSAGE <<<<<<<<<<"));
      break;
    }
    case 3: {
      for (rt::Up f28(i, m.lines + 1, 20); f28.go; f28.next()) {
        m.text[i][0] = 0x00;
      }
      j = 4;
      while (j <= 20 && m.text[j][0] == 0x00) {
        ++j;
      }
      --j;
      m.lines = 16;
      for (rt::Up f29(i, 1, 16); f29.go; f29.next()) {
        if (i + j > 20) {
          break;
        }
        rt::sassign(m.text[i], rt::sv(m.text[i + j]));
        if (m.text[i][0] != 0x00) {
          if (m.text[i][1] != '>') {
            rt::sassign(m.text[i], rt::cat(rt::lit(" "), rt::sv(m.text[i])));
          }
          rt::sassign(m.text[i], rt::cat(rt::lit(">"), rt::sv(m.text[i])));
        }
      }
      break;
    }
    case 4: {
      if (!uMessages::LoadMessage(m, 16 - (u8)univ)) {
        return;
      }
      break;
    }
    }
    if (univ) {
      for (rt::Down f30(i, 16, 2); f30.go; f30.next()) {
        rt::sassign(m.text[i], rt::sv(m.text[i - 1]));
      }
      if (toall || uMessages::c.msgr[uVPAData::v.player]) {
        rt::sassign(m.text[1], rt::lit("  <<< Universal Message >>>"));
      } else {
        rt::sassign(m.text[1], rt::lit("  <<< Team Message >>>"));
      }
      m.lines = 16;
    }
  }
  if (uMessages::EditMessage(m)) {
    uMessages::c.msgn[uMessages::m_Out] = uMessages::pv.nm[uMessages::m_Out] + 1;
    uMessages::c.msgt = uMessages::m_Out;
    uVPAData::CloseData(uMessages::pv.f);
    uMessages::OpenMsgFile();
    for (rt::Up f31(i, 1, 12); f31.go; f31.next()) {
      if (uMessages::c.msgr[i]) {
        uMessages::AddMessage(i, m);
      }
    }
  }
  if (univ) {
    rt::fill(&uMessages::c.msgr, (int)sizeof(uMessages::MsgRaces), (int)uAuxF::No);
  }
}

void DeleteMessage(i16 n) {
  i16 i;
  i32 fp;
  uMessages::OMsgH a;
  if (uVPAData::SimBlock()) {
    return;
  }
  // 4.1.48
  uMessages::ClearKeyArea();
  uptcgraph::SetColor(uScreen::c.cMsg);
  uptcgraph::OutTextXY(8, uMessages::KeyY, rt::PStr<255>(rt::lit("Delete this message\? Y/N")));
  uptcgraph::SetColor(uptcgraph::Yellow);
  uptcgraph::OutTextXY(176, uMessages::KeyY, rt::PStr<255>(rt::lit("Y N")));
  if (uMessages::AskYN('y', 'n')) {
    if (uMessages::c.msgn[uMessages::m_Out] == uMessages::pv.nm[uMessages::m_Out]) {
      --uMessages::c.msgn[uMessages::m_Out];
    }
    --uMessages::pv.nm[uMessages::m_Out];
    --uMessages::pv.nm1[uMessages::m_Out];
    --uMessages::c.nmsg[uMessages::m_Out];
    if (uMessages::pv.nm1[uMessages::m_Out] == 0) {
      uMessages::c.msgt = uMessages::m_In;
    }
    rt::seek(uMessages::pv.f, 0);
    rt::blockwrite(uMessages::pv.f, &uMessages::pv.nm[uMessages::m_Out], 2);
    rt::seek(uMessages::pv.f, 2 + (i32)n * 10);
    for (rt::Up f32(i, n, uMessages::pv.nm[uMessages::m_Out]); f32.go; f32.next()) {
      fp = rt::filepos(uMessages::pv.f);
      rt::blockread(uMessages::pv.f, &a, (int)sizeof(uMessages::OMsgH));
      rt::seek(uMessages::pv.f, (i64)fp - 10);
      rt::blockwrite(uMessages::pv.f, &a, (int)sizeof(uMessages::OMsgH));
      rt::seek(uMessages::pv.f, (i64)fp + 10);
    }
    if (rt::ioresult() == 0) {
      ;
    }
  }
}

void FileMessage(uMessages::Msg& m) {
  rt::PStr<40> s;
  rt::Text t;
  Bool over;
  u8 i;
  uMessages::WriteFName();
  uptcgraph::SetColor(uScreen::c.cMsg);
  uptcgraph::OutTextXY(8, uMessages::KeyY, rt::PStr<255>(rt::lit("Enter file name to save message to:")));
  rt::sassign(s, rt::sv(uScreen::GetStr(8, 434, 40)));
  if (uScreen::v.GetStrKey == 27) {
    return;
  }
  if (rt::as<u8>(s) == 0 && uScreen::v.GetStrKey == 13) {
    rt::sassign(s, rt::sv(uMessages::c.msgfn));
  } else {
    rt::sassign(uMessages::c.msgfn, rt::sv(s));
  }
  if (uMessages::c.msgfn[0] == 0x00) {
    return;
  }
  over = uAuxF::No;
  rt::assign(t, rt::sv(uMessages::c.msgfn));
  rt::reset(t);
  if (rt::ioresult() == 0) {
    rt::close(t);
    uMessages::WriteFName();
    uptcgraph::SetColor(uScreen::c.cMsg);
    uptcgraph::OutTextXY(8, uMessages::KeyY, rt::PStr<255>(rt::lit("File already exists.Append or Overwrite\?")));
    uptcgraph::SetColor(uptcgraph::Yellow);
    uptcgraph::OutTextXY(168, uMessages::KeyY, rt::PStr<255>(rt::lit("A         O")));
    if (uMessages::AskYN('a', 'o')) {
      rt::append(t);
    } else {
      if (uMessages::pv.ynkey == 27) {
        return;
      }
      over = uAuxF::Yes;
    }
  } else {
    over = uAuxF::Yes;
  }
  if (over) {
    rt::rewrite(t);
    if (rt::ioresult() != 0) {
      uMessages::WriteFName();
      uptcgraph::SetColor(uptcgraph::LightRed);
      uptcgraph::OutTextXY(8, uMessages::KeyY, rt::PStr<255>(rt::lit("Can't write file. Press any key...")));
      uKeyboard::ReadKey();
      return;
    }
  }
  {
    for (rt::Up f33(i, 1, m.lines); f33.go; f33.next()) {
      rt::writeln(t, {rt::fs(rt::sv(m.text[i]))});
    }
  }
  rt::close(t);
  if (rt::ioresult() == 0) {
    ;
  }
  uMessages::WriteFName();
  uptcgraph::SetColor(uScreen::c.cMsg);
  uptcgraph::OutTextXY(8, uMessages::KeyY, rt::PStr<255>(rt::lit("Message has been saved. Press any key...")));
  uKeyboard::ReadKey();
}

void GetVCR(u16 n, uVPAData::VCRData& vcr) {
  rt::File v_;
  if (n > uMessages::pv.nm[uMessages::m_VCR]) {
    return;
  }
  if (uVPAData::c.DFiles && uVPAData::v.turn == uVPAData::c.today) {
    uVPAData::OpenRW(v_, rt::PStr<24>(rt::cat(rt::lit("VCR"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::Yes);
    rt::seek(v_, (i32)(n - 1) * (int)sizeof(uVPAData::VCRData) + 2);
    rt::blockread(v_, &vcr, (int)sizeof(uVPAData::VCRData));
    uVPAData::CloseData(v_);
  } else {
    rt::seek(uMessages::pv.f, (i64)rt::nn(rt::nn(uVPAData::v.TTurn)->data)->vpos + 2 + (i32)(n - 1) * (int)sizeof(uVPAData::VCRData));
    rt::blockread(uMessages::pv.f, &vcr, (int)sizeof(uVPAData::VCRData));
    if (rt::ioresult() == 0) {
      ;
    }
  }
}

// 4.1.15: a recorded planets.nu fight runs with the values the host used
// (VPA64NU.INI [VCRS]); without them the torpedo ranges at least
void NuVcrRules(u16 n, uVPAData::VCRData& vcr) {
  uVPAData::LRtype lr;
  uVPAData::LRtype nlr;
  i16 b;
  i16 cd;
  uTCombat::NuCombatDefaults();
  if (!uVPAData::v.Addon.NU) {
    return;
  }
  for (rt::Up f34(lr, uVPAData::Left, uVPAData::Right); f34.go; f34.next()) {
    nlr = (uVPAData::LRtype)((u8)lr ^ 1);
    if (vcr.dd[lr].launs > 0 && vcr.dd[lr].tl >= 1 && vcr.dd[lr].tl <= 11) {
      uTCombat::c.NuTorpDist[lr] = uNuGame::v.NuTorpRange[vcr.dd[lr].tl];
    }
    if (uVPAData::v.turn == uVPAData::c.today && n >= 1 && n <= uNuGame::v.NuVcrN) {
      pics::fight_nu[lr] = uNuGame::v.NuVcrHull[n][(u8)lr];
      // GP 1.0.1: the bays are right in the record
      if (uNuGame::v.NuVcrHull[n][(u8)nlr] == 2050 && uVPAData::NuR(vcr.dd[lr].race) != 1) {
        uTCombat::c.NuDisrupt[lr] = uAuxF::Yes;
      }
    }
    if (vcr.shld[lr] > 100 && vcr.shld[lr] <= 150) {
      uTCombat::c.NuShMax[lr] = vcr.shld[lr];
    }
    // 4.1.19: Shield Generator
    if (uVPAData::v.turn == uVPAData::c.today && n >= 1 && n <= uNuGame::v.NuVcrN) {
      b = (u8)lr * 5;
      uTCombat::c.NuBeamKill[lr] = uAuxF::Max(1, uNuGame::v.NuVcr[n][b]);
      uTCombat::c.NuBeamRate[lr] = uAuxF::Max(1, uNuGame::v.NuVcr[n][b + 1]);
      uTCombat::c.NuTorpRate[lr] = uAuxF::Max(1, uNuGame::v.NuVcr[n][b + 2]);
      uTCombat::c.NuTorpMiss[nlr] = uNuGame::v.NuVcr[n][b + 3];
      // torpedoes fired at this side
      cd = uNuGame::v.NuVcr[n][b + 4];
      if (cd > 100) {
        uTCombat::c.NuFtrDef[lr] = cd - 100;
        uTCombat::c.NuCrewDef[lr] = 100;
        uTCombat::c.NuSquad[lr] = uAuxF::Yes;
      } else if (cd < 0) {
        uTCombat::c.NuFtrDef[lr] = -cd;
      } else {
        uTCombat::c.NuCrewDef[lr] = cd;
      }
    }
  }
}

Bool AssumedShip(const uVPAData::SRec& h) {
  return h.tow_ship == uMessages::ASSUMED && h.when == uVPAData::c.today && uVPAData::v.turn == uVPAData::c.today;
}

// 1.0.51: the ship that this order is for (tow, intercept, cloak and intercept) is only assumed to be there: no such order. 0 = fine
i16 AssumedTarget(const uVPAData::SRec& s) {
  const i16 t = s.mission == 7 ? s.tow_ship : s.mission == 8 || (uVPAData::v.Addon.NU && s.mission == 21) ? s.intr_ship : 0;
  const uVPAData::SRec* h = t >= 1 && t <= uVPAData::NUM_SHIPS && uVPAData::v.TTurn != nullptr && uVPAData::v.TTurn->data != nullptr ? uVPAData::v.TTurn->data->ship[t] : nullptr;
  return h != nullptr && uMessages::AssumedShip(*h) ? t : 0;
}

// the messages of this turn, one after the other, until fn says that it is enough
template <class F> static void ForMessages(F fn) {
  rt::File f;
  if (!uVPAData::OpenRW(f, rt::PStr<24>(rt::cat(rt::lit("MDATA"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::No)) {
    return;
  }
  std::string b((size_t)rt::filesize(f), 0);
  rt::blockread(f, b.data(), (i32)b.size());
  uVPAData::CloseData(f);
  const auto word = [&](size_t p, int n) { u32 v = 0; for (int i = n; i-- > 0;) v = v << 8 | (u8)b[p + i]; return v; };
  for (u32 i = 0, n = b.size() < 2 ? 0 : word(0, 2); i < n && 2 + i * 6 + 6 <= b.size(); i++) {
    const u32 at = word(2 + i * 6, 4), len = word(6 + i * 6, 2);
    if (at < 1 || at - 1 + len > b.size()) {
      continue;
    }
    std::string t = b.substr(at - 1, len);
    for (auto& c : t) {
      c = (char)((u8)c - 13);
    }
    if (fn(t)) {
      return;
    }
  }
}

// "(x, y)" of the first message of this turn that names ship id
static Bool MessagePlace(i16 id, i16& x, i16& y) {
  const std::string want = "ID#" + std::to_string(id);
  bool ok = false;
  ForMessages([&](const std::string& t) {
    for (size_t p = t.find(want); p != std::string::npos; p = t.find(want, p + 1)) {
      if (p + want.size() < t.size() && std::isdigit((u8)t[p + want.size()])) {
        continue;
      }
      for (size_t q = t.find('('); q != std::string::npos; q = t.find('(', q + 1)) {
        int xx, yy;
        if (std::sscanf(t.c_str() + q, "(%d,%d)", &xx, &yy) == 2 && xx > 0 && yy > 0 && xx < 32000 && yy < 32000) {
          x = xx;
          y = yy;
          return ok = true;
        }
      }
    }
    return false;
  });
  return ok;
}

// 1.0.50: where ship sid flew in turn t; false = it did not move or nobody knows
static Bool LastWay(uVPAData::TRec* t, const uVPAData::PassageRec& p, i16& x1, i16& y1, i16& x2, i16& y2) {
  if (t == nullptr || t->prev == nullptr || t->prev->turn != t->turn - 1) {
    return false;
  }
  for (uVPAData::TRec* k : {t->prev, t}) {
    if (k->data == nullptr) {
      uVPAData::LoadTurnData(k);
    }
    if (k->data == nullptr) {
      return false;
    }
  }
  const uVPAData::SRec *a = t->prev->data->ship[p.sid], *b = t->data->ship[p.sid];
  if (a == nullptr || a->when != t->prev->turn) {
    return false;
  }
  x1 = a->x;
  y1 = a->y;
  if (b != nullptr && b->when == t->turn) {
    x2 = b->x;
    y2 = b->y;
  } else if (p.msg > 0) {                                  // lost on the way: the place is in the message
    x2 = x1 + (p.msg - 1) / 181 - 90;
    y2 = y1 + (p.msg - 1) % 181 - 90;
  } else {
    return false;
  }
  return std::hypot((double)x2 - x1, (double)y2 - y1) >= 1;
}

static std::vector<MineTrace> TracesOf(uVPAData::TRec* t) {
  std::vector<MineTrace> v;
  if (t == nullptr || (t->data == nullptr && !uVPAData::LoadTurnData(t)) || t->data == nullptr) {
    return v;
  }
  for (i16 i = 1; i <= t->data->passnum; i++) {
    const uVPAData::PassageRec& p = (*t->data->passage)[i];
    i16 x1, y1, x2, y2;
    if (!LastWay(t, p, x1, y1, x2, y2)) {
      continue;
    }
    const double d = std::hypot((double)x2 - x1, (double)y2 - y1), k = p.ly > d - 1 ? 1 : p.ly / d;
    MineTrace m{(double)x1, (double)y1, (double)x2, (double)y2, p.sid, t->turn, k == 1};
    if (p.fromend != 0) {
      m.x1 = x2 - k * (x2 - x1);
      m.y1 = y2 - k * (y2 - y1);
    } else {
      m.x2 = x1 + k * (x2 - x1);
      m.y2 = y1 + k * (y2 - y1);
    }
    v.push_back(m);
  }
  return v;
}

static double Gap(const MineTrace& a, const MineTrace& b) {
  double g = 1e9;
  for (int i = 0; i <= 10; i++) {
    for (int j = 0; j <= 10; j++) {
      g = std::min(g, std::hypot(a.x1 + (a.x2 - a.x1) * i / 10 - b.x1 - (b.x2 - b.x1) * j / 10, a.y1 + (a.y2 - a.y1) * i / 10 - b.y1 - (b.y2 - b.y1) * j / 10));
    }
  }
  return g;
}

// the smallest field that explains the traces of one turn: they lie in it, and it ends where a ship left it (or came in)
static MineGuess Smallest(const std::vector<MineTrace>& v, uVPAData::TRec* t) {
  MineGuess g{0, 0, 0, t->turn};
  std::vector<std::pair<double, double>> in, edge;
  for (const auto& m : v) {
    in.push_back({m.x1, m.y1});
    in.push_back({m.x2, m.y2});
    if (!m.whole) {
      const auto* p = uVPAData::FindPassage(t, m.sid);
      edge.push_back(p != nullptr && p->fromend != 0 ? in[in.size() - 2] : in.back());
    }
  }
  const int x0 = (int)in[0].first, y0 = (int)in[0].second;
  for (int pass = 0; pass < 2 && g.r == 0; pass++) {       // first with the edge, then without
    double best = 1e9;
    for (int x = x0 - 150; x <= x0 + 150; x++) {
      for (int y = y0 - 150; y <= y0 + 150; y++) {
        double r = 0;
        for (const auto& q : in) {
          r = std::max(r, std::hypot(q.first - x, q.second - y));
        }
        Bool ok = r < best && r <= 150;
        for (size_t i = 0; ok && pass == 0 && i < edge.size(); i++) {
          ok = r - std::hypot(edge[i].first - x, edge[i].second - y) <= 1.5;
        }
        if (ok) {
          best = r;
          g.x = (i16)x;
          g.y = (i16)y;
          g.r = (i16)std::ceil(r);
        }
      }
    }
  }
  return g;
}

static Bool freshPassages = false;
static std::vector<MineTrace> traces;
static std::vector<MineGuess> guesses;
static std::vector<i32> madeFor;

// a foreign field on the map explains the trace
static Bool Explained(const MineTrace& m) {
  auto& d = *uVPAData::v.TTurn->data;
  for (i16 i = 1; i <= uVPAData::NUM_MINES; i++) {
    const uVPAData::MRec* f = d.mines[i];
    if (f != nullptr && f->owner != uVPAData::v.player && f->when >= m.turn - 1) {
      const double r = uExtFeat::MineRadius(f->units) + 3;
      if (std::hypot(m.x1 - f->x, m.y1 - f->y) <= r && std::hypot(m.x2 - f->x, m.y2 - f->y) <= r) {
        return true;
      }
    }
  }
  return false;
}

static Bool Touches(const MineGuess& g) {
  auto& d = *uVPAData::v.TTurn->data;
  for (i16 i = 1; i <= uVPAData::NUM_MINES; i++) {
    if (const uVPAData::MRec* f = d.mines[i]; f != nullptr && std::hypot((double)g.x - f->x, (double)g.y - f->y) <= g.r + (double)uExtFeat::MineRadius(f->units)) {
      return true;
    }
  }
  return false;
}

static void MakeTraces() {
  uVPAData::TRec* t = uVPAData::v.TTurn;
  if (t == nullptr || t->data == nullptr || uVPAData::v.SimActive) {
    traces.clear();
    guesses.clear();
    madeFor.clear();
    return;
  }
  std::vector<i32> key{uVPAData::v.turn};
  for (i16 i = 1; i <= t->data->passnum; i++) {
    const auto& p = (*t->data->passage)[i];
    key.insert(key.end(), {p.sid, p.ly, p.fromend});
  }
  for (i16 i = 1; i <= uVPAData::NUM_MINES; i++) {
    if (const uVPAData::MRec* f = t->data->mines[i]; f != nullptr) {
      key.insert(key.end(), {i, f->x, f->y, (i32)f->units});
    }
  }
  if (key == madeFor) {
    return;
  }
  madeFor = key;
  traces.clear();
  guesses.clear();
  // 1.0.51: only the turn of the report itself: older guesses looked like fields and said nothing about today
  std::vector<MineTrace> v = TracesOf(t);
  v.erase(std::remove_if(v.begin(), v.end(), [](const MineTrace& m) { return Explained(m); }), v.end());
  traces = v;
  while (!v.empty()) {                                     // what lies near together is one field
    std::vector<MineTrace> one{v.back()};
    v.pop_back();
    for (size_t i = 0; i < v.size();) {
      if (std::any_of(one.begin(), one.end(), [&](const MineTrace& m) { return Gap(m, v[i]) <= 20; })) {
        one.push_back(v[i]);
        v.erase(v.begin() + (long)i);
        i = 0;
      } else {
        i++;
      }
    }
    // no guess across a field that is on the map: there the red way is enough
    if (const MineGuess g = Smallest(one, t); g.r > 0 && !Touches(g)) {
      guesses.push_back(g);
    }
  }
}

const std::vector<MineTrace>& MineTraces() {
  MakeTraces();
  return traces;
}

const std::vector<MineGuess>& MineGuesses() {
  MakeTraces();
  return guesses;
}

void MinePassages() {
  uVPAData::TRec* t = uVPAData::c.TEnd;
  uVPAData::ClearPassages(t);
  if (!uVPAData::c.DFiles || t == nullptr || t->data == nullptr) {
    return;
  }
  ForMessages([&](const std::string& t1) {
    int id = 0, ly = 0;
    if (std::sscanf(t1.c_str(), "(-s%d)", &id) == 1 && id >= 1 && id <= uVPAData::NUM_SHIPS && t1.find("last turn") != std::string::npos) {
      for (size_t p = t1.find("passed through"); p != std::string::npos; p = t1.find("passed through", p + 1)) {
        if (std::sscanf(t1.c_str() + p + 14, "%d", &ly) == 1 && ly > 0 && ly < 10000) {
          uVPAData::PassageRec r{(i16)id, (i16)ly, 0, 0};
          int x = 0, y = 0;
          const size_t q = t1.find("Location:", p), o = q == std::string::npos ? q : t1.find('(', q);
          if (t->data->ship[id] == nullptr && o != std::string::npos && std::sscanf(t1.c_str() + o, "(%d,%d)", &x, &y) == 2 && t->prev != nullptr && (t->prev->data != nullptr || uVPAData::LoadTurnData(t->prev)) && t->prev->data != nullptr) {
            if (const uVPAData::SRec* a = t->prev->data->ship[id]; a != nullptr && a->when == t->turn - 1 && std::abs(x - a->x) <= 90 && std::abs(y - a->y) <= 90) {
              r.msg = (i16)((x - a->x + 90) * 181 + (y - a->y + 90) + 1);
            }
          }
          uVPAData::AddPassage(t, r);
          uVPAData::c.DataChg = uAuxF::Yes;
          break;
        }
      }
    }
    return false;
  });
  freshPassages = true;
}

// which end of the way lies in the mines: the one in a field on the map, or near a ship that flew all its way in mines
static void OrientPassages(uVPAData::TRec* t) {
  for (i16 i = 1; i <= t->data->passnum; i++) {
    auto& p = (*t->data->passage)[i];
    const auto v = TracesOf(t);
    const auto me = std::find_if(v.begin(), v.end(), [&](const MineTrace& m) { return m.sid == p.sid; });
    if (me == v.end() || me->whole) {
      continue;
    }
    p.fromend = 1;
    const auto w = TracesOf(t);
    const auto other = std::find_if(w.begin(), w.end(), [&](const MineTrace& m) { return m.sid == p.sid; });
    if (t == uVPAData::v.TTurn && Explained(*me) != Explained(*other)) {
      p.fromend = Explained(*other) ? 1 : 0;
      continue;
    }
    double a = 1e9, b = 1e9;
    for (const auto& m : v) {
      if (m.whole) {
        a = std::min(a, Gap(*me, m));
        b = std::min(b, Gap(*other, m));
      }
    }
    p.fromend = b + 10 < a ? 1 : 0;
  }
}

// a turn read by an older version: the messages are still there
void MinePassagesOnce() {
  uVPAData::TRec* t = uVPAData::c.TEnd;
  if (t != nullptr && t->data != nullptr && t->data->passnum == 0) {
    MinePassages();
  }
  if (freshPassages && t != nullptr && t->data != nullptr) {
    freshPassages = false;
    OrientPassages(t);
  }
}

static std::map<i16, std::string> decloaked;

struct RobRec { i16 robber, victim; i32 fuel, cargo, both; };
static std::vector<RobRec> robs;
static std::vector<i16> robFails;                           // 1.0.51: "Our rob mission has failed!", 1 % of them

// the number before "KT of <word>", -1 = not there
static i32 RobAmount(const std::string& t, const char* word) {
  const size_t p = t.find(std::string("KT of their ") + word);
  if (p == std::string::npos) {
    return -1;
  }
  size_t e = p;
  while (e > 0 && t[e - 1] == ' ') {
    e--;
  }
  size_t a = e;
  while (a > 0 && std::isdigit((u8)t[a - 1])) {
    a--;
  }
  return a < e && e - a < 6 ? std::atoi(t.substr(a, e - a).c_str()) : -1;
}

static void RobbedShips() {
  robs.clear();
  robFails.clear();
  ForMessages([&](const std::string& m) {
    std::string t;
    for (const char c : m) {
      const char k = (u8)c <= 32 ? ' ' : c;
      if (k != ' ' || (!t.empty() && t.back() != ' ')) {
        t += k;
      }
    }
    if (const size_t f = t.find("ob mission has failed"); f != std::string::npos) {
      int id = 0;
      const size_t a = t.find("ID#");
      if (((a != std::string::npos && a < f && std::sscanf(t.c_str() + a, "ID#%d", &id) == 1) || std::sscanf(t.c_str(), "(-%*c%d)", &id) == 1) && id >= 1 && id <= uVPAData::NUM_SHIPS && std::find(robFails.begin(), robFails.end(), (i16)id) == robFails.end()) {
        robFails.push_back((i16)id);
      }
      return false;
    }
    const size_t p = t.find("We have robbed the ship");
    const size_t a = t.find("ID#"), b = p == std::string::npos ? p : t.find("ID#", p);
    int robber = 0, victim = 0;
    if (b == std::string::npos || a >= p || std::sscanf(t.c_str() + a, "ID#%d", &robber) != 1 || std::sscanf(t.c_str() + b, "ID#%d", &victim) != 1 || robber < 1 || robber > uVPAData::NUM_SHIPS || victim < 1 || victim > uVPAData::NUM_SHIPS) {
      return false;
    }
    const i32 both = std::max(RobAmount(t, "fuel and cargo"), RobAmount(t, "cargo and fuel"));
    robs.push_back({(i16)robber, (i16)victim, both >= 0 ? -1 : RobAmount(t, "fuel"), both >= 0 ? -1 : RobAmount(t, "cargo"), both});
    return false;
  });
  std::stable_sort(robs.begin(), robs.end(), [](const RobRec& a, const RobRec& b) { return a.robber != b.robber ? a.robber < b.robber : a.victim < b.victim; });
}

// Who is robbed has nothing left if the robber had room: planets.nu, THost, PHost: fuel until the tank is full, then the cargo until the
// hold is full; victims by their number.  Torpedoes and fighters always stay aboard
Robbed RobbedShip(i16 ship) {
  Robbed r{false, false, false, -1};
  if (uVPAData::v.TTurn == nullptr || uVPAData::v.TTurn->data == nullptr || uVPAData::v.turn != uVPAData::c.today) {
    return r;
  }
  uVPAData::TRec* old = uVPAData::v.TTurn->prev;
  if (old != nullptr && old->data == nullptr) {
    uVPAData::LoadTurnData(old);
  }
  for (size_t i = 0; i < robs.size(); i++) {
    if (robs[i].victim != ship) {
      continue;
    }
    r.is = true;
    if (robs[i].fuel >= 0) {
      r.fuel = std::max<i32>(r.fuel, 0) + robs[i].fuel;
    }
    const i16 k = robs[i].robber;
    const uVPAData::SRec* s = old != nullptr && old->data != nullptr && old->turn == uVPAData::c.today - 1 ? old->data->ship[k] : nullptr;
    if (s == nullptr || s->when != old->turn || s->owner != uVPAData::v.player || s->hull < 1 || s->hull > uVPAData::NUM_HULLS || s->fuel < 0) {
      continue;
    }
    // as it was sent to the host, and all it took up to this victim
    i32 fuel = s->fuel, cargo = std::max<i32>(s->T, 0) + std::max<i32>(s->D, 0) + std::max<i32>(s->M, 0) + std::max<i32>(s->Sup, 0) + std::max<i32>(s->colonists, 0) + std::max<i32>(s->TFnum, 0);
    Bool known = true;
    for (size_t j = 0; j <= i; j++) {
      if (robs[j].robber == k) {
        known = known && robs[j].fuel >= 0;
        fuel += std::max<i32>(robs[j].fuel, 0);
        cargo += std::max<i32>(robs[j].cargo, 0);
      }
    }
    if (known) {
      r.noFuel = r.noFuel || fuel < uVPAData::v.Hulls[s->hull].fuel;
      r.noCargo = r.noCargo || cargo < uVPAData::v.Hulls[s->hull].cargo;
    }
  }
  return r;
}

// ---------------------------------------------------------------- 1.0.51: what the messages behind a marker say
// one kept message as one line of text; k = MapMark.bind: today by VPA64MSGn.DAT in MDATAn.DAT, older turns in the data base
static std::string KeptMessage(i16 k) {
  const uVPAData::TurnData* d = rt::nn(uVPAData::v.TTurn)->data;
  rt::File f;
  i32 at = 0;
  if (k < 1) {
    return "";
  }
  if (uVPAData::c.DFiles && uVPAData::v.turn == uVPAData::c.today) {
    if (!uVPAData::OpenRW(f, rt::PStr<24>(rt::cat(rt::lit("VPA64MSG"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::No)) {
      return "";
    }
    const i32 p = (i32)uMessages::c.nmsg[uMessages::m_In] * 4 + (k - 1) * 2;
    i16 n = 0;
    if (p + 2 <= rt::filesize(f)) {
      rt::seek(f, p);
      rt::blockread(f, &n, 2);
    }
    uVPAData::CloseData(f);
    k = n;
    if (k < 1 || k > uMessages::c.nmsg[uMessages::m_In] || !uVPAData::OpenRW(f, rt::PStr<24>(rt::cat(rt::lit("MDATA"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::No)) {
      return "";
    }
  } else {
    if (d == nullptr || k > d->inum || !uVPAData::OpenRW(f, uVPAData::v.dbname, uAuxF::No)) {
      return "";
    }
    at = d->ipos;
  }
  static uMessages::Msg m;
  uMessages::ReadMessage(f, k, m, at, uAuxF::Yes);
  uVPAData::CloseData(f);
  std::string t;
  for (i16 i = 1; i <= m.lines; i++) {
    for (i16 j = 1; j <= m.text[i].len; j++) {
      const char c_ = m.text[i][j];
      if (c_ != ' ') {
        t += c_;
      } else if (!t.empty() && t.back() != ' ') {
        t += ' ';
      }
    }
    if (!t.empty() && t.back() != ' ') {
      t += ' ';
    }
  }
  while (!t.empty() && t.back() == ' ') {
    t.pop_back();
  }
  return t;
}

static bool Has(const std::string& t, const char* what) {
  return std::search(t.begin(), t.end(), what, what + std::char_traits<char>::length(what), [](char a, char b) { return std::tolower((u8)a) == b; }) != t.end();
}

// colonists that die without an enemy: 1 too hot, 2 too cold, 3 another reason, 0 no such message
static int Dying(const std::string& t, std::string& say) {
  static const std::regex dead(R"((\d+) clans? (?:have |has )?(?:died|been eaten|starved))", std::regex::icase), left(R"((\d+) clans? (?:have |has )?survived)", std::regex::icase),
      temp(R"(temperature is:? ?(-?\d+))", std::regex::icase), foe(R"(massacred|combat|attack|assault)", std::regex::icase);
  std::smatch m;
  if (std::regex_search(t, foe) || !std::regex_search(t, m, dead)) {
    return 0;
  }
  const std::string n = m[1];
  int why = 3;
  say = "Colonists are dying";
  if (std::regex_search(t, m, temp)) {
    const int c_ = std::atoi(m[1].str().c_str());
    why = c_ >= 50 ? 1 : 2;
    say = std::string(why == 1 ? "Too hot, " : "Too cold, ") + m[1].str() + " C";
  } else if (Has(t, "no atmosphere")) {
    say = "No atmosphere";
  } else if (Has(t, "overpopul")) {
    say = "Overpopulation";
  } else if (Has(t, "morph")) {
    say = "Amorphous natives";
  }
  say += ": " + n + (n == "1" ? " clan died" : " clans died");
  if (std::regex_search(t, m, left)) {
    say += ", " + m[1].str() + " left";
  }
  if (Has(t, "eating supplies")) {
    say += ", eating supplies";
  }
  return why;
}

// markers of the host for the same place and kind are one: the first of them stands for all
static Bool SameMark(const uVPAData::MapMark& a, const uVPAData::MapMark& b) {
  return a.mtype == b.mtype && a.bind > 0 && b.bind > 0 && a.x == b.x && a.y == b.y && (a.mtype == uVPAData::mrkCross || a.mtype == uVPAData::mrkSkull || (a.mtype == uVPAData::mrkFlag && a.color == uptcgraph::LightRed && b.color == a.color)) && a.text == 0 && b.text == 0;
}

Bool MarkRepeated(i16 k) {
  const auto& d = *rt::nn(rt::nn(uVPAData::v.TTurn)->data);
  if (k < 2 || k > d.nmark || (*d.mark)[k].bind <= 0) {
    return false;
  }
  for (i16 i = 1; i < k; i++) {
    if (SameMark((*d.mark)[i], (*d.mark)[k])) {
      return true;
    }
  }
  return false;
}

// own ships that a tachyon field has found or that failed to rob in this turn at the place of a red flag
static std::vector<i16> DecloakedAt(const uVPAData::MapMark& a) {
  std::vector<i16> v;
  if (a.mtype != uVPAData::mrkFlag || a.color != uptcgraph::LightRed || a.bind < 0 || a.text != 0 || uVPAData::v.turn != uVPAData::c.today) {
    return v;
  }
  std::vector<i16> all = robFails;
  for (const auto& q : decloaked) {
    all.push_back(q.first);
  }
  std::sort(all.begin(), all.end());
  all.erase(std::unique(all.begin(), all.end()), all.end());
  for (const i16 id : all) {
    const uVPAData::SRec* s = uVPAData::v.TTurn->data->ship[id];
    if (s != nullptr && s->x == a.x && s->y == a.y) {
      v.push_back(id);
    }
  }
  return v;
}

// the word in the list of objects
rt::PStr<40> MarkWord(i16 k) {
  const auto& a = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mark)[k];
  const std::vector<i16> v = DecloakedAt(a);
  std::string t = "marker";
  for (const i16 id : v) {
    if (std::find(robFails.begin(), robFails.end(), id) != robFails.end()) {
      t = "ROB FAILED: " + std::to_string(id);
    } else if (t == "marker") {
      t = decloaked[id].empty() ? "decloaked" : "decloaked: " + decloaked[id];
    }
  }
  return rt::PStr<40>(rt::SV(t.data(), (i32)t.size()));
}

// the main thing of all messages behind a marker, a line for each event
std::vector<std::string> MarkSays(i16 k) {
  std::vector<std::string> v;
  const auto& d = *rt::nn(rt::nn(uVPAData::v.TTurn)->data);
  if (k < 1 || k > d.nmark) {
    return v;
  }
  if ((*d.mark)[k].bind <= 0) {
    for (const i16 id : DecloakedAt((*d.mark)[k])) {
      if (decloaked.count(id)) {
        v.push_back("Ship #" + std::to_string(id) + " decloaked by " + (decloaked[id].empty() ? "a tachyon field" : decloaked[id]));
      }
      if (std::find(robFails.begin(), robFails.end(), id) != robFails.end()) {
        v.push_back("Ship #" + std::to_string(id) + ": ROB FAILED");
      }
    }
    return v;
  }
  struct Lost { std::string name, say; bool used; };
  std::vector<Lost> booms;                                 // the plain "explosion detected" messages
  std::vector<std::pair<std::string, std::string>> gone;   // name of the lost ship, line
  std::vector<std::string> rest;
  static const std::regex won(R"(Command (.+?) ID ?# ?(\d+) has destroyed the (.+?) ship (.+?) ID ?# ?(\d+))"), lost(R"(Command (.+?) ID ?# ?(\d+) has been destroyed by the (.+?) ID ?# ?(\d+)(?: an? (.+?) starship)?)"),
      boom(R"(explosion detected at \(.*?\) the name of the ship was: (.+)$)"), mine(R"(ID ?# ?\d+ (.+?) ID ?# ?(\d+) has struck a mine! Damage is at: ?(\d+))"),
      head(R"(^.*?>>> ?(?:From: )?(?:Fleet Command )?)"), place(R"( ?(?:Location: ?)?(?:AT: ?)?\( ?\d+ ?, ?\d+ ?\)\.?)", std::regex::icase);
  const auto same = [](const std::string& a, const std::string& b) {
    const size_t n = std::min({a.size(), b.size(), (size_t)20});
    return n > 0 && a.compare(0, n, b, 0, n) == 0;
  };
  for (i16 i = 1; i <= d.nmark; i++) {
    if (i != k && !SameMark((*d.mark)[i], (*d.mark)[k])) {
      continue;
    }
    const std::string t = KeptMessage((*d.mark)[i].bind);
    std::string say;
    std::smatch m;
    if (t.empty()) {
      continue;
    }
    static const std::regex tachyon(R"(From:? (.+?) ID ?# ?(\d+):? We have been detected by an? (.+?)(?: class ship)?\..*tachyon field)");
    if (std::regex_search(t, m, tachyon)) {
      std::string ship = m[1];
      if (const size_t q = ship.rfind("From "); q != std::string::npos) {
        ship.erase(0, q + 5);
      }
      rest.push_back(ship + " #" + m[2].str() + " decloaked by " + m[3].str());
    } else if (static const std::regex norob(R"(From:? (.+?) ID ?# ?(\d+).*ob mission has failed)"); std::regex_search(t, m, norob)) {      // 1.0.52
      rest.push_back(m[1].str() + " #" + m[2].str() + ": ROB FAILED");
    } else if (Dying(t, say) != 0) {
      rest.push_back(say);
    } else if (std::regex_search(t, m, won)) {
      gone.push_back({m[4], m[4].str() + " #" + m[5].str() + " (" + m[3].str() + ") destroyed by " + m[1].str() + " #" + m[2].str()});
    } else if (std::regex_search(t, m, lost)) {
      gone.push_back({m[1], m[1].str() + " #" + m[2].str() + " destroyed by " + m[3].str() + " #" + m[4].str() + (m[5].matched ? " (" + m[5].str() + ")" : "")});
    } else if (std::regex_search(t, m, boom)) {
      booms.push_back({m[1], m[1].str() + " exploded", false});
    } else if (std::regex_search(t, m, mine)) {
      const bool dead = std::atoi(m[3].str().c_str()) >= 100;
      const std::string ship = m[1].str() + " #" + m[2].str();
      if (dead) {
        gone.push_back({m[1], ship + " destroyed by a mine"});
      } else {
        rest.push_back(ship + " hit a mine, damage " + m[3].str());
      }
    } else {
      rest.push_back(std::regex_replace(std::regex_replace(t, head, "", std::regex_constants::format_first_only), place, ""));
    }
  }
  for (const auto& g : gone) {
    v.push_back(g.second);
    for (auto& b : booms) {
      if (!b.used && same(b.name, g.first)) {
        b.used = true;
        break;
      }
    }
  }
  for (const auto& b : booms) {
    if (!b.used) {
      v.push_back(b.say);
    }
  }
  v.insert(v.end(), rest.begin(), rest.end());
  return v;
}

// colonists that die get a skull (red too hot, blue too cold, yellow else); the cross is for explosions.  Before each map, when
// the turn that is looked at has changed: older turns were read by versions without it
void SkullMarks() {
  static std::pair<i16, const void*> done;
  uVPAData::TRec* t = uVPAData::v.TTurn;
  if (t == nullptr || t->data == nullptr || uVPAData::v.SimActive || done == std::pair<i16, const void*>(t->turn, t->data)) {
    return;
  }
  done = {t->turn, t->data};
  for (i16 i = 1; i <= t->data->nmark; i++) {
    auto& a = (*t->data->mark)[i];
    std::string say;
    if (a.bind <= 0 || (a.mtype != uVPAData::mrkCross && a.mtype != uVPAData::mrkFlag)) {
      continue;
    }
    if (const int why = Dying(KeptMessage(a.bind), say); why != 0) {
      a.mtype = uVPAData::mrkSkull;
      a.color = why == 1 ? uptcgraph::LightRed : why == 2 ? uptcgraph::LightBlue : uptcgraph::Yellow;
      if (t == uVPAData::c.TEnd) {
        uVPAData::c.DataChg = uAuxF::Yes;
      }
    }
  }
}

// 1.0.51: what the own ship has robbed in this turn: one line for each victim that lost something, "!" first = the mission failed.
// The host tells of victims with nothing aboard too (0 KT), and a robber can fail at one ship and rob the next
std::vector<std::string> RobResult(i16 ship, size_t rows) {
  std::vector<std::string> v;
  if (uVPAData::v.turn != uVPAData::c.today || uVPAData::v.SimActive || rows == 0) {
    return v;
  }
  const auto load = [](i32 fuel, i32 cargo, i32 both) {
    std::string t = fuel > 0 ? std::to_string(fuel) + " Ne" : "";
    if (cargo > 0) {
      t += (t.empty() ? "" : ", ") + std::to_string(cargo) + " cargo";
    }
    if (both > 0) {
      t += (t.empty() ? "" : ", ") + std::to_string(both) + " kt";
    }
    return t;
  };
  const Bool failed = std::find(robFails.begin(), robFails.end(), ship) != robFails.end();
  i32 fuel = 0, cargo = 0, both = 0;
  Bool any = false;
  for (const auto& q : robs) {
    if (q.robber == ship) {
      any = true;
      if (const std::string t = load(q.fuel, q.cargo, q.both); !t.empty()) {
        v.push_back("Robbed " + std::to_string(q.victim) + ": " + t);
        fuel += std::max<i32>(q.fuel, 0);
        cargo += std::max<i32>(q.cargo, 0);
        both += std::max<i32>(q.both, 0);
      }
    }
  }
  const size_t left = rows - (failed && rows > 1 ? 1 : 0);
  if (v.size() > left) {
    v = {"Robbed " + std::to_string(v.size()) + ": " + load(fuel, cargo, both)};
  }
  if (failed && rows == 1) {
    v = {v.empty() ? "!ROB FAILED: took nothing" : "!ROB FAILED at one ship"};
  } else if (failed) {
    v.insert(v.begin(), v.empty() ? "!ROB FAILED: took nothing" : "!ROB FAILED at one ship");
  } else if (v.empty() && any) {
    v.push_back("Robbed: nothing was aboard");
  }
  return v;
}

// 1.0.51: the own ship that should have robbed this foreign one and failed, 0 = none: both were at one place before the turn
i16 RobFailedAt(i16 ship) {
  uVPAData::TRec* old = uVPAData::v.TTurn == nullptr ? nullptr : uVPAData::v.TTurn->prev;
  if (robFails.empty() || uVPAData::v.turn != uVPAData::c.today || old == nullptr || old->turn != uVPAData::c.today - 1) {
    return 0;
  }
  if (old->data == nullptr) {
    uVPAData::LoadTurnData(old);
  }
  const uVPAData::SRec* v = old->data == nullptr ? nullptr : old->data->ship[ship];
  if (v == nullptr || v->when != old->turn) {
    return 0;
  }
  for (const i16 k : robFails) {
    const uVPAData::SRec* o = old->data->ship[k];
    if (o != nullptr && o->when == old->turn && o->x == v->x && o->y == v->y) {
      return k;
    }
  }
  return 0;
}

void DecloakedShips() {
  decloaked.clear();
  robs.clear();
  robFails.clear();
  if (!uVPAData::c.DFiles || uVPAData::v.TTurn == nullptr || uVPAData::v.TTurn->data == nullptr) {
    return;
  }
  ForMessages([&](const std::string& m) {
    std::string t;                                         // in one line: c2nu wraps the text where it likes
    for (const char c : m) {
      const char k = (u8)c <= 32 ? ' ' : c;
      if (k != ' ' || (!t.empty() && t.back() != ' ')) {
        t += k;
      }
    }
    int id = 0;
    if (std::sscanf(t.c_str(), "(-s%d)", &id) != 1 || id < 1 || id > uVPAData::NUM_SHIPS || t.find("tachyon field") == std::string::npos || t.find("cloaking device has failed") == std::string::npos || decloaked.count((i16)id)) {
      return false;
    }
    std::string by;
    if (size_t p = t.find("detected by a"); p != std::string::npos && (p = t.find(' ', p + 12)) != std::string::npos) {      // a, an
      size_t e = t.find(" class", p + 1);
      if (e == std::string::npos) {
        e = t.find('.', p + 1);
      }
      if (e != std::string::npos && e > p + 1) {
        by = t.substr(p + 1, e - p - 1);
      }
    }
    decloaked[(i16)id] = by;
    return false;
  });
  RobbedShips();
  if (uVPAData::v.Addon.NU) {
    return;
  }
  // PHost: UTIL.DAT, record 35 = cloak failure (ship, reason; 5 = tachyon pulse), 36 = who has done it (to the owner of the ship since 3.5c)
  rt::File f;
  if (!uVPAData::OpenRW(f, rt::PStr<24>(rt::cat(rt::lit("UTIL"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::No)) {
    return;
  }
  std::string b((size_t)rt::filesize(f), 0);
  rt::blockread(f, b.data(), (i32)b.size());
  uVPAData::CloseData(f);
  const auto word = [&](size_t p) { return (i16)((u8)b[p] | (u8)b[p + 1] << 8); };
  std::map<i16, std::string> e;
  for (size_t p = 0; p + 4 <= b.size();) {
    const i16 type = word(p);
    const size_t n = (u16)word(p + 2), d = p + 4;
    if (d + n > b.size()) {
      break;
    }
    if (type == 13 && n >= 20 && word(d + 18) != uVPAData::c.today) {      // of another turn
      return;
    }
    if (type == 35 && n >= 4 && word(d + 2) == 5) {
      e.try_emplace(word(d));
    } else if (type == 36 && n >= 12) {                                    // 14 bytes since 3.5c: before or after the movement
      const i16 by = word(d + (n >= 14 ? 10 : 8));
      std::string& name = e[word(d)];
      const uVPAData::SRec* s = by >= 1 && by <= uVPAData::NUM_SHIPS ? uVPAData::v.TTurn->data->ship[by] : nullptr;
      if (s != nullptr && s->hull >= 1 && s->hull <= uVPAData::NUM_HULLS) {
        const rt::PStr<40> h = rt::PStr<40>(rt::sv(uVPAData::v.Hulls[s->hull].name));
        std::string t;
        for (int i = 1; i <= h.len; i++) {
          t += (char)(i == 1 || h[i - 1] == ' ' ? std::toupper((u8)h[i]) : std::tolower((u8)h[i]));
        }
        name = t.substr(0, t.find(" Class"));
      } else if (name.empty()) {
        name = "Loki";
      }
    }
    p = d + n;
  }
  for (const auto& [id, by] : e) {
    if (id >= 1 && id <= uVPAData::NUM_SHIPS && !decloaked.count(id)) {
      decloaked[id] = by;
    }
  }
}

// a red flag where an own ship was found or failed to rob.  Turns read by this version have it from VPA64.MSG, with the message behind it
void RedFlags() {
  if (uVPAData::v.TTurn == nullptr || uVPAData::v.TTurn != uVPAData::c.TEnd || uVPAData::v.TTurn->data == nullptr) {
    return;
  }
  uVPAData::TurnData& w = *uVPAData::v.TTurn->data;
  std::vector<i16> all = robFails;
  for (const auto& q : decloaked) {
    all.push_back(q.first);
  }
  for (const i16 id : all) {
    const uVPAData::SRec* s = w.ship[id];
    if (s == nullptr || s->x <= 0 || s->y <= 0) {
      continue;
    }
    bool there = false;
    for (i16 i = 1; i <= w.nmark; i++) {
      const auto& a = (*w.mark)[i];
      there |= a.mtype == uVPAData::mrkFlag && a.color == uptcgraph::LightRed && a.bind >= 0 && a.text == 0 && a.x == s->x && a.y == s->y;
    }
    if (!there) {
      uVPAData::MapMark a;
      std::memset((void*)&a, 0, sizeof a);
      a.mtype = uVPAData::mrkFlag;
      a.color = uptcgraph::LightRed;
      a.x = s->x;
      a.y = s->y;
      uVPAData::CreateMark(a);
      uVPAData::c.DataChg = uAuxF::Yes;
    }
  }
}

rt::PStr<40> DecloakedBy(i16 ship) {
  rt::PStr<40> r;
  r.len = 0;
  if (const auto q = decloaked.find(ship); q != decloaked.end()) {
    const std::string s = q->second.empty() ? "Decloaked" : "Decloaked by " + q->second;
    for (size_t i = 0; i < s.size() && i < 40; i++) {
      rt::sassign(r, rt::cat(rt::sv(r), rt::chs((Char)s[i])));
    }
  }
  return r;
}

void CombatShips() {
  const i16 today = uVPAData::c.today;
  if (!uVPAData::v.Addon.NU || !uVPAData::c.DFiles || uVPAData::v.TTurn == nullptr || uVPAData::v.TTurn->data == nullptr || uMessages::c.nmsg[uMessages::m_VCR] <= 0) {
    return;
  }
  struct End { uVPAData::VCRData_dd_e d; i32 nu; i16 shield, x, y; };
  std::map<i16, End> e;
  uVPAData::TurnData& w = *uVPAData::v.TTurn->data;
  uMessages::pv.nm[uMessages::m_VCR] = uMessages::c.nmsg[uMessages::m_VCR];
  for (i16 n = 1; n <= uMessages::pv.nm[uMessages::m_VCR]; n++) {
    uVPAData::VCRData r;
    uMessages::GetVCR(n, r);
    uVPAData::VCRData q = r;
    for (int k = 0; k < 2; k++) {
      q.dd[k].race = uVPAData::c.Race[q.dd[k].race];
    }
    uMessages::NuVcrRules(n, q);
    uTCombat::Combat(q, uAuxF::No, 9, uAuxF::Off, uAuxF::No);       // to its end, as the message list does
    uTCombat::NuCombatDefaults();
    i16 x = -1, y = -1;
    if (r.planet != 0 && r.dd[1].id >= 1 && r.dd[1].id <= uVPAData::NUM_PLANETS) {
      x = w.xyplan[r.dd[1].id][1];
      y = w.xyplan[r.dd[1].id][2];
    }
    for (int k = 0; k < (r.planet != 0 ? 1 : 2); k++) {
      const i16 id = r.dd[k].id;
      if (id < 1 || id > uVPAData::NUM_SHIPS) {
        continue;
      }
      if (q.dd[k].pic == uTCombat::ExplPic || q.dd[k].pic == uTCombat::SurrPic) {
        e.erase(id);
        continue;
      }
      if (r.dd[k].race == uVPAData::v.player || r.dd[k].race < 1 || r.dd[k].race > 12) {
        continue;
      }
      End z = {q.dd[k], n <= uNuGame::v.NuVcrN ? uNuGame::v.NuVcrHull[n][k] : 0, q.shld[k], x, y};
      z.d.race = r.dd[k].race;
      z.d.name = r.dd[k].name;
      const uVPAData::SRec* o = k == 1 || r.planet == 0 ? w.ship[r.dd[1 - k].id] : nullptr;      // our ship lived: it stands there
      if (z.x < 0 && o != nullptr && o->owner == uVPAData::v.player && o->when == today) {
        z.x = o->x;
        z.y = o->y;
      }
      if (z.x < 0 && e.count(id)) {
        z.x = e[id].x;
        z.y = e[id].y;
      }
      e[id] = z;
    }
  }
  for (auto& [id, z] : e) {
    uVPAData::SRec* s = w.ship[id];
    const Bool seen = s != nullptr && s->when == today && s->tow_ship != uMessages::ASSUMED;
    if (seen && (s->owner == uVPAData::v.player || uVPAData::c.IsData[s->owner] || s->owner != z.d.race)) {
      continue;
    }
    i16 hull = -1;
    for (i16 k = 1; k <= uVPAData::NUM_HULLS && hull < 0; k++) {
      if (z.nu > 0 && uNuGame::NuHullOf(k) == z.nu) {
        hull = k;
      }
    }
    if (!seen && ((z.x < 0 && !MessagePlace(id, z.x, z.y)) || hull < 0)) {
      continue;
    }
    uVPAData::SRec h;
    if (seen) {
      h = *s;
    } else {
      rt::fill(&h, (int)sizeof(h), 255);
      if (s != nullptr && s->owner == z.d.race && (s->hull == hull || s->hull == -1)) {      // what was known before, as for a target
        h.El = s->El;
        h.px1 = s->when == today ? s->px1 : s->when == today - 1 ? s->x : -1;
        h.py1 = s->when == today ? s->py1 : s->when == today - 1 ? s->y : -1;
        h.px2 = s->when == today ? s->px2 : s->when == today - 1 ? s->px1 : -1;
        h.py2 = s->when == today ? s->py2 : s->when == today - 1 ? s->py1 : -1;
      }
      h.when = today;
      h.owner = z.d.race;
      h.hull = hull;
      h.x = z.x;
      h.y = z.y;
      h.warp = 0;
      h.ship_id = id;
      h.mission = -1;
      h.enemy = -1;
      h.tow_ship = uMessages::ASSUMED;
      h.name = z.d.name;
    }
    h.weapons = z.d.weaps;
    h.Wl = z.d.weaps > 0 ? z.d.wl : 0;
    h.bays = z.d.bays;
    h.launchers = z.d.launs;
    h.Tl = z.d.launs > 0 ? z.d.tl : 0;
    h.TFnum = z.d.bays > 0 || z.d.launs > 0 ? z.d.tfn : 0;
    h.damage = z.d.dam;
    h.crew = z.d.crew;
    if (s == nullptr) {
      uVPAData::CheckMem((int)sizeof(uVPAData::SRec));
      rt::new_(w.ship[id]);
      s = w.ship[id];
    } else if (!uAuxF::Diff((void*)&h, (void*)s, (int)sizeof(h))) {
      continue;
    }
    *s = h;
    uVPAData::c.DataChg = uAuxF::Yes;
  }
}

struct GetVCRMessage_F {
  u16 n;
  uMessages::Msg& m;
  uVPAData::VCRData vcr;
  uVPAData::LRtype lr;
  rt::PStr<11> s;
  i16 i;
  rt::Arr<i16,1,2> oo;
  uPHostM::TBattleResult* pres;
  void VTLine(u8 i, uVPAData::LRtype lr, rt::PStr<20> s) {
    uStrF::RPad(rt::as<rt::PStr<255>>(s), 18);
    rt::as<u8>(s) = 18;
    if (lr == uVPAData::Left) {
      rt::sassign(m.text[i], rt::cat(rt::sv(s), rt::lit("    ")));
    } else {
      rt::sassign(m.text[i], rt::cat(rt::sv(m.text[i]), rt::sv(s)));
    }
  }
  void VTResult(u8 i, uVPAData::LRtype lr, i16 result) {
    if (result == 1) {
      VTLine(i, lr, rt::PStr<20>(rt::lit("/Captured/")));
    } else if (result == 2) {
      VTLine(i, lr, rt::PStr<20>(rt::lit("/Destroyed/")));
    } else {
      VTLine(i, lr, rt::PStr<20>(rt::lit("")));
    }
  }
  void run() {
    uMessages::GetVCR(n, vcr);
    {
      for (rt::Up f35(lr, uVPAData::Left, uVPAData::Right); f35.go; f35.next()) {
        VTLine(1, lr, rt::PStr<20>(rt::sv(uVPAData::v.RaceName[vcr.dd[lr].race])));
        if (lr == uVPAData::Left || vcr.planet == 0) {
          rt::sassign(s, rt::lit("ship"));
        } else {
          rt::sassign(s, rt::lit("planet"));
        }
        VTLine(2, lr, rt::PStr<20>(rt::cat(rt::sv(s), rt::lit(" #"), rt::sv(uStrF::NStr0(vcr.dd[lr].id)))));
        VTLine(3, lr, rt::PStr<20>(rt::sv(vcr.dd[lr].name)));
      }
    }
    m.text[1][20] = 'v';
    m.text[1][21] = 's';
    m.lines = 3;
    if (uMessages::pc.pvcr) {
      m.text[4].len = 0;
      rt::sassign(m.text[5], rt::lit("(generated by PHOST)"));
      m.lines = 5;
      pres = (uPHostM::TBattleResult*)uPHostM::GetBattleResult((void*)&vcr);
      if (pres != nullptr) {
        VTResult(5, uVPAData::Left, rt::nn(pres)->u.outcome1);
        VTResult(5, uVPAData::Right, rt::nn(pres)->u.outcome2);
      }
    }
    uMessages::pv.msgvcr = n;
    uMessages::pv.msgobj = 0;
    {
      if (vcr.planet != 0) {
        uMessages::pv.msgobj = vcr.dd[uVPAData::Right].id | uVPAData::LockP;
      } else {
        // 4.1.68: our ship first, then one seen this turn, then any
        for (rt::Down f36(lr, uVPAData::Right, uVPAData::Left); f36.go; f36.next()) {
          if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[vcr.dd[lr].id] != nullptr) {
            uMessages::pv.msgobj = vcr.dd[lr].id | uVPAData::LockS;
          }
        }
        for (rt::Down f37(lr, uVPAData::Right, uVPAData::Left); f37.go; f37.next()) {
          if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[vcr.dd[lr].id] != nullptr && rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[vcr.dd[lr].id])->when == rt::nn(uVPAData::v.TTurn)->turn) {
            uMessages::pv.msgobj = vcr.dd[lr].id | uVPAData::LockS;
          }
        }
        for (rt::Down f38(lr, uVPAData::Right, uVPAData::Left); f38.go; f38.next()) {
          if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[vcr.dd[lr].id] != nullptr && rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[vcr.dd[lr].id])->owner == uVPAData::v.player) {
            uMessages::pv.msgobj = vcr.dd[lr].id | uVPAData::LockS;
          }
        }
      }
    }
    if (rt::ioresult() == 0) {
      ;
    }
    uMessages::DrawMessage(m);
    if (uMessages::pc.pvcr) {
      // 4.1.71: native PHost combat, the record as it is (owner = player)
      uTCombat::CombatPHost(vcr, uAuxF::No, 9, uAuxF::Off, uAuxF::Yes, uPVCRALG::v.VcrFileCaps, !uMessages::pc.pvcrlast, uAuxF::No);
    } else {
      for (rt::Up f39(lr, uVPAData::Left, uVPAData::Right); f39.go; f39.next()) {
        vcr.dd[lr].race = uVPAData::c.Race[vcr.dd[lr].race];
      }
      uMessages::NuVcrRules(n, vcr);
      // 4.1.15
      uTCombat::Combat(vcr, uAuxF::No, 9, uAuxF::Off, uAuxF::Yes);
      uTCombat::NuCombatDefaults();
    }
    if (!uKeyboard::KeyPressed()) {
      m.text[4].len = 0;
      for (rt::Up f40(lr, uVPAData::Left, uVPAData::Right); f40.go; f40.next()) {
        s.len = 0;
        i = vcr.dd[lr].pic;
        if (i == uTCombat::ExplPic) {
          rt::sassign(s, rt::lit("/Destroyed/"));
        } else if (i == uTCombat::SurrPic) {
          rt::sassign(s, rt::lit("/Captured/"));
        }
        VTLine(5, lr, rt::PStr<20>(rt::sv(s)));
      }
      m.lines = 5;
    }
  }
};
void GetVCRMessage(u16 n, uMessages::Msg& m) {
  GetVCRMessage_F f_{n, m};
  f_.run();
}

// 4.1.71: text of a PHost repair report (UTIL.DAT record 56). PHost sends no message for it;
// VPA writes it from the record and the ship of that turn. Taken from VPA-Linux 56d6239,
// (c) 2026 Pablo Romano Gomez (MPL 2.0).
struct GetRptMessage_F {
  u16 n;
  uMessages::Msg& m;
  uVPAData::RepairRec r;
  uVPAData::SRec* sp;
  rt::PStr<40> s;
  void AddL(const rt::PStr<255>& s) {
    if (m.lines < 20) {
      ++m.lines;
      rt::sassign(m.text[m.lines], rt::sv(rt::copy(rt::sv(s), 1, 40)));
    }
  }
  rt::PStr<255> ShipStr(i16 id) {
    uVPAData::SRec* sp1;
    rt::PStr<20> s1;
    rt::PStr<255> ShipStr_r;
    sp1 = nullptr;
    if (id >= 1 && id <= uVPAData::NUM_SHIPS) {
      sp1 = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[id];
    }
    if (sp1 != nullptr) {
      rt::sassign(s1, rt::sv(rt::nn(sp1)->name));
      rt::sassign(ShipStr_r, rt::cat(rt::sv(uStrF::ITrim(rt::PStr<255>(rt::sv(s1)))), rt::lit(" #"), rt::sv(uStrF::NStr(id))));
    } else {
      rt::sassign(ShipStr_r, rt::cat(rt::lit("ship #"), rt::sv(uStrF::NStr(id))));
    }
    return ShipStr_r;
  }
  rt::PStr<255> PlanStr(i16 id) {
    rt::PStr<20> s1;
    rt::PStr<255> PlanStr_r;
    if (id >= 1 && id <= uVPAData::NUM_PLANETS && uVPAData::v.PlanName != nullptr) {
      rt::sassign(s1, rt::sv((*rt::nn(uVPAData::v.PlanName))[id]));
      rt::sassign(PlanStr_r, rt::cat(rt::sv(uStrF::ITrim(rt::PStr<255>(rt::sv(s1)))), rt::lit(" #"), rt::sv(uStrF::NStr(id))));
    } else {
      rt::sassign(PlanStr_r, rt::cat(rt::lit("planet #"), rt::sv(uStrF::NStr(id))));
    }
    return PlanStr_r;
  }
  void run() {
    m.lines = 0;
    {
      auto& w1 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      if ((w1.repair == nullptr || n < 1) || n > w1.repnum) {
        return;
      }
      r = (*rt::nn(w1.repair))[n];
      sp = w1.ship[r.sid];
    }
    AddL(rt::PStr<255>(rt::lit("<<< Repair Report >>>")));
    AddL(rt::PStr<255>(rt::lit("")));
    if (sp != nullptr) {
      rt::sassign(s, rt::sv(rt::nn(sp)->name));
      AddL(uStrF::ITrim(rt::PStr<255>(rt::sv(s))));
    }
    AddL(rt::cat(rt::lit("ID # "), rt::sv(uStrF::NStr(r.sid))));
    switch (r.reason) {
    case 0: {
      AddL(rt::PStr<255>(rt::lit("Supply repair")));
      break;
    }
    case 1: {
      AddL(rt::PStr<255>(rt::lit("Starbase Fix order")));
      AddL(rt::cat(rt::lit("at "), rt::sv(PlanStr(r.unitid))));
      break;
    }
    case 2: {
      AddL(rt::PStr<255>(rt::lit("Self Repair mission")));
      break;
    }
    case 3: {
      AddL(rt::PStr<255>(rt::lit("Super Refit mission")));
      AddL(rt::cat(rt::lit("at "), rt::sv(PlanStr(r.unitid))));
      break;
    }
    case 4: {
      AddL(rt::PStr<255>(rt::lit("Repair Ship mission")));
      AddL(rt::cat(rt::lit("by "), rt::sv(ShipStr(r.unitid))));
      break;
    }
    default: {
      AddL(rt::cat(rt::lit("Repair (reason "), rt::sv(uStrF::NStr0(r.reason)), rt::lit(")")));
      break;
    }
    }
    if (r.damage > 0) {
      AddL(rt::cat(rt::lit("Damage repaired: "), rt::sv(uStrF::NStr(r.damage)), rt::lit("%")));
    }
    if (r.reason == 0 && r.damage > 0) {
      AddL(rt::cat(rt::lit("Supplies used: "), rt::sv(uStrF::NStr(5 * (i32)r.damage))));
    }
    if (r.crew > 0) {
      AddL(rt::cat(rt::lit("Crew given: "), rt::sv(uStrF::NStr(r.crew))));
    }
    if (sp != nullptr && rt::nn(sp)->damage >= 0) {
      AddL(rt::cat(rt::lit("Damage is now at "), rt::sv(uStrF::NStr0(rt::nn(sp)->damage)), rt::lit("%")));
    }
    AddL(rt::PStr<255>(rt::lit("")));
    AddL(rt::PStr<255>(rt::lit("(written by VPA from UTIL.DAT)")));
    if (sp != nullptr) {
      uMessages::pv.msgobj = r.sid | uVPAData::LockS;
    }
  }
};
void GetRptMessage(u16 n, uMessages::Msg& m) {
  GetRptMessage_F f_{n, m};
  f_.run();
}

void GetMessage(u16 n, uMessages::Msg& m, uMessages::MsgType io) {
  i16 i;
  if (n == 0) {
    return;
  }
  if (n > uMessages::pv.nm[uMessages::c.msgt]) {
    n = uMessages::pv.nm[uMessages::c.msgt];
  }
  uMessages::pv.msgobj = 0;
  uMessages::pv.msgvcr = 0;
  if (io == uMessages::m_VCR) {
    uMessages::GetVCRMessage(n, m);
    uMessages::pv.m_to = 0;
    return;
  }
  if (io == uMessages::m_Rpt) {
    // 4.1.71
    uMessages::GetRptMessage(n, m);
    uMessages::pv.m_to = 0;
    return;
  }
  uMessages::pv.m_to = uMessages::ReadMessage(uMessages::pv.f, n, m, uMessages::pv.offs0, io == uMessages::m_In);
  if (io == uMessages::m_In) {
    if (uMessages::pv.ObjFile) {
      rt::seek(uMessages::pv.g, (i64)uMessages::pv.objoffs + (n - 1) * 4);
      rt::blockread(uMessages::pv.g, &uMessages::pv.msgobj, 2);
      rt::blockread(uMessages::pv.g, &uMessages::pv.msgvcr, 2);
      if (rt::ioresult() == 0) {
        ;
      }
    } else {
      {
        auto& w2 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
        for (rt::Up f41(i, 1, w2.nmark); f41.go; f41.next()) {
          if ((*rt::nn(w2.mark))[i].mtype != uVPAData::mrkNone && (*rt::nn(w2.mark))[i].bind == n) {
            uMessages::pv.msgobj = i | uVPAData::LockA;
            break;
          }
        }
      }
    }
  }
}

i16 CheckObj() {
  i16 i;
  i16 n1;
  i16 n;
  i16 n2;
  i16 CheckObj_r;
  CheckObj_r = 0;
  uMessages::pv.ObjFile = uAuxF::No;
  if (uVPAData::c.DFiles && uVPAData::v.turn == uVPAData::c.today) {
    if (uVPAData::OpenRW(uMessages::pv.g, rt::PStr<24>(rt::cat(rt::lit("VPA64MSG"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::No)) {
      uMessages::pv.ObjFile = uAuxF::Yes;
      uMessages::pv.objoffs = 0;
    }
  } else if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mopos != 0) {
    uVPAData::OpenRW(uMessages::pv.g, uVPAData::v.dbname, uAuxF::Yes);
    uMessages::pv.ObjFile = uAuxF::Yes;
    uMessages::pv.objoffs = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mopos;
  }
  if (uVPAData::c.lock == 0) {
    return CheckObj_r;
  }
  if (uMessages::pv.ObjFile) {
    rt::seek(uMessages::pv.g, uMessages::pv.objoffs);
    for (rt::Up f42(i, 1, uMessages::pv.nm[uMessages::m_In]); f42.go; f42.next()) {
      rt::blockread(uMessages::pv.g, &n, 4);
      if (rt::ioresult() == 0) {
        ;
      }
      if (n == uVPAData::c.lock) {
        CheckObj_r = i;
        return CheckObj_r;
      }
    }
    if (uVPAData::c.ltype == uVPAData::LockA && uVPAData::c.DFiles && uVPAData::v.turn == uVPAData::c.today) {
      i = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mark))[uVPAData::c.lock & uVPAData::LockLo].bind;
      if (i <= 0) {
        return CheckObj_r;
      }
      rt::seek(uMessages::pv.g, uMessages::pv.nm[uMessages::m_In] * 4 + (i - 1) * 2);
      rt::blockread(uMessages::pv.g, &i, 2);
      if (rt::ioresult() == 0) {
        ;
      }
      CheckObj_r = i;
      return CheckObj_r;
    }
  }
  if (uVPAData::c.ltype == uVPAData::LockA) {
    i = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mark))[uVPAData::c.lock & uVPAData::LockLo].bind;
    if (i > 0) {
      CheckObj_r = i;
    }
  }
  return CheckObj_r;
}

void ViewVCR(u16 n) {
  uVPAData::VCRData vcr;
  uVPAData::VCRData vcrp;
  rt::File v_;
  u16 i;
  u16 ii;
  u16 magic;
  i16 a;
  i16 b;
  uVPAData::LRtype lr;
  rt::PStr<79> vs;
  Bool errr;
  if (n > uMessages::pv.nm[uMessages::m_VCR]) {
    return;
  }
  errr = uAuxF::No;
  if (true) {
    // 1.0.51: VcrResultFirst: the last picture at once, Space there plays the fight
    for (Bool atonce = uTCombat::c.ResultFirst;; atonce = uAuxF::No) {
      uMessages::GetVCR(n, vcr);
      uVPAData::UnLockReservedMemory(uVPAData::ReservedMemory);
      uTCombat::TCombatInit(uAuxF::Yes);
      uTCombat::c.AtOnce = atonce;
      uTCombat::c.EndKey = 0;
      if (!uMessages::pc.pvcr) {
        for (rt::Up f43(lr, uVPAData::Left, uVPAData::Right); f43.go; f43.next()) {
          vcr.dd[lr].race = uVPAData::c.Race[vcr.dd[lr].race];
        }
        uMessages::NuVcrRules(n, vcr);
        // 4.1.15
        uTCombat::Combat(vcr, uAuxF::Yes, uVPAData::c.VCSpeed, (uVPAData::c.VCSet & 8) != 0 && !atonce, uAuxF::No);
        uTCombat::NuCombatDefaults();
      } else {
        // 4.1.71: native PHost combat viewer instead of PVCR.EXE
        uTCombat::CombatPHost(vcr, uAuxF::Yes, uVPAData::c.VCSpeed, (uVPAData::c.VCSet & 8) != 0 && !atonce, uAuxF::No, uPVCRALG::v.VcrFileCaps, !uMessages::pc.pvcrlast, uAuxF::No);
      }
      uTCombat::c.AtOnce = uAuxF::No;
      uTCombat::TCombatFinish();
      uVPAData::LockReservedMemory();
      if (!atonce || uTCombat::c.EndKey != 32) {
        break;
      }
    }
  } else {
    // 4.1.71: the old way with PVCR.EXE, no longer used
    uMessages::GetVCR(1, vcrp);
    magic = vcrp.plnpic;
    if (uMessages::pc.pvcrlast) {
      uMessages::GetVCR(uMessages::pv.nm[uMessages::m_VCR], vcrp);
    }
    uVPAData::CloseData(uMessages::pv.f);
    // must close! it is renamed for PVCR
    do {
      // try
      rt::sassign(vs, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VCR"), rt::sv(uVPAData::v.plstr), rt::lit(".")));
      rt::assign(v_, rt::cat(rt::sv(vs), rt::lit("TMP")));
      rt::erase(v_);
      if (rt::ioresult() == 0) {
        ;
      }
      if (uVPAData::c.DFiles) {
        rt::assign(v_, rt::cat(rt::sv(vs), rt::lit("DAT")));
        rt::rename(v_, rt::cat(rt::sv(vs), rt::lit("TMP")));
        if (rt::ioresult() != 0) {
          uScreen::c.TextAttr = uptcgraph::LightRed;
          uScreen::WriteXY(uMessages::PVEX, uMessages::PVEY, rt::cat(rt::lit("Can't rename file "), rt::sv(vs), rt::lit("DAT to *.TMP")));
          errr = uAuxF::Yes;
          break;
        }
      }
      // Construct a temporary VCR file. We must have two copies of the
      // battle: according to pvcr.htm, `pvcr -b 1' plays the first battle.
      // In 3.3e and before, that option is broken; -b 1 means the second
      // one and -b 0 is ignored. This works both for the broken and the
      // good PVCR.  --sr
      rt::assign(v_, rt::cat(rt::sv(vs), rt::lit("DAT")));
      rt::rewrite(v_, 1);
      i = uAuxF::IIF(uMessages::pc.pvcrlast, 3, 2);
      rt::blockwrite(v_, &i, 2);
      vcr.int0 = 48879 - vcr.K0;
      vcr.plnpic = magic;
      // needed by PVCR 4.0+
      rt::blockwrite(v_, &vcr, (int)sizeof(uVPAData::VCRData));
      vcr.int0 = 0;
      vcr.plnpic = 0;
      rt::blockwrite(v_, &vcr, (int)sizeof(uVPAData::VCRData));
      if (uMessages::pc.pvcrlast) {
        rt::blockwrite(v_, &vcrp, (int)sizeof(uVPAData::VCRData));
      }
      rt::blockwrite(v_, &vs[1], 10);
      uVPAData::CloseData(v_);
      uDos::SwapVectors();
      uDos::Exec(rt::PStr<255>(uMessages::PVCR_EXE), rt::cat(rt::lit("-b 1 -p "), rt::sv(uVPAData::v.plstr), rt::lit(" -s "), rt::sv(uVPAData::c.addir)));
      a = uDos::v.DosError;
      b = uDos::v.DosExitCode;
      uDos::SwapVectors();
      rt::erase(v_);
      if (rt::ioresult() != 0) {
        ;
      }
      if (uVPAData::c.DFiles) {
        rt::assign(v_, rt::cat(rt::sv(vs), rt::lit("TMP")));
        rt::rename(v_, rt::cat(rt::sv(vs), rt::lit("DAT")));
        if (rt::ioresult() != 0) {
          ;
        }
      }
      if (a != 0) {
        uScreen::c.TextAttr = uptcgraph::LightRed;
        uScreen::WriteXY(uMessages::PVEX, uMessages::PVEY, rt::cat(rt::lit("Can't run PVCR.EXE (DOS Error "), rt::sv(uStrF::NStr0(a)), rt::lit(")")));
        errr = uAuxF::Yes;
        break;
      }
    } while (!true);
    // finally
    uMessages::OpenMsgFile();
  }
  if (!errr) {
    if (uScreen::c.BadVideoOrMouse) {
      uScreen::PortRestoreCrtMode();
    }
    if (uVPAData::c.customBGI) {
      uScreen::PortSetGraphMode(uVPAData::v.bgiMode);
    } else if (!uVPAData::c.useSVGA) {
      uScreen::PortSetGraphMode(uptcgraph::VGAHi);
    } else {
      uScreen::PortSetGraphMode(uScreen::gmVesa640x480x256);
    }
    uScreen::DrawRightScreen();
    uMessages::DrawMsgScreen();
  }
}

void CheckPVCR() {
  uVPAData::VCRData vcr;
  uDos::SearchRec sr;
  uMessages::MsgType msgt0;
  uMessages::pc.pvcr = uAuxF::No;
  uMessages::pc.pvcrlast = uAuxF::No;
  if (uMessages::pv.nm[uMessages::m_VCR] == 0) {
    return;
  }
  msgt0 = uMessages::c.msgt;
  uMessages::c.msgt = uMessages::m_VCR;
  uMessages::OpenMsgFile();
  uMessages::GetVCR(1, vcr);
  uMessages::pc.pvcr = (u16)(vcr.K0 + vcr.int0) == 48879;
  uPVCRALG::v.VcrFileCaps = 0;
  // 4.1.71: PCC2 rule - the first record holds the capabilities
  if (uMessages::pc.pvcr && ((u16)vcr.plnpic & 32768) != 0) {
    uPVCRALG::v.VcrFileCaps = (u16)vcr.plnpic & 32767;
  }
  if (uMessages::pc.pvcr) {
    if (uMessages::pv.nm[uMessages::m_VCR] > 1) {
      uMessages::GetVCR(uMessages::pv.nm[uMessages::m_VCR], vcr);
      uMessages::pc.pvcrlast = (u16)(vcr.K0 + vcr.int0) == 48879;
    } else {
      uMessages::pc.pvcrlast = false;
    }
    uDos::FindFirst(rt::PStr<255>(uMessages::PVCR_EXE), 33, sr);
    uMessages::pc.pvcrexe = uDos::v.DosError == 0 && sr.Size > 0;
  }
  uVPAData::CloseData(uMessages::pv.f);
  uMessages::c.msgt = msgt0;
}

struct ViewMessages_F {
  u16 chh;
  uMessages::Msg m;
  i16 mx;
  i16 my;
  uMessages::MsgType ii;
  i16 nn;
  i16 mn1;
  Bool killed;
  void NextMsg(Bool with_killed) {
    i16 start;
    if (uMessages::pv.nm1[uMessages::c.msgt] > 0) {
      start = uMessages::c.msgn[uMessages::c.msgt];
      do {
        if (chh == 19200 || chh == 20224) {
          uMessages::c.msgn[uMessages::c.msgt] = uAuxF::IIF(uMessages::c.msgn[uMessages::c.msgt] == 1, uMessages::pv.nm[uMessages::c.msgt], uMessages::c.msgn[uMessages::c.msgt] - 1);
        } else {
          uMessages::c.msgn[uMessages::c.msgt] = uAuxF::IIF(uMessages::c.msgn[uMessages::c.msgt] == uMessages::pv.nm[uMessages::c.msgt], 1, uMessages::c.msgn[uMessages::c.msgt] + 1);
        }
      } while (!((uMessages::c.msgn[uMessages::c.msgt] == start || with_killed) || !uMessages::MessageIsKilled(uMessages::c.msgt, uMessages::c.msgn[uMessages::c.msgt])));
    }
    mn1 = uMessages::c.msgn[uMessages::c.msgt];
  }
  void run() {
    killed = false;
    uScreen::MouseOff();
    uMouse::c.MouseDisabled = true;
    mx = uMouse::v.MouseX;
    my = uMouse::v.MouseY;
    if (uVPAData::c.DFiles && uVPAData::v.turn == uVPAData::c.today) {
      uMessages::pv.nm[uMessages::m_In] = uMessages::c.nmsg[uMessages::m_In];
      uMessages::pv.nm[uMessages::m_Out] = uMessages::c.nmsg[uMessages::m_Out];
      uMessages::pv.nm[uMessages::m_VCR] = uMessages::c.nmsg[uMessages::m_VCR];
    } else {
      uMessages::pv.nm[uMessages::m_In] = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->inum;
      uMessages::pv.nm[uMessages::m_Out] = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->onum;
      uMessages::pv.nm[uMessages::m_VCR] = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->vnum;
    }
    uMessages::pv.nm[uMessages::m_Rpt] = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->repnum;
    // 4.1.71: in memory, for every turn
    rt::move(&uMessages::pv.nm, &uMessages::pv.nm1, 8);
    // if (turn=today) and (PHOSTmn<>0) then dec(nm1[m_Out]);
    uMessages::CheckPVCR();
    if (uMessages::pc.pvcrlast) {
      --uMessages::pv.nm1[uMessages::m_VCR];
    }
    uMessages::DrawMsgScreen();
    for (rt::Up f44(ii, uMessages::m_In, uMessages::m_Rpt); f44.go; f44.next()) {
      if (uMessages::pv.nm1[ii] == 0) {
        uMessages::c.msgn[ii] = 0;
      } else if (uMessages::c.msgn[ii] == 0 || uMessages::c.msgn[ii] > uMessages::pv.nm[ii]) {
        uMessages::c.msgn[ii] = 1;
      }
    }
    if (uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today) {
      uMessages::Find1stOMsg();
    } else {
      uMessages::OpenMsgFile();
    }
    uMessages::GenerateKillfile(-1);
    uMessages::WriteMsgLine(uMessages::m_In);
    nn = uMessages::CheckObj();
    if (nn != 0) {
      uMessages::c.msgt = uMessages::m_In;
      uMessages::c.msgn[uMessages::m_In] = nn;
    }
    if (uMessages::pv.nm1[uMessages::c.msgt] == 0) {
      if (uMessages::pv.nm1[uMessages::m_In] > 0) {
        uMessages::c.msgt = uMessages::m_In;
      } else if (uMessages::pv.nm1[uMessages::m_Out] > 0) {
        uMessages::c.msgt = uMessages::m_Out;
      } else if (uMessages::pv.nm1[uMessages::m_VCR] > 0) {
        uMessages::c.msgt = uMessages::m_VCR;
      } else if (uMessages::pv.nm1[uMessages::m_Rpt] > 0) {
        uMessages::c.msgt = uMessages::m_Rpt;
      } else {
        uMessages::c.msgt = uMessages::m_In;
      }
    }
    uScreen::c.helpscr = 6;
    ii = (uMessages::MsgType)(uMessages::c.msgt + 1);
    chh = 0;
    do {
      mn1 = uMessages::c.msgn[uMessages::c.msgt];
      // if (turn=today) and (msgt=m_Out) and (PHOSTmn<>0) then
      // begin
      // if msgn[m_Out]=PHOSTmn then NextMsg;
      // if mn1>PHOSTmn then dec(mn1);
      // end;
      if (uMessages::c.msgt == uMessages::m_VCR && uMessages::pc.pvcrlast && uMessages::c.msgn[uMessages::m_VCR] == uMessages::pv.nm[uMessages::m_VCR]) {
        NextMsg(true);
      }
      uMessages::DrawMsgMark(uMessages::c.msgt, mn1, uptcgraph::White);
      if (ii != uMessages::c.msgt || nn != uMessages::c.msgn[uMessages::c.msgt]) {
        if (uMessages::pv.nm1[uMessages::c.msgt] > 0) {
          if (ii != uMessages::c.msgt) {
            uVPAData::CloseData(uMessages::pv.f);
            uMessages::OpenMsgFile();
          }
          uMessages::GetMessage(uMessages::c.msgn[uMessages::c.msgt], m, uMessages::c.msgt);
          if (!uKeyboard::KeyPressed()) {
            uMessages::DrawMessage(m);
          }
        }
        ii = uMessages::c.msgt;
        nn = uMessages::c.msgn[uMessages::c.msgt];
      }
      chh = uKeyboard::ReadKey();
      uMessages::DrawMsgMark(uMessages::c.msgt, mn1, 0);
      if (chh == 13) {
        chh = uMessages::pc.CRChar[uMessages::c.msgt];
      }
      if (uMessages::c.msgt == uMessages::m_In && uMessages::pv.m_to != 0 && (chh == 109 && uMessages::pv.msgobj == 0)) {
        chh = 114;
      }
      switch (chh) {
      case 19200: {
        NextMsg((uKeyboard::KbdFlags() & 3) != 0);
        break;
      }
      case 19712: {
        NextMsg((uKeyboard::KbdFlags() & 3) != 0);
        break;
      }
      case 18432: {
        if (uMessages::c.msgt != uMessages::m_In) {
          do {
            uMessages::c.msgt = (uMessages::MsgType)(uMessages::c.msgt - 1);
          } while (!(uMessages::pv.nm1[uMessages::c.msgt] > 0 || uMessages::c.msgt == uMessages::m_In));
          if (uMessages::pv.nm1[uMessages::c.msgt] == 0) {
            uMessages::c.msgt = ii;
          }
        }
        break;
      }
      case 20480: {
        if (uMessages::c.msgt != uMessages::m_Rpt) {
          do {
            uMessages::c.msgt = (uMessages::MsgType)(uMessages::c.msgt + 1);
          } while (!(uMessages::pv.nm1[uMessages::c.msgt] > 0 || uMessages::c.msgt == uMessages::m_Rpt));
          if (uMessages::pv.nm1[uMessages::c.msgt] == 0) {
            uMessages::c.msgt = ii;
          }
        }
        break;
      }
      case 18176: {
        uMessages::c.msgn[uMessages::c.msgt] = 1;
        break;
      }
      case 20224: {
        uMessages::c.msgn[uMessages::c.msgt] = uMessages::pv.nm[uMessages::c.msgt];
        break;
      }
      case 20992: case 102: case 114: case 108: case 110: {
        if (uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today) {
          if (chh == 20992) {
            chh = 110;
          }
          uMessages::NewMessage(m, rt::pos(rt::chs((Char)chh), rt::lit("nfrl")));
          uMessages::WriteMsgLine(uMessages::m_Out);
          ii = (uMessages::MsgType)(uMessages::c.msgt + 1);
        }
        break;
      }
      case 101: {
        if (uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today && uMessages::c.msgt == uMessages::m_Out && uMessages::c.msgn[uMessages::m_Out] > 0) {
          uMessages::ClearKeyArea();
          if (uMessages::EditMessage(m)) {
            uMessages::SaveMessage(uMessages::c.msgn[uMessages::m_Out], m);
          }
          uMessages::WriteMsgLine(uMessages::m_Out);
          ii = (uMessages::MsgType)(uMessages::c.msgt + 1);
        }
        break;
      }
      case 21248: case 100: {
        if (uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today && uMessages::c.msgt == uMessages::m_Out && uMessages::c.msgn[uMessages::m_Out] > 0) {
          uMessages::DeleteMessage(uMessages::c.msgn[uMessages::m_Out]);
          uMessages::WriteMsgLine(uMessages::m_Out);
          ii = (uMessages::MsgType)(uMessages::c.msgt + 1);
        }
        break;
      }
      case 99: {
        if (uVPAData::c.PHOST && !uVPAData::v.Addon.NU) {
          // 4.1.73: the PHost command messages (CMDn.TXT)
          uPHDiplo::PHostCommandList();
          uScreen::c.helpscr = 6;
          uMessages::DrawMsgScreen();
          uMessages::WriteMsgLine(uMessages::m_In);
          ii = (uMessages::MsgType)(uMessages::c.msgt + 1);
        }
        break;
      }
      case 115: {
        if (uMessages::c.msgn[uMessages::c.msgt] > 0) {
          uMessages::FileMessage(m);
          ii = (uMessages::MsgType)(uMessages::c.msgt + 1);
        }
        break;
      }
      case 109: {
        if (uMessages::c.msgn[uMessages::c.msgt] > 0 && uMessages::pv.msgobj != 0) {
          uVPAData::c.lock = uMessages::pv.msgobj;
          uVPAData::v.lbase = nullptr;
          chh = 27;
        }
        break;
      }
      case 118: {
        if (uMessages::c.msgn[uMessages::c.msgt] > 0 && uMessages::pv.msgvcr != 0) {
          // 4.1.71: PHost too
          uMessages::ViewVCR(uMessages::pv.msgvcr);
          ii = (uMessages::MsgType)(uMessages::c.msgt + 1);
        }
        break;
      }
      case 107: {
        if (uMessages::c.msgt == uMessages::m_In && uMessages::c.msgn[uMessages::m_In] > 0) {
          if (uMessages::AddKillfile(uMessages::MessageSubject(m))) {
            killed = true;
            uMessages::GenerateKillfile(1);
            uMessages::WriteMsgLine(uMessages::m_In);
            uMessages::DrawMessage(m);
          }
        }
        break;
      }
      case 117: {
        if (uMessages::c.msgt == uMessages::m_In && uMessages::c.msgn[uMessages::m_In] > 0) {
          if (uMessages::RemoveKillfile(uMessages::MessageSubject(m))) {
            killed = true;
            uMessages::GenerateKillfile(0);
            uMessages::WriteMsgLine(uMessages::m_In);
            uMessages::DrawMessage(m);
          }
        }
        break;
      }
      case 15104: {
        uScreen::Help();
        uMessages::DrawMsgScreen();
        ii = (uMessages::MsgType)(uMessages::c.msgt + 1);
        break;
      }
      }
    } while (!(chh == 27));
    uScreen::c.helpscr = 0;
    uVPAData::CloseData(uMessages::pv.f);
    if (uMessages::pv.ObjFile) {
      uVPAData::CloseData(uMessages::pv.g);
    }
    if (killed) {
      uMessages::WriteKillfile();
    }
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
void ViewMessages() {
  ViewMessages_F f_{};
  f_.run();
}

struct CheckPHOSTMessage_F {
  i16 i;
  uMessages::Msg m;
  rt::PStr<40> s;
  void AddLine(rt::PStr<40> s) {
    ++m.lines;
    rt::sassign(m.text[m.lines], rt::sv(s));
  }
  void run() {
    uMessages::c.msgt = uMessages::m_Out;
    uMessages::Find1stOMsg();
    for (rt::Up f45(i, 1, uMessages::pv.nm[uMessages::m_Out]); f45.go; f45.next()) {
      if (uMessages::ReadMessage(uMessages::pv.f, i, m, 0, uAuxF::No) == uVPAData::v.player && m.lines >= 1) {
        rt::sassign(s, rt::sv(m.text[1]));
        uStrF::Trim(rt::as<rt::PStr<255>>(s));
        if (rt::cmp(rt::sv(rt::copy(rt::sv(s), 1, 10)), rt::sv(uMessages::pc.ClStr)) == 0) {
          uMessages::c.PHOSTmn = i;
          break;
        }
      }
    }
    if (uVPAData::c.RWMode && uMessages::c.PHOSTmn == 0) {
      m.lines = 1;
      rt::sassign(m.text[1], rt::sv(uMessages::pc.ClStr));
      if (uMessages::c.PHOSTget != 0) {
        if ((uMessages::c.PHOSTget & uMessages::PGconfig) != 0) {
          AddLine(rt::PStr<40>(rt::lit("send config")));
        }
        if ((uMessages::c.PHOSTget & uMessages::PGraces) != 0) {
          AddLine(rt::PStr<40>(rt::lit("send racenames")));
        }
        AddLine(rt::PStr<40>(rt::cat(rt::lit("message "), rt::sv(uVPAData::v.plstr))));
        AddLine(rt::PStr<40>(rt::lit("        <<< Message from VPA >>>")));
        AddLine(rt::PStr<40>(rt::lit("")));
        rt::sassign(s, rt::lit("VPA could not find correct "));
        if ((uMessages::c.PHOSTget & uMessages::PGconfig) != 0) {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit("PCONFIG.SRC")));
        } else {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit("RACE.NM")));
        }
        AddLine(s);
        AddLine(rt::PStr<40>(rt::lit("file in the directory of this game.")));
        AddLine(rt::PStr<40>(rt::lit("VPA requested this file to be sent to")));
        AddLine(rt::PStr<40>(rt::cat(rt::lit("you via UTIL"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT. If the request fails"))));
        AddLine(rt::PStr<40>(rt::lit("by some reason, you should obtain this")));
        AddLine(rt::PStr<40>(rt::lit("file from your game host manually and")));
        AddLine(rt::PStr<40>(rt::lit("place it into the game directory")));
        AddLine(rt::PStr<40>(rt::lit("to ensure proper work of VPA.")));
        if (uMessages::c.PHOSTget == 3) {
          AddLine(rt::PStr<40>(rt::lit("The same goes for RACE.NM")));
        }
      }
      uMessages::AddMessage(uVPAData::v.player, m);
      uMessages::c.PHOSTmn = uMessages::c.nmsg[uMessages::m_Out];
    }
    uVPAData::CloseData(uMessages::pv.f);
    uMessages::c.msgt = uMessages::m_In;
  }
};
void CheckPHOSTMessage() {
  CheckPHOSTMessage_F f_{};
  f_.run();
}

void CheckWinPlanMess() {
  i32 ft1;
  i32 ft5;
  rt::File f1;
  rt::File f5;
  i16 i;
  i16 n;
  i16 r;
  i16 k;
  uMessages::WPMsgH wph;
  uMessages::OMsgH oh;
  uMessages::MsgBuf buf;
  i32 hp;
  i32 mp;
  if (uVPAData::OpenRW(f5, rt::PStr<24>(rt::cat(rt::lit("MESS35"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::No)) {
    uMessages::c.WPMess = uAuxF::Yes;
    uDos::GetFTime((void*)&f5, ft5);
    if (uVPAData::OpenRW(f1, rt::PStr<24>(rt::cat(rt::lit("MESS"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::No)) {
      uDos::GetFTime((void*)&f1, ft1);
      uVPAData::CloseData(f1);
    } else {
      ft1 = 0;
    }
    if (ft5 > ft1) {
      rt::rewrite(f1, 1);
      rt::blockread(f5, &n, 2);
      rt::blockwrite(f1, &n, 2);
      if (n > 0) {
        k = 0;
        rt::seek(f5, 19);
        for (rt::Up f46(i, 1, n); f46.go; f46.next()) {
          rt::blockread(f5, &wph, (int)sizeof(uMessages::WPMsgH));
          for (rt::Up f47(r, 1, 12); f47.go; f47.next()) {
            if (wph.races[r] == '1') {
              ++k;
            }
          }
          rt::seek(f5, rt::filepos(f5) + wph.len);
        }
        hp = 2;
        mp = uAuxF::Max(k, 50) * (int)sizeof(uMessages::OMsgH) + 2;
        rt::seek(f5, 19);
        for (rt::Up f48(i, 1, n); f48.go; f48.next()) {
          rt::blockread(f5, &wph, (int)sizeof(uMessages::WPMsgH));
          wph.len = uAuxF::Min(wph.len, (int)sizeof(uMessages::MsgBuf));
          rt::blockread(f5, &buf, wph.len);
          for (rt::Up f49(r, 1, 12); f49.go; f49.next()) {
            if (wph.races[r] == '1') {
              rt::seek(f1, hp);
              oh.offs = (i64)mp + 1;
              oh.len = wph.len;
              oh.fr_ = uVPAData::v.player;
              oh.to_ = r;
              rt::blockwrite(f1, &oh, (int)sizeof(uMessages::OMsgH));
              hp += (int)sizeof(uMessages::OMsgH);
              rt::seek(f1, mp);
              rt::blockwrite(f1, &buf, wph.len);
              mp += wph.len;
            }
          }
        }
        rt::seek(f1, 0);
        rt::blockwrite(f1, &k, 2);
        rt::seek(f5, 0);
        rt::blockwrite(f5, &n, 2);
      }
      uVPAData::CloseData(f1);
    }
    uVPAData::CloseData(f5);
  }
}

void StoreWinPlanMess() {
  i32 ft1;
  i32 ft5;
  rt::File f1;
  rt::File f5;
  i16 i;
  i16 n;
  i16 r;
  i16 k;
  i16 j;
  uMessages::WPMsgH wph;
  uMessages::OMsgH oh;
  uMessages::MsgBuf buf;
  rt::Arr<u8,1,601> wpbuf;
  if (uVPAData::OpenRW(f1, rt::PStr<24>(rt::cat(rt::lit("MESS"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::Yes)) {
    uDos::GetFTime((void*)&f1, ft1);
    if (uVPAData::OpenRW(f5, rt::PStr<24>(rt::cat(rt::lit("MESS35"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::No)) {
      uDos::GetFTime((void*)&f5, ft5);
      if (ft1 > ft5) {
        uVPAData::CloseData(f5);
        rt::writeln(rt::Output, {rt::fs(rt::lit("Storing messages for WinPlan..."))});
        rt::rewrite(f5, 1);
        rt::blockread(f1, &n, 2);
        rt::blockwrite(f5, &n, 2);
        wph.word0 = 12544;
        rt::seek(f5, 19);
        for (rt::Up f50(i, 1, n); f50.go; f50.next()) {
          rt::seek(f1, (i32)(i - 1) * (int)sizeof(uMessages::OMsgH) + 2);
          rt::blockread(f1, &oh, (int)sizeof(uMessages::OMsgH));
          oh.len = uAuxF::Min(oh.len, (int)sizeof(uMessages::MsgBuf));
          if (oh.to_ < 1 || oh.to_ > 12) {
            oh.to_ = 12;
          }
          wph.len = uMessages::WPMax;
          // WinPlan sucks!
          rt::fill(&wph.races, 12, '0');
          wph.races[oh.to_] = '1';
          rt::blockwrite(f5, &wph, (int)sizeof(uMessages::WPMsgH));
          rt::seek(f1, (i64)oh.offs - 1);
          rt::blockread(f1, &buf, oh.len);
          while (oh.len > 0 && buf[oh.len] == 26) {
            --oh.len;
          }
          j = 0;
          for (rt::Up f51(k, 1, oh.len); f51.go; f51.next()) {
            ++j;
            wpbuf[j] = buf[k];
            if (buf[k] == 26 && buf[k + 1] != 23) {
              ++j;
              wpbuf[j] = 23;
            }
            if (j >= uMessages::WPMax) {
              break;
            }
          }
          while (j < uMessages::WPMax) {
            ++j;
            wpbuf[j] = 45;
          }
          rt::blockwrite(f5, &wpbuf, uMessages::WPMax);
        }
        rt::seek(f5, 0);
        rt::blockwrite(f5, &n, 2);
        rt::seek(f1, 0);
        rt::blockwrite(f1, &n, 2);
      }
      uVPAData::CloseData(f5);
    }
    uVPAData::CloseData(f1);
  }
}

void EncodeObject(void* obj, void* buf, u16 len) {
  u16 i;
  for (rt::Up f52(i, 1, len); f52.go; f52.next()) {
    (*(uAuxF::ByteArr*)buf)[2 * i - 1] = ((*(uAuxF::ByteArr*)obj)[i] & 15) + 97;
    (*(uAuxF::ByteArr*)buf)[2 * i] = (i64)((*(uAuxF::ByteArr*)obj)[i] >> 4) + 97;
  }
}

void TransmitObject() {
  i16 mx;
  i16 my;
  uMessages::Msg m;
  i16 i;
  i16 n;
  uMessages::ObjType o;
  u16 size;
  void* op;
  rt::Arr<u16,0,239> buf;
  uVPAData::MapMark a;
  rt::PStr<255> s;
  rt::Arr<u16,1,2> dl;
  if (!uVPAData::c.RWMode || uVPAData::c.lock == 0) {
    return;
  }
  o = uMessages::oPlanet;
  while (o <= uMessages::oMark && uVPAData::c.ltype != uMessages::c.ObjLock[o]) {
    rt::inc(o, 1);
  }
  if (o > uMessages::oMark) {
    return;
  }
  size = uMessages::c.ObjSize[o];
  n = uVPAData::c.lock & uVPAData::LockLo;
  uScreen::MouseOff();
  uMouse::c.MouseDisabled = true;
  mx = uMouse::v.MouseX;
  my = uMouse::v.MouseY;
  uScreen::HalfPage();
  uMessages::DrawMsgRectangle();
  uMessages::ChooseRaces(uMessages::c.msgr, rt::PStr<8>(rt::lit("transmit")));
  i = 1;
  while (i <= 11 && uMessages::c.msgr[i] == uAuxF::No) {
    ++i;
  }
  while (i <= 11) {
    // while, not if
    // if (o=oPlanet) and (lbase<>nil) then o:=oBase;
    rt::sassign(m.text[1], rt::lit("<<< VPA Data Transmission >>>"));
    m.text[2].len = 0;
    rt::sassign(m.text[3], rt::cat(rt::lit("OBJECT: "), rt::sv(uMessages::c.ObjName[o])));
    if (o != uMessages::oMark) {
      rt::sassign(m.text[3], rt::cat(rt::sv(m.text[3]), rt::lit(" "), rt::sv(uStrF::NStr0(n))));
    }
    {
      auto& w3 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      switch (o) {
      case uMessages::oPlanet: {
        op = w3.planet[n];
        break;
      }
      // oBase		: op:=base[n];
      // oShip		: op:=ship[n];
      case uMessages::oMines: {
        op = w3.mines[n];
        break;
      }
      case uMessages::oMark: {
        a = (*rt::nn(w3.mark))[n];
        op = &a;
        break;
      }
      }
      if (op != nullptr) {
        uMessages::EncodeObject((void*)op, (void*)&buf, size);
      } else if (o == uMessages::oPlanet && w3.eplan[n].owner != 0) {
        rt::fill(&buf, 174, 'P');
      } else {
        break;
      }
      if (o == uMessages::oPlanet) {
        uMessages::EncodeObject((void*)&w3.eplan[n], (void*)&buf[(int)sizeof(uVPAData::PRec)], (int)sizeof(uVPAData::EPln));
      }
      if (o == uMessages::oMark) {
        rt::sassign(s, rt::sv(uVPAData::GetMarkText(n)));
        uMessages::EncodeObject((void*)&s, (void*)&buf[(int)sizeof(uVPAData::MapMark)], rt::as<u8>(s) + 1);
        size += rt::as<u8>(s) + 1;
      }
    }
    m.lines = (size - 1) / 20 + 1 + 4;
    for (rt::Up f53(i, 1, m.lines - 4); f53.go; f53.next()) {
      rt::move(&buf[(i - 1) * 20], &m.text[i + 4][1], 40);
      m.text[i + 4][0] = '(';
    }
    m.text[m.lines][0] = (Char)((size * 2 - 1) % 40 + 1);
    dl[1] = size;
    dl[2] = 0;
    for (rt::Up f54(i, 1, dl[1]); f54.go; f54.next()) {
      dl[2] = (i64)(dl[2] << 1) + buf[i - 1];
    }
    rt::sassign(m.text[4], rt::cat(rt::lit("DATA: "), rt::sv(uStrF::NStr0(rt::as<i32>(dl)))));
    n = uVPAData::v.turn;
    uVPAData::v.turn = uVPAData::c.today;
    uMessages::c.msgt = uMessages::m_Out;
    uMessages::Find1stOMsg();
    for (rt::Up f55(i, 1, 11); f55.go; f55.next()) {
      if (uMessages::c.msgr[i]) {
        uMessages::AddMessage(i, m);
      }
    }
    uVPAData::CloseData(uMessages::pv.f);
    uVPAData::v.turn = n;
    break;
  }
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

// added this for ExtFeat
void CloseMessageFile() {
  uVPAData::CloseData(uMessages::pv.f);
}

// 4.1.42: the chat of the diplomacy screen (Alt-D) - a message into the outbox of this turn
void ChatAddOut(u8 race, uMessages::Msg& m) {
  i16 n;
  uMessages::MsgType mt;
  n = uVPAData::v.turn;
  uVPAData::v.turn = uVPAData::c.today;
  mt = uMessages::c.msgt;
  uMessages::c.msgt = uMessages::m_Out;
  uMessages::Find1stOMsg();
  uMessages::AddMessage(race, m);
  uMessages::CloseMessageFile();
  uVPAData::v.turn = n;
  uMessages::c.msgt = mt;
}

i16 ChatOutCount() {
  rt::File g;
  u16 n;
  i16 ChatOutCount_r;
  ChatOutCount_r = 0;
  if (!uVPAData::OpenRW(g, rt::PStr<24>(rt::cat(rt::lit("MESS"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::No)) {
    return ChatOutCount_r;
  }
  n = 0;
  if (rt::filesize(g) >= 2) {
    rt::blockread(g, &n, 2);
  }
  if (rt::ioresult() != 0) {
    n = 0;
  }
  uVPAData::CloseData(g);
  ChatOutCount_r = n;
  return ChatOutCount_r;
}

rt::PStr<255> Trim2(const rt::PStr<255>& a) {
  rt::PStr<255> s;
  rt::PStr<255> Trim2_r;
  rt::sassign(s, rt::sv(a));
  while (!rt::empty(s) && s[1] == ' ') {
    rt::del(s, 1, 1);
  }
  while (!rt::empty(s) && s[s.len] == ' ') {
    rt::del(s, s.len, 1);
  }
  rt::sassign(Trim2_r, rt::sv(s));
  return Trim2_r;
}

// outbox message i as one text: the header lines dropped; a full line goes on with
// the next one, a short line ends a paragraph (" / "); returns the race it goes to
u8 ChatOutRead(i16 i, rt::AStr& txt) {
  rt::File g;
  uMessages::Msg m;
  i16 k;
  i16 a;
  i16 w;
  Bool hard;
  u8 ChatOutRead_r;
  ChatOutRead_r = 0;
  txt = rt::lit("");
  if (!uVPAData::OpenRW(g, rt::PStr<24>(rt::cat(rt::lit("MESS"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::No)) {
    return ChatOutRead_r;
  }
  ChatOutRead_r = uMessages::ReadMessage(g, i, m, 0, uAuxF::No);
  uVPAData::CloseData(g);
  a = 1;
  while (a <= m.lines && (((rt::cmp(rt::sv(uMessages::Trim2(rt::PStr<255>(rt::sv(m.text[a])))), rt::lit("")) == 0 || rt::cmp(rt::sv(rt::copy(rt::sv(uMessages::Trim2(rt::PStr<255>(rt::sv(m.text[a])))), 1, 2)), rt::lit("<<")) == 0) || rt::cmp(rt::sv(rt::upcases(rt::sv(rt::copy(rt::sv(uMessages::Trim2(rt::PStr<255>(rt::sv(m.text[a])))), 1, 5)))), rt::lit("FROM:")) == 0) || rt::cmp(rt::sv(rt::upcases(rt::sv(rt::copy(rt::sv(uMessages::Trim2(rt::PStr<255>(rt::sv(m.text[a])))), 1, 3)))), rt::lit("TO:")) == 0)) {
    ++a;
  }
  hard = uAuxF::No;
  for (rt::Up f56(k, a, m.lines); f56.go; f56.next()) {
    if (rt::empty(m.text[k])) {
      hard = uAuxF::Yes;
      continue;
    }
    if (rt::empty(txt)) {
      txt = rt::sv(m.text[k]);
    } else {
      w = rt::pos(rt::lit(" "), rt::cat(rt::sv(m.text[k]), rt::lit(" "))) - 1;
      if (!hard && m.text[k - 1].len + 1 + w > 40) {
        txt = rt::cata(rt::sv(txt), rt::lit(" "), rt::sv(m.text[k]));
      } else {
        txt = rt::cata(rt::sv(txt), rt::lit(" / "), rt::sv(m.text[k]));
      }
    }
    hard = uAuxF::No;
  }
  return ChatOutRead_r;
}

void init_() {
}

void fini_() {
}
void reset_() {
  rt::reinit(v);
  rt::reinit(c);
  rt::reinit(pv);
  rt::reinit(pc);
}
}}
