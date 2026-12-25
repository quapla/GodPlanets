// Part of GodPlanets. First version translated from vpa64/src/vpa/configio.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// This is a port of the configuration reader class of PCC 1.1.5.
// It provides a nice way to read and write configuration files
// with minimum effort.
#include "ConfigIO.h"
#include "AuxF.h"
#include "Building.h"
#include "ccFileUtil.h"
#include "Config.h"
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
#include "VPAExit.h"
#include "VPAInit.h"
namespace GodPlanet {
namespace uConfigIO {

void CConfigIO::Init(const rt::PStr<255>& bn) {
  rt::sassign(basename, rt::sv(bn));
}

// Match one config key, true iff matched
Bool CConfigIO::Match(const rt::PStr<255>& s) {
  Bool Match_r;
  return Match_r;
}

// Assign S to the config key matched last
void CConfigIO::Assign(const rt::PStr<255>& s) {
}

// Write configuration, anew = true if completely new file
void CConfigIO::Write(rt::Text& p, Bool anew) {
}

void CConfigIO::WriteConfig() {
  rt::Text p;
  rt::Text q;
  rt::PStr<255> s;
  rt::PStr<255> s1;
  i16 i;
  rt::assign(p, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(basename)));
  rt::reset(p);
  if (rt::ioresult() != 0) {
    rt::rewrite(p);
    if (rt::ioresult() == 0) {
      Write(p, true);
      rt::close(p);
    }
    return;
  }
  // okay, we're modifying an existing file
  rt::assign(q, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("cf$$.tmp")));
  rt::rewrite(q);
  if (rt::ioresult() == 0) {
    while (!rt::eof(p)) {
      // ... read config key ...
      rt::rd(p, s); rt::readln(p);
      uStrF::Trim(s);
      i = rt::pos(rt::lit("="), rt::sv(s));
      if ((rt::empty(s) || s[1] == '#') || i == 0) {
        rt::writeln(q, {rt::fs(rt::sv(s))});
      } else {
        rt::sassign(s1, rt::sv(rt::copy(rt::sv(s), 1, i - 1)));
        uStrF::Trim(s1);
        if (!Match(s1)) {
          rt::writeln(q, {rt::fs(rt::sv(s))});
        }
      }
    }
    Write(q, false);
    rt::close(p);
    rt::close(q);
    rt::erase(p);
    if (rt::ioresult() != 0) {
      ;
    }
    rt::rename(q, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(basename)));
    if (rt::ioresult() != 0) {
      ;
    }
  } else {
    rt::close(p);
  }
}

Bool CConfigIO::ReadConfig() {
  rt::Text p;
  rt::PStr<255> s;
  rt::PStr<255> s1;
  i16 i;
  Bool ReadConfig_r;
  rt::assign(p, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(basename)));
  rt::reset(p);
  if (rt::ioresult() != 0) {
    rt::assign(p, rt::sv(basename));
    rt::reset(p);
    if (rt::ioresult() != 0) {
      ReadConfig_r = false;
      return ReadConfig_r;
    }
    if (!uScreen::c.GrMode) {
      rt::writeln(rt::Output, {rt::fs(rt::lit("Reading ")), rt::fs(rt::sv(basename)), rt::fs(rt::lit("..."))});
    }
  } else {
    if (!uScreen::c.GrMode) {
      rt::writeln(rt::Output, {rt::fs(rt::lit("Reading ")), rt::fs(rt::sv(uVPAData::c.addir)), rt::fs(rt::sv(basename)), rt::fs(rt::lit("..."))});
    }
  }
  while (!rt::eof(p)) {
    rt::rd(p, s); rt::readln(p);
    uStrF::Trim(s);
    i = rt::pos(rt::lit("="), rt::sv(s));
    if (!rt::empty(s) && s[1] != '#' && i != 0) {
      rt::sassign(s1, rt::sv(rt::copy(rt::sv(s), i + 1, 255)));
      rt::sassign(s, rt::sv(rt::copy(rt::sv(s), 1, i - 1)));
      uStrF::LTrim(s1);
      uStrF::RTrim(s);
      if (Match(s)) {
        Assign(s1);
      }
    }
  }
  rt::close(p);
  ReadConfig_r = true;
  return ReadConfig_r;
}

void init_() {
}

void fini_() {
}
void reset_() {
}
}}
