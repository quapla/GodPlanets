// Part of GodPlanets. First version translated from vpa64/src/vpa/configio.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// This is a port of the configuration reader class of PCC 1.1.5.
// It provides a nice way to read and write configuration files
// with minimum effort.
#pragma once
#include "rt.h"
namespace GodPlanet {
namespace uConfigIO {
struct CConfigIO;
struct CConfigIO {
  rt::PStr<15> basename;
  void Init(const rt::PStr<255>& bn);
  virtual Bool Match(const rt::PStr<255>& s);
  virtual void Assign(const rt::PStr<255>& s);
  virtual void Write(rt::Text& p, Bool anew);
  void WriteConfig();
  Bool ReadConfig();
};
void init_(); void fini_(); void reset_();
}}
