// Part of GodPlanets. First version translated from vpa64/src/vpa/phdiplo.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
// 4.1.73: PHost / THost diplomacy (Alt-D), PHost command messages, special
// friendly codes, WinPlan turn keys without VPH35.DLL.
// Parts derived from PCC2ng / PCC2 / PCC 1.x, (C) Stefan Reuther & contributors,
// PCC II License Terms (LICENSE-PCC2.txt):
// - alliance command logic (PCC 1.x phost.pas: ReadAllianceCommands,
// GenAllianceString, SendAllianceCommands, Read/SendTAllianceCommands; kept in
// VPA as cc/phostm.pas but never compiled), c2ng game/alliance/hosthandler.cpp
// - PHost command templates (c2ng game/v3/command.cpp)
// - friendly code list format and the list itself (specs/fcodes.cc, here
// FCODES.TXT / phdfcode.inc), random code rules (c2ng game/spec/friendlycodelist.cpp)
// - WinPlan trailer keys: MAGIC_NUMBERS and setRegistrationKey (c2ng
// game/v3/turnfile.cpp), random number generator (c2ng util/randomnumbergenerator.cpp)
#include "PHDiplo.h"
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
#include "VPA2.h"
#include "VPA3.h"
#include "VPA4.h"
#include "VPACC.h"
#include "VPAData.h"
#include "VPAExit.h"
#include "VPAInit.h"
namespace GodPlanet {
namespace uPHDiplo {
struct RNames;
struct TFC;
constexpr int DipHelp = 31;
constexpr int NTempl = 27;
constexpr int MaxFC = 300;
constexpr int NMagic = 311;
#pragma pack(push,1)
struct RNames {
  rt::Arr<rt::Arr<Char,1,30>,1,11> full;
  rt::Arr<rt::Arr<Char,1,20>,1,11> short_;
  rt::Arr<rt::Arr<Char,1,12>,1,11> adj;
};
#pragma pack(pop)
static_assert(sizeof(RNames)==682);
#pragma pack(push,1)
struct TFC {
  rt::PStr<3> code;
  rt::PStr<15> flags;
  rt::PStr<70> desc;
};
#pragma pack(pop)
static_assert(sizeof(TFC)==91);
rt::PStr<255> IIFStr(Bool b, const rt::PStr<255>& a1, const rt::PStr<255>& a2);
void LoadRaceNames();
rt::PStr<255> RShort(i16 r);
rt::PStr<255> RAdj(i16 r);
void Title(const rt::PStr<255>& t, const rt::PStr<255>& keys, const rt::PStr<255>& hl);
void Leave(i16 mx, i16 my);
Bool CanEdit();
void DropCmd(uPHostM::TPHostCommand* p);
void ReadAllianceCommands(uPHostM::TPHostAllianceRecord& a);
rt::PStr<255> GenAllianceString(i16 offer, i16 cond);
void SendAllianceCommands(uPHostM::TPHostAllianceRecord& old, uPHostM::TPHostAllianceRecord& new_);
void HostAlliances(uPHostM::TPHostAllianceRecord& a);
void ReadTAlliance(rt::Open<u8> t);
void SendTAlliance(rt::Open<u8> t);
void RenameRace();
void PHostDiplomacy();
void THostDiplomacy();
rt::PStr<255> FillTempl(const rt::PStr<255>& t, i16 r);
i16 PickTemplate();
void FCAdd(const rt::PStr<255>& l, Bool extra);
void FCLoad();
Bool SameCI(const rt::PStr<255>& a, const rt::PStr<255>& b);
rt::PStr<255> FCNuSet(const rt::PStr<255>& f);
Bool FCRaceOK(const rt::PStr<255>& f, i16 r);
Bool FCHas(const rt::PStr<255>& f, Char c_);
Bool FCHostOK(const rt::PStr<255>& f);
Bool RegRestricted();
i16 FCFind(const rt::PStr<255>& s);
rt::PStr<255> FCDesc(i16 i);
#pragma pack(push,1)
struct PV {
  uPHDiplo::RNames RNames;
  Bool RNamesOK;
  rt::Arr<uPHDiplo::TFC*,1,300> FCList;
  i16 FCN;
  i16 FCX;
  Bool FCLoaded;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  rt::Arr<u8,1,11> RaceColor = {{uptcgraph::White, uptcgraph::Yellow, uptcgraph::LightGreen, uptcgraph::Brown, uptcgraph::Cyan, uptcgraph::LightMagenta, uptcgraph::LightGray, 
        uptcgraph::LightRed, uptcgraph::Magenta, uptcgraph::LightBlue, uptcgraph::LightCyan}};
  rt::Arr<rt::PStr<44>,1,27> Templ = {{rt::PStr<44>(rt::lit("allies add #r")), rt::PStr<44>(rt::lit("allies drop #r")), rt::PStr<44>(rt::lit("allies config #r +s +p +m +c +v")), 
        rt::PStr<44>(rt::lit("enemies add #r")), rt::PStr<44>(rt::lit("enemies drop #r")), rt::PStr<44>(rt::lit("remote control #s")), 
        rt::PStr<44>(rt::lit("remote allow #s")), rt::PStr<44>(rt::lit("remote forbid #s")), rt::PStr<44>(rt::lit("remote drop #s")), 
        rt::PStr<44>(rt::lit("remote allow default")), rt::PStr<44>(rt::lit("remote forbid default")), rt::PStr<44>(rt::lit("give ship #s to #r")), 
        rt::PStr<44>(rt::lit("give planet #p to #r")), rt::PStr<44>(rt::lit("beamup #s N0 T0 D0 M0 S0 C0 $0")), rt::PStr<44>(rt::lit("unload #s $0")), 
        rt::PStr<44>(rt::lit("transfer #s $0 to ")), rt::PStr<44>(rt::lit("show ship #s to #r")), rt::PStr<44>(rt::lit("show planet #p to #r")), 
        rt::PStr<44>(rt::lit("show minefield ")), rt::PStr<44>(rt::lit("refit #s ")), rt::PStr<44>(rt::lit("language english")), 
        rt::PStr<44>(rt::lit("filter yes")), rt::PStr<44>(rt::lit("send config")), rt::PStr<44>(rt::lit("send racenames")), 
        rt::PStr<44>(rt::lit("send fcodes")), rt::PStr<44>(rt::lit("race short ")), rt::PStr<44>(rt::lit("race long "))}};
  rt::Arr<rt::PStr<52>,1,27> TemplInfo = {{rt::PStr<52>(rt::lit("offer an alliance (PHost)")), rt::PStr<52>(rt::lit("drop an alliance")), 
        rt::PStr<52>(rt::lit("ally privileges: + yes, ~ conditional, - no")), rt::PStr<52>(rt::lit("permanent enemy (PHost 4.0i+)")), 
        rt::PStr<52>(rt::lit("drop permanent enemy")), rt::PStr<52>(rt::lit("request control of a foreign ship")), 
        rt::PStr<52>(rt::lit("allow remote control of own ship")), rt::PStr<52>(rt::lit("forbid remote control")), 
        rt::PStr<52>(rt::lit("give back a controlled ship")), rt::PStr<52>(rt::lit("new ships may be remote controlled")), 
        rt::PStr<52>(rt::lit("new ships may not be remote controlled")), rt::PStr<52>(rt::lit("give a ship away")), 
        rt::PStr<52>(rt::lit("give a planet away")), rt::PStr<52>(rt::lit("gather cargo from a planet (N T D M S C $)")), 
        rt::PStr<52>(rt::lit("unload cash/ammo onto a foreign planet")), rt::PStr<52>(rt::lit("transfer cash/ammo to a foreign ship")), 
        rt::PStr<52>(rt::lit("show a ship to players")), rt::PStr<52>(rt::lit("show a planet to players")), 
        rt::PStr<52>(rt::lit("show a minefield (id, to, players)")), rt::PStr<52>(rt::lit("refit a ship (see PHost docs)")), 
        rt::PStr<52>(rt::lit("language of the host messages")), rt::PStr<52>(rt::lit("host-side message filter yes/no")), 
        rt::PStr<52>(rt::lit("request PCONFIG.SRC (comes in UTIL.DAT)")), rt::PStr<52>(rt::lit("request the race names")), 
        rt::PStr<52>(rt::lit("request the friendly code list")), rt::PStr<52>(rt::lit("change your short race name")), 
        rt::PStr<52>(rt::lit("change your long race name"))}};
  rt::Arr<rt::PStr<90>,1,134> FCBuiltin = {{rt::PStr<90>(rt::lit("AAA,us+1,New %-1 Ship")), rt::PStr<90>(rt::lit("ald,sra,Alchemy Duranium only")), 
        rt::PStr<90>(rt::lit("alm,sra,Alchemy Molybdenum only")), rt::PStr<90>(rt::lit("alt,sra,Alchemy Tritanium only")), 
        rt::PStr<90>(rt::lit("anc,Ts+6,(VPHOST) Assimilate native clans on ship")), rt::PStr<90>(rt::lit("ATT,p,Attack ships in orbit that have fuel")), 
        rt::PStr<90>(rt::lit("BBB,us+2,New %-2 Ship")), rt::PStr<90>(rt::lit("bdm,s,Beam down money")), 
        rt::PStr<90>(rt::lit("bd0,Bs,Beam down 100 megacredits")), rt::PStr<90>(rt::lit("bd1,Bs,Beam down 10 megacredits")), 
        rt::PStr<90>(rt::lit("bd2,Bs,Beam down 20 megacredits")), rt::PStr<90>(rt::lit("bd3,Bs,Beam down 30 megacredits")), 
        rt::PStr<90>(rt::lit("bd4,Bs,Beam down 40 megacredits")), rt::PStr<90>(rt::lit("bd5,Bs,Beam down 50 megacredits")), 
        rt::PStr<90>(rt::lit("bd6,Bs,Beam down 60 megacredits")), rt::PStr<90>(rt::lit("bd7,Bs,Beam down 70 megacredits")), 
        rt::PStr<90>(rt::lit("bd8,Bs,Beam down 80 megacredits")), rt::PStr<90>(rt::lit("bd9,Bs,Beam down 90 megacredits")), 
        rt::PStr<90>(rt::lit("bdh,Bs,Beam down half of the megacredits")), rt::PStr<90>(rt::lit("bdq,Bs,Beam down a quarter of the megacredits")), 
        rt::PStr<90>(rt::lit("btf,sc,Transfer fighters to ships at this location")), rt::PStr<90>(rt::lit("btm,s,Transfer money to ships at this location")), 
        rt::PStr<90>(rt::lit("btt,sc,Transfer torpedoes to ships at this location")), rt::PStr<90>(rt::lit("bum,p,Beam up money")), 
        rt::PStr<90>(rt::lit("CCC,us+3,New %-3 Ship")), rt::PStr<90>(rt::lit("cln,sr-57,Clone ship when at starbase")), 
        rt::PStr<90>(rt::lit("con,Vp,Get the HConfig settings")), rt::PStr<90>(rt::lit("crc,Ts+9,(VPHOST) Construct Robot clans on ship")), 
        rt::PStr<90>(rt::lit("DDD,us+4,New %-4 Ship")), rt::PStr<90>(rt::lit("dmp,br,Recycle parts not used for ship building (\"Dump\")")), 
        rt::PStr<90>(rt::lit("ee1,Ts-1,Cancel alliance with %1")), rt::PStr<90>(rt::lit("ee2,Ts-2,Cancel alliance with %2")), 
        rt::PStr<90>(rt::lit("ee3,Ts-3,Cancel alliance with %3")), rt::PStr<90>(rt::lit("ee4,Ts-4,Cancel alliance with %4")), 
        rt::PStr<90>(rt::lit("ee5,Ts-5,Cancel alliance with %5")), rt::PStr<90>(rt::lit("ee6,Ts-6,Cancel alliance with %6")), 
        rt::PStr<90>(rt::lit("ee7,Ts-7,Cancel alliance with %7")), rt::PStr<90>(rt::lit("ee8,Ts-8,Cancel alliance with %8")), 
        rt::PStr<90>(rt::lit("ee9,Ts-9,Cancel alliance with %9")), rt::PStr<90>(rt::lit("eea,Ts-a,Cancel alliance with %A")), 
        rt::PStr<90>(rt::lit("eeb,Ts-b,Cancel alliance with %B")), rt::PStr<90>(rt::lit("EEE,us+5,New %-5 Ship")), 
        rt::PStr<90>(rt::lit("ff1,Ts-1,Offer/accept alliance with %1")), rt::PStr<90>(rt::lit("ff2,Ts-2,Offer/accept alliance with %2")), 
        rt::PStr<90>(rt::lit("ff3,Ts-3,Offer/accept alliance with %3")), rt::PStr<90>(rt::lit("ff4,Ts-4,Offer/accept alliance with %4")), 
        rt::PStr<90>(rt::lit("ff5,Ts-5,Offer/accept alliance with %5")), rt::PStr<90>(rt::lit("ff6,Ts-6,Offer/accept alliance with %6")), 
        rt::PStr<90>(rt::lit("ff7,Ts-7,Offer/accept alliance with %7")), rt::PStr<90>(rt::lit("ff8,Ts-8,Offer/accept alliance with %8")), 
        rt::PStr<90>(rt::lit("ff9,Ts-9,Offer/accept alliance with %9")), rt::PStr<90>(rt::lit("ffa,Ts-a,Offer/accept alliance with %A")), 
        rt::PStr<90>(rt::lit("ffb,Ts-b,Offer/accept alliance with %B")), rt::PStr<90>(rt::lit("FFF,us+6,New %-6 Ship")), 
        rt::PStr<90>(rt::lit("GGG,us+7,New %-7 Ship")), rt::PStr<90>(rt::lit("gs1,s-1,Give ship to %1")), rt::PStr<90>(rt::lit("gs2,s-2,Give ship to %2")), 
        rt::PStr<90>(rt::lit("gs3,s-3,Give ship to %3")), rt::PStr<90>(rt::lit("gs4,s-4,Give ship to %4")), rt::PStr<90>(rt::lit("gs5,s-5,Give ship to %5")), 
        rt::PStr<90>(rt::lit("gs6,s-6,Give ship to %6")), rt::PStr<90>(rt::lit("gs7,s-7,Give ship to %7")), rt::PStr<90>(rt::lit("gs8,s-8,Give ship to %8")), 
        rt::PStr<90>(rt::lit("gs9,s-9,Give ship to %9")), rt::PStr<90>(rt::lit("gsa,s-a,Give ship to %A")), rt::PStr<90>(rt::lit("gsb,s-b,Give ship to %B")), 
        rt::PStr<90>(rt::lit("HHH,us+8,New %-8 Ship")), rt::PStr<90>(rt::lit("HYP,s,Activate Hyperdrive")), rt::PStr<90>(rt::lit("III,us+9,New %-9 Ship")), 
        rt::PStr<90>(rt::lit("JJJ,us+a,New %-A Ship")), rt::PStr<90>(rt::lit("KKK,us+b,New %-B Ship")), 
        rt::PStr<90>(rt::lit("lfm,sc+9ab,Load minerals for fighters and build them")), 
        rt::PStr<90>(rt::lit("LFM,Tsc+9ab,Build fighters from minerals in cargo space")), rt::PStr<90>(rt::lit("md0,src,Lay 100 torpedoes as mines")), 
        rt::PStr<90>(rt::lit("md1,src,Lay 10 torpedoes as mines")), rt::PStr<90>(rt::lit("md2,src,Lay 20 torpedoes as mines")), 
        rt::PStr<90>(rt::lit("md3,src,Lay 30 torpedoes as mines")), rt::PStr<90>(rt::lit("md4,src,Lay 40 torpedoes as mines")), 
        rt::PStr<90>(rt::lit("md5,src,Lay 50 torpedoes as mines")), rt::PStr<90>(rt::lit("md6,src,Lay 60 torpedoes as mines")), 
        rt::PStr<90>(rt::lit("md7,src,Lay 70 torpedoes as mines")), rt::PStr<90>(rt::lit("md8,src,Lay 80 torpedoes as mines")), 
        rt::PStr<90>(rt::lit("md9,src,Lay 90 torpedoes as mines")), rt::PStr<90>(rt::lit("mda,Nsc,Lay all of your torpedoes as mines")), rt::PStr<90>(rt::lit("EDF,Cp+a,Energy Defense Field: no attack from orbit (20 defense, 25 fuel, no base)")), rt::PStr<90>(rt::lit("mdh,src,Lay half of your torpedoes as mines")), 
        rt::PStr<90>(rt::lit("mdq,src,Lay a quarter of your torpedoes as mines")), rt::PStr<90>(rt::lit("mi1,src,Lay a %-1 mine field")), 
        rt::PStr<90>(rt::lit("mi2,src,Lay a %-2 mine field")), rt::PStr<90>(rt::lit("mi3,src,Lay a %-3 mine field")), 
        rt::PStr<90>(rt::lit("mi4,src,Lay a %-4 mine field")), rt::PStr<90>(rt::lit("mi5,src,Lay a %-5 mine field")), 
        rt::PStr<90>(rt::lit("mi6,src,Lay a %-6 mine field")), rt::PStr<90>(rt::lit("mi7,src,Lay a %-7 mine field")), 
        rt::PStr<90>(rt::lit("mi8,src,Lay a %-8 mine field")), rt::PStr<90>(rt::lit("mi9,src,Lay a %-9 mine field")), 
        rt::PStr<90>(rt::lit("mia,src,Lay a %-A mine field")), rt::PStr<90>(rt::lit("mib,src,Lay a %-B mine field")), 
        rt::PStr<90>(rt::lit("mkt,src,Build torpedoes from minerals in cargo")), 
        rt::PStr<90>(rt::lit("msc,src,Collect mines when sweeping, and build torps (\"Mine Scoop\")")), 
        rt::PStr<90>(rt::lit("NAL,sra,No alchemy, to transport supplies")), rt::PStr<90>(rt::lit("nat,Psra,Alchemy Dur + Mol only")), 
        rt::PStr<90>(rt::lit("nad,Psra,Alchemy Tri + Mol only")), rt::PStr<90>(rt::lit("nam,Psra,Alchemy Tri + Dur only")), 
        rt::PStr<90>(rt::lit("nat,Esa,Alchemy Dur + Mol only (6 supplies = 1 of each)")), 
        rt::PStr<90>(rt::lit("nad,Esa,Alchemy Tri + Mol only (6 supplies = 1 of each)")), 
        rt::PStr<90>(rt::lit("nam,Esa,Alchemy Tri + Dur only (6 supplies = 1 of each)")), rt::PStr<90>(rt::lit("nbr,s+57,Don't use Tow Capture mission")), 
        rt::PStr<90>(rt::lit("noc,Tp,Do not send HConfig messages")), rt::PStr<90>(rt::lit("NTP,sc,Use neither fighters nor torps in fight")), 
        rt::PStr<90>(rt::lit("NUK,p,Attack all ships in orbit, whether they have fuel or not (\"Nuke\")")), 
        rt::PStr<90>(rt::lit("PB1,b,Priority Build, highest priority")), rt::PStr<90>(rt::lit("PB2,b,Priority Build, 2nd")), 
        rt::PStr<90>(rt::lit("PB3,b,Priority Build, 3rd")), rt::PStr<90>(rt::lit("PB4,b,Priority Build, 4th")), 
        rt::PStr<90>(rt::lit("PB5,b,Priority Build, 5th")), rt::PStr<90>(rt::lit("PB6,b,Priority Build, 6th")), 
        rt::PStr<90>(rt::lit("PB7,b,Priority Build, 7th")), rt::PStr<90>(rt::lit("PB8,b,Priority Build, 8th")), 
        rt::PStr<90>(rt::lit("PB9,b,Priority Build, 9th")), rt::PStr<90>(rt::lit("rb1,Rb,Regular Build (without priority points), highest priority")), 
        rt::PStr<90>(rt::lit("rb2,Rb,Regular Build (without priority points), 2nd")), 
        rt::PStr<90>(rt::lit("rb3,Rb,Regular Build (without priority points), 3rd")), 
        rt::PStr<90>(rt::lit("rb4,Rb,Regular Build (without priority points), 4th")), 
        rt::PStr<90>(rt::lit("rb5,Rb,Regular Build (without priority points), 5th")), 
        rt::PStr<90>(rt::lit("rb6,Rb,Regular Build (without priority points), 6th")), 
        rt::PStr<90>(rt::lit("rb7,Rb,Regular Build (without priority points), 7th")), 
        rt::PStr<90>(rt::lit("rb8,Rb,Regular Build (without priority points), 8th")), 
        rt::PStr<90>(rt::lit("rb9,Rb,Regular Build (without priority points), 9th")), rt::PStr<90>(rt::lit("pop,s,Explode Glory Device after movement")), 
        rt::PStr<90>(rt::lit("trg,s,Explode Glory Device when detecting a cloaked enemy (\"Trigger\")")), rt::PStr<90>(rt::lit("WRS,Ps,Wormhole Scan")), 
        rt::PStr<90>(rt::lit("WRT,Ps,Wormhole Travel")), rt::PStr<90>(rt::lit("\?\?\?,usp,*DO NOT USE* - PCC's fallback-friendly code"))}};
  rt::Arr<i32,0,310> Magic = {{1585242373, 458484639, 1702713875, 2131768570, 943874411, 1531045611, 622829488, 660770929, 473301358, 1868910709, 439267666, 1259778247, 187160419, 
        205520992, 1162432602, 2048525217, 663275107, 1945076761, 1912495862, 372583676, 2110506768, 972564220, 1627953855, 1696231547, 1825551059, 690525357, 
        1425805634, 1273009202, 1643106825, 1033503714, 1773067018, 1444056607, 841306782, 1311137219, 472310692, 1658228604, 214806212, 1638334074, 870981249, 
        1438230436, 1722981495, 383237037, 1014208183, 1950729749, 1381216466, 1149684732, 1475271197, 990158844, 659846975, 131158828, 1269952134, 1929873739, 
        149943298, 94038386, 1639179540, 519578396, 649680371, 2139806121, 48126387, 1820750093, 2002158429, 834011058, 127330762, 1341047341, 45011247, 
        1210785240, 102394054, 1033444233, 1452787209, 1636216880, 2001004855, 196571844, 768753436, 1715639759, 9036553, 550413001, 1195957868, 566073290, 
        1386247611, 725117880, 637842515, 782679024, 614960412, 1259473924, 710893647, 137748852, 808495109, 1174108532, 2141228605, 1298353301, 1989952843, 
        607318838, 1868217839, 2046567417, 1297732528, 886928938, 533473933, 667670866, 1241783877, 1634258231, 1529167548, 1048674755, 108553737, 442206379, 
        1427828321, 178793040, 57025576, 1886069810, 1452681265, 392872129, 1749094387, 1931946557, 610131601, 497923660, 800378618, 833787008, 1047995126, 
        867114247, 108316439, 1889137816, 1566927898, 1606954817, 2129997452, 176508207, 1504084876, 781656333, 1575411145, 952282888, 1920012969, 725392878, 
        442033280, 2055008888, 125996860, 648896510, 1271579722, 734745843, 457213090, 101154514, 1253209494, 649313503, 665663012, 1284757233, 526008074, 
        1128559135, 708376521, 1888247159, 637430572, 1297014774, 84473586, 1938406737, 278055502, 2082329430, 784004382, 886858342, 487519681, 979889529, 
        2118032563, 376523135, 2037399162, 494383465, 1744352698, 533745717, 752066469, 1518627158, 347571084, 1270232880, 460005993, 1754379254, 1431354806, 
        103810045, 676346171, 948969734, 1270441550, 562587328, 305781542, 48494333, 263492952, 1020466270, 190108896, 1009887493, 1263640424, 2136294797, 
        951195719, 1154885409, 533815976, 707619918, 1293089160, 1565561820, 1424862457, 2024541688, 1849356050, 804648133, 1041775421, 1752468846, 2051572786, 
        749910457, 1708669854, 1592915884, 1123095599, 1460717743, 1948843781, 1082061162, 1152635918, 1881839283, 760734026, 1910315568, 1258782923, 
        2051380841, 1725205147, 585278536, 1106219491, 444629203, 1099824661, 734821072, 2025557656, 657473172, 255537853, 291983710, 286553905, 42517818, 
        670349676, 870581336, 1127381655, 1839475352, 632654867, 547547534, 1471914002, 1512583684, 890892484, 1857789058, 1587065657, 709203658, 1447182906, 
        950862839, 1854232374, 1589606089, 18301536, 700074959, 415606342, 1405416566, 1289157530, 1227135268, 340764183, 419122630, 1884968096, 326246210, 
        540566661, 853062096, 1975701318, 1492562570, 1963382636, 1075710563, 758982437, 2060895641, 1152739182, 1371354866, 800770398, 1598945131, 79563287, 
        694771023, 1704620086, 248109047, 95128540, 1062172273, 810095152, 2013227291, 1998220334, 1498632230, 1836447618, 217773428, 986641406, 603013591, 
        1230144401, 1075426659, 1746848829, 817629711, 186988432, 1484074762, 843442591, 776096924, 1024866700, 2027642148, 1049701698, 247896996, 387855251, 
        857506062, 165410039, 1748384075, 1958279260, 1593211160, 1998805368, 1633675306, 2048559498, 1569149953, 1404385053, 784606841, 1589733669, 373455454, 
        909199500, 1312922206, 408034973, 997233876, 963117498, 742951874, 10752697, 574771227, 794412355, 92609016, 392712605, 964282276, 1732686549}};
  rt::Arr<rt::PStr<12>,1,3> RenameRace_LN = {{rt::PStr<12>(rt::lit("Full name")), rt::PStr<12>(rt::lit("Short name")), rt::PStr<12>(rt::lit("Adjective"))}};
  rt::Arr<u8,1,3> RenameRace_LL = {{30, 20, 12}};
  rt::Arr<i16,0,6> PHostDiplomacy_CX = {{22, 28, 34, 40, 46, 52, 58}};
  rt::Arr<rt::PStr<5>,0,6> PHostDiplomacy_CN = {{rt::PStr<5>(rt::lit("Ally")), rt::PStr<5>(rt::lit("Ship")), rt::PStr<5>(rt::lit("Plnt")), rt::PStr<5>(rt::lit("Mine")), rt::PStr<5>(rt::lit("Comb")), 
        rt::PStr<5>(rt::lit("Visn")), rt::PStr<5>(rt::lit("Enemy"))}};
  rt::Arr<rt::PStr<36>,0,3> THostDiplomacy_TN = {{rt::PStr<36>(rt::lit("-")), rt::PStr<36>(rt::lit("ff  offer / accept alliance")), rt::PStr<36>(rt::lit("FF  alliance + vision (3.22.039+)")), 
        rt::PStr<36>(rt::lit("ee  cancel alliance"))}};
};
#pragma pack(pop)
static PC pc;

// help page of the PHost / THost diplomacy
rt::PStr<255> IIFStr(Bool b, const rt::PStr<255>& a1, const rt::PStr<255>& a2) {
  rt::PStr<255> IIFStr_r;
  if (b) {
    rt::sassign(IIFStr_r, rt::sv(a1));
  } else {
    rt::sassign(IIFStr_r, rt::sv(a2));
  }
  return IIFStr_r;
}

void LoadRaceNames() {
  rt::File f;
  if (uPHDiplo::pv.RNamesOK) {
    return;
  }
  rt::fill(&uPHDiplo::pv.RNames, (int)sizeof(uPHDiplo::RNames), ' ');
  if (uVPAData::OpenData(f, rt::PStr<24>(rt::lit("RACE.NM")), uAuxF::No)) {
    rt::blockread(f, &uPHDiplo::pv.RNames, (int)sizeof(uPHDiplo::RNames));
    uVPAData::CloseData(f);
  }
  if (rt::ioresult() != 0) {
    ;
  }
  uPHDiplo::pv.RNamesOK = uAuxF::Yes;
}

rt::PStr<255> RShort(i16 r) {
  rt::PStr<255> s;
  rt::PStr<255> RShort_r;
  uPHDiplo::LoadRaceNames();
  if (r < 1 || r > 11) {
    rt::sassign(RShort_r, rt::lit("\?"));
    return RShort_r;
  }
  rt::sassign(s, rt::sv(uPHDiplo::pv.RNames.short_[r]));
  uStrF::Trim(s);
  if (rt::empty(s)) {
    rt::sassign(s, rt::sv(uVPAData::v.RaceName[r]));
    uStrF::Trim(s);
  }
  rt::sassign(RShort_r, rt::sv(s));
  return RShort_r;
}

rt::PStr<255> RAdj(i16 r) {
  rt::PStr<255> s;
  rt::PStr<255> RAdj_r;
  uPHDiplo::LoadRaceNames();
  if (r < 1 || r > 11) {
    rt::sassign(RAdj_r, rt::lit("\?"));
    return RAdj_r;
  }
  rt::sassign(s, rt::sv(uPHDiplo::pv.RNames.adj[r]));
  uStrF::Trim(s);
  if (rt::empty(s)) {
    rt::sassign(s, rt::sv(uPHDiplo::RShort(r)));
  }
  rt::sassign(RAdj_r, rt::sv(s));
  return RAdj_r;
}

void Title(const rt::PStr<255>& t, const rt::PStr<255>& keys, const rt::PStr<255>& hl) {
  uptcgraph::ClearDevice();
  uptcgraph::SetLineStyle(uptcgraph::SolidLn, 0, uptcgraph::NormWidth);
  uptcgraph::SetColor(uptcgraph::White);
  uptcgraph::OutTextXY(0, 0, rt::cat(rt::lit("Turn "), rt::sv(uStrF::NStr(uVPAData::c.today))));
  uptcgraph::OutTextXY(uScreen::SRX - t.len * 8, 0, t);
  uptcgraph::Line(uScreen::SRX - t.len * 8, 9, uScreen::SRX, 9);
  uptcgraph::SetColor(uptcgraph::LightGray);
  uptcgraph::OutTextXY(0, 14, keys);
  uptcgraph::SetColor(uptcgraph::White);
  uptcgraph::OutTextXY(0, 14, hl);
  uptcgraph::Line(0, 28, uScreen::SRX, 28);
}

void Leave(i16 mx, i16 my) {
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
  uScreen::c.ch = 2;
}

Bool CanEdit() {
  Bool CanEdit_r;
  CanEdit_r = uVPAData::c.RWMode && uVPAData::v.turn == uVPAData::c.today && !uVPAData::SimBlock();
  return CanEdit_r;
}

// ---------------------------------------------------------------- commands
// unlink and free one command of the list (phostm keeps FreePHostCommand private)
void DropCmd(uPHostM::TPHostCommand* p) {
  uPHostM::TPHostCommand* q;
  if (p == nullptr) {
    return;
  }
  if (uPHostM::c.phc == p) {
    uPHostM::c.phc = rt::nn(p)->Next;
  } else {
    q = uPHostM::c.phc;
    while (q != nullptr && rt::nn(q)->Next != p) {
      q = rt::nn(q)->Next;
    }
    if (q == nullptr) {
      return;
    }
    rt::nn(q)->Next = rt::nn(p)->Next;
  }
  rt::freemem((void*)p);
}

// PCC 1.x phost.pas:ReadAllianceCommands - apply the queued commands to a
void ReadAllianceCommands(uPHostM::TPHostAllianceRecord& a) {
  uPHostM::TPHostCommand* p;
  i16 i;
  i16 j;
  p = uPHostM::c.phc;
  while (p != nullptr) {
    if (rt::nn(p)->Id >= 1 && rt::nn(p)->Id <= 11) {
      switch (rt::nn(p)->Cmd) {
      case uPHostM::phc_ConfigAlly: {
        for (rt::Up f1(j, 1, rt::nn(p)->Arg.len - 1); f1.go; f1.next()) {
          i = rt::pos(rt::chs((Char)(rt::nn(p)->Arg[j + 1] | 32)), rt::sv(uPHostM::c.pha_String)) - 1;
          if (i >= 0) {
            i = rt::shls(1, i);
            switch (rt::nn(p)->Arg[j]) {
            case '-': {
              a.OfferedTo[rt::nn(p)->Id] = a.OfferedTo[rt::nn(p)->Id] & (i16)~i;
              a.ConditionalTo[rt::nn(p)->Id] = a.ConditionalTo[rt::nn(p)->Id] & (i16)~i;
              break;
            }
            case '+': {
              a.OfferedTo[rt::nn(p)->Id] = a.OfferedTo[rt::nn(p)->Id] | i;
              a.ConditionalTo[rt::nn(p)->Id] = a.ConditionalTo[rt::nn(p)->Id] & (i16)~i;
              break;
            }
            case '~': {
              a.OfferedTo[rt::nn(p)->Id] = a.OfferedTo[rt::nn(p)->Id] | i;
              a.ConditionalTo[rt::nn(p)->Id] = a.ConditionalTo[rt::nn(p)->Id] | i;
              break;
            }
            }
          }
        }
        break;
      }
      case uPHostM::phc_AddDropAlly: {
        if ((rt::nn(p)->Arg[1] | 32) == 97) {
          a.OfferedTo[rt::nn(p)->Id] = a.OfferedTo[rt::nn(p)->Id] | uPHostM::pha_Valid;
        } else {
          a.OfferedTo[rt::nn(p)->Id] = a.OfferedTo[rt::nn(p)->Id] & -129;
        }
        break;
      }
      case uPHostM::phc_Enemies: {
        if ((rt::nn(p)->Arg[1] | 32) == 97) {
          a.OfferedTo[rt::nn(p)->Id] = a.OfferedTo[rt::nn(p)->Id] | uPHostM::pha_Enemy;
        } else {
          a.OfferedTo[rt::nn(p)->Id] = a.OfferedTo[rt::nn(p)->Id] & -33;
        }
        break;
      }
      }
    }
    p = rt::nn(p)->Next;
  }
}

// PCC 1.x phost.pas:GenAllianceString
rt::PStr<255> GenAllianceString(i16 offer, i16 cond) {
  rt::PStr<255> s;
  i16 j;
  rt::PStr<255> GenAllianceString_r;
  s.len = 0;
  for (rt::Up f2(j, 0, 4); f2.go; f2.next()) {
    if (j != 0) {
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" ")));
    }
    if ((rt::shrs(offer, j) & 1) != 0) {
      if ((rt::shrs(cond, j) & 1) != 0) {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("~")));
      } else {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("+")));
      }
    } else {
      rt::sassign(s, rt::cat(rt::sv(s), rt::lit("-")));
    }
    rt::sassign(s, rt::cat(rt::sv(s), rt::chs(uPHostM::c.pha_String[j + 1])));
  }
  rt::sassign(GenAllianceString_r, rt::sv(s));
  return GenAllianceString_r;
}

// PCC 1.x phost.pas:SendAllianceCommands - replace the alliance and enemy
// commands by those that lead from old to new
void SendAllianceCommands(uPHostM::TPHostAllianceRecord& old, uPHostM::TPHostAllianceRecord& new_) {
  uPHostM::TPHostCommand* p;
  uPHostM::TPHostCommand* q;
  i16 i;
  i16 j;
  rt::PStr<255> s;
  p = uPHostM::c.phc;
  while (p != nullptr) {
    q = rt::nn(p)->Next;
    if ((rt::nn(p)->Cmd == uPHostM::phc_AddDropAlly || rt::nn(p)->Cmd == uPHostM::phc_ConfigAlly) || rt::nn(p)->Cmd == uPHostM::phc_Enemies) {
      uPHDiplo::DropCmd(p);
    }
    p = q;
  }
  for (rt::Up f3(i, 1, 11); f3.go; f3.next()) {
    if (i != uVPAData::v.player) {
      if (((new_.OfferedTo[i] ^ old.OfferedTo[i]) & uPHostM::pha_Enemy) != 0) {
        if ((new_.OfferedTo[i] & uPHostM::pha_Enemy) == 0) {
          rt::sassign(s, rt::lit("drop"));
        } else {
          rt::sassign(s, rt::lit("add"));
        }
        uPHostM::SetPHostCmd(uPHostM::phc_Enemies, i, s);
      }
      j = 0;
      if ((new_.OfferedTo[i] & uPHostM::pha_Valid) == 0) {
        new_.OfferedTo[i] = new_.OfferedTo[i] & uPHostM::pha_Enemy;
      }
      if (((old.OfferedTo[i] ^ new_.OfferedTo[i]) & uPHostM::pha_Valid) != 0) {
        if ((new_.OfferedTo[i] & uPHostM::pha_Valid) != 0) {
          rt::sassign(s, rt::lit("add"));
          j = 1;
        } else {
          rt::sassign(s, rt::lit("drop"));
        }
        uPHostM::SetPHostCmd(uPHostM::phc_AddDropAlly, i, s);
      }
      rt::sassign(s, rt::sv(uPHDiplo::GenAllianceString(new_.OfferedTo[i], new_.ConditionalTo[i])));
      if ((new_.OfferedTo[i] & uPHostM::pha_Valid) != 0 && (j != 0 || rt::cmp(rt::sv(s), rt::sv(uPHDiplo::GenAllianceString(old.OfferedTo[i], old.ConditionalTo[i]))) != 0)) {
        uPHostM::SetPHostCmd(uPHostM::phc_ConfigAlly, i, s);
      }
    }
  }
}

// the alliance state the host reported (UTIL.DAT 22 and 54)
void HostAlliances(uPHostM::TPHostAllianceRecord& a) {
  i16 i;
  a = uPHostM::v.PAlliance;
  for (rt::Up f4(i, 1, 11); f4.go; f4.next()) {
    a.OfferedTo[i] = a.OfferedTo[i] & -33;
    if ((uPHostM::v.PEnemies & rt::shls(1, i)) != 0) {
      a.OfferedTo[i] = a.OfferedTo[i] | uPHostM::pha_Enemy;
    }
  }
}

// c2ng hosthandler.cpp / PCC 1.x ReadTAllianceCommands: THost codes of the
// queued $thost-allies command; 0 none, 1 ff, 2 FF, 3 ee
void ReadTAlliance(rt::Open<u8> t) {
  uPHostM::TPHostCommand* p;
  i16 i;
  i16 r;
  for (rt::Up f5(i, 0, t.hi); f5.go; f5.next()) {
    t[i] = 0;
  }
  p = uPHostM::GetPHostCmd(uPHostM::phc_TAlliance, 0);
  if (p == nullptr) {
    return;
  }
  i = 1;
  while (i + 2 <= rt::nn(p)->Arg.len) {
    r = rt::pos(rt::chs(rt::upcase(rt::nn(p)->Arg[i + 2])), rt::sv(uVPACC::c.Elf));
    if (r >= 1 && r <= 11 && r <= t.hi) {
      if (rt::nn(p)->Arg[i] == 'e') {
        t[r] = 3;
      } else if (rt::nn(p)->Arg[i] == 'F') {
        t[r] = 2;
      } else {
        t[r] = 1;
      }
    }
    i += 3;
  }
}

void SendTAlliance(rt::Open<u8> t) {
  rt::PStr<255> s;
  i16 i;
  s.len = 0;
  for (rt::Up f6(i, 1, 11); f6.go; f6.next()) {
    if (i <= t.hi && i != uVPAData::v.player) {
      switch (t[i]) {
      case 1: {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("ff"), rt::chs(rt::lowcase(uVPACC::c.Elf[i]))));
        break;
      }
      case 2: {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("FF"), rt::chs(rt::lowcase(uVPACC::c.Elf[i]))));
        break;
      }
      case 3: {
        rt::sassign(s, rt::cat(rt::sv(s), rt::lit("ee"), rt::chs(rt::lowcase(uVPACC::c.Elf[i]))));
        break;
      }
      }
    }
  }
  if (rt::empty(s)) {
    uPHostM::RemovePHostCmd(uPHostM::phc_TAlliance, 0);
  } else {
    uPHostM::SetPHostCmd(uPHostM::phc_TAlliance, 0, s);
  }
}

void THostAllyFCodes(const rt::PStr<255>& arg, rt::PStr<255>& codes) {
  i16 i;
  codes.len = 0;
  i = 1;
  while (i + 2 <= arg.len) {
    if (rt::in(arg[i], {{'e','e'}, {'f','f'}, {'F','F'}}) && arg[i + 1] == arg[i] && rt::pos(rt::chs(rt::upcase(arg[i + 2])), rt::sv(uVPACC::c.Elf)) > 0) {
      rt::sassign(codes, rt::cat(rt::sv(codes), rt::sv(rt::copy(rt::sv(arg), i, 3))));
    }
    i += 3;
  }
}

// ----------------------------------------------------------- race names
void RenameRace() {
  i16 i;
  rt::PStr<255> s;
  uPHostM::TPHostCommand* p;
  i16 y;
  y = 300;
  for (rt::Up f7(i, 1, 3); f7.go; f7.next()) {
    uScreen::Clear(0, y, uScreen::SRX, y + 40);
    uptcgraph::SetColor(uptcgraph::LightGray);
    switch (i) {
    case 1: {
      rt::sassign(s, rt::sv(uPHDiplo::pv.RNames.full[uVPAData::v.player]));
      break;
    }
    case 2: {
      rt::sassign(s, rt::sv(uPHDiplo::pv.RNames.short_[uVPAData::v.player]));
      break;
    }
    case 3: {
      rt::sassign(s, rt::sv(uPHDiplo::pv.RNames.adj[uVPAData::v.player]));
      break;
    }
    }
    uStrF::Trim(s);
    p = uPHostM::GetPHostCmd(uPHostM::phc_SetRaceName, i);
    if (p != nullptr) {
      rt::sassign(s, rt::sv(rt::nn(p)->Arg));
    }
    uptcgraph::OutTextXY(4, y, rt::cat(rt::lit("Race name - "), rt::sv(uPHDiplo::pc.RenameRace_LN[i]), rt::lit(" (max. "), rt::sv(uStrF::NStr(uPHDiplo::pc.RenameRace_LL[i])), rt::lit("), Enter = keep, Esc = stop:")));
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(4, y + 12, s);
    rt::sassign(s, rt::sv(uScreen::GetStrMore(4, y + 24, uPHDiplo::pc.RenameRace_LL[i], rt::PStr<40>(rt::sv(s)))));
    if (uScreen::v.GetStrKey == 27) {
      return;
    }
    uStrF::Trim(s);
    if (!rt::empty(s)) {
      uPHostM::SetPHostCmd(uPHostM::phc_SetRaceName, i, s);
      uVPAData::c.DataChg = uAuxF::Yes;
    }
  }
}

// ------------------------------------------------------- PHost diplomacy
struct PHostDiplomacy_F {
  uPHostM::TPHostAllianceRecord old;
  uPHostM::TPHostAllianceRecord new_;
  rt::Arr<u8,1,11> row;
  i16 rows;
  i16 cur;
  i16 col;
  i16 i;
  u16 k;
  i16 mx;
  i16 my;
  Bool edit;
  Bool chg;
  rt::PStr<80> msg;
  static constexpr int Y0 = 56;
  Char MineCh(i16 o, i16 c_, i16 bit) {
    Char MineCh_r;
    if ((o & bit) == 0) {
      MineCh_r = '.';
    } else if ((c_ & bit) != 0) {
      MineCh_r = '~';
    } else {
      MineCh_r = '+';
    }
    return MineCh_r;
  }
  // 4.1.80: his web mines (minefield level): green = no hit and no drain, red = both, white =
  // no alliance report.  As the PHost PDK: PlayersAreAllies and PlayerAllowsAlly - both must
  // offer the alliance, a conditional level counts only when we offer it too
  u8 WebColor(i16 r) {
    u8 WebColor_r;
    if (!uPHostM::v.PAllyValid) {
      WebColor_r = uptcgraph::White;
    } else if ((old.OfferedFrom[r] & new_.OfferedTo[r] & uPHostM::pha_Valid) != 0 && (old.OfferedFrom[r] & uPHostM::pha_Mines) != 0 && ((old.ConditionalFrom[r] & uPHostM::pha_Mines) == 0 || (new_.OfferedTo[r] & uPHostM::pha_Mines) != 0)) {
      WebColor_r = uptcgraph::LightGreen;
    } else {
      WebColor_r = uptcgraph::LightRed;
    }
    return WebColor_r;
  }
  void DrawRow(i16 n) {
    i16 r;
    i16 y;
    i16 c_;
    i16 bit;
    rt::PStr<255> s;
    Char a;
    Char b;
    r = row[n];
    y = Y0 + (n - 1) * 16;
    uScreen::Clear(1, y - 4, 638, y + 11);
    uptcgraph::SetColor(uPHDiplo::pc.RaceColor[r]);
    rt::sassign(s, rt::sv(rt::copy(rt::sv(uPHDiplo::RShort(r)), 1, 19)));
    uptcgraph::OutTextXY(4, y, s);
    if (r == uVPAData::v.player) {
      uptcgraph::SetColor(uptcgraph::DarkGray);
      uptcgraph::OutTextXY(uPHDiplo::pc.PHostDiplomacy_CX[0] * 8, y, rt::PStr<255>(rt::lit("(your race)")));
    } else {
      // main offer
      if ((new_.OfferedTo[r] & uPHostM::pha_Valid) != 0) {
        rt::sassign(s, rt::lit("[X]"));
      } else {
        rt::sassign(s, rt::lit("[ ]"));
      }
      if (((new_.OfferedTo[r] ^ old.OfferedTo[r]) & uPHostM::pha_Valid) != 0) {
        uptcgraph::SetColor(uptcgraph::Yellow);
      } else {
        uptcgraph::SetColor(uptcgraph::White);
      }
      uptcgraph::OutTextXY(uPHDiplo::pc.PHostDiplomacy_CX[0] * 8, y, s);
      if ((old.OfferedFrom[r] & uPHostM::pha_Valid) != 0) {
        uptcgraph::SetColor(uptcgraph::LightGreen);
        uptcgraph::OutTextXY(uPHDiplo::pc.PHostDiplomacy_CX[0] * 8 + 32, y, rt::PStr<255>(rt::lit("y")));
      } else {
        uptcgraph::SetColor(uptcgraph::DarkGray);
        uptcgraph::OutTextXY(uPHDiplo::pc.PHostDiplomacy_CX[0] * 8 + 32, y, rt::PStr<255>(rt::lit("-")));
      }
      for (rt::Up f8(c_, 1, 5); f8.go; f8.next()) {
        bit = rt::shls(1, c_ - 1);
        a = MineCh(new_.OfferedTo[r], new_.ConditionalTo[r], bit);
        b = MineCh(old.OfferedFrom[r], old.ConditionalFrom[r], bit);
        if ((new_.OfferedTo[r] & uPHostM::pha_Valid) == 0) {
          uptcgraph::SetColor(uptcgraph::DarkGray);
        } else if (a != MineCh(old.OfferedTo[r], old.ConditionalTo[r], bit)) {
          uptcgraph::SetColor(uptcgraph::Yellow);
        } else {
          uptcgraph::SetColor(uptcgraph::White);
        }
        uptcgraph::OutTextXY(uPHDiplo::pc.PHostDiplomacy_CX[c_] * 8, y, rt::PStr<255>(rt::chs(a)));
        if (b == '.') {
          uptcgraph::SetColor(uptcgraph::DarkGray);
        } else {
          uptcgraph::SetColor(uptcgraph::LightGreen);
        }
        if (c_ == 3 && uVPAData::c.Race[r] == 7) {
          uptcgraph::SetColor(WebColor(r));
        }
        // 4.1.80: Crystals
        uptcgraph::OutTextXY(uPHDiplo::pc.PHostDiplomacy_CX[c_] * 8 + 16, y, rt::PStr<255>(rt::chs(b)));
      }
      if ((new_.OfferedTo[r] & uPHostM::pha_Enemy) != 0) {
        rt::sassign(s, rt::lit("[E]"));
      } else {
        rt::sassign(s, rt::lit("[ ]"));
      }
      if (((new_.OfferedTo[r] ^ old.OfferedTo[r]) & uPHostM::pha_Enemy) != 0) {
        uptcgraph::SetColor(uptcgraph::Yellow);
      } else if ((new_.OfferedTo[r] & uPHostM::pha_Enemy) != 0) {
        uptcgraph::SetColor(uptcgraph::LightRed);
      } else {
        uptcgraph::SetColor(uptcgraph::White);
      }
      uptcgraph::OutTextXY(uPHDiplo::pc.PHostDiplomacy_CX[6] * 8, y, s);
      // status
      if ((old.OfferedFrom[r] & uPHostM::pha_Valid) != 0 && (new_.OfferedTo[r] & uPHostM::pha_Valid) != 0) {
        uptcgraph::SetColor(uptcgraph::LightCyan);
        rt::sassign(s, rt::lit("allied"));
      } else if ((old.OfferedFrom[r] & uPHostM::pha_Valid) != 0) {
        uptcgraph::SetColor(uptcgraph::LightGreen);
        rt::sassign(s, rt::lit("offers"));
      } else if ((new_.OfferedTo[r] & uPHostM::pha_Enemy) != 0) {
        uptcgraph::SetColor(uptcgraph::LightRed);
        rt::sassign(s, rt::lit("enemy"));
      } else {
        s.len = 0;
      }
      uptcgraph::OutTextXY(520, y, s);
    }
    if (n == cur) {
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::Rectangle(2, y - 4, 637, y + 11);
      if (r != uVPAData::v.player) {
        uptcgraph::SetColor(uptcgraph::Yellow);
        uptcgraph::Rectangle(uPHDiplo::pc.PHostDiplomacy_CX[col] * 8 - 3, y - 3, uPHDiplo::pc.PHostDiplomacy_CX[col] * 8 + uAuxF::IIF(col == 0, 42, uAuxF::IIF(col == 6, 26, 26)), y + 10);
      }
    }
  }
  void DrawFoot() {
    i16 y;
    i16 i;
    Bool crys;
    y = Y0 + rows * 16 + 6;
    uScreen::Clear(0, y, uScreen::SRX, 479);
    crys = uAuxF::No;
    // 4.1.80: a Crystal player other than us
    for (rt::Up f9(i, 1, rows); f9.go; f9.next()) {
      if (row[i] != uVPAData::v.player && uVPAData::c.Race[row[i]] == 7) {
        crys = uAuxF::Yes;
      }
    }
    if (crys) {
      uptcgraph::SetColor(uptcgraph::LightGray);
      uptcgraph::OutTextXY(4, y + 90, rt::PStr<255>(rt::lit("Crystal webs, column Mine:       = safe      = hits + drain        = unknown")));
      uptcgraph::SetColor(uptcgraph::LightGreen);
      uptcgraph::OutTextXY(220, y + 90, rt::PStr<255>(rt::lit("green")));
      uptcgraph::SetColor(uptcgraph::LightRed);
      uptcgraph::OutTextXY(332, y + 90, rt::PStr<255>(rt::lit("red")));
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::OutTextXY(492, y + 90, rt::PStr<255>(rt::lit("white")));
    }
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(4, y, rt::PStr<255>(rt::lit("Column: your offer, then the other player's offer (green).")));
    uptcgraph::OutTextXY(4, y + 10, rt::PStr<255>(rt::lit("+ offered   ~ conditional (only if he offers it too)   . none")));
    uptcgraph::OutTextXY(4, y + 20, rt::PStr<255>(rt::lit("Ship: no attacks, Plnt: planets, Mine: minefields safe, Comb:")));
    uptcgraph::OutTextXY(4, y + 30, rt::PStr<255>(rt::lit("he fights for you, Visn: shared vision. Levels need the Ally")));
    uptcgraph::OutTextXY(4, y + 40, rt::PStr<255>(rt::lit("offer. Enemy (PHost 4.0i+, CPEnableEnemies): permanent enemy.")));
    uptcgraph::SetColor(uptcgraph::Yellow);
    uptcgraph::OutTextXY(4, y + 54, rt::PStr<255>(rt::lit("yellow")));
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(60, y + 54, rt::PStr<255>(rt::lit("= changed here; sent as PHost command messages with the turn.")));
    if (!uPHostM::v.PAllyValid) {
      uptcgraph::SetColor(uptcgraph::DarkGray);
      uptcgraph::OutTextXY(4, y + 66, rt::PStr<255>(rt::lit("No alliance report (UTIL.DAT record 22) - host state shown as none.")));
    }
    if (!rt::empty(msg)) {
      uptcgraph::SetColor(uptcgraph::LightRed);
      uptcgraph::OutTextXY(4, y + 78, rt::PStr<255>(rt::sv(msg)));
    }
  }
  void DrawAll() {
    i16 n;
    i16 c_;
    if (edit) {
      uPHDiplo::Title(rt::PStr<255>(rt::lit("P H O S T   D I P L O M A C Y")), rt::PStr<255>(rt::lit("Up/Dn Left/Right Space/+/-/~  R race names  D remote default  C commands  F1 Esc")), rt::PStr<255>(rt::lit("Up/Dn Left/Right Space/+/-/~  R             D                 C           F1 Esc")));
    } else {
      uPHDiplo::Title(rt::PStr<255>(rt::lit("P H O S T   D I P L O M A C Y")), rt::PStr<255>(rt::lit("View only.   Esc - leave   F1 - help")), rt::PStr<255>(rt::lit("")));
    }
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(4, 36, rt::PStr<255>(rt::lit("Race")));
    for (rt::Up f10(c_, 0, 6); f10.go; f10.next()) {
      uptcgraph::OutTextXY(uPHDiplo::pc.PHostDiplomacy_CX[c_] * 8, 36, rt::PStr<255>(rt::sv(uPHDiplo::pc.PHostDiplomacy_CN[c_])));
    }
    uptcgraph::OutTextXY(520, 36, rt::PStr<255>(rt::lit("state")));
    uptcgraph::Line(0, 48, uScreen::SRX, 48);
    for (rt::Up f11(n, 1, rows); f11.go; f11.next()) {
      DrawRow(n);
    }
    DrawFoot();
  }
  void SetLvl(i16 r, i16 c_, Char v_) {
    i16 bit;
    i16 o;
    msg.len = 0;
    if (r == uVPAData::v.player || !edit) {
      return;
    }
    chg = uAuxF::Yes;
    switch (c_) {
    case 0: {
      if (v_ == '+' || (v_ == ' ' && (new_.OfferedTo[r] & uPHostM::pha_Valid) == 0)) {
        new_.OfferedTo[r] = new_.OfferedTo[r] | uPHostM::pha_Valid;
        if ((new_.OfferedTo[r] & uPHostM::pha_Enemy) != 0) {
          rt::sassign(msg, rt::lit("Note: he is also marked as your enemy."));
        }
      } else {
        new_.OfferedTo[r] = new_.OfferedTo[r] & -129;
      }
      break;
    }
    case 6: {
      if (v_ == '+' || (v_ == ' ' && (new_.OfferedTo[r] & uPHostM::pha_Enemy) == 0)) {
        new_.OfferedTo[r] = new_.OfferedTo[r] | uPHostM::pha_Enemy;
      } else {
        new_.OfferedTo[r] = new_.OfferedTo[r] & -33;
      }
      break;
    }
    default: {
      {
        bit = rt::shls(1, c_ - 1);
        if (v_ == ' ') {
          if ((new_.OfferedTo[r] & bit) == 0) {
            v_ = '+';
          } else if ((new_.ConditionalTo[r] & bit) == 0) {
            v_ = '~';
          } else {
            v_ = '-';
          }
        }
        o = new_.OfferedTo[r];
        switch (v_) {
        case '+': {
          o = o | bit;
          new_.ConditionalTo[r] = new_.ConditionalTo[r] & (i16)~bit;
          break;
        }
        case '~': {
          o = o | bit;
          new_.ConditionalTo[r] = new_.ConditionalTo[r] | bit;
          break;
        }
        case '-': {
          o = o & (i16)~bit;
          new_.ConditionalTo[r] = new_.ConditionalTo[r] & (i16)~bit;
          break;
        }
        }
        if ((o & bit) != 0 && (o & uPHostM::pha_Valid) == 0) {
          o = o | uPHostM::pha_Valid;
          rt::sassign(msg, rt::lit("The Ally offer was switched on too (levels need it)."));
        }
        new_.OfferedTo[r] = o;
      }
      break;
    }
    }
  }
  void RemoteDefault() {
    uPHostM::TPHostCommand* p;
    rt::PStr<255> s;
    p = uPHostM::GetPHostCmd(uPHostM::phc_RemoteDefault, 0);
    if (p == nullptr) {
      s.len = 0;
    } else {
      rt::sassign(s, rt::sv(rt::lowers(rt::sv(rt::nn(p)->Arg))));
    }
    if (rt::empty(s)) {
      rt::sassign(s, rt::lit("forbid"));
    } else if (rt::cmp(rt::sv(rt::copy(rt::sv(s), 1, 1)), rt::lit("f")) == 0) {
      rt::sassign(s, rt::lit("allow"));
    } else {
      s.len = 0;
    }
    if (rt::empty(s)) {
      uPHostM::RemovePHostCmd(uPHostM::phc_RemoteDefault, 0);
    } else {
      uPHostM::SetPHostCmd(uPHostM::phc_RemoteDefault, 0, s);
    }
    uVPAData::c.DataChg = uAuxF::Yes;
    if (rt::empty(s)) {
      rt::sassign(msg, rt::lit("Remote control default: no command (host setting stays)."));
    } else {
      rt::sassign(msg, rt::cat(rt::lit("Remote control of new ships: \"remote "), rt::sv(s), rt::lit(" default\" is sent.")));
    }
  }
  void run() {
    uScreen::MouseOff();
    uMouse::c.MouseDisabled = true;
    mx = uMouse::v.MouseX;
    my = uMouse::v.MouseY;
    uPHDiplo::LoadRaceNames();
    edit = uPHDiplo::CanEdit();
    chg = uAuxF::No;
    uPHDiplo::HostAlliances(old);
    new_ = old;
    uPHDiplo::ReadAllianceCommands(new_);
    rows = 0;
    for (rt::Up f12(i, 1, 11); f12.go; f12.next()) {
      ++rows;
      row[rows] = i;
    }
    cur = 1;
    if (row[1] == uVPAData::v.player) {
      cur = 2;
    }
    col = 0;
    msg.len = 0;
    uScreen::c.helpscr = uPHDiplo::DipHelp;
    DrawAll();
    do {
      k = uKeyboard::ReadKey();
      switch (k) {
      case 18432: {
        if (cur > 1) {
          --cur;
          DrawRow(cur + 1);
          DrawRow(cur);
        }
        break;
      }
      case 20480: {
        if (cur < rows) {
          ++cur;
          DrawRow(cur - 1);
          DrawRow(cur);
        }
        break;
      }
      case 19200: {
        if (col > 0) {
          --col;
          DrawRow(cur);
        }
        break;
      }
      case 19712: {
        if (col < 6) {
          ++col;
          DrawRow(cur);
        }
        break;
      }
      case 18176: {
        col = 0;
        DrawRow(cur);
        break;
      }
      case 20224: {
        col = 6;
        DrawRow(cur);
        break;
      }
      case 32: case 13: {
        SetLvl(row[cur], col, ' ');
        DrawRow(cur);
        DrawFoot();
        break;
      }
      case 43: case 61: {
        SetLvl(row[cur], col, '+');
        DrawRow(cur);
        DrawFoot();
        break;
      }
      case 45: {
        SetLvl(row[cur], col, '-');
        DrawRow(cur);
        DrawFoot();
        break;
      }
      case 126: case 96: {
        if (col >= 1 && col <= 5) {
          SetLvl(row[cur], col, '~');
        }
        DrawRow(cur);
        DrawFoot();
        break;
      }
      case 97: case 65: {
        if (edit && row[cur] != uVPAData::v.player) {
          // all levels
          for (rt::Up f13(i, 1, 5); f13.go; f13.next()) {
            SetLvl(row[cur], i, '+');
          }
          SetLvl(row[cur], 0, '+');
          DrawRow(cur);
          DrawFoot();
        }
        break;
      }
      case 114: case 82: {
        if (edit) {
          uPHDiplo::RenameRace();
          DrawAll();
        }
        break;
      }
      case 100: case 68: {
        if (edit) {
          RemoteDefault();
          DrawFoot();
        }
        break;
      }
      case 99: case 67: {
        if (chg) {
          uPHDiplo::SendAllianceCommands(old, new_);
          uVPAData::c.DataChg = uAuxF::Yes;
          chg = uAuxF::No;
        }
        uPHDiplo::PHostCommandList();
        new_ = old;
        uPHDiplo::ReadAllianceCommands(new_);
        uScreen::c.helpscr = uPHDiplo::DipHelp;
        DrawAll();
        break;
      }
      case 15104: {
        uptcgraph::ClearDevice();
        uScreen::Help();
        DrawAll();
        break;
      }
      }
    } while (!(k == 27));
    if (edit && chg) {
      uPHDiplo::SendAllianceCommands(old, new_);
      uVPAData::c.DataChg = uAuxF::Yes;
    }
    uPHDiplo::Leave(mx, my);
  }
};
void PHostDiplomacy() {
  PHostDiplomacy_F f_{};
  f_.run();
}

// ------------------------------------------------------- THost diplomacy
struct THostDiplomacy_F {
  rt::Arr<u8,0,11> t;
  rt::Arr<u8,0,11> t0;
  rt::Arr<u8,1,11> row;
  i16 rows;
  i16 cur;
  i16 i;
  i16 ships;
  u16 k;
  i16 mx;
  i16 my;
  Bool edit;
  static constexpr int Y0 = 56;
  void DrawRow(i16 n) {
    i16 r;
    i16 y;
    r = row[n];
    y = Y0 + (n - 1) * 16;
    uScreen::Clear(1, y - 4, 638, y + 11);
    uptcgraph::SetColor(uPHDiplo::pc.RaceColor[r]);
    uptcgraph::OutTextXY(4, y, rt::copy(rt::sv(uPHDiplo::RShort(r)), 1, 20));
    uptcgraph::SetColor(uptcgraph::DarkGray);
    uptcgraph::OutTextXY(184, y, rt::PStr<255>(rt::chs(uVPACC::c.Elf[r])));
    if (t[r] != t0[r]) {
      uptcgraph::SetColor(uptcgraph::Yellow);
    } else if (t[r] == 0) {
      uptcgraph::SetColor(uptcgraph::DarkGray);
    } else {
      uptcgraph::SetColor(uptcgraph::White);
    }
    uptcgraph::OutTextXY(208, y, rt::PStr<255>(rt::sv(uPHDiplo::pc.THostDiplomacy_TN[t[r]])));
    if (t[r] != 0) {
      uptcgraph::SetColor(uptcgraph::LightGray);
      switch (t[r]) {
      case 1: {
        uptcgraph::OutTextXY(496, y, rt::cat(rt::lit("ff"), rt::chs(rt::lowcase(uVPACC::c.Elf[r]))));
        break;
      }
      case 2: {
        uptcgraph::OutTextXY(496, y, rt::cat(rt::lit("FF"), rt::chs(rt::lowcase(uVPACC::c.Elf[r]))));
        break;
      }
      case 3: {
        uptcgraph::OutTextXY(496, y, rt::cat(rt::lit("ee"), rt::chs(rt::lowcase(uVPACC::c.Elf[r]))));
        break;
      }
      }
    }
    if (n == cur) {
      uptcgraph::SetColor(uptcgraph::White);
      uptcgraph::Rectangle(2, y - 4, 637, y + 11);
    }
  }
  void DrawAll() {
    i16 n;
    i16 y;
    if (edit) {
      uPHDiplo::Title(rt::PStr<255>(rt::lit("T H O S T   D I P L O M A C Y")), rt::PStr<255>(rt::lit("Up/Dn player  Left/Right/Space change  Del none  F1 Esc")), rt::PStr<255>(rt::lit("Up/Dn         Left/Right/Space         Del       F1 Esc")));
    } else {
      uPHDiplo::Title(rt::PStr<255>(rt::lit("T H O S T   D I P L O M A C Y")), rt::PStr<255>(rt::lit("View only.   Esc - leave   F1 - help")), rt::PStr<255>(rt::lit("")));
    }
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(4, 36, rt::PStr<255>(rt::lit("Race")));
    uptcgraph::OutTextXY(208, 36, rt::PStr<255>(rt::lit("sent with this turn")));
    uptcgraph::OutTextXY(496, 36, rt::PStr<255>(rt::lit("code")));
    uptcgraph::Line(0, 48, uScreen::SRX, 48);
    for (rt::Up f14(n, 1, rows); f14.go; f14.next()) {
      DrawRow(n);
    }
    y = Y0 + rows * 16 + 6;
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(4, y, rt::PStr<255>(rt::lit("THost has no alliance commands: alliances are offered with friendly")));
    uptcgraph::OutTextXY(4, y + 10, rt::PStr<255>(rt::lit("codes (Host 3.22.007+): ffX offer/accept, FFX also share vision,")));
    uptcgraph::OutTextXY(4, y + 20, rt::PStr<255>(rt::lit("eeX cancel (X = player 1..9, a, b). Both players must offer.")));
    uptcgraph::OutTextXY(4, y + 30, rt::PStr<255>(rt::lit("VPA64 puts the codes into the turn file as friendly code changes of")));
    uptcgraph::OutTextXY(4, y + 40, rt::PStr<255>(rt::lit("your first ship; its own friendly code is restored after them, so")));
    uptcgraph::OutTextXY(4, y + 50, rt::PStr<255>(rt::lit("the ship keeps its code. The host reports alliances in messages (F3).")));
    if (ships == 0) {
      uptcgraph::SetColor(uptcgraph::LightRed);
      uptcgraph::OutTextXY(4, y + 66, rt::PStr<255>(rt::lit("You have no ship - the alliance codes cannot be sent this turn.")));
    }
    if (!edit) {
      uptcgraph::SetColor(uptcgraph::DarkGray);
      uptcgraph::OutTextXY(4, y + 78, rt::PStr<255>(rt::lit("(changes only in the current turn)")));
    }
  }
  void run() {
    uScreen::MouseOff();
    uMouse::c.MouseDisabled = true;
    mx = uMouse::v.MouseX;
    my = uMouse::v.MouseY;
    uPHDiplo::LoadRaceNames();
    edit = uPHDiplo::CanEdit();
    uPHDiplo::ReadTAlliance(rt::open(t0));
    rt::move(&t0, &t, 12);
    ships = 0;
    for (rt::Up f15(i, 1, uVPACC::NUM_SHIPS); f15.go; f15.next()) {
      if (rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i] != nullptr && rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i])->owner == uVPAData::v.player && rt::nn(rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[i])->when == uVPAData::c.today) {
        ++ships;
      }
    }
    rows = 0;
    for (rt::Up f16(i, 1, 11); f16.go; f16.next()) {
      if (i != uVPAData::v.player) {
        ++rows;
        row[rows] = i;
      }
    }
    cur = 1;
    uScreen::c.helpscr = uPHDiplo::DipHelp;
    DrawAll();
    do {
      k = uKeyboard::ReadKey();
      switch (k) {
      case 18432: {
        if (cur > 1) {
          --cur;
          DrawRow(cur + 1);
          DrawRow(cur);
        }
        break;
      }
      case 20480: {
        if (cur < rows) {
          ++cur;
          DrawRow(cur - 1);
          DrawRow(cur);
        }
        break;
      }
      case 32: case 13: case 19712: {
        if (edit) {
          t[row[cur]] = (t[row[cur]] + 1) % 4;
          DrawRow(cur);
        }
        break;
      }
      case 19200: {
        if (edit) {
          t[row[cur]] = (t[row[cur]] + 3) % 4;
          DrawRow(cur);
        }
        break;
      }
      case 21248: case 48: {
        if (edit) {
          t[row[cur]] = 0;
          DrawRow(cur);
        }
        break;
      }
      case 15104: {
        uptcgraph::ClearDevice();
        uScreen::Help();
        DrawAll();
        break;
      }
      }
    } while (!(k == 27));
    if (edit) {
      i = 1;
      while (i <= 11 && t[i] == t0[i]) {
        ++i;
      }
      if (i <= 11) {
        uPHDiplo::SendTAlliance(rt::open(t));
        uConfig::AutoAllies();                             // 1.0.34
        uVPAData::c.DataChg = uAuxF::Yes;
      }
    }
    uPHDiplo::Leave(mx, my);
  }
};
void THostDiplomacy() {
  THostDiplomacy_F f_{};
  f_.run();
}

void ClassicDiplomacy() {
  if (uVPAData::v.Addon.NU) {
    return;
  }
  if (uVPAData::c.PHOST) {
    uPHDiplo::PHostDiplomacy();
  } else {
    uPHDiplo::THostDiplomacy();
  }
}

rt::PStr<255> FillTempl(const rt::PStr<255>& t, i16 r) {
  rt::PStr<255> s;
  i16 i;
  rt::PStr<255> FillTempl_r;
  rt::sassign(s, rt::sv(t));
  i = rt::pos(rt::lit("#r"), rt::sv(s));
  if (i > 0) {
    rt::del(s, i, 2);
    if (r > 0) {
      rt::ins(rt::sv(uStrF::NStr(r)), s, i);
    }
  }
  i = rt::pos(rt::lit("#s"), rt::sv(s));
  if (i > 0) {
    rt::del(s, i, 2);
    if ((uVPAData::c.lock & uVPAData::LockHi) == uVPAData::LockS && (uVPAData::c.lock & uVPAData::LockLo) > 0) {
      rt::ins(rt::sv(uStrF::NStr(uVPAData::c.lock & uVPAData::LockLo)), s, i);
    }
  }
  i = rt::pos(rt::lit("#p"), rt::sv(s));
  if (i > 0) {
    rt::del(s, i, 2);
    if ((uVPAData::c.lock & uVPAData::LockHi) == uVPAData::LockP && (uVPAData::c.lock & uVPAData::LockLo) > 0) {
      rt::ins(rt::sv(uStrF::NStr(uVPAData::c.lock & uVPAData::LockLo)), s, i);
    }
  }
  i = rt::pos(rt::lit("  "), rt::sv(s));
  while (i > 0) {
    rt::del(s, i, 1);
    i = rt::pos(rt::lit("  "), rt::sv(s));
  }
  rt::sassign(FillTempl_r, rt::sv(s));
  return FillTempl_r;
}

struct PickTemplate_F {
  i16 cur;
  i16 i;
  i16 y;
  u16 k;
  i16 PickTemplate_r;
  void Draw() {
    i16 i;
    uScreen::Clear(0, 40, uScreen::SRX, 479);
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(4, 36, rt::PStr<255>(rt::lit("Command template (Up/Dn, Enter = take, Esc = back):")));
    for (rt::Up f17(i, 1, uPHDiplo::NTempl); f17.go; f17.next()) {
      y = 52 + (i - 1) * 13;
      if (i == cur) {
        uptcgraph::SetColor(uptcgraph::Yellow);
      } else {
        uptcgraph::SetColor(uptcgraph::LightGray);
      }
      uptcgraph::OutTextXY(12, y, rt::PStr<255>(rt::sv(uPHDiplo::pc.Templ[i])));
      if (i == cur) {
        uptcgraph::SetColor(uptcgraph::White);
      } else {
        uptcgraph::SetColor(uptcgraph::DarkGray);
      }
      uptcgraph::OutTextXY(288, y, rt::PStr<255>(rt::sv(uPHDiplo::pc.TemplInfo[i])));
    }
  }
  i16 run() {
    cur = 1;
    Draw();
    do {
      k = uKeyboard::ReadKey();
      switch (k) {
      case 18432: {
        if (cur > 1) {
          --cur;
          Draw();
        }
        break;
      }
      case 20480: {
        if (cur < uPHDiplo::NTempl) {
          ++cur;
          Draw();
        }
        break;
      }
      case 18176: {
        cur = 1;
        Draw();
        break;
      }
      case 20224: {
        cur = uPHDiplo::NTempl;
        Draw();
        break;
      }
      }
    } while (!(k == 13 || k == 27));
    if (k == 13) {
      PickTemplate_r = cur;
    } else {
      PickTemplate_r = 0;
    }
    i = 0;
    if (i == 0) {
      ;
    }
    return PickTemplate_r;
  }
};
i16 PickTemplate() {
  PickTemplate_F f_{};
  return f_.run();
}

struct PHostCommandList_F {
  i16 cur;
  i16 top;
  i16 n;
  i16 i;
  u16 k;
  Bool edit;
  rt::PStr<80> msg;
  rt::Arr<uPHostM::TPHostCommand*,1,200> list;
  static constexpr int Y0 = 56;
  static constexpr int PerPage = 22;
  void Collect() {
    uPHostM::TPHostCommand* p;
    n = 0;
    p = uPHostM::c.phc;
    while (p != nullptr && n < 200) {
      ++n;
      list[n] = p;
      p = rt::nn(p)->Next;
    }
    if (cur > n) {
      cur = n;
    }
    if (cur < 1) {
      cur = 1;
    }
    if (top > cur) {
      top = cur;
    }
    if (cur >= top + PerPage) {
      top = cur - PerPage + 1;
    }
    if (top < 1) {
      top = 1;
    }
  }
  void Draw() {
    i16 i;
    i16 y;
    rt::PStr<255> s;
    if (edit) {
      uPHDiplo::Title(rt::PStr<255>(rt::lit("P H O S T   C O M M A N D S")), rt::PStr<255>(rt::lit("Ins/N new (templates)  Enter/E edit  Del/D delete  T type in  F1 Esc")), rt::PStr<255>(rt::lit("Ins/N                  Enter/E       Del/D         T          F1 Esc")));
    } else {
      uPHDiplo::Title(rt::PStr<255>(rt::lit("P H O S T   C O M M A N D S")), rt::PStr<255>(rt::lit("View only.   Esc - leave")), rt::PStr<255>(rt::lit("")));
    }
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(4, 36, rt::cat(rt::lit("Command messages sent to yourself with the turn (CMD"), rt::sv(uVPAData::v.plstr), rt::lit(".TXT):")));
    uptcgraph::Line(0, 48, uScreen::SRX, 48);
    if (n == 0) {
      uptcgraph::SetColor(uptcgraph::DarkGray);
      uptcgraph::OutTextXY(12, Y0, rt::PStr<255>(rt::lit("No commands.")));
    }
    for (rt::Up f18(i, top, uAuxF::Min(n, top + PerPage - 1)); f18.go; f18.next()) {
      y = Y0 + (i - top) * 16;
      rt::sassign(s, rt::sv(uPHostM::PHostCommandString(list[i])));
      if (rt::empty(s)) {
        rt::sassign(s, rt::lit("\?"));
      }
      if (i == cur) {
        uptcgraph::SetColor(uptcgraph::Yellow);
      } else if (s[1] == '$') {
        uptcgraph::SetColor(uptcgraph::DarkGray);
      } else {
        uptcgraph::SetColor(uptcgraph::White);
      }
      uptcgraph::OutTextXY(12, y, rt::copy(rt::sv(s), 1, 76));
      if (i == cur) {
        uptcgraph::SetColor(uptcgraph::White);
        uptcgraph::Rectangle(4, y - 4, 635, y + 11);
      }
    }
    uptcgraph::SetColor(uptcgraph::DarkGray);
    uptcgraph::OutTextXY(4, 440, rt::PStr<255>(rt::lit("Lines starting with $ are for VPA64 itself ($thost-allies, $send-file).")));
    uptcgraph::OutTextXY(4, 450, rt::PStr<255>(rt::lit("PHost carries out the others; up to 40 characters per command.")));
    if (!rt::empty(msg)) {
      uptcgraph::SetColor(uptcgraph::LightRed);
      uptcgraph::OutTextXY(4, 464, rt::PStr<255>(rt::sv(msg)));
    }
  }
  void AddLine(rt::PStr<255> s) {
    uPHostM::TPHostCommand* p;
    i16 i;
    uStrF::Trim(s);
    if (rt::empty(s)) {
      return;
    }
    p = uPHostM::ReverseEngineerPHostCommand(rt::PStr<63>(rt::sv(s)), false);
    if (p == nullptr) {
      p = uPHostM::SetPHostCmd(uPHostM::phc_Other, 0, s);
    }
    if (p == nullptr) {
      rt::sassign(msg, rt::lit("Out of memory."));
      return;
    }
    uVPAData::c.DataChg = uAuxF::Yes;
    Collect();
    for (rt::Up f19(i, 1, n); f19.go; f19.next()) {
      if (list[i] == p) {
        cur = i;
      }
    }
    if (cur >= top + PerPage) {
      top = cur - PerPage + 1;
    }
    if (cur < top) {
      top = cur;
    }
  }
  rt::PStr<255> Input(const rt::PStr<255>& s0) {
    rt::PStr<255> s;
    rt::PStr<255> Input_r;
    uScreen::Clear(0, 400, uScreen::SRX, 435);
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(4, 404, rt::PStr<255>(rt::lit("Command (max. 40 characters), Enter = take, Esc = cancel:")));
    uptcgraph::SetColor(uptcgraph::White);
    rt::sassign(s, rt::sv(uScreen::GetStrMore(4, 420, 40, rt::PStr<40>(rt::sv(s0)))));
    if (uScreen::v.GetStrKey == 27) {
      s.len = 0;
    }
    rt::sassign(Input_r, rt::sv(s));
    return Input_r;
  }
  void run() {
    edit = uPHDiplo::CanEdit() && uVPAData::c.PHOST && !uVPAData::v.Addon.NU;
    cur = 1;
    top = 1;
    msg.len = 0;
    Collect();
    Draw();
    do {
      k = uKeyboard::ReadKey();
      msg.len = 0;
      switch (k) {
      case 18432: {
        if (cur > 1) {
          --cur;
          if (cur < top) {
            top = cur;
          }
          Draw();
        }
        break;
      }
      case 20480: {
        if (cur < n) {
          ++cur;
          if (cur >= top + PerPage) {
            top = cur - PerPage + 1;
          }
          Draw();
        }
        break;
      }
      case 20992: case 110: case 78: {
        if (edit) {
          i = uPHDiplo::PickTemplate();
          if (i > 0) {
            AddLine(Input(uPHDiplo::FillTempl(rt::PStr<255>(rt::sv(uPHDiplo::pc.Templ[i])), 0)));
          }
          Draw();
        }
        break;
      }
      case 116: case 84: {
        if (edit) {
          AddLine(Input(rt::PStr<255>(rt::lit(""))));
          Draw();
        }
        break;
      }
      case 13: case 101: case 69: {
        if (edit && n > 0) {
          rt::sassign(msg, rt::sv(Input(uPHostM::PHostCommandString(list[cur]))));
          if (!rt::empty(msg)) {
            uPHDiplo::DropCmd(list[cur]);
            AddLine(rt::PStr<255>(rt::sv(msg)));
            msg.len = 0;
            Collect();
          }
          Draw();
        }
        break;
      }
      case 21248: case 100: case 68: {
        if (edit && n > 0) {
          uPHDiplo::DropCmd(list[cur]);
          uVPAData::c.DataChg = uAuxF::Yes;
          Collect();
          Draw();
        }
        break;
      }
      case 15104: {
        i = uScreen::c.helpscr;
        uScreen::c.helpscr = uPHDiplo::DipHelp;
        uptcgraph::ClearDevice();
        uScreen::Help();
        uScreen::c.helpscr = i;
        Draw();
        break;
      }
      }
    } while (!(k == 27));
  }
};
void PHostCommandList() {
  PHostCommandList_F f_{};
  f_.run();
}

void FCAdd(const rt::PStr<255>& l, Bool extra) {
  i16 p1;
  i16 p2;
  rt::PStr<255> s;
  if (uPHDiplo::pv.FCX >= uPHDiplo::MaxFC) {
    return;
  }
  rt::sassign(s, rt::sv(l));
  while (!rt::empty(s) && rt::in(s[s.len], {{0x0D,0x0D}, {0x0A,0x0A}, {' ',' '}, {0x09,0x09}})) {
    rt::del(s, s.len, 1);
  }
  if (rt::empty(s) || s[1] == ';') {
    return;
  }
  ++uPHDiplo::pv.FCX;
  rt::new_(uPHDiplo::pv.FCList[uPHDiplo::pv.FCX]);
  {
    auto& w1 = (*rt::nn(uPHDiplo::pv.FCList[uPHDiplo::pv.FCX]));
    if (extra) {
      rt::sassign(w1.code, rt::sv(rt::copy(rt::sv(s), 1, 3)));
      rt::sassign(w1.flags, rt::lit("X"));
      w1.desc.len = 0;
    } else {
      p1 = rt::pos(rt::lit(","), rt::sv(s));
      if (p1 == 0) {
        rt::sassign(w1.code, rt::sv(rt::copy(rt::sv(s), 1, 3)));
        w1.flags.len = 0;
        w1.desc.len = 0;
      } else {
        rt::sassign(w1.code, rt::sv(rt::copy(rt::sv(s), 1, p1 - 1)));
        rt::del(s, 1, p1);
        p2 = rt::pos(rt::lit(","), rt::sv(s));
        if (p2 == 0) {
          p2 = s.len + 1;
        }
        rt::sassign(w1.flags, rt::sv(rt::copy(rt::sv(s), 1, p2 - 1)));
        rt::sassign(w1.desc, rt::sv(rt::copy(rt::sv(s), p2 + 1, 70)));
      }
    }
  }
}

struct FCLoad_F {
  rt::Text t;
  rt::PStr<255> l;
  i16 i;
  rt::PStr<255> fn;
  rt::PStr<255> w;
  Bool TryOpen(const rt::PStr<255>& name) {
    Bool TryOpen_r;
    TryOpen_r = uAuxF::No;
    if (rt::ioresult() != 0) {
      ;
    }
    rt::sassign(fn, rt::cat(rt::sv(uVPAData::c.addir), rt::sv(name)));
    rt::assign(t, rt::sv(fn));
    rt::filemode = 64;
    rt::reset(t);
    if (rt::ioresult() == 0) {
      TryOpen_r = uAuxF::Yes;
      return TryOpen_r;
    }
    rt::sassign(fn, rt::sv(uTPCompat::FindShared(name)));
    rt::assign(t, rt::sv(fn));
    rt::reset(t);
    if (rt::ioresult() == 0) {
      TryOpen_r = uAuxF::Yes;
    }
    return TryOpen_r;
  }
  void run() {
    if (uPHDiplo::pv.FCLoaded) {
      return;
    }
    uPHDiplo::pv.FCLoaded = uAuxF::Yes;
    uPHDiplo::pv.FCX = 0;
    if (TryOpen(rt::PStr<255>(rt::lit("FCODES.TXT")))) {
      while (!rt::eof(t)) {
        rt::rd(t, l); rt::readln(t);
        if (rt::ioresult() != 0) {
          break;
        }
        uPHDiplo::FCAdd(l, uAuxF::No);
      }
      rt::close(t);
    }
    if (uPHDiplo::pv.FCX == 0) {
      for (rt::Up f20(i, 1, 134); f20.go; f20.next()) {
        uPHDiplo::FCAdd(rt::PStr<255>(rt::sv(uPHDiplo::pc.FCBuiltin[i])), uAuxF::No);
      }
    }
    uPHDiplo::pv.FCN = uPHDiplo::pv.FCX;
    if (TryOpen(rt::PStr<255>(rt::lit("XTRFCODE.TXT")))) {
      // codes separated by blanks
      while (!rt::eof(t)) {
        rt::rd(t, l); rt::readln(t);
        if (rt::ioresult() != 0) {
          break;
        }
        while (!rt::empty(l)) {
          while (!rt::empty(l) && rt::in(l[1], {{' ',' '}, {0x09,0x09}})) {
            rt::del(l, 1, 1);
          }
          w.len = 0;
          while (!rt::empty(l) && !rt::in(l[1], {{' ',' '}, {0x09,0x09}})) {
            rt::sassign(w, rt::cat(rt::sv(w), rt::chs(l[1])));
            rt::del(l, 1, 1);
          }
          if (!rt::empty(w) && w[1] != ';') {
            uPHDiplo::FCAdd(w, uAuxF::Yes);
          }
        }
      }
      rt::close(t);
    }
    if (rt::ioresult() != 0) {
      ;
    }
  }
};
void FCLoad() {
  FCLoad_F f_{};
  f_.run();
}

Bool SameCI(const rt::PStr<255>& a, const rt::PStr<255>& b) {
  Bool SameCI_r;
  SameCI_r = rt::cmp(rt::sv(rt::upcases(rt::sv(a))), rt::sv(rt::upcases(rt::sv(b)))) == 0;
  return SameCI_r;
}

// 4.1.78: the setting of planets.nu a code needs (flags R, B, E before the race part), '' = none
rt::PStr<255> FCNuSet(const rt::PStr<255>& f) {
  i16 i;
  rt::PStr<255> FCNuSet_r;
  FCNuSet_r.len = 0;
  i = 1;
  while (i <= f.len && !rt::in(f[i], {{'+','+'}, {'-','-'}})) {
    switch (f[i]) {
    case 'R': {
      rt::sassign(FCNuSet_r, rt::lit("fcodesrbx"));
      break;
    }
    case 'B': {
      rt::sassign(FCNuSet_r, rt::lit("fcodesbdx"));
      break;
    }
    case 'E': {
      rt::sassign(FCNuSet_r, rt::lit("fcodesextraalchemy"));
      break;
    }
    }
    ++i;
  }
  return FCNuSet_r;
}

Bool FCIsSpecial(const rt::PStr<255>& s) {
  i16 i;
  rt::PStr<255> c_;
  Bool FCIsSpecial_r;
  uPHDiplo::FCLoad();
  FCIsSpecial_r = uAuxF::No;
  rt::sassign(c_, rt::sv(s));
  while (!rt::empty(c_) && c_[c_.len] == ' ') {
    rt::del(c_, c_.len, 1);
  }
  if (rt::empty(c_)) {
    return FCIsSpecial_r;
  }
  for (rt::Up f21(i, 1, uPHDiplo::pv.FCX); f21.go; f21.next()) {
    if (rt::pos(rt::lit("u"), rt::sv(rt::nn(uPHDiplo::pv.FCList[i])->flags)) == 0 && uPHDiplo::SameCI(rt::PStr<255>(rt::sv(rt::nn(uPHDiplo::pv.FCList[i])->code)), c_) && (uVPAData::v.Addon.NU || rt::cmp(rt::sv(uPHDiplo::FCNuSet(rt::PStr<255>(rt::sv(rt::nn(uPHDiplo::pv.FCList[i])->flags)))), rt::lit("")) == 0)) {
      // 4.1.78: planets.nu: never at random, even with the setting off
      FCIsSpecial_r = uAuxF::Yes;
      return FCIsSpecial_r;
    }
  }
  return FCIsSpecial_r;
}

// c2ng FriendlyCodeList::isAllowedRandomCode
Bool FCAllowedRandom(const uVPAData::fcstr& s) {
  rt::PStr<3> c_;
  Bool FCAllowedRandom_r;
  rt::sassign(c_, rt::sv(s));
  FCAllowedRandom_r = !((c_[1] == 'm' || c_[1] == 'M') && (c_[2] == 'f' || c_[2] == 'F')) && c_[1] != 'X' && c_[1] != 'x' && c_[1] != c_[2] && c_[1] != c_[3] && c_[2] != c_[3] && rt::pos(rt::lit("#"), rt::sv(c_)) == 0 && rt::pos(rt::lit("\?"), rt::sv(c_)) == 0 && !uPHDiplo::FCIsSpecial(rt::PStr<255>(rt::sv(c_)));
  return FCAllowedRandom_r;
}

// the race filter part of the flags (+x / -x)
Bool FCRaceOK(const rt::PStr<255>& f, i16 r) {
  i16 i;
  i16 k;
  Bool inc_;
  Bool any;
  Bool FCRaceOK_r;
  FCRaceOK_r = uAuxF::Yes;
  i = 1;
  while (i <= f.len && !rt::in(f[i], {{'+','+'}, {'-','-'}})) {
    ++i;
  }
  if (i > f.len) {
    return FCRaceOK_r;
  }
  inc_ = f[i] == '+';
  any = uAuxF::No;
  ++i;
  while (i <= f.len) {
    k = rt::pos(rt::chs(rt::upcase(f[i])), rt::sv(uVPACC::c.Elf));
    if (k == r) {
      any = uAuxF::Yes;
    }
    ++i;
  }
  if (inc_) {
    FCRaceOK_r = any;
  } else {
    FCRaceOK_r = !any;
  }
  return FCRaceOK_r;
}

// flags before the race part
Bool FCHas(const rt::PStr<255>& f, Char c_) {
  i16 i;
  Bool FCHas_r;
  FCHas_r = uAuxF::No;
  for (rt::Up f22(i, 1, f.len); f22.go; f22.next()) {
    if (rt::in(f[i], {{'+','+'}, {'-','-'}})) {
      return FCHas_r;
    }
    if (f[i] == c_) {
      FCHas_r = uAuxF::Yes;
      return FCHas_r;
    }
  }
  return FCHas_r;
}

Bool FCHostOK(const rt::PStr<255>& f) {
  Bool FCHostOK_r;
  if (rt::cmp(rt::sv(uPHDiplo::FCNuSet(f)), rt::lit("")) != 0) {
    FCHostOK_r = uVPAData::v.Addon.NU && uNuGame::NuSetOn(rt::AStr(rt::sv(uPHDiplo::FCNuSet(f))));
  } else if (uPHDiplo::FCHas(f, 'P')) {
    FCHostOK_r = uVPAData::c.PHOST && !uVPAData::v.Addon.NU;
  } else if (uPHDiplo::FCHas(f, 'T')) {
    FCHostOK_r = !uVPAData::c.PHOST && !uVPAData::v.Addon.NU;
  } else if (uPHDiplo::FCHas(f, 'V')) {                    // 1.0.25: THost and PHost
    FCHostOK_r = !uVPAData::v.Addon.NU;
  } else if (uPHDiplo::FCHas(f, 'N')) {                    // planets.nu
    FCHostOK_r = uVPAData::v.Addon.NU;
  } else if (uPHDiplo::FCHas(f, 'C')) {                    // planets.nu, Campaign advantage 42
    FCHostOK_r = uNuRules::Adv(42);
  } else {
    FCHostOK_r = uAuxF::Yes;
  }
  return FCHostOK_r;
}

// may an unregistered player use registered-only codes here?
Bool RegRestricted() {
  Bool RegRestricted_r;
  if (uVPAData::v.Addon.NU) {
    RegRestricted_r = uAuxF::No;
  } else if (uVPAData::c.PHOST) {
    RegRestricted_r = uVPAData::c.SWPlan && !uVPAData::c.AllowRegisteredFunctions;
  } else {
    RegRestricted_r = uVPAData::c.SWPlan;
  }
  return RegRestricted_r;
}

i16 FCFind(const rt::PStr<255>& s) {
  i16 i;
  i16 FCFind_r;
  uPHDiplo::FCLoad();
  FCFind_r = 0;
  for (rt::Up f23(i, 1, uPHDiplo::pv.FCN); f23.go; f23.next()) {
    if (rt::cmp(rt::sv(rt::nn(uPHDiplo::pv.FCList[i])->code), rt::sv(s)) == 0) {
      FCFind_r = i;
      return FCFind_r;
    }
  }
  for (rt::Up f24(i, 1, uPHDiplo::pv.FCN); f24.go; f24.next()) {
    if (uPHDiplo::SameCI(rt::PStr<255>(rt::sv(rt::nn(uPHDiplo::pv.FCList[i])->code)), s)) {
      FCFind_r = i;
      return FCFind_r;
    }
  }
  return FCFind_r;
}

Bool FCRegOnly(const rt::PStr<255>& s) {
  i16 i;
  Bool FCRegOnly_r;
  FCRegOnly_r = uAuxF::No;
  if (!uPHDiplo::RegRestricted()) {
    return FCRegOnly_r;
  }
  i = uPHDiplo::FCFind(s);
  if (i == 0) {
    return FCRegOnly_r;
  }
  FCRegOnly_r = uPHDiplo::FCHas(rt::PStr<255>(rt::sv(rt::nn(uPHDiplo::pv.FCList[i])->flags)), 'r') && uPHDiplo::FCHostOK(rt::PStr<255>(rt::sv(rt::nn(uPHDiplo::pv.FCList[i])->flags)));
  return FCRegOnly_r;
}

void FCRegWarning(const rt::PStr<255>& s) {
  if (uPHDiplo::FCRegOnly(s)) {
    uMsgWin::NMessageBox(rt::cat(rt::lit("The friendly code \""), rt::sv(s), rt::lit("\" works only for registered players "), rt::sv(uPHDiplo::IIFStr(uVPAData::c.PHOST, rt::PStr<255>(rt::lit("(PHost: AllowRegisteredFunctions = No)")), rt::PStr<255>(rt::lit("(THost)")))), rt::lit(", and VPA64 found no registration (REG.KEY, registered PLANETS.EXE, FIZZ.BIN).")), rt::PStr<63>(rt::lit("Friendly code")));
  }
}

rt::PStr<255> FCDesc(i16 i) {
  rt::PStr<255> s;
  i16 p;
  i16 r;
  Bool adj;
  rt::PStr<255> FCDesc_r;
  rt::sassign(s, rt::sv(rt::nn(uPHDiplo::pv.FCList[i])->desc));
  if (uVPAData::v.Addon.NU) {                              // 1.0.35: planets.nu: gs and the number of the player, not of the race
    if (const rt::PStr<40> t = uNuRules::GiveName(rt::tochars<uVPAData::fcstr>(rt::sv(uPHDiplo::pv.FCList[i]->code))); t.len > 0) {
      rt::sassign(FCDesc_r, rt::cat(rt::lit("Give ship to "), rt::sv(t)));
      return FCDesc_r;
    }
  }
  p = rt::pos(rt::lit("%"), rt::sv(s));
  while (p > 0 && p < s.len) {
    adj = s[p + 1] == '-';
    if (adj) {
      r = rt::pos(rt::chs(rt::upcase(s[p + 2])), rt::sv(uVPACC::c.Elf));
    } else {
      r = rt::pos(rt::chs(rt::upcase(s[p + 1])), rt::sv(uVPACC::c.Elf));
    }
    rt::del(s, p, uAuxF::IIF(adj, 3, 2));
    if (r > 0) {
      if (adj) {
        rt::ins(rt::sv(uPHDiplo::RAdj(r)), s, p);
      } else {
        rt::ins(rt::sv(uPHDiplo::RShort(r)), s, p);
      }
    }
    p = rt::pos(rt::lit("%"), rt::sv(s));
  }
  rt::sassign(FCDesc_r, rt::sv(s));
  return FCDesc_r;
}

struct FCPick_F {
  Bool forship;
  Bool base;
  const rt::PStr<255>& cur;
  rt::Arr<i16,1,300> idx;
  i16 n;
  i16 c_;
  i16 top;
  i16 i;
  u16 k;
  void* img;
  i32 isz;
  rt::PStr<255> f;
  Bool md0;
  rt::PStr<255> FCPick_r;
  static constexpr int PerPage = 24;
  static constexpr int BX = 16;
  static constexpr int BY = 20;
  static constexpr int BW = 608;
  static constexpr int BH = 440;
  void Draw() {
    i16 i;
    i16 y;
    rt::PStr<255> s;
    uptcgraph::SetFillStyle(uptcgraph::SolidFill, uptcgraph::Black);
    uptcgraph::Bar(BX, BY, 624, 460);
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::Rectangle(BX, BY, 624, 460);
    uptcgraph::SetColor(uptcgraph::White);
    uptcgraph::OutTextXY(24, 26, rt::cat(rt::lit("Special friendly codes"), rt::sv(uPHDiplo::IIFStr(forship, rt::PStr<255>(rt::lit(" (ship)")), uPHDiplo::IIFStr(base, rt::PStr<255>(rt::lit(" (planet, base)")), rt::PStr<255>(rt::lit(" (planet)")))))));
    uptcgraph::SetColor(uptcgraph::LightGray);
    uptcgraph::OutTextXY(24, 38, rt::PStr<255>(rt::lit("Up/Dn PgUp/PgDn, letter = jump, Enter = take, Esc = cancel")));
    for (rt::Up f25(i, top, uAuxF::Min(n, top + PerPage - 1)); f25.go; f25.next()) {
      y = 54 + (i - top) * 16;
      {
        auto& w2 = (*rt::nn(uPHDiplo::pv.FCList[idx[i]]));
        if (i == c_) {
          uptcgraph::SetColor(uptcgraph::Yellow);
        } else {
          uptcgraph::SetColor(uptcgraph::White);
        }
        if (uPHDiplo::FCHas(rt::PStr<255>(rt::sv(w2.flags)), 'r') && uPHDiplo::RegRestricted()) {
          if (i != c_) {
            uptcgraph::SetColor(uptcgraph::DarkGray);
          }
        }
        uptcgraph::OutTextXY(28, y, rt::PStr<255>(rt::sv(w2.code)));
        rt::sassign(s, rt::sv(rt::copy(rt::sv(uPHDiplo::FCDesc(idx[i])), 1, 62)));
        if (uPHDiplo::FCHas(rt::PStr<255>(rt::sv(w2.flags)), 'r')) {
          rt::sassign(s, rt::cat(rt::sv(s), rt::lit(" (reg.)")));
        }
        if (i == c_) {
          uptcgraph::SetColor(uptcgraph::White);
        } else {
          uptcgraph::SetColor(uptcgraph::LightGray);
        }
        uptcgraph::OutTextXY(68, y, rt::copy(rt::sv(s), 1, 68));
      }
      if (i == c_) {
        uptcgraph::SetColor(uptcgraph::Yellow);
        uptcgraph::Rectangle(22, y - 3, 618, y + 10);
      }
    }
    if (n == 0) {
      uptcgraph::SetColor(uptcgraph::DarkGray);
      uptcgraph::OutTextXY(28, 60, rt::PStr<255>(rt::lit("No list (FCODES.TXT).")));
    }
  }
  rt::PStr<255> run() {
    FCPick_r.len = 0;
    uPHDiplo::FCLoad();
    n = 0;
    for (rt::Up f26(i, 1, uPHDiplo::pv.FCN); f26.go; f26.next()) {
      {
        auto& w3 = (*rt::nn(uPHDiplo::pv.FCList[i]));
        rt::sassign(f, rt::sv(w3.flags));
        if ((uPHDiplo::FCHas(f, 'u') || !uPHDiplo::FCHostOK(f)) || !(uVPAData::v.Addon.NU && uVPAData::FCPre(rt::tochars<uVPAData::fcstr>(rt::sv(uPHDiplo::pv.FCList[i]->code)), 'g', 's') ? uNuRules::GiveTo(rt::tochars<uVPAData::fcstr>(rt::sv(uPHDiplo::pv.FCList[i]->code))) > 0 : uPHDiplo::FCRaceOK(f, uVPAData::v.player))) {      // 1.0.35: gs: number of the player
          continue;
        }
        if (forship) {
          if (!uPHDiplo::FCHas(f, 's')) {
            continue;
          }
          if (uVPAData::v.lship != nullptr && rt::nn(uVPAData::v.lship)->hull > 0) {
            if (uPHDiplo::FCHas(f, 'a') && !((uVPAData::IsShipFunc((*rt::nn(uVPAData::v.lship)), uVPAData::hfAlchemy) || uVPAData::IsShipFunc((*rt::nn(uVPAData::v.lship)), uVPAData::hfRefinery)) || uVPAData::IsShipFunc((*rt::nn(uVPAData::v.lship)), uVPAData::hfAdvRefinery))) {
              continue;
            }
            if (uPHDiplo::FCHas(f, 'c') && rt::nn(uVPAData::v.lship)->weapons <= 0 && rt::nn(uVPAData::v.lship)->bays <= 0 && rt::nn(uVPAData::v.lship)->launchers <= 0) {
              continue;
            }
          }
        } else if (!(uPHDiplo::FCHas(f, 'p') || (base && uPHDiplo::FCHas(f, 'b')))) {
          continue;
        }
        ++n;
        idx[n] = i;
      }
    }
    c_ = 1;
    for (rt::Up f27(i, 1, n); f27.go; f27.next()) {
      if (uPHDiplo::SameCI(rt::PStr<255>(rt::sv(rt::nn(uPHDiplo::pv.FCList[idx[i]])->code)), cur)) {
        c_ = i;
      }
    }
    top = uAuxF::Max(1, c_ - 12);
    md0 = uMouse::c.MouseDisabled;
    uScreen::MouseOff();
    uMouse::c.MouseDisabled = true;
    isz = uptcgraph::ImageSize(BX, BY, 624, 460);
    rt::getmem(img, isz);
    uptcgraph::GetImage(BX, BY, 624, 460, (void*)img);
    Draw();
    do {
      k = uKeyboard::ReadKey();
      switch (k) {
      case 18432: {
        if (c_ > 1) {
          --c_;
        }
        break;
      }
      case 20480: {
        if (c_ < n) {
          ++c_;
        }
        break;
      }
      case 18688: {
        c_ = uAuxF::Max(1, c_ - PerPage);
        break;
      }
      case 20736: {
        c_ = uAuxF::Max(1, uAuxF::Min(n, c_ + PerPage));
        break;
      }
      case 18176: {
        c_ = 1;
        break;
      }
      case 20224: {
        c_ = uAuxF::Max(1, n);
        break;
      }
      case 33 ... 126: {
        if (k != 63) {
          i = 1;
          while (i <= n && rt::nn(uPHDiplo::pv.FCList[idx[i]])->code[1] != (Char)k) {
            ++i;
          }
          if (i > n) {
            i = 1;
            while (i <= n && rt::upcase(rt::nn(uPHDiplo::pv.FCList[idx[i]])->code[1]) != rt::upcase((Char)k)) {
              ++i;
            }
          }
          if (i <= n) {
            c_ = i;
          }
        }
        break;
      }
      }
      if (c_ < top) {
        top = c_;
      }
      if (c_ >= top + PerPage) {
        top = c_ - PerPage + 1;
      }
      if (k != 13 && k != 27) {
        Draw();
      }
    } while (!(k == 13 || k == 27));
    uptcgraph::PutImage(BX, BY, (void*)img, uptcgraph::NormalPut);
    rt::freemem((void*)img);
    uMouse::c.MouseDisabled = md0;
    if (!md0) {
      uScreen::MouseOn();
    }
    if (k == 13 && n > 0) {
      rt::sassign(FCPick_r, rt::sv(rt::nn(uPHDiplo::pv.FCList[idx[c_]])->code));
    }
    return FCPick_r;
  }
};
rt::PStr<255> FCPick(Bool forship, Bool base, const rt::PStr<255>& cur) {
  FCPick_F f_{forship, base, cur};
  return f_.run();
}

struct WinTrailerKeys_F {
  i16 turnnr;
  i16 playerid;
  void* reg;
  uPHDiplo::TWinTrailerKeys& k;
  u32 seed;
  u32 r;
  i16 i;
  i16 j;
  void Advance() {
    seed = (u32)(134775813 * (u64)seed + 1);
  }
  u32 Rnd16() {
    u32 Rnd16_r;
    Advance();
    Rnd16_r = rt::shru(seed, 16);
    return Rnd16_r;
  }
  u32 RndMax(u32 mx) {
    u32 RndMax_r;
    Advance();
    RndMax_r = rt::shr64(rt::shr64(((i64)seed & 65535) * (i64)mx, 16) + (i64)rt::shru(seed, 16) * (i64)mx, 16);
    return RndMax_r;
  }
  void run() {
    // c2ng TurnFile::setRegistrationKey: rng(playerId + (turnNr << 16))
    seed = (i64)(u32)playerid + (i64)rt::shlu((u32)turnnr, 16);
    rt::fill(&k, (int)sizeof(uPHDiplo::TWinTrailerKeys), (int)0);
    // regstr1[0] = line 1 xor key, regstr1[1] = key; then regstr2
    for (rt::Up f28(j, 0, 1); f28.go; f28.next()) {
      for (rt::Up f29(i, 0, 24); f29.go; f29.next()) {
        r = (i64)RndMax(256) & 255;
        k[8 + j * 50 + 25 + i] = r;
        k[8 + j * 50 + i] = (*(rt::Arr<u8,0,49>*)reg)[j * 25 + i] ^ (i64)r;
      }
    }
    r = rt::shlu(Rnd16(), 16);
    r = (i64)r | (i64)Rnd16();
    r = (i64)r & 2147483647;
    i = turnnr % uPHDiplo::NMagic;
    if (i < 0) {
      i = 0;
    }
    seed = (i64)(u32)uPHDiplo::pc.Magic[i] ^ (i64)r;
    rt::move(&seed, &k[0], 4);
    rt::move(&r, &k[4], 4);
  }
};
void WinTrailerKeys(i16 turnnr, i16 playerid, void* reg, uPHDiplo::TWinTrailerKeys& k) {
  WinTrailerKeys_F f_{turnnr, playerid, reg, k};
  f_.run();
}

void init_() {
  uPHDiplo::pv.RNamesOK = uAuxF::No;
  uPHDiplo::pv.FCLoaded = uAuxF::No;
  uPHDiplo::pv.FCN = 0;
  uPHDiplo::pv.FCX = 0;
}

void fini_() {
}
void reset_() {
  rt::reinit(pv);
  rt::reinit(pc);
}
}}
