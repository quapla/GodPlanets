// Part of GodPlanets. First version translated from vpa64/src/vpa/vpa.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include "VPA.h"
#include "AiExport.h"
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
#include "VPA2.h"
#include "VPA3.h"
#include "VPA4.h"
#include "VPACC.h"
#include "VPAData.h"
#include "VPAExit.h"
#include "VPAInit.h"
namespace GodPlanet {
namespace uVPA {
void WriteHex(u16 w);
void Terminate();
#pragma pack(push,1)
struct PV {
  void* ExitPr0;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  Bool Fault = uAuxF::No;
  rt::Arr<Char,0,15> WriteHex_hexdig = rt::tochars<rt::Arr<Char,0,15>>(rt::lit("0123456789ABCDEF"));
};
#pragma pack(pop)
static PC pc;

void WriteHex(u16 w) {
  i16 i;
  for (rt::Down f1(i, 3, 0); f1.go; f1.next()) {
    rt::write(rt::Output, {rt::fc(uVPA::pc.WriteHex_hexdig[(i64)rt::shru(w, 4 * i) & 15])});
  }
}

void Terminate() {
  rt::exitproc = uVPA::pv.ExitPr0;
  uScreen::CloseGraphics();
  if (rt::exitcode == 216) {
    rt::writeln(rt::Output, {rt::fs(rt::lit("\007ERROR: General Protection Fault. Please report to author."))});
  } else {
    // if ExitCode=249 then Writeln(#7'FATAL ERROR! System crash is possible! Please report to author.') else
    if (rt::exitcode == 250) {
      rt::writeln(rt::Output, {rt::fs(rt::lit("\007ERROR: NOT ENOUGH MEMORY"))});
    } else if (rt::exitcode == 251) {
      rt::writeln(rt::Output, {rt::fs(rt::lit("\007ERROR: Internal memory management fault. Please report to author."))});
    } else if (rt::exitcode == 252) {
      rt::writeln(rt::Output, {rt::fs(rt::lit("\007ERROR: Error writing VPA database"))});
    } else if (rt::exitcode == 253) {
      rt::writeln(rt::Output, {rt::fs(rt::lit("\007ERROR: Error reading VPA database"))});
    } else if (rt::exitcode == 254) {
      rt::writeln(rt::Output, {rt::fs(rt::lit("\007ERROR: VPA database is corrupt"))});
    } else if (rt::exitcode > 0) {
      rt::writeln(rt::Output, {rt::fs(rt::lit("\007Error ")), rt::fi(rt::exitcode), rt::fs(rt::lit(" has occurred. Please report to author."))});
    }
  }
  if (rt::erroraddr != nullptr) {
    rt::write(rt::Output, {rt::fs(rt::lit("Error address is "))});
    uVPA::WriteHex(rt::shrs((i32)(i64)rt::erroraddr, 16));
    rt::write(rt::Output, {rt::fs(rt::lit(":"))});
    uVPA::WriteHex((i32)(i64)rt::erroraddr & 65535);
    rt::writeln(rt::Output, {rt::fs(rt::lit("."))});
  }
  if (!uVPA::pc.Fault && !rt::in(rt::exitcode, {{249,249}, {251,254}})) {
    uVPA::pc.Fault = uAuxF::Yes;
    uVPA::pv.ExitPr0 = rt::exitproc;
    rt::exitproc = (void*)&uVPA::Terminate;
    rt::writeln(rt::Output);
    uVPAExit::SaveAll();
    rt::exitproc = uVPA::pv.ExitPr0;
  }
  rt::exitcode = 0;
  rt::erroraddr = nullptr;
}

void init_() {
  uTPCompat::EarlyLog(rt::PStr<255>(rt::lit("main program")));
  // 4.1.73
  uVPA::pv.ExitPr0 = rt::exitproc;
  rt::exitproc = (void*)&uVPA::Terminate;
  if (uVPAInit::StartVPA()) {
    uVCS::InitVCR();
    uVPA2::DrawMap(uAuxF::Yes);
    uVPAData::StartLog(rt::PStr<255>(rt::lit("checking the simulation")));
    uVPAData::c.StartShow = uAuxF::No;
    if (uSimul::SimStart()) {
      uVPA2::DrawMap(uAuxF::Yes);
    } else {
      uVPA2::DrawMap(uAuxF::Yes);
    }
    if (uVPAData::c.AiRun) {
      uAiExport::Write();
      rt::exitproc = uVPA::pv.ExitPr0;                     // nothing is saved
      rt::halt(0);
    }
    // 4.1.63: the start line goes
    if (!uSimul::GameOverScreen()) {
      // 4.1.68: the final standings
      uSimul::DrawStartHint();
      // 4.1.66: in the start screen, not the page
      uManager::MgrAuto();
    }
    uVPAData::StartLog(rt::PStr<255>(rt::lit("ready (simulation check done)")));
    do {
      uScreen::WriteFreeMem();
      uVPA2::Main();
      switch (uScreen::c.ch) {
      // enter
      case 13: {
        uScrSaver::ScreenSaver();
        break;
      }
      // b
      case 98: case 99: {
        uBuilding::BaseBuild();
        break;
      }
      // f1
      case 15104: {
        uScreen::Help();
        break;
      }
      // _f1	$5400	: DetailedInfo;
      // ^f1
      case 24064: {
        if (uVPAData::c.ltype == uVPAData::LockW || uVPAData::c.ltype == uVPAData::LockS) {
          uDetails::DetailedInfo();
        }
        break;
      }
      // 4.1.73: A3
      // f2
      case 15360: {
        uVPAExit::SaveChanges();
        break;
      }
      // f3
      case 15616: {
        uMessages::ViewMessages();
        break;
      }
      // _f3
      case 22016: {
        uMessages::TransmitObject();
        break;
      }
      // f4
      case 15872: {
        uReport::WriteReport(rt::PStr<79>(rt::lit("")), rt::PStr<79>(rt::lit("")));
        break;
      }
      // f5
      case 16128: {
        uVCS::CombatSimulation();
        break;
      }
      // f10
      case 17408: {
        uScores::ScoreScreens(17408);
        break;
      }
      // 4.1.39
      // ~d
      case 8192: {
        if (!uVPAData::SimBlock()) {
          uScores::ScoreScreens(8192);
        }
        break;
      }
      // 4.1.21, 4.1.39; 4.1.48 not in the simulation
      // ~s
      case 7936: {
        uSimul::SimComparePage(uAuxF::No);
        break;
      }
      // 4.1.48
      // ~r
      case 4864: {
        uManager::ManagerPages();
        break;
      }
      // 4.1.82
      // ~x
      case 11520: {
        if (!uVPAData::SimBlock()) {
          goto brk1;
        }
        break;
      }
      // 4.1.48
      // ~f4
      case 27392: {
        if (!uVPAData::SimBlock()) {
          goto brk1;
        }
        break;
      }
      }
      if (uScreen::c.ch == 2) {
        uVPA2::DrawMap(uAuxF::Yes);
      }
    } while (true);
    brk1:;
  }
  uVPAExit::QuitVPA();
  rt::exitproc = uVPA::pv.ExitPr0;
}

void fini_() {
}
void reset_() {
  rt::reinit(pv);
  rt::reinit(pc);
}
}}
