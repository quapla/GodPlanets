// Part of GodPlanets. First version translated from vpa64/src/vpa/rst_trn.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include "RST_TRN.h"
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
namespace uRST_TRN {
C_ c;
struct snrec;
struct MakeTRN_omsgh;
struct SendFile_datah;
struct UnpackRST_content;
using narr = rt::Arr<Char,1,20>;
using pnarr = uRST_TRN::narr*;
#pragma pack(push,1)
struct snrec {
  uRST_TRN::narr realname, alias;
};
#pragma pack(pop)
static_assert(sizeof(snrec)==40);
using snames = rt::Arr<uRST_TRN::snrec,1,1000>;
#pragma pack(push,1)
struct MakeTRN_omsgh {
  i32 offs;
  i16 len, fr_, to_;
};
#pragma pack(pop)
static_assert(sizeof(MakeTRN_omsgh)==10);
#pragma pack(push,1)
struct SendFile_datah {
  i16 typ;
  i16 size;
  rt::Arr<Char,1,12> fname;
  u8 flag;
};
#pragma pack(pop)
static_assert(sizeof(SendFile_datah)==17);
#pragma pack(push,1)
struct UnpackRST_content {
  i32 ship, target, pdata, bdata, mdata, shipxy, gen, vcr;
  rt::Arr<Char,1,6> id1;
  rt::Arr<Char,1,2> id2;
  i32 kore, leech, xufo;
  rt::Arr<i32,1,11> extra;
};
#pragma pack(pop)
static_assert(sizeof(UnpackRST_content)==96);
Bool DeScrambleShipNames(i16 race);

struct DeScrambleShipNames_F {
  i16 race;
  rt::File snm;
  rt::File dat;
  rt::PStr<2> plstr;
  uVPAData::SRec h;
  i16 i;
  i16 n;
  i16 sn;
  uRST_TRN::snames* sname;
  void* buf;
  Bool was;
  i16 bi;
  Bool DeScrambleShipNames_r;
  static constexpr int RBlock = 30000;
  Bool ProcessName(uRST_TRN::narr* s) {
    i16 j;
    Bool ProcessName_r;
    ProcessName_r = uAuxF::No;
    for (rt::Up f1(j, 1, sn); f1.go; f1.next()) {
      if (rt::cmp(rt::sv((*rt::nn(sname))[j].alias), rt::sv((*rt::nn(s)))) == 0) {
        (*rt::nn(s)) = (*rt::nn(sname))[j].realname;
        ProcessName_r = uAuxF::Yes;
        DeScrambleShipNames_r = uAuxF::Yes;
        return ProcessName_r;
      }
    }
    return ProcessName_r;
  }
  Bool run() {
    DeScrambleShipNames_r = uAuxF::Yes;
    rt::sassign(plstr, rt::sv(uStrF::NStr(race)));
    if (!uVPAData::OpenRW(snm, rt::PStr<24>(rt::cat(rt::lit("VPA64SNM"), rt::sv(plstr), rt::lit(".DAT"))), uAuxF::No)) {
      return DeScrambleShipNames_r;
    }
    rt::writeln(rt::Output, {rt::fs(rt::lit("Descrambling ")), rt::fs(rt::sv(uVPAData::v.RaceName[race])), rt::fs(rt::lit(" ship names..."))});
    DeScrambleShipNames_r = uAuxF::No;
    sn = uAuxF::Min(rt::filesize(snm) / (int)sizeof(uRST_TRN::snrec), 1000);
    uVPAData::CheckMem(sn * (int)sizeof(uRST_TRN::snrec) + RBlock);
    rt::getmem(sname, sn * (int)sizeof(uRST_TRN::snrec));
    rt::blockread(snm, sname, sn * (int)sizeof(uRST_TRN::snrec));
    uVPAData::OpenRW(dat, rt::PStr<24>(rt::cat(rt::sv(uVPAData::c.xFName[uVPAData::Sh]), rt::sv(plstr), rt::lit(".DAT"))), uAuxF::Yes);
    rt::blockread(dat, &n, 2);
    for (rt::Up f2(i, 1, n); f2.go; f2.next()) {
      rt::blockread(dat, &h, uVPAData::SRecordSize);
      if (ProcessName((uRST_TRN::narr*)&h.name)) {
        rt::seek(dat, rt::filepos(dat) - uVPAData::SRecordSize);
        rt::blockwrite(dat, &h, uVPAData::SRecordSize);
      }
    }
    uVPAData::CloseData(dat);
    uVPAData::OpenRW(dat, rt::PStr<24>(rt::cat(rt::lit("VCR"), rt::sv(plstr), rt::lit(".DAT"))), uAuxF::Yes);
    rt::blockread(dat, &n, 2);
    for (rt::Up f3(i, 1, n); f3.go; f3.next()) {
      rt::blockread(dat, &rt::as<uVPAData::VCRData>(h), (int)sizeof(uVPAData::VCRData));
      if (ProcessName((uRST_TRN::narr*)&rt::as<uVPAData::VCRData>(h).dd[uVPAData::Left].name) || ProcessName((uRST_TRN::narr*)&rt::as<uVPAData::VCRData>(h).dd[uVPAData::Right].name)) {
        rt::seek(dat, rt::filepos(dat) - (int)sizeof(uVPAData::VCRData));
        rt::blockwrite(dat, &rt::as<uVPAData::VCRData>(h), (int)sizeof(uVPAData::VCRData));
      }
    }
    uVPAData::CloseData(dat);
    rt::getmem(buf, RBlock);
    uVPAData::OpenRW(dat, rt::PStr<24>(rt::cat(rt::lit("MDATA"), rt::sv(plstr), rt::lit(".DAT"))), uAuxF::Yes);
    do {
      rt::blockread(dat, buf, RBlock, n);
      if (rt::ioresult() == 0) {
        ;
      }
      if (n == 0) {
        break;
      }
      for (rt::Up f4(bi, 1, n); f4.go; f4.next()) {
        (*(uAuxF::ByteArr*)buf)[bi] -= 13;
      }
      // look for the alias marker 'Serial #' and put the real name back
      was = uAuxF::No;
      bi = 1;
      while (bi <= n - 20) {
        if ((*(uAuxF::ByteArr*)buf)[bi] == (u8)uRST_TRN::c.ScrambledName[1] && rt::cmpbyte(&(*(uAuxF::ByteArr*)buf)[bi + 1], &uRST_TRN::c.ScrambledName[2], 7) == 0) {
          was = ProcessName((uRST_TRN::narr*)&(*(uAuxF::ByteArr*)buf)[bi]);
        }
        // as in the DOS code: last hit decides
        ++bi;
      }
      if (was) {
        for (rt::Up f5(bi, 1, n); f5.go; f5.next()) {
          (*(uAuxF::ByteArr*)buf)[bi] += 13;
        }
        rt::seek(dat, rt::filepos(dat) - n);
        rt::blockwrite(dat, buf, n);
      }
      if (n >= 30) {
        rt::seek(dat, rt::filepos(dat) - 30);
      }
    } while (!(n < RBlock));
    uVPAData::CloseData(dat);
    rt::freemem((void*)buf);
    rt::freemem((void*)sname);
    uVPAData::CloseData(snm);
    return DeScrambleShipNames_r;
  }
};
Bool DeScrambleShipNames(i16 race) {
  DeScrambleShipNames_F f_{race};
  return f_.run();
}

struct CheckPlanetsRegistration_F {
  rt::File f;
  uAuxF::ByteArr* buf;
  u16 bpos;
  i16 i;
  i16 j;
  i32 l;
  i32 cs;
  rt::Arr<i32,1,51> regdata;
  rt::Arr<rt::Arr<Char,1,25>,1,2> regstr;
  static constexpr int DOSPReadSize = 1024;
  static constexpr int RegKReadSize = 938;
  i16 DOSPReadNumber() {
    u8 b;
    i16 a;
    i16 DOSPReadNumber_r;
    if (bpos > DOSPReadSize) {
      return DOSPReadNumber_r;
    }
    do {
      b = (*rt::nn(buf))[bpos];
      ++bpos;
    } while (!(bpos > DOSPReadSize || rt::in(rt::as<Char>(b), {{'0','9'}})));
    a = 0;
    do {
      a = a * 10 + (b - 48);
      b = (*rt::nn(buf))[bpos];
      ++bpos;
    } while (!(bpos > DOSPReadSize || !rt::in(rt::as<Char>(b), {{'0','9'}})));
    DOSPReadNumber_r = a;
    return DOSPReadNumber_r;
  }
  void run() {
    if (uVPAData::OpenData(f, rt::PStr<24>(rt::lit("REG.KEY")), uAuxF::No)) {
      uVPAData::CheckMem(RegKReadSize);
      rt::getmem(buf, RegKReadSize);
      rt::seek(f, 212);
      rt::blockread(f, buf, RegKReadSize);
      cs = 0;
      for (rt::Up f6(i, 1, 938); f6.go; f6.next()) {
        cs += (*rt::nn(buf))[i];
      }
      rt::freemem((void*)buf);
      rt::seek(f, 204);
      rt::blockread(f, &l, 4);
      if (l != cs) {
        rt::writeln(rt::Output, {rt::fs(rt::lit("\015\012Run WinPlan and tell me if you can play with that REG.KEY you have...\007"))});
        if (!uVPAData::c.Batch) {
          uScreen::PressAnyKey();
        }
      } else {
        rt::seek(f, 505);
        rt::blockread(f, &regstr[1], 25);
        rt::seek(f, 657);
        rt::blockread(f, &rt::as<rt::Arr<u8,1,25>>(regdata), 25);
        for (rt::Up f7(i, 1, 25); f7.go; f7.next()) {
          rt::as<u8>(regstr[1][i]) = (u8)regstr[1][i] ^ rt::as<rt::Arr<u8,1,25>>(regdata)[i];
        }
        rt::seek(f, 451);
        rt::blockread(f, &regstr[2], 25);
        rt::seek(f, 682);
        rt::blockread(f, &rt::as<rt::Arr<u8,1,25>>(regdata), 25);
        for (rt::Up f8(i, 1, 25); f8.go; f8.next()) {
          rt::as<u8>(regstr[2][i]) = (u8)regstr[2][i] ^ rt::as<rt::Arr<u8,1,25>>(regdata)[i];
        }
        rt::move(&regstr, &uVPAData::c.PlanetsRegInfo, 50);
        rt::writeln(rt::Output, {rt::fs(rt::lit("Registered version of VGA Planets 3.5 found"))});
        uVPAData::c.SWPlan = uAuxF::No;
        uVPAData::c.RegWP = uAuxF::Yes;
        uVPAData::CloseData(f);
        if (!uVPAData::OpenData(f, rt::PStr<24>(rt::lit("VPH35.DLL")), uAuxF::No)) {
          // 4.1.73: not needed any more - the keys are computed
          rt::writeln(rt::Output, {rt::fs(rt::lit("No VPH35.DLL - VPA64 computes the WinPlan turn keys (as PCC2ng)."))});
        }
      }
      uVPAData::CloseData(f);
    }
    if (uVPAData::c.RegWP) {
      return;
    }
    if (uVPAData::OpenData(f, rt::PStr<24>(rt::lit("PLANETS.EXE")), uAuxF::No)) {
      uVPAData::CheckMem(DOSPReadSize);
      rt::getmem(buf, DOSPReadSize);
      rt::seek(f, 276992);
      rt::blockread(f, buf, DOSPReadSize);
      uVPAData::CloseData(f);
      bpos = 0;
      i = 1;
      while (i < DOSPReadSize) {
        if ((*rt::nn(buf))[i] == 53 && (*rt::nn(buf))[i + 1] == 55) {
          bpos = i;
          break;
        }
        ++i;
      }
      if (bpos == 0) {
        j = (i16)regdata[51] + 1;
      } else {
        bpos += 10;
        for (rt::Up f9(i, 1, 51); f9.go; f9.next()) {
          regdata[i] = DOSPReadNumber();
        }
        for (rt::Up f10(j, 1, 2); f10.go; f10.next()) {
          for (rt::Up f11(i, 1, 25); f11.go; f11.next()) {
            regstr[j][i] = (Char)rt::idiv((i16)rt::as<rt::Arr<rt::Arr<i32,1,25>,1,2>>(regdata)[j][i] - 13, i);
          }
        }
        j = 0;
        for (rt::Up f12(i, 1, 50); f12.go; f12.next()) {
          j += rt::as<rt::Arr<u8,1,50>>(regstr)[i];
        }
      }
      rt::freemem((void*)buf);
      if (j != (i16)regdata[51]) {
        rt::writeln(rt::Output, {rt::fs(rt::lit("\015\012Interesting PLANETS.EXE you have...\007"))});
        if (!uVPAData::c.Batch) {
          uScreen::PressAnyKey();
        }
      } else if (uAuxF::Diff((void*)&regstr, (void*)&uVPAData::c.PlanetsRegInfo, 50)) {
        rt::writeln(rt::Output, {rt::fs(rt::lit("Registered version of VGA Planets 3.0 found"))});
        rt::move(&regstr, &uVPAData::c.PlanetsRegInfo, 50);
        uVPAData::c.SWPlan = uAuxF::No;
      }
    }
  }
};
// S58: the registration in FIZZ.BIN of the game folder (e.g. a key of PlanetsCentral) counts when there is
// neither a REG.KEY nor a registered PLANETS.EXE (this order).  No: none, damaged or the shareware one.
static Bool FizzRegistration(rt::Arr<rt::Arr<Char,1,25>,1,2>& reg) {
  rt::File f;
  rt::Arr<rt::Arr<i32,1,25>,1,2> d;
  i32 chk = 0;
  i32 sum = 668;
  if (!uVPAData::OpenRW(f, rt::PStr<24>(rt::sv(uVPAData::c.FIZZ_BIN)), uAuxF::No)) {
    return uAuxF::No;
  }
  bool ok = rt::filesize(f) >= 340;
  if (ok) {
    rt::seek(f, 136);
    rt::blockread(f, &d, 200);
    rt::blockread(f, &chk, 4);
  }
  uVPAData::CloseData(f);
  for (int j = 1; ok && j <= 2; ++j) {
    for (int i = 1; ok && i <= 25; ++i) {
      i32 v = d[j][i];
      ok = v % (i * 13) == 0 && v / (i * 13) >= 32 && v / (i * 13) <= 255;
      if (ok) {
        reg[j][i] = (Char)(v / (i * 13));
        sum += v;
      }
    }
  }
  return ok && sum == chk && memcmp(&reg[1][1], "VGA Planets shareware", 21) != 0 && memcmp(&reg[1][1], "                         ", 25) != 0;
}

void CheckPlanetsRegistration() {
  CheckPlanetsRegistration_F f_{};
  f_.run();
  rt::Arr<rt::Arr<Char,1,25>,1,2> reg;
  if (uVPAData::c.SWPlan && FizzRegistration(reg)) {
    rt::writeln(rt::Output, {rt::fs(rt::lit("Registration found in FIZZ.BIN"))});
    rt::move(&reg, &uVPAData::c.PlanetsRegInfo, 50);
    uVPAData::c.SWPlan = uAuxF::No;
  }
}

struct MakeTRN_F {
  rt::File trn;
  rt::File cmd;
  rt::File dat;
  rt::File dis;
  rt::PStr<100> s;
  i32 nc;
  i32 fp;
  i32 c_;
  i16 i;
  i16 n;
  i16 k;
  uMessages::MsgBuf mb;
  uVPAData::BRec b;
  uRST_TRN::MakeTRN_omsgh omsgh;
  rt::File snm;
  uRST_TRN::snames* sname;
  Bool snfirst;
  uPHDiplo::TWinTrailerKeys wk;
  i16 tShip;
  uVPAData::fcstr tFC;
  void PutI2(i16 i) {
    rt::blockwrite(cmd, &i, 2);
  }
  void PutI4(i32 l) {
    rt::blockwrite(cmd, &l, 4);
  }
  void PutCmd(i16 op, i16 len) {
    ++nc;
    PutI2(len);
    PutI2(op);
    PutI2(k);
  }
  void DiffI0(i16 op, i16 i) {
    if (i != 0) {
      PutCmd(op, 4);
    }
  }
  void DiffI2(i16 op, i16 i, i16 i0) {
    if (i != i0) {
      PutCmd(op, 6);
      PutI2(i);
    }
  }
  void DiffI4(i16 op, i32 l, i32 l0) {
    if (l != l0) {
      PutCmd(op, 8);
      PutI4(l);
    }
  }
  void DiffArr(i16 op, void* a, void* a0, i16 len) {
    // it's pretty ugly to do that op=$35 test here, but who cares... --sr
    if (uAuxF::Diff((void*)a, (void*)a0, len) || (op == 53 && (*(i16*)a) != 0)) {
      PutCmd(op, len + 4);
      rt::blockwrite(cmd, a, len);
    }
  }
  void DiffTransfer(i16 op, void* dat) {
    constexpr int len = 14;
    // planets.exe generates 'dull transfers' (everything is zero
    // except for the target Id. Since cargo transfer orders always
    // are zero in dis files, we just check non-emptyness of the
    // transfer amounts.
    if (((*(rt::Arr<i16,1,6>*)dat)[1] | (*(rt::Arr<i16,1,6>*)dat)[2] | (*(rt::Arr<i16,1,6>*)dat)[3] | (*(rt::Arr<i16,1,6>*)dat)[4] | (*(rt::Arr<i16,1,6>*)dat)[5] | (*(rt::Arr<i16,1,6>*)dat)[6]) != 0) {
      PutCmd(op, 18);
      rt::blockwrite(cmd, dat, len);
    }
  }
  void CopyFileToFile(rt::File& f, rt::File& t, i32 L) {
    rt::Arr<u8,0,2047> buffer;
    i16 now;
    while (L > 0) {
      if (L > 2048) {
        now = 2048;
      } else {
        now = L;
      }
      L -= now;
      rt::blockread(f, &buffer, now);
      rt::blockwrite(t, &buffer, now);
    }
  }
  // This is part of a new feature of PHost 4.0: a file relay. TRN command
  // 62 allows one to put arbitrary records into his own util.dat. The
  // "$send-file" command in cmdX.txt is an interface for that which causes
  // VPA (and PCC, PCC II and Portable Maketurn) to send a command 62
  // containing a file. If you use that feature with a different host, your
  // TRN will probably be rejected.
  void SendFile(const rt::PStr<255>& name) {
    rt::File T;
    i32 L;
    uRST_TRN::SendFile_datah datah;
    rt::filemode = 64;
    // PORT: allow shared open
    rt::assign(T, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(name)));
    rt::reset(T, 1);
    if (rt::ioresult() != 0) {
      rt::writeln(rt::Output, {rt::fs(rt::cat(rt::lit("Can't open file "), rt::sv(name), rt::lit(", ignoring it.")))});
      return;
    }
    L = rt::filesize(T);
    if (L < 0 || L > 32000) {
      rt::writeln(rt::Output, {rt::fs(rt::cat(rt::lit("File "), rt::sv(name), rt::lit(" is too large to include in turn file, ignoring it.")))});
      rt::close(T);
      return;
    }
    k = 0;
    // receiver. 0 means same as sender
    PutCmd(62, 21 + (i64)L);
    rt::fill(&datah.fname, 12, ' ');
    rt::move(&name[1], &datah.fname, name.len);
    datah.typ = 34;
    datah.size = (i64)L + 13;
    datah.flag = 0;
    rt::blockwrite(cmd, &datah, (int)sizeof(uRST_TRN::SendFile_datah));
    CopyFileToFile(T, cmd, L);
    rt::close(T);
  }
  void SendString(i16 recv, rt::PStr<255> s) {
    i16 i;
    for (rt::Up f13(i, 1, s.len); f13.go; f13.next()) {
      s[i] += 13;
    }
    k = s.len;
    PutCmd(60, k + 8);
    PutI2(uVPAData::v.player);
    PutI2(recv);
    rt::blockwrite(cmd, &s[1], k);
  }
  // 4.1.73: THost alliances ($thost-allies in CMDn.TXT): the codes ffX/FFX/eeX as
  // friendly code changes of the first own ship, then its own code again
  // (derived from PCC2ng TurnFile::sendTHostAllies)
  void SendTAllies(const rt::PStr<255>& arg) {
    rt::PStr<255> codes;
    i16 i;
    uPHDiplo::THostAllyFCodes(arg, codes);
    if (rt::empty(codes)) {
      return;
    }
    if (tShip <= 0) {
      rt::writeln(rt::Output, {rt::fs(rt::lit("No ship - the THost alliance codes are not sent."))});
      return;
    }
    i = 1;
    while (i + 2 <= codes.len) {
      k = tShip;
      PutCmd(1, 7);
      rt::blockwrite(cmd, &codes[i], 3);
      i += 3;
    }
    k = tShip;
    PutCmd(1, 7);
    rt::blockwrite(cmd, &tFC, 3);
  }
  void SendPHostCommands() {
    rt::PStr<255> s;
    rt::PStr<255> s1;
    uPHostM::TPHostCommand* p;
    uPHostM::TPHostCommand* p0;
    p0 = uPHostM::c.phc;
    uPHostM::c.phc = nullptr;
    uPHostM::LoadPHostCommands();
    p = uPHostM::c.phc;
    s.len = 0;
    while (p != nullptr) {
      if (rt::nn(p)->Cmd == uPHostM::phc_TAlliance && !uVPAData::c.PHOST) {
        SendTAllies(rt::nn(p)->Arg);
      } else {
        // 4.1.73
        if (rt::nn(p)->Cmd == uPHostM::phc_SendFile) {
          SendFile(rt::nn(p)->Arg);
        } else {
          rt::sassign(s1, rt::sv(uPHostM::PHostCommandString(p)));
          if (!rt::empty(s1) && s1[1] != '$') {
            if ((i16)s1.len + s.len > 250) {
              SendString(uVPAData::v.player, s);
              s.len = 0;
            }
            rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s1), rt::lit("\015")));
          }
        }
      }
      p = rt::nn(p)->Next;
    }
    if (!rt::empty(s)) {
      SendString(uVPAData::v.player, s);
    }
    uPHostM::FreePHostCommands(false);
    uPHostM::c.phc = p0;
  }
  void run() {
    rt::sassign(s, rt::cat(rt::lit("PLAYER"), rt::sv(uVPAData::v.plstr), rt::lit(".TRN")));
    rt::writeln(rt::Output, {rt::fs(rt::lit("Making ")), rt::fs(rt::sv(uVPAData::c.addir)), rt::fs(rt::sv(s)), rt::fs(rt::lit("..."))});
    if (!uVPAData::OpenW(trn, rt::PStr<24>(rt::sv(s)), uAuxF::No)) {
      return;
    }
    nc = 0;
    rt::blockwrite(trn, &uVPAData::v.player, 2);
    rt::blockwrite(trn, &nc, 4);
    rt::blockwrite(trn, &uVPAData::c.Stamp, 20);
    // skip +2 bytes
    n = 0;
    for (rt::Up f14(i, 1, 18); f14.go; f14.next()) {
      n += (u8)uVPAData::c.Stamp[i];
    }
    rt::blockwrite(trn, &n, 3);
    // skip +1 byte
    rt::sassign(s, rt::lit("VPA64TRN.TMP"));
    // VPATRN.TMP structure:
    if (!uVPAData::OpenW(cmd, rt::PStr<24>(rt::sv(s)), uAuxF::No)) {
      // cmdlen (2), command (cmdlen), ...
      rt::close(trn);
      rt::erase(trn);
      return;
    }
    tShip = 0;
    // 4.1.73
    uVPAData::OpenRW(dat, rt::PStr<24>(rt::cat(rt::lit("SHIP"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::Yes);
    uVPAData::OpenRW(dis, rt::PStr<24>(rt::cat(rt::lit("SHIP"), rt::sv(uVPAData::v.plstr), rt::lit(".DIS"))), uAuxF::Yes);
    rt::blockread(dat, &n, 2);
    rt::blockread(dis, &n, 2);
    if (uRST_TRN::c.ScrambleShipNames && n > 0) {
      uVPAData::CheckMem(n * (int)sizeof(uRST_TRN::snrec));
      rt::getmem(sname, n * (int)sizeof(uRST_TRN::snrec));
      snfirst = !uVPAData::OpenRW(snm, rt::PStr<24>(rt::cat(rt::lit("VPA64SNM"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::No);
      if (snfirst) {
        uVPAData::OpenW(snm, rt::PStr<24>(rt::cat(rt::lit("VPA64SNM"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::Yes);
        rt::fill(sname, n * (int)sizeof(uRST_TRN::snrec), (int)0);
      } else {
        rt::blockread(snm, sname, n * (int)sizeof(uRST_TRN::snrec));
      }
    }
    for (rt::Up f15(i, 1, n); f15.go; f15.next()) {
      rt::blockread(dat, &rt::as<uVPAData::SRec>(b), uVPAData::SRecordSize);
      rt::blockread(dis, &rt::as<uVPAData::SRec>(rt::as<uVPAData::BRec>(mb)), uVPAData::SRecordSize);
      if (uRST_TRN::c.ScrambleShipNames) {
        {
          auto& w1 = (*rt::nn(sname))[i];
          if (snfirst) {
            rt::move(&uRST_TRN::c.ScrambledName, &w1.alias, uRST_TRN::ScrambledNameLen);
            for (rt::Up f16(k, 9, 20); f16.go; f16.next()) {
              w1.alias[k] = uVPAData::c.FCChar[rt::random32(36)];
            }
          }
          rt::move(&rt::as<uVPAData::SRec>(b).name, &w1.realname, 20);
          rt::move(&w1.alias, &rt::as<uVPAData::SRec>(b).name, 20);
        }
      }
      k = rt::as<uVPAData::SRec>(b).when;
      // corresponds to ID in DAT/DIS
      if (tShip == 0 && rt::as<uVPAData::SRec>(b).owner == uVPAData::v.player) {
        tShip = k;
        rt::move(&rt::as<uVPAData::SRec>(b).fcode, &tFC, 3);
      }
      // 4.1.73
      DiffArr(1, (void*)&rt::as<uVPAData::SRec>(b).fcode, (void*)&rt::as<uVPAData::SRec>(rt::as<uVPAData::BRec>(mb)).fcode, 3);
      DiffI2(2, rt::as<uVPAData::SRec>(b).warp, rt::as<uVPAData::SRec>(rt::as<uVPAData::BRec>(mb)).warp);
      DiffArr(3, (void*)&rt::as<uVPAData::SRec>(b).wx, (void*)&rt::as<uVPAData::SRec>(rt::as<uVPAData::BRec>(mb)).wx, 4);
      DiffI2(4, rt::as<uVPAData::SRec>(b).mission, rt::as<uVPAData::SRec>(rt::as<uVPAData::BRec>(mb)).mission);
      DiffI2(5, rt::as<uVPAData::SRec>(b).enemy, rt::as<uVPAData::SRec>(rt::as<uVPAData::BRec>(mb)).enemy);
      DiffI2(6, rt::as<uVPAData::SRec>(b).tow_ship, rt::as<uVPAData::SRec>(rt::as<uVPAData::BRec>(mb)).tow_ship);
      DiffArr(7, (void*)&rt::as<uVPAData::SRec>(b).name, (void*)&rt::as<uVPAData::SRec>(rt::as<uVPAData::BRec>(mb)).name, 20);
      DiffTransfer(8, (void*)&rt::as<uVPAData::SRec>(b).CN);
      DiffTransfer(9, (void*)&rt::as<uVPAData::SRec>(b).TN);
      DiffI2(10, rt::as<uVPAData::SRec>(b).intr_ship, rt::as<uVPAData::SRec>(rt::as<uVPAData::BRec>(mb)).intr_ship);
      DiffI2(11, rt::as<uVPAData::SRec>(b).fuel, rt::as<uVPAData::SRec>(rt::as<uVPAData::BRec>(mb)).fuel);
      DiffI2(12, rt::as<uVPAData::SRec>(b).T, rt::as<uVPAData::SRec>(rt::as<uVPAData::BRec>(mb)).T);
      DiffI2(13, rt::as<uVPAData::SRec>(b).D, rt::as<uVPAData::SRec>(rt::as<uVPAData::BRec>(mb)).D);
      DiffI2(14, rt::as<uVPAData::SRec>(b).M, rt::as<uVPAData::SRec>(rt::as<uVPAData::BRec>(mb)).M);
      DiffI2(15, rt::as<uVPAData::SRec>(b).Sup, rt::as<uVPAData::SRec>(rt::as<uVPAData::BRec>(mb)).Sup);
      DiffI2(16, rt::as<uVPAData::SRec>(b).colonists, rt::as<uVPAData::SRec>(rt::as<uVPAData::BRec>(mb)).colonists);
      DiffI2(17, rt::as<uVPAData::SRec>(b).TFnum, rt::as<uVPAData::SRec>(rt::as<uVPAData::BRec>(mb)).TFnum);
      DiffI2(18, rt::as<uVPAData::SRec>(b).credits, rt::as<uVPAData::SRec>(rt::as<uVPAData::BRec>(mb)).credits);
    }
    uVPAData::CloseData(dat);
    uVPAData::CloseData(dis);
    if (uRST_TRN::c.ScrambleShipNames && n > 0) {
      rt::seek(snm, 0);
      rt::blockwrite(snm, sname, n * (int)sizeof(uRST_TRN::snrec));
      // because realnames can change
      uVPAData::CloseData(snm);
      rt::freemem((void*)sname);
    }
    uVPAData::OpenRW(dat, rt::PStr<24>(rt::cat(rt::lit("PDATA"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::Yes);
    uVPAData::OpenRW(dis, rt::PStr<24>(rt::cat(rt::lit("PDATA"), rt::sv(uVPAData::v.plstr), rt::lit(".DIS"))), uAuxF::Yes);
    rt::blockread(dat, &n, 2);
    rt::blockread(dis, &n, 2);
    for (rt::Up f17(i, 1, n); f17.go; f17.next()) {
      rt::blockread(dat, &rt::as<uVPAData::PRec>(b).when, uVPAData::PRecordSize);
      rt::blockread(dis, &rt::as<uVPAData::PRec>(rt::as<uVPAData::BRec>(mb)).when, uVPAData::PRecordSize);
      k = rt::as<uVPAData::PRec>(b).owner;
      // corresponds to ID in DAT/DIS
      DiffArr(21, (void*)&rt::as<uVPAData::PRec>(b).fcode, (void*)&rt::as<uVPAData::PRec>(rt::as<uVPAData::BRec>(mb)).fcode, 3);
      DiffI2(22, rt::as<uVPAData::PRec>(b).mines, rt::as<uVPAData::PRec>(rt::as<uVPAData::BRec>(mb)).mines);
      DiffI2(23, rt::as<uVPAData::PRec>(b).factories, rt::as<uVPAData::PRec>(rt::as<uVPAData::BRec>(mb)).factories);
      DiffI2(24, rt::as<uVPAData::PRec>(b).defense, rt::as<uVPAData::PRec>(rt::as<uVPAData::BRec>(mb)).defense);
      DiffI4(25, rt::as<uVPAData::PRec>(b).N, rt::as<uVPAData::PRec>(rt::as<uVPAData::BRec>(mb)).N);
      DiffI4(26, rt::as<uVPAData::PRec>(b).T, rt::as<uVPAData::PRec>(rt::as<uVPAData::BRec>(mb)).T);
      DiffI4(27, rt::as<uVPAData::PRec>(b).D, rt::as<uVPAData::PRec>(rt::as<uVPAData::BRec>(mb)).D);
      DiffI4(28, rt::as<uVPAData::PRec>(b).M, rt::as<uVPAData::PRec>(rt::as<uVPAData::BRec>(mb)).M);
      DiffI4(29, rt::as<uVPAData::PRec>(b).colonists, rt::as<uVPAData::PRec>(rt::as<uVPAData::BRec>(mb)).colonists);
      DiffI4(30, rt::as<uVPAData::PRec>(b).supplies, rt::as<uVPAData::PRec>(rt::as<uVPAData::BRec>(mb)).supplies);
      DiffI4(31, rt::as<uVPAData::PRec>(b).funds, rt::as<uVPAData::PRec>(rt::as<uVPAData::BRec>(mb)).funds);
      DiffI2(32, rt::as<uVPAData::PRec>(b).Ctax, rt::as<uVPAData::PRec>(rt::as<uVPAData::BRec>(mb)).Ctax);
      DiffI2(33, rt::as<uVPAData::PRec>(b).Ntax, rt::as<uVPAData::PRec>(rt::as<uVPAData::BRec>(mb)).Ntax);
      DiffI0(34, rt::as<uVPAData::PRec>(b).build);
    }
    uVPAData::CloseData(dat);
    uVPAData::CloseData(dis);
    uVPAData::OpenRW(dat, rt::PStr<24>(rt::cat(rt::lit("BDATA"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::Yes);
    uVPAData::OpenRW(dis, rt::PStr<24>(rt::cat(rt::lit("BDATA"), rt::sv(uVPAData::v.plstr), rt::lit(".DIS"))), uAuxF::Yes);
    rt::blockread(dat, &n, 2);
    rt::blockread(dis, &n, 2);
    for (rt::Up f18(i, 1, n); f18.go; f18.next()) {
      rt::blockread(dis, &k, 2);
      rt::blockread(dat, &k, 2);
      uVPAData::ReadBaseDat(dat, b);
      // 4.1.0: BRec is no longer the file layout
      uVPAData::ReadBaseDat(dis, rt::as<uVPAData::BRec>(mb));
      DiffI2(40, b.defense, rt::as<uVPAData::BRec>(mb).defense);
      DiffI2(41, b.El, rt::as<uVPAData::BRec>(mb).El);
      DiffI2(42, b.Hl, rt::as<uVPAData::BRec>(mb).Hl);
      DiffI2(43, b.Wl, rt::as<uVPAData::BRec>(mb).Wl);
      DiffArr(44, (void*)&b.EE, (void*)&rt::as<uVPAData::BRec>(mb).EE, 18);
      DiffArr(45, (void*)&b.HH, (void*)&rt::as<uVPAData::BRec>(mb).HH, 40);
      DiffArr(46, (void*)&b.WW, (void*)&rt::as<uVPAData::BRec>(mb).WW, 20);
      DiffArr(47, (void*)&b.LL, (void*)&rt::as<uVPAData::BRec>(mb).LL, 20);
      DiffArr(48, (void*)&b.TT, (void*)&rt::as<uVPAData::BRec>(mb).TT, 20);
      DiffI2(49, b.fighters, rt::as<uVPAData::BRec>(mb).fighters);
      DiffI2(50, b.fShip, rt::as<uVPAData::BRec>(mb).fShip);
      DiffI2(51, b.fOp, rt::as<uVPAData::BRec>(mb).fOp);
      DiffI2(52, b.order, rt::as<uVPAData::BRec>(mb).order);
      DiffArr(53, (void*)&b.cHl, (void*)&rt::as<uVPAData::BRec>(mb).cHl, 14);
      DiffI2(54, b.Tl, rt::as<uVPAData::BRec>(mb).Tl);
    }
    uVPAData::CloseData(dat);
    uVPAData::CloseData(dis);
    uVPAData::OpenRW(dat, rt::PStr<24>(rt::cat(rt::lit("MESS"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::Yes);
    rt::blockread(dat, &n, 2);
    for (rt::Up f19(i, 1, n); f19.go; f19.next()) {
      rt::seek(dat, (i32)(i - 1) * (int)sizeof(uRST_TRN::MakeTRN_omsgh) + 2);
      rt::blockread(dat, &omsgh, (int)sizeof(uRST_TRN::MakeTRN_omsgh));
      k = omsgh.len;
      if (k > 832) {
        k = 832;
      }
      PutCmd(60, k + 8);
      // puts $3C,k
      rt::blockwrite(cmd, &omsgh.fr_, 4);
      rt::seek(dat, (i64)omsgh.offs - 1);
      rt::blockread(dat, &mb, k);
      rt::blockwrite(cmd, &mb, k);
    }
    uVPAData::CloseData(dat);
    SendPHostCommands();
    uVPAData::OpenRW(dat, rt::PStr<24>(rt::cat(rt::lit("GEN"), rt::sv(uVPAData::v.plstr), rt::lit(".DAT"))), uAuxF::Yes);
    rt::seek(dat, 141);
    rt::blockread(dat, &k, 2);
    if (k == 13) {
      k = 0;
      PutCmd(61, 14);
      // puts $3D,0
      rt::blockread(dat, &mb, 10);
      rt::blockwrite(cmd, &mb, 10);
    }
    uVPAData::CloseData(dat);
    uVPAData::CloseData(cmd);
    fp = (i64)nc * 4 + 29 + 1;
    // offset +1 for Basic
    rt::reset(cmd, 1);
    for (rt::Up f20(c_, 1, nc); f20.go; f20.next()) {
      rt::blockwrite(trn, &fp, 4);
      rt::blockread(cmd, &n, 2);
      rt::seek(cmd, rt::filepos(cmd) + n);
      // BlockRead(cmd,mb,n);
      fp += n;
    }
    rt::seek(cmd, 0);
    for (rt::Up f21(c_, 1, nc); f21.go; f21.next()) {
      rt::blockread(cmd, &n, 2);
      CopyFileToFile(cmd, trn, n);
    }
    uVPAData::CloseData(cmd);
    rt::erase(cmd);
    if (uVPAData::c.RegWP) {
      rt::sassign(s, rt::lit("VER3.500"));
      rt::blockwrite(trn, &s[1], 8);
      if (!uVPAData::OpenData(dat, rt::PStr<24>(rt::lit("VPH35.DLL")), uAuxF::No)) {
        // 4.1.73: no VPH35.DLL - vphKey and garbled reg strings as PCC2ng
        uPHDiplo::WinTrailerKeys(uVPAData::c.today, uVPAData::v.player, (void*)&uVPAData::c.PlanetsRegInfo, wk);
        rt::blockwrite(trn, &wk, (int)sizeof(uPHDiplo::TWinTrailerKeys));
      } else {
        rt::seek(dat, (uVPAData::c.today - 2) * 4 + 347);
        rt::blockread(dat, &c_, 4);
        c_ = c_ & 2147483647;
        rt::blockwrite(trn, &c_, 4);
        rt::seek(dat, (uVPAData::c.today - 2) * 4 + 1857);
        rt::blockread(dat, &c_, 4);
        c_ = c_ & 2147483647;
        rt::blockwrite(trn, &c_, 4);
        rt::blockread(dat, &s[1], 50);
        // just for XORing
        uVPAData::CloseData(dat);
        rt::blockwrite(trn, &s[1], 25);
        for (rt::Up f22(i, 1, 25); f22.go; f22.next()) {
          rt::as<u8>(s[i]) = (u8)s[i] ^ (u8)uVPAData::c.PlanetsRegInfo[1][i];
        }
        rt::blockwrite(trn, &s[1], 50);
        // 1..25 xored, 26-50 not yet
        for (rt::Up f23(i, 1, 25); f23.go; f23.next()) {
          rt::as<u8>(s[i + 25]) = (u8)s[i + 25] ^ (u8)uVPAData::c.PlanetsRegInfo[2][i];
        }
        rt::blockwrite(trn, &s[26], 25);
      }
      // 4.1.73
      s[0] = 0x00;
      if (uVPAData::OpenData(dat, rt::PStr<24>(rt::lit("REG.KEY")), uAuxF::No)) {
        rt::seek(dat, 150);
        rt::blockread(dat, &c_, 4);
        if (c_ == 13) {
          rt::seek(dat, 0);
          rt::blockread(dat, &s[1], 100);
          s[0] = 'd';
          for (rt::Up f24(i, 1, 100); f24.go; f24.next()) {
            rt::as<u8>(s[i]) -= 13;
          }
        }
        uVPAData::CloseData(dat);
      }
      if (s[0] == 0x00) {
        rt::fill(&s[1], 100, ' ');
        rt::sassign(s, rt::lit("Anonymous WinPlan owner"));
      }
      rt::blockwrite(trn, &s[1], 100);
      rt::fill(&s[1], 100, (int)0);
      rt::blockwrite(trn, &s[1], 100);
    }
    fp = rt::filepos(trn);
    rt::seek(trn, 2);
    rt::blockwrite(trn, &nc, 4);
    rt::seek(trn, 26);
    rt::blockread(trn, &n, 2);
    rt::seek(trn, 0);
    c_ = n * 3 + 13;
    nc = fp;
    while (nc > 0) {
      if (nc < (int)sizeof(uMessages::MsgBuf)) {
        n = nc;
      } else {
        n = (int)sizeof(uMessages::MsgBuf);
      }
      rt::blockread(trn, &mb, n);
      for (rt::Up f25(i, 1, n); f25.go; f25.next()) {
        c_ += mb[i];
      }
      nc -= (int)sizeof(uMessages::MsgBuf);
    }
    // notice that we are back at pos=fp now
    rt::blockwrite(trn, &c_, 8);
    // skip +4 bytes
    uVPAData::OpenRW(dat, rt::PStr<24>(rt::sv(uVPAData::c.FIZZ_BIN)), uAuxF::Yes);
    rt::seek(dat, 136);
    rt::blockread(dat, &mb, 204);
    uVPAData::CloseData(dat);
    rt::blockwrite(trn, &mb, 204);
    for (rt::Up f26(i, 1, 44); f26.go; f26.next()) {
      mb[i] = rt::random32(256);
    }
    for (rt::Up f27(i, 1, 11); f27.go; f27.next()) {
      if (i != uVPAData::v.player && uVPAData::OpenRW(dat, rt::PStr<24>(rt::cat(rt::lit("PLAYER"), rt::sv(uStrF::NStr(i)), rt::lit(".TRN"))), uAuxF::No)) {
        rt::seek(dat, 6);
        rt::blockread(dat, &s[1], 18);
        s[0] = 0x12;
        rt::seek(dat, rt::filesize(dat) - 44);
        rt::blockread(dat, &mb[45], 44);
        uVPAData::CloseData(dat);
        if (rt::cmp(rt::sv(s), rt::sv(uVPAData::c.Stamp)) == 0) {
          rt::move(&mb[45], &mb[1], 44);
          break;
        }
      }
    }
    rt::blockwrite(trn, &mb[1], 44);
    rt::close(trn);
  }
};
void MakeTRN() {
  MakeTRN_F f_{};
  f_.run();
}

struct UnpackRST_F {
  i16 race;
  uRST_TRN::UnpackRST_content content;
  rt::File rst;
  rt::File dat;
  rt::File dis;
  rt::File ctrl1;
  rt::File ctrl2;
  rt::PStr<2> plstr;
  i16 i;
  i16 n;
  i16 k;
  i16 sz;
  i32 l;
  i32 nn;
  i32 fs;
  uAuxF::ByteArr* buf;
  uVPAData::TimeStamp stamp;
  uVPAData::TimeStamp stamp1;
  rt::Arr<u8,1,10> tail1;
  rt::Arr<u8,1,10> tail2;
  i16 turnN;
  rt::Arr<u8,1,16> zpad;
  uVPAData::xtype xt;
  rt::Arr<i32,0,2> xsum;
  rt::Arr<i32,0,2> xptr;
  rt::PStr<12> snm_;
  rt::PStr<12> snb_;
  Bool seen_big_id;
  static constexpr int BufSize = 8000;
  void CheckOffs(i32 l) {
    if (l < 0 || l >= fs) {
      rt::writeln(rt::Output, {rt::fs(rt::lit("\015\012RST file is corrupt!"))});
      rt::halt(0);
    }
  }
  void run() {
    rt::sassign(plstr, rt::sv(uStrF::NStr(race)));
    if (!uVPAData::OpenRW(rst, rt::PStr<24>(rt::cat(rt::lit("PLAYER"), rt::sv(plstr), rt::lit(".RST"))), uAuxF::No)) {
      return;
    }
    rt::writeln(rt::Output, {rt::fs(rt::lit("Unpacking ")), rt::fs(rt::sv(uVPAData::c.addir)), rt::fs(rt::lit("PLAYER")), rt::fs(rt::sv(plstr)), rt::fs(rt::lit(".RST..."))});
    uVPAData::CheckMem(BufSize);
    rt::getmem(buf, BufSize);
    fs = rt::filesize(rst);
    rt::blockread(rst, &content, (int)sizeof(uRST_TRN::UnpackRST_content));
    uVPAData::OpenW(dat, rt::PStr<24>(rt::cat(rt::lit("GEN"), rt::sv(plstr), rt::lit(".DAT"))), uAuxF::Yes);
    l = (i64)content.gen - 1;
    CheckOffs((i64)l + 144 - 1);
    rt::seek(rst, l);
    rt::blockread(rst, buf, 140);
    // time stamp, score, race, password, sums
    rt::move(buf, &stamp, 18);
    rt::blockwrite(dat, buf, 129);
    // skip +1 byte
    rt::move(&(*rt::nn(buf))[119], &tail1, 10);
    for (rt::Up f28(i, 1, 10); f28.go; f28.next()) {
      tail2[i] = tail1[i] + i;
    }
    rt::fill(buf, 24, (int)0);
    // 3 checksums, new password
    rt::blockwrite(dat, buf, 24);
    rt::blockread(rst, buf, 4);
    // turn, timestamp sum
    turnN = (*rt::nn(rt::as<uAuxF::IntArr*>(buf)))[1];
    rt::blockwrite(dat, buf, 4);
    rt::truncate(dat);
    uVPAData::CloseData(dat);
    xptr[uVPAData::Sh] = (i64)content.ship - 1;
    xptr[uVPAData::Pl] = (i64)content.pdata - 1;
    xptr[uVPAData::Ba] = (i64)content.bdata - 1;
    uVPAData::OpenW(ctrl1, rt::PStr<24>(rt::lit("CONTROL.DAT")), uAuxF::Yes);
    uVPAData::OpenW(ctrl2, rt::PStr<24>(rt::cat(rt::lit("CONTRL"), rt::sv(plstr), rt::lit(".DAT"))), uAuxF::Yes);
    seen_big_id = false;
    for (rt::Up f29(xt, uVPAData::Sh, uVPAData::Ba); f29.go; f29.next()) {
      sz = uVPAData::c.xISize[xt];
      uVPAData::OpenW(dat, rt::PStr<24>(rt::cat(rt::sv(uVPAData::c.xFName[xt]), rt::sv(plstr), rt::lit(".DAT"))), uAuxF::Yes);
      uVPAData::OpenW(dis, rt::PStr<24>(rt::cat(rt::sv(uVPAData::c.xFName[xt]), rt::sv(plstr), rt::lit(".DIS"))), uAuxF::Yes);
      l = xptr[xt];
      CheckOffs((i64)l + 2 - 1);
      rt::seek(rst, l);
      rt::blockread(rst, &n, 2);
      CheckOffs((i64)l + 2 + (i32)n * sz - 1);
      rt::blockwrite(dat, &n, 2);
      rt::blockwrite(dis, &n, 2);
      xsum[xt] = ((u8)(n) + (u8)(n >> 8)) * 2;
      for (rt::Up f30(i, 1, n); f30.go; f30.next()) {
        rt::blockread(rst, buf, sz);
        rt::blockwrite(dat, buf, sz);
        rt::blockwrite(dis, buf, sz);
        nn = 0;
        for (rt::Up f31(k, 1, sz); f31.go; f31.next()) {
          nn += (*rt::nn(buf))[k];
        }
        xsum[xt] += (i64)nn * 2;
        k = (*rt::nn(rt::as<uAuxF::IntArr*>(buf)))[uVPAData::c.xINum[xt]];
        if (k > 500) {
          seen_big_id = true;
        }
        l = uVPAData::ControlPosition(xt, k);
        rt::seek(ctrl1, l);
        rt::blockwrite(ctrl1, &nn, 4);
        rt::seek(ctrl2, l);
        rt::blockwrite(ctrl2, &nn, 4);
      }
      rt::blockwrite(dat, &tail2, 10);
      rt::blockwrite(dis, &tail1, 10);
      for (rt::Up f32(i, 1, 10); f32.go; f32.next()) {
        xsum[xt] += (i16)tail1[i] + tail2[i];
      }
      rt::truncate(dat);
      uVPAData::CloseData(dat);
      rt::truncate(dis);
      uVPAData::CloseData(dis);
    }
    i = 0;
    if (seen_big_id) {
      l = 9996;
    } else {
      l = 6001;
    }
    rt::seek(ctrl1, l);
    rt::blockwrite(ctrl1, &i, 2);
    rt::truncate(ctrl1);
    uVPAData::CloseData(ctrl1);
    rt::seek(ctrl2, l);
    rt::blockwrite(ctrl2, &i, 2);
    rt::truncate(ctrl2);
    uVPAData::CloseData(ctrl2);
    uVPAData::OpenRW(dat, rt::PStr<24>(rt::cat(rt::lit("GEN"), rt::sv(plstr), rt::lit(".DAT"))), uAuxF::Yes);
    rt::seek(dat, 129);
    rt::blockwrite(dat, &xsum, 12);
    uVPAData::CloseData(dat);
    uVPAData::OpenW(dat, rt::PStr<24>(rt::cat(rt::lit("TARGET"), rt::sv(plstr), rt::lit(".DAT"))), uAuxF::Yes);
    l = (i64)content.target - 1;
    CheckOffs((i64)l + 2 - 1);
    rt::seek(rst, l);
    rt::blockread(rst, &n, 2);
    CheckOffs((i64)l + 2 + (i32)n * uVPAData::STRecordSize - 1);
    rt::blockwrite(dat, &n, 2);
    for (rt::Up f33(i, 1, n); f33.go; f33.next()) {
      rt::blockread(rst, buf, uVPAData::STRecordSize);
      rt::blockwrite(dat, buf, uVPAData::STRecordSize);
    }
    rt::blockwrite(dat, &tail2, 10);
    rt::truncate(dat);
    uVPAData::CloseData(dat);
    uVPAData::EraseGameFile(rt::cat(rt::lit("TARGET"), rt::sv(plstr), rt::lit(".EXT")));
    uVPAData::OpenW(dat, rt::PStr<24>(rt::cat(rt::lit("MDATA"), rt::sv(plstr), rt::lit(".DAT"))), uAuxF::Yes);
    l = (i64)content.mdata - 1;
    CheckOffs((i64)l + 2 - 1);
    rt::seek(rst, l);
    rt::blockread(rst, &n, 2);
    CheckOffs((i64)l + 2 + (i32)n * 6 - 1);
    rt::blockwrite(dat, &n, 2);
    for (rt::Up f34(i, 1, n); f34.go; f34.next()) {
      rt::seek(rst, (i64)l + 2 + (i32)(i - 1) * 6);
      rt::blockread(rst, &nn, 4);
      --nn;
      rt::blockread(rst, &k, 2);
      CheckOffs(nn);
      CheckOffs((i64)nn + k - 1);
      rt::seek(rst, nn);
      rt::blockread(rst, buf, k);
      nn -= l;
      ++nn;
      rt::seek(dat, (i32)(i - 1) * 6 + 2);
      rt::blockwrite(dat, &nn, 4);
      rt::blockwrite(dat, &k, 2);
      rt::seek(dat, (i64)nn - 1);
      rt::blockwrite(dat, buf, k);
    }
    rt::truncate(dat);
    uVPAData::CloseData(dat);
    i = 0;
    uVPAData::OpenW(dat, rt::PStr<24>(rt::cat(rt::lit("MESS35"), rt::sv(plstr), rt::lit(".DAT"))), uAuxF::Yes);
    rt::blockwrite(dat, &i, 2);
    rt::truncate(dat);
    uVPAData::CloseData(dat);
    uVPAData::OpenW(dat, rt::PStr<24>(rt::cat(rt::lit("MESS"), rt::sv(plstr), rt::lit(".DAT"))), uAuxF::Yes);
    rt::blockwrite(dat, &i, 2);
    rt::truncate(dat);
    uVPAData::CloseData(dat);
    uVPAData::OpenW(dat, rt::PStr<24>(rt::cat(rt::lit("SHIPXY"), rt::sv(plstr), rt::lit(".DAT"))), uAuxF::Yes);
    l = (i64)content.shipxy - 1;
    i = uAuxF::IIF((i64)content.gen - content.shipxy >= 7992, 999, 500);
    CheckOffs((i64)l + i * 8 - 1);
    rt::seek(rst, l);
    rt::blockread(rst, buf, i * 8);
    rt::blockwrite(dat, buf, i * 8);
    rt::blockwrite(dat, &tail2, 10);
    rt::truncate(dat);
    uVPAData::CloseData(dat);
    uVPAData::OpenW(dat, rt::PStr<24>(rt::cat(rt::lit("VCR"), rt::sv(plstr), rt::lit(".DAT"))), uAuxF::Yes);
    l = (i64)content.vcr - 1;
    CheckOffs((i64)l + 2 - 1);
    rt::seek(rst, l);
    rt::blockread(rst, &n, 2);
    CheckOffs((i64)l + 2 + (i32)n * (int)sizeof(uVPAData::VCRData) - 1);
    rt::blockwrite(dat, &n, 2);
    for (rt::Up f35(i, 1, n); f35.go; f35.next()) {
      rt::blockread(rst, buf, (int)sizeof(uVPAData::VCRData));
      rt::blockwrite(dat, buf, (int)sizeof(uVPAData::VCRData));
    }
    rt::blockwrite(dat, &tail2, 10);
    rt::truncate(dat);
    uVPAData::CloseData(dat);
    if (rt::cmp(rt::sv(content.id1), rt::lit("VER3.5")) == 0) {
      uVPAData::OpenW(dat, rt::PStr<24>(rt::cat(rt::lit("KORE"), rt::sv(plstr), rt::lit(".DAT"))), uAuxF::Yes);
      rt::fill(&zpad, 16, (int)0);
      // 4.1.80: was random memory
      rt::blockwrite(dat, &turnN, 2);
      rt::blockwrite(dat, &zpad, 7);
      // skip +7 bytes
      rt::blockwrite(dat, &tail2, 10);
      rt::seek(dat, 102);
      l = (i64)content.kore - 1;
      rt::seek(rst, l);
      CheckOffs((i64)l + 4000 - 1);
      l += 4000;
      rt::blockread(rst, buf, 4000);
      rt::blockwrite(dat, buf, 4000);
      CheckOffs((i64)l + 600 - 1);
      l += 600;
      rt::blockread(rst, buf, 600);
      rt::blockwrite(dat, buf, 600);
      CheckOffs((i64)l + 200 - 1);
      l += 200;
      rt::blockread(rst, buf, 200);
      rt::blockwrite(dat, buf, 200);
      uVPAData::OpenW(dis, rt::PStr<24>(rt::lit("RACE.NM")), uAuxF::Yes);
      CheckOffs((i64)l + 682 - 1);
      l += 682;
      rt::blockread(rst, buf, 682);
      rt::blockwrite(dis, buf, 682);
      rt::truncate(dis);
      uVPAData::CloseData(dis);
      CheckOffs((i64)l + 7800 - 1);
      l += 7800;
      for (rt::Up f36(i, 1, 100); f36.go; f36.next()) {
        rt::blockread(rst, buf, uVPAData::URecordSize);
        rt::blockwrite(dat, buf, uVPAData::URecordSize);
      }
      CheckOffs((i64)l + 4 - 1);
      rt::blockread(rst, &nn, 4);
      l += 4;
      rt::blockwrite(dat, &nn, 4);
      rt::blockwrite(dat, &zpad, 16);
      // skip +16 bytes
      if (rt::cmp(rt::sv(rt::as<rt::Arr<Char,1,4>>(nn)), rt::sv(uRST_TRN::c.ExtraTargetSig)) == 0) {
        CheckOffs((i64)l + 4 - 1);
        rt::blockread(rst, &nn, 4);
        rt::blockwrite(dat, &nn, 4);
        n = nn;
        CheckOffs((i64)l + 4 + (i32)n * uVPAData::STRecordSize - 1);
        l += 4 + (i32)n * uVPAData::STRecordSize;
        for (rt::Up f37(i, 1, n); f37.go; f37.next()) {
          rt::blockread(rst, buf, uVPAData::STRecordSize);
          rt::blockwrite(dat, buf, uVPAData::STRecordSize);
        }
      }
      rt::blockwrite(dat, &tail2, 10);
      rt::truncate(dat);
      uVPAData::CloseData(dat);
      l = (i64)content.leech - 1;
      if (l >= 0 && l < fs) {
        CheckOffs((i64)l + 4 - 1);
        rt::seek(rst, l);
        rt::blockread(rst, &nn, 4);
        CheckOffs((i64)l + 4 + nn - 1);
        uVPAData::OpenW(dat, rt::PStr<24>(rt::cat(rt::lit("LEECH"), rt::sv(plstr), rt::lit(".DAT"))), uAuxF::Yes);
        while (nn > 0) {
          if (nn > BufSize) {
            l = BufSize;
          } else {
            l = nn;
          }
          rt::blockread(rst, buf, l);
          rt::blockwrite(dat, buf, l);
          nn -= l;
        }
        rt::truncate(dat);
        uVPAData::CloseData(dat);
      }
      // 4.1.73: A3 - SKORE: Ufos 101 and up -> SKOREn.DAT (file layout as written by PCC2ng
      // game/v3/unpacker.cpp unpackSkore, (C) Stefan Reuther & contributors, PCC II License)
      l = (i64)content.xufo - 1;
      n = 0;
      if (l >= 0 && (i64)l + 2 <= fs) {
        rt::seek(rst, l);
        rt::blockread(rst, &n, 2);
      }
      if (n > 100 && n <= 1000 && (i64)l + 2 + (i32)(n - 100) * uVPAData::URecordSize <= fs) {
        uVPAData::OpenW(dat, rt::PStr<24>(rt::cat(rt::lit("SKORE"), rt::sv(plstr), rt::lit(".DAT"))), uAuxF::Yes);
        rt::fill(buf, 105, (int)0);
        (*rt::nn(buf))[97] = 121;
        (*rt::nn(buf))[98] = 65;
        (*rt::nn(buf))[99] = 109;
        (*rt::nn(buf))[100] = 115;
        (*rt::nn(buf))[101] = 122;
        rt::move(&n, &(*rt::nn(buf))[102], 2);
        k = 1;
        rt::move(&k, &(*rt::nn(buf))[104], 2);
        // result version >= 1
        rt::blockwrite(dat, buf, 105);
        for (rt::Up f38(i, 101, n); f38.go; f38.next()) {
          rt::blockread(rst, buf, uVPAData::URecordSize);
          rt::blockwrite(dat, buf, uVPAData::URecordSize);
        }
        rt::truncate(dat);
        uVPAData::CloseData(dat);
      } else {
        rt::assign(dat, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("SKORE"), rt::sv(plstr), rt::lit(".DAT")));
        rt::erase(dat);
        if (rt::ioresult() != 0) {
          ;
        }
      }
    } else {
      rt::assign(dat, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("KORE"), rt::sv(plstr), rt::lit(".DAT")));
      rt::erase(dat);
      if (rt::ioresult() == 0) {
        ;
      }
    }
    if (uVPAData::OpenRW(dat, rt::PStr<24>(rt::lit("..\\SNOOKER.DAT")), uAuxF::No)) {
      rt::blockread(dat, &k, 2);
      for (rt::Up f39(i, 1, 40); f39.go; f39.next()) {
        rt::blockread(dat, &stamp1, 18);
        if (rt::cmp(rt::sv(stamp1), rt::sv(stamp)) == 0) {
          k = 0;
          break;
        }
      }
      if (k != 0) {
        ++k;
        if (k > 40) {
          k = 1;
        }
        rt::seek(dat, 0);
        rt::blockwrite(dat, &k, 2);
        rt::seek(dat, (k - 1) * 18 + 2);
        rt::blockwrite(dat, &stamp, 18);
      }
      uVPAData::CloseData(dat);
    }
    if (!uVPAData::OpenRW(dat, rt::PStr<24>(rt::lit("INIT.TMP")), uAuxF::No)) {
      uVPAData::OpenW(dat, rt::PStr<24>(rt::lit("INIT.TMP")), uAuxF::Yes);
      rt::fill(buf, 22, (int)0);
      rt::blockwrite(dat, buf, 22);
    }
    rt::seek(dat, (race - 1) * 2);
    i = 1;
    rt::blockwrite(dat, &i, 2);
    uVPAData::CloseData(dat);
    uVPAData::CloseData(rst);
    rt::freemem((void*)buf);
    if (uRST_TRN::c.DeleteRST) {
      rt::writeln(rt::Output, {rt::fs(rt::lit("Deleting ")), rt::fs(rt::sv(uVPAData::c.addir)), rt::fs(rt::lit("PLAYER")), rt::fs(rt::sv(plstr)), rt::fs(rt::lit(".RST..."))});
      rt::erase(rst);
      if (rt::ioresult() == 0) {
        ;
      }
    }
    rt::sassign(snm_, rt::cat(rt::lit("VPA64SNM"), rt::sv(plstr), rt::lit(".DAT")));
    rt::sassign(snb_, rt::cat(rt::lit("VPA64SNB"), rt::sv(plstr), rt::lit(".DAT")));
    if (uVPAData::OpenRW(dat, rt::PStr<24>(rt::sv(snm_)), uAuxF::No)) {
      uVPAData::CloseData(dat);
      if (!uRST_TRN::DeScrambleShipNames(race)) {
        uVPAData::OpenRW(dat, rt::PStr<24>(rt::sv(snm_)), uAuxF::Yes);
        fs = rt::filesize(dat);
        uVPAData::CheckMem(fs);
        rt::getmem(buf, fs);
        rt::blockread(dat, buf, fs);
        uVPAData::CloseData(dat);
        rt::erase(dat);
        if (rt::ioresult() == 0) {
          ;
        }
        if (!uVPAData::OpenRW(dat, rt::PStr<24>(rt::sv(snb_)), uAuxF::No)) {
          uVPAData::OpenW(dat, rt::PStr<24>(rt::sv(snb_)), uAuxF::Yes);
        } else {
          rt::seek(dat, rt::filesize(dat));
        }
        rt::blockwrite(dat, buf, fs);
        uVPAData::CloseData(dat);
        rt::rename(dat, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(snm_)));
        if (rt::ioresult() == 0) {
          ;
        }
        uRST_TRN::DeScrambleShipNames(race);
      }
      rt::assign(dat, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(snb_)));
      rt::erase(dat);
      if (rt::ioresult() == 0) {
        ;
      }
      rt::assign(dat, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(snm_)));
      rt::rename(dat, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(snb_)));
      if (rt::ioresult() == 0) {
        ;
      }
    }
    uExtFeat::ExtFeatUnpackRSTEndHook(race);
  }
};
void UnpackRST(i16 race) {
  UnpackRST_F f_{race};
  f_.run();
}

void init_() {
}

void fini_() {
}
void reset_() {
  rt::reinit(c);
}
}}
