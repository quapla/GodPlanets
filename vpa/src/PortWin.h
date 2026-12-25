// Part of GodPlanets. First version translated from compatibility/pascal/portwin.pas (VPA64 4.1.85); this file is the source now.
// GodPlanet: the window belongs to Godot (ui/vpa_screen.gd); the switches /W /FS /FI /FF are read there.
// Interface of the original PortWin unit (C) 2026 by Steffen Frey, MPL 2.0.
#pragma once
#include "rt.h"
namespace GodPlanet {
namespace uPortWin {
void PortBeforeInitGraph();
void PortAfterInitGraph();
void PortToggleFullScreen();
void PortBeforeCloseGraph();
#pragma pack(push,1)
struct C_ {
  Bool BigWindow = true;
  u8 FullScreen = 0;
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
