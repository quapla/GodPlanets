// c2check - the turn checker of PCC2ng (game/v3/check, turnfile, turnprocessor, structures), for GodPlanets.
// Copyright (c) 2001-2026 by Stefan Reuther & contributors, https://github.com/stefanreuther/c2ng (commit 1f213fc).
// Changes and the small file and text layer: (C) 2026 by Steffen Frey (Quapla).
// All of this file is under the license of PCC2ng (BSD style), see licenses/LICENSE-PCC2.txt.
//
// Different from the original: checks the turn file against the result (its option -r) only, reads the unpacked result
// (.dis files) if the result file is gone, takes the files from memory and gives
// the report as text. The library afl of the original is not used.
#include "c2check.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <vector>

namespace GodPlanet { namespace c2check { namespace {

typedef std::string String_t;
const int MAXINT = 32767;

// ---------------------------------------------------------------- text and files
// %d and %s take the next value, %-15s fills up to 15 letters; %!1{s%} writes "s" unless the value before is 1
class Format {
 public:
  template<class... A> Format(const char* f, A... a) : fmt(f) { (add(a), ...); }
  template<class A> Format& operator<<(A a) { add(a); return *this; }
  operator String_t() const {
    String_t out;
    size_t n = 0;
    for (const char* p = fmt; *p; ++p) {
      if (*p != '%') {
        out += *p;
        continue;
      }
      ++p;
      if (*p == '!') {
        const char* e = std::strstr(p, "%}");
        if (n > 0 && val[n-1] != "1") {
          out.append(p + 3, e - p - 3);
        }
        p = e + 1;
        continue;
      }
      size_t width = 0;
      if (*p == '-') {
        for (++p; *p >= '0' && *p <= '9'; ++p) {
          width = 10*width + (*p - '0');
        }
      }
      String_t v = n < val.size() ? val[n] : String_t();
      ++n;
      if (v.size() < width) {
        v.resize(width, ' ');
      }
      out += v;
    }
    return out;
  }
 private:
  void add(const String_t& s) { val.push_back(s); }
  void add(const char* s) { val.push_back(s); }
  void add(const Format& f) { val.push_back(f); }
  void add(long long n) { val.push_back(std::to_string(n)); }
  void add(int n) { val.push_back(std::to_string(n)); }
  void add(unsigned n) { val.push_back(std::to_string(n)); }
  void add(size_t n) { val.push_back(std::to_string(n)); }
  const char* fmt;
  std::vector<String_t> val;
};

struct Aborted : std::runtime_error { using std::runtime_error::runtime_error; };

struct File {
  String_t name;
  const String_t& data;
  size_t pos = 0;
  File(const String_t& n, const String_t& d) : name(n), data(d) { }
  uint32_t size() const { return uint32_t(data.size()); }
  void seek(size_t n) { pos = n; }
  void read(void* to, size_t n) {
    if (pos > data.size() || n > data.size() - pos) {
      throw std::runtime_error(name + ": File too short");
    }
    std::memcpy(to, data.data() + pos, n);
    pos += n;
  }
};

// ---------------------------------------------------------------- the records of the files
const int NUM_BEAM_TYPES = 10, NUM_TORPEDO_TYPES = 10, NUM_ENGINE_TYPES = 9, NUM_HULL_TYPES = 105, NUM_SHIPS = 999, NUM_PLANETS = 500;
enum { EngineTech, HullTech, BeamTech, TorpedoTech };
typedef int16_t Int16_t;
typedef int32_t Int32_t;

#pragma pack(push, 1)
struct Cost { Int16_t money, tritanium, duranium, molybdenum; };
struct Beam { char name[20]; Cost cost; Int16_t mass, techLevel, killPower, damagePower; };
struct Engine { char name[20]; Cost cost; Int16_t techLevel; Int32_t fuelFactors[9]; };
struct Hull { char name[30]; Int16_t pictureNumber, zero, tritanium, duranium, molybdenum, maxFuel, maxCrew, numEngines, mass, techLevel, maxCargo, numBays, maxLaunchers, maxBeams, money; };
struct Torpedo { char name[20]; Int16_t torpedoCost; Cost launcherCost; Int16_t launcherMass, techLevel, killPower, damagePower; };
struct BuildOrder { Int16_t hullIndex, engineType, beamType, numBeams, torpedoType, numLaunchers, zero; };
struct Base {
  Int16_t baseId, owner, numBaseDefensePosts, damage, techLevels[4], engineStorage[9], hullStorage[20], beamStorage[10], launcherStorage[10], torpedoStorage[10];
  Int16_t numFighters, shipyardId, shipyardAction, mission;
  BuildOrder shipBuildOrder;
};
struct PlanetXY { Int16_t x, y, owner; };
struct Planet {
  Int16_t owner, planetId;
  char friendlyCode[3];
  Int16_t numMines, numFactories, numDefensePosts;
  Int32_t minedOre[4], colonists, supplies, money, groundOre[4];
  Int16_t oreDensity[4], colonistTax, nativeTax, colonistHappiness, nativeHappiness, nativeGovernment;
  Int32_t natives;
  Int16_t nativeRace, temperatureCode, buildBaseFlag;
};
struct ShipTransfer { Int16_t ore[4], colonists, supplies, targetId; };
struct Ship {
  Int16_t shipId, owner;
  char friendlyCode[3];
  Int16_t warpFactor, waypointDX, waypointDY, x, y, engineType, hullType, beamType, numBeams, numBays, torpedoType, ammo, numLaunchers;
  Int16_t mission, primaryEnemy, missionTowParameter, damage, crew, colonists;
  char name[20];
  Int16_t ore[4], supplies;
  ShipTransfer unload, transfer;
  Int16_t missionInterceptParameter, money;
};
struct ResultHeader { Int32_t address[8]; char signature[8]; Int32_t addressWindows, addressLeech, addressSkore; };
struct TurnHeader { Int16_t playerId; Int32_t numCommands; uint8_t timestamp[18]; Int16_t unused, timeChecksum; };
#pragma pack(pop)
static_assert(sizeof(Beam) == 36 && sizeof(Engine) == 66 && sizeof(Hull) == 60 && sizeof(Torpedo) == 38 && sizeof(Base) == 156, "records");
static_assert(sizeof(Planet) == 85 && sizeof(Ship) == 107 && sizeof(ResultHeader) == 52 && sizeof(TurnHeader) == 28, "records");
const size_t DOS_TRAILER = 256;           // checksum, signature, registration, player secret

// the commands of a turn file: kind, bytes of data, place in the record of the ship, planet or base
enum CommandType : uint8_t { UndefinedCommand, ShipCommand, PlanetCommand, BaseCommand, OtherCommand };
struct Command { CommandType type; uint8_t size, index; };
const Command U = { UndefinedCommand, 0, 0 };
const Command COMMANDS[] = {
  U, {ShipCommand,3,4}, {ShipCommand,2,7}, {ShipCommand,4,9}, {ShipCommand,2,33}, {ShipCommand,2,35}, {ShipCommand,2,37}, {ShipCommand,20,45}, {ShipCommand,14,75}, {ShipCommand,14,89},
  {ShipCommand,2,103}, {ShipCommand,2,65}, {ShipCommand,2,67}, {ShipCommand,2,69}, {ShipCommand,2,71}, {ShipCommand,2,73}, {ShipCommand,2,43}, {ShipCommand,2,29}, {ShipCommand,2,105}, U,
  U, {PlanetCommand,3,4}, {PlanetCommand,2,7}, {PlanetCommand,2,9}, {PlanetCommand,2,11}, {PlanetCommand,4,13}, {PlanetCommand,4,17}, {PlanetCommand,4,21}, {PlanetCommand,4,25}, {PlanetCommand,4,29},
  {PlanetCommand,4,33}, {PlanetCommand,4,37}, {PlanetCommand,2,65}, {PlanetCommand,2,67}, {PlanetCommand,0,83}, U, U, U, U, U,
  {BaseCommand,2,4}, {BaseCommand,2,8}, {BaseCommand,2,10}, {BaseCommand,2,12}, {BaseCommand,18,16}, {BaseCommand,40,34}, {BaseCommand,20,74}, {BaseCommand,20,94}, {BaseCommand,20,114}, {BaseCommand,2,134},
  {BaseCommand,2,136}, {BaseCommand,2,138}, {BaseCommand,2,140}, {BaseCommand,14,142}, {BaseCommand,2,14}, U, U, U, U, U,
  {OtherCommand,0,0}, {OtherCommand,10,0}, {OtherCommand,0,0} };
static_assert(sizeof(COMMANDS) / sizeof(Command) == 63, "commands");
const int tcm_PlanetBuildBase = 34, tcm_SendMessage = 60, tcm_SendBack = 62;

// ---------------------------------------------------------------- the check
class Checker {
 public:
  typedef Ship Ship_t;
  typedef Planet Planet_t;
  typedef Base Base_t;

  Checker(int player, const Files& f) : m_player(player), files(f) { }
  ~Checker() {
    for (PlanetEntry& p : planets) {
      delete p.pdat; delete p.pdis; delete p.bdat; delete p.bdis;
    }
    for (ShipEntry& s : ships) {
      delete s.dat; delete s.dis;
    }
  }

  String_t text;                          // the report

  int run() {
    try {
      uint8_t rst_timestamp[18];
      if (files.count(Format("player%d.rst", m_player))) {
        logStr("Loading Result File:");
        loadResult(rst_timestamp);
      } else {
        logStr("Loading Unpacked Result:");
        loadUnpacked(rst_timestamp);
      }
      logStr("Loading Turn File:");
      loadTurn(rst_timestamp);
      loadSpecs();
      logStr("Checking:");
      rangeCheckSpecs();
      if (had_error) {
        logItem("Spec file check", "failed");
        logStr("c2check cannot handle these specification files.");
        logStr("If you see this message on a correct ship list,");
        logStr("please contact the author.");
        logStr("Check cannot continue.");
        return CannotCheck;
      }
      logCheck("Spec file check");
      rangeCheckShips();
      logCheck("Ship range check");
      rangeCheckPlanets();
      logCheck("Planet range check");
      flowCheckOrbits();
      logCheck("Orbit flow check");
      flowCheckFreeSpace();
      logCheck("Space flow check");
      logStr("");
      logStr(had_any_error ? "Turn is invalid." : "Turn is OK.");
      return had_any_error ? Errors : Good;
    }
    catch (const Missing& e) {
      logStr(Format("FATAL: %s: File not found", e.what()));
      logStr("Check aborted.");
      return CannotCheck;
    }
    catch (const Aborted& e) {
      logStr(e.what());
    }
    catch (const std::exception& e) {
      logStr(Format("FATAL: %s", e.what()));
    }
    logStr("Check aborted.");
    return Errors;
  }

 private:
  struct Missing : std::runtime_error { using std::runtime_error::runtime_error; };
  struct PlanetEntry { int x = 0, y = 0; Planet_t *pdat = 0, *pdis = 0; Base_t *bdat = 0, *bdis = 0; };
  struct ShipEntry { bool seen = false; Ship_t *dat = 0, *dis = 0; };      // seen: by the check of the orbits
  struct ResourceSummary { int32_t n, t, d, m, mc, sup, clans, torps[NUM_TORPEDO_TYPES], fighters; };

  int m_player;
  const Files& files;
  bool had_divi = false, had_error = false, had_any_error = false, m_explained[3] = { };
  String_t ctx;
  ShipEntry ships[NUM_SHIPS];
  PlanetEntry planets[NUM_PLANETS];
  Torpedo torps[NUM_TORPEDO_TYPES];
  Beam beams[NUM_BEAM_TYPES];
  Hull hulls[NUM_HULL_TYPES];
  Engine engines[NUM_ENGINE_TYPES];
  Int16_t truehull[11][20];

  File open(const String_t& name) const {
    auto f = files.find(name);
    if (f == files.end()) {
      throw Missing(name);
    }
    return File(name, f->second);
  }
  File openXYPlan() const {
    const String_t own = Format("xyplan%d.dat", m_player);
    return open(files.count(own) ? own : String_t("xyplan.dat"));
  }

  void logStr(const String_t& s) { text += s; text += '\n'; had_divi = false; }
  void logDivi() {
    if (!had_divi) {
      logStr("----------------------------------------------------------------------");
      had_divi = true;
    }
  }
  void logItem(const String_t& pre, const String_t& suf) { logStr(Format("  %-18s : %s", pre, suf)); }
  void logCheck(const String_t& title) {
    logItem(title, had_error ? "failed" : "succeeded");
    had_any_error = had_any_error || had_error;
    had_error = false;
  }
  void syntax(const String_t& s) const { throw Aborted("SYNTAX: " + s); }

  // GodPlanets: VPA deletes the result file after unpacking it; the .dis files hold the same records
  template<class T, class Place> int loadDis(const char* what, int max, Place place) {
    const String_t name = Format("%s%d.dis", what, m_player);
    File f = open(name);
    Int16_t count;
    f.read(&count, sizeof count);
    if (count < 0 || count > max) {
      syntax(Format("%s has too large counter and is probably invalid.", name));
    }
    for (int i = 0; i < count; ++i) {
      T r;
      f.read(&r, sizeof r);
      place(r, name);
    }
    return count;
  }
  void loadUnpacked(uint8_t (&rst_timestamp)[18]) {
    loadXYPlan();
    open(Format("gen%d.dat", m_player)).read(rst_timestamp, sizeof rst_timestamp);
    int n = loadDis<Ship>("ship", NUM_SHIPS, [&](const Ship& r, const String_t& name) {
      if (r.shipId <= 0 || r.shipId > NUM_SHIPS || ships[r.shipId-1].dat != 0) {
        syntax(Format("%s contains invalid or duplicate ship Id %d.", name, int(r.shipId)));
      }
      ships[r.shipId-1].dat = new Ship(r);
      ships[r.shipId-1].dis = new Ship(r);
    });
    logItem("Ships", Format("%d", n));
    n = loadDis<Planet>("pdata", NUM_PLANETS, [&](const Planet& r, const String_t& name) {
      if (r.planetId <= 0 || r.planetId > NUM_PLANETS || planets[r.planetId-1].pdat != 0) {
        syntax(Format("%s contains invalid or duplicate planet Id %d.", name, int(r.planetId)));
      }
      planets[r.planetId-1].pdat = new Planet(r);
      planets[r.planetId-1].pdis = new Planet(r);
    });
    logItem("Planets", Format("%d", n));
    n = loadDis<Base>("bdata", NUM_PLANETS, [&](const Base& r, const String_t& name) {
      if (r.baseId <= 0 || r.baseId > NUM_PLANETS || planets[r.baseId-1].bdat != 0) {
        syntax(Format("%s contains invalid or duplicate planet Id %d.", name, int(r.baseId)));
      }
      if (planets[r.baseId-1].pdat == 0) {
        syntax(Format("%s contains base at foreign planet %d.", name, int(r.baseId)));
      }
      planets[r.baseId-1].bdat = new Base(r);
      planets[r.baseId-1].bdis = new Base(r);
    });
    logItem("Starbases", Format("%d", n));
  }

  // the turn file: its commands, sorted (ships, planets, bases, each by Id and command), change the records "dat"
  void loadTurn(const uint8_t (&rst_timestamp)[18]) {
    const String_t ntrn = Format("player%d.trn", m_player);
    const String_t& all = open(ntrn).data;
    size_t start = 0, length = all.size();
    auto word = [&](size_t p) { int16_t v; std::memcpy(&v, all.data() + p, 2); return int(v); };
    auto dword = [&](size_t p) { int32_t v; std::memcpy(&v, all.data() + p, 4); return v; };
    auto range = [&](int64_t p, int64_t n) {
      if (p < 0 || n < 0 || p + n > int64_t(all.size())) {
        syntax(ntrn + ": Invalid file format (bad pointer)");
      }
    };
    if (all.compare(0, 10, "NCC1701AD9") == 0) {       // Taccom: a turn with attached files
      range(0, 18);
      range(int64_t(dword(10)) - 1, dword(14));
      start = dword(10) - 1;
      length = dword(14);
    }
    TurnHeader head;
    if (length < sizeof head + DOS_TRAILER) {
      syntax(ntrn + ": File too short");
    }
    std::memcpy(&head, all.data() + start, sizeof head);
    const int32_t count = head.numCommands;
    if (count < 0 || count > 1000000) {
      syntax(ntrn + ": Invalid file format (invalid command count)");
    }
    if (length < sizeof head + (count != 0) + 4*size_t(count) + DOS_TRAILER) {
      syntax(ntrn + ": File too short");
    }

    struct Cmd { CommandType type; int code, id; size_t data; int size; };
    std::vector<Cmd> cmds;
    for (int32_t i = 0; i < count; ++i) {
      const int64_t p = int64_t(start) + dword(start + sizeof head + 1 + 4*size_t(i)) - 1;
      range(p, 4);
      Cmd c = { UndefinedCommand, word(p), word(p + 2), size_t(p + 4), 0 };
      if (c.code >= 0 && c.code < int(sizeof(COMMANDS) / sizeof(Command))) {
        c.type = COMMANDS[c.code].type;
        c.size = COMMANDS[c.code].size;
      }
      if (c.code == tcm_SendMessage) {
        c.size = c.id + 4;
      } else if (c.code == tcm_SendBack) {
        range(p, 8);
        c.size = word(p + 6) + 4;
      }
      range(p + 4, c.size);
      cmds.push_back(c);
    }
    if (head.playerId != m_player) {
      syntax(Format("%s belongs to player %d, not %d", ntrn, int(head.playerId), m_player));
    }
    if (std::memcmp(head.timestamp, rst_timestamp, sizeof rst_timestamp) != 0) {
      syntax(Format("%s does not belong to same turn as result file", ntrn));
    }
    std::stable_sort(cmds.begin(), cmds.end(), [](const Cmd& a, const Cmd& b) {
      if (a.type != b.type) {
        return a.type < b.type;
      }
      return a.type != OtherCommand && a.id != b.id ? a.id < b.id : a.code < b.code;
    });

    bool warned = false;
    for (const Cmd& c : cmds) {
      if (c.type == UndefinedCommand) {
        logDivi();
        logStr(Format("WARNING: unknown command with code %d.", c.code));
        if (!warned) {
          logStr("    This is not a standard VGAP turn command, and c2check does not");
          logStr("    know what it means. This should not happen normally. Your host");
          logStr("    might reject the turn file.");
          warned = true;
        }
        logDivi();
      } else if (c.type != OtherCommand) {
        const char* what = c.type == ShipCommand ? "ship" : c.type == PlanetCommand ? "planet" : "base";
        if (c.id <= 0 || c.id > (c.type == ShipCommand ? NUM_SHIPS : NUM_PLANETS)) {
          syntax(Format("%s contains invalid %s Id %d", ntrn, what, c.id));
        }
        void* rec = c.type == ShipCommand ? (void*)ships[c.id-1].dat : c.type == PlanetCommand ? (void*)planets[c.id-1].pdat : (void*)planets[c.id-1].bdat;
        if (rec == 0) {
          syntax(Format("%s refers to %s %d which is not ours", ntrn, what, c.id));
        }
      }
    }
    for (const Cmd& c : cmds) {
      if (c.code == tcm_PlanetBuildBase) {
        planets[c.id-1].pdat->buildBaseFlag = 1;
      } else if (c.type == ShipCommand || c.type == PlanetCommand || c.type == BaseCommand) {
        char* rec = c.type == ShipCommand ? (char*)ships[c.id-1].dat : c.type == PlanetCommand ? (char*)planets[c.id-1].pdat : (char*)planets[c.id-1].bdat;
        std::memcpy(rec + COMMANDS[c.code].index, all.data() + c.data, c.size);
      }
    }
    logItem("Commands", Format("%d", cmds.size()));
  }

  void loadXYPlan() {
    File dat = openXYPlan();
    for (int i = 0; i < NUM_PLANETS; ++i) {
      PlanetXY xyr;
      dat.read(&xyr, sizeof xyr);
      planets[i].x = xyr.x;
      planets[i].y = xyr.y;
    }
  }

  int planetAt(int x, int y) const {
    for (int i = 1; i <= NUM_PLANETS; ++i) {
      if (planets[i-1].x == x && planets[i-1].y == y) {
        return i;
      }
    }
    return 0;
  }

  void loadResult(uint8_t (&rst_timestamp)[18]) {
    loadXYPlan();

    String_t nrst = Format("player%d.rst", m_player);
    File rst = open(nrst);

    ResultHeader header;
    rst.read(&header, sizeof header);
    const uint32_t rstsize = rst.size();

    // Coarse validation of result file
    static const uint8_t section_block_sizes[] = { 107, 34, 85, 156, 6, 0, 0, 100 };
    static const uint16_t section_limit[] = { NUM_SHIPS, NUM_SHIPS, NUM_PLANETS, NUM_PLANETS, MAXINT, MAXINT, MAXINT, MAXINT };
    for (int i = 1; i <= 8; ++i) {
      if (header.address[i-1] <= int(sizeof(header.address)) || uint32_t(header.address[i-1]) > rstsize) {
        syntax(Format("Section %d pointer points outside file", i));
      }
      if (section_block_sizes[i-1] != 0) {
        Int16_t j;
        rst.seek(header.address[i-1]-1);
        rst.read(&j, sizeof j);
        if (j < 0 || j > section_limit[i-1]) {
          syntax(Format("Section %d counter out of range", i));
        }
        if (uint32_t(j) * section_block_sizes[i-1] + header.address[i-1] > rstsize) {
          syntax(Format("Section %d truncated", i));
        }
      }
    }

    // Load timestamp
    rst.seek(header.address[7-1]-1);
    rst.read(rst_timestamp, sizeof rst_timestamp);
    if (!checkTimestamp(rst_timestamp)) {
      syntax("Time stamp has an invalid format");
    }

    // Load ships
    Int16_t cdat;
    rst.seek(header.address[1-1]-1);
    rst.read(&cdat, sizeof cdat);
    int ccdat = cdat;
    for (int i = 1; i <= ccdat; ++i) {
      Ship_t sdat;
      rst.read(&sdat, sizeof sdat);
      int id = sdat.shipId;
      if (id <= 0 || id > NUM_SHIPS) {
        syntax(Format("%s contains invalid ship Id %d.", nrst, id));
      }
      if (ships[id-1].dat != 0) {
        syntax(Format("%s contains duplicate ship Id %d.", nrst, id));
      }
      ships[id-1].dat = new Ship_t(sdat);
      ships[id-1].dis = new Ship_t(sdat);
      ships[id-1].seen = false;
    }
    logItem("Ships", Format("%d", ccdat));

    // Load planets
    rst.seek(header.address[3-1]-1);
    rst.read(&cdat, sizeof cdat);
    ccdat = cdat;
    for (int i = 1; i <= ccdat; ++i) {
      Planet_t pdat;
      rst.read(&pdat, sizeof pdat);
      int id = pdat.planetId;
      if (id <= 0 || id > NUM_PLANETS) {
        syntax(Format("%s contains invalid planet Id %d.", nrst, id));
      }
      if (planets[id-1].pdat != 0) {
        syntax(Format("%s contains duplicate planet Id %d.", nrst, id));
      }
      planets[id-1].pdat = new Planet_t(pdat);
      planets[id-1].pdis = new Planet_t(pdat);
    }
    logItem("Planets", Format("%d", ccdat));

    rst.seek(header.address[4-1]-1);
    rst.read(&cdat, sizeof cdat);
    ccdat = cdat;
    for (int i = 1; i <= ccdat; ++i) {
      Base_t bdat;
      rst.read(&bdat, sizeof bdat);
      int id = bdat.baseId;
      if (id <= 0 || id > NUM_PLANETS) {
        syntax(Format("%s contains invalid planet Id %d.", nrst, id));
      }
      if (planets[id-1].pdat == 0) {
        syntax(Format("%s contains base at foreign planet %d.", nrst, id));
      }
      if (planets[id-1].bdat != 0) {
        syntax(Format("%s contains duplicate planet Id %d.", nrst, id));
      }
      planets[id-1].bdat = new Base_t(bdat);
      planets[id-1].bdis = new Base_t(bdat);
    }
    logItem("Starbases", Format("%d", ccdat));
  }

  void loadSpecs() {
    open("hullspec.dat").read(hulls, sizeof hulls);
    open("torpspec.dat").read(torps, sizeof torps);
    open("beamspec.dat").read(beams, sizeof beams);
    open("truehull.dat").read(truehull, sizeof truehull);
    open("engspec.dat").read(engines, sizeof engines);
  }

  bool isActive(int pl) const {
    return m_player == pl;
  }

  void rangeCheckSingleValue(const String_t& s, int32_t val, int32_t min, int32_t max) {
    if (val >= min && val <= max) {
      return;
    }
    logDivi();
    logStr(Format("RANGE: %s: %s out of allowed range.", ctx, s));
    logStr(Format("    Value is %d", val));
    logStr(Format("    Allowed range is %d .. %d", min, max));
    logDivi();
    had_error = true;
  }

  void rangeCheckCost(const Cost& cost) {
    rangeCheckSingleValue("MC cost",  cost.money,      0, MAXINT);
    rangeCheckSingleValue("Tri cost", cost.tritanium,  0, MAXINT);
    rangeCheckSingleValue("Dur cost", cost.duranium,   0, MAXINT);
    rangeCheckSingleValue("Mol cost", cost.molybdenum, 0, MAXINT);
  }

  void rangeCheckSpecs() {
    for (int i = 1; i <= NUM_ENGINE_TYPES; ++i) {
      ctx = Format("Engine %d", i);
      rangeCheckCost(engines[i-1].cost);
      rangeCheckSingleValue("Tech level", engines[i-1].techLevel, 1, 10);
    }

    for (int i = 1; i <= NUM_BEAM_TYPES; ++i) {
      ctx = Format("Beam %d", i);
      rangeCheckCost(beams[i-1].cost);
      rangeCheckSingleValue("Tech level", beams[i-1].techLevel, 1, 10);
    }

    for (int i = 1; i <= NUM_TORPEDO_TYPES; ++i) {
      ctx = Format("Torpedo %d", i);
      rangeCheckCost(torps[i-1].launcherCost);
      rangeCheckSingleValue("Torp MC cost", torps[i-1].torpedoCost, 0, MAXINT);
      rangeCheckSingleValue("Tech level", torps[i-1].techLevel, 1, 10);
    }

    for (int i = 1; i <= NUM_HULL_TYPES; ++i) {
      ctx = Format("Hull %d", i);
      rangeCheckSingleValue("MC cost", hulls[i-1].money, 0, MAXINT);
      rangeCheckSingleValue("Tri cost", hulls[i-1].tritanium, 0, MAXINT);
      rangeCheckSingleValue("Dur cost", hulls[i-1].duranium, 0, MAXINT);
      rangeCheckSingleValue("Mol cost", hulls[i-1].molybdenum, 0, MAXINT);
      rangeCheckSingleValue("Fuel tank", hulls[i-1].maxFuel, 0, MAXINT);
      rangeCheckSingleValue("Engines", hulls[i-1].numEngines, 1, MAXINT);
      rangeCheckSingleValue("Tech level", hulls[i-1].techLevel, 1, 10);
      rangeCheckSingleValue("Cargo room", hulls[i-1].maxCargo, 0, MAXINT);
      rangeCheckSingleValue("Fighter bay count", hulls[i-1].numBays, 0, MAXINT);
      rangeCheckSingleValue("Torp launcher count", hulls[i-1].maxLaunchers, 0, MAXINT);
      rangeCheckSingleValue("Beam count", hulls[i-1].maxBeams, 0, MAXINT);
    }

    for (int i = 1; i <= 11; ++i) {
      ctx = Format("Truehull player %d", i);
      for (int j = 1; j <= 20; ++j) {
        rangeCheckSingleValue(Format("Slot %d", j), truehull[i-1][j-1], 0, NUM_HULL_TYPES);
      }
    }
  }

  void checkEditable(const String_t& s, int32_t dat, int32_t dis, int32_t min, int32_t max) {
    bool& explained = m_explained[0];
    if (dat != dis) {
      if (dat < min || dat > max) {
        logDivi();
        logStr(Format("RANGE: %s: %s out of allowed range.", ctx, s));
        logStr(Format("    Value is %d", dat));
        if (min == max) {
          logStr(Format("    Allowed value is %d", min));
        } else {
          logStr(Format("    Allowed range is %d .. %d", min, max));
        }
        logStr(Format("    Original value was %d", dis));
        if (dat == dis) {
          logStr("    The original value is already out of range.");
          if (!explained) {
            logStr("    This means the host made a mistake by putting this value here.");
            logStr("    It can still confuse some programs (including host itself).");
            explained = true;
          }
        }
        logDivi();
        had_error = true;
      }
    }
  }

  void checkInvariant(const String_t& s, int32_t dat, int32_t dis, int32_t min, int32_t max) {
    bool& explained = m_explained[1];
    if (dat != dis) {
      logDivi();
      logStr(Format("INVALID: %s: %s was modified.", ctx, s));
      logStr(Format("    Value is %d", dat));
      logStr(Format("    Original value was %d", dis));
      if (!explained) {
        logStr("    This is not permitted by the rules, and will not be transmitted");
        logStr("    to the host. Some of the following errors may be consequences of");
        logStr("    this one. CHECK will continue with the old value, because that's");
        logStr("    what the host will see.");
        explained = true;
      }
      logDivi();
      had_error = true;
    }
    rangeCheckSingleValue(s, dis, min, max);
  }

  void checkTransfer(const String_t& name, const ShipTransfer& dat, const ShipTransfer& dis) {
    bool& explained = m_explained[2];
    checkEditable (name + " Colonists",   dat.colonists, dis.colonists, 0, 10000);
    checkEditable (name + " Neutronium",  dat.ore[0], dis.ore[0], 0, 10000);
    checkEditable (name + " Tritanium",   dat.ore[1], dis.ore[1], 0, 10000);
    checkEditable (name + " Duranium",    dat.ore[2], dis.ore[2], 0, 10000);
    checkEditable (name + " Molybdenum",  dat.ore[3], dis.ore[3], 0, 10000);
    checkEditable (name + " Supplies",    dat.supplies, dis.supplies, 0, 10000);
    checkEditable (name + " Target",      dat.targetId, dis.targetId, 0, NUM_SHIPS);
    {
      if (dat.targetId != 0 && dat.colonists == 0 && dat.ore[0] == 0
        && dat.ore[1] == 0 && dat.ore[2] == 0 && dat.ore[3] == 0 && dat.supplies == 0)
      {
        // This one happens when using planets.exe and a 3rd-party Maketurn.
        // planets.exe creates an empty host-side transfer along with every client-side transfer.
        // PHost <4.0h/3.4j rejects that as an illegal transfer (host-side cannot be between own ships),
        // a filter was added on 2004-04-11.
        // Tim-Host does not seem to consider these host-side transfers bad.
        // Also, Tims Maketurn does not send these empty transfers at all.
        // This problem is found very often in turns on PlanetsCentral (>150x).
        logDivi();
        logStr(Format("INVALID: %s: %s order is empty but has target.", ctx, name));
        if (!explained) {
          logStr("    Such orders are sometimes created by PLANETS.EXE in local data files.");
          logStr("    They might trigger false cheat alerts in the host, and should");
          logStr("    therefore not be sent to the host.");
          explained = true;
        }
        had_error = true;
        logDivi();
      }
    }
  }

  void checkTransferTarget(const String_t& name, const ShipTransfer& dat, int i) {
    if (dat.colonists != 0 || dat.ore[0] != 0 || dat.ore[1] != 0
      || dat.ore[2] != 0 || dat.ore[3] != 0 || dat.supplies != 0)
    {
      if (dat.targetId != i) {
        // This is a yellow alert for PHost.
        logDivi();
        logStr(Format("RANGE: %s: %s order has invalid target.", ctx, name));
        logStr(Format("    Value is %d", int(dat.targetId)));
        logStr(Format("    Expected value is %d", i));
        had_error = true;
        logDivi();
      }
    }
  }

  void rangeCheckShips() {
    for (int i = 1; i <= NUM_SHIPS; ++i) {
      const Ship_t* dat = ships[i-1].dat;
      const Ship_t* dis = ships[i-1].dis;
      if (!dat || !dis) {
        continue;
      }
      ctx = Format("Ship %d", i);

      int cargo, fuel;
      int hullType = dis->hullType;
      if (hullType > 0 && hullType <= NUM_HULL_TYPES) {
        cargo = hulls[hullType-1].maxCargo;
        fuel  = hulls[hullType-1].maxFuel;
      } else {
        cargo = 10000;
        fuel = 10000;
      }
      checkInvariant("Owner",       dat->owner, dis->owner, 1, 11);
      checkEditable ("Speed",       dat->warpFactor, dis->warpFactor, 0, 9);
      checkEditable ("Waypoint DX", dat->waypointDX, dis->waypointDX, -3000, 3000);
      checkEditable ("Waypoint DY", dat->waypointDY, dis->waypointDY, -3000, 3000);
      checkInvariant("X Position",  dat->x,     dis->x,     0, 10000);
      checkInvariant("Y Position",  dat->y,     dis->y,     0, 10000);
      checkInvariant("Engine type", dat->engineType, dis->engineType, 1, NUM_ENGINE_TYPES);
      checkInvariant("Hull type",   dat->hullType, hullType,  1, NUM_HULL_TYPES);
      checkInvariant("Beam type",   dat->beamType, dis->beamType, 0, NUM_BEAM_TYPES);
      checkInvariant("Beam count",  dat->numBeams, dis->numBeams, 0, MAXINT);
      checkInvariant("Bay count",   dat->numBays, dis->numBays, 0, MAXINT);
      checkInvariant("Torp type",   dat->torpedoType, dis->torpedoType, 0, NUM_TORPEDO_TYPES);
      checkInvariant("Torp launcher count", dat->numLaunchers, dis->numLaunchers, 0, MAXINT);
      checkEditable ("Ammo",        dat->ammo, dis->ammo, 0, cargo);
      checkEditable ("Mission",     dat->mission, dis->mission, 0, 10000);
      checkEditable ("Enemy",       dat->primaryEnemy, dis->primaryEnemy, 0, 11);
      checkEditable ("Mission Tow arg", dat->missionTowParameter, dis->missionTowParameter, 0, 10000);
      checkEditable ("Mission Intercept arg", dat->missionInterceptParameter, dis->missionInterceptParameter, 0, 10000);
      checkInvariant("Damage",      dat->damage, dis->damage, 0, 150);
      checkInvariant("Crew",        dat->crew, dis->crew, 0, MAXINT); // do not check maximum, HOST gives too much sometimes
      checkEditable ("Colonists",   dat->colonists, dis->colonists, 0, cargo);
      checkEditable ("Neutronium",  dat->ore[0], dis->ore[0], 0, fuel);
      checkEditable ("Tritanium",   dat->ore[1], dis->ore[1], 0, cargo);
      checkEditable ("Duranium",    dat->ore[2], dis->ore[2], 0, cargo);
      checkEditable ("Molybdenum",  dat->ore[3], dis->ore[3], 0, cargo);
      checkEditable ("Supplies",    dat->supplies, dis->supplies, 0, cargo);
      checkEditable ("Money",       dat->money, dis->money, 0, 10000);

      checkTransfer ("Unload",  dat->unload, dis->unload);
      checkTransferTarget("Unload", dat->unload, planetAt(dat->x, dat->y));
      checkTransfer ("Transfer", dat->transfer, dis->transfer);
    }
  }

  void checkComponent(const String_t& what, int want, int have, int max) {
    if (want > max || want > have) {
      logDivi();
      logStr(Format("RANGE: %s", ctx));
      logStr(Format("    Attempt to build ship with %d %d", want, what));
      if (want > max) {
        logStr(Format("    Maximum allowed by hull is %d", max));
      }
      if (want > have) {
        logStr(Format("    Available in storage are %d", have));
      }
      logDivi();
      had_error = true;
    }
  }

  void rangeCheckPlanets() {
    for (int i = 1; i <= NUM_PLANETS; ++i) {
      const Planet_t* dat = planets[i-1].pdat;
      const Planet_t* dis = planets[i-1].pdis;
      if (dat == 0 || dis == 0) {
        continue;
      }
      ctx = Format("Planet %d", i);
      checkInvariant("Owner", dat->owner, dis->owner, 0, 11);
      if (isActive(dis->owner)) {
        // editable planet
        checkEditable ("Mines",         dat->numMines,        dis->numMines,          0, 10000);
        checkEditable ("Factories",     dat->numFactories,    dis->numFactories,      0, 10000);
        checkEditable ("Defense",       dat->numDefensePosts, dis->numDefensePosts,   0, 10000);
        checkEditable ("Mined N",       dat->minedOre[0],     dis->minedOre[0],       0, 1000000000);
        checkEditable ("Mined T",       dat->minedOre[1],     dis->minedOre[1],       0, 1000000000);
        checkEditable ("Mined D",       dat->minedOre[2],     dis->minedOre[2],       0, 1000000000);
        checkEditable ("Mined M",       dat->minedOre[3],     dis->minedOre[3],       0, 1000000000);
        checkEditable ("Colonists",     dat->colonists,       dis->colonists,         0, 10000000);
        checkEditable ("Supplies",      dat->supplies,        dis->supplies,          0, 1000000000);
        checkEditable ("Money",         dat->money,           dis->money,             0, 1000000000);
        checkEditable ("Colonist Tax",  dat->colonistTax,     dis->colonistTax,       0, 100);
        checkEditable ("Native Tax",    dat->nativeTax,       dis->nativeTax,         0, 100);
        if (planets[i-1].bdat != 0) {
          checkEditable ("Base Build Order", dat->buildBaseFlag, dis->buildBaseFlag, 0, 0);
          ctx = Format("Starbase %d", i);
          const Base_t* bdat = planets[i-1].bdat;
          const Base_t* bdis = planets[i-1].bdis;
          const int baseOwner = bdis->owner;
          checkInvariant("Base Owner", bdat->owner, baseOwner, 1, 11);
          if (baseOwner != dis->owner) {
            logDivi();
            logStr(Format("WARNING: Starbase %d is not owned by the same player as the planet.", i));
            logStr("    For the check, we will ignore this anomaly.");
            logDivi();
          }
          checkEditable("Base Defense",      bdat->numBaseDefensePosts,     bdis->numBaseDefensePosts,     0, 200);
          checkEditable("Engine Tech",       bdat->techLevels[EngineTech],  bdis->techLevels[EngineTech],  1, 10);
          checkEditable("Hull Tech",         bdat->techLevels[HullTech],    bdis->techLevels[HullTech],    1, 10);
          checkEditable("Beam Tech",         bdat->techLevels[BeamTech],    bdis->techLevels[BeamTech],    1, 10);
          checkEditable("Torp Tech",         bdat->techLevels[TorpedoTech], bdis->techLevels[TorpedoTech], 1, 10);
          checkEditable("Fighters",          bdat->numFighters,             bdis->numFighters,             0, 60);
          checkEditable("Shipyard Action",   bdat->shipyardAction,          bdis->shipyardAction,          0, 2);
          checkEditable("Shipyard Ship",     bdat->shipyardId,              bdis->shipyardId,              0, 999);
          checkEditable("Base Mission",      bdat->mission,                 bdis->mission,                 0, 6);
          for (int x = 1; x <= NUM_ENGINE_TYPES; ++x) {
            checkEditable(Format("Engine storage #%d", x), bdat->engineStorage[x-1], bdis->engineStorage[x-1], 0, MAXINT);
          }
          for (int x = 1; x <= NUM_BEAM_TYPES; ++x) {
            checkEditable(Format("Beam storage #%d", x), bdat->beamStorage[x-1], bdis->beamStorage[x-1], 0, MAXINT);
          }
          for (int x = 1; x <= NUM_TORPEDO_TYPES; ++x) {
            checkEditable(Format("Launcher storage #%d", x), bdat->launcherStorage[x-1], bdis->launcherStorage[x-1], 0, MAXINT);
          }
          for (int x = 1; x <= NUM_TORPEDO_TYPES; ++x) {
            checkEditable(Format("Torpedo storage #%d", x), bdat->torpedoStorage[x-1], bdis->torpedoStorage[x-1], 0, MAXINT);
          }
          for (int x = 1; x <= 20; ++x) {
            if (baseOwner <= 0 || baseOwner > 11 || truehull[baseOwner-1][x-1] == 0) {
              checkEditable(Format("Unused hull storage #%d", x), bdat->hullStorage[x-1], bdis->hullStorage[x-1], 0, 0);
            } else {
              checkEditable(Format("Hull storage #%d", x),        bdat->hullStorage[x-1], bdis->hullStorage[x-1], 0, MAXINT);
            }
          }
          checkEditable("Build order: Hull",       bdat->shipBuildOrder.hullIndex,    bdis->shipBuildOrder.hullIndex,    0, 20);
          checkEditable("Build order: Engine",     bdat->shipBuildOrder.engineType,   bdis->shipBuildOrder.engineType,   0, NUM_ENGINE_TYPES);
          checkEditable("Build order: Beam type",  bdat->shipBuildOrder.beamType,     bdis->shipBuildOrder.beamType,     0, NUM_BEAM_TYPES);
          checkEditable("Build order: Torp type",  bdat->shipBuildOrder.torpedoType,  bdis->shipBuildOrder.torpedoType,  0, NUM_TORPEDO_TYPES);
          if (bdat->shipBuildOrder.zero != 0) {
            logDivi();
            logStr(Format("WARNING: The last word of starbase %d's ship build order is not zero.", i));
            logStr("    This may cause bad things to happen in HOST!");
            logDivi();
          }
          if (bdat->shipBuildOrder.hullIndex > 0 && bdat->shipBuildOrder.hullIndex <= 20) {
            int x = (baseOwner > 0 && baseOwner <= 11
                 ? truehull[baseOwner-1][bdat->shipBuildOrder.hullIndex-1]
                 : 0);
            if (x <= 0 || x > NUM_HULL_TYPES) {
              logDivi();
              logStr(Format("RANGE: %s", ctx));
              logStr("    Build order refers to a non-existant hull type.");
              logDivi();
              had_error = true;
            } else {
              if (bdat->hullStorage[bdat->shipBuildOrder.hullIndex-1] <= 0) {
                logDivi();
                logStr(Format("RANGE: %s", ctx));
                logStr(Format("    Build order refers to hull slot %s, but", int(bdat->shipBuildOrder.hullIndex-1)));
                logStr("    that hull is not available in storage.");
                logDivi();
                had_error = true;
              }
              if (bdat->shipBuildOrder.engineType <= 9) {
                if (bdat->shipBuildOrder.engineType <= 0) {
                  logDivi();
                  logStr(Format("RANGE: %s", ctx));
                  logStr("    Attempt to build ship without engine.");
                } else {
                  checkComponent("engines", hulls[x-1].numEngines, bdat->engineStorage[bdat->shipBuildOrder.engineType-1], hulls[x-1].numEngines);
                }
              }
              if (bdat->shipBuildOrder.beamType <= NUM_BEAM_TYPES && bdat->shipBuildOrder.beamType > 0) {
                checkComponent("beams", bdat->shipBuildOrder.numBeams, bdat->beamStorage[bdat->shipBuildOrder.beamType-1], hulls[x-1].maxBeams);
              }
              if (bdat->shipBuildOrder.torpedoType <= NUM_TORPEDO_TYPES && bdat->shipBuildOrder.torpedoType > 0) {
                checkComponent("torpedo launchers", bdat->shipBuildOrder.numLaunchers, bdat->launcherStorage[bdat->shipBuildOrder.torpedoType-1], hulls[x-1].maxLaunchers);
              }
            }
          }
          ctx = Format("Planet %d", i);
        }
      } else {
        // everything is invariant
        // FIXME: FCode
        checkEditable ("Base Build Order",   dat->buildBaseFlag,   dis->buildBaseFlag,   0, 0);
        checkInvariant("Mines",              dat->numMines,        dis->numMines,        0, 10000);
        checkInvariant("Factories",          dat->numFactories,    dis->numFactories,    0, 10000);
        checkInvariant("Defense",            dat->numDefensePosts, dis->numDefensePosts, 0, 10000);
        checkInvariant("Mined N",            dat->minedOre[0],     dis->minedOre[0],     0, 1000000000);
        checkInvariant("Mined T",            dat->minedOre[1],     dis->minedOre[1],     0, 1000000000);
        checkInvariant("Mined D",            dat->minedOre[2],     dis->minedOre[2],     0, 1000000000);
        checkInvariant("Mined M",            dat->minedOre[3],     dis->minedOre[3],     0, 1000000000);
        checkInvariant("Colonists",          dat->colonists,       dis->colonists,       0, 10000000);
        checkInvariant("Supplies",           dat->supplies,        dis->supplies,        0, 1000000000);
        checkInvariant("Money",              dat->money,           dis->money,           0, 1000000000);
        checkInvariant("Colonist Tax",       dat->colonistTax,     dis->colonistTax,     0, 100);
        checkInvariant("Native Tax",         dat->nativeTax,       dis->nativeTax,       0, 100);
        if (planets[i-1].bdat != 0) {
          logDivi();
          logStr(Format("WARNING: Planet %d has a starbase, although it is not played.", i));
          logStr("    The starbase will be ignored by the check.");
          logDivi();
        }
      }
      checkInvariant("Ground N",           dat->groundOre[0],      dis->groundOre[0],         0, 1000000000);
      checkInvariant("Ground T",           dat->groundOre[1],      dis->groundOre[1],         0, 1000000000);
      checkInvariant("Ground D",           dat->groundOre[2],      dis->groundOre[2],         0, 1000000000);
      checkInvariant("Ground M",           dat->groundOre[3],      dis->groundOre[3],         0, 1000000000);
      checkInvariant("Density N",          dat->oreDensity[0],     dis->oreDensity[0],        0, 100);
      checkInvariant("Density T",          dat->oreDensity[1],     dis->oreDensity[1],        0, 100);
      checkInvariant("Density D",          dat->oreDensity[2],     dis->oreDensity[2],        0, 100);
      checkInvariant("Density M",          dat->oreDensity[3],     dis->oreDensity[3],        0, 100);
      checkInvariant("Colonist Happiness", dat->colonistHappiness, dis->colonistHappiness, -300, 100);
      checkInvariant("Native Happiness",   dat->nativeHappiness,   dis->nativeHappiness,   -300, 100);
      checkInvariant("Native Government",  dat->nativeGovernment,  dis->nativeGovernment,     0, 9);
      checkInvariant("Natives",            dat->natives,           dis->natives,              0, 10000000);
      checkInvariant("Native Race",        dat->nativeRace,        dis->nativeRace,           0, 9);
      checkInvariant("Temperature",        dat->temperatureCode,   dis->temperatureCode,      0, 100);
    }
  }

  void addTransfer(ResourceSummary& rs, const ShipTransfer& t) {
    rs.n += t.ore[0];
    rs.t += t.ore[1];
    rs.d += t.ore[2];
    rs.m += t.ore[3];
    rs.clans += t.colonists;
    rs.sup += t.supplies;
  }

  void addShip(ResourceSummary& rs, const Ship_t& s) {
    if (s.numBays != 0) {
      rs.fighters += s.ammo;
    } else if (s.torpedoType > 0 && s.torpedoType <= NUM_TORPEDO_TYPES) {
      rs.torps[s.torpedoType-1] += s.ammo;
    } else {
      // no ammo
    }

    rs.clans += s.colonists;
    rs.n += s.ore[0];
    rs.t += s.ore[1];
    rs.d += s.ore[2];
    rs.m += s.ore[3];
    rs.sup += s.supplies;
    rs.mc += s.money;
    addTransfer(rs, s.unload);
    addTransfer(rs, s.transfer);
  }

  void addPlanet(ResourceSummary& rs, const Planet_t& p) {
    rs.n += p.minedOre[0];
    rs.t += p.minedOre[1];
    rs.d += p.minedOre[2];
    rs.m += p.minedOre[3];
    rs.sup += p.supplies;
    rs.mc += p.money;
    rs.clans += p.colonists;
  }

  void addBase(ResourceSummary& rs, const Base_t& b) {
    rs.fighters += b.numFighters;
    for (int i = 1; i <= NUM_TORPEDO_TYPES; ++i) {
      rs.torps[i-1] += b.torpedoStorage[i-1];
    }
  }

  void tryBuy(ResourceSummary& corr, const String_t& what, int cur, int ori, int t, int d, int m, int mc, int sup, int need_tech, int have_tech) {
    if (cur < ori) {
      logDivi();
      logStr(Format("RANGE: %s", ctx));
      logStr(Format("    %d %s have been sold. This is not permitted.", ori-cur, what));
      logDivi();
      had_error = true;
    }
    if (cur > ori && need_tech > have_tech) {
      logDivi();
      logStr(Format("RANGE: %s", ctx));
      logStr(Format("    %s has been built without sufficient tech.", what));
      logStr(Format("    Required tech: %d, available tech: %d", need_tech, have_tech));
      logDivi();
      had_error = true;
    }
    int32_t bought = cur - ori;
    corr.t -= t*bought;
    corr.d -= d*bought;
    corr.m -= m*bought;
    corr.mc -= mc*bought;
    corr.sup -= sup*bought;
  }

  void tryBuyTech(ResourceSummary& corr, const String_t& what, int cur, int ori) {
    static const int techValues[] = {0,100,300,600,1000,1500,2100,2800,3600,4500};
    if (cur < ori) {
      logDivi();
      logStr(Format("RANGE: %s", ctx));
      logStr(Format("    %s has been lowered. This is not permitted.", what));
      logDivi();
      had_error = true;
    }
    if (cur > 0 && ori > 0 && cur <= 10 && ori <= 10) {
      corr.mc -= techValues[cur-1] - techValues[ori-1];
    }
  }

  void checkBalance(bool& ok, const String_t& what, int32_t cur, int32_t old, int32_t corr) {
    if (corr != cur) {
      if (ok) {
        logDivi();
        logStr(Format("BALANCE: %s", ctx));
        logStr("    Resources do not match.");
        ok = false;
        had_error = true;
      }
      logStr(Format("    %-15s: start %d, now %d,", what, old, cur));
      logStr(Format("                     should be %d, difference %d", corr, cur - corr));
    }
  }

  void validateStructures(const String_t& what, int cur, int old, int32_t col, int cutoff) {
    // No need to check cur<old; this is later checked in tryBuy().
    if (cur > old) {
      int lim = (col > cutoff ? int(std::sqrt(double(col - cutoff)) + 0.5) + cutoff : col);
      if (cur > lim) {
        logDivi();
        logStr(Format("RANGE: %s", ctx));
        logStr(Format("    Too many %s have been built.", what));
        logStr(Format("    The limit is %d, but there are %d %s.", lim, cur, what));
        logDivi();
        had_error = true;
      }
    }
  }

  void flowCheckOrbits() {
    for (int pid = 1; pid <= NUM_PLANETS; ++pid) {
      if (planets[pid-1].pdat == 0 || planets[pid-1].pdis == 0) {
        continue;
      }
      const Planet_t* pdat = planets[pid-1].pdat;
      const Planet_t* pdis = planets[pid-1].pdis;
      const Base_t* bdat = planets[pid-1].bdat;
      const Base_t* bdis = planets[pid-1].bdis;
      if (!isActive(pdat->owner)) {
        continue;
      }

      String_t note;
      for (int sid = 1; sid <= NUM_SHIPS; ++sid) {
        if (ships[sid-1].dat != 0 && ships[sid-1].dis != 0
          && ships[sid-1].dis->x == planets[pid-1].x
          && ships[sid-1].dis->y == planets[pid-1].y
          && ships[sid-1].dis->owner == pdis->owner)
        {
          note = " and orbit";
          break;
        }
      }
      ctx = Format("Planet %d%s, player %d (%d,%d)") << pid << note << int(pdis->owner) << planets[pid-1].x << planets[pid-1].y;

      ResourceSummary dat = ResourceSummary();
      ResourceSummary dis = ResourceSummary();
      addPlanet(dat, *pdat);
      addPlanet(dis, *pdis);
      if (bdat != 0 && bdis != 0) {
        addBase(dat, *bdat);
        addBase(dis, *bdis);
      }
      int nships = 0;
      for (int sid = 1; sid <= NUM_SHIPS; ++sid) {
        if (ships[sid-1].dat != 0 && ships[sid-1].dis != 0
          && ships[sid-1].dis->x == planets[pid-1].x
          && ships[sid-1].dis->y == planets[pid-1].y
          && ships[sid-1].dis->owner == pdis->owner)
        {
          if (ships[sid-1].seen) {
            logDivi();
            logStr(Format("WARNING: Ship %d seen again during orbits check.", sid));
            logStr("    This usually means that your planet X/Ys are not unique.");
            logStr("    The ship will only be processed once.");
            logDivi();
          } else {
            ++nships;
            ships[sid-1].seen = true;
            addShip(dat, *ships[sid-1].dat);
            addShip(dis, *ships[sid-1].dis);
          }
        }
      }

      // Validate structure ranges
      validateStructures("Mines", pdat->numMines, pdis->numMines, dis.clans, 200);
      validateStructures("Factories", pdat->numFactories, pdis->numFactories, dis.clans, 100);
      validateStructures("Defense Posts", pdat->numDefensePosts, pdis->numDefensePosts, dis.clans, 50);

      // Now attempt to sell bought items, to get into balance
      ResourceSummary corr = dis;
      tryBuy(corr, "Mines",         pdat->numMines,        pdis->numMines,        0, 0, 0,  4, 1, 0, 0);
      tryBuy(corr, "Factories",     pdat->numFactories,    pdis->numFactories,    0, 0, 0,  3, 1, 0, 0);
      tryBuy(corr, "Defense Posts", pdat->numDefensePosts, pdis->numDefensePosts, 0, 0, 0, 10, 1, 0, 0);
      tryBuy(corr, "Starbase",      pdat->buildBaseFlag,   pdis->buildBaseFlag, 402, 120, 340, 900, 0, 0, 0);
      if (bdat != 0 && bdis != 0) {
        tryBuy(corr, "Base Defense", bdat->numBaseDefensePosts, bdis->numBaseDefensePosts, 0, 1, 0, 10, 0, 0, 0);
        for (int i = 1; i <= NUM_ENGINE_TYPES; ++i) {
          tryBuy(corr, Format("Engine #%d", i), bdat->engineStorage[i-1], bdis->engineStorage[i-1],
              engines[i-1].cost.tritanium, engines[i-1].cost.duranium, engines[i-1].cost.molybdenum, engines[i-1].cost.money, 0,
              engines[i-1].techLevel, bdat->techLevels[EngineTech]);
        }
        for (int i = 1; i <= NUM_BEAM_TYPES; ++i) {
          tryBuy(corr, Format("Beam #%d", i), bdat->beamStorage[i-1], bdis->beamStorage[i-1],
              beams[i-1].cost.tritanium, beams[i-1].cost.duranium, beams[i-1].cost.molybdenum, beams[i-1].cost.money, 0,
              beams[i-1].techLevel, bdat->techLevels[BeamTech]);
        }
        for (int i = 1; i <= NUM_TORPEDO_TYPES; ++i) {
          tryBuy(corr, Format("Launcher #%d", i), bdat->launcherStorage[i-1], bdis->launcherStorage[i-1],
              torps[i-1].launcherCost.tritanium, torps[i-1].launcherCost.duranium, torps[i-1].launcherCost.molybdenum, torps[i-1].launcherCost.money, 0,
              torps[i-1].techLevel, bdat->techLevels[TorpedoTech]);
        }
        for (int i = 1; i <= NUM_TORPEDO_TYPES; ++i) {
          tryBuy(corr, Format("Torpedo #%d", i), dat.torps[i-1], dis.torps[i-1],
              1, 1, 1, torps[i-1].torpedoCost, 0,
              torps[i-1].techLevel, bdat->techLevels[TorpedoTech]);
        }
        if (bdis->owner > 0 && bdis->owner <= 11) {
          for (int i = 1; i <= 20; ++i) {
            int h = truehull[bdis->owner-1][i-1];
            if (h > 0 && h <= NUM_HULL_TYPES) {
              tryBuy(corr, Format("Hull #%d", h), bdat->hullStorage[i-1], bdis->hullStorage[i-1],
                  hulls[h-1].tritanium, hulls[h-1].duranium, hulls[h-1].molybdenum, hulls[h-1].money, 0,
                  hulls[h-1].techLevel, bdat->techLevels[HullTech]);
            }
          }
        }

        tryBuy(corr, "Fighters", dat.fighters, dis.fighters, 3, 0, 2, 100, 0, 0, 0);

        // Now sell tech levels
        tryBuyTech(corr, "Engine Tech",  bdat->techLevels[0], bdis->techLevels[0]);
        tryBuyTech(corr, "Hull Tech",    bdat->techLevels[1], bdis->techLevels[1]);
        tryBuyTech(corr, "Beam Tech",    bdat->techLevels[2], bdis->techLevels[2]);
        tryBuyTech(corr, "Torpedo Tech", bdat->techLevels[3], bdis->techLevels[3]);
      }

      // Attempt to fix MC imbalance
      if (corr.mc < dat.mc) {
        corr.sup -= dat.mc - corr.mc;
        corr.mc  += dat.mc - corr.mc;
      }

      // Now validate balance
      bool ok = true;
      checkBalance(ok, "Neutronium", dat.n, dis.n, corr.n);
      checkBalance(ok, "Tritanium",  dat.t, dis.t, corr.t);
      checkBalance(ok, "Duranium",   dat.d, dis.d, corr.d);
      checkBalance(ok, "Molybdenum", dat.m, dis.m, corr.m);
      checkBalance(ok, "Money",      dat.mc, dis.mc, corr.mc);
      checkBalance(ok, "Supplies",   dat.sup, dis.sup, corr.sup);
      checkBalance(ok, "Colonists",  dat.clans, dis.clans, corr.clans);

      if (bdat == 0 || bdis == 0) {
        for (int i = 1; i <= NUM_TORPEDO_TYPES; ++i) {
          checkBalance(ok, Format("Torpedoes #%d", i), dat.torps[i-1], dis.torps[i-1], corr.torps[i-1]);
        }
        checkBalance(ok, "Fighters", dat.fighters, dis.fighters, corr.fighters);
      }
      if (!ok) {
        if (nships == 0) {
          if (bdat != 0 && bdis != 0) {
            logStr(Format("    This incident involves planet %d with base.", pid));
          } else {
            logStr(Format("    This incident involves planet %d.", pid));
          }
        } else {
          if (bdat != 0 && bdis != 0) {
            logStr(Format("    This incident involves %s ship%!1{s%} and planet %d with base.", nships, pid));
          } else {
            logStr(Format("    This incident involves %s ship%!1{s%} and planet %d.", nships, pid));
          }
        }
        logDivi();
      }
    }
  }

  void checkBalanceSpace(bool& ok, const String_t& what, int32_t cur, int32_t old) {
    if (cur > old) {
      if (ok) {
        logDivi();
        logStr(Format("BALANCE: %s", ctx));
        logStr("    Resources appeared in free space:");
        ok = false;
        had_error = true;
      }
      logStr(Format("      %-15s: start %d, now %d, difference %d", what, old, cur, cur-old));
    }
  }

  void flowCheckFreeSpace() {
    for (int sid1 = 1; sid1 <= NUM_SHIPS; ++sid1) {
      if (ships[sid1-1].dat == 0 || ships[sid1-1].dis == 0 || ships[sid1-1].seen) {
        continue;
      }
      ctx = Format("Ship %d and other ships of player %d at (%d,%d)",
             sid1, int(ships[sid1-1].dis->owner),
             int(ships[sid1-1].dis->x), int(ships[sid1-1].dis->y));
      ships[sid1-1].seen = true;

      bool ok = true;
      ResourceSummary dat = ResourceSummary();
      ResourceSummary dis = ResourceSummary();
      addShip(dat, *ships[sid1-1].dat);
      addShip(dis, *ships[sid1-1].dis);
      int nships = 1;
      for (int sid2 = sid1+1; sid2 <= NUM_SHIPS; ++sid2) {
        if (ships[sid2-1].dat != 0 && ships[sid2-1].dis != 0 && !ships[sid2-1].seen
          && ships[sid1-1].dis->x == ships[sid2-1].dis->x
          && ships[sid1-1].dis->y == ships[sid2-1].dis->y
          && ships[sid1-1].dis->owner == ships[sid2-1].dis->owner)
        {
          ++nships;
          ships[sid2-1].seen = true;
          addShip(dat, *ships[sid2-1].dat);
          addShip(dis, *ships[sid2-1].dis);
        }
      }
      checkBalanceSpace(ok, "Neutronium", dat.n, dis.n);
      checkBalanceSpace(ok, "Tritanium",  dat.t, dis.t);
      checkBalanceSpace(ok, "Duranium",   dat.d, dis.d);
      checkBalanceSpace(ok, "Molybdenum", dat.m, dis.m);
      checkBalanceSpace(ok, "Money",      dat.mc, dis.mc);
      checkBalanceSpace(ok, "Supplies",   dat.sup, dis.sup);
      checkBalanceSpace(ok, "Colonists",  dat.clans, dis.clans);
      for (int i = 1; i <= NUM_TORPEDO_TYPES; ++i) {
        checkBalanceSpace(ok, Format("Torpedoes #%d", i), dat.torps[i-1], dis.torps[i-1]);
      }
      checkBalanceSpace(ok, "Fighters",   dat.fighters, dis.fighters);
      if (!ok) {
        logStr(Format("    This incident involves %d ship%!1{s%}.", nships));
        logDivi();
      }
    }
  }

  bool checkTimestamp(uint8_t (&ts)[18]) {
    bool ok = true;
    static const char ts_template[18+1] = "00-00-000000:00:00";
    for (size_t i = 0; i < 18; ++i) {
      if (ts_template[i] == '0') {
        if (ts[i] < '0' || ts[i] > '9') {
          ok = false;
        }
      } else {
        if (ts[i] != ts_template[i]) {
          ok = false;
        }
      }
    }
    return ok;
  }
};

} // namespace

int check(int player, const Files& files, std::string& report) {
  std::vector<Checker> c;                 // too large for the stack of a thread
  c.reserve(1);
  c.emplace_back(player, files);
  const int rc = c[0].run();
  report = c[0].text;
  return rc;
}

}}
