// Part of GodPlanets. First version translated from vpa64/src/cc/phostm.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// ---------------------------------------------------------------------------
// P l a n e t s   C o m m a n d   C e n t e r
// 1999-2003 by Streu
// ---------------------------------------------------------------------------
// PHost Support - Command Processor
// (and some stuff for THost)
// ---------------------------------------------------------------------------
#include "PHostM.h"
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
namespace uPHostM {
V_ v;
C_ c;
using TQEntryArray = rt::Arr<uUtilFmt::Util39QueueEntry,1,2047>;
Bool ParseCmdFileLine(rt::PStr<255> S);
void FreePHostCommand(uPHostM::TPHostCommand* p);
Bool IsUniqId(i16 cmd);
void MailPHostCommands();
void SavePHostCommandsI(uPHostM::TPHostCommand* phc);
uPHostM::TRemoteControlSetting GetRCFlag(i16 SID);
#pragma pack(push,1)
struct PV {
  i16 wortanfang;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  rt::Arr<rt::PStr<7>,1,4> rcNames = {{rt::PStr<7>(rt::lit("allow")), rt::PStr<7>(rt::lit("forbid")), rt::PStr<7>(rt::lit("drop")), rt::PStr<7>(rt::lit("control"))}};
  rt::Arr<u8,0,7> rc2State = {{1, 2, 3, 3, 4, 4, 4, 2}};
  rt::Arr<u8,0,7> rc2newState = {{2, 1, 4, 4, 3, 3, 3, 1}};
  uPHostM::TBattleResult* battle_results = nullptr;
  uPHostM::TQEntryArray* queue = nullptr;
  rt::Arr<uPHostM::TUnitScore*,0,1> unit_scores = {{nullptr, nullptr}};
  rt::Arr<u8,0,16> SetPHostCmd_phost_Order = {{0, 1, 2, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}};
  rt::Arr<rt::PStr<6>,1,3> PHostCommandString_rnId = {{rt::PStr<6>(rt::lit("long ")), rt::PStr<6>(rt::lit("short ")), rt::PStr<6>(rt::lit("adj "))}};
  u16 SavePHostCommandsI_crlf = 2573;
};
#pragma pack(pop)
static PC pc;

// Free a PHost command
void FreePHostCommand(uPHostM::TPHostCommand* p) {
  rt::freemem((void*)p);
}

Bool IsUniqId(i16 cmd) {
  Bool IsUniqId_r;
  IsUniqId_r = cmd != uPHostM::phc_Other && cmd != uPHostM::phc_SendFile;
  return IsUniqId_r;
}

// Return pointer to PHost command CMD/ID, or NIL if no such thing.
uPHostM::TPHostCommand* GetPHostCmd(i16 cmd, i16 id) {
  uPHostM::TPHostCommand* p;
  uPHostM::TPHostCommand* GetPHostCmd_r;
  if (!uPHostM::IsUniqId(cmd)) {
    GetPHostCmd_r = nullptr;
  } else {
    p = uPHostM::c.phc;
    while (p != nullptr && (rt::nn(p)->Id != id || rt::nn(p)->Cmd != cmd)) {
      p = rt::nn(p)->Next;
    }
    GetPHostCmd_r = p;
  }
  return GetPHostCmd_r;
}

// Create a PHost command with CMD/ID and ARG; returns command or NIL
// if out of memory.
// Not the most efficient way (runs through list twice); that should be
// improved someday.
uPHostM::TPHostCommand* SetPHostCmd(i16 cmd, i16 id, const rt::PStr<255>& Arg) {
  uPHostM::TPHostCommand* p;
  uPHostM::TPHostCommand* q;
  uPHostM::TPHostCommand* SetPHostCmd_r;
  if (uPHostM::IsUniqId(cmd)) {
    uPHostM::RemovePHostCmd(cmd, id);
  }
  p = (uPHostM::TPHostCommand*)uVPACC::Malloc(uPHostM::phostcommand_Fixed1 + Arg.len);
  if (p != nullptr) {
    rt::nn(p)->Cmd = cmd;
    rt::nn(p)->Id = id;
    rt::sassign(rt::nn(p)->Arg, rt::sv(Arg));
    if (uPHostM::c.phc == nullptr || uPHostM::pc.SetPHostCmd_phost_Order[cmd] < uPHostM::pc.SetPHostCmd_phost_Order[rt::nn(uPHostM::c.phc)->Cmd]) {
      rt::nn(p)->Next = uPHostM::c.phc;
      uPHostM::c.phc = p;
    } else {
      q = uPHostM::c.phc;
      while (rt::nn(q)->Next != nullptr && uPHostM::pc.SetPHostCmd_phost_Order[cmd] >= uPHostM::pc.SetPHostCmd_phost_Order[rt::nn(rt::nn(q)->Next)->Cmd]) {
        q = rt::nn(q)->Next;
      }
      rt::nn(p)->Next = rt::nn(q)->Next;
      rt::nn(q)->Next = p;
    }
  }
  SetPHostCmd_r = p;
  return SetPHostCmd_r;
}

// Load CMDx.TXT from the game directory
// Returns true when there were errors
Bool LoadPHostCommands() {
  uVPACC::TDosStream td;
  uPHostM::TPHostCommand* p;
  uccFileUtil::TBuf buf;
  rt::PStr<255> s;
  Bool LoadPHostCommands_r;
  LoadPHostCommands_r = false;
  uPHostM::c.phc = nullptr;
  td.Init(rt::cat(rt::sv(rt::as<rt::PStr<67>>(uVPAData::c.addir)), rt::lit("cmd"), rt::sv(rt::as<rt::PStr<2>>(uVPAData::v.plstr)), rt::lit(".txt")), uVPACC::stOpenRead);
  if (td.status != 0) {
    return LoadPHostCommands_r;
  }
  uccFileUtil::InitBuf(&td, buf);
  while (uccFileUtil::c.FileError == 0) {
    uccFileUtil::ReadStr(&td, s, buf);
    if (!uPHostM::ParseCmdFileLine(s)) {
      goto L_break;
    }
  }
  L_break:;
  td.Done();
  return LoadPHostCommands_r;
}

// Return string corresponding to PHost command p
struct PHostCommandString_F {
  uPHostM::TPHostCommand* p;
  rt::PStr<7> S7;
  rt::PStr<255> PHostCommandString_r;
  rt::PStr<255> MakeCommand(rt::PStr<15> cmd, const rt::PStr<255>& app) {
    rt::PStr<255> MakeCommand_r;
    while (cmd.len > 2 && cmd.len + app.len >= 40) {
      --cmd[0];
    }
    rt::sassign(MakeCommand_r, rt::cat(rt::sv(cmd), rt::lit(" "), rt::sv(app)));
    return MakeCommand_r;
  }
  rt::PStr<255> run() {
    rt::str(rt::fi(rt::nn(p)->Id), S7);
    switch (rt::nn(p)->Cmd) {
    case uPHostM::phc_Other: {
      rt::sassign(PHostCommandString_r, rt::sv(rt::nn(p)->Arg));
      break;
    }
    case uPHostM::phc_Language: {
      rt::sassign(PHostCommandString_r, rt::cat(rt::lit("language "), rt::sv(rt::nn(p)->Arg)));
      break;
    }
    case uPHostM::phc_SendConfig: {
      rt::sassign(PHostCommandString_r, rt::lit("send config"));
      break;
    }
    case uPHostM::phc_SendRacenames: {
      rt::sassign(PHostCommandString_r, rt::lit("send racenames"));
      break;
    }
    case uPHostM::phc_SendFcodes: {
      rt::sassign(PHostCommandString_r, rt::lit("send fcodes"));
      break;
    }
    case uPHostM::phc_SetRaceName: {
      rt::sassign(PHostCommandString_r, rt::sv(MakeCommand(rt::PStr<15>(rt::lit("race")), rt::cat(rt::sv(uPHostM::pc.PHostCommandString_rnId[rt::nn(p)->Id]), rt::sv(rt::nn(p)->Arg)))));
      break;
    }
    case uPHostM::phc_Filter: {
      rt::sassign(PHostCommandString_r, rt::cat(rt::lit("filter "), rt::sv(rt::nn(p)->Arg)));
      break;
    }
    case uPHostM::phc_ConfigAlly: {
      rt::sassign(PHostCommandString_r, rt::cat(rt::lit("allies config "), rt::sv(S7), rt::lit(" "), rt::sv(rt::nn(p)->Arg)));
      break;
    }
    case uPHostM::phc_AddDropAlly: {
      rt::sassign(PHostCommandString_r, rt::cat(rt::lit("allies "), rt::sv(rt::nn(p)->Arg), rt::lit(" "), rt::sv(S7)));
      break;
    }
    case uPHostM::phc_RemoteControl: {
      rt::sassign(PHostCommandString_r, rt::cat(rt::lit("remote "), rt::sv(rt::nn(p)->Arg), rt::lit(" "), rt::sv(S7)));
      break;
    }
    case uPHostM::phc_RemoteDefault: {
      rt::sassign(PHostCommandString_r, rt::cat(rt::lit("remote "), rt::sv(rt::nn(p)->Arg), rt::lit(" default")));
      break;
    }
    case uPHostM::phc_Beamup: {
      rt::sassign(PHostCommandString_r, rt::sv(MakeCommand(rt::PStr<15>(rt::lit("beamup")), rt::cat(rt::sv(S7), rt::lit(" "), rt::sv(rt::nn(p)->Arg)))));
      break;
    }
    case uPHostM::phc_GiveShip: {
      rt::sassign(PHostCommandString_r, rt::cat(rt::lit("give ship "), rt::sv(S7), rt::lit(" to "), rt::sv(rt::nn(p)->Arg)));
      break;
    }
    case uPHostM::phc_GivePlanet: {
      rt::sassign(PHostCommandString_r, rt::cat(rt::lit("give planet "), rt::sv(S7), rt::lit(" to "), rt::sv(rt::nn(p)->Arg)));
      break;
    }
    case uPHostM::phc_TAlliance: {
      rt::sassign(PHostCommandString_r, rt::cat(rt::lit("$thost-allies "), rt::sv(rt::nn(p)->Arg)));
      break;
    }
    case uPHostM::phc_SendFile: {
      rt::sassign(PHostCommandString_r, rt::cat(rt::lit("$send-file "), rt::sv(rt::nn(p)->Arg)));
      break;
    }
    case uPHostM::phc_Enemies: {
      rt::sassign(PHostCommandString_r, rt::cat(rt::lit("enemies "), rt::sv(rt::nn(p)->Arg), rt::lit(" "), rt::sv(S7)));
      break;
    }
    default: {
      PHostCommandString_r.len = 0;
      break;
    }
    }
    return PHostCommandString_r;
  }
};
rt::PStr<255> PHostCommandString(uPHostM::TPHostCommand* p) {
  PHostCommandString_F f_{p};
  return f_.run();
}

// Mail all PHost commands (=send them in outbox). Marks all sent commands
// with phc_IgnoreTag.
void MailPHostCommands() {
  uPHostM::TPHostCommand* p;
  rt::PStr<63> S;
  uMsgWin::TChar tc;
}

// Save PHost commands pointed to by phc into game directory
void SavePHostCommandsI(uPHostM::TPHostCommand* phc) {
  uPHostM::TPHostCommand* p;
  uVPACC::TDosStream td;
  i16 count;
  rt::PStr<255> S;
  count = 0;
  p = phc;
  while (p != nullptr) {
    if ((rt::nn(p)->Cmd & uPHostM::phc_IgnoreTag) == 0) {
      ++count;
    }
    p = rt::nn(p)->Next;
  }
  rt::sassign(S, rt::cat(rt::sv(rt::as<rt::PStr<67>>(uVPAData::c.addir)), rt::lit("cmd"), rt::sv(rt::as<rt::PStr<2>>(uVPAData::v.plstr)), rt::lit(".txt")));
  if (count == 0) {
    // --- Erase file if it would be empty ---
    uccFileUtil::EraseFile(rt::PStr<79>(rt::sv(S)));
  } else {
    // --- Make file ---
    td.Init(S, uVPACC::stCreate);
    // Synch this with ccUnp::SaveTHostAlliance
    rt::sassign(S, rt::cat(rt::lit("# Additional Commands\015\012$time "), rt::sv(uVPAData::c.Stamp), rt::lit("\015\012")));
    td.Write((void*)&S[1], S.len);
    p = phc;
    while (p != nullptr) {
      if ((rt::nn(p)->Cmd & uPHostM::phc_IgnoreTag) == 0) {
        rt::sassign(S, rt::sv(uPHostM::PHostCommandString(p)));
        td.Write((void*)&S[1], S.len);
        td.Write((void*)&uPHostM::pc.SavePHostCommandsI_crlf, 2);
      }
      p = rt::nn(p)->Next;
    }
    td.Done();
    if (td.status != 0) {
      uMsgWin::Warning(rt::PStr<255>(rt::lit("Can't save PHost commands.")));
    }
  }
}

void SavePHostCommands() {
  uPHostM::SavePHostCommandsI(uPHostM::c.phc);
}

// Free PHost commands. Optionally save them before.
void FreePHostCommands(Bool Save) {
  uPHostM::TPHostCommand* p;
  if (Save) {
    uPHostM::SavePHostCommandsI(uPHostM::c.phc);
  }
  // --- free them ---
  while (uPHostM::c.phc != nullptr) {
    p = uPHostM::c.phc;
    uPHostM::c.phc = rt::nn(uPHostM::c.phc)->Next;
    uPHostM::FreePHostCommand(p);
  }
}

// ---------------------------------------------------------------------------
// Get remote control status for ship /sid/ (value at beginning of turn)
uPHostM::TRemoteControlSetting GetRCFlag(i16 SID) {
  i16 i;
  i16 o;
  uPHostM::TRemoteControlSetting GetRCFlag_r;
  i = uVPAData::v.rcflags[SID];
  if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[SID] != nullptr) {
    o = rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[SID])->owner;
  } else {
    o = 0;
  }
  if (i == 0) {
    i = o;
  }
  if (i == 255) {
    if (o == rt::as<i16>(uVPAData::v.player)) {
      GetRCFlag_r = uPHostM::rc_Forbidden;
    } else {
      GetRCFlag_r = uPHostM::rc_OtherForbidden;
    }
  } else if (i == rt::as<i16>(uVPAData::v.player)) {
    if (o == rt::as<i16>(uVPAData::v.player)) {
      GetRCFlag_r = uPHostM::rc_Normal;
    } else {
      GetRCFlag_r = uPHostM::rc_OurRemoteControlled;
    }
  } else if (o == rt::as<i16>(uVPAData::v.player)) {
    GetRCFlag_r = uPHostM::rc_RemoteControlled;
  } else {
    GetRCFlag_r = uPHostM::rc_Other;
  }
  return GetRCFlag_r;
}

// Get remote control status for ship /sid/ (current value, after command
// processing)
uPHostM::TRemoteControlSetting GetNewRCFlag(i16 SID) {
  uPHostM::TPHostCommand* phc;
  i16 i;
  uPHostM::TRemoteControlSetting GetNewRCFlag_r;
  phc = uPHostM::GetPHostCmd(uPHostM::phc_RemoteControl, SID);
  if (phc == nullptr) {
    GetNewRCFlag_r = uPHostM::GetRCFlag(SID);
  } else {
    switch ((Char)(rt::nn(phc)->Arg[1] | 32)) {
    case 'c': {
      GetNewRCFlag_r = uPHostM::rc_Applying;
      break;
    }
    case 'a': {
      GetNewRCFlag_r = uPHostM::rc_Normal;
      break;
    }
    case 'd': {
      GetNewRCFlag_r = uPHostM::rc_Dropping;
      break;
    }
    default: {
      GetNewRCFlag_r = uPHostM::rc_Forbidden;
      break;
    }
    }
  }
  return GetNewRCFlag_r;
}

// Remove PHost command with CMD/ID, if any.
Bool RemovePHostCmd(i16 cmd, i16 id) {
  uPHostM::TPHostCommand* p;
  uPHostM::TPHostCommand* q;
  Bool RemovePHostCmd_r;
  p = uPHostM::c.phc;
  q = nullptr;
  while (p != nullptr && (rt::nn(p)->Cmd != cmd || rt::nn(p)->Id != id)) {
    q = p;
    p = rt::nn(p)->Next;
  }
  if (p != nullptr) {
    if (q == nullptr) {
      uPHostM::c.phc = rt::nn(p)->Next;
    } else {
      rt::nn(q)->Next = rt::nn(p)->Next;
    }
    uPHostM::FreePHostCommand(p);
    RemovePHostCmd_r = true;
  } else {
    RemovePHostCmd_r = false;
  }
  return RemovePHostCmd_r;
}

// Bring ship SID into RC status TARGET.
// TARGET = index into rcNames
// returns TRUE when there was something changed, FALSE if not, possibly
// calls NMemError.
Bool BringShipIntoRCState(i16 sid, i16 target) {
  uPHostM::TRemoteControlSetting i;
  uPHostM::TRemoteControlSetting j;
  Bool BringShipIntoRCState_r;
  BringShipIntoRCState_r = false;
  i = uPHostM::GetRCFlag(sid);
  j = uPHostM::GetNewRCFlag(sid);
  // I am already in correct state
  if (uPHostM::pc.rc2newState[j] == target) {
    return BringShipIntoRCState_r;
  }
  // At the beginning of the turn, I was in the correct state
  if (uPHostM::pc.rc2newState[i] == target) {
    BringShipIntoRCState_r = uPHostM::RemovePHostCmd(uPHostM::phc_RemoteControl, sid);
    return BringShipIntoRCState_r;
  }
  // I can reach the state by issuing a command
  if (uPHostM::pc.rc2State[j] == target) {
    if (uPHostM::SetPHostCmd(uPHostM::phc_RemoteControl, sid, rt::PStr<255>(rt::sv(uPHostM::pc.rcNames[target]))) == nullptr) {
      if (!uVPACC::c.Error) {
        uMsgWin::NMemError();
      }
      return BringShipIntoRCState_r;
    }
    BringShipIntoRCState_r = true;
    return BringShipIntoRCState_r;
  }
  return BringShipIntoRCState_r;
}

// User interface for remote control on ship SID
// BID = invoking button Id
void NRemoteControl(i16 bid, i16 sid) {
  uPHostM::TRemoteControlSetting rc;
  i16 i;
  i16 j;
  i16 cur;
  Bool o;
  rt::PStr<23> S;
  rc = uPHostM::GetNewRCFlag(sid);
  switch (rc) {
  case uPHostM::rc_Forbidden: {
    rt::sassign(S, rt::lit("Allow"));
    break;
  }
  case uPHostM::rc_Normal: {
    rt::sassign(S, rt::lit("Forbid"));
    break;
  }
  case uPHostM::rc_RemoteControlled: {
    rt::sassign(S, rt::lit("Drop"));
    break;
  }
  case uPHostM::rc_Applying: {
    rt::sassign(S, rt::lit("Cancel request for"));
    break;
  }
  case uPHostM::rc_Dropping: {
    rt::sassign(S, rt::lit("Cancel dropping"));
    break;
  }
  case uPHostM::rc_Other: case uPHostM::rc_OtherForbidden: {
    rt::sassign(S, rt::lit("Request"));
    break;
  }
  case uPHostM::rc_OurRemoteControlled: {
    rt::sassign(S, rt::lit("Forbid"));
    break;
  }
  }
  i = uPHostM::pc.rc2State[rc];
  cur = uPHostM::pc.rc2newState[uPHostM::GetRCFlag(sid)];
  o = uMsgWin::NYesNo(rt::cat(rt::sv(S), rt::lit(" remote control of this ship\?")), rt::PStr<63>(rt::lit("Remote Control")));
  if (o) {
    if (cur == i) {
      uPHostM::RemovePHostCmd(uPHostM::phc_RemoteControl, sid);
    } else if (uPHostM::SetPHostCmd(uPHostM::phc_RemoteControl, sid, rt::PStr<255>(rt::sv(uPHostM::pc.rcNames[i]))) == nullptr) {
      uMsgWin::NMemError();
    }
  }
}

void NGive(i16 bid, i16 sid, i16 cmd, i16 owner) {
  uPHostM::TPHostCommand* p;
  i16 gg;
  i16 i;
  p = uPHostM::GetPHostCmd(cmd, sid);
  i = 1;
  if (p != nullptr) {
    rt::val(rt::sv(rt::nn(p)->Arg), gg, i);
  }
  if (i != 0) {
    gg = owner;
  }
  for (rt::Up f1(i, 1, 11); f1.go; f1.next()) {
    if (i == owner) {
      uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::chs(uVPACC::c.Elf[i]), rt::sv(uVPACC::c.SpacerStr), rt::lit("(don't give it away)"))), 7, false);
    } else {
      uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::chs(uVPACC::c.Elf[i]), rt::sv(uVPACC::c.SpacerStr), rt::sv(uVPAData::v.RaceName[i]))), 7, false);
    }
  }
  i = uVPACC::SimpleListbox(rt::PStr<255>(rt::lit("Give to...")), 200, 11, gg);
  if (i > 0 && i != gg) {
    if (i == owner) {
      uPHostM::RemovePHostCmd(cmd, sid);
    } else if (uPHostM::SetPHostCmd(cmd, sid, rt::PStr<255>(rt::sv(uVPACC::itoa(i)))) == nullptr) {
      uMsgWin::NMemError();
    }
  }
}

// ---------------------------------------------------------------------------
// Race name input window
// ===========================================================================
// String match, PHost way: CMD=command, mandatory letters in upper case,
// USR=what user said. Returns true iff matches
Bool PMatch(const rt::PStr<15>& cmd, const rt::PStr<15>& usr) {
  i16 i;
  Bool PMatch_r;
  if (usr.len > cmd.len || rt::empty(usr)) {
    PMatch_r = false;
    return PMatch_r;
  }
  i = 0;
  do {
    ++i;
    if (i > usr.len) {
      PMatch_r = i > cmd.len || (cmd[i] >= 'a' && cmd[i] <= 'z');
      return PMatch_r;
    }
  } while (!(rt::upcase(cmd[i]) != rt::upcase(usr[i])));
  PMatch_r = false;
  return PMatch_r;
}

// after FindWord, contains index of word start
// Find i'th word from s (0=first, 1=second, ...)
rt::PStr<63> FindWord(const rt::PStr<63>& s, i16 i) {
  i16 j;
  i16 k;
  rt::PStr<63> FindWord_r;
  k = 1;
  while (i > 0) {
    while (k <= s.len && s[k] != ' ') {
      ++k;
    }
    while (k <= s.len && s[k] == ' ') {
      ++k;
    }
    --i;
  }
  // k -> Wortanfang
  j = k;
  uPHostM::pv.wortanfang = j;
  while (j <= s.len && s[j] != ' ') {
    ++j;
  }
  rt::sassign(FindWord_r, rt::sv(rt::copy(rt::sv(s), k, j - k)));
  return FindWord_r;
}

// Parse line from command file. Returns false iff reading command file
// should be stopped (=wrong timestamp, maybe).
Bool ParseCmdFileLine(rt::PStr<255> S) {
  Bool ParseCmdFileLine_r;
  uVPACC::Strip1(S);
  if (rt::empty(S) || S[1] == '#') {
    // ... Comment ...
    ParseCmdFileLine_r = true;
    return ParseCmdFileLine_r;
  }
  if (uPHostM::PMatch(rt::PStr<15>(rt::lit("$TIMEstamp")), rt::PStr<15>(rt::sv(uPHostM::FindWord(rt::PStr<63>(rt::sv(S)), 0))))) {
    // ... Timestamp marker ...
    ParseCmdFileLine_r = rt::cmp(rt::sv(uPHostM::FindWord(rt::PStr<63>(rt::sv(S)), 1)), rt::sv(uVPAData::c.Stamp)) == 0;
    return ParseCmdFileLine_r;
  }
  if (uPHostM::ReverseEngineerPHostCommand(rt::PStr<63>(rt::sv(S)), true) == nullptr) {
    // FIXME: out of memory handler
    uPHostM::SetPHostCmd(uPHostM::phc_Other, 0, S);
  }
  ParseCmdFileLine_r = true;
  return ParseCmdFileLine_r;
}

// "Decompile" PHost command. Returns command or NIL
// FROMFILE=true iff we're reading cmdX.txt. The special `$' commands
// should be recognized only there.
uPHostM::TPHostCommand* ReverseEngineerPHostCommand(rt::PStr<63> S, Bool fromfile) {
  i16 i;
  i16 j;
  i16 k;
  rt::PStr<15> verb;
  rt::PStr<15> s1;
  uPHostM::TPHostCommand* ReverseEngineerPHostCommand_r;
  ReverseEngineerPHostCommand_r = nullptr;
  uVPACC::Strip1(rt::as<rt::PStr<255>>(S));
  rt::sassign(verb, rt::sv(uPHostM::FindWord(S, 0)));
  rt::sassign(s1, rt::sv(uPHostM::FindWord(S, 1)));
  // === Special commands from CMDx.TXT file ===
  if (fromfile) {
    if (uPHostM::PMatch(rt::PStr<15>(rt::lit("$THOST-ALLIES")), verb)) {
      ReverseEngineerPHostCommand_r = uPHostM::SetPHostCmd(uPHostM::phc_TAlliance, 0, rt::copy(rt::sv(S), uPHostM::pv.wortanfang, 255));
      return ReverseEngineerPHostCommand_r;
    }
    if (uPHostM::PMatch(rt::PStr<15>(rt::lit("$SEND-File")), verb)) {
      ReverseEngineerPHostCommand_r = uPHostM::SetPHostCmd(uPHostM::phc_SendFile, 0, rt::copy(rt::sv(S), uPHostM::pv.wortanfang, 255));
      return ReverseEngineerPHostCommand_r;
    }
  }
  if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Send")), verb)) {
    // --- send (config|racenames|fcodes) ---
    if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Config")), s1)) {
      ReverseEngineerPHostCommand_r = uPHostM::SetPHostCmd(uPHostM::phc_SendConfig, 0, rt::PStr<255>(rt::sv(uVPACC::c.Leerstring)));
    } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Racenames")), s1)) {
      ReverseEngineerPHostCommand_r = uPHostM::SetPHostCmd(uPHostM::phc_SendRacenames, 0, rt::PStr<255>(rt::sv(uVPACC::c.Leerstring)));
    } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Fcodes")), s1)) {
      ReverseEngineerPHostCommand_r = uPHostM::SetPHostCmd(uPHostM::phc_SendFcodes, 0, rt::PStr<255>(rt::sv(uVPACC::c.Leerstring)));
    }
    return ReverseEngineerPHostCommand_r;
  } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Language")), verb)) {
    // --- language <string> ---
    if (!rt::empty(s1)) {
      ReverseEngineerPHostCommand_r = uPHostM::SetPHostCmd(uPHostM::phc_Language, 0, rt::PStr<255>(rt::sv(s1)));
    }
  } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Filter")), verb)) {
    // --- filter (yes|no) ---
    if (!rt::empty(s1)) {
      ReverseEngineerPHostCommand_r = uPHostM::SetPHostCmd(uPHostM::phc_Filter, 0, rt::PStr<255>(rt::sv(s1)));
    }
  } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Give")), verb)) {
    // --- give (ship|planet) <id> [to] <race> ---
    rt::val(rt::sv(uPHostM::FindWord(S, 2)), i, j);
    if (j == 0) {
      k = 3;
      if (uPHostM::PMatch(rt::PStr<15>(rt::lit("To")), rt::PStr<15>(rt::sv(uPHostM::FindWord(S, 3))))) {
        k = 4;
      }
      if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Ship")), rt::PStr<15>(rt::sv(uPHostM::FindWord(S, 1))))) {
        ReverseEngineerPHostCommand_r = uPHostM::SetPHostCmd(uPHostM::phc_GiveShip, i, rt::PStr<255>(rt::sv(uPHostM::FindWord(S, k))));
      } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Planet")), rt::PStr<15>(rt::sv(uPHostM::FindWord(S, 1))))) {
        ReverseEngineerPHostCommand_r = uPHostM::SetPHostCmd(uPHostM::phc_GivePlanet, i, rt::PStr<255>(rt::sv(uPHostM::FindWord(S, k))));
      }
    }
  } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Allies")), verb)) {
    rt::val(rt::sv(uPHostM::FindWord(S, 2)), i, j);
    if (j == 0) {
      if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Config")), s1)) {
        // --- allies config <race> <string> ---
        if (rt::cmp(rt::sv(uPHostM::FindWord(S, 3)), rt::lit("")) != 0) {
          ReverseEngineerPHostCommand_r = uPHostM::SetPHostCmd(uPHostM::phc_ConfigAlly, i, rt::copy(rt::sv(S), uPHostM::pv.wortanfang, 255));
        }
      } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Add")), s1) || uPHostM::PMatch(rt::PStr<15>(rt::lit("Drop")), s1)) {
        // --- allies (add|drop) <race> ---
        ReverseEngineerPHostCommand_r = uPHostM::SetPHostCmd(uPHostM::phc_AddDropAlly, i, rt::PStr<255>(rt::sv(s1)));
      }
    }
  } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("REmote")), verb)) {
    // --- remote <verb> (<id>|default) ---
    rt::sassign(s1, rt::sv(uPHostM::FindWord(S, 2)));
    if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Default")), s1)) {
      ReverseEngineerPHostCommand_r = uPHostM::SetPHostCmd(uPHostM::phc_RemoteDefault, 0, rt::PStr<255>(rt::sv(uPHostM::FindWord(S, 1))));
    } else {
      rt::sassign(verb, rt::sv(uPHostM::FindWord(S, 1)));
      rt::val(rt::sv(s1), i, j);
      if (j == 0 && (((uPHostM::PMatch(rt::PStr<15>(rt::lit("Control")), verb) || uPHostM::PMatch(rt::PStr<15>(rt::lit("Allow")), verb)) || uPHostM::PMatch(rt::PStr<15>(rt::lit("Forbid")), verb)) || uPHostM::PMatch(rt::PStr<15>(rt::lit("Drop")), verb))) {
        ReverseEngineerPHostCommand_r = uPHostM::SetPHostCmd(uPHostM::phc_RemoteControl, i, rt::PStr<255>(rt::sv(verb)));
      }
    }
  } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("BEamup")), verb)) {
    // --- beamup <sid> <spec> ---
    rt::val(rt::sv(uPHostM::FindWord(S, 1)), i, j);
    if (j == 0 && rt::cmp(rt::sv(uPHostM::FindWord(S, 2)), rt::lit("")) != 0) {
      ReverseEngineerPHostCommand_r = uPHostM::SetPHostCmd(uPHostM::phc_Beamup, i, rt::copy(rt::sv(S), uPHostM::pv.wortanfang, 255));
    }
  } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("RAcename")), verb)) {
    // --- racename (long|short|adj) <name> ---
    if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Long")), s1)) {
      i = 1;
    } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Short")), s1)) {
      i = 2;
    } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Adjective")), s1)) {
      i = 3;
    } else {
      return ReverseEngineerPHostCommand_r;
    }
    if (rt::cmp(rt::sv(uPHostM::FindWord(S, 2)), rt::lit("")) != 0) {
      ReverseEngineerPHostCommand_r = uPHostM::SetPHostCmd(uPHostM::phc_SetRaceName, i, rt::copy(rt::sv(S), uPHostM::pv.wortanfang, 255));
    }
  } else if (uPHostM::PMatch(rt::PStr<15>(rt::lit("ENEmies")), verb)) {
    if (uPHostM::PMatch(rt::PStr<15>(rt::lit("Add")), s1) || uPHostM::PMatch(rt::PStr<15>(rt::lit("Drop")), s1)) {
      i = 2;
      while (true) {
        rt::sassign(verb, rt::sv(uPHostM::FindWord(S, i)));
        if (rt::empty(verb)) {
          break;
        }
        rt::val(rt::sv(verb), j, k);
        if (k == 0 && j > 0 && j <= 11) {
          ReverseEngineerPHostCommand_r = uPHostM::SetPHostCmd(uPHostM::phc_Enemies, j, rt::PStr<255>(rt::sv(s1)));
        }
        ++i;
      }
    }
  }
  return ReverseEngineerPHostCommand_r;
}

// True iff s is a command that tells PHost to process the following lines
// as a message (i.e., we should no longer try to interpret it as commands)
Bool IsPHostMessageIntroducer(rt::PStr<63> S) {
  rt::PStr<15> s1;
  Bool IsPHostMessageIntroducer_r;
  uVPACC::Strip1(rt::as<rt::PStr<255>>(S));
  rt::sassign(s1, rt::sv(uPHostM::FindWord(S, 0)));
  IsPHostMessageIntroducer_r = (uPHostM::PMatch(rt::PStr<15>(rt::lit("RUmour")), s1) || uPHostM::PMatch(rt::PStr<15>(rt::lit("RUmor")), s1)) || uPHostM::PMatch(rt::PStr<15>(rt::lit("Message")), s1);
  return IsPHostMessageIntroducer_r;
}

void AddBattleResult(void* data, u16 size) {
  uPHostM::TBattleResult* p;
  if (size >= 30) {
    p = (uPHostM::TBattleResult*)uVPACC::Malloc((int)sizeof(uPHostM::TBattleResult));
    if (p != nullptr) {
      if (size > (int)sizeof(uUtilFmt::Util7Battle)) {
        size = (int)sizeof(uUtilFmt::Util7Battle);
      }
      rt::nn(p)->Next = uPHostM::pc.battle_results;
      rt::nn(p)->Size = size;
      rt::move(data, &rt::nn(p)->u, size);
      uPHostM::pc.battle_results = p;
    }
  }
}

void FreeBattleResults() {
  uPHostM::TBattleResult* p;
  while (uPHostM::pc.battle_results != nullptr) {
    p = uPHostM::pc.battle_results;
    uPHostM::pc.battle_results = rt::nn(p)->Next;
    rt::freemem((void*)p);
  }
}

void* GetBattleResult(void* vcr) {
  uPHostM::TBattleResult* p;
  void* GetBattleResult_r;
  p = uPHostM::pc.battle_results;
  while (p != nullptr && (((((rt::nn(p)->u.sid1 != ((uVPACC::TVCR*)vcr)->Objs[uVPAData::Left].Id || rt::nn(p)->u.sid2 != ((uVPACC::TVCR*)vcr)->Objs[uVPAData::Right].Id) || rt::nn(p)->u.isplanet2 != ((uVPACC::TVCR*)vcr)->BattleType) || rt::nn(p)->u.owner1 != ((uVPACC::TVCR*)vcr)->Objs[uVPAData::Left].Owner) || rt::nn(p)->u.owner2 != ((uVPACC::TVCR*)vcr)->Objs[uVPAData::Right].Owner) || (rt::nn(p)->Size >= (int)sizeof(uUtilFmt::Util7Battle) && (u16)rt::nn(p)->u.seed != (u16)((uVPACC::TVCR*)vcr)->PsRandSeedInit))) {
    p = rt::nn(p)->Next;
  }
  GetBattleResult_r = p;
  return GetBattleResult_r;
}

void AddBuildQueueEntry(uUtilFmt::Util39QueueEntry& data) {
  if (data.bid <= 0 || data.bid > uVPAData::NUM_PLANETS) {
    return;
  }
  if (uPHostM::pc.queue == nullptr) {
    uPHostM::pc.queue = (uPHostM::TQEntryArray*)uVPACC::Malloc((int)sizeof(uPHostM::TQEntryArray));
    if (uPHostM::pc.queue == nullptr) {
      return;
    }
  }
  (*rt::nn(uPHostM::pc.queue))[data.bid] = data;
}

uUtilFmt::Util39QueueEntry* GetQueueEntry(i16 base) {
  uUtilFmt::Util39QueueEntry* GetQueueEntry_r;
  if (uPHostM::pc.queue != nullptr && base >= 1 && base <= uVPAData::NUM_PLANETS && (*rt::nn(uPHostM::pc.queue))[base].bid == base) {
    GetQueueEntry_r = &(*rt::nn(uPHostM::pc.queue))[base];
  } else {
    GetQueueEntry_r = nullptr;
  }
  return GetQueueEntry_r;
}

void FreeQueueEntries() {
  if (uPHostM::pc.queue != nullptr) {
    rt::freemem((void*)uPHostM::pc.queue);
    uPHostM::pc.queue = nullptr;
  }
}

// Add a unit score.
// ship    true if ship score, false if planet score
// head    header, from util.dat
// count   expected number of entries
// Returns score entry, or null if out of memory.
uPHostM::TUnitScore* AddUnitScore(Bool ship, uUtilFmt::Util49ShipScore head, i16 count) {
  uPHostM::TUnitScore* p;
  uPHostM::TUnitScore* AddUnitScore_r;
  p = uPHostM::GetUnitScore(ship, head.id);
  if (p == nullptr) {
    p = (uPHostM::TUnitScore*)uVPACC::Malloc((int)sizeof(uPHostM::TUnitScore));
    if (p != nullptr) {
      if (count < 16) {
        count = 16;
      }
      rt::nn(p)->data = (uPHostM::TUnitScoreArray*)uVPACC::Malloc(count * (int)sizeof(uPHostM::TUnitScoreEntry));
      if (rt::nn(p)->data == nullptr) {
        rt::freemem((void*)p);
        p = nullptr;
      } else {
        rt::nn(p)->count = 0;
        rt::nn(p)->alloc = count;
        rt::nn(p)->header = head;
        rt::nn(p)->next = uPHostM::pc.unit_scores[ship];
        uPHostM::pc.unit_scores[ship] = p;
      }
    }
  }
  AddUnitScore_r = p;
  return AddUnitScore_r;
}

// Add entry to a unit score
void AddUnitScoreEntry(uPHostM::TUnitScore* score, i16 id, i16 value, i16 turn) {
  i16 i;
  void* p;
  if (score == nullptr) {
    return;
  }
  for (rt::Up f2(i, 1, rt::nn(score)->count); f2.go; f2.next()) {
    if ((*rt::nn(rt::nn(score)->data))[i].id == id) {
      if ((*rt::nn(rt::nn(score)->data))[i].turn <= turn) {
        (*rt::nn(rt::nn(score)->data))[i].value = value;
        (*rt::nn(rt::nn(score)->data))[i].turn = turn;
      }
      return;
    }
  }
  if (rt::nn(score)->count >= rt::nn(score)->alloc) {
    i = rt::nn(score)->alloc + 16;
    p = uVPACC::Realloc(i * (int)sizeof(uPHostM::TUnitScoreEntry), rt::nn(score)->data, rt::nn(score)->alloc * (int)sizeof(uPHostM::TUnitScoreEntry));
    if (p == nullptr) {
      return;
    }
    rt::nn(score)->data = (uPHostM::TUnitScoreArray*)p;
    rt::nn(score)->alloc = i;
  }
  ++rt::nn(score)->count;
  (*rt::nn(rt::nn(score)->data))[rt::nn(score)->count].id = id;
  (*rt::nn(rt::nn(score)->data))[rt::nn(score)->count].value = value;
  (*rt::nn(rt::nn(score)->data))[rt::nn(score)->count].turn = turn;
}

// Free all unit scores
void FreeScores() {
  Bool b;
  uPHostM::TUnitScore* p;
  for (rt::Up f3(b, false, true); f3.go; f3.next()) {
    while (uPHostM::pc.unit_scores[b] != nullptr) {
      p = uPHostM::pc.unit_scores[b];
      uPHostM::pc.unit_scores[b] = rt::nn(p)->next;
      rt::freemem((void*)rt::nn(p)->data);
      rt::freemem((void*)p);
    }
  }
}

// Get handle to a particular unit score
uPHostM::TUnitScore* GetUnitScore(Bool ship, i16 score_id) {
  uPHostM::TUnitScore* p;
  uPHostM::TUnitScore* GetUnitScore_r;
  p = uPHostM::pc.unit_scores[ship];
  while (p != nullptr && rt::nn(p)->header.id != score_id) {
    p = rt::nn(p)->next;
  }
  GetUnitScore_r = p;
  return GetUnitScore_r;
}

// Get entry of a unit score
i16 GetUnitScoreEntry(uPHostM::TUnitScore* e, i16 id, i16* ageptr) {
  i16 i;
  i16 GetUnitScoreEntry_r;
  if (e != nullptr) {
    for (rt::Up f4(i, 1, rt::nn(e)->count); f4.go; f4.next()) {
      if ((*rt::nn(rt::nn(e)->data))[i].id == id) {
        if (ageptr != nullptr) {
          (*rt::nn(ageptr)) = (*rt::nn(rt::nn(e)->data))[i].turn;
        }
        GetUnitScoreEntry_r = (*rt::nn(rt::nn(e)->data))[i].value;
        return GetUnitScoreEntry_r;
      }
    }
  }
  GetUnitScoreEntry_r = -1;
  return GetUnitScoreEntry_r;
}

i16 GetExperienceLevel(Bool ship, i16 id) {
  i16 GetExperienceLevel_r;
  if (false) {
    GetExperienceLevel_r = -1;
  } else {
    GetExperienceLevel_r = uPHostM::GetUnitScoreEntry(uPHostM::GetUnitScore(ship, uUtilFmt::uscore_Experience), id, nullptr);
  }
  return GetExperienceLevel_r;
}

void SaveUnitScores(uPHostM::TProcAnon cb, void* arg) {
  Bool y;
  uPHostM::TUnitScore* p;
  for (rt::Up f5(y, false, true); f5.go; f5.next()) {
    p = uPHostM::pc.unit_scores[y];
    while (p != nullptr) {
      cb(y, rt::nn(p)->header, rt::nn(p)->count, (*rt::nn(rt::nn(p)->data)), arg);
      p = rt::nn(p)->next;
    }
  }
}

void ClearUnitScores(Bool ship, i16 id, i16 before_turn) {
  uPHostM::TUnitScore* p;
  i16 i;
  p = uPHostM::pc.unit_scores[ship];
  while (p != nullptr) {
    for (rt::Up f6(i, 1, rt::nn(p)->count); f6.go; f6.next()) {
      if ((*rt::nn(rt::nn(p)->data))[i].id == id) {
        if ((*rt::nn(rt::nn(p)->data))[i].turn < before_turn) {
          (*rt::nn(rt::nn(p)->data))[i].value = -1;
        }
        break;
      }
    }
    p = rt::nn(p)->next;
  }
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
