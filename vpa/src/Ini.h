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
#pragma once
#include "rt.h"
#include "TPCompat.h"
#include "StrF.h"
namespace GodPlanet {
namespace uIni {
enum ini_files : u8 { ini_file_vpa, ini_file_cmistakes, ini_file_addon, ini_file_vpahelp };
enum ini_sizes : u8 { ini_size_void, ini_size_bool, ini_size_boolinv, ini_size_int };
void ini_add(uIni::ini_files ini_file, rt::PStr<20> section, rt::PStr<20> name, rt::PStr<20> text, uIni::ini_sizes size, void* buf);
void ini_showmenu(uIni::ini_files ini_file, Bool cansave);
Bool ini_initialized(uIni::ini_files ini_file);
void ini_save(uIni::ini_files ini_file);
void ini_read(uIni::ini_files ini_file);
void ini_resetstate(uIni::ini_files ini_file);
void ini_initialize();
void Check_VPAHelp();
rt::PStr<255> GetIniFile(uIni::ini_files ini_file);
void init_(); void fini_(); void reset_();
}}
