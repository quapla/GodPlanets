// Part of GodPlanets. First version translated from vpa64/src/vpa/vpainit.pas (VPA64 4.1.85); this file is the source now.
// *******************************************************************
// * VPAINIT.PAS - Main Part - Initialisation
// *
// * $Id: vpainit.pas,v 1.52 2016/06/25 05:20:07 sfplanets Exp $
// *
// *
// *******************************************************************
// DEFINE TASKS
// Set $DEFINE to include undone Tasks by Alex Ivlev 2002
#pragma once
#include "rt.h"
#include "TPCompat.h"
#include "AuxF.h"
#include "VPAData.h"
namespace GodPlanet {
namespace uVPAInit {
void GetShipTarget(i16 id, uVPAData::SRec& h, uVPAData::STRec& ht);
void LoadPlanetsData();
Bool StartVPA();
#pragma pack(push,1)
struct C_ {
  Bool KeepWayPoints = uAuxF::No;
  rt::PStr<24> VPACTLIST_INI = {};
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
