// Part of GodPlanets. First version translated from vpa64/src/vpa/screen.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// *******************************************************************
// * SCREEN.PAS - Main Part - Screen Output
// *
// * $Id: screen.pas,v 1.69 2014/01/11 11:40:04 sfplanets Exp $
// *
// *
// *******************************************************************
#pragma once
#include "rt.h"
#include <string>
#include <vector>
#include "TPCompat.h"
#include "ptcgraph.h"
#include "gp_screen.h"
#include "AuxF.h"
#include "StrF.h"
#include "Mouse.h"
#include "VPAData.h"
#include "Ini.h"
#include "VPA2.h"
namespace GodPlanet {
namespace uScreen {
// layout: MX0 first column of text in the right panel, SMX last column of the map, SRX last column of the
// screen, SCX middle of the map; on full pages those of the old 640 columns (scr::page)
using scr::MX0; using scr::SMX; using scr::SRX; using scr::SCX;
struct VPAScr;
constexpr int NRatios = 6;
constexpr int PNRatio = 3;
constexpr int GWRatio = 4;
constexpr int NShows = 16;
constexpr int NShowmax = 20;
constexpr int VPASCR_Size = 297;
constexpr int DefaultHilite = 8;
constexpr int gmVesa640x480x256 = 3;
enum ColorType : u8 { _P_, _B_, _S_, _M_ };
using ColorProf = rt::Arr<u8,0,3>;
#pragma pack(push,1)
struct VPAScr {
  u8 ratioN;
  i16 x0, y0;
  u8 showS, showE, showM, showI, showU, showA, showT, showP, showG, showL, showX, showC, showF, showY, showW, showN, showV;
  Bool res3, res4, res5;
  i16 force;
};
#pragma pack(pop)
static_assert(sizeof(VPAScr)==27);
using menutext = rt::PStr<50>;
using TProcAnon = void (*)();
using TMenuQProc = uScreen::TProcAnon;
void EGAVGADriverProc();
void SmallFontProc();
void CloseGraphics();
void PortSetGraphMode(i16 mode);
void PortRestoreCrtMode();
void PortPutPic(i16 x, i16 y, void* bitmap, u16 mode);
void PortSavePalette();
void PortRestorePalette();
void WaitRetrace();
void WriteXY(u8 x, u8 y, rt::PStr<255> s);
void WriteXYAttr(u8 x, u8 y, rt::PStr<255>& s);
void MakeNumDots(i16 x, i16 y, i16 c_, i32 num);
void MouseMotionHandler();
void MouseHandler();
void MouseOff();
void MouseOn();
void ResetMouse();
void MoveMouseTo(i16 x, i16 y);
void Clear(i16 x1, i16 y1, i16 x2, i16 y2);
rt::PStr<40> GetStr(i16 x, i16 y, u8 l);
rt::PStr<40> GetStrMore(i16 x, i16 y, u8 l, rt::PStr<40> ss);
void NewMenu();
void SaveMenu(void*& m);
void RestoreMenu(void* m);
i32 MenuSize(u16 x, u16 y, u16 x2, u8 h, Bool SaveScr);
void AddMenuItem(rt::PStr<50> t, u8 color, Bool sort);
void ChooseMenu(u16 x, u16 y, u16 x1, u16 x2, u8 h, u8 c_, u8 c1, u8 v0, Bool AskVal, Bool SaveScr, i16 hlp);
void ArrowBlink(i16 x, i16 y);
void WriteTurn(u16 turn);
void WriteShows();
void WriteFreeMem();
void InitRatios();
void WholeMap();
// planet screen: place of the values behind the ":", end of the first column, right end of the change, line, column of the next turn
constexpr int PVal = 88, P1 = 144, PChg = 198, PLin = 199;
extern Bool PlanNext;   // the columns F'cast and T+1 are shown
i16 HappyX(i16 h);
void HalfPage();
extern std::vector<std::string>* MenuTap;                 // set: menus are not shown, their lines go there (AiExport)
void WrapXY(i16& x, i16& y);
void WrapWayPoint(i16 x, i16 y, i16& mx, i16& my);
void Scr2Abs(i16 sx, i16 sy, i16& ax, i16& ay);
Bool Abs2Scr(i16 ax, i16 ay, i16& sx, i16& sy);
i16 EnterHull(i16 x, i16 y, i16 ha0, Bool restore);
i16 EnterHullSim(i16 x, i16 y, i16 cur, Bool restore);
i16 EnterEngine(i16 x, i16 y, i16 ha0, Bool restore);
i16 EnterBeam(i16 x, i16 y, i16 ha0, Bool restore);
i16 EnterTorp(i16 x, i16 y, i16 ha0, Bool restore);
void DrawHelpPrompt();
void DrawRightScreen();
void ClearInfo();
void PressAnyKey();
Bool YesNo();
void Help();
void FCodeHelp();
void ScrToBuf();
void ScrFromBuf();
void WriteFCode(i16 x, i16 y, u8 c_, uVPAData::fcstr fc);
void WriteCoord();
void WriteHChange(Bool nat);
void WriteMaxPop(i16 cpos, i32 cdiff, i32 sdiff, i32 fdiff);
void WriteBaseNeed(i16 y, i32 dT, i32 dD, i32 dM, i32 dF);
void WriteDiskFood(i16 y, i32 cdiff, i32 sdiff, i32 fdiff);
void WritePlanCombatStrength(i16 n);
void SayFuel();
void DrawGravityWell(i16 x, i16 y);
void DrawGravityWellEnv(i16 x, i16 y);
Bool WellHypShip();
void LoadAlternateFont();
Bool CyrillicFont();
void ShowClock();
void DisplayHullfuncs(const uVPAData::THullFuncQueryResult& qr, Bool build, i16 highpl, i16 highlvl);
#pragma pack(push,1)
struct V_ {
  rt::Arr<uScreen::ColorProf,0,13> RaceColor;
  i16 MenuValue;
  rt::PStr<50> MenuString;
  u16 MenuKey;
  i32 MenuData;
  i16 MenuData2;
  void* BrownC;
  void* Cross0;
  i16 ratio1;
  i16 ratio2;
  i16 cx0;
  i16 cy0;
  i16 mmx;
  i16 mmy;
  i16 lx;
  i16 ly;
  u8 GetStrKey;
  rt::File helpfile;
  rt::Arr<uScreen::VPAScr,1,10> ScreenPos;
  i32 LastActivityTime;
  i32 LastClockTime;
  i16 OldX;
  i16 OldY;
  uScreen::TProcAnon MenuQHook;
  uScreen::VPAScr ScrBuf;
  Bool WellHypDrawn;
};
#pragma pack(pop)
extern V_ v;
#pragma pack(push,1)
struct C_ {
  u8 cPInfo = uptcgraph::LightGreen;
  u8 cOPInfo = uptcgraph::Green;
  u8 cBInfo = uptcgraph::LightBlue;
  u8 cSInfo = uptcgraph::Cyan;
  u8 cIInfo = uptcgraph::Green;
  u8 cWInfo = uptcgraph::Magenta;
  u8 cUInfo = uptcgraph::Magenta;
  u8 cmPNeut = uptcgraph::White;
  u8 cmIWeak = uptcgraph::Green;
  u8 cmIMod = uptcgraph::Yellow;
  u8 cmIDang = uptcgraph::Red;
  u8 cmWorm = uptcgraph::LightRed;
  u8 cmRoute = uptcgraph::Magenta;
  u8 cmTow = uptcgraph::Yellow;
  u8 cmTrace = uptcgraph::Magenta;
  u8 cmDist = uptcgraph::Brown;
  u8 cMsg = uptcgraph::Cyan;
  u8 cMsgHL1 = uptcgraph::Yellow;
  u8 cMsgHL2 = uptcgraph::White;
  u8 cMsgHL3 = uptcgraph::LightMagenta;
  u8 cMsgKilled = uptcgraph::DarkGray;
  u8 cActive = uptcgraph::White;
  u8 cNonActive = uptcgraph::DarkGray;
  Bool AutoScroll = uAuxF::On;
  Bool StickyMouse = uAuxF::On;
  i16 StickyMouseRange = 1;
  Bool LargePlanets = uAuxF::On;
  Bool PlanetNames = uAuxF::On;
  Bool UseSmallFont = uAuxF::On;
  i32 ScreenSaverTime = 5400;
  Bool BadVideoOrMouse = uAuxF::No;
  Bool AutoUseGravity = uAuxF::No;
  Bool DullMissions = uAuxF::No;
  Bool ShowFinalHappy = uAuxF::No;
  Bool AltWormholes = uAuxF::No;
  Bool ShowMaxPop = uAuxF::No;
  Bool ShowCombatStrength = uAuxF::No;
  Bool ShowMineTrack = uAuxF::No;
  uMouse::PointerShape CrossPointer = {{{{65279, 65279, 65279, 65279, 65279, 65279, 65535, 897, 65535, 65279, 65279, 65279, 65279, 65279, 65279, 65535}}, 
        {{256, 256, 256, 256, 256, 256, 0, 64638, 0, 256, 256, 256, 256, 256, 256, 0}}}};
  Bool GrMode = uAuxF::No;
  u8 GrMode0 = 3;
  u16 TextAttr = uptcgraph::White;
  i16 MapX0 = 1000;
  i16 MapY0 = 3000;
  i16 MapSize = 2000;
  i16 MapSSize = 479;
  Bool MapWrap = uAuxF::No;
  Bool ExplMap = uAuxF::No;
  rt::Arr<rt::Arr<i16,1,2>,1,6> Ratios = {{{{2000, 479}}, {{2, 1}}, {{1, 1}}, {{1, 2}}, {{1, 4}}, {{1, 16}}}};
  u8 ratioN = 1;
  i16 x0 = 0;
  i16 y0 = 0;
  Bool showS = uAuxF::Yes;
  Bool showE = uAuxF::Yes;
  Bool showM = uAuxF::Yes;
  Bool showI = uAuxF::Yes;
  Bool showU = uAuxF::Yes;
  Bool showA = uAuxF::Yes;
  Bool showT = uAuxF::No;
  Bool showP = uAuxF::Yes;
  Bool showG = uAuxF::No;
  Bool showL = uAuxF::No;
  Bool showX = uAuxF::No;
  Bool showC = uAuxF::No;
  Bool showF = uAuxF::Yes;
  u8 showY = 0;
  Bool showCore = uAuxF::Yes;                              // 1.0.33: Shift-Y, the minerals in the core as a full circle
  u8 showW = 0;
  Bool showN = uAuxF::No;
  Bool showV = uAuxF::No;
  Bool showR3 = uAuxF::No;
  Bool showR4 = uAuxF::No;
  Bool showR5 = uAuxF::No;
  Char GetStrPwdChar = 0x00;
  u8 GetStr1stKey = 0;
  u8 MenuHiliteColor = uScreen::DefaultHilite;
  u16 mEvent = 0;
  Bool mdraw = uAuxF::No;
  u16 ch = 0;
  u16 ForceKey = 0;
  i16 helpscr = 0;
  rt::PStr<79> HelpName = rt::PStr<79>(rt::lit("VPA64.HLP"));
  rt::PStr<79> ResName = rt::PStr<79>(rt::lit("RESOURCE.PLN"));
  rt::PStr<79> FontName = {};
  i16 glx = 0;
  i16 gly = 0;
  rt::PStr<24> VPASCR_INI = {};
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
