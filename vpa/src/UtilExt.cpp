// Part of GodPlanets. First version translated from vpa64/src/vpa/utilext.pas (VPA64 4.1.85); this file is the source now.
#include "UtilExt.h"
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
namespace uUtilExt {
V_ v;
struct UtilXLoadSkore_hd;
#pragma pack(push,1)
struct UtilXLoadSkore_hd {
  rt::Arr<Char,1,96> junk;
  rt::Arr<Char,1,5> sig;
  i16 num;
  i16 ver;
};
#pragma pack(pop)
static_assert(sizeof(UtilXLoadSkore_hd)==105);
void ClearAll();
void SetDefaults();
#pragma pack(push,1)
struct PV {
  i16 i;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  rt::Arr<i32,1,4> SetDefaults_DefLv = {{750, 1500, 3000, 6000}};
};
#pragma pack(pop)
static PC pc;

Bool UtilXIsPHost() {
  Bool UtilXIsPHost_r;
  UtilXIsPHost_r = uVPAData::c.PHOST && !uVPAData::v.Addon.NU;
  return UtilXIsPHost_r;
}

rt::PStr<255> StrIf(Bool b, const rt::PStr<255>& a1, const rt::PStr<255>& a2) {
  rt::PStr<255> StrIf_r;
  if (b) {
    rt::sassign(StrIf_r, rt::sv(a1));
  } else {
    rt::sassign(StrIf_r, rt::sv(a2));
  }
  return StrIf_r;
}

void ClearAll() {
  i16 i;
  uUtilExt::v.NumBang = 0;
  for (rt::Up f1(i, uUtilExt::XUfoFirst, uUtilExt::XUfoLast); f1.go; f1.next()) {
    if (uUtilExt::v.XUfo[i] != nullptr) {
      rt::freemem((void*)uUtilExt::v.XUfo[i]);
      uUtilExt::v.XUfo[i] = nullptr;
    }
  }
  for (rt::Up f2(i, 0, 199); f2.go; f2.next()) {
    uUtilExt::v.WormUfo[i] = -1;
    uUtilExt::v.WormBidir[i] = -1;
  }
  rt::fill(&uUtilExt::v.NonExist, 2047, (int)0);
  uUtilExt::v.NumNonExist = 0;
  uUtilExt::v.NumXScore = 0;
  uUtilExt::v.PALOld = -1;
  uUtilExt::v.PALDecay = -1;
  uUtilExt::v.PALGain = -1;
  uUtilExt::v.PALTotal = -1;
  for (rt::Up f3(i, 1, uVPAData::NUM_SHIPS); f3.go; f3.next()) {
    uUtilExt::v.ShipExpPts[i] = -1;
  }
  for (rt::Up f4(i, 1, uVPAData::NUM_PLANETS); f4.go; f4.next()) {
    uUtilExt::v.PlanetExpPts[i] = -1;
  }
  uUtilExt::v.ShipExpGrowthId = 0;
  uUtilExt::v.ShipExpGrowth = 0;
  uUtilExt::v.LFName.len = 0;
  uUtilExt::v.LFOpen = uAuxF::No;
}

void UtilXBegin() {
  if (uUtilExt::v.UtilXTurn != uVPAData::c.today) {
    uUtilExt::ClearAll();
    uUtilExt::v.UtilXTurn = uVPAData::c.today;
  }
  uUtilExt::v.LFOpen = uAuxF::No;
}

void UtilXAddBang(i16 ax, i16 ay, i16 akind, i16 asid, i16 ainfo, const rt::PStr<255>& aname) {
  i16 i;
  if (ax <= 0 || ay <= 0) {
    return;
  }
  for (rt::Up f5(i, 1, uUtilExt::v.NumBang); f5.go; f5.next()) {
    // read twice (allies, restart) - keep one
    {
      auto& w1 = uUtilExt::v.Bang[i];
      if (w1.x == ax && w1.y == ay && w1.kind == akind && w1.sid == asid) {
        return;
      }
    }
  }
  if (uUtilExt::v.NumBang >= uUtilExt::MaxBang) {
    return;
  }
  ++uUtilExt::v.NumBang;
  {
    auto& w2 = uUtilExt::v.Bang[uUtilExt::v.NumBang];
    w2.x = ax;
    w2.y = ay;
    w2.kind = akind;
    w2.sid = asid;
    w2.info = ainfo;
    rt::sassign(w2.name, rt::sv(aname));
  }
}

void UtilXSetUfo(i16 id, const uVPAData::URec& u) {
  if (id < uUtilExt::XUfoFirst || id > uUtilExt::XUfoLast) {
    return;
  }
  if (uUtilExt::v.XUfo[id] == nullptr) {
    rt::new_(uUtilExt::v.XUfo[id]);
  }
  (*rt::nn(uUtilExt::v.XUfo[id])) = u;
}

void UtilXLoadSkore(i16 pl) {
  rt::File f;
  uUtilExt::UtilXLoadSkore_hd hd;
  uVPAData::URec u;
  i16 i;
  u16 rc;
  if (!uVPAData::OpenRW(f, rt::PStr<24>(rt::cat(rt::lit("SKORE"), rt::sv(uStrF::NStr(pl)), rt::lit(".DAT"))), uAuxF::No)) {
    return;
  }
  rt::blockread(f, &hd, (int)sizeof(uUtilExt::UtilXLoadSkore_hd), rc);
  if (rc == (int)sizeof(uUtilExt::UtilXLoadSkore_hd) && rt::cmp(rt::sv(hd.sig), rt::lit("yAmsz")) == 0 && hd.ver > 0 && hd.num > 100) {
    for (rt::Up f6(i, uUtilExt::XUfoFirst, uAuxF::Min(hd.num, uUtilExt::XUfoLast)); f6.go; f6.next()) {
      rt::fill(&u, (int)sizeof(uVPAData::URec), (int)0);
      rt::blockread(f, &u.color, uVPAData::URecordSize, rc);
      if (rc < uVPAData::URecordSize) {
        break;
      }
      if (u.color != 0) {
        u.when = uVPAData::c.today;
        rt::fill(&u.px1, 8, (int)255);
        uUtilExt::UtilXSetUfo(i, u);
      }
    }
  }
  uVPAData::CloseData(f);
}

i16 UtilXFindScore(i16 aid, Bool create) {
  i16 i;
  i16 UtilXFindScore_r;
  UtilXFindScore_r = 0;
  for (rt::Up f7(i, 1, uUtilExt::v.NumXScore); f7.go; f7.next()) {
    if (uUtilExt::v.XScore[i].id == aid) {
      UtilXFindScore_r = i;
      return UtilXFindScore_r;
    }
  }
  if (!create || uUtilExt::v.NumXScore >= uUtilExt::MaxXScore) {
    return UtilXFindScore_r;
  }
  ++uUtilExt::v.NumXScore;
  {
    auto& w3 = uUtilExt::v.XScore[uUtilExt::v.NumXScore];
    w3.id = aid;
    switch (aid) {
    case 2: {
      rt::sassign(w3.name, rt::lit("Build points (PAL)"));
      break;
    }
    case 3: {
      rt::sassign(w3.name, rt::lit("Minefields allowed"));
      break;
    }
    case 4: {
      rt::sassign(w3.name, rt::lit("Minefields laid"));
      break;
    }
    default: {
      rt::sassign(w3.name, rt::cat(rt::lit("Score "), rt::sv(uStrF::NStr0(aid))));
      break;
    }
    }
    w3.turnlimit = -1;
    w3.winlimit = -1;
    for (rt::Up f8(i, 1, 11); f8.go; f8.next()) {
      w3.val[i] = -1;
    }
  }
  UtilXFindScore_r = uUtilExt::v.NumXScore;
  return UtilXFindScore_r;
}

Bool UtilXHaveScores() {
  Bool UtilXHaveScores_r;
  UtilXHaveScores_r = uUtilExt::v.NumXScore > 0 || uUtilExt::v.PALTotal >= 0;
  return UtilXHaveScores_r;
}

// ---------------------------------------------------------------- config
void SetDefaults() {
  i16 i;
  for (rt::Up f9(i, 1, uUtilExt::MaxExpLevels); f9.go; f9.next()) {
    if (i <= 4) {
      uUtilExt::v.ExpLevelPts[i] = uUtilExt::pc.SetDefaults_DefLv[i];
    } else {
      uUtilExt::v.ExpLevelPts[i] = (i64)uUtilExt::v.ExpLevelPts[i - 1] * 2;
    }
  }
  uUtilExt::v.ExperienceLimit = 1000000;
  uUtilExt::v.EPPlanetAging = 25;
  uUtilExt::v.EPPlanetGovernment = 0;
  uUtilExt::v.EPShipIonStorm100MEV = 80;
  uUtilExt::v.EPCombatKillScaling = 800;
  uUtilExt::v.EPCombatDamageScaling = 200;
  for (rt::Up f10(i, 1, uUtilExt::MaxExpLevels); f10.go; f10.next()) {
    uUtilExt::v.EPCombatBoostRate[i] = 100;
    uUtilExt::v.EPCombatBoostLevel[i] = 0;
  }
  uUtilExt::v.EPRecrewScaling = 30;
  uUtilExt::v.ExactExperienceReports = uAuxF::No;
}

struct UtilXConfigLine_F {
  rt::PStr<255> s;
  Bool isPHost;
  rt::PStr<255> k;
  rt::PStr<255> v_;
  i16 i;
  i16 n;
  rt::Arr<i32,1,10> a;
  void GetList() {
    rt::PStr<255> t;
    i16 j;
    i16 c_;
    i32 l;
    n = 0;
    rt::sassign(t, rt::sv(v_));
    while (!rt::empty(t) && n < uUtilExt::MaxExpLevels) {
      j = rt::pos(rt::lit(","), rt::sv(t));
      if (j == 0) {
        j = t.len + 1;
      }
      rt::sassign(v_, rt::sv(rt::copy(rt::sv(t), 1, j - 1)));
      uStrF::Trim(v_);
      rt::del(t, 1, j);
      rt::val(rt::sv(v_), l, c_);
      if (c_ != 0) {
        break;
      }
      ++n;
      a[n] = l;
    }
    for (rt::Up f11(j, n + 1, uUtilExt::MaxExpLevels); f11.go; f11.next()) {
      if (n > 0) {
        a[j] = a[n];
      } else {
        a[j] = 0;
      }
    }
  }
  void run() {
    if (!isPHost) {
      return;
    }
    i = rt::pos(rt::lit("="), rt::sv(s));
    if (i == 0) {
      return;
    }
    rt::sassign(k, rt::sv(rt::copy(rt::sv(s), 1, i - 1)));
    uStrF::Trim(k);
    uStrF::Upper(k);
    rt::sassign(v_, rt::sv(rt::copy(rt::sv(s), i + 1, 255)));
    i = rt::pos(rt::lit("#"), rt::sv(v_));
    if (i != 0) {
      rt::sassign(v_, rt::sv(rt::copy(rt::sv(v_), 1, i - 1)));
    }
    uStrF::Trim(v_);
    if (rt::cmp(rt::sv(k), rt::lit("EXPERIENCELEVELS")) == 0) {
      GetList();
      if (n > 0) {
        for (rt::Up f12(i, 1, uUtilExt::MaxExpLevels); f12.go; f12.next()) {
          uUtilExt::v.ExpLevelPts[i] = a[i];
        }
      }
    } else if (rt::cmp(rt::sv(k), rt::lit("EXPERIENCELIMIT")) == 0) {
      GetList();
      if (n > 0) {
        uUtilExt::v.ExperienceLimit = a[1];
      }
    } else if (rt::cmp(rt::sv(k), rt::lit("EPPLANETAGING")) == 0) {
      GetList();
      if (n > 0) {
        uUtilExt::v.EPPlanetAging = a[1];
      }
    } else if (rt::cmp(rt::sv(k), rt::lit("EPPLANETGOVERNMENT")) == 0) {
      GetList();
      if (n > 0) {
        uUtilExt::v.EPPlanetGovernment = a[1];
      }
    } else if (rt::cmp(rt::sv(k), rt::lit("EPSHIPIONSTORM100MEV")) == 0) {
      GetList();
      if (n > 0) {
        uUtilExt::v.EPShipIonStorm100MEV = a[1];
      }
    } else if (rt::cmp(rt::sv(k), rt::lit("EPCOMBATKILLSCALING")) == 0) {
      GetList();
      if (n > 0) {
        uUtilExt::v.EPCombatKillScaling = a[1];
      }
    } else if (rt::cmp(rt::sv(k), rt::lit("EPCOMBATDAMAGESCALING")) == 0) {
      GetList();
      if (n > 0) {
        uUtilExt::v.EPCombatDamageScaling = a[1];
      }
    } else if (rt::cmp(rt::sv(k), rt::lit("EPCOMBATBOOSTRATE")) == 0) {
      GetList();
      if (n > 0) {
        for (rt::Up f13(i, 1, uUtilExt::MaxExpLevels); f13.go; f13.next()) {
          uUtilExt::v.EPCombatBoostRate[i] = a[i];
        }
      }
    } else if (rt::cmp(rt::sv(k), rt::lit("EPCOMBATBOOSTLEVEL")) == 0) {
      GetList();
      if (n > 0) {
        for (rt::Up f14(i, 1, uUtilExt::MaxExpLevels); f14.go; f14.next()) {
          uUtilExt::v.EPCombatBoostLevel[i] = a[i];
        }
      }
    } else if (rt::cmp(rt::sv(k), rt::lit("EPRECREWSCALING")) == 0) {
      GetList();
      if (n > 0) {
        uUtilExt::v.EPRecrewScaling = a[1];
      }
    } else if (rt::cmp(rt::sv(k), rt::lit("EXACTEXPERIENCEREPORTS")) == 0) {
      uStrF::Upper(v_);
      uUtilExt::v.ExactExperienceReports = ((rt::cmp(rt::sv(v_), rt::lit("YES")) == 0 || rt::cmp(rt::sv(v_), rt::lit("ON")) == 0) || rt::cmp(rt::sv(v_), rt::lit("TRUE")) == 0) || rt::cmp(rt::sv(v_), rt::lit("1")) == 0;
    }
  }
};
void UtilXConfigLine(rt::PStr<255> s, Bool isPHost) {
  UtilXConfigLine_F f_{s, isPHost};
  f_.run();
}

// ---------------------------------------------------------------- experience
i16 ExpLevelFromPoints(i32 pts) {
  i16 lv;
  i16 ExpLevelFromPoints_r;
  lv = 0;
  while (lv < uVPAData::c.NumExperienceLevels && lv < uUtilExt::MaxExpLevels && pts >= uUtilExt::v.ExpLevelPts[lv + 1]) {
    ++lv;
  }
  ExpLevelFromPoints_r = lv;
  return ExpLevelFromPoints_r;
}

rt::PStr<255> ExpLevelName(i16 lvl) {
  rt::PStr<255> s;
  rt::PStr<255> t;
  i16 i;
  i16 j;
  rt::PStr<255> ExpLevelName_r;
  rt::sassign(s, rt::sv(uVPAData::c.ExperienceLevelNames));
  t.len = 0;
  for (rt::Up f15(i, 0, lvl); f15.go; f15.next()) {
    j = rt::pos(rt::lit(","), rt::sv(s));
    if (j == 0) {
      rt::sassign(t, rt::sv(s));
      s.len = 0;
    } else {
      rt::sassign(t, rt::sv(rt::copy(rt::sv(s), 1, j - 1)));
      rt::del(s, 1, j);
    }
    if (rt::empty(t) && i == lvl) {
      break;
    }
  }
  uStrF::Trim(t);
  if (rt::empty(t)) {
    rt::sassign(t, rt::cat(rt::lit("Level "), rt::sv(uStrF::NStr0(lvl))));
  }
  rt::sassign(ExpLevelName_r, rt::sv(t));
  return ExpLevelName_r;
}

i16 ExpTurnsUntil(i32 target, i32 pts, i16 growth) {
  i16 ExpTurnsUntil_r;
  if ((pts < 0 || growth <= 0) || pts >= target) {
    ExpTurnsUntil_r = 0;
  } else {
    ExpTurnsUntil_r = rt::idiv((i64)target - pts + growth - 1, growth);
  }
  return ExpTurnsUntil_r;
}

i32 ShipExpPoints(i16 id) {
  i32 ShipExpPoints_r;
  ShipExpPoints_r = -1;
  if ((id < 1 || id > uVPAData::NUM_SHIPS) || uUtilExt::v.UtilXTurn != uVPAData::c.today) {
    return ShipExpPoints_r;
  }
  if (uVPAData::v.TTurn != nullptr && uVPAData::v.TTurn != uVPAData::c.TEnd) {
    return ShipExpPoints_r;
  }
  // only known for today
  ShipExpPoints_r = uUtilExt::v.ShipExpPts[id];
  return ShipExpPoints_r;
}

i32 PlanetExpPoints(i16 id) {
  i32 PlanetExpPoints_r;
  PlanetExpPoints_r = -1;
  if ((id < 1 || id > uVPAData::NUM_PLANETS) || uUtilExt::v.UtilXTurn != uVPAData::c.today) {
    return PlanetExpPoints_r;
  }
  if (uVPAData::v.TTurn != nullptr && uVPAData::v.TTurn != uVPAData::c.TEnd) {
    return PlanetExpPoints_r;
  }
  PlanetExpPoints_r = uUtilExt::v.PlanetExpPts[id];
  return PlanetExpPoints_r;
}

i16 ShipExpLevelX(i16 id) {
  i16 i;
  i32 p;
  i16 ShipExpLevelX_r;
  i = -1;
  if (id >= 1 && id <= uVPAData::NUM_SHIPS) {
    i = uVPAData::ShipExperience(id);
    if (i < 0) {
      p = uUtilExt::ShipExpPoints(id);
      if (p >= 0 && uVPAData::c.NumExperienceLevels > 0) {
        i = uUtilExt::ExpLevelFromPoints(p);
      }
    }
  }
  ShipExpLevelX_r = i;
  return ShipExpLevelX_r;
}

i16 PlanetExpLevelX(i16 id) {
  i16 i;
  i32 p;
  i16 PlanetExpLevelX_r;
  i = -1;
  if (id >= 1 && id <= uVPAData::NUM_PLANETS) {
    i = uVPAData::PlanetExperience(id);
    if (i < 0) {
      p = uUtilExt::PlanetExpPoints(id);
      if (p >= 0 && uVPAData::c.NumExperienceLevels > 0) {
        i = uUtilExt::ExpLevelFromPoints(p);
      }
    }
  }
  PlanetExpLevelX_r = i;
  return PlanetExpLevelX_r;
}

i16 GetShipExpLevel(i16 id) {
  i16 i;
  i16 GetShipExpLevel_r;
  i = uUtilExt::ShipExpLevelX(id);
  if (i < 0) {
    i = 0;
  }
  if (uVPAData::c.NumExperienceLevels > 0 && i > uVPAData::c.NumExperienceLevels) {
    i = uVPAData::c.NumExperienceLevels;
  }
  GetShipExpLevel_r = i;
  return GetShipExpLevel_r;
}

i16 GetPlanetExpLevel(i16 id) {
  i16 i;
  i16 GetPlanetExpLevel_r;
  i = uUtilExt::PlanetExpLevelX(id);
  if (i < 0) {
    i = 0;
  }
  if (uVPAData::c.NumExperienceLevels > 0 && i > uVPAData::c.NumExperienceLevels) {
    i = uVPAData::c.NumExperienceLevels;
  }
  GetPlanetExpLevel_r = i;
  return GetPlanetExpLevel_r;
}

i16 PlanetExpGrowth(uVPAData::PRec* p) {
  i16 h;
  i16 PlanetExpGrowth_r;
  h = -1;
  if (p != nullptr) {
    h = rt::nn(p)->Cstat;
    if (rt::nn(p)->natives > 0 && rt::nn(p)->Nrace > 0 && rt::nn(p)->Nstat >= 0 && rt::nn(p)->Nstat < h) {
      h = rt::nn(p)->Nstat;
    }
  }
  if (h > 0) {
    PlanetExpGrowth_r = uUtilExt::v.EPPlanetAging + (i32)uUtilExt::v.EPPlanetGovernment * h / 100;
  } else {
    PlanetExpGrowth_r = uUtilExt::v.EPPlanetAging;
  }
  return PlanetExpGrowth_r;
}

rt::PStr<255> ExpNextText(i16 lvl, i32 pts, i16 growth) {
  i16 n;
  rt::PStr<255> ExpNextText_r;
  ExpNextText_r.len = 0;
  if (((pts < 0 || lvl < 0) || lvl >= uVPAData::c.NumExperienceLevels) || lvl >= uUtilExt::MaxExpLevels) {
    return ExpNextText_r;
  }
  n = uUtilExt::ExpTurnsUntil(uUtilExt::v.ExpLevelPts[lvl + 1], pts, growth);
  if (n > 0) {
    rt::sassign(ExpNextText_r, rt::cat(rt::lit("L"), rt::sv(uStrF::NStr0(lvl + 1)), rt::lit(" ~"), rt::sv(uStrF::NStr0(n)), rt::lit("t")));
  }
  return ExpNextText_r;
}

rt::PStr<255> ExpInfoLine(i16 lvl, i32 pts, i16 growth) {
  rt::PStr<255> s;
  rt::PStr<255> t;
  rt::PStr<255> ExpInfoLine_r;
  s.len = 0;
  if (lvl >= 0) {
    rt::sassign(s, rt::sv(uUtilExt::ExpLevelName(lvl)));
  }
  if (pts >= 0) {
    rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" "), rt::sv(uStrF::NStr0(pts)), rt::lit(" EP")));
    rt::sassign(t, rt::sv(uUtilExt::ExpNextText(lvl, pts, growth)));
    if (!rt::empty(t)) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit(", "), rt::sv(t)));
    }
  }
  rt::sassign(ExpInfoLine_r, rt::sv(s));
  return ExpInfoLine_r;
}

// ---------------------------------------------------------------- wormholes
rt::PStr<255> WormStabilityName(i16 code) {
  rt::PStr<255> WormStabilityName_r;
  if (code >= 0 && code <= 5) {
    rt::sassign(WormStabilityName_r, rt::cat(rt::sv(uVPAData::c.Stability[code + 1]), rt::lit(" "), rt::sv(uVPAData::c.Stability2[code + 1])));
  } else {
    rt::sassign(WormStabilityName_r, rt::lit("Unknown stability"));
  }
  return WormStabilityName_r;
}

// ---------------------------------------------------------------- screens
rt::PStr<255> BangKindName(i16 k) {
  rt::PStr<255> BangKindName_r;
  switch (k) {
  case uUtilExt::bkExplosion: {
    rt::sassign(BangKindName_r, rt::lit("Ship explosion"));
    break;
  }
  case uUtilExt::bkMineHit: {
    rt::sassign(BangKindName_r, rt::lit("Mine hit"));
    break;
  }
  case uUtilExt::bkMineField: {
    rt::sassign(BangKindName_r, rt::lit("Minefield explosion"));
    break;
  }
  case uUtilExt::bkMineHitNew: {
    rt::sassign(BangKindName_r, rt::lit("Ship exploded in a minefield"));
    break;
  }
  default: {
    rt::sassign(BangKindName_r, rt::lit("Explosion"));
    break;
  }
  }
  return BangKindName_r;
}

rt::PStr<255> MineQuotaText(i16 owner) {
  i16 a;
  i16 l;
  rt::PStr<255> MineQuotaText_r;
  MineQuotaText_r.len = 0;
  if ((owner < 1 || owner > 11) || uUtilExt::v.UtilXTurn != uVPAData::c.today) {
    return MineQuotaText_r;
  }
  if (uVPAData::v.TTurn != nullptr && uVPAData::v.TTurn != uVPAData::c.TEnd) {
    return MineQuotaText_r;
  }
  a = uUtilExt::UtilXFindScore(3, uAuxF::No);
  l = uUtilExt::UtilXFindScore(4, uAuxF::No);
  if (a == 0 || uUtilExt::v.XScore[a].val[owner] < 0) {
    return MineQuotaText_r;
  }
  if (l != 0 && uUtilExt::v.XScore[l].val[owner] >= 0) {
    rt::sassign(MineQuotaText_r, rt::cat(rt::lit("Fields: "), rt::sv(uStrF::NStr0(uUtilExt::v.XScore[l].val[owner])), rt::lit("/"), rt::sv(uStrF::NStr0(uUtilExt::v.XScore[a].val[owner]))));
  } else {
    rt::sassign(MineQuotaText_r, rt::cat(rt::lit("Fields allowed: "), rt::sv(uStrF::NStr0(uUtilExt::v.XScore[a].val[owner]))));
  }
  return MineQuotaText_r;
}

void UtilXScorePage() {
  constexpr int CW = 72;
  constexpr int X0 = 104;
  i16 i;
  i16 j;
  i16 n;
  i16 y;
  rt::PStr<255> s;
  rt::PStr<12> rn;
  uptcgraph::ClearDevice();
  uptcgraph::SetColor(uptcgraph::White);
  uptcgraph::OutTextXY(368, 0, rt::PStr<255>(rt::lit("P H O S T   U T I L   S C O R E S")));
  uptcgraph::Line(368, 9, 639, 9);
  uptcgraph::SetColor(uptcgraph::LightGray);
  uptcgraph::OutTextXY(0, 0, rt::cat(rt::lit("Turn "), rt::sv(uStrF::NStr0(uVPAData::c.today))));
  n = uAuxF::Min(uUtilExt::v.NumXScore, 7);
  y = 32;
  uptcgraph::OutTextXY(0, y, rt::PStr<255>(rt::lit("Race")));
  for (rt::Up f16(j, 1, n); f16.go; f16.next()) {
    switch (uUtilExt::v.XScore[j].id) {
    case 2: {
      rt::sassign(s, rt::lit("PAL"));
      break;
    }
    case 3: {
      rt::sassign(s, rt::lit("MinesMax"));
      break;
    }
    case 4: {
      rt::sassign(s, rt::lit("MinesLaid"));
      break;
    }
    default: {
      rt::sassign(s, rt::sv(rt::copy(rt::sv(uUtilExt::v.XScore[j].name), 1, 8)));
      break;
    }
    }
    uptcgraph::OutTextXY(X0 + (j - 1) * CW, y, s);
  }
  uptcgraph::Line(0, y + 10, 639, y + 10);
  y = y + 16;
  for (rt::Up f17(i, 1, 11); f17.go; f17.next()) {
    s.len = 0;
    for (rt::Up f18(j, 1, n); f18.go; f18.next()) {
      if (uUtilExt::v.XScore[j].val[i] >= 0) {
        rt::sassign(s, rt::lit("*"));
      }
    }
    if (rt::empty(s)) {
      continue;
    }
    rn.len = 0;
    for (rt::Up f19(j, 1, 12); f19.go; f19.next()) {
      rt::sassign(rn, rt::cat(rt::sv(rn), rt::chs(uVPAData::v.RaceName[i][j])));
    }
    uStrF::Trim(rt::as<rt::PStr<255>>(rn));
    uptcgraph::SetColor(uAuxF::IIF(i == uVPAData::v.player, uptcgraph::White, uptcgraph::LightGray));
    uptcgraph::OutTextXY(0, y, rt::copy(rt::sv(rn), 1, 12));
    for (rt::Up f20(j, 1, n); f20.go; f20.next()) {
      if (uUtilExt::v.XScore[j].val[i] >= 0) {
        rt::sassign(s, rt::sv(uStrF::NStr0(uUtilExt::v.XScore[j].val[i])));
        uptcgraph::OutTextXY(X0 + (j - 1) * CW + CW - 8 - s.len * 8, y, s);
      }
    }
    if (i == uVPAData::v.player) {
      uptcgraph::Rectangle(0, y - 3, 639, y + 10);
    }
    y = y + 14;
  }
  uptcgraph::SetColor(uptcgraph::LightGray);
  uptcgraph::Line(0, y, 639, y);
  y = y + 8;
  for (rt::Up f21(j, 1, uUtilExt::v.NumXScore); f21.go; f21.next()) {
    {
      auto& w4 = uUtilExt::v.XScore[j];
      if (y > 440) {
        break;
      }
      rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(w4.id)), rt::lit(": "), rt::sv(w4.name)));
      if (w4.winlimit >= 0) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" - wins at "), rt::sv(uStrF::NStr0(w4.winlimit))));
        if (w4.turnlimit > 0) {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" for "), rt::sv(uStrF::NStr0(w4.turnlimit)), rt::sv(uStrF::Proper(w4.turnlimit, rt::PStr<20>(rt::lit(" turn"))))));
        }
      }
      if (j > n) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" (not in the table)")));
      }
      uptcgraph::OutTextXY(0, y, rt::copy(rt::sv(s), 1, 79));
      y = y + 10;
    }
  }
  if (uUtilExt::v.PALTotal >= 0) {
    y = y + 6;
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(0, y, rt::cat(rt::lit("Own PAL: "), rt::sv(uStrF::NStr0(uUtilExt::v.PALOld)), rt::lit(" -"), rt::sv(uStrF::NStr0(uUtilExt::v.PALDecay)), rt::lit(" decay +"), rt::sv(uStrF::NStr0(uUtilExt::v.PALGain)), rt::lit(" new = "), rt::sv(uStrF::NStr0(uUtilExt::v.PALTotal))));
  }
  if (uUtilExt::v.NumXScore == 0 && uUtilExt::v.PALTotal < 0) {
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(0, y, rt::PStr<255>(rt::lit("No score records (38/43/48/51) in UTIL.DAT this turn.")));
  }
  uptcgraph::SetColor(uptcgraph::DarkGray);
  uptcgraph::OutTextXY(0, 470, rt::PStr<255>(rt::lit("Any key - back")));
  uKeyboard::ReadKey();
}

void init_() {
  uUtilExt::v.UtilXTurn = 0;
  for (rt::Up f22(uUtilExt::pv.i, uUtilExt::XUfoFirst, uUtilExt::XUfoLast); f22.go; f22.next()) {
    uUtilExt::v.XUfo[uUtilExt::pv.i] = nullptr;
  }
  uUtilExt::ClearAll();
  uUtilExt::SetDefaults();
}

void fini_() {
}
void reset_() {
  rt::reinit(v);
  rt::reinit(pv);
  rt::reinit(pc);
}
}}
