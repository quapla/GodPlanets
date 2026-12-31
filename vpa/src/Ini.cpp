// Part of GodPlanets. First version translated from vpa64/src/vpa/ini.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// *******************************************************************
// * INI.PAS - Main Part - Ini-Handlings
// *
// * $Id: ini.pas,v 1.12 2013/12/29 06:41:03 sfplanets Exp $
// *
// New unit intended to handle access to all ini-stuff:
// read, store, display and make available entries of ini-files
// and read/write changed ini-files.
// this unit is an early version yet - I think I should change to
// objects to handle the different data-types better, also I need
// some faster search structures and all data-types except bool/boolinv
// need to be implemented. So this file is to be changed by me completely
// from one day to another.
// If saving works we need a function to read in the ini-Files again.
// We needed a new way to read ini-files because the method of config.pas
// is not flexible enough to add new options regularly - I hop this unit
// will do that better.
// BBU
// *
// *********************************************************************
#include "Ini.h"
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
#include "VPAExit.h"
#include "VPAInit.h"
namespace GodPlanet {
namespace uIni {
struct Tini_entry;
using Pini_entry = uIni::Tini_entry*;
#pragma pack(push,1)
struct Tini_entry {
  uIni::Tini_entry* next;
  uIni::ini_files ini_file;
  rt::PStr<20> section;
  rt::PStr<20> name;
  rt::PStr<20> text;
  Bool found;
  Bool changed;
  uIni::ini_sizes size;
  union {
    struct {
      void* buf;
    };
    struct {
      Bool* EBool;
    };
    struct {
      Bool* EBoolinv;
    };
    struct {
      i16* EInt;
    };
  };
};
#pragma pack(pop)
static_assert(sizeof(Tini_entry)==83);
void ini_init_vpa();
rt::PStr<20> ini_issection(uIni::ini_files ini_file, rt::PStr<255> s);
uIni::Tini_entry* ini_findmissing(uIni::ini_files ini_file, rt::PStr<20> section);
rt::PStr<20> ini_valuestr(uIni::Tini_entry* entries);
Bool ini_getvalue(uIni::Tini_entry* entries, rt::PStr<255> s);
uIni::Tini_entry* ini_copy(uIni::Tini_entry* entry1);
Bool ini_equal(uIni::Tini_entry* entry1, uIni::Tini_entry* entry2);
void ini_free(uIni::Tini_entry* entry);
uIni::Tini_entry* ini_checkchanged(uIni::ini_files ini_file, rt::PStr<20> section, rt::PStr<255> s);
uIni::Tini_entry* ini_readentry(uIni::ini_files ini_file, rt::PStr<20> section, rt::PStr<255> s);
#pragma pack(push,1)
struct PV {
  uIni::Tini_entry* ini_entries;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  rt::PStr<255> ini_showmenu_hlpfile = {};
};
#pragma pack(pop)
static PC pc;

void ini_init_vpa() {
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("AutoScroll")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uScreen::c.AutoScroll);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("StickyMouse")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uScreen::c.StickyMouse);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("StickyMouseRange")), rt::PStr<20>(rt::lit("")), uIni::ini_size_int, &uScreen::c.StickyMouseRange);
  // 4.1.71
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("LargePlanets")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uScreen::c.LargePlanets);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("PlanetNames")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uScreen::c.PlanetNames);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("SmallFont")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uScreen::c.UseSmallFont);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("KeepWayPoints")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uVPAInit::c.KeepWayPoints);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("AutoUseGravity")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uScreen::c.AutoUseGravity);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("DullMissions")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uScreen::c.DullMissions);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("DullMessages")), rt::PStr<20>(rt::lit("")), uIni::ini_size_boolinv, &uMessages::c.BlankDeadRaces);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("OptimizeFuel")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uConfig::c.OptimizeFuel);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("AutoAdjustWarp")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uConfig::c.AutoAdjustWarp);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("AltWormholes")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uScreen::c.AltWormholes);
  // ScreenSaverTime:int
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("DeleteRST")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uRST_TRN::c.DeleteRST);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("ScrambleShipNames")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uRST_TRN::c.ScrambleShipNames);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("ShowFinalHappy")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uScreen::c.ShowFinalHappy);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("ShowMaxPop")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uScreen::c.ShowMaxPop);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("ShowColonistPrediction")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uExtFeat::c.ShowColonistPrediction);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("ShowCombatStrength")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uScreen::c.ShowCombatStrength);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("ShowMapBorder")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uExtFeat::c.ShowMapBorder);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("ShowCheckMark")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uExtFeat::c.ShowCheckMark);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("ShowScoreValue")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uExtFeat::c.ShowScoreValue);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("AutoDisapprove")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uExtFeat::c.AutoDisapprove);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("ConfirmNotes")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uExtFeat::c.ConfirmNotes);
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("Interface")), rt::PStr<20>(rt::lit("VcrResultFirst")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uTCombat::c.ResultFirst);
  // ScoringMethod:string
  uIni::ini_add(uIni::ini_file_vpa, rt::PStr<20>(rt::lit("System")), rt::PStr<20>(rt::lit("BadVideoOrMouse")), rt::PStr<20>(rt::lit("")), uIni::ini_size_bool, &uScreen::c.BadVideoOrMouse);
}

// ini_init_vpa
void ini_add(uIni::ini_files ini_file, rt::PStr<20> section, rt::PStr<20> name, rt::PStr<20> text, uIni::ini_sizes size, void* buf) {
  uIni::Tini_entry* entries;
  entries = uIni::pv.ini_entries;
  while (rt::nn(entries)->next != nullptr) {
    entries = rt::nn(entries)->next;
  }
  rt::nn(entries)->ini_file = ini_file;
  rt::sassign(rt::nn(entries)->section, rt::sv(section));
  uStrF::Upper(rt::as<rt::PStr<255>>(rt::nn(entries)->section));
  rt::sassign(rt::nn(entries)->name, rt::sv(name));
  uStrF::Upper(rt::as<rt::PStr<255>>(rt::nn(entries)->name));
  if (rt::empty(text)) {
    rt::sassign(rt::nn(entries)->text, rt::sv(name));
  } else {
    rt::sassign(rt::nn(entries)->text, rt::sv(text));
  }
  rt::nn(entries)->size = size;
  if (buf != nullptr) {
    rt::nn(entries)->buf = buf;
  } else {
    switch (size) {
    case uIni::ini_size_bool: {
      rt::new_(rt::nn(entries)->EBool);
      break;
    }
    case uIni::ini_size_boolinv: {
      rt::new_(rt::nn(entries)->EBoolinv);
      break;
    }
    case uIni::ini_size_int: {
      rt::new_(rt::nn(entries)->EInt);
      break;
    }
    default: {
      buf = nullptr;
      break;
    }
    }
  }
  rt::new_(rt::nn(entries)->next);
  rt::nn(rt::nn(entries)->next)->next = nullptr;
}

// ini_add
void ini_showmenu(uIni::ini_files ini_file, Bool cansave) {
  constexpr int maxline = 20;
  constexpr int maxwidth = 35;
  constexpr int maxentries = 50;
  constexpr rt::SV On_ = rt::lit("On  ");
  constexpr rt::SV Off_ = rt::lit("Off ");
  uIni::Tini_entry* entries;
  rt::Arr<uIni::Tini_entry*,1,50> lines;
  rt::Arr<Bool,1,50> hlpfound;
  i16 linenum;
  i16 controllines;
  rt::PStr<255> tstr;
  Bool leave;
  i16 clr;
  leave = false;
  // todo: keep cursor position after selecting an entry
  while (!leave) {
    uScreen::NewMenu();
    uVPAData::UnLockReservedMemory(uScreen::MenuSize(10, 10, 290, maxline, uAuxF::Yes));
    controllines = 2;
    uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Done")), uptcgraph::Green, uAuxF::No);
    if (cansave) {
      uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("Reload from "), rt::sv(uIni::GetIniFile(ini_file)))), uptcgraph::Green, uAuxF::No);
      uScreen::AddMenuItem(rt::PStr<50>(rt::cat(rt::lit("Save "), rt::sv(uIni::GetIniFile(ini_file)))), uptcgraph::Green, uAuxF::No);
      uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Edit file with 'Edit.com'")), uptcgraph::Green, uAuxF::No);
      controllines = controllines + 3;
    }
    uScreen::AddMenuItem(rt::PStr<50>(rt::lit("------------------------------------")), uptcgraph::Green, uAuxF::No);
    linenum = controllines;
    entries = uIni::pv.ini_entries;
    while (rt::nn(entries)->next != nullptr) {
      if (ini_file == rt::nn(entries)->ini_file) {
        {
          auto& w1 = (*rt::nn(entries));
          // use ini_valuestr here
          switch (w1.size) {
          case uIni::ini_size_bool: {
            if ((*rt::nn(w1.EBool))) {
              rt::sassign(tstr, On_);
            } else {
              rt::sassign(tstr, Off_);
            }
            break;
          }
          case uIni::ini_size_boolinv: {
            if ((*rt::nn(w1.EBoolinv))) {
              rt::sassign(tstr, Off_);
            } else {
              rt::sassign(tstr, On_);
            }
            break;
          }
          case uIni::ini_size_int: {
            rt::sassign(tstr, rt::sv(uStrF::NStr00((*rt::nn(w1.EInt)), rt::PStr<20>(rt::lit("0000")))));
            break;
          }
          }
          // case
          if (w1.ini_file == uIni::ini_file_vpahelp) {
            if (rt::cmp(rt::sv(tstr), rt::lit("Off ")) == 0) {
              clr = uptcgraph::Red;
              rt::sassign(tstr, rt::lit("N/A  "));
              hlpfound[linenum + 1] = false;
            } else {
              clr = uptcgraph::Green;
              hlpfound[linenum + 1] = true;
              if (linenum > controllines + 1) {
                rt::sassign(tstr, rt::cat(rt::lit("Help"), rt::sv(uStrF::NStr(linenum - controllines))));
              } else {
                rt::sassign(tstr, rt::lit("Exec "));
              }
            }
          } else {
            clr = uptcgraph::Yellow;
          }
          rt::sassign(tstr, rt::cat(rt::sv(tstr), rt::lit(" : "), rt::sv(w1.text)));
          uScreen::AddMenuItem(rt::PStr<50>(rt::sv(tstr)), clr, uAuxF::No);
          linenum = linenum + 1;
          lines[linenum] = entries;
          if (linenum >= 49) {
            uScreen::AddMenuItem(rt::PStr<50>(rt::lit("Too much entries - report to author")), uptcgraph::Red, uAuxF::No);
            lines[linenum + 1] = entries;
            break;
          }
        }
      }
      entries = rt::nn(entries)->next;
    }
    uScreen::ChooseMenu(10, 10, 10, 290, maxline, uptcgraph::White, uptcgraph::Yellow, 1, uAuxF::No, uAuxF::Yes, -1);
    if (uScreen::v.MenuKey != 27 && uScreen::v.MenuValue < maxentries) {
      if (uScreen::v.MenuValue > controllines) {
        {
          auto& w2 = (*rt::nn(lines[uScreen::v.MenuValue]));
          if (w2.ini_file == uIni::ini_file_vpahelp) {
            if (hlpfound[1 + controllines] && hlpfound[uScreen::v.MenuValue]) {
              uScreen::PortRestoreCrtMode();
              // files are here
              if (uScreen::v.MenuValue - controllines == 1) {
                rt::sassign(uIni::pc.ini_showmenu_hlpfile, rt::lit("  "));
              } else {
                rt::sassign(uIni::pc.ini_showmenu_hlpfile, rt::sv(w2.name));
              }
              uDos::Exec(rt::PStr<255>(rt::sv(rt::nn(lines[1 + controllines])->name)), uIni::pc.ini_showmenu_hlpfile);
              if (uDos::v.DosError != 0) {
                rt::writeln(rt::Output, {rt::fs(rt::cat(rt::lit("Can't run "), rt::sv(rt::nn(lines[1 + controllines])->name), rt::lit(" "), rt::sv(uIni::pc.ini_showmenu_hlpfile), rt::lit("(DOS Error "), rt::sv(uStrF::NStr0(uDos::v.DosError)), rt::lit(")")))});
                uScreen::PressAnyKey();
              }
              if (uVPAData::c.customBGI) {
                uScreen::PortSetGraphMode(uVPAData::v.bgiMode);
              } else if (!uVPAData::c.useSVGA) {
                uScreen::PortSetGraphMode(uptcgraph::VGAHi);
              } else {
                uScreen::PortSetGraphMode(uScreen::gmVesa640x480x256);
              }
              uScreen::NewMenu();
              uVPAData::LockReservedMemory();
              uVPA2::ResetMouseAndVideo();
              return;
            }
          } else {
            switch (w2.size) {
            case uIni::ini_size_bool: {
              (*rt::nn(w2.EBool)) = !(*rt::nn(w2.EBool));
              break;
            }
            case uIni::ini_size_boolinv: {
              (*rt::nn(w2.EBoolinv)) = !(*rt::nn(w2.EBoolinv));
              break;
            }
            case uIni::ini_size_int: {
              // Quapla: Valid 0-5000 only
              (*rt::nn(w2.EInt)) = (*rt::nn(w2.EInt)) + 1000;
              if ((*rt::nn(w2.EInt)) > 5000) {
                (*rt::nn(w2.EInt)) = 0;
              }
              break;
            }
            }
            // case
            w2.changed = true;
          }
        }
      } else {
        if (uScreen::v.MenuValue == 1) {
          leave = true;
        }
        if (uScreen::v.MenuValue == 2 && cansave) {
          uIni::ini_read(ini_file);
        }
        if (uScreen::v.MenuValue == 3 && cansave) {
          uIni::ini_save(ini_file);
        }
        if (uScreen::v.MenuValue == 4 && cansave) {
          uScreen::PortRestoreCrtMode();
          uDos::Exec(rt::PStr<255>(rt::lit("edit.com")), uIni::GetIniFile(ini_file));
          if (uDos::v.DosError != 0) {
            rt::writeln(rt::Output, {rt::fs(rt::cat(rt::lit("Can't run 'edit.com' "), rt::sv(uIni::GetIniFile(ini_file)), rt::lit("(DOS Error "), rt::sv(uStrF::NStr0(uDos::v.DosError)), rt::lit(")")))});
            uScreen::PressAnyKey();
          } else {
            uIni::ini_read(uIni::ini_file_vpahelp);
            uIni::Check_VPAHelp();
          }
          if (uVPAData::c.customBGI) {
            uScreen::PortSetGraphMode(uVPAData::v.bgiMode);
          } else if (!uVPAData::c.useSVGA) {
            uScreen::PortSetGraphMode(uptcgraph::VGAHi);
          } else {
            uScreen::PortSetGraphMode(uScreen::gmVesa640x480x256);
          }
          uScreen::NewMenu();
          uVPAData::LockReservedMemory();
          uVPA2::ResetMouseAndVideo();
          return;
        }
      }
    } else if (uScreen::v.MenuKey == 27 || uScreen::v.MenuValue < controllines) {
      leave = true;
    }
    uScreen::NewMenu();
    uVPAData::LockReservedMemory();
  }
}

// ini_showmenu
Bool ini_initialized(uIni::ini_files ini_file) {
  uIni::Tini_entry* entries;
  Bool ini_initialized_r;
  entries = uIni::pv.ini_entries;
  while (rt::nn(entries)->next != nullptr) {
    if (rt::nn(entries)->ini_file == ini_file) {
      ini_initialized_r = true;
      return ini_initialized_r;
    }
    entries = rt::nn(entries)->next;
  }
  ini_initialized_r = false;
  return ini_initialized_r;
}

rt::PStr<20> ini_issection(uIni::ini_files ini_file, rt::PStr<255> s) {
  rt::PStr<20> ini_issection_r;
  uStrF::Trim(s);
  if (s[1] == '[' && s[rt::as<u8>(s)] == ']') {
    --rt::as<u8>(s);
    rt::del(s, 1, 1);
    uStrF::Trim(s);
    uStrF::Upper(s);
    rt::sassign(ini_issection_r, rt::sv(s));
  } else {
    ini_issection_r.len = 0;
  }
  return ini_issection_r;
}

// ini_issection
uIni::Tini_entry* ini_findmissing(uIni::ini_files ini_file, rt::PStr<20> section) {
  uIni::Tini_entry* entries;
  uIni::Tini_entry* ini_findmissing_r;
  entries = uIni::pv.ini_entries;
  while (rt::nn(entries)->next != nullptr) {
    if (rt::nn(entries)->ini_file == ini_file && rt::nn(entries)->found == false && (rt::empty(section) || rt::cmp(rt::sv(section), rt::sv(rt::nn(entries)->section)) == 0)) {
      ini_findmissing_r = entries;
      return ini_findmissing_r;
    }
    entries = rt::nn(entries)->next;
  }
  ini_findmissing_r = nullptr;
  return ini_findmissing_r;
}

rt::PStr<20> ini_valuestr(uIni::Tini_entry* entries) {
  rt::PStr<20> s;
  rt::PStr<20> ini_valuestr_r;
  s.len = 0;
  switch (rt::nn(entries)->size) {
  case uIni::ini_size_bool: {
    if ((*rt::nn(rt::nn(entries)->EBool))) {
      rt::sassign(s, rt::lit("Yes"));
    } else {
      rt::sassign(s, rt::lit("No"));
    }
    break;
  }
  case uIni::ini_size_boolinv: {
    if ((*rt::nn(rt::nn(entries)->EBoolinv))) {
      rt::sassign(s, rt::lit("No"));
    } else {
      rt::sassign(s, rt::lit("Yes"));
    }
    break;
  }
  case uIni::ini_size_int: {
    rt::sassign(s, rt::sv(uStrF::NStr00((*rt::nn(rt::nn(entries)->EInt)), rt::PStr<20>(rt::lit("0000")))));
    break;
  }
  }
  // case
  rt::sassign(ini_valuestr_r, rt::sv(s));
  return ini_valuestr_r;
}

Bool ini_getvalue(uIni::Tini_entry* entries, rt::PStr<255> s) {
  Bool ok;
  Bool ini_getvalue_r;
  ok = true;
  switch (rt::nn(entries)->size) {
  case uIni::ini_size_bool: {
    uStrF::Upper(s);
    (*rt::nn(rt::nn(entries)->EBool)) = ((((rt::cmp(rt::sv(s), rt::lit("YES")) == 0 || rt::cmp(rt::sv(s), rt::lit("ON")) == 0) || rt::cmp(rt::sv(s), rt::lit("RULEZ")) == 0) || rt::cmp(rt::sv(s), rt::lit("EXTERNAL")) == 0) || rt::cmp(rt::sv(s), rt::lit("ALLIES")) == 0) || rt::cmp(rt::sv(s), rt::lit("TRUE")) == 0;
    break;
  }
  case uIni::ini_size_boolinv: {
    uStrF::Upper(s);
    (*rt::nn(rt::nn(entries)->EBoolinv)) = !(((((rt::cmp(rt::sv(s), rt::lit("YES")) == 0 || rt::cmp(rt::sv(s), rt::lit("ON")) == 0) || rt::cmp(rt::sv(s), rt::lit("RULEZ")) == 0) || rt::cmp(rt::sv(s), rt::lit("EXTERNAL")) == 0) || rt::cmp(rt::sv(s), rt::lit("ALLIES")) == 0) || rt::cmp(rt::sv(s), rt::lit("TRUE")) == 0);
    break;
  }
  case uIni::ini_size_int: {
    (*rt::nn(rt::nn(entries)->EInt)) = uStrF::Value(rt::PStr<20>(rt::sv(s)));
    break;
  }
  default: {
    {
      rt::writeln(rt::Output, {rt::fs(rt::lit("ini_size_error: ini_getvalue"))});
      ok = false;
    }
    break;
  }
  }
  if (!ok) {
    rt::writeln(rt::Output, {rt::fs(rt::lit("Could not understand \"")), rt::fs(rt::sv(s)), rt::fs(rt::lit("\" (")), rt::fs(rt::sv(rt::nn(entries)->text)), rt::fs(rt::lit(")"))});
  }
  ini_getvalue_r = ok;
  return ini_getvalue_r;
}

// ini_getvalue
uIni::Tini_entry* ini_copy(uIni::Tini_entry* entry1) {
  uIni::Tini_entry* entry2;
  uIni::Tini_entry* ini_copy_r;
  rt::new_(entry2);
  (*rt::nn(entry2)) = (*rt::nn(entry1));
  switch (rt::nn(entry1)->size) {
  case uIni::ini_size_bool: {
    rt::new_(rt::nn(entry2)->EBool);
    (*rt::nn(rt::nn(entry2)->EBool)) = (*rt::nn(rt::nn(entry1)->EBool));
    break;
  }
  case uIni::ini_size_boolinv: {
    rt::new_(rt::nn(entry2)->EBoolinv);
    (*rt::nn(rt::nn(entry2)->EBoolinv)) = (*rt::nn(rt::nn(entry1)->EBoolinv));
    break;
  }
  case uIni::ini_size_int: {
    rt::new_(rt::nn(entry2)->EInt);
    (*rt::nn(rt::nn(entry2)->EInt)) = (*rt::nn(rt::nn(entry1)->EInt));
    break;
  }
  default: {
    {
      rt::writeln(rt::Output, {rt::fs(rt::lit("ini_size_error: ini_copy"))});
    }
    break;
  }
  }
  rt::nn(entry2)->size = rt::nn(entry1)->size;
  rt::sassign(rt::nn(entry2)->text, rt::sv(rt::nn(entry1)->text));
  ini_copy_r = entry2;
  return ini_copy_r;
}

// ini_copy
Bool ini_equal(uIni::Tini_entry* entry1, uIni::Tini_entry* entry2) {
  Bool ini_equal_r;
  if (rt::nn(entry1)->size != rt::nn(entry2)->size) {
    ini_equal_r = false;
    rt::writeln(rt::Output, {rt::fs(rt::lit("Different size"))});
    return ini_equal_r;
  }
  switch (rt::nn(entry1)->size) {
  case uIni::ini_size_bool: {
    ini_equal_r = (*rt::nn(rt::nn(entry2)->EBool)) == (*rt::nn(rt::nn(entry1)->EBool));
    break;
  }
  case uIni::ini_size_boolinv: {
    ini_equal_r = (*rt::nn(rt::nn(entry2)->EBoolinv)) == (*rt::nn(rt::nn(entry1)->EBoolinv));
    break;
  }
  case uIni::ini_size_int: {
    ini_equal_r = (*rt::nn(rt::nn(entry2)->EInt)) == (*rt::nn(rt::nn(entry1)->EInt));
    break;
  }
  default: {
    rt::writeln(rt::Output, {rt::fs(rt::lit("ini_size_error: ini_equal"))});
    break;
  }
  }
  return ini_equal_r;
}

// ini_equal
void ini_free(uIni::Tini_entry* entry) {
  switch (rt::nn(entry)->size) {
  case uIni::ini_size_bool: {
    rt::freemem((void*)rt::nn(entry)->EBool);
    break;
  }
  case uIni::ini_size_boolinv: {
    rt::freemem((void*)rt::nn(entry)->EBoolinv);
    break;
  }
  case uIni::ini_size_int: {
    rt::freemem((void*)rt::nn(entry)->EInt);
    break;
  }
  }
  // case
  rt::freemem((void*)entry);
}

// ini_free
uIni::Tini_entry* ini_checkchanged(uIni::ini_files ini_file, rt::PStr<20> section, rt::PStr<255> s) {
  uIni::Tini_entry* entries;
  i16 i;
  rt::PStr<255> key;
  uIni::Tini_entry* tmpentry;
  uIni::Tini_entry* ini_checkchanged_r;
  ini_checkchanged_r = nullptr;
  uStrF::Trim(s);
  if (rt::as<u8>(s) == 0) {
    return ini_checkchanged_r;
  }
  i = rt::pos(rt::lit("="), rt::sv(s));
  if (i == 0) {
    return ini_checkchanged_r;
  }
  rt::sassign(key, rt::sv(rt::copy(rt::sv(s), 1, i - 1)));
  uStrF::Trim(key);
  uStrF::Upper(key);
  rt::del(s, 1, i);
  uStrF::LTrim(s);
  i = rt::pos(rt::lit("#"), rt::sv(s));
  if (i != 0) {
    rt::as<u8>(s) = i - 1;
    uStrF::Trim(s);
  }
  entries = uIni::pv.ini_entries;
  while (rt::nn(entries)->next != nullptr) {
    if (rt::nn(entries)->ini_file == ini_file && rt::nn(entries)->found == false && rt::cmp(rt::sv(section), rt::sv(rt::nn(entries)->section)) == 0 && rt::cmp(rt::sv(key), rt::sv(rt::nn(entries)->name)) == 0) {
      rt::nn(entries)->found = true;
      tmpentry = uIni::ini_copy(entries);
      if (uIni::ini_getvalue(tmpentry, s)) {
        if (!uIni::ini_equal(entries, tmpentry)) {
          ini_checkchanged_r = entries;
        }
      }
      uIni::ini_free(tmpentry);
      return ini_checkchanged_r;
    }
    entries = rt::nn(entries)->next;
  }
  return ini_checkchanged_r;
}

uIni::Tini_entry* ini_readentry(uIni::ini_files ini_file, rt::PStr<20> section, rt::PStr<255> s) {
  uIni::Tini_entry* entries;
  i16 i;
  rt::PStr<255> key;
  uIni::Tini_entry* ini_readentry_r;
  ini_readentry_r = nullptr;
  uStrF::Trim(s);
  if (rt::as<u8>(s) == 0) {
    return ini_readentry_r;
  }
  i = rt::pos(rt::lit("="), rt::sv(s));
  if (i == 0) {
    return ini_readentry_r;
  }
  rt::sassign(key, rt::sv(rt::copy(rt::sv(s), 1, i - 1)));
  uStrF::Trim(key);
  uStrF::Upper(key);
  rt::del(s, 1, i);
  uStrF::LTrim(s);
  i = rt::pos(rt::lit("#"), rt::sv(s));
  if (i != 0) {
    rt::as<u8>(s) = i - 1;
    uStrF::Trim(s);
  }
  entries = uIni::pv.ini_entries;
  while (rt::nn(entries)->next != nullptr) {
    if (rt::nn(entries)->ini_file == uIni::ini_file_vpahelp) {
      if (rt::cmp(rt::sv(section), rt::sv(rt::nn(entries)->section)) == 0) {
        rt::sassign(rt::nn(entries)->name, rt::sv(key));
        rt::sassign(rt::nn(entries)->text, rt::sv(key));
        ini_readentry_r = entries;
        return ini_readentry_r;
      }
    } else if (rt::nn(entries)->ini_file == ini_file && rt::cmp(rt::sv(section), rt::sv(rt::nn(entries)->section)) == 0 && rt::cmp(rt::sv(key), rt::sv(rt::nn(entries)->name)) == 0) {
      if (uIni::ini_getvalue(entries, s)) {
        ini_readentry_r = entries;
      }
      return ini_readentry_r;
    }
    entries = rt::nn(entries)->next;
  }
  return ini_readentry_r;
}

void ini_save(uIni::ini_files ini_file) {
  rt::PStr<255> inname;
  rt::PStr<255> bakname;
  rt::Text infile;
  rt::Text tmpfile;
  rt::Text bakfile;
  Bool save;
  rt::PStr<20> section;
  rt::PStr<20> s20;
  Bool hasinput;
  rt::PStr<255> s;
  rt::PStr<255> s1;
  uIni::Tini_entry* entries;
  // todo: save to a tmp-file and rename this file when finished
  // at the moment this function writes the config to the screen for debugging
  // -keep spaces and comments in the same line as changed keys
  switch (ini_file) {
  case uIni::ini_file_vpa: {
    rt::sassign(inname, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uTPCompat::V64(rt::PStr<255>(rt::sv(uVPAData::c.addir)), rt::PStr<255>(rt::lit("VPA.INI"))))));
    // 4.0a5
    rt::sassign(bakname, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64.BAK")));
    rt::assign(infile, rt::sv(inname));
    rt::assign(tmpfile, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64.TMP")));
    rt::assign(bakfile, rt::sv(bakname));
    // save:=false;		Why this? Quapla
    save = true;
    break;
  }
  case uIni::ini_file_cmistakes: {
    rt::sassign(inname, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uTPCompat::V64(rt::PStr<255>(rt::sv(uVPAData::c.addir)), rt::cat(rt::lit("VPACM"), rt::sv(uVPAData::v.plstr), rt::lit(".INI"))))));
    // 4.0a5
    rt::sassign(bakname, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64CM"), rt::sv(uVPAData::v.plstr), rt::lit(".BAK")));
    rt::assign(infile, rt::sv(inname));
    rt::assign(tmpfile, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64CM"), rt::sv(uVPAData::v.plstr), rt::lit(".TMP")));
    rt::assign(bakfile, rt::sv(bakname));
    save = true;
    break;
  }
  case uIni::ini_file_addon: {
    rt::sassign(inname, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uTPCompat::V64Newer(rt::PStr<255>(rt::sv(uVPAData::c.addir)), rt::PStr<255>(rt::lit("VPAADDON.INI"))))));
    // 4.0a5
    rt::sassign(bakname, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64ADDON.BAK")));
    rt::assign(infile, rt::sv(inname));
    rt::assign(tmpfile, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64ADDON.TMP")));
    rt::assign(bakfile, rt::sv(bakname));
    save = true;
    break;
  }
  case uIni::ini_file_vpahelp: {
    rt::sassign(inname, rt::sv(uTPCompat::V64(rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("VPAHELP.INI")))));
    // 4.0a5
    rt::sassign(bakname, rt::lit("VPA64HELP.BAK"));
    rt::assign(infile, rt::sv(inname));
    rt::assign(tmpfile, rt::lit("VPA64HELP.TMP"));
    rt::assign(bakfile, rt::sv(bakname));
    save = true;
    break;
  }
  default: {
    return;
    break;
  }
  }
  uIni::ini_resetstate(ini_file);
  rt::reset(infile);
  if (rt::ioresult() == 0) {
    hasinput = true;
  } else {
    hasinput = false;
  }
  rt::rewrite(tmpfile);
  section.len = 0;
  while (true) {
    if (hasinput && rt::eof(infile)) {
      rt::close(infile);
      hasinput = false;
    }
    if (hasinput) {
      rt::rd(infile, s); rt::readln(infile);
      rt::sassign(s20, rt::sv(uIni::ini_issection(ini_file, s)));
      if (!rt::empty(s20)) {
        if (!rt::empty(section)) {
          entries = uIni::ini_findmissing(ini_file, section);
          while (entries != nullptr) {
            rt::writeln(tmpfile, {rt::fs(rt::sv(rt::nn(entries)->text)), rt::fs(rt::lit(" = ")), rt::fs(rt::sv(uIni::ini_valuestr(entries)))});
            rt::nn(entries)->found = true;
            entries = uIni::ini_findmissing(ini_file, section);
          }
        }
        rt::sassign(section, rt::sv(s20));
        rt::writeln(tmpfile, {rt::fs(rt::sv(s))});
      } else {
        if (!rt::empty(section)) {
          entries = uIni::ini_checkchanged(ini_file, section, s);
        } else {
          entries = nullptr;
        }
        if (entries != nullptr) {
          rt::writeln(tmpfile, {rt::fs(rt::sv(rt::nn(entries)->text)), rt::fs(rt::lit(" = ")), rt::fs(rt::sv(uIni::ini_valuestr(entries)))});
          rt::nn(entries)->found = true;
        } else {
          rt::writeln(tmpfile, {rt::fs(rt::sv(s))});
        }
      }
    } else {
      if (!rt::empty(section)) {
        entries = uIni::ini_findmissing(ini_file, section);
        while (entries != nullptr) {
          rt::writeln(tmpfile, {rt::fs(rt::sv(rt::nn(entries)->text)), rt::fs(rt::lit(" = ")), rt::fs(rt::sv(uIni::ini_valuestr(entries)))});
          rt::nn(entries)->found = true;
          entries = uIni::ini_findmissing(ini_file, section);
        }
      }
      entries = uIni::ini_findmissing(ini_file, rt::PStr<20>(rt::lit("")));
      if (entries == nullptr) {
        break;
      }
      rt::sassign(section, rt::sv(rt::nn(entries)->section));
      rt::writeln(tmpfile, {rt::fs(rt::lit("[")), rt::fs(rt::sv(section)), rt::fs(rt::lit("]"))});
    }
  }
  if (hasinput) {
    rt::close(infile);
  }
  rt::close(tmpfile);
  if (save) {
    rt::erase(bakfile);
    if (rt::ioresult() != 0) {
      ;
    }
    // 4.1.71 (VPA-Linux 6be46ec): the first time there is no .BAK -
    rt::rename(infile, rt::sv(bakname));
    if (rt::ioresult() != 0) {
      ;
    }
    // the pending error skipped both renames
    rt::rename(tmpfile, rt::sv(inname));
    if (rt::ioresult() != 0) {
      ;
    }
  } else {
    rt::writeln(rt::Output, {rt::fs(rt::lit("Saving not implemented yet - Press Enter to continue"))});
    rt::rd(rt::Input, s); rt::readln(rt::Input);
  }
}

// ini_save
rt::PStr<255> GetIniFile(uIni::ini_files ini_file) {
  rt::PStr<255> GetIniFile_r;
  GetIniFile_r.len = 0;
  switch (ini_file) {
  case uIni::ini_file_vpa: {
    rt::sassign(GetIniFile_r, rt::sv(uTPCompat::V64(rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("VPA.INI")))));
    break;
  }
  case uIni::ini_file_cmistakes: {
    rt::sassign(GetIniFile_r, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uTPCompat::V64(rt::PStr<255>(rt::sv(uVPAData::c.addir)), rt::cat(rt::lit("VPACM"), rt::sv(uVPAData::v.plstr), rt::lit(".INI"))))));
    break;
  }
  case uIni::ini_file_addon: {
    rt::sassign(GetIniFile_r, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(uTPCompat::V64Newer(rt::PStr<255>(rt::sv(uVPAData::c.addir)), rt::PStr<255>(rt::lit("VPAADDON.INI"))))));
    break;
  }
  case uIni::ini_file_vpahelp: {
    rt::sassign(GetIniFile_r, rt::sv(uTPCompat::V64(rt::PStr<255>(rt::lit("")), rt::PStr<255>(rt::lit("VPAHELP.INI")))));
    break;
  }
  }
  return GetIniFile_r;
}

void ini_read(uIni::ini_files ini_file) {
  rt::Text infile;
  rt::PStr<255> s;
  rt::PStr<20> s20;
  rt::PStr<20> section;
  rt::sassign(s, rt::sv(uIni::GetIniFile(ini_file)));
  if (rt::empty(s)) {
    return;
  }
  rt::assign(infile, rt::sv(s));
  rt::reset(infile);
  if (rt::ioresult() != 0) {
    return;
  }
  section.len = 0;
  while (!rt::eof(infile)) {
    rt::rd(infile, s); rt::readln(infile);
    rt::sassign(s20, rt::sv(uIni::ini_issection(ini_file, s)));
    if (!rt::empty(s20)) {
      rt::sassign(section, rt::sv(s20));
    } else {
      uIni::ini_readentry(ini_file, section, s);
    }
  }
  rt::close(infile);
}

// ini_read
void Check_VPAHelp() {
  uDos::SearchRec sr;
  uIni::Tini_entry* entries;
  Bool found;
  entries = uIni::pv.ini_entries;
  while (rt::nn(entries)->next != nullptr) {
    if (rt::nn(entries)->ini_file == uIni::ini_file_vpahelp) {
      {
        auto& w3 = (*rt::nn(entries));
        uDos::FindFirst(rt::PStr<255>(rt::sv(w3.name)), 33, sr);
        if (uDos::v.DosError == 0 && sr.Size > 0) {
          w3.found = true;
        } else {
          w3.found = false;
        }
        switch (w3.size) {
        case uIni::ini_size_bool: {
          (*rt::nn(w3.EBool)) = w3.found;
          break;
        }
        case uIni::ini_size_boolinv: {
          (*rt::nn(w3.EBoolinv)) = !w3.found;
          break;
        }
        }
      }
    }
    entries = rt::nn(entries)->next;
  }
  uIni::ini_save(uIni::ini_file_vpahelp);
}

// ini_Check
void ini_resetstate(uIni::ini_files ini_file) {
  uIni::Tini_entry* entries;
  entries = uIni::pv.ini_entries;
  while (rt::nn(entries)->next != nullptr) {
    if (rt::nn(entries)->ini_file == ini_file) {
      rt::nn(entries)->found = false;
    }
    entries = rt::nn(entries)->next;
  }
}

// ini_resetstate
void ini_initialize() {
  rt::new_(uIni::pv.ini_entries);
  rt::nn(uIni::pv.ini_entries)->next = nullptr;
  uIni::ini_init_vpa();
  uVPA4::Ini_Init_CMistakes();
  uVPA4::Ini_Init_Addon();
  uVPA4::Ini_Init_Help();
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
