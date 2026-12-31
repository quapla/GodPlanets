// Part of GodPlanets. First version translated from vpa64/src/vpa/vpa2.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// *******************************************************************
// * VPA 2 - Main Part Display
// *
// * $Id: vpa2.pas,v 1.100 2016/06/25 05:20:07 sfplanets Exp $
// *
// *
// *******************************************************************
#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <string>
#include "VPA2.h"
#include "NuRules.h"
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
#include "VPA.h"
#include "VPA3.h"
#include "VPA4.h"
#include "VPACC.h"
#include "VPAData.h"
#include "VPAExit.h"
#include "VPAInit.h"
namespace GodPlanet {
namespace uVPA2 {
V_ v;
C_ c;
struct TNameBox;
#pragma pack(push,1)
struct TNameBox {
  i16 x1, y1, x2, y2;
};
#pragma pack(pop)
static_assert(sizeof(TNameBox)==8);
void DrawDistLine();
void DrawDistLock();
void DrawCircle(i16 x, i16 y, i16 r);
Bool NuWebLevel(i16 webowner, i16 need);
Bool NuWebImmune(i16 webowner);
Bool NuSapphire(uVPAData::SRec* h);
Bool NuWebFree(uVPAData::SRec* h);
Bool NuDrainLevel(i16 webowner);
Bool NuNoDrain(uVPAData::SRec* h, i16 webowner);
Bool NuWebNoFC(i16 n);
Bool WebUsable(i16 i);
i16 WebTurns(uVPAData::SRec* h, i16 w, i16 dx, i16 dy);
i32 WebUnitsAfter(const uVPAData::MRec& m, i16 k);
Bool OnWebRing(i16 cx, i16 cy, i16 px, i16 py, i32 u);
i16 WebNear(uVPAData::SRec* h, i16 w, i16 tx, i16 ty, i16 rad);
Bool SweepSpot(i16 i, i16 px, i16 py, i16 k, double range);
Bool FieldFoe(i16 i);
Bool FieldIsWeb(i16 i);
double FieldRange(i16 i);
Bool FieldSpared(i16 i);
Bool FieldSafe(i16 i);
rt::PStr<255> FieldName(i16 i);
static void CalcOwnSweep(uVPAData::SRec* h);
double FieldRunR(i16 i, i16 j, Bool sweep);
i16 CourseFieldX(uVPAData::SRec* h, i16 w, i16 px, i16 py, i16 skip, Bool sweep);
i16 CourseField(uVPAData::SRec* h, i16 w, i16 px, i16 py);
Bool ShortInside(uVPAData::SRec* h, i16 w, i16 px, i16 py, i16 i);
i16 StartField(uVPAData::SRec* h);
i16 AlsoSwept(i16 i, i16 px, i16 py, i16 k);
void FieldPoints(uVPAData::SRec* h, i16 w, i16 i);
void PanClear();
void PanLine(u8 c_, const rt::PStr<255>& s);
void PanCoord(i16 x, i16 y);
i32 SweepUnits(uVPAData::SRec* h, i16 i);
Bool WebChoose(uVPAData::SRec* h, i16 w, i16& tx, i16& ty, i16 i);
i16 FieldAt(i16 px, i16 py, Bool webs);
void InterdictTable(i16 n);
static Bool HypNote(i16 n, std::string& txt, i16& col);
void DrawWebSweetSpots(i16 x, i16 y, i32 units, u8 color);
void DashDotCircle(i16 x, i16 y, i16 r);
void DashDotWCircle(i16 x, i16 y, i16 r);
void DrawXCircle(i16 x, i16 y, i16 r);
void HatchCircle(i16 x, i16 y, i16 radius, i16 nul);
void HatchWCircle(i16 x, i16 y, i16 r, i16 lineSpacing);
void DrawFlyPath(uVPAData::SRec* h, i16 sx1, i16 sy1, i16 heading, i16 warp, i16 wx, i16 wy, u8 c_, Bool& DrawChunnel);
void DrawShipRange();
i16 MarkOffsetX(uVPAData::MarkType t);
i16 MarkOffsetY(uVPAData::MarkType t);
void NuAddDebris();
void SecLabLoad();
void SecLabSave();
double SecAT2(double y, double x);
double MaxR(double a, double b);
rt::PStr<255> SecRaceText(rt::PStr<255> s);
i16 SecRaceId(rt::PStr<255> s);
void SecCompute();
void SecOwners(rt::Open<i16> who);
rt::PStr<255> SecMarkRace(i16 k);
rt::PStr<255> HullShort(i16 h);
void SecEvidence();
Bool SecEvText(i16 k, rt::PStr<255>& rn);
void DrawSectors(Bool erase);
i16 SecAtPoint(i16 ax, i16 ay);
i16 SecAtLabel();
rt::PStr<255> SecName(i16 k);
void SecPanel(i16 k);
void SecHover();
i16 SecAsyncKey(i32 vk);
Bool SecCtrlJ();
Bool SecCtrlH();
i16 SecUnderPtr(Bool angle);
void SecCentre(i16 k, double& cx, double& cy);
void SecDrawCircle(i16 k);
Bool SecEditRad(i16 k);
void SecCircle();
void SecChooseHW();
void SecLabel();
void DrawStellar(Bool erase);
rt::PStr<255> StellarWarning0(uVPAData::SRec* sh, Bool& fatal);
void NuAddWorms();
void DrawMap0(Bool clr);
void NamesStart(Bool nat);
void NamePut(i16 id, i16 xx, i16 yy, const rt::PStr<255>& nm);
void SimHint();
void SetScreenPos(u8 n);
i16 GoToMinesXY(uVPAData::MRec*& m, i16 x, i16 y, i16 k);
i16 GoToIonXY(uVPAData::IRec*& ii, i16 x, i16 y, i16 k);
i16 GoToWormXY(uVPAData::WRec*& w, i16 x, i16 y, i16 k);
i16 GoToUfoXY(uVPAData::URec*& u, i16 x, i16 y, i16 k);
i16 GoToMarkXY(uVPAData::MapMark& a, i16 x, i16 y, i16 k);
void HullTypes();
void SmallLine(i16 y, rt::PStr<255> s);
void SayMission(uVPAData::SRec* h, i16 number);
void WebSweepLine(u16 number, i16 y0);
void IonInfo();
void NuWormInfo(i16 number, uVPAData::WRec* w);
void WormInfo();
void StellarInfo();
void UFOInfo();
void MarkInfo();
void ObjInfo(i16 k);
void MouseLtPress();
void MouseRtPress();
void SetMark();
void ClearMark();
void AssignMarkText();
void MarkAlignment();
void SetMarkRadius();
void NextPoint();
void AlignWayPoint();
void SetWayPoint();
void ChangeMineBeams();
void ChangeSweepBeams();
void ChangeAmmoBeams(i16 diff);
void DisplayShipFunctions(uVPAData::SRec* s);
#pragma pack(push,1)
struct PV {
  rt::Arr<i16,1,12000> WebPX;
  rt::Arr<i16,1,12000> WebPY;
  rt::Arr<float,1,12000> WebPA;
  i16 WebPN;
  Bool WebChoosing;
  i16 CourseRun;
  i16 WebPBlocked;
  rt::Arr<i16,1,12000> WebPO;
  rt::Arr<Bool,1,12000> WebPI;
  rt::Arr<i16,1,12000> WebPC;
  rt::Arr<i16,1,12000> WebPR;
  rt::Arr<Bool,1,12000> WebPS;
  rt::Arr<i16,1,12000> WebPF;
  Bool FPAppend;
  i16 PanY;
  i16 FldN;
  rt::Arr<i16,1,16> Fld;
  Bool SecDone;
  Bool SecOK;
  i16 SecN;
  double SecCX;
  double SecCY;
  double SecR0;
  double SecA0;
  double SecRMax;
  rt::Arr<i16,0,30> SecHW;
  rt::PStr<60> SecWhy;
  rt::Arr<rt::PStr<20>,0,30> SecLab;
  rt::Arr<i16,0,30> SecSet;
  rt::Arr<i16,0,30> SecRad;
  i16 SecPanK;
  Bool SecEvOK;
  Bool SecNoAuto;
  rt::Arr<rt::Arr<double,1,11>,0,30> SecEv;
  rt::Arr<rt::Arr<i16,1,11>,0,30> SecEvT;
  rt::Arr<rt::Arr<i16,1,11>,0,30> SecEvH;
  rt::Arr<i16,0,30> SecBest;
  rt::Arr<Bool,1,11> SecTaken;
  rt::Arr<i16,0,30> SecLX;
  rt::Arr<i16,0,30> SecLY;
  rt::Arr<i16,0,30> SecLW;
  i16 NameN;
  rt::Arr<uVPA2::TNameBox,1,2047> NameB;
  i16 NamePN;
  rt::Arr<i16,1,2047> NamePX;
  rt::Arr<i16,1,2047> NamePY;
  rt::Arr<i16,1,2047> NamePI;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  i16 NuNebOn = 0;
  Bool StNoMines = uAuxF::No;
  i16 ScrollStep = 20;
  i32 LastScrollMs = 0;
  i32 scrDt = 0;
  uVPAData::MarkType mtype0 = uVPAData::mrkFlag;
  u8 mcolor0 = uptcgraph::LightRed;
  rt::Arr<rt::PStr<6>,1,15> SecRaceText_K = {{rt::PStr<6>(rt::lit("fed")), rt::PStr<6>(rt::lit("liz")), rt::PStr<6>(rt::lit("bird")), rt::PStr<6>(rt::lit("fury")), rt::PStr<6>(rt::lit("fasc")), 
        rt::PStr<6>(rt::lit("priv")), rt::PStr<6>(rt::lit("cyb")), rt::PStr<6>(rt::lit("borg")), rt::PStr<6>(rt::lit("crys")), rt::PStr<6>(rt::lit("emp")), 
        rt::PStr<6>(rt::lit("rob")), rt::PStr<6>(rt::lit("reb")), rt::PStr<6>(rt::lit("col")), rt::PStr<6>(rt::lit("horw")), rt::PStr<6>(rt::lit("klin"))}};
  rt::Arr<rt::PStr<10>,1,15> SecRaceText_N = {{rt::PStr<10>(rt::lit("Feds")), rt::PStr<10>(rt::lit("Lizards")), rt::PStr<10>(rt::lit("Bird Men")), rt::PStr<10>(rt::lit("Fury")), 
        rt::PStr<10>(rt::lit("Fury")), rt::PStr<10>(rt::lit("Privateers")), rt::PStr<10>(rt::lit("Cyborg")), rt::PStr<10>(rt::lit("Cyborg")), 
        rt::PStr<10>(rt::lit("Crystals")), rt::PStr<10>(rt::lit("Empire")), rt::PStr<10>(rt::lit("Robots")), rt::PStr<10>(rt::lit("Rebels")), 
        rt::PStr<10>(rt::lit("Colonies")), rt::PStr<10>(rt::lit("Horwasp")), rt::PStr<10>(rt::lit("Fury"))}};
  rt::Arr<rt::PStr<6>,1,15> SecRaceId_K = {{rt::PStr<6>(rt::lit("fed")), rt::PStr<6>(rt::lit("liz")), rt::PStr<6>(rt::lit("bird")), rt::PStr<6>(rt::lit("fury")), rt::PStr<6>(rt::lit("fasc")), 
        rt::PStr<6>(rt::lit("priv")), rt::PStr<6>(rt::lit("cyb")), rt::PStr<6>(rt::lit("borg")), rt::PStr<6>(rt::lit("crys")), rt::PStr<6>(rt::lit("emp")), 
        rt::PStr<6>(rt::lit("rob")), rt::PStr<6>(rt::lit("reb")), rt::PStr<6>(rt::lit("col")), rt::PStr<6>(rt::lit("horw")), rt::PStr<6>(rt::lit("klin"))}};
  rt::Arr<i16,1,15> SecRaceId_R = {{1, 2, 3, 4, 4, 5, 6, 6, 7, 8, 9, 10, 11, 0, 4}};
  rt::Arr<i16,1,29> StellarRadiation_Shielded = {{6, 33, 34, 35, 36, 37, 38, 39, 40, 41, 68, 93, 1068, 1093, 1033, 1006, 2006, 3033, 2033, 1041, 1039, 107, 120, 1034, 1038, 2038, 1058, 2048, 2034}};
  rt::Arr<i16,1,29> StellarWarning0_Shielded = {{6, 33, 34, 35, 36, 37, 38, 39, 40, 41, 68, 93, 1068, 1093, 1033, 1006, 2006, 3033, 2033, 1041, 1039, 107, 120, 1034, 1038, 2038, 1058, 2048, 2034}};
};
#pragma pack(pop)
static PC pc;

// moved Var-defs VPADATA.PAS
// var     mt0,mt1         : longint;
// MineN,IonN,WormN,UfoN,MarkN   : int;
// BL0             : int;
// bOver           : boolean;
// AllH,eAllH,hOver: boolean;
// ScanH           : int;
// lsxy            : array [1..2,1..2] of int;
// dlship          : SRec;
// {       dlf0            : long;
// dlw,dlc         : byte;}
// dlf             : long;
// dlt             : int;
// dlc             : byte;
// mEv0            : word;
// const   iBeam : int = 10;
// var     DScolorR: byte;
// DScolorO: byte;
// DScolorT: byte;
// DSwm    : byte;
// const   DSdrawn : boolean = No;
// SRdrawn : boolean = No;
// forceDL : boolean = No;
// var     SRradius: word;
// const
// ShipSortTablePtr      : ^ShipSortArray = nil;
// var
// ShipSortTableIndex    : word;
// ShipSortTableLock     : boolean;
// moved to PADATA.PAS
void DrawDistLine() {
  uptcgraph::ViewPortType vp;
  i16 p0;
  uScreen::MouseOff();
  uptcgraph::GetViewSettings(vp);
  uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
  uptcgraph::SetLineStyle(uptcgraph::DashedLn, 0, uptcgraph::NormWidth);
  uptcgraph::SetColor(uScreen::c.cmDist);
  p0 = uptcgraph::GetPixel(uVPAData::v.lsxy[1][1], uVPAData::v.lsxy[1][2]);
  uptcgraph::SetWriteMode(uptcgraph::XORPut);
  uptcgraph::Line(uVPAData::v.lsxy[1][1], uVPAData::v.lsxy[1][2], uVPAData::v.lsxy[2][1], uVPAData::v.lsxy[2][2]);
  uptcgraph::SetWriteMode(uptcgraph::NormalPut);
  uptcgraph::PutPixel(uVPAData::v.lsxy[1][1], uVPAData::v.lsxy[1][2], p0);
  uptcgraph::SetViewPort(vp.x1, vp.y1, vp.x2, vp.y2, vp.Clip);
  uScreen::MouseOn();
  uVPA2::c.dline = !uVPA2::c.dline;
}

void DrawDistLock() {
  i16 xx;
  i16 yy;
  if (uVPAData::c.distlock < 0) {
    return;
  }
  uScreen::MouseOff();
  uScreen::Abs2Scr(uVPA2::v.dlx, uVPA2::v.dly, xx, yy);
  if (xx < 476) {
    uptcgraph::PutImage(xx - 4, yy - 4, (void*)uScreen::v.BrownC, uptcgraph::XORPut);
  }
  uScreen::MouseOn();
}

struct DrawWLine_F {
  i16 x1;
  i16 y1;
  i16 x2;
  i16 y2;
  Bool FindMin;
  void DrawLine(i16 x1, i16 y1, i16 x2, i16 y2) {
    u8 p1;
    u8 p2;
    Bool outta;
    outta = uAuxF::No;
    // PORT: the clipping test here was computed but never used
    // if outta then Exit;
    p1 = uptcgraph::GetPixel(x1, y1);
    p2 = uptcgraph::GetPixel(x2, y2);
    uptcgraph::Line(x1, y1, x2, y2);
    uptcgraph::PutPixel(x1, y1, p1);
    uptcgraph::PutPixel(x2, y2, p2);
  }
  void run() {
    if (uScreen::c.MapWrap && FindMin) {
      if ((i32)rt::abs64(x2 - x1) > uScreen::c.MapSSize / 2) {
        x2 -= uScreen::c.MapSSize * uAuxF::Sign(x2 - x1);
      }
      if ((i32)rt::abs64(y2 - y1) > uScreen::c.MapSSize / 2) {
        y2 -= uScreen::c.MapSSize * uAuxF::Sign(y2 - y1);
      }
    }
    DrawLine(x1, y1, x2, y2);
    if (uScreen::c.MapWrap) {
      if (x1 < 0 || x2 < 0) {
        DrawLine(x1 + uScreen::c.MapSSize, y1, x2 + uScreen::c.MapSSize, y2);
      } else if (x1 > uScreen::SMX || x2 > uScreen::SMX) {
        DrawLine(x1 - uScreen::c.MapSSize, y1, x2 - uScreen::c.MapSSize, y2);
      }
      if (y1 < 0 || y2 < 0) {
        DrawLine(x1, y1 + uScreen::c.MapSSize, x2, y2 + uScreen::c.MapSSize);
      } else if (y1 > 479 || y2 > 479) {
        DrawLine(x1, y1 - uScreen::c.MapSSize, x2, y2 - uScreen::c.MapSSize);
      }
      if ((y1 < 0 || y2 < 0) && (x1 < 0 || x2 < 0)) {
        DrawLine(x1 + uScreen::c.MapSSize, y1 + uScreen::c.MapSSize, x2 + uScreen::c.MapSSize, y2 + uScreen::c.MapSSize);
      }
      if ((y1 > 479 || y2 > 479) && (x1 > uScreen::SMX || x2 > uScreen::c.MapSSize)) {
        DrawLine(x1 - uScreen::c.MapSSize, y1 - uScreen::c.MapSSize, x2 - uScreen::c.MapSSize, y2 - uScreen::c.MapSSize);
      }
      if ((y1 < 0 || y2 < 0) && (x1 > uScreen::SMX || x2 > uScreen::SMX)) {
        DrawLine(x1 - uScreen::c.MapSSize, y1 + uScreen::c.MapSSize, x2 - uScreen::c.MapSSize, y2 + uScreen::c.MapSSize);
      }
      if ((y1 > 479 || y2 > 479) && (x1 < 0 || x2 < 0)) {
        DrawLine(x1 + uScreen::c.MapSSize, y1 - uScreen::c.MapSSize, x2 + uScreen::c.MapSSize, y2 - uScreen::c.MapSSize);
      }
    }
  }
};
void DrawWLine(i16 x1, i16 y1, i16 x2, i16 y2, Bool FindMin) {
  DrawWLine_F f_{x1, y1, x2, y2, FindMin};
  f_.run();
}

void DrawCircle(i16 x, i16 y, i16 r) {
  i16 x1;
  i16 y1;
  if (((x < -r || x > uScreen::SMX + r) || y < -r) || y > 479 + r) {
    return;
  }
  // completely outside
  x1 = x - uAuxF::IIF(x < uScreen::SCX, uScreen::SMX, 0);
  y1 = y - uAuxF::IIF(y < 240, 479, 0);
  if ((i32)r * r > (i64)((i32)x1 * x1) + (i32)y1 * y1) {
    return;
  }
  // completely inside
  uptcgraph::Circle(x, y, r);
}

void DrawWCircle(i16 x, i16 y, i16 r) {
  Bool xw;
  Bool yw;
  uVPA2::DrawCircle(x, y, r);
  if (uScreen::c.MapWrap && uScreen::c.ratioN == 1) {
    xw = x - r < -uScreen::c.x0 || x + r > uScreen::c.MapSSize - uScreen::c.x0;
    yw = y - r < -uScreen::c.y0 || y + r > uScreen::c.MapSSize - uScreen::c.y0;
    if (xw) {
      uVPA2::DrawCircle(x - uAuxF::Sign(x - r + uScreen::c.x0) * uScreen::c.MapSSize, y, r);
    }
    if (yw) {
      uVPA2::DrawCircle(x, y - uAuxF::Sign(y - r + uScreen::c.y0) * uScreen::c.MapSSize, r);
    }
    if (xw && yw) {
      uVPA2::DrawCircle(x - uAuxF::Sign(x - r + uScreen::c.x0) * uScreen::c.MapSSize, y - uAuxF::Sign(y - r + uScreen::c.y0) * uScreen::c.MapSSize, r);
    }
  }
}

// 4.0.29: planets.nu, crystalwebimmunity = 0 (classic rule): a Crystal player
// is immune to all web mines; 2 (standard since 2021): only to his own
// 4.1.3, after the planets.nu client: 0 immune to all webs, 1 immune to the
// webs of non-Crystal players, 2 immune only to the own webs
// 4.1.78: the web owner's level towards us, from the setting webdiplomacylevel on
// (0 = Safe Passage, 100 = never), protects every race (client MoveShip)
Bool NuWebLevel(i16 webowner, i16 need) {
  Bool NuWebLevel_r;
  if (need <= 0) {
    need = 2;
  }
  NuWebLevel_r = uVPAData::v.Addon.NU && webowner >= 1 && webowner <= 12 && uNuGame::v.NuRel[webowner].known && uNuGame::v.NuRel[webowner].lfrom >= need;
  return NuWebLevel_r;
}

Bool NuWebImmune(i16 webowner) {
  i16 lv;
  Bool NuWebImmune_r;
  NuWebImmune_r = uVPA2::NuWebLevel(webowner, uNuGame::NuSetInt(rt::AStr(rt::lit("webdiplomacylevel"))));
  // 4.1.78: was No
  if (!uVPAData::v.Addon.NU || uVPAData::c.Race[uVPAData::v.player] != 7) {
    return NuWebImmune_r;
  }
  lv = uNuGame::NuSetInt(rt::AStr(rt::lit("crystalwebimmunity")));
  if (lv == 0) {
    NuWebImmune_r = uAuxF::Yes;
  } else if (lv == 1 && webowner >= 1 && webowner <= uVPAData::NUM_RACES) {
    NuWebImmune_r = uVPAData::c.Race[webowner] != 7;
  }
  return NuWebImmune_r;
}

// 4.1.78: hull 110 (Sapphire) is free of webs unless the setting sapphirenowebimmunity is on
Bool NuSapphire(uVPAData::SRec* h) {
  Bool NuSapphire_r;
  NuSapphire_r = uVPAData::v.Addon.NU && h != nullptr && uNuGame::NuHullOf(rt::nn(h)->hull) == 110 && !uNuGame::NuSetOn(rt::AStr(rt::lit("sapphirenowebimmunity")));
  return NuSapphire_r;
}

// 4.1.78: ship h cannot hit a web: a Sapphire or the ship that tows one
Bool NuWebFree(uVPAData::SRec* h) {
  i16 m;
  Bool NuWebFree_r;
  NuWebFree_r = uVPA2::NuSapphire(h);
  if (!uVPAData::v.Addon.NU || h == nullptr) {
    return NuWebFree_r;
  }
  m = rt::nn(h)->mission;
  if (m >= 900) {
    m -= 900;
  }
  if (m == 7 && rt::nn(h)->tow_ship >= 1 && rt::nn(h)->tow_ship <= uVPACC::NUM_SHIPS) {
    if (uVPA2::NuSapphire(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[rt::nn(h)->tow_ship])) {
      NuWebFree_r = uAuxF::Yes;
    }
  }
  return NuWebFree_r;
}

// 4.1.80: the web owner's level towards us is enough for no drain (was in NuNoDrain)
Bool NuDrainLevel(i16 webowner) {
  i16 lv;
  Bool NuDrainLevel_r;
  lv = uNuGame::NuSetInt(rt::AStr(rt::lit("webdraindiplomacylevel")));
  NuDrainLevel_r = uVPA2::NuWebImmune(webowner) || (lv > 0 && uVPA2::NuWebLevel(webowner, lv));
  return NuDrainLevel_r;
}

// 4.1.80: the webs of player r for us: green = no hit and no drain, yellow = hits but no
// drain, red = hits and drain, white = relation or settings not known
u8 NuWebColor(i16 r) {
  u8 NuWebColor_r;
  NuWebColor_r = uptcgraph::White;
  if ((!(uVPAData::v.Addon.NU && uNuGame::v.NuInfo) || r < 1) || r > 12) {
    return NuWebColor_r;
  }
  if (!uNuGame::v.NuRel[r].known || rt::cmp(rt::sv(uNuGame::NuSet(rt::AStr(rt::lit("webdiplomacylevel")))), rt::lit("")) == 0) {
    return NuWebColor_r;
  }
  if (uVPAData::c.Race[uVPAData::v.player] == 7 && rt::cmp(rt::sv(uNuGame::NuSet(rt::AStr(rt::lit("crystalwebimmunity")))), rt::lit("")) == 0) {
    return NuWebColor_r;
  }
  if (uVPA2::NuWebImmune(r)) {
    NuWebColor_r = uptcgraph::LightGreen;
  } else if (rt::cmp(rt::sv(uNuGame::NuSet(rt::AStr(rt::lit("webdraindiplomacylevel")))), rt::lit("")) == 0) {
    return NuWebColor_r;
  } else if (uVPA2::NuDrainLevel(r)) {
    NuWebColor_r = uptcgraph::Yellow;
  } else {
    NuWebColor_r = uptcgraph::LightRed;
  }
  return NuWebColor_r;
}

// 4.1.78: no web drain for ship h: immune to the web, the level of the setting
// webdraindiplomacylevel (0 = as the web immunity), or a Sapphire at its place
Bool NuNoDrain(uVPAData::SRec* h, i16 webowner) {
  i16 i;
  uVPAData::SRec* o;
  Bool NuNoDrain_r;
  NuNoDrain_r = uAuxF::Yes;
  if (uVPA2::NuDrainLevel(webowner)) {
    return NuNoDrain_r;
  }
  // 4.1.80: own function
  for (rt::Up f1(i, 1, uVPACC::NUM_SHIPS); f1.go; f1.next()) {
    o = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
    if (uVPA2::NuSapphire(o)) {
      if (rt::nn(o)->when == uVPAData::v.turn && rt::nn(o)->x == rt::nn(h)->x && rt::nn(o)->y == rt::nn(h)->y) {
        return NuNoDrain_r;
      }
    }
  }
  NuNoDrain_r = uAuxF::No;
  return NuNoDrain_r;
}

// 4.1.78: mine field n is a web without a friendly code (setting nowebfriendlycodes)
Bool NuWebNoFC(i16 n) {
  Bool NuWebNoFC_r;
  NuWebNoFC_r = uVPAData::v.Addon.NU && (rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[n])->web & 1) == 1 && uNuGame::NuSetOn(rt::AStr(rt::lit("nowebfriendlycodes")));
  return NuWebNoFC_r;
}

// 4.1.57: the chooser runs - DrawMap leaves out the green points
Bool WebUsable(i16 i) {
  Bool WebUsable_r;
  WebUsable_r = uAuxF::No;
  if (i < 1 || i > uVPAData::NUM_MINES) {
    return WebUsable_r;
  }
  {
    auto& w1 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    if (w1.mines[i] != nullptr) {
      WebUsable_r = (rt::nn(w1.mines[i])->web & 1) == 1 && rt::nn(w1.mines[i])->when == uVPAData::v.turn && rt::nn(w1.mines[i])->owner != uVPAData::v.player && rt::nn(w1.mines[i])->units > 0 && !uVPA2::NuWebImmune(rt::nn(w1.mines[i])->owner);
    }
  }
  return WebUsable_r;
}

static Bool SweepGrav(uVPAData::SRec* h) {
  return uVPAData::v.Addon.NU ? uNuGame::NuHullGravitonic(rt::nn(h)->hull) : uVPAData::IsShipFunc(*h, uVPAData::hfGravitonic);
}

// host runs until a ship at warp w covers dx,dy (at least 1)
i16 WebTurns(uVPAData::SRec* h, i16 w, i16 dx, i16 dy) {
  i32 tr;
  double d;
  i32 k;
  i16 WebTurns_r;
  if (w < 1 || w > 9) {
    w = 9;
  }
  tr = (i32)w * w;
  if (SweepGrav(h)) {
    tr = 2 * (i64)tr;
  }
  d = (double)rt::sqrt_(1.0f * (float)dx * (float)dx + 1.0f * (float)dy * (float)dy);
  k = rt::trunc_(rt::fdiv(d + (double)tr - 0.001, (double)tr));
  if (k < 1) {
    k = 1;
  }
  if (k > 60) {
    k = 60;
  }
  WebTurns_r = k;
  return WebTurns_r;
}

i32 WebUnitsAfter(const uVPAData::MRec& m, i16 k) {
  i32 u = m.units;
  i32 WebUnitsAfter_r;
  while (k > 0 && u > 0) {
    u = uExtFeat::DecayMineUnits(u, uAuxF::Yes, m.x, m.y);
    --k;
  }
  WebUnitsAfter_r = u;
  return WebUnitsAfter_r;
}

Bool OnWebRing(i16 cx, i16 cy, i16 px, i16 py, i32 u) {
  i32 d2;
  i32 r1;
  Bool OnWebRing_r;
  OnWebRing_r = uAuxF::No;
  if (u <= 0) {
    return OnWebRing_r;
  }
  d2 = (i64)(i32)(px - cx) * (px - cx) + (i64)(i32)(py - cy) * (py - cy);
  r1 = rt::trunc_(rt::sqrt_((double)u)) + 1;
  OnWebRing_r = d2 > u && d2 < (i64)r1 * r1;
  return OnWebRing_r;
}

// the web whose ring (of the arrival turn) passes nearest to tx,ty, at most
// rad ly from it; 0 = none
i16 WebNear(uVPAData::SRec* h, i16 w, i16 tx, i16 ty, i16 rad) {
  i16 i;
  i16 k;
  i16 best;
  double d;
  double bd;
  double ra;
  i32 u;
  i16 WebNear_r;
  WebNear_r = 0;
  if (!uVPAData::v.Addon.NU) {
    return WebNear_r;
  }
  bd = 1000000000.0;
  best = 0;
  for (rt::Up f2(i, 1, uVPAData::NUM_MINES); f2.go; f2.next()) {
    if (uVPA2::WebUsable(i)) {
      {
        auto& w2 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[i]));
        k = uVPA2::WebTurns(h, w, tx - rt::nn(h)->x, ty - rt::nn(h)->y);
        u = uVPA2::WebUnitsAfter(w2, k);
        if (u <= 0) {
          continue;
        }
        ra = (double)(rt::sqrt_(1.0f * (float)u) + 0.5f);
        d = rt::fabs_((double)rt::sqrt_(1.0f * rt::fsqr(1.0f * (float)tx - (float)w2.x) + rt::fsqr(1.0f * (float)ty - (float)w2.y)) - ra);
        if (d <= (double)rad && d < bd) {
          bd = d;
          best = i;
        }
      }
    }
  }
  WebNear_r = best;
  return WebNear_r;
}

// 4.1.58: point px,py where a ship arriving in host run k sweeps the field
// (units u0 now, centre cx,cy) without a hit: outside the circle of run k
// (pre-decay = units after k-1 decays), less than range ly outside the
// circle of run k+1 (units after k decays)

// (1.0.23: with the own sweeping until then)

// 4.1.58: a foreign mine field seen this turn (a web only where the race is
// caught in webs)
Bool FieldFoe(i16 i) {
  Bool FieldFoe_r;
  FieldFoe_r = uAuxF::No;
  if (i < 1 || i > uVPAData::NUM_MINES) {
    return FieldFoe_r;
  }
  {
    auto& w3 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    if (w3.mines[i] != nullptr) {
      {
        auto& w4 = (*rt::nn(w3.mines[i]));
        if (w4.when == uVPAData::v.turn && w4.owner != uVPAData::v.player && w4.units > 0) {
          if ((w4.web & 1) == 1) {
            FieldFoe_r = !uVPA2::NuWebImmune(w4.owner);
          } else {
            FieldFoe_r = uAuxF::Yes;
          }
        }
      }
    }
  }
  return FieldFoe_r;
}

Bool FieldIsWeb(i16 i) {
  Bool FieldIsWeb_r;
  FieldIsWeb_r = (rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[i])->web & 1) == 1;
  return FieldIsWeb_r;
}

// the distance outside the field from which it is swept: web 1 ly (the
// square of the ship touches the circle), mines the sweep range
double FieldRange(i16 i) {
  double FieldRange_r;
  if (uVPA2::FieldIsWeb(i)) {
    // THost, PHost: 0 = the ship has to be inside
    FieldRange_r = uVPAData::v.Addon.NU ? 1.0 : (double)uVPAData::PlCfg(uVPAData::c.pWebSweepRange, uVPAData::c.WebSweepRange, uVPAData::v.player);
  } else {
    FieldRange_r = (double)uVPAData::PlCfg(uVPAData::c.pSweepRange, uVPAData::c.SweepRange, uVPAData::v.player) + (uVPAData::v.Addon.NU ? 1.0 : 0.0);      // 1.0.35
  }
  return FieldRange_r;
}

// 4.1.81: planets.nu client SweepMines: nobody sweeps the mines or webs of a player to whom
// he gives Safe Passage or more himself
Bool FieldSpared(i16 i) {
  i16 o;
  Bool FieldSpared_r;
  o = rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[i])->owner;
  if (!uVPAData::v.Addon.NU) {                             // 1.0.23: THost, PHost
    return uVPAData::IsAllied(2, o, uVPAData::v.player);
  }
  FieldSpared_r = uVPAData::v.Addon.NU && o >= 1 && o <= 12 && uNuGame::v.NuRel[o].known && uNuGame::v.NuRel[o].lto >= 2;
  return FieldSpared_r;
}

// 4.1.79: planets.nu client MoveShip/SafePassage: normal mines of a player whose level towards
// us is Safe Passage or higher do not hit us.  Only for the course; FieldFoe (sweeping) is as before
Bool FieldSafe(i16 i) {
  Bool FieldSafe_r;
  FieldSafe_r = uVPAData::v.Addon.NU && !uVPA2::FieldIsWeb(i) && uVPA2::NuWebLevel(rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[i])->owner, 2);
  return FieldSafe_r;
}

rt::PStr<255> FieldName(i16 i) {
  rt::PStr<255> FieldName_r;
  if (uVPA2::FieldIsWeb(i)) {
    rt::sassign(FieldName_r, rt::cat(rt::lit("W"), rt::sv(uStrF::NStr0(i))));
  } else {
    rt::sassign(FieldName_r, rt::cat(rt::lit("M"), rt::sv(uStrF::NStr0(i))));
  }
  return FieldName_r;
}

// host run in which CourseFieldX met the field
// 1.0.23: the foreign fields over the next host runs, with the sweeping of the own ships.
// planets.nu and THost: sweep, decay; PHost: decay, sweep. The ships move after that.
// sweepU[j] = units when the sweeping of run j begins, moveU[j] = units the ships meet in run j (planets.nu and
// THost before the decay, to be on the safe side). The sweepers go by their number and the field shrinks after
// each of them. In run 1 all own sweepers count, later only those that stay (not the ship that is sent away).
constexpr int SwRuns = 61;
struct SwField {
  Bool known = false;
  Bool storm = false;
  i32 sweepU[SwRuns + 2] = {}, moveU[SwRuns + 2] = {};
  std::vector<i16> by;               // the ships that sweep it in this turn
};
static std::vector<SwField> SwF;

static Bool SweepOrder(const uVPAData::SRec* s) {
  const i16 m = s->mission >= 900 ? s->mission - 900 : s->mission;
  return m == 2 || (!uVPAData::v.Addon.NU && m == uVPAData::c.ExtMissionsStartAt + 3);
}

// what ship s takes away from field m with u units, 0 = nothing or out of reach
static i32 SweepOf(const uVPAData::SRec* s, i16 px, i16 py, const uVPAData::MRec& m, i32 u, Bool storm) {
  if (s->fuel <= 0 || !SweepOrder(s) || u <= 0) {
    return 0;
  }
  const Bool web = (m.web & 1) == 1;
  const i16 o = s->owner;
  // beams and fighters reach as far as in the mine simulation, so that both say the same
  const i32 d = rt::trunc_((double)uVPAData::Distance(px, py, m.x, m.y) - std::sqrt((double)u));
  i32 n = 0;
  if (!storm && s->weapons > 0 && s->Wl > 0 && uNuRules::BeamsReach(px, py, m, u, o)) {
    n = (i32)s->weapons * s->Wl * s->Wl * (web ? uVPAData::PlCfg(uVPAData::c.pWebSweepRate, uVPAData::c.WebSweepRate, o) : uVPAData::PlCfg(uVPAData::c.pSweepRate, uVPAData::c.SweepRate, o));
  }
  if (o >= 1 && o <= 11 && s->bays > 0 && s->TFnum > 0 && (uVPAData::v.Addon.NU || s->weapons > 0) && uVPAData::c.FighterSweepRate[o] > 0 && d <= uVPAData::c.FighterSweepRange[o] && !uVPAData::HardenedMines(m.owner) && !(storm && uNuRules::SweepShut(m, uAuxF::Yes)) && (!web || uVPAData::c.AllowColoniesSweepWebs)) {
    n += (i32)s->TFnum * uVPAData::c.FighterSweepRate[o];
  }
  return n;
}

static void CalcOwnSweep(uVPAData::SRec* h) {
  SwF.assign(uVPAData::NUM_MINES + 1, SwField());
  auto* t = rt::nn(uVPAData::v.TTurn)->data;
  const Bool first = uVPAData::c.PHOST && !uVPAData::v.Addon.NU;      // decay first
  std::vector<i16> now, stay;
  for (i16 j = 1; j <= uVPACC::NUM_SHIPS; j++) {
    const uVPAData::SRec* q = t->ship[j];
    if (q == nullptr || q->owner != uVPAData::v.player || q->when != uVPAData::v.turn || !SweepOrder(q)) {
      continue;
    }
    now.push_back(j);
    if (j != h->ship_id && (q->warp <= 0 || (q->wx == 0 && q->wy == 0)) && uVPAData::UnderTow(j) == 0) {
      stay.push_back(j);
    }
  }
  for (i16 i = 1; i <= uVPAData::NUM_MINES; i++) {
    if (!uVPA2::FieldFoe(i)) {
      continue;
    }
    const uVPAData::MRec& m = *t->mines[i];
    SwField& f = SwF[i];
    const Bool web = (m.web & 1) == 1, spared = uVPA2::FieldSpared(i);
    f.known = true;
    f.storm = uNuRules::SweepShut(m, uAuxF::No);
    i32 u = m.units;
    for (int j = 1; j <= SwRuns + 1; j++) {
      if (first && u > 0) {
        u = uAuxF::MaxL(0, uExtFeat::DecayMineUnits(u, web, m.x, m.y));
      }
      f.sweepU[j] = u;
      if (!spared) {
        for (const i16 k : j == 1 ? now : stay) {
          i16 px = t->ship[k]->x, py = t->ship[k]->y;      // 1.0.25: a storm drags the ships
          if (uVPAData::TIonDrag g; j > 1 && uNuRules::DragOf(k, px, py, g)) {
            px += g.dx;
            py += g.dy;
          } else {
            uNuRules::SweepFrom(k, px, py);
          }
          if (const i32 n = SweepOf(t->ship[k], px, py, m, u, j == 1 && f.storm); n > 0) {
            if (j == 1) {
              f.by.push_back(k);
            }
            u = uAuxF::MaxL(0, u - n);
          }
        }
      }
      f.moveU[j] = u;
      if (!first && u > 0) {
        u = uAuxF::MaxL(0, uExtFeat::DecayMineUnits(u, web, m.x, m.y));
      }
    }
  }
}

// 1.0.36: the same for one turn of the simulation: t = the turn as given (orders, places), f = its fields, u after the own sweeping
void SimSweep(uVPAData::TurnData* t, i16 tno, rt::Arr<uVPAData::MRec*,1,2047>& f) {
  uVPAData::TurnData* const old = uVPAData::v.TTurn->data;
  const auto turn = uVPAData::v.turn;
  uVPAData::v.TTurn->data = t;
  uVPAData::v.turn = tno;
  for (i16 i = 1; i <= uVPAData::NUM_MINES; i++) {
    if (f[i] == nullptr || t->mines[i] == nullptr || !uVPA2::FieldFoe(i) || uVPA2::FieldSpared(i)) {
      continue;
    }
    const uVPAData::MRec& m = *t->mines[i];
    const Bool storm = uNuRules::SweepShut(m, uAuxF::No);
    for (i16 k = 1; k <= uVPACC::NUM_SHIPS && f[i]->units > 0; k++) {
      const uVPAData::SRec* q = t->ship[k];
      if (q == nullptr || q->owner != uVPAData::v.player || q->when != uVPAData::v.turn || !SweepOrder(q)) {
        continue;
      }
      i16 px = q->x, py = q->y;
      uNuRules::SweepFrom(k, px, py);
      f[i]->units = uAuxF::MaxL(0, f[i]->units - SweepOf(q, px, py, m, f[i]->units, storm));
    }
  }
  uNuRules::BaseSweep(f);
  uVPAData::v.turn = turn;
  uVPAData::v.TTurn->data = old;
}

static double SwRad(i32 u, i16 i) {
  return std::sqrt(uNuRules::FieldR2(u, rt::nn(uVPAData::v.TTurn)->data->mines[i]->web));
}
static int SwRun(int j) {
  return std::max(1, std::min(j, SwRuns + 1));
}
// circle that the ships meet in run j
static double MoveR(i16 i, int j) {
  return i < (i16)SwF.size() && SwF[i].known ? SwRad(SwF[i].moveU[SwRun(j)], i) : 0.0;
}
// circle in which run j begins to sweep
static double SweepR(i16 i, int j) {
  return i < (i16)SwF.size() && SwF[i].known ? std::floor(SwRad(SwF[i].sweepU[SwRun(j)], i)) : 0.0;
}

Bool SweepSpot(i16 i, i16 px, i16 py, i16 k, double range) {
  const uVPAData::MRec* m = rt::nn(uVPAData::v.TTurn)->data->mines[i];
  const double d = std::hypot((double)px - m->x, (double)py - m->y), rk = SweepR(i, k + 1);
  return rk > 0.0 && d > MoveR(i, k) && d - rk < range;
}

// 1.0.35: the odds in percent to hit a mine on the way of this turn, each field by itself; -1 = no field on the way.
// x2, y2 = where the ship is after its move, warp for the bonus of PHost.  ly = way in the fields, kills = one hit can be the end
int MineRisk(uVPAData::SRec* h, i16 x2, i16 y2, i16 warp, Bool cloaked, double& ly, Bool& kills) {
  ly = 0.0;
  kills = false;
  auto* t = rt::nn(uVPAData::v.TTurn)->data;
  const double ax = h->x, ay = h->y, dx = x2 - ax, dy = y2 - ay, len = std::hypot(dx, dy);
  if (len < 0.5) {
    return -1;
  }
  CalcOwnSweep(h);
  const i16 o = uAuxF::Max(1, uAuxF::Min(11, uVPAData::NuR(h->owner)));
  double safe = 1.0;
  for (i16 i = 1; i <= uVPAData::NUM_MINES; i++) {
    if (!uVPA2::FieldFoe(i) || uVPA2::FieldSafe(i) || (uVPA2::FieldIsWeb(i) && uVPA2::NuWebFree(h))) {
      continue;
    }
    const uVPAData::MRec& m = *t->mines[i];
    const Bool web = (m.web & 1) == 1;
    if (!uVPAData::v.Addon.NU && uVPAData::IsAllied(2, m.owner, h->owner)) {
      continue;
    }
    if (uVPAData::v.Addon.NU && !web && i <= 500 && uNuGame::v.NuMineFC[i].len == 3 && rt::cmp(rt::sv(uNuGame::v.NuMineFC[i]), rt::sv(h->fcode)) == 0) {
      continue;                                            // the code of the field
    }
    const double r = MoveR(i, 1);
    double fx = m.x, fy = m.y;
    if (uScreen::c.MapWrap) {
      const double sz = uScreen::c.MapSize;
      fx += sz * std::round((ax - fx) / sz);
      fy += sz * std::round((ay - fy) / sz);
    }
    const double q = ((fx - ax) * dx + (fy - ay) * dy) / len, off2 = (fx - ax) * (fx - ax) + (fy - ay) * (fy - ay) - q * q;
    if (r <= 0.0 || off2 >= r * r) {
      continue;
    }
    const double c = std::sqrt(r * r - off2), l = std::min(len, q + c) - std::max(0.0, q - c);
    if (l < 0.5) {
      continue;
    }
    double p = web ? (double)uVPAData::c.WebMineHitOdds : cloaked ? uNuRules::CloakOdds() : (double)uVPAData::c.MineHitOdds;
    if (uVPAData::c.PHOST && !uVPAData::v.Addon.NU && warp < 9) {
      p -= (9 - warp) * (web ? uVPAData::c.WebMineOddsWarpBonusX100[o] : cloaked ? uVPAData::c.CloakMineOddsWarpBonusX100[o] : uVPAData::c.MineOddsWarpBonusX100[o]) / 100.0;
    }
    p = std::max(0.0, std::min(100.0, p * uNuRules::MineDensity(SwF[i].moveU[1], web)));
    if (p <= 0.0) {
      continue;
    }
    ly += l;
    safe *= std::pow(1.0 - p / 100.0, l);
    if (h->hull >= 1 && h->hull <= uVPAData::NUM_HULLS) {
      const int dam = uNuRules::MineHit(h->hull, web);
      kills = kills || h->damage + dam >= (uVPAData::NuR(h->owner) == 2 ? 151 : 100);
    }
  }
  return ly > 0.0 ? (int)std::lround((1.0 - safe) * 100.0) : -1;
}

// the line at the ship; jumps do not touch a field
static void MineRiskLine(i16 number, i16 y) {
  uVPAData::SRec* h = rt::nn(uVPAData::v.TTurn)->data->ship[number];
  if (h == nullptr || h->warp < 1 || (h->wx == 0 && h->wy == 0) || uVPAData::UnderTow(number) != 0 || h->mission < 0 || h->fuel <= 0) {
    return;
  }
  if (uVPAData::c.HyperDrive && uVPAData::FCEq(h->fcode, rt::lit("HYP")) && uVPAData::IsShipFunc(*h, uVPAData::hfHyperDrive)) {
    return;
  }
  uVPAData::SRec a = *h, e = *h;
  uNuRules::SweepFrom(number, a.x, a.y);                   // a storm drags it first
  if (a.x != h->x || a.y != h->y) {
    a.wx -= a.x - h->x;
    a.wy -= a.y - h->y;
    e = a;
  }
  uVPAData::CalcMove(e, uVPAData::StdTowPtr(e), uAuxF::No);
  double ly;
  Bool kills;
  if (const int p = MineRisk(&a, e.x, e.y, h->warp, uVPAData::ShipIsCloaking(h->owner, h->mission), ly, kills); p >= 0) {
    uptcgraph::SetColor(kills ? uptcgraph::LightRed : uptcgraph::Yellow);
    uptcgraph::OutTextXY(uScreen::MX0, y, rt::cat(rt::lit("Mines    : "), rt::sv(uStrF::NStr0((i32)std::lround(ly))), rt::lit("ly "), rt::sv(uStrF::NStr0(p)), kills ? rt::lit("% deadly") : rt::lit("%")));
    uptcgraph::SetColor(uScreen::c.cSInfo);
  }
}

// "R68 > R38, S12 sweeps"
static std::string SweptBy(i16 i) {
  const auto& f = SwF[i];
  std::string a = "R" + std::to_string((int)SwRad(uVPAData::v.TTurn->data->mines[i]->units, i)) + " > R" + std::to_string((int)MoveR(i, 1)) + ", swept by";
  for (size_t k = 0; k < f.by.size() && k < 6; k++) {
    a += " S" + std::to_string(f.by[k]);
  }
  return a;
}

// 4.1.61: radius of field i a ship meets while moving in host run j: before
// that run's decay; with sweep also minus the own sweeping of runs 1..j
double FieldRunR(i16 i, i16 j, Bool sweep) {
  i32 u;
  i16 r;
  Bool wb;
  double FieldRunR_r;
  u = rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[i])->units;
  wb = (rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[i])->web & 1) == 1;
  if (sweep) {                                             // 1.0.23
    return MoveR(i, j);
  }
  FieldRunR_r = 0.0;
  for (rt::Up f5(r, 1, j); f5.go; f5.next()) {
    if (u <= 0) {
      return FieldRunR_r;
    }
    if (r < j || (uVPAData::c.PHOST && !uVPAData::v.Addon.NU)) {
      u = uExtFeat::DecayMineUnits(u, wb, uVPAData::v.TTurn->data->mines[i]->x, uVPAData::v.TTurn->data->mines[i]->y);
    }
    if (u <= 0) {
      return FieldRunR_r;
    }
  }
  FieldRunR_r = SwRad(u, i);
  return FieldRunR_r;
}

i16 CourseFieldX(uVPAData::SRec* h, i16 w, i16 px, i16 py, i16 skip, Bool sweep) {
  i16 i;
  i16 j;
  i16 k;
  double tr;
  double len;
  double ux;
  double uy;
  double s0;
  double s1;
  double t;
  double dx;
  double dy;
  double r;
  i16 CourseFieldX_r;
  CourseFieldX_r = 0;
  uVPA2::pv.CourseRun = 0;
  if (w < 1 || w > 9) {
    w = 9;
  }
  tr = (double)(1.0f * (float)w * (float)w);
  if (SweepGrav(h)) {
    tr = 2.0 * tr;
  }
  len = (double)rt::sqrt_(rt::fsqr(1.0f * (float)px - (float)rt::nn(h)->x) + rt::fsqr(1.0f * (float)py - (float)rt::nn(h)->y));
  if (len < 0.001) {
    return CourseFieldX_r;
  }
  ux = rt::fdiv((double)(px - rt::nn(h)->x), len);
  uy = rt::fdiv((double)(py - rt::nn(h)->y), len);
  k = uVPA2::WebTurns(h, w, px - rt::nn(h)->x, py - rt::nn(h)->y);
  for (rt::Up f6(i, 1, uVPAData::NUM_MINES); f6.go; f6.next()) {
    if (i != skip && uVPA2::FieldFoe(i) && !uVPA2::FieldSafe(i) && !(uVPA2::FieldIsWeb(i) && uVPA2::NuWebFree(h))) {
      // 4.1.78; 4.1.79
      {
        auto& w6 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[i]));
        for (rt::Up f7(j, 1, k); f7.go; f7.next()) {
          s0 = (double)(j - 1) * tr;
          s1 = (double)j * tr;
          if (s1 > len) {
            s1 = len;
          }
          t = (double)(w6.x - rt::nn(h)->x) * ux + (double)(w6.y - rt::nn(h)->y) * uy;
          // nearest point of the stretch
          if (t < s0) {
            t = s0;
          }
          if (t > s1) {
            t = s1;
          }
          dx = (double)rt::nn(h)->x + t * ux - (double)w6.x;
          dy = (double)rt::nn(h)->y + t * uy - (double)w6.y;
          r = uVPA2::FieldRunR(i, j, sweep);
          if (r > 0.0 && dx * dx + dy * dy <= r * r) {
            CourseFieldX_r = i;
            uVPA2::pv.CourseRun = j;
            return CourseFieldX_r;
          }
        }
      }
    }
  }
  return CourseFieldX_r;
}

i16 CourseField(uVPAData::SRec* h, i16 w, i16 px, i16 py) {
  i16 CourseField_r;
  CourseField_r = uVPA2::CourseFieldX(h, w, px, py, 0, uAuxF::No);
  return CourseField_r;
}

// 4.1.58: a point inside field i: the course to it stays outside i until
// the last host run and runs at most 1 ly more inside i than needed
// (straight in from the edge)
Bool ShortInside(uVPAData::SRec* h, i16 w, i16 px, i16 py, i16 i) {
  i16 k;
  double tr;
  double len;
  double ux;
  double uy;
  double t;
  double dx;
  double dy;
  double r;
  double c2;
  double q;
  double din;
  Bool ShortInside_r;
  ShortInside_r = uAuxF::No;
  if (w < 1 || w > 9) {
    w = 9;
  }
  tr = (double)(1.0f * (float)w * (float)w);
  if (SweepGrav(h)) {
    tr = 2.0 * tr;
  }
  len = (double)rt::sqrt_(rt::fsqr(1.0f * (float)px - (float)rt::nn(h)->x) + rt::fsqr(1.0f * (float)py - (float)rt::nn(h)->y));
  if (len < 0.001) {
    return ShortInside_r;
  }
  ux = rt::fdiv((double)(px - rt::nn(h)->x), len);
  uy = rt::fdiv((double)(py - rt::nn(h)->y), len);
  k = uVPA2::WebTurns(h, w, px - rt::nn(h)->x, py - rt::nn(h)->y);
  {
    auto& w7 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[i]));
    if (k > 1) {
      // earlier runs: outside their circles
      t = (double)(w7.x - rt::nn(h)->x) * ux + (double)(w7.y - rt::nn(h)->y) * uy;
      if (t > (double)(k - 1) * tr) {
        t = (double)(k - 1) * tr;
      }
      if (t < 0.0) {
        t = 0.0;
      }
      dx = (double)rt::nn(h)->x + t * ux - (double)w7.x;
      dy = (double)rt::nn(h)->y + t * uy - (double)w7.y;
      r = MoveR(i, k - 1);
      if (dx * dx + dy * dy <= r * r) {
        return ShortInside_r;
      }
    }
    r = MoveR(i, k);
    // the circle the ship meets on arrival
    t = (double)(w7.x - rt::nn(h)->x) * ux + (double)(w7.y - rt::nn(h)->y) * uy;
    // entry: first crossing of that circle
    c2 = (double)(rt::fsqr(1.0f * (float)rt::nn(h)->x - (float)w7.x) + rt::fsqr(1.0f * (float)rt::nn(h)->y - (float)w7.y)) - r * r;
    q = t * t - c2;
    if (q < 0.0) {
      return ShortInside_r;
    }
    din = len - (t - rt::sqrt_(q));
    // way inside the circle
    ShortInside_r = din <= r - (double)rt::sqrt_(rt::fsqr(1.0f * (float)px - (float)w7.x) + rt::fsqr(1.0f * (float)py - (float)w7.y)) + 1.0;
  }
  return ShortInside_r;
}

// 4.1.58: the foreign field the ship stands in now, 0 = none
i16 StartField(uVPAData::SRec* h) {
  i16 i;
  i16 StartField_r;
  StartField_r = 0;
  for (rt::Up f8(i, 1, uVPAData::NUM_MINES); f8.go; f8.next()) {
    if (uVPA2::FieldFoe(i) && !uVPA2::FieldSafe(i)) {
      // 4.1.79
      {
        auto& w8 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[i]));
        if (rt::fsqr(1.0f * (float)rt::nn(h)->x - (float)w8.x) + rt::fsqr(1.0f * (float)rt::nn(h)->y - (float)w8.y) <= (float)(MoveR(i, 1) * MoveR(i, 1)) && MoveR(i, 1) > 0.0) {
          StartField_r = i;
          return StartField_r;
        }
      }
    }
  }
  return StartField_r;
}

// 4.1.58: another foreign field swept from px,py at the same time (arrival
// in host run k), 0 = none
i16 AlsoSwept(i16 i, i16 px, i16 py, i16 k) {
  i16 j;
  i16 AlsoSwept_r;
  AlsoSwept_r = 0;
  for (rt::Up f9(j, 1, uVPAData::NUM_MINES); f9.go; f9.next()) {
    if (j != i && uVPA2::FieldFoe(j) && !uVPA2::FieldSpared(j)) {
      // 4.1.81
      {
        auto& w9 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[j]));
        if (uVPA2::SweepSpot(j, px, py, k, uVPA2::FieldRange(j))) {
          AlsoSwept_r = j;
          return AlsoSwept_r;
        }
      }
    }
  }
  return AlsoSwept_r;
}

// 4.1.63: FieldPoints adds to the points there are (globals start False)
void FieldPoints(uVPAData::SRec* h, i16 w, i16 i) {
  i16 cx;
  i16 cy;
  i16 r;
  i16 px;
  i16 py;
  i16 k;
  i16 a;
  i16 b;
  i16 pass;
  i16 bl;
  i16 br;
  i16 n0;
  i32 u0;
  double rg;
  double d;
  double rk;
  Bool wb;
  Bool bo;
  Bool st;
  Bool inI;
  float t;
  if (!uVPA2::pv.FPAppend) {
    uVPA2::pv.WebPBlocked = 0;
    uVPA2::pv.WebPN = 0;
  }
  n0 = uVPA2::pv.WebPN;
  cx = rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[i])->x;
  cy = rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[i])->y;
  u0 = rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[i])->units;
  wb = uVPA2::FieldIsWeb(i);
  rg = uVPA2::FieldRange(i);
  r = rt::trunc_(rt::sqrt_((double)u0)) + rt::trunc_(rg) + 2;
  inI = rt::fsqr(1.0f * (float)rt::nn(h)->x - (float)cx) + rt::fsqr(1.0f * (float)rt::nn(h)->y - (float)cy) <= (float)(MoveR(i, 1) * MoveR(i, 1)) && MoveR(i, 1) > 0.0;
  // 4.1.63: the ship stands in this field
  for (rt::Up f10(pass, 1, 2); f10.go; f10.next()) {
    if (pass == 2 && (uVPA2::pv.WebPN > n0 || !wb)) {
      break;
    }
    for (rt::Up f11(px, cx - r, cx + r); f11.go; f11.next()) {
      for (rt::Up f12(py, cy - r, cy + r); f12.go; f12.next()) {
        if (uVPA2::pv.WebPN >= 12000) {
          break;
        }
        k = uVPA2::WebTurns(h, w, px - rt::nn(h)->x, py - rt::nn(h)->y);
        if (pass == 1) {
          if (!uVPA2::SweepSpot(i, px, py, k, rg)) {
            continue;
          }
          bl = uVPA2::CourseFieldX(h, w, px, py, 0, uAuxF::No);
          br = uVPA2::pv.CourseRun;
          st = uAuxF::No;
          // 4.1.61: a warning only
          if (bl != 0) {
            st = uVPA2::CourseFieldX(h, w, px, py, 0, uAuxF::Yes) != 0;
            uVPA2::pv.WebPBlocked += st ? 1 : 0;
          }
        } else {
          d = (double)rt::sqrt_(rt::fsqr(1.0f * (float)px - (float)cx) + rt::fsqr(1.0f * (float)py - (float)cy));
          rk = SweepR(i, k + 1);
          // the web when it is swept
          if ((rk <= 0.0 || d > rk) || d <= rk - 1.0) {
            continue;
          }
          if (!inI && !uVPA2::ShortInside(h, w, px, py, i)) {
            continue;
          }
          bl = uVPA2::CourseFieldX(h, w, px, py, i, uAuxF::No);
          br = uVPA2::pv.CourseRun;
          st = uAuxF::No;
          // 4.1.63: a warning only
          if (bl != 0) {
            st = uVPA2::CourseFieldX(h, w, px, py, i, uAuxF::Yes) != 0;
            uVPA2::pv.WebPBlocked += st ? 1 : 0;
          }
        }
        ++uVPA2::pv.WebPN;
        uVPA2::pv.WebPX[uVPA2::pv.WebPN] = px;
        uVPA2::pv.WebPY[uVPA2::pv.WebPN] = py;
        uVPA2::pv.WebPA[uVPA2::pv.WebPN] = (float)uVPAData::EscAngle(px - cx, py - cy);
        uVPA2::pv.WebPO[uVPA2::pv.WebPN] = uVPA2::AlsoSwept(i, px, py, k);
        uVPA2::pv.WebPI[uVPA2::pv.WebPN] = pass == 2;
        uVPA2::pv.WebPC[uVPA2::pv.WebPN] = bl;
        uVPA2::pv.WebPR[uVPA2::pv.WebPN] = br;
        uVPA2::pv.WebPS[uVPA2::pv.WebPN] = st;
        uVPA2::pv.WebPF[uVPA2::pv.WebPN] = i;
      }
    }
  }
  // by the angle, within this field
  std::vector<i16> ord;
  for (a = n0 + 1; a <= uVPA2::pv.WebPN; a++) {
    ord.push_back(a);
  }
  std::stable_sort(ord.begin(), ord.end(), [](i16 x, i16 y) { return uVPA2::pv.WebPA[x] < uVPA2::pv.WebPA[y]; });
  auto sort = [&](auto& v) {
    std::vector<std::decay_t<decltype(v[1])>> c;
    for (const i16 x : ord) {
      c.push_back(v[x]);
    }
    for (size_t x = 0; x < c.size(); x++) {
      v[n0 + 1 + (i16)x] = c[x];
    }
  };
  sort(uVPA2::pv.WebPA);
  sort(uVPA2::pv.WebPX);
  sort(uVPA2::pv.WebPY);
  sort(uVPA2::pv.WebPO);
  sort(uVPA2::pv.WebPI);
  sort(uVPA2::pv.WebPC);
  sort(uVPA2::pv.WebPR);
  sort(uVPA2::pv.WebPS);
}

void PanClear() {
  uScreen::Clear(uScreen::MX0 - 8, 70, uScreen::SRX, uVPAData::c.dll - 3);
  uVPA2::pv.PanY = 76;
}

void PanLine(u8 c_, const rt::PStr<255>& s) {
  rt::PStr<255> t;
  rt::PStr<255> w;
  i16 p;
  rt::sassign(t, rt::sv(s));
  do {
    if (t.len <= 18) {
      rt::sassign(w, rt::sv(t));
      t.len = 0;
    } else {
      p = 19;
      while (p > 1 && t[p] != ' ') {
        --p;
      }
      if (p <= 1) {
        p = 19;
      }
      rt::sassign(w, rt::sv(rt::copy(rt::sv(t), 1, p - 1)));
      rt::sassign(t, rt::sv(rt::copy(rt::sv(t), p + 1, 255)));
    }
    if (uVPA2::pv.PanY + 8 < uVPAData::c.dll - 3) {
      uptcgraph::SetColor(c_);
      uptcgraph::OutTextXY(uScreen::MX0, uVPA2::pv.PanY, w);
    }
    uVPA2::pv.PanY += 10;
  } while (!rt::empty(t));
}

// the coordinates at the top right, as for the pointer
void PanCoord(i16 x, i16 y) {
  rt::PStr<4> sx;
  rt::PStr<4> sy;
  rt::str(rt::fi(x, 4), sx);
  rt::str(rt::fi(y, 4), sy);
  uptcgraph::SetColor(uptcgraph::LightGray);
  uScreen::Clear(uScreen::MX0 - 13, 0, uScreen::MX0 - 13 + 80 - 1, 7);
  uptcgraph::OutTextXY(uScreen::MX0 - 8, 0, rt::cat(rt::sv(sx), rt::lit(","), rt::sv(sy)));
}

// 4.1.58: what ship h sweeps of field i per host run (mission Mine Sweep,
// fuel, beams); 0 = nothing
i32 SweepUnits(uVPAData::SRec* h, i16 i) {
  i16 m;
  i32 SweepUnits_r;
  SweepUnits_r = 0;
  m = rt::nn(h)->mission;
  if (m >= 900) {
    m -= 900;
  }
  if (((!SweepOrder(h) || rt::nn(h)->fuel <= 0) || rt::nn(h)->weapons <= 0) || rt::nn(h)->Wl <= 0) {
    return SweepUnits_r;
  }
  if (uVPA2::FieldIsWeb(i)) {
    SweepUnits_r = (i64)((i32)rt::nn(h)->weapons * rt::nn(h)->Wl) * rt::nn(h)->Wl * uVPAData::PlCfg(uVPAData::c.pWebSweepRate, uVPAData::c.WebSweepRate, uVPAData::v.player);
  } else {
    SweepUnits_r = (i64)((i32)rt::nn(h)->weapons * rt::nn(h)->Wl) * rt::nn(h)->Wl * uVPAData::PlCfg(uVPAData::c.pSweepRate, uVPAData::c.SweepRate, uVPAData::v.player);
  }
  return SweepUnits_r;
}

Bool WebChoose(uVPAData::SRec* h, i16 w, i16& tx, i16& ty, i16 i) {
  double rk;
  i16 k;
  i16 j;
  i16 sx;
  i16 sy;
  i16 x2;
  i16 y2;
  i16 nt;
  i16 n2;
  i16 fi;
  i16 ax;
  i16 ay;
  i16 lk;
  i32 d;
  i32 bd;
  i32 su;
  i32 ul;
  u16 kk;
  u8 c_;
  Bool take;
  i32 lt;
  rt::PStr<255> fs;
  Bool WebChoose_r;
  WebChoose_r = uAuxF::No;
  if (uVPA2::pv.FldN == 0) {
    uVPA2::pv.FldN = 1;
    uVPA2::pv.Fld[1] = i;
  }
  if (w < 1 || w > 9) {
    w = 9;
  }
  uVPA2::pv.WebPBlocked = 0;
  uVPA2::pv.WebPN = 0;
  uVPA2::pv.FPAppend = uAuxF::Yes;
  CalcOwnSweep(h);
  for (rt::Up f14(j, 1, uVPA2::pv.FldN); f14.go; f14.next()) {
    if (uVPA2::FieldFoe(uVPA2::pv.Fld[j])) {
      uVPA2::FieldPoints(h, w, uVPA2::pv.Fld[j]);
    }
  }
  uVPA2::pv.FPAppend = uAuxF::No;
  if (uVPA2::pv.WebPN == 0) {
    return WebChoose_r;
  }
  fs.len = 0;
  for (rt::Up f15(j, 1, uVPA2::pv.FldN); f15.go; f15.next()) {
    rt::sassign(fs, rt::cat(rt::sv(fs), rt::lit(" "), rt::sv(uVPA2::FieldName(uVPA2::pv.Fld[j]))));
  }
  lk = 0;
  lt = 0;
  take = uAuxF::No;
  k = 1;
  bd = 2147483647;
  n2 = 0;
  for (rt::Up f16(j, 1, uVPA2::pv.WebPN); f16.go; f16.next()) {
    d = (i64)(i32)(uVPA2::pv.WebPX[j] - tx) * (uVPA2::pv.WebPX[j] - tx) + (i64)(i32)(uVPA2::pv.WebPY[j] - ty) * (uVPA2::pv.WebPY[j] - ty);
    if (d < bd) {
      bd = d;
      k = j;
    }
    if (uVPA2::pv.WebPO[j] > 0) {
      ++n2;
    }
  }
  uVPA2::pv.WebChoosing = uAuxF::Yes;
  uMouse::c.ClickKeys = uAuxF::Yes;
  do {
    fi = uVPA2::pv.WebPF[k];
    su = uVPA2::SweepUnits(h, fi);
    uVPA2::DrawMap(uAuxF::Yes);
    uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
    for (i16 q = 1; q <= uVPAData::NUM_MINES; q++) {       // 1.0.23: the circle after the sweeping of this turn
      if (!SwF[q].known || SwF[q].by.empty() || MoveR(q, 1) <= 0.0) {
        continue;
      }
      const auto* mq = uVPAData::v.TTurn->data->mines[q];
      const double qr = MoveR(q, 1);
      const int n = std::max(24, (int)(qr * uScreen::v.ratio2 / uScreen::v.ratio1 * 6.3));
      for (int e = 0; e < n; e++) {
        const double g = 6.283185307179586 * e / n;
        if (e / 5 % 2 == 0 && uScreen::Abs2Scr(mq->x, mq->y, x2, y2)) {
          uptcgraph::PutPixel(x2 + (i16)std::lround(std::cos(g) * qr * uScreen::v.ratio2 / uScreen::v.ratio1), y2 + (i16)std::lround(std::sin(g) * qr * uScreen::v.ratio2 / uScreen::v.ratio1), uptcgraph::White);
        }
      }
    }
    uScreen::Abs2Scr(rt::nn(h)->x, rt::nn(h)->y, sx, sy);
    for (rt::Up f17(j, 1, uVPA2::pv.WebPN); f17.go; f17.next()) {
      if (uScreen::Abs2Scr(uVPA2::pv.WebPX[j], uVPA2::pv.WebPY[j], x2, y2)) {
        if (uVPA2::pv.WebPI[j]) {
          c_ = uptcgraph::LightRed;
        } else if (uVPA2::pv.WebPS[j]) {
          c_ = uptcgraph::Brown;
        } else if (uVPA2::pv.WebPO[j] > 0) {
          c_ = uptcgraph::LightCyan;
        } else if (uVPA2::FieldIsWeb(uVPA2::pv.WebPF[j])) {
          c_ = uptcgraph::Yellow;
        } else {
          c_ = uptcgraph::DarkGray;
        }
        uptcgraph::PutPixel(x2, y2, c_);
      }
    }
    uScreen::Abs2Scr(uVPA2::pv.WebPX[k], uVPA2::pv.WebPY[k], x2, y2);
    uptcgraph::SetColor(uptcgraph::White);
    uVPAData::TIonDrag drag;
    const auto* own = uVPAData::v.TTurn->data->ship[h->ship_id];
    const Bool dragged = own != nullptr && uNuRules::DragOf(h->ship_id, own->x, own->y, drag);
    if (uVPAData::c.distlock == 0 || dragged) {
      // else the distance line shows the course
      uptcgraph::SetLineStyle(uptcgraph::DottedLn, 0, uptcgraph::NormWidth);
      uptcgraph::Line(sx, sy, x2, y2);
      uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    }
    uptcgraph::Circle(x2, y2, 4);
    uptcgraph::SetViewPort(0, 0, uptcgraph::GetMaxX(), uptcgraph::GetMaxY(), uptcgraph::ClipOn);
    if (uVPAData::c.distlock != 0) {
      uVPA2::LockDistTarget(uVPA2::pv.WebPX[k], uVPA2::pv.WebPY[k]);
    }
    // distance, time and fuel
    uVPA2::PanCoord(uVPA2::pv.WebPX[k], uVPA2::pv.WebPY[k]);
    nt = uVPA2::WebTurns(h, w, uVPA2::pv.WebPX[k] - rt::nn(h)->x, uVPA2::pv.WebPY[k] - rt::nn(h)->y);
    uVPA2::PanClear();
    if (uVPA2::FieldIsWeb(fi)) {
      uVPA2::PanLine(uptcgraph::Yellow, rt::cat(rt::lit("Sweep web "), rt::sv(uVPA2::FieldName(fi))));
    } else {
      uVPA2::PanLine(uptcgraph::Yellow, rt::cat(rt::lit("Sweep mines "), rt::sv(uVPA2::FieldName(fi))));
    }
    if (uVPA2::pv.FldN > 1) {
      uVPA2::PanLine(uptcgraph::LightGray, rt::cat(rt::lit("fields:"), rt::sv(fs)));
    }
    uVPA2::PanLine(uptcgraph::LightGray, rt::cat(rt::lit("point "), rt::sv(uStrF::NStr0(k)), rt::lit(" of "), rt::sv(uStrF::NStr0(uVPA2::pv.WebPN))));
    uVPA2::PanLine(uptcgraph::White, rt::cat(rt::sv(uStrF::NStr0(uVPA2::pv.WebPX[k])), rt::lit(","), rt::sv(uStrF::NStr0(uVPA2::pv.WebPY[k]))));
    uVPA2::PanLine(uptcgraph::LightGray, rt::cat(rt::sv(uStrF::NStr0(rt::round_((double)rt::sqrt_(rt::fsqr(1.0f * (float)uVPA2::pv.WebPX[k] - (float)rt::nn(h)->x) + rt::fsqr(1.0f * (float)uVPA2::pv.WebPY[k] - (float)rt::nn(h)->y))))), rt::lit(" ly, arrives T+"), rt::sv(uStrF::NStr0(nt))));
    for (j = 1; j <= uVPA2::pv.FldN; j++) {                // 1.0.23
      const i16 q = uVPA2::pv.Fld[j];
      if (SwF[q].known && !SwF[q].by.empty()) {
        const std::string a = SweptBy(q);
        uVPA2::PanLine(uptcgraph::LightGreen, rt::cat(rt::sv(uVPA2::FieldName(q)), rt::lit(": "), rt::SV(a.data(), (i32)a.size())));
      } else if (SwF[q].known && SwF[q].storm && q == fi) {
        uVPA2::PanLine(uptcgraph::LightRed, rt::cat(rt::sv(uVPA2::FieldName(q)), rt::lit(": storm over its centre, beams do not sweep")));
      }
    }
    if (dragged) {
      uVPA2::PanLine(uptcgraph::Yellow, rt::cat(rt::lit("ion storm drags it "), rt::sv(uStrF::NStr0(drag.dist)), rt::lit(" ly first, "), rt::sv(uStrF::NStr0(drag.prob)), rt::lit("% sure")));
    }
    if (uVPA2::pv.WebPO[k] > 0) {
      uVPA2::PanLine(uptcgraph::LightCyan, rt::cat(rt::lit("also sweeps "), rt::sv(uVPA2::FieldName(uVPA2::pv.WebPO[k]))));
    }
    if (uVPA2::pv.WebPC[k] > 0) {
      // 4.1.61
      rk = uVPA2::FieldRunR(uVPA2::pv.WebPC[k], uVPA2::pv.WebPR[k], uAuxF::Yes);
      if (uVPA2::pv.WebPS[k]) {
        uVPA2::PanLine(uptcgraph::LightRed, rt::cat(rt::lit("course through "), rt::sv(uVPA2::FieldName(uVPA2::pv.WebPC[k])), rt::lit(" (T+"), rt::sv(uStrF::NStr0(uVPA2::pv.WebPR[k])), rt::lit(", R"), rt::sv(uStrF::NStr0((i32)rk)), rt::lit(" then)")));
      } else if (rk <= 0.0) {
        uVPA2::PanLine(uptcgraph::Yellow, rt::cat(rt::lit("course through "), rt::sv(uVPA2::FieldName(uVPA2::pv.WebPC[k])), rt::lit(": swept away by your sweepers by then")));
      } else {
        uVPA2::PanLine(uptcgraph::Yellow, rt::cat(rt::lit("course through "), rt::sv(uVPA2::FieldName(uVPA2::pv.WebPC[k])), rt::lit(": shrinks to R"), rt::sv(uStrF::NStr0((i32)rk)), rt::lit(", course free")));
      }
    }
    if (su == 0) {
      uVPA2::PanLine(uptcgraph::LightRed, rt::PStr<255>(rt::lit("no sweeping: mission is not Mine Sweep (or no fuel)")));
    } else {
      ul = SwF[fi].sweepU[SwRun(nt + 1)];                  // the field when it is swept
      if (ul > su) {
        uVPA2::PanLine(uptcgraph::Yellow, rt::cat(rt::sv(uVPA2::FieldName(fi)), rt::lit(": "), rt::sv(uStrF::NStr0((i64)ul - su)), rt::lit(" units left after the first sweep")));
      }
    }
    if (uVPA2::StartField(h) > 0) {
      // 4.1.63: a warning
      uVPA2::PanLine(uptcgraph::LightRed, rt::cat(rt::lit("the ship stands in "), rt::sv(uVPA2::FieldName(uVPA2::StartField(h))), rt::lit(": the way out may hit")));
    }
    uVPA2::pv.PanY += 6;
    if (uVPA2::pv.WebPI[k]) {
      uVPA2::PanLine(uptcgraph::LightRed, rt::PStr<255>(rt::lit("red: inside the web")));
    }
    if (n2 > 0) {
      uVPA2::PanLine(uptcgraph::LightCyan, rt::PStr<255>(rt::lit("cyan: 2 fields")));
    }
    if (uVPA2::pv.WebPBlocked > 0) {
      uVPA2::PanLine(uptcgraph::Brown, rt::PStr<255>(rt::lit("dark: course through a field")));
    }
    uVPA2::pv.PanY += 6;
    uVPA2::PanLine(uptcgraph::LightGray, rt::PStr<255>(rt::lit("<- -> choose")));
    uVPA2::PanLine(uptcgraph::LightGray, rt::PStr<255>(rt::lit("PgUp/PgDn: 10")));
    uVPA2::PanLine(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Tab, wheel: zoom")));
    uVPA2::PanLine(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Click: choose")));
    uVPA2::PanLine(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Ctrl-Enter, double click: take")));
    uVPA2::PanLine(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Esc: back")));
    uMouse::c.WheelZoom = uAuxF::Yes;
    // the wheel zooms here too
    kk = uVPA2::ChooserKey();
    uMouse::c.WheelZoom = uAuxF::No;
    if (kk == 13 || kk == 10) {
      take = uAuxF::Yes;
    }
    if (kk == 64768) {
      // 4.1.63: a click chooses the nearest point; again, or with Ctrl: take
      uScreen::Scr2Abs(uMouse::v.MouseX, uMouse::v.MouseY, ax, ay);
      j = k;
      bd = 2147483647;
      for (rt::Up f18(nt, 1, uVPA2::pv.WebPN); f18.go; f18.next()) {
        d = (i64)(i32)(uVPA2::pv.WebPX[nt] - ax) * (uVPA2::pv.WebPX[nt] - ax) + (i64)(i32)(uVPA2::pv.WebPY[nt] - ay) * (uVPA2::pv.WebPY[nt] - ay);
        if (d < bd) {
          bd = d;
          j = nt;
        }
      }
      if ((uKeyboard::KbdFlags() & uKeyboard::KbdCtrl) != 0 || (j == lk && (i64)uTPCompat::MsTimer() - lt >= 0 && (i64)uTPCompat::MsTimer() - lt < 500)) {
        take = uAuxF::Yes;
      }
      k = j;
      lk = j;
      lt = uTPCompat::MsTimer();
    }
    if ((((kk == 9 || kk == 3840) || kk == 37888) || kk == 64256) || kk == 64512) {
      if (uScreen::Abs2Scr(uVPA2::pv.WebPX[k], uVPA2::pv.WebPY[k], x2, y2)) {
        uMouse::v.MouseX = x2;
        uMouse::v.MouseY = y2;
      }
    }
    // zoom around the chosen point
    switch (kk) {
    case 19200: case 18432: {
      if (k > 1) {
        --k;
      } else {
        k = uVPA2::pv.WebPN;
      }
      break;
    }
    case 19712: case 20480: {
      if (k < uVPA2::pv.WebPN) {
        ++k;
      } else {
        k = 1;
      }
      break;
    }
    case 18688: {
      k -= 10;
      while (k < 1) {
        k += uVPA2::pv.WebPN;
      }
      break;
    }
    case 20736: {
      k += 10;
      while (k > uVPA2::pv.WebPN) {
        k -= uVPA2::pv.WebPN;
      }
      break;
    }
    case 9: case 64256: {
      if (uScreen::c.ratioN < uScreen::NRatios) {
        uVPA2::Zoom(1);
      }
      break;
    }
    case 3840: case 64512: {
      if (uScreen::c.ratioN > 1) {
        uVPA2::Zoom(255);
      }
      break;
    }
    case 37888: {
      uVPA2::Zoom(0);
      break;
    }
    }
  } while (!(take || kk == 27));
  uVPA2::ChooserEnd();
  uMouse::c.ClickKeys = uAuxF::No;
  uVPA2::pv.WebChoosing = uAuxF::No;
  uVPA2::PanClear();
  if (take) {
    tx = uVPA2::pv.WebPX[k];
    ty = uVPA2::pv.WebPY[k];
    WebChoose_r = uAuxF::Yes;
  }
  return WebChoose_r;
}

// 4.1.57: the foreign mine field seen this
// turn whose circle holds px,py (webs=Yes: a web, No: normal mines), the one
// with the nearest centre; 0 = none
i16 FieldAt(i16 px, i16 py, Bool webs) {
  i16 i;
  i16 best;
  double d;
  double bd;
  i16 FieldAt_r;
  best = 0;
  bd = 1e+18;
  for (rt::Up f19(i, 1, uVPAData::NUM_MINES); f19.go; f19.next()) {
    {
      auto& w10 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      if (w10.mines[i] != nullptr) {
        {
          auto& w11 = (*rt::nn(w10.mines[i]));
          if (w11.when == uVPAData::v.turn && w11.owner != uVPAData::v.player && w11.units > 0 && ((w11.web & 1) == 1) == webs) {
            d = (double)(rt::fsqr(1.0f * (float)px - (float)w11.x) + rt::fsqr(1.0f * (float)py - (float)w11.y));
            if (d <= (double)w11.units && d < bd) {
              bd = d;
              best = i;
            }
          }
        }
      }
    }
  }
  FieldAt_r = best;
  return FieldAt_r;
}

// 4.1.57: Alt-E on an own ship (selected, or measured from with Space while
// the pointer moves), by the pointer: in a foreign web or mine field the
// sweep point chooser (4.1.58: for normal mines too).  No = neither (or the
// escape point is set: Alt-E takes it back) - then the escape points come
// 4.1.62: Alt-E on an own Aggregator Class Interdictor: per warp the radius,
// the mass limit and the foreign ships (seen this turn) the field would hold;
// arrows choose, Enter sets the warp, Esc leaves
static void PanPut(int x, int yy, u8 col, const std::string& t, Bool right) {
  const rt::PStr<255> p(rt::SV(t.data(), (i32)t.size()));
  uptcgraph::SetColor(col);
  uptcgraph::OutTextXY(uScreen::MX0 + x - (right ? uptcgraph::TextWidth(p) : 0), yy, p);
}
// the ships round an own interdictor, one a line in the small font; on = the field is on
static int InterdictLines(const std::vector<uVPAData::InterdictShip>& a, Bool on, int y, int bottom) {
  uptcgraph::SetTextStyle(uptcgraph::SmallFont, uptcgraph::HorizDir, 4);
  for (size_t i = 0; i < a.size() && y + 8 <= bottom; i++, y += 8) {
    if (y + 16 > bottom && i + 1 < a.size()) {
      PanPut(0, y - 2, uScreen::c.cSInfo, "+ " + std::to_string(a.size() - i) + " more", uAuxF::No);
      break;
    }
    const uVPAData::InterdictShip& q = a[i];
    const rt::PStr<255> nm(rt::sv(uVPAData::v.HullName30[uVPAData::v.TTurn->data->ship[q.id]->hull]));
    std::string name((const char*)&nm.s[0], nm.len);
    while (!name.empty() && uptcgraph::TextWidth(rt::PStr<255>(rt::SV(name.data(), (i32)name.size()))) > 104) {
      name.pop_back();
    }
    const u8 c_ = q.best == 0 || q.age ? uptcgraph::DarkGray : q.held && on ? uptcgraph::LightRed : uptcgraph::Yellow;
    PanPut(20, y - 2, c_, std::to_string(q.id), uAuxF::Yes);
    PanPut(26, y - 2, uScreen::v.RaceColor[uVPAData::v.TTurn->data->ship[q.id]->owner][uScreen::_S_], name, uAuxF::No);
    PanPut(160, y - 2, c_, std::to_string(q.kt) + "kt", uAuxF::Yes);
    PanPut(192, y - 2, c_, std::to_string(q.dist) + "ly", uAuxF::Yes);
    PanPut(198, y - 2, c_, q.age ? "seen T" + std::to_string(uVPAData::v.TTurn->turn - q.age) : q.best == 0 ? "too heavy" : !q.held ? "at warp " + std::to_string(q.best) : !on ? "could hold" : q.leaves ? "STOPPED" : q.comes ? "held, comes" : "held", uAuxF::No);
  }
  uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
  return y;
}
// Alt-A at an own interdictor: what each warp gives, in two halves (warp 1-5, 6-9), and the ships for the chosen warp
void InterdictTable(i16 n) {
  uVPAData::SRec* hs = rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n]);
  const int e = hs->El < 1 || hs->El > 9 ? 9 : hs->El;
  int k = hs->warp < 1 || hs->warp > e ? e : hs->warp;
  i32 r, st;
  int held[10] = {}, top = 0;
  for (int j = 1; j <= e; j++) {
    held[j] = uVPAData::InterdictCatch(n, j, r, st);
    if (held[j] > 0 && held[j] >= held[top]) {
      top = j;                                          // the warp that holds most ships, the larger field if equal
    }
  }
  const auto say = [](u8 c_, const char* t) {
    PanPut(0, uVPA2::pv.PanY, c_, t, uAuxF::No);
    uVPA2::pv.PanY += 10;
  };
  u16 kk;
  do {
    uVPA2::DrawMap(uAuxF::Yes);
    uVPAData::InterdictCatch(n, k, r, st);
    i16 xx, yy;
    uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
    uScreen::Abs2Scr(hs->x, hs->y, xx, yy);
    uptcgraph::SetColor(uptcgraph::White);
    uVPA2::DrawWCircle(xx, yy, rt::idiv((i64)r * uScreen::v.ratio2, uScreen::v.ratio1));
    uptcgraph::SetViewPort(0, 0, uptcgraph::GetMaxX(), uptcgraph::GetMaxY(), uptcgraph::ClipOn);
    uVPA2::PanClear();
    say(uptcgraph::Yellow, "Interdiction field");
    uVPA2::pv.PanY += 4;
    static const char* const head[4] = {"Warp", "ly", "kt <", "held"};
    for (int first = 1; first <= e; first += 5) {
      const int y = uVPA2::pv.PanY, last = uAuxF::Min(first == 1 ? 5 : 9, e);
      const auto col = [&](int j) { return 36 + (j - first + 1) * 44; };
      if (k >= first && k <= last) {
        uptcgraph::SetFillStyle(uptcgraph::SolidFill, 8);
        uptcgraph::Bar(uScreen::MX0 + col(k) - 36, y - 2, uScreen::MX0 + col(k) + 2, y + 39);
      }
      for (int q = 0; q < 4; q++) {
        PanPut(0, y + q * 10, uScreen::c.cSInfo, head[q], uAuxF::No);
        for (int j = first; j <= last; j++) {
          const int s_ = (e * e * e * e + j * j / 2) / (j * j);
          const Bool none = q == 3 && held[j] == 0;
          PanPut(col(j), y + q * 10, j == k ? uptcgraph::White : none ? uptcgraph::DarkGray : j == top ? uptcgraph::LightGreen : uScreen::c.cSInfo, none ? "-" : std::to_string(q == 0 ? j : q == 1 ? j * j : q == 2 ? s_ : held[j]), uAuxF::Yes);
        }
      }
      uVPA2::pv.PanY += 48;
    }
    if (hs->mission != 34) {
      say(uptcgraph::LightRed, "Mission is not Interdict");
    }
    if (hs->fuel <= 0) {
      say(uptcgraph::LightRed, "No fuel: no field");
    } else if (const i16 b = uVPAData::InterdictLowFuel(*hs); b > 0) {
      say(uptcgraph::Yellow, ("Low fuel: a turn burns " + std::to_string(b)).c_str());
    }
    if (hs->wx != 0 || hs->wy != 0) {
      say(uptcgraph::LightRed, "Waypoint set: ship will stay");
    }
    say(uptcgraph::LightGray, "Arrows: warp   Esc: back");
    say(uptcgraph::LightGray, "Enter: set warp + Interdict");
    InterdictLines(uVPAData::InterdictShips(n, k), uAuxF::Yes, uVPA2::pv.PanY + 6, uVPAData::c.dll - 8);
    kk = uKeyboard::ReadKey();
    if ((kk == 18432 || kk == 19200) && k > 1) {
      --k;
    } else if ((kk == 20480 || kk == 19712) && k < e) {
      ++k;
    }
  } while (!(kk == 13 || kk == 27));
  uVPA2::PanClear();
  if (kk == 13) {
    hs->warp = k;
    if (hs->mission != -1 && hs->mission < 900) {      // 900: unloads money, stays
      hs->mission = 34;
      hs->intr_ship = 0;
      hs->tow_ship = 0;
    }
    uVPAData::ChangeData(uVPAData::Sh, n);
  }
  uVPA2::DrawMap(uAuxF::Yes);
  uVPAData::c.force = n | uVPAData::LockS;
  uScreen::c.ForceKey = 13;
}
// Alt-A: only with an own interdictor chosen, else the mark masks
static Bool InterdictKey() {
  if (uVPAData::v.turn != uVPAData::c.today || !uVPAData::c.RWMode || !uVPAData::v.Addon.NU || uVPAData::c.ltype != uVPAData::LockS || uVPAData::c.distlock != 0) {
    return uAuxF::No;
  }
  const i16 n = uVPAData::c.lock & uVPAData::LockLo;
  const uVPAData::SRec* h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n];
  if (h == nullptr || h->owner != uVPAData::v.player || h->when != uVPAData::v.turn || !uNuGame::NuHullInterdictor(h->hull)) {
    return uAuxF::No;
  }
  uVPA2::InterdictTable(n);
  return uAuxF::Yes;
}

struct WebAltE_F {
  i16 n;
  i16 w;
  i16 tx;
  i16 ty;
  i16 i;
  i16 ox;
  i16 oy;
  uVPAData::SRec* hs;
  i32 r;
  i32 st;
  Bool sure;
  Bool WebAltE_r;
  void Say(u8 c_, const rt::PStr<255>& s1) {
    uVPA2::PanClear();
    uVPA2::PanLine(c_, s1);
  }
  Bool run() {
    WebAltE_r = uAuxF::No;
    if (uVPAData::v.turn != uVPAData::c.today || !uVPAData::c.RWMode) {      // 1.0.23: every host
      return WebAltE_r;
    }
    if (uVPAData::c.ltype == uVPAData::LockS) {
      n = uVPAData::c.lock & uVPAData::LockLo;
    } else if (uVPAData::c.distlock > 0 && (uVPAData::c.distlock & uVPAData::LockHi) == uVPAData::LockS) {
      n = uVPAData::c.distlock & uVPAData::LockLo;
    } else {
      return WebAltE_r;
    }
    hs = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n];
    if ((hs == nullptr || rt::nn(hs)->owner != uVPAData::v.player) || rt::nn(hs)->when != uVPAData::v.turn) {
      return WebAltE_r;
    }
    if (uVPAData::IonFixed(n + 10000, ox, oy)) {
      return WebAltE_r;
    }
    for (rt::Up f21(i, 1, uVPACC::NUM_SHIPS); f21.go; f21.next()) {
      // 4.1.62: held by a foreign field
      if (i != n && uVPAData::InterdictField(i, r, st, sure)) {
        if (rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i])->owner != uVPAData::v.player && !uVPAData::InterdictSpares(uVPAData::v.TTurn->data->ship[i]->owner, uVPAData::v.player) && uVPAData::Distance(rt::nn(hs)->x, rt::nn(hs)->y, rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i])->x, rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i])->y) <= r && uVPAData::v.Hulls[rt::nn(hs)->hull].mass < st) {
          WebAltE_r = uAuxF::Yes;
          Say(uptcgraph::LightRed, rt::cat(rt::lit("In the field of ship "), rt::sv(uStrF::NStr0(i)), rt::lit(" ("), rt::sv(uStrF::NStr0(r)), rt::lit(" ly, <"), rt::sv(uStrF::NStr0(st)), rt::lit(" kt"), rt::sv(rt::copy(rt::lit(", assumed"), 1, 10 * (int)!sure)), rt::lit("): the ship can only stay or come closer - escape points do not help. Out: hyperjump (HYP) or a chunnel.")));
          return WebAltE_r;
        }
      }
    }
    uScreen::Scr2Abs(uMouse::v.MouseX, uMouse::v.MouseY, tx, ty);
    w = rt::nn(hs)->warp;
    if (w < 1 || w > 9) {
      w = 9;
    }
    i = uVPA2::FieldAt(tx, ty, uAuxF::Yes);
    if (i == 0) {
      i = uVPA2::FieldAt(tx, ty, uAuxF::No);
    }
    if (i == 0) {
      return WebAltE_r;
    }
    WebAltE_r = uAuxF::Yes;
    if (uVPA2::FieldFoe(i) && uVPA2::FieldSpared(i)) {
      // 4.1.81: another field here that can be swept?
      ox = 0;
      for (rt::Up f22(oy, 1, uVPAData::NUM_MINES); f22.go; f22.next()) {
        if (ox == 0 && uVPA2::FieldFoe(oy)) {
          if (!uVPA2::FieldSpared(oy)) {
            {
              auto& w12 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[oy]));
              if (rt::fsqr(1.0f * (float)tx - (float)w12.x) + rt::fsqr(1.0f * (float)ty - (float)w12.y) <= (float)w12.units) {
                ox = oy;
              }
            }
          }
        }
      }
      if (ox == 0) {
        Say(uptcgraph::Yellow, rt::cat(rt::sv(uVPA2::FieldName(i)), uVPAData::v.Addon.NU ? rt::PStr<80>(rt::lit(": you give its owner Safe Passage - your ships do not sweep it")) : rt::PStr<80>(rt::lit(": its owner is your ally - your ships do not sweep it"))));
        return WebAltE_r;
      }
      i = ox;
    }
    if (!uVPA2::FieldFoe(i)) {
      Say(uptcgraph::Yellow, rt::cat(rt::lit("Web "), rt::sv(uVPA2::FieldName(i)), rt::lit(": your race is not caught in it")));
      return WebAltE_r;
    }
    uVPA2::pv.FldN = 1;
    uVPA2::pv.Fld[1] = i;
    // 4.1.63: every foreign field at the pointer
    for (rt::Up f23(ox, 1, uVPAData::NUM_MINES); f23.go; f23.next()) {
      if (ox != i && uVPA2::FieldFoe(ox) && uVPA2::pv.FldN < 16) {
        if (!uVPA2::FieldSpared(ox)) {
          // 4.1.81
          {
            auto& w13 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[ox]));
            if (rt::fsqr(1.0f * (float)tx - (float)w13.x) + rt::fsqr(1.0f * (float)ty - (float)w13.y) <= (float)w13.units) {
              ++uVPA2::pv.FldN;
              uVPA2::pv.Fld[uVPA2::pv.FldN] = ox;
            }
          }
        }
      }
    }
    if (rt::nn(hs)->weapons == 0 || rt::nn(hs)->Wl == 0) {
      Say(uptcgraph::LightRed, rt::PStr<255>(rt::lit("This ship has no beams: it sweeps nothing")));
      return WebAltE_r;
    }
    uVPAData::SRec from = *hs;                             // 1.0.25: a ship in a storm is dragged first, the course begins there
    from.ship_id = n;
    uVPAData::TIonDrag drag;
    const Bool dragged = uNuRules::DragOf(n, hs->x, hs->y, drag);
    if (dragged) {
      from.x += drag.dx;
      from.y += drag.dy;
    }
    if (uVPA2::WebChoose(&from, w, tx, ty, i)) {
      uVPA2::pv.FldN = 0;
      rt::nn(hs)->wx = tx - from.x;
      rt::nn(hs)->wy = ty - from.y;
      uNuRules::IonAimSet(n, dragged);
      if (rt::nn(hs)->warp == 0) {
        rt::nn(hs)->warp = w;
      }
      uVPAData::InterdictMoves(*hs);
      uVPAData::ChangeData(uVPAData::Sh, n);
      if (uVPAData::c.distlock != 0) {
        uVPAData::c.distlock = 0;
        uScreen::Clear(uScreen::SMX + 4, uVPAData::c.dll - 1, uScreen::SRX, 479);
      }
      // 4.1.63: the distance mode ends
      uVPA2::DrawMap(uAuxF::Yes);
      uVPAData::c.force = n | uVPAData::LockS;
      uScreen::c.ForceKey = 13;
    } else {
      uVPA2::pv.FldN = 0;
      uVPA2::DrawMap(uAuxF::Yes);
      if (uVPA2::pv.WebPN == 0) {
        if (i < (i16)SwF.size() && SwF[i].known && SwF[i].moveU[1] <= 0) {      // 1.0.23
          const std::string a = SweptBy(i);
          Say(uptcgraph::LightGreen, rt::cat(rt::sv(uVPA2::FieldName(i)), rt::lit(" is gone after this turn: "), rt::SV(a.data(), (i32)a.size())));
        } else if (uVPA2::FieldRange(i) <= 0.0) {              // 1.0.23: THost webs, no point outside
          Say(uptcgraph::Yellow, rt::cat(rt::sv(uVPA2::FieldName(i)), rt::lit(": sweep range 0 on this host - webs are swept from the inside only")));
        } else if (uVPA2::StartField(&from) > 0) {
          Say(uptcgraph::Yellow, rt::cat(rt::lit("The ship stands in "), rt::sv(uVPA2::FieldName(uVPA2::StartField(&from))), rt::lit(" (it sweeps it from there); every course out may hit")));
        } else {
          Say(uptcgraph::Yellow, rt::cat(rt::sv(uVPA2::FieldName(i)), rt::lit(": no sweep point at warp "), rt::sv(uStrF::NStr0(w)), rt::lit(" with a course outside the fields")));
        }
      }
    }
    return WebAltE_r;
  }
};
Bool WebAltE() {
  WebAltE_F f_{};
  return f_.run();
}

// 4.0.28: the map points around a web mine field (centre x,y in map
// coordinates) on which a ship sweeps the web but stands outside the circle
void DrawWebSweetSpots(i16 x, i16 y, i32 units, u8 color) {
  i16 dx;
  i16 dy;
  i16 px;
  i16 py;
  i16 rt_;
  i32 n;
  i32 lim;
  if (units <= 0) {
    return;
  }
  rt_ = rt::trunc_(rt::sqrt_((double)units));
  lim = (i32)(rt_ + 1) * (rt_ + 1);
  for (rt::Up f24(dx, -(rt_ + 1), rt_ + 1); f24.go; f24.next()) {
    n = (i64)units - (i32)dx * dx;
    if (n < 0) {
      dy = 0;
    } else {
      dy = rt::trunc_(rt::sqrt_((double)n));
    }
    do {
      n = (i64)((i32)dx * dx) + (i32)dy * dy;
      if (n >= lim) {
        break;
      }
      if (n > units) {
        if (uScreen::Abs2Scr(x + dx, y + dy, px, py)) {
          uptcgraph::PutPixel(px, py, color);
        }
        if (dy != 0) {
          if (uScreen::Abs2Scr(x + dx, y - dy, px, py)) {
            uptcgraph::PutPixel(px, py, color);
          }
        }
      }
      ++dy;
    } while (true);
  }
}

// 4.0a19: circle with a dash-dot outline, for aged mine fields
void DashDotCircle(i16 x, i16 y, i16 r) {
  i16 x1;
  i16 y1;
  i16 n;
  i16 i;
  i16 k;
  double a;
  double p;
  if (((x < -r || x > uScreen::SMX + r) || y < -r) || y > 479 + r) {
    return;
  }
  // completely outside
  x1 = x - uAuxF::IIF(x < uScreen::SCX, uScreen::SMX, 0);
  y1 = y - uAuxF::IIF(y < 240, 479, 0);
  if ((i32)r * r > (i64)((i32)x1 * x1) + (i32)y1 * y1) {
    return;
  }
  // completely inside
  if (r < 3) {
    uptcgraph::Circle(x, y, r);
    return;
  }
  n = rt::round_(6.283185307179586 * (double)r / 14.0);
  // one dash and one dot every 14 pixels
  if (n < 6) {
    n = 6;
  }
  if (n > 700) {
    n = 700;
  }
  p = rt::fdiv(6.283185307179586, (double)n);
  for (rt::Up f25(i, 0, n - 1); f25.go; f25.next()) {
    a = (double)i * p;
    for (rt::Up f26(k, 0, 3); f26.go; f26.next()) {
      // dash: 55 % of the period
      uptcgraph::Line(x + rt::round_((double)r * rt::cos_(a + p * 0.55 * (double)k / 4.0)), y + rt::round_((double)r * rt::sin_(a + p * 0.55 * (double)k / 4.0)), x + rt::round_((double)r * rt::cos_(a + p * 0.55 * (double)(k + 1) / 4.0)), y + rt::round_((double)r * rt::sin_(a + p * 0.55 * (double)(k + 1) / 4.0)));
    }
    x1 = x + rt::round_((double)r * rt::cos_(a + p * 0.78));
    y1 = y + rt::round_((double)r * rt::sin_(a + p * 0.78));
    // dot
    uptcgraph::Line(x1, y1, x1, y1);
  }
}

void DashDotWCircle(i16 x, i16 y, i16 r) {
  Bool xw;
  Bool yw;
  uVPA2::DashDotCircle(x, y, r);
  if (uScreen::c.MapWrap && uScreen::c.ratioN == 1) {
    xw = x - r < -uScreen::c.x0 || x + r > uScreen::c.MapSSize - uScreen::c.x0;
    yw = y - r < -uScreen::c.y0 || y + r > uScreen::c.MapSSize - uScreen::c.y0;
    if (xw) {
      uVPA2::DashDotCircle(x - uAuxF::Sign(x - r + uScreen::c.x0) * uScreen::c.MapSSize, y, r);
    }
    if (yw) {
      uVPA2::DashDotCircle(x, y - uAuxF::Sign(y - r + uScreen::c.y0) * uScreen::c.MapSSize, r);
    }
    if (xw && yw) {
      uVPA2::DashDotCircle(x - uAuxF::Sign(x - r + uScreen::c.x0) * uScreen::c.MapSSize, y - uAuxF::Sign(y - r + uScreen::c.y0) * uScreen::c.MapSSize, r);
    }
  }
}

void DrawXCircle(i16 x, i16 y, i16 r) {
  i16 x0;
  i16 y0;
  i16 x1;
  i16 y1;
  i16 i;
  i16 w;
  i16 f;
  if (((x < -r || x > uScreen::SMX + r) || y < -r) || y > 479 + r) {
    return;
  }
  // completely outside
  x1 = x - uAuxF::IIF(x < uScreen::SCX, uScreen::SMX, 0);
  y1 = y - uAuxF::IIF(y < 240, 479, 0);
  if ((i32)r * r > (i64)((i32)x1 * x1) + (i32)y1 * y1) {
    return;
  }
  // completely inside
  if (r < 1) {
    return;
  }
  if (r > 50) {
    f = 9;
  } else {
    f = 18;
  }
  x0 = x + r;
  y0 = y;
  w = 0;
  while (w < 360) {
    w = w + f;
    if (w > 360) {
      w = 360;
    }
    x1 = x + rt::round_((double)r * rt::cos_((double)w * 3.141592653589793 / 180.0));
    y1 = y + rt::round_((double)r * rt::sin_((double)w * 3.141592653589793 / 180.0));
    uptcgraph::Line(x0, y0, x1, y1);
    x0 = x1;
    y0 = y1;
  }
}

void DrawWXCircle(i16 x, i16 y, i16 r) {
  Bool xw;
  Bool yw;
  uVPA2::DrawXCircle(x, y, r);
  if (uScreen::c.MapWrap && uScreen::c.ratioN == 1) {
    xw = x - r < -uScreen::c.x0 || x + r > uScreen::c.MapSSize - uScreen::c.x0;
    yw = y - r < -uScreen::c.y0 || y + r > uScreen::c.MapSSize - uScreen::c.y0;
    if (xw) {
      uVPA2::DrawXCircle(x - uAuxF::Sign(x - r + uScreen::c.x0) * uScreen::c.MapSSize, y, r);
    }
    if (yw) {
      uVPA2::DrawXCircle(x, y - uAuxF::Sign(y - r + uScreen::c.y0) * uScreen::c.MapSSize, r);
    }
    if (xw && yw) {
      uVPA2::DrawXCircle(x - uAuxF::Sign(x - r + uScreen::c.x0) * uScreen::c.MapSSize, y - uAuxF::Sign(y - r + uScreen::c.y0) * uScreen::c.MapSSize, r);
    }
  }
}

void HatchCircle(i16 x, i16 y, i16 radius, i16 nul) {
  i16 lineSpacing;
  i16 halfLineSpacing;
  lineSpacing = radius / 2;
  halfLineSpacing = rt::round_((double)lineSpacing / 3.141592653589793) - 1;
  uptcgraph::Line(x - radius, y, x + radius, y);
  uptcgraph::Line(x, y - radius, x, y + radius);
  uptcgraph::Line(x - radius + halfLineSpacing, y - lineSpacing, x + radius - halfLineSpacing, y - lineSpacing);
  uptcgraph::Line(x - radius + halfLineSpacing, y + lineSpacing, x + radius - halfLineSpacing, y + lineSpacing);
  uptcgraph::Line(x - lineSpacing, y - radius + halfLineSpacing, x - lineSpacing, y + radius - halfLineSpacing);
  uptcgraph::Line(x + lineSpacing, y - radius + halfLineSpacing, x + lineSpacing, y + radius - halfLineSpacing);
}

void HatchWCircle(i16 x, i16 y, i16 r, i16 lineSpacing) {
  Bool xw;
  Bool yw;
  uVPA2::HatchCircle(x, y, r, lineSpacing);
  if (uScreen::c.MapWrap && uScreen::c.ratioN == 1) {
    xw = x - r < -uScreen::c.x0 || x + r > uScreen::c.MapSSize - uScreen::c.x0;
    yw = y - r < -uScreen::c.y0 || y + r > uScreen::c.MapSSize - uScreen::c.y0;
    if (xw) {
      uVPA2::HatchCircle(x - uAuxF::Sign(x - r + uScreen::c.x0) * uScreen::c.MapSSize, y, r, lineSpacing);
    }
    if (yw) {
      uVPA2::HatchCircle(x, y - uAuxF::Sign(y - r + uScreen::c.y0) * uScreen::c.MapSSize, r, lineSpacing);
    }
    if (xw && yw) {
      uVPA2::HatchCircle(x - uAuxF::Sign(x - r + uScreen::c.x0) * uScreen::c.MapSSize, y - uAuxF::Sign(y - r + uScreen::c.y0) * uScreen::c.MapSSize, r, lineSpacing);
    }
  }
}

void DrawFlyPath(uVPAData::SRec* h, i16 sx1, i16 sy1, i16 heading, i16 warp, i16 wx, i16 wy, u8 c_, Bool& DrawChunnel) {
  i16 sx2;
  i16 sy2;
  i16 i;
  i16 xx;
  i16 yy;
  i16 fc;
  i16 fa;
  uVPAData::SRec* fh;
  uVPAData::SRec* fh1;
  Bool if1;
  float hk;
  i16 _fuel;
  i16 _eta;
  DrawChunnel = false;
  sx2 = sx1;
  sy2 = sy1;
  if (heading == -2) {
    if ((wx | wy) != 0) {
      sx2 += rt::idiv((i32)wx * uScreen::v.ratio2, uScreen::v.ratio1);
      sy2 -= rt::idiv((i32)wy * uScreen::v.ratio2, uScreen::v.ratio1);
    }
    uVPAData::CalcMovement(h, uVPAData::StdTowPtr((*rt::nn(h))), _fuel, _eta);
    if (uVPAData::c.Chunnel && uVPAData::v.chuns && uVPAData::c.ltype == uVPAData::LockS && _eta <= 1) {
      // check for chunnel
      xx = rt::nn(h)->x;
      yy = rt::nn(h)->y;
      if (warp > 0) {
        xx += wx;
        yy += wy;
      }
      if (warp > 1) {
        uVPAData::Location(xx, yy);
        xx = uVPAData::v.LocationX;
        yy = uVPAData::v.LocationY;
      }
      if (uVPAData::UnderTow(rt::nn(h)->ship_id) != 0) {
        xx = 999;
      }
      // Ship may be towed away
      if1 = (((rt::nn(h)->warp == 0 || uVPAData::ShipIsCloaking(rt::nn(h)->owner, rt::nn(h)->mission)) || rt::nn(h)->fuel == 0) || rt::nn(h)->fuel == _fuel) || (uVPAData::c.PHOST && uVPAData::c.AllowAlliedChunneling);
      for (rt::Up f27(i, 1, uVPACC::NUM_SHIPS); f27.go; f27.next()) {
        // Can chunnel from
        fh = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
        {
          auto& w14 = (*rt::nn(fh));
          if (fh != nullptr && w14.when == uVPAData::v.turn && w14.x == xx && w14.y == yy && w14.warp == 0 && w14.fuel >= uVPAData::ChunnelMinFuel() && w14.damage < uVPAData::c.DamageLevelForChunnelFail && uVPAData::IsShipFunc3((*rt::nn(fh)), uHullfunc::SPC_Chunneling, uHullfunc::SPC_ChunnelOthers, uAuxF::IIF(i == rt::nn(h)->ship_id, uHullfunc::SPC_ChunnelSelf, -1)) && uVPAData::UnderTow(i) == 0 && w14.mission != uVPAData::c.ExtMissionsStartAt + 18 && ((w14.owner == rt::nn(h)->owner || rt::cmp(rt::sv(rt::nn(h)->fcode), rt::sv(w14.fcode)) == 0) || if1)) {
            rt::val(rt::sv(w14.fcode), fc, fa);
            if (fa == 0 && fc > 0 && fc <= uVPACC::NUM_SHIPS) {
              // FC set on target?
              fh1 = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[fc];
              // When fuel>0 we are sure that RST with this ship was loaded,
              // so it is an ally to player.
              {
                auto& w15 = (*rt::nn(fh1));
                // can chunnel to target fh1?
                if (fh1 != nullptr && w15.when == uVPAData::v.turn && w15.warp == 0 && w15.fuel > 0 && uVPAData::ChunnelOwnerOK(rt::nn(fh)->owner, w15.owner) && w15.damage < uVPAData::c.DamageLevelForChunnelFail && uVPAData::IsShipFunc3((*rt::nn(fh1)), uHullfunc::SPC_Chunneling, uHullfunc::SPC_ChunnelTarget, -1) && uVPAData::UnderTow(fc) == 0 && uVPAData::ChunnelDistOK(uVPAData::Distance2(xx, yy, w15.x, w15.y), fh)) {
                  uptcgraph::SetColor(uAuxF::IIF(uScreen::c.showT, uVPAData::v.DScolorO ^ uVPAData::v.DScolorR, uVPAData::v.DScolorO));
                  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
                  uScreen::Abs2Scr(xx, yy, xx, yy);
                  uScreen::Abs2Scr(w15.x, w15.y, fc, fa);
                  uVPA2::DrawWLine(xx, yy, fc, fa, uAuxF::Yes);
                  DrawChunnel = true;
                  break;
                }
              }
            }
          }
        }
      }
      // Chunnel to Ship impemented 26.2.11 by Quapla sfplanets@gmx.de
      if (uVPAData::IsShipFunc3((*rt::nn(h)), uHullfunc::SPC_Chunneling, uHullfunc::SPC_ChunnelTarget, -1)) {
        // Ship can chunnel-to?
        {
          auto& w16 = (*rt::nn(h));
          if (w16.when == uVPAData::v.turn && w16.warp == 0 && w16.fuel > 0 && uVPAData::UnderTow(w16.ship_id) == 0) {
            xx = rt::nn(h)->x;
            yy = rt::nn(h)->y;
            uScreen::Abs2Scr(xx, yy, xx, yy);
            // Set screen position of destination
            for (rt::Up f28(i, 1, uVPACC::NUM_SHIPS); f28.go; f28.next()) {
              fh = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
              if (fh != nullptr) {
                {
                  auto& w17 = (*rt::nn(fh));
                  rt::val(rt::sv(w17.fcode), fc, fa);
                  if (rt::nn(h)->ship_id == fc && w17.when == uVPAData::v.turn && w17.warp == 0 && w17.fuel >= uVPAData::ChunnelMinFuel() && w17.damage < uVPAData::c.DamageLevelForChunnelFail && uVPAData::IsShipFunc3((*rt::nn(fh)), uHullfunc::SPC_Chunneling, uHullfunc::SPC_ChunnelSelf, -1) && w17.mission != uVPAData::c.ExtMissionsStartAt + 18 && uVPAData::UnderTow(i) == 0 && uVPAData::ChunnelDistOK(uVPAData::Distance2(rt::nn(h)->x, rt::nn(h)->y, w17.x, w17.y), fh) && uVPAData::ChunnelOwnerOK(w17.owner, rt::nn(h)->owner) && (rt::nn(h)->damage < uVPAData::c.DamageLevelForChunnelFail || uVPAData::v.Addon.NU)) {
                    // 4.1.73
                    // fh chunnels to h
                    uptcgraph::SetColor(uAuxF::IIF(uScreen::c.showT, uVPAData::v.DScolorO ^ uVPAData::v.DScolorR, uVPAData::v.DScolorO));
                    uptcgraph::SetLineStyle(uptcgraph::DottedLn, 0, uptcgraph::NormWidth);
                    uScreen::Abs2Scr(rt::nn(fh)->x, rt::nn(fh)->y, fc, fa);
                    // Set screen position of origin
                    uVPA2::DrawWLine(xx, yy, fc, fa, uAuxF::Yes);
                    DrawChunnel = true;
                  }
                }
              }
            }
          }
        }
      }
    }
    // Hyperjump implemented by Quapla
    if (uVPAData::IsShipFunc((*rt::nn(h)), uVPAData::hfHyperDrive)) {
      // Ship can HYP?
      {
        auto& w18 = (*rt::nn(h));
        if (w18.warp > 0 && uVPAData::FCEq(w18.fcode, rt::lit("HYP")) && w18.fuel >= 50) {
          // Ships does Jump
          uptcgraph::SetColor(uAuxF::IIF(uScreen::c.showT, uVPAData::v.DScolorO ^ uVPAData::v.DScolorR, uVPAData::v.DScolorO));
          if (uVPAData::Distance(0, 0, w18.wx, w18.wy) >= 340 && uVPAData::Distance(0, 0, w18.wx, w18.wy) <= 360) {
            uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
          } else {
            uptcgraph::SetLineStyle(uptcgraph::DottedLn, 0, uptcgraph::NormWidth);
          }
          uVPA2::DrawWLine(sx1, sy1, sx2, sy2, uAuxF::Yes);
          DrawChunnel = true;
        } else if (uVPAData::v.Addon.Unity && w18.warp > 0 && uVPAData::FCEq(w18.fcode, rt::lit("AHP")) && w18.fuel >= 60) {
          // Ships does Jump
          uptcgraph::SetColor(uAuxF::IIF(uScreen::c.showT, uVPAData::v.DScolorO ^ uVPAData::v.DScolorR, uVPAData::v.DScolorO));
          if (uVPAData::Distance(0, 0, w18.wx, w18.wy) >= 690 && uVPAData::Distance(0, 0, w18.wx, w18.wy) <= 710) {
            uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
          } else {
            uptcgraph::SetLineStyle(uptcgraph::DottedLn, 0, uptcgraph::NormWidth);
          }
          uVPA2::DrawWLine(sx1, sy1, sx2, sy2, uAuxF::Yes);
          DrawChunnel = true;
        }
      }
    }
  } else if (warp > 0) {
    hk = (float)rt::fdiv((double)((i64)(i32)(warp * warp) * uScreen::v.ratio2), (double)uScreen::v.ratio1);
    if (h != nullptr) {
      if (uVPAData::IsShipFunc((*rt::nn(h)), uVPAData::hfGravitonic)) {
        hk = hk * 2.0f;
      }
    }
    sx2 += rt::round_((double)hk * rt::sin_((double)heading * 3.141592653589793 / 180.0));
    sy2 -= rt::round_((double)hk * rt::cos_((double)heading * 3.141592653589793 / 180.0));
  }
  if (sx2 != sx1 || sy2 != sy1) {
    uptcgraph::SetColor(c_);
    if (warp > 0) {
      uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    } else {
      uptcgraph::SetLineStyle(uptcgraph::DottedLn, 0, uptcgraph::NormWidth);
    }
    uVPA2::DrawWLine(sx1, sy1, sx2, sy2, uAuxF::No);
  }
}

// GodPlanets 1.0.13: own interdictor selected: rings round the foreign ships its field can reach at most.  Red =
// held, yellow = would be held (field off, or another warp), grey = too heavy.  Drawn XOR with the course
struct IntRing { i16 x, y; u8 col; i16 r; };                // r: a dashed one = the field that is not on
static std::vector<IntRing> IntRings;
static void XorRings() {
  uptcgraph::ViewPortType vp;
  uptcgraph::GetViewSettings(vp);
  uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
  uptcgraph::SetWriteMode(uptcgraph::XORPut);
  for (const IntRing& a : IntRings) {
    uptcgraph::SetColor(a.col);
    uptcgraph::SetLineStyle(a.r > 0 ? uptcgraph::DashedLn : uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uVPA2::DrawXCircle(a.x, a.y, a.r > 0 ? a.r : 8);
  }
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
  uptcgraph::SetWriteMode(uptcgraph::NormalPut);
  uptcgraph::SetViewPort(vp.x1, vp.y1, vp.x2, vp.y2, vp.Clip);
}
void InterdictRings(Bool on) {
  if (!IntRings.empty()) {
    uScreen::MouseOff();
    XorRings();
    uScreen::MouseOn();
  }
  IntRings.clear();
  if (!on || !uVPAData::v.Addon.NU || uVPAData::c.ltype != uVPAData::LockS) {
    return;
  }
  const i16 id = uVPAData::c.lock & uVPAData::LockLo;
  const uVPAData::SRec* h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[id];
  if (h == nullptr || h->owner != uVPAData::v.player || !uNuGame::NuHullInterdictor(h->hull)) {
    return;
  }
  const Bool active = uVPAData::InterdictStands(*h);
  for (const uVPAData::InterdictShip& a : uVPAData::InterdictShips(id, h->warp)) {
    if (a.age > 0) {
      continue;
    }
    IntRing q{};
    uScreen::Abs2Scr(rt::nn(uVPAData::v.TTurn->data->ship[a.id])->x, rt::nn(uVPAData::v.TTurn->data->ship[a.id])->y, q.x, q.y);
    q.col = a.best == 0 ? uptcgraph::DarkGray : a.held && active ? uptcgraph::LightRed : uptcgraph::Yellow;
    if (std::none_of(IntRings.begin(), IntRings.end(), [&](const IntRing& b) { return b.x == q.x && b.y == q.y; })) {
      IntRings.push_back(q);
    }
  }
  i32 r, st;
  uVPAData::InterdictCatch(id, h->warp, r, st);
  if (!active && r > 0) {
    IntRing q{};
    uScreen::Abs2Scr(h->x, h->y, q.x, q.y);
    q.col = uptcgraph::Yellow;
    q.r = rt::idiv((i64)r * uScreen::v.ratio2, uScreen::v.ratio1);
    IntRings.push_back(q);
  }
  uScreen::MouseOff();
  XorRings();
  uScreen::MouseOn();
}

struct DrawPath_F {
  i16 x;
  i16 y;
  i16 px1;
  i16 py1;
  i16 px2;
  i16 py2;
  i16 wx;
  i16 wy;
  i16 heading;
  i16 warp;
  i16 sx1;
  i16 sy1;
  i16 sx2;
  i16 sy2;
  u8 p1;
  u8 p2;
  Bool mdr;
  Bool DrawChunnel;
  uptcgraph::ViewPortType vp;
  uVPAData::SRec* h;
  uVPAData::IRec* is;
  uVPAData::URec* u;
  Bool NearBy(i16 x1, i16 y1, i16 x2, i16 y2) {
    Bool NearBy_r;
    NearBy_r = rt::abs64(x1 - x2) <= 3 && rt::abs64(y1 - y2) <= 3;
    return NearBy_r;
  }
  // the last way of a ship that flew through mines of others: that part thick and red, counted from the start or (Alt-M) from
  // the arrival.  Where it ends is the edge of the field.  Idea: At0mix; after VPA-Linux e590072
  // (Pablo Romano, promano)
  Bool MinePath() {
    const uVPAData::PassageRec* p = uVPAData::FindPassage(uVPAData::v.TTurn, uVPAData::c.lock & uVPAData::LockLo);
    if (p == nullptr) {
      return false;
    }
    const i32 size = uScreen::c.MapSize;
    i32 dx = x - px1, dy = y - py1;
    if (uScreen::c.MapWrap) {
      dx -= std::abs(dx) > size / 2 ? size * (dx > 0 ? 1 : -1) : 0;
      dy -= std::abs(dy) > size / 2 ? size * (dy > 0 ? 1 : -1) : 0;
    }
    const double d = std::hypot((double)dx, (double)dy);
    if (d < 1) {
      return false;
    }
    const double part = p->ly > d - 1 ? 1.0 : p->ly / d;
    i16 xs, ys, xe, ye;
    uScreen::Abs2Scr(x - dx, y - dy, xs, ys);
    uScreen::Abs2Scr(x, y, xe, ye);
    const i16 ax = p->fromend != 0 ? xe : xs, ay = p->fromend != 0 ? ye : ys, bx = p->fromend != 0 ? xs : xe, by = p->fromend != 0 ? ys : ye;
    const i16 mx = ax + (i16)std::lround((bx - ax) * part), my = ay + (i16)std::lround((by - ay) * part);
    if (part < 1) {
      uptcgraph::SetLineStyle(uptcgraph::UserBitLn, 26214, uptcgraph::NormWidth);
      uVPA2::DrawWLine(mx, my, bx, by, uAuxF::No);
    }
    // on the map already (1.0.50): a second line would wipe it out
    const auto& tr = uMessages::MineTraces();
    if (!uScreen::c.showM || std::none_of(tr.begin(), tr.end(), [&](const uMessages::MineTrace& m) { return m.sid == p->sid; })) {
      uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::ThickWidth);
      uptcgraph::SetColor(uptcgraph::LightRed);
      uVPA2::DrawWLine(ax, ay, mx, my, uAuxF::No);
    }
    uptcgraph::SetColor(uVPAData::v.DScolorT);
    uScreen::Abs2Scr(px1, py1, sx1, sy1);
    return true;
  }
  void run() {
    if (uVPAData::c.ltype != uVPAData::LockS && uVPAData::c.ltype != uVPAData::LockI) {
      return;
    }
    mdr = uScreen::c.mdraw;
    uScreen::MouseOff();
    uptcgraph::SetWriteMode(uVPAData::v.DSwm);
    uptcgraph::GetViewSettings(vp);
    uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
    do {
      // try
      if (uVPAData::c.ltype == uVPAData::LockS) {
        h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[uVPAData::c.lock & uVPAData::LockLo];
        if (h == nullptr) {
          break;
        }
        x = rt::nn(h)->x;
        y = rt::nn(h)->y;
        px1 = rt::nn(h)->px1;
        py1 = rt::nn(h)->py1;
        px2 = rt::nn(h)->px2;
        py2 = rt::nn(h)->py2;
        wx = rt::nn(h)->wx;
        wy = rt::nn(h)->wy;
        heading = uAuxF::IIF(rt::nn(h)->mission == -1, rt::nn(h)->enemy, -2);
        warp = rt::nn(h)->warp;
      } else if (uVPAData::c.ltype == uVPAData::LockI) {
        is = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ion[uVPAData::c.lock & uVPAData::LockLo];
        if (is == nullptr) {
          break;
        }
        x = rt::nn(is)->x;
        y = rt::nn(is)->y;
        px1 = rt::nn(is)->px1;
        py1 = rt::nn(is)->py1;
        px2 = rt::nn(is)->px2;
        py2 = rt::nn(is)->py2;
        wx = -1;
        wy = -1;
        heading = rt::nn(is)->heading;
        warp = rt::nn(is)->warp;
        h = nullptr;
      } else if (uVPAData::c.ltype == uVPAData::LockU) {
        u = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ufo[uVPAData::c.lock & uVPAData::LockLo];
        if (u == nullptr) {
          break;
        }
        x = rt::nn(u)->x;
        y = rt::nn(u)->y;
        px1 = rt::nn(u)->px1;
        py1 = rt::nn(u)->py1;
        px2 = rt::nn(u)->px2;
        py2 = rt::nn(u)->py2;
        wx = -1;
        wy = -1;
        heading = rt::nn(u)->heading;
        warp = rt::nn(u)->warp;
        h = nullptr;
      }
      uScreen::Abs2Scr(x, y, sx1, sy1);
      DrawChunnel = false;
      uVPAData::SRec aimed;                                // 1.0.25: aimed against a storm: the course begins where the drag ends
      if (uVPAData::TIonDrag d; uVPAData::c.ltype == uVPAData::LockS && uNuRules::IonAimed(uVPAData::c.lock & uVPAData::LockLo, d)) {
        aimed = *h;
        aimed.x += d.dx;
        aimed.y += d.dy;
        i16 ax, ay;
        uScreen::Abs2Scr(aimed.x, aimed.y, ax, ay);
        uVPA2::DrawFlyPath(&aimed, ax, ay, heading, warp, wx, wy, uAuxF::IIF(uScreen::c.showT, 8, uVPAData::v.DScolorR), DrawChunnel);
      } else if (heading != -1) {
        uVPA2::DrawFlyPath(h, sx1, sy1, heading, warp, wx, wy, uAuxF::IIF(uScreen::c.showT, 8, uVPAData::v.DScolorR), DrawChunnel);
      }
      if (uVPAData::c.ltype == uVPAData::LockS) {
        sx2 = uVPAData::UnderTow(uVPAData::c.lock & uVPAData::LockLo);
        if (sx2 != 0 && (rt::nn(h)->mission != 7 || (uVPAData::c.lock & uVPAData::LockLo) > sx2)) {
          h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[sx2];
          // h is changed !!!
          if (!DrawChunnel) {
            uVPA2::DrawFlyPath(h, sx1, sy1, -2, rt::nn(h)->warp, rt::nn(h)->wx, rt::nn(h)->wy, uAuxF::IIF(uScreen::c.showT, uVPAData::v.DScolorO ^ uVPAData::v.DScolorR, uVPAData::v.DScolorO), DrawChunnel);
          }
        }
      }
      uptcgraph::SetColor(uAuxF::IIF(uScreen::c.showT, 8, uVPAData::v.DScolorT));
      if (uVPAData::c.ltype == uVPAData::LockS && px1 != -1 && !uScreen::c.showT && MinePath()) {      // 1.0.31
        // drawn
      } else if (px1 != -1 && !NearBy(x + wx, y + wy, px1, py1)) {
        uptcgraph::SetLineStyle(uptcgraph::UserBitLn, 26214, uptcgraph::NormWidth);
        uScreen::Abs2Scr(px1, py1, sx2, sy2);
        if (px1 != x + wx || py1 != y + wy) {
          uVPA2::DrawWLine(sx1, sy1, sx2, sy2, uAuxF::Yes);
        }
        sx1 = sx2;
        sy1 = sy2;
      }
      if (px2 != -1 && (px2 != x || py2 != y) && !NearBy(x + wx, y + wy, px2, py2)) {
        uptcgraph::SetLineStyle(uptcgraph::UserBitLn, 34952, uptcgraph::NormWidth);
        uScreen::Abs2Scr(px2, py2, sx2, sy2);
        uVPA2::DrawWLine(sx1, sy1, sx2, sy2, uAuxF::Yes);
      }
      if (i16 qx, qy; uVPAData::c.ltype == uVPAData::LockS && uSimul::PlanTarget(uVPAData::c.lock & uVPAData::LockLo, qx, qy)) {      // 1.0.52
        uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
        uptcgraph::SetColor(uptcgraph::LightCyan);
        uScreen::Abs2Scr(x, y, sx1, sy1);
        uScreen::Abs2Scr(qx, qy, sx2, sy2);
        uVPA2::DrawWLine(sx1, sy1, sx2, sy2, uAuxF::Yes);
      }
    } while (!true);
    // finally
    uptcgraph::SetViewPort(vp.x1, vp.y1, vp.x2, vp.y2, vp.Clip);
    uptcgraph::SetWriteMode(uptcgraph::NormalPut);
    if (mdr) {
      uScreen::MouseOn();
    }
    uVPAData::c.DSdrawn = !uVPAData::c.DSdrawn;
    InterdictRings(uVPAData::c.DSdrawn);
  }
};
void DrawPath() {
  DrawPath_F f_{};
  f_.run();
}

void DrawShipRange() {
  uptcgraph::ViewPortType vp;
  i16 xx;
  i16 yy;
  i16 i2;
  i16 ee;
  i16 ww;
  i16 ff;
  i16 mm;
  i16 n1;
  uVPAData::SRec* h1;
  return;
  // DrawShipRange formulas totally wrong!
  {
    auto& w19 = (*rt::nn(uVPAData::v.lship));
    if ((uVPAData::c.ltype != uVPAData::LockS || w19.hull <= 0) || w19.mass <= 0) {
      return;
    }
    uScreen::MouseOff();
    uptcgraph::GetViewSettings(vp);
    uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::SetWriteMode(uptcgraph::XORPut);
    if (!uVPAData::c.SRdrawn) {
      ee = uAuxF::IIF(w19.El > 0, w19.El, 9);
      ww = uAuxF::IIF(w19.El > 0, uAuxF::IIF(w19.warp == 0, uVPAData::GetOptimalWarp(uVPAData::v.lship), w19.warp), 9);
      ff = uAuxF::IIF(w19.fuel == -1, w19.mass - uVPAData::v.Hulls[w19.hull].mass, w19.fuel);
      mm = w19.mass;
      n1 = uAuxF::IIF(w19.mission == 7, w19.tow_ship, 0);
      if (n1 != -1 && n1 != 0) {
        // tow
        h1 = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[n1];
        if (h1 != nullptr) {
          if (rt::nn(h1)->mass != -1) {
            mm = mm + rt::nn(h1)->mass;
          }
        }
      }
      i2 = ww * ww;
      if (uVPAData::IsShipFunc((*rt::nn(uVPAData::v.lship)), uVPAData::hfGravitonic)) {
        i2 = i2 * 2;
      }
      uVPAData::v.SRradius = rt::round_(rt::fdiv(rt::ln_(rt::fdiv((double)ff, (double)mm)), rt::ln_(1.0 - (double)uVPAData::v.Engines[ee].burn[ww] / 100000.0)) * (double)i2);
    }
    uScreen::Abs2Scr(w19.x, w19.y, xx, yy);
    uVPA2::DrawWXCircle(xx, yy, rt::idiv((i32)uVPAData::v.SRradius * uScreen::v.ratio2, uScreen::v.ratio1));
    uptcgraph::SetWriteMode(uptcgraph::NormalPut);
    uptcgraph::SetViewPort(vp.x1, vp.y1, vp.x2, vp.y2, vp.Clip);
    uScreen::MouseOn();
  }
  uVPAData::c.SRdrawn = !uVPAData::c.SRdrawn;
}

i16 MarkOffsetX(uVPAData::MarkType t) {
  i16 MarkOffsetX_r;
  MarkOffsetX_r = 0;
  if (((t == uVPAData::mrkFlag || t == uVPAData::mrkFlag1) || t == uVPAData::mrkFlag2) || t == uVPAData::mrkFlag3) {
    MarkOffsetX_r = -1;
  }
  return MarkOffsetX_r;
}

i16 MarkOffsetY(uVPAData::MarkType t) {
  i16 MarkOffsetY_r;
  MarkOffsetY_r = 0;
  if ((((((((((t == uVPAData::mrkFlag || t == uVPAData::mrkGrave) || t == uVPAData::mrkCactus) || t == uVPAData::mrkFlag1) || t == uVPAData::mrkFlag2) || t == uVPAData::mrkFlag3) || t == uVPAData::mrkNe) || t == uVPAData::mrkTr) || t == uVPAData::mrkDu) || t == uVPAData::mrkMo) || t == uVPAData::mrkSkull) {
    MarkOffsetY_r = 3;
  }
  return MarkOffsetY_r;
}

void DrawMark(i16 x, i16 y, u8 c_, uVPAData::MarkType t) {
  if (t == uVPAData::mrkDLine) {
    uptcgraph::SetLineStyle(uptcgraph::UserBitLn, 23387, uptcgraph::NormWidth);
  } else {
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
  }
  uptcgraph::SetWriteMode(uptcgraph::NormalPut);
  uptcgraph::SetColor(c_);
  switch (t) {
  case uVPAData::mrkFlag: {
    uptcgraph::Line(x, y, x, y - 7);
    uptcgraph::Line(x, y - 6, x + 3, y - 5);
    uptcgraph::Line(x + 3, y - 5, x, y - 4);
    break;
  }
  case uVPAData::mrkCircle: {
    uptcgraph::Circle(x, y, 2);
    break;
  }
  // not DrawCircle! they can be on the right screen
  case uVPAData::mrkCross: {
    uptcgraph::Line(x - 2, y - 2, x + 2, y + 2);
    uptcgraph::Line(x - 2, y + 2, x + 2, y - 2);
    break;
  }
  case uVPAData::mrkSquare: {
    uptcgraph::Rectangle(x - 2, y - 2, x + 2, y + 2);
    break;
  }
  case uVPAData::mrkRhombe: {
    uptcgraph::Line(x - 2, y, x, y - 2);
    uptcgraph::Line(x, y - 2, x + 2, y);
    uptcgraph::Line(x + 2, y, x, y + 2);
    uptcgraph::Line(x, y + 2, x - 2, y);
    break;
  }
  case uVPAData::mrkPoint: {
    uptcgraph::PutPixel(x, y, c_);
    break;
  }
  case uVPAData::mrkRCircle: {
    uptcgraph::Circle(x, y, 3);
    break;
  }
  // not DrawCircle! they can be on the right screen
  case uVPAData::mrkLine: case uVPAData::mrkDLine: {
    uptcgraph::Line(x - 3, y - 3, x + 3, y + 3);
    break;
  }
  case uVPAData::mrkGrave: {
    uptcgraph::Line(x, y, x, y - 6);
    uptcgraph::Line(x - 2, y - 5, x + 2, y - 5);
    uptcgraph::Line(x - 1, y - 1, x + 1, y - 2);
    break;
  }
  case uVPAData::mrkCactus: {
    uptcgraph::Line(x, y, x, y - 6);
    uptcgraph::Line(x - 2, y - 4, x - 2, y - 5);
    uptcgraph::Line(x - 1, y - 3, x + 1, y - 2);
    uptcgraph::Line(x + 2, y - 3, x + 2, y - 5);
    break;
  }
  case uVPAData::mrkFlag1: {
    uptcgraph::Line(x, y, x, y - 7);
    uptcgraph::Line(x, y - 7, x + 4, y - 7);
    uptcgraph::Line(x + 4, y - 7, x + 4, y - 4);
    uptcgraph::Line(x + 4, y - 4, x, y - 4);
    break;
  }
  case uVPAData::mrkFlag2: {
    uptcgraph::Line(x, y, x, y - 7);
    uptcgraph::Line(x, y - 7, x + 3, y - 7);
    uptcgraph::Line(x, y - 6, x + 3, y - 6);
    uptcgraph::Line(x, y - 5, x + 3, y - 5);
    uptcgraph::Line(x, y - 4, x + 3, y - 4);
    break;
  }
  case uVPAData::mrkFlag3: {
    uptcgraph::Line(x, y, x, y - 8);
    uptcgraph::Line(x, y - 8, x + 4, y - 8);
    uptcgraph::Line(x, y - 4, x + 4, y - 4);
    uptcgraph::Line(x, y - 7, x + 3, y - 7);
    uptcgraph::Line(x, y - 5, x + 3, y - 5);
    uptcgraph::Line(x, y - 6, x + 2, y - 6);
    break;
  }
  case uVPAData::mrkArrow1: {
    uptcgraph::Line(x, y - 2, x, y + 3);
    uptcgraph::Line(x, y - 4, x + 2, y - 2);
    uptcgraph::Line(x, y - 4, x - 2, y - 2);
    break;
  }
  case uVPAData::mrkArrow2: {
    uptcgraph::Line(x - 3, y + 3, x + 1, y - 1);
    uptcgraph::Line(x + 3, y - 3, x, y - 3);
    uptcgraph::Line(x + 3, y - 3, x + 3, y);
    break;
  }
  case uVPAData::mrkArrow3: {
    uptcgraph::Line(x - 3, y, x + 1, y);
    uptcgraph::Line(x + 3, y, x + 1, y - 2);
    uptcgraph::Line(x + 3, y, x + 1, y + 2);
    break;
  }
  case uVPAData::mrkArrow4: {
    uptcgraph::Line(x + 1, y + 1, x - 3, y - 3);
    uptcgraph::Line(x + 3, y + 3, x, y + 3);
    uptcgraph::Line(x + 3, y + 3, x + 3, y);
    break;
  }
  case uVPAData::mrkArrow5: {
    uptcgraph::Line(x, y - 3, x, y + 2);
    uptcgraph::Line(x, y + 4, x + 2, y + 2);
    uptcgraph::Line(x, y + 4, x - 2, y + 2);
    break;
  }
  case uVPAData::mrkArrow6: {
    uptcgraph::Line(x + 3, y - 3, x - 1, y + 1);
    uptcgraph::Line(x - 3, y + 3, x, y + 3);
    uptcgraph::Line(x - 3, y + 3, x - 3, y);
    break;
  }
  case uVPAData::mrkArrow7: {
    uptcgraph::Line(x - 1, y, x + 3, y);
    uptcgraph::Line(x - 3, y, x - 1, y - 2);
    uptcgraph::Line(x - 3, y, x - 1, y + 2);
    break;
  }
  case uVPAData::mrkArrow8: {
    uptcgraph::Line(x + 3, y + 3, x - 1, y - 1);
    uptcgraph::Line(x - 3, y - 3, x, y - 3);
    uptcgraph::Line(x - 3, y - 3, x - 3, y);
    break;
  }
  case uVPAData::mrkNe: {
    uptcgraph::Line(x - 3, y, x - 3, y - 6);
    uptcgraph::Line(x - 2, y - 2, x - 2, y - 4);
    uptcgraph::Line(x - 1, y, x - 1, y - 6);
    uptcgraph::Line(x + 3, y - 2, x + 3, y - 3);
    uptcgraph::PutPixel(x + 2, y, c_);
    uptcgraph::PutPixel(x + 2, y - 4, c_);
    uptcgraph::Line(x + 1, y - 1, x + 1, y - 3);
    break;
  }
  case uVPAData::mrkTr: {
    uptcgraph::Line(x - 3, y - 6, x - 1, y - 6);
    uptcgraph::Line(x - 2, y, x - 2, y - 6);
    uptcgraph::Line(x, y, x, y - 3);
    uptcgraph::Line(x + 1, y - 4, x + 2, y - 4);
    break;
  }
  case uVPAData::mrkDu: {
    uptcgraph::Line(x - 3, y, x - 3, y - 5);
    uptcgraph::Line(x - 1, y - 1, x - 1, y - 5);
    uptcgraph::Line(x - 3, y - 6, x - 2, y - 6);
    uptcgraph::Line(x - 3, y, x - 2, y);
    uptcgraph::Line(x + 1, y - 1, x + 1, y - 4);
    uptcgraph::Line(x + 3, y - 1, x + 3, y - 4);
    uptcgraph::Line(x + 1, y, x + 2, y);
    break;
  }
  case uVPAData::mrkMo: {
    uptcgraph::Line(x - 3, y, x - 3, y - 6);
    uptcgraph::Line(x - 1, y, x - 1, y - 6);
    uptcgraph::Line(x - 2, y - 4, x - 2, y - 5);
    uptcgraph::Line(x + 3, y - 1, x + 3, y - 3);
    uptcgraph::PutPixel(x + 2, y, c_);
    uptcgraph::PutPixel(x + 2, y - 4, c_);
    uptcgraph::Line(x + 1, y - 1, x + 1, y - 3);
    break;
  }
  case uVPAData::mrkSkull: {
    uptcgraph::Line(x - 2, y - 7, x + 2, y - 7);
    uptcgraph::Line(x - 3, y - 3, x - 3, y - 6);
    uptcgraph::Line(x + 3, y - 3, x + 3, y - 6);
    uptcgraph::PutPixel(x - 2, y - 3, c_);
    uptcgraph::PutPixel(x + 2, y - 3, c_);
    // Line(x-1,y-3,x+1,y-3);
    uptcgraph::PutPixel(x - 1, y - 5, c_);
    uptcgraph::PutPixel(x + 1, y - 5, c_);
    // PutPixel(x,y-4,c);
    uptcgraph::PutPixel(x - 1, y - 2, c_);
    uptcgraph::PutPixel(x + 1, y - 2, c_);
    uptcgraph::Line(x - 3, y + 1, x + 3, y - 1);
    uptcgraph::Line(x + 3, y + 1, x - 3, y - 1);
    break;
  }
  }
}

// 4.1.6: nebula whose circle is on the map, 0 = none
// 4.1.10: the debris disks become stellar objects (kind stDebris), so that they
// can be clicked like a circle marker (Shift+click, the planetoid in the centre
// keeps the plain click) and show their radius
void NuAddDebris() {
  i16 i;
  i16 k;
  if (uNuGame::v.NuDebrisAdded || uVPAData::v.TTurn == nullptr) {
    return;
  }
  uNuGame::v.NuDebrisAdded = uAuxF::Yes;
  // 4.1.13: 4.1.12 stored the disks as brown radius markers - take them out again
  if (uNuGame::v.NuDebrisN > 0 && uVPAData::c.TEnd != nullptr && rt::nn(uVPAData::c.TEnd)->data != nullptr) {
    {
      auto& w20 = (*rt::nn(rt::nn(uVPAData::c.TEnd)->data));
      for (rt::Up f29(i, 1, w20.nmark); f29.go; f29.next()) {
        if ((*rt::nn(w20.mark))[i].mtype == uVPAData::mrkRCircle && (*rt::nn(w20.mark))[i].color == uptcgraph::Brown && (*rt::nn(w20.mark))[i].bind == 0) {
          for (rt::Up f30(k, 1, uVPACC::NUM_PLANETS); f30.go; f30.next()) {
            if (k <= uNuGame::NuMaxPlan && uNuGame::v.NuDebris[k] > 1 && uNuGame::v.NuDebris[k] == (*rt::nn(w20.mark))[i].radius && w20.xyplan[k][1] == (*rt::nn(w20.mark))[i].x && w20.xyplan[k][2] == (*rt::nn(w20.mark))[i].y) {
              (*rt::nn(w20.mark))[i].mtype = uVPAData::mrkNone;
              uVPAData::c.DataChg = uAuxF::Yes;
              break;
            }
          }
        }
      }
    }
  }
  if (uNuGame::v.NuDebrisN > 0) {
    {
      auto& w21 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      for (rt::Up f31(i, 1, uVPACC::NUM_PLANETS); f31.go; f31.next()) {
        if (i <= uNuGame::NuMaxPlan && uNuGame::v.NuDebris[i] > 1 && uNuGame::v.NuStN < uNuGame::NuStMax && w21.xyplan[i][1] >= 0) {
          ++uNuGame::v.NuStN;
          {
            auto& w22 = uNuGame::v.NuSt[uNuGame::v.NuStN];
            w22.kind = uNuGame::stDebris;
            w22.x = w21.xyplan[i][1];
            w22.y = w21.xyplan[i][2];
            w22.r1 = uNuGame::v.NuDebris[i];
            w22.r2 = w22.r1;
            w22.a = i;
            w22.b = 0;
            rt::sassign(w22.name, rt::lit("Asteroid field"));
          }
        }
      }
    }
  }
}

// 4.1.68: where the slice names are on the screen
// 4.1.42: VPA64SECT<n>.INI - "slice=name", slice 1..30 counted from our own
void SecLabLoad() {
  rt::Text t;
  rt::PStr<255> l;
  i16 p;
  i16 k;
  i16 code;
  for (rt::Up f32(k, 0, 30); f32.go; f32.next()) {
    uVPA2::pv.SecLab[k].len = 0;
    uVPA2::pv.SecSet[k] = 0;
    uVPA2::pv.SecRad[k] = 81;
  }
  uVPA2::pv.SecNoAuto = uAuxF::No;
  if (rt::ioresult() != 0) {
    ;
  }
  rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64SECT"), rt::sv(uVPAData::v.plstr), rt::lit(".INI")));
  rt::reset(t);
  if (rt::ioresult() != 0) {
    return;
  }
  while (!rt::eof(t)) {
    rt::rd(t, l); rt::readln(t);
    if (rt::ioresult() != 0) {
      break;
    }
    p = rt::pos(rt::lit("="), rt::sv(l));
    if (p < 2 || l[1] == ';') {
      continue;
    }
    if (rt::cmp(rt::sv(rt::copy(rt::sv(l), 1, 5)), rt::lit("auto=")) == 0 || rt::cmp(rt::sv(rt::copy(rt::sv(l), 1, 5)), rt::lit("AUTO=")) == 0) {
      uVPA2::pv.SecNoAuto = rt::cmp(rt::sv(rt::copy(rt::sv(l), 6, 1)), rt::lit("0")) == 0;
      continue;
    }
    // 4.1.66
    if (l.len > 2 && rt::upcase(l[1]) == 'H' && rt::upcase(l[2]) == 'W') {
      // 4.1.66: hw<slice>=planet
      rt::val(rt::sv(rt::copy(rt::sv(l), 3, p - 3)), k, code);
      if (code == 0 && k >= 1 && k <= 30) {
        rt::val(rt::sv(rt::copy(rt::sv(l), p + 1, 6)), uVPA2::pv.SecSet[k], code);
        if (code != 0) {
          uVPA2::pv.SecSet[k] = 0;
        }
      }
      continue;
    }
    if (l.len > 1 && rt::upcase(l[1]) == 'R' && rt::in(l[2], {{'0','9'}})) {
      // 4.1.70: r<slice>=radius
      rt::val(rt::sv(rt::copy(rt::sv(l), 2, p - 2)), k, code);
      if (code == 0 && k >= 0 && k <= 30) {
        rt::val(rt::sv(rt::copy(rt::sv(l), p + 1, 5)), uVPA2::pv.SecRad[k], code);
        if ((code != 0 || uVPA2::pv.SecRad[k] < 1) || uVPA2::pv.SecRad[k] > 3000) {
          uVPA2::pv.SecRad[k] = 81;
        }
      }
      continue;
    }
    rt::val(rt::sv(rt::copy(rt::sv(l), 1, p - 1)), k, code);
    if (code == 0 && k >= 1 && k <= 30) {
      rt::sassign(uVPA2::pv.SecLab[k], rt::sv(rt::copy(rt::sv(l), p + 1, 20)));
    }
  }
  rt::close(t);
  rt::iochk();
}

void SecLabSave() {
  rt::Text t;
  i16 k;
  if (uVPAData::SimBlock()) {
    return;
  }
  // 4.1.48
  if (rt::ioresult() != 0) {
    ;
  }
  rt::assign(t, rt::cat(rt::sv(uVPAData::c.addir), rt::lit("VPA64SECT"), rt::sv(uVPAData::v.plstr), rt::lit(".INI")));
  rt::iochk();
  rt::rewrite(t);
  if (rt::ioresult() != 0) {
    return;
  }
  rt::writeln(t, {rt::fs(rt::lit("; VPA64 Shift-B: the names you gave the slices (Ctrl-K), slice=name;"))});
  rt::iochk();
  rt::writeln(t, {rt::fs(rt::lit("; slice 1 is +1 on the map, the last one is -1; yours is not named"))});
  rt::iochk();
  for (rt::Up f33(k, 1, 30); f33.go; f33.next()) {
    if (!rt::empty(uVPA2::pv.SecLab[k])) {
      rt::writeln(t, {rt::fi(k), rt::fs(rt::lit("=")), rt::fs(rt::sv(uVPA2::pv.SecLab[k]))});
      rt::iochk();
    }
  }
  for (rt::Up f34(k, 1, 30); f34.go; f34.next()) {
    // 4.1.66: homeworlds set by hand
    if (uVPA2::pv.SecSet[k] > 0) {
      rt::writeln(t, {rt::fs(rt::lit("hw")), rt::fi(k), rt::fs(rt::lit("=")), rt::fi(uVPA2::pv.SecSet[k])});
      rt::iochk();
    }
  }
  for (rt::Up f35(k, 0, 30); f35.go; f35.next()) {
    // 4.1.70: circles not 81 ly
    if (uVPA2::pv.SecRad[k] != 81) {
      rt::writeln(t, {rt::fs(rt::lit("r")), rt::fi(k), rt::fs(rt::lit("=")), rt::fi(uVPA2::pv.SecRad[k])});
      rt::iochk();
    }
  }
  if (uVPA2::pv.SecNoAuto) {
    rt::writeln(t, {rt::fs(rt::lit("auto=0"))});
    rt::iochk();
  }
  rt::close(t);
  rt::iochk();
}

double SecAT2(double y, double x) {
  double SecAT2_r;
  if (x > 0.0) {
    SecAT2_r = rt::atan_(rt::fdiv(y, x));
  } else if (x < 0.0) {
    if (y >= 0.0) {
      SecAT2_r = rt::atan_(rt::fdiv(y, x)) + 3.141592653589793;
    } else {
      SecAT2_r = rt::atan_(rt::fdiv(y, x)) - 3.141592653589793;
    }
  } else if (y > 0.0) {
    SecAT2_r = 1.5707963267948966;
  } else if (y < 0.0) {
    SecAT2_r = -1.5707963267948966;
  } else {
    SecAT2_r = 0.0;
  }
  return SecAT2_r;
}

double MaxR(double a, double b) {
  double MaxR_r;
  if (a > b) {
    MaxR_r = a;
  } else {
    MaxR_r = b;
  }
  return MaxR_r;
}

// 4.1.41: a race named in a text (a map marker): its short name, '' = none
rt::PStr<255> SecRaceText(rt::PStr<255> s) {
  i16 i;
  rt::PStr<255> SecRaceText_r;
  SecRaceText_r.len = 0;
  for (rt::Up f36(i, 1, s.len); f36.go; f36.next()) {
    s[i] = rt::lowcase(s[i]);
  }
  for (rt::Up f37(i, 1, 15); f37.go; f37.next()) {
    if (rt::pos(rt::sv(uVPA2::pc.SecRaceText_K[i]), rt::sv(s)) > 0) {
      rt::sassign(SecRaceText_r, rt::sv(uVPA2::pc.SecRaceText_N[i]));
      return SecRaceText_r;
    }
  }
  return SecRaceText_r;
}

// 4.1.68: the race a text names (slice name, map marker), 0 none
i16 SecRaceId(rt::PStr<255> s) {
  i16 i;
  i16 q;
  rt::PStr<255> n;
  i16 SecRaceId_r;
  SecRaceId_r = 0;
  for (rt::Up f38(i, 1, s.len); f38.go; f38.next()) {
    s[i] = rt::lowcase(s[i]);
  }
  for (rt::Up f39(i, 1, 15); f39.go; f39.next()) {
    if (rt::pos(rt::sv(uVPA2::pc.SecRaceId_K[i]), rt::sv(s)) > 0) {
      SecRaceId_r = uVPA2::pc.SecRaceId_R[i];
      if (uVPAData::v.Addon.NU) {
        // 4.1.85: "feds 2" - the second player of the race
        for (rt::Up f40(q, 1, 11); f40.go; f40.next()) {
          if (q != uVPA2::pc.SecRaceId_R[i] && uVPAData::c.Race[q] == uVPA2::pc.SecRaceId_R[i]) {
            rt::sassign(n, rt::sv(uVPAData::v.RaceName[q]));
            uStrF::Trim(n);
            if (!rt::empty(n) && rt::in(n[n.len], {{'2','9'}}) && rt::pos(rt::chs(n[n.len]), rt::sv(s)) > 0) {
              SecRaceId_r = q;
            }
          }
        }
      }
      return SecRaceId_r;
    }
  }
  return SecRaceId_r;
}

// 4.1.40: the pattern of the planets around a homeworld
void SecCompute() {
  i16 i;
  i16 j;
  i16 k;
  i16 vc;
  i16 cl;
  i16 od;
  i16 c81;
  i16 c162;
  i16 cother;
  i16 own;
  i16 best;
  i16 minx;
  i16 maxx;
  i16 miny;
  i16 maxy;
  i16 np;
  double d;
  double dx;
  double dy;
  double a;
  double ak;
  double da;
  double db;
  double r;
  double step;
  rt::Arr<Bool,1,2047> cand;
  rt::Arr<Bool,1,2047> ok;
  i32 bl;
  i32 vl;
  uVPA2::pv.SecDone = uAuxF::Yes;
  uVPA2::pv.SecOK = uAuxF::No;
  uVPA2::pv.SecWhy.len = 0;
  rt::fill(&uVPA2::pv.SecHW, 62, (int)0);
  uVPA2::SecLabLoad();
  // 4.1.42
  vc = uNuGame::NuSetInt(rt::AStr(rt::lit("verycloseplanets")));
  cl = uNuGame::NuSetInt(rt::AStr(rt::lit("closeplanets")));
  od = uNuGame::NuSetInt(rt::AStr(rt::lit("otherplanetsminhomeworlddist")));
  const i32 dist = uNuGame::NuSetInt(rt::AStr(rt::lit("hwdistribution")));      // 1.0.32
  const double sw = uNuGame::NuSetInt(rt::AStr(rt::lit("mapwidth"))) + 20.0, sh = uNuGame::NuSetInt(rt::AStr(rt::lit("mapheight"))) + 20.0;      // 1.0.35: + 20
  const Bool sphere = uNuGame::NuSetInt(rt::AStr(rt::lit("sphere"))) != 0 && sw > 500 && sh > 500;
  if (dist == 1) {
    rt::sassign(uVPA2::pv.SecWhy, rt::lit("the homeworlds are placed at random"));
    return;
  }
  if (vc + cl == 0) {
    rt::sassign(uVPA2::pv.SecWhy, rt::lit("no homeworld pattern in the game settings"));
    return;
  }
  minx = 32000;
  maxx = -32000;
  miny = 32000;
  maxy = -32000;
  np = 0;
  for (rt::Up f41(i, 1, uVPACC::NUM_PLANETS); f41.go; f41.next()) {
    ok[i] = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][1] > 0 && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][1] != -1 && !uVPAData::NuPlanetoid(i);
    if (ok[i]) {
      ++np;
      if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][1] < minx) {
        minx = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][1];
      }
      if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][1] > maxx) {
        maxx = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][1];
      }
      if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][2] < miny) {
        miny = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][2];
      }
      if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][2] > maxy) {
        maxy = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][2];
      }
    }
  }
  if (np < 10) {
    rt::sassign(uVPA2::pv.SecWhy, rt::lit("too few planets"));
    return;
  }
  uVPA2::pv.SecCX = (double)(minx + maxx) / 2.0;
  uVPA2::pv.SecCY = (double)(miny + maxy) / 2.0;
  for (rt::Up f42(i, 1, uVPACC::NUM_PLANETS); f42.go; f42.next()) {
    cand[i] = uAuxF::No;
    if (!ok[i]) {
      continue;
    }
    c81 = 0;
    c162 = 0;
    cother = 0;
    for (rt::Up f43(j, 1, uVPACC::NUM_PLANETS); f43.go; f43.next()) {
      if (ok[j] && j != i) {
        dx = rt::fabs_((double)(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[j][1] - rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][1]));
        dy = rt::fabs_((double)(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[j][2] - rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][2]));
        if (sphere && dx * 2 > sw) {
          dx = sw - dx;
        }
        if (sphere && dy * 2 > sh) {
          dy = sh - dy;
        }
        d = rt::sqrt_(dx * dx + dy * dy);
        // 1.0.32: planets.nu rounds the places; planets of others may lie between otherplanetsminhomeworlddist and 162 ly
        if (d <= 81.75) {
          ++c81;
        }
        if (d <= 162.75) {
          ++c162;
        }
        if (od > 0 && d <= (double)od && d <= 161.25) {
          ++cother;
        }
      }
    }
    cand[i] = c81 >= vc && c162 >= vc + cl && cother <= vc + cl + uAuxF::Max(uNuGame::NuSetInt(rt::AStr(rt::lit("nextplanets"))), 0);
  }
  // 4.1.41: a homeworld has always 50 degrees - known planets with another
  // climate are none; ours is the one with the most colonists (at 50 degrees)
  for (rt::Up f44(i, 1, uVPACC::NUM_PLANETS); f44.go; f44.next()) {
    if (cand[i] && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[i] != nullptr && rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[i])->climate >= 0 && rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[i])->climate != 50) {
      // 1.0.52: the Crystals start on a hot homeworld
      const i16 ow = uVPAData::v.TTurn->data->planet[i]->owner;
      if (!(ow >= 1 && ow <= 11 && uVPAData::c.Race[ow] == 7 && uVPAData::v.TTurn->data->planet[i]->climate == 0)) {      // 0 = 100 degrees
        cand[i] = uAuxF::No;
      }
    }
  }
  own = 0;
  bl = -1;
  for (rt::Up f45(i, 1, uVPACC::NUM_PLANETS); f45.go; f45.next()) {
    if (ok[i] && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[i] != nullptr && rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[i])->owner == uVPAData::v.player) {
      vl = rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[i])->colonists;
      if (rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[i])->climate == 50) {
        vl = (i64)vl + 1000000000;
      }
      if (vl > bl) {
        bl = vl;
        own = i;
      }
    }
  }
  if (own == 0) {
    rt::sassign(uVPA2::pv.SecWhy, rt::lit("own homeworld not found"));
    return;
  }
  uVPA2::pv.SecN = 0;
  for (rt::Up f46(i, 1, 30); f46.go; f46.next()) {
    if (!rt::empty(uNuGame::v.NuPlName[i])) {
      ++uVPA2::pv.SecN;
    }
  }
  if (uVPA2::pv.SecN < 2) {
    uVPA2::pv.SecN = 11;
  }
  if (uVPA2::pv.SecN > 30) {
    uVPA2::pv.SecN = 30;
  }
  if (dist == 4 && uVPA2::pv.SecN > 2) {                   // 1.0.32: one homeworld in the centre, the others around it
    --uVPA2::pv.SecN;
  }
  dx = (double)rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[own][1] - uVPA2::pv.SecCX;
  dy = (double)rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[own][2] - uVPA2::pv.SecCY;
  uVPA2::pv.SecR0 = rt::sqrt_(dx * dx + dy * dy);
  uVPA2::pv.SecA0 = uVPA2::SecAT2(dy, dx);
  uVPA2::pv.SecRMax = 0.0;
  for (rt::Up f47(i, 1, uVPACC::NUM_PLANETS); f47.go; f47.next()) {
    if (ok[i]) {
      dx = (double)rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][1] - uVPA2::pv.SecCX;
      dy = (double)rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][2] - uVPA2::pv.SecCY;
      d = rt::sqrt_(dx * dx + dy * dy);
      if (d > uVPA2::pv.SecRMax) {
        uVPA2::pv.SecRMax = d;
      }
    }
  }
  if (dist == 4 && uVPA2::pv.SecR0 < uVPA2::pv.SecRMax * 0.2) {
    rt::sassign(uVPA2::pv.SecWhy, rt::lit("own homeworld in the centre: no slices"));
    return;
  }
  uVPA2::pv.SecRMax = uVPA2::pv.SecRMax + 40.0;
  step = rt::fdiv(6.283185307179586, (double)uVPA2::pv.SecN);
  uVPA2::pv.SecHW[0] = own;
  // 1.0.52: homeworlds that are certain: ours, those set by hand, and candidates where many enemy colonists were seen
  auto many = [&](i16 p) {
    const auto* q = uVPAData::v.TTurn->data->planet[p];
    return q != nullptr && q->owner >= 1 && q->owner != uVPAData::v.player && q->colonists >= 10000;      // clans
  };
  auto slice = [&](i16 p) {      // the slice a planet lies in, 0 ours
    const double w = uVPA2::SecAT2((double)uVPAData::v.TTurn->data->xyplan[p][2] - uVPA2::pv.SecCY, (double)uVPAData::v.TTurn->data->xyplan[p][1] - uVPA2::pv.SecCX) - uVPA2::pv.SecA0;
    return (i16)(((i32)std::floor(w / step + 0.5) % uVPA2::pv.SecN + uVPA2::pv.SecN) % uVPA2::pv.SecN);
  };
  i16 sure[31] = {0};
  sure[0] = own;
  for (i = 1; i <= uVPACC::NUM_PLANETS; i++) {
    if (ok[i] && cand[i] && i != own && many(i)) {
      const i16 q = slice(i);
      if (q > 0 && sure[q] == 0) {
        sure[q] = i;
      }
    }
  }
  for (k = 1; k <= uVPA2::pv.SecN - 1; k++) {
    if (uVPA2::pv.SecSet[k] > 0 && uVPA2::pv.SecSet[k] <= uVPACC::NUM_PLANETS) {
      sure[k] = uVPA2::pv.SecSet[k];
    }
  }
  // neighbours lie about as far apart as places on the ring, a little less (440 to 475 ly in a game for 11; not known for small games)
  const double gap = 0.95 * 2.0 * uVPA2::pv.SecR0 * rt::sin_(step / 2.0);
  for (rt::Up f48(k, 1, uVPA2::pv.SecN - 1); f48.go; f48.next()) {
    ak = uVPA2::pv.SecA0 + (double)k * step;
    best = 0;
    db = 1000000000.0;
    for (rt::Up f49(i, 1, uVPACC::NUM_PLANETS); f49.go; f49.next()) {
      if (cand[i] && i != own) {
        dx = (double)rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][1] - uVPA2::pv.SecCX;
        dy = (double)rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[i][2] - uVPA2::pv.SecCY;
        r = rt::sqrt_(dx * dx + dy * dy);
        a = uVPA2::SecAT2(dy, dx) - ak;
        while (a > 3.141592653589793) {
          a = a - 6.283185307179586;
        }
        while (a < -3.141592653589793) {
          a = a + 6.283185307179586;
        }
        // 4.1.41: the ring is not exact - planets.nu puts homeworlds some
        // hundred ly nearer or farther; the angle counts most
        if (rt::fabs_(r - uVPA2::pv.SecR0) <= uVPA2::MaxR(uVPA2::pv.SecR0 * 0.4, 180.0) && rt::fabs_(a) <= step * 0.45) {
          da = rt::fdiv(rt::fabs_(a), step) * 2.0 + rt::fdiv(rt::fabs_(r - uVPA2::pv.SecR0), uVPA2::MaxR(uVPA2::pv.SecR0 * 0.4, 180.0));
          for (i16 side = -1; side <= 1 && uVPA2::pv.SecN >= 9 && !sphere; side += 2) {
            const i16 nb = sure[(k + side + uVPA2::pv.SecN) % uVPA2::pv.SecN];
            if (nb > 0 && nb != i) {
              const double nx = (double)uVPAData::v.TTurn->data->xyplan[i][1] - uVPAData::v.TTurn->data->xyplan[nb][1];
              const double ny = (double)uVPAData::v.TTurn->data->xyplan[i][2] - uVPAData::v.TTurn->data->xyplan[nb][2];
              da += rt::fdiv(rt::fabs_(rt::sqrt_(nx * nx + ny * ny) - gap), gap) * 2.0;
            }
          }
          if (sure[k] == i) {
            da -= 1000.0;
          }
          if (da < db) {
            db = da;
            best = i;
          }
        }
      }
    }
    uVPA2::pv.SecHW[k] = best;
    if (uVPA2::pv.SecSet[k] > 0 && uVPA2::pv.SecSet[k] <= uVPACC::NUM_PLANETS) {
      uVPA2::pv.SecHW[k] = uVPA2::pv.SecSet[k];
    }
  }
  uVPA2::pv.SecOK = uAuxF::Yes;
  uVPA2::pv.SecEvOK = uAuxF::No;
}

// 1.0.35: homeworlds held by a player, as far as they are known; at least 1 (his own is not always known)
i16 HomeworldsOf(i16 owner) {
  if (!uVPA2::pv.SecDone) {
    uVPA2::SecCompute();
  }
  i16 n = 0;
  if (uVPA2::pv.SecOK) {
    for (i16 k = 0; k <= 30; k++) {
      const i16 p = uVPA2::pv.SecHW[k];
      if (p >= 1 && p <= uVPAData::NUM_PLANETS && uVPAData::v.TTurn->data->planet[p] != nullptr && uVPAData::v.TTurn->data->planet[p]->owner == owner) {
        ++n;
      }
    }
  }
  return uAuxF::Max(1, n);
}

// 4.1.41: the race seen most in each slice (planets with a known owner)
void SecOwners(rt::Open<i16> who) {
  i16 i;
  i16 k;
  i16 o;
  i16 best;
  double a;
  double step;
  double dx;
  double dy;
  double hx;
  double hy;
  rt::Arr<rt::Arr<i16,0,11>,0,30> cnt;
  rt::fill(&cnt, 744, (int)0);
  step = rt::fdiv(6.283185307179586, (double)uVPA2::pv.SecN);
  for (rt::Up f50(i, 1, uVPACC::NUM_PLANETS); f50.go; f50.next()) {
    {
      auto& w23 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      o = 0;
      if (w23.planet[i] != nullptr) {
        o = rt::nn(w23.planet[i])->owner;
      }
      if (o <= 0 && w23.eplan[i].owner > 0) {
        o = w23.eplan[i].owner;
      }
      if (((o < 1 || o > 11) || o == uVPAData::v.player) || w23.xyplan[i][1] <= 0) {
        continue;
      }
      dx = (double)w23.xyplan[i][1] - uVPA2::pv.SecCX;
      dy = (double)w23.xyplan[i][2] - uVPA2::pv.SecCY;
      if (rt::sqrt_(dx * dx + dy * dy) < uVPA2::pv.SecR0 * 0.4) {
        continue;
      }
      // the middle belongs to nobody
      a = uVPA2::SecAT2(dy, dx) - uVPA2::pv.SecA0;
      while (a < -(step / 2.0)) {
        a = a + 6.283185307179586;
      }
      while (a >= 6.283185307179586 - step / 2.0) {
        a = a - 6.283185307179586;
      }
      k = rt::round_(rt::fdiv(a, step));
      if (k < 0 || k >= uVPA2::pv.SecN) {
        continue;
      }
      // near the homeworld of the slice (162 ly - its own cluster) counts 10 times
      if (uVPA2::pv.SecHW[k] > 0) {
        hx = (double)w23.xyplan[uVPA2::pv.SecHW[k]][1];
        hy = (double)w23.xyplan[uVPA2::pv.SecHW[k]][2];
      } else {
        hx = uVPA2::pv.SecCX + uVPA2::pv.SecR0 * rt::cos_(uVPA2::pv.SecA0 + (double)k * step);
        hy = uVPA2::pv.SecCY + uVPA2::pv.SecR0 * rt::sin_(uVPA2::pv.SecA0 + (double)k * step);
      }
      dx = (double)w23.xyplan[i][1] - hx;
      dy = (double)w23.xyplan[i][2] - hy;
      if (rt::sqrt_(dx * dx + dy * dy) <= 162.0) {
        cnt[k][o] += 10;
      } else {
        ++cnt[k][o];
      }
    }
  }
  for (rt::Up f51(k, 0, uVPA2::pv.SecN - 1); f51.go; f51.next()) {
    who[k] = 0;
    best = 0;
    for (rt::Up f52(o, 1, 11); f52.go; f52.next()) {
      if (cnt[k][o] > best) {
        best = cnt[k][o];
        who[k] = o;
      }
    }
    // the homeworld found there decides, when we know its owner
    if (uVPA2::pv.SecHW[k] > 0 && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[uVPA2::pv.SecHW[k]] != nullptr && rt::in(rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[uVPA2::pv.SecHW[k]])->owner, {{1,11}}) && rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[uVPA2::pv.SecHW[k]])->owner != uVPAData::v.player) {
      who[k] = rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[uVPA2::pv.SecHW[k]])->owner;
    }
  }
}

// 4.1.41: a map marker with a race name near the homeworld of slice k
rt::PStr<255> SecMarkRace(i16 k) {
  i16 i;
  double hx;
  double hy;
  double dx;
  double dy;
  double step;
  rt::PStr<255> rn;
  rt::PStr<255> SecMarkRace_r;
  SecMarkRace_r.len = 0;
  step = rt::fdiv(6.283185307179586, (double)uVPA2::pv.SecN);
  {
    auto& w24 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    if (uVPA2::pv.SecHW[k] > 0) {
      hx = (double)w24.xyplan[uVPA2::pv.SecHW[k]][1];
      hy = (double)w24.xyplan[uVPA2::pv.SecHW[k]][2];
    } else {
      hx = uVPA2::pv.SecCX + uVPA2::pv.SecR0 * rt::cos_(uVPA2::pv.SecA0 + (double)k * step);
      hy = uVPA2::pv.SecCY + uVPA2::pv.SecR0 * rt::sin_(uVPA2::pv.SecA0 + (double)k * step);
    }
    if (w24.mark == nullptr) {
      return SecMarkRace_r;
    }
    for (rt::Up f53(i, 1, w24.nmark); f53.go; f53.next()) {
      if ((*rt::nn(w24.mark))[i].mtype != uVPAData::mrkNone) {
        dx = (double)(*rt::nn(w24.mark))[i].x - hx;
        dy = (double)(*rt::nn(w24.mark))[i].y - hy;
        if (rt::sqrt_(dx * dx + dy * dy) > 200.0) {
          continue;
        }
        rt::sassign(rn, rt::sv(uVPA2::SecRaceText(rt::PStr<255>(rt::sv(uVPAData::GetMarkText(i))))));
        if (!rt::empty(rn)) {
          rt::sassign(SecMarkRace_r, rt::sv(rn));
          return SecMarkRace_r;
        }
      }
    }
  }
  return SecMarkRace_r;
}

// 4.1.66: the initials of a hull: Lizard Class Cruiser - LCC
rt::PStr<255> HullShort(i16 h) {
  rt::PStr<255> s;
  rt::PStr<255> r;
  i16 i;
  rt::PStr<255> HullShort_r;
  r.len = 0;
  if (h < 1 || h > uVPAData::NUM_HULLS) {
    rt::sassign(HullShort_r, rt::lit("\?"));
    return HullShort_r;
  }
  rt::sassign(s, rt::cat(rt::lit(" "), rt::sv(uVPAData::v.Hulls[h].name)));
  for (rt::Up f54(i, 2, s.len); f54.go; f54.next()) {
    if (s[i - 1] == ' ' && s[i] != ' ' && r.len < 4) {
      rt::sassign(r, rt::cat(rt::sv(r), rt::chs(rt::upcase(s[i]))));
    }
  }
  rt::sassign(HullShort_r, rt::sv(r));
  return HullShort_r;
}

// 4.1.66: which race came from which slice - every foreign ship the first time
// it was seen (all turns in the database). A ship seen in turn t can be at
// most 81 ly x t from its homeworld; the nearer and the earlier, the more it
// counts.
void SecEvidence() {
  uVPAData::TRec* t;
  i16 i;
  i16 k;
  i16 r;
  i16 h;
  i16 tu;
  rt::Arr<u8,1,2047> seen;
  double hx;
  double hy;
  double d;
  double lim;
  double w;
  double step;
  Bool loaded;
  rt::Arr<Bool,0,30> fixed;
  double bw;
  i16 bk;
  i16 br;
  uVPA2::pv.SecEvOK = uAuxF::Yes;
  rt::fill(&uVPA2::pv.SecBest, 62, (int)0);
  rt::fill(&uVPA2::pv.SecTaken, 11, (int)0);
  rt::fill(&uVPA2::pv.SecEv, 2728, (int)0);
  rt::fill(&uVPA2::pv.SecEvT, 682, (int)0);
  rt::fill(&uVPA2::pv.SecEvH, 682, (int)0);
  if (uVPA2::pv.SecNoAuto || !uVPA2::pv.SecOK) {
    return;
  }
  rt::fill(&seen, 2047, (int)0);
  step = rt::fdiv(6.283185307179586, (double)uVPA2::pv.SecN);
  t = uVPAData::c.TRoot;
  while (t != nullptr) {
    loaded = uAuxF::No;
    if (rt::nn(t)->data == nullptr) {
      loaded = uVPAData::LoadTurnData(t);
    }
    if (rt::nn(t)->data != nullptr) {
      for (rt::Up f55(i, 1, uVPACC::NUM_SHIPS); f55.go; f55.next()) {
        {
          auto& w25 = (*rt::nn(rt::nn(t)->data));
          if (w25.ship[i] != nullptr && rt::nn(w25.ship[i])->owner >= 1 && rt::nn(w25.ship[i])->owner <= 11 && rt::nn(w25.ship[i])->owner != uVPAData::v.player && rt::nn(w25.ship[i])->when == rt::nn(t)->turn && seen[i] != rt::nn(w25.ship[i])->owner) {
            seen[i] = rt::nn(w25.ship[i])->owner;
            r = rt::nn(w25.ship[i])->owner;
            h = rt::nn(w25.ship[i])->hull;
            tu = rt::nn(t)->turn;
            if (tu < 1) {
              tu = 1;
            }
            lim = (double)(81.0f * (float)tu + 81.0f);
            for (rt::Up f56(k, 1, uVPA2::pv.SecN - 1); f56.go; f56.next()) {
              if (uVPA2::pv.SecHW[k] > 0) {
                hx = (double)w25.xyplan[uVPA2::pv.SecHW[k]][1];
                hy = (double)w25.xyplan[uVPA2::pv.SecHW[k]][2];
              } else {
                hx = uVPA2::pv.SecCX + uVPA2::pv.SecR0 * rt::cos_(uVPA2::pv.SecA0 + (double)k * step);
                hy = uVPA2::pv.SecCY + uVPA2::pv.SecR0 * rt::sin_(uVPA2::pv.SecA0 + (double)k * step);
              }
              d = rt::sqrt_(rt::fsqr((double)rt::nn(w25.ship[i])->x - hx) + rt::fsqr((double)rt::nn(w25.ship[i])->y - hy));
              if (d >= lim) {
                continue;
              }
              w = rt::fdiv(1.0 - rt::fdiv(d, lim), (double)tu);
              if (h >= 1 && h <= uVPAData::NUM_HULLS && uVPAData::v.Hulls[h].weapons == 0 && uVPAData::v.Hulls[h].launchers == 0 && uVPAData::v.Hulls[h].bays == 0) {
                w = w * 0.2;
              }
              // 4.1.68: freighters - every race has them
              uVPA2::pv.SecEv[k][r] = uVPA2::pv.SecEv[k][r] + w;
              if (uVPA2::pv.SecEvT[k][r] == 0 || tu < uVPA2::pv.SecEvT[k][r]) {
                uVPA2::pv.SecEvT[k][r] = tu;
                uVPA2::pv.SecEvH[k][r] = h;
              }
            }
          }
        }
      }
    }
    if (loaded && t != uVPAData::c.TEnd && t != uVPAData::v.TTurn) {
      uVPAData::DisposeTurnData(t);
    }
    t = rt::nn(t)->next;
  }
  // 4.1.68: each race in one slice only - the races you gave a slice (name,
  // map marker) and your own first, then the strongest evidence
  rt::fill(&fixed, 31, (int)0);
  if (uVPAData::v.player >= 1 && uVPAData::v.player <= 11) {
    uVPA2::pv.SecTaken[uVPAData::v.player] = uAuxF::Yes;
  }
  for (rt::Up f57(k, 1, uVPA2::pv.SecN - 1); f57.go; f57.next()) {
    if (!rt::empty(uVPA2::pv.SecLab[k])) {
      fixed[k] = uAuxF::Yes;
      r = uVPA2::SecRaceId(rt::PStr<255>(rt::sv(uVPA2::pv.SecLab[k])));
    } else {
      r = uVPA2::SecRaceId(uVPA2::SecMarkRace(k));
    }
    if (r >= 1 && r <= 11) {
      uVPA2::pv.SecTaken[r] = uAuxF::Yes;
      fixed[k] = uAuxF::Yes;
    }
  }
  do {
    bw = 0.0;
    bk = 0;
    br = 0;
    for (rt::Up f58(k, 1, uVPA2::pv.SecN - 1); f58.go; f58.next()) {
      if (!fixed[k] && uVPA2::pv.SecBest[k] == 0) {
        for (rt::Up f59(r, 1, 11); f59.go; f59.next()) {
          if (!uVPA2::pv.SecTaken[r] && uVPA2::pv.SecEv[k][r] > bw) {
            bw = uVPA2::pv.SecEv[k][r];
            bk = k;
            br = r;
          }
        }
      }
    }
    if (bk > 0) {
      uVPA2::pv.SecBest[bk] = br;
      uVPA2::pv.SecTaken[br] = uAuxF::Yes;
    }
  } while (!(bk == 0));
}

// 4.1.66: the race the ships point to for slice k: "Lizards? T7 LCC", '' none
Bool SecEvText(i16 k, rt::PStr<255>& rn) {
  i16 r;
  i16 best;
  double tot;
  rt::PStr<255> s;
  Bool SecEvText_r;
  SecEvText_r = uAuxF::No;
  rn.len = 0;
  if (!uVPA2::pv.SecEvOK) {
    uVPA2::SecEvidence();
  }
  if (k < 1 || k > 30) {
    return SecEvText_r;
  }
  best = uVPA2::pv.SecBest[k];
  // 4.1.68: each race in one slice
  tot = 0.0;
  if (best < 1 || best > 11) {
    return SecEvText_r;
  }
  rt::sassign(s, rt::sv(uVPAData::v.RaceName[best]));
  uStrF::Trim(s);
  rt::sassign(rn, rt::cat(rt::sv(s), rt::lit("\? T"), rt::sv(uStrF::NStr0(uVPA2::pv.SecEvT[k][best])), rt::lit(" "), rt::sv(uVPA2::HullShort(uVPA2::pv.SecEvH[k][best]))));
  SecEvText_r = uAuxF::Yes;
  return SecEvText_r;
}

struct DrawSectors_F {
  Bool erase;
  i16 k;
  i16 xx;
  i16 yy;
  i16 x2;
  i16 y2;
  i16 r;
  i16 ne;
  i16 nep;
  i16 nos;
  i16 nsw;
  i16 ncap;
  i16 np;
  i16 lo;
  i16 hi;
  i16 pass;
  i16 a;
  i16 j;
  rt::Arr<i16,1,1500> sx;
  rt::Arr<i16,1,1500> sy;
  Bool inside;
  double ak;
  double step;
  rt::PStr<30> t;
  rt::PStr<255> rn;
  rt::Arr<i16,0,30> who;
  static constexpr int SXMax = 1500;
  void SC(u8 c_) {
    if (erase) {
      uptcgraph::SetColor(uptcgraph::Black);
    } else {
      uptcgraph::SetColor(c_);
    }
  }
  void run() {
    if (!uVPA2::pv.SecDone) {
      uVPA2::SecCompute();
    }
    if (!uVPA2::pv.SecOK) {
      SC(uptcgraph::LightRed);
      uptcgraph::OutTextXY(4, 466, rt::cat(rt::lit("Shift-B: "), rt::sv(uVPA2::pv.SecWhy)));
      return;
    }
    uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
    step = rt::fdiv(6.283185307179586, (double)uVPA2::pv.SecN);
    uVPA2::SecOwners(rt::open(who));
    // 4.1.41
    // 4.1.42: who sees what - scan range dotted, sensor sweep 200 ly dashed; of several
    // objects only the outline. Enemy ships of this turn: red / orange. Ours: ships
    // green, planets light green (scan), our ships green dashed (sweep)
    ne = 0;
    for (rt::Up f60(k, 1, uVPACC::NUM_SHIPS); f60.go; f60.next()) {
      {
        auto& w26 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
        if (ne < SXMax && w26.ship[k] != nullptr && rt::nn(w26.ship[k])->owner > 0 && rt::nn(w26.ship[k])->owner != uVPAData::v.player && rt::nn(w26.ship[k])->when == rt::nn(uVPAData::v.TTurn)->turn) {
          ++ne;
          uScreen::Abs2Scr(rt::nn(w26.ship[k])->x, rt::nn(w26.ship[k])->y, sx[ne], sy[ne]);
        }
      }
    }
    nep = ne;
    // 4.1.43: known enemy planets
    for (rt::Up f61(k, 1, uNuGame::NuMaxPlan); f61.go; f61.next()) {
      {
        auto& w27 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
        if (nep < SXMax && w27.planet[k] != nullptr && rt::nn(w27.planet[k])->owner > 0 && rt::nn(w27.planet[k])->owner <= 11 && rt::nn(w27.planet[k])->owner != uVPAData::v.player && w27.xyplan[k][1] >= 0) {
          ++nep;
          uScreen::Abs2Scr(w27.xyplan[k][1], w27.xyplan[k][2], sx[nep], sy[nep]);
        }
      }
    }
    nos = nep;
    for (rt::Up f62(k, 1, uVPACC::NUM_SHIPS); f62.go; f62.next()) {
      {
        auto& w28 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
        if (nos < SXMax && w28.ship[k] != nullptr && rt::nn(w28.ship[k])->owner == uVPAData::v.player && rt::nn(w28.ship[k])->when == rt::nn(uVPAData::v.TTurn)->turn && rt::nn(w28.ship[k])->mission == 5) {
          // 4.1.44: first the sweeping ones
          ++nos;
          uScreen::Abs2Scr(rt::nn(w28.ship[k])->x, rt::nn(w28.ship[k])->y, sx[nos], sy[nos]);
        }
      }
    }
    nsw = nos;
    ncap = nos;
    for (rt::Up f63(pass, 1, 2); f63.go; f63.next()) {
      // 4.1.45: then those that could sweep, then the rest
      for (rt::Up f64(k, 1, uVPACC::NUM_SHIPS); f64.go; f64.next()) {
        {
          auto& w29 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
          if (nos < SXMax && w29.ship[k] != nullptr && rt::nn(w29.ship[k])->owner == uVPAData::v.player && rt::nn(w29.ship[k])->when == rt::nn(uVPAData::v.TTurn)->turn && rt::nn(w29.ship[k])->mission != 5 && (pass == 1) != uVPAData::IsShipFunc3((*rt::nn(w29.ship[k])), uHullfunc::SPC_Bioscan, uHullfunc::SPC_FullBioscan, -1)) {
            ++nos;
            uScreen::Abs2Scr(rt::nn(w29.ship[k])->x, rt::nn(w29.ship[k])->y, sx[nos], sy[nos]);
            if (pass == 1) {
              ncap = nos;
            }
          }
        }
      }
    }
    np = nos;
    for (rt::Up f65(k, 1, uNuGame::NuMaxPlan); f65.go; f65.next()) {
      {
        auto& w30 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
        if (np < SXMax && w30.planet[k] != nullptr && rt::nn(w30.planet[k])->owner == uVPAData::v.player && w30.xyplan[k][1] >= 0) {
          ++np;
          uScreen::Abs2Scr(w30.xyplan[k][1], w30.xyplan[k][2], sx[np], sy[np]);
        }
      }
    }
    for (rt::Up f66(pass, 1, 5); f66.go; f66.next()) {
      switch (pass) {
      case 1: {
        lo = 1;
        hi = nep;
        r = rt::idiv((i32)uVPAData::NuShipScan() * uScreen::v.ratio2, uScreen::v.ratio1);
        break;
      }
      case 2: {
        lo = 1;
        hi = ne;
        r = rt::idiv(200 * uScreen::v.ratio2, uScreen::v.ratio1);
        break;
      }
      case 3: {
        lo = nep + 1;
        hi = np;
        r = rt::idiv((i32)uVPAData::NuShipScan() * uScreen::v.ratio2, uScreen::v.ratio1);
        break;
      }
      case 4: {
        lo = nep + 1;
        hi = nsw;
        r = rt::idiv(200 * uScreen::v.ratio2, uScreen::v.ratio1);
        break;
      }
      // 4.1.44: on Sensor Sweep
      case 5: {
        lo = nep + 1;
        hi = ncap;
        r = rt::idiv(200 * uScreen::v.ratio2, uScreen::v.ratio1);
        break;
      }
      }
      if (r < 2) {
        continue;
      }
      for (rt::Up f67(k, lo, hi); f67.go; f67.next()) {
        switch (pass) {
        case 1: {
          SC(uptcgraph::Red);
          break;
        }
        // 4.1.44
        case 2: {
          SC(uptcgraph::LightRed);
          break;
        }
        case 3: {
          if (k <= nos) {
            SC(uptcgraph::Green);
          } else {
            SC(uptcgraph::LightGreen);
          }
          break;
        }
        case 4: {
          SC(uptcgraph::LightGreen);
          break;
        }
        case 5: {
          SC(uptcgraph::Green);
          break;
        }
        }
        if (((sx[k] + r < 0 || sx[k] - r > uScreen::SMX) || sy[k] + r < 0) || sy[k] - r > 479) {
          continue;
        }
        for (rt::Up f68(a, 0, 179); f68.go; f68.next()) {
          ak = (double)a * 3.141592653589793 / 90.0;
          xx = sx[k] + rt::round_((double)r * rt::cos_(ak));
          yy = sy[k] + rt::round_((double)r * rt::sin_(ak));
          inside = uAuxF::No;
          for (rt::Up f69(j, lo, hi); f69.go; f69.next()) {
            if (j != k && (i64)rt::sqr32((i32)(xx - sx[j])) + rt::sqr32((i32)(yy - sy[j])) < rt::sqr64((i32)r - 1)) {
              inside = uAuxF::Yes;
              break;
            }
          }
          if (inside) {
            continue;
          }
          if (pass == 5) {
            if (a % 6 == 0) {
              ak = (double)(a + 2) * 3.141592653589793 / 90.0;
              uptcgraph::Line(xx, yy, sx[k] + rt::round_((double)r * rt::cos_(ak)), sy[k] + rt::round_((double)r * rt::sin_(ak)));
            }
          } else if ((pass & 1) != 0) {
            if (a % 2 == 0 && xx >= 0 && xx <= uScreen::SMX && yy >= 0 && yy <= 479) {
              uptcgraph::PutPixel(xx, yy, uptcgraph::GetColor());
            }
          } else if (a / 3 % 2 == 0) {
            ak = (double)(a + 1) * 3.141592653589793 / 90.0;
            uptcgraph::Line(xx, yy, sx[k] + rt::round_((double)r * rt::cos_(ak)), sy[k] + rt::round_((double)r * rt::sin_(ak)));
          }
        }
      }
    }
    for (rt::Up f70(k, 0, uVPA2::pv.SecN - 1); f70.go; f70.next()) {
      // border between slice k and k+1
      ak = uVPA2::pv.SecA0 + (double)((float)k + 0.5f) * step;
      uScreen::Abs2Scr(rt::round_(uVPA2::pv.SecCX), rt::round_(uVPA2::pv.SecCY), xx, yy);
      uScreen::Abs2Scr(rt::round_(uVPA2::pv.SecCX + uVPA2::pv.SecRMax * rt::cos_(ak)), rt::round_(uVPA2::pv.SecCY + uVPA2::pv.SecRMax * rt::sin_(ak)), x2, y2);
      uptcgraph::SetLineStyle(uptcgraph::DashedLn, 0, uptcgraph::NormWidth);
      SC(uptcgraph::DarkGray);
      uptcgraph::Line(xx, yy, x2, y2);
      uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
      // the homeworld of slice k: found (circle of warp 9 = 81 ly) or expected (cross)
      ak = uVPA2::pv.SecA0 + (double)k * step;
      r = uAuxF::MinL(30000, rt::idiv((i32)uVPA2::pv.SecRad[k] * uScreen::v.ratio2, uScreen::v.ratio1));
      // 4.1.70; 4.1.73: A6 - large circles
      if (uVPA2::pv.SecHW[k] > 0) {
        uScreen::Abs2Scr(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[uVPA2::pv.SecHW[k]][1], rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[uVPA2::pv.SecHW[k]][2], xx, yy);
        if (k == 0) {
          SC(uptcgraph::LightGreen);
        } else {
          SC(uptcgraph::LightRed);
        }
        if (k == 0 || uVPA2::pv.SecSet[k] > 0) {
          uVPA2::DrawWCircle(xx, yy, r);
        } else {
          uVPA2::DashDotWCircle(xx, yy, r);
        }
      } else {
        uScreen::Abs2Scr(rt::round_(uVPA2::pv.SecCX + uVPA2::pv.SecR0 * rt::cos_(ak)), rt::round_(uVPA2::pv.SecCY + uVPA2::pv.SecR0 * rt::sin_(ak)), xx, yy);
        SC(uptcgraph::Brown);
        uptcgraph::Line(xx - 4, yy - 4, xx + 4, yy + 4);
        uptcgraph::Line(xx - 4, yy + 4, xx + 4, yy - 4);
      }
      // slice number seen from us, outside on the rim
      if (k == 0) {
        rt::sassign(t, rt::lit("you"));
      } else if (k <= uVPA2::pv.SecN / 2) {
        rt::sassign(t, rt::cat(rt::lit("+"), rt::sv(uStrF::NStr0(k))));
      } else {
        rt::sassign(t, rt::cat(rt::lit("-"), rt::sv(uStrF::NStr0(uVPA2::pv.SecN - k))));
      }
      rn.len = 0;
      if (k > 0 && !rt::empty(uVPA2::pv.SecLab[k])) {
        rt::sassign(t, rt::cat(rt::sv(t), rt::lit(" "), rt::sv(uVPA2::pv.SecLab[k])));
      } else {
        if (k > 0) {
          rt::sassign(rn, rt::sv(uVPA2::SecMarkRace(k)));
        }
        // 4.1.41: your map marker decides
        if (!rt::empty(rn)) {
          rt::sassign(t, rt::cat(rt::sv(t), rt::lit(" "), rt::sv(rn)));
        } else if (k > 0 && uVPA2::SecEvText(k, rn)) {
          rt::sassign(t, rt::cat(rt::sv(t), rt::lit(" "), rt::sv(rn)));
        } else if (k > 0 && who[k] > 0 && (who[k] > 11 || !uVPA2::pv.SecTaken[who[k]])) {
          // 4.1.41: else the race seen most there; 4.1.68 not given elsewhere
          rt::sassign(rn, rt::sv(uVPAData::v.RaceName[who[k]]));
          uStrF::Trim(rn);
          rt::sassign(t, rt::cat(rt::sv(t), rt::lit(" "), rt::sv(rn), rt::lit("\?")));
        }
      }
      if (uVPA2::pv.SecHW[k] > 0) {
        // 4.1.68: the name at its own circle
        uScreen::Abs2Scr(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[uVPA2::pv.SecHW[k]][1], rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[uVPA2::pv.SecHW[k]][2], xx, yy);
        yy = yy - r - 8;
      } else {
        uScreen::Abs2Scr(rt::round_(uVPA2::pv.SecCX + uVPA2::pv.SecR0 * rt::cos_(ak)), rt::round_(uVPA2::pv.SecCY + uVPA2::pv.SecR0 * rt::sin_(ak)), xx, yy);
        yy = yy - 12;
      }
      if (k > 0 && !rt::empty(uVPA2::pv.SecLab[k])) {
        SC(uptcgraph::White);
      } else {
        SC(uAuxF::IIF(k == 0, uptcgraph::LightGreen, uptcgraph::Brown));
      }
      xx = xx - t.len * 4;
      // 4.1.42: the whole name inside the map
      if (xx + t.len * 8 > 477) {
        xx = 477 - t.len * 8;
      }
      if (xx < 2) {
        xx = 2;
      }
      if (yy < 6) {
        yy = 6;
      }
      if (yy > 470) {
        yy = 470;
      }
      uVPA2::pv.SecLX[k] = xx;
      uVPA2::pv.SecLY[k] = yy - 4;
      uVPA2::pv.SecLW[k] = t.len * 8;
      // 4.1.68
      uptcgraph::OutTextXY(xx, yy - 4, rt::PStr<255>(rt::sv(t)));
      t.len = 0;
      uptcgraph::OutTextXY(xx - t.len * 4, yy - 4, rt::PStr<255>(rt::sv(t)));
    }
    uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
  }
};
void DrawSectors(Bool erase) {
  DrawSectors_F f_{erase};
  f_.run();
}

// 4.1.66: the slice whose homeworld circle (81 ly) holds the point, -1 none
i16 SecAtPoint(i16 ax, i16 ay) {
  i16 k;
  double hx;
  double hy;
  double step;
  i16 SecAtPoint_r;
  SecAtPoint_r = -1;
  if (!uVPA2::pv.SecDone) {
    uVPA2::SecCompute();
  }
  if (!uVPA2::pv.SecOK) {
    return SecAtPoint_r;
  }
  step = rt::fdiv(6.283185307179586, (double)uVPA2::pv.SecN);
  for (rt::Up f71(k, 0, uVPA2::pv.SecN - 1); f71.go; f71.next()) {
    if (uVPA2::pv.SecHW[k] > 0) {
      hx = (double)rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[uVPA2::pv.SecHW[k]][1];
      hy = (double)rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[uVPA2::pv.SecHW[k]][2];
    } else {
      hx = uVPA2::pv.SecCX + uVPA2::pv.SecR0 * rt::cos_(uVPA2::pv.SecA0 + (double)k * step);
      hy = uVPA2::pv.SecCY + uVPA2::pv.SecR0 * rt::sin_(uVPA2::pv.SecA0 + (double)k * step);
    }
    if (rt::fsqr((double)ax - hx) + rt::fsqr((double)ay - hy) <= (double)(1.0f * (float)uVPA2::pv.SecRad[k] * (float)uVPA2::pv.SecRad[k])) {
      SecAtPoint_r = k;
      return SecAtPoint_r;
    }
  }
  return SecAtPoint_r;
}

// 4.1.68: the slice whose name is under the pointer, -1 none
i16 SecAtLabel() {
  i16 k;
  i16 SecAtLabel_r;
  SecAtLabel_r = -1;
  if (!uVPA2::pv.SecOK) {
    return SecAtLabel_r;
  }
  for (rt::Up f72(k, 0, uVPA2::pv.SecN - 1); f72.go; f72.next()) {
    if (uVPA2::pv.SecLW[k] > 0 && uMouse::v.MouseX >= uVPA2::pv.SecLX[k] && uMouse::v.MouseX < uVPA2::pv.SecLX[k] + uVPA2::pv.SecLW[k] && uMouse::v.MouseY >= uVPA2::pv.SecLY[k] - 2 && uMouse::v.MouseY <= uVPA2::pv.SecLY[k] + 9) {
      SecAtLabel_r = k;
      return SecAtLabel_r;
    }
  }
  return SecAtLabel_r;
}

rt::PStr<255> SecName(i16 k) {
  rt::PStr<255> SecName_r;
  if (k == 0) {
    rt::sassign(SecName_r, rt::lit("you"));
  } else if (k <= uVPA2::pv.SecN / 2) {
    rt::sassign(SecName_r, rt::cat(rt::lit("+"), rt::sv(uStrF::NStr0(k))));
  } else {
    rt::sassign(SecName_r, rt::cat(rt::lit("-"), rt::sv(uStrF::NStr0(uVPA2::pv.SecN - k))));
  }
  return SecName_r;
}

// 4.1.66: the panel on the right for slice k
void SecPanel(i16 k) {
  rt::PStr<255> rn;
  rt::PStr<255> src;
  rt::Arr<i16,0,30> who;
  i16 p;
  uVPA2::PanClear();
  uVPA2::PanLine(uptcgraph::Yellow, rt::cat(rt::lit("Slice "), rt::sv(uVPA2::SecName(k))));
  if (k > 0) {
    rn.len = 0;
    src.len = 0;
    if (!rt::empty(uVPA2::pv.SecLab[k])) {
      rt::sassign(rn, rt::sv(uVPA2::pv.SecLab[k]));
      rt::sassign(src, rt::lit("your name"));
    } else {
      rt::sassign(rn, rt::sv(uVPA2::SecMarkRace(k)));
      if (!rt::empty(rn)) {
        rt::sassign(src, rt::lit("map marker"));
      } else if (uVPA2::SecEvText(k, rn)) {
        rt::sassign(src, rt::lit("first ship seen"));
      } else {
        uVPA2::SecOwners(rt::open(who));
        if (who[k] > 0 && (who[k] > 11 || !uVPA2::pv.SecTaken[who[k]])) {
          rt::sassign(rn, rt::sv(uVPAData::v.RaceName[who[k]]));
          uStrF::Trim(rn);
          rt::sassign(rn, rt::cat(rt::sv(rn), rt::lit("\?")));
          rt::sassign(src, rt::lit("seen most"));
        }
      }
    }
    if (!rt::empty(rn)) {
      uVPA2::PanLine(uptcgraph::White, rn);
    } else {
      uVPA2::PanLine(uptcgraph::DarkGray, rt::PStr<255>(rt::lit("race unknown")));
    }
    if (!rt::empty(src)) {
      uVPA2::PanLine(uptcgraph::DarkGray, rt::cat(rt::lit("("), rt::sv(src), rt::lit(")")));
    }
    if (rt::cmp(rt::sv(src), rt::lit("first ship seen")) == 0 && uVPA2::pv.SecBest[k] >= 1 && uVPA2::pv.SecEvH[k][uVPA2::pv.SecBest[k]] >= 1 && uVPA2::pv.SecEvH[k][uVPA2::pv.SecBest[k]] <= uVPAData::NUM_HULLS) {
      // 4.1.68: the whole hull name
      rt::sassign(rn, rt::sv(uVPAData::v.Hulls[uVPA2::pv.SecEvH[k][uVPA2::pv.SecBest[k]]].name));
      uStrF::Trim(rn);
      uVPA2::PanLine(uptcgraph::DarkGray, rt::cat(rt::lit("T"), rt::sv(uStrF::NStr0(uVPA2::pv.SecEvT[k][uVPA2::pv.SecBest[k]])), rt::lit(" "), rt::sv(rt::copy(rt::sv(rn), 1, 15))));
    }
  }
  p = uVPA2::pv.SecHW[k];
  if (p > 0) {
    uVPA2::PanLine(uptcgraph::LightGray, rt::cat(rt::lit("HW: planet "), rt::sv(uStrF::NStr0(p))));
    if (k == 0) {
      uVPA2::PanLine(uptcgraph::DarkGray, rt::PStr<255>(rt::lit("(your homeworld)")));
    } else if (uVPA2::pv.SecSet[k] > 0) {
      uVPA2::PanLine(uptcgraph::LightGreen, rt::PStr<255>(rt::lit("(set by hand)")));
    } else {
      uVPA2::PanLine(uptcgraph::DarkGray, rt::PStr<255>(rt::lit("(a guess)")));
    }
  } else {
    uVPA2::PanLine(uptcgraph::DarkGray, rt::PStr<255>(rt::lit("HW: not found")));
  }
  uVPA2::PanLine(uptcgraph::DarkGray, rt::cat(rt::lit("HW circle: "), rt::sv(uStrF::NStr0(uVPA2::pv.SecRad[k])), rt::lit(" ly")));
  // 4.1.70
  if (k > 0) {
    uVPA2::PanLine(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Ctrl-K: name")));
    uVPA2::PanLine(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Ctrl-J: homeworld")));
  }
  uVPA2::PanLine(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Ctrl-H: circle")));
}

// 4.1.66: from MouseMove - the panel follows the pointer on layer B
void SecHover() {
  i16 ax;
  i16 ay;
  i16 k;
  if ((!(uVPAData::v.Addon.NU && uNuGame::c.NuShowB) || uVPAData::c.lock != 0) || uVPA2::pv.WebChoosing) {
    if (uVPA2::pv.SecPanK > 0) {
      uVPA2::PanClear();
      uVPA2::pv.SecPanK = 0;
    }
    return;
  }
  uScreen::Scr2Abs(uMouse::v.MouseX, uMouse::v.MouseY, ax, ay);
  k = uVPA2::SecAtLabel();
  // 4.1.68: the name counts too
  if (k < 0) {
    k = uVPA2::SecAtPoint(ax, ay);
  }
  if (k + 1 == uVPA2::pv.SecPanK) {
    return;
  }
  uVPA2::pv.SecPanK = k + 1;
  if (k < 0) {
    uVPA2::PanClear();
  } else {
    uVPA2::SecPanel(k);
  }
}

Bool SecCtrlJ() {
  Bool SecCtrlJ_r;
  SecCtrlJ_r = (uVPA2::SecAsyncKey(74) & 32768) != 0 && (uVPA2::SecAsyncKey(13) & 32768) == 0;
  return SecCtrlJ_r;
}

// 4.1.73: A6 - Ctrl-H and Backspace both come as 8: Ctrl-H while Ctrl or the H key is held
// (and Backspace is not)
Bool SecCtrlH() {
  Bool SecCtrlH_r;
  SecCtrlH_r = ((uKeyboard::KbdFlags() & uKeyboard::KbdCtrl) != 0 || (uVPA2::SecAsyncKey(72) & 32768) != 0) && (uVPA2::SecAsyncKey(8) & 32768) == 0;
  return SecCtrlH_r;
}

// 4.1.73: A6 - the slice for Ctrl-J / Ctrl-H: its name or circle under the pointer; with
// angle also the slice the pointer is in by its direction from the centre; -1 none
i16 SecUnderPtr(Bool angle) {
  i16 ax;
  i16 ay;
  i16 k;
  double a;
  double step;
  i16 SecUnderPtr_r;
  SecUnderPtr_r = -1;
  if (!uVPA2::pv.SecDone) {
    uVPA2::SecCompute();
  }
  if (!uVPA2::pv.SecOK) {
    return SecUnderPtr_r;
  }
  uScreen::Scr2Abs(uMouse::v.MouseX, uMouse::v.MouseY, ax, ay);
  k = uVPA2::SecAtLabel();
  if (k < 0) {
    k = uVPA2::SecAtPoint(ax, ay);
  }
  if (k < 0 && angle) {
    step = rt::fdiv(6.283185307179586, (double)uVPA2::pv.SecN);
    a = uVPA2::SecAT2((double)ay - uVPA2::pv.SecCY, (double)ax - uVPA2::pv.SecCX) - uVPA2::pv.SecA0;
    while (a < -(step / 2.0)) {
      a = a + 6.283185307179586;
    }
    while (a >= 6.283185307179586 - step / 2.0) {
      a = a - 6.283185307179586;
    }
    k = rt::round_(rt::fdiv(a, step));
    if (k < 0 || k >= uVPA2::pv.SecN) {
      k = -1;
    }
  }
  SecUnderPtr_r = k;
  return SecUnderPtr_r;
}

// 4.1.73: A6 - the centre of the circle of slice k: the homeworld found, else the X
void SecCentre(i16 k, double& cx, double& cy) {
  if (uVPA2::pv.SecHW[k] > 0) {
    cx = (double)rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[uVPA2::pv.SecHW[k]][1];
    cy = (double)rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[uVPA2::pv.SecHW[k]][2];
  } else {
    cx = uVPA2::pv.SecCX + uVPA2::pv.SecR0 * rt::cos_(uVPA2::pv.SecA0 + rt::fdiv((double)(k * 2) * 3.141592653589793, (double)uVPA2::pv.SecN));
    cy = uVPA2::pv.SecCY + uVPA2::pv.SecR0 * rt::sin_(uVPA2::pv.SecA0 + rt::fdiv((double)(k * 2) * 3.141592653589793, (double)uVPA2::pv.SecN));
  }
}

// 4.1.73: A6 - the circle of slice k on the map (white, solid)
void SecDrawCircle(i16 k) {
  double cx;
  double cy;
  i16 xx;
  i16 yy;
  uVPA2::SecCentre(k, cx, cy);
  uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
  uScreen::Abs2Scr(rt::round_(cx), rt::round_(cy), xx, yy);
  uptcgraph::SetColor(uptcgraph::White);
  uVPA2::DrawWCircle(xx, yy, uAuxF::MinL(30000, rt::idiv((i32)uVPA2::pv.SecRad[k] * uScreen::v.ratio2, uScreen::v.ratio1)));
  uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
}

// 4.1.73: A6 - Ctrl-H: the radius of the circle of slice k, typed in the panel; Yes = changed
Bool SecEditRad(i16 k) {
  rt::PStr<255> ss;
  i16 v_;
  i16 code;
  Bool SecEditRad_r;
  SecEditRad_r = uAuxF::No;
  uVPA2::PanLine(uptcgraph::Yellow, rt::PStr<255>(rt::lit("HW circle [ly]:")));
  rt::sassign(ss, rt::sv(uScreen::GetStrMore(uScreen::MX0, uVPA2::pv.PanY, 4, rt::PStr<40>(rt::sv(uStrF::NStr0(uVPA2::pv.SecRad[k]))))));
  if (uScreen::v.GetStrKey == 27) {
    return SecEditRad_r;
  }
  uStrF::Trim(ss);
  rt::val(rt::sv(ss), v_, code);
  if ((code != 0 || v_ < 1) || v_ > 3000) {
    return SecEditRad_r;
  }
  if (v_ == uVPA2::pv.SecRad[k]) {
    return SecEditRad_r;
  }
  uVPA2::pv.SecRad[k] = v_;
  uVPA2::SecLabSave();
  SecEditRad_r = uAuxF::Yes;
  return SecEditRad_r;
}

// 4.1.73: A6 - Ctrl-H on layer B with the pointer in a slice circle (or on its name)
void SecCircle() {
  i16 k;
  k = uVPA2::SecUnderPtr(uAuxF::No);
  if (k < 0) {
    return;
  }
  uVPA2::DrawMap(uAuxF::Yes);
  uVPA2::SecDrawCircle(k);
  uVPA2::SecPanel(k);
  uVPA2::SecEditRad(k);
  uVPA2::pv.SecPanK = 0;
  uVPA2::PanClear();
  uVPA2::DrawMap(uAuxF::Yes);
}

// 4.1.66: Ctrl-L - the homeworld of the slice under the pointer by hand.
// 4.1.73: A6 - now Ctrl-J, and only the planets INSIDE the circle of the slice (around the
// homeworld found, else around the X) can be chosen: arrows or a click choose, Enter,
// Ctrl-Enter or a double click set, Del back to the guess, Ctrl-H the circle, Esc back
struct SecChooseHW_F {
  i16 ax;
  i16 ay;
  i16 k;
  i16 i;
  i16 j;
  i16 n;
  i16 cur;
  i16 top;
  i16 xx;
  i16 yy;
  double cx;
  double cy;
  double d;
  double td;
  rt::Arr<i16,1,250> pl;
  rt::Arr<double,1,250> dd;
  u16 kk;
  i32 lt;
  static constexpr int NMax = 250;
  void Build() {
    i16 q;
    i16 jj;
    i16 tq;
    n = 0;
    for (rt::Up f73(q, 1, uVPACC::NUM_PLANETS); f73.go; f73.next()) {
      {
        auto& w31 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
        if (w31.xyplan[q][1] >= 0 && !uVPAData::NuPlanetoid(q)) {
          d = rt::sqrt_(rt::fsqr((double)w31.xyplan[q][1] - cx) + rt::fsqr((double)w31.xyplan[q][2] - cy));
          if (d > (double)uVPA2::pv.SecRad[k]) {
            continue;
          }
          if (n < NMax) {
            ++n;
          } else if (d >= dd[n]) {
            continue;
          }
          pl[n] = q;
          dd[n] = d;
          jj = n;
          while (jj > 1 && dd[jj - 1] > dd[jj]) {
            tq = pl[jj];
            pl[jj] = pl[jj - 1];
            pl[jj - 1] = tq;
            td = dd[jj];
            dd[jj] = dd[jj - 1];
            dd[jj - 1] = td;
            --jj;
          }
        }
      }
    }
    cur = 1;
    top = 1;
    for (rt::Up f74(q, 1, n); f74.go; f74.next()) {
      if (pl[q] == uVPA2::pv.SecHW[k]) {
        cur = q;
      }
    }
  }
  void run() {
    k = uVPA2::SecUnderPtr(uAuxF::Yes);
    if (k < 0) {
      return;
    }
    if (k == 0) {
      uScreen::Clear(0, 464, uScreen::SMX, 479);
      uptcgraph::SetColor(uptcgraph::Yellow);
      uptcgraph::OutTextXY(4, 466, rt::PStr<255>(rt::lit("Ctrl-J: your own slice - put the cursor into another")));
      return;
    }
    lt = 0;
    uVPA2::SecCentre(k, cx, cy);
    Build();
    uMouse::c.ClickKeys = uAuxF::Yes;
    do {
      uVPA2::DrawMap(uAuxF::Yes);
      uVPA2::SecDrawCircle(k);
      uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
      if (n > 0) {
        uScreen::Abs2Scr(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[pl[cur]][1], rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[pl[cur]][2], xx, yy);
        uptcgraph::SetColor(uptcgraph::Yellow);
        uptcgraph::Circle(xx, yy, 7);
      } else {
        uScreen::Clear(0, 464, uScreen::SMX, 479);
        uptcgraph::SetColor(uptcgraph::Yellow);
        uptcgraph::OutTextXY(4, 466, rt::PStr<255>(rt::lit("No planet in the circle - enlarge it with Ctrl-H")));
      }
      uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
      uVPA2::PanClear();
      uVPA2::PanLine(uptcgraph::Yellow, rt::cat(rt::lit("Slice "), rt::sv(uVPA2::SecName(k)), rt::lit(": homeworld")));
      uVPA2::PanLine(uptcgraph::LightGray, rt::cat(rt::lit("HW circle: "), rt::sv(uStrF::NStr0(uVPA2::pv.SecRad[k])), rt::lit(" ly")));
      if (n == 0) {
        uVPA2::PanLine(uptcgraph::LightRed, rt::PStr<255>(rt::lit("No planet in the")));
        uVPA2::PanLine(uptcgraph::LightRed, rt::PStr<255>(rt::lit("circle - enlarge")));
        uVPA2::PanLine(uptcgraph::LightRed, rt::PStr<255>(rt::lit("it with Ctrl-H")));
      }
      if (cur < top) {
        top = cur;
      }
      if (cur > top + 9) {
        top = cur - 9;
      }
      for (rt::Up f75(i, top, uAuxF::Min(n, top + 9)); f75.go; f75.next()) {
        uVPA2::PanLine(uAuxF::IIF(i == cur, uptcgraph::White, uptcgraph::DarkGray), rt::cat(rt::sv(uStrF::NStr0(pl[i])), rt::lit("  "), rt::sv(uStrF::NStr0(rt::round_(dd[i]))), rt::lit(" ly"), rt::sv(rt::copy(rt::lit(" *"), 1, 2 * (int)(pl[i] == uVPA2::pv.SecSet[k])))));
      }
      if (n > 0) {
        uVPA2::PanLine(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Up/Down, click:")));
        uVPA2::PanLine(uptcgraph::LightGray, rt::PStr<255>(rt::lit("  planet")));
        uVPA2::PanLine(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Enter, Ctrl-Enter,")));
        uVPA2::PanLine(uptcgraph::LightGray, rt::PStr<255>(rt::lit("double click: set")));
      }
      uVPA2::PanLine(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Ctrl-H: circle")));
      uVPA2::PanLine(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Del: the guess")));
      uVPA2::PanLine(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Esc: back")));
      kk = uKeyboard::ReadKey();
      if (kk == 8 && uVPA2::SecCtrlH()) {
        // Ctrl-H (not Backspace): the circle
        uMouse::c.ClickKeys = uAuxF::No;
        if (uVPA2::SecEditRad(k)) {
          Build();
        }
        uMouse::c.ClickKeys = uAuxF::Yes;
        kk = 0;
      }
      if (kk == 10) {
        kk = 13;
      }
      if (kk == 13 && n == 0) {
        kk = 0;
      }
      if (kk == 64768 && n > 0) {
        // a click picks the nearest planet in the circle; again or with Ctrl: set
        uScreen::Scr2Abs(uMouse::v.MouseX, uMouse::v.MouseY, ax, ay);
        if (rt::fsqr((double)(1.0f * (float)ax) - cx) + rt::fsqr((double)(1.0f * (float)ay) - cy) <= (double)rt::fsqr(1.0f * (float)uVPA2::pv.SecRad[k] + 5.0f)) {
          j = cur;
          d = 1000000000000.0;
          for (rt::Up f76(i, 1, n); f76.go; f76.next()) {
            td = (double)(rt::fsqr(1.0f * (float)rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[pl[i]][1] - (float)ax) + rt::fsqr(1.0f * (float)rt::nn(rt::nn(uVPAData::v.TTurn)->data)->xyplan[pl[i]][2] - (float)ay));
            if (td < d) {
              d = td;
              j = i;
            }
          }
          if (j == cur && ((uKeyboard::KbdFlags() & uKeyboard::KbdCtrl) != 0 || ((i64)uTPCompat::MsTimer() - lt >= 0 && (i64)uTPCompat::MsTimer() - lt < 500))) {
            kk = 13;
          }
          cur = j;
          lt = uTPCompat::MsTimer();
        }
      }
      if (n > 0) {
        switch (kk) {
        case 18432: {
          if (cur > 1) {
            --cur;
          }
          break;
        }
        case 20480: {
          if (cur < n) {
            ++cur;
          }
          break;
        }
        case 18688: {
          cur = uAuxF::Max(1, cur - 10);
          break;
        }
        case 20736: {
          cur = uAuxF::Min(n, cur + 10);
          break;
        }
        }
      }
    } while (!((kk == 13 || kk == 27) || kk == 21248));
    uMouse::c.ClickKeys = uAuxF::No;
    if (kk != 27) {
      if (kk == 13) {
        uVPA2::pv.SecSet[k] = pl[cur];
      } else {
        uVPA2::pv.SecSet[k] = 0;
      }
      uVPA2::SecLabSave();
      uVPA2::pv.SecDone = uAuxF::No;
    }
    uVPA2::pv.SecPanK = 0;
    uVPA2::PanClear();
    uVPA2::DrawMap(uAuxF::Yes);
  }
};
void SecChooseHW() {
  SecChooseHW_F f_{};
  f_.run();
}

// 4.1.42: Ctrl-K - the player names the slice under the cursor
void SecLabel() {
  i16 ax;
  i16 ay;
  i16 k;
  double a;
  double step;
  rt::PStr<40> s;
  if (!uVPA2::pv.SecDone) {
    uVPA2::SecCompute();
  }
  if (!uVPA2::pv.SecOK) {
    return;
  }
  uScreen::Scr2Abs(uMouse::v.MouseX, uMouse::v.MouseY, ax, ay);
  step = rt::fdiv(6.283185307179586, (double)uVPA2::pv.SecN);
  a = uVPA2::SecAT2((double)ay - uVPA2::pv.SecCY, (double)ax - uVPA2::pv.SecCX) - uVPA2::pv.SecA0;
  while (a < -(step / 2.0)) {
    a = a + 6.283185307179586;
  }
  while (a >= 6.283185307179586 - step / 2.0) {
    a = a - 6.283185307179586;
  }
  k = rt::round_(rt::fdiv(a, step));
  if (uVPA2::SecAtLabel() >= 0) {
    k = uVPA2::SecAtLabel();
  } else if (uVPA2::SecAtPoint(ax, ay) >= 0) {
    k = uVPA2::SecAtPoint(ax, ay);
  }
  if (k < 0 || k >= uVPA2::pv.SecN) {
    return;
  }
  uScreen::Clear(0, 464, uScreen::SMX, 479);
  uptcgraph::SetColor(uptcgraph::Yellow);
  if (k == 0) {
    uptcgraph::OutTextXY(4, 466, rt::PStr<255>(rt::lit("Ctrl-K: this is your own slice - put the cursor into another")));
    return;
  }
  uScreen::Clear(0, 464, uScreen::SMX, 479);
  uVPA2::SecPanel(k);
  // 4.1.66: typed in the panel on the right
  uVPA2::PanLine(uptcgraph::Yellow, rt::PStr<255>(rt::lit("Name (empty: auto):")));
  rt::sassign(s, rt::sv(uScreen::GetStrMore(uScreen::MX0, uVPA2::pv.PanY, 16, rt::PStr<40>(rt::sv(uVPA2::pv.SecLab[k])))));
  uVPA2::pv.SecPanK = 0;
  if (uScreen::v.GetStrKey == 27) {
    uVPA2::PanClear();
    return;
  }
  uStrF::Trim(rt::as<rt::PStr<255>>(s));
  uVPA2::DrawSectors(uAuxF::Yes);
  rt::sassign(uVPA2::pv.SecLab[k], rt::sv(s));
  uVPA2::SecLabSave();
  uScreen::HalfPage();
}

// 1.0.42: where the nebulas begin and end: a dashed line around them.  Circles that overlap are one cloud: what lies inside of
// another circle is left out
struct EdgeCircle {
  i32 x, y, r1;
};
// 1.0.43: gap: every how many dashes one is drawn
// first: only the first circle is drawn, the others take away what lies inside of them
static void DrawEdge(const std::vector<EdgeCircle>& a, int gap, bool first = false) {
  const double scale = (double)uScreen::v.ratio2 / uScreen::v.ratio1, size = uScreen::c.MapSize;
  const Bool wrap = uScreen::c.MapWrap;
  const auto diff = [&](double d) { return wrap && size > 0 ? d - size * std::round(d / size) : d; };
  const int images = wrap && uScreen::c.ratioN == 1 ? 1 : 0;
  for (size_t i = 0; i < (first ? 1 : a.size()); i++) {
    const auto& n = a[i];
    struct Near { double x, y, r2; };
    std::vector<Near> near;
    for (size_t j = 0; j < a.size(); j++) {
      const double dx = diff(a[j].x - n.x), dy = diff(a[j].y - n.y), sum = (double)a[j].r1 + n.r1;
      if (j != i && dx * dx + dy * dy < sum * sum && !(j > i && dx == 0 && dy == 0 && a[j].r1 == n.r1)) {
        near.push_back({dx, dy, (double)a[j].r1 * a[j].r1 + (dx == 0 && dy == 0 && a[j].r1 == n.r1 ? 1 : 0)});      // two alike: once
      }
    }
    i16 cx, cy;
    uScreen::Abs2Scr((i16)n.x, (i16)n.y, cx, cy);
    const double r = n.r1 * scale;
    const int steps = std::max(12, (int)std::lround(2 * 3.141592653589793 * r));
    const int dashes = std::max(2, steps / 10);            // whole dashes all around
    for (int k = 0; k < steps; k++) {
      if (gap == 0 ? k % 6 > 1 : (i64)k * dashes * 2 / steps % gap != 0) {      // 1.0.50: 0 = dots, 1 = a whole line
        continue;
      }
      const double w = 2 * 3.141592653589793 * k / steps, ux = std::cos(w), uy = std::sin(w);
      const int px = cx + (int)std::lround(ux * r), py = cy - (int)std::lround(uy * r);
      for (int ix = -images; ix <= images; ix++) {
        for (int iy = -images; iy <= images; iy++) {
          const int sx = px + ix * uScreen::c.MapSSize, sy = py + iy * uScreen::c.MapSSize;
          if (sx < 0 || sx > uScreen::SMX || sy < 0 || sy > 479) {
            continue;
          }
          bool in = false;
          for (const auto& q : near) {
            const double dx = ux * n.r1 - q.x, dy = uy * n.r1 - q.y;
            if (dx * dx + dy * dy < q.r2) {
              in = true;
              break;
            }
          }
          if (!in) {
            uptcgraph::PutPixel(sx, sy, uptcgraph::GetColor());
          }
        }
      }
    }
  }
}

static void DrawNebulaEdge() {
  std::vector<EdgeCircle> a;
  for (i16 i = 1; i <= uNuGame::v.NuStN; i++) {
    if (uNuGame::v.NuSt[i].kind == uNuGame::stNebula && uNuGame::v.NuSt[i].r1 > 0) {
      a.push_back({uNuGame::v.NuSt[i].x, uNuGame::v.NuSt[i].y, uNuGame::v.NuSt[i].r1});
    }
  }
  DrawEdge(a, 2);
}

// Shift-J: the net of the own trade stations.  1.0.50: one circle of 100 ly for each: whole line = where it is, dots = the goal of its
// tug.  Circles that touch: these stations reach each other.  Green = has its way to the Galactic Trade Station, orange = has none
struct TradeSeg {                                          // money from one place to the next one; 0 = only a link
  i16 x1, y1, x2, y2;
  i32 mc;
  i16 base = 0;                                            // the line of a base (at x1,y1) with its money:
  u8 how = 0;                                              // 1 sends, 2 does not send, 3 sends and nobody gets it, 4 the station is off
  i32 has = 0;
  bool operator==(const TradeSeg& o) const { return x1 == o.x1 && y1 == o.y1 && x2 == o.x2 && y2 == o.y2 && mc == o.mc && base == o.base && how == o.how && has == o.has; }
};
struct TradePay { i16 from, to; i32 mc; bool gts; };        // a planet, or minus the number of a station; gts: a galactic one gets it
struct TradeDrawn {
  std::vector<uNuRules::TradeSt> now, goal;
  std::vector<TradeSeg> seg;
  std::vector<TradePay> pay;
  std::vector<std::pair<i16, u8>> base;                    // planet: 0 without the net, 1 with the goals of the tugs, 2 now
  bool operator==(const TradeDrawn& o) const {
    const auto st = [](const uNuRules::TradeSt& a, const uNuRules::TradeSt& b) { return a.ship == b.ship && a.x == b.x && a.y == b.y && a.why == b.why && a.net == b.net && a.linked == b.linked && a.alone == b.alone && a.goal == b.goal; };
    return base == o.base && seg == o.seg && std::equal(now.begin(), now.end(), o.now.begin(), o.now.end(), st) && std::equal(goal.begin(), goal.end(), o.goal.begin(), o.goal.end(), st);
  }
};
static TradeDrawn TradeShown;
static bool TradeCheck = false, TradePanel = false;

static bool TradeFine(const uNuRules::TradeSt& q) {
  return q.net != 0 && q.linked && !q.alone;
}

// which way the money goes in this turn: the bases with Send Megacredits share it evenly among all that receive in the same net:
// bases with Receive Megacredits and all stations with Receive Money (Living Guide to HomeSector).  The way over the stations is the shortest one
static void TradeFlow(TradeDrawn& t) {
  const auto& d = *rt::nn(rt::nn(uVPAData::v.TTurn)->data);
  std::vector<const uNuRules::TradeSt*> st;
  for (const auto& q : t.now) {
    if (!q.goal && q.net != 0) {
      st.push_back(&q);
    }
  }
  const auto dist = [](i32 a, i32 b, i32 c, i32 e) { return uVPAData::Distance2((i16)a, (i16)b, (i16)c, (i16)e); };
  const size_t n = st.size();
  const auto add = [&](i16 x1, i16 y1, i16 x2, i16 y2, i32 mc) {
    for (TradeSeg& g : t.seg) {
      if ((g.x1 == x1 && g.y1 == y1 && g.x2 == x2 && g.y2 == y2) || (g.mc == 0 && g.x1 == x2 && g.y1 == y2 && g.x2 == x1 && g.y2 == y1)) {
        g.x1 = x1;
        g.y1 = y1;
        g.x2 = x2;
        g.y2 = y2;
        g.mc += mc;
        return;
      }
    }
    t.seg.push_back({x1, y1, x2, y2, mc});
  };
  for (size_t i = 0; i < n; i++) {
    for (size_t j = i + 1; j < n; j++) {
      if (dist(st[i]->x, st[i]->y, st[j]->x, st[j]->y) <= uNuRules::TradeLink2) {
        add(st[i]->x, st[i]->y, st[j]->x, st[j]->y, 0);
      }
    }
  }
  struct End { i16 id; size_t at; i32 mc; };
  std::vector<End> give, take;
  for (const auto& b : t.base) {
    const i16 x = d.xyplan[b.first][1], y = d.xyplan[b.first][2];
    size_t at = n;
    for (size_t i = 0; i < n; i++) {
      if (dist(x, y, st[i]->x, st[i]->y) <= 10000 && (at == n || dist(x, y, st[i]->x, st[i]->y) < dist(x, y, st[at]->x, st[at]->y))) {
        at = i;
      }
    }
    const i16 o = d.base[b.first]->order;
    const i32 has = d.planet[b.first] != nullptr ? std::max<i32>(0, d.planet[b.first]->funds) : 0;
    if (at == n) {
      for (const auto& q : t.now) {
        if (!q.goal && has > 0 && dist(x, y, q.x, q.y) <= 10000) {
          t.seg.push_back({x, y, q.x, q.y, 0, b.first, 4, has});
          break;
        }
      }
      continue;
    }
    t.seg.push_back({x, y, st[at]->x, st[at]->y, 0, o == 8 || has == 0 ? (i16)0 : b.first, o == 8 || has == 0 ? (u8)0 : o == 7 ? (u8)3 : (u8)2, has});
    if (o == 7 && d.planet[b.first] != nullptr && d.planet[b.first]->funds > 0) {
      give.push_back({b.first, at, d.planet[b.first]->funds});
    } else if (o == 8) {
      take.push_back({b.first, at, 0});
    }
  }
  for (size_t i = 0; i < n; i++) {
    const uVPAData::SRec& s = *rt::nn(d.ship[st[i]->ship]);
    if (s.mission == 33) {
      take.push_back({(i16)-st[i]->ship, i, 0});
    } else if (s.mission == 32 && s.credits > 0) {
      give.push_back({(i16)-st[i]->ship, i, s.credits});
    }
  }
  for (const End& a : give) {
    std::vector<double> way(n, 1e18);
    std::vector<size_t> from(n, n);
    std::vector<char> done(n, 0);
    way[a.at] = 0;
    for (size_t round = 0; round < n; round++) {
      size_t k = n;
      for (size_t i = 0; i < n; i++) {
        k = !done[i] && way[i] < 1e17 && (k == n || way[i] < way[k]) ? i : k;
      }
      if (k == n) {
        break;
      }
      done[k] = 1;
      for (size_t j = 0; j < n; j++) {
        const i32 q = dist(st[k]->x, st[k]->y, st[j]->x, st[j]->y);
        if (!done[j] && q <= uNuRules::TradeLink2 && way[k] + std::sqrt((double)q) < way[j]) {
          way[j] = way[k] + std::sqrt((double)q);
          from[j] = k;
        }
      }
    }
    i32 many = 0;
    for (const End& b : take) {
      many += done[b.at];
    }
    for (const End& b : take) {
      if (!done[b.at]) {
        continue;
      }
      const i32 mc = a.mc / many;
      t.pay.push_back({a.id, b.id, mc, b.id < 0 && st[b.at]->gts != 0});
      for (TradeSeg& g : t.seg) {
        g.how = g.base == a.id && g.how == 3 ? 1 : g.how;
      }
      if (a.id > 0) {
        add(d.xyplan[a.id][1], d.xyplan[a.id][2], st[a.at]->x, st[a.at]->y, mc);
      }
      for (size_t k = b.at; k != a.at && from[k] < n; k = from[k]) {
        add(st[from[k]]->x, st[from[k]]->y, st[k]->x, st[k]->y, mc);
      }
      if (b.id > 0) {
        add(st[b.at]->x, st[b.at]->y, d.xyplan[b.id][1], d.xyplan[b.id][2], mc);
      }
    }
  }
}

static TradeDrawn TradeNow() {
  TradeDrawn t;
  t.now = uNuRules::TradeNet();
  t.goal = uNuRules::TradeGoals();
  for (i16 p = 1; p <= uVPAData::NUM_PLANETS && !t.now.empty(); p++) {
    const auto& d = *rt::nn(rt::nn(uVPAData::v.TTurn)->data);
    if (d.base[p] != nullptr && d.base[p]->owner == uVPAData::v.player) {
      const i16 n = uNuRules::TradeNear(p, t.now), g = uNuRules::TradeNear(p, t.goal);
      t.base.push_back({p, n >= 0 && t.now[n].linked ? (u8)2 : g >= 0 && t.goal[g].linked ? (u8)1 : (u8)0});
    }
  }
  TradeFlow(t);
  return t;
}

static std::string TradeShort(i32 mc) {                    // 183k
  return mc >= 10000 ? std::to_string((mc + 500) / 1000) + "k" : std::to_string(mc);
}

static void DrawTrade(Bool erase) {
  if (!erase) {
    TradeShown = TradeNow();
  }
  const TradeDrawn& t = TradeShown;
  const auto& d = *rt::nn(rt::nn(uVPAData::v.TTurn)->data);
  const auto col = [&](int c) { uptcgraph::SetColor(erase ? 0 : c); };
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
  uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
  for (const auto& b : t.base) {
    i16 x, y;
    uScreen::Abs2Scr(d.xyplan[b.first][1], d.xyplan[b.first][2], x, y);
    if (x >= 0 && x <= uScreen::SMX && y >= 0 && y <= 479) {
      col(b.second == 2 ? uptcgraph::LightGreen : b.second == 1 ? uptcgraph::Green : uptcgraph::Brown);
      uptcgraph::Circle(x, y, 5);
    }
  }
  const auto mark = [&](const uNuRules::TradeSt& q, int c) {
    i16 x, y;
    uScreen::Abs2Scr(q.x, q.y, x, y);
    if (x >= 6 && x <= uScreen::SMX - 6 && y >= 6 && y <= 473) {
      col(c);
      uptcgraph::Rectangle(x - 3, y - 3, x + 3, y + 3);
      if (q.gts) {
        uptcgraph::Rectangle(x - 5, y - 5, x + 5, y + 5);
      }
    }
  };
  std::vector<std::array<int, 3>> texts;                   // x, y, width
  for (const auto& q : t.now) {                            // not over the stations
    i16 x, y;
    uScreen::Abs2Scr(q.x, q.y, x, y);
    texts.push_back({x - 5, y - 6, 10});
  }
  for (const bool money : {false, true}) {                 // the links grey, the money above them with an arrow
    for (const TradeSeg& g : t.seg) {
      if ((g.mc > 0) != money || (uScreen::c.MapWrap && (std::abs(g.x1 - g.x2) > uScreen::c.MapSize / 2 || std::abs(g.y1 - g.y2) > uScreen::c.MapSize / 2))) {
        continue;                                          // over the seam: no line across the whole map
      }
      i16 x1, y1, x2, y2;
      uScreen::Abs2Scr(g.x1, g.y1, x1, y1);
      uScreen::Abs2Scr(g.x2, g.y2, x2, y2);
      col(g.how == 1 ? uptcgraph::LightGreen : g.how > 1 ? uptcgraph::LightRed : money ? uptcgraph::Yellow : uptcgraph::DarkGray);
      uptcgraph::Line(x1, y1, x2, y2);
      if (g.how > 0 && x1 >= 0 && x1 <= uScreen::SMX && y1 >= 4 && y1 <= 470) {      // beside the base, away from the station
        const std::string l = "$" + std::to_string(g.has) + (g.how == 1 ? " sent #" : g.how == 2 ? " no send #" : g.how == 3 ? " no way #" : " TS off #") + std::to_string(g.base);
        const rt::PStr<255> w(rt::SV(l.data(), (i32)l.size()));
        uptcgraph::SetTextStyle(uptcgraph::SmallFont, uptcgraph::HorizDir, 4);
        const i16 wide = uptcgraph::TextWidth(w);
        bool set = false;
        for (const int dy : {0, -9, 9, -18, 18, -27, 27, -36, 36}) {      // a place where no other text is
          for (const bool left : {x1 < x2, x1 >= x2}) {
            const int lx = left ? x1 - 8 - wide : x1 + 8, ly = y1 - 6 + dy;
            if (set || lx < 0 || lx + wide > uScreen::SMX || ly < 0 || ly > 470 || std::any_of(texts.begin(), texts.end(), [&](const auto& o) { return lx < o[0] + o[2] + 3 && o[0] < lx + wide + 3 && std::abs(ly - o[1]) < 9; })) {
              continue;
            }
            texts.push_back({lx, ly, wide});
            uptcgraph::OutTextXY((i16)lx, (i16)ly, w);
            set = true;
          }
        }
        uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
      }
      const double len = std::hypot((double)x2 - x1, (double)y2 - y1);
      if (!money || len < 8) {
        continue;
      }
      const double ux = (x2 - x1) / len, uy = (y2 - y1) / len, f = std::min(1.0, 0.6 + 4 / len);
      const double ax = x1 + (x2 - x1) * f, ay = y1 + (y2 - y1) * f;
      for (const int side : {-1, 1}) {
        uptcgraph::Line((i16)std::lround(ax), (i16)std::lround(ay), (i16)std::lround(ax - 7 * ux - side * 4 * uy), (i16)std::lround(ay - 7 * uy + side * 4 * ux));
      }
      if (g.how > 0) {
        continue;                                          // its sum stands at the base
      }
      const std::string m = TradeShort(g.mc);
      const double way = len < 40 ? 0.5 : 0.3;              // nearer to the start: two ways at once do not cover each other
      const double mx = x1 + (x2 - x1) * way + (std::abs(ux) > 0.7 ? -8 : 6), my = y1 + (y2 - y1) * way - (std::abs(ux) > 0.7 ? 12 : 4);
      const i16 tx = (i16)std::lround(mx), ty = (i16)std::lround(my);
      if (tx >= 0 && tx + (i16)m.size() * 8 <= uScreen::SMX && ty >= 0 && ty <= 470) {
        uptcgraph::OutTextXY(tx, ty, rt::PStr<255>(rt::SV(m.data(), (i32)m.size())));
      }
    }
  }
  // 1.0.50: a whole circle where a station is, also on tow or at a planet; dots where its tug brings it.  What reaches each other is
  // one area, as the nebulas; green = the area has a Galactic Trade Station.  A station that is off (on tow, at a planet, moves, damaged)
  // reaches nobody: a whole orange circle for itself.  The goals go with goals and with stations that stay
  // and work, not with the place a station leaves
  struct Ring { const uNuRules::TradeSt* q; bool dots, later, green; };
  std::vector<Ring> ring;
  for (const auto& q : t.now) {
    if (!q.goal) {
      const bool stays = std::any_of(t.goal.begin(), t.goal.end(), [&](const auto& o) { return o.ship == q.ship && !o.goal && o.net != 0; });
      ring.push_back({&q, false, stays, false});
    }
  }
  for (const auto& q : t.goal) {
    if (q.goal) {
      ring.push_back({&q, true, q.net != 0, false});
    }
  }
  const auto link = [](const Ring& a, const Ring& b, bool later) {
    return a.q->ship != b.q->ship && (later ? a.later && b.later : !a.dots && !b.dots && a.q->net != 0 && b.q->net != 0) && uVPAData::Distance2(a.q->x, a.q->y, b.q->x, b.q->y) <= uNuRules::TradeLink2;
  };
  for (const bool later : {false, true}) {                 // the net of today, the net to come
    for (size_t i = 0; i < ring.size(); i++) {
      if (!ring[i].q->gts || (later ? !ring[i].later : ring[i].dots)) {
        continue;
      }
      std::vector<size_t> net{i};
      for (size_t h = 0; h < net.size(); h++) {
        for (size_t j = 0; j < ring.size(); j++) {
          if (link(ring[net[h]], ring[j], later) && std::find(net.begin(), net.end(), j) == net.end()) {
            net.push_back(j);
          }
        }
      }
      for (size_t h = 0; h < net.size() && net.size() > 1; h++) {
        ring[net[h]].green = true;
      }
    }
  }
  for (const bool green : {false, true}) {                 // green last: it lies above
    for (const Ring& r : ring) {
      if (r.green != green) {
        continue;
      }
      std::vector<EdgeCircle> e{{r.q->x, r.q->y, 100}};
      for (const Ring& o : ring) {
        if (link(r, o, false) || link(r, o, true)) {
          e.push_back({o.q->x, o.q->y, 100});
        }
      }
      const int c = green ? uptcgraph::LightGreen : uptcgraph::Brown;
      col(c);
      DrawEdge(e, r.dots ? 0 : 1, true);
      mark(*r.q, c);
    }
  }
}

// the map again with the net; what was chosen stays chosen
static void TradeRedraw(bool erase) {
  const u16 lock = uVPAData::c.lock;
  const u16 kind = uVPAData::c.ltype;
  if (erase) {
    uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
    DrawTrade(uAuxF::Yes);
    uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
  }
  uVPA2::MouseMove();
  uVPA2::DrawMap(uAuxF::Yes);
  TradePanel = false;
  if (lock != 0 && (kind == uVPAData::LockS || kind == uVPAData::LockP)) {
    uVPAData::c.force = lock;
    uScreen::c.ForceKey = 13;
  }
}

static rt::PStr<255> TradeStr(const std::string& s) {
  return rt::PStr<255>(rt::SV(s.data(), (i32)s.size()));
}

static void TradeText(i16 y, int c, const std::string& s) {
  uptcgraph::SetColor(c);
  uptcgraph::OutTextXY(uScreen::MX0, y, TradeStr(s));
}

static double TradeWay(i32 a, i32 b, i32 c, i32 e) {
  return std::sqrt((double)uVPAData::Distance2((i16)a, (i16)b, (i16)c, (i16)e));
}

static std::string Trade1(double v) {                      // 191.2
  char b[32];
  std::snprintf(b, sizeof b, "%.1f", v);
  return b;
}

// the fuel of the tug for the whole way at warp 3, and the turns
static i32 TradeFuel(i16 tug, i16& turns) {
  uVPAData::SRec& s = *rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[tug]);
  const uVPAData::SRec keep = s;
  i32 all = 0;
  turns = 0;
  s.warp = 3;
  while ((s.wx != 0 || s.wy != 0) && turns < 99) {
    i16 burn = 0, eta = 0;
    uVPAData::CalcMovement(&s, uVPAData::StdTowPtr(s), burn, eta);
    if (burn >= 20000) {
      all = -1;
      break;
    }
    const i16 b = std::max<i16>(burn, 0);
    all += b;
    turns++;
    const double way = std::hypot((double)s.wx, (double)s.wy);
    const i16 mx = way <= 9.5 ? s.wx : (i16)std::lround(s.wx * 9 / way), my = way <= 9.5 ? s.wy : (i16)std::lround(s.wy * 9 / way);
    s.x += mx;
    s.y += my;
    s.wx -= mx;
    s.wy -= my;
    s.fuel = std::max<i16>(1, s.fuel - b);                 // the tow needs fuel for the rule, the sum says if it is enough
  }
  s = keep;
  return all;
}

// one station: where it is or where its tug goes, and what that is worth
struct TradeLine { int color; std::string text; };
static std::vector<TradeLine> TradeFacts(i16 st, i16 tug) {
  std::vector<TradeLine> l;
  const TradeDrawn t = TradeNow();
  const auto g = std::find_if(t.goal.begin(), t.goal.end(), [&](const auto& o) { return o.ship == st; });
  if (g == t.goal.end()) {
    return l;
  }
  constexpr int ok = uptcgraph::LightGreen, no = uptcgraph::Brown;
  const auto& d = *rt::nn(rt::nn(uVPAData::v.TTurn)->data);
  if (g->goal && tug > 0) {
    const uVPAData::SRec& s = *rt::nn(d.ship[tug]);
    i16 turns = 0;
    const i32 fuel = TradeFuel(tug, turns);
    l.push_back({uptcgraph::LightCyan, "Goal (" + std::to_string(g->x) + "," + std::to_string(g->y) + ") " + Trade1(TradeWay(s.x, s.y, g->x, g->y)) + " ly"});
    l.push_back({turns <= uNuRules::TradeTurns && fuel >= 0 && fuel < s.fuel ? ok : no, "W3: " + std::to_string(turns) + (turns == 1 ? " turn" : " turns") + (fuel < 0 ? std::string(", fuel ?") : ", fuel " + std::to_string(fuel) + "/" + std::to_string(s.fuel))});
  } else {
    l.push_back({uptcgraph::LightCyan, "Here (" + std::to_string(g->x) + "," + std::to_string(g->y) + ")"});
    l.push_back({g->why == uNuRules::tradeOK ? ok : no, g->why == uNuRules::tradeOK ? "Works" : g->why == uNuRules::tradePlanet ? "OFF: at a planet" : g->why == uNuRules::tradeTowed ? "OFF: on tow" : g->why == uNuRules::tradeMoves ? "OFF: set warp 0" : "OFF: damaged"});
  }
  if (g->net == 0) {
    if (g->goal) {
      l.push_back({no, "At a planet: does not work"});
    }
    return l;
  }
  int n = 0, fresh = 0;
  std::string ids;
  for (const auto& b : t.base) {
    const i16 px = d.xyplan[b.first][1], py = d.xyplan[b.first][2];
    if (uVPAData::Distance2(g->x, g->y, px, py) <= 10000) {
      n++;
      fresh += std::none_of(t.goal.begin(), t.goal.end(), [&](const auto& o) { return o.ship != st && o.net != 0 && uVPAData::Distance2(o.x, o.y, px, py) <= 10000; });
      if (n <= 4) {
        ids += " " + std::to_string(b.first);
      }
    }
  }
  l.push_back({fresh > 0 ? ok : no, "Bases " + std::to_string(n) + ", new " + std::to_string(fresh) + (n > 0 ? ":" + ids + (n > 4 ? " .." : "") : "")});
  // the next station that will work, and the shortest gap to the net of the galactic one
  const uNuRules::TradeSt *next = nullptr, *from = nullptr, *to = nullptr;
  double way = 1e9, gap = 1e9;
  Bool gts = false;
  for (const auto& o : t.goal) {
    gts = gts || o.gts;
    if (o.ship != st && o.net != 0) {
      if (const double w = TradeWay(g->x, g->y, o.x, o.y); w < way) {
        way = w;
        next = &o;
      }
    }
  }
  if (!TradeFine(*g)) {
    for (const auto& i : t.goal) {
      for (const auto& o : t.goal) {
        if (i.net == g->net && o.net != 0 && o.net != g->net && (o.linked || g->linked)) {
          if (const double w = TradeWay(i.x, i.y, o.x, o.y); w < gap) {
            gap = w;
            from = &i;
            to = &o;
          }
        }
      }
    }
  }
  if (TradeFine(*g)) {
    l.push_back({ok, gts ? "GTS: connected" : "Connected (you have no GTS)"});
  } else if (to != nullptr) {
    l.push_back({no, "No link: S" + std::to_string(from->ship) + "-S" + std::to_string(to->ship) + " " + Trade1(gap - 199.9) + " ly too far"});
  } else {
    l.push_back({no, "No GTS works"});
  }
  if (next != nullptr) {
    l.push_back({way * way <= uNuRules::TradeLink2 ? ok : no, "Next S" + std::to_string(next->ship) + ": " + Trade1(way) + " ly"});
  }
  return l;
}

// 1.0.50: the money on the planets with a base in the circle: all of it can be sent at once (starbase order Send Megacredits)
static i32 TradeMoney(const TradeDrawn& t, i16 x, i16 y) {
  const auto& d = *rt::nn(rt::nn(uVPAData::v.TTurn)->data);
  i32 m = 0;
  for (const auto& b : t.base) {
    if (d.planet[b.first] != nullptr && uVPAData::Distance2(x, y, d.xyplan[b.first][1], d.xyplan[b.first][2]) <= 10000) {
      m += std::max<i32>(0, d.planet[b.first]->funds);
    }
  }
  return m;
}

// the most gigacredits in a turn: 1 for each 100 million colonists that all own planets can carry, rounded up (Living Guide to
// HomeSector, planets.flarum.cloud/d/50)
static i32 TradeMost() {
  const auto& d = *rt::nn(rt::nn(uVPAData::v.TTurn)->data);
  i64 all = 0;
  for (i16 p = 1; p <= uVPAData::NUM_PLANETS; p++) {
    uVPAData::PRec* q = d.planet[p];
    if (q != nullptr && q->owner == uVPAData::v.player && q->climate >= 0) {
      i32 colo, ming, most = 0, grow, maxnat, grownat, a, b, c, e;
      uVPAData::CalcMaxPop(q, colo, ming, most, grow, maxnat, grownat, a, b, c, e);
      all += std::max<i32>(0, most);                       // clans of 100
    }
  }
  const double said = uNuGame::v.NuCapacity;               // the number of planets.nu: in clans or in colonists
  if (said > 0) {
    return (i32)std::ceil(said / (said > 10.0 * all ? 1e8 : 1e6));
  }
  return (i32)((all + 999999) / 1000000);
}

// what the galactic stations get: every full 10000 MC becomes 1 gigacredit, up to the most of a turn and the percentage in the
// friendly code of the station; the rest stays aboard (seen in a real turn: 46340 sent, 40000 exchanged, 6340 left)
static void TradeSumMoney(i16 y) {
  const TradeDrawn t = TradeNow();
  const auto& d = *rt::nn(rt::nn(uVPAData::v.TTurn)->data);
  i32 has = 0, sent = 0, can = 0;
  int gts = 0;
  bool gets = false;
  int part = 100;
  bool code = true;
  for (const auto& q : t.goal) {
    if (q.gts) {
      const auto& f = d.ship[q.ship]->fcode;
      int v = 0;
      for (int i = 1; i <= 3; i++) {
        code = code && f[i] >= '0' && f[i] <= '9';
        v = v * 10 + (f[i] - '0');
      }
      part = std::min(part, v);
      has += std::max<i32>(0, d.ship[q.ship]->credits);
      gts++;
      gets = gets || d.ship[q.ship]->mission == 33;
    }
  }
  if (gts == 0) {
    return;
  }
  for (const auto& b : t.base) {
    const i32 m = d.planet[b.first] != nullptr ? std::max<i32>(0, d.planet[b.first]->funds) : 0;
    can += b.second > 0 ? m : 0;
  }
  for (const TradePay& q : t.pay) {
    sent += q.gts ? q.mc : 0;
  }
  const i32 most = TradeMost();
  const auto line = [&](i16 yy, int c, const char* name, i32 m) {
    std::string n = std::to_string(m), l = name;
    l.append(n.size() < 9 ? 9 - n.size() : 1, ' ');
    TradeText(yy, c, l + n + " = " + std::to_string(std::min<i64>(most, (code ? (i64)m * part / 100 : m) / 10000)) + " GC");
  };
  TradeText(y, uptcgraph::Yellow, "GTS gets, with " + std::to_string(has) + " aboard");
  if (!gets) {
    TradeText(y + 10, uptcgraph::Brown, "nothing: set Receive Money");
  } else {
    line(y + 10, uptcgraph::LightGray, "this turn", sent + has);
  }
  line(y + 20, uptcgraph::LightGreen, "possible ", can + has);
  TradeText(y + 30, uptcgraph::LightGray, "at most " + std::to_string(most) + " GC in a turn");
  if (!code || part < 100) {
    TradeText(y + 40, uptcgraph::Yellow, !code ? std::string("GTS FCode = percent, set 100") : "GTS FCode: only " + std::to_string(part) + " percent");
  }
}

// 1.0.49: what keeps the money from the galactic station, in red
static i16 TradeErrors(i16 y) {
  const TradeDrawn t = TradeNow();
  const auto& d = *rt::nn(rt::nn(uVPAData::v.TTurn)->data);
  struct Fault { const char* name; i32 mc; std::vector<std::pair<i32, std::string>> who; };
  Fault idle{"BASE no send", 0, {}}, lost{"BASE no way", 0, {}}, off{"TS off", 0, {}}, full{"TS no send", 0, {}}, takes{"TS receives", 0, {}}, deaf{"GTS no receive", 0, {}};
  const auto note = [](Fault& f, i32 mc, const std::string& who) {
    f.mc += mc;
    f.who.push_back({mc, who});
  };
  i32 sends = 0;
  bool gets = false;
  for (const auto& b : t.base) {
    const i32 m = d.planet[b.first] != nullptr ? std::max<i32>(0, d.planet[b.first]->funds) : 0;
    const i16 o = d.base[b.first]->order;
    const std::string id = "P" + std::to_string(b.first);
    if (m > 0 && o == 7) {
      sends += m;
      if (std::none_of(t.pay.begin(), t.pay.end(), [&](const auto& q) { return q.from == b.first; })) {
        note(lost, m, id);
      }
    } else if (m > 0 && o != 8 && b.second == 2) {
      note(idle, m, id);
    }
  }
  std::vector<i16> seen;
  for (const auto& q : t.now) {
    if (q.goal) {
      continue;
    }
    const uVPAData::SRec& s = *rt::nn(d.ship[q.ship]);
    const std::string id = "S" + std::to_string(q.ship);
    if (q.gts) {
      gets = gets || (s.mission == 33 && q.net != 0);
      if (s.mission != 33 || q.net == 0) {
        deaf.who.push_back({0, id + (q.net == 0 ? " off" : "")});
      }
      continue;
    }
    if (q.net != 0 && s.mission == 33) {                   // it gets a share that then lies in the station
      i32 m = 0;
      for (const TradePay& a : t.pay) {
        m += a.to == -q.ship ? a.mc : 0;
      }
      note(takes, m, id);
    } else if (s.credits > 0 && s.mission != 32) {
      note(full, s.credits, id);
    }
    if (q.net == 0) {                                      // the bases only this one could link
      i32 m = 0;
      for (const auto& b : t.base) {
        if (b.second != 2 && d.planet[b.first] != nullptr && uVPAData::Distance2(q.x, q.y, d.xyplan[b.first][1], d.xyplan[b.first][2]) <= 10000 && std::find(seen.begin(), seen.end(), b.first) == seen.end()) {
          seen.push_back(b.first);
          m += std::max<i32>(0, d.planet[b.first]->funds);
        }
      }
      note(off, m, id);
    }
  }
  deaf.mc = gets ? 0 : sends;
  for (Fault* f : {&deaf, &takes, &off, &lost, &full, &idle}) {
    if (f->who.empty()) {
      continue;
    }
    TradeText(y, uptcgraph::LightRed, std::string(f->name) + ": $" + std::to_string(f->mc) + " blocked");
    if (f == &off || f == &lost || f == &idle) {           // the map shows which ones
      y += 10;
      continue;
    }
    std::stable_sort(f->who.begin(), f->who.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    std::string l = " ";
    size_t n = 0;
    for (; n < f->who.size() && l.size() + f->who[n].second.size() < 26; n++) {
      l += " " + f->who[n].second;
    }
    TradeText(y + 9, uptcgraph::LightRed, l + (n < f->who.size() ? " +" + std::to_string(f->who.size() - n) : ""));
    y += 20;
  }
  return y;
}

static void TradeSum(i16 y) {
  const TradeDrawn t = TradeNow();
  int now = 0, plan = 0, fine = 0;
  for (const auto& b : t.base) {
    now += b.second == 2;
    plan += b.second > 0;
  }
  for (const auto& q : t.goal) {
    fine += TradeFine(q);
  }
  const int all = (int)t.goal.size();
  TradeText(y, fine == all ? uptcgraph::LightGreen : uptcgraph::Brown, "Stations linked: " + std::to_string(fine) + " of " + std::to_string(all));
  TradeText(y + 10, uptcgraph::LightGray, "Bases linked: " + std::to_string(now) + (plan != now ? ", then " + std::to_string(plan) : std::string()) + " of " + std::to_string(t.base.size()));
}

// nothing chosen: all stations
static void TradeOverview() {
  const TradeDrawn t = TradeNow();
  i16 y = 72;
  uScreen::ClearInfo();
  uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
  TradeText(y, uptcgraph::Yellow, "TRADE NET");
  y += 12;
  TradeText(y, uptcgraph::LightGray, "                bases       $");
  y += 10;
  const auto& d = *rt::nn(rt::nn(uVPAData::v.TTurn)->data);
  for (const auto& q : t.goal) {
    if (y > 240) {
      break;
    }
    int n = 0;
    for (const auto& b : t.base) {
      n += uVPAData::Distance2(q.x, q.y, d.xyplan[b.first][1], d.xyplan[b.first][2]) <= 10000;
    }
    std::string l = (q.gts ? "GTS " : "TS  ") + std::to_string(q.ship);
    l.resize(8, ' ');
    if (q.goal) {
      i16 tug = 0, turns = 0;
      uNuRules::TradeStation(q.ship, tug);
      l += tug > 0 && TradeFuel(tug, turns) >= 0 ? "tow " + std::to_string(turns) + "t" : std::string("tow");
    } else {
      l += q.why == uNuRules::tradeOK ? "works" : q.why == uNuRules::tradePlanet ? "at planet" : q.why == uNuRules::tradeTowed ? "on tow" : q.why == uNuRules::tradeMoves ? "moves" : "damaged";
    }
    l.resize(18, ' ');
    const std::string bases = std::to_string(n), money = std::to_string(TradeMoney(t, q.x, q.y));
    l += q.net == 0 ? std::string() : std::string(bases.size() < 3 ? 3 - bases.size() : 0, ' ') + bases + std::string(money.size() < 8 ? 8 - money.size() : 1, ' ') + money;
    TradeText(y, TradeFine(q) ? uptcgraph::LightGreen : uptcgraph::Brown, l);
    y += 10;
  }
  TradeSum(y + 6);
  TradeSumMoney(y + 32);
  y = TradeErrors(y + 80);
  y += 6;
  if (y > 408) {
    return;
  }
  TradeText(y, uptcgraph::LightGray, "line: where it is now");
  TradeText(y + 10, uptcgraph::LightGray, "dots: goal of its tug");
  TradeText(y + 20, uptcgraph::LightGreen, "green: touches a GTS");
  TradeText(y + 30, uptcgraph::Brown, "orange: off or no link");
  TradeText(y + 44, uptcgraph::White, "j: to the stations,");
  TradeText(y + 54, uptcgraph::White, "again: move its circle");
}

// a station or its tug is chosen: under the list of the objects
static void TradeList() {
  if (!uVPAData::v.Addon.NU || !uNuGame::c.NuShowJ || uVPAData::c.ltype != uVPAData::LockS || uVPAData::c.distlock != 0 || uVPAData::v.turn != uVPAData::c.today || uVPA2::v.ObjN > 4) {
    return;
  }
  i16 tug = 0;
  const i16 st = uNuRules::TradeStation(uVPAData::c.lock & uVPAData::LockLo, tug);
  if (st == 0) {
    return;
  }
  i16 y = 414;
  uScreen::Clear(uScreen::MX0, y, uScreen::SRX, 470);
  uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
  for (const TradeLine& l : TradeFacts(st, tug)) {
    TradeText(y, l.color, l.text);
    y += 9;
  }
  TradeText(y, uptcgraph::White, tug > 0 ? "j: move the circle" : "j: needs a tug (mission Tow)");
}

// nothing of a station chosen: to the first one; the arrows go on from there
static void TradeFirst() {
  for (i16 k = 1; k <= uVPAData::NUM_SHIPS; k++) {
    if (uNuRules::IsStation(k)) {
      uVPAData::c.force = uVPAData::LockS | k;
      uScreen::c.ForceKey = 13;
      return;
    }
  }
}

// the circle of a station moves with the arrows; Enter gives the goal to the tug.  Meanwhile the goal is really in the ship, so the
// net, the turns and the fuel are the same as later
static void TradeMove(i16 id, i16 st, i16 tug) {
  uVPAData::SRec& s = *rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[tug]);
  const i16 wx0 = s.wx, wy0 = s.wy, warp0 = s.warp;
  const Bool mouse = uMouse::c.MouseDisabled;
  uVPA2::MouseMove();                                      // takes the course and the text of the ship away
  uVPAData::c.lock = 0;
  uMouse::c.MouseDisabled = true;
  if (s.wx == 0 && s.wy == 0) {
    s.warp = 0;
  } else {
    s.warp = 3;
  }
  Bool set = false, done = false;
  std::string note;
  while (!done) {
    uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
    DrawTrade(uAuxF::Yes);
    uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
    uVPA2::DrawMap(uAuxF::Yes);
    uVPA2::CenterMap((i16)(s.x + s.wx), (i16)(s.y + s.wy), uAuxF::No);
    uScreen::ClearInfo();
    uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
    TradeText(72, uptcgraph::Yellow, "MOVE STATION " + std::to_string(st) + ", tug " + std::to_string(tug));
    i16 y = 90;
    for (const TradeLine& l : TradeFacts(st, tug)) {
      TradeText(y, l.color, l.text);
      y += 11;
    }
    if (const auto net = TradeNow(); true) {
      TradeText(148, uptcgraph::LightGray, "Money there: " + std::to_string(TradeMoney(net, (i16)(s.x + s.wx), (i16)(s.y + s.wy))));
    }
    TradeSum(166);
    TradeSumMoney(272);
    TradeText(200, uptcgraph::White, "arrows       1 ly");
    TradeText(210, uptcgraph::White, "Shift+arrows 10 ly");
    TradeText(220, uptcgraph::White, "R            recalculate");
    TradeText(230, uptcgraph::White, "Enter        set, warp 3");
    TradeText(240, uptcgraph::White, "Esc          leave as it was");
    if (!note.empty()) {
      TradeText(258, uptcgraph::Yellow, note);
      note.clear();
    }
    i32 gx = s.x + s.wx, gy = s.y + s.wy;
    do {                                                   // all keys that wait, then one picture
      const u16 ch = uKeyboard::ReadKey();
      const i32 step = (uKeyboard::KbdFlags() & uKeyboard::KbdShft) != 0 ? 10 : 1;
      switch (ch) {
      case 19200: gx -= step; break;
      case 19712: gx += step; break;
      case 18432: gy += step; break;
      case 20480: gy -= step; break;
      case 82: case 114: {
        i16 bx = 0, by = 0;
        s.wx = (i16)(gx - s.x);
        s.wy = (i16)(gy - s.y);
        if (uNuRules::TradeBest(st, bx, by)) {
          gx = bx;
          gy = by;
          note = "best place within 8 turns";
        } else {
          note = "no place within 8 turns";
        }
        break;
      }
      case 13: set = done = true; break;
      case 27: done = true; break;
      }
    } while (!done && uKeyboard::KeyPressed());
    gx = std::min<i32>(9999, std::max<i32>(1, gx));
    gy = std::min<i32>(9999, std::max<i32>(1, gy));
    s.wx = (i16)(gx - s.x);
    s.wy = (i16)(gy - s.y);
    s.warp = s.wx != 0 || s.wy != 0 ? 3 : 0;
  }
  uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
  DrawTrade(uAuxF::Yes);
  uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
  if (!set) {
    s.wx = wx0;
    s.wy = wy0;
    s.warp = warp0;
  } else if (s.wx != wx0 || s.wy != wy0 || s.warp != warp0) {
    uVPAData::ChangeData(uVPAData::Sh, tug);
  }
  uMouse::c.MouseDisabled = mouse;
  uScreen::ClearInfo();
  uVPA2::DrawMap(uAuxF::Yes);
  TradePanel = false;
  uVPAData::c.force = uVPAData::LockS | id;
  uScreen::c.ForceKey = 13;
}

// j: to the first station; at a station with a tug: move its circle
static void TradeGo() {
  if (!uVPAData::v.Addon.NU || uVPAData::c.distlock != 0 || !uNuRules::TradeThere()) {
    return;
  }
  i16 tug = 0;
  const i16 id = uVPAData::c.lock & uVPAData::LockLo;
  const i16 st = uVPAData::c.ltype == uVPAData::LockS ? uNuRules::TradeStation(id, tug) : 0;
  if (!uNuGame::c.NuShowJ) {
    uNuGame::c.NuShowJ = uAuxF::Yes;
    uScreen::WriteShows();
    if (st == 0 || tug == 0) {
      TradeRedraw(false);
    }
  }
  if (st == 0) {
    TradeFirst();
    return;
  }
  if (!uVPAData::c.RWMode || uVPAData::v.turn != uVPAData::c.today || uVPAData::v.SimActive) {
    return;
  }
  if (tug == 0) {
    uScreen::Clear(0, 464, uScreen::SMX, 479);
    uptcgraph::SetColor(uptcgraph::Yellow);
    uptcgraph::OutTextXY(4, 466, rt::PStr<255>(rt::lit("j: no ship tows this station - give one here the mission Tow first")));
    return;
  }
  TradeMove(id, st, tug);
}

struct DrawStellar_F {
  Bool erase;
  i16 i;
  i16 k;
  i16 xx;
  i16 yy;
  i16 r;
  i16 st;
  void SC(u8 c_) {
    if (erase) {
      uptcgraph::SetColor(uptcgraph::Black);
    } else {
      uptcgraph::SetColor(c_);
    }
  }
  void run() {
    uVPA2::NuAddDebris();
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    for (rt::Up f77(i, 1, uNuGame::v.NuStN); f77.go; f77.next()) {
      {
        auto& w32 = uNuGame::v.NuSt[i];
        uScreen::Abs2Scr(w32.x, w32.y, xx, yy);
        switch (w32.kind) {
        case uNuGame::stDebris: {
          // 4.1.10
          SC(uptcgraph::Brown);
          uVPA2::DrawWCircle(xx, yy, rt::idiv((i64)(i32)w32.r1 * uScreen::v.ratio2, uScreen::v.ratio1));
          break;
        }
        case uNuGame::stStar: {
          r = rt::idiv((i64)(i32)w32.r1 * uScreen::v.ratio2, uScreen::v.ratio1);
          SC(uAuxF::IIF(uNuGame::NuNeutronStar(i), uptcgraph::LightCyan, uptcgraph::Yellow));
          uVPA2::DrawWCircle(xx, yy, r);
          if (r > 3) {
            uVPA2::DrawWCircle(xx, yy, r - 1);
          }
          SC(uAuxF::IIF(uNuGame::NuNeutronStar(i), uptcgraph::Cyan, uptcgraph::LightRed));
          uVPA2::DashDotWCircle(xx, yy, rt::idiv((i64)(i32)w32.r2 * uScreen::v.ratio2, uScreen::v.ratio1));
          break;
        }
        case uNuGame::stNebula: {
          if (xx >= 4 && xx <= uScreen::SMX - 4 && yy >= 4 && yy <= 475) {
            SC(uptcgraph::LightMagenta);
            uptcgraph::Line(xx - 3, yy, xx, yy - 3);
            uptcgraph::Line(xx, yy - 3, xx + 3, yy);
            uptcgraph::Line(xx + 3, yy, xx, yy + 3);
            uptcgraph::Line(xx, yy + 3, xx - 3, yy);
            uptcgraph::PutPixel(xx, yy, uAuxF::IIF(erase, uptcgraph::Black, uptcgraph::LightMagenta));
          }
          break;
        }
        case uNuGame::stBlackHole: {
          SC(uptcgraph::White);
          r = rt::idiv((i64)(i32)w32.r1 * uScreen::v.ratio2, uScreen::v.ratio1);
          uVPA2::DrawWCircle(xx, yy, r);
          if (r > 3) {
            uVPA2::DrawWCircle(xx, yy, r - 1);
          }
          if (rt::idiv((i64)(i32)w32.a * uScreen::v.ratio2, uScreen::v.ratio1) >= 3) {
            st = 1;
          } else {
            st = 3;
          }
          k = st;
          while (k <= 9) {
            SC(uAuxF::IIF(k == 9, uptcgraph::LightGray, uptcgraph::DarkGray));
            uVPA2::DrawWCircle(xx, yy, rt::idiv((i64)(i32)(w32.r1 + (i64)k * w32.a) * uScreen::v.ratio2, uScreen::v.ratio1));
            k += st;
          }
          break;
        }
        }
      }
    }
    SC(uptcgraph::Magenta);
    DrawNebulaEdge();
    if (erase || uVPAData::c.ltype != uVPAData::LockX) {
      uVPA2::pc.NuNebOn = 0;
    } else {
      i = uVPAData::c.lock & uVPAData::LockLo;
      if (i >= 1 && i <= uNuGame::v.NuStN && uNuGame::v.NuSt[i].kind == uNuGame::stNebula) {
        uVPA2::pc.NuNebOn = i;
      } else {
        uVPA2::pc.NuNebOn = 0;
      }
    }
    if (uVPA2::pc.NuNebOn > 0) {
      uScreen::Abs2Scr(uNuGame::v.NuSt[uVPA2::pc.NuNebOn].x, uNuGame::v.NuSt[uVPA2::pc.NuNebOn].y, xx, yy);
      uptcgraph::SetColor(uptcgraph::Magenta);
      uVPA2::DrawWCircle(xx, yy, rt::idiv((i64)(i32)uNuGame::v.NuSt[uVPA2::pc.NuNebOn].r1 * uScreen::v.ratio2, uScreen::v.ratio1));
    }
  }
};
void DrawStellar(Bool erase) {
  DrawStellar_F f_{erase};
  f_.run();
}

// 4.1.1: what the course of a ship means near stellar objects.  The rules are
// those of the planets.nu client: a course that comes closer than radius+1 to
// the core of a star or black hole is lethal; so is a debris disk for hulls
// of 200 kt and more and four freighters (not warned for the Evil Empire); in
// the ergosphere the warp must not be higher than the number of the band the
// ship ends in; radiation = Ceil(temp/100*(1-distance/Sqrt(mass))), highest
// value along this turn's way.
// 4.1.14: the radiation a ship takes, as getPathRadiation and radiationEffect
// of the planets.nu client: every turn of the course counts, a towed ship goes
// the way of its tug, a ship that stays at an own planet with a radiation
// shielded starbase is safe, a chunnel is safe.
i32 StellarRadiation(uVPAData::SRec* sh) {
  uVPAData::SRec* mv;
  i32 i;
  i32 id;
  i32 h;
  i32 mis;
  i32 rad;
  i32 x2;
  i32 y2;
  double d;
  double spd;
  i32 code;
  i32 tgt;
  rt::PStr<3> fcs;
  i32 StellarRadiation_r;
  StellarRadiation_r = 0;
  if ((!uVPAData::v.Addon.NU || sh == nullptr) || uNuGame::v.NuStN == 0) {
    return StellarRadiation_r;
  }
  if (rt::nn(sh)->hull < 1 || rt::nn(sh)->x < 0) {
    return StellarRadiation_r;
  }
  if (rt::nn(sh)->owner >= 1 && rt::nn(sh)->owner <= uVPAData::NUM_RACES) {
    if (uVPAData::c.Race[rt::nn(sh)->owner] == 9) {
      return StellarRadiation_r;
    }
  }
  h = uNuGame::NuHullOf(rt::nn(sh)->hull);
  for (rt::Up f78(i, 1, 29); f78.go; f78.next()) {
    if (h == uVPA2::pc.StellarRadiation_Shielded[i]) {
      return StellarRadiation_r;
    }
  }
  mis = rt::nn(sh)->mission;
  if (mis >= 900) {
    mis -= 900;
  }
  mv = sh;
  id = 0;
  {
    auto& w33 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    for (rt::Up f79(i, 1, uVPACC::NUM_SHIPS); f79.go; f79.next()) {
      if (w33.ship[i] == sh) {
        id = i;
        break;
      }
    }
    if (id > 0) {
      for (rt::Up f80(i, 1, uVPACC::NUM_SHIPS); f80.go; f80.next()) {
        if (w33.ship[i] != nullptr && i != id) {
          if (rt::nn(w33.ship[i])->mission % 900 == 7 && rt::nn(w33.ship[i])->tow_ship == id && rt::nn(w33.ship[i])->x == rt::nn(sh)->x && rt::nn(w33.ship[i])->y == rt::nn(sh)->y && rt::nn(w33.ship[i])->warp > 0) {
            mv = w33.ship[i];
            break;
          }
        }
      }
    }
  }
  if (mv == sh && rt::nn(sh)->warp == 0 && uVPAData::IsShipFunc((*rt::nn(sh)), uVPAData::hfChunneling)) {
    // a chunnel is safe
    rt::sassign(fcs, rt::sv(rt::nn(sh)->fcode));
    while (fcs.len > 0 && fcs[fcs.len] == ' ') {
      rt::del(fcs, fcs.len, 1);
    }
    rt::val(rt::sv(fcs), tgt, code);
    if (!rt::empty(fcs) && code == 0 && tgt >= 1 && tgt <= uVPACC::NUM_SHIPS) {
      if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[tgt] != nullptr) {
        return StellarRadiation_r;
      }
    }
  }
  d = (double)rt::sqrt_(rt::fsqr(1.0f * (float)rt::nn(mv)->wx) + rt::fsqr(1.0f * (float)rt::nn(mv)->wy));
  if (rt::nn(mv)->warp <= 0 || d == 0.0) {
    {
      auto& w34 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      for (rt::Up f81(i, 1, uVPACC::NUM_PLANETS); f81.go; f81.next()) {
        if (w34.xyplan[i][1] == rt::nn(sh)->x && w34.xyplan[i][2] == rt::nn(sh)->y) {
          if (w34.planet[i] != nullptr && w34.base[i] != nullptr) {
            if (rt::nn(w34.planet[i])->owner == uVPAData::v.player && uVPAData::NuBaseTypeOf(i) == 1) {
              return StellarRadiation_r;
            }
          }
        }
      }
    }
    rad = uNuGame::NuRadiationPath(rt::nn(sh)->x, rt::nn(sh)->y, rt::nn(sh)->x, rt::nn(sh)->y, 0.0);
  } else {
    x2 = rt::nn(mv)->x + rt::nn(mv)->wx;
    y2 = rt::nn(mv)->y + rt::nn(mv)->wy;
    spd = (double)rt::fsqr(1.0f * (float)rt::nn(mv)->warp);
    if (uNuGame::NuHullGravitonic(rt::nn(mv)->hull)) {
      spd = 2.0 * spd;
    }
    if (mv == sh && uVPAData::c.HyperDrive && uVPAData::IsShipFunc((*rt::nn(sh)), uVPAData::hfHyperDrive) && uVPAData::FCEq(rt::nn(sh)->fcode, rt::lit("HYP"))) {
      if (d < 340.0 || d > 360.0) {
        x2 = rt::nn(sh)->x + rt::round_(rt::fdiv((double)((float)rt::nn(sh)->wx * 350.0f), d));
        y2 = rt::nn(sh)->y + rt::round_(rt::fdiv((double)((float)rt::nn(sh)->wy * 350.0f), d));
      }
      spd = 1000.0;
    }
    rad = uNuGame::NuRadiationPath(rt::nn(sh)->x, rt::nn(sh)->y, x2, y2, spd);
  }
  if (rad > 0) {
    if (mis == 10 || (mis == 9 && uVPAData::c.Race[rt::nn(sh)->owner] == 3)) {
      if (h == 29 || h == 31) {
        rad = rt::round_((double)rad / 3.0);
      } else {
        rad = rt::round_((double)rad / 2.0);
      }
    }
  }
  StellarRadiation_r = rad;
  return StellarRadiation_r;
}

// the ship that tows sh, or nullptr
const uVPAData::SRec* WormTower(const uVPAData::SRec* sh) {
  auto& d = *uVPAData::v.TTurn->data;
  for (i16 i = 1; i <= uVPACC::NUM_SHIPS; i++) {
    if (d.ship[i] == sh) {
      const i16 t = uVPAData::UnderTow(i);
      return t > 0 && t <= uVPACC::NUM_SHIPS ? d.ship[t] : nullptr;
    }
  }
  return nullptr;
}

// 4.1.14: mission "Enter Wormhole" (24): the wormhole must have an entry
// where the ship is after its move (its waypoint): the host moves first, then the ships jump.
// 1.0.50: a towed ship ends where its tower goes.  0 = nothing to say, 1 = it jumps, 2 = no entry there, 3 = it jumps, unstable,
// 4 = an own ship ends at an entry without the mission
i16 WormCheck(uVPAData::SRec* sh, i16& k) {
  i32 mis;
  i16 WormCheck_r;
  WormCheck_r = 0;
  k = 0;
  if ((!uVPAData::v.Addon.NU || sh == nullptr) || !uNuGame::v.NuHasWorm) {
    return WormCheck_r;
  }
  if (rt::nn(sh)->hull < 1 || rt::nn(sh)->x < 0) {
    return WormCheck_r;
  }
  mis = rt::nn(sh)->mission;
  if (mis >= 900) {
    mis -= 900;
  }
  if (mis != 24 && sh->owner != uVPAData::v.player) {
    return WormCheck_r;
  }
  const uVPAData::SRec* mover = WormTower(sh);
  if (mover == nullptr) {
    mover = sh;
  }
  if (mover->warp > 0) {
    k = uNuGame::NuWormEntry(mover->x + mover->wx, mover->y + mover->wy);
  } else {
    k = uNuGame::NuWormEntry(sh->x, sh->y);
  }
  if (mis != 24) {
    WormCheck_r = k != 0 ? 4 : 0;
  } else if (k == 0) {
    WormCheck_r = 2;
  } else if (uNuGame::v.NuWorm[k].stab <= 45) {
    WormCheck_r = 3;
  } else {
    WormCheck_r = 1;
  }
  return WormCheck_r;
}

rt::PStr<255> StellarWarning(uVPAData::SRec* sh, Bool& fatal) {
  rt::PStr<255> t;
  i16 k;
  rt::PStr<255> StellarWarning_r;
  rt::sassign(t, rt::sv(uVPA2::StellarWarning0(sh, fatal)));
  if (rt::empty(t)) {
    switch (uVPA2::WormCheck(sh, k)) {
    case 1: case 3: {
      if (uNuGame::v.NuWorm[k].stab < 100) {
        rt::sassign(t, rt::cat(rt::lit("Wormhole: "), rt::sv(uStrF::NStr0(100 - (i64)uNuGame::v.NuWorm[k].stab)), rt::lit("% dmg")));
      } else {
        rt::sassign(t, rt::lit("Wormhole: shield 0"));
      }
      break;
    }
    case 2: {
      rt::sassign(t, rt::lit("NO WORMHOLE ENTRY"));
      break;
    }
    case 4: {
      rt::sassign(t, rt::lit("WORMHOLE: NO MISSION"));
      break;
    }
    }
  }
  rt::sassign(StellarWarning_r, rt::sv(t));
  return StellarWarning_r;
}

Bool StellarNoMines(uVPAData::SRec* sh) {
  Bool f;
  rt::PStr<255> t;
  Bool StellarNoMines_r;
  rt::sassign(t, rt::sv(uVPA2::StellarWarning0(sh, f)));
  StellarNoMines_r = uVPA2::pc.StNoMines;
  return StellarNoMines_r;
}

rt::PStr<255> StellarWarning0(uVPAData::SRec* sh, Bool& fatal) {
  i32 x2;
  i32 y2;
  i32 ex;
  i32 ey;
  i32 i;
  i32 k;
  i32 band;
  i32 rad;
  i32 h;
  i32 mis;
  double d;
  double spd;
  double dd;
  Bool big;
  Bool hyp;
  Bool chun;
  i32 px;
  i32 py;
  i32 code;
  i32 tgt;
  rt::PStr<3> fcs;
  rt::PStr<255> StellarWarning0_r;
  StellarWarning0_r.len = 0;
  fatal = uAuxF::No;
  uVPA2::pc.StNoMines = uAuxF::No;
  if ((!uVPAData::v.Addon.NU || sh == nullptr) || (uNuGame::v.NuStN == 0 && uNuGame::v.NuDebrisN == 0)) {
    return StellarWarning0_r;
  }
  if (rt::nn(sh)->hull < 1 || rt::nn(sh)->x < 0) {
    return StellarWarning0_r;
  }
  x2 = rt::nn(sh)->x;
  y2 = rt::nn(sh)->y;
  if (rt::nn(sh)->warp > 0) {
    x2 = rt::nn(sh)->x + rt::nn(sh)->wx;
    y2 = rt::nn(sh)->y + rt::nn(sh)->wy;
  }
  h = uNuGame::NuHullOf(rt::nn(sh)->hull);
  mis = rt::nn(sh)->mission;
  if (mis >= 900) {
    mis -= 900;
  }
  rt::sassign(fcs, rt::sv(rt::nn(sh)->fcode));
  // 4.1.7: hyperjump - the way is the jump itself: to the waypoint if it is
  // 340..360 LY away, else 350 LY in its direction
  d = (double)rt::sqrt_(rt::fsqr(1.0f * (float)rt::nn(sh)->wx) + rt::fsqr(1.0f * (float)rt::nn(sh)->wy));
  hyp = uVPAData::c.HyperDrive && uVPAData::IsShipFunc((*rt::nn(sh)), uVPAData::hfHyperDrive) && uVPAData::FCEq(rt::nn(sh)->fcode, rt::lit("HYP")) && rt::nn(sh)->warp > 0 && d > 0.0;
  if (hyp && (d < 340.0 || d > 360.0)) {
    x2 = rt::nn(sh)->x + rt::round_(rt::fdiv((double)((float)rt::nn(sh)->wx * 350.0f), d));
    y2 = rt::nn(sh)->y + rt::round_(rt::fdiv((double)((float)rt::nn(sh)->wy * 350.0f), d));
  }
  // 4.1.7: chunnel - a ship with the device, warp 0 and the number of the
  // target ship as friendly code.  A chunnel through the core of a black
  // hole is lethal (through a star cluster it is safe).
  chun = uAuxF::No;
  if (!hyp && rt::nn(sh)->warp == 0 && uVPAData::IsShipFunc((*rt::nn(sh)), uVPAData::hfChunneling)) {
    while (fcs.len > 0 && fcs[fcs.len] == ' ') {
      rt::del(fcs, fcs.len, 1);
    }
    rt::val(rt::sv(fcs), tgt, code);
    if (!rt::empty(fcs) && code == 0 && tgt >= 1 && tgt <= uVPACC::NUM_SHIPS) {
      if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[tgt] != nullptr) {
        if (rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[tgt])->x >= 0) {
          chun = uAuxF::Yes;
          x2 = rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[tgt])->x;
          y2 = rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[tgt])->y;
        }
      }
    }
  }
  k = uNuGame::NuCoreOnCourse(rt::nn(sh)->x, rt::nn(sh)->y, x2, y2);
  if (chun) {
    k = 0;
    for (rt::Up f82(i, 1, uNuGame::v.NuStN); f82.go; f82.next()) {
      if (uNuGame::v.NuSt[i].kind == uNuGame::stBlackHole) {
        if (uNuGame::NuSegDist((double)uNuGame::v.NuSt[i].x, (double)uNuGame::v.NuSt[i].y, (double)rt::nn(sh)->x, (double)rt::nn(sh)->y, (double)x2, (double)y2) <= (double)((i64)uNuGame::v.NuSt[i].r1 + 1)) {
          k = i;
        }
      }
    }
  }
  if (k > 0) {
    fatal = uAuxF::Yes;
    if (uNuGame::v.NuSt[k].kind == uNuGame::stStar) {
      rt::sassign(StellarWarning0_r, rt::lit("STAR CORE: LOST"));
    } else {
      rt::sassign(StellarWarning0_r, rt::lit("BLACK HOLE: LOST"));
    }
    if (hyp) {
      if (uNuGame::v.NuSt[k].kind == uNuGame::stStar) {
        rt::sassign(StellarWarning0_r, rt::lit("HYP->STAR: LOST"));
      } else {
        rt::sassign(StellarWarning0_r, rt::lit("HYP->BH: LOST"));
      }
    }
    if (chun) {
      rt::sassign(StellarWarning0_r, rt::lit("CHUNNEL->BH: LOST"));
    }
    return StellarWarning0_r;
  }
  if (chun) {
    return StellarWarning0_r;
  }
  big = (((uVPAData::v.Hulls[rt::nn(sh)->hull].mass >= 200 || h == 14) || h == 17) || h == 18) || h == 109;
  if (big && uNuGame::v.NuDebrisN > 0 && rt::nn(sh)->owner >= 1 && rt::nn(sh)->owner <= uVPAData::NUM_RACES) {
    if (uVPAData::c.Race[rt::nn(sh)->owner] != 8) {
      {
        auto& w35 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
        for (rt::Up f83(i, 1, uVPACC::NUM_PLANETS); f83.go; f83.next()) {
          if (i <= uNuGame::NuMaxPlan && uNuGame::v.NuDebris[i] > 1) {
            if (uNuGame::NuSegDist((double)w35.xyplan[i][1], (double)w35.xyplan[i][2], (double)rt::nn(sh)->x, (double)rt::nn(sh)->y, (double)x2, (double)y2) <= (double)(uNuGame::v.NuDebris[i] + 1)) {
              fatal = uAuxF::Yes;
              rt::sassign(StellarWarning0_r, rt::lit("DEBRIS DISK: LOST"));
              return StellarWarning0_r;
            }
          }
        }
      }
    }
  }
  // where the ship is after this turn
  spd = (double)rt::fsqr(1.0f * (float)rt::nn(sh)->warp);
  if (uNuGame::NuHullGravitonic(rt::nn(sh)->hull)) {
    spd = 2.0 * spd;
  }
  d = (double)rt::sqrt_(rt::fsqr(1.0f * (float)rt::nn(sh)->wx) + rt::fsqr(1.0f * (float)rt::nn(sh)->wy));
  if (rt::nn(sh)->warp <= 0 || d == 0.0) {
    ex = rt::nn(sh)->x;
    ey = rt::nn(sh)->y;
  } else if (d <= spd) {
    ex = x2;
    ey = y2;
  } else {
    ex = rt::nn(sh)->x + rt::round_(rt::fdiv((double)rt::nn(sh)->wx * spd, d));
    ey = rt::nn(sh)->y + rt::round_(rt::fdiv((double)rt::nn(sh)->wy * spd, d));
  }
  if (hyp) {
    ex = x2;
    ey = y2;
  }
  band = uNuGame::NuBlackHoleBand(ex, ey);
  if (hyp) {
    // 4.1.7: the ergosphere bends a jump - where it ends is not known
    band = -1;
    for (rt::Up f84(i, 1, uNuGame::v.NuStN); f84.go; f84.next()) {
      if (uNuGame::v.NuSt[i].kind == uNuGame::stBlackHole) {
        if (uNuGame::NuSegDist((double)uNuGame::v.NuSt[i].x, (double)uNuGame::v.NuSt[i].y, (double)rt::nn(sh)->x, (double)rt::nn(sh)->y, (double)x2, (double)y2) <= (double)uNuGame::v.NuSt[i].r2) {
          rt::sassign(StellarWarning0_r, rt::lit("HYP bent by BH"));
          return StellarWarning0_r;
        }
      }
    }
  } else if (rt::nn(sh)->warp > 0 && d > 0.0 && spd > 0.0) {
    // 4.1.7, as the client: the end point of every turn on the way
    dd = spd;
    k = 0;
    do {
      if (dd >= d) {
        px = x2;
        py = y2;
      } else {
        px = rt::nn(sh)->x + rt::round_(rt::fdiv((double)rt::nn(sh)->wx * dd, d));
        py = rt::nn(sh)->y + rt::round_(rt::fdiv((double)rt::nn(sh)->wy * dd, d));
      }
      i = uNuGame::NuBlackHoleBand(px, py);
      if (i >= 0 && rt::nn(sh)->warp > i) {
        fatal = uAuxF::Yes;
        rt::sassign(StellarWarning0_r, rt::cat(rt::lit("BH BAND "), rt::sv(uStrF::NStr0(i)), rt::lit(": WARP>"), rt::sv(uStrF::NStr0(i))));
        return StellarWarning0_r;
      }
      ++k;
      if (dd >= d) {
        break;
      }
      dd = dd + spd;
    } while (!(k >= 40));
  }
  if (mis == 3) {
    // 4.1.14: for "common mistakes", whatever else is shown
    for (rt::Up f85(i, 1, uNuGame::v.NuStN); f85.go; f85.next()) {
      if (uNuGame::v.NuSt[i].kind == uNuGame::stStar) {
        if (rt::sqrt_(rt::fsqr(1.0f * (float)ex - (float)uNuGame::v.NuSt[i].x) + rt::fsqr(1.0f * (float)ey - (float)uNuGame::v.NuSt[i].y)) <= (float)((i64)uNuGame::v.NuSt[i].r1 + 10)) {
          uVPA2::pc.StNoMines = uAuxF::Yes;
        }
      }
    }
    if (uNuGame::v.NuDebrisN > 0) {
      {
        auto& w36 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
        for (rt::Up f86(i, 1, uVPACC::NUM_PLANETS); f86.go; f86.next()) {
          if (i <= uNuGame::NuMaxPlan && uNuGame::v.NuDebris[i] > 1) {
            if (rt::sqrt_(rt::fsqr(1.0f * (float)ex - (float)w36.xyplan[i][1]) + rt::fsqr(1.0f * (float)ey - (float)w36.xyplan[i][2])) <= (float)uNuGame::v.NuDebris[i]) {
              uVPA2::pc.StNoMines = uAuxF::Yes;
            }
          }
        }
      }
    }
  }
  rad = uVPA2::StellarRadiation(sh);
  // 4.1.14
  if (rad > 0) {
    if (rt::nn(sh)->crew > 0 && rad >= rt::nn(sh)->crew) {
      rt::sassign(StellarWarning0_r, rt::lit("RADIATION: GHOST"));
    } else {
      rt::sassign(StellarWarning0_r, rt::cat(rt::lit("Radiation: -"), rt::sv(uStrF::NStr0(rad))));
    }
    return StellarWarning0_r;
  }
  if (band > 0) {
    rt::sassign(StellarWarning0_r, rt::cat(rt::lit("BH band "), rt::sv(uStrF::NStr0(band)), rt::lit(": warp<="), rt::sv(uStrF::NStr0(band))));
    return StellarWarning0_r;
  }
  if (mis == 3) {
    // Lay Mines
    for (rt::Up f87(i, 1, uNuGame::v.NuStN); f87.go; f87.next()) {
      // 4.1.7: mine fields drift towards a black hole
      if (uNuGame::v.NuSt[i].kind == uNuGame::stBlackHole) {
        if (rt::sqrt_(rt::fsqr(1.0f * (float)ex - (float)uNuGame::v.NuSt[i].x) + rt::fsqr(1.0f * (float)ey - (float)uNuGame::v.NuSt[i].y)) <= (float)((i64)uNuGame::v.NuSt[i].r2 + 50)) {
          rt::sassign(StellarWarning0_r, rt::lit("BH: mines drift"));
          return StellarWarning0_r;
        }
      }
    }
    for (rt::Up f88(i, 1, uNuGame::v.NuStN); f88.go; f88.next()) {
      if (uNuGame::v.NuSt[i].kind == uNuGame::stStar) {
        if (rt::sqrt_(rt::fsqr(1.0f * (float)ex - (float)uNuGame::v.NuSt[i].x) + rt::fsqr(1.0f * (float)ey - (float)uNuGame::v.NuSt[i].y)) <= (float)((i64)uNuGame::v.NuSt[i].r1 + 10)) {
          rt::sassign(StellarWarning0_r, rt::lit("No mines near star"));
          return StellarWarning0_r;
        }
      }
    }
    if (uNuGame::v.NuDebrisN > 0) {
      {
        auto& w37 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
        for (rt::Up f89(i, 1, uVPACC::NUM_PLANETS); f89.go; f89.next()) {
          if (i <= uNuGame::NuMaxPlan && uNuGame::v.NuDebris[i] > 1) {
            if (rt::sqrt_(rt::fsqr(1.0f * (float)ex - (float)w37.xyplan[i][1]) + rt::fsqr(1.0f * (float)ey - (float)w37.xyplan[i][2])) <= (float)uNuGame::v.NuDebris[i]) {
              rt::sassign(StellarWarning0_r, rt::lit("Debris: no mines"));
              return StellarWarning0_r;
            }
          }
        }
      }
    }
  }
  k = uNuGame::NuNebulaIntensity(ex, ey);
  if (k > 0) {
    if (mis == 10) {
      rt::sassign(StellarWarning0_r, rt::lit("Nebula: no cloak"));
    } else {
      rt::sassign(StellarWarning0_r, rt::cat(rt::lit("Nebula: seen "), rt::sv(uStrF::NStr0(uNuGame::NuNebulaVisibility(k))), rt::lit("LY")));
    }
  }
  return StellarWarning0_r;
}

Bool StellarFatal(uVPAData::SRec* sh) {
  Bool f;
  Bool StellarFatal_r;
  if (rt::cmp(rt::sv(uVPA2::StellarWarning(sh, f)), rt::lit("")) == 0) {
    ;
  }
  StellarFatal_r = f;
  return StellarFatal_r;
}

// 4.1.14: the wormholes planets.nu reports become the wormhole objects of VPA
// (layer "U"): number 2n-2 the entry of the n-th wormhole, 2n-1 its other end
// if that is known and no entry of its own
struct NuAddWorms_F {
  i16 i;
  void Put(i16 n, i16 wx, i16 wy, i16 st, i16 tn) {
    {
      auto& w38 = (*rt::nn(rt::nn(uVPAData::c.TEnd)->data));
      if (w38.worm[n] == nullptr) {
        uVPAData::CheckMem((int)sizeof(uVPAData::WRec));
        rt::new_(w38.worm[n]);
      }
      rt::nn(w38.worm[n])->when = tn;
      rt::nn(w38.worm[n])->x = wx;
      rt::nn(w38.worm[n])->y = wy;
      rt::nn(w38.worm[n])->mass = 1;
      rt::nn(w38.worm[n])->stable = st;
    }
  }
  void run() {
    if ((uNuGame::v.NuWormAdded || uVPAData::c.TEnd == nullptr) || rt::nn(uVPAData::c.TEnd)->data == nullptr) {
      return;
    }
    uNuGame::v.NuWormAdded = uAuxF::Yes;
    if (!uNuGame::v.NuHasWorm) {
      return;
    }
    {
      auto& w39 = (*rt::nn(rt::nn(uVPAData::c.TEnd)->data));
      for (rt::Up f90(i, 0, 199); f90.go; f90.next()) {
        if (w39.worm[i] != nullptr) {
          rt::freemem((void*)w39.worm[i]);
          w39.worm[i] = nullptr;
        }
      }
    }
    for (rt::Up f91(i, 1, uNuGame::v.NuWormN); f91.go; f91.next()) {
      {
        auto& w40 = uNuGame::v.NuWorm[i];
        Put(2 * i - 2, w40.x, w40.y, w40.stab, w40.turn);
        if ((w40.tx != 0 || w40.ty != 0) && uNuGame::NuWormEntry(w40.tx, w40.ty) == 0) {
          Put(2 * i - 1, w40.tx, w40.ty, w40.stab, w40.turn);
        }
      }
    }
  }
};
void NuAddWorms() {
  NuAddWorms_F f_{};
  f_.run();
}

void NamesStart(Bool nat) {
  i16 i;
  i16 xx;
  i16 yy;
  i16 w;
  uVPA2::pv.NameN = 0;
  uVPA2::pv.NamePN = 0;
  {
    auto& w41 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    for (rt::Up f92(i, 1, uVPACC::NUM_PLANETS); f92.go; f92.next()) {
      if (w41.xyplan[i][1] != -1) {
        if (uScreen::Abs2Scr(w41.xyplan[i][1], w41.xyplan[i][2], xx, yy)) {
          ++uVPA2::pv.NamePN;
          uVPA2::pv.NamePX[uVPA2::pv.NamePN] = xx;
          uVPA2::pv.NamePY[uVPA2::pv.NamePN] = yy;
          uVPA2::pv.NamePI[uVPA2::pv.NamePN] = i;
          if (nat && w41.planet[i] != nullptr) {
            if (rt::nn(w41.planet[i])->natives > 0) {
              // two lines above the point: they stay there
              w = uAuxF::Max(uptcgraph::TextWidth(rt::PStr<255>(rt::sv(uVPAData::PlName(i, uAuxF::No)))), uptcgraph::TextWidth(rt::PStr<255>(rt::lit("9999' Amorp (100%)")))) / 2;
              ++uVPA2::pv.NameN;
              {
                auto& w42 = uVPA2::pv.NameB[uVPA2::pv.NameN];
                w42.x1 = xx - w;
                w42.x2 = xx + w;
                w42.y2 = yy - 5;
                w42.y1 = yy - 13 - uptcgraph::TextHeight(rt::PStr<255>(rt::lit("H")));
              }
            }
          }
        }
      }
    }
  }
}

void NamePut(i16 id, i16 xx, i16 yy, const rt::PStr<255>& nm) {
  i16 w;
  i16 h;
  i16 k;
  i16 j;
  i16 bk;
  i32 cost;
  i32 best;
  uVPA2::TNameBox b;
  uVPA2::TNameBox bb;
  w = uptcgraph::TextWidth(nm);
  h = uptcgraph::TextHeight(rt::PStr<255>(rt::lit("H")));
  best = 2147483647;
  bk = 1;
  for (rt::Up f93(k, 1, 4); f93.go; f93.next()) {
    switch (k) {
    case 1: {
      b.x1 = xx - w / 2;
      b.y2 = yy - 4;
      break;
    }
    // above, as ever
    case 2: {
      b.x1 = xx - w / 2;
      b.y2 = yy + 4 + h;
      break;
    }
    // below
    case 3: {
      b.x1 = xx + 5;
      b.y2 = yy + h / 2;
      break;
    }
    // right
    case 4: {
      b.x1 = xx - 5 - w;
      b.y2 = yy + h / 2;
      break;
    }
    }
    b.x2 = b.x1 + w;
    b.y1 = b.y2 - h;
    cost = 0;
    if (k > 1) {
      if (((b.x1 < 0 || b.x2 > uScreen::SMX) || b.y1 < 0) || b.y2 > 479) {
        cost = 5000;
      }
    }
    for (rt::Up f94(j, 1, uVPA2::pv.NamePN); f94.go; f94.next()) {
      if (uVPA2::pv.NamePI[j] != id) {
        if (uVPA2::pv.NamePX[j] >= b.x1 - 1 && uVPA2::pv.NamePX[j] <= b.x2 + 1 && uVPA2::pv.NamePY[j] >= b.y1 && uVPA2::pv.NamePY[j] <= b.y2 + 1) {
          cost = (i64)cost + 1000;
        }
      }
    }
    for (rt::Up f95(j, 1, uVPA2::pv.NameN); f95.go; f95.next()) {
      {
        auto& w43 = uVPA2::pv.NameB[j];
        if (b.x1 < w43.x2 && b.x2 > w43.x1 && b.y1 < w43.y2 && b.y2 > w43.y1) {
          cost = (i64)cost + uAuxF::Min(b.x2, w43.x2) - uAuxF::Max(b.x1, w43.x1) + 20;
        }
      }
    }
    if (cost < best) {
      best = cost;
      bk = k;
      bb = b;
    }
    if (cost == 0) {
      break;
    }
  }
  if (uVPA2::pv.NameN < uVPACC::NUM_PLANETS) {
    ++uVPA2::pv.NameN;
    uVPA2::pv.NameB[uVPA2::pv.NameN] = bb;
  }
  if (bk == 1) {
    uptcgraph::OutTextXY(xx, yy - 4, nm);
  } else {
    uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::BottomText);
    uptcgraph::OutTextXY(bb.x1, bb.y2, nm);
    uptcgraph::SetTextJustify(uptcgraph::CenterText, uptcgraph::BottomText);
  }
}

void DrawMap(Bool clr) {
  ++MapSerial;
  uMessages::SkullMarks();                                 // 1.0.51
  uMouse::LockScreen();
  uVPA2::DrawMap0(clr);
  if (uVPAData::v.SimActive && uVPAData::v.SimDrawHook != nullptr) {
    uVPAData::v.SimDrawHook();
  }
  // 4.1.48
  uMouse::UnlockScreen();
}

void DrawMap0(Bool clr) {
  i16 xx;
  i16 yy;
  i16 oxx;
  i16 oyy;
  i16 x2;
  i16 y2;
  i16 i;
  i16 r;
  i16 l0;
  i16 l1;
  u8 c_;
  Bool sh0;
  rt::PStr<20> s;
  rt::PStr<1> mc;
  uVPAData::MineExplosionRecord* mexptr;
  uVPAData::TIonDrag idr;
  i32 ifr;
  i32 ifs;
  Bool ifsure;
  rt::PStr<255> itx;
  i16 itc;
  if (uVPAData::v.Addon.NU) {
    uVPA2::NuAddWorms();
  }
  // 4.1.14
  uScreen::MouseOff();
  uMouse::c.MouseDisabled = uAuxF::Yes;
  uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
  if (clr) {
    uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Black);
    uptcgraph::Bar(0, 0, uScreen::SMX, 479);
    IntRings.clear();
    // ClearViewPort;
    uVPAData::c.DSdrawn = uAuxF::No;
    uVPA3::c.DWdrawn = uAuxF::No;
    uVPAData::c.SRdrawn = uAuxF::No;
  } else {
    if (uVPAData::c.DSdrawn) {
      uVPA2::DrawPath();
    }
    if (uVPAData::c.SRdrawn) {
      uVPA2::DrawShipRange();
    }
    if (uVPA3::c.DWdrawn) {
      uVPA3::DrawWarpCircles();
    }
    // DrawPlanetYnfos;
    if (uVPAData::c.distlock != 0) {
      uVPA2::DrawDistLock();
    }
    if (uVPA2::c.dline) {
      uVPA2::c.dline = uAuxF::No;
      uVPA2::DrawDistLine();
    }
    uScreen::MouseOff();
  }
  if (uScreen::c.MapWrap && uExtFeat::c.ShowMapBorder) {
    uptcgraph::SetColor(uptcgraph::DarkGray);
    uptcgraph::SetLineStyle(uptcgraph::DashedLn, 0, uptcgraph::NormWidth);
    uScreen::Abs2Scr(uScreen::c.MapX0, uScreen::c.MapY0, xx, yy);
    uptcgraph::Line(xx, 0, xx, 479);
    uptcgraph::Line(0, yy, uScreen::SMX, yy);
  }
  uExtFeat::ExtFeatDrawMapBeginHook();
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
  {
    auto& w44 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    if (uScreen::c.showG && uVPAData::c.Gravity && uScreen::c.ratioN >= uScreen::GWRatio) {
      uScreen::v.WellHypDrawn = uScreen::WellHypShip();
      // 4.1.60
      for (rt::Up f96(i, 1, uVPACC::NUM_PLANETS); f96.go; f96.next()) {
        if (w44.xyplan[i][1] != -1 && !uVPAData::NuPlanetoid(i) && uScreen::Abs2Scr(w44.xyplan[i][1], w44.xyplan[i][2], xx, yy)) {
          // 4.1.4
          uScreen::DrawGravityWellEnv(xx, yy);
        }
      }
      for (rt::Up f97(i, 1, uVPACC::NUM_PLANETS); f97.go; f97.next()) {
        if (w44.xyplan[i][1] != -1 && !uVPAData::NuPlanetoid(i) && uScreen::Abs2Scr(w44.xyplan[i][1], w44.xyplan[i][2], xx, yy)) {
          uScreen::DrawGravityWell(xx, yy);
        }
      }
    }
    if (uScreen::c.showT || !clr) {
      uVPAData::v.DSwm = uptcgraph::NormalPut;
      sh0 = uScreen::c.showT;
      uScreen::c.showT = uAuxF::No;
      l0 = uVPAData::c.lock;
      uVPAData::c.ltype = uVPAData::LockS;
      for (rt::Up f98(i, 1, uVPACC::NUM_SHIPS); f98.go; f98.next()) {
        if (w44.ship[i] != nullptr) {
          {
            auto& w45 = (*rt::nn(w44.ship[i]));
            if (w45.when == uVPAData::v.turn) {
              uVPAData::c.lock = i | uVPAData::LockS;
              uVPAData::v.DScolorR = uAuxF::IIF(sh0 && ((uScreen::c.showS && w45.owner == uVPAData::v.player) || (uScreen::c.showE && w45.owner != uVPAData::v.player)), uScreen::c.cmRoute, uptcgraph::Black);
              uVPAData::v.DScolorO = uAuxF::IIF(uVPAData::v.DScolorR == uptcgraph::Black, uptcgraph::Black, uScreen::c.cmRoute);
              uVPAData::v.DScolorT = uAuxF::IIF(uVPAData::v.DScolorR == uptcgraph::Black, uptcgraph::Black, uScreen::c.cmTrace);
              uVPA2::DrawPath();
            }
          }
        }
      }
      uVPAData::c.ltype = uVPAData::LockI;
      for (rt::Up f99(i, 1, 50); f99.go; f99.next()) {
        if (w44.ion[i] != nullptr) {
          {
            auto& w46 = (*rt::nn(w44.ion[i]));
            uVPAData::c.lock = i | uVPAData::LockI;
            uVPAData::v.DScolorR = uAuxF::IIF(sh0 && uScreen::c.showI, uScreen::c.cmRoute, uptcgraph::Black);
            uVPAData::v.DScolorO = uAuxF::IIF(uVPAData::v.DScolorR == uptcgraph::Black, uptcgraph::Black, uScreen::c.cmTow);
            uVPAData::v.DScolorT = uAuxF::IIF(uVPAData::v.DScolorR == uptcgraph::Black, uptcgraph::Black, uScreen::c.cmTrace);
            uVPA2::DrawPath();
          }
        }
      }
      uVPAData::c.ltype = uVPAData::LockU;
      for (rt::Up f100(i, 1, 100); f100.go; f100.next()) {
        if (w44.ufo[i] != nullptr) {
          {
            auto& w47 = (*rt::nn(w44.ufo[i]));
            uVPAData::c.lock = i | uVPAData::LockU;
            uVPAData::v.DScolorR = uAuxF::IIF(sh0 && uScreen::c.showU, uScreen::c.cmRoute, uptcgraph::Black);
            uVPAData::v.DScolorO = uAuxF::IIF(uVPAData::v.DScolorR == uptcgraph::Black, uptcgraph::Black, uScreen::c.cmTow);
            uVPAData::v.DScolorT = uAuxF::IIF(uVPAData::v.DScolorR == uptcgraph::Black, uptcgraph::Black, uScreen::c.cmTrace);
            uVPA2::DrawPath();
          }
        }
      }
      uVPAData::c.lock = l0;
      uVPAData::c.ltype = uVPAData::c.lock & uVPAData::LockHi;
      uScreen::c.showT = sh0;
    }
    uVPAData::v.DSwm = uptcgraph::XORPut;
    uVPAData::v.DScolorR = uScreen::c.cmRoute;
    uVPAData::v.DScolorT = uScreen::c.cmTrace;
    uVPAData::v.DScolorO = uScreen::c.cmTow;
    uVPAData::c.DSdrawn = uAuxF::No;
    if (uScreen::c.showI || !clr) {
      for (rt::Up f101(i, 1, 50); f101.go; f101.next()) {
        if (w44.ion[i] != nullptr) {
          {
            auto& w48 = (*rt::nn(w44.ion[i]));
            uScreen::Abs2Scr(w48.x, w48.y, xx, yy);
            uptcgraph::SetColor(uAuxF::IIF(uScreen::c.showI, uAuxF::IIF(w48.voltage < 50, uScreen::c.cmIWeak, uAuxF::IIF(w48.voltage < 150, uScreen::c.cmIMod, uScreen::c.cmIDang)), uptcgraph::Black));
            uVPA2::DrawWCircle(xx, yy, rt::idiv((i32)w48.radius * uScreen::v.ratio2, uScreen::v.ratio1));
          }
        }
      }
    }
    if ((uScreen::c.showI || !clr) && rt::nn(uVPAData::v.TTurn)->turn == uVPAData::c.today) {
      // 4.1.27: the storms next turn, the drag of own ships
      for (rt::Up f102(i, 1, 50); f102.go; f102.next()) {
        if (w44.ion[i] != nullptr) {
          {
            auto& w49 = (*rt::nn(w44.ion[i]));
            if (!uVPAData::v.Addon.NU) {
              // 4.1.71: THost/PHost speed rules
              uVPAData::IonNextPos(w44.ion[i], 1, x2, y2);
              uScreen::Abs2Scr(x2, y2, xx, yy);
              uptcgraph::SetColor(uAuxF::IIF(uScreen::c.showI, uAuxF::IIF(w49.voltage < 50, uptcgraph::LightGreen, uAuxF::IIF(w49.voltage < 150, uptcgraph::White, uptcgraph::LightRed)), uptcgraph::Black));
              uVPA2::DashDotWCircle(xx, yy, rt::idiv((i32)w49.radius * uScreen::v.ratio2, uScreen::v.ratio1));
            } else if (w49.warp > 0) {
              uScreen::Abs2Scr(w49.x + rt::round_(rt::sin_((double)w49.heading * 3.141592653589793 / 180.0) * (double)(i32)w49.warp * (double)w49.warp), w49.y + rt::round_(rt::cos_((double)w49.heading * 3.141592653589793 / 180.0) * (double)(i32)w49.warp * (double)w49.warp), xx, yy);
              uptcgraph::SetColor(uAuxF::IIF(uScreen::c.showI, uAuxF::IIF(w49.voltage < 50, uptcgraph::LightGreen, uAuxF::IIF(w49.voltage < 150, uptcgraph::White, uptcgraph::LightRed)), uptcgraph::Black));
              uVPA2::DashDotWCircle(xx, yy, rt::idiv((i32)w49.radius * uScreen::v.ratio2, uScreen::v.ratio1));
            }
          }
        }
      }
      uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
      for (rt::Up f103(i, 1, uVPACC::NUM_SHIPS); f103.go; f103.next()) {
        if (w44.ship[i] != nullptr && rt::nn(w44.ship[i])->owner == uVPAData::v.player && rt::nn(w44.ship[i])->when == rt::nn(uVPAData::v.TTurn)->turn) {
          if (uNuRules::DragOf(i, rt::nn(w44.ship[i])->x, rt::nn(w44.ship[i])->y, idr)) {
            uScreen::Abs2Scr(rt::nn(w44.ship[i])->x, rt::nn(w44.ship[i])->y, xx, yy);
            uScreen::Abs2Scr(rt::nn(w44.ship[i])->x + idr.dx, rt::nn(w44.ship[i])->y + idr.dy, x2, y2);
            if (uVPAData::TIonDrag aim; uNuRules::IonAimed(i, aim)) {
              c_ = uptcgraph::Yellow;
            } else {
              c_ = uptcgraph::LightRed;
            }
            uptcgraph::SetColor(uAuxF::IIF(uScreen::c.showI, c_, uptcgraph::Black));
            uptcgraph::Line(xx, yy, x2, y2);
            uptcgraph::Circle(x2, y2, 2);
          }
        }
      }
    }
    if (uVPAData::v.Addon.NU && ((uScreen::c.showS || uScreen::c.showE) || !clr)) {
      // 4.1.29: interdiction fields
      for (rt::Up f104(i, 1, uVPACC::NUM_SHIPS); f104.go; f104.next()) {
        if (uVPAData::InterdictField(i, ifr, ifs, ifsure)) {
          uScreen::Abs2Scr(rt::nn(w44.ship[i])->x, rt::nn(w44.ship[i])->y, xx, yy);
          if (rt::nn(w44.ship[i])->owner == uVPAData::v.player) {
            uptcgraph::SetColor(uAuxF::IIF(uScreen::c.showS, uptcgraph::LightMagenta, uptcgraph::Black));
          } else {
            uptcgraph::SetColor(uAuxF::IIF(uScreen::c.showE, uptcgraph::Magenta, uptcgraph::Black));
          }
          if (ifsure) {
            uVPA2::DrawWCircle(xx, yy, rt::idiv((i64)ifr * uScreen::v.ratio2, uScreen::v.ratio1));
          } else {
            uVPA2::DashDotWCircle(xx, yy, rt::idiv((i64)ifr * uScreen::v.ratio2, uScreen::v.ratio1));
          }
          if (rt::nn(w44.ship[i])->owner == uVPAData::v.player && ifsure && uScreen::c.showS) {
            // 4.1.62: the foreign ships it holds
            for (rt::Up f105(l0, 1, uVPACC::NUM_SHIPS); f105.go; f105.next()) {
              if (w44.ship[l0] != nullptr && rt::nn(w44.ship[l0])->owner != uVPAData::v.player && rt::nn(w44.ship[l0])->owner > 0 && !uVPAData::InterdictSpares(uVPAData::v.player, rt::nn(w44.ship[l0])->owner) && rt::nn(w44.ship[l0])->when == uVPAData::v.turn && rt::nn(w44.ship[l0])->hull >= 1 && rt::nn(w44.ship[l0])->hull <= uVPAData::NUM_HULLS) {
                if (uVPAData::Distance(rt::nn(w44.ship[l0])->x, rt::nn(w44.ship[l0])->y, rt::nn(w44.ship[i])->x, rt::nn(w44.ship[i])->y) <= ifr && uVPAData::v.Hulls[rt::nn(w44.ship[l0])->hull].mass < ifs) {
                  uScreen::Abs2Scr(rt::nn(w44.ship[l0])->x, rt::nn(w44.ship[l0])->y, xx, yy);
                  uptcgraph::SetColor(uptcgraph::LightRed);
                  uptcgraph::Circle(xx, yy, 5);
                }
              }
            }
          }
        }
      }
    }
    if (uVPAData::c.IsMines && (uScreen::c.showM || !clr)) {
      for (rt::Up f106(i, 1, 500); f106.go; f106.next()) {
        if (w44.mines[i] != nullptr) {
          {
            auto& w50 = (*rt::nn(w44.mines[i]));
            uScreen::Abs2Scr(w50.x, w50.y, xx, yy);
            // 4.0.28: planets.nu, foreign web seen this turn, map enlarged enough
            if (uVPAData::v.Addon.NU && (w50.web & 1) == 1 && w50.when == uVPAData::v.turn && w50.owner != uVPAData::v.player && uScreen::v.ratio2 >= 2 * uScreen::v.ratio1 && !uVPA2::NuWebImmune(w50.owner) && !uVPA2::pv.WebChoosing && false) {
              // 4.1.57; 4.1.65: only in the Alt-E chooser
              uVPA2::DrawWebSweetSpots(w50.x, w50.y, w50.units, uAuxF::IIF(uScreen::c.showM, uptcgraph::LightGreen, uptcgraph::Black));
            }
            uptcgraph::SetColor(uAuxF::IIF(uScreen::c.showM, uScreen::v.RaceColor[w50.owner][uScreen::_M_], uptcgraph::Black));
            if (w50.when < uVPAData::v.turn) {
              // 4.0a19: not seen this turn - aged size, dash-dot outline
              if (uExtFeat::AgedMineUnits(w50.units, w50.web, w50.when, w50.x, w50.y) > 0) {
                if (uVPAData::v.Addon.NU) {
                  r = rt::round_(rt::fdiv((double)(uExtFeat::MineRadius(uExtFeat::AgedMineUnits(w50.units, w50.web, w50.when, w50.x, w50.y)) * (i32)uScreen::v.ratio2), (double)uScreen::v.ratio1));
                } else {
                  r = rt::round_(rt::fdiv(rt::sqrt_(uNuRules::FieldR2(uExtFeat::AgedMineUnits(w50.units, w50.web, w50.when, w50.x, w50.y), w50.web)) * (double)uScreen::v.ratio2, (double)uScreen::v.ratio1));
                }
                uVPA2::DashDotWCircle(xx, yy, r);
                if ((w50.web & 1) == 1) {
                  uVPA2::HatchWCircle(xx, yy, r, rt::round_((double)r / 5.0));
                }
              }
            } else if ((w50.web & 4) == 4) {
              if (uVPAData::v.Addon.NU) {
                r = rt::round_(rt::fdiv((double)(uExtFeat::MineRadius(uExtFeat::DecayMineUnits(w50.units, (w50.web & 1) == 1, w50.x, w50.y)) * (i32)uScreen::v.ratio2), (double)uScreen::v.ratio1));
              } else {
                r = rt::round_(rt::fdiv(rt::sqrt_(uNuRules::FieldR2(uExtFeat::DecayMineUnits(w50.units, (w50.web & 1) == 1, w50.x, w50.y), w50.web)) * (double)uScreen::v.ratio2, (double)uScreen::v.ratio1));
              }
              uVPA2::DrawWCircle(xx, yy, r);
              uVPA2::HatchWCircle(xx, yy, r, rt::round_((double)r / 5.0));
            } else {
              if (uVPAData::v.Addon.NU) {
                r = rt::round_(rt::fdiv((double)(uExtFeat::MineRadius(w50.units) * (i32)uScreen::v.ratio2), (double)uScreen::v.ratio1));
              } else {
                r = rt::round_(rt::fdiv(rt::sqrt_(uNuRules::FieldR2(w50.units, w50.web)) * (double)uScreen::v.ratio2, (double)uScreen::v.ratio1));
              }
              uVPA2::DrawWCircle(xx, yy, r);
              if ((w50.web & 1) == 1) {
                uVPA2::HatchWCircle(xx, yy, r, rt::round_((double)r / 5.0));
              }
            }
          }
        }
      }
    }
    if (uScreen::c.showM && !uVPAData::v.SimActive) {        // 1.0.50: mines nobody has seen, only felt
      uptcgraph::SetColor(uptcgraph::LightRed);
      for (const auto& g : uMessages::MineGuesses()) {
        uScreen::Abs2Scr(g.x, g.y, xx, yy);
        const i16 rr = (i16)rt::idiv((i64)g.r * uScreen::v.ratio2, uScreen::v.ratio1);
        uVPA2::DashDotWCircle(xx, yy, rr);
        if (uScreen::c.ratioN >= uScreen::PNRatio && uScreen::Abs2Scr(g.x, g.y, xx, yy)) {
          rt::sassign(s, rt::cat(rt::lit("mines? "), rt::sv(uStrF::NStr0(g.r)), rt::lit("+ ly")));
          uptcgraph::SetTextStyle(uptcgraph::SmallFont, uptcgraph::HorizDir, 4);
          uptcgraph::SetTextJustify(uptcgraph::CenterText, uptcgraph::TopText);
          uptcgraph::OutTextXY(xx, yy + rr + 3, rt::PStr<255>(rt::sv(s)));
          uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
          uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
        }
      }
      uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::ThickWidth);
      for (const auto& m : uMessages::MineTraces()) {
        i16 xa, ya, xb, yb;
        uScreen::Abs2Scr((i16)std::lround(m.x1), (i16)std::lround(m.y1), xa, ya);
        uScreen::Abs2Scr((i16)std::lround(m.x2), (i16)std::lround(m.y2), xb, yb);
        uVPA2::DrawWLine(xa, ya, xb, yb, uAuxF::No);
      }
      uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    }
    if ((uScreen::c.showP || uScreen::c.showN) && uScreen::c.ratioN >= uScreen::PNRatio) {
      if (uScreen::c.UseSmallFont) {
        uptcgraph::SetTextStyle(uptcgraph::SmallFont, uptcgraph::HorizDir, 4);
      }
      uptcgraph::SetTextJustify(uptcgraph::CenterText, uptcgraph::BottomText);
      uptcgraph::SetColor(uptcgraph::LightGray);
      if (uScreen::c.showP) {
        uVPA2::NamesStart(uScreen::c.showN);
      }
      // 4.1.81
      for (rt::Up f107(i, 1, uVPACC::NUM_PLANETS); f107.go; f107.next()) {
        if (w44.planet[i] != nullptr) {
          if (w44.xyplan[i][1] != -1 && uScreen::Abs2Scr(w44.xyplan[i][1], w44.xyplan[i][2], xx, yy)) {
            if (uScreen::c.showP) {
              c_ = w44.eplan[i].owner;
              if (c_ == 255) {
                c_ = 0;
              }
              uptcgraph::SetColor(uScreen::v.RaceColor[c_][uScreen::_P_]);
              if (uScreen::c.showN && rt::nn(w44.planet[i])->natives > 0) {
                uptcgraph::OutTextXY(xx, yy - 13, rt::PStr<255>(rt::sv(uVPAData::PlName(i, uAuxF::No))));
              } else {
                uVPA2::NamePut(i, xx, yy, rt::PStr<255>(rt::sv(uVPAData::PlName(i, uAuxF::No))));
              }
            }
            if (uScreen::c.showN) {
              {
                auto& w51 = (*rt::nn(w44.planet[i]));
                if (w51.natives > 0) {
                  if (100 - w51.climate > 84) {
                    uptcgraph::SetColor(uptcgraph::LightRed);
                  } else if (100 - w51.climate < 15) {
                    uptcgraph::SetColor(uptcgraph::LightBlue);
                  } else {
                    uptcgraph::SetColor(uptcgraph::Green);
                  }
                  rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(w51.natives / 1000)), rt::lit("'"), rt::lit(" "), rt::sv(rt::copy(rt::sv(uVPAData::c.NatRace[w51.Nrace]), 1, 5))));
                  if (w51.Ngovt != -1) {
                    rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" ("), rt::sv(uStrF::NStr0(uVPAData::NatPct(i, w51.Ngovt))), rt::lit("%)")));
                  }
                  uptcgraph::OutTextXY(xx, yy - 5, rt::PStr<255>(rt::sv(s)));
                }
              }
            }
          }
        }
      }
      if (uScreen::c.showU || !clr) {
        for (rt::Up f108(i, 1, 100); f108.go; f108.next()) {
          if (w44.ufo[i] != nullptr) {
            {
              auto& w52 = (*rt::nn(w44.ufo[i]));
              if (w52.color != 0 && uScreen::Abs2Scr(w52.x, w52.y, xx, yy)) {
                uptcgraph::SetColor(uAuxF::IIF(uScreen::c.showU, w52.color, uptcgraph::Black));
                rt::sassign(s, rt::sv(w52.name));
                uStrF::Trim(rt::as<rt::PStr<255>>(s));
                uptcgraph::OutTextXY(xx, yy - 4, rt::PStr<255>(rt::sv(s)));
              }
            }
          }
        }
      }
      if (uScreen::c.UseSmallFont) {
        uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
      }
      uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
    }
    if (uScreen::c.showA) {
      rt::sassign(mc, rt::lit("*"));
      if (uScreen::c.UseSmallFont) {
        uptcgraph::SetTextStyle(uptcgraph::SmallFont, uptcgraph::HorizDir, 4);
      }
      for (rt::Up f109(i, 1, w44.nmark); f109.go; f109.next()) {
        {
          auto& w53 = (*rt::nn(w44.mark))[i];
          if (w53.mtype != uVPAData::mrkNone && (uScreen::Abs2Scr(w53.x, w53.y, xx, yy) || rt::in(w53.mtype, {{uVPAData::mrkRCircle,uVPAData::mrkDLine}}))) {
            mc[1] = uVPAData::v.MarkGroup[w53.mtype][w53.color];
            if ((uVPAData::v.LastMarkMask < 1 || rt::cmp(rt::sv(uVPAData::v.MarkMask[uVPAData::v.CurMarkMask]), rt::lit("*")) == 0) || uStrF::PosInStr(rt::as<rt::PStr<255>>(mc), rt::as<rt::PStr<255>>(uVPAData::v.MarkMask[uVPAData::v.CurMarkMask])) != 0) {
              // Abs2Scr MUST be executed, therefore, it is first in OR
              if (w53.mtype == uVPAData::mrkRCircle) {
                uptcgraph::SetColor(w53.color);
                uVPA2::DrawWCircle(xx, yy, rt::idiv((i32)w53.radius * uScreen::v.ratio2, uScreen::v.ratio1));
              } else if (rt::in(w53.mtype, {{uVPAData::mrkLine,uVPAData::mrkLine}, {uVPAData::mrkDLine,uVPAData::mrkDLine}})) {
                uptcgraph::SetLineStyle(uAuxF::IIF(w53.mtype == uVPAData::mrkDLine, uptcgraph::DashedLn, uptcgraph::SolidLn), 0, uptcgraph::NormWidth);
                x2 = xx;
                y2 = yy;
                x2 += rt::idiv((i32)w53.dx * uScreen::v.ratio2, uScreen::v.ratio1);
                y2 -= rt::idiv((i32)w53.dy * uScreen::v.ratio2, uScreen::v.ratio1);
                uptcgraph::SetColor(w53.color);
                uVPA2::DrawWLine(xx, yy, x2, y2, uAuxF::No);
              } else {
                uVPA2::DrawMark(xx, yy, w53.color, w53.mtype);
                rt::sassign(s, rt::sv(uVPAData::GetMarkText(i)));
                if (rt::as<u8>(s) > 0 && s[1] != '`') {
                  uptcgraph::SetTextJustify(w53.xalg, w53.yalg & 3);       // 1.0.36: the rest is a flag (AiHints)
                  uptcgraph::OutTextXY(xx + (1 - w53.xalg) * 3 + 1, yy + ((w53.yalg & 3) - 1) * 3 - 1, rt::PStr<255>(rt::sv(s)));
                }
              }
            }
          }
        }
      }
      if (uScreen::c.UseSmallFont) {
        uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
      }
      uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
    }
    if (uScreen::c.showU || !clr) {
      for (rt::Up f110(i, 0, 199); f110.go; f110.next()) {
        if (w44.worm[i] != nullptr) {
          {
            auto& w54 = (*rt::nn(w44.worm[i]));
            uScreen::Abs2Scr(w54.x, w54.y, xx, yy);
            uptcgraph::SetColor(uAuxF::IIF(uScreen::c.showU, uScreen::c.cmWorm, uptcgraph::Black));
            if (uVPAData::v.Addon.NU) {
              uVPA2::DrawWCircle(xx, yy, uAuxF::Max(3, rt::idiv(4 * uScreen::v.ratio2, uScreen::v.ratio1)));
            } else {
              uVPA2::DrawWCircle(xx, yy, rt::round_(rt::fdiv(rt::exp_(rt::ln_((double)w54.mass) * (double)uVPAData::c.WormPower / 100.0) / 2.0 * (double)uScreen::v.ratio2, (double)uScreen::v.ratio1)));
            }
            if (!uVPAData::v.Addon.NU && (i & 1) == 1 && w44.worm[i - 1] != nullptr) {
              uptcgraph::MoveTo(xx, yy);
              oxx = xx;
              oyy = yy;
              {
                auto& w55 = (*rt::nn(w44.worm[i - 1]));
                uScreen::Abs2Scr(w55.x, w55.y, xx, yy);
              }
              if (uScreen::c.showU && (uScreen::c.cmWorm & 8) == 8) {
                uptcgraph::SetColor(uScreen::c.cmWorm ^ 8);
              }
              uptcgraph::SetLineStyle(uptcgraph::DashedLn, 0, uptcgraph::NormWidth);
              if (uScreen::c.AltWormholes) {
                uVPA2::DrawWLine(oxx, oyy, xx, yy, uAuxF::Yes);
              } else {
                // not AltWormhole
                uptcgraph::MoveTo(oxx, oyy);
                uptcgraph::LineTo(xx, yy);
              }
            }
          }
        }
      }
      if (uVPAData::v.Addon.NU && uNuGame::v.NuHasWorm) {
        // 4.1.14: track between the two ends
        uptcgraph::SetLineStyle(uptcgraph::DashedLn, 0, uptcgraph::NormWidth);
        for (rt::Up f111(i, 1, uNuGame::v.NuWormN); f111.go; f111.next()) {
          if (uNuGame::v.NuWorm[i].tx != 0 || uNuGame::v.NuWorm[i].ty != 0) {
            uptcgraph::SetColor(uAuxF::IIF(uScreen::c.showU, uScreen::c.cmWorm ^ 8, uptcgraph::Black));
            uScreen::Abs2Scr(uNuGame::v.NuWorm[i].x, uNuGame::v.NuWorm[i].y, xx, yy);
            uScreen::Abs2Scr(uNuGame::v.NuWorm[i].tx, uNuGame::v.NuWorm[i].ty, oxx, oyy);
            uptcgraph::MoveTo(xx, yy);
            uptcgraph::LineTo(oxx, oyy);
          }
        }
        uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
      }
      for (rt::Up f112(i, 1, 100); f112.go; f112.next()) {
        if (w44.ufo[i] != nullptr) {
          {
            auto& w56 = (*rt::nn(w44.ufo[i]));
            uScreen::Abs2Scr(w56.x, w56.y, xx, yy);
            uptcgraph::SetColor(uAuxF::IIF(uScreen::c.showU, w56.color, uptcgraph::Black));
            uVPA2::DrawWCircle(xx, yy, rt::idiv((i32)w56.radius * uScreen::v.ratio2, uScreen::v.ratio1));
          }
        }
      }
      if (uVPAData::v.turn == uVPAData::c.today) {
        // 4.1.73: A3 - Ufos 101+ (SKORE, UTIL.DAT 33), today only
        for (rt::Up f113(i, uUtilExt::XUfoFirst, uUtilExt::XUfoLast); f113.go; f113.next()) {
          if (uUtilExt::v.XUfo[i] != nullptr) {
            {
              auto& w57 = (*rt::nn(uUtilExt::v.XUfo[i]));
              if (uScreen::Abs2Scr(w57.x, w57.y, xx, yy)) {
                uptcgraph::SetColor(uAuxF::IIF(uScreen::c.showU, w57.color, uptcgraph::Black));
                uVPA2::DrawWCircle(xx, yy, uAuxF::Max(2, rt::idiv((i32)w57.radius * uScreen::v.ratio2, uScreen::v.ratio1)));
                rt::sassign(s, rt::sv(w57.name));
                uStrF::Trim(rt::as<rt::PStr<255>>(s));
                if (uScreen::c.UseSmallFont) {
                  uptcgraph::SetTextStyle(uptcgraph::SmallFont, uptcgraph::HorizDir, 4);
                }
                uptcgraph::SetTextJustify(uptcgraph::CenterText, uptcgraph::BottomText);
                uptcgraph::OutTextXY(xx, yy - 4, rt::PStr<255>(rt::sv(s)));
                uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
                if (uScreen::c.UseSmallFont) {
                  uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
                }
              }
            }
          }
        }
      }
    }
    if (uVPAData::v.Addon.NU && uNuGame::c.NuShowK) {
      uVPA2::DrawStellar(uAuxF::No);
    }
    if (uVPAData::v.Addon.NU && uNuGame::c.NuShowJ) {      // 1.0.43
      DrawTrade(uAuxF::No);
    }
    // 4.1.1
    if (uVPAData::v.Addon.NU && uNuGame::c.NuShowB) {
      uVPA2::DrawSectors(uAuxF::No);
    }
    // 4.1.40
    if (uScreen::c.showX && uVPAData::v.turn == uVPAData::c.today) {
      mexptr = uVPAData::v.MineExplosions;
      while (rt::nn(mexptr)->next != nullptr) {
        uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
        uptcgraph::SetColor(7);
        uScreen::Abs2Scr(rt::nn(mexptr)->x1, rt::nn(mexptr)->y1, xx, yy);
        uScreen::Abs2Scr(rt::nn(mexptr)->x2, rt::nn(mexptr)->y2, x2, y2);
        if ((uScreen::c.ratioN > 1 && rt::abs64(y2 - yy) < 480 && rt::abs64(x2 - xx) < uScreen::SMX + 1) || (uScreen::c.ratioN == 1 && rt::abs64(y2 - yy) < 240 && rt::abs64(x2 - xx) < uScreen::SCX)) {
          uVPA2::DrawWLine(xx, yy, x2, y2, uAuxF::No);
        }
        mexptr = rt::nn(mexptr)->next;
      }
      for (rt::Up f114(i, 1, uUtilExt::v.NumBang); f114.go; f114.next()) {
        // 4.1.73: A3 - PHost explosions from UTIL.DAT
        {
          auto& w58 = uUtilExt::v.Bang[i];
          if (uScreen::Abs2Scr(w58.x, w58.y, xx, yy)) {
            switch (w58.kind) {
            case uUtilExt::bkMineHit: {
              uVPA2::DrawMark(xx, yy, uptcgraph::Yellow, uVPAData::mrkFlag);
              break;
            }
            case uUtilExt::bkMineField: {
              uVPA2::DrawMark(xx, yy, uptcgraph::LightGray, uVPAData::mrkRhombe);
              break;
            }
            default: {
              uVPA2::DrawMark(xx, yy, uptcgraph::LightRed, uVPAData::mrkCross);
              break;
            }
            }
          }
        }
      }
    }
    if (uScreen::c.showR3) {
      uManager::MgrDrawLayer();
    }
    // 4.1.82
    if (uScreen::c.showV && uVPAData::v.Addon.Teleport) {
      // View Teleport
      if (uScreen::c.UseSmallFont) {
        uptcgraph::SetTextStyle(uptcgraph::SmallFont, uptcgraph::HorizDir, 4);
      }
      for (rt::Up f115(i, 1, uVPACC::NUM_PLANETS); f115.go; f115.next()) {
        l0 = uVPA4::GetTeleportDataTX(i, c_, l1);
        if (l0 == 0) {
          // No TX, check RX
          l0 = uVPA4::GetTeleportDataRX(i, c_, l1);
          if (l0 != 0 && uScreen::c.ratioN >= uScreen::PNRatio) {
            // RX and View
            if (l0 > 0) {
              rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(l0)), rt::lit("^: "), rt::sv(uStrF::NStr0(l1)), rt::chs(uVPAData::c.TPFCode[c_])));
            } else {
              rt::sassign(s, rt::cat(rt::lit(" "), rt::chs(uVPAData::c.TPFCode[c_])));
            }
            // RX but no TX
            uScreen::Abs2Scr(w44.xyplan[i][1], w44.xyplan[i][2], xx, yy);
            uptcgraph::SetTextJustify(uptcgraph::RightText, uptcgraph::CenterText);
            uptcgraph::SetColor(c_);
            uVPA2::DrawMark(xx - 8, yy, c_, uVPAData::mrkArrow3);
            uptcgraph::OutTextXY(xx - 12, yy - 1, rt::PStr<255>(rt::sv(s)));
          }
        } else {
          // TX
          uScreen::Abs2Scr(w44.xyplan[i][1], w44.xyplan[i][2], xx, yy);
          uptcgraph::SetColor(c_);
          if (l0 > 0) {
            // TX Resolved
            uScreen::Abs2Scr(w44.xyplan[l0][1], w44.xyplan[l0][2], x2, y2);
            uptcgraph::SetLineStyle(uptcgraph::UserBitLn, 34952, uptcgraph::NormWidth);
            uVPA2::DrawWLine(xx, yy, x2, y2, uAuxF::No);
            rt::sassign(s, rt::cat(rt::sv(uStrF::NStr0(l1)), rt::chs(uVPAData::c.TPFCode[c_])));
            uptcgraph::SetTextJustify(uptcgraph::CenterText, uptcgraph::CenterText);
            uptcgraph::OutTextXY(uAuxF::Min(xx, x2) + (uAuxF::Max(xx, x2) - uAuxF::Min(xx, x2)) / 2, uAuxF::Min(yy, y2) + (uAuxF::Max(yy, y2) - uAuxF::Min(yy, y2)) / 2, rt::cat(rt::lit("#"), rt::sv(uStrF::NStr(i)), rt::lit(" -> #"), rt::sv(uStrF::NStr(l0)), rt::lit(": "), rt::sv(s)));
          } else {
            rt::sassign(s, rt::cat(rt::lit(" "), rt::chs(uVPAData::c.TPFCode[c_])));
          }
          // TX But no RX
          if (uScreen::c.ratioN >= uScreen::PNRatio) {
            uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::CenterText);
            uVPA2::DrawMark(xx + 9, yy, c_, uVPAData::mrkArrow3);
            uptcgraph::OutTextXY(xx + 12, yy - 1, rt::PStr<255>(rt::sv(s)));
          }
        }
      }
      uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
      if (uScreen::c.UseSmallFont) {
        uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
      }
    }
    for (rt::Up f116(i, 1, uVPACC::NUM_SHIPS); f116.go; f116.next()) {
      if (w44.ship[i] != nullptr && uVPAData::v.splan[i] != 0) {
        {
          auto& w59 = (*rt::nn(w44.ship[i]));
          if (w59.when == uVPAData::v.turn) {
            if (uScreen::Abs2Scr(w59.x, w59.y, xx, yy)) {
              c_ = uScreen::v.RaceColor[w59.owner][uScreen::_S_];
              c_ = uAuxF::IIF((w59.owner == uVPAData::v.player && uScreen::c.showS) || (w59.owner != uVPAData::v.player && uScreen::c.showE), c_, uptcgraph::Black);
              uptcgraph::SetColor(c_);
              uptcgraph::Circle(xx, yy, uAuxF::IIF(w59.owner == uVPAData::v.player, 3, 2));
            }
          }
        }
      }
    }
    for (rt::Up f117(i, 1, uVPACC::NUM_PLANETS); f117.go; f117.next()) {
      if (w44.xyplan[i][1] != -1 && uScreen::Abs2Scr(w44.xyplan[i][1], w44.xyplan[i][2], xx, yy)) {
        c_ = w44.eplan[i].owner;
        if (c_ == 255) {
          c_ = 0;
        }
        c_ = uAuxF::IIF((w44.eplan[i].activity & uVPAData::EP_Base) == 0, uScreen::v.RaceColor[c_][uScreen::_P_], uScreen::v.RaceColor[c_][uScreen::_B_]);
        uptcgraph::PutPixel(xx, yy, c_);
        if ((uScreen::c.LargePlanets && uScreen::c.ratioN > 1) || (w44.eplan[i].activity & uVPAData::EP_Base) != 0) {
          uptcgraph::PutPixel(xx - 1, yy, c_);
          uptcgraph::PutPixel(xx + 1, yy, c_);
          uptcgraph::PutPixel(xx, yy - 1, c_);
          uptcgraph::PutPixel(xx, yy + 1, c_);
        }
      }
    }
    for (rt::Up f118(i, 1, uVPACC::NUM_SHIPS); f118.go; f118.next()) {
      if (w44.ship[i] != nullptr && uVPAData::v.splan[i] == 0) {
        {
          auto& w60 = (*rt::nn(w44.ship[i]));
          if (w60.when == uVPAData::v.turn && w60.owner != uVPAData::v.player) {
            if (uScreen::Abs2Scr(w60.x, w60.y, xx, yy)) {
              uptcgraph::PutPixel(xx, yy, uAuxF::IIF(uScreen::c.showE, uScreen::v.RaceColor[w60.owner][uScreen::_S_], uptcgraph::Black));
            }
          }
        }
      }
    }
    for (rt::Up f119(i, 1, uVPACC::NUM_SHIPS); f119.go; f119.next()) {
      if (w44.ship[i] != nullptr && uVPAData::v.splan[i] == 0) {
        {
          auto& w61 = (*rt::nn(w44.ship[i]));
          if (w61.when == uVPAData::v.turn && w61.owner == uVPAData::v.player) {
            if (uScreen::Abs2Scr(w61.x, w61.y, xx, yy)) {
              c_ = uScreen::v.RaceColor[w61.owner][uScreen::_S_];
              if (uScreen::c.showS || uptcgraph::GetPixel(xx, yy) == c_) {
                uptcgraph::PutPixel(xx, yy, uAuxF::IIF(uScreen::c.showS, c_, uptcgraph::Black));
              }
            }
          }
        }
      }
    }
  }
  uExtFeat::ExtFeatDrawMapEndHook();
  if (uVPAData::c.distlock != 0) {
    uVPA2::DrawDistLock();
  }
  if (uVPA2::c.dline) {
    uVPA2::c.dline = uAuxF::No;
    uVPA2::DrawDistLine();
  }
  // if not showT then
  uVPA2::DrawPath();
  uVPA2::DrawShipRange();
  uVPA3::DrawWarpCircles();
  uVPA3::DrawPlanetYnfos();
  if (uScreen::c.showC) {
    uScreen::ShowClock();
  }
  // if showF and (turn=today) and (clr) then ShowForecast;
  uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
  uMouse::c.MouseDisabled = uAuxF::No;
  uScreen::MouseOn();
}

void LockDistTarget(i16 xx, i16 yy) {
  i16 i;
  i16 n;
  i16 mm;
  float dd;
  i16 mx;
  i16 my;
  rt::PStr<6> s;
  rt::PStr<6> s1;
  rt::PStr<6> s2;
  uVPAData::SRec dlsh1;
  rt::Arr<rt::Arr<i16,1,2>,1,2> lsxy0;
  if (uVPA2::c.dline) {
    uVPA2::DrawDistLine();
  }
  uScreen::Abs2Scr(xx, yy, mx, my);
  rt::move(&uVPAData::v.lsxy, &lsxy0, 8);
  uScreen::Abs2Scr(uVPA2::v.dlx, uVPA2::v.dly, uVPAData::v.lsxy[1][1], uVPAData::v.lsxy[1][2]);
  uVPAData::v.lsxy[2][1] = mx;
  uVPAData::v.lsxy[2][2] = my;
  uVPA2::DrawDistLine();
  if (uVPAData::c.forceDL) {
    uVPAData::c.forceDL = uAuxF::No;
  } else if (!uAuxF::Diff((void*)&uVPAData::v.lsxy, (void*)&lsxy0, 8)) {
    return;
  }
  if (uScreen::c.MapWrap) {
    if (uAuxF::Sign(uVPA2::v.dlx - xx) != uAuxF::Sign(uVPAData::v.lsxy[1][1] - uVPAData::v.lsxy[2][1])) {
      xx += uScreen::c.MapSize * uAuxF::Sign(uVPAData::v.lsxy[2][1] - uVPAData::v.lsxy[1][1]);
    }
    if (uAuxF::Sign(yy - uVPA2::v.dly) != uAuxF::Sign(uVPAData::v.lsxy[1][2] - uVPAData::v.lsxy[2][2])) {
      yy += uScreen::c.MapSize * uAuxF::Sign(uVPAData::v.lsxy[1][2] - uVPAData::v.lsxy[2][2]);
    }
  }
  dd = (float)((double)rt::round_(rt::sqrt_((double)uVPAData::Distance2(uVPA2::v.dlx, uVPA2::v.dly, xx, yy)) * 10.0 - 0.1) / 10.0);
  // dd:=Trunc(Sqrt(Distance2(dlx,dly,xx,yy))*10)/10;
  rt::str(rt::frs(dd, 4, uVPA2::DistanceDigits), s);
  uptcgraph::SetColor(uptcgraph::LightGray);
  uScreen::Clear(uScreen::MX0, uVPAData::c.dll + 2, uScreen::SRX, 479);
  if (uVPAData::c.dll > 400) {
    uptcgraph::OutTextXY(uScreen::MX0, 472, rt::cat(rt::lit("Distance = "), rt::sv(s)));
  } else {
    uptcgraph::OutTextXY(uScreen::MX0, 370, rt::cat(rt::lit("Distance = "), rt::sv(s)));
    uptcgraph::OutTextXY(uScreen::MX0, 380, rt::PStr<255>(rt::lit("Warp  Time  Fuel")));
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::Line(uScreen::MX0, 388, uScreen::MX0 + 127, 388);
    if (uVPAData::v.turn == uVPAData::c.today && uVPAData::c.RWMode && uVPAData::c.distlock > 0 && (uVPAData::c.distlock & uVPAData::LockHi) == uVPAData::LockS && !uVPA2::pv.WebChoosing) {
      if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[uVPAData::c.distlock & uVPAData::LockLo] != nullptr) {
        if (rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[uVPAData::c.distlock & uVPAData::LockLo])->owner == uVPAData::v.player) {
          // 4.1.58: the sweep hint
          i = uVPA2::FieldAt(xx, yy, uAuxF::Yes);
          if (i == 0) {
            i = uVPA2::FieldAt(xx, yy, uAuxF::No);
          }
          if (i > 0) {
            uptcgraph::SetColor(uptcgraph::Yellow);
            uptcgraph::OutTextXY(uScreen::MX0, 362, rt::cat(rt::lit("Alt-E: sweep "), rt::sv(uVPA2::FieldName(i))));
            uptcgraph::SetColor(uptcgraph::LightGray);
          }
        }
      }
    }
    {
      auto& w62 = uVPAData::v.dlship;
      if (((w62.mass == -1 || w62.hull == -1) || w62.El == -1) || w62.fuel == -1) {
        return;
      }
      w62.wx = xx - uVPA2::v.dlx;
      w62.wy = yy - uVPA2::v.dly;
      uVPAData::v.dlship.mission = uAuxF::IIF(uVPAData::v.dlc == 1, 10, uAuxF::IIF(uVPAData::v.dlship.mission == 7, 7, 0));
      if (dd == 0.0f) {
        if (uVPAData::v.dlc == 1) {
          dlsh1 = uVPAData::v.dlship;
          uVPAData::CalcMove(dlsh1, uVPAData::StdTowPtr(dlsh1), uAuxF::No);
          n = uVPAData::v.dlship.fuel - dlsh1.fuel;
          uptcgraph::SetColor(uAuxF::IIF(uVPAData::v.dlship.fuel > n, uptcgraph::LightGray, uptcgraph::Brown));
          uptcgraph::OutTextXY(uScreen::MX0, 392, rt::cat(rt::lit("Cloaking : "), rt::sv(uStrF::NStr0(n)), rt::lit(" kt")));
        }
        if (uVPAData::v.dlc == 1 && uVPAData::v.turn == uVPAData::c.today && uVPAData::v.dlship.owner == uVPAData::v.player) {
          // 4.1.76: was dlc<>2 - a lone "C" without "Cloaking"
          uptcgraph::SetColor(uptcgraph::White);
          uptcgraph::OutTextXY(uScreen::MX0, 392, rt::PStr<255>(rt::lit("C")));
        }
        return;
      }
      Bool mineCol = false;
      for (rt::Up f120(i, 1, 9); f120.go; f120.next()) {
        dlsh1 = uVPAData::v.dlship;
        dlsh1.warp = i;
        uVPAData::CalcMovement(&dlsh1, uVPAData::StdTowPtr(dlsh1), mm, n);
        uptcgraph::SetColor(uAuxF::IIF(mm > w62.fuel, uAuxF::IIF(i == uVPAData::v.dlship.warp, uptcgraph::Brown, uptcgraph::DarkGray), uAuxF::IIF(i == uVPAData::v.dlship.warp, uptcgraph::Yellow, uptcgraph::LightGray)));
        if (uVPAData::c.distlock < 0) {
          n += uVPAData::v.dlt;
        }
        if (uVPAData::c.distlock < 0) {
          mm += uVPAData::v.dlf;
        }
        rt::str(rt::fi(i, 2), s);
        if (n >= 20000) {
          rt::sassign(s1, rt::lit(" too"));
          rt::sassign(s2, rt::lit("long"));
        } else {
          rt::str(rt::fi(n, 4), s1);
          rt::sassign(s2, rt::sv(uStrF::NStrMax(mm, 4, '+')));
          for (rt::Up f121(n, 1, 3); f121.go; f121.next()) {
            if (s2[n] == '-') {
              s2[n] = '+';
            }
          }
        }
        uptcgraph::OutTextXY(uScreen::MX0 + 8, 380 + i * 10, rt::cat(rt::sv(s), rt::lit("   "), rt::sv(s1), rt::lit("  "), rt::sv(s2)));
        uptcgraph::Line(uScreen::MX0, 388 + i * 10, uScreen::MX0 + 127, 388 + i * 10);
        if (uVPAData::v.turn == uVPAData::c.today && w62.owner == uVPAData::v.player && w62.ship_id >= 1) {      // 1.0.35: odds to hit a mine this turn
          uVPAData::SRec e = uVPAData::v.dlship, a = uVPAData::v.dlship;
          a.x = uVPA2::v.dlx;
          a.y = uVPA2::v.dly;
          e.x = a.x;
          e.y = a.y;
          e.warp = i;
          uVPAData::CalcMove(e, uVPAData::StdTowPtr(e), uAuxF::No);
          double ly;
          Bool kills;
          if (const int p = MineRisk(&a, e.x, e.y, i, uVPAData::v.dlc == 1, ly, kills); p >= 0) {
            const u8 was = uptcgraph::GetColor();
            uptcgraph::SetColor(kills ? uptcgraph::LightRed : uptcgraph::Yellow);
            rt::str(rt::fi(p, 3), s1);
            uptcgraph::OutTextXY(uScreen::MX0 + 136, 380 + i * 10, rt::cat(rt::sv(s1), rt::lit("%")));
            uptcgraph::SetColor(was);
            mineCol = true;
          }
        }
        if (i != uVPAData::v.dlship.warp && uVPAData::v.turn == uVPAData::c.today) {
          uptcgraph::SetColor(uptcgraph::White);
          uptcgraph::OutTextXY(uScreen::MX0 + 8, 380 + i * 10, rt::PStr<255>(rt::sv(s)));
        }
        if (uVPAData::v.dlc == 1) {
          uptcgraph::SetColor(uptcgraph::LightGray);
          uptcgraph::OutTextXY(uScreen::SRX + 1 - 8, 380 + i * 10, rt::copy(rt::lit("Cloaked"), i, 1));
        }
      }
      if (mineCol) {
        uptcgraph::SetColor(uptcgraph::LightGray);
        uptcgraph::OutTextXY(uScreen::MX0 + 136, 380, rt::PStr<255>(rt::lit("Mine")));
      }
      if (uVPAData::v.dlc == 1 && uVPAData::v.turn == uVPAData::c.today) {
        // 4.1.76: was dlc<>2 - the "C" stayed without "Cloaked"
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(uScreen::SRX + 1 - 8, 390, rt::PStr<255>(rt::lit("C")));
      }
    }
  }
}

// procedure LockDistTarget (lx,ly:int);
// var   i,n,mm  : int;
// ef,r    : long;
// i2      : int;
// nd,dd   : single;
// mx,my   : int;
// s,s1,s2 : string[6];
// h,h1    : sptr;
// kf      : single;
// clFB    : int;
// n1      : int;
// begin
// if dline then DrawDistLine;
// Abs2Scr(lx,ly,mx,my);
// Abs2Scr(dlx,dly,lsxy[1,1],lsxy[1,2]);
// lsxy[2,1]:=mx; lsxy[2,2]:=my;
// DrawDistLine;
// if MapWrap then
// begin
// if Sign(dlx-lx)<>Sign(lsxy[1,1]-lsxy[2,1]) then inc(lx,MapSize*Sign(lsxy[2,1]-lsxy[1,1]));
// if Sign(ly-dly)<>Sign(lsxy[1,2]-lsxy[2,2]) then inc(ly,MapSize*Sign(lsxy[1,2]-lsxy[2,2]));
// end;
// dd:=Sqrt(Distance2(dlx,dly,lx,ly));
// Str(dd:4:1,s);
// SetColor(LightGray);
// Clear(MX0,dll+2,SRX,479);
// if dll>400 then OutTextXY(MX0,472,'Distance = '+s)
// else begin
// OutTextXY(MX0,370,'Distance = '+s);
// OutTextXY(MX0,380,'Warp  Time  Fuel');
// SetLineStyle(SolidLn,0,NormWidth);
// Line(MX0,388,623,388);
// h:=TTurn^.data^.ship[Abs(distlock) and LockLo];
// if (h=nil) or (h^.mass=-1) or (h^.hull=-1) or (h^.El=-1) or (h^.fuel=-1) then Exit;
// with h^ do
// begin
// mm:=mass;
// n1:=IIF(mission=7,tow_ship,0);
// if n1>0 then               { tow }
// begin
// h1:=TTurn^.data^.ship[n1];
// if (h1<>nil) then if (h1^.mass<>-1) then inc(mm,h1^.mass);
// if TSh=n1 then inc(mm,TN+TT+TD+TM+TC+TS);
// end;
// end;
// if dlc=1 then
// begin
// i:=h^.mission;
// h^.mission:=10;
// clFB:=CloakFuel(h);
// h^.mission:=i;
// end
// else clFB:=0;
// if distlock<0 then dec(mm,MinL(h^.fuel,dlf));
// if dd=0 then
// begin
// if dlc=1 then
// begin
// SetColor(IIF(h^.fuel>clFB,LightGray,Brown));
// OutTextXY(MX0,392,'Cloaking : '+NStr0(clFB)+' kt');
// end;
// if (dlc<>2) and (turn=today) and (h^.owner=player) then
// begin
// SetColor(White);
// OutTextXY(MX0,392,'C');
// end;
// Exit;
// end;
// for i:=1 to 9 do
// begin
// i2:=i*i;                        { XREF to CalcFuel }
// if IsShipFunc(h^,hfGravitonic) then i2:=i2*2;
// ef:=Engines[h^.El].burn[i];
// kf:=ef/100000;
// SetColor(IIF(i=dlw{h^.warp},Yellow,LightGray));
// Str(i:2,s);
// if dd<i2+1 then n:=1 else n:=Ceil(dd/i2); { XREF to ETA }
// if distlock<0 then inc(n,dlt);
// Str(n:4,s1);
// dec(n);
// if n>0 then r:=Trunc(long(mm)*(1.0-Exp(Ln(1-kf)*n)))
// else r:=0;
// nd:=dd-long(i2)*n;
// inc( r , long(clFB)*(n+1)+Trunc(nd*((long(mm)-MinL(r,h^.fuel)) div 10)*(ef/i2)/10000) ); {local XREF}
// if distlock<0 then inc(r,dlf);
// if i=dlw{h^.warp} then
// begin
// if dd>i2 then nd:=i2 else nd:=dd;
// dlf0:=Trunc(nd*(mm div 10)*(ef/i2)/10000)+clFB;       { local XREF }
// end;
// if r>h^.fuel then SetColor(IIF(i=dlw{h^.warp},Brown,DarkGray));
// s2:=NStrMax(r,4,'+');
// OutTextXY(MX0+8,380+i*10,s+'   '+s1+'  '+s2);
// Line(MX0,388+i*10,623,388+i*10);
// if (i<>dlw) and (turn=today) and (h^.owner=player) then
// begin
// SetColor(White);
// OutTextXY(MX0+8,380+i*10,s);
// end;
// if dlc=1 then
// begin
// SetColor(LightGray);
// OutTextXY((SRX+1)-8,380+i*10,Copy('Cloaked',i,1));
// end;
// end;
// if (dlc<>2) and (turn=today) and (h^.owner=player) then
// begin
// SetColor(White);
// OutTextXY((SRX+1)-8,380+1*10,'C');
// end;
// end;
// end;
void CenterMap(i16 x, i16 y, Bool forced) {
  i16 sx;
  i16 sy;
  uScreen::Abs2Scr(x, y, sx, sy);
  if ((((forced || sx < 0) || sy < 0) || sx > uScreen::SMX) || sy > 479) {
    uScreen::c.x0 += sx - uScreen::SCX;
    uScreen::c.y0 += sy - 240;
    uScreen::MoveMouseTo(uScreen::SCX, 240);
    uVPA2::DrawMap(uAuxF::Yes);
    if (uVPAData::c.distlock != 0) {
      uVPA2::LockDistTarget(uScreen::v.mmx, uScreen::v.mmy);
    }
  }
}

// 4.1.55: + on the real turn without a running simulation (4.1.74: every time)
void SimHint() {
  u16 k;
  i16 mx0;
  i16 my0;
  uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
  const Bool plan = uSimul::HavePlan();
  uScreen::Clear(0, 459, uScreen::SMX, 479);
  uptcgraph::SetColor(uptcgraph::Yellow);
  uptcgraph::OutTextXY(0, plan ? 460 : 468, rt::PStr<255>(rt::lit("Simulate the next turn(s)\? Y = yes (+ - =)")));
  if (plan) {
    uptcgraph::OutTextXY(0, 468, rt::PStr<255>(rt::lit("Old plan is kept. D = drop it, start new")));
  }
  mx0 = uMouse::v.MouseX;
  my0 = uMouse::v.MouseY;
  k = 0;
  do {
    if (uKeyboard::KeyPressed()) {
      k = uKeyboard::ReadKey();
      break;
    }
    if ((rt::abs64(uMouse::v.MouseX - mx0) > 2 || rt::abs64(uMouse::v.MouseY - my0) > 2) || uMouse::v.MouseButtons != 0) {
      break;
    }
  } while (true);
  if (k != 121 && k != 89 && !(plan && (k == 100 || k == 68))) {
    uVPA2::DrawMap(uAuxF::Yes);                          // no strip without map
  }
  if (plan && (k == 100 || k == 68)) {
    uSimul::DropPlan();
    uSimul::SimKey(1);
  } else if (k == 121 || k == 89) {
    uSimul::SimKey(1);
  } else if (k != 0 && k != 43) {
    uScreen::c.ForceKey = k;
  }
}

void Zoom(u8 k) {
  i16 mx;
  i16 my;
  Bool w0;
  uScreen::Scr2Abs(uMouse::v.MouseX, uMouse::v.MouseY, mx, my);
  if (k == 0) {
    uScreen::c.ratioN = 1;
  } else {
    uScreen::c.ratioN += k;
    if (uScreen::c.ratioN == 0) {
      uScreen::c.ratioN = uScreen::NRatios;
    }
    if (uScreen::c.ratioN > uScreen::NRatios) {
      uScreen::c.ratioN = 1;
    }
  }
  uScreen::InitRatios();
  uScreen::c.x0 = 0;
  uScreen::c.y0 = 0;
  uScreen::WholeMap();
  w0 = uScreen::c.MapWrap;
  uScreen::c.MapWrap = uAuxF::No;
  if (uScreen::c.ratioN == 1) {
    uScreen::Abs2Scr(mx, my, uMouse::v.MouseX, uMouse::v.MouseY);
    uMouse::v.MouseX = uAuxF::Min(uAuxF::Max(uMouse::v.MouseX, 0), uScreen::SMX);
    uMouse::v.MouseY = uAuxF::Min(uAuxF::Max(uMouse::v.MouseY, 0), 479);
  } else {
    uScreen::Abs2Scr(mx, my, uScreen::c.x0, uScreen::c.y0);
    uScreen::c.x0 -= uScreen::SCX - 1;
    uScreen::c.y0 -= 239;
    uMouse::v.MouseX = uScreen::SCX;
    uMouse::v.MouseY = 240;
  }
  uScreen::c.MapWrap = w0;
  uScreen::MoveMouseTo(uMouse::v.MouseX, uMouse::v.MouseY);
  uVPA2::DrawMap(uAuxF::Yes);
  if (uVPAData::c.lock != 0) {
    uVPAData::c.force = uVPAData::c.lock;
    uScreen::c.ForceKey = 13;
  } else {
    uVPA2::MouseMove();
  }
}

static bool ChHeld = false, ChMoved = false;
static i32 ChLast = 0;
static bool ChScroll(int dx, int dy) {
  i16 x1 = 0, x2 = 0, y1 = 0, y2 = 0, r = 0;
  const Bool wrap = uScreen::c.MapWrap;
  if (!wrap) {
    uScreen::Scr2Abs(0, 0, x1, y2);
    uScreen::Scr2Abs(uScreen::SMX, 479, x2, y1);
    r = (x2 - x1) / 2;
  }
  const i16 ox = uScreen::c.x0, oy = uScreen::c.y0;
  if (dx < 0 ? wrap || x1 > uScreen::c.MapX0 - r : dx > 0 && (wrap || x2 < uScreen::c.MapY0 + r)) {
    uScreen::c.x0 += dx;
  }
  if (dy < 0 ? wrap || y2 < uScreen::c.MapY0 + r : dy > 0 && (wrap || y1 > uScreen::c.MapX0 - r)) {
    uScreen::c.y0 += dy;
  }
  if (wrap) {
    for (i16* q : {&uScreen::c.x0, &uScreen::c.y0}) {
      if (*q > uScreen::c.MapSSize) {
        *q -= uScreen::c.MapSSize;
      } else if (*q < -uScreen::c.MapSSize) {
        *q += uScreen::c.MapSSize * 2;
      }
    }
  }
  if (uScreen::c.x0 == ox && uScreen::c.y0 == oy) {
    return false;
  }
  if (!ChHeld) {
    uMouse::LockScreen();                                  // until the chooser has drawn its points
    ChHeld = true;
  }
  return true;
}

void ChooserEnd() {
  if (ChHeld) {
    uMouse::UnlockScreen();
    ChHeld = false;
  }
  ChMoved = false;
  uScreen::c.mEvent = 0;
}

u16 ChooserKey() {
  if (ChHeld) {
    uMouse::UnlockScreen();
    ChHeld = false;
  }
  const i32 lock = uMouse::SuspendScreenLock();
  const auto done = [&](u16 k) {
    uMouse::ResumeScreenLock(lock);
    return k;
  };
  uScreen::c.mEvent = 0;
  while (true) {
    if (uKeyboard::KeyPressed()) {
      const u16 k = uKeyboard::ReadKey();
      switch (k) {
      case 64256: case 64512:                              // wheel: at the pointer, as on the map
        if (k == 64256 ? uScreen::c.ratioN < uScreen::NRatios : uScreen::c.ratioN > 1) {
          uVPA2::Zoom(k == 64256 ? 1 : 255);
          return done(0);
        }
        continue;
      case 29440: case 29696: case 36096: case 37120:      // Ctrl-arrows
        uMouse::ResumeScreenLock(lock);
        ChScroll(k == 29440 ? -50 : k == 29696 ? 50 : 0, k == 36096 ? -50 : k == 37120 ? 50 : 0);
        return 0;
      }
      return done(k);
    }
    const i16 mx = uMouse::v.MouseX, my = uMouse::v.MouseY, ev = uScreen::c.mEvent;
    const Bool map = uMouse::c.MouseRawX <= uScreen::SMX + 62;
    uScreen::c.mEvent = 0;
    if (ev == uMouse::EvMouseMove) {
      ChMoved = true;
    }
    if (ev == uMouse::EvCtPress) {
      uVPA2::Zoom((uKeyboard::KbdFlags() & uKeyboard::KbdShft) != 0 ? 255 : (uKeyboard::KbdFlags() & uKeyboard::KbdCtrl) != 0 ? 0 : 1);
      return done(0);
    }
    const Bool edge = uScreen::c.AutoScroll && ChMoved && !uMouse::c.MouseProgPos && map && (mx < 8 || mx > uScreen::SMX - 8 || my < 14 || my > 465);
    if ((ev == uMouse::EvRtPress && map) || edge) {
      const i32 dt = (i32)((i64)uTPCompat::MsTimer() - ChLast);
      if (ev != uMouse::EvRtPress && dt >= 0 && dt < 25) {
        continue;
      }
      ChLast = uTPCompat::MsTimer();
      const int st = ev == uMouse::EvRtPress ? 50 : uAuxF::Max(1, (20 * uAuxF::Min(dt < 0 ? 110 : dt, 110) + 55) / 110);
      const int dx = mx <= uScreen::SMX / 4 ? -st : mx >= uScreen::SMX - uScreen::SMX / 4 ? st : 0, dy = my < 120 ? -st : my > 359 ? st : 0;
      uMouse::ResumeScreenLock(lock);
      if (ChScroll(dx, dy)) {
        return 0;
      }
      uMouse::SuspendScreenLock();
    }
  }
}

void SetScreenPos(u8 n) {
  if ((uKeyboard::KbdFlags() & uKeyboard::KbdShft) != 0) {
    // store screen pos
    rt::move(&uScreen::c.ratioN, &uScreen::v.ScreenPos[n], 25);
    uScreen::v.ScreenPos[n].force = uVPAData::c.lock;
    rt::write(rt::Output, {rt::fi(uScreen::c.y0), rt::fs(rt::lit(":")), rt::fi(uScreen::v.ScreenPos[n].y0), rt::fs(rt::lit("   "))});
    rt::iochk();
  } else if (uScreen::v.ScreenPos[n].ratioN != 0) {
    // retrieve screen pos
    uVPA2::MouseMove();
    // Move(ScreenPos[n],ratioN,SizeOf(VPAScr)-2-NShowmax); { without showflags }
    uScreen::c.ratioN = uScreen::v.ScreenPos[n].ratioN;
    uScreen::c.x0 = uScreen::v.ScreenPos[n].x0;
    uScreen::c.y0 = uScreen::v.ScreenPos[n].y0;
    uScreen::InitRatios();
    uVPAData::c.force = uScreen::v.ScreenPos[n].force;
    uVPA2::DrawMap(uAuxF::Yes);
    if (uVPAData::c.force != 0) {
      uScreen::c.ForceKey = 13;
    }
  }
}

void InitObjList() {
  i16 i;
  i16 j;
  uVPAData::SRec* h;
  uVPAData::PRec* p;
  i16 fa;
  i16 fc;
  uVPAData::ShipSortRecord swap;
  i16 towed;
  uVPA2::v.ObjL0 = 0;
  uVPA2::v.ObjN = 0;
  uVPAData::v.ShipSortTableIndex = 0;
  for (rt::Up f122(i, 1, uVPACC::NUM_SHIPS); f122.go; f122.next()) {
    if (uVPAData::ShipIsHere(i, uScreen::v.lx, uScreen::v.ly)) {
      if (uVPAData::c.lock == (i | uVPAData::LockS)) {
        uVPA2::v.ObjL0 = uVPA2::v.ObjN / 10;
      }
      // before increment!
      ++uVPAData::v.ShipSortTableIndex;
      (*rt::nn(uVPAData::c.ShipSortTablePtr))[uVPAData::v.ShipSortTableIndex].Id = i;
      (*rt::nn(uVPAData::c.ShipSortTablePtr))[uVPAData::v.ShipSortTableIndex].Key = 0;
      (*rt::nn(uVPAData::c.ShipSortTablePtr))[uVPAData::v.ShipSortTableIndex].Key2 = 0;
      (*rt::nn(uVPAData::c.ShipSortTablePtr))[uVPAData::v.ShipSortTableIndex].Icon = uVPAData::mrkNone;
      (*rt::nn(uVPAData::c.ShipSortTablePtr))[uVPAData::v.ShipSortTableIndex].Color = uVPAData::NO_COLOR;
      ++uVPA2::v.ObjN;
    }
  }
  // Sort by battle order
  if (uVPAData::v.ShipSortTableType > 0) {
    // Prepare key for battle order
    if (uVPAData::v.ShipSortTableType == 1 && !uVPAData::v.Addon.NU) {
      // 4.1.73: battle order of PHost / THost
      for (rt::Up f123(i, 1, uVPAData::v.ShipSortTableIndex); f123.go; f123.next()) {
        uVPAData::BattleOrderSortKey(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[(*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Id], (*rt::nn(uVPAData::c.ShipSortTablePtr))[i], uVPAData::PlanetBattleOrderAt(uScreen::v.lx, uScreen::v.ly));
      }
    } else if (uVPAData::v.ShipSortTableType == 1) {
      // 1.0.35: planets.nu
      for (i = 1; i <= uVPAData::v.ShipSortTableIndex; i++) {
        uNuRules::BattleKey(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[(*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Id], (*rt::nn(uVPAData::c.ShipSortTablePtr))[i]);
      }
    }
    // enemy ships
    // Prepare key for hull id
    if (uVPAData::v.ShipSortTableType == 2) {
      for (rt::Up f125(i, 1, uVPAData::v.ShipSortTableIndex); f125.go; f125.next()) {
        {
          auto& w64 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[(*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Id]));
          if (w64.hull != -1 && w64.owner != -1) {
            (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Key = w64.hull;
            (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Key2 = (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Id;
            if (uVPAData::OwnShipDesign(uVPAData::v.player, w64.hull)) {
              (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Icon = uVPAData::mrkSquare;
              (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Color = uVPAData::COLOR_SHIP_OWN_DESIGN;
            }
          } else {
            // unknown hull
            (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Key = 200;
            (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Key2 = (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Id;
          }
        }
      }
    }
    // Prepare key for tow
    if (uVPAData::v.ShipSortTableType == 3) {
      for (rt::Up f126(i, 1, uVPAData::v.ShipSortTableIndex); f126.go; f126.next()) {
        {
          auto& w65 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[(*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Id]));
          if (w65.mission != -1 && w65.tow_ship != -1) {
            if ((*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Key == 0) {
              (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Key = (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Id + 2000;
            }
            // default key
            if (w65.mission == 7 && w65.tow_ship > 0) {
              // mission tow
              (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Key = (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Id * 2;
              (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Icon = uVPAData::mrkSquare;
              (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Color = uVPAData::COLOR_SHIP_TOWING;
              towed = 0;
              for (rt::Up f127(j, 1, uVPAData::v.ShipSortTableIndex); f127.go; f127.next()) {
                if ((*rt::nn(uVPAData::c.ShipSortTablePtr))[j].Id == w65.tow_ship) {
                  towed = j;
                }
              }
              if (towed > 0) {
                if ((*rt::nn(uVPAData::c.ShipSortTablePtr))[towed].Key > 2000 || (*rt::nn(uVPAData::c.ShipSortTablePtr))[towed].Key == 0) {
                  (*rt::nn(uVPAData::c.ShipSortTablePtr))[towed].Key = (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Id * 2 + 1;
                }
                if ((*rt::nn(uVPAData::c.ShipSortTablePtr))[towed].Icon == uVPAData::mrkNone) {
                  (*rt::nn(uVPAData::c.ShipSortTablePtr))[towed].Color = uVPAData::COLOR_SHIP_TOWED;
                } else {
                  (*rt::nn(uVPAData::c.ShipSortTablePtr))[towed].Color = uVPAData::COLOR_SHIP_TOWED_BY_TWO_SHIPS;
                }
                if (rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[(*rt::nn(uVPAData::c.ShipSortTablePtr))[towed].Id])->warp > 0 && (*rt::nn(uVPAData::c.ShipSortTablePtr))[towed].Color == uVPAData::COLOR_SHIP_TOWED) {
                  (*rt::nn(uVPAData::c.ShipSortTablePtr))[towed].Color = uVPAData::COLOR_SHIP_TOWED_HAS_WARP;
                }
                if ((*rt::nn(uVPAData::c.ShipSortTablePtr))[towed].Icon == uVPAData::mrkNone) {
                  (*rt::nn(uVPAData::c.ShipSortTablePtr))[towed].Icon = uVPAData::mrkCross;
                }
              }
            }
          } else {
            if (uVPAData::UnderTow((*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Id) > 0) {
              (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Key = (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Id + 5000;
            }
          }
        }
      }
    }
    // Sort
    if (uVPAData::v.ShipSortTableIndex > 1) {
      for (rt::Up f128(i, 1, uVPAData::v.ShipSortTableIndex - 1); f128.go; f128.next()) {
        for (rt::Up f129(j, i + 1, uVPAData::v.ShipSortTableIndex); f129.go; f129.next()) {
          if ((*rt::nn(uVPAData::c.ShipSortTablePtr))[j].Key < (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Key) {
            swap = (*rt::nn(uVPAData::c.ShipSortTablePtr))[j];
            (*rt::nn(uVPAData::c.ShipSortTablePtr))[j] = (*rt::nn(uVPAData::c.ShipSortTablePtr))[i];
            (*rt::nn(uVPAData::c.ShipSortTablePtr))[i] = swap;
          } else if ((*rt::nn(uVPAData::c.ShipSortTablePtr))[j].Key == (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Key) {
            if ((*rt::nn(uVPAData::c.ShipSortTablePtr))[j].Key2 < (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Key2) {
              swap = (*rt::nn(uVPAData::c.ShipSortTablePtr))[j];
              (*rt::nn(uVPAData::c.ShipSortTablePtr))[j] = (*rt::nn(uVPAData::c.ShipSortTablePtr))[i];
              (*rt::nn(uVPAData::c.ShipSortTablePtr))[i] = swap;
            }
          }
        }
      }
    }
  }
  if (uVPAData::v.SimActive) {
    // 4.1.48: lost in a simulated fight
    for (rt::Up f130(i, 1, uVPAData::v.ShipSortTableIndex); f130.go; f130.next()) {
      if (uVPAData::SimRiskOf((*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Id) > 0) {
        (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Icon = uVPAData::mrkSkull;
        (*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Color = uptcgraph::LightRed;
      }
    }
  }
  // Find ObjL0
  for (rt::Up f131(i, 1, uVPAData::v.ShipSortTableIndex); f131.go; f131.next()) {
    if (uVPAData::c.lock == ((*rt::nn(uVPAData::c.ShipSortTablePtr))[i].Id | uVPAData::LockS)) {
      uVPA2::v.ObjL0 = (i - 1) / 10;
    }
  }
  uVPA2::v.ShipN = uVPA2::v.ObjN;
  {
    auto& w66 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    if (uScreen::c.showM) {
      for (rt::Up f132(i, 1, 500); f132.go; f132.next()) {
        if (w66.mines[i] != nullptr) {
          if (rt::nn(w66.mines[i])->x == uScreen::v.lx && rt::nn(w66.mines[i])->y == uScreen::v.ly) {
            if (uVPAData::c.lock == (i | uVPAData::LockM)) {
              uVPA2::v.ObjL0 = uVPA2::v.ObjN / 10;
            }
            ++uVPA2::v.ObjN;
          }
        }
      }
    }
    uVPAData::v.MineN = uVPA2::v.ObjN;
    if (uScreen::c.showI) {
      for (rt::Up f133(i, 1, 50); f133.go; f133.next()) {
        if (w66.ion[i] != nullptr) {
          if (rt::nn(w66.ion[i])->x == uScreen::v.lx && rt::nn(w66.ion[i])->y == uScreen::v.ly) {
            if (uVPAData::c.lock == (i | uVPAData::LockI)) {
              uVPA2::v.ObjL0 = uVPA2::v.ObjN / 10;
            }
            ++uVPA2::v.ObjN;
          }
        }
      }
    }
    uVPAData::v.IonN = uVPA2::v.ObjN;
    if (uScreen::c.showU) {
      for (rt::Up f134(i, 0, 199); f134.go; f134.next()) {
        if (w66.worm[i] != nullptr) {
          if (rt::nn(w66.worm[i])->x == uScreen::v.lx && rt::nn(w66.worm[i])->y == uScreen::v.ly) {
            if (uVPAData::c.lock == (i | uVPAData::LockW)) {
              uVPA2::v.ObjL0 = uVPA2::v.ObjN / 10;
            }
            ++uVPA2::v.ObjN;
          }
        }
      }
    }
    uVPAData::v.WormN = uVPA2::v.ObjN;
    if (uScreen::c.showU) {
      for (rt::Up f135(i, 1, 100); f135.go; f135.next()) {
        if (w66.ufo[i] != nullptr) {
          if (rt::nn(w66.ufo[i])->x == uScreen::v.lx && rt::nn(w66.ufo[i])->y == uScreen::v.ly) {
            if (uVPAData::c.lock == (i | uVPAData::LockU)) {
              uVPA2::v.ObjL0 = uVPA2::v.ObjN / 10;
            }
            ++uVPA2::v.ObjN;
          }
        }
      }
    }
    uVPAData::v.UfoN = uVPA2::v.ObjN;
    if (uScreen::c.showA) {
      for (rt::Up f136(i, 1, w66.nmark); f136.go; f136.next()) {
        {
          auto& w67 = (*rt::nn(w66.mark))[i];
          if (uMessages::MarkRepeated(i)) {
            continue;
          }
          if ((w67.mtype != uVPAData::mrkNone && w67.x == uScreen::v.lx && w67.y == uScreen::v.ly) || (rt::in(w67.mtype, {{uVPAData::mrkLine,uVPAData::mrkLine}, {uVPAData::mrkDLine,uVPAData::mrkDLine}}) && w67.x + w67.dx == uScreen::v.lx && w67.y + w67.dy == uScreen::v.ly)) {
            if (uVPAData::c.lock == (i | uVPAData::LockA)) {
              uVPA2::v.ObjL0 = uVPA2::v.ObjN / 10;
            }
            ++uVPA2::v.ObjN;
          }
        }
      }
    }
    uVPAData::v.MarkN = uVPA2::v.ObjN;
  }
  if (uVPAData::c.lock == 0) {
    uVPA2::v.PlanN = 0;
  } else {
    uVPA2::v.PlanN = uVPAData::PSearchXY(uScreen::v.lx, uScreen::v.ly);
  }
}

i16 GoToShipXY(uVPAData::SRec*& h, i16 x, i16 y, i16 k) {
  i16 i;
  i16 GoToShipXY_r;
  for (rt::Up f137(i, 1, uVPACC::NUM_SHIPS); f137.go; f137.next()) {
    if (uVPAData::ShipIsHere(i, x, y)) {
      h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i];
      --k;
      if (k <= 0) {
        GoToShipXY_r = i | uVPAData::LockS;
        return GoToShipXY_r;
      }
    }
  }
  h = nullptr;
  GoToShipXY_r = 0;
  return GoToShipXY_r;
}

i16 GoToShipXYSorted(uVPAData::SRec*& h, i16 x, i16 y, i16 k) {
  i16 i;
  i16 GoToShipXYSorted_r;
  if (k > 0 && uVPAData::v.ShipSortTableIndex > 0 && k <= uVPAData::v.ShipSortTableIndex) {
    h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[(*rt::nn(uVPAData::c.ShipSortTablePtr))[k].Id];
    GoToShipXYSorted_r = (*rt::nn(uVPAData::c.ShipSortTablePtr))[k].Id | uVPAData::LockS;
    return GoToShipXYSorted_r;
  }
  h = nullptr;
  GoToShipXYSorted_r = 0;
  return GoToShipXYSorted_r;
}

u16 ShipNumXY(uVPAData::SRec* h, i16 x, i16 y) {
  i16 i;
  i16 k;
  u16 ShipNumXY_r;
  k = 0;
  for (rt::Up f138(i, 1, uVPACC::NUM_SHIPS); f138.go; f138.next()) {
    if (uVPAData::ShipIsHere(i, x, y)) {
      ++k;
      if (h != nullptr) {
        if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i] == h) {
          break;
        }
      }
    }
  }
  ShipNumXY_r = k;
  return ShipNumXY_r;
}

// Who controls this ship next turn - not in vpadata to avoid cross-link to vpacc
// function NewShipControler(sid:int):int;
// var s:sptr;
// begin
// {$IFDEF VPACC}
// NewShipControler:=GetNewRCOwner(sid);
// {$ELSE}
// s:=TTurn^.data^.ship[sid];
// if (s=NIL) then NewShipControler:=0 else NewShipControler:=s^.owner;
// {$ENDIF}
// end;
i16 GoToMinesXY(uVPAData::MRec*& m, i16 x, i16 y, i16 k) {
  i16 i;
  i16 GoToMinesXY_r;
  {
    auto& w68 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    for (rt::Up f139(i, 1, 500); f139.go; f139.next()) {
      if (w68.mines[i] != nullptr) {
        if (rt::nn(w68.mines[i])->x == x && rt::nn(w68.mines[i])->y == y) {
          m = w68.mines[i];
          --k;
          if (k <= 0) {
            GoToMinesXY_r = i | uVPAData::LockM;
            return GoToMinesXY_r;
          }
        }
      }
    }
  }
  m = nullptr;
  GoToMinesXY_r = 0;
  return GoToMinesXY_r;
}

i16 GoToIonXY(uVPAData::IRec*& ii, i16 x, i16 y, i16 k) {
  i16 i;
  i16 GoToIonXY_r;
  {
    auto& w69 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    for (rt::Up f140(i, 1, 50); f140.go; f140.next()) {
      if (w69.ion[i] != nullptr) {
        if (rt::nn(w69.ion[i])->x == x && rt::nn(w69.ion[i])->y == y) {
          ii = w69.ion[i];
          --k;
          if (k <= 0) {
            GoToIonXY_r = i | uVPAData::LockI;
            return GoToIonXY_r;
          }
        }
      }
    }
  }
  ii = nullptr;
  GoToIonXY_r = 0;
  return GoToIonXY_r;
}

i16 GoToWormXY(uVPAData::WRec*& w, i16 x, i16 y, i16 k) {
  i16 i;
  i16 GoToWormXY_r;
  {
    auto& w70 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    for (rt::Up f141(i, 0, 199); f141.go; f141.next()) {
      if (w70.worm[i] != nullptr) {
        if (rt::nn(w70.worm[i])->x == x && rt::nn(w70.worm[i])->y == y) {
          w = w70.worm[i];
          --k;
          if (k <= 0) {
            GoToWormXY_r = i | uVPAData::LockW;
            return GoToWormXY_r;
          }
        }
      }
    }
  }
  w = nullptr;
  GoToWormXY_r = 0;
  return GoToWormXY_r;
}

i16 GoToUfoXY(uVPAData::URec*& u, i16 x, i16 y, i16 k) {
  i16 i;
  i16 GoToUfoXY_r;
  {
    auto& w71 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    for (rt::Up f142(i, 1, 100); f142.go; f142.next()) {
      if (w71.ufo[i] != nullptr) {
        if (rt::nn(w71.ufo[i])->x == x && rt::nn(w71.ufo[i])->y == y) {
          u = w71.ufo[i];
          --k;
          if (k <= 0) {
            GoToUfoXY_r = i | uVPAData::LockU;
            return GoToUfoXY_r;
          }
        }
      }
    }
  }
  u = nullptr;
  GoToUfoXY_r = 0;
  return GoToUfoXY_r;
}

i16 GoToMarkXY(uVPAData::MapMark& a, i16 x, i16 y, i16 k) {
  i16 i;
  i16 GoToMarkXY_r;
  {
    auto& w72 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    for (rt::Up f143(i, 1, w72.nmark); f143.go; f143.next()) {
      {
        auto& w73 = (*rt::nn(w72.mark))[i];
        if (uMessages::MarkRepeated(i)) {
          continue;
        }
        if ((w73.mtype != uVPAData::mrkNone && w73.x == uScreen::v.lx && w73.y == uScreen::v.ly) || (rt::in(w73.mtype, {{uVPAData::mrkLine,uVPAData::mrkLine}, {uVPAData::mrkDLine,uVPAData::mrkDLine}}) && w73.x + w73.dx == uScreen::v.lx && w73.y + w73.dy == uScreen::v.ly)) {
          a = (*rt::nn(w72.mark))[i];
          --k;
          if (k <= 0) {
            GoToMarkXY_r = i | uVPAData::LockA;
            return GoToMarkXY_r;
          }
        }
      }
    }
  }
  GoToMarkXY_r = 0;
  return GoToMarkXY_r;
}

// the whole name of a ship: 20 letters are in the file; the rest from planets.nu, or from the hull if the ship is called like it
rt::PStr<255> FullName(const uVPAData::SRec& r, i16 id) {
  const uVPAData::SRec* h = &r;
  rt::PStr<255> s(rt::sv(h->name));
  while (s.len > 0 && s[s.len] == ' ') {
    s.len--;
  }
  if (uVPAData::v.turn == uVPAData::c.today) {             // 1.0.32: renamed with N in this turn
    const rt::PStr<255> own = uNuGame::OwnShipName(id);
    rt::PStr<255> head(rt::copy(rt::sv(own), 1, 20));
    while (head.len > 0 && head[head.len] == ' ') {
      head.len--;
    }
    if (own.len > 0 && rt::cmp(rt::sv(head), rt::sv(s)) == 0) {
      return own;
    }
  }
  if (s.len >= 19) {
    for (const auto& f : {uNuGame::NuShipName(id), h->hull > 0 ? rt::PStr<255>(rt::sv(uVPAData::v.HullName30[h->hull])) : rt::PStr<255>()}) {
      if (f.len > s.len && rt::cmp(rt::sv(rt::copy(rt::sv(f), 1, s.len)), rt::sv(s)) == 0) {
        return f;
      }
    }
  }
  return s;
}

// 1.0.52: a name that tells nothing: empty, "Serial #...", or the text of ShipNames.  Lists show the hull instead
Bool HiddenName(const rt::PStr<255>& name) {
  rt::PStr<255> s(name);
  while (s.len > 0 && (s[s.len] == ' ' || (u8)s[s.len] == 0)) {
    s.len--;
  }
  return s.len == 0 || rt::pos(rt::lit("Serial #"), rt::sv(s)) == 1 || (uExtFeat::NamesMode() == 3 && rt::cmp(rt::sv(rt::copy(rt::sv(s), 1, 20)), rt::sv(rt::copy(rt::sv(uExtFeat::c.ShipNames), 1, 20))) == 0);
}

rt::PStr<255> HullTitle(i16 hull) {
  return rt::PStr<255>(uVPAData::v.HullName30[hull].len > 0 ? rt::sv(uVPAData::v.HullName30[hull]) : rt::sv(uVPAData::v.Hulls[hull].name));
}

rt::PStr<255> ListName(const uVPAData::SRec& h, i16 id) {
  const rt::PStr<255> s = FullName(h, id);
  return h.hull >= 1 && h.hull <= uVPAData::NUM_HULLS && HiddenName(s) ? HullTitle(h.hull) : s;
}

rt::PStr<255> FullName(i16 id) {
  return FullName(*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[id]), id);
}

struct ObjList_F {
  uVPAData::SRec* h;
  uVPAData::MRec* m;
  uVPAData::IRec* ii;
  uVPAData::WRec* w;
  uVPAData::URec* u;
  uVPAData::MapMark a;
  u8 k;
  i16 l;
  rt::PStr<8> s;
  i16 n;
  rt::PStr<20> ms;
  Char s_;
  uPHostM::TPHostCommand* phc;
  void Highlight() {
    uptcgraph::SetFillStyle(uptcgraph::SolidFill, 8);
    uptcgraph::Bar(uScreen::MX0, l, uScreen::SRX, l + 7);
    uVPA2::v.Obj0 = k;
  }
  // own interdictor (planets.nu): is the field on, what each warp gives, which ships it holds
  void ShowInterdict(i16 id) {
    const uVPAData::SRec* sh = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[id];
    if (!uVPAData::v.Addon.NU || sh == nullptr || sh->owner != uVPAData::v.player || sh->mission == -1 || !uNuGame::NuHullInterdictor(sh->hull)) {
      return;
    }
    const int bottom = uVPA2::v.ObjN > 10 ? 456 : 468;
    int y = l + 6;
    if (y + 8 > bottom) {
      return;
    }
    const auto put = PanPut;
    const int e = sh->El < 1 || sh->El > 9 ? 9 : sh->El, w = uAuxF::Min(sh->warp, e);
    const Bool on = uVPAData::InterdictStands(*sh);
    const int m = sh->mission >= 900 ? sh->mission - 900 : sh->mission;
    i32 r, st;
    uVPAData::InterdictCatch(id, w, r, st);
    put(0, y, on ? uptcgraph::LightGreen : uptcgraph::LightRed, on ? "INTERDICT " + std::to_string(r) + "ly <" + std::to_string(st) + "kt" : m != 34 ? "INTERDICT OFF: set mission" : sh->fuel <= 0 ? "INTERDICT OFF: no fuel" : sh->mission != 34 ? "INTERDICT OFF: unloads MC" : "INTERDICT OFF: warp 0", uAuxF::No);
    if (uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today) {
      put(uScreen::SRX + 1 - uScreen::MX0, y, uptcgraph::White, "Alt-A", uAuxF::Yes);
    }
    y += 10;
    if (m == 34 && (sh->wx != 0 || sh->wy != 0) && y + 8 <= bottom) {
      put(0, y, uptcgraph::LightRed, "WAYPOINT SET: SHIP WILL STAY", uAuxF::No);
      y += 10;
    }
    if (const i16 b = uVPAData::InterdictLowFuel(*sh); b > 0 && y + 8 <= bottom) {
      put(0, y, uptcgraph::Yellow, "LOW FUEL: a turn burns " + std::to_string(b) + " kt", uAuxF::No);
      y += 10;
    }
    const std::vector<uVPAData::InterdictShip> a = uVPAData::InterdictShips(id, w);
    y = InterdictLines(a, on, y, bottom);
    l = y;
  }
  // simulation: the orders planned for this turn, below the ships
  void ShowPlan() {
    const i16 id = uVPAData::c.lock & uVPAData::LockLo;
    const std::vector<std::string> a = uSimul::PlanNote(uVPAData::c.ltype == uVPAData::LockP ? id : 0, uVPAData::c.ltype == uVPAData::LockS ? id : 0, (uScreen::SRX + 1 - uScreen::MX0) / 8);
    if (a.empty()) {
      return;
    }
    auto out = [](i16 x, i16 y, u8 col, const std::string& s) {
      uptcgraph::SetColor(col);
      uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::SV(s.data(), (i32)s.size())));
    };
    i16 y = l == 378 ? l : l + 6;
    const int room = (456 - y) / 8 - 1;                 // lines below the title
    if (room < 1) {
      y = 465;                                          // the list is full: only the title
    }
    out(uScreen::MX0, y, uptcgraph::LightRed, "PLANNED");
    out(uScreen::MX0 + 72, y, uptcgraph::White, "Del");
    out(uScreen::MX0 + 104, y, uScreen::c.cSInfo, "drop the plan");
    for (int i = 0; i < (int)a.size() && i < room; i++) {
      out(uScreen::MX0, y + 8 + i * 8, uptcgraph::Yellow, i == room - 1 && i + 1 < (int)a.size() ? std::string("...") : a[i]);
    }
  }
  // 1.0.52: the turn itself: what the last simulation planned here and is not given yet
  void ShowToday() {
    const i16 id = uVPAData::c.lock & uVPAData::LockLo;
    const std::vector<std::string> a = uSimul::PlanToday(uVPAData::c.ltype == uVPAData::LockP ? id : 0, uVPAData::c.ltype == uVPAData::LockS ? id : 0, (uScreen::SRX + 1 - uScreen::MX0) / 8);
    if (a.empty()) {
      return;
    }
    auto out = [](i16 x, i16 y, u8 col, const std::string& s) {
      uptcgraph::SetColor(col);
      uptcgraph::OutTextXY(x, y, rt::PStr<255>(rt::SV(s.data(), (i32)s.size())));
    };
    i16 y = l == 378 ? l : l + 6;
    const int room = (464 - y) / 8 - 1;
    if (room < 1) {
      y = 465;
    }
    out(uScreen::MX0, y, uptcgraph::LightCyan, "SIMULATED");
    out(uScreen::MX0 + 88, y, uptcgraph::White, "Alt-Y");
    out(uScreen::MX0 + 136, y, uScreen::c.cSInfo, "take over");
    for (int i = 0; i < (int)a.size() && i < room; i++) {
      out(uScreen::MX0, y + 8 + i * 8, uptcgraph::LightCyan, i == room - 1 && i + 1 < (int)a.size() ? std::string("...") : a[i]);
    }
  }
  void run() {
    if (uVPAData::c.distlock != 0 && uVPAData::c.dll < 400) {
      return;
    }
    if (uVPAData::c.distlock != 0) {
      uScreen::Clear(uScreen::MX0 - 8, 360, uScreen::SRX, uVPAData::c.dll - 2);      // 1.0.30: 359 is the last row of the line above
    } else {
      uScreen::Clear(uScreen::MX0 - 8, 360, uScreen::SRX, 479);
      uScreen::DrawHelpPrompt();
    }
    {
      auto& w74 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      // this re-uses the place where VPA usually says '<Planet>'. When
      // we are at a planet, there's no point in going to one :-)
      if (w74.planet[uVPA2::v.PlanN] != nullptr) {
        if (uVPA2::v.PlanN != 0 && uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.turn == uVPAData::c.today && uVPAData::c.PHOST && uVPAData::c.EnableGive && rt::nn(w74.planet[uVPA2::v.PlanN])->owner == uVPAData::v.player) {
          phc = uPHostM::GetPHostCmd(uPHostM::phc_GivePlanet, uVPA2::v.PlanN);
          if (phc != nullptr) {
            uptcgraph::SetColor(uptcgraph::Green);
            uptcgraph::OutTextXY(uScreen::MX0, uVPA2::ListY, rt::cat(rt::lit("Giv:"), rt::sv(rt::nn(phc)->Arg)));
          } else {
            uptcgraph::SetColor(uScreen::c.cPInfo);
            uptcgraph::OutTextXY(uScreen::MX0, uVPA2::ListY, rt::PStr<255>(rt::lit("Give")));
          }
          if (uVPAData::c.RWMode) {
            uptcgraph::SetColor(uptcgraph::White);
            uptcgraph::OutTextXY(uScreen::MX0 + 16, uVPA2::ListY, rt::PStr<255>(rt::lit("v")));
          }
        }
      }
    }
    if (uVPAData::c.lock == 0) {
      return;
    }
    uVPA2::v.Obj0 = 0;
    k = uVPA2::v.ObjL0 * 10 + 1;
    l = 378;
    while (k <= uVPA2::v.ObjN && k <= uVPA2::v.ObjL0 * 10 + 10) {
      if (k <= uVPA2::v.ShipN) {
        n = uVPA2::GoToShipXYSorted(h, uScreen::v.lx, uScreen::v.ly, k);
        if (h != nullptr) {
          if (n == uVPAData::c.lock) {
            Highlight();
          }
          uptcgraph::SetColor(uScreen::v.RaceColor[rt::nn(h)->owner][uScreen::_S_]);
          {
            auto& w75 = (*rt::nn(h));
            if (w75.hull != -1) {
              if (w75.owner == uVPAData::v.player) {
                uptcgraph::OutTextXY(uScreen::MX0 + 24, l, rt::copy(rt::sv(uVPA2::ListName(w75, n & uVPAData::LockLo)), 1, 29));
              } else {
                if (uMessages::AssumedShip(w75)) {         // 1.0.30: not in sight, but it won its last fight here
                  uptcgraph::SetColor(uptcgraph::Yellow);
                  uptcgraph::OutTextXY(uScreen::SRX - 8, l, rt::PStr<255>(rt::lit("?")));
                  uptcgraph::SetColor(uScreen::v.RaceColor[w75.owner][uScreen::_S_]);
                }
                uptcgraph::OutTextXY(uScreen::MX0 + 24, l, rt::copy(rt::sv(uVPAData::v.HullName30[w75.hull].len > 0 ? rt::PStr<255>(rt::sv(uVPAData::v.HullName30[w75.hull])) : rt::PStr<255>(rt::sv(uVPAData::v.Hulls[w75.hull].name))), 1, 29));
              }
            } else {
              if (w75.mass == -1) {
                s.len = 0;
              } else {
                rt::sassign(s, rt::cat(rt::lit(" ("), rt::sv(uStrF::NStr0(w75.mass)), rt::lit("kt)")));
              }
              uptcgraph::OutTextXY(uScreen::MX0 + 24, l, rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr0(n & uVPAData::LockLo)), rt::sv(s)));
            }
            if ((*rt::nn(uVPAData::c.ShipSortTablePtr))[k].Icon != uVPAData::mrkNone) {
              uptcgraph::SetColor((*rt::nn(uVPAData::c.ShipSortTablePtr))[k].Color);
              uVPA2::DrawMark(uScreen::MX0 + 0 - 5, l + 4 + uVPA2::MarkOffsetY((*rt::nn(uVPAData::c.ShipSortTablePtr))[k].Icon), (*rt::nn(uVPAData::c.ShipSortTablePtr))[k].Color, (*rt::nn(uVPAData::c.ShipSortTablePtr))[k].Icon);
            }
          }
          // Display status of object on the act-list.
          if ((uVPAData::v.actlist[n & uVPAData::LockLo] & uVPAData::LockS) == uVPAData::LockS && uExtFeat::c.ShowCheckMark) {
            uExtFeat::DrawCheckMark(uScreen::MX0 + 16 + 1, l + 1, uExtFeat::CheckMarkColor);
          }
        }
      } else if (k <= uVPAData::v.MineN) {
        n = uVPA2::GoToMinesXY(m, uScreen::v.lx, uScreen::v.ly, k - uVPA2::v.ShipN);
        if (n == uVPAData::c.lock) {
          Highlight();
        }
        uptcgraph::SetColor(uScreen::v.RaceColor[rt::nn(m)->owner][uScreen::_M_]);
        if ((rt::nn(m)->web & 1) == 0) {
          rt::sassign(s, rt::lit("field"));
        } else {
          rt::sassign(s, rt::lit("WEB"));
        }
        uptcgraph::OutTextXY(uScreen::MX0 + 24, l, rt::cat(rt::lit("Mine "), rt::sv(s), rt::lit(" "), rt::sv(uStrF::NStr(n & uVPAData::LockLo))));
      } else if (k <= uVPAData::v.IonN) {
        n = uVPA2::GoToIonXY(ii, uScreen::v.lx, uScreen::v.ly, k - uVPAData::v.MineN);
        if (n == uVPAData::c.lock) {
          Highlight();
        }
        uptcgraph::SetColor(uScreen::c.cIInfo);
        uptcgraph::OutTextXY(uScreen::MX0 + 24, l, rt::cat(rt::lit("Ion storm "), rt::sv(uStrF::NStr(n & uVPAData::LockLo))));
      } else if (k <= uVPAData::v.WormN) {
        n = uVPA2::GoToWormXY(w, uScreen::v.lx, uScreen::v.ly, k - uVPAData::v.IonN);
        if (n == uVPAData::c.lock) {
          Highlight();
        }
        uptcgraph::SetColor(uScreen::c.cWInfo);
        uptcgraph::OutTextXY(uScreen::MX0 + 24, l, rt::cat(rt::lit("Wormhole "), rt::sv(uStrF::NStr0(n & uVPAData::LockLo))));
      } else if (k <= uVPAData::v.UfoN) {
        n = uVPA2::GoToUfoXY(u, uScreen::v.lx, uScreen::v.ly, k - uVPAData::v.WormN);
        if (n == uVPAData::c.lock) {
          Highlight();
        }
        uptcgraph::SetColor(rt::nn(u)->color);
        uptcgraph::OutTextXY(uScreen::MX0 + 24, l, rt::PStr<255>(rt::sv(rt::nn(u)->name)));
      } else if (k <= uVPAData::v.MarkN) {
        n = uVPA2::GoToMarkXY(a, uScreen::v.lx, uScreen::v.ly, k - uVPAData::v.UfoN);
        if (n == uVPAData::c.lock) {
          Highlight();
        }
        uptcgraph::SetColor(uptcgraph::LightGray);
        uptcgraph::OutTextXY(uScreen::MX0 + 24 + 16, l, rt::PStr<255>(rt::sv(uMessages::MarkWord(n & uVPAData::LockLo))));
        uVPA2::DrawMark(uScreen::MX0 + 24 + 4, l + 4 + uVPA2::MarkOffsetY(a.mtype), a.color, a.mtype);
      }
      rt::str(rt::fi(k, 2), s);
      uptcgraph::SetColor(uScreen::c.cSInfo);
      uptcgraph::OutTextXY(uScreen::MX0, l, rt::PStr<255>(rt::sv(s)));
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(uScreen::MX0 + 8, l, rt::PStr<255>(rt::chs(s[2])));
      l += 8;
      ++k;
    }
    uptcgraph::SetColor(uptcgraph::White);
    switch (uVPAData::v.ShipSortTableType) {
    case 0: {
      s_ = ' ';
      break;
    }
    case 1: {
      s_ = 'B';
      break;
    }
    case 2: {
      s_ = 'H';
      break;
    }
    case 3: {
      s_ = 'T';
      break;
    }
    }
    uptcgraph::OutTextXY(uScreen::MX0 - 8, 458, rt::PStr<255>(rt::chs(s_)));
    if (uVPA2::v.ObjL0 > 0) {
      uptcgraph::OutTextXY(uScreen::MX0 + 24, 458, rt::PStr<255>(rt::lit("PgUp")));
    }
    if (uVPA2::v.ObjN > 0 && uVPA2::v.ObjL0 < (uVPA2::v.ObjN - 1) / 10) {
      uptcgraph::OutTextXY(uScreen::SRX + 1 - 32, 458, rt::PStr<255>(rt::lit("PgDn")));
    }
    if (uVPA2::v.PlanN != 0) {
      if (uVPAData::v.lbase != nullptr || uVPAData::c.ltype != uVPAData::LockP) {
        uptcgraph::SetColor(uScreen::c.cPInfo);
        uptcgraph::OutTextXY(uScreen::MX0 + uScreen::P1 - 64, uVPA2::ListY, rt::PStr<255>(rt::lit("<Planet>")));
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(uScreen::MX0 + uScreen::P1 - 56, uVPA2::ListY, rt::PStr<255>(rt::lit("P")));
      }
      {
        auto& w76 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
        if (w76.planet[uVPA2::v.PlanN] != nullptr) {
          if (uVPAData::v.lbase == nullptr && (w76.eplan[uVPA2::v.PlanN].activity & uVPAData::EP_Base) != 0 && rt::nn(w76.planet[uVPA2::v.PlanN])->build != 1) {
            k = uAuxF::IIF(uVPAData::c.ltype == uVPAData::LockP, 6, 15);
            uptcgraph::SetColor(uAuxF::IIF(w76.base[uVPA2::v.PlanN] != nullptr || (w76.newplan[uVPA2::v.PlanN] & uVPAData::NP_Base) != 0, uScreen::c.cPInfo, uScreen::c.cOPInfo));
            const i16 bx = uScreen::MX0 + uScreen::P1;   // end of the first column
            uptcgraph::OutTextXY(bx - k * 8, uVPA2::ListY, rt::PStr<255>(rt::lit("<Base>")));
            if (w76.base[uVPA2::v.PlanN] != nullptr) {
              uptcgraph::SetColor(uptcgraph::White);
              uptcgraph::OutTextXY(bx - (k - 1) * 8, uVPA2::ListY, rt::PStr<255>(rt::lit("B")));
            }
          }
        }
      }
    }
    if (uVPAData::c.ltype == uVPAData::LockS && uVPAData::c.distlock == 0) {
      ShowInterdict(uVPAData::c.lock & uVPAData::LockLo);
    }
    if (uVPAData::v.SimActive && uVPAData::c.distlock == 0) {
      ShowPlan();
    } else if (uVPAData::c.distlock == 0) {
      ShowToday();
    }
  }
};
void ObjList() {
  ObjList_F f_{};
  f_.run();
  TradeList();                                             // 1.0.46
}

i16 CheckClone(i16 baseId) {
  i16 i;
  i16 x;
  i16 y;
  i16 k;
  uVPAData::SRec* h;
  i16 CheckClone_r;
  CheckClone_r = -1;
  if (!uVPAData::c.Cloning || uVPAData::c.CloneCost[uVPAData::v.player] == 32767) {
    return CheckClone_r;
  }
  {
    auto& w77 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    x = w77.xyplan[baseId][1];
    y = w77.xyplan[baseId][2];
  }
  for (rt::Up f144(i, 1, uVPA2::ShipNumXY(nullptr, x, y)); f144.go; f144.next()) {
    k = uVPA2::GoToShipXY(h, x, y, i);
    if (h != nullptr) {
      if (rt::nn(h)->when == uVPAData::v.turn && rt::nn(h)->owner == uVPAData::v.player && !uVPAData::OwnShipDesign(uVPAData::v.player, rt::nn(h)->hull)) {
        if (!uVPAData::FCEq(rt::nn(h)->fcode, rt::lit("cln"))) {
          CheckClone_r = 0;
        } else {
          CheckClone_r = k & uVPAData::LockLo;
          return CheckClone_r;
        }
      }
    }
  }
  return CheckClone_r;
}

struct HullTypes_F {
  u16 i;
  u16 j;
  u16 l;
  i16 myrace;
  static constexpr int HY0 = 176;
  static constexpr int HY1 = 344;
  void ScanAllHulls() {
    i16 i;
    i16 k;
    i16 j0;
    k = 1;
    j0 = j;
    for (rt::Up f145(i, 1, uVPAData::NUM_HULLS); f145.go; f145.next()) {
      if (uVPAData::HullFit(i, rt::nn(uVPAData::v.lship)->mass1, rt::nn(uVPAData::v.lship)->mass2)) {
        if (j == HY1) {
          if (k < uVPAData::v.ScanH) {
            j = j0;
            ++k;
          } else {
            uVPAData::v.hOver = uAuxF::Yes;
            break;
          }
        }
        if (j < HY1) {
          if (k == uVPAData::v.ScanH) {
            uptcgraph::OutTextXY(uScreen::MX0, j, rt::PStr<255>(rt::sv(uVPAData::v.Hulls[i].name)));
          }
          j += 8;
        }
      }
    }
    uptcgraph::SetColor(uptcgraph::White);
    if (uVPAData::v.ScanH > 1) {
      uptcgraph::OutTextXY(uScreen::MX0, j, rt::PStr<255>(rt::lit("Home")));
    }
    if (uVPAData::v.hOver) {
      uptcgraph::OutTextXY(uScreen::SRX + 1 - 24, j, rt::PStr<255>(rt::lit("End")));
    }
  }
  void run() {
    uScreen::Clear(uScreen::MX0, 192, uScreen::SRX, 351);
    uVPAData::v.eAllH = uAuxF::No;
    uVPAData::v.hOver = uAuxF::No;
    {
      auto& w78 = (*rt::nn(uVPAData::v.lship));
      uptcgraph::SetColor(uScreen::c.cSInfo);
      j = 192;
      if (uVPAData::v.AllH) {
        ScanAllHulls();
      } else {
        if (uVPAData::c.TrueHullByRace) {
          myrace = uVPAData::c.Race[w78.owner];
        } else {
          myrace = w78.owner;
        }
        for (rt::Up f146(i, 1, uVPAData::MAX_RH); f146.go; f146.next()) {
          // 4.1.74: was 20
          l = uVPAData::v.RaceHull[myrace][i];
          if (j >= HY1) {
            break;
          }
          // 4.1.75: the list ends at the bottom of the panel
          if (uVPAData::HullFit(l, w78.mass1, w78.mass2)) {
            uptcgraph::OutTextXY(uScreen::MX0, j, rt::PStr<255>(rt::sv(uVPAData::v.Hulls[l].name)));
            j += 8;
          }
        }
      }
      if (j >= 200) {
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(uScreen::MX0 + 112, HY0, rt::PStr<255>(rt::lit("A")));
        uptcgraph::SetColor(uAuxF::IIF(uVPAData::v.AllH, uScreen::c.cSInfo + 8, uptcgraph::DarkGray));
        uptcgraph::OutTextXY(uScreen::MX0 + 104, HY0, rt::PStr<255>(rt::lit("( ll)")));
        uptcgraph::SetColor(uScreen::c.cSInfo);
        uVPAData::v.eAllH = uAuxF::Yes;
      }
      if (j > 200) {
        uptcgraph::OutTextXY(uScreen::MX0, HY0, rt::PStr<255>(rt::lit("It might be:")));
      } else if (j == 200) {
        if (!uVPAData::v.AllH || uVPAData::v.ScanH == 1) {
          uptcgraph::OutTextXY(uScreen::MX0, 184, rt::PStr<255>(rt::lit("I think it is a")));
        }
      } else {
        uptcgraph::SetColor(uptcgraph::Red);
        uptcgraph::OutTextXY(uScreen::MX0, HY0, rt::PStr<255>(rt::lit("This ship COUDN'T")));
        uptcgraph::OutTextXY(uScreen::MX0, 184, rt::PStr<255>(rt::lit("be constructed")));
        uptcgraph::OutTextXY(uScreen::MX0, 192, rt::cat(rt::lit("by "), rt::sv(uVPAData::v.RaceName[w78.owner])));
        uptcgraph::SetColor(uScreen::c.cSInfo);
        j = 224;
        ScanAllHulls();
        if (j > 232) {
          uptcgraph::OutTextXY(uScreen::MX0, 208, rt::PStr<255>(rt::lit("It might be:")));
        } else if (j == 232) {
          uptcgraph::OutTextXY(uScreen::MX0, 216, rt::PStr<255>(rt::lit("It is SURELY a")));
        }
      }
    }
  }
};
void HullTypes() {
  HullTypes_F f_{};
  f_.run();
}

// 4.1.82: one line of the right column in the small font, at most 144 pixels wide
void SmallLine(i16 y, rt::PStr<255> s) {
  if (uScreen::c.UseSmallFont) {
    uptcgraph::SetTextStyle(uptcgraph::SmallFont, uptcgraph::HorizDir, 4);
  }
  while (!rt::empty(s) && uptcgraph::TextWidth(s) > uScreen::SRX + 1 - uScreen::MX0) {
    --s[0];
  }
  uptcgraph::OutTextXY(uScreen::MX0, y - uAuxF::IIF(uScreen::c.UseSmallFont, 2, 0), s);
  if (uScreen::c.UseSmallFont) {
    uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
  }
}

// 1.0.48: a foreign ship without fuel, and what is still aboard: what is robbed is fuel and cargo, never torpedoes or fighters
static void RobbedLines(const uVPAData::SRec& s, i16 number) {
  if (uVPAData::v.turn != uVPAData::c.today || uVPAData::v.SimActive || s.owner == uVPAData::v.player || s.owner < 1 || s.hull < 1 || s.hull > uVPAData::NUM_HULLS || s.fuel != -1) {
    return;
  }
  uMessages::Robbed r = uMessages::RobbedShip(number);
  const i16 load = uVPAData::v.MassWas[number] != 0 ? -1 : uVPAData::LoadExact(s);      // not after a load set by hand
  const uVPAData::HullType& hu = uVPAData::v.Hulls[s.hull];
  if (load > hu.cargo) {                                   // more than the hold takes: there is fuel again
    r.noFuel = false;
  }
  const Bool empty = r.noFuel || load == 0;
  const Bool tubes = hu.launchers > 0 && s.launchers != 0, bays = hu.bays > 0 && s.bays != 0, sure = r.noFuel && r.noCargo;
  if (!r.is && !empty) {
    if (const i16 k = uMessages::RobFailedAt(number); k > 0) {       // 1.0.51
      uScreen::Clear(uScreen::MX0, 176, uScreen::SRX, 183);
      uptcgraph::SetColor(uptcgraph::LightRed);
      uptcgraph::OutTextXY(uScreen::MX0, 176, rt::cat(rt::lit("NOT ROBBED: ship "), rt::sv(uStrF::NStr0(k)), rt::lit(" failed")));
      uptcgraph::SetColor(uScreen::c.cSInfo);
    }
    return;
  }
  rt::PStr<255> a, b;
  if (r.is) {
    rt::sassign(a, rt::lit("ROBBED"));
    if (r.fuel >= 0) {
      rt::sassign(a, rt::cat(rt::sv(a), rt::lit(" "), rt::sv(uStrF::NStr0(r.fuel)), rt::lit(" kt")));
    }
    rt::sassign(a, rt::cat(rt::sv(a), empty ? rt::lit(": NO FUEL LEFT") : rt::lit(", fuel left?")));
  } else {
    rt::sassign(a, rt::lit("NO FUEL (by its mass)"));
  }
  uScreen::Clear(uScreen::MX0, 176, uScreen::SRX, 199);
  uptcgraph::SetColor(empty ? uptcgraph::LightGreen : uptcgraph::Yellow);
  uptcgraph::OutTextXY(uScreen::MX0, 176, a);
  uptcgraph::SetColor(uptcgraph::Yellow);
  if (load == 0) {
    rt::sassign(b, tubes ? rt::lit("No torpedoes, no cargo aboard") : bays ? rt::lit("No fighters, no cargo aboard") : rt::lit("No cargo aboard"));
  } else if (load > 0 && sure && tubes) {
    rt::sassign(b, rt::cat(rt::lit("Aboard: "), rt::sv(uStrF::NStr0(load)), rt::lit(" "), rt::sv(uVPAData::TorpName(s.Tl, uAuxF::No)), rt::lit(", "), rt::sv(uStrF::NStr0(load)), rt::lit(" kt")));
  } else if (load > 0 && sure && bays) {
    rt::sassign(b, rt::cat(rt::lit("Aboard: "), rt::sv(uStrF::NStr0(load)), rt::lit(" fighters, "), rt::sv(uStrF::NStr0(load)), rt::lit(" kt")));
  } else if (load > 0 && empty) {
    rt::sassign(b, rt::cat(rt::lit("Aboard: "), rt::sv(uStrF::NStr0(load)), tubes || bays ? rt::lit(" kt, ammo or cargo") : rt::lit(" kt of cargo")));
  }
  if (b.len > 0) {
    uptcgraph::OutTextXY(uScreen::MX0, 184, b);
  }
  // who may take it: planets.nu by the advantage, THost and PHost the Privateers and the Crystals
  if (empty && (uVPAData::v.Addon.NU ? uVPAData::NuAdvOn(16) : uVPAData::NuR(uVPAData::v.player) == 5 || uVPAData::NuR(uVPAData::v.player) == 7)) {
    uptcgraph::SetColor(uptcgraph::LightGreen);
    uptcgraph::OutTextXY(uScreen::MX0, 192, rt::PStr<255>(rt::lit("Tow it: you capture it")));
  }
  uptcgraph::SetColor(uScreen::c.cSInfo);
}

void SayMoving() {
  i16 e;
  i16 f;
  i16 towed;
  i16 w0;
  i16 w1;
  rt::PStr<2> s;
  uScreen::Clear(uScreen::MX0, 128, uScreen::SRX, 143);
  {
    auto& w79 = (*rt::nn(uVPAData::v.lship));
    i16 adx = 0, ady = 0;                                  // 1.0.25: aimed against a storm: where it really goes
    if (uVPAData::TIonDrag d; (uVPAData::c.lock & uVPAData::LockHi) == uVPAData::LockS && uNuRules::IonAimed(uVPAData::c.lock & uVPAData::LockLo, d)) {
      adx = d.dx;
      ady = d.dy;
    }
    towed = uVPAData::UnderTow(uVPAData::c.lock & uVPAData::LockLo);
    if (towed != 0) {
      uptcgraph::SetColor(uptcgraph::Yellow);
      if (uBuilding::TowAssumed(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[towed], uVPAData::v.lship)) {
        // 4.1.82: foreign ship, data not known
        uVPA2::SmallLine(128, rt::cat(rt::lit("assumed to be towed by "), rt::sv(uStrF::NStr0(towed))));
      } else {
        uptcgraph::OutTextXY(uScreen::MX0, 128, rt::cat(rt::lit("Being towed by "), rt::sv(uStrF::NStr0(towed))));
      }
    }
    uptcgraph::SetColor(uScreen::c.cSInfo);
    // Quapla: warp<>0 and warp=0 makes no sense
    if (((w79.warp != -1 && w79.warp == 0) || (w79.wx | w79.wy) == 0) || w79.mission == uVPAData::c.ExtMissionsStartAt + 18) {
      // No Move while Training
      if (towed == 0) {
        uptcgraph::OutTextXY(uScreen::MX0, 128, rt::PStr<255>(rt::lit("Not moving")));
      }
    } else {
      if (w79.mission == -1) {
        if (towed == 0 && w79.enemy != -1) {
          uptcgraph::OutTextXY(uScreen::MX0, 128, rt::cat(rt::lit("Heading  : "), rt::sv(uStrF::NStr0(w79.enemy))));
        }
      } else if (w79.warp != -1) {
        if (towed == 0) {
          uptcgraph::OutTextXY(uScreen::MX0, 128, rt::cat(rt::lit("Dest     : "), rt::sv(uVPAData::Location(w79.x + adx + w79.wx, w79.y + ady + w79.wy))));
        }
        uVPAData::SRec from = w79;
        from.x += adx;
        from.y += ady;
        uVPAData::CalcMovement(&from, uVPAData::StdTowPtr(from), f, e);
        if (e > 0) {
          uptcgraph::OutTextXY(uScreen::SRX + 1 - 56, 136, rt::cat(rt::lit("ETA:"), rt::sv(uStrF::NStrMax(e, 3, '+'))));
        }
      }
    }
    if (w79.warp != -1) {
      w1 = w79.warp;
      // 4.1.80
      uptcgraph::OutTextXY(uScreen::MX0, 136, rt::PStr<255>(rt::lit("Warp     :")));
      if (towed != 0) {
        if (w79.warp > 0) {
          uptcgraph::SetColor(uptcgraph::Yellow);
        }
      } else if (w79.damage > 19 && w79.warp > uAuxF::IIF(uVPAData::c.Race[w79.owner] == 2, 15, 10) - rt::trunc_((double)(w79.damage - w79.Sup / 5) / 10.0)) {
        uptcgraph::SetColor(uptcgraph::LightRed);
      } else if (w79.El != -1 && w79.warp != uVPAData::GetSafeWarp(w79.El)) {
        uptcgraph::SetColor(uAuxF::IIF(w79.warp > uVPAData::GetSafeWarp(w79.El), uptcgraph::LightRed, uptcgraph::Yellow));
      }
      if (uVPAData::v.Addon.NUUF && w79.warp > w79.El) {
        uptcgraph::SetColor(uptcgraph::LightMagenta);
        if (w79.damage > 0) {
          w1 = w79.El;
          // 4.1.80: only shown - the order in the record must not change
          w0 = w79.warp;
          w79.warp = w79.El;
          uVPAData::CalcMovement(uVPAData::v.lship, uVPAData::StdTowPtr((*rt::nn(uVPAData::v.lship))), f, e);
          w79.warp = w0;
        }
        if (e > 0) {
          uScreen::Clear(uScreen::SRX + 1 - 56, 136, uScreen::SRX, 143);
          uptcgraph::OutTextXY(uScreen::SRX + 1 - 56, 136, rt::cat(rt::lit("ETA:"), rt::sv(uStrF::NStrMax(e, 3, '+'))));
        }
      }
      uptcgraph::OutTextXY(uScreen::MX0 + uScreen::PVal, 136, rt::PStr<255>(rt::sv(uStrF::NStr0(w1))));
      if (uVPAData::v.turn == uVPAData::c.today && (uVPAData::c.lock & uVPAData::LockHi) == uVPAData::LockS) {
        if (const i16 rw = uNuRules::RefitWarp(uVPAData::c.lock & uVPAData::LockLo); rw > 0) {   // 1.0.24
          uptcgraph::SetColor(uptcgraph::Yellow);
          uptcgraph::OutTextXY(uScreen::MX0 + uScreen::PVal + 16, 136, rt::cat(rt::lit("refit: W"), rt::sv(uStrF::NStr0(rw))));
        }
      }
      if (uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today && uVPAData::c.distlock == 0 && w79.owner == uVPAData::v.player) {
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(uScreen::MX0, 136, rt::PStr<255>(rt::lit("W")));
      }
      uptcgraph::SetColor(uScreen::c.cSInfo);
    }
  }
}

void SayMission(uVPAData::SRec* h, i16 number) {
  rt::PStr<20> s;
  uVPAData::MITmisn* mp;
  i16 xx;
  Bool NU;
  uptcgraph::SetColor(uScreen::c.cSInfo);
  {
    auto& w80 = (*rt::nn(h));
    if (w80.mission >= 0) {
      if (w80.mission >= 900 && w80.owner == uVPAData::v.player) {
        NU = true;
        w80.mission = w80.mission - 900;
      } else {
        NU = false;
      }
      if (w80.mission <= 15) {
        if (w80.mission != 9) {
          rt::sassign(s, rt::sv(uVPAData::c.Missions[w80.mission]));
        } else {
          rt::sassign(s, rt::sv(uVPAData::c.SpecMisn[uVPAData::c.Race[uVPAData::RealShipOwner(number)]]));
          if (uVPAData::c.Race[uVPAData::RealShipOwner(number)] == 3 && rt::upcase(w80.fcode[1]) != 'X') {
            rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" D.")));
          } else {
            uptcgraph::SetColor(uptcgraph::Yellow);
          }
        }
      } else {
        mp = uVPAData::c.MIT;
        while (mp != nullptr && rt::nn(mp)->mission != w80.mission) {
          mp = rt::nn(mp)->next;
        }
        // 4.0a8: was stopped by 'and (mission = 899)'
        if (mp != nullptr) {
          rt::sassign(s, rt::sv(rt::nn(mp)->name));
        } else {
          rt::sassign(s, rt::cat(rt::lit("Mission "), rt::sv(uStrF::NStr0(w80.mission))));
        }
        xx = uScreen::MX0 + uScreen::PVal;
        if (mp == nullptr || (rt::nn(mp)->param & uVPAData::MIT_I) != 0) {
          uptcgraph::OutTextXY(xx, 200, rt::cat(rt::lit("I="), rt::sv(uStrF::NStr0(w80.intr_ship))));
          xx += 48;
        }
        if (mp == nullptr || (rt::nn(mp)->param & uVPAData::MIT_T) != 0) {
          uptcgraph::OutTextXY(xx, 200, rt::cat(rt::lit("T="), rt::sv(uStrF::NStr0(w80.tow_ship))));
        }
      }
      if (rt::in(w80.mission, {{7,7}, {8,8}})) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" "), rt::sv(uStrF::NStr0(uAuxF::IIF(w80.mission == 7, w80.tow_ship, w80.intr_ship)))));
        uptcgraph::SetColor(uptcgraph::Yellow);
        if (w80.mission == 7 && !uVPAData::c.OneEngineTow && w80.hull != -1 && uVPAData::v.Hulls[w80.hull].engines < 2) {
          uptcgraph::SetColor(uptcgraph::LightRed);
        }
      } else {
        // FIXME: handle Super Spy here?
        if (rt::in(w80.mission, {{10,10}, {uVPAData::c.ExtMissionsStartAt + 10,uVPAData::c.ExtMissionsStartAt + 10}}) && w80.damage >= uVPAData::c.CloakPreventDamage && w80.Sup < (w80.damage - uVPAData::c.CloakPreventDamage + 1) * 5) {
          uptcgraph::SetColor(uptcgraph::LightRed);
        }
      }
      uptcgraph::OutTextXY(uScreen::MX0 + uScreen::PVal, 192, rt::PStr<255>(rt::sv(s)));
      uptcgraph::SetColor(uScreen::c.cSInfo);
      if (NU) {
        rt::sassign(s, rt::lit("Misn+MC  :"));
      } else {
        rt::sassign(s, rt::lit("Misn     :"));
      }
      uptcgraph::OutTextXY(uScreen::MX0, 192, rt::PStr<255>(rt::sv(s)));
    }
    if (NU && w80.owner == uVPAData::v.player) {
      w80.mission = w80.mission + 900;
    }
  }
}

// 4.0.28: planets.nu.  Ship 'number' has the mission Mine Sweep and stands in a
// foreign web mine field.  Host order: sweep, decay, web drain - all before
// the ship moves.  The line says how many units all own sweepers in that web
// remove, the radius after sweep and decay, and whether the ship is still in
// the web then (web drain).
struct WebSweepLine_F {
  u16 number;
  i16 y0;
  i16 i;
  i16 j;
  i16 rt_;
  i16 mis;
  double d;
  i32 sw;
  i32 u;
  Bool drain;
  uVPAData::SRec* sh;
  i16 RealMission(i16 m) {
    i16 RealMission_r;
    if (m >= 900) {
      RealMission_r = m - 900;
    } else {
      RealMission_r = m;
    }
    return RealMission_r;
  }
  Bool InWeb(uVPAData::SRec* s, uVPAData::MRec* m) {
    Bool InWeb_r;
    InWeb_r = rt::sqrt_(1.0f * rt::fsqr(1.0f * (float)rt::nn(s)->x - (float)rt::nn(m)->x) + rt::fsqr(1.0f * (float)rt::nn(s)->y - (float)rt::nn(m)->y)) - (float)rt::trunc_(rt::sqrt_((double)rt::nn(m)->units)) < 1.0f;
    return InWeb_r;
  }
  void run() {
    sh = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[number];
    if ((sh == nullptr || rt::nn(sh)->owner != uVPAData::v.player) || rt::nn(sh)->when != uVPAData::v.turn) {
      return;
    }
    if (((RealMission(rt::nn(sh)->mission) != 2 || rt::nn(sh)->fuel <= 0) || rt::nn(sh)->weapons <= 0) || rt::nn(sh)->Wl <= 0) {
      return;
    }
    {
      auto& w81 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      for (rt::Up f147(i, 1, uVPAData::NUM_MINES); f147.go; f147.next()) {
        if (w81.mines[i] != nullptr) {
          if ((rt::nn(w81.mines[i])->web & 1) == 1 && rt::nn(w81.mines[i])->when == uVPAData::v.turn && rt::nn(w81.mines[i])->owner != uVPAData::v.player && rt::nn(w81.mines[i])->units > 0) {
            if (InWeb(sh, w81.mines[i])) {
              sw = 0;
              for (rt::Up f148(j, 1, uVPACC::NUM_SHIPS); f148.go; f148.next()) {
                if (w81.ship[j] != nullptr) {
                  if (rt::nn(w81.ship[j])->owner == uVPAData::v.player && rt::nn(w81.ship[j])->when == uVPAData::v.turn && RealMission(rt::nn(w81.ship[j])->mission) == 2 && rt::nn(w81.ship[j])->fuel > 0 && rt::nn(w81.ship[j])->weapons > 0 && rt::nn(w81.ship[j])->Wl > 0) {
                    if (InWeb(w81.ship[j], w81.mines[i])) {
                      sw = sw + (i64)((i32)rt::nn(w81.ship[j])->weapons * rt::nn(w81.ship[j])->Wl) * rt::nn(w81.ship[j])->Wl * uVPAData::c.WebSweepRate;
                    }
                  }
                }
              }
              u = uAuxF::MaxL((i64)rt::nn(w81.mines[i])->units - sw, 0);
              if (u > 0) {
                u = uAuxF::MaxL(uExtFeat::DecayMineUnits(u, uAuxF::Yes, w81.mines[i]->x, w81.mines[i]->y), 0);
              }
              rt_ = rt::trunc_(rt::sqrt_((double)u));
              d = (double)rt::sqrt_(1.0f * rt::fsqr(1.0f * (float)rt::nn(sh)->x - (float)rt::nn(w81.mines[i])->x) + rt::fsqr(1.0f * (float)rt::nn(sh)->y - (float)rt::nn(w81.mines[i])->y));
              drain = u > 0 && d - (double)rt_ < 1.0;
              uScreen::Clear(uScreen::MX0, y0, uScreen::SRX, y0 + 7);
              if (uVPA2::NuNoDrain(sh, rt::nn(w81.mines[i])->owner)) {
                // 4.0.29; 4.1.78: diplomacy, Sapphire
                uptcgraph::SetColor(uptcgraph::LightGreen);
                uptcgraph::OutTextXY(uScreen::MX0, y0, rt::cat(rt::lit("W"), rt::sv(uStrF::NStr0(i)), rt::lit(" -"), rt::sv(uStrF::NStr0(sw)), rt::lit(" R"), rt::sv(uStrF::NStr0(rt_)), rt::lit(" immune")));
                return;
              }
              uptcgraph::SetColor(uAuxF::IIF(drain, uptcgraph::LightRed, uptcgraph::LightGreen));
              if (drain) {
                uptcgraph::OutTextXY(uScreen::MX0, y0, rt::cat(rt::lit("W"), rt::sv(uStrF::NStr0(i)), rt::lit(" -"), rt::sv(uStrF::NStr0(sw)), rt::lit(" R"), rt::sv(uStrF::NStr0(rt_)), rt::lit(" DRAIN")));
              } else {
                uptcgraph::OutTextXY(uScreen::MX0, y0, rt::cat(rt::lit("W"), rt::sv(uStrF::NStr0(i)), rt::lit(" -"), rt::sv(uStrF::NStr0(sw)), rt::lit(" R"), rt::sv(uStrF::NStr0(rt_)), rt::lit(" ok")));
              }
              return;
            }
          }
        }
      }
    }
  }
};
void WebSweepLine(u16 number, i16 y0) {
  WebSweepLine_F f_{number, y0};
  f_.run();
}

// 4.1.84: c or n on a foreign ship with unknown cargo: fuel and cargo in kt, for the mass in a tow and in
// the simulation.  Empty = as seen.  In the real turn the seen mass stays in the database.
Bool ForeignLoad() {
  rt::PStr<6> s;
  i16 v_;
  i16 c_;
  i16 n;
  Bool ForeignLoad_r;
  ForeignLoad_r = uAuxF::No;
  if ((((!uVPAData::c.RWMode || uVPAData::v.turn != uVPAData::c.today) || uVPAData::c.ltype != uVPAData::LockS) || uVPAData::c.distlock != 0) || uVPAData::v.lship == nullptr) {
    return ForeignLoad_r;
  }
  if (((rt::nn(uVPAData::v.lship)->owner == uVPAData::v.player || rt::nn(uVPAData::v.lship)->fuel != -1) || rt::nn(uVPAData::v.lship)->M != -1) || rt::nn(uVPAData::v.lship)->hull < 1) {
    return ForeignLoad_r;
  }
  ForeignLoad_r = uAuxF::Yes;
  n = uVPAData::c.lock & uVPAData::LockLo;
  uMouse::c.MouseDisabled = true;
  uScreen::Clear(uScreen::MX0, 152, uScreen::SRX, 159);
  uptcgraph::SetColor(uptcgraph::Yellow);
  uptcgraph::OutTextXY(uScreen::MX0, 152, rt::PStr<255>(rt::lit("Ne+Crgo  :")));
  rt::sassign(s, rt::sv(uScreen::GetStr(uScreen::MX0 + uScreen::PVal, 152, 5)));
  if (uScreen::v.GetStrKey == 13) {
    rt::val(rt::sv(s), v_, c_);
    if (rt::empty(s)) {
      if (uVPAData::v.MassWas[n] != 0 && !uVPAData::v.SimActive) {
        rt::nn(uVPAData::v.lship)->mass = uVPAData::v.MassWas[n] - 2;
        uVPAData::v.MassWas[n] = 0;
      }
    } else if (c_ == 0 && v_ >= 0 && v_ <= 20000) {
      if (uVPAData::v.MassWas[n] == 0 && !uVPAData::v.SimActive) {
        uVPAData::v.MassWas[n] = rt::nn(uVPAData::v.lship)->mass + 2;
      }
      rt::nn(uVPAData::v.lship)->mass = uVPAData::v.Hulls[rt::nn(uVPAData::v.lship)->hull].mass + v_;
    }
  }
  uVPA2::ShipInfo();
  return ForeignLoad_r;
}

void ShipInfo() {
  rt::PStr<24> stw;
  Bool stf;
  Bool cargoShown = uAuxF::No;
  uVPAData::TIonDrag idr;
  rt::PStr<255> itx;
  std::string hyptxt;
  i16 itc;
  u8 twc;
  rt::PStr<18> s;
  rt::PStr<4> s1;
  rt::PStr<79> s2;
  uVPAData::SRec* h;
  uVPAData::SRec eh;
  i16 i;
  i16 j;
  i16 l;
  i16 k;
  u16 number;
  uVPAData::BRec* b;
  uVPAData::PRec* p;
  i16 hf;
  Bool equip_known;
  Bool new_function;
  uPHostM::TPHostCommand* phc;
  uHullfunc::THullFunctionArray* pha;
  i16 nhf;
  uHullfunc::THullFunction thf;
  if (uVPAData::c.ltype != uVPAData::LockS) {
    return;
  }
  number = uVPAData::c.lock & uVPAData::LockLo;
  if (number == 0 || number > uVPACC::NUM_SHIPS) {
    return;
  }
  uScreen::Clear(uScreen::MX0, 70, uScreen::SRX, 359);
  h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[number];
  if (h == nullptr || rt::nn(h)->when != uVPAData::v.turn) {
    return;
  }
  if (uVPA2::v.PlanN != 0) {
    b = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[uVPA2::v.PlanN];
  } else {
    b = nullptr;
  }
  uVPAData::v.lship = h;
  {
    auto& w82 = (*rt::nn(uVPAData::v.lship));
    if ((uVPAData::v.actlist[number] & uVPAData::LockS) != uVPAData::LockS || uVPAData::v.turn != uVPAData::c.today) {
      uptcgraph::SetColor(uScreen::c.cActive);
    } else {
      uptcgraph::SetColor(uScreen::c.cNonActive);
    }
    i = uUtilExt::ShipExpLevelX(number);
    // 4.1.73: A3 - also from the experience points
    if (i >= 0) {
      j = uVPAData::c.EPShipAging;
      // 15 EXP each turn
      eh = (*rt::nn(uVPAData::v.lship));
      uVPAData::CalcMove(eh, uVPAData::StdTowPtr(eh), uAuxF::Yes);
      // Experience added by Mission+18
      if (w82.mission == uVPAData::c.ExtMissionsStartAt + 18) {
        l = 0;
        if (uVPA2::v.PlanN != 0) {
          p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[uVPA2::v.PlanN];
          if (p != nullptr) {
            if (rt::nn(p)->when == uVPAData::v.turn && uVPAData::FriendlyPlanet(w82, p)) {      // 1.0.31: also the same friendly code
              l = uAuxF::Max(0, (i16)uAuxF::MinL(uAuxF::MinL(w82.intr_ship, 10000), rt::nn(p)->supplies));
            }
          }
        }
        j = j + uVPA3::GetExpShip(uVPAData::v.lship, l);
      } else {
        // Expierence added by movement
        const Bool ph = uVPAData::c.PHOST && !uVPAData::v.Addon.NU;
        if (ph && uVPAData::StartsChunnel(number, w82)) {     // 1.0.31: only the ship that starts it
          j = j + uVPAData::c.EPShipChunnel;
        } else if (ph && uVPAData::UnderTow(number) == 0 && w82.warp > 0 && (w82.wx | w82.wy) != 0) {
          double ly = rt::sqrt_((double)uVPAData::Distance2(w82.x, w82.y, eh.x, eh.y));
          if (uVPAData::IsShipFunc((*rt::nn(uVPAData::v.lship)), uVPAData::hfGravitonic)) {
            ly /= 2.0;
          }
          j = j + (uVPAData::FCEq(w82.fcode, rt::lit("HYP")) && !uVPAData::FCEq(eh.fcode, rt::lit("HYP")) ? uVPAData::c.EPShipHyperjump : (i16)rt::trunc_(ly * uVPAData::c.EPShipMovement100LY / 100.0));
        } else if (!ph && uVPAData::UnderTow(number) == 0 && w82.warp > 0 && (w82.wx | w82.wy) != 0) {
          hf = rt::trunc_((rt::sqrt_((double)uVPAData::Distance2(w82.x, w82.y, eh.x, eh.y)) * 10.0 - 0.1) / 10.0);
          // Distance
          if (uVPAData::IsShipFunc((*rt::nn(uVPAData::v.lship)), uVPAData::hfGravitonic)) {
            hf = rt::trunc_((double)hf / 2.0);
          }
          // Gravitonic half Distance
          if (hf > 82) {
            if (uVPAData::FCEq(w82.fcode, rt::lit("HYP"))) {
              j = j + uVPAData::c.EPShipHyperjump;
            } else {
              j = j + uVPAData::c.EPShipChunnel;
            }
          } else {
            j = j + rt::trunc_((double)(uVPAData::c.EPShipMovement100LY * hf) / 100.0);
          }
        }
      }
      // Experience by Alchemy and mkt/lfm/missions
      if (uVPAData::IsShipFunc((*rt::nn(uVPAData::v.lship)), uVPAData::hfAlchemy) && !uVPAData::FCEq(w82.fcode, rt::lit("NAL"))) {
        if (uVPAData::v.Addon.NU) {
          // 4.1.81: planets.nu client: 1 point for each 100 supplies used
          if (rt::cmp(rt::sv(rt::upcases(rt::sv(w82.fcode))), rt::lit("NAL")) != 0) {
            if (uVPAData::NuExtraAlchemy(w82.fcode)) {
              j = j + w82.Sup / 6 * 6 / 100;
            } else {
              j = j + w82.Sup / 9 * 9 / 100;
            }
          }
        } else {
          j = j + rt::trunc_((double)(w82.Sup / 3 * uVPAData::c.EPShipAlchemy100KT) / 100.0);
        }
      }
      if (w82.owner >= 1 && w82.owner <= 11) {                // 1.0.31: fighters and torpedoes apart, missions 24 and 32
        const i32 gath = uVPAData::GatherHere(w82);
        const Bool m32 = w82.mission == uVPAData::c.ExtMissionsStartAt + 12;
        j = j + rt::trunc_((double)uVPAData::FightersMade(w82, m32 ? gath : 0) * uVPAData::c.EPShipBuild10Fighters[w82.owner] / 10.0);
        j = j + rt::trunc_((double)(uVPAData::TorpsMade(w82) + (m32 ? 0 : gath)) * w82.Tl * w82.Tl * uVPAData::c.EPShipBuild1000TorpUnits[w82.owner] / 1000.0);
      }
      rt::sassign(s, rt::cat(rt::lit(" (L"), rt::sv(uStrF::NStr0(i)), rt::lit("  +"), rt::sv(uStrF::NStr(j)), rt::lit(")")));
      // Quapla EXP
      uptcgraph::SetTextStyle(uptcgraph::SmallFont, uptcgraph::HorizDir, 4);
      uptcgraph::OutTextXY(uScreen::MX0 + 64, 70, rt::PStr<255>(rt::sv(s)));
      if (uVPAData::c.NumExperienceLevels > 0) {
        // 4.1.73: A3 - level name, points, next level
        uUtilExt::v.ShipExpGrowthId = number;
        uUtilExt::v.ShipExpGrowth = j;
        uptcgraph::OutTextXY(uScreen::MX0, 103, uUtilExt::ExpInfoLine(i, uUtilExt::ShipExpPoints(number), j));
      }
      uptcgraph::SetTextStyle(uptcgraph::DefaultFont, uptcgraph::HorizDir, 1);
    }
    uptcgraph::OutTextXY(uScreen::MX0, 72, rt::cat(rt::lit("Ship "), rt::sv(uStrF::NStr(number))));
    uptcgraph::OutTextXY(uScreen::MX0, 80, rt::cat(rt::lit("Race     : "), rt::sv(uVPAData::v.RaceName[w82.owner])));
    if (w82.hull != -1) {
      uptcgraph::OutTextXY(uScreen::MX0, 88, uVPAData::v.HullName30[w82.hull].len > 0 ? rt::PStr<255>(rt::sv(uVPAData::v.HullName30[w82.hull])) : rt::PStr<255>(rt::sv(uVPAData::v.Hulls[w82.hull].name)));
    }
    uptcgraph::SetColor(uScreen::c.cSInfo);
    uptcgraph::OutTextXY(uScreen::MX0, 112, rt::cat(rt::lit("At       : "), rt::sv(uVPAData::Location(w82.x, w82.y))));
    if (uVPAData::IsEducator(w82) && uVPA2::v.PlanN > 0 && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[uVPA2::v.PlanN] != nullptr) {
      // 1.0.20: what the educator has reached here
      const uVPAData::PRec& pl = *rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[uVPA2::v.PlanN];
      if (pl.Nrace > 0 && pl.natives > 0 && pl.Ngovt > 0) {
        uptcgraph::OutTextXY(uScreen::MX0, 120, rt::cat(rt::lit("Natives  : G:"), rt::sv(uStrF::NStr0(uVPAData::NatPct(uVPA2::v.PlanN, pl.Ngovt))), rt::lit("%")));
      }
    }
    if (uVPAData::v.turn == uVPAData::c.today && w82.owner == uVPAData::v.player && !uVPAData::IsEducator(w82) && uNuGame::NuInNeutrino(w82.x, w82.y)) {      // 1.0.31
      uptcgraph::SetColor(uptcgraph::LightGreen);
      uptcgraph::OutTextXY(uScreen::MX0, 120, rt::PStr<255>(rt::lit("Neutrino : up to 30% farther")));
    }
    if (w82.name[1] != 0xFF) {
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::OutTextXY(uScreen::MX0, 96, uVPA2::FullName(number));
    }
    if (w82.mass != -1) {
      if (w82.hull != -1) {
        if (w82.owner != uVPAData::v.player && !uVPAData::c.IsData[w82.owner] && uVPAData::v.turn == uVPAData::c.today) {
          uptcgraph::OutTextXY(uScreen::SRX - 7, 72, rt::PStr<255>(rt::lit("F")));
        }
      } else {
        if (uVPAData::v.turn == uVPAData::c.today) {
          uptcgraph::SetColor(uptcgraph::White);
        }
        uptcgraph::OutTextXY(uScreen::MX0 + 72, 88, rt::PStr<255>(rt::lit("H")));
        uptcgraph::SetColor(uScreen::c.cSInfo);
        uptcgraph::OutTextXY(uScreen::MX0, 88, rt::PStr<255>(rt::lit("(unknown  ull)")));
        uVPAData::v.AllH = uAuxF::No;
        uVPAData::v.ScanH = 1;
        uVPA2::HullTypes();
      }
    }
    uScreen::SayFuel();
    uVPA2::SayMoving();
    if (uVPAData::v.turn == uVPAData::c.today && w82.owner == uVPAData::v.player) {      // 1.0.35
      MineRiskLine(number, uNuGame::NuInNeutrino(w82.x, w82.y) || uVPAData::IsEducator(w82) ? 104 : 120);
      u8 hc = 0;
      const rt::PStr<40> ht = uNuRules::ShipHint(number, hc);
      if (const rt::PStr<40> dt = uMessages::DecloakedBy(number); dt.len > 0) {            // 1.0.41: a warning keeps its place
        u8 tc = 0;
        const Bool low = w82.mission % 900 > 15 || !rt::empty(uSimul::SimTowNote(number, tc));
        if (!low || ht.len == 0) {
          uptcgraph::SetColor(uptcgraph::Yellow);
          uptcgraph::OutTextXY(uScreen::MX0, low || ht.len > 0 ? 248 : 208, rt::copy(rt::sv(dt), 1, low || ht.len > 0 ? 18 : 30));
        }
      }
      if (ht.len > 0) {
        // 1.0.36: below Enemy, the whole width is free there; in row 248 stands the head of the next turn (18 letters are left)
        u8 tc = 0;
        const Bool low = w82.mission % 900 > 15 || !rt::empty(uSimul::SimTowNote(number, tc));
        uptcgraph::SetColor(hc);
        uptcgraph::OutTextXY(uScreen::MX0, low ? 248 : 208, rt::copy(rt::sv(ht), 1, low ? 18 : 30));
      }
      {                                                    // 1.0.51: Rob Ship: below Enemy and above the mission, where it is free
        u8 tc = 0;
        const Bool low = ht.len > 0 || uMessages::DecloakedBy(number).len > 0 || w82.mission % 900 > 15 || !rt::empty(uSimul::SimTowNote(number, tc));
        const Bool drop = (w82.CN | w82.CT | w82.CD | w82.CM | w82.CC | w82.CS) != 0 || (w82.mission >= 900 && w82.tow_ship != 0);      // row 344 is theirs
        std::vector<i16> rows;
        if (!low) {
          rows.push_back(208);
        }
        if (!drop) {
          rows.push_back(344);
        }
        if (rows.empty()) {
          rows.push_back(120);
        }
        const auto rr = uMessages::RobResult(number, rows.size());
        for (size_t i = 0; i < rr.size() && i < rows.size(); i++) {
          const Bool bad = rr[i][0] == '!';
          if (rows[i] != 208) {
            uScreen::Clear(uScreen::MX0, rows[i], uScreen::SRX, rows[i] + 7);
          }
          uptcgraph::SetColor(bad ? uptcgraph::LightRed : uptcgraph::LightGreen);
          uptcgraph::OutTextXY(uScreen::MX0, rows[i], rt::PStr<255>(rt::SV(rr[i].data() + bad, (i32)rr[i].size() - bad)));
        }
      }
      uptcgraph::SetColor(uScreen::c.cSInfo);
    }
    if (w82.mass != -1) {
      rt::sassign(s, rt::sv(uStrF::NStr0(w82.mass)));
      l = s.len;
      s2.len = 0;
      if (uVPA2::c.ShowMassDiff && w82.owner != uVPAData::v.player && rt::nn(uVPAData::v.TTurn)->prev != nullptr) {
        if (rt::nn(rt::nn(uVPAData::v.TTurn)->prev)->data == nullptr) {
          uVPAData::LoadTurnData(rt::nn(uVPAData::v.TTurn)->prev);
        }
        if (rt::nn(rt::nn(uVPAData::v.TTurn)->prev)->data != nullptr && rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->prev)->data)->ship[number] != nullptr && rt::nn(rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->prev)->data)->ship[number])->hull == w82.hull && rt::nn(rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->prev)->data)->ship[number])->mass != -1) {
          rt::sassign(s2, rt::cat(rt::lit(" ("), rt::sv(uStrF::NSStr(w82.mass - rt::nn(rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->prev)->data)->ship[number])->mass)), rt::lit(")")));
          l += s2.len;
        }
      }
      if (l <= 9) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" kt")));
      }
      if (l <= 12) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::sv(s2)));
      }
      uptcgraph::OutTextXY(uScreen::MX0, 160, rt::cat(rt::lit("Mass     : "), rt::sv(s)));
    }
    equip_known = w82.hull != -1 && (w82.El & w82.Wl & w82.Tl) != -1;
    if (w82.mass != -1 && w82.hull != -1 && rt::cmp(rt::sv(w82.fcode), rt::lit("\377\377\377")) == 0 && !equip_known) {
      // more information on enemy ships
      uptcgraph::SetColor(uScreen::c.cSInfo);
      uptcgraph::OutTextXY(uScreen::MX0, 216, rt::cat(rt::lit("Hull mass: "), rt::sv(uStrF::NStr0(uVPAData::v.Hulls[w82.hull].mass)), rt::lit(" kt")));
      uptcgraph::OutTextXY(uScreen::MX0, 224, rt::cat(rt::lit("Engines  : "), rt::sv(uStrF::NStr0(uVPAData::v.Hulls[w82.hull].engines))));
      if (uVPAData::v.Hulls[w82.hull].weapons > 0) {
        uptcgraph::OutTextXY(uScreen::MX0, 232, rt::cat(rt::lit("Max beams: "), rt::sv(uStrF::NStr0(uVPAData::v.Hulls[w82.hull].weapons))));
      }
      if (uVPAData::v.Hulls[w82.hull].bays > 0) {
        uptcgraph::OutTextXY(uScreen::MX0, 240, rt::cat(rt::lit("Max bays : "), rt::sv(uStrF::NStr0(uVPAData::v.Hulls[w82.hull].bays))));
      }
      if (uVPAData::v.Hulls[w82.hull].launchers > 0) {
        uptcgraph::OutTextXY(uScreen::MX0, 240, rt::cat(rt::lit("Max lunch: "), rt::sv(uStrF::NStr0(uVPAData::v.Hulls[w82.hull].launchers))));
      }
      uptcgraph::OutTextXY(uScreen::MX0, 176, rt::cat(rt::lit("Max crew : "), rt::sv(uStrF::NStr0(uVPAData::v.Hulls[w82.hull].crew))));
      uptcgraph::OutTextXY(uScreen::MX0, 260, rt::cat(rt::lit("Max cargo: "), rt::sv(uStrF::NStr0(uVPAData::v.Hulls[w82.hull].cargo)), rt::lit(" kt")));
      uptcgraph::OutTextXY(uScreen::MX0, 268, rt::cat(rt::lit("Max fuel : "), rt::sv(uStrF::NStr0(uVPAData::v.Hulls[w82.hull].fuel)), rt::lit(" kt")));
      uptcgraph::OutTextXY(uScreen::MX0, 192, rt::cat(rt::lit("Mine hit : "), rt::sv(uStrF::NStr0(uAuxF::Min(150, uNuRules::MineHit(w82.hull, uAuxF::No)))), rt::lit(" %")));
      uptcgraph::OutTextXY(uScreen::MX0, 200, rt::cat(rt::lit("Web hit  : "), rt::sv(uStrF::NStr0(uAuxF::Min(150, uNuRules::MineHit(w82.hull, uAuxF::Yes)))), rt::lit(" %")));
      // special hull functions
      j = 0;
      new_function = true;
      nhf = uHullfunc::EnumHullfuncsForShip(number, nullptr, 0, uHullfunc::hf_NoRacialAbilities);
      if (nhf != 0) {
        pha = (uHullfunc::THullFunctionArray*)uVPACC::Malloc(nhf * (int)sizeof(uHullfunc::THullFunction));
        if (pha != nullptr) {
          uHullfunc::EnumHullfuncsForShip(number, pha, 0, uHullfunc::hf_NoRacialAbilities);
          for (rt::Up f149(i, 1, nhf); f149.go; f149.next()) {
            thf = (*rt::nn(pha))[i];
            if (rt::in(thf.BasicFunction, {{uHullfunc::SPC_Alchemy,uHullfunc::SPC_Alchemy}, {uHullfunc::SPC_Refinery,uHullfunc::SPC_Refinery}}) && !uVPAData::c.Alchemy) {
              continue;
            }
            if (rt::in(thf.BasicFunction, {{uHullfunc::SPC_HeatsTo50,uHullfunc::SPC_HeatsTo50}}) && !uVPAData::c.Terraformers) {
              continue;
            }
            if (thf.BasicFunction == uHullfunc::SPC_Hyperdrive && !uVPAData::c.HyperDrive) {
              continue;
            }
            if (rt::in(thf.BasicFunction, {{uHullfunc::SPC_Chunneling,uHullfunc::SPC_Chunneling}, {uHullfunc::SPC_ChunnelSelf,uHullfunc::SPC_ChunnelSelf}, {uHullfunc::SPC_ChunnelOthers,uHullfunc::SPC_ChunnelOthers}, {uHullfunc::SPC_ChunnelTarget,uHullfunc::SPC_ChunnelTarget}}) && !uVPAData::c.Chunnel) {
              continue;
            }
            if (rt::in(thf.BasicFunction, {{uHullfunc::SPC_GloryDeviceLow,uHullfunc::SPC_GloryDeviceLow}, {uHullfunc::SPC_GloryDeviceHigh,uHullfunc::SPC_GloryDeviceHigh}}) && !uVPAData::c.GloryDevice) {
              continue;
            }
            if (thf.BasicFunction == uHullfunc::SPC_AntiCloak && !uVPAData::c.AntiCloak) {
              continue;
            }
            if (thf.BasicFunction == uHullfunc::SPC_ImperialAssault && !uVPAData::c.ImperialAssault) {
              continue;
            }
            if (thf.BasicFunction == uHullfunc::SPC_AdvancedRefinery && !uVPAData::c.AdvancedRefinery) {
              continue;
            }
            if (rt::in(thf.BasicFunction, {{uHullfunc::SPC_Bioscan,uHullfunc::SPC_Bioscan}, {uHullfunc::SPC_FullBioscan,uHullfunc::SPC_FullBioscan}}) && !uVPAData::c.BioScanners) {
              continue;
            }
            if (thf.BasicFunction == uHullfunc::SPC_ScansAllWormholes && !uVPAData::c.Wormholes) {
              continue;
            }
            if (thf.BasicFunction == uHullfunc::SPC_Gambling && !uVPAData::c.Gambling) {
              continue;
            }
            if (thf.BasicFunction == uHullfunc::SPC_Ramscoop && uVPAData::c.RamScoop == 0) {
              continue;
            }
            if (new_function) {
              new_function = false;
              ++j;
            }
            uptcgraph::OutTextXY(uScreen::MX0, 284 + j * 8, uHullfunc::GetBasicFunctionName(thf.BasicFunction));
            ++j;
          }
          rt::freemem((void*)pha);
        }
      }
      if (j > 2) {
        uptcgraph::OutTextXY(uScreen::MX0, 284, rt::PStr<255>(rt::lit("Hull functions:")));
      } else if (j > 1) {
        uptcgraph::OutTextXY(uScreen::MX0, 284, rt::PStr<255>(rt::lit("Hull function:")));
      }
    }
    if (rt::cmp(rt::sv(w82.fcode), rt::lit("\377\377\377")) != 0) {
      uptcgraph::OutTextXY(uScreen::MX0, 168, rt::PStr<255>(rt::lit("FCode    :")));
      uScreen::WriteFCode(uScreen::MX0 + uScreen::PVal, 168, uScreen::c.cSInfo, w82.fcode);
      if (const rt::PStr<40> gn = uNuRules::GiveName(w82.fcode); gn.len > 0) {      // 1.0.35: planets.nu, who gets the ship
        uptcgraph::OutTextXY(uScreen::MX0 + uScreen::PVal + 32, 168, rt::cat(rt::lit("("), rt::sv(rt::copy(rt::sv(gn), 1, 14)), rt::lit(")")));
      }
    }
    if (w82.crew != -1 && w82.hull != -1) {
      uptcgraph::OutTextXY(uScreen::MX0, 176, rt::PStr<255>(rt::lit("Crew     :")));
      uptcgraph::SetColor(uAuxF::IIF(w82.crew != uVPAData::v.Hulls[w82.hull].crew, uptcgraph::Yellow, uScreen::c.cSInfo));
      uptcgraph::OutTextXY(uScreen::MX0 + uScreen::PVal, 176, rt::PStr<255>(rt::sv(uStrF::NStr0(w82.crew))));
      if (b != nullptr) {
        if (rt::nn(b)->fOp == 1 && rt::nn(b)->fShip == number && w82.crew != uVPAData::v.Hulls[w82.hull].crew) {
          uptcgraph::SetColor(uptcgraph::LightGreen);
          uptcgraph::OutTextXY(uScreen::SRX + 1 - 56, 176, rt::PStr<255>(rt::lit("(fixed)")));
        }
      }
      uptcgraph::SetColor(uScreen::c.cSInfo);
    }
    if (w82.damage != -1 && w82.hull != -1) {
      uptcgraph::OutTextXY(uScreen::MX0, 184, rt::PStr<255>(rt::lit("Damage   :")));
      if (w82.damage > 0) {
        i = w82.damage;
        uptcgraph::SetColor(uptcgraph::LightRed);
        uptcgraph::OutTextXY(uScreen::MX0 + uScreen::PVal, 184, rt::cat(rt::sv(uStrF::NStr0(i)), rt::lit("%")));
        if (b != nullptr && rt::nn(b)->fOp == 1 && rt::nn(b)->fShip == number) {
          i = 0;
        } else {
          i = uAuxF::Max(i - w82.Sup / 5 - uAuxF::IIF(uVPAData::c.Race[w82.owner] == 6 && w82.mission == 9 && w82.fuel > 0, 10, 0), 0);
        }
        // fixed quapla
        if (i < w82.damage) {
          if (i <= 0) {
            if (w82.damage > 0) {
              uptcgraph::SetColor(uptcgraph::LightGreen);
              uptcgraph::OutTextXY(uScreen::SRX + 1 - 56, 184, rt::PStr<255>(rt::lit("(fixed)")));
            }
          } else {
            uptcgraph::SetColor(uptcgraph::Yellow);
            const rt::PStr<255> d(rt::cat(rt::lit("("), rt::sv(uStrF::NStr0(i)), rt::lit("%)")));
            uptcgraph::OutTextXY(uScreen::SRX + 1 - d.len * 8, 184, d);
          }
        }
        uptcgraph::SetColor(uScreen::c.cSInfo);
      }
    }
    uVPA2::SayMission(h, number);
    RobbedLines(w82, number);                              // 1.0.48
    rt::sassign(s2, rt::sv(uSimul::SimTowNote(number, twc)));
    // 4.1.82: simulation: the tow of this ship failed
    if (!rt::empty(s2)) {
      uptcgraph::SetColor(twc);
      uVPA2::SmallLine(uAuxF::IIF(w82.mission > 15, 120, 208), rt::PStr<255>(rt::sv(s2)));
      // below Enemy:; with a third mission line above Dest:
      uptcgraph::SetColor(uScreen::c.cSInfo);
    }
    if (w82.mission != -1 && w82.enemy != -1) {
      uptcgraph::OutTextXY(uScreen::MX0, 200 + uAuxF::IIF(w82.mission > 15, 8, 0), rt::cat(rt::lit("Enemy    : "), rt::sv(uVPAData::v.RaceName[w82.enemy])));
    }
    if (equip_known) {
      uptcgraph::OutTextXY(uScreen::MX0, 215, rt::PStr<255>(rt::lit("Equipment:")));
      if (w82.El != -1) {
        s.len = 0;
        // Show always number of engines
        // if (not OneEngineTow) and (Hulls[hull].engines=1) then s:='1 ';
        // if (Phost) then begin
        rt::str(rt::fi(uVPAData::v.Hulls[w82.hull].engines), s);
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" ")));
        // end;
        uptcgraph::OutTextXY(uScreen::MX0, 224, rt::cat(rt::lit(" "), rt::sv(s), rt::sv(uStrF::Proper(uVPAData::v.Hulls[w82.hull].engines, rt::PStr<20>(rt::sv(uVPAData::v.Engines[w82.El].name))))));
      }
      if (w82.Wl != -1 && w82.weapons != -1) {
        if (w82.weapons == 0) {
          uptcgraph::OutTextXY(uScreen::MX0, 232, rt::PStr<255>(rt::lit(" No main weapons")));
        } else {
          uptcgraph::OutTextXY(uScreen::MX0, 232, rt::cat(rt::lit(" "), rt::sv(uStrF::NStr(w82.weapons)), rt::lit(" "), rt::sv(uStrF::Proper(w82.weapons, rt::PStr<20>(rt::sv(uVPAData::v.Beams[w82.Wl].name))))));
        }
      }
      if ((w82.bays | w82.launchers) == 0) {
        uptcgraph::OutTextXY(uScreen::MX0, 240, rt::PStr<255>(rt::lit(" No bays/launchers")));
      } else {
        if (w82.bays > 0) {
          uptcgraph::OutTextXY(uScreen::MX0, 240, rt::cat(rt::lit(" "), rt::sv(uStrF::NStr(w82.bays)), rt::sv(uStrF::Proper(w82.bays, rt::PStr<20>(rt::lit(" Fighter bay"))))));
        } else if (w82.launchers > 0) {
          uptcgraph::OutTextXY(uScreen::MX0, 240, rt::cat(rt::lit(" "), rt::sv(uStrF::NStr(w82.launchers)), rt::sv(uStrF::Proper(w82.launchers, rt::PStr<20>(rt::cat(rt::lit(" "), rt::sv(uVPAData::TorpName(w82.Tl)), rt::lit(" tube")))))));
        }
      }
    }
    if ((equip_known || w82.Wl == -1) && uAuxF::IIF(uVPAData::v.Addon.NU, w82.owner, uVPAData::c.Race[w82.owner]) != uVPAData::v.player && w82.hull != -1 && uVPAData::v.Hulls[w82.hull].weapons > 0) {
      // 4.1.80: hull not known = crash
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(uScreen::MX0 + 32, 248, rt::PStr<255>(rt::lit("S")));
      uptcgraph::SetColor(uScreen::c.cSInfo);
      uptcgraph::OutTextXY(uScreen::MX0, 248, rt::PStr<255>(rt::lit("Try  weep: ")));
      if (w82.intr_ship == -1) {
        uptcgraph::OutTextXY(uScreen::MX0 + 88, 248, rt::PStr<255>(rt::lit("No")));
      } else if (w82.intr_ship == 0) {
        uptcgraph::OutTextXY(uScreen::MX0 + 88, 248, rt::PStr<255>(rt::lit("Yes")));
      } else {
        uptcgraph::OutTextXY(uScreen::MX0 + 88, 248, rt::PStr<255>(rt::sv(uStrF::Proper(uAuxF::IIF(w82.weapons > 0, w82.weapons, uVPAData::v.Hulls[w82.hull].weapons), rt::PStr<20>(rt::sv(uVPAData::v.Beams[rt::abs64(w82.intr_ship + 1)].name))))));
      }
    }
    if (w82.hull != -1 && w82.colonists != -1 && w82.Sup != -1 && w82.credits != -1 && w82.fuel != -1 && w82.T != -1 && w82.D != -1 && w82.M != -1 && w82.TFnum != -1 && w82.CN != -1 && w82.CT != -1 && w82.CD != -1 && w82.CM != -1 && w82.CC != -1 && w82.CS != -1 && w82.CPl != -1 && w82.TN != -1 && w82.TT != -1 && w82.TD != -1 && w82.TM != -1 && w82.TC != -1 && w82.TS != -1 && w82.TSh != -1) {
      cargoShown = uAuxF::Yes;
      uptcgraph::OutTextXY(uScreen::MX0, uVPA2::CY0, rt::cat(rt::lit("Cargo: "), rt::sv(uStrF::NStr0(w82.colonists + w82.Sup + w82.T + w82.D + w82.M + w82.TFnum)), rt::lit("/"), rt::sv(uStrF::NStr0(uVPAData::v.Hulls[w82.hull].cargo))));
      if (uVPAData::v.Addon.NUUF) {
        uptcgraph::OutTextXY(uScreen::MX0, 264, rt::cat(rt::lit("Ne: "), rt::sv(uStrF::NStr(w82.fuel)), rt::lit(" (max)")));
      } else {
        uptcgraph::OutTextXY(uScreen::MX0, 264, rt::cat(rt::lit("Ne: "), rt::sv(uStrF::NStr(w82.fuel))));
      }
      uptcgraph::OutTextXY(uScreen::MX0, 272, rt::cat(rt::lit("Tr: "), rt::sv(uStrF::NStr(w82.T))));
      uptcgraph::OutTextXY(uScreen::MX0, 280, rt::cat(rt::lit("Du: "), rt::sv(uStrF::NStr(w82.D))));
      uptcgraph::OutTextXY(uScreen::MX0, 288, rt::cat(rt::lit("Mo: "), rt::sv(uStrF::NStr(w82.M))));
      if (!uVPAData::v.Addon.NUNS) {
        uptcgraph::OutTextXY(uScreen::MX0, 296, rt::cat(rt::lit("Sp: "), rt::sv(uStrF::NStr(w82.Sup))));
      }
      uptcgraph::OutTextXY(uScreen::MX0, 304, rt::cat(rt::lit("Cl: "), rt::sv(uStrF::NStr(w82.colonists))));
      uptcgraph::OutTextXY(uScreen::MX0, 312, rt::cat(rt::lit("$$: "), rt::sv(uStrF::NStr(w82.credits))));
      if ((w82.bays | w82.launchers) != 0) {
        if (w82.bays == 0) {
          rt::sassign(s, rt::lit("Tp: "));
        } else {
          rt::sassign(s, rt::lit("Fg: "));
        }
        if (uVPAData::v.Addon.NUUA) {
          uptcgraph::OutTextXY(uScreen::MX0, 320, rt::cat(rt::sv(s), rt::lit("(max)")));
        } else {
          uptcgraph::OutTextXY(uScreen::MX0, 320, rt::cat(rt::sv(s), rt::sv(uStrF::NStr(w82.TFnum))));
        }
      }
      if ((w82.CN | w82.CT | w82.CD | w82.CM | w82.CC | w82.CS) != 0 || (w82.mission >= 900 && w82.tow_ship != 0)) {
        uptcgraph::SetColor(uScreen::c.cPInfo);
        uptcgraph::OutTextXY(uScreen::MX0 + 72, 264, rt::PStr<255>(rt::sv(uStrF::NStr(w82.CN))));
        uptcgraph::OutTextXY(uScreen::MX0 + 72, 272, rt::PStr<255>(rt::sv(uStrF::NStr(w82.CT))));
        uptcgraph::OutTextXY(uScreen::MX0 + 72, 280, rt::PStr<255>(rt::sv(uStrF::NStr(w82.CD))));
        uptcgraph::OutTextXY(uScreen::MX0 + 72, 288, rt::PStr<255>(rt::sv(uStrF::NStr(w82.CM))));
        if (uVPAData::v.Addon.NUDTMC) {
          uptcgraph::OutTextXY(uScreen::MX0 + 72, 312, rt::PStr<255>(rt::sv(uStrF::NStr(w82.tow_ship))));
        }
        uptcgraph::OutTextXY(uScreen::MX0 + 72, 296, rt::PStr<255>(rt::sv(uStrF::NStr(w82.CS))));
        uptcgraph::OutTextXY(uScreen::MX0 + 72, 304, rt::PStr<255>(rt::sv(uStrF::NStr(w82.CC))));
        if (w82.CPl == 0) {
          uptcgraph::OutTextXY(uScreen::MX0, 344, rt::PStr<255>(rt::lit("Jettison cargo!")));
        } else {
          uptcgraph::OutTextXY(uScreen::MX0, 344, rt::cat(rt::lit("Unload to "), rt::sv(uStrF::NStr0(w82.CPl))));
          u8 dc = 0;
          if (const rt::PStr<40> dt = uNuRules::DropText(number, dc); dt.len > 0 && uVPAData::v.turn >= uVPAData::c.today) {      // 1.0.32
            uptcgraph::SetColor(dc);
            uptcgraph::OutTextXY(uScreen::MX0 + 120, 344, rt::PStr<255>(rt::sv(dt)));
          }
        }
      }
      if ((w82.TN | w82.TT | w82.TD | w82.TM | w82.TC | w82.TS) != 0) {
        // add <field for cash>
        uptcgraph::SetColor(uptcgraph::LightBlue);
        uptcgraph::OutTextXY(uScreen::MX0 + 112, 264, rt::PStr<255>(rt::sv(uStrF::NStr(w82.TN))));
        uptcgraph::OutTextXY(uScreen::MX0 + 112, 272, rt::PStr<255>(rt::sv(uStrF::NStr(w82.TT))));
        uptcgraph::OutTextXY(uScreen::MX0 + 112, 280, rt::PStr<255>(rt::sv(uStrF::NStr(w82.TD))));
        uptcgraph::OutTextXY(uScreen::MX0 + 112, 288, rt::PStr<255>(rt::sv(uStrF::NStr(w82.TM))));
        // if (ADDON.NUDTMC) then OutTextXY(MX0+14*8,CY0+56,NStr(<field for cash>));
        // print transfered $$ not yet implemented Quapla!
        uptcgraph::OutTextXY(uScreen::MX0 + 112, 296, rt::PStr<255>(rt::sv(uStrF::NStr(w82.TS))));
        uptcgraph::OutTextXY(uScreen::MX0 + 112, 304, rt::PStr<255>(rt::sv(uStrF::NStr(w82.TC))));
        uptcgraph::OutTextXY(uScreen::MX0, 336, rt::cat(rt::lit("Transfer to "), rt::sv(uStrF::NStr0(w82.TSh))));
        uptcgraph::SetColor(uptcgraph::Red);
        if (w82.fuel == 0) {
          uptcgraph::OutTextXY(uScreen::MX0, 328, rt::PStr<255>(rt::lit("no Fuel, no Transf.")));
        } else if (w82.TT + w82.TD + w82.TM + w82.TS + w82.TC + w82.T + w82.D + w82.M + w82.Sup + w82.colonists + w82.TFnum > uVPAData::v.Hulls[w82.hull].cargo) {
          // Overload
          if (uVPAData::c.VPAExtra) {
            uptcgraph::OutTextXY(uScreen::MX0, 328, rt::PStr<255>(rt::lit("Transfer trimmed")));
          } else {
            uptcgraph::OutTextXY(uScreen::MX0, 328, rt::PStr<255>(rt::lit("Transfer spoiled")));
          }
        } else if (w82.TSh >= 1 && w82.TSh <= uVPACC::NUM_SHIPS) {
          // 4.1.84: a ship without data - was an access to nil
          if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[w82.TSh] != nullptr) {
            if (uVPAData::ShipIsCloaking(rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[w82.TSh])->owner, rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[w82.TSh])->mission)) {
              // Destination Cloaked
              if (uVPAData::c.VPAExtra) {
                uptcgraph::OutTextXY(uScreen::MX0, 328, rt::PStr<255>(rt::lit("Transfer to cloaked")));
              } else {
                uptcgraph::OutTextXY(uScreen::MX0, 328, rt::PStr<255>(rt::lit("No Transfer to cloaked")));
              }
            }
          }
        }
      }
    }
    if (cargoShown) {
      uVPA4::WriteShipNext(number);
    }
    // Display status of object on the act-list.
    if ((uVPAData::v.actlist[number] & uVPAData::LockS) == uVPAData::LockS && uExtFeat::c.ShowCheckMark) {
      uExtFeat::DrawCheckMark(uScreen::SRX - 16, 72, uExtFeat::CheckMarkColor);
    }
    if (uMessages::AssumedShip(w82)) {
      uptcgraph::SetColor(uptcgraph::Yellow);
      uptcgraph::OutTextXY(uScreen::MX0, 336, rt::PStr<255>(rt::lit("ASSUMED HERE, not in sight:")));
      uptcgraph::OutTextXY(uScreen::MX0, 344, rt::PStr<255>(rt::lit("it won its last fight here.")));
      uptcgraph::OutTextXY(uScreen::MX0, 352, rt::PStr<255>(rt::lit("State after that fight.")));
    }
    stw.len = 0;
    stf = uAuxF::No;
    i16 ndec = 0;
    // 4.1.27
    if (uVPAData::v.Addon.NU && uVPAData::v.turn == uVPAData::c.today) {
      uVPA2::WebSweepLine(number, 352);
    }
    // 4.0.28
    if (uVPAData::v.Addon.NU && uVPAData::v.turn == uVPAData::c.today && w82.owner == uVPAData::v.player) {
      // 4.1.1
      rt::sassign(stw, rt::sv(uVPA2::StellarWarning(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[number], stf)));
      if (!rt::empty(stw)) {
        uScreen::Clear(uScreen::MX0, 352, uScreen::SRX, 359);
        // same line as the web sweep forecast: the hazard wins
        uptcgraph::SetColor(uAuxF::IIF(stf, uptcgraph::LightRed, uptcgraph::Yellow));
        uptcgraph::OutTextXY(uScreen::MX0, 352, rt::PStr<255>(rt::sv(stw)));
      }
    }
    if (uVPAData::v.turn == uVPAData::c.today && w82.owner == uVPAData::v.player && !(!rt::empty(stw) && stf)) {
      // 4.1.27: ion storm drag
      if (uVPAData::SimRiskOf(number) > 0) {
        // 4.1.48: a fight in the simulated turn
        uScreen::Clear(uScreen::MX0, 352, uScreen::SRX, 359);
        uptcgraph::SetColor(uptcgraph::LightRed);
        uptcgraph::OutTextXY(uScreen::MX0, 352, rt::cat(rt::lit("FIGHT: dead "), rt::sv(uStrF::NStr0(uVPAData::SimRiskOf(number))), rt::lit("%")));
      } else if ((ndec = uVPAData::IonDecloak(number, idr)) == 1) {
        // V1.0.2: planets.nu, the storm uncovers the ship; if it is dragged as well, in short
        uScreen::Clear(uScreen::MX0, 352, uScreen::SRX, 359);
        uptcgraph::SetColor(uptcgraph::LightRed);
        if (idr.volt >= 400) {
          uptcgraph::OutTextXY(uScreen::MX0, 352, rt::cat(rt::lit("DECLOAK,VORTEX "), rt::sv(uStrF::NStr0(idr.volt))));
        } else if (idr.volt >= 150) {
          uptcgraph::OutTextXY(uScreen::MX0, 352, rt::cat(uNuRules::IonAimed(number, idr) ? rt::lit("DECLOAK,aimed ") : rt::lit("DECLOAK, DRAG "), rt::sv(uStrF::NStr0(idr.dist)), rt::lit("ly")));
        } else {
          uptcgraph::OutTextXY(uScreen::MX0, 352, rt::PStr<255>(rt::lit("ION DECLOAK")));
        }
      } else if (!uNuRules::IonSafe(number) && uVPAData::IonDragAt(w82.x, w82.y, 1, idr)) {
        uScreen::Clear(uScreen::MX0, 352, uScreen::SRX, 359);
        if (i16 tn = 0, tr = uNuRules::IonAimTrouble(number, tn); tr > 0) {   // 1.0.25: aimed, but it does not get there
          uptcgraph::SetColor(uptcgraph::LightRed);
          rt::PStr<40> q(rt::lit("ION AIMED, NO WARP"));
          if (tr == 2) {
            q = rt::PStr<40>(rt::lit("ION AIMED, NO FUEL"));
          } else if (tr == 3) {
            q = rt::PStr<40>(rt::cat(rt::lit("ION AIMED, "), rt::sv(uStrF::NStr0(tn)), rt::lit(" TURNS")));
          }
          uptcgraph::OutTextXY(uScreen::MX0, 352, rt::PStr<255>(rt::sv(q)));
        } else if (uNuRules::IonAimed(number, idr)) {
          uptcgraph::SetColor(uptcgraph::Yellow);
          uptcgraph::OutTextXY(uScreen::MX0, 352, rt::cat(rt::lit("Ion aimed "), rt::sv(uStrF::NStr0(idr.dist)), rt::lit("ly "), rt::sv(uStrF::NStr0(idr.prob)), rt::lit("%"), rt::sv(uNuRules::StormText(number, 1))));
        } else {
          uptcgraph::SetColor(uptcgraph::LightRed);
          if (idr.volt >= 400) {
            uptcgraph::OutTextXY(uScreen::MX0, 352, rt::cat(rt::lit("ION VORTEX "), rt::sv(uStrF::NStr0(idr.volt)), rt::sv(uNuRules::StormText(number, 1))));
          } else {
            uptcgraph::OutTextXY(uScreen::MX0, 352, rt::cat(rt::lit("ION DRAG "), rt::sv(uStrF::NStr0(idr.dist)), rt::lit("ly "), rt::sv(uStrF::NStr0(idr.prob)), rt::lit("%"), rt::sv(uNuRules::StormText(number, 1))));
          }
        }
      } else if (i16 mv = 0; uNuRules::MayDrag(number, w82.x, w82.y, mv)) {   // 1.0.25
        uScreen::Clear(uScreen::MX0, 352, uScreen::SRX, 359);
        uptcgraph::SetColor(uptcgraph::Yellow);
        uptcgraph::OutTextXY(uScreen::MX0, 352, rt::cat(rt::lit("ION "), rt::sv(uStrF::NStr0(mv)), rt::lit(" MeV, may drag")));
      } else if (ndec == 2) {
        uScreen::Clear(uScreen::MX0, 352, uScreen::SRX, 359);
        uptcgraph::SetColor(uptcgraph::LightRed);
        uptcgraph::OutTextXY(uScreen::MX0, 352, rt::PStr<255>(rt::lit("INTO ION: DECLOAK")));
      } else if (w82.warp > 0 && (w82.wx != 0 || w82.wy != 0) && rt::abs32(w82.wx) < 5000 && rt::abs32(w82.wy) < 5000 && uVPAData::IonDragAt(w82.x + w82.wx, w82.y + w82.wy, 2, idr)) {
        uScreen::Clear(uScreen::MX0, 352, uScreen::SRX, 359);
        uptcgraph::SetColor(uptcgraph::LightRed);
        uptcgraph::OutTextXY(uScreen::MX0, 352, rt::cat(rt::lit("INTO ION STORM"), rt::sv(uNuRules::StormText(number, 2))));
      } else if (uVPAData::InterdictInfo(number, itx, itc)) {
        // 4.1.29: planets.nu interdiction
        uScreen::Clear(uScreen::MX0, 352, uScreen::SRX, 359);
        uptcgraph::SetColor(itc);
        uptcgraph::OutTextXY(uScreen::MX0, 352, itx);
      } else if (uVPAData::NuHypWellMiss(number) > 0) {
        // 4.1.46: HYP not pulled to the planet
        uScreen::Clear(uScreen::MX0, 352, uScreen::SRX, 359);
        uptcgraph::SetColor(uptcgraph::LightRed);
        uptcgraph::OutTextXY(uScreen::MX0, 352, rt::cat(rt::lit("HYP: 3ly off #"), rt::sv(uStrF::NStr0(uVPAData::NuHypWellMiss(number)))));
      } else if (HypNote(number, hyptxt, itc)) {
        // 1.0.18
        uScreen::Clear(uScreen::MX0, 352, uScreen::SRX, 359);
        uptcgraph::SetColor(itc);
        rt::PStr<255> ht;
        ht.len = 0;
        for (const char ch : hyptxt) {
          ht[++ht.len] = (Char)ch;
        }
        uptcgraph::OutTextXY(uScreen::MX0, 352, ht);
      } else if (uVPAData::EnemyHere(number) > 0) {
        // 4.1.29: escape point, Alt-E
        uScreen::Clear(uScreen::MX0, 352, uScreen::SRX, 359);
        if (uVPAData::IonFixed(number + 10000, i, j)) {
          uptcgraph::SetColor(uptcgraph::LightGreen);
          uptcgraph::OutTextXY(uScreen::MX0, 352, rt::PStr<255>(rt::lit("Escape point set")));
        } else {
          uptcgraph::SetColor(uptcgraph::Yellow);
          uptcgraph::OutTextXY(uScreen::MX0, 352, rt::PStr<255>(rt::lit("Enemy here: Alt-E")));
        }
      }
    }
    if (uVPAData::v.turn == uVPAData::c.today && uVPAData::c.PHOST && uVPAData::c.EnableRemote) {
      uptcgraph::SetColor(uScreen::c.cSInfo);
      switch (uPHostM::GetNewRCFlag(number)) {
      case uPHostM::rc_Forbidden: {
        uptcgraph::SetColor(uptcgraph::Red);
        break;
      }
      case uPHostM::rc_RemoteControlled: case uPHostM::rc_Applying: case uPHostM::rc_OurRemoteControlled: {
        uptcgraph::SetColor(uptcgraph::Green);
        break;
      }
      case uPHostM::rc_Dropping: {
        uptcgraph::SetColor(uptcgraph::Yellow);
        break;
      }
      }
      uptcgraph::OutTextXY(uScreen::MX0, 352, rt::PStr<255>(rt::lit("RCtl")));
      i = uVPAData::RealShipOwner(number);
      if (i != w82.owner) {
        uptcgraph::OutTextXY(uScreen::MX0 + 40, 352, rt::cat(rt::lit("("), rt::sv(uStrF::NStr(i)), rt::lit(")")));
      } else {
        switch (uPHostM::GetNewRCFlag(number)) {
        case uPHostM::rc_Forbidden: {
          uptcgraph::OutTextXY(uScreen::MX0 + 40, 352, rt::PStr<255>(rt::lit("no")));
          break;
        }
        case uPHostM::rc_Normal: {
          uptcgraph::OutTextXY(uScreen::MX0 + 40, 352, rt::PStr<255>(rt::lit("allow")));
          break;
        }
        case uPHostM::rc_Applying: {
          uptcgraph::OutTextXY(uScreen::MX0 + 40, 352, rt::PStr<255>(rt::lit("req'd")));
          break;
        }
        case uPHostM::rc_Dropping: {
          uptcgraph::OutTextXY(uScreen::MX0 + 40, 352, rt::PStr<255>(rt::lit("drop")));
          break;
        }
        case uPHostM::rc_OurRemoteControlled: {
          uptcgraph::OutTextXY(uScreen::MX0 + 40, 352, rt::PStr<255>(rt::lit("ours")));
          break;
        }
        }
      }
      if (uVPAData::c.RWMode) {
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(uScreen::MX0 + 8, 352, rt::PStr<255>(rt::lit("C")));
      }
    }
    if (uVPAData::v.turn == uVPAData::c.today && uVPAData::c.PHOST && uVPAData::c.EnableGive && w82.owner == uVPAData::v.player) {
      phc = uPHostM::GetPHostCmd(uPHostM::phc_GiveShip, number);
      if (phc != nullptr) {
        uptcgraph::SetColor(uptcgraph::Green);
        uptcgraph::OutTextXY(uScreen::MX0 + 96, 352, rt::cat(rt::lit("Giv:"), rt::sv(rt::nn(phc)->Arg)));
      } else {
        uptcgraph::SetColor(uScreen::c.cSInfo);
        uptcgraph::OutTextXY(uScreen::MX0 + 96, 352, rt::PStr<255>(rt::lit("Give")));
      }
      if (uVPAData::c.RWMode) {
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(uScreen::MX0 + 112, 352, rt::PStr<255>(rt::lit("v")));
      }
    }
    if (uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today && uVPAData::c.distlock == 0 && w82.owner == uVPAData::v.player) {
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(uScreen::SRX - 7, 72, rt::PStr<255>(rt::lit("N")));
      uptcgraph::OutTextXY(uScreen::MX0, 136, rt::PStr<255>(rt::lit("W")));
      uptcgraph::OutTextXY(uScreen::MX0, 168, rt::PStr<255>(rt::lit("F")));
      uptcgraph::OutTextXY(uScreen::MX0, 192, rt::PStr<255>(rt::lit("M")));
      uptcgraph::OutTextXY(uScreen::MX0, 200 + uAuxF::IIF(w82.mission > 15, 8, 0), rt::PStr<255>(rt::lit("E")));
      uptcgraph::OutTextXY(uScreen::MX0, uVPA2::CY0, rt::PStr<255>(rt::lit("C")));
      if (uVPA2::v.ShipN > 1) {
        if (w82.TSh == 0) {
          uptcgraph::SetColor(uScreen::c.cSInfo);
          uptcgraph::OutTextXY(uScreen::MX0 + 8, 336, rt::PStr<255>(rt::lit("ransfer")));
        }
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(uScreen::MX0, 336, rt::PStr<255>(rt::lit("T")));
      }
      if (uVPA2::v.PlanN != 0) {
        p = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[uVPA2::v.PlanN];
        if (p != nullptr && rt::nn(p)->when == uVPAData::v.turn && rt::nn(p)->owner == uVPAData::v.player) {
          if (w82.T + w82.D + w82.M + w82.Sup + uAuxF::IIF(uVPAData::c.Gambling && uVPAData::IsShipFunc((*rt::nn(h)), uVPAData::hfGambling), 0, w82.colonists) + w82.credits > 0) {
            uptcgraph::SetColor(uScreen::c.cSInfo);
            uptcgraph::OutTextXY(uScreen::MX0, 344, rt::PStr<255>(rt::lit("Unload")));
            uptcgraph::SetColor(uptcgraph::White);
            uptcgraph::OutTextXY(uScreen::MX0, 344, rt::PStr<255>(rt::lit("U")));
          }
          if ((w82.bays | w82.launchers) != 0) {
            if (b != nullptr && rt::nn(b)->owner == uVPAData::v.player && !uVPAData::v.Addon.NUUA) {
              if ((w82.bays > 0 && uVPAData::PlanetCanBuildFighter(p)) || (w82.launchers > 0 && rt::nn(p)->T > 0 && rt::nn(p)->D > 0 && rt::nn(p)->M > 0 && (i64)rt::nn(p)->supplies + rt::nn(p)->funds >= uVPAData::v.Torps[w82.Tl].cost)) {
                uptcgraph::SetColor(uScreen::c.cSInfo);
                uptcgraph::OutTextXY(uScreen::MX0 + 72, 320, rt::PStr<255>(rt::lit("Buy more")));
                uptcgraph::SetColor(uptcgraph::White);
                uptcgraph::OutTextXY(uScreen::MX0 + 88, 320, rt::PStr<255>(rt::lit("y")));
              }
            }
            i = uVPAData::v.Hulls[w82.hull].cargo - w82.T - w82.D - w82.M - w82.Sup - w82.colonists - w82.TFnum;
            if ((!uVPAData::v.Addon.NUUA && w82.launchers > 0 && i >= 3 && rt::nn(p)->T > 0 && rt::nn(p)->D > 0 && rt::nn(p)->M > 0 && uAuxF::MinL((i64)rt::nn(p)->funds + rt::nn(p)->supplies, 10000 - w82.credits) >= uVPAData::v.Torps[w82.Tl].cost) || (rt::in(uVPAData::c.Race[uVPAData::RealShipOwner(number)], {{9,11}}) && w82.bays > 0 && i >= 10 && rt::nn(p)->T >= 3 && rt::nn(p)->M >= 2)) {
              if ((uVPAData::v.Addon.NUNS && rt::nn(p)->funds >= 5) || (!uVPAData::v.Addon.NUNS && rt::nn(p)->supplies >= 5)) {
                uptcgraph::SetColor(uScreen::c.cSInfo);
                uptcgraph::OutTextXY(uScreen::MX0 + uScreen::P1 - 80, 344, rt::PStr<255>(rt::lit("Load&Build")));
                uptcgraph::SetColor(uptcgraph::White);
                uptcgraph::OutTextXY(uScreen::MX0 + uScreen::P1 - 80, 344, rt::PStr<255>(rt::lit("L")));
              }
            }
          }
        }
        if (b != nullptr && rt::nn(b)->owner == uVPAData::v.player) {
          if (rt::nn(b)->fOp == 2 && rt::nn(b)->fShip == number) {
            uptcgraph::SetColor(uptcgraph::Yellow);
            uptcgraph::OutTextXY(uScreen::MX0, 351, rt::PStr<255>(rt::lit("BEING RECYCLED")));
          }
          if (w82.damage > 0 || (w82.hull != -1 && w82.crew != uVPAData::v.Hulls[w82.hull].crew)) {
            // 4.1.80
            uptcgraph::SetColor(uptcgraph::White);
            uptcgraph::OutTextXY(uScreen::MX0 + 8, 328, rt::PStr<255>(rt::lit("i")));
            uptcgraph::SetColor(uptcgraph::Yellow);
            uptcgraph::OutTextXY(uScreen::MX0, 328, rt::PStr<255>(rt::lit("F x")));
            if (rt::nn(b)->fOp == 1 && rt::nn(b)->fShip == number) {
              uptcgraph::OutTextXY(uScreen::MX0 + 24, 328, rt::PStr<255>(rt::lit("ing ship")));
            }
          }
        }
      }
    }
    if (w82.owner != uVPAData::v.player && !uVPAData::c.IsData[w82.owner] && w82.mass != -1 && w82.mass != 0 && ((w82.mass < uVPAData::c.MinSM || w82.mass > uVPAData::c.MaxSM) || (w82.hull != -1 && !uVPAData::HullFit(w82.hull, w82.mass, w82.mass)))) {
      uScreen::Clear(uScreen::MX0, 215, uScreen::SRX, 351);
      uptcgraph::SetColor(uptcgraph::LightRed);
      uptcgraph::OutTextXY(uScreen::MX0, 216, rt::PStr<255>(rt::lit("!!! ATTENTION !!!")));
      if (w82.hull != -1 && w82.owner != uVPAData::v.player) {
        uptcgraph::OutTextXY(uScreen::MX0, 224, rt::PStr<255>(rt::lit(" WRONG HULL TYPE")));
        uptcgraph::OutTextXY(uScreen::MX0, 232, rt::PStr<255>(rt::lit("   ASSUMPTION!")));
        if (uVPAData::v.turn == uVPAData::c.today) {
          uptcgraph::OutTextXY(uScreen::MX0, 272, rt::PStr<255>(rt::lit("Press F to cancel")));
          uptcgraph::OutTextXY(uScreen::MX0, 280, rt::PStr<255>(rt::lit(" this assumption")));
          uptcgraph::SetColor(uptcgraph::White);
          uptcgraph::OutTextXY(uScreen::MX0 + 48, 272, rt::PStr<255>(rt::lit("F")));
        }
      } else {
        uptcgraph::OutTextXY(uScreen::MX0, 224, rt::PStr<255>(rt::lit("    DATA ERROR")));
        uptcgraph::OutTextXY(uScreen::MX0, 232, rt::PStr<255>(rt::lit("   OR CHEATING!")));
      }
      if (w82.mass < uVPAData::c.MinSM || w82.mass > uVPAData::c.MaxSM) {
        uptcgraph::OutTextXY(uScreen::MX0, 248, rt::PStr<255>(rt::lit("NEITHER ship can")));
      } else {
        uptcgraph::OutTextXY(uScreen::MX0, 248, rt::PStr<255>(rt::lit("This ship CAN NOT")));
      }
      uptcgraph::OutTextXY(uScreen::MX0, 256, rt::PStr<255>(rt::lit("have such mass")));
    }
  }
  if (!uVPAData::c.DSdrawn) {
    uVPA2::DrawPath();
  }
  if (!uVPAData::c.SRdrawn) {
    uVPA2::DrawShipRange();
  }
  if (!uVPA3::c.DWdrawn) {
    uVPA3::DrawWarpCircles();
  }
  if (uVPAData::v.Addon.NU && uVPAData::c.ltype == uVPAData::LockS) {
    // own interdictor: mission, warp or fuel changed: the field on the map, too
    const i16 id = uVPAData::c.lock & uVPAData::LockLo;
    const uVPAData::SRec* f = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[id];
    static i16 last = 0;
    static int state = 0;
    if (f != nullptr && f->owner == uVPAData::v.player && uNuGame::NuHullInterdictor(f->hull)) {
      const int now = uVPAData::v.turn * 100 + f->warp * 2 + uVPAData::InterdictStands(*f);
      if (last == id && state != now) {
        uVPA2::DrawMap(uAuxF::Yes);
      }
      last = id;
      state = now;
    }
  }
  if (uVPAData::c.DSdrawn) {
    InterdictRings(uAuxF::Yes);       // warp, mission or fuel may have changed
  }
  uVPA3::DrawPlanetYnfos();
  uVPA2::ObjList();
  uExtFeat::ExtFeatInfoDisplayHook();
}

void MineInfo() {
  rt::PStr<12> s;
  rt::PStr<12> s1;
  uVPAData::MRec* m;
  i16 i;
  i16 k;
  i16 Y0;
  u16 number;
  i32 nd;
  i32 dd;
  u8 c_;
  double p;
  double safe1;
  double safe2;
  i32 r;
  u16 decunits;
  u16 sweptunits;
  if (uVPAData::c.ltype != uVPAData::LockM) {
    return;
  }
  number = uVPAData::c.lock & uVPAData::LockLo;
  if (number == 0 || number > 500) {
    return;
  }
  m = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mines[number];
  if (m != nullptr) {
    {
      auto& w83 = (*rt::nn(m));
      // Make sure our units already contain this turn's mine decay.
      if (w83.when < uVPAData::v.turn) {
        decunits = uExtFeat::AgedMineUnits(w83.units, w83.web, w83.when, w83.x, w83.y);
      } else if ((w83.web & 4) == 4) {
        decunits = uExtFeat::DecayMineUnits(w83.units, (w83.web & 1) == 1, w83.x, w83.y);
      } else {
        decunits = w83.units;
      }
      uScreen::ClearInfo();
      uptcgraph::SetColor(uptcgraph::White);
      if ((w83.web & 2) == 2 && w83.owner == 12) {
        rt::sassign(s, rt::lit("Someone's"));
      } else {
        rt::sassign(s, rt::sv(uVPAData::v.RaceName[w83.owner]));
      }
      uptcgraph::OutTextXY(uScreen::MX0, 72, rt::PStr<255>(rt::sv(s)));
      if ((w83.web & 1) == 0) {
        rt::sassign(s, rt::lit("field "));
      } else {
        rt::sassign(s, rt::lit("WEB "));
      }
      uptcgraph::OutTextXY(uScreen::MX0, 80, rt::cat(rt::lit("mine "), rt::sv(s), rt::sv(uStrF::NStr(number))));
      uptcgraph::SetColor(uptcgraph::LightGray);
      if (w83.when == uVPAData::v.turn) {
        uptcgraph::OutTextXY(uScreen::MX0, 88, rt::PStr<255>(rt::lit("(now)")));
      } else {
        uptcgraph::OutTextXY(uScreen::MX0, 88, rt::cat(rt::lit("("), rt::sv(uStrF::NStr(uVPAData::v.turn - w83.when)), rt::sv(uStrF::Proper(uVPAData::v.turn - w83.when, rt::PStr<20>(rt::lit(" turn")))), rt::lit(" ago)")));
        uptcgraph::OutTextXY(uScreen::MX0, 96, rt::PStr<255>(rt::lit("aged, estimate")));
      }
      c_ = uScreen::v.RaceColor[w83.owner][uScreen::_M_];
      uptcgraph::SetColor(c_);
      uptcgraph::OutTextXY(uScreen::MX0, 104, rt::cat(rt::lit("Center:("), rt::sv(uStrF::NStr0(w83.x)), rt::lit(","), rt::sv(uStrF::NStr0(w83.y)), rt::lit(")")));
      uptcgraph::OutTextXY(uScreen::MX0, 112, rt::cat(rt::lit("Radius: "), rt::sv(uStrF::NStr0(uExtFeat::MineRadius(decunits)))));
      rt::sassign(s, rt::sv(uStrF::NStr00(decunits, rt::PStr<20>(rt::lit("SWEPT OUT")))));
      if ((w83.web & 2) == 2 && decunits > 0) {
        rt::sassign(s, rt::cat(rt::lit("\367"), rt::sv(s)));
      }
      uptcgraph::OutTextXY(uScreen::MX0, 120, rt::cat(rt::lit("Units : "), rt::sv(s)));
      uptcgraph::OutTextXY(uScreen::MX0, 128, uUtilExt::MineQuotaText(w83.owner));
      // 4.1.73: A3 - UTIL.DAT 43
      // Highlight 'R' in Radius + 'U' in Units
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(uScreen::MX0, 112, rt::PStr<255>(rt::lit("R")));
      // OutTextXY(MX0,120,'U');   Still to do.... Quapla
      uptcgraph::SetColor(c_);
      {
        auto& w84 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
        k = 0;
        nd = 1000000000;
        for (rt::Up f150(i, 1, uVPACC::NUM_PLANETS); f150.go; f150.next()) {
          if ((((w83.owner == uVPAData::v.player || uVPAData::c.IsData[w83.owner]) && (w84.planet[i] == nullptr || rt::nn(w84.planet[i])->when != uVPAData::v.turn)) || (w84.eplan[i].when == uVPAData::v.turn && w84.eplan[i].owner != w83.owner)) || (w84.planet[i] != nullptr && rt::nn(w84.planet[i])->when == uVPAData::v.turn && rt::nn(w84.planet[i])->owner != w83.owner)) {
            continue;
          }
          dd = uVPAData::Distance2(w83.x, w83.y, w84.xyplan[i][1], w84.xyplan[i][2]);
          if (dd < nd) {
            nd = dd;
            k = i;
          }
        }
        if (k != 0) {
          // New Layout - I need the Space.... Quapla
          if (w83.owner == uVPAData::v.player) {
            uptcgraph::OutTextXY(uScreen::MX0, 136, rt::cat(rt::lit(" FC-P:"), rt::sv(uStrF::NStr(k))));
          } else {
            uptcgraph::OutTextXY(uScreen::MX0, 136, rt::cat(rt::lit("Nxt-P:"), rt::sv(uStrF::NStr(k))));
          }
          {
            auto& w85 = (*rt::nn(w84.planet[k]));
            if (w84.planet[k] != nullptr && w85.when == uVPAData::v.turn && rt::cmp(rt::sv(w85.fcode), rt::lit("\377\377\377")) != 0 && !uVPA2::NuWebNoFC(number)) {
              // 4.1.78
              uptcgraph::OutTextXY(uScreen::MX0 + 80, 136, rt::PStr<255>(rt::lit(" FC:")));
              uScreen::WriteFCode(uScreen::MX0 + 112, 136, c_, w85.fcode);
            }
          }
        }
        k = 0;
        for (rt::Up f151(i, 1, uVPACC::NUM_PLANETS); f151.go; f151.next()) {
          if (w84.eplan[i].owner == w83.owner && w84.planet[i] != nullptr && rt::nn(w84.planet[i])->when == uVPAData::v.turn && rt::cmp(rt::sv(rt::copy(rt::sv(rt::nn(w84.planet[i])->fcode), 1, 2)), rt::lit("mf")) == 0) {
            k = i;
          }
        }
        if (k != 0 && !uVPA2::NuWebNoFC(number)) {
          // 4.1.78
          uptcgraph::OutTextXY(uScreen::MX0, 144, rt::cat(rt::lit("Uni-P:"), rt::sv(uStrF::NStr(k))));
          uptcgraph::OutTextXY(uScreen::MX0 + 80, 144, rt::PStr<255>(rt::lit("UFC:")));
          uScreen::WriteFCode(uScreen::MX0 + 112, 144, c_, rt::nn(w84.planet[k])->fcode);
        }
      }
      if (uVPAData::v.Addon.NU && uNuGame::v.NuMineShip[number] > 0 && w83.when == uVPAData::v.turn && w83.owner != uVPAData::v.player && !uVPA2::NuWebNoFC(number)) {
        // GP 1.0.1
        uptcgraph::OutTextXY(uScreen::MX0, 152, rt::PStr<255>(rt::lit("Safe with FC:")));
        uScreen::WriteFCode(uScreen::MX0 + 112, 152, c_, rt::tochars<uVPAData::fcstr>(rt::sv(uNuGame::v.NuMineFC[number])));
      }
      if (uVPAData::v.Addon.NU && w83.when == uVPAData::v.turn && uNuGame::NuBlackHoleNear(w83.x, w83.y, 50 + uExtFeat::MineRadius(decunits)) >= 0) {
        uptcgraph::SetColor(uptcgraph::Yellow);            // 1.0.30: how far is not known
        uptcgraph::OutTextXY(uScreen::MX0, 96, rt::PStr<255>(rt::lit("BLACK HOLE: may drift to it")));
        uptcgraph::SetColor(c_);
      }
      if (decunits > 0) {
        // robot:=(Race[owner]=9);
        if ((w83.web & 4) == 4) {
          rt::sassign(s, rt::sv(uStrF::NStr0(w83.units)));
          if ((w83.web & 2) == 2 && w83.units > 0) {
            rt::sassign(s, rt::cat(rt::lit("\367"), rt::sv(s)));
          }
          uptcgraph::OutTextXY(uScreen::MX0, 160, rt::cat(rt::lit("Pre-decay: "), rt::sv(s)));
        }
        // OutTextXY(MX0,160,'This is equal to:');
        // if robot then OutTextXY(MX0,186,'(using 4X bonus)');
        uptcgraph::OutTextXY(uScreen::MX0, 168, rt::cat(rt::lit("equal to: ("), rt::sv(uStrF::NStr(uVPAData::c.UnitsPerTorpRate[w83.owner])), rt::lit("%)")));
        for (rt::Up f152(i, 1, uAuxF::IIF(uVPAData::v.Addon.NU, 11, 10)); f152.go; f152.next()) {
          // 4.0.29
          rt::str(rt::fr(rt::fdiv((double)w83.units, (double)(i * i) * ((double)uVPAData::c.UnitsPerTorpRate[w83.owner] / 100.0)), 9, 2), s);
          uptcgraph::OutTextXY(uScreen::MX0, 168 + i * 8, rt::cat(rt::sv(s), rt::lit(" "), rt::sv(uVPAData::v.Torps[i].name)));
        }
        // More info
        Y0 = 256 + uAuxF::IIF(uVPAData::v.Addon.NU, 8, 0);
        // 4.0.29: one torpedo line more
        // Sweep with beam number 10 (best ones)
        uptcgraph::OutTextXY(uScreen::MX0, Y0, rt::PStr<255>(rt::lit("To sweep use:")));
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(uScreen::MX0, Y0, rt::PStr<255>(rt::lit("T")));
        uptcgraph::SetColor(c_);
        if ((w83.web & 1) == 1) {
          p = rt::fdiv((double)decunits, (double)((i64)rt::sqr32(uVPAData::c.iBeam) * uVPAData::c.WebSweepRate));
        } else {
          p = rt::fdiv((double)decunits, (double)((i64)rt::sqr32(uVPAData::c.iBeam) * uVPAData::c.SweepRate));
        }
        if (p != (double)rt::trunc_(p)) {
          p = (double)((float)rt::trunc_(p) + 1.0f);
        } else {
          p = (double)rt::trunc_(p);
        }
        rt::str(rt::fr(p, 2, 0), s);
        uptcgraph::OutTextXY(uScreen::MX0, Y0 + 8, rt::cat(rt::sv(s), rt::lit(" x "), rt::sv(uVPAData::v.Beams[uVPAData::c.iBeam].name)));
        // Sweep with own Beams Quapla
        uptcgraph::OutTextXY(uScreen::MX0, Y0 + 16, rt::PStr<255>(rt::lit("Add/Sub Beams")));
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(uScreen::MX0 + 0, Y0 + 16, rt::PStr<255>(rt::lit("A")));
        uptcgraph::OutTextXY(uScreen::MX0 + 32, Y0 + 16, rt::PStr<255>(rt::lit("S")));
        uptcgraph::OutTextXY(uScreen::MX0 + 72, Y0 + 16, rt::PStr<255>(rt::lit("e")));
        uptcgraph::SetColor(c_);
        rt::str(rt::fi(uVPAData::c.jAmmo, 2), s);
        uptcgraph::OutTextXY(uScreen::MX0, Y0 + 24, rt::cat(rt::sv(s), rt::lit(" x "), rt::sv(uVPAData::v.Beams[uVPAData::c.jBeam].name)));
        // Safe travel with warp =9 to center probability
        r = uExtFeat::MineRadius(decunits);
        uptcgraph::OutTextXY(uScreen::MX0, Y0 + 48, rt::cat(rt::sv(uStrF::NStr(r)), rt::lit(" LY travel prob")));
        if ((w83.web & 1) == 1) {
          p = (double)((100.0f - (float)uVPAData::c.WebMineHitOdds) / 100.0f);
        } else {
          p = (double)((100.0f - (float)uVPAData::c.MineHitOdds * (float)uNuRules::MineDensity(decunits, uAuxF::No)) / 100.0f);
        }
        safe1 = rt::exp_((double)r * rt::ln_(p));
        if ((w83.web & 1) == 1) {
          p = (double)((100.0f - (float)uVPAData::c.WebMineHitOdds) / 100.0f);
        } else {
          p = (double)((100.0f - (float)uNuRules::CloakOdds() * (float)uNuRules::MineDensity(decunits, uAuxF::No)) / 100.0f);
        }
        safe2 = rt::exp_((double)r * rt::ln_(p));
        rt::str(rt::fr(safe1 * 100.0, 5, 2), s);
        rt::str(rt::fr(safe2 * 100.0, 5, 2), s1);
        uptcgraph::OutTextXY(uScreen::MX0, Y0 + 56, rt::cat(rt::sv(s), rt::lit("% ("), rt::sv(s1), rt::lit("%)")));
        // Next turn decay - only when mines from current turn
        if (w83.when == uVPAData::v.turn) {
          if (uVPAData::c.jAmmo > 0) {
            // Sweep-Simulation Quapla
            if ((w83.web & 1) == 1) {
              number = (i64)(uVPAData::c.jBeam * uVPAData::c.jBeam) * uVPAData::c.WebSweepRate * uVPAData::c.jAmmo;
            } else {
              number = (i64)(uVPAData::c.jBeam * uVPAData::c.jBeam) * uVPAData::c.SweepRate * uVPAData::c.jAmmo;
            }
            if (decunits < number) {
              sweptunits = 0;
            } else {
              sweptunits = decunits - number;
            }
            // Swept out?
            uptcgraph::SetColor(uptcgraph::Red);
            p = (double)uExtFeat::DecayMineUnits(sweptunits, (w83.web & 1) == 1, w83.x, w83.y);
          } else {
            p = (double)uExtFeat::DecayMineUnits(decunits, (w83.web & 1) == 1, w83.x, w83.y);
          }
          // One more Decay
          uptcgraph::OutTextXY(uScreen::MX0, Y0 + 72, rt::PStr<255>(rt::lit("Next turn     diff")));
          if (uVPAData::v.Addon.NU && uNuGame::NuFieldInNebula(w83.x, w83.y, decunits)) {      // 1.0.30
            uptcgraph::SetColor(uptcgraph::Yellow);
            uptcgraph::OutTextXY(uScreen::MX0 + 152, Y0 + 72, rt::PStr<255>(rt::lit("Nebula: 3x")));
            uptcgraph::SetColor(c_);
          }
          uptcgraph::OutTextXY(uScreen::MX0, Y0 + 80, rt::cat(rt::lit("Radius: "), rt::sv(uStrF::NStr0(uExtFeat::MineRadius(rt::trunc_(p))))));
          rt::str(rt::fi((i64)r - uExtFeat::MineRadius(rt::trunc_(p)), 2), s);
          uptcgraph::OutTextXY(uScreen::MX0 + 128, Y0 + 80, rt::PStr<255>(rt::sv(s)));
          uptcgraph::OutTextXY(uScreen::MX0, Y0 + 88, rt::cat(rt::lit("Units : "), rt::sv(uStrF::NStr0(rt::trunc_(p)))));
          rt::str(rt::fi(decunits - rt::trunc_(p), 4), s);
          uptcgraph::OutTextXY(uScreen::MX0 + 112, Y0 + 88, rt::PStr<255>(rt::sv(s)));
        }
      }
    }
  }
  uVPA2::ObjList();
}

void IonInfo() {
  uVPAData::IRec* ii;
  u16 number;
  i16 i;
  i16 j;
  i16 k;
  uScreen::ClearInfo();
  if (uVPAData::c.ltype != uVPAData::LockI) {
    return;
  }
  number = uVPAData::c.lock & uVPAData::LockLo;
  if (number == 0 || number > 50) {
    return;
  }
  ii = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ion[number];
  if (ii != nullptr) {
    {
      auto& w86 = (*rt::nn(ii));
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(uScreen::MX0, 72, rt::cat(rt::lit("Ion storm "), rt::sv(uStrF::NStr(number))));
      uptcgraph::OutTextXY(uScreen::MX0, 80, rt::PStr<255>(rt::sv((*rt::nn(uVPAData::v.StormName))[number])));
      uptcgraph::SetColor(uScreen::c.cIInfo);
      uptcgraph::OutTextXY(uScreen::MX0, 104, rt::cat(rt::lit("Center:("), rt::sv(uStrF::NStr0(w86.x)), rt::lit(","), rt::sv(uStrF::NStr0(w86.y)), rt::lit(")")));
      uptcgraph::OutTextXY(uScreen::MX0, 112, rt::cat(rt::lit("Radius: "), rt::sv(uStrF::NStr0(w86.radius))));
      uptcgraph::OutTextXY(uScreen::MX0, 128, rt::cat(rt::lit("Heading: "), rt::sv(uStrF::NStr0(w86.heading))));
      uptcgraph::OutTextXY(uScreen::MX0, 136, rt::cat(rt::lit("Warp   : "), rt::sv(uStrF::NStr0(w86.warp))));
      uptcgraph::OutTextXY(uScreen::MX0, 152, rt::cat(rt::lit("Voltage: "), rt::sv(uStrF::NStr0(w86.voltage)), rt::lit(" meV")));
      uptcgraph::OutTextXY(uScreen::MX0 + 24, 168, rt::cat(rt::lit("and "), rt::sv(uVPAData::c.IonGrow[w86.grow])));
      uptcgraph::SetColor(uAuxF::IIF(w86.voltage < 50, uScreen::c.cmIWeak, uAuxF::IIF(w86.voltage < 150, uScreen::c.cmIMod, uScreen::c.cmIDang)));
      uptcgraph::OutTextXY(uScreen::MX0 + 24, 160, rt::PStr<255>(rt::sv(uVPAData::c.IonLevel[uAuxF::Min(w86.voltage / 50 + 1, 5)])));
      if (uVPAData::v.Addon.NU && uNuGame::NuBlackHoleNear(w86.x, w86.y, 50 + w86.radius) >= 0) {      // 1.0.30: how far is not known
        uptcgraph::SetColor(uptcgraph::Yellow);
        uptcgraph::OutTextXY(uScreen::MX0, 184, rt::PStr<255>(rt::lit("BLACK HOLE: may drift to it")));
      }
    }
  }
  if (!uVPAData::c.DSdrawn) {
    uVPA2::DrawPath();
  }
  uVPA2::ObjList();
}

// 4.1.14
struct NuWormInfo_F {
  i16 number;
  uVPAData::WRec* w;
  i32 k;
  i32 y0;
  i32 d;
  Bool exit_;
  void L(u8 c_, const rt::PStr<255>& t) {
    uptcgraph::SetColor(c_);
    uptcgraph::OutTextXY(uScreen::MX0, y0, t);
    y0 += 8;
  }
  void run() {
    k = number / 2 + 1;
    exit_ = (number & 1) != 0;
    if (k < 1 || k > uNuGame::v.NuWormN) {
      return;
    }
    y0 = 72;
    L(uptcgraph::White, rt::cat(rt::lit("Wormhole "), rt::sv(uNuGame::v.NuWorm[k].name)));
    if (rt::nn(w)->when >= uVPAData::v.turn) {
      L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("(scanned now)")));
    } else {
      L(uptcgraph::LightGray, rt::cat(rt::lit("("), rt::sv(uStrF::NStr(uVPAData::v.turn - rt::nn(w)->when)), rt::sv(uStrF::Proper(uVPAData::v.turn - rt::nn(w)->when, rt::PStr<20>(rt::lit(" turn")))), rt::lit(" ago)")));
    }
    y0 += 8;
    if (exit_) {
      L(uptcgraph::Yellow, rt::PStr<255>(rt::lit("Exit only")));
    } else if (uNuGame::NuWormTwoWay(k)) {
      L(uScreen::c.cWInfo, rt::PStr<255>(rt::lit("Entry (two-way)")));
    } else if (uNuGame::v.NuWorm[k].tx == 0 && uNuGame::v.NuWorm[k].ty == 0) {
      L(uScreen::c.cWInfo, rt::PStr<255>(rt::lit("Entry")));
    } else {
      L(uScreen::c.cWInfo, rt::PStr<255>(rt::lit("Entry (one-way)")));
    }
    if (exit_) {
      L(uScreen::c.cWInfo, rt::cat(rt::lit("From: ("), rt::sv(uStrF::NStr0(uNuGame::v.NuWorm[k].x)), rt::lit(","), rt::sv(uStrF::NStr0(uNuGame::v.NuWorm[k].y)), rt::lit(")")));
    } else if (uNuGame::v.NuWorm[k].tx == 0 && uNuGame::v.NuWorm[k].ty == 0) {
      L(uScreen::c.cWInfo, rt::PStr<255>(rt::lit("To: not known")));
    } else {
      L(uScreen::c.cWInfo, rt::cat(rt::lit("To: ("), rt::sv(uStrF::NStr0(uNuGame::v.NuWorm[k].tx)), rt::lit(","), rt::sv(uStrF::NStr0(uNuGame::v.NuWorm[k].ty)), rt::lit(")")));
    }
    if (uNuGame::v.NuWorm[k].tx != 0 || uNuGame::v.NuWorm[k].ty != 0) {
      d = rt::round_((double)rt::sqrt_(rt::fsqr(1.0f * (float)uNuGame::v.NuWorm[k].tx - (float)uNuGame::v.NuWorm[k].x) + rt::fsqr(1.0f * (float)uNuGame::v.NuWorm[k].ty - (float)uNuGame::v.NuWorm[k].y)));
      L(uScreen::c.cWInfo, rt::cat(rt::lit("Length: "), rt::sv(uStrF::NStr0(d)), rt::lit(" LY")));
    }
    y0 += 8;
    L(uScreen::c.cWInfo, rt::cat(rt::lit("Stability: "), rt::sv(uStrF::NStr0(uNuGame::v.NuWorm[k].stab))));
    if (uNuGame::v.NuWorm[k].stab >= 96) {
      L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Highly stable")));
    } else if (uNuGame::v.NuWorm[k].stab >= 46) {
      L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Moderately stable")));
    } else {
      L(uptcgraph::LightRed, rt::PStr<255>(rt::lit("Unstable")));
    }
    if (uNuGame::v.NuWorm[k].stab < 100) {
      L(uAuxF::IIF(uNuGame::v.NuWorm[k].stab <= 45, uptcgraph::LightRed, uptcgraph::LightGray), rt::cat(rt::lit("Damage risk: "), rt::sv(uStrF::NStr0(100 - (i64)uNuGame::v.NuWorm[k].stab)), rt::lit("%")));
    }
    if (!exit_) {
      y0 += 8;
      L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Mission 24 at the")));
      L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("entry; shields are")));
      L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("down afterwards")));
    }
  }
};
void NuWormInfo(i16 number, uVPAData::WRec* w) {
  NuWormInfo_F f_{number, w};
  f_.run();
}

void WormInfo() {
  uVPAData::WRec* w;
  uVPAData::WRec* ww;
  u16 number;
  i32 wlength;
  i16 x_;
  i16 y_;
  i32 dx_;
  i32 dy_;
  uScreen::ClearInfo();
  if (uVPAData::c.ltype != uVPAData::LockW) {
    return;
  }
  number = uVPAData::c.lock & uVPAData::LockLo;
  if (number < 0 || number > 199) {
    return;
  }
  w = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->worm[number];
  if (uVPAData::v.Addon.NU && uNuGame::v.NuHasWorm && w != nullptr) {
    // 4.1.14
    uVPA2::NuWormInfo(number, w);
    uVPA2::ObjList();
    return;
  }
  if (w != nullptr) {
    {
      auto& w87 = (*rt::nn(w));
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(uScreen::MX0, 72, rt::cat(rt::lit("Wormhole "), rt::sv(uStrF::NStr0(number))));
      uptcgraph::SetColor(uptcgraph::LightGray);
      if (w87.when == uVPAData::v.turn) {
        uptcgraph::OutTextXY(uScreen::MX0, 80, rt::PStr<255>(rt::lit("(now)")));
      } else {
        uptcgraph::OutTextXY(uScreen::MX0, 80, rt::cat(rt::lit("("), rt::sv(uStrF::NStr(uVPAData::v.turn - w87.when)), rt::sv(uStrF::Proper(uVPAData::v.turn - w87.when, rt::PStr<20>(rt::lit(" turn")))), rt::lit(" ago)")));
      }
      uptcgraph::SetColor(uScreen::c.cWInfo);
      uptcgraph::OutTextXY(uScreen::MX0, 96, rt::cat(rt::lit("Center:("), rt::sv(uStrF::NStr0(w87.x)), rt::lit(","), rt::sv(uStrF::NStr0(w87.y)), rt::lit(")")));
      uptcgraph::OutTextXY(uScreen::MX0, 104, rt::cat(rt::lit("Mass  : "), rt::sv(uStrF::NStr0(w87.mass))));
      uptcgraph::OutTextXY(uScreen::MX0, 112, rt::cat(rt::lit("Radius: "), rt::sv(uStrF::NStr0(rt::round_(rt::exp_(rt::ln_((double)w87.mass) * (double)uVPAData::c.WormPower / 100.0) / 2.0)))));
      if (w87.when == uVPAData::c.today && uVPAData::v.turn == uVPAData::c.today && uUtilExt::v.WormBidir[number] >= 0) {
        // 4.1.73: A3 - UTIL.DAT 14
        uptcgraph::OutTextXY(uScreen::MX0, 120, uUtilExt::StrIf(uUtilExt::v.WormBidir[number] == 1, rt::PStr<255>(rt::lit("Bidirectional")), rt::PStr<255>(rt::lit("One-way"))));
      }
      if (uVPAData::c.PHOST) {
        uptcgraph::SetColor(uptcgraph::DarkGray);
        uptcgraph::OutTextXY(uScreen::MX0, 214, rt::PStr<255>(rt::lit("Ctrl-F1: details")));
        uptcgraph::SetColor(uScreen::c.cWInfo);
      }
      uptcgraph::OutTextXY(uScreen::SRX + 1 - (u8)uVPAData::c.Stability[w87.stable][0] * 8, 128, rt::PStr<255>(rt::sv(uVPAData::c.Stability[w87.stable])));
      if (uScreen::c.AltWormholes) {
        uptcgraph::OutTextXY(uScreen::SRX + 1 - (u8)uVPAData::c.Stability2[w87.stable][0] * 8, 136, rt::PStr<255>(rt::sv(uVPAData::c.Stability2[w87.stable])));
        uptcgraph::OutTextXY(uScreen::MX0, 152, rt::cat(rt::lit("Detect rad.: "), rt::sv(uStrF::NStr0(rt::round_(rt::exp_(rt::ln_((double)w87.mass) / 3.0) * 10.0)))));
        ww = nullptr;
        if (number % 2 == 1 && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->worm[number - 1] != nullptr) {
          ww = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->worm[number - 1];
        }
        if (number % 2 == 0 && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->worm[number + 1] != nullptr) {
          ww = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->worm[number + 1];
        }
        if (ww != nullptr) {
          x_ = rt::nn(ww)->x;
          y_ = rt::nn(ww)->y;
          dx_ = rt::abs64(w87.x - x_);
          dy_ = rt::abs64(w87.y - y_);
          if (dx_ > uScreen::c.MapSize / 2) {
            dx_ -= uScreen::c.MapSize;
          }
          if (dy_ > uScreen::c.MapSize / 2) {
            dy_ -= uScreen::c.MapSize;
          }
          wlength = rt::round_(rt::sqrt_((double)((i64)dx_ * dx_ + (i64)dy_ * dy_)));
          uptcgraph::OutTextXY(uScreen::MX0, 168, rt::cat(rt::lit("Length: "), rt::sv(uStrF::NStr0(wlength))));
          if (uVPAData::c.PHOST) {
            uptcgraph::OutTextXY(uScreen::MX0, 176, rt::PStr<255>(rt::lit("Equivalent of")));
            uptcgraph::OutTextXY(uScreen::MX0, 184, rt::cat(rt::sv(uStrF::NStr0(rt::round_(rt::fdiv((double)wlength, (double)uVPAData::c.WrmTravelDistDivisor)))), rt::lit(" LY with warp "), rt::sv(uStrF::NStr0(uVPAData::c.WrmTravelWarpSpeed))));
          }
        }
        if (uVPAData::c.PHOST) {
          if (uVPAData::c.WrmTravelCloaked) {
            uptcgraph::OutTextXY(uScreen::MX0, 198, rt::PStr<255>(rt::lit("Ship will cloak")));
          } else {
            uptcgraph::OutTextXY(uScreen::MX0, 198, rt::PStr<255>(rt::lit("Ship will decloak")));
          }
        }
      }
    }
  }
  uVPA2::ObjList();
}

// 4.1.1: info panel of a stellar object
struct StellarInfo_F {
  i16 n;
  i16 y0;
  i16 k;
  i16 v_;
  i16 xx;
  i16 yy;
  void L(u8 c_, const rt::PStr<255>& t) {
    uptcgraph::SetColor(c_);
    uptcgraph::OutTextXY(uScreen::MX0, y0, t);
    y0 += 8;
  }
  void run() {
    uScreen::ClearInfo();
    if (uVPAData::c.ltype != uVPAData::LockX) {
      return;
    }
    n = uVPAData::c.lock & uVPAData::LockLo;
    if (n < 1 || n > uNuGame::v.NuStN) {
      return;
    }
    y0 = 72;
    {
      auto& w88 = uNuGame::v.NuSt[n];
      L(uptcgraph::White, rt::PStr<255>(rt::sv(w88.name)));
      switch (w88.kind) {
      case uNuGame::stStar: {
        if (uNuGame::NuNeutronStar(n)) {
          L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Neutron star cluster")));
        } else {
          L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Star cluster")));
        }
        y0 += 8;
        L(uScreen::c.cUInfo, rt::cat(rt::lit("Center:("), rt::sv(uStrF::NStr0(w88.x)), rt::lit(","), rt::sv(uStrF::NStr0(w88.y)), rt::lit(")")));
        L(uScreen::c.cUInfo, rt::cat(rt::lit("Core   : "), rt::sv(uStrF::NStr0(w88.r1)), rt::lit(" LY")));
        L(uScreen::c.cUInfo, rt::cat(rt::lit("Halo   : "), rt::sv(uStrF::NStr0(w88.r2)), rt::lit(" LY")));
        L(uScreen::c.cUInfo, rt::cat(rt::lit("Temp   : "), rt::sv(uStrF::NStr0(w88.b))));
        L(uScreen::c.cUInfo, rt::cat(rt::lit("Mass   : "), rt::sv(uStrF::NStr0(w88.a))));
        y0 += 8;
        if (!uNuGame::NuNeutronStar(n)) {
          if (w88.a > 0) {
            k = rt::trunc_((double)w88.b / 100.0 * (1.0 - rt::fdiv((double)w88.r1, rt::sqrt_((double)w88.a)))) + 1;
          } else {
            k = 0;
          }
          L(uptcgraph::Yellow, rt::PStr<255>(rt::lit("Radiation at core:")));
          L(uptcgraph::Yellow, rt::cat(rt::lit(" up to "), rt::sv(uStrF::NStr0(k))));
          L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("kills crew+clans")));
          L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("(cloaked: half)")));
          y0 += 8;
        } else {                                             // 1.0.22: help.planets.nu/neutron-star-clusters, no formula there
          L(uptcgraph::LightGreen, rt::PStr<255>(rt::lit("Start in the halo:")));
          L(uptcgraph::LightGray, rt::PStr<255>(rt::lit(" way up to 30% longer")));
          L(uptcgraph::LightGreen, rt::PStr<255>(rt::lit("Own planet in it:")));
          L(uptcgraph::LightGray, rt::PStr<255>(rt::lit(" shields +50%")));
          L(uptcgraph::LightGray, rt::PStr<255>(rt::lit(" builds 1 PP cheaper")));
          L(uptcgraph::Yellow, rt::PStr<255>(rt::lit("With nebula: damage")));
          y0 += 8;
        }
        L(uptcgraph::LightRed, rt::PStr<255>(rt::lit("Core: ship is lost")));
        L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("No mines <10 LY")));
        break;
      }
      case uNuGame::stNebula: {
        L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Nebula")));
        y0 += 8;
        L(uScreen::c.cUInfo, rt::cat(rt::lit("Center:("), rt::sv(uStrF::NStr0(w88.x)), rt::lit(","), rt::sv(uStrF::NStr0(w88.y)), rt::lit(")")));
        L(uScreen::c.cUInfo, rt::cat(rt::lit("Radius   : "), rt::sv(uStrF::NStr0(w88.r1)), rt::lit(" LY")));
        L(uScreen::c.cUInfo, rt::cat(rt::lit("Intensity: "), rt::sv(uStrF::NStr0(w88.a))));
        L(uScreen::c.cUInfo, rt::cat(rt::lit("Gas      : "), rt::sv(uStrF::NStr0(w88.b))));
        y0 += 8;
        k = uNuGame::NuNebulaIntensity(w88.x, w88.y);
        v_ = uNuGame::NuNebulaVisibility(k);
        L(uptcgraph::Yellow, rt::PStr<255>(rt::lit("In the centre:")));
        L(uptcgraph::Yellow, rt::cat(rt::lit(" density "), rt::sv(uStrF::NStr0(k))));
        L(uptcgraph::Yellow, rt::cat(rt::lit(" seen within "), rt::sv(uStrF::NStr0(v_)), rt::lit(" LY")));
        y0 += 8;
        L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Cloak fails")));
        L(uptcgraph::LightGray, rt::PStr<255>(rt::lit(" (not adv. cloak)")));
        L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Mines decay 3x")));
        L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("No ramscoop")));
        break;
      }
      case uNuGame::stBlackHole: {
        L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("Black hole")));
        y0 += 8;
        L(uScreen::c.cUInfo, rt::cat(rt::lit("Center:("), rt::sv(uStrF::NStr0(w88.x)), rt::lit(","), rt::sv(uStrF::NStr0(w88.y)), rt::lit(")")));
        L(uScreen::c.cUInfo, rt::cat(rt::lit("Core   : "), rt::sv(uStrF::NStr0(w88.r1)), rt::lit(" LY")));
        L(uScreen::c.cUInfo, rt::cat(rt::lit("9 bands: "), rt::sv(uStrF::NStr0(w88.a)), rt::lit(" LY each")));
        L(uScreen::c.cUInfo, rt::cat(rt::lit("Outer  : "), rt::sv(uStrF::NStr0(w88.r2)), rt::lit(" LY")));
        y0 += 8;
        L(uptcgraph::LightRed, rt::PStr<255>(rt::lit("Core: ship is lost")));
        L(uptcgraph::Yellow, rt::PStr<255>(rt::lit("Max warp at turn")));
        L(uptcgraph::Yellow, rt::PStr<255>(rt::lit("end (LY to centre)")));
        y0 += 8;
        for (rt::Up f153(k, 1, 9); f153.go; f153.next()) {
          // 4.1.10
          L(uptcgraph::LightGray, rt::cat(rt::lit("Warp "), rt::sv(uStrF::NStr0(k)), rt::lit(" to "), rt::sv(uStrF::NStr0(w88.r1 + (i64)k * w88.a)), rt::lit(" LY")));
        }
        L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("faster = lost")));
        y0 += 8;
        L(uptcgraph::Yellow, rt::PStr<255>(rt::lit("Mine fields and ion storms")));      // 1.0.30
        L(uptcgraph::Yellow, rt::PStr<255>(rt::lit("nearby drift towards it")));
        break;
      }
      case uNuGame::stDebris: {
        // 4.1.10
        L(uScreen::c.cUInfo, rt::cat(rt::lit("Radius: "), rt::sv(uStrF::NStr0(w88.r1)), rt::lit(" LY")));
        // 4.1.13: short form
        if (w88.a >= 1 && w88.a <= uVPACC::NUM_PLANETS) {
          L(uScreen::c.cUInfo, rt::cat(rt::lit("around planet "), rt::sv(uStrF::NStr0(w88.a))));
        }
        y0 += 8;
        L(uptcgraph::LightRed, rt::PStr<255>(rt::lit("Hulls >=200 kt and")));
        L(uptcgraph::LightRed, rt::PStr<255>(rt::lit("big freighters die")));
        L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("No mine fields")));
        L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("No warp wells")));
        L(uptcgraph::LightGray, rt::PStr<255>(rt::lit("No growth")));
        break;
      }
      }
    }
  }
};
void StellarInfo() {
  StellarInfo_F f_{};
  f_.run();
}

void UFOInfo() {
  uVPAData::URec* u;
  u16 number;
  uScreen::ClearInfo();
  if (uVPAData::c.ltype != uVPAData::LockU) {
    return;
  }
  number = uVPAData::c.lock & uVPAData::LockLo;
  if (number < 1 || number > 100) {
    return;
  }
  u = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ufo[number];
  if (u != nullptr) {
    {
      auto& w89 = (*rt::nn(u));
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(uScreen::MX0, 72, rt::PStr<255>(rt::sv(rt::nn(u)->name)));
      uptcgraph::SetColor(uptcgraph::LightGray);
      if (w89.when == uVPAData::v.turn) {
        uptcgraph::OutTextXY(uScreen::MX0, 80, rt::PStr<255>(rt::lit("(now)")));
      } else {
        uptcgraph::OutTextXY(uScreen::MX0, 80, rt::cat(rt::lit("("), rt::sv(uStrF::NStr(uVPAData::v.turn - w89.when)), rt::sv(uStrF::Proper(uVPAData::v.turn - w89.when, rt::PStr<20>(rt::lit(" turn")))), rt::lit(" ago)")));
      }
      uptcgraph::SetColor(uScreen::c.cUInfo);
      uptcgraph::OutTextXY(uScreen::MX0, 96, rt::cat(rt::lit("Center:("), rt::sv(uStrF::NStr0(w89.x)), rt::lit(","), rt::sv(uStrF::NStr0(w89.y)), rt::lit(")")));
      uptcgraph::OutTextXY(uScreen::MX0, 104, rt::cat(rt::lit("Radius: "), rt::sv(uStrF::NStr0(w89.radius))));
      uptcgraph::OutTextXY(uScreen::MX0, 112, rt::PStr<255>(rt::lit("Visible for:")));
      uptcgraph::OutTextXY(uScreen::MX0, 120, rt::cat(rt::lit("ships at "), rt::sv(uStrF::NStr0(w89.rangeS)), rt::lit(" LY")));
      uptcgraph::OutTextXY(uScreen::MX0, 128, rt::cat(rt::lit("planets at "), rt::sv(uStrF::NStr0(w89.rangeP)), rt::lit(" LY")));
      if (w89.warp == 0) {
        uptcgraph::OutTextXY(uScreen::MX0, 144, rt::PStr<255>(rt::lit("Not moving")));
      } else {
        uptcgraph::OutTextXY(uScreen::MX0, 144, rt::cat(rt::lit("Heading: "), rt::sv(uStrF::NStr0(w89.heading))));
        uptcgraph::OutTextXY(uScreen::MX0, 152, rt::cat(rt::lit("Warp   : "), rt::sv(uStrF::NStr(w89.warp))));
      }
      if (uStrF::RLen(rt::PStr<255>(rt::sv(w89.info[1]))) + uStrF::RLen(rt::PStr<255>(rt::sv(w89.info[2]))) > 0) {
        uptcgraph::OutTextXY(uScreen::MX0, 168, rt::PStr<255>(rt::lit("Information:")));
        uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
        uptcgraph::Line(uScreen::MX0, 177, uScreen::MX0 + 96 - 3, 177);
        uptcgraph::OutTextXY(uScreen::MX0, 180, rt::PStr<255>(rt::sv(w89.info[1])));
        uptcgraph::OutTextXY(uScreen::MX0, 188, rt::PStr<255>(rt::sv(w89.info[2])));
      }
    }
  }
  uVPA2::ObjList();
}

void MarkInfo() {
  u16 number;
  uVPAData::MapMark a;
  uScreen::ClearInfo();
  if (uVPAData::c.ltype != uVPAData::LockA) {
    return;
  }
  number = uVPAData::c.lock & uVPAData::LockLo;
  if (number == 0) {
    return;
  }
  a = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mark))[number];
  uVPA2::DrawMark(uScreen::MX0 + 4, 84 + uVPA2::MarkOffsetY(a.mtype), a.color, a.mtype);
  uptcgraph::SetColor(uptcgraph::White);
  uptcgraph::OutTextXY(uScreen::MX0 + 18, 80, rt::PStr<255>(rt::lit("marker")));
  if (a.bind > 0) {
    uptcgraph::OutTextXY(uScreen::SRX + 1 - 24, 80, rt::PStr<255>(rt::lit("F3")));
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(uScreen::SRX + 1 - 32, 80, rt::PStr<255>(rt::lit("<  >")));
  }
  uptcgraph::SetColor(uptcgraph::LightGray);
  if (a.mtype == uVPAData::mrkRCircle) {
    uptcgraph::OutTextXY(uScreen::MX0, 104, rt::cat(rt::lit("Radius: "), rt::sv(uStrF::NStr0(a.radius))));
  } else if (rt::in(a.mtype, {{uVPAData::mrkLine,uVPAData::mrkLine}, {uVPAData::mrkDLine,uVPAData::mrkDLine}})) {
  } else {
    uptcgraph::OutTextXY(uScreen::MX0, 104, rt::PStr<255>(rt::lit("Text:")));
    uptcgraph::SetColor(a.color);
    uptcgraph::OutTextXY(uScreen::MX0, 116, rt::PStr<255>(rt::sv(uVPAData::GetMarkText(number))));
    uptcgraph::SetColor(uptcgraph::LightGray);
    if (a.bind >= 0) {                                      // 1.0.51: what the messages say; an own text stands above it
      i16 y = a.text != 0 ? 184 : 116;
      const size_t wide = (size_t)((uScreen::SRX + 1 - uScreen::MX0) / 8);
      for (std::string t : uMessages::MarkSays(number)) {
        while (!t.empty() && y < 340) {
          size_t n = t.size();
          if (n > wide) {
            n = t.rfind(' ', wide);
            n = n == std::string::npos || n == 0 ? wide : n;
          }
          uptcgraph::OutTextXY(uScreen::MX0, y, rt::PStr<255>(rt::SV(t.data(), (i32)n)));
          t.erase(0, n < t.size() && t[n] == ' ' ? n + 1 : n);
          y += 10;
        }
        y += 4;
      }
    }
    if (a.text != 0) {
      uptcgraph::OutTextXY(uScreen::MX0, 136, rt::PStr<255>(rt::lit("Alignment:")));
      uVPA2::DrawMark(uScreen::MX0 + 40 - 1, 160 + uVPA2::MarkOffsetY(a.mtype), a.color, a.mtype);
      uptcgraph::SetColor(a.color);
      uptcgraph::SetTextJustify(a.xalg, a.yalg & 3);
      uptcgraph::OutTextXY(uScreen::MX0 + 40 - 1 + (1 - a.xalg) * 4, 160 + ((a.yalg & 3) - 1) * 4, rt::PStr<255>(rt::lit("text")));
      uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
      uptcgraph::SetColor(uptcgraph::LightGray);
    }
  }
  if (a.bind < 0) {
    uptcgraph::OutTextXY(uScreen::MX0, 184, rt::cat(rt::lit("Bound to ship "), rt::sv(uStrF::NStr(-a.bind))));
  }
  if (uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today && uVPAData::c.distlock == 0) {
    uptcgraph::SetColor(uptcgraph::White);
    if (a.mtype == uVPAData::mrkRCircle) {
      uptcgraph::OutTextXY(uScreen::MX0, 104, rt::PStr<255>(rt::lit("R")));
    } else if (rt::in(a.mtype, {{uVPAData::mrkLine,uVPAData::mrkLine}, {uVPAData::mrkDLine,uVPAData::mrkDLine}})) {
    } else {
      uptcgraph::OutTextXY(uScreen::MX0, 104, rt::PStr<255>(rt::lit("T")));
      if (a.text != 0) {
        uptcgraph::OutTextXY(uScreen::MX0, 136, rt::PStr<255>(rt::lit("A")));
      }
    }
  }
  uVPA2::ObjList();
}

void ObjInfo(i16 k) {
  uVPAData::SRec* h;
  uVPAData::MRec* m;
  uVPAData::IRec* ii;
  uVPAData::WRec* w;
  uVPAData::URec* u;
  uVPAData::MapMark a;
  if (uVPAData::c.DSdrawn) {
    uVPA2::DrawPath();
  }
  if (uVPAData::c.SRdrawn) {
    uVPA2::DrawShipRange();
  }
  if (uVPA3::c.DWdrawn) {
    uVPA3::DrawWarpCircles();
  }
  uVPAData::v.lship = nullptr;
  uVPAData::v.lbase = nullptr;
  if (k <= 0) {
    k = uVPA2::v.ObjN;
  } else if (k > uVPA2::v.ObjN) {
    k = 1;
  }
  uVPA2::v.ObjL0 = (k - 1) / 10;
  if (k <= uVPA2::v.ShipN) {
    uVPAData::c.lock = uVPA2::GoToShipXYSorted(h, uScreen::v.lx, uScreen::v.ly, k) | uVPAData::LockS;
    uVPAData::c.ltype = uVPAData::LockS;
    uVPA2::ShipInfo();
  } else if (k <= uVPAData::v.MineN) {
    uVPAData::c.lock = uVPA2::GoToMinesXY(m, uScreen::v.lx, uScreen::v.ly, k - uVPA2::v.ShipN) | uVPAData::LockM;
    uVPAData::c.ltype = uVPAData::LockM;
    uVPA2::MineInfo();
  } else if (k <= uVPAData::v.IonN) {
    uVPAData::c.lock = uVPA2::GoToIonXY(ii, uScreen::v.lx, uScreen::v.ly, k - uVPAData::v.MineN) | uVPAData::LockI;
    uVPAData::c.ltype = uVPAData::LockI;
    uVPA2::IonInfo();
  } else if (k <= uVPAData::v.WormN) {
    uVPAData::c.lock = uVPA2::GoToWormXY(w, uScreen::v.lx, uScreen::v.ly, k - uVPAData::v.IonN) | uVPAData::LockW;
    uVPAData::c.ltype = uVPAData::LockW;
    uVPA2::WormInfo();
  } else if (k <= uVPAData::v.UfoN) {
    uVPAData::c.lock = uVPA2::GoToUfoXY(u, uScreen::v.lx, uScreen::v.ly, k - uVPAData::v.WormN) | uVPAData::LockW;
    uVPAData::c.ltype = uVPAData::LockU;
    uVPA2::UFOInfo();
  } else if (k <= uVPAData::v.MarkN) {
    uVPAData::c.lock = uVPA2::GoToMarkXY(a, uScreen::v.lx, uScreen::v.ly, k - uVPAData::v.UfoN) | uVPAData::LockA;
    uVPAData::c.ltype = uVPAData::LockA;
    uVPA2::MarkInfo();
  }
}

void MouseMove() {
  i16 sx;
  i16 sy;
  if (uVPAData::c.lock != 0) {
    uScreen::Abs2Scr(uScreen::v.lx, uScreen::v.ly, sx, sy);
    if (uVPAData::v.mEv0 == uMouse::EvMouseMove && uScreen::c.StickyMouse && rt::abs64(uMouse::v.MouseX - sx) <= uScreen::c.StickyMouseRange && rt::abs64(uMouse::v.MouseY - sy) <= uScreen::c.StickyMouseRange) {
      // 4.1.71
      uScreen::MoveMouseTo(sx, sy);
      return;
    }
    if (uVPAData::c.DSdrawn) {
      uVPA2::DrawPath();
    }
    if (uVPAData::c.SRdrawn) {
      uVPA2::DrawShipRange();
    }
    if (uVPA3::c.DWdrawn) {
      uVPA3::DrawWarpCircles();
    }
    uVPA3::DrawPlanetYnfos();
    uScreen::ClearInfo();
    uVPAData::c.lock = 0;
    uVPAData::c.ltype = 0;
    uVPAData::v.lship = nullptr;
    uVPAData::v.lplan = nullptr;
    uVPAData::v.lbase = nullptr;
    uVPA2::v.ObjN = 0;
    uVPA2::v.ShipN = 0;
    uVPA2::v.ObjL0 = 0;
    uVPAData::v.MineN = 0;
    uVPAData::v.IonN = 0;
    uVPAData::v.WormN = 0;
    uVPAData::v.UfoN = 0;
    uVPAData::v.MarkN = 0;
  }
  uScreen::c.glx = 0;
  uScreen::c.gly = 0;
  uScreen::WriteCoord();
  uVPA2::SecHover();
  // 4.1.66: layer B - the slice in the panel
  if (uVPA2::c.dline) {
    uVPA2::DrawDistLine();
  }
  if (uVPAData::c.distlock != 0) {
    uVPA2::LockDistTarget(uScreen::v.mmx, uScreen::v.mmy);
  }
}

void GetObjectCoord(i16 obj, i16& lx, i16& ly) {
  i16 nn;
  i16 otype;
  uVPAData::SRec* h;
  otype = obj & uVPAData::LockHi;
  nn = obj & uVPAData::LockLo;
  if (obj < 0) {
    lx = uVPA2::v.dlx;
    ly = uVPA2::v.dly;
  } else {
    {
      auto& w90 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      if (otype == uVPAData::LockA && nn > 0 && nn <= w90.nmark && (*rt::nn(w90.mark))[nn].mtype != uVPAData::mrkNone) {
        {
          auto& w91 = (*rt::nn(w90.mark))[nn];
          lx = w91.x;
          ly = w91.y;
        }
      } else if (otype == uVPAData::LockM && w90.mines[nn] != nullptr) {
        {
          auto& w92 = (*rt::nn(w90.mines[nn]));
          lx = w92.x;
          ly = w92.y;
        }
      } else if (otype == uVPAData::LockI && w90.ion[nn] != nullptr) {
        {
          auto& w93 = (*rt::nn(w90.ion[nn]));
          lx = w93.x;
          ly = w93.y;
        }
      } else if (otype == uVPAData::LockW && w90.worm[nn] != nullptr) {
        {
          auto& w94 = (*rt::nn(w90.worm[nn]));
          lx = w94.x;
          ly = w94.y;
        }
      } else if (otype == uVPAData::LockU && w90.ufo[nn] != nullptr) {
        {
          auto& w95 = (*rt::nn(w90.ufo[nn]));
          lx = w95.x;
          ly = w95.y;
        }
      } else if (otype == uVPAData::LockX && nn >= 1 && nn <= uNuGame::v.NuStN) {
        // 4.1.1
        lx = uNuGame::v.NuSt[nn].x;
        ly = uNuGame::v.NuSt[nn].y;
      } else {
        // additional check for invalid planet-numbers has fixed two broken vpa.db
        if (otype == uVPAData::LockP && nn <= uVPACC::NUM_PLANETS) {
          lx = w90.xyplan[nn][1];
          ly = w90.xyplan[nn][2];
        } else if (otype == uVPAData::LockS && w90.ship[nn] != nullptr) {
          h = w90.ship[nn];
          if (h != nullptr) {
            lx = rt::nn(h)->x;
            ly = rt::nn(h)->y;
          }
        } else {
          lx = -1;
        }
      }
    }
  }
}

void MouseLtPress() {
  i16 mx;
  i16 my;
  if (uVPAData::c.DSdrawn) {
    uVPA2::DrawPath();
  }
  if (uVPAData::c.SRdrawn) {
    uVPA2::DrawShipRange();
  }
  if (uVPA3::c.DWdrawn) {
    uVPA3::DrawWarpCircles();
  }
  uVPA3::DrawPlanetYnfos();
  uScreen::Scr2Abs(uMouse::v.MouseX, uMouse::v.MouseY, uScreen::v.lx, uScreen::v.ly);
  if (uVPAData::c.force == 0) {
    uVPAData::c.lock = uVPA4::NearestObject(uScreen::v.lx, uScreen::v.ly);
  } else {
    uVPAData::c.lock = uVPAData::c.force;
    uVPAData::c.force = 0;
    uVPA2::GetObjectCoord(uVPAData::c.lock, mx, my);
    if (mx == -1) {
      uVPAData::c.lock = 0;
    } else {
      uScreen::v.lx = mx;
      uScreen::v.ly = my;
    }
  }
  uVPAData::c.ltype = uVPAData::c.lock & uVPAData::LockHi;
  if (uVPAData::c.lock > 0) {
    uVPAData::v.ShipSortTableLock = true;
    uVPA2::InitObjList();
    switch (uVPAData::c.ltype) {
    case uVPAData::LockA: {
      uVPA2::MarkInfo();
      break;
    }
    case uVPAData::LockM: {
      uVPA2::MineInfo();
      break;
    }
    case uVPAData::LockI: {
      uVPA2::IonInfo();
      break;
    }
    case uVPAData::LockW: {
      uVPA2::WormInfo();
      break;
    }
    case uVPAData::LockU: {
      uVPA2::UFOInfo();
      break;
    }
    case uVPAData::LockX: {
      uVPA2::StellarInfo();
      break;
    }
    // 4.1.1
    case uVPAData::LockP: {
      if (uVPAData::v.lbase != nullptr) {
        uVPA4::BaseInfo();
      } else {
        uVPA4::PlanetInfo();
      }
      break;
    }
    case uVPAData::LockS: {
      uVPA2::ShipInfo();
      break;
    }
    default: {
      {
        uVPAData::c.lock = 0;
        uVPAData::c.ltype = 0;
      }
      break;
    }
    }
    uVPAData::v.ShipSortTableLock = false;
  }
  if (uVPAData::c.ltype != uVPAData::LockS) {
    uVPAData::v.lship = nullptr;
  }
  if (uVPAData::c.ltype != uVPAData::LockP) {
    uVPAData::v.lplan = nullptr;
  }
  if (uVPAData::v.Addon.NU && uNuGame::c.NuShowK) {
    // 4.1.6
    mx = 0;
    if (uVPAData::c.ltype == uVPAData::LockX && (uVPAData::c.lock & uVPAData::LockLo) >= 1 && (uVPAData::c.lock & uVPAData::LockLo) <= uNuGame::v.NuStN) {
      if (uNuGame::v.NuSt[uVPAData::c.lock & uVPAData::LockLo].kind == uNuGame::stNebula) {
        mx = uVPAData::c.lock & uVPAData::LockLo;
      }
    }
    if (mx != uVPA2::pc.NuNebOn) {
      uVPA2::DrawMap(uAuxF::Yes);
    }
  }
  uVPA2::CenterMap(uScreen::v.lx, uScreen::v.ly, uAuxF::No);
  if (uVPA2::c.dline) {
    uVPA2::DrawDistLine();
  }
  if (uVPAData::c.distlock != 0) {
    uVPA2::LockDistTarget(uScreen::v.lx, uScreen::v.ly);
  }
  if (!uVPA3::c.DWdrawn) {
    uVPA3::DrawWarpCircles();
  }
  uVPA3::DrawPlanetYnfos();
  uScreen::Abs2Scr(uScreen::v.lx, uScreen::v.ly, mx, my);
  uScreen::MoveMouseTo(mx, my);
  uScreen::WriteCoord();
  if (uScreen::c.mEvent != uMouse::EvLtPress) {
    uScreen::c.mEvent = 0;
  }
  if (uScreen::c.showF && uVPAData::v.turn == uVPAData::c.today) {
    uBuilding::ShowForecast();
  }
}

void MouseRtPress() {
  Bool shift;
  i16 sx1;
  i16 sy1;
  i16 sx2;
  i16 sy2;
  i16 sr;
  i16 ss;
  i16 x00;
  i16 y00;
  Bool enterDM;
  shift = (uKeyboard::KbdFlags() & uKeyboard::KbdShft) != 0;
  if (((uVPAData::c.lock | uVPAData::c.distlock) == 0 && !shift) || uScreen::c.mEvent != 0) {
    if (uMouse::v.MouseX > uScreen::SMX / 4 && uMouse::v.MouseX < uScreen::SMX - uScreen::SMX / 4 && uMouse::v.MouseY > 119 && uMouse::v.MouseY < 360) {
      return;
    }
    if (!uScreen::c.MapWrap) {
      uScreen::Scr2Abs(0, 0, sx1, sy2);
      uScreen::Scr2Abs(uScreen::SMX, 479, sx2, sy1);
      sr = (sx2 - sx1) / 2;
    }
    ss = uAuxF::IIF(uScreen::c.mEvent != 0, uVPA2::pc.ScrollStep, 50);
    // 4.0a14: was 20
    x00 = uScreen::c.x0;
    y00 = uScreen::c.y0;
    if (uMouse::v.MouseX <= uScreen::SMX / 4 && (uScreen::c.MapWrap || sx1 > uScreen::c.MapX0 - sr)) {
      uScreen::c.x0 -= ss;
    }
    if (uMouse::v.MouseX >= uScreen::SMX - uScreen::SMX / 4 && (uScreen::c.MapWrap || sx2 < uScreen::c.MapY0 + sr)) {
      uScreen::c.x0 += ss;
    }
    if (uMouse::v.MouseY < 120 && (uScreen::c.MapWrap || sy2 < uScreen::c.MapY0 + sr)) {
      uScreen::c.y0 -= ss;
    }
    if (uMouse::v.MouseY > 359 && (uScreen::c.MapWrap || sy1 > uScreen::c.MapX0 - sr)) {
      uScreen::c.y0 += ss;
    }
    if (uScreen::c.MapWrap) {
      if (uScreen::c.x0 > uScreen::c.MapSSize) {
        uScreen::c.x0 -= uScreen::c.MapSSize;
      }
      if (uScreen::c.x0 < -uScreen::c.MapSSize) {
        uScreen::c.x0 += uScreen::c.MapSSize * 2;
      }
      if (uScreen::c.y0 > uScreen::c.MapSSize) {
        uScreen::c.y0 -= uScreen::c.MapSSize;
      }
      if (uScreen::c.y0 < -uScreen::c.MapSSize) {
        uScreen::c.y0 += uScreen::c.MapSSize * 2;
      }
    }
    if (uScreen::c.x0 == x00 && uScreen::c.y0 == y00) {
      uScreen::c.mEvent = 0;
    } else {
      uMouse::v.MouseX = uAuxF::Min(uAuxF::Max(uMouse::v.MouseX, 1), uScreen::SMX - 1);
      uMouse::v.MouseY = uAuxF::Min(uAuxF::Max(uMouse::v.MouseY, 1), 478);
      uVPA2::DrawMap(uAuxF::Yes);
      uVPA2::MouseMove();
    }
  } else {
    enterDM = uAuxF::No;
    if (shift) {
      if (uVPA2::c.dline) {
        uVPA2::DrawDistLine();
      }
      if (uVPAData::c.distlock != 0) {
        uVPA2::DrawDistLock();
      }
      uVPAData::c.distlock = -1;
      uScreen::Scr2Abs(uMouse::v.MouseX, uMouse::v.MouseY, uVPA2::v.dlx, uVPA2::v.dly);
    } else {
      if (uVPA2::c.dline) {
        uVPA2::DrawDistLine();
      }
      if (uVPAData::c.lock == 0 || uVPAData::c.distlock == uVPAData::c.lock) {
        uVPA2::DrawDistLock();
        uVPAData::c.force = uVPAData::c.distlock;
        uScreen::c.ForceKey = 13;
        uVPAData::c.distlock = 0;
      } else {
        if (uVPAData::c.distlock != 0) {
          uVPA2::DrawDistLock();
        }
        uVPAData::c.distlock = uVPAData::c.lock;
        uVPA2::v.dlx = uScreen::v.lx;
        uVPA2::v.dly = uScreen::v.ly;
        uVPA2::DrawDistLock();
        enterDM = uAuxF::Yes;
      }
    }
    if (uVPAData::c.distlock == 0) {
      uScreen::Clear(uScreen::SMX + 4, uVPAData::c.dll - 1, uScreen::SRX, 479);
    } else {
      uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::ThickWidth);
      uptcgraph::SetColor(uptcgraph::DarkGray);
      uVPAData::c.dll = 468;
      if (uVPAData::c.distlock > 0 && (uVPAData::c.distlock & uVPAData::LockHi) == uVPAData::LockS) {
        uVPAData::v.dlship = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[uVPAData::c.distlock & uVPAData::LockLo]));
        if ((uVPAData::c.CloakFuelBurn == 0 || rt::in(uVPAData::v.dlship.mission, {{7,7}, {8,8}})) || (!uVPAData::IsShipFunc(uVPAData::v.dlship, uVPAData::hfCloak) && !uVPAData::IsShipFunc(uVPAData::v.dlship, uVPAData::hfAdvCloak))) {
          uVPAData::v.dlc = 2;
        } else if (uVPAData::ShipIsCloaking(uVPAData::v.dlship.owner, uVPAData::v.dlship.mission)) {
          uVPAData::v.dlc = 1;
        } else {
          uVPAData::v.dlc = 0;
        }
        uVPAData::v.dlf = 0;
        uVPAData::v.dlt = 0;
        {
          auto& w96 = uVPAData::v.dlship;
          if (w96.hull == -1) {
            w96.hull = 17;
          }
          // assume LSDF
          // if (El=-1) and (warp>0) then El:=warp;
          if (w96.El == -1) {
            if (w96.warp > 0) {
              w96.El = w96.warp;
            } else {
              w96.El = 9;
            }
          }
          // autoadjust speed if OptimizeFuel option is set
          if (w96.warp == 0 || uConfig::c.OptimizeFuel) {
            w96.warp = uVPAData::GetOptimalWarp(&uVPAData::v.dlship);
          }
          if (w96.fuel == -1 && w96.hull != -1 && w96.mass != -1) {
            w96.fuel = w96.mass - uVPAData::v.Hulls[w96.hull].mass;
          }
          if (w96.mission == -1 && w96.warp > 0 && w96.enemy >= 0) {
            ss = w96.warp * w96.warp;
            if (w96.hull != -1 && uVPAData::IsShipFunc(uVPAData::v.dlship, uVPAData::hfGravitonic)) {
              ss = ss * 2;
            }
            w96.wx = rt::round_(rt::sin_((double)w96.enemy * 3.141592653589793 / 180.0) * (double)ss);
            w96.wy = rt::round_(rt::cos_((double)w96.enemy * 3.141592653589793 / 180.0) * (double)ss);
            w96.mission = 0;
          }
          if (w96.mass != -1 && w96.hull != -1 && w96.El != -1 && w96.fuel != -1) {
            uVPAData::c.dll = 360;
          }
        }
      }
      uScreen::Clear(uScreen::SMX + 4, 350, uScreen::SRX, 479);
      uptcgraph::Line(uScreen::SMX + 3, uVPAData::c.dll, uScreen::SRX, uVPAData::c.dll);
    }
    if (enterDM && uVPAData::c.ltype == uVPAData::LockS) {
      // with TTurn^.data^.ship[lock and LockLo]^ do
      {
        auto& w97 = uVPAData::v.dlship;
        if (w97.mission != -1) {
          sx2 = w97.x + w97.wx;
          sy2 = w97.y + w97.wy;
          uVPA2::MouseMove();
          // changes dlship.wx and wy, sets glx=gly=0
          uScreen::c.glx = sx2;
          uScreen::c.gly = sy2;
          if (uScreen::c.MapWrap) {
            uScreen::WrapXY(uScreen::c.glx, uScreen::c.gly);
          }
          uVPA2::CenterMap(uScreen::c.glx, uScreen::c.gly, uAuxF::No);
          uScreen::Abs2Scr(uScreen::c.glx, uScreen::c.gly, sx1, sy1);
          uScreen::MoveMouseTo(sx1, sy1);
          uScreen::WriteCoord();
          uVPAData::c.forceDL = uAuxF::Yes;
          uVPA2::LockDistTarget(uScreen::c.glx, uScreen::c.gly);
        }
      }
    }
  }
}

struct SetMark_F {
  uVPAData::MarkType t;
  u8 c_;
  i16 dx;
  i16 dy;
  u16 ch;
  uVPAData::MapMark a;
  rt::PStr<4> s;
  u16 bind;
  static constexpr int MDX = 9;
  void DrawS(u8 c_) {
    i16 x;
    i16 y;
    x = uScreen::MX0 + MDX * (uVPA2::pc.mcolor0 - uptcgraph::Blue);
    y = 76 + (int)uVPA2::pc.mtype0 * 12;
    uptcgraph::SetColor(c_);
    uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
    uptcgraph::Rectangle(x, y, x + MDX - 1, y + 11);
  }
  void run() {
    if (uVPAData::v.turn != uVPAData::c.today) {
      return;
    }
    // MouseOff;
    // suspendmouse;
    uMouse::c.MouseDisabled = true;
    bind = uAuxF::IIF(uVPAData::c.ltype == uVPAData::LockS, uVPAData::c.lock & uVPAData::LockLo, 0);
    if (uVPAData::c.DSdrawn) {
      uVPA2::DrawPath();
    }
    if (uVPAData::c.SRdrawn) {
      uVPA2::DrawShipRange();
    }
    if (uVPAData::c.DSdrawn) {
      uVPA3::DrawWarpCircles();
    }
    uVPA3::DrawPlanetYnfos();
    uVPAData::c.lock = 0;
    uVPAData::c.ltype = 0;
    uVPAData::v.lship = nullptr;
    uVPAData::v.lplan = nullptr;
    uVPAData::v.lbase = nullptr;
    // ClearInfo;
    uScreen::Clear(uScreen::MX0 - 13, 70, uScreen::SRX, 479);
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(uScreen::MX0, 72, rt::PStr<255>(rt::lit("Choose marker type:")));
    if (bind != 0) {
      uptcgraph::OutTextXY(uScreen::MX0, 476, rt::PStr<255>(rt::lit("The marker will be")));
      uptcgraph::OutTextXY(uScreen::MX0, 484, rt::cat(rt::lit("bound to ship "), rt::sv(uStrF::NStr(bind))));
    }
    for (rt::Up f154(t, (uVPAData::MarkType)1, uVPAData::mrkSkull); f154.go; f154.next()) {
      dx = uVPA2::MarkOffsetX(t);
      dy = uVPA2::MarkOffsetY(t);
      // if t=mrkFlag) then begin dx:=-1; dy:=3 end
      // else begin dx:=0; dy:=0 end;
      for (rt::Up f155(c_, uptcgraph::Blue, uptcgraph::White); f155.go; f155.next()) {
        uVPA2::DrawMark(uScreen::MX0 + 4 + MDX * (c_ - uptcgraph::Blue) + dx, 82 + (int)t * 12 + dy, c_, t);
      }
    }
    do {
      DrawS(uptcgraph::White);
      ch = uKeyboard::ReadKey();
      DrawS(uptcgraph::Black);
      switch (ch) {
      case 19200: {
        --uVPA2::pc.mcolor0;
        if (uVPA2::pc.mcolor0 < uptcgraph::Blue) {
          uVPA2::pc.mcolor0 = uptcgraph::White;
        }
        break;
      }
      case 19712: {
        ++uVPA2::pc.mcolor0;
        if (uVPA2::pc.mcolor0 > uptcgraph::White) {
          uVPA2::pc.mcolor0 = uptcgraph::Blue;
        }
        break;
      }
      case 18432: {
        rt::inc(uVPA2::pc.mtype0, -1);
        if (uVPA2::pc.mtype0 == uVPAData::mrkNone) {
          uVPA2::pc.mtype0 = uVPAData::mrkSkull;
        }
        break;
      }
      case 20480: {
        rt::inc(uVPA2::pc.mtype0, 1);
        if (uVPA2::pc.mtype0 > uVPAData::mrkSkull) {
          uVPA2::pc.mtype0 = (uVPAData::MarkType)1;
        }
        break;
      }
      }
    } while (!(ch == 13 || ch == 27));
    // resumemouse;
    // MouseOff;
    if (ch == 13) {
      if (uScreen::c.MapWrap) {
        uScreen::WrapXY(uScreen::v.mmx, uScreen::v.mmy);
      }
      a.x = uScreen::v.mmx;
      a.y = uScreen::v.mmy;
      a.mtype = uVPA2::pc.mtype0;
      a.color = uVPA2::pc.mcolor0;
      a.bind = -bind;
      a.text = 0;
      if (uVPA2::pc.mtype0 == uVPAData::mrkRCircle) {
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(uScreen::MX0, 428, rt::PStr<255>(rt::lit("Radius (LY):")));
        uptcgraph::SetColor(uptcgraph::LightGray);
        uptcgraph::OutTextXY(uScreen::MX0 + 104, 428, rt::PStr<255>(rt::sv(uStrF::NStr0(uVPA2::c.radius0))));
        rt::sassign(s, rt::sv(uScreen::GetStr(uScreen::MX0 + 104, 428, 4)));
        if (uScreen::v.GetStrKey != 13) {
          a.mtype = uVPAData::mrkNone;
        } else {
          a.radius = uStrF::Value(rt::PStr<20>(rt::sv(s)));
          if (a.radius < 0 && uVPA2::c.radius0 == 0) {
            a.mtype = uVPAData::mrkNone;
          } else if (a.radius == 0) {
            a.radius = uVPA2::c.radius0;
          } else {
            uVPA2::c.radius0 = a.radius;
          }
        }
      } else if (rt::in(uVPA2::pc.mtype0, {{uVPAData::mrkLine,uVPAData::mrkLine}, {uVPAData::mrkDLine,uVPAData::mrkDLine}})) {
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::OutTextXY(uScreen::MX0, 428, rt::PStr<255>(rt::lit("Move cursor to the")));
        uptcgraph::OutTextXY(uScreen::MX0, 436, rt::PStr<255>(rt::lit("end point and use")));
        uptcgraph::OutTextXY(uScreen::MX0, 444, rt::PStr<255>(rt::lit("Ctrl-click or")));
        uptcgraph::OutTextXY(uScreen::MX0, 452, rt::PStr<255>(rt::lit("Ctrl-Enter")));
        if (!uVPA4::MouseGetTarget(uVPA2::pc.mcolor0, uAuxF::IIF(uVPA2::pc.mtype0 == uVPAData::mrkLine, uptcgraph::SolidLn, uptcgraph::DashedLn), uAuxF::Yes)) {
          a.mtype = uVPAData::mrkNone;
        } else {
          dx = uScreen::v.mmx;
          dy = uScreen::v.mmy;
          if (uScreen::c.MapWrap) {
            uScreen::WrapWayPoint(a.x, a.y, dx, dy);
          }
          a.dx = dx - a.x;
          a.dy = dy - a.y;
        }
      }
      if (a.mtype != uVPAData::mrkNone) {
        uVPAData::c.lock = uVPAData::CreateMark(a) | uVPAData::LockA;
        uVPAData::c.ltype = uVPAData::LockA;
        if ((uVPAData::c.lock & uVPAData::LockLo) == 0) {
          uScreen::ClearInfo();
          uptcgraph::SetColor(uptcgraph::LightRed);
          uptcgraph::OutTextXY(uScreen::MX0, 72, rt::PStr<255>(rt::lit("No more markers")));
          uptcgraph::OutTextXY(uScreen::MX0, 80, rt::PStr<255>(rt::lit("  available!")));
        } else {
          uVPAData::c.DataChg = uAuxF::Yes;
          uVPA2::DrawMap(uAuxF::No);
        }
      }
    }
    uScreen::Clear(uScreen::MX0 - 13, 70, uScreen::SRX, 479);
    if ((uVPAData::c.lock & uVPAData::LockLo) == 0) {
      uVPAData::c.lock = 0;
      uVPAData::c.ltype = 0;
    }
    // if lock=0 then begin ClearInfo; ObjList end
    if (uVPAData::c.lock == 0) {
      uVPA2::ObjList();
    } else {
      uScreen::v.lx = uScreen::v.mmx;
      uScreen::v.ly = uScreen::v.mmy;
      uVPA2::InitObjList();
      uVPA2::MarkInfo();
    }
    if (uVPAData::c.distlock != 0) {
      uptcgraph::SetColor(uptcgraph::DarkGray);
      uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::ThickWidth);
      uptcgraph::Line(uScreen::SMX + 3, uVPAData::c.dll, uScreen::SRX, uVPAData::c.dll);
      uVPAData::c.forceDL = uAuxF::Yes;
      uVPA2::LockDistTarget(uScreen::v.mmx, uScreen::v.mmy);
    }
    uMouse::c.MouseDisabled = false;
  }
};
void SetMark() {
  SetMark_F f_{};
  f_.run();
}

void ClearMark() {
  i16 i;
  i16 xx;
  i16 yy;
  rt::PStr<1> s;
  if (uVPAData::v.turn != uVPAData::c.today || uVPAData::c.ltype != uVPAData::LockA) {
    return;
  }
  i = uVPAData::c.lock & uVPAData::LockLo;
  {
    auto& w98 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mark))[i];
    if (w98.bind > 0) {
      return;
    }
    // MouseOff;
    uVPAData::EraseMark(i);
    uVPAData::c.DataChg = uAuxF::Yes;
    uVPA2::MouseMove();
  }
  uVPA2::DrawMap(uAuxF::Yes);
  uVPA2::InitObjList();
  uVPA2::ObjList();
}

void AssignMarkText() {
  rt::PStr<255> s0;
  rt::PStr<20> s;
  u16 number;
  if (uVPAData::v.turn != uVPAData::c.today || uVPAData::c.ltype != uVPAData::LockA) {
    return;
  }
  number = uVPAData::c.lock & uVPAData::LockLo;
  {
    auto& w99 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
    if (rt::in((*rt::nn(w99.mark))[number].mtype, {{uVPAData::mrkRCircle,uVPAData::mrkDLine}})) {
      return;
    }
    // MouseOff;
    uMouse::c.MouseDisabled = true;
    rt::sassign(s0, rt::sv(uVPAData::GetMarkText(number)));
    // Clear(MX0,116,SRX,116+7);
    rt::sassign(s, rt::sv(uScreen::GetStr(uScreen::MX0, 116, 20)));
    // MouseOff;
    if (uScreen::v.GetStrKey != 27 && rt::cmp(rt::sv(s), rt::sv(s0)) != 0) {
      if ((*rt::nn(w99.mark))[number].text == 0) {
        (*rt::nn(w99.mark))[number].xalg = uVPAData::v.MarkXAlg;
        (*rt::nn(w99.mark))[number].yalg = uVPAData::v.MarkYAlg;
      }
      (*rt::nn(w99.mark))[number].yalg &= 3;               // 1.0.36: a marker of the AI that is changed is an own one from now on
      uVPAData::SetMarkText(number, rt::as<rt::PStr<255>>(s));
      uVPA2::DrawMap(uAuxF::Yes);
      uVPA2::MarkInfo();
      uVPAData::c.DataChg = uAuxF::Yes;
    } else {
      uScreen::Clear(uScreen::MX0, 116, uScreen::SRX, 123);
      uptcgraph::SetColor((*rt::nn(w99.mark))[number].color);
      uptcgraph::OutTextXY(uScreen::MX0, 116, s0);
    }
    uMouse::c.MouseDisabled = false;
  }
}

struct MarkAlignment_F {
  u16 number;
  uVPAData::MapMark a;
  u8 xa;
  u8 ya;
  u16 ch;
  void DrawA(u8 c_) {
    uptcgraph::SetColor(c_);
    uptcgraph::SetTextJustify(xa, ya);
    uptcgraph::OutTextXY(uScreen::MX0 + 40 - 1 + (1 - xa) * 4, 160 + (ya - 1) * 4, rt::PStr<255>(rt::lit("text")));
    uptcgraph::SetTextJustify(uptcgraph::LeftText, uptcgraph::TopText);
  }
  void run() {
    if (uVPAData::v.turn != uVPAData::c.today || uVPAData::c.ltype != uVPAData::LockA) {
      return;
    }
    number = uVPAData::c.lock & uVPAData::LockLo;
    a = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mark))[number];
    if (rt::in(a.mtype, {{uVPAData::mrkRCircle,uVPAData::mrkDLine}})) {
      return;
    }
    if (a.text == 0) {
      return;
    }
    // MouseOff;
    uMouse::c.MouseDisabled = true;
    uptcgraph::SetColor(uptcgraph::Yellow);
    uptcgraph::OutTextXY(uScreen::SRX + 1 - 16, 148, rt::PStr<255>(rt::lit("\030")));
    uptcgraph::OutTextXY(uScreen::SRX + 1 - 24, 156, rt::PStr<255>(rt::lit("\033 \032")));
    uptcgraph::OutTextXY(uScreen::SRX + 1 - 16, 164, rt::PStr<255>(rt::lit("\031")));
    a.yalg &= 3;
    xa = a.xalg;
    ya = a.yalg;
    do {
      DrawA(a.color);
      ch = uKeyboard::ReadKey();
      DrawA(uptcgraph::Black);
      switch (ch) {
      case 19200: {
        ++xa;
        if (xa == 1 && ya == 1) {
          ++xa;
        }
        if (xa > 2) {
          xa = 0;
        }
        break;
      }
      case 19712: {
        --xa;
        if (xa == 1 && ya == 1) {
          --xa;
        }
        if (xa > 2) {
          xa = 2;
        }
        break;
      }
      case 18432: {
        --ya;
        if (xa == 1 && ya == 1) {
          --ya;
        }
        if (ya > 2) {
          ya = 2;
        }
        break;
      }
      case 20480: {
        ++ya;
        if (xa == 1 && ya == 1) {
          ++ya;
        }
        if (ya > 2) {
          ya = 0;
        }
        break;
      }
      }
    } while (!(ch == 13 || ch == 27));
    // MouseOff;
    if (ch == 27) {
      xa = a.xalg;
      ya = a.yalg;
    }
    uScreen::Clear(uScreen::SRX + 1 - 24, 148, uScreen::SRX, 171);
    DrawA(a.color);
    if (xa != a.xalg || ya != a.yalg) {
      {
        auto& w100 = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mark))[number];
        w100.xalg = xa;
        w100.yalg = ya;
        uVPAData::v.MarkXAlg = w100.xalg;
        uVPAData::v.MarkYAlg = w100.yalg;
        uVPAData::c.DataChg = uAuxF::Yes;
        uVPA2::DrawMap(uAuxF::Yes);
      }
    }
    uMouse::c.MouseDisabled = false;
  }
};
void MarkAlignment() {
  MarkAlignment_F f_{};
  f_.run();
}

void SetMarkRadius() {
  u16 number;
  uVPAData::MapMark a;
  rt::PStr<4> s;
  if (uVPAData::v.turn != uVPAData::c.today || uVPAData::c.ltype != uVPAData::LockA) {
    return;
  }
  number = uVPAData::c.lock & uVPAData::LockLo;
  a = (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mark))[number];
  if (a.mtype != uVPAData::mrkRCircle) {
    return;
  }
  // MouseOff;
  uMouse::c.MouseDisabled = true;
  // Clear(MX0+8*8,104,SRX,104+7);
  rt::sassign(s, rt::sv(uScreen::GetStr(uScreen::MX0 + 64, 104, 4)));
  // MouseOff;
  if (uScreen::v.GetStrKey == 13) {
    a.radius = uStrF::Value(rt::PStr<20>(rt::sv(s)));
    if (a.radius > 0 || uVPA2::c.radius0 > 0) {
      if (a.radius > 0) {
        uVPA2::c.radius0 = a.radius;
      } else {
        a.radius = uVPA2::c.radius0;
      }
      (*rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->mark))[number].radius = a.radius;
      uVPAData::c.DataChg = uAuxF::Yes;
      uVPA2::DrawMap(uAuxF::Yes);
    }
  }
  uVPA2::MarkInfo();
  uMouse::c.MouseDisabled = false;
}

// procedure NextPoint;
// var   h       : sptr;
// d,dd    : int;
// mx,my   : int;
// begin
// if ((dlx=mmx) and (dly=mmy)) or (dlw=0) then Exit;
// mx:=mmx; my:=mmy;
// if MapWrap then WrapWayPoint(dlx,dly,mx,my);
// if (dlx=mx) and (dly=my) then Exit;
// h:=TTurn^.data^.ship[Abs(distlock) and LockLo];
// if (h=nil) or (h^.warp=-1) then Exit;
// dd:=Trunc(Sqrt(Distance2(dlx,dly,mx,my)));
// d:=dlw*dlw;
// if IsShipFunc(h^,hfGravitonic) then d:=d*2;
// DrawDistLine;
// DrawDistLock;
// if dd<=d then
// begin dlx:=mx; dly:=my end
// else begin
// dlx:=dlx+Round((mx-dlx)/dd*d);
// dly:=dly+Round((my-dly)/dd*d);
// end;
// if MapWrap then WrapXY(dlx,dly);
// if distlock>0 then begin dlf:=0; dlt:=0 end;
// inc(dlf,dlf0); inc(dlt);
// distlock:=-Abs(distlock);
// if Gravity and (dlw>1) then
// begin
// Location(dlx,dly);
// if LocationPlanet<>0 then
// begin
// dlx:=LocationX;
// dly:=LocationY;
// force:=LocationPlanet or LockP;
// ForceKey:=13;
// Exit;
// end;
// end;
// LockDistTarget(mmx,mmy);
// end;
void NextPoint() {
  i16 mx;
  i16 my;
  i16 f0;
  if ((uVPA2::v.dlx == uScreen::v.mmx && uVPA2::v.dly == uScreen::v.mmy) || uVPAData::v.dlship.warp < 1) {
    return;
  }
  mx = uScreen::v.mmx;
  my = uScreen::v.mmy;
  if (uScreen::c.MapWrap) {
    uScreen::WrapWayPoint(uVPA2::v.dlx, uVPA2::v.dly, mx, my);
  }
  if (uVPA2::v.dlx == mx && uVPA2::v.dly == my) {
    return;
  }
  uVPA2::DrawDistLine();
  uVPA2::DrawDistLock();
  uVPAData::v.dlship.wx = mx - uVPA2::v.dlx;
  uVPAData::v.dlship.wy = my - uVPA2::v.dly;
  f0 = uVPAData::v.dlship.fuel;
  uVPAData::CalcMove(uVPAData::v.dlship, uVPAData::StdTowPtr(uVPAData::v.dlship), uAuxF::Yes);
  if (uScreen::c.MapWrap) {
    uScreen::WrapXY(uVPAData::v.dlship.x, uVPAData::v.dlship.y);
  }
  uVPA2::v.dlx = uVPAData::v.dlship.x;
  uVPA2::v.dly = uVPAData::v.dlship.y;
  uVPAData::v.dlf += f0 - uVPAData::v.dlship.fuel;
  ++uVPAData::v.dlt;
  uVPAData::c.distlock = -rt::abs32(uVPAData::c.distlock);
  uVPAData::v.LocationPlanet = uVPAData::PSearchXY(uVPA2::v.dlx, uVPA2::v.dly);
  if (uVPAData::v.LocationPlanet != 0) {
    // CalcMove calls Location()
    uVPAData::c.force = uVPAData::v.LocationPlanet | uVPAData::LockP;
    uScreen::c.ForceKey = 13;
    return;
  }
  uVPA2::LockDistTarget(uScreen::v.mmx, uScreen::v.mmy);
}

struct AlignWayPoint_F {
  uVPAData::SRec* h;
  u16 number;
  i16 px;
  i16 py;
  i16 dx;
  i16 dy;
  i32 dl;
  Bool nomore;
  Bool Check() {
    i16 x;
    i16 y;
    i32 d;
    Bool Check_r;
    Check_r = uAuxF::No;
    x = uScreen::c.glx + dx;
    y = uScreen::c.gly + dy;
    d = uVPAData::Distance2(uVPA2::v.dlx, uVPA2::v.dly, x, y);
    if (d >= dl) {
      return Check_r;
    }
    if ((uVPAData::c.RoundWells && uVPAData::Distance2(px, py, x, y) <= uVPAData::c.GravityRange * uVPAData::c.GravityRange) || (!uVPAData::c.RoundWells && rt::abs64(px - x) <= uVPAData::c.GravityRange && rt::abs64(py - y) <= uVPAData::c.GravityRange)) {
      Check_r = uAuxF::Yes;
      uScreen::c.glx += dx;
      uScreen::c.gly += dy;
    }
    return Check_r;
  }
  void run() {
    if (((uVPAData::v.turn != uVPAData::c.today || uVPAData::c.distlock == 0) || !uVPAData::c.Gravity) || uVPAData::c.ltype != uVPAData::LockP) {
      return;
    }
    if (uVPAData::NuPlanetoid(uVPAData::c.lock & uVPAData::LockLo)) {
      return;
    }
    // 4.1.4
    {
      auto& w101 = (*rt::nn(rt::nn(uVPAData::v.TTurn)->data));
      px = w101.xyplan[uVPAData::c.lock & uVPAData::LockLo][1];
      py = w101.xyplan[uVPAData::c.lock & uVPAData::LockLo][2];
    }
    uVPA2::MouseMove();
    uScreen::c.glx = uScreen::v.lx;
    uScreen::c.gly = uScreen::v.ly;
    if (uScreen::c.MapWrap) {
      uScreen::WrapWayPoint(uVPA2::v.dlx, uVPA2::v.dly, px, py);
      uScreen::WrapWayPoint(uVPA2::v.dlx, uVPA2::v.dly, uScreen::c.glx, uScreen::c.gly);
    }
    do {
      nomore = uAuxF::Yes;
      dl = uVPAData::Distance2(uVPA2::v.dlx, uVPA2::v.dly, uScreen::c.glx, uScreen::c.gly);
      for (rt::Up f156(dx, -2, 2); f156.go; f156.next()) {
        for (rt::Up f157(dy, -2, 2); f157.go; f157.next()) {
          if (Check()) {
            nomore = uAuxF::No;
            break;
          }
        }
        if (!nomore) {
          break;
        }
      }
    } while (!nomore);
    if (uScreen::c.MapWrap) {
      uScreen::WrapXY(uScreen::c.glx, uScreen::c.gly);
    }
    uScreen::Abs2Scr(uScreen::c.glx, uScreen::c.gly, px, py);
    uScreen::MoveMouseTo(px, py);
    uScreen::WriteCoord();
    uVPA2::LockDistTarget(uScreen::c.glx, uScreen::c.gly);
  }
};
void AlignWayPoint() {
  AlignWayPoint_F f_{};
  f_.run();
}

// GodPlanets 1.0.18: does own ship h jump (HYP) when it is sent to tx,ty?  1 = yes, to jx,jy: 340..360 ly away and, at a
// planet, a point from which the warp well pulls it in; 2 = about that far, but no such point; 0 = no jump
static int HypTarget(const uVPAData::SRec& h, i16 tx, i16 ty, i16& jx, i16& jy) {
  if (!uVPAData::c.HyperDrive || !uVPAData::IsShipFunc(h, uVPAData::hfHyperDrive) || uVPAData::UnderTow(h.ship_id) != 0) {
    return 0;
  }
  if (uScreen::c.MapWrap) {
    uScreen::WrapWayPoint(h.x, h.y, tx, ty);
  }
  auto far = [&](i32 x, i32 y) {
    const i32 q = rt::sqr32(x - h.x) + rt::sqr32(y - h.y);
    return q >= 340 * 340 && q <= 360 * 360;
  };
  i16 p = uVPAData::PSearchXY(tx, ty);
  if (p == 0) {
    uVPAData::Location(tx, ty);
    p = uVPAData::v.LocationPlanet;
  }
  if (p == 0) {
    jx = tx;
    jy = ty;
    return far(tx, ty) ? 1 : 0;
  }
  const i16 px = uVPAData::v.TTurn->data->xyplan[p][1], py = uVPAData::v.TTurn->data->xyplan[p][2];
  auto lands = [&](i16 x, i16 y) {                     // by the rules of this host
    if (!far(x, y)) {
      return false;
    }
    const i32 ax = rt::abs32(x - px), ay = rt::abs32(y - py);
    if (uVPAData::v.Addon.NU && (ax > 2 || ay > 2)) {
      return false;                                    // 3 ly in line: planets.nu does not pull it in
    }
    uVPAData::SRec t = h;
    rt::cassign(t.fcode, rt::lit("HYP"));
    t.fuel = uAuxF::Max(t.fuel, 50);
    t.warp = uAuxF::Max(t.warp, 1);
    t.mission = 0;
    t.wx = x - h.x;
    t.wy = y - h.y;
    uVPAData::CalcMove(t, nullptr, uAuxF::No);
    return t.x == px && t.y == py;
  };
  if (lands(tx, ty)) {
    jx = tx;
    jy = ty;
    return 1;
  }
  i32 best = 1000;
  for (i16 dx = -3; dx <= 3; dx++) {
    for (i16 dy = -3; dy <= 3; dy++) {
      if (dx * dx + dy * dy < best && lands(px + dx, py + dy)) {
        best = dx * dx + dy * dy;
        jx = px + dx;
        jy = py + dy;
      }
    }
  }
  if (best < 1000) {
    return 1;
  }
  const double d = std::hypot((double)px - h.x, (double)py - h.y);
  return d >= 330 && d <= 370 ? 2 : 0;
}

static std::map<i16, uVPAData::fcstr> HypOldFC;         // friendly codes replaced by HYP here

// the line of the ship screen about a jump
static Bool HypNote(i16 n, std::string& txt, i16& col) {
  const uVPAData::SRec* s = uVPAData::v.TTurn->data->ship[n];
  if (s == nullptr || s->owner != uVPAData::v.player || s->mission == -1 || s->warp <= 0 || (s->wx == 0 && s->wy == 0) || !uVPAData::c.HyperDrive || !uVPAData::IsShipFunc(*s, uVPAData::hfHyperDrive)) {
    return uAuxF::No;
  }
  const double d = std::hypot((double)s->wx, (double)s->wy);
  const bool hyp = uVPAData::FCEq(s->fcode, rt::lit("HYP")), ok = d >= 340 && d <= 360;
  char b[16];
  std::snprintf(b, sizeof b, "%.1fly", d);
  col = uptcgraph::LightRed;
  if (!hyp && (d < 330 || d > 370)) {
    return uAuxF::No;
  }
  if ((hyp || ok) && s->fuel < 50) {
    txt = "NO JUMP: fuel < 50kt";
  } else if (hyp && !ok) {
    txt = std::string("HYP ") + b + " not 340-360";
  } else if (hyp) {
    if (uVPAData::NuHypWellMiss(n) > 0) {
      return uAuxF::No;                                // its own line
    }
    txt = std::string("JUMP (HYP) ") + b;
    col = uptcgraph::LightGreen;
  } else if (ok) {
    txt = "NO JUMP: FC not HYP";
    col = uptcgraph::Yellow;
  } else {
    txt = std::string("NO JUMP: ") + b;
    col = uptcgraph::Yellow;
  }
  return uAuxF::Yes;
}

void SetWayPoint() {
  uVPAData::SRec* h;
  float dl;
  i16 mx;
  i16 my;
  i32 l;
  u16 number;
  Bool cloaked;
  if ((uVPAData::v.turn != uVPAData::c.today || uVPAData::c.distlock < 0) || (uVPAData::c.distlock & uVPAData::LockHi) != uVPAData::LockS) {
    return;
  }
  number = uVPAData::c.distlock & uVPAData::LockLo;
  h = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[number];
  if ((h == nullptr || rt::nn(h)->owner != uVPAData::v.player) || rt::nn(h)->when != uVPAData::v.turn) {
    return;
  }
  // 1.0.18: 340..360 ly: a jump.  The friendly code becomes HYP; another target gives the old one back
  i16 jx = 0, jy = 0;
  const bool cur = (uVPAData::c.lock | uScreen::c.glx | uScreen::c.gly) == 0;
  if (cur) {                                             // 1.0.27: only then: MouseMove forgets the planet chosen, the warp well was never used
    uVPA2::MouseMove();
  }
  int jump = HypTarget(*h, cur ? uScreen::v.mmx : uVPAData::c.lock != 0 ? uScreen::v.lx : uScreen::c.glx, cur ? uScreen::v.mmy : uVPAData::c.lock != 0 ? uScreen::v.ly : uScreen::c.gly, jx, jy);
  if (h->fuel < 50) {
    jump = 0;                                            // the ship screen warns
  }
  if (jump == 1) {
    if (!uVPAData::FCEq(h->fcode, rt::lit("HYP"))) {
      HypOldFC[number] = h->fcode;
      rt::cassign(h->fcode, rt::lit("HYP"));
      uVPAData::ChangeData(uVPAData::Sh, number);
    }
  } else if (const auto o = HypOldFC.find(number); o != HypOldFC.end()) {
    if (uVPAData::FCEq(h->fcode, rt::lit("HYP"))) {
      h->fcode = o->second;
      uVPAData::ChangeData(uVPAData::Sh, number);
    }
    HypOldFC.erase(o);
  } else if (uVPAData::FCEq(h->fcode, rt::lit("HYP")) && jump == 0 && h->fuel >= 50 && uVPAData::c.HyperDrive && uVPAData::IsShipFunc(*h, uVPAData::hfHyperDrive)) {
    // HYP of an earlier session and now a near target: it would jump over it.  Farther ones: jumps on the way, stays
    const i32 qx = (cur ? uScreen::v.mmx : uVPAData::c.lock != 0 ? uScreen::v.lx : uScreen::c.glx) - h->x, qy = (cur ? uScreen::v.mmy : uVPAData::c.lock != 0 ? uScreen::v.ly : uScreen::c.gly) - h->y;
    if (qx * qx + qy * qy < 340 * 340) {
      uVPAData::RandomFCode(h->fcode);
      uVPAData::ChangeData(uVPAData::Sh, number);
    }
  }
  if (jump != 1 && uVPAData::c.Gravity && (uScreen::c.AutoUseGravity || uScreen::c.showG) && uVPAData::v.dlship.warp != 1 && (((!uVPAData::c.HyperDrive || !uVPAData::IsShipFunc((*rt::nn(h)), uVPAData::hfHyperDrive)) || !uVPAData::FCEq(rt::nn(h)->fcode, rt::lit("HYP"))) || (!uVPAData::FCEq(rt::nn(h)->fcode, rt::lit("AHP")) && uVPAData::v.Addon.Unity))) {
    uVPAData::Location(rt::nn(h)->x, rt::nn(h)->y);
    if (uVPAData::v.LocationPlanet != (uVPAData::c.lock & uVPAData::LockLo)) {
      const bool pl = uVPAData::c.lock != 0 && uVPAData::c.ltype == uVPAData::LockP;
      const i16 cx = uScreen::v.lx, cy = uScreen::v.ly;
      uVPA2::AlignWayPoint();
      // 1.0.27: the ship flies to this edge already: the same planet once more = exactly to the planet, then the edge again
      i16 ox = h->x + h->wx, oy = h->y + h->wy;
      if (uScreen::c.MapWrap) {
        uScreen::WrapXY(ox, oy);
      }
      const bool cloak = uVPAData::ShipIsCloaking(uVPAData::v.player, h->mission);
      if (pl && uVPAData::c.lock == 0 && uScreen::c.glx == ox && uScreen::c.gly == oy && h->warp == uVPAData::v.dlship.warp && !(uVPAData::v.dlc == 1 && !cloak) && !(uVPAData::v.dlc == 0 && cloak)) {
        uScreen::c.glx = cx;
        uScreen::c.gly = cy;
      }
    }
  }
  if ((uVPAData::c.lock | uScreen::c.glx | uScreen::c.gly) == 0) {
    uVPA2::MouseMove();
    mx = uScreen::v.mmx;
    my = uScreen::v.mmy;
  } else if (uVPAData::c.lock != 0) {
    mx = uScreen::v.lx;
    my = uScreen::v.ly;
    uVPA2::MouseMove();
  } else {
    mx = uScreen::c.glx;
    my = uScreen::c.gly;
    uVPA2::MouseMove();
  }
  if (jump == 1) {
    mx = jx;
    my = jy;
  }
  {
    auto& w102 = (*rt::nn(h));
    if (uScreen::c.MapWrap) {
      uScreen::WrapWayPoint(w102.x, w102.y, mx, my);
    }
    dl = (float)rt::sqrt_((double)uVPAData::Distance2(w102.x, w102.y, mx, my));
    if (dl > 3000.0f) {
      l = mx - w102.x;
      mx = w102.x + rt::trunc_((double)rt::fdiv((float)((i64)l * 3000), dl));
      l = my - w102.y;
      my = w102.y + rt::trunc_((double)rt::fdiv((float)((i64)l * 3000), dl));
    }
    cloaked = uVPAData::ShipIsCloaking(uVPAData::v.player, w102.mission);
    if (((w102.x + w102.wx != mx || w102.y + w102.wy != my) || w102.warp != uVPAData::v.dlship.warp) || (uVPAData::v.dlc == 1) != cloaked) {
      w102.wx = mx - w102.x;
      w102.wy = my - w102.y;
      w102.warp = uVPAData::v.dlship.warp;
      // autoadjust speed if OptimizeFuel option is set
      if (w102.warp == 0 || uConfig::c.OptimizeFuel) {
        w102.warp = uVPAData::GetOptimalWarp(&uVPAData::v.dlship);
      }
      if (jump == 1 && w102.warp == 0) {
        w102.warp = 1;
      }
      if (uVPAData::v.dlc == 1 && !cloaked) {
        w102.mission = uAuxF::IIF(uVPAData::NuR(uVPAData::v.player) == 3, 9, 10);
      } else if (uVPAData::v.dlc == 0 && cloaked) {
        w102.mission = 5;
      }
      uVPAData::InterdictMoves(w102);
      uVPAData::ChangeData(uVPAData::Sh, number);
    }
    uVPA2::MouseRtPress();
    if (uScreen::c.showT) {
      uVPA2::DrawMap(uAuxF::Yes);
    }
    uVPAData::c.force = number | uVPAData::LockS;
    uScreen::c.ForceKey = 13;
  }
}

// procedure FindFirst;
// var   i,k,sx,sy       : int;
// p               : pptr;
// l               : long;
// begin
// k:=0; l:=0;
// for i:=1 to 500 do
// begin
// p:=TTurn^.data^.planet[i];
// if (p<>nil) and (p^.when=turn) and
// (p^.owner=player) and (p^.colonists>l) then
// begin k:=i; l:=p^.colonists end;
// end;
// l:=0;
// for i:=1 to 500 do
// begin
// p:=TTurn^.data^.planet[i];
// if (p<>nil) and (p^.when=turn) and (p^.owner=player) and
// (TTurn^.data^.eplan[i].activity and EP_Base<>0) and (p^.colonists>l) then
// begin k:=i; l:=p^.colonists end;
// end;
// if k=0 then Exit;
// Abs2Scr(Planets[k].x,Planets[k].y,sx,sy);
// MoveMouseTo(sx,sy);
// end;
void ChangeMineBeams() {
  uVPAData::c.iBeam = uVPAData::c.iBeam + 1;
  if (uVPAData::c.iBeam > 10) {
    uVPAData::c.iBeam = 1;
  }
  uVPA2::MineInfo();
}

void ChangeSweepBeams() {
  if (uVPAData::c.ltype == uVPAData::LockM) {
    uVPAData::c.jBeam = uVPAData::c.jBeam + 1;
    if (uVPAData::c.jBeam > 10) {
      uVPAData::c.jBeam = 1;
    }
    uVPA2::MineInfo();
  } else if (uVPAData::c.ltype == uVPAData::LockS && rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[uVPAData::c.lock & uVPAData::LockLo])->owner != uVPAData::v.player) {
    if (rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[uVPAData::c.lock & uVPAData::LockLo])->Wl < 0) {
      if (rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[uVPAData::c.lock & uVPAData::LockLo])->intr_ship == -11) {
        rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[uVPAData::c.lock & uVPAData::LockLo])->intr_ship = -1;
      } else {
        --rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[uVPAData::c.lock & uVPAData::LockLo])->intr_ship;
      }
    } else if (rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[uVPAData::c.lock & uVPAData::LockLo])->intr_ship == -1) {
      rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[uVPAData::c.lock & uVPAData::LockLo])->intr_ship = 0;
    } else {
      --rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[uVPAData::c.lock & uVPAData::LockLo])->intr_ship;
    }
    uVPA2::ShipInfo();
  }
}

void ChangeAmmoBeams(i16 diff) {
  uVPAData::c.jAmmo = uVPAData::c.jAmmo + diff;
  if (uVPAData::c.jAmmo > 99) {
    uVPAData::c.jAmmo = 0;
  } else if (uVPAData::c.jAmmo < 0) {
    uVPAData::c.jAmmo = 99;
  }
  uVPA2::MineInfo();
}

void ResetMouseAndVideo() {
  uVPA2::MouseMove();
  if (!uVPAData::c.useSVGA) {
  }
  // PORT: BIOS video mode reset removed
  uScreen::ResetMouse();
  uScreen::DrawRightScreen();
  uVPA2::DrawMap(uAuxF::Yes);
}

void DisplayShipFunctions(uVPAData::SRec* s) {
  uVPAData::THullFuncQueryResult qr;
  uVPAData::EnumExistingShipFunctions(qr, s, true);
  if (qr.count != 0) {
    uScreen::MouseOff();
    uScreen::DisplayHullfuncs(qr, false, uVPAData::RealShipOwner(rt::nn(s)->ship_id), uVPAData::ShipExperience(rt::nn(s)->ship_id));
    uVPAData::FreeShipFuncQueryResult(qr);
    uScreen::MouseOn();
    uScreen::DrawRightScreen();
    uVPA2::ShipInfo();
    uVPA2::DrawMap(uAuxF::Yes);
  }
}

void Main() {
  uVPAData::v.mt0 = uAuxF::Timer();
  uScreen::v.LastActivityTime = uVPAData::v.mt0;
  uScreen::v.LastClockTime = uVPAData::v.mt0;
  if (uVPAData::c.ShipSortTablePtr == nullptr) {
    rt::new_(uVPAData::c.ShipSortTablePtr);
    rt::fill(uVPAData::c.ShipSortTablePtr, (int)sizeof(uVPAData::ShipSortArray), (int)0);
  }
  do {
    if (scr::onpage) {
      // a full page was here: build up panel and map again
      uScreen::DrawRightScreen();
      uVPA2::DrawMap(uAuxF::Yes);
      if (uVPAData::c.lock != 0 && uVPAData::c.distlock == 0 && uScreen::c.ForceKey == 0) {
        uVPAData::c.force = uVPAData::c.lock;
        uScreen::c.ForceKey = 13;
      }
    }
    if (uScreen::c.showG && uVPAData::c.Gravity && uScreen::c.ratioN >= uScreen::GWRatio && uScreen::c.ForceKey == 0 && uVPAData::v.TTurn != nullptr) {
      // 4.1.60: HYP wells
      if (uScreen::WellHypShip() != uScreen::v.WellHypDrawn) {
        uVPA2::DrawMap(uAuxF::Yes);
      }
    }
    uMouse::c.WheelZoom = uAuxF::Yes;
    if (TradeCheck && uScreen::c.ForceKey == 0 && !uKeyboard::KeyPressed()) {      // 1.0.43: another waypoint, tow or warp: the net again
      TradeCheck = false;
      if (uVPAData::v.Addon.NU && uNuGame::c.NuShowJ && !(TradeNow() == TradeShown)) {
        TradeRedraw(true);
      }
    }
    if (uVPAData::v.Addon.NU && uNuGame::c.NuShowJ && uScreen::c.ForceKey == 0) {      // 1.0.47: nothing chosen: the plan on the right
      if (uVPAData::c.lock != 0 || uVPAData::c.distlock != 0) {
        TradePanel = false;
      } else if (!TradePanel && !uKeyboard::KeyPressed()) {
        TradePanel = true;
        TradeOverview();
      }
    }
    // 4.1.54: the wheel may zoom while the map waits
    if (uScreen::c.ForceKey != 0 || uKeyboard::KeyPressed()) {
      TradeCheck = true;
      if (uScreen::c.ForceKey != 0) {
        uScreen::c.ch = uScreen::c.ForceKey;
        uScreen::c.ForceKey = 0;
      } else {
        uScreen::c.ch = uKeyboard::ReadKey();
      }
      uMouse::c.WheelZoom = uAuxF::No;
      if (uMouse::c.MousePresent && uVPAData::c.lock != 0 && uVPAData::c.distlock == 0) {
        switch (uScreen::c.ch) {
        case 18432: {
          uScreen::c.ch = 36096;
          break;
        }
        // Up -> ^Up
        case 20480: {
          uScreen::c.ch = 37120;
          break;
        }
        // Dn -> ^Dn
        case 19200: {
          uScreen::c.ch = 29440;
          break;
        }
        // Lt -> ^Lt
        case 19712: {
          uScreen::c.ch = 29696;
          break;
        }
        }
      }
      switch (uScreen::c.ch) {
      // esc
      case 27: {
        uVPA2::MouseMove();
        break;
      }
      // left
      case 19200: {
        if (uMouse::v.MouseX > 0) {
          uScreen::MoveMouseTo(uMouse::v.MouseX - uAuxF::Max(1, rt::idiv(uScreen::v.ratio2, uScreen::v.ratio1)), uMouse::v.MouseY);
          uVPA2::MouseMove();
        }
        break;
      }
      // right
      case 19712: {
        if (uMouse::v.MouseX < uScreen::SMX) {
          uScreen::MoveMouseTo(uMouse::v.MouseX + uAuxF::Max(1, rt::idiv(uScreen::v.ratio2, uScreen::v.ratio1)), uMouse::v.MouseY);
          uVPA2::MouseMove();
        }
        break;
      }
      // up
      case 18432: {
        if (uMouse::v.MouseY > 0) {
          uScreen::MoveMouseTo(uMouse::v.MouseX, uMouse::v.MouseY - uAuxF::Max(1, rt::idiv(uScreen::v.ratio2, uScreen::v.ratio1)));
          uVPA2::MouseMove();
        }
        break;
      }
      // down
      case 20480: {
        if (uMouse::v.MouseY < 479) {
          uScreen::MoveMouseTo(uMouse::v.MouseX, uMouse::v.MouseY + uAuxF::Max(1, rt::idiv(uScreen::v.ratio2, uScreen::v.ratio1)));
          uVPA2::MouseMove();
        }
        break;
      }
      // ~lt
      case 39680: {
        if (uMouse::v.MouseX > 9) {
          uScreen::MoveMouseTo(uMouse::v.MouseX - 10, uMouse::v.MouseY);
          uVPA2::MouseMove();
        }
        break;
      }
      // ~rt
      case 40192: {
        if (uMouse::v.MouseX < 470) {
          uScreen::MoveMouseTo(uMouse::v.MouseX + 10, uMouse::v.MouseY);
          uVPA2::MouseMove();
        }
        break;
      }
      // ~up
      case 38912: {
        if (uMouse::v.MouseY > 9) {
          uScreen::MoveMouseTo(uMouse::v.MouseX, uMouse::v.MouseY - 10);
          uVPA2::MouseMove();
        }
        break;
      }
      // ~dn
      case 40960: {
        if (uMouse::v.MouseY < 470) {
          uScreen::MoveMouseTo(uMouse::v.MouseX, uMouse::v.MouseY + 10);
          uVPA2::MouseMove();
        }
        break;
      }
      // ^up
      case 36096: {
        if (uVPA2::v.ObjN > 0) {
          uVPA2::ObjInfo(uVPA2::v.Obj0 - 1);
        }
        break;
      }
      // ^dn
      case 37120: {
        if (uVPA2::v.ObjN > 0) {
          uVPA2::ObjInfo(uVPA2::v.Obj0 + 1);
        }
        break;
      }
      // ^lt
      case 29440: {
        if (uVPAData::c.ltype == uVPAData::LockS && uScreen::c.showS) {
          uVPA3::NextShip(-1);
        } else if (uVPAData::c.ltype == uVPAData::LockP) {
          if (uVPAData::v.lbase == nullptr) {
            uVPA3::NextPlanet(-1);
          } else {
            uVPA3::NextBase(-1);
          }
        } else if (uVPAData::c.ltype == uVPAData::LockM && uScreen::c.showM) {
          uVPA3::NextMines(-1);
        } else if (uVPAData::c.ltype == uVPAData::LockI && uScreen::c.showI) {
          uVPA3::NextIon(-1);
        } else if (uVPAData::c.ltype == uVPAData::LockW && uScreen::c.showU) {
          uVPA3::NextWorm(-1);
        } else if (uVPAData::c.ltype == uVPAData::LockU && uScreen::c.showU) {
          uVPA3::NextUFO(-1);
        }
        break;
      }
      // q
      case 113: {
        uVPA3::DrawRange();
        break;
      }
      // 4.1.82: was Shift-R (Shift-Q = functions of the ship)
      // _r
      case 82: {
        uScreen::c.showR3 = !uScreen::c.showR3;
        uScreen::WriteShows();
        uVPA2::MouseMove();
        uVPA2::DrawMap(uAuxF::Yes);
        break;
      }
      // 4.1.82: layer of the planet manager
      // ^rt
      case 29696: {
        if (uVPAData::c.ltype == uVPAData::LockS && uScreen::c.showS) {
          uVPA3::NextShip(1);
        } else if (uVPAData::c.ltype == uVPAData::LockP) {
          if (uVPAData::v.lbase == nullptr) {
            uVPA3::NextPlanet(1);
          } else {
            uVPA3::NextBase(1);
          }
        } else if (uVPAData::c.ltype == uVPAData::LockM && uScreen::c.showM) {
          uVPA3::NextMines(1);
        } else if (uVPAData::c.ltype == uVPAData::LockI && uScreen::c.showI) {
          uVPA3::NextIon(1);
        } else if (uVPAData::c.ltype == uVPAData::LockW && uScreen::c.showU) {
          uVPA3::NextWorm(1);
        } else if (uVPAData::c.ltype == uVPAData::LockU && uScreen::c.showU) {
          uVPA3::NextUFO(1);
        }
        break;
      }
      // <
      case 60: {
        ;
        break;
      }
      // ,
      case 44: {
        if (uVPAData::v.turn == uVPAData::c.today) {
          if (uVPAData::c.ltype == uVPAData::LockS && uScreen::c.showS && rt::nn(uVPAData::v.lship)->owner == uVPAData::v.player) {
            uVPA3::NextActiveShip(-1);
          } else if (uVPAData::c.ltype == uVPAData::LockP) {
            if (uVPAData::v.lbase == nullptr) {
              uVPA3::NextActivePlanet(-1);
            } else {
              uVPA3::NextActiveBase(-1);
            }
          }
        }
        break;
      }
      // >
      case 62: {
        ;
        break;
      }
      // .
      case 46: {
        if (uVPAData::v.turn == uVPAData::c.today) {
          if (uVPAData::c.ltype == uVPAData::LockS && uScreen::c.showS && rt::nn(uVPAData::v.lship)->owner == uVPAData::v.player) {
            uVPA3::NextActiveShip(1);
          } else if (uVPAData::c.ltype == uVPAData::LockP) {
            if (uVPAData::v.lbase == nullptr) {
              uVPA3::NextActivePlanet(1);
            } else {
              uVPA3::NextActiveBase(1);
            }
          }
        }
        break;
      }
      // ?
      case 63: {
        ;
        break;
      }
      // /
      case 47: {
        if (uVPAData::v.turn == uVPAData::c.today) {
          if (uVPAData::c.ltype == uVPAData::LockS && uScreen::c.showS && rt::nn(uVPAData::v.lship)->owner == uVPAData::v.player) {
            uVPA3::SwitchActive(uVPAData::LockS);
          } else if (uVPAData::v.lplan != nullptr) {
            if (uVPAData::c.ltype == uVPAData::LockP && rt::nn(uVPAData::v.lplan)->owner == uVPAData::v.player && rt::nn(uVPAData::v.lplan)->when == uVPAData::v.turn) {
              if (uVPAData::v.lbase == nullptr) {
                uVPA3::SwitchActive(uVPAData::LockP);
              } else {
                uVPA3::SwitchActive(uVPAData::LockB);
              }
            }
          }
        }
        break;
      }
      // enter
      case 13: {
        uVPA2::MouseLtPress();
        break;
      }
      // ^ent
      case 10: {
        if (uVPAData::v.Addon.NU && uNuGame::c.NuShowB && uVPA2::SecCtrlJ()) {
          uVPA2::SecChooseHW();
          uVPA2::MouseMove();
          uScreen::c.ch = 0;
        } else if (uVPAData::c.RWMode) {
          uVPA2::SetWayPoint();
        }
        break;
      }
      // auml
      case 132: {
        if (uVPAData::c.RWMode) {
          uVPA2::SetWayPoint();
        }
        break;
      }
      // space
      case 32: case 148: {
        uVPA2::MouseRtPress();
        break;
      }
      // tab
      case 9: {
        uVPA2::Zoom(1);
        break;
      }
      // wheel
      case 64256: {
        if (uScreen::c.ratioN < uScreen::NRatios) {
          uVPA2::Zoom(1);
        }
        break;
      }
      // 4.1.54: wheel forward = closer, stops at the closest
      case 64512: {
        if (uScreen::c.ratioN > 1) {
          uVPA2::Zoom(255);
        }
        break;
      }
      // 4.1.54: wheel back = farther, stops at the whole map
      // _tab
      case 3840: {
        uVPA2::Zoom(255);
        break;
      }
      // ^tab
      case 37888: {
        uVPA2::Zoom(0);
        break;
      }
      // ~1..0
      case 30720: case 30976: case 31232: case 31488: case 31744: case 32000: case 32256: case 32512: case 32768: case 33024: {
        uVPA2::SetScreenPos((u8)(uScreen::c.ch >> 8) - 119);
        break;
      }
      // -
      case 45: {
        if (uVPAData::v.SimActive) {
          uSimul::SimKey(-1);
        } else {
          uVPA3::TimeShift(-1);
        }
        break;
      }
      // 4.1.48: the simulation
      // +
      case 43: {
        if (uVPAData::v.SimActive) {
          uSimul::SimKey(1);
        } else if (uVPAData::v.turn == uVPAData::c.today && rt::nn(uVPAData::v.TTurn)->next == nullptr) {
          uVPA2::SimHint();
        } else {
          uVPA3::TimeShift(1);
        }
        break;
      }
      // =
      case 61: {
        if (uVPAData::v.SimActive) {
          uSimul::SimKey(0);
        } else if (uVPAData::v.turn != uVPAData::c.today) {
          uVPAData::SetTurn(uVPAData::c.today);
          uVPA3::TimeShift(0);
        }
        break;
      }
      // ^-
      case 36352: {
        if (uVPAData::v.SimActive) {
          uSimul::SimKey(0);
        }
        if (uVPAData::v.turn != rt::nn(uVPAData::c.TRoot)->turn) {
          uVPAData::SetTurn(rt::nn(uVPAData::c.TRoot)->turn);
          uVPA3::TimeShift(0);
        }
        break;
      }
      // ^+
      case 36864: {
        if (uVPAData::v.SimActive) {
          uSimul::SimKey(0);
        } else if (uVPAData::v.turn != uVPAData::c.today) {
          uVPAData::SetTurn(uVPAData::c.today);
          uVPA3::TimeShift(0);
        }
        break;
      }
      // ~s
      case 7936: {
        return;
        break;
      }
      // 1.0.52, ~y: the orders of the last simulation for this ship or planet
      case 5376: {
        const i16 id = uVPAData::c.lock & uVPAData::LockLo;
        const Bool ship = uVPAData::c.ltype == uVPAData::LockS;
        if (uVPAData::c.RWMode && (ship || uVPAData::c.ltype == uVPAData::LockP) && !uSimul::PlanToday(ship ? 0 : id, ship ? id : 0, 28).empty()) {
          uVPA2::DrawPath();
          uSimul::PlanTake(ship ? 0 : id, ship ? id : 0);
          uVPA2::DrawPath();
          if (uScreen::c.showT) {
            uVPA2::DrawMap(uAuxF::Yes);
          }
          if (ship) {
            uVPA2::ShipInfo();
          } else {
            uVPA4::PlanetInfo();
          }
          uVPA2::ObjList();
        }
        break;
      }
      // 4.1.61: the compare page again
      // 0..9
      case 48 ... 57: {
        if (uVPAData::v.turn == uVPAData::c.today && (rt::abs32(uVPAData::c.distlock) & uVPAData::LockHi) == uVPAData::LockS) {
          // dlw
          uVPAData::v.dlship.warp = uScreen::c.ch - 48;
          uVPAData::c.forceDL = uAuxF::Yes;
          uVPA2::LockDistTarget(uScreen::v.mmx, uScreen::v.mmy);
        } else {
          uVPA2::ObjInfo(uVPA2::v.ObjL0 * 10 + uAuxF::IIF(uScreen::c.ch == 48, 58, uScreen::c.ch) - 48);
        }
        break;
      }
      // pgup
      case 18688: {
        if (uVPA2::v.ObjL0 > 0) {
          --uVPA2::v.ObjL0;
          uVPA2::ObjInfo(uAuxF::Max(uVPA2::v.Obj0 - 10, 1));
        }
        break;
      }
      // pgdn
      case 20736: {
        if (uVPA2::v.ObjN > 0 && uVPA2::v.ObjL0 < (uVPA2::v.ObjN - 1) / 10) {
          ++uVPA2::v.ObjL0;
          uVPA2::ObjInfo(uAuxF::Min(uVPA2::v.Obj0 + 10, uVPA2::v.ObjN));
        }
        break;
      }
      // ins
      case 20992: {
        if (uScreen::c.showA) {
          uVPA2::SetMark();
        }
        break;
      }
      // del
      case 21248: {
        if (uVPAData::c.ltype == uVPAData::LockA) {
          uVPA2::ClearMark();
        } else if (uVPAData::v.SimActive && uSimul::HavePlan()) {
          uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
          uScreen::Clear(0, 459, uScreen::SMX, 479);
          uptcgraph::SetColor(uptcgraph::Yellow);
          uptcgraph::OutTextXY(0, 468, rt::PStr<255>(rt::lit("Drop all orders of the simulation\? Y/N")));
          if (uScreen::YesNo()) {
            uSimul::DropPlan();
          } else {
            uVPA2::DrawMap(uAuxF::Yes);
          }
        }
        break;
      }
      // home
      case 18176: {
        if (uVPAData::v.lbase != nullptr && uVPAData::v.BL0 > uVPA2::BL1) {
          uVPAData::v.BL0 -= 112;
          uVPA4::BaseStorage();
        } else if (uVPAData::c.ltype == uVPAData::LockS && rt::nn(uVPAData::v.lship)->hull == -1 && uVPAData::v.eAllH && uVPAData::v.AllH && uVPAData::v.ScanH > 1) {
          --uVPAData::v.ScanH;
          uVPA2::HullTypes();
        }
        break;
      }
      // end
      case 20224: {
        if (uVPAData::v.lbase != nullptr && uVPAData::v.bOver) {
          uVPAData::v.BL0 += 112;
          uVPA4::BaseStorage();
        } else if (uVPAData::c.ltype == uVPAData::LockS && rt::nn(uVPAData::v.lship)->hull == -1 && uVPAData::v.eAllH && uVPAData::v.AllH && uVPAData::v.hOver) {
          ++uVPAData::v.ScanH;
          uVPA2::HullTypes();
        }
        break;
      }
      // _a
      case 65: {
        uScreen::c.showA = !uScreen::c.showA;
        uScreen::WriteShows();
        uVPA2::MouseMove();
        uVPA2::DrawMap(!uScreen::c.showA);
        break;
      }
      // ~b
      case 12288: {
        uBuilding::PretendBuild();
        uVPA2::DrawMap(uAuxF::Yes);
        break;
      }
      // 4.1.33: Alt-B, Shift toggles the layers
      // ~a
      case 7680: {
        if (InterdictKey()) {
          break;
        }
        if (uScreen::c.showA) {
          uVPAData::v.CurMarkMask = rt::imod(uVPAData::v.CurMarkMask + 1, uVPAData::v.LastMarkMask + 1);
          uVPA2::DrawMap(uAuxF::Yes);
        }
        break;
      }
      // _e
      case 69: {
        uScreen::c.showE = !uScreen::c.showE;
        uScreen::WriteShows();
        uVPA2::MouseMove();
        uVPA2::DrawMap(!uScreen::c.showE);
        break;
      }
      // _i
      case 73: {
        uScreen::c.showI = !uScreen::c.showI;
        uScreen::WriteShows();
        uVPA2::MouseMove();
        uVPA2::DrawMap(!uScreen::c.showI);
        break;
      }
      // _k
      case 75: {
        if (uVPAData::v.Addon.NU) {
          // 4.1.1; 4.1.2: erase the layer itself, drop a stellar lock
          uNuGame::c.NuShowK = !uNuGame::c.NuShowK;
          if (!uNuGame::c.NuShowK) {
            uptcgraph::SetViewPort(0, 0, uScreen::SMX, 479, uptcgraph::ClipOn);
            // 4.1.5: only inside the map
            uVPA2::DrawStellar(uAuxF::Yes);
            uptcgraph::SetViewPort(0, 0, uScreen::SRX, 479, uptcgraph::ClipOn);
            if (uVPAData::c.ltype == uVPAData::LockX) {
              uVPAData::c.lock = 0;
              uVPAData::c.ltype = 0;
              uScreen::ClearInfo();
            }
          }
          uScreen::WriteShows();
          uVPA2::MouseMove();
          uVPA2::DrawMap(uAuxF::Yes);
        }
        break;
      }
      // j, 1.0.50: move the circle of the station
      case 106: {
        TradeGo();
        break;
      }
      // _j, 1.0.43: the net of the trade stations
      case 74: {
        if (uVPAData::v.Addon.NU && (uNuGame::c.NuShowJ || uNuRules::TradeThere())) {
          uNuGame::c.NuShowJ = !uNuGame::c.NuShowJ;
          uScreen::WriteShows();
          if (!uNuGame::c.NuShowJ && uVPAData::c.lock == 0) {
            uScreen::ClearInfo();
          }
          TradeRedraw(!uNuGame::c.NuShowJ);
        }
        break;
      }
      // _b
      case 66: {
        if (uVPAData::v.Addon.NU) {
          // 4.1.40: homeworld sectors
          uNuGame::c.NuShowB = !uNuGame::c.NuShowB;
          if (!uNuGame::c.NuShowB) {
            uVPA2::DrawSectors(uAuxF::Yes);
            uScreen::HalfPage();
          }
          // 4.1.41: all of it
          uScreen::WriteShows();
          uVPA2::MouseMove();
          uVPA2::DrawMap(uAuxF::Yes);
        }
        break;
      }
      // _m
      case 77: {
        uScreen::c.showM = !uScreen::c.showM;
        uScreen::WriteShows();
        uVPA2::MouseMove();
        uVPA2::DrawMap(!uScreen::c.showM);
        break;
      }
      // _p
      case 80: {
        uScreen::c.showP = !uScreen::c.showP;
        uScreen::WriteShows();
        uVPA2::MouseMove();
        if (uScreen::c.ratioN >= uScreen::PNRatio) {
          uVPA2::DrawMap(!uScreen::c.showP);
        }
        break;
      }
      // _n
      case 78: {
        uScreen::c.showN = !uScreen::c.showN;
        uScreen::WriteShows();
        uVPA2::DrawMap(uAuxF::Yes);
        uVPA2::MouseMove();
        break;
      }
      // _s
      case 83: {
        uScreen::c.showS = !uScreen::c.showS;
        uScreen::WriteShows();
        uVPA2::MouseMove();
        uVPA2::DrawMap(!uScreen::c.showS);
        break;
      }
      // _t
      case 84: {
        uScreen::c.showT = !uScreen::c.showT;
        uScreen::WriteShows();
        uVPA2::MouseMove();
        uVPA2::DrawMap(!uScreen::c.showT);
        break;
      }
      // _u
      case 85: {
        uScreen::c.showU = !uScreen::c.showU;
        uScreen::WriteShows();
        uVPA2::MouseMove();
        uVPA2::DrawMap(!uScreen::c.showU);
        break;
      }
      // _v
      case 86: {
        if (uVPAData::v.Addon.Teleport) {
          uScreen::c.showV = !uScreen::c.showV;
          uScreen::WriteShows();
          uVPA2::MouseMove();
          uVPA2::DrawMap(uAuxF::Yes);
        }
        break;
      }
      // _g
      case 71: {
        if (!uVPAData::c.Gravity) {                        // 1.0.42: a game without warp wells has nothing to show
          break;
        }
        uScreen::c.showG = !uScreen::c.showG;
        uScreen::WriteShows();
        uVPA2::MouseMove();
        if (uScreen::c.ratioN >= uScreen::GWRatio) {
          uVPA2::DrawMap(!uScreen::c.showG);
        }
        break;
      }
      // _w
      case 87: {
        if (uVPA3::c.DWdrawn) {
          uVPA3::DrawWarpCircles();
        }
        uVPA3::DrawWarpCirclesSelect();
        uScreen::WriteShows();
        uVPA3::DrawWarpCircles();
        break;
      }
      // _y
      case 89: {
        uVPA3::PlanetYnfoSelect();
        uScreen::WriteShows();
        uVPA2::DrawMap(uAuxF::Yes);
        break;
      }
      // _h
      case 72: {
        uScreen::c.ShowFinalHappy = !uScreen::c.ShowFinalHappy;
        if (uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr) {
          uVPA4::PlanetInfo();
        }
        break;
      }
      // _z
      case 90: {
        ++uVPAData::v.ShipSortTableType;
        if (uVPAData::v.ShipSortTableType > uVPAData::ShipSortTableMaxType) {
          uVPAData::v.ShipSortTableType = 0;
        }
        if (uVPAData::c.ltype == uVPAData::LockP || uVPAData::c.ltype == uVPAData::LockS) {
          uVPA2::InitObjList();
          uVPA2::ObjList();
        }
        break;
      }
      // a
      case 97: {
        if (uVPAData::c.RWMode && uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr && uVPAData::v.lbase == nullptr) {
          uVPA3::BuildStructures(uVPAData::_Factory);
        } else if (uVPAData::c.ltype == uVPAData::LockS && rt::nn(uVPAData::v.lship)->hull == -1 && rt::nn(uVPAData::v.lship)->mass != -1 && uVPAData::v.eAllH) {
          uVPAData::v.AllH = !uVPAData::v.AllH;
          uVPA2::HullTypes();
        } else if (uVPAData::c.ltype == uVPAData::LockM) {
          uVPA2::ChangeAmmoBeams(1);
        } else if (uVPAData::c.ltype == uVPAData::LockA && uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today && uVPAData::c.distlock == 0) {
          uVPA2::MarkAlignment();
        }
        break;
      }
      // b
      case 98: {
        if (uVPAData::c.ltype == uVPAData::LockS && uVPAData::v.splan[uVPAData::c.lock & uVPAData::LockLo] != 0) {
          uVPAData::c.force = uVPAData::v.splan[uVPAData::c.lock & uVPAData::LockLo];
          uVPAData::v.lbase = rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[uVPAData::c.force];
          uVPAData::c.force = uVPAData::c.force | uVPAData::LockP;
          uVPA2::MouseLtPress();
        } else if (uVPAData::c.ltype == uVPAData::LockP) {
          if (uVPAData::c.RWMode && (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->eplan[uVPAData::c.lock & uVPAData::LockLo].activity & uVPAData::EP_Base) == 0) {
            uVPA3::BuildBase();
          } else if (uVPAData::c.RWMode && uVPAData::v.lplan != nullptr && rt::nn(uVPAData::v.lplan)->build == 1) {
            uVPA3::CancelBase();
          } else if (uVPAData::v.lbase == nullptr) {
            uVPA4::BaseInfo();
          } else {
            return;
          }
        } else if (uVPA2::v.PlanN > 0 && uVPAData::c.lock != 0) {
          uVPAData::c.ltype = uVPAData::LockP;
          uVPAData::c.lock = uVPA2::v.PlanN | uVPAData::LockP;
          uVPA4::BaseInfo();
        }
        break;
      }
      // c
      case 99: {
        if (uVPA2::ForeignLoad()) {
          ;
        } else {
          // 4.1.84
          if (uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today) {
            if (uVPAData::c.ltype == uVPAData::LockS && uVPAData::c.distlock == 0) {
              uVPA3::TransferCargo(uVPAData::Pl);
              uVPA2::InitObjList();
              uVPA2::ObjList();
            } else if ((rt::abs32(uVPAData::c.distlock) & uVPAData::LockHi) == uVPAData::LockS && uVPAData::v.dlc != 2) {
              uVPAData::v.dlc = uVPAData::v.dlc ^ 1;
              uVPAData::c.forceDL = uAuxF::Yes;
              uVPA2::LockDistTarget(uScreen::v.mmx, uScreen::v.mmy);
            } else if (uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lbase != nullptr && uVPA2::CheckClone(uVPAData::c.lock & uVPAData::LockLo) >= 0 && uVPA3::BuildClone()) {
              return;
            }
          }
          if (uVPAData::c.RWMode && uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr && rt::nn(uVPAData::v.lplan)->owner != 0) {
            // 4.1.76: lplan nil (no data) crashed
            if (rt::nn(uVPAData::v.lplan)->owner == uVPAData::v.player) {
              uVPA4::SimOwnGroundAttack();
            } else {
              uVPA4::SimGroundAttack(1);
            }
          }
        }
        break;
      }
      // _c
      case 67: {
        if (uVPAData::c.RWMode && uVPAData::c.PHOST && uVPAData::c.EnableRemote && uVPAData::c.ltype == uVPAData::LockS && uVPAData::v.turn == uVPAData::c.today) {
          uPHostM::NRemoteControl(0, uVPAData::c.lock & uVPAData::LockLo);
          uVPAData::ChangeData(uVPAData::Sh, uVPAData::c.lock & uVPAData::LockLo);
          uMouse::c.MouseDisabled = true;
          uVPA2::ShipInfo();
          uMouse::c.MouseDisabled = false;
        } else {
          uScreen::c.showC = !uScreen::c.showC;
          uScreen::WriteShows();
          uVPA2::MouseMove();
          uVPA2::DrawMap(uAuxF::Yes);
        }
        break;
      }
      // _f
      case 70: {
        if (uVPAData::c.RWMode && uVPAData::c.PHOST && uVPAData::c.EnableRemote && uVPAData::c.ltype == uVPAData::LockS && uVPAData::v.turn == uVPAData::c.today) {
          uPHostM::NRemoteControl(0, uVPAData::c.lock & uVPAData::LockLo);
          uVPAData::ChangeData(uVPAData::Sh, uVPAData::c.lock & uVPAData::LockLo);
          uMouse::c.MouseDisabled = true;
          uVPA2::ShipInfo();
          uMouse::c.MouseDisabled = false;
        } else {
          uScreen::c.showF = !uScreen::c.showF;
          uScreen::WriteShows();
          if (uVPAData::c.lock != 0 && uVPAData::c.distlock == 0 && uVPAData::v.lbase == nullptr && (uVPAData::c.ltype == uVPAData::LockP || uVPAData::c.ltype == uVPAData::LockS)) {
            // the planet or ship stays, with or without its columns of the next turn
            uVPA2::DrawMap(uAuxF::Yes);
            uVPAData::c.force = uVPAData::c.lock;
            uScreen::c.ForceKey = 13;
          } else if (uVPAData::c.lock != 0 && uVPAData::c.distlock == 0 && uVPAData::v.lbase != nullptr && uVPAData::c.ltype == uVPAData::LockP) {
            uVPA2::DrawMap(uAuxF::Yes);
            uVPA4::BaseInfo();
            if (uScreen::c.showF && uVPAData::v.turn == uVPAData::c.today) {
              uBuilding::ShowForecast();
            }
          } else {
            uVPA2::MouseMove();
            uVPA2::DrawMap(uAuxF::Yes);
          }
        }
        break;
      }
      // v
      case 118: {
        if (uVPAData::c.RWMode && uVPAData::c.PHOST && uVPAData::c.EnableGive && uVPAData::v.turn == uVPAData::c.today) {
          if (uVPAData::c.ltype == uVPAData::LockS && uVPAData::v.lship != nullptr && rt::nn(uVPAData::v.lship)->owner == uVPAData::v.player && rt::nn(uVPAData::v.lship)->when == uVPAData::c.today) {
            uPHostM::NGive(0, uVPAData::c.lock & uVPAData::LockLo, uPHostM::phc_GiveShip, uVPAData::RealShipOwner(uVPAData::c.lock & uVPAData::LockLo));
            uVPAData::ChangeData(uVPAData::Sh, uVPAData::c.lock & uVPAData::LockLo);
            uMouse::c.MouseDisabled = true;
            uVPA2::ShipInfo();
            uMouse::c.MouseDisabled = false;
          } else if (uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr && rt::nn(uVPAData::v.lplan)->owner == uVPAData::v.player && rt::nn(uVPAData::v.lplan)->when == uVPAData::c.today) {
            uPHostM::NGive(0, uVPAData::c.lock & uVPAData::LockLo, uPHostM::phc_GivePlanet, rt::nn(uVPAData::v.lplan)->owner);
            uVPAData::ChangeData(uVPAData::Pl, uVPAData::c.lock & uVPAData::LockLo);
            uMouse::c.MouseDisabled = true;
            uVPA4::PlanetInfo();
            uMouse::c.MouseDisabled = false;
          }
        }
        break;
      }
      // d
      case 100: {
        if (uVPAData::c.RWMode && uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr) {
          if (uVPAData::v.lbase == nullptr) {
            uVPA3::BuildStructures(uVPAData::_Defense);
          } else {
            uVPA3::IncreaseBaseDefense();
          }
          if (rt::nn(uVPAData::v.lplan)->owner != uVPAData::v.player && rt::nn(uVPAData::v.lplan)->owner != 0) {
            uVPA4::SimGroundAttack(2);
          }
        }
        break;
      }
      // _d
      case 68: {
        if (uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr && uVPAData::v.lbase == nullptr) {
          uScreen::c.ShowCombatStrength = !uScreen::c.ShowCombatStrength;
          uVPAData::c.force = uVPAData::c.lock;
          uScreen::c.ForceKey = 13;
        }
        break;
      }
      // e
      case 101: {
        if (uVPAData::c.RWMode && uVPAData::c.distlock == 0 && uVPAData::c.ltype == uVPAData::LockS) {
          uVPA3::SetEnemy();
          uVPA2::InitObjList();
          uVPA2::ObjList();
        } else if (uVPAData::c.ltype == uVPAData::LockM) {
          uVPA2::ChangeSweepBeams();
        }
        break;
      }
      // f
      case 102: {
        if (uVPAData::c.RWMode && uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr) {
          if (uVPAData::v.lbase == nullptr) {
            uVPA3::SetFCode(uVPAData::Pl, uAuxF::No);
          } else {
            uVPA3::FixOrRecycle(1);
          }
        } else if (uVPAData::c.ltype == uVPAData::LockS) {
          if (rt::nn(uVPAData::v.lship)->hull != -1 && rt::nn(uVPAData::v.lship)->owner != uVPAData::v.player && !uVPAData::c.IsData[rt::nn(uVPAData::v.lship)->owner]) {
            uVPA3::ForgetShip();
          } else if (uVPAData::c.RWMode && uVPAData::c.distlock == 0 && rt::nn(uVPAData::v.lship)->owner == uVPAData::v.player) {
            uVPA3::SetFCode(uVPAData::Sh, uAuxF::No);
            uVPA2::InitObjList();
            uVPA2::ObjList();
            uVPAData::ChangeData(uVPAData::Sh, uVPAData::c.lock & uVPAData::LockLo);
          }
        }
        break;
      }
      // ^f
      case 6: {
        if (uVPAData::c.RWMode && (uVPAData::c.ltype == uVPAData::LockP || uVPAData::c.ltype == uVPAData::LockS)) {
          if (uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr && uVPAData::v.lbase == nullptr) {
            uVPA3::SetFCode(uVPAData::Pl, uAuxF::No);
          } else if (uVPAData::c.distlock == 0 && uVPAData::v.lship != nullptr && rt::nn(uVPAData::v.lship)->owner == uVPAData::v.player) {
            uVPA3::SetFCode(uVPAData::Sh, uAuxF::No);
          }
        }
        break;
      }
      // g
      case 103: {
        uVPA2::AlignWayPoint();
        break;
      }
      // h
      case 104: {
        if (uVPAData::c.ltype == uVPAData::LockS && rt::nn(uVPAData::v.lship)->hull == -1 && rt::nn(uVPAData::v.lship)->mass != -1) {
          uVPA3::InputHull();
        }
        break;
      }
      // ^h
      case 8: {
        if (uVPAData::v.Addon.NU && uNuGame::c.NuShowB && uVPA2::SecCtrlH() && uVPA2::SecUnderPtr(uAuxF::No) >= 0) {
          uVPA2::SecCircle();
          uVPA2::MouseMove();
          uScreen::c.ch = 0;
        } else if ((uKeyboard::KbdFlags() & uKeyboard::KbdCtrl) != 0) {
          uVPA3::DrawHYPCircles();
        }
        break;
      }
      // i
      case 105: {
        if (uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today && uVPAData::c.distlock == 0 && uVPAData::c.ltype == uVPAData::LockS && uVPA2::v.PlanN != 0 && uVPAData::v.lship != nullptr && (rt::nn(uVPAData::v.lship)->damage > 0 || (rt::nn(uVPAData::v.lship)->hull != -1 && rt::nn(uVPAData::v.lship)->crew != uVPAData::v.Hulls[rt::nn(uVPAData::v.lship)->hull].crew))) {
          // 4.1.80: hull not known
          uVPA3::FixOrRecycleShip(uVPA2::v.PlanN, 1, uVPAData::c.lock & uVPAData::LockLo);
        } else if (uVPAData::v.Addon.Orbiter) {
          uVPA4::Orbiter();
        }
        break;
      }
      // remaining semicolon from above
      // l
      case 108: {
        if (uVPAData::c.RWMode && uVPAData::c.distlock == 0 && uVPAData::c.ltype == uVPAData::LockS) {
          uVPA3::LoadForBuild();
        }
        break;
      }
      // m
      case 109: {
        if (uVPAData::c.RWMode && uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr && uVPAData::v.lbase == nullptr) {
          uVPA3::BuildStructures(uVPAData::_Mine);
        } else if (uVPAData::c.RWMode && uVPAData::c.distlock == 0 && uVPAData::c.ltype == uVPAData::LockS) {
          uVPA3::SetMission();
          uVPA2::InitObjList();
          uVPA2::ObjList();
        }
        break;
      }
      // n
      case 110: {
        if (uVPA2::ForeignLoad()) {
          ;
        } else {
          // 4.1.84
          if ((rt::abs32(uVPAData::c.distlock) & uVPAData::LockHi) == uVPAData::LockS) {
            uVPA2::NextPoint();
          } else if (uVPAData::c.RWMode && uVPAData::c.distlock == 0 && uVPAData::c.ltype == uVPAData::LockS) {
            uVPA3::SetName();
          } else if (uVPAData::c.RWMode && uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr && rt::nn(uVPAData::v.lplan)->build == 1) {
            uBuilding::PretendBase();
          }
        }
        break;
      }
      // 4.1.80: nil
      // o
      case 111: {
        if (uVPAData::c.RWMode && uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lbase != nullptr) {
          uVPA3::SetBaseOrder();
        } else if (uVPAData::c.RWMode && (uVPAData::c.ltype == uVPAData::LockS || uVPAData::c.ltype == uVPAData::LockP)) {
          uVPA3::OKShip(1);
        }
        break;
      }
      // O
      case 79: case 129: {
        if (uVPAData::c.RWMode && (uVPAData::c.ltype == uVPAData::LockS || uVPAData::c.ltype == uVPAData::LockP)) {
          uVPA3::OKShip(2);
        }
        break;
      }
      // ^o,^u: 4.1.30 - VPA64.INI and VPA64ADDON.INI are edited from the VPA64 Suite
      // ^v
      case 22: {
        uVPA4::ShowTeleport();
        break;
      }
      // ^k
      case 11: {
        if (uVPAData::v.Addon.NU && uNuGame::c.NuShowB) {
          uVPA2::SecLabel();
          uVPA2::MouseMove();
          uVPA2::DrawMap(uAuxF::Yes);
        }
        break;
      }
      // 4.1.42
      // ^l: 4.1.73: A6 - planet connections (extfeat) also on layer B; the slice homeworld is Ctrl-J
      // ^w: 4.1.30 - the Common Mistakes INI is edited from the VPA64 Suite
      // p
      case 112: {
        if (uVPAData::c.lock > 0 && uVPA2::v.PlanN != 0) {
          if (uVPAData::c.ltype != uVPAData::LockP || uVPAData::v.lbase != nullptr) {
            uVPAData::v.lbase = nullptr;
            uVPAData::c.force = uVPA2::v.PlanN | uVPAData::LockP;
            uVPA2::MouseLtPress();
          } else if (uVPAData::v.Addon.Teleport && uVPAData::v.turn == uVPAData::c.today && (uVPAData::c.lock & uVPAData::LockLo) > 0 && (uVPAData::c.lock & uVPAData::LockLo) <= uVPACC::NUM_PLANETS && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[uVPA2::v.PlanN] != nullptr) {
            if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[uVPA2::v.PlanN] != nullptr || (rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->planet[uVPA2::v.PlanN])->build == 1 && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->base[uVPA2::v.PlanN] == nullptr)) {
              uVPA4::GetTeleport(uVPA2::v.PlanN);
              uVPA2::DrawMap(uAuxF::Yes);
            }
          }
        }
        break;
      }
      // ~p
      case 6400: {
        if (uVPAData::c.RWMode) {
          uVPA3::ChangePassword();
        }
        break;
      }
      case 12800: {                                          // 1.0.31: Alt-M: mines on the way counted from the other end
        if (uVPAData::PassageRec* pa = uVPAData::c.ltype == uVPAData::LockS ? uVPAData::FindPassage(uVPAData::v.TTurn, uVPAData::c.lock & uVPAData::LockLo) : nullptr; pa != nullptr) {
          const Bool drawn = uVPAData::c.DSdrawn;
          if (drawn) {
            uVPA2::DrawPath();
          }
          pa->fromend = 1 - pa->fromend;
          if (uVPAData::v.turn == uVPAData::c.today) {
            uVPAData::c.DataChg = uAuxF::Yes;
          }
          if (drawn) {
            uVPA2::DrawPath();
          }
        }
        break;
      }
      // ~c
      case 11776: {
        uVPA4::MyCalc();
        break;
      }
      // Quapla Rechner
      // ^p
      case 16: {
        uVPA3::PBPInfo();
        break;
      }
      // _q
      case 81: {
        if (uVPAData::c.ltype == uVPAData::LockS && uVPAData::v.lship != nullptr) {
          uVPA2::DisplayShipFunctions(uVPAData::v.lship);
        }
        break;
      }
      // r
      case 114: {
        if (uVPAData::c.RWMode && uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr) {
          if (uVPAData::v.lbase == nullptr) {
            uVPA3::SetFCode(uVPAData::Pl, uAuxF::Yes);
          } else {
            uVPA3::FixOrRecycle(2);
          }
        } else if (uVPAData::c.RWMode && uVPAData::c.ltype == uVPAData::LockS && uVPAData::v.lship != nullptr && uVPAData::c.distlock == 0) {
          uVPA3::SetFCode(uVPAData::Sh, uAuxF::Yes);
          uVPA2::InitObjList();
          uVPA2::ObjList();
        } else if (uVPAData::c.ltype == uVPAData::LockA && uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today && uVPAData::c.distlock == 0) {
          uVPA2::SetMarkRadius();
        } else if (uVPAData::c.ltype == uVPAData::LockM) {
          uVPA3::AdjustMinefieldRadius();
        }
        break;
      }
      // ^q
      case 17: {
        if (uVPAData::c.RWMode && (uVPAData::c.ltype == uVPAData::LockP || uVPAData::c.ltype <= uVPAData::LockS)) {
          if (uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr && uVPAData::v.lbase == nullptr) {
            uVPA3::SetFCode(uVPAData::Pl, uAuxF::Yes);
          } else if (uVPAData::c.distlock == 0 && uVPAData::v.lship != nullptr && rt::nn(uVPAData::v.lship)->owner == uVPAData::v.player) {
            uVPA3::SetFCode(uVPAData::Sh, uAuxF::Yes);
            uVPA2::InitObjList();
            uVPA2::ObjList();
          }
        }
        break;
      }
      // ~q
      case 4096: {
        if (uVPAData::c.RWMode && uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr && uVPAData::v.lbase == nullptr) {
          uVPA3::RandAllPCodes();
        }
        break;
      }
      // 4.1.82: was Alt-R
      // ~r
      case 4864: {
        return;
        break;
      }
      // 4.1.82: planet manager
      // s
      case 115: {
        if (uVPAData::c.RWMode && uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr && uVPAData::v.lbase == nullptr) {
          uVPA3::SellSupp();
        } else if (uVPAData::c.ltype == uVPAData::LockM) {
          uVPA2::ChangeAmmoBeams(-1);
        } else if (uVPAData::c.RWMode && uVPAData::c.ltype == uVPAData::LockS) {
          uVPA2::ChangeSweepBeams();
        }
        break;
      }
      // ^s
      case 19: {
        uVPA2::ResetMouseAndVideo();
        break;
      }
      // t
      case 116: {
        if (uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr) {
          if (uVPAData::v.lbase != nullptr) {
            if (uVPAData::c.RWMode) {
              uVPA3::UpgradeBaseTech();
            }
          } else if (uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today && rt::nn(uVPAData::v.lplan)->owner == uVPAData::v.player) {
            uVPA4::SetTaxes(uAuxF::Yes, rt::nn(uVPAData::v.lplan)->Ntax);
          } else {
            uVPA3::CalcTaxes();
          }
        } else if (uVPAData::c.ltype == uVPAData::LockA && uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today && uVPAData::c.distlock == 0) {
          uVPA2::AssignMarkText();
        } else if (uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today && uVPAData::c.distlock == 0 && uVPAData::c.ltype == uVPAData::LockS && uVPA2::v.ShipN > 1) {
          uVPA3::TransferCargo(uVPAData::Sh);
        } else if (uVPAData::c.ltype == uVPAData::LockM) {
          uVPA2::ChangeMineBeams();
        }
        break;
      }
      // ^t
      case 20: {
        if (uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr && uVPAData::v.lbase == nullptr) {
          uVPA3::CalcTaxes();
        }
        break;
      }
      // u
      case 117: {
        if (uVPAData::c.RWMode && uVPAData::c.distlock == 0 && uVPAData::c.ltype == uVPAData::LockS) {
          uVPA3::UnloadShip(uVPAData::c.lock & uVPAData::LockLo);
        } else if (uVPAData::c.ltype == uVPAData::LockM) {
          uVPA3::AdjustMinefieldUnits();
        }
        break;
      }
      // k
      case 107: {
        if (uVPAData::c.RWMode && uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr && uVPAData::v.lbase == nullptr) {
          if (rt::nn(uVPAData::v.lplan)->owner == uVPAData::v.player && uVPAData::v.turn == uVPAData::c.today) {
            uManager::MgrEdit(uVPAData::c.lock & uVPAData::LockLo);
            uVPA2::DrawMap(uAuxF::Yes);
            uVPA4::PlanetInfo();
            uVPA2::ObjList();
          }
        }
        break;
      }
      // 4.1.18, was Alt+F in 4.1.16
      // ~u
      case 5632: {
        if (uVPAData::c.RWMode && uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr && uVPAData::v.lbase == nullptr) {
          uVPA3::UnloadAllShips();
        }
        break;
      }
      // w
      case 119: {
        if (uVPAData::c.RWMode && uVPAData::c.distlock == 0 && uVPAData::c.ltype == uVPAData::LockS) {
          uVPA3::SetWarp();
          uVPA2::InitObjList();
          uVPA2::ObjList();
        }
        break;
      }
      // x
      case 120: {
        if (uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lplan != nullptr && uVPAData::v.lbase == nullptr) {
          if (uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today && rt::nn(uVPAData::v.lplan)->owner == uVPAData::v.player) {
            uVPA4::SetTaxes(uAuxF::No, rt::nn(uVPAData::v.lplan)->Ctax);
          }
        }
        break;
      }
      // _x
      case 88: {
        uScreen::c.showX = !uScreen::c.showX;
        uScreen::WriteShows();
        uVPA2::MouseMove();
        uVPA2::DrawMap(uAuxF::Yes);
        break;
      }
      // ~x
      case 11520: {
        return;
        break;
      }
      // y
      case 121: {
        if (uVPAData::c.RWMode) {
          if (uVPAData::c.distlock == 0 && uVPAData::c.ltype == uVPAData::LockS) {
            uVPA3::BuyShipTF();
          } else if (uVPAData::c.ltype == uVPAData::LockP && uVPAData::v.lbase != nullptr) {
            uVPA3::BuyBaseTF();
          }
        }
        break;
      }
      // z
      case 122: {
        uVPA2::CenterMap(uScreen::v.mmx, uScreen::v.mmy, uAuxF::Yes);
        break;
      }
      // ^z
      case 26: {
        uVPA3::ResetShipsInWarp();
        break;
      }
      // f1
      case 15104: {
        return;
        break;
      }
      // _f1
      case 21504: {
        uBuilding::ShowPlanetNextTurn();
        break;
      }
      // ^f1
      case 24064: {
        return;
        break;
      }
      // 4.1.73: A3 - details of a wormhole / ship experience (vpa.pas)
      // ~f1
      case 26624: {
        uVPA4::ShowRules();
        break;
      }
      // _f2
      case 21760: {
        uBuilding::ShowShipsNextTurn();
        break;
      }
      // f2
      case 15360: {
        return;
        break;
      }
      // f3
      case 15616: {
        return;
        break;
      }
      // _f3
      case 22016: {
        if (uVPAData::c.RWMode && uVPAData::c.lock != 0) {
          return;
        }
        break;
      }
      // f4
      case 15872: {
        return;
        break;
      }
      // ~f4
      case 27392: {
        return;
        break;
      }
      // f5
      case 16128: {
        return;
        break;
      }
      // f6 is reserved for planet sim
      // f6
      case 16384: {
        uPlansim::PlanSimDo();
        uVPA2::DrawMap(uAuxF::Yes);
        break;
      }
      // f7
      case 16640: {
        uVPA3::FindPlanet();
        break;
      }
      // _f7
      case 23040: {
        uVPA3::FindShip();
        break;
      }
      // f8
      case 16896: {
        uVPA3::FindShip();
        break;
      }
      // Since nobody finishes Task, i will reput it after 10 Years ;)
      // f9
      case 17152: {
        uVPA3::DrawUserCircle();
        break;
      }
      // _f9
      case 23552: {
        uVPA3::DrawMineCircle();
        break;
      }
      // ~f9
      case 28672: {
        uVPA3::DrawMineCircleRadius();
        break;
      }
      // f10
      case 17408: {
        return;
        break;
      }
      // ~d
      case 8192: {
        return;
        break;
      }
      // 4.1.21: diplomacy; 4.1.73: PHost / THost too
      // _f10
      case 23808: {
        uBuilding::ShowMinesim(0);
        break;
      }
      // $8500 F11 is the window switch (unit Keyboard) 4.1.75: go to turn = Alt-F2 only
      // ~f2
      case 26880: {
        uVPA3::GoTurn();
        break;
      }
      // 4.1.72: F11 can be the window switch
      // f12
      case 34304: {
        uScreen::FCodeHelp();
        break;
      }
      // _f11
      case 34560: {
        uVPA4::MyMax();
        break;
      }
      }
      // Write(ord(ch),' ',ch,' ',hi(ch),' ',lo(ch),' / ');         { for adding new functions - print keycode of unknown key
      uExtFeat::ExtFeatKeyHook(uScreen::c.ch);
      uScreen::v.LastActivityTime = uAuxF::Timer();
    }
    while (uScreen::c.mEvent != 0) {
      uScreen::c.ch = 0;
      uVPAData::v.mEv0 = uScreen::c.mEvent;
      uScreen::c.mEvent = 0;
      if (uScreen::c.AutoScroll && !uMouse::c.MouseProgPos && (((uMouse::v.MouseX < 8 || (uMouse::v.MouseX > uScreen::SMX - 8 && uMouse::c.MouseRawX <= uScreen::SMX + 62)) || uMouse::v.MouseY < 14) || uMouse::v.MouseY > 465) && uMouse::c.MouseRawX <= uScreen::SMX + 62) {
        // 4.0a7: top/bottom were 8 and 2 pixels; 4.1.5: not over the info panel
        uVPAData::v.mEv0 = uMouse::EvRtPress;
        uScreen::c.mEvent = uMouse::EvRtPress;
      }
      if (uVPAData::v.mEv0 != uMouse::EvMouseMove && uScreen::c.mEvent == 0) {
        uScreen::MouseOff();
      }
      switch (uVPAData::v.mEv0) {
      case uMouse::EvMouseMove: {
        if (uAuxF::Timer() < uVPAData::v.mt0 || uAuxF::Timer() >= (i64)uVPAData::v.mt0 + 5) {
          uVPA2::MouseMove();
        }
        break;
      }
      case uMouse::EvLtPress: {
        if (uVPAData::c.RWMode && ((uKeyboard::KbdFlags() & uKeyboard::KbdCtrl) != 0 || (uAuxF::Timer() >= uVPAData::v.mt1 && uAuxF::Timer() <= (i64)uVPAData::v.mt1 + 5))) {
          uVPA2::SetWayPoint();
          uScreen::c.mEvent = 0;
        } else {
          uVPA2::MouseLtPress();
        }
        uVPAData::v.mt0 = uAuxF::Timer();
        uVPAData::v.mt1 = uVPAData::v.mt0;
        break;
      }
      case uMouse::EvRtPress: {
        if (uScreen::c.mEvent != 0) {
          // 4.0a14: automatic scrolling in small steps
          uVPA2::pc.scrDt = (i64)uTPCompat::MsTimer() - uVPA2::pc.LastScrollMs;
          if (uVPA2::pc.scrDt >= 20 || uVPA2::pc.scrDt < 0) {
            if (uVPA2::pc.scrDt > 110 || uVPA2::pc.scrDt < 0) {
              uVPA2::pc.scrDt = 110;
            }
            uVPA2::pc.ScrollStep = uAuxF::Max(1, (20 * (i64)uVPA2::pc.scrDt + 55) / 110);
            uVPA2::MouseRtPress();
            uVPA2::pc.LastScrollMs = uTPCompat::MsTimer();
            uVPAData::v.mt0 = uAuxF::Timer();
          } else {
            uTPCompat::PreciseDelay(1.0);
          }
        } else if (uAuxF::Timer() < uVPAData::v.mt0 || uAuxF::Timer() >= (i64)uVPAData::v.mt0 + 2) {
          uVPA2::MouseRtPress();
          uVPAData::v.mt0 = uAuxF::Timer();
        }
        break;
      }
      case uMouse::EvCtPress: {
        if ((uKeyboard::KbdFlags() & uKeyboard::KbdShft) != 0) {
          uVPA2::Zoom(255);
        } else if ((uKeyboard::KbdFlags() & uKeyboard::KbdCtrl) != 0) {
          uVPA2::Zoom(0);
        } else {
          uVPA2::Zoom(1);
        }
        uVPAData::v.mt0 = uAuxF::Timer();
        break;
      }
      }
      if (uVPAData::v.mEv0 != uMouse::EvMouseMove && uScreen::c.mEvent == 0) {
        uScreen::MouseOn();
      }
      uVPAData::v.mEv0 = 0;
      uScreen::v.LastActivityTime = uAuxF::Timer();
    }
    if (uScreen::c.ScreenSaverTime > 0 && uAuxF::Timer() > (i64)uScreen::v.LastActivityTime + uScreen::c.ScreenSaverTime) {
      uScreen::c.ch = 13;
      return;
    }
    if (uScreen::c.showC && uAuxF::Timer() > (i64)uScreen::v.LastClockTime + 750) {
      uScreen::ShowClock();
      uScreen::v.LastClockTime = uAuxF::Timer();
    }
  } while (true);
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
