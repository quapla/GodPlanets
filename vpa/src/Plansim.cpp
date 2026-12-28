// Part of GodPlanets. First version translated from vpa64/src/vpa/plansim.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// *******************************************************************
// * PLANSIM - Simulation of planet economy (F6)
// *
// * $Id: plansim.pas,v 1.20 2016/06/25 05:20:07 sfplanets Exp $
// *
// *
// *******************************************************************
#include "Plansim.h"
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
#include "NuRules.h"
#include "VPA3.h"
#include "VPA4.h"
#include "VPACC.h"
#include "VPAData.h"
#include "VPAExit.h"
#include "VPAInit.h"
namespace GodPlanet {
namespace uPlansim {
double myRND(double in_);
double max(double a, double b);
double min(double a, double b);
i32 maxL(i32 a, i32 b);
i32 minL(i32 a, i32 b);
double MaxMonPlanet(uPlansim::MyPlanet& in_);
double MaxFonPlanet(uPlansim::MyPlanet& in_);
double MaxDPonPlanet(uPlansim::MyPlanet& in_);
void MineMinerals(uPlansim::MyPlanet& out_, uPlansim::MyPlanet in_, double RACE_MINING_RATE);
void SuppliesProduction(uPlansim::MyPlanet& out_, uPlansim::MyPlanet in_, double RACE_PRODUCTION_RATE);
void PILL(uPlansim::MyPlanet& out_, uPlansim::MyPlanet in_);
double ClansIncome(uPlansim::MyPlanet in_, double RACE_TAX_RATE);
double NativesIncome(uPlansim::MyPlanet in_, double RACE_TAX_RATE);
double MaxNATonPlanet(uPlansim::MyPlanet& in_);
double NATgrowth(uPlansim::MyPlanet& in_);
double NATclimatedeaths(uPlansim::MyPlanet& in_);
double BaseMaxCOLonPlanet(uPlansim::MyPlanet& in_);
double MaxCOLonPlanet(uPlansim::MyPlanet in_);
double COLgrowth(uPlansim::MyPlanet in_, double RACE_GROWTH_RATE);
double COLclimatedeaths(uPlansim::MyPlanet in_);
double CHappyChange(uPlansim::MyPlanet& in_);
double NHappyChange(uPlansim::MyPlanet& in_);
void NativesAssimilation(uPlansim::MyPlanet& out_, uPlansim::MyPlanet& in_);
double COLdeathsAmorphous(uPlansim::MyPlanet& in_);
double COLdeathsfighting(uPlansim::MyPlanet& in_);
double NATdeathsfighting(uPlansim::MyPlanet& in_);
double OverpopulationSupplLoss(uPlansim::MyPlanet in_);
void DoNextTurn(uPlansim::MyPlanet& Next, uPlansim::MyPlanet& Now);
void CopyToMyPlanet(uPlansim::MyPlanet& in_, uVPAData::PRec* p, i16 turn_);
rt::PStr<255> NStrD(double a);
void DrawPlanet(i16 sx, i16 sy, uPlansim::MyPlanet in_);
#pragma pack(push,1)
struct PV {
  i16 cfg_ClimateLimitsPopulation;
  i16 cfg_NativeClimateDeathRate;
  i16 cfg_CrystalSinTempBehavior;
  i16 cfg_CrystalsLikeDesert;
  i16 cfg_MaxColTempSlope;
  i16 cfg_AllowEatingSupplies;
  i16 cfg_ClimateDeathRate;
  i16 cfg_AssimRate;
  i16 cfg_StructureDecayPerTurn;
  i16 cfg_MaxPlanetaryIncome;
  i16 cfg_HissEffectRate;
  i16 TerraForm;
  i16 TerraFormLimit;
  i16 TerraFormStep;
  i16 RaceGrowth;
  i16 RaceMine;
  i16 RaceProduction;
  i16 CTaxRate;
  i16 NTaxRate;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  rt::Arr<u8,1,11> DrawHistory_RaceColor = {{uptcgraph::White, uptcgraph::Yellow, uptcgraph::LightGreen, uptcgraph::Brown, uptcgraph::Cyan, uptcgraph::LightMagenta, uptcgraph::LightGray, 
        uptcgraph::LightRed, uptcgraph::Magenta, uptcgraph::LightBlue, uptcgraph::LightCyan}};
  rt::Arr<rt::PStr<8>,1,8> DrawHistory_Text = {{rt::PStr<8>(rt::lit("Clans")), rt::PStr<8>(rt::lit("Happy")), rt::PStr<8>(rt::lit("Tax")), rt::PStr<8>(rt::lit("Clans")), 
        rt::PStr<8>(rt::lit("Happy")), rt::PStr<8>(rt::lit("Tax")), rt::PStr<8>(rt::lit("Supplies")), rt::PStr<8>(rt::lit("Funds"))}};
};
#pragma pack(pop)
static PC pc;

double myRND(double in_) {
  double myRND_r;
  myRND_r = (double)rt::trunc_(in_ + 0.5);
  return myRND_r;
}

double max(double a, double b) {
  double max_r;
  if (a > b) {
    max_r = a;
  } else {
    max_r = b;
  }
  return max_r;
}

double min(double a, double b) {
  double min_r;
  if (a < b) {
    min_r = a;
  } else {
    min_r = b;
  }
  return min_r;
}

i32 maxL(i32 a, i32 b) {
  i32 maxL_r;
  if (a > b) {
    maxL_r = a;
  } else {
    maxL_r = b;
  }
  return maxL_r;
}

i32 minL(i32 a, i32 b) {
  i32 minL_r;
  if (a < b) {
    minL_r = a;
  } else {
    minL_r = b;
  }
  return minL_r;
}

double MaxMonPlanet(uPlansim::MyPlanet& in_) {
  double MaxMonPlanet_r;
  if (in_.CLANS < 200.0) {
    MaxMonPlanet_r = in_.CLANS;
  } else if (uVPAData::v.Addon.NU) {
    MaxMonPlanet_r = (double)rt::trunc_(200.0 + rt::sqrt_(in_.CLANS - 200.0));
  } else {
    MaxMonPlanet_r = uPlansim::myRND(200.0 + rt::sqrt_(in_.CLANS - 200.0));
  }
  return MaxMonPlanet_r;
}

double MaxFonPlanet(uPlansim::MyPlanet& in_) {
  double MaxFonPlanet_r;
  if (in_.CLANS < 100.0) {
    MaxFonPlanet_r = in_.CLANS;
  } else {
    MaxFonPlanet_r = uPlansim::myRND(100.0 + rt::sqrt_(in_.CLANS - 100.0));
  }
  return MaxFonPlanet_r;
}

double MaxDPonPlanet(uPlansim::MyPlanet& in_) {
  double MaxDPonPlanet_r;
  if (in_.CLANS < 50.0) {
    MaxDPonPlanet_r = in_.CLANS;
  } else {
    MaxDPonPlanet_r = uPlansim::myRND(50.0 + rt::sqrt_(in_.CLANS - 50.0));
  }
  return MaxDPonPlanet_r;
}

void MineMinerals(uPlansim::MyPlanet& out_, uPlansim::MyPlanet in_, double RACE_MINING_RATE) {
  double MINING_RATE;
  out_ = in_;
  MINING_RATE = RACE_MINING_RATE * in_.NEUDEN / 100.0;
  if (in_.NATTYPE == 3.0) {
    MINING_RATE = MINING_RATE * 2.0;
  }
  MINING_RATE = MINING_RATE * in_.M / 100.0;
  if (MINING_RATE > out_.NEUCORE) {
    MINING_RATE = out_.NEUCORE;
  }
  out_.NEU = out_.NEU + (double)rt::round_(MINING_RATE);
  out_.NEUCORE = uPlansim::max(out_.NEUCORE - MINING_RATE, 0.0);
  MINING_RATE = RACE_MINING_RATE * in_.TRIDEN / 100.0;
  if (in_.NATTYPE == 3.0) {
    MINING_RATE = MINING_RATE * 2.0;
  }
  MINING_RATE = MINING_RATE * in_.M / 100.0;
  if (MINING_RATE > out_.TRICORE) {
    MINING_RATE = out_.TRICORE;
  }
  out_.TRI = out_.TRI + (double)rt::round_(MINING_RATE);
  out_.TRICORE = uPlansim::max(out_.TRICORE - MINING_RATE, 0.0);
  MINING_RATE = RACE_MINING_RATE * in_.DURDEN / 100.0;
  if (in_.NATTYPE == 3.0) {
    MINING_RATE = MINING_RATE * 2.0;
  }
  MINING_RATE = MINING_RATE * in_.M / 100.0;
  if (MINING_RATE > out_.DURCORE) {
    MINING_RATE = out_.DURCORE;
  }
  out_.DUR = out_.DUR + (double)rt::round_(MINING_RATE);
  out_.DURCORE = uPlansim::max(out_.DURCORE - MINING_RATE, 0.0);
  MINING_RATE = RACE_MINING_RATE * in_.MOLDEN / 100.0;
  if (in_.NATTYPE == 3.0) {
    MINING_RATE = MINING_RATE * 2.0;
  }
  MINING_RATE = MINING_RATE * in_.M / 100.0;
  if (MINING_RATE > out_.MOLCORE) {
    MINING_RATE = out_.MOLCORE;
  }
  out_.MOL = out_.MOL + (double)rt::round_(MINING_RATE);
  out_.MOLCORE = uPlansim::max(out_.MOLCORE - MINING_RATE, 0.0);
}

void SuppliesProduction(uPlansim::MyPlanet& out_, uPlansim::MyPlanet in_, double RACE_PRODUCTION_RATE) {
  double COLONIST_SUPPLIES;
  double BOVINOID_SUPPLIES;
  out_ = in_;
  COLONIST_SUPPLIES = in_.F;
  BOVINOID_SUPPLIES = 0.0;
  if (in_.NATTYPE == 2.0) {
    BOVINOID_SUPPLIES = uPlansim::min(in_.NATCLANS / 100.0, in_.CLANS);
  }
  out_.SUP = out_.SUP + (double)rt::trunc_((COLONIST_SUPPLIES + BOVINOID_SUPPLIES) * RACE_PRODUCTION_RATE / 100.0);
}

void PILL(uPlansim::MyPlanet& out_, uPlansim::MyPlanet in_) {
  const double more = uNuRules::Adv(35) ? 2.5 : 1.0;
  out_.MC = out_.MC + (double)rt::trunc_((out_.NATCLANS + out_.CLANS) / 100.0 * more);
  out_.SUP = out_.SUP + (double)rt::trunc_((out_.NATCLANS + out_.CLANS) / 100.0 * more);
  out_.NATCLANS = out_.NATCLANS - (double)rt::trunc_(out_.NATCLANS * 0.2 + 120.9);
  out_.CLANS = out_.CLANS - (double)rt::trunc_(out_.CLANS * 0.2 + 20.9);
  if (out_.NATCLANS < 0.0) {
    out_.NATCLANS = 0.0;
    out_.NATTYPE = 0.0;
  }
  if (out_.CLANS < 0.0) {
    out_.CLANS = 0.0;
  }
  out_.CHAPPY = out_.CHAPPY - 10.0;
  out_.NHAPPY = out_.NHAPPY - 10.0;
  out_.PILLMC = out_.MC;
  out_.MC = 0.0;
  out_.PILLSUP = out_.SUP;
  out_.SUP = 0.0;
}

double ClansIncome(uPlansim::MyPlanet in_, double RACE_TAX_RATE) {
  double MC;
  double ClansIncome_r;
  if (in_.CHAPPY < 30.0) {
    MC = 0.0;
  }
  if (in_.CHAPPY >= 30.0) {
    MC = (double)rt::trunc_((in_.CLANS * in_.CTAX * 5.0 + 2500.0) / 5000.0);
  }
  ClansIncome_r = (double)rt::trunc_((MC * RACE_TAX_RATE + 50.0) / 100.0);
  return ClansIncome_r;
}

double NativesIncome(uPlansim::MyPlanet in_, double RACE_TAX_RATE) {
  double MC;
  double NativesIncome_r;
  if (rt::trunc_(in_.NATTYPE) <= 0) {
    NativesIncome_r = 0.0;
    return NativesIncome_r;
  }
  if (in_.NHAPPY < 30.0 || in_.NATTYPE == 5.0) {
    MC = 0.0;
  } else {
    MC = uPlansim::min((double)rt::trunc_((in_.NATCLANS * in_.NATPCT * in_.NTAX + 50000.0) / 100000.0), in_.CLANS);
    if (in_.NATTYPE == 6.0) {
      MC = MC * 2.0;
    }
  }
  NativesIncome_r = (double)rt::trunc_((MC * RACE_TAX_RATE + 50.0) / 100.0);
  return NativesIncome_r;
}

double MaxNATonPlanet(uPlansim::MyPlanet& in_) {
  double MaxNATonPlanet_r;
  if (uPlansim::pv.cfg_ClimateLimitsPopulation == 1) {
    MaxNATonPlanet_r = uPlansim::myRND(rt::sin_(in_.TEMP * 3.14159 / 100.0) * 15600000.0);
  } else {
    MaxNATonPlanet_r = 15600000.0;
  }
  return MaxNATonPlanet_r;
}

double NATgrowth(uPlansim::MyPlanet& in_) {
  double MaxNAT;
  double NAT_GROWTH_RATE;
  double NATgrowth_;
  double NATgrowth_r;
  if (rt::trunc_(in_.NATTYPE) <= 0) {
    NATgrowth_r = 0.0;
    return NATgrowth_r;
  }
  MaxNAT = uPlansim::MaxNATonPlanet(in_);
  if (in_.NHAPPY < 70.0) {
    NAT_GROWTH_RATE = 0.0;
  } else {
    NAT_GROWTH_RATE = rt::fdiv(4.0 * rt::sin_(in_.TEMP * 3.14159 / 100.0), 1.0 + in_.NTAX / 5.0);
  }
  NATgrowth_ = (NAT_GROWTH_RATE * in_.NATCLANS * 100.0 + 50.0) / 100.0;
  if (NATgrowth_ + in_.NATCLANS * 100.0 > MaxNAT) {
    NATgrowth_ = MaxNAT - in_.NATCLANS * 100.0;
  }
  if (NATgrowth_ > 0.0) {
    NATgrowth_r = NATgrowth_;
  } else {
    NATgrowth_r = 0.0;
  }
  return NATgrowth_r;
}

double NATclimatedeaths(uPlansim::MyPlanet& in_) {
  double MaxNAT;
  double NATclimatedeaths_;
  double NATclimatedeaths_r;
  if (rt::trunc_(in_.NATTYPE) <= 0) {
    NATclimatedeaths_r = 0.0;
    return NATclimatedeaths_r;
  }
  MaxNAT = uPlansim::MaxNATonPlanet(in_);
  if (in_.NATCLANS * 100.0 > 25000000.0) {
    NATclimatedeaths_ = 25000000.0 - in_.NATCLANS * 100.0;
  } else {
    if ((i16)~uPlansim::pv.cfg_ClimateLimitsPopulation == 1) {
      NATclimatedeaths_ = 0.0;
    } else {
      if (in_.NATCLANS * 100.0 < MaxNAT) {
        NATclimatedeaths_ = 0.0;
      } else {
        NATclimatedeaths_ = (double)rt::trunc_(in_.NATCLANS * 100.0 * (double)uPlansim::pv.cfg_NativeClimateDeathRate / 100.0);
        if (in_.NATCLANS * 100.0 - NATclimatedeaths_ < MaxNAT) {
          NATclimatedeaths_ = in_.NATCLANS * 100.0 - MaxNAT;
        }
      }
    }
  }
  if (NATclimatedeaths_ > 0.0) {
    NATclimatedeaths_r = NATclimatedeaths_;
  } else {
    NATclimatedeaths_r = 0.0;
  }
  return NATclimatedeaths_r;
}

double BaseMaxCOLonPlanet(uPlansim::MyPlanet& in_) {
  double BaseMaxCOLonPlanet_;
  double tmp;
  double BaseMaxCOLonPlanet_r;
  if (uNuRules::Adv(76) && rt::trunc_(in_.OWNER) == uVPAData::v.player && in_.TEMP != 50.0) {      // 1.0.22
    uPlansim::MyPlanet mild = in_;
    mild.TEMP = 50.0;
    return uPlansim::BaseMaxCOLonPlanet(mild);
  }
  tmp = 100.0 - in_.TEMP;
  if (uPlansim::pv.cfg_CrystalsLikeDesert == 1 && uVPAData::NuR(rt::trunc_(in_.OWNER)) == 7) {
    if (uVPAData::c.PHOST && uPlansim::pv.cfg_CrystalSinTempBehavior == 1) {
      if (tmp > 84.0) {
        BaseMaxCOLonPlanet_ = 300.0 + (double)uPlansim::pv.cfg_MaxColTempSlope * in_.TEMP;
      } else {
        BaseMaxCOLonPlanet_ = uPlansim::max(10000000.0 * rt::sin_(in_.TEMP * 3.14159 / 200.0), 100.0);
      }
    } else {
      BaseMaxCOLonPlanet_ = uPlansim::max(100000.0 * in_.TEMP, 100.0);
    }
  } else {
    if (uVPAData::NuR(rt::trunc_(in_.OWNER)) == 10 && tmp < 20.0) {
      BaseMaxCOLonPlanet_ = 9000000.0;
    }
    if (tmp > 84.0) {
      if (uVPAData::c.PHOST) {
        BaseMaxCOLonPlanet_ = 300.0 + (double)uPlansim::pv.cfg_MaxColTempSlope * in_.TEMP;
      } else {
        BaseMaxCOLonPlanet_ = (double)((float)rt::trunc_(rt::fdiv(20099.9 - 200.0 * (100.0 - in_.TEMP), (double)uPlansim::pv.cfg_ClimateDeathRate)) * 100.0f);
      }
    }
    if (tmp < 15.0) {
      if (uVPAData::c.PHOST) {
        BaseMaxCOLonPlanet_ = 100.0 + (100.0 - in_.TEMP) * (double)uPlansim::pv.cfg_MaxColTempSlope;
      } else {
        BaseMaxCOLonPlanet_ = (double)((float)rt::trunc_(rt::fdiv(299.9 + 200.0 * (100.0 - in_.TEMP), (double)uPlansim::pv.cfg_ClimateDeathRate)) * 100.0f);
      }
    }
    if (tmp >= 15.0 && tmp <= 84.0) {
      if (uVPAData::c.PHOST) {
        BaseMaxCOLonPlanet_ = rt::sin_(in_.TEMP * 3.14159 / 100.0) * 10000000.0;
      } else {
        BaseMaxCOLonPlanet_ = rt::sin_((100.0 - in_.TEMP) * 3.14 / 100.0) * 100000.0 * 100.0;
      }
    }
    if (tmp > 80.0) {
      if (((uVPAData::NuR(rt::trunc_(in_.OWNER)) == 4 || uVPAData::NuR(rt::trunc_(in_.OWNER)) == 9) || uVPAData::NuR(rt::trunc_(in_.OWNER)) == 10) || uVPAData::NuR(rt::trunc_(in_.OWNER)) == 11) {
        BaseMaxCOLonPlanet_ = uPlansim::max(BaseMaxCOLonPlanet_, 6000.0);
      }
    }
  }
  // !   if (maxc<100/ClimateDeathRate-1) then maxc:=Trunc(99/ClimateDeathRate-1); Do not undertand this
  BaseMaxCOLonPlanet_r = uPlansim::myRND(BaseMaxCOLonPlanet_);
  return BaseMaxCOLonPlanet_r;
}

double MaxCOLonPlanet(uPlansim::MyPlanet in_) {
  double MaxCOLSupplyBonus;
  double BaseMaxCOLonPlanet_;
  double MaxCOLonPlanet_r;
  if (uPlansim::pv.cfg_AllowEatingSupplies == 1) {
    MaxCOLSupplyBonus = (double)rt::trunc_(100.0 * in_.SUP / 40.0);
  } else {
    MaxCOLSupplyBonus = 0.0;
  }
  BaseMaxCOLonPlanet_ = uPlansim::BaseMaxCOLonPlanet(in_);
  if (uPlansim::pv.cfg_ClimateLimitsPopulation == 1) {
    MaxCOLonPlanet_r = MaxCOLSupplyBonus + BaseMaxCOLonPlanet_;
  } else {
    MaxCOLonPlanet_r = 25000000.0;
  }
  return MaxCOLonPlanet_r;
}

double COLgrowth(uPlansim::MyPlanet in_, double RACE_GROWTH_RATE) {
  double MaxCOL;
  double COL_GROWTH_RATE;
  double COLgrowth_;
  double COLgrowth_r;
  if (uNuRules::Adv(76) && rt::trunc_(in_.OWNER) == uVPAData::v.player) {
    in_.TEMP = 50.0;
  }
  MaxCOL = uPlansim::MaxCOLonPlanet(in_);
  if (in_.CHAPPY < 70.0 || in_.CLANS * 100.0 >= MaxCOL) {
    COL_GROWTH_RATE = 0.0;
  } else {
    if (uPlansim::pv.cfg_CrystalsLikeDesert == 1 && uVPAData::NuR(rt::trunc_(in_.OWNER)) == 7) {
      if (uPlansim::pv.cfg_CrystalSinTempBehavior == 1) {
        if (in_.TEMP < 15.0) {
          COL_GROWTH_RATE = 0.0;
        } else {
          COL_GROWTH_RATE = rt::fdiv(5.0 * rt::sin_(in_.TEMP * 3.14159 / 200.0), 1.0 + in_.CTAX / 5.0);
        }
      } else {
        COL_GROWTH_RATE = rt::fdiv(5.0 * (in_.TEMP / 100.0), 1.0 + in_.CTAX / 5.0);
      }
    } else {
      if (in_.TEMP < 15.0 || in_.TEMP > 84.0) {
        COL_GROWTH_RATE = 0.0;
      } else {
        COL_GROWTH_RATE = rt::fdiv(5.0 * rt::sin_(in_.TEMP * 3.14159 / 100.0), 1.0 + in_.CTAX / 5.0);
      }
    }
  }
  COLgrowth_ = uPlansim::myRND(COL_GROWTH_RATE * in_.CLANS * 100.0 / 10000.0) * RACE_GROWTH_RATE;
  if (COLgrowth_ + in_.CLANS * 100.0 > MaxCOL) {
    COLgrowth_ = MaxCOL - in_.CLANS * 100.0;
  }
  if (COLgrowth_ > 0.0) {
    COLgrowth_r = COLgrowth_;
  } else {
    COLgrowth_r = 0.0;
  }
  return COLgrowth_r;
}

double COLclimatedeaths(uPlansim::MyPlanet in_) {
  double COLclimatedeaths_;
  double MaxCOL;
  double COLclimatedeaths_r;
  MaxCOL = uPlansim::MaxCOLonPlanet(in_);
  if (in_.CLANS * 100.0 > 25000000.0) {
    COLclimatedeaths_ = in_.CLANS * 100.0 - 25000000.0;
  } else {
    if ((i16)~uPlansim::pv.cfg_ClimateLimitsPopulation == 1) {
      COLclimatedeaths_ = 0.0;
    } else {
      if (in_.CLANS * 100.0 <= MaxCOL) {
        COLclimatedeaths_ = 0.0;
      } else {
        COLclimatedeaths_ = (double)rt::trunc_(in_.CLANS * 100.0 * (double)uPlansim::pv.cfg_ClimateDeathRate / 100.0);
      }
    }
  }
  if (in_.CLANS * 100.0 - COLclimatedeaths_ < MaxCOL) {
    COLclimatedeaths_ = in_.CLANS * 100.0 - MaxCOL;
  }
  if (COLclimatedeaths_ < 100.0) {
    COLclimatedeaths_ = 0.0;
  }
  COLclimatedeaths_r = COLclimatedeaths_;
  return COLclimatedeaths_r;
}

double CHappyChange(uPlansim::MyPlanet& in_) {
  double TargetTemp;
  double TempDivisor;
  double CHAPPY;
  double CHappyChange_r;
  if (uVPAData::NuR(rt::trunc_(in_.OWNER)) == 7 && uPlansim::pv.cfg_CrystalsLikeDesert == 1) {
    TargetTemp = 100.0;
    TempDivisor = 66.0;
  } else {
    TargetTemp = 50.0;
    TempDivisor = 33.0;
  }
  CHAPPY = 10.0 - rt::sqrt_(in_.CLANS / 10000.0) - rt::fdiv(rt::fabs_(in_.TEMP - TargetTemp), TempDivisor) - (in_.M + in_.F) / 300.0 - in_.CTAX * 0.8;
  CHappyChange_r = (double)rt::trunc_(CHAPPY);
  return CHappyChange_r;
}

double NHappyChange(uPlansim::MyPlanet& in_) {
  double TargetTemp;
  double TempDivisor;
  double NHAPPY;
  double NHappyChange_r;
  if (rt::trunc_(in_.NATTYPE) <= 0) {
    NHappyChange_r = 0.0;
    return NHappyChange_r;
  }
  if (uVPAData::NuR(rt::trunc_(in_.OWNER)) == 7 && uPlansim::pv.cfg_CrystalsLikeDesert == 1) {
    TargetTemp = 100.0;
    TempDivisor = 66.0;
  } else {
    TargetTemp = 50.0;
    TempDivisor = 33.0;
  }
  NHAPPY = 5.0 + in_.NATGOV / 2.0 - rt::sqrt_(in_.NATCLANS / 10000.0) - (in_.M + in_.F) / 200.0 - in_.NTAX * 0.85;
  if (in_.NATTYPE == 4.0) {
    NHAPPY = NHAPPY + 10.0;
  }
  NHappyChange_r = (double)rt::trunc_(NHAPPY);
  return NHappyChange_r;
}

void NativesAssimilation(uPlansim::MyPlanet& out_, uPlansim::MyPlanet& in_) {
  double assim;
  if (rt::trunc_(in_.NATTYPE) <= 0 || rt::round_(in_.NATTYPE) == 5) {
    return;
  }
  out_ = in_;
  assim = uPlansim::min(in_.CLANS * 100.0 * (double)uPlansim::pv.cfg_AssimRate / 100.0, in_.NATCLANS * 100.0);
  out_.NATCLANS = out_.NATCLANS - (double)rt::trunc_(assim / 100.0);
  out_.CLANS = out_.CLANS + (double)rt::trunc_(assim / 100.0);
}

double COLdeathsAmorphous(uPlansim::MyPlanet& in_) {
  double COLdeathsAmorphous_r;
  if (in_.NATTYPE == 5.0) {
    if (in_.NHAPPY >= 70.0) {
      COLdeathsAmorphous_r = 500.0;
    } else if (in_.NHAPPY >= 50.0) {
      COLdeathsAmorphous_r = 2000.0;
    } else {
      COLdeathsAmorphous_r = 4000.0;
    }
  } else {
    COLdeathsAmorphous_r = 0.0;
  }
  return COLdeathsAmorphous_r;
}

double COLdeathsfighting(uPlansim::MyPlanet& in_) {
  double death;
  double COLdeathsfighting_r;
  death = 0.0;
  if (in_.CHAPPY < 20.0) {
    death = death + in_.CLANS * 100.0 * (40.0 - in_.CHAPPY) / 500.0;
    COLdeathsfighting_r = death;
  } else {
    if (in_.NHAPPY < 20.0 && in_.NATCLANS > 0.0) {
      death = death + in_.CLANS * 100.0 * (40.0 - in_.NHAPPY) / 2500.0;
    }
    COLdeathsfighting_r = death;
  }
  return COLdeathsfighting_r;
}

double NATdeathsfighting(uPlansim::MyPlanet& in_) {
  double death;
  double NATdeathsfighting_r;
  if (rt::trunc_(in_.NATTYPE) <= 0) {
    NATdeathsfighting_r = 0.0;
    return NATdeathsfighting_r;
  }
  death = 0.0;
  if (in_.NHAPPY < 20.0) {
    death = death + in_.NATCLANS * 100.0 * (40.0 - in_.NHAPPY) / 500.0;
    NATdeathsfighting_r = death;
  } else {
    if (in_.CHAPPY < 20.0 && in_.CLANS > 0.0) {
      death = death + in_.NATCLANS * 100.0 * (40.0 - in_.CHAPPY) / 2500.0;
    }
    NATdeathsfighting_r = death;
  }
  return NATdeathsfighting_r;
}

double OverpopulationSupplLoss(uPlansim::MyPlanet in_) {
  double BaseMaxCOLonPlanet_;
  double OSL;
  double OverpopulationSupplLoss_r;
  BaseMaxCOLonPlanet_ = uPlansim::BaseMaxCOLonPlanet(in_);
  if ((i16)~uPlansim::pv.cfg_ClimateLimitsPopulation == 1) {
    OSL = 0.0;
  } else {
    if (in_.CLANS * 100.0 <= BaseMaxCOLonPlanet_) {
      OSL = 0.0;
    } else {
      OSL = uPlansim::min((double)(rt::trunc_((in_.CLANS * 100.0 - BaseMaxCOLonPlanet_) / 4000.0) + 1), in_.SUP);
    }
  }
  OverpopulationSupplLoss_r = OSL;
  return OverpopulationSupplLoss_r;
}

void DoNextTurn(uPlansim::MyPlanet& Next, uPlansim::MyPlanet& Now) {
  double temp1;
  double temp2;
  double hiss_;
  // ReCalcDecay (@next,@now);  ReCalcPlanet (@next,@now); Try to Implement that one...
  // or this one
  // CalcMaxPop(plan:pptr;var colo,ming,maxc,grow,maxnat,grownat,GAmin,GAmax, GA,GARem:long);
  Next = Now;
  // Hiss
  Next.CHAPPY = Next.CHAPPY + Next.HISS * (double)uPlansim::pv.cfg_HissEffectRate;
  Next.NHAPPY = Next.NHAPPY + Next.HISS * (double)uPlansim::pv.cfg_HissEffectRate;
  Next.CHAPPY = uPlansim::min(Next.CHAPPY, 100.0);
  Next.NHAPPY = uPlansim::min(Next.NHAPPY, 100.0);
  // Terra Form
  if (uPlansim::pv.TerraForm == 1) {
    if (Next.TEMP != (double)uPlansim::pv.TerraFormLimit) {
      if (Next.TEMP < (double)uPlansim::pv.TerraFormLimit) {
        Next.TEMP = Next.TEMP + (double)uPlansim::pv.TerraFormStep;
        if (Next.TEMP > (double)uPlansim::pv.TerraFormLimit) {
          Next.TEMP = (double)uPlansim::pv.TerraFormLimit;
        }
      }
      if (Next.TEMP > (double)uPlansim::pv.TerraFormLimit) {
        Next.TEMP = Next.TEMP - (double)uPlansim::pv.TerraFormStep;
        if (Next.TEMP < (double)uPlansim::pv.TerraFormLimit) {
          Next.TEMP = (double)uPlansim::pv.TerraFormLimit;
        }
      }
    }
  }
  // Structure Decay
  if ((Next.NHAPPY < 40.0 && Next.NATTYPE > 0.0) || Next.CHAPPY < 40.0) {
    Next.M = uPlansim::max(Next.M - 10.0, 0.0);
    Next.F = uPlansim::max(Next.F - 10.0, 0.0);
  }
  rt::write(rt::Output, {rt::fi(rt::trunc_(Next.CHAPPY)), rt::fs(rt::lit(" P:"))});
  // Pillage by Quapla 2013.  PILLAGE-CHECK: planet simulator, after growth and taxes - see the note in Building.cpp (13a)
  if (Now.NOPILL == 0.0) {
    uPlansim::PILL(Next, Now);
  }
  rt::write(rt::Output, {rt::fi(rt::trunc_(Next.CHAPPY)), rt::fs(rt::lit(" R:"))});
  // RGA
  if (Now.NORGA == 0.0) {
    Next.MC = (double)rt::trunc_(0.7 * Next.MC);
    Next.SUP = (double)rt::trunc_(0.6 * Next.SUP);
    Next.CLANS = (double)rt::trunc_(0.8 * Next.CLANS);
    Next.M = (double)rt::trunc_(0.4 * Next.M);
    Next.F = (double)rt::trunc_(0.7 * Next.F);
    Next.DP = (double)rt::trunc_(0.8 * Next.DP);
    Next.CHAPPY = Next.CHAPPY - 60.0;
    Next.NHAPPY = uPlansim::min(Next.NHAPPY + 30.0, 100.0);
  }
  // Production
  uPlansim::MineMinerals(Next, Next, (double)uPlansim::pv.RaceMine);
  uPlansim::SuppliesProduction(Next, Next, (double)uPlansim::pv.RaceProduction);
  // Planetary happy change
  Next.CHAPPY = Next.CHAPPY + (double)rt::trunc_(uPlansim::CHappyChange(Next));
  Next.NHAPPY = Next.NHAPPY + (double)rt::trunc_(uPlansim::NHappyChange(Next));
  Next.CHAPPY = uPlansim::min(Next.CHAPPY, 100.0);
  Next.NHAPPY = uPlansim::min(Next.NHAPPY, 100.0);
  // Planetary tax
  Next.MC = Next.MC + uPlansim::min(uPlansim::ClansIncome(Next, (double)uPlansim::pv.CTaxRate) + uPlansim::NativesIncome(Next, (double)uPlansim::pv.NTaxRate), (double)uPlansim::pv.cfg_MaxPlanetaryIncome);
  // Col i Nat growth
  Next.CLANS = Next.CLANS + (double)rt::trunc_(uPlansim::COLgrowth(Next, (double)uPlansim::pv.RaceGrowth) / 100.0);
  Next.NATCLANS = Next.NATCLANS + (double)rt::trunc_(uPlansim::NATgrowth(Next) / 100.0);
  // COL i Nat loss
  temp1 = uPlansim::COLclimatedeaths(Next);
  temp2 = uPlansim::NATclimatedeaths(Next);
  if (uPlansim::pv.cfg_AllowEatingSupplies == 1) {
    Next.SUP = uPlansim::max(0.0, Next.SUP - uPlansim::OverpopulationSupplLoss(Next));
  }
  // clear tax if < 30
  if (Next.NHAPPY < 30.0 && Next.NTAX != 0.0) {
    Next.NTAX = 0.0;
  }
  if (Next.CHAPPY < 30.0 && Next.CTAX != 0.0) {
    Next.CTAX = 0.0;
  }
  if (Next.M > uPlansim::MaxMonPlanet(Next)) {
    Next.M = Next.M - uPlansim::min(Next.M - uPlansim::MaxMonPlanet(Next), (double)uPlansim::pv.cfg_StructureDecayPerTurn);
  }
  if (Next.F > uPlansim::MaxFonPlanet(Next)) {
    Next.F = Next.F - uPlansim::min(Next.F - uPlansim::MaxFonPlanet(Next), (double)uPlansim::pv.cfg_StructureDecayPerTurn);
  }
  if (Next.DP > uPlansim::MaxDPonPlanet(Next)) {
    Next.DP = Next.DP - uPlansim::min(Next.DP - uPlansim::MaxDPonPlanet(Next), (double)uPlansim::pv.cfg_StructureDecayPerTurn);
  }
  temp1 = temp1 + uPlansim::COLdeathsfighting(Next);
  temp2 = temp2 + uPlansim::NATdeathsfighting(Next);
  temp1 = temp1 + uPlansim::COLdeathsAmorphous(Next);
  Next.CLANS = uPlansim::max(0.0, Next.CLANS - (double)rt::trunc_(temp1 / 100.0));
  Next.NATCLANS = uPlansim::max(0.0, Next.NATCLANS - (double)rt::trunc_(temp2 / 100.0));
  // Assimilation by BORG
  if (uVPAData::NuR(rt::trunc_(Next.OWNER)) == 6) {
    uPlansim::NativesAssimilation(Next, Next);
  }
  Next.TURN = Next.TURN + 1.0;
}

void CopyToMyPlanet(uPlansim::MyPlanet& in_, uVPAData::PRec* p, i16 turn_) {
  if (p != nullptr) {
    {
      auto& w1 = (*rt::nn(p));
      in_.OWNER = (double)rt::nn(p)->owner;
      in_.CLANS = (double)rt::nn(p)->colonists;
      in_.CHAPPY = (double)rt::nn(p)->Cstat;
      in_.NATCLANS = (double)rt::nn(p)->natives;
      in_.NHAPPY = (double)rt::nn(p)->Nstat;
      in_.CTAX = (double)rt::nn(p)->Ctax;
      in_.NTAX = (double)rt::nn(p)->Ntax;
      in_.SUP = (double)rt::nn(p)->supplies;
      in_.MC = (double)rt::nn(p)->funds;
      in_.DP = (double)rt::nn(p)->defense;
      in_.M = (double)rt::nn(p)->mines;
      in_.F = (double)rt::nn(p)->factories;
      in_.NEU = (double)rt::nn(p)->N;
      in_.TRI = (double)rt::nn(p)->T;
      in_.DUR = (double)rt::nn(p)->D;
      in_.MOL = (double)rt::nn(p)->M;
      in_.NEUDEN = (double)rt::nn(p)->Nm;
      in_.TRIDEN = (double)rt::nn(p)->Tm;
      in_.DURDEN = (double)rt::nn(p)->Dm;
      in_.MOLDEN = (double)rt::nn(p)->Mm;
      in_.NATTYPE = (double)rt::nn(p)->Nrace;
      in_.NATGOV = (double)rt::nn(p)->Ngovt;
      in_.NATPCT = uVPAData::NatPct(uVPAData::PlanetIdOf(p), rt::nn(p)->Ngovt);
      in_.TEMP = (double)rt::nn(p)->climate;
      in_.TURN = (double)turn_;
      in_.NEUCORE = (double)rt::nn(p)->Nc;
      in_.TRICORE = (double)rt::nn(p)->Tc;
      in_.DURCORE = (double)rt::nn(p)->Dc;
      in_.MOLCORE = (double)rt::nn(p)->Mc;
    }
  }
}

rt::PStr<255> NStrD(double a) {
  rt::PStr<255> NStrD_r;
  rt::sassign(NStrD_r, rt::sv(uStrF::NStr0(rt::trunc_(a))));
  return NStrD_r;
}

struct DrawPlanet_F {
  i16 sx;
  i16 sy;
  uPlansim::MyPlanet in_;
  i16 ystep;
  u8 c_;
  rt::PStr<18> s;
  rt::PStr<8> s1;
  i32 l;
  rt::PStr<255> WriteTaxes(i16 tax) {
    rt::PStr<7> s;
    rt::PStr<255> WriteTaxes_r;
    if (tax == 0) {
      rt::sassign(s, rt::lit("No"));
    } else {
      rt::sassign(s, rt::cat(rt::sv(uStrF::NStr(tax)), rt::lit("%")));
    }
    rt::sassign(WriteTaxes_r, rt::cat(rt::lit(" Taxes: "), rt::sv(s)));
    return WriteTaxes_r;
  }
  i16 MaxPlanetStruct(double colonists, i16 limit) {
    i16 MaxPlanetStruct_r;
    MaxPlanetStruct_r = 0;
    if (colonists > 0.0) {
      if (colonists <= (double)limit) {
        MaxPlanetStruct_r = rt::trunc_(colonists);
      } else if (uVPAData::v.Addon.NU) {
        MaxPlanetStruct_r = rt::trunc_(rt::sqrt_((double)(rt::trunc_(colonists) - limit))) + limit;
      } else {
        MaxPlanetStruct_r = rt::round_(rt::sqrt_((double)(rt::trunc_(colonists) - limit))) + limit;
      }
    }
    return MaxPlanetStruct_r;
  }
  void run() {
    c_ = uptcgraph::LightGreen;
    uptcgraph::SetColor(c_);
    ystep = 8;
    uptcgraph::OutTextXY(sx, sy, rt::cat(rt::lit("Turn    "), rt::sv(uPlansim::NStrD(in_.TURN))));
    sy += ystep;
    uptcgraph::OutTextXY(sx, sy, rt::cat(rt::lit("Race: "), rt::sv(uVPAData::v.RaceName[rt::trunc_(in_.OWNER)])));
    sy += 2 * ystep;
    uptcgraph::OutTextXY(sx, sy, rt::cat(rt::lit("Climate: "), rt::sv(uStrF::NStrMax(rt::trunc_(100.0 - in_.TEMP), 3, '+')), rt::lit(" "), rt::sv(uVPAData::c.ClimStr[uVPAData::ClimateType(rt::trunc_(in_.TEMP))])));
    sy += ystep;
    if (in_.NATTYPE > 0.0) {
      uptcgraph::OutTextXY(sx, sy, rt::PStr<255>(rt::lit("Natives:")));
      sy += ystep;
      uptcgraph::OutTextXY(sx, sy, rt::cat(rt::lit(" Race : "), rt::sv(uVPAData::c.NatRace[rt::trunc_(in_.NATTYPE)])));
      sy += ystep;
      uptcgraph::OutTextXY(sx, sy, rt::cat(rt::lit(" Gov. : "), rt::sv(uVPAData::c.NatGovt[rt::trunc_(in_.NATGOV)])));
      sy += ystep;
      uptcgraph::OutTextXY(sx, sy, rt::cat(rt::lit(" Pop. : "), rt::sv(uPlansim::NStrD(in_.NATCLANS)), rt::lit("00")));
      sy += ystep;
      uptcgraph::OutTextXY(sx, sy, WriteTaxes(rt::trunc_(in_.NTAX)));
      sy += ystep;
      uptcgraph::SetColor(uAuxF::IIF(rt::trunc_(in_.NHAPPY) >= 70, c_, uAuxF::IIF(rt::trunc_(in_.NHAPPY) < 30, uptcgraph::LightRed, uptcgraph::Yellow)));
      uptcgraph::OutTextXY(sx, sy, rt::cat(rt::lit(" Happy: "), rt::sv(uPlansim::NStrD(in_.NHAPPY)), rt::lit("%")));
      uptcgraph::SetColor(c_);
      sy += ystep;
    } else {
      sy += ystep;
      uptcgraph::OutTextXY(sx, sy, rt::PStr<255>(rt::lit("(no native life)")));
      sy += 5 * ystep;
    }
    if (in_.CLANS > 0.0) {
      uptcgraph::OutTextXY(sx, sy, rt::PStr<255>(rt::lit("Colonists:")));
      sy += ystep;
      uptcgraph::OutTextXY(sx, sy, rt::cat(rt::lit(" Pop. : "), rt::sv(uPlansim::NStrD(in_.CLANS)), rt::lit("00")));
      sy += ystep;
      uptcgraph::OutTextXY(sx, sy, WriteTaxes(rt::trunc_(in_.CTAX)));
      sy += ystep;
      uptcgraph::SetColor(uAuxF::IIF(rt::trunc_(in_.CHAPPY) >= 70, c_, uAuxF::IIF(rt::trunc_(in_.CHAPPY) < 30, uptcgraph::LightRed, uptcgraph::Yellow)));
      uptcgraph::OutTextXY(sx, sy, rt::cat(rt::lit(" Happy: "), rt::sv(uPlansim::NStrD(in_.CHAPPY)), rt::lit("%")));
    } else {
      sy += ystep;
      uptcgraph::SetColor(uptcgraph::LightRed);
      uptcgraph::OutTextXY(sx, sy, rt::PStr<255>(rt::lit("no Colonists")));
      sy += ystep;
      uptcgraph::OutTextXY(sx, sy, rt::PStr<255>(rt::lit("(Planet lost)")));
      sy += ystep;
    }
    uptcgraph::SetColor(c_);
    sy += 2 * ystep;
    uptcgraph::SetColor(c_);
    l = MaxPlanetStruct(in_.CLANS, 200);
    rt::str(rt::fr(in_.M, 3, 0), s);
    rt::str(rt::fi(l), s1);
    uptcgraph::OutTextXY(sx, sy, rt::cat(rt::lit("Mines    :    /"), rt::sv(s1)));
    if (rt::trunc_(in_.M) > l) {
      uptcgraph::SetColor(uptcgraph::Red);
    }
    uptcgraph::OutTextXY(sx + 88, sy, rt::PStr<255>(rt::sv(s)));
    uptcgraph::SetColor(c_);
    uptcgraph::OutTextXY(sx + 168, sy, rt::cat(rt::lit("LIZ Hissing Ships: "), rt::sv(uPlansim::NStrD(in_.HISS))));
    // Quapla
    sy += ystep;
    l = MaxPlanetStruct(in_.CLANS, 100);
    rt::str(rt::fr(in_.F, 3, 0), s);
    rt::str(rt::fi(l), s1);
    uptcgraph::OutTextXY(sx, sy, rt::cat(rt::lit("Factories:    /"), rt::sv(s1)));
    if (rt::trunc_(in_.F) > l) {
      uptcgraph::SetColor(uptcgraph::Red);
    }
    uptcgraph::OutTextXY(sx + 88, sy, rt::PStr<255>(rt::sv(s)));
    uptcgraph::SetColor(c_);
    uptcgraph::OutTextXY(sx + 168, sy, rt::PStr<255>(rt::lit("Klingon Pillage  :")));
    // Quapla
    if (in_.NOPILL > 0.0) {
      uptcgraph::OutTextXY(sx + 320, sy, rt::PStr<255>(rt::lit("No ")));
    } else {
      uptcgraph::OutTextXY(sx + 320, sy, rt::PStr<255>(rt::lit("Yes")));
    }
    sy += ystep;
    l = MaxPlanetStruct(in_.CLANS, 50);
    rt::str(rt::fr(in_.DP, 3, 0), s);
    rt::str(rt::fi(l), s1);
    uptcgraph::OutTextXY(sx, sy, rt::cat(rt::lit("Defense  :    /"), rt::sv(s1)));
    if (rt::trunc_(in_.DP) > l) {
      uptcgraph::SetColor(uptcgraph::Red);
    }
    uptcgraph::OutTextXY(sx + 88, sy, rt::PStr<255>(rt::sv(s)));
    uptcgraph::SetColor(c_);
    uptcgraph::OutTextXY(sx + 168, sy, rt::PStr<255>(rt::lit("Rebel RGA        : ")));
    // Quapla
    if (in_.NORGA > 0.0) {
      uptcgraph::OutTextXY(sx + 320, sy, rt::PStr<255>(rt::lit("No ")));
    } else {
      uptcgraph::OutTextXY(sx + 320, sy, rt::PStr<255>(rt::lit("Yes")));
    }
    sy += 2 * ystep;
    uptcgraph::OutTextXY(sx, sy, rt::cat(rt::lit("Supplies: "), rt::sv(uPlansim::NStrD(in_.SUP))));
    sy += ystep;
    uptcgraph::OutTextXY(sx, sy, rt::cat(rt::lit("Funds   : "), rt::sv(uPlansim::NStrD(in_.MC))));
    sy += 2 * ystep;
    uptcgraph::OutTextXY(sx, sy, rt::cat(rt::lit("Neutronium: "), rt::sv(uPlansim::NStrD(in_.NEU))));
    sy += ystep;
    uptcgraph::OutTextXY(sx, sy, rt::cat(rt::lit("Tritanium : "), rt::sv(uPlansim::NStrD(in_.TRI))));
    sy += ystep;
    uptcgraph::OutTextXY(sx, sy, rt::cat(rt::lit("Duranium  : "), rt::sv(uPlansim::NStrD(in_.DUR))));
    sy += ystep;
    uptcgraph::OutTextXY(sx, sy, rt::cat(rt::lit("Molybdenum: "), rt::sv(uPlansim::NStrD(in_.MOL))));
    sy += ystep;
  }
};
void DrawPlanet(i16 sx, i16 sy, uPlansim::MyPlanet in_) {
  DrawPlanet_F f_{sx, sy, in_};
  f_.run();
}

struct PlanSimDo_F {
  i16 mx;
  i16 my;
  i16 i;
  u16 chh;
  uPlansim::MyPlanet nowPlanet;
  uPlansim::MyPlanet nextPlanet;
  rt::Arr<uPlansim::MyPlanet*,1,184> history;
  i16 historyStart;
  i16 historyEnd;
  i16 historyIndex;
  i16 showPlot;
  rt::Arr<Bool,1,8> show;
  static constexpr int MaxHistoryIndex = 184;
  static constexpr int MaxShow = 8;
  i32 calc(i16 i, uPlansim::MyPlanet* planet) {
    i32 ret;
    i32 calc_r;
    if (show[i]) {
      switch (i) {
      case 1: {
        ret = rt::trunc_(rt::nn(planet)->CLANS);
        break;
      }
      case 2: {
        ret = rt::trunc_(rt::nn(planet)->CHAPPY);
        break;
      }
      case 3: {
        ret = rt::trunc_(rt::nn(planet)->CTAX);
        break;
      }
      case 4: {
        ret = rt::trunc_(rt::nn(planet)->NATCLANS);
        break;
      }
      case 5: {
        ret = rt::trunc_(rt::nn(planet)->NHAPPY);
        break;
      }
      case 6: {
        ret = rt::trunc_(rt::nn(planet)->NTAX);
        break;
      }
      case 7: {
        ret = rt::trunc_(rt::nn(planet)->SUP);
        break;
      }
      case 8: {
        ret = rt::trunc_(rt::nn(planet)->MC);
        break;
      }
      }
      calc_r = ret;
      if (ret == 0) {
        calc_r = 1;
      }
    } else {
      calc_r = 1;
    }
    return calc_r;
  }
  void DrawShortCuts(i16 x, i16 y, i16 nattype, i16 clans) {
    uptcgraph::SetColor(uptcgraph::White);
    // OutTextXY(x+8,y,'u');
    y += 8;
    uptcgraph::OutTextXY(x + 24, y, rt::PStr<255>(rt::lit("e")));
    y += 16;
    uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::lit("C")));
    y += 16;
    if (nattype != 0) {
      uptcgraph::OutTextXY(x + 8, y, rt::PStr<255>(rt::lit("R")));
      y += 8;
      uptcgraph::OutTextXY(x + 8, y, rt::PStr<255>(rt::lit("G")));
      y += 8;
      uptcgraph::OutTextXY(x + 8, y, rt::PStr<255>(rt::lit("P")));
      y += 8;
      uptcgraph::OutTextXY(x + 8, y, rt::PStr<255>(rt::lit("T")));
      y += 8;
      uptcgraph::OutTextXY(x + 8, y, rt::PStr<255>(rt::lit("H")));
      y += 8;
    } else {
      y += 40;
    }
    y += 8;
    if (clans > 0) {
      // Quapla
      uptcgraph::OutTextXY(x + 16, y, rt::PStr<255>(rt::lit("o")));
      y += 8;
      uptcgraph::OutTextXY(x + 24, y, rt::PStr<255>(rt::lit("x")));
      y += 8;
      uptcgraph::OutTextXY(x + 40, y, rt::PStr<255>(rt::lit("y")));
    } else {
      y += 16;
    }
    y += 8;
    y += 8;
    uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::lit("M")));
    uptcgraph::OutTextXY(x + 184, y, rt::PStr<255>(rt::lit("Z")));
    y += 8;
    uptcgraph::OutTextXY(x + 8, y, rt::PStr<255>(rt::lit("a")));
    uptcgraph::OutTextXY(x + 168, y, rt::PStr<255>(rt::lit("K")));
    // Quapla
    y += 8;
    uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::lit("D")));
    uptcgraph::OutTextXY(x + 184, y, rt::PStr<255>(rt::lit("b")));
    // Quapla
    y += 8;
    y += 8;
    uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::lit("S")));
    y += 8;
    uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::lit("F")));
    y += 8;
    y += 8;
    uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::lit("N")));
    y += 8;
    uptcgraph::OutTextXY(x + 16, y, rt::PStr<255>(rt::lit("i")));
    y += 8;
    uptcgraph::OutTextXY(x + 8, y, rt::PStr<255>(rt::lit("u")));
    y += 8;
    uptcgraph::OutTextXY(x + 16, y, rt::PStr<255>(rt::lit("l")));
    y += 8;
  }
  void DrawHistory() {
    constexpr int XSize = 550;
    constexpr int YSize = 200;
    constexpr int X0 = 54;
    constexpr int Y0 = 465;
    constexpr int Yn = 10;
    uPlansim::MyPlanet* t;
    i32 i;
    i32 i_;
    i32 m1;
    i32 m2;
    i32 k;
    i32 sc;
    rt::Arr<i32,1,8> m1_;
    rt::Arr<i32,1,8> m2_;
    i32 t0;
    i32 j;
    i32 dx;
    i32 dy;
    rt::Arr<Bool,1,8> r;
    i32 ii_;
    i16 x;
    i16 y;
    rt::PStr<255> s;
    i_ = 0;
    for (rt::Up f1(i, 1, MaxShow); f1.go; f1.next()) {
      if (show[i]) {
        i_ = i;
        break;
      }
    }
    ii_ = showPlot;
    uptcgraph::SetColor(uptcgraph::DarkGray);
    uptcgraph::Rectangle(53, 466, 604, 265);
    dx = 68;
    x = (i64)ii_ * dx + uAuxF::IIF(ii_ == 8, 16, 0) + uAuxF::IIF(ii_ == 7 || ii_ == 4, -8, 0) - 16 - 1;
    y = 255;
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(dx, y - 8, rt::PStr<255>(rt::lit("______COLONISTS_____")));
    uptcgraph::OutTextXY((i64)dx * 4 - 8, y - 8, rt::PStr<255>(rt::lit("_______NATIVES_______")));
    uptcgraph::SetColor(uptcgraph::LightBlue);
    if (i_ != 0) {
      uptcgraph::MoveTo(x, y);
      uptcgraph::LineTo(x + 8, y);
      uptcgraph::LineTo(x + 8, y + 8);
      uptcgraph::LineTo(x, y + 8);
      uptcgraph::LineTo(x, y);
    }
    ++y;
    for (rt::Up f2(i, 1, MaxShow); f2.go; f2.next()) {
      uptcgraph::SetColor(uPlansim::pc.DrawHistory_RaceColor[i]);
      uptcgraph::OutTextXY((i64)i * dx + uAuxF::IIF(i == 8, 16, 0) + uAuxF::IIF(i == 7 || i == 4, -8, 0), y, rt::PStr<255>(rt::sv(uPlansim::pc.DrawHistory_Text[i])));
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY((i64)i * dx - 16 + uAuxF::IIF(i == 8, 16, 0) + uAuxF::IIF(i == 7 || i == 4, -8, 0), y, rt::PStr<255>(rt::sv(uStrF::NStr(i))));
      uptcgraph::SetColor(uptcgraph::LightGray);
      if (show[i]) {
        rt::sassign(s, rt::lit("+"));
      } else {
        rt::sassign(s, rt::lit("-"));
      }
      uptcgraph::OutTextXY((i64)i * dx - 8 + uAuxF::IIF(i == 8, 16, 0) + uAuxF::IIF(i == 7 || i == 4, -8, 0), y, s);
    }
    ii_ = 0;
    for (rt::Up f3(i, 1, MaxShow); f3.go; f3.next()) {
      if (show[i]) {
        ii_ = i;
        break;
      }
    }
    if (ii_ == 0) {
      return;
    }
    ii_ = showPlot;
    if (historyIndex == 1) {
      return;
    }
    j = 1;
    t = history[j];
    rt::fill(&r, 8, (int)uAuxF::No);
    // 4.1.80: was 11, r has MaxShow places
    for (rt::Up f4(i, 1, MaxShow); f4.go; f4.next()) {
      m1_[i] = 200000;
      m2_[i] = 0;
    }
    m1 = 200000;
    m2 = -1;
    t0 = rt::trunc_(rt::nn(t)->TURN);
    while (t != nullptr) {
      for (rt::Up f5(i, 1, MaxShow); f5.go; f5.next()) {
        k = calc(i, t);
        if (k > 0) {
          r[i] = show[i];
          m1_[i] = uPlansim::minL(m1_[i], k);
          m2_[i] = uPlansim::maxL(m2_[i], k);
        }
      }
      ++j;
      t = history[j];
      if (j == MaxHistoryIndex) {
        t = nullptr;
      }
    }
    m1 = m1_[ii_];
    m2 = m2_[ii_];
    dx = uPlansim::maxL(rt::idiv(XSize, (i64)historyEnd - t0), 1);
    // pixels per turn
    dy = ((i64)m2 - m1) / YSize + 1;
    // points per pixel
    for (rt::Up f6(i_, 1, 9); f6.go; f6.next()) {
      if (i_ <= MaxShow) {
        if (i_ != ii_) {
          i = i_;
        } else {
          i = 0;
        }
      } else {
        i = ii_;
      }
      if (i > 0 && r[i]) {
        dx = uPlansim::maxL(rt::idiv(XSize, (i64)historyEnd - t0), 1);
        // pixels per turn
        dy = ((i64)m2_[i] - m1_[i]) / YSize + 1;
        // points per pixel
        uptcgraph::SetColor(uPlansim::pc.DrawHistory_RaceColor[i]);
        j = 1;
        t = history[j];
        uptcgraph::MoveTo(X0 + (rt::trunc_(rt::nn(t)->TURN) - t0) * dx, Y0 - rt::idiv((i64)calc(i, t) - m1_[i], dy));
        while (t != nullptr) {
          sc = calc(i, t);
          if (sc >= 0) {
            uptcgraph::LineTo(X0 + (rt::trunc_(rt::nn(t)->TURN) - t0) * dx, Y0 - rt::idiv((i64)sc - m1_[i], dy));
          } else {
            uptcgraph::MoveTo(X0 + (rt::trunc_(rt::nn(t)->TURN) - t0) * dx, Y0 - rt::idiv((i64)sc - m1_[i], dy));
          }
          ++j;
          t = history[j];
          if (j == MaxHistoryIndex) {
            t = nullptr;
          }
        }
      }
    }
    dx = uPlansim::maxL(rt::idiv(XSize, (i64)historyEnd - t0), 1);
    // pixels per turn
    dy = ((i64)m2 - m1) / YSize + 1;
    // points per pixel
    uptcgraph::SetTextJustify(uptcgraph::CenterText, uptcgraph::TopText);
    uptcgraph::SetColor(uptcgraph::DarkGray);
    j = 1;
    t = history[j];
    i = 0;
    while (t != nullptr) {
      k = X0 + (rt::trunc_(rt::nn(t)->TURN) - t0) * dx;
      uptcgraph::MoveTo(k, 466);
      if ((i64)k - i < 32) {
        uptcgraph::LineRel(0, 2);
      } else {
        uptcgraph::LineRel(0, 3);
        uptcgraph::OutTextXY(k, 472, rt::PStr<255>(rt::sv(uStrF::NStr(rt::trunc_(rt::nn(t)->TURN)))));
        i = k;
      }
      ++j;
      t = history[j];
      if (j == MaxHistoryIndex) {
        t = nullptr;
      }
    }
    uptcgraph::SetTextJustify(uptcgraph::RightText, uptcgraph::CenterText);
    dx = uPlansim::maxL(((i64)m2 - m1) / Yn / 5 * 5, 10);
    i = m1 / 5 * 5;
    while (i < m1 + YSize * (i64)dy) {
      k = Y0 - rt::idiv((i64)i - m1, dy);
      uptcgraph::MoveTo(53, k);
      uptcgraph::LineRel(-3, 0);
      uptcgraph::OutTextXY(49, k, rt::PStr<255>(rt::sv(uStrF::NStr(i))));
      i += dx;
    }
    uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
    uptcgraph::OutTextXY(0, 472, rt::PStr<255>(rt::lit("turn:")));
  }
  void ShowForecast() {
    double temp;
    i16 x;
    i16 y;
    i16 ystep;
    u8 c_;
    rt::PStr<255> s1;
    c_ = uptcgraph::LightGreen;
    uptcgraph::SetColor(c_);
    ystep = 8;
    y = 68;
    x = 168;
    // Quapla Bug
    if (nowPlanet.NATTYPE > 0.0 && rt::trunc_(nowPlanet.NATCLANS) != 0) {
      temp = (double)rt::trunc_(nextPlanet.NATCLANS - nowPlanet.NATCLANS);
      rt::str(rt::fr(temp, 5, 2), s1);
      uptcgraph::OutTextXY(x, y, rt::cat(rt::lit("growth: "), rt::sv(s1), rt::lit(" Clans")));
      y += 2 * ystep;
      temp = nextPlanet.NHAPPY - nowPlanet.NHAPPY;
      rt::str(rt::fr(temp, 3, 0), s1);
      if (rt::trunc_(temp) >= 0) {
        rt::del(s1, 1, 1);
        rt::sassign(s1, rt::cat(rt::lit("+"), rt::sv(s1)));
      }
      uptcgraph::OutTextXY(x, y, rt::cat(rt::lit(" happy: "), rt::sv(s1)));
      y += ystep;
    } else {
      y += 3 * ystep;
    }
    y += ystep;
    temp = (double)rt::trunc_(nextPlanet.CLANS - nowPlanet.CLANS);
    rt::str(rt::fr(temp, 5, 2), s1);
    uptcgraph::OutTextXY(x, y, rt::cat(rt::lit("growth: "), rt::sv(s1), rt::lit(" Clans")));
    y += 2 * ystep;
    temp = nextPlanet.CHAPPY - nowPlanet.CHAPPY;
    rt::str(rt::fr(temp, 2, 0), s1);
    if (rt::trunc_(temp) >= 0) {
      rt::del(s1, 1, 1);
      rt::sassign(s1, rt::cat(rt::lit("+"), rt::sv(s1)));
    }
    uptcgraph::OutTextXY(x, y, rt::cat(rt::lit(" happy: "), rt::sv(s1)));
    y += 6 * ystep;
    temp = nextPlanet.SUP - nowPlanet.SUP;
    rt::str(rt::fr(temp, 2, 0), s1);
    if (rt::trunc_(temp) == 0) {
      rt::del(s1, 1, 1);
      rt::sassign(s1, rt::cat(rt::lit("+"), rt::sv(s1)));
    }
    if (rt::trunc_(temp) > 0) {
      rt::sassign(s1, rt::cat(rt::lit("+"), rt::sv(s1)));
    }
    uptcgraph::OutTextXY(x, y, rt::cat(rt::lit("supplies: "), rt::sv(s1)));
    if (nowPlanet.NOPILL == 0.0) {
      uptcgraph::OutTextXY(x + 136, y, rt::cat(rt::lit("Pillaged: "), rt::sv(uPlansim::NStrD(nextPlanet.PILLSUP))));
    }
    y += ystep;
    temp = nextPlanet.MC - nowPlanet.MC;
    rt::str(rt::fr(temp, 2, 0), s1);
    if (rt::trunc_(temp) == 0) {
      rt::del(s1, 1, 1);
      rt::sassign(s1, rt::cat(rt::lit("+"), rt::sv(s1)));
    }
    if (rt::trunc_(temp) > 0) {
      rt::sassign(s1, rt::cat(rt::lit("+"), rt::sv(s1)));
    }
    uptcgraph::OutTextXY(x, y, rt::cat(rt::lit("income  : "), rt::sv(s1)));
    if (nowPlanet.NOPILL == 0.0) {
      uptcgraph::OutTextXY(x + 136, y, rt::cat(rt::lit("Pillaged: "), rt::sv(uPlansim::NStrD(nextPlanet.PILLMC))));
    }
    y += 2 * ystep;
    temp = nextPlanet.NEU - nowPlanet.NEU;
    rt::str(rt::fi(rt::trunc_(temp)), s1);
    uptcgraph::OutTextXY(x, y, rt::cat(rt::lit("extract : +"), rt::sv(s1)));
    rt::str(rt::fi(rt::trunc_(nowPlanet.NEUCORE)), s1);
    uptcgraph::OutTextXY(x + 136, y, rt::cat(rt::lit("core: "), rt::sv(s1)));
    y += ystep;
    temp = nextPlanet.TRI - nowPlanet.TRI;
    rt::str(rt::fi(rt::trunc_(temp)), s1);
    uptcgraph::OutTextXY(x, y, rt::cat(rt::lit("extract : +"), rt::sv(s1)));
    rt::str(rt::fi(rt::trunc_(nowPlanet.TRICORE)), s1);
    uptcgraph::OutTextXY(x + 136, y, rt::cat(rt::lit("core: "), rt::sv(s1)));
    y += ystep;
    temp = nextPlanet.DUR - nowPlanet.DUR;
    rt::str(rt::fi(rt::trunc_(temp)), s1);
    uptcgraph::OutTextXY(x, y, rt::cat(rt::lit("extract : +"), rt::sv(s1)));
    rt::str(rt::fi(rt::trunc_(nowPlanet.DURCORE)), s1);
    uptcgraph::OutTextXY(x + 136, y, rt::cat(rt::lit("core: "), rt::sv(s1)));
    y += ystep;
    temp = nextPlanet.MOL - nowPlanet.MOL;
    rt::str(rt::fi(rt::trunc_(temp)), s1);
    uptcgraph::OutTextXY(x, y, rt::cat(rt::lit("extract : +"), rt::sv(s1)));
    rt::str(rt::fi(rt::trunc_(nowPlanet.MOLCORE)), s1);
    uptcgraph::OutTextXY(x + 136, y, rt::cat(rt::lit("core: "), rt::sv(s1)));
    y += ystep;
  }
  void DrawFirst() {
    constexpr int HeadX = 224;
    uptcgraph::ClearDevice();
    uptcgraph::SetColor(uptcgraph::Yellow);
    uptcgraph::OutTextXY(HeadX, 0, rt::PStr<255>(rt::lit("PLANET SIMULATOR")));
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::Line(HeadX, 12, 351, 12);
    uPlansim::DrawPlanet(1, 12, nowPlanet);
    DrawShortCuts(1, 12, rt::trunc_(nowPlanet.NATTYPE), rt::trunc_(nowPlanet.CLANS));
    uPlansim::DrawPlanet(uScreen::SRX + 1 - 144, 12, nextPlanet);
    DrawHistory();
    ShowForecast();
  }
  i16 ChooseNatRace(i16 initrace) {
    i16 i;
    i16 j;
    i16 x;
    i16 y;
    i16 ChooseNatRace_r;
    x = 48;
    y = 52;
    j = initrace + 1;
    uScreen::NewMenu();
    uScreen::AddMenuItem(rt::PStr<50>(rt::lit("(none)")), uptcgraph::LightGray, uAuxF::No);
    for (rt::Up f7(i, 1, 9); f7.go; f7.next()) {
      uScreen::AddMenuItem(rt::PStr<50>(rt::sv(uVPAData::c.NatRace[i])), uptcgraph::LightGray, uAuxF::No);
    }
    uScreen::Clear(x - 3, y, x + 88 - 1 - 3, y + 88 - 4);
    uScreen::ChooseMenu(x, y, x + 2, x + 88, 10, uptcgraph::LightGray, uptcgraph::Yellow, j, uAuxF::No, uAuxF::No, -1);
    if (uScreen::v.MenuKey != 27 && uScreen::v.MenuValue != 0) {
      ChooseNatRace_r = uScreen::v.MenuValue - 1;
    } else {
      ChooseNatRace_r = initrace;
    }
    return ChooseNatRace_r;
  }
  i16 ChooseNatGov(i16 initrace) {
    i16 i;
    i16 j;
    i16 x;
    i16 y;
    i16 ChooseNatGov_r;
    x = 48;
    y = 60;
    j = initrace;
    uScreen::NewMenu();
    for (rt::Up f8(i, 1, 9); f8.go; f8.next()) {
      uScreen::AddMenuItem(rt::PStr<50>(rt::sv(uVPAData::c.NatGovt[i])), uptcgraph::LightGray, uAuxF::No);
    }
    uScreen::Clear(x - 3, y, x + 112 - 1 - 3, y + 80 - 4);
    uScreen::ChooseMenu(x, y, x + 2, x + 112, 9, uptcgraph::LightGray, uptcgraph::Yellow, j, uAuxF::No, uAuxF::No, -1);
    if (uScreen::v.MenuKey != 27 && uScreen::v.MenuValue != 0) {
      ChooseNatGov_r = uScreen::v.MenuValue;
    } else {
      ChooseNatGov_r = initrace;
    }
    return ChooseNatGov_r;
  }
  i16 ChooseRace(i16 initrace) {
    i16 i;
    i16 j;
    i16 x;
    i16 y;
    i16 ChooseRace_r;
    x = 48;
    y = 20;
    j = initrace;
    uScreen::NewMenu();
    for (rt::Up f9(i, 1, 11); f9.go; f9.next()) {
      uScreen::AddMenuItem(rt::PStr<50>(rt::sv(uVPAData::v.RaceName[i])), uptcgraph::LightGray, uAuxF::No);
    }
    uScreen::Clear(x - 3, y, x + 88 - 1 - 3, y + 96 - 4);
    uScreen::ChooseMenu(x, y, x + 2, x + 88, 11, uptcgraph::LightGray, uptcgraph::Yellow, j, uAuxF::No, uAuxF::No, -1);
    if (uScreen::v.MenuKey != 27 && uScreen::v.MenuValue != 0) {
      ChooseRace_r = uScreen::v.MenuValue;
    } else {
      ChooseRace_r = initrace;
    }
    return ChooseRace_r;
  }
  i32 ChooseNumber(i32 x_, i32 y_, i32 len_, i32 arrow_, Bool yes_no_, i32 min__, i32 max__, i32 initnumber_) {
    i32 CN;
    i32 ChooseNumber_r;
    CN = -999;
    while (CN == -999) {
      CN = uVPA4::DoChooseNumber(x_, y_, len_, arrow_, yes_no_, min__, max__, initnumber_);
      if (CN == -999) {
        uScreen::c.helpscr = 5;
        uScreen::Help();
        uScreen::c.helpscr = 0;
        DrawFirst();
      }
    }
    ChooseNumber_r = CN;
    return ChooseNumber_r;
  }
  void run() {
    if (uVPAData::c.ltype != uVPAData::LockP || uVPAData::v.lplan == nullptr) {
      return;
    }
    if ((rt::nn(uVPAData::v.lplan)->Nc == -1 || rt::nn(uVPAData::v.lplan)->N == -1) || rt::nn(uVPAData::v.lplan)->Nm == -1) {
      return;
    }
    uPlansim::CopyToMyPlanet(nowPlanet, uVPAData::v.lplan, uVPAData::v.turn);
    if (nowPlanet.NATTYPE <= 0.0) {
      nowPlanet.NATGOV = 0.0;
      nowPlanet.NATPCT = 0.0;
      nowPlanet.NATCLANS = 0.0;
      nowPlanet.NTAX = 0.0;
      nowPlanet.NHAPPY = 0.0;
    }
    if (nowPlanet.OWNER <= 0.0) {
      nowPlanet.OWNER = (double)uVPAData::v.player;
    }
    if (nowPlanet.CLANS <= 0.0) {
      nowPlanet.CLANS = 100.0;
      nowPlanet.CHAPPY = 80.0;
      nowPlanet.CTAX = 0.0;
      nowPlanet.SUP = 0.0;
      nowPlanet.MC = 0.0;
    }
    // Getting Ship-Data Quapla - Who knows how to get Ship-Info here? Mail: sfplanets@gmx.de
    nowPlanet.HISS = 0.0;
    nowPlanet.NOPILL = 1.0;
    nowPlanet.NORGA = 1.0;
    historyStart = uVPAData::v.turn;
    historyEnd = uVPAData::v.turn;
    for (rt::Up f10(i, 1, MaxHistoryIndex); f10.go; f10.next()) {
      history[i] = nullptr;
    }
    show[1] = true;
    showPlot = 1;
    for (rt::Up f11(i, 2, MaxShow); f11.go; f11.next()) {
      show[i] = false;
    }
    historyIndex = 1;
    rt::new_(history[1]);
    (*rt::nn(history[1])) = nowPlanet;
    uPlansim::pv.cfg_ClimateLimitsPopulation = 1;
    uPlansim::pv.cfg_NativeClimateDeathRate = 0;
    uPlansim::pv.cfg_CrystalSinTempBehavior = 0;
    uPlansim::pv.cfg_CrystalsLikeDesert = 1;
    uPlansim::pv.cfg_MaxColTempSlope = 1000;
    uPlansim::pv.cfg_AllowEatingSupplies = 1;
    uPlansim::pv.cfg_ClimateDeathRate = 10;
    uPlansim::pv.cfg_AssimRate = 100;
    uPlansim::pv.cfg_StructureDecayPerTurn = 5;
    uPlansim::pv.cfg_MaxPlanetaryIncome = uVPAData::c.MaxIncome;
    uPlansim::pv.cfg_HissEffectRate = uVPAData::c.HissEffect;
    uPlansim::pv.TerraForm = 0;
    uPlansim::pv.TerraFormLimit = 0;
    uPlansim::pv.TerraFormStep = 0;
    uPlansim::pv.RaceGrowth = 100;
    uPlansim::pv.RaceMine = uVPAData::c.MinRate[rt::trunc_(nowPlanet.OWNER)];
    uPlansim::pv.RaceProduction = uVPAData::c.ProductionRate[rt::trunc_(nowPlanet.OWNER)];
    uPlansim::pv.CTaxRate = uVPAData::c.TaxCRate[rt::trunc_(nowPlanet.OWNER)];
    uPlansim::pv.NTaxRate = uVPAData::c.TaxNRate[rt::trunc_(nowPlanet.OWNER)];
    uScreen::MouseOff();
    uMouse::c.MouseDisabled = true;
    mx = uMouse::v.MouseX;
    my = uMouse::v.MouseY;
    uScreen::c.helpscr = 9;
    uPlansim::DoNextTurn(nextPlanet, nowPlanet);
    DrawFirst();
    do {
      chh = uKeyboard::ReadKey();
      switch (chh) {
      case 15104: {
        uptcgraph::ClearDevice();
        uScreen::Help();
        DrawFirst();
        break;
      }
      // tab
      case 9: {
        i = 1;
        while (i <= MaxShow) {
          ++showPlot;
          if (showPlot > MaxShow) {
            showPlot = 1;
          }
          if (show[showPlot]) {
            break;
          }
          ++i;
        }
        DrawFirst();
        break;
      }
      case 49 ... 56: {
        // 4.1.80: key 9 wrote behind the table
        if (show[chh - 49 + 1]) {
          show[chh - 49 + 1] = false;
        } else {
          show[chh - 49 + 1] = true;
        }
        if (!show[showPlot]) {
          i = 1;
          while (i < MaxShow) {
            ++showPlot;
            if (showPlot > MaxShow) {
              showPlot = 1;
            }
            if (show[showPlot]) {
              break;
            }
            ++i;
          }
        }
        DrawFirst();
        break;
      }
      case 43: case 61: case 19712: {
        if (historyIndex < MaxHistoryIndex) {
          nowPlanet = nextPlanet;
          ++historyIndex;
          rt::new_(history[historyIndex]);
          (*rt::nn(history[historyIndex])) = nowPlanet;
          ++historyEnd;
          uPlansim::DoNextTurn(nextPlanet, nowPlanet);
          DrawFirst();
        }
        break;
      }
      // ctrl rt
      case 29696: {
        i = 0;
        while (i < 10 && historyIndex < MaxHistoryIndex) {
          nowPlanet = nextPlanet;
          ++historyIndex;
          rt::new_(history[historyIndex]);
          (*rt::nn(history[historyIndex])) = nowPlanet;
          ++historyEnd;
          uPlansim::DoNextTurn(nextPlanet, nowPlanet);
          ++i;
        }
        DrawFirst();
        break;
      }
      case 45: case 95: case 19200: {
        if (historyIndex > 1) {
          rt::freemem((void*)history[historyIndex]);
          history[historyIndex] = nullptr;
          --historyIndex;
          nowPlanet = (*rt::nn(history[historyIndex]));
          --historyEnd;
          uPlansim::DoNextTurn(nextPlanet, nowPlanet);
          DrawFirst();
        }
        break;
      }
      // ctrl lf
      case 29440: {
        i = 0;
        while (i < 10 && historyIndex > 1) {
          rt::freemem((void*)history[historyIndex]);
          history[historyIndex] = nullptr;
          --historyIndex;
          nowPlanet = (*rt::nn(history[historyIndex]));
          --historyEnd;
          ++i;
        }
        uPlansim::DoNextTurn(nextPlanet, nowPlanet);
        DrawFirst();
        break;
      }
      case 114: {
        nowPlanet.NATTYPE = (double)ChooseNatRace(rt::trunc_(nowPlanet.NATTYPE));
        (*rt::nn(history[historyIndex])) = nowPlanet;
        uPlansim::DoNextTurn(nextPlanet, nowPlanet);
        DrawFirst();
        break;
      }
      case 107: {
        // Pillage by Quapla
        if (nowPlanet.NOPILL > 0.0) {
          nowPlanet.NOPILL = 0.0;
        } else {
          nowPlanet.NOPILL = 1.0;
        }
        uPlansim::DoNextTurn(nextPlanet, nowPlanet);
        DrawFirst();
        break;
      }
      case 98: {
        // RGA by Quapla
        if (nowPlanet.NORGA > 0.0) {
          nowPlanet.NORGA = 0.0;
        } else {
          nowPlanet.NORGA = 1.0;
        }
        uPlansim::DoNextTurn(nextPlanet, nowPlanet);
        DrawFirst();
        break;
      }
      case 122: {
        // Hiss by Quapla
        nowPlanet.HISS = (double)ChooseNumber(321, 132, 3, -2, uAuxF::Yes, 0, 500, rt::trunc_(nowPlanet.HISS));
        (*rt::nn(history[historyIndex])) = nowPlanet;
        uPlansim::DoNextTurn(nextPlanet, nowPlanet);
        DrawFirst();
        break;
      }
      case 103: {
        if (nowPlanet.NATTYPE > 0.0) {
          nowPlanet.NATGOV = (double)ChooseNatGov(rt::trunc_(nowPlanet.NATGOV));
          nowPlanet.NATPCT = nowPlanet.NATGOV * 20.0;
          (*rt::nn(history[historyIndex])) = nowPlanet;
          uPlansim::DoNextTurn(nextPlanet, nowPlanet);
          DrawFirst();
        }
        break;
      }
      case 101: {
        nowPlanet.OWNER = (double)ChooseRace(rt::trunc_(nowPlanet.OWNER));
        (*rt::nn(history[historyIndex])) = nowPlanet;
        uPlansim::pv.RaceMine = uVPAData::c.MinRate[rt::trunc_(nowPlanet.OWNER)];
        uPlansim::pv.RaceProduction = uVPAData::c.ProductionRate[rt::trunc_(nowPlanet.OWNER)];
        uPlansim::pv.CTaxRate = uVPAData::c.TaxCRate[rt::trunc_(nowPlanet.OWNER)];
        uPlansim::pv.NTaxRate = uVPAData::c.TaxNRate[rt::trunc_(nowPlanet.OWNER)];
        uPlansim::DoNextTurn(nextPlanet, nowPlanet);
        DrawFirst();
        break;
      }
      case 109: {
        nowPlanet.M = (double)ChooseNumber(89, 132, 3, -2, uAuxF::Yes, 0, 999, rt::trunc_(nowPlanet.M));
        (*rt::nn(history[historyIndex])) = nowPlanet;
        uPlansim::DoNextTurn(nextPlanet, nowPlanet);
        DrawFirst();
        break;
      }
      case 97: {
        nowPlanet.F = (double)ChooseNumber(89, 140, 3, -2, uAuxF::Yes, 0, 999, rt::trunc_(nowPlanet.F));
        (*rt::nn(history[historyIndex])) = nowPlanet;
        uPlansim::DoNextTurn(nextPlanet, nowPlanet);
        DrawFirst();
        break;
      }
      case 100: {
        nowPlanet.DP = (double)ChooseNumber(89, 148, 3, -2, uAuxF::Yes, 0, 999, rt::trunc_(nowPlanet.DP));
        (*rt::nn(history[historyIndex])) = nowPlanet;
        uPlansim::DoNextTurn(nextPlanet, nowPlanet);
        DrawFirst();
        break;
      }
      case 115: {
        nowPlanet.SUP = (double)ChooseNumber(81, 164, 6, -2, uAuxF::Yes, 0, 999999, rt::trunc_(nowPlanet.SUP));
        (*rt::nn(history[historyIndex])) = nowPlanet;
        uPlansim::DoNextTurn(nextPlanet, nowPlanet);
        DrawFirst();
        break;
      }
      case 102: {
        nowPlanet.MC = (double)ChooseNumber(81, 172, 6, -2, uAuxF::Yes, 0, 999999, rt::trunc_(nowPlanet.MC));
        (*rt::nn(history[historyIndex])) = nowPlanet;
        uPlansim::DoNextTurn(nextPlanet, nowPlanet);
        DrawFirst();
        break;
      }
      case 112: {
        if (nowPlanet.NATTYPE > 0.0) {
          nowPlanet.NATCLANS = (double)ChooseNumber(65, 68, 6, -2, uAuxF::Yes, 0, 999999, rt::trunc_(nowPlanet.NATCLANS));
          (*rt::nn(history[historyIndex])) = nowPlanet;
          uPlansim::DoNextTurn(nextPlanet, nowPlanet);
          DrawFirst();
        }
        break;
      }
      case 116: {
        if (nowPlanet.NATTYPE > 0.0) {
          nowPlanet.NTAX = (double)ChooseNumber(65, 76, 3, -2, uAuxF::Yes, 0, 100, rt::trunc_(nowPlanet.NTAX));
          (*rt::nn(history[historyIndex])) = nowPlanet;
          uPlansim::DoNextTurn(nextPlanet, nowPlanet);
          DrawFirst();
        }
        break;
      }
      case 104: {
        if (nowPlanet.NATTYPE > 0.0) {
          nowPlanet.NHAPPY = (double)ChooseNumber(65, 84, 4, -2, uAuxF::Yes, -300, 100, rt::trunc_(nowPlanet.NHAPPY));
          (*rt::nn(history[historyIndex])) = nowPlanet;
          uPlansim::DoNextTurn(nextPlanet, nowPlanet);
          DrawFirst();
        }
        break;
      }
      case 111: {
        nowPlanet.CLANS = (double)ChooseNumber(65, 100, 6, -2, uAuxF::Yes, 0, 999999, rt::trunc_(nowPlanet.CLANS));
        (*rt::nn(history[historyIndex])) = nowPlanet;
        uPlansim::DoNextTurn(nextPlanet, nowPlanet);
        DrawFirst();
        break;
      }
      case 120: {
        nowPlanet.CTAX = (double)ChooseNumber(65, 108, 3, -2, uAuxF::Yes, 0, 100, rt::trunc_(nowPlanet.CTAX));
        (*rt::nn(history[historyIndex])) = nowPlanet;
        uPlansim::DoNextTurn(nextPlanet, nowPlanet);
        DrawFirst();
        break;
      }
      case 121: {
        nowPlanet.CHAPPY = (double)ChooseNumber(65, 116, 4, -2, uAuxF::Yes, -300, 100, rt::trunc_(nowPlanet.CHAPPY));
        (*rt::nn(history[historyIndex])) = nowPlanet;
        uPlansim::DoNextTurn(nextPlanet, nowPlanet);
        DrawFirst();
        break;
      }
      case 99: {
        nowPlanet.TEMP = (double)(100 - (i64)ChooseNumber(73, 36, 3, -2, uAuxF::Yes, 0, 100, rt::trunc_(100.0 - nowPlanet.TEMP)));
        (*rt::nn(history[historyIndex])) = nowPlanet;
        uPlansim::DoNextTurn(nextPlanet, nowPlanet);
        DrawFirst();
        break;
      }
      case 110: {
        nowPlanet.NEU = (double)ChooseNumber(97, 188, 6, -2, uAuxF::Yes, 0, 999999, rt::trunc_(nowPlanet.NEU));
        (*rt::nn(history[historyIndex])) = nowPlanet;
        uPlansim::DoNextTurn(nextPlanet, nowPlanet);
        DrawFirst();
        break;
      }
      case 105: {
        nowPlanet.TRI = (double)ChooseNumber(97, 196, 6, -2, uAuxF::Yes, 0, 999999, rt::trunc_(nowPlanet.TRI));
        (*rt::nn(history[historyIndex])) = nowPlanet;
        uPlansim::DoNextTurn(nextPlanet, nowPlanet);
        DrawFirst();
        break;
      }
      case 117: {
        nowPlanet.DUR = (double)ChooseNumber(97, 204, 6, -2, uAuxF::Yes, 0, 999999, rt::trunc_(nowPlanet.DUR));
        (*rt::nn(history[historyIndex])) = nowPlanet;
        uPlansim::DoNextTurn(nextPlanet, nowPlanet);
        DrawFirst();
        break;
      }
      case 108: {
        nowPlanet.MOL = (double)ChooseNumber(97, 212, 6, -2, uAuxF::Yes, 0, 999999, rt::trunc_(nowPlanet.MOL));
        (*rt::nn(history[historyIndex])) = nowPlanet;
        uPlansim::DoNextTurn(nextPlanet, nowPlanet);
        DrawFirst();
        break;
      }
      }
    } while (!(chh == 27));
    for (rt::Up f12(i, 1, historyIndex); f12.go; f12.next()) {
      rt::freemem((void*)history[i]);
    }
    uScreen::c.helpscr = 0;
    uScreen::DrawRightScreen();
    uScreen::MoveMouseTo(mx, my);
    uMouse::c.MouseDisabled = false;
    uScreen::MouseOn();
    uScreen::ResetMouse();
    if (uVPAData::c.lock != 0) {
      uVPAData::c.force = uVPAData::c.lock;
      uScreen::c.ForceKey = 13;
    }
  }
};
void PlanSimDo() {
  PlanSimDo_F f_{};
  f_.run();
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
