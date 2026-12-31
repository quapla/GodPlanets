// Part of GodPlanets. First version translated from vpa64/src/vpa/messages.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#pragma once
#include <string>
#include <vector>
#include "rt.h"
#include "TPCompat.h"
#include "AuxF.h"
#include "VPAData.h"
namespace GodPlanet {
namespace uMessages {
struct Msg;
constexpr int PGconfig = 1;
constexpr int PGraces = 2;
constexpr int WPMax = 600;
constexpr int MaxOSize = 240;
#pragma pack(push,1)
struct Msg {
  u8 lines;
  rt::Arr<rt::PStr<40>,1,20> text;
};
#pragma pack(pop)
static_assert(sizeof(Msg)==821);
using MsgBuf = rt::Arr<u8,1,840>;
enum MsgType : u8 { m_In, m_Out, m_VCR, m_Rpt };
using MsgRaces = rt::Arr<Bool,1,12>;
using str8 = rt::PStr<8>;
enum ObjType : u8 { oNone, oPlanet, oMines, oMark };
u8 ReadMessage(rt::File& f, i16 i, uMessages::Msg& m, i32 ofs0, Bool incoming);
i16 WriteMessage(rt::File& f, i16 i, uMessages::Msg& m, i32 ofs0, i32 ofsm, Bool incoming, u8 _to);
void ViewMessages();
void CheckPHOSTMessage();
void CheckWinPlanMess();
void StoreWinPlanMess();
void TransmitObject();
void ReadKillFile();
void WriteKillfile();
void EncodeObject(void* obj, void* buf, u16 len);
void DrawMsgRectangle();
Bool ChooseRaces(uMessages::MsgRaces& r, rt::PStr<8> cstr);
void Find1stOMsg();
void AddMessage(u8 race, uMessages::Msg& m);
void CloseMessageFile();
void ChatAddOut(u8 race, uMessages::Msg& m);
i16 ChatOutCount();
u8 ChatOutRead(i16 i, rt::AStr& txt);
#pragma pack(push,1)
struct V_ {
  rt::Arr<u16,1,11> imsn;
  rt::Arr<u16,1,11> vcrn;
};
#pragma pack(pop)
extern V_ v;
#pragma pack(push,1)
struct C_ {
  rt::Arr<u16,0,3> nmsg = {{0, 0, 0, 0}};
  rt::Arr<u16,0,3> msgn = {{1, 1, 1, 1}};
  uMessages::MsgType msgt = uMessages::m_In;
  rt::PStr<40> msgfn = {};
  uMessages::MsgRaces msgr = {{uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No}};
  i16 PHOSTmn = 0;
  u8 PHOSTget = 0;
  Bool WPMess = uAuxF::No;
  rt::Arr<rt::PStr<10>,1,3> ObjName = {{rt::PStr<10>(rt::lit("Planet")), rt::PStr<10>(rt::lit("Mine field")), rt::PStr<10>(rt::lit("Marker"))}};
  rt::Arr<u16,1,3> ObjLock = {{uVPAData::LockP, uVPAData::LockM, uVPAData::LockA}};
  rt::Arr<u16,1,3> ObjSize = {{91, (int)sizeof(uVPAData::MRec), (int)sizeof(uVPAData::MapMark)}};
  rt::Arr<Bool,0,11> AcceptData = {{uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No}};
  Bool BlankDeadRaces = uAuxF::Yes;
};
#pragma pack(pop)
extern C_ c;
// 1.0.30, planets.nu: what the recorded fights of this turn tell about foreign ships.  A winner that the host does not show
// (ships at planets are hidden) gets a record of its own, marked in tow_ship; a ship in sight gets its weapons and state
void CombatShips();
// 1.0.31 THost and PHost, 1.0.50 planets.nu: "We passed through N light years of mines last turn" of this turn, for the red part of the path
void MinePassages();
void MinePassagesOnce();
// 1.0.50: where own ships flew through mines that no field on the map explains, and the smallest field that fits: only in the turn of the report
struct MineTrace { double x1, y1, x2, y2; i16 sid, turn; Bool whole; };
struct MineGuess { i16 x, y, r, turn; };
const std::vector<MineTrace>& MineTraces();
const std::vector<MineGuess>& MineGuesses();
// 1.0.41, every host: "Decloaked by Loki" when a tachyon field has found the ship in this turn, else empty
void DecloakedShips();
void RedFlags();
rt::PStr<40> MarkWord(i16 k);
rt::PStr<40> DecloakedBy(i16 ship);
// 1.0.48: a foreign ship the own ships have robbed in this turn
struct Robbed {
  Bool is, noFuel, noCargo;                                // all of it is gone: a robber had room left
  i32 fuel;                                                // taken, -1 = the message does not say it
};
Robbed RobbedShip(i16 ship);
std::vector<std::string> RobResult(i16 ship, size_t rows);         // 1.0.51: the same at the own ship, at most so many lines
i16 RobFailedAt(i16 ship);
// 1.0.51: the messages behind a marker: the main thing in lines, a further marker of the same place and kind, skulls for dying colonists
std::vector<std::string> MarkSays(i16 k);
Bool MarkRepeated(i16 k);
void SkullMarks();
constexpr int ASSUMED = -2;
Bool AssumedShip(const uVPAData::SRec& h);
i16 AssumedTarget(const uVPAData::SRec& s);
void init_(); void fini_(); void reset_();
}}
