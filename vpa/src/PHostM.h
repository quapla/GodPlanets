// Part of GodPlanets. First version translated from vpa64/src/cc/phostm.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// ---------------------------------------------------------------------------
// P l a n e t s   C o m m a n d   C e n t e r
// 1999-2003 by Streu
// ---------------------------------------------------------------------------
// PHost Support - Command Processor
// (and some stuff for THost)
// ---------------------------------------------------------------------------
#pragma once
#include "rt.h"
#include "VPACC.h"
#include "UtilFmt.h"
namespace GodPlanet {
namespace uPHostM {
struct TPHostAllianceRecord;
struct TPHostCommand;
struct TBattleResult;
struct TUnitScoreEntry;
struct TUnitScore;
constexpr int phc_Language = 0;
constexpr int phc_SendConfig = 1;
constexpr int phc_SendRacenames = 2;
constexpr int phc_SetRaceName = 3;
constexpr int phcrn_Long = 1;
constexpr int phcrn_Short = 2;
constexpr int phcrn_Adj = 3;
constexpr int phc_Filter = 4;
constexpr int phc_ConfigAlly = 5;
constexpr int phc_AddDropAlly = 6;
constexpr int phc_GiveShip = 7;
constexpr int phc_GivePlanet = 8;
constexpr int phc_RemoteControl = 9;
constexpr int phc_RemoteDefault = 10;
constexpr int phc_Beamup = 11;
constexpr int phc_TAlliance = 12;
constexpr int phc_SendFcodes = 13;
constexpr int phc_SendFile = 14;
constexpr int phc_Enemies = 15;
constexpr int phc_Other = 16;
constexpr int nPHostCommands = 16;
constexpr int phc_IgnoreTag = 32768;
constexpr int nSidCommands = 3;
constexpr int nPidCommands = 1;
constexpr int pha_Ship = 1;
constexpr int pha_Planet = 2;
constexpr int pha_Mines = 4;
constexpr int pha_Combat = 8;
constexpr int pha_Vision = 16;
constexpr int pha_Enemy = 32;
constexpr int pha_XXValid = 32;
constexpr int pha_Valid = 128;
constexpr int phat_Vision = 1;
constexpr int phostcommand_Fixed1 = 13;
using PPHostAllianceRecord = uPHostM::TPHostAllianceRecord*;
#pragma pack(push,1)
struct TPHostAllianceRecord {
  rt::Arr<u8,1,11> OfferedTo;
  rt::Arr<u8,1,11> OfferedFrom;
  rt::Arr<u8,1,11> ConditionalTo;
  rt::Arr<u8,1,11> ConditionalFrom;
};
#pragma pack(pop)
static_assert(sizeof(TPHostAllianceRecord)==44);
using PHStr63 = rt::PStr<63>;
using PHStr15 = rt::PStr<15>;
enum TRemoteControlSetting : u8 { rc_Forbidden, rc_Normal, rc_RemoteControlled, rc_Applying, rc_Dropping, rc_Other, rc_OtherForbidden, rc_OurRemoteControlled };
using Str43 = rt::PStr<43>;
using PPHostCommand = uPHostM::TPHostCommand*;
#pragma pack(push,1)
struct TPHostCommand {
  uPHostM::TPHostCommand* Next;
  u16 Cmd, Id;
  rt::PStr<255> Arg;
};
#pragma pack(pop)
static_assert(sizeof(TPHostCommand)==268);
using PBattleResult = uPHostM::TBattleResult*;
#pragma pack(push,1)
struct TBattleResult {
  uPHostM::TBattleResult* Next;
  u16 Size;
  uUtilFmt::Util7Battle u;
};
#pragma pack(pop)
static_assert(sizeof(TBattleResult)==42);
#pragma pack(push,1)
struct TUnitScoreEntry {
  i16 id, value, turn;
};
#pragma pack(pop)
static_assert(sizeof(TUnitScoreEntry)==6);
using TUnitScoreArray = rt::Arr<uPHostM::TUnitScoreEntry,1,1000>;
using PUnitScoreArray = uPHostM::TUnitScoreArray*;
using PUnitScore = uPHostM::TUnitScore*;
#pragma pack(push,1)
struct TUnitScore {
  uPHostM::TUnitScore* next;
  i16 count;
  i16 alloc;
  uUtilFmt::Util49ShipScore header;
  uPHostM::TUnitScoreArray* data;
};
#pragma pack(pop)
static_assert(sizeof(TUnitScore)==74);
using TUnitScoreHandle = uPHostM::TUnitScore*;
using PInteger = i16*;
using TProcAnon = void (*)(Bool, uUtilFmt::Util49ShipScore&, i16, uPHostM::TUnitScoreArray&, void*);
using TSaveUnitScoreCallback = uPHostM::TProcAnon;
uPHostM::TPHostCommand* GetPHostCmd(i16 cmd, i16 id);
uPHostM::TPHostCommand* SetPHostCmd(i16 cmd, i16 id, const rt::PStr<255>& Arg);
Bool RemovePHostCmd(i16 cmd, i16 id);
rt::PStr<255> PHostCommandString(uPHostM::TPHostCommand* p);
Bool LoadPHostCommands();
void FreePHostCommands(Bool Save);
void SavePHostCommands();
uPHostM::TRemoteControlSetting GetNewRCFlag(i16 SID);
void NRemoteControl(i16 bid, i16 sid);
Bool BringShipIntoRCState(i16 sid, i16 target);
void NGive(i16 bid, i16 sid, i16 cmd, i16 owner);
uPHostM::TPHostCommand* ReverseEngineerPHostCommand(rt::PStr<63> S, Bool fromfile);
Bool IsPHostMessageIntroducer(rt::PStr<63> S);
rt::PStr<63> FindWord(const rt::PStr<63>& s, i16 i);
Bool PMatch(const rt::PStr<15>& cmd, const rt::PStr<15>& usr);
void AddBattleResult(void* data, u16 size);
void FreeBattleResults();
void* GetBattleResult(void* vcr);
void AddBuildQueueEntry(uUtilFmt::Util39QueueEntry& data);
uUtilFmt::Util39QueueEntry* GetQueueEntry(i16 base);
void FreeQueueEntries();
uPHostM::TUnitScore* AddUnitScore(Bool ship, uUtilFmt::Util49ShipScore head, i16 count);
void AddUnitScoreEntry(uPHostM::TUnitScore* score, i16 id, i16 value, i16 turn);
void FreeScores();
uPHostM::TUnitScore* GetUnitScore(Bool ship, i16 score_id);
i16 GetUnitScoreEntry(uPHostM::TUnitScore* e, i16 id, i16* ageptr);
i16 GetExperienceLevel(Bool ship, i16 id);
void SaveUnitScores(uPHostM::TProcAnon cb, void* arg);
void ClearUnitScores(Bool ship, i16 id, i16 before_turn);
#pragma pack(push,1)
struct V_ {
  uPHostM::TPHostAllianceRecord PAlliance;
  u16 PEnemies;
  Bool PAllyValid;
};
#pragma pack(pop)
extern V_ v;
#pragma pack(push,1)
struct C_ {
  rt::Arr<u8,1,3> SidCommands = {{uPHostM::phc_GiveShip, uPHostM::phc_RemoteControl, uPHostM::phc_Beamup}};
  rt::Arr<u8,1,1> PidCommands = {{uPHostM::phc_GivePlanet}};
  rt::PStr<8> BeamUpMultiple_Tags = rt::PStr<8>(rt::lit("TDMS C$N"));
  rt::PStr<5> pha_String = rt::PStr<5>(rt::lit("spmcv"));
  rt::Arr<u8,0,7> rc_Colors = {{2, 0, 1, 1, 3, 0, 2, 0}};
  uPHostM::TPHostCommand* phc = nullptr;
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
