// Part of GodPlanets. First version translated from vpa64/src/vpa/vpadata.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// *******************************************************************
// * VPADATA.PAS - Mainpart DATA Structures
// *
// * ${Id}: vpadata.pas,v 1.119 2016/07/16 07:55:40 sfplanets Exp $
// *
// *******************************************************************
#pragma once
#include <vector>
#include "rt.h"
#include "TPCompat.h"
#include "Mouse.h"
#include "AuxF.h"
#include "StrF.h"
#include "ptcgraph.h"
#include "Config.h"
namespace GodPlanet {
namespace uVPAData {
struct PRec;
struct BRec;
struct SRec;
struct STRec;
struct SVRec;
struct MRec;
struct MKRec;
struct IRec;
struct URec;
struct WRec;
struct EPln;
struct MapMark;
struct MineExplosionRecord;
struct ShipSortRecord;
struct RepairRec;
struct PassageRec;
struct TurnData;
struct TRec;
struct HullType;
struct EngType;
struct BeamType;
struct TorpType;
struct MITmisn;
struct TFullPrice;
struct DBlock;
struct TBlock;
struct Addon;
struct VCRData_dd_e;
struct VCRData;
struct PDRec;
struct BDRec;
struct THullFuncQueryResult;
struct TIonDrag;
constexpr int VerNum = 383;
constexpr int NUM_SHIPS = 2047;
constexpr int NUM_RACES = 12;
constexpr int RACE_UNKNOWN = 13;
constexpr int NUM_PLANETS = 2047;
constexpr rt::SV Version = rt::lit("4.1.85");
constexpr int NUM_MINES = uVPAData::NUM_PLANETS;
constexpr int NUM_MAX = uVPAData::NUM_SHIPS;
constexpr int NUM_HULLS = 255;
constexpr int MAX_RH = uVPAData::NUM_HULLS;
constexpr int EP_Activity = 7;
constexpr int EP_Base = 128;
constexpr int EP_NoBase = 64;
constexpr int NP_Owner = 1;
constexpr int NP_NTDM_Funds = 2;
constexpr int NP_MFD_FCode = 4;
constexpr int NP_CPop = 8;
constexpr int NP_NRace_NPop = 16;
constexpr int NP_Climate = 32;
constexpr int NP_Base = 64;
constexpr int NP_Supplies = 128;
constexpr int NP_See_It = 191;
constexpr int MarkMaskMax = 15;
constexpr int NO_COLOR = 0;
constexpr int COLOR_SHIP_BEFORE_PLANET = uptcgraph::Blue;
constexpr int COLOR_SHIP_AFTER_PLANET = uptcgraph::Green;
constexpr int COLOR_SHIP_NO_FUEL = uptcgraph::Red;
constexpr int COLOR_SHIP_NO_FC = uptcgraph::Yellow;
constexpr int COLOR_SHIP_NO_FIGHT = uptcgraph::Brown;
constexpr int COLOR_SHIP_PASSIVE = uptcgraph::White;
constexpr int COLOR_SHIP_OWN_DESIGN = uptcgraph::Green;
constexpr int COLOR_SHIP_TOWED = uptcgraph::Green;
constexpr int COLOR_SHIP_TOWED_BY_TWO_SHIPS = uptcgraph::Red;
constexpr int COLOR_SHIP_TOWED_HAS_WARP = uptcgraph::Yellow;
constexpr int COLOR_SHIP_TOWING = uptcgraph::Green;
constexpr int ShipSortTableMaxType = 3;
constexpr int MIT_I = 32768;
constexpr int MIT_T = 1;
constexpr int DBHeadLen = 15;
constexpr int PRecordSize = 85;
constexpr int BRecordSize = 156;
constexpr int SRecordSize = 107;
constexpr int STRecordSize = 34;
constexpr int MRecordSize = 8;
constexpr int IRecordSize = 12;
constexpr int URecordSize = 78;
constexpr int T_TAG = 1314018644;
constexpr int P_TAG = 1312902224;
constexpr int B_TAG = 1163084098;
constexpr int S_TAG = 1346979923;
constexpr int M_TAG = 1162758477;
constexpr int I_TAG = 1397641033;
constexpr int U_TAG = 1397704277;
constexpr int W_TAG = 1297239895;
constexpr int E_TAG = 1313624133;
constexpr int N_TAG = 1313624142;
constexpr int A_TAG = 1263681869;
constexpr int V_TAG = 1397900118;
constexpr int IM_TAG = 1196641609;
constexpr int OM_TAG = 1196641615;
constexpr int MO_TAG = 1330074445;
constexpr int PP_TAG = 1397768784;
constexpr int VE_TAG = 1397900630;
constexpr int PH_TAG = 1414744144;
constexpr int PW_TAG = 1397965136;
constexpr int SC_TAG = 1380926291;
constexpr int RE_TAG = 1397114194;
constexpr int XY_TAG = 1280334168;
constexpr int PEXP_TAG = 1347962192;
constexpr int SEXP_TAG = 1347962195;
constexpr int BQ_TAG = 1363430466;
constexpr int NS_TAG = 1129534798;
constexpr int FL_TAG = 1162627398;
constexpr int RP_TAG = 1380992338;
constexpr int MP_TAG = 1396789325;                         // 1.0.31: MPAS, as in VPA-Linux
constexpr int HX_TAG = 1481397576;
constexpr int DBFileN = 6;
constexpr int LockLo = 2047;
constexpr int LockHi = 30720;
constexpr int LockP = 2048;
constexpr int LockS = 4096;
constexpr int LockB = 16384;
constexpr int LockM = 6144;
constexpr int LockI = 8192;
constexpr int LockA = 10240;
constexpr int LockW = 12288;
constexpr int LockU = 14336;
constexpr int LockX = 18432;
constexpr int LockSkipS = 1;
constexpr int LockSkipP = 2;
constexpr int ReservedMemory = 30000;
constexpr int OldBRecSize = 158;
constexpr int EscMax = 400;
using IArr11 = rt::Arr<i16,1,11>;
using fcstr = rt::Arr<Char,1,3>;
using pptr = uVPAData::PRec*;
#pragma pack(push,1)
struct PRec {
  i16 when0;
  i16 when;
  i16 owner;
  uVPAData::fcstr fcode;
  i16 mines;
  i16 factories;
  i16 defense;
  i32 N, T, D, M;
  i32 colonists;
  i32 supplies;
  i32 funds;
  i32 Nc, Tc, Dc, Mc;
  i16 Nm, Tm, Dm, Mm;
  i16 Ctax, Ntax;
  i16 Cstat, Nstat;
  i16 Ngovt;
  i32 natives;
  i16 Nrace;
  i16 climate;
  i16 build;
};
#pragma pack(pop)
static_assert(sizeof(PRec)==87);
using bptr = uVPAData::BRec*;
#pragma pack(push,1)
struct BRec {
  i16 owner;
  i16 defense;
  i16 damage;
  i16 El, Hl, Wl, Tl;
  rt::Arr<i16,1,9> EE;
  rt::Arr<i16,1,255> HH;
  rt::Arr<i16,1,10> WW;
  rt::Arr<i16,1,11> LL, TT;
  i16 fighters;
  i16 fShip, fOp;
  i16 order;
  i16 cHl, cEl, cWl, cWn, cTl, cTn, cBn;
};
#pragma pack(pop)
static_assert(sizeof(BRec)==628);
using sptr = uVPAData::SRec*;
#pragma pack(push,1)
struct SRec {
  i16 when;
  i16 owner;
  uVPAData::fcstr fcode;
  i16 warp;
  i16 wx, wy;
  i16 x, y;
  i16 El, hull, Wl, weapons, bays, Tl, TFnum, launchers;
  i16 mission;
  i16 enemy;
  i16 tow_ship;
  i16 damage;
  i16 crew;
  i16 colonists;
  rt::Arr<Char,1,20> name;
  i16 fuel;
  i16 T, D, M, Sup;
  i16 CN, CT, CD, CM, CC, CS, CPl;
  i16 TN, TT, TD, TM, TC, TS, TSh;
  i16 intr_ship;
  i16 credits;
  i16 mass, mass1, mass2;
  i16 px1, py1, px2, py2;
  i16 ship_id;
};
#pragma pack(pop)
static_assert(sizeof(SRec)==123);
#pragma pack(push,1)
struct STRec {
  i16 owner;
  i16 warp;
  i16 x, y;
  i16 hull;
  i16 heading;
  rt::Arr<Char,1,20> name;
};
#pragma pack(pop)
static_assert(sizeof(STRec)==32);
#pragma pack(push,1)
struct SVRec {
  i16 x, y;
  i16 owner;
  i16 mass;
};
#pragma pack(pop)
static_assert(sizeof(SVRec)==8);
using mptr = uVPAData::MRec*;
#pragma pack(push,1)
struct MRec {
  i16 when;
  i16 x, y;
  i16 owner;
  i32 units;
  i16 web;
};
#pragma pack(pop)
static_assert(sizeof(MRec)==14);
#pragma pack(push,1)
struct MKRec {
  i16 x, y;
  i16 radius;
  i16 owner;
};
#pragma pack(pop)
static_assert(sizeof(MKRec)==8);
using iptr = uVPAData::IRec*;
#pragma pack(push,1)
struct IRec {
  i16 x, y;
  i16 radius;
  i16 voltage;
  i16 heading;
  u8 warp;
  Bool grow;
  i16 px1, py1, px2, py2;
};
#pragma pack(pop)
static_assert(sizeof(IRec)==20);
using uptr = uVPAData::URec*;
#pragma pack(push,1)
struct URec {
  i16 when;
  i16 color;
  rt::Arr<Char,1,20> name;
  rt::Arr<rt::Arr<Char,1,20>,1,2> info;
  i16 x, y;
  i16 warp;
  i16 heading;
  i16 rangeP;
  i16 rangeS;
  i16 radius;
  i16 parent;
  i16 px1, py1, px2, py2;
};
#pragma pack(pop)
static_assert(sizeof(URec)==88);
using wptr = uVPAData::WRec*;
#pragma pack(push,1)
struct WRec {
  i16 when;
  i16 x, y;
  i16 mass;
  i16 stable;
};
#pragma pack(pop)
static_assert(sizeof(WRec)==10);
#pragma pack(push,1)
struct EPln {
  i16 when;
  u8 owner;
  u8 activity;
};
#pragma pack(pop)
static_assert(sizeof(EPln)==4);
enum MarkType : u8 { mrkNone, mrkFlag, mrkCircle, mrkCross, mrkSquare, mrkRhombe, mrkPoint, mrkRCircle, mrkLine, mrkDLine, mrkGrave, mrkCactus, mrkFlag1, mrkFlag2, mrkFlag3, mrkArrow1, mrkArrow2, mrkArrow3, mrkArrow4, mrkArrow5, mrkArrow6, mrkArrow7, mrkArrow8, mrkNe, mrkTr, mrkDu, mrkMo, mrkSkull };
#pragma pack(push,1)
struct MapMark {
  uVPAData::MarkType mtype;
  u8 color;
  i16 x, y;
  i16 bind;
  union {
    struct {
      u16 text;
      u8 xalg, yalg;
    };
    struct {
      u16 word0;
      u16 radius;
    };
    struct {
      i16 dx, dy;
    };
  };
};
#pragma pack(pop)
static_assert(sizeof(MapMark)==12);
using Marks = rt::Arr<uVPAData::MapMark,1,2047>;
using MineExplosionRecordPtr = uVPAData::MineExplosionRecord*;
#pragma pack(push,1)
struct MineExplosionRecord {
  u16 x1, y1, mid1;
  u16 x2, y2, mid2;
  i32 units;
  uVPAData::MineExplosionRecord* next;
};
#pragma pack(pop)
static_assert(sizeof(MineExplosionRecord)==24);
#pragma pack(push,1)
struct ShipSortRecord {
  u16 Id;
  u16 Key;
  u16 Key2;
  uVPAData::MarkType Icon;
  u8 Color;
};
#pragma pack(pop)
static_assert(sizeof(ShipSortRecord)==8);
using ShipSortArray = rt::Arr<uVPAData::ShipSortRecord,1,2047>;
using ShipExpData = rt::Arr<i8,1,2047>;
using PlanetExpData = rt::Arr<i8,1,2047>;
using BuildQData = rt::Arr<i16,0,2047>;
#pragma pack(push,1)
struct RepairRec {
  i16 sid, reason, unitid, damage, crew;
};
#pragma pack(pop)
static_assert(sizeof(RepairRec)==10);
using RepairArr = rt::Arr<uVPAData::RepairRec,1,2047>;
// 1.0.31: a ship that flew through mines of others (message of the host).  After VPA-Linux e590072 (Pablo Romano, promano)
#pragma pack(push,1)
struct PassageRec {
  i16 sid, ly;
  i16 msg;
  i16 fromend;                                             // 1: counted back from the arrival
};
#pragma pack(pop)
static_assert(sizeof(PassageRec)==8);
using PassageArr = rt::Arr<uVPAData::PassageRec,1,NUM_SHIPS>;
using boolptr = Bool*;
using tdptr = uVPAData::TurnData*;
#pragma pack(push,1)
struct TurnData {
  rt::Arr<uVPAData::PRec*,1,2047> planet;
  rt::Arr<uVPAData::BRec*,1,2047> base;
  rt::Arr<uVPAData::SRec*,1,2047> ship;
  rt::Arr<uVPAData::MRec*,1,2047> mines;
  rt::Arr<uVPAData::IRec*,1,50> ion;
  rt::Arr<uVPAData::WRec*,0,199> worm;
  rt::Arr<uVPAData::URec*,1,100> ufo;
  rt::Arr<uVPAData::EPln,1,2047> eplan;
  rt::Arr<u8,1,2047> newplan;
  rt::Arr<rt::Arr<i16,1,2>,1,2047> xyplan;
  i16 nmark;
  uVPAData::Marks* mark;
  u16 mtsize;
  uAuxF::ByteArr* mtext;
  i32 ipos, opos, vpos;
  i16 inum, onum, vnum;
  i32 mopos;
  uVPAData::ShipExpData* shipexp;
  uVPAData::PlanetExpData* planetexp;
  uVPAData::BuildQData* buildQ;
  i16 repnum;
  uVPAData::RepairArr* repair;
  i16 passnum;
  uVPAData::PassageArr* passage;
};
#pragma pack(pop)
static_assert(sizeof(TurnData)==86813);
using Score4 = rt::Arr<i16,1,4>;
using ScoreList = rt::Arr<uVPAData::Score4,1,11>;
using PBPList = rt::Arr<i16,1,11>;
using tptr = uVPAData::TRec*;
#pragma pack(push,1)
struct TRec {
  uVPAData::TRec* prev, *next;
  i16 turn;
  i32 fpos;
  Bool unk;
  uVPAData::ScoreList score;
  Bool IsPBP;
  uVPAData::PBPList PBP;
  uVPAData::TurnData* data;
};
#pragma pack(pop)
static_assert(sizeof(TRec)==142);
#pragma pack(push,1)
struct HullType {
  rt::Arr<Char,1,18> name;
  i16 pic;
  i16 maxmass;
  i16 T, D, M;
  i16 fuel;
  i16 crew;
  i16 engines;
  i16 mass;
  i16 tech;
  i16 cargo;
  i16 bays, launchers, weapons;
  i16 cost;
};
#pragma pack(pop)
static_assert(sizeof(HullType)==48);
#pragma pack(push,1)
struct EngType {
  rt::Arr<Char,1,18> name;
  i16 cost;
  i16 T, D, M;
  i16 tech;
  rt::Arr<i32,1,9> burn;
};
#pragma pack(pop)
static_assert(sizeof(EngType)==64);
#pragma pack(push,1)
struct BeamType {
  rt::Arr<Char,1,18> name;
  i16 cost;
  i16 T, D, M;
  i16 mass;
  i16 tech;
  i16 kill, expl;
};
#pragma pack(pop)
static_assert(sizeof(BeamType)==34);
#pragma pack(push,1)
struct TorpType {
  rt::Arr<Char,1,7> name;                                    // 1.0.22: was 6 ("Quantu")
  i16 cost, tcost;
  i16 T, D, M;
  i16 mass;
  i16 tech;
  i16 kill, expl;
};
#pragma pack(pop)
static_assert(sizeof(TorpType)==25);
using MITptr = uVPAData::MITmisn*;
#pragma pack(push,1)
struct MITmisn {
  uVPAData::MITmisn* next;
  i16 mission;
  rt::PStr<18> name;
  rt::PStr<12> iname, tname;
  u16 param;
};
#pragma pack(pop)
static_assert(sizeof(MITmisn)==57);
#pragma pack(push,1)
struct TFullPrice {
  i16 MC, Tri, Dur, Mol;
  i16 Supplies;
};
#pragma pack(pop)
static_assert(sizeof(TFullPrice)==10);
using T11Costs = rt::Arr<uVPAData::TFullPrice,1,11>;
#pragma pack(push,1)
struct DBlock {
  i32 tag;
  i32 size;
  i16 number;
};
#pragma pack(pop)
static_assert(sizeof(DBlock)==10);
using TimeStamp = rt::Arr<Char,1,18>;
#pragma pack(push,1)
struct TBlock {
  i32 tag;
  i32 size;
  i16 number;
  uVPAData::TimeStamp stamp;
  uVPAData::ScoreList score;
};
#pragma pack(pop)
static_assert(sizeof(TBlock)==116);
using TDistanceTable = rt::Arr<rt::Arr<u8,0,20>,1,168>;
using PDistanceTable = uVPAData::TDistanceTable*;
enum climate : u8 { Arctic, Cool, Warm, Tropic, Desert };
enum MFDtype : u8 { _Mine, _Factory, _Defense };
enum TLtype : u8 { _El, _Hl, _Wl, _Tl };
using TPlanName = rt::Arr<rt::Arr<Char,1,20>,1,2047>;
using TStormName = rt::Arr<rt::Arr<Char,1,20>,1,50>;
#pragma pack(push,1)
struct Addon {
  Bool Unity, SB_Plus, Teleport, Orbiter;
  i16 SB_PlusMM;
  Bool NU, NUUF, NUUA, NUNS, NUDTA, NUDTMC, NUION;
};
#pragma pack(pop)
static_assert(sizeof(Addon)==13);
enum xtype : u8 { Sh, Pl, Ba };
using ch20 = rt::Arr<Char,1,20>;
enum LRtype : u8 { Left, Right };
#pragma pack(push,1)
struct VCRData_dd_e {
  uVPAData::ch20 name;
  i16 dam, crew, id;
  u8 race, realrace;
  i16 pic, wl, weaps, bays, tl, tfn, launs;
};
#pragma pack(pop)
static_assert(sizeof(VCRData_dd_e)==42);
#pragma pack(push,1)
struct VCRData {
  i16 K0;
  i16 int0;
  i16 plnpic;
  i16 planet;
  rt::Arr<i16,0,1> shpw;
  rt::Arr<uVPAData::VCRData_dd_e,0,1> dd;
  rt::Arr<i16,0,1> shld;
};
#pragma pack(pop)
static_assert(sizeof(VCRData)==100);
#pragma pack(push,1)
struct PDRec {
  i16 id;
  i16 mines;
  i16 factories;
  i16 defense;
  i32 supplies;
};
#pragma pack(pop)
static_assert(sizeof(PDRec)==12);
using PDArr = rt::Arr<uVPAData::PDRec,1,2047>;
#pragma pack(push,1)
struct BDRec {
  i16 id;
  i32 fpos;
  rt::Arr<i16,0,11> TF;
};
#pragma pack(pop)
static_assert(sizeof(BDRec)==30);
using BDArr = rt::Arr<uVPAData::BDRec,1,2047>;
enum HullFuncs : u8 { hfAlchemy, hfRefinery, hfAdvRefinery, hfHeat50, hfCool50, hfHeat100, hfHyperDrive, hfGravitonic, hfAllWormScan, hfGambling, hfAntiCloak, hfImperialAssault, hfChunneling, hfRamScoop, hfFullBioScan, hfAdvCloak, hfCloak, hfBioScan, hfGloryDeviceL, hfGloryDeviceH };
#pragma pack(push,1)
struct THullFuncQueryResult {
  void* data;
  i16 count;
};
#pragma pack(pop)
static_assert(sizeof(THullFuncQueryResult)==10);
using BDatRec = rt::Arr<u8,1,154>;
using OldBRec = rt::Arr<u8,1,158>;
using TH48 = rt::Arr<i16,21,255>;
#pragma pack(push,1)
struct TIonDrag {
  i16 ion, volt, dist, dx, dy, prob;
};
#pragma pack(pop)
static_assert(sizeof(TIonDrag)==12);
using SimRiskArr = rt::Arr<i8,1,2047>;
using TProcAnon = void (*)();
using TSimProc = uVPAData::TProcAnon;
using TProcAnon_1 = Bool (*)(i16, uVPAData::BRec&);
using TSimBDis = uVPAData::TProcAnon_1;
void EnumNewShipFunctions(uVPAData::THullFuncQueryResult& qr, i16 hull);
void EnumExistingShipFunctions(uVPAData::THullFuncQueryResult& qr, uVPAData::SRec* sh, Bool all);
void FreeShipFuncQueryResult(uVPAData::THullFuncQueryResult& qr);
void CheckMem(i32 m);
void LockReservedMemory();
void UnLockReservedMemory(i32 m);
i32 Distance2(i16 x1, i16 y1, i16 x2, i16 y2);
i32 Distance(i16 x1, i16 y1, i16 x2, i16 y2);
i32 Distance2Wrap(i16 x1, i16 y1, i16 x2, i16 y2);
i32 Ceil(float a);
i32 ERND(float a);
uVPAData::TRec* TSearch(i16 turn);
i16 PSearchXY(i16 xx, i16 yy);
i16 PSearchNm(rt::PStr<20> s);
i16 PDSearch(i16 id);
i16 BDSearch(i16 id);
void LoadBDis(i16 id, uVPAData::BRec& b);
void BaseFromDat(uVPAData::BDatRec& d, uVPAData::BRec& b);
void BaseToDat(uVPAData::BRec& b, uVPAData::BDatRec& d);
void ReadBaseDat(rt::File& f, uVPAData::BRec& b);
Bool Base11Get(Bool old, i16 id, i16& l, i16& t);
void Base11Save();
void BaseFromOld(uVPAData::OldBRec& o, uVPAData::BRec& b);
void BaseToOld(uVPAData::BRec& b, uVPAData::OldBRec& o);
void BaseFromN(void* o, i16 places, uVPAData::BRec& b);
Bool BaseHas48(uVPAData::BRec& b);
Bool Hull48Get(Bool old, i16 id, uVPAData::BRec& b);
void ReadTrueHull(rt::File& f);
Bool ShipIsHere(i16 i, i16 x, i16 y);
Bool ShipIsCloaking(i16 player, i16 mission);
i16 MSearchXY(i16 x, i16 y);
Bool EraseGameFile(const rt::PStr<255>& name);
Bool OpenFile(rt::File& f, rt::PStr<79> name, u8 mode, Bool mustbe);
Bool OpenData(rt::File& f, rt::PStr<24> name, Bool mustbe);
Bool Exists(rt::PStr<24> name);
Bool OpenRW(rt::File& f, rt::PStr<24> name, Bool mustbe);
Bool OpenW(rt::File& f, rt::PStr<24> name, Bool mustbe);
void CloseData(rt::File& f);
void ReadTurnList();
Bool LoadTurnData(uVPAData::TRec* t);
rt::PStr<255> DBFileName(i16 k);
Bool DBFileThere(const rt::PStr<255>& fn);
Bool DBGetBlock(uVPAData::TRec* t, i32 tag, const rt::PStr<255>& name, void*& p, i32& size);
void DBRestoreFiles();
void NewTurnData(uVPAData::TRec* t);
void DisposeTurnData(uVPAData::TRec* t);
void SetTurn(i16 t);
void SetSPlan();
i16 CreateMark(uVPAData::MapMark& m);
void EraseMark(i16 k);
void SetMarkText(i16 k, rt::PStr<255>& s);
rt::PStr<20> GetMarkText(i16 k);
i32 PlanetIncome(uVPAData::PRec* p, i16 id, Bool accurate);
// 1.0.20: tax value of the natives in percent.  NatPct: now; NatPctNext: with the educator ships that will be there at the next host run
// 1.0.21: planets.nu, natives of kind 10: colonists grow twice as fast, half as many more find room
Bool Botanical(const uVPAData::PRec& p);
// 1.0.21: the hyperjump or chunnel of the own ship n meets a foreign interdiction field; the interdictor, 0 = none
i16 SubspaceBy(i16 n);
// 1.0.21: Covert Data Link: a foreign planet's code seen in turn "seen" still works with this chance (0 = none known)
Bool KnownCode(const uVPAData::PRec* p);
i16 CovertCode(i16 id, uVPAData::fcstr& code, i16& seen);
constexpr int NatPctMax = 140;                          // educators go up to Representative
inline i16 NatEduForecast = -1;                         // the forecast has moved the ships already: educators at the planet
i16 NatPct(i16 id, i16 govt);
i16 NatPctNext(i16 id, i16 govt);
Bool IsEducator(const uVPAData::SRec& h);
i16 EducatorsAt(uVPAData::TurnData* d, i16 id, Bool move);
i16 NatPctAdd(i16 pct, i16 edu);
double NatTaxMC(double natives, i16 rate, i16 pct);
i16 MiningRate(uVPAData::PRec* p, i32 NTDMc, i16 NTDMm, Bool* plimited);
i16 MaxPlanetStruct(uVPAData::PRec* p, i16 limit);
i16 HissHChange(i16 id);
i16 GetShipsOverPlanet(i16 id, i16 myrace);
i16 CHappyChange(i16 id, Bool accurate);
i16 NHappyChange(i16 id, Bool accurate);
void CalcMaxPop(uVPAData::PRec* plan, i32& colo, i32& ming, i32& maxc, i32& grow, i32& maxnat, i32& grownat, i32& GAmin, i32& GAmax, i32& GA, i32& GARem);
uVPAData::climate ClimateType(i16 t);
rt::PStr<20> PlName(i16 n, Bool SayPlanet);
rt::PStr<20> Location(i16 x, i16 y);
Bool HullFit(u8 n, i16 m1, i16 m2);
Bool OwnShipDesign(u8 owner, u8 hull);
rt::PStr<20> FuelCargoMass(uVPAData::SRec* h);
i16 LoadExact(const uVPAData::SRec& h);                    // 1.0.48: fuel and cargo of a foreign ship whose weapons are known, -1 = not known
uVPAData::SRec* StdTowPtr(uVPAData::SRec h);
uVPAData::SRec* StdTowPtrID(i16 id);
Bool FriendlyPlanet(const uVPAData::SRec& s, const uVPAData::PRec* p);
i32 GatherBuild(const uVPAData::SRec& s, const uVPAData::PRec* p);
extern Bool GatherDone;
i32 GatherHere(const uVPAData::SRec& s);
Bool MayBuildFighters(i16 owner);
i32 FightersMade(const uVPAData::SRec& s, i32 gath);
i32 TorpsMade(const uVPAData::SRec& s);
Bool StartsChunnel(i16 id, const uVPAData::SRec& s);
rt::PStr<20> BaseOrdName(i16 o);
Bool NuExtraAlchemy(const uVPAData::fcstr& fc);
void CalcMove(uVPAData::SRec& sh, uVPAData::SRec* tow_sh, Bool limit_fuel);
void CalcMovement(uVPAData::SRec* h, uVPAData::SRec* tow_h, i16& burn, i16& time);
void SetShipMass(uVPAData::SRec& h);
void RandomFCode(uVPAData::fcstr& s);
void ChangeData(uVPAData::xtype xt, i16 n);
// 1.0.33: own planet that belonged to nobody or somebody else a turn ago and has still the code it came with
Bool OldCode(i16 id);
Bool JustTaken(i16 id);
void PutOrgCode(i16 id, const uVPAData::fcstr& fc);        // the code as in the file of the host
Bool IonDragAt(i16 sx, i16 sy, i16 moves, uVPAData::TIonDrag& d);
i16 IonDecloak(i16 n, uVPAData::TIonDrag& d);   // V1.0.2: 0 = no, 1 = next turn, 2 = flies into a storm, the turn after
i16 IonWarpRange(uVPAData::IRec* ion, i16& w1, i16& w2);
i16 IonWarpChance(uVPAData::IRec* ion, i16 w);
void IonNextPos(uVPAData::IRec* ion, i16 moves, i16& px, i16& py);
Bool IonDrags(uVPAData::IRec* ion);
Bool IonFixed(i16 sh, i16& dx, i16& dy);
struct EscMore {                                           // 1.0.34: more about an escape point
  i16 kind = 0, planet = 0;                                // 0 yellow, 1 green (planet in this turn), 2 red (in the next one)
  i16 nx = 0, ny = 0;                                      // red: the waypoint of the next turn, nd ly away
  double nd = 0;
};
const EscMore& EscInfo(i16 i);
void EscAll(i16 n);
extern i16 EscDX, EscDY;                                   // 1.0.25: the drag of a storm before the escape move
void IonFixSet(i16 sh, i16 dx, i16 dy, Bool on);
Bool InterdictField(i16 n, i32& range, i32& strength, Bool& sure);
Bool InterdictInfo(i16 n, rt::PStr<255>& txt, i16& col);
Bool SubspaceMove(i16 n);
Bool HeldBy(i16 n, i16& by);
Bool HeldBy(i16 n, i16& by, i16& px, i16& py);
Bool InterdictStop(i16 n, i16 owner, i32 hm, double sx, double sy, double tx, double ty, Bool own, i16& px, i16& py, i16& by);
i16 TowCutBy(i16 n, i16& px, i16& py);
// GodPlanets 1.0.18: the ship that will be cloned at base id (0 = none) and what the host takes for it
i16 CloneCostAt(i16 id, i32& t, i32& d, i32& m, i32& mc);
Bool CloneKept(i16 id);
void CloneRelease();
// as long as it lives, the planets have less minerals and money: what the clones need is kept.  Nested ones do nothing
struct CloneKeep {
  explicit CloneKeep(bool on = true);
  ~CloneKeep();
  CloneKeep(const CloneKeep&) = delete;
  bool on;
};
Bool InterdictStands(const uVPAData::SRec& sh);
i16 TowBlockedBy(i16 n);
i16 InterdictCatch(i16 i, i16 warp, i32& range, i32& strength);
struct InterdictShip { i16 id; i32 dist, kt, best; Bool held, leaves, comes; i16 age; };   // age: turns since it was seen
std::vector<InterdictShip> InterdictShips(i16 i, i16 warp);
Bool InterdictStands(const uVPAData::SRec& sh);
i16 InterdictLowFuel(const uVPAData::SRec& sh);
void InterdictMoves(uVPAData::SRec& sh);
Bool InterdictSpares(i16 owner, i16 shipowner);
i16 NuShipScan();
i16 EnemySees(i16 x, i16 y, i16 range);
i16 EnemySeesShip(i16 n);
void EscCompute(i16 n, i16 w);
void EscSpecial(i16 n);
void MassSwap();
double EscAngle(i16 x, i16 y);
i16 NuHypWellMiss(i16 n);
Bool FCEq(const uVPAData::fcstr& fc, rt::SV code);
rt::PStr<20> TorpName(i16 i, Bool full = false);
Bool FCPre(const uVPAData::fcstr& fc, Char a, Char b);
rt::SV HypDone();
Bool HardenedMines(i16 mineowner);
void HostMove(i16 dx, i16 dy, i16 travel, i16& ex, i16& ey);
Bool EscapePoint(i16 n, i16& wx, i16& wy, i16& ex, i16& ey);
i16 EnemyHere(i16 n);
Bool IfChanged(uVPAData::xtype xt, i16 n);
Bool IsShipFunc(const uVPAData::SRec& sh, uVPAData::HullFuncs f);
Bool IsShipFunc3(const uVPAData::SRec& sh, i16 a, i16 b, i16 c_);
i16 RealShipOwner(i16 sid);
Bool IsAllied(i16 bit, i16 r1, i16 r2);
i16 ChunnelMinFuel();
Bool ChunnelDistOK(i32 d2, const uVPAData::SRec* s = nullptr);
Bool ChunnelOwnerOK(i16 o1, i16 o2);
i16 ShipExperience(i16 sid);
i16 PlanetExperience(i16 pid);
void PutShipExperience(i16 sid, i16 exp);
void PutPlanetExperience(i16 pid, i16 exp);
i16 BuildQ(i16 pid);
void NewBuildQData(uVPAData::TRec* t);
void PutBuildQ(i16 pid, i16 exp);
void ClearRepairs(uVPAData::TRec* t);
void ClearPassages(uVPAData::TRec* t);
void AddPassage(uVPAData::TRec* t, const uVPAData::PassageRec& r);
uVPAData::PassageRec* FindPassage(uVPAData::TRec* t, i16 sid);
void AddRepair(uVPAData::TRec* t, const uVPAData::RepairRec& r);
i32 ControlPosition(uVPAData::xtype xt, i16 id);
i16 UnderTow(i16 id);
Bool InGravityWell(i16 pid, i16 x, i16 y);
Bool NextTurnOnPlanet(i16 pid, i16 sid, i16 speed);
i16 ShipID(uVPAData::SRec* p);
i16 PlanetID(uVPAData::PRec* p);
void GetBaseCost(i16 player, uVPAData::TFullPrice& c_);
void GetFighterCost(i16 player, uVPAData::TFullPrice& c_);
void GetShipFighterCost(i16 player, uVPAData::TFullPrice& c_);
void GetFreeFighterCost(i16 player, uVPAData::TFullPrice& c_);
i16 GetMaxFightersOnBase(i16 player);
i16 GetMaxDefenseOnBase(i16 player);
Bool PlanetCanBuildBase(uVPAData::PRec* p);
Bool PlanetMayBuildBase(i16 id);
i16 PlanetIdOf(uVPAData::PRec* p);
Bool NuQuantumShown(uVPAData::BRec* b);
Bool NuAdvOn(i16 n);
Bool NuPlanetoid(i16 id);
i32 NuPlanetoidMaxClans(i16 id);
i32 NuPlanetoidMaxFor(i16 id, i16 r);
void NuOverpop(i32 clans, i32 limit, i32 suppl, i32& die, i32& eaten);
void PlanetoidBaseCost(uVPAData::PRec* p, uVPAData::TFullPrice& c_);
Bool RmxGet(i16 pid, rt::PStr<255>& orders, Bool& fest);
void RmxPut(i16 pid, const rt::PStr<255>& orders, Bool fest);
i16 NuBaseTypeOf(i16 pid);
i16 NuMaxBaseDef(i16 pid, i16 owner);
i16 NuMaxBaseFig(i16 pid, i16 owner);
i16 BaseIdOf(uVPAData::BRec* b);
Bool PlanetCanBuildFighter(uVPAData::PRec* p);
void InitVPAData();
i16 GetSafeWarp(i16 engineLevel);
i16 GetOptimalWarp(uVPAData::SRec* pShip);
i16 Unity_Disassemble(uVPAData::PRec* Unity_Planet);
void CutShipNames(rt::PStr<255>& s);
Bool SimBlock();
i16 SimRiskOf(i16 id);
void StartLog(const rt::PStr<255>& what);
i32 PlCfg(const uVPAData::IArr11& a, i32 sc, i16 pl);
i16 NuR(i16 o);
i32 PlOwn(const uVPAData::IArr11& a);
Bool FCodeNumeric(const uVPAData::fcstr& fc, i16& n);
i16 ShipBattleOrder(const uVPAData::fcstr& fc, Bool kill, Bool armed, Bool enemy, Bool fuel);
i16 PlanetBattleOrder(const uVPAData::fcstr& fc, Bool defense);
i16 PlanetBattleOrderAt(i16 x, i16 y);
void BattleOrderSortKey(uVPAData::SRec* s, uVPAData::ShipSortRecord& r, i16 pb);
#pragma pack(push,1)
struct V_ {
  u8 MarkXAlg;
  u8 MarkYAlg;
  rt::Arr<rt::PStr<15>,0,27> MarkGroup;
  i16 LastMarkMask;
  rt::Arr<rt::PStr<127>,0,15> MarkMask;
  i16 CurMarkMask;
  i16 zz;
  uVPAData::MineExplosionRecord* MineExplosions;
  u16 ShipSortTableType;
  rt::PStr<7> PHOSTver;
  uVPAData::TPlanName* PlanName;
  uVPAData::TStormName* StormName;
  rt::Arr<uVPAData::HullType,0,255> Hulls;
  rt::Arr<uVPAData::EngType,1,9> Engines;
  rt::Arr<uVPAData::BeamType,1,10> Beams;
  rt::Arr<uVPAData::TorpType,1,11> Torps;
  rt::Arr<rt::PStr<20>,1,11> TorpFull;                       // 1.0.22: the whole name
  i16 wmm;
  i16 tmm;
  rt::Arr<rt::Arr<u16,1,255>,1,12> RaceHull;
  rt::Arr<rt::Arr<Char,1,12>,0,13> RaceName;
  rt::Arr<rt::Arr<Char,1,30>,1,13> RaceFull;
  rt::Arr<rt::Arr<Char,1,30>,1,12> MsgRaceFull;
  rt::Arr<Char,1,20> pname;
  i16 player;
  rt::PStr<2> plstr;
  rt::PStr<24> dbname;
  uVPAData::TRec* TTurn;
  uVPAData::TRec* TPrev;
  i16 turn;
  uVPAData::SRec* lship;
  uVPAData::PRec* lplan;
  uVPAData::BRec* lbase;
  i16 cloneID;
  rt::Arr<i16,1,2047> splan;
  Bool chuns;
  rt::Arr<i16,0,2047> actlist;
  rt::Arr<u8,1,2047> rcflags;
  rt::Arr<rt::Arr<rt::Arr<u8,1,12>,1,12>,0,4> alliance;
  uVPAData::Addon Addon;
  uVPAData::T11Costs StarbaseCost;
  uVPAData::T11Costs BaseFighterCost;
  uVPAData::T11Costs FreeFighterCost;
  uVPAData::T11Costs ShipFighterCost;
  rt::PStr<10> Password;
  rt::Arr<rt::Arr<u8,0,256>,0,2> Changed;
  i16 LocationPlanet;
  i16 LocationX;
  i16 LocationY;
  i32 mt0;
  i32 mt1;
  i16 MineN;
  i16 IonN;
  i16 WormN;
  i16 UfoN;
  i16 MarkN;
  i16 BL0;
  Bool bOver;
  Bool AllH;
  Bool eAllH;
  Bool hOver;
  i16 ScanH;
  rt::Arr<rt::Arr<i16,1,2>,1,2> lsxy;
  uVPAData::SRec dlship;
  i32 dlf;
  i16 dlt;
  u8 dlc;
  u16 mEv0;
  rt::Arr<i16,1,8> GSOP;
  u8 DScolorR;
  u8 DScolorO;
  u8 DScolorT;
  u8 DSwm;
  u16 SRradius;
  u16 ShipSortTableIndex;
  Bool ShipSortTableLock;
  rt::PStr<79> bgiDrv;
  rt::PStr<79> bgiDir;
  i16 bgiMode;
  uVPAData::BDatRec BaseDatBuf;
  i16 NuHullSlots;
  i16 NuHullsCut;
  i16 CloakBurnSum;
  i16 EscN;
  rt::Arr<i16,1,400> EscX;
  rt::Arr<i16,1,400> EscY;
  rt::Arr<i16,1,400> EscWX;
  rt::Arr<i16,1,400> EscWY;
  rt::Arr<i16,1,400> EscPl;
  rt::Arr<i16,1,2047> MassWas;
  rt::Arr<rt::PStr<30>,0,255> HullName30;
  Bool SimActive;
  i16 SimK;
  uVPAData::SimRiskArr* SimRisk;
  uVPAData::TProcAnon SimLeaveHook;
  uVPAData::TProcAnon SimSaveHook;
  uVPAData::TProcAnon SimDrawHook;
  uVPAData::TProcAnon_1 SimBDisHook;
};
#pragma pack(pop)
extern V_ v;
#pragma pack(push,1)
struct C_ {
  rt::Arr<Char,1,14> DBHeader = rt::tochars<rt::Arr<Char,1,14>>(rt::lit("VPA Database\015\012"));
  u8 DBVersion = 8;
  u8 DBVersion7 = 7;
  i16 TurnVer = 0;
  uVPAData::TRec* TRoot = nullptr;
  uVPAData::TRec* TEnd = nullptr;
  rt::PStr<67> addir = {};
  i16 lock = 0;
  i16 ltype = 0;
  i16 force = 0;
  i16 distlock = 0;
  i16 dll = 468;
  Bool SWPlan = uAuxF::Yes;
  Bool RegWP = uAuxF::No;
  Bool RegVPA = uAuxF::No;
  Bool RWMode = uAuxF::Yes;
  Bool NewTurn = uAuxF::No;
  Bool DFiles = uAuxF::Yes;
  Bool GPause = uAuxF::No;
  Bool Batch = uAuxF::No;
  Bool AiRun = uAuxF::No;            // /AI: write the turn for an analysis and end
  Bool MaySave = uAuxF::No;
  Bool PHOST = uAuxF::No;
  uVPAData::TDistanceTable* distance_table = nullptr;
  rt::Arr<rt::PStr<10>,0,10> NatRace = {{{}, rt::PStr<10>(rt::lit("Humanoid")), rt::PStr<10>(rt::lit("Bovinoid")), rt::PStr<10>(rt::lit("Reptilian")), rt::PStr<10>(rt::lit("Avian")), 
        rt::PStr<10>(rt::lit("Amorphous")), rt::PStr<10>(rt::lit("Insectoid")), rt::PStr<10>(rt::lit("Amphibian")), rt::PStr<10>(rt::lit("Ghipsoldal")), 
        rt::PStr<10>(rt::lit("Siliconoid")), rt::PStr<10>(rt::lit("Botanical"))}};
  rt::Arr<rt::PStr<14>,0,9> NatGovt = {{rt::PStr<14>(rt::lit("Communism!!!")), rt::PStr<14>(rt::lit("Anarchy")), rt::PStr<14>(rt::lit("Pre-Tribal")), rt::PStr<14>(rt::lit("Early Tribal")), 
        rt::PStr<14>(rt::lit("Tribal")), rt::PStr<14>(rt::lit("Feudal")), rt::PStr<14>(rt::lit("Monarchy")), rt::PStr<14>(rt::lit("Representative")), 
        rt::PStr<14>(rt::lit("Participatory")), rt::PStr<14>(rt::lit("Unity"))}};
  rt::Arr<rt::PStr<14>,0,9> NatGRate = {{{}, rt::PStr<14>(rt::lit("20%")), rt::PStr<14>(rt::lit("40%")), rt::PStr<14>(rt::lit("60%")), rt::PStr<14>(rt::lit("80%")), 
        rt::PStr<14>(rt::lit("100%")), rt::PStr<14>(rt::lit("120%")), rt::PStr<14>(rt::lit("140%")), rt::PStr<14>(rt::lit("160%")), 
        rt::PStr<14>(rt::lit("180%"))}};
  rt::Arr<rt::PStr<12>,0,15> Missions = {{{}, rt::PStr<12>(rt::lit("Exploration")), rt::PStr<12>(rt::lit("Mine Sweep")), rt::PStr<12>(rt::lit("Lay Mines")), rt::PStr<12>(rt::lit("KILL!!!")), 
        rt::PStr<12>(rt::lit("Sensor Sweep")), rt::PStr<12>(rt::lit("Colonize")), rt::PStr<12>(rt::lit("Tow")), rt::PStr<12>(rt::lit("Intrcept")), {}, 
        rt::PStr<12>(rt::lit("Cloak")), rt::PStr<12>(rt::lit("Beam Up Fuel")), rt::PStr<12>(rt::lit("Beam Up Du")), rt::PStr<12>(rt::lit("Beam Up Tr")), 
        rt::PStr<12>(rt::lit("Beam Up Mo")), rt::PStr<12>(rt::lit("Beam Up Supp"))}};
  rt::Arr<rt::PStr<12>,1,13> SpecMisn = {{rt::PStr<12>(rt::lit("Super Refit")), rt::PStr<12>(rt::lit("Hissssss!")), rt::PStr<12>(rt::lit("Super Spy")), rt::PStr<12>(rt::lit("Pillage")), 
        rt::PStr<12>(rt::lit("Rob Ship")), rt::PStr<12>(rt::lit("Repair Self")), rt::PStr<12>(rt::lit("Web Mines")), rt::PStr<12>(rt::lit("Dark Sense")), 
        rt::PStr<12>(rt::lit("Bld Fighters")), rt::PStr<12>(rt::lit("Grnd Attack")), rt::PStr<12>(rt::lit("Bld Fighters")), rt::PStr<12>(rt::lit("Swarm")), {}}};
  rt::Arr<rt::PStr<17>,0,6> BaseOrd = {{{}, rt::PStr<17>(rt::lit("Refuel")), rt::PStr<17>(rt::lit("Maximize Defense")), rt::PStr<17>(rt::lit("Load Torpedoes")), 
        rt::PStr<17>(rt::lit("Unload Freighters")), rt::PStr<17>(rt::lit("Repair Base")), rt::PStr<17>(rt::lit("Force a Surrender"))}};
  rt::Arr<rt::PStr<11>,0,5> Industry = {{rt::PStr<11>(rt::lit("Strange")), rt::PStr<11>(rt::lit("Minimal")), rt::PStr<11>(rt::lit("Light")), rt::PStr<11>(rt::lit("Moderate")), 
        rt::PStr<11>(rt::lit("Substantial")), rt::PStr<11>(rt::lit("Heavy"))}};
  rt::Arr<rt::PStr<9>,0,1> IonGrow = {{rt::PStr<9>(rt::lit("weakening")), rt::PStr<9>(rt::lit("growing"))}};
  rt::Arr<rt::PStr<15>,1,5> IonLevel = {{rt::PStr<15>(rt::lit("Harmless")), rt::PStr<15>(rt::lit("Moderate")), rt::PStr<15>(rt::lit("Strong")), rt::PStr<15>(rt::lit("Dangerous")), 
        rt::PStr<15>(rt::lit("Very DANGEROUS!"))}};
  rt::Arr<rt::PStr<18>,0,6> Stability = {{rt::PStr<18>(rt::lit("Strange")), rt::PStr<18>(rt::lit("Very stable")), rt::PStr<18>(rt::lit("Stable")), rt::PStr<18>(rt::lit("Mostly stable")), 
        rt::PStr<18>(rt::lit("Unstable")), rt::PStr<18>(rt::lit("Very unstable")), rt::PStr<18>(rt::lit("Completely unstabl"))}};
  rt::Arr<rt::PStr<18>,0,6> Stability2 = {{rt::PStr<18>(rt::lit("Strange")), rt::PStr<18>(rt::lit("( 0% -  5%)")), rt::PStr<18>(rt::lit("( 5% - 15%)")), rt::PStr<18>(rt::lit("(15% - 30%)")), 
        rt::PStr<18>(rt::lit("(30% - 50%)")), rt::PStr<18>(rt::lit("(50% - 80%)")), rt::PStr<18>(rt::lit("(80% - 100%)"))}};
  rt::Arr<rt::PStr<6>,0,4> ClimStr = {{rt::PStr<6>(rt::lit("Arctic")), rt::PStr<6>(rt::lit("Cool")), rt::PStr<6>(rt::lit("Warm")), rt::PStr<6>(rt::lit("Tropic")), 
        rt::PStr<6>(rt::lit("Desert"))}};
  rt::Arr<u8,0,4> TScale = {{0, 15, 40, 65, 85}};
  rt::Arr<i16,0,2> mfdFNum = {{200, 100, 50}};
  rt::Arr<i16,0,2> mfdCost = {{4, 3, 10}};
  rt::Arr<i16,0,3> TechRace = {{8, 1, 7, 9}};
  uVPAData::MITmisn* MIT = nullptr;
  i16 MinSM = 1000;
  i16 MaxSM = 0;
  i16 today = 0;
  uVPAData::TimeStamp Stamp = rt::tochars<uVPAData::TimeStamp>(rt::lit("\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"));
  rt::Arr<Bool,-1,13> IsData = {{uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, 
        uAuxF::No, uAuxF::No}};
  rt::Arr<i16,1,13> Race = {{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13}};
  Bool TrueHullByRace = uAuxF::Yes;
  uVPAData::IArr11 TaxRate = {{200, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100}};
  uVPAData::IArr11 TaxCRate = {{200, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100}};
  uVPAData::IArr11 TaxNRate = {{200, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100}};
  uVPAData::IArr11 TaxNBound = {{100, 100, 100, 100, 100, 20, 100, 100, 100, 100, 100}};
  uVPAData::IArr11 MinRate = {{70, 200, 100, 100, 100, 100, 100, 100, 100, 100, 100}};
  uVPAData::IArr11 FreeFighters = {{0, 0, 0, 0, 0, 0, 0, 5, 0, 0, 0}};
  uVPAData::IArr11 ProductionRate = {{100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100}};
  uVPAData::IArr11 GroundKillFactor = {{1, 30, 1, 15, 1, 1, 1, 1, 1, 1, 1}};
  uVPAData::IArr11 GroundDefenseFactor = {{1, 10, 1, 5, 1, 1, 1, 1, 1, 1, 1}};
  i16 MaxColTempSlope = 1000;
  Bool ClimateLimitsPopulation = uAuxF::Yes;
  i16 ClimateDeathRate = 10;
  i16 NativeClimateDeathRate = 0;
  Bool CrystalsLikeDesert = uAuxF::Yes;
  Bool CrystalSinTemp = uAuxF::No;
  uVPAData::IArr11 RaceGrowthRate = {{100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100}};
  i16 AssimilationRate = 100;
  Bool OverpopulationEatsSupplies = uAuxF::No;
  Bool IsHiss = uAuxF::Yes;
  u8 HissEffect = 5;
  i16 MaxShipsHissing = 999;
  i16 DetectMineRange = 200;
  Bool WebMines = uAuxF::Yes;
  i16 SweepRate = 4;
  i16 WebSweepRate = 3;
  i16 SweepRange = 5;
  i16 WebSweepRange = 0;
  uVPAData::IArr11 FighterSweepRange = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 100}};
  uVPAData::IArr11 FighterSweepRate = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 20}};
  Bool AllowColoniesSweepWebs = uAuxF::No;
  uVPAData::IArr11 UnitsPerTorpRate = {{100, 100, 100, 100, 100, 100, 100, 100, 400, 100, 100}};
  i16 MineHitDamageFor100KT = 100;
  i16 WebHitDamageFor100KT = 10;
  i16 MineDecayRate = 5;
  i16 WebMineDecayRate = 5;
  i16 StructureDecay = 1;
  i16 MineHitOdds = 1;
  i16 WebMineHitOdds = 5;
  i16 MineHitOddsWhenCloakedX10 = 5;
  Bool IsESBonus = uAuxF::Yes;
  u8 ESBonus = 50;
  Bool FedCrew = uAuxF::Yes;
  Bool Gravity = uAuxF::Yes;
  u8 GravityRange = 3;
  Bool RoundWells = uAuxF::Yes;
  Bool HYPGravity = uAuxF::Yes;
  Bool AccurateFuelModel = uAuxF::No;
  Bool NuCloakFuelHost = uAuxF::No;
  i32 MaxIncome = 5000;
  i16 CloakFuelBurn = 5;
  u8 CloakPreventDamage = 1;
  Bool Cloning = uAuxF::Yes;
  uVPAData::IArr11 CloneCost = {{200, 200, 200, 200, 32767, 200, 32767, 200, 200, 200, 200}};
  Bool Wormholes = uAuxF::No;
  i16 WormPower = 25;
  i16 WrmTravelDistDivisor = 100;
  i16 WrmTravelWarpSpeed = 9;
  Bool WrmTravelCloaked = uAuxF::Yes;
  Bool Gambling = uAuxF::Yes;
  Bool Chunnel = uAuxF::Yes;
  Bool IsMines = uAuxF::Yes;
  Bool Alchemy = uAuxF::Yes;
  Bool ColFBuild = uAuxF::Yes;
  Bool RobFBuild = uAuxF::Yes;
  Bool RGA = uAuxF::Yes;
  Bool SuperRefit = uAuxF::Yes;
  Bool IonStormsHideMines = uAuxF::Yes;                    // PHost
  Bool Terraformers = uAuxF::Yes;
  Bool OneEngineTow = uAuxF::No;
  Bool HyperDrive = uAuxF::Yes;
  Bool GloryDevice = uAuxF::Yes;
  Bool AntiCloak = uAuxF::Yes;
  Bool ImperialAssault = uAuxF::Yes;
  Bool AdvancedRefinery = uAuxF::Yes;
  Bool BioScanners = uAuxF::Yes;
  Bool VPAExtra = uAuxF::Yes;
  u8 RamScoop = 2;
  Bool NoFuelMove = uAuxF::Yes;
  Bool EnableRemote = uAuxF::No;
  Bool EnableGive = uAuxF::No;
  Bool AllowExtendedMissions = uAuxF::Yes;
  i16 ExtMissionsStartAt = 20;
  i16 RecycleRate = 75;
  i16 DamageLevelForChunnelFail = 100;
  i16 MinimumChunnelDistance = 100;
  Bool AllowAlliedChunneling = uAuxF::No;
  i16 NumExperienceLevels = 0;
  i16 EPShipAging = 15;
  i16 EPShipAlchemy100KT = 5;
  i16 EPShipChunnel = 30;
  i16 EPShipHyperjump = 30;
  i16 EPShipMovement100LY = 40;
  uVPAData::IArr11 EPTrainingScale = {{70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70}};
  uVPAData::IArr11 EPAcademyScale = {{400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400}};
  uVPAData::IArr11 EPShipBuild10Fighters = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
  uVPAData::IArr11 EPShipBuild1000TorpUnits = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
  rt::PStr<255> ExperienceLevelNames = rt::PStr<255>(rt::lit("Recruit,Soldier,Experienced,Elite,Ultra Elite"));
  Bool AllowAlternativeCombat = uAuxF::No;
  Bool StarbaseCostSet = uAuxF::No;
  Bool BaseFighterCostSet = uAuxF::No;
  Bool FreeFighterCostSet = uAuxF::No;
  Bool ShipFighterCostSet = uAuxF::No;
  uVPAData::IArr11 MaximumFightersOnBase = {{60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60}};
  uVPAData::IArr11 MaximumDefenseOnBase = {{200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200}};
  rt::Arr<Char,1,7> TPFCode = rt::tochars<rt::Arr<Char,1,7>>(rt::lit("CNTDMS$"));
  rt::Arr<Char,1,10> NoPassword = rt::tochars<rt::Arr<Char,1,10>>(rt::lit("NOPASSWORD"));
  rt::PStr<10> NewPassword = {};
  rt::Arr<rt::Arr<Char,1,25>,1,2> PlanetsRegInfo = {{rt::tochars<rt::Arr<Char,1,25>>(rt::lit("VGA Planets shareware    ")), rt::tochars<rt::Arr<Char,1,25>>(rt::lit("Version 3.00             "))}};
  i32 PWpos = 0;
  Bool DataChg = uAuxF::No;
  rt::Arr<Char,1,8> FIZZ_BIN = rt::tochars<rt::Arr<Char,1,8>>(rt::lit("FIZZ.BIN"));
  rt::Arr<rt::PStr<5>,0,2> xFName = {{rt::PStr<5>(rt::lit("SHIP")), rt::PStr<5>(rt::lit("PDATA")), rt::PStr<5>(rt::lit("BDATA"))}};
  rt::Arr<u8,0,2> xISize = {{uVPAData::SRecordSize, uVPAData::PRecordSize, uVPAData::BRecordSize}};
  rt::Arr<u8,0,2> xINum = {{1, 2, 1}};
  rt::Arr<i16,0,2> xFizz = {{667, 1667, 1262}};
  u8 VCSpeed = 5;
  u8 VCSet = 8;
  uVPAData::PDArr* PDis = nullptr;
  i16 PDisN = 0;
  uVPAData::BDArr* BDis = nullptr;
  i16 BDisN = 0;
  i16 iBeam = 10;
  i16 jBeam = 10;
  i16 jAmmo = 0;
  i16 iColo = 0;
  i16 iDefense = 0;
  i16 iRace = 0;
  Bool DSdrawn = uAuxF::No;
  Bool SRdrawn = uAuxF::No;
  Bool forceDL = uAuxF::No;
  uVPAData::ShipSortArray* ShipSortTablePtr = nullptr;
  void* ResMem = nullptr;
  rt::Arr<Char,0,61> FCChar = rt::tochars<rt::Arr<Char,0,61>>(rt::lit("0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz"));
  Bool useSVGA = false;
  Bool customBGI = false;
  Bool StartShow = false;
  uVPAData::IArr11 pDetectMineRange = {{200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200}};
  uVPAData::IArr11 pHissEffect = {{5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5}};
  uVPAData::IArr11 pSweepRate = {{4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4}};
  uVPAData::IArr11 pWebSweepRate = {{3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3}};
  uVPAData::IArr11 pESBonus = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
  uVPAData::IArr11 pMaxIncome = {{5000, 5000, 5000, 5000, 5000, 5000, 5000, 5000, 5000, 5000, 5000}};
  uVPAData::IArr11 pCloakFuelBurn = {{5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5}};
  uVPAData::IArr11 pMineHitOdds = {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}};
  uVPAData::IArr11 pWebMineHitOdds = {{5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5}};
  uVPAData::IArr11 pMineHitOddsWhenCloakedX10 = {{5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5}};
  uVPAData::IArr11 pMineDecayRate = {{5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5}};
  uVPAData::IArr11 pWebMineDecayRate = {{5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5}};
  uVPAData::IArr11 pRecycleRate = {{75, 75, 75, 75, 75, 75, 75, 75, 75, 75, 75}};
  uVPAData::IArr11 pClimateDeathRate = {{10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10}};
  uVPAData::IArr11 pSweepRange = {{10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10}};
  uVPAData::IArr11 pWebSweepRange = {{5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5}};
  uVPAData::IArr11 pStructureDecay = {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}};
  Bool AllowPlanetAttacks = uAuxF::Yes;
  Bool PlanetsAttackKlingons = uAuxF::No;
  Bool PlanetsAttackRebels = uAuxF::No;
  Bool AllowESBonusAgainstPlanets = uAuxF::Yes;
  Bool AllowRegisteredFunctions = uAuxF::Yes;
  uVPAData::IArr11 AllowBuildFighters = {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}};     // PHost
  uVPAData::IArr11 UseBaseTorpsInCombat = {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}};
  uVPAData::IArr11 PlanetaryTorpsPerTube = {{3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3}};
  uVPAData::IArr11 ExtraFighterBays = {{3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
  uVPAData::IArr11 FuelUsagePerFightFor100KT = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
  uVPAData::IArr11 FuelUsagePerTurnFor100KT = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
  uVPAData::IArr11 MineOddsWarpBonusX100 = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
  uVPAData::IArr11 CloakMineOddsWarpBonusX100 = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
  uVPAData::IArr11 WebMineOddsWarpBonusX100 = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
  uVPAData::IArr11 MineTravelSafeWarp = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
  uVPAData::IArr11 CloakedMineTravelSafeWarp = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
  uVPAData::IArr11 WebMineTravelSafeWarp = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
  uVPAData::IArr11 ScanRange = {{300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300}};
  uVPAData::IArr11 SensorRange = {{200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200}};
  uVPAData::IArr11 DarkSenseRange = {{200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200}};
  uVPAData::IArr11 WrmScanRange = {{100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100}};
  uVPAData::IArr11 EModExtraFighterBays = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
  uVPAData::IArr11 EModEngineShieldBonusRate = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
  uVPAData::IArr11 EModPlanetaryTorpsPerTube = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
  Bool AllowAlternativeTowing = uAuxF::No;
  Bool TowedShipsBreakFree = uAuxF::No;
  Bool AllowTowCloakedShips = uAuxF::No;
  u8 TowedShipsCooperate = 255;
  uVPAData::IArr11 TowStrengthEngineScale = {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}};
  uVPAData::IArr11 TowStrengthDistanceScale = {{19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19}};
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
