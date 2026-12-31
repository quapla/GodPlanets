// Part of GodPlanets. (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include <algorithm>
#include <cstdlib>
#include "AiHints.h"
#include "AuxF.h"
#include "Dos.h"
#include "ExtFeat.h"
#include "ptcgraph.h"
#include "TPCompat.h"
namespace GodPlanet {
namespace uAiHints {
std::string File;
static std::vector<Item> Items;
static u32 Print = 0;                // of the block: a changed file is placed again

static std::string Str(rt::SV s) {
  return std::string((const char*)s.p, (size_t)s.n);
}
static rt::PStr<255> P(const std::string& s) {
  return rt::PStr<255>(rt::SV(s.data(), (i32)std::min<size_t>(s.size(), 255)));
}
static std::string InGame(const std::string& name) {
  return Str(rt::sv(uVPAData::c.addir)) + name;
}
static std::string Trim(const std::string& s) {
  const size_t a = s.find_first_not_of(" \t\r"), b = s.find_last_not_of(" \t\r");
  return a == std::string::npos ? "" : s.substr(a, b - a + 1);
}
static std::string Low(std::string s) {
  for (char& c : s) {
    c = c >= 'A' && c <= 'Z' ? (char)(c + 32) : c;
  }
  return s;
}
// UTF-8 to what every font of VPA has
static std::string Plain(const std::string& s) {
  static const struct { const char *u, *a; } T[] = {{"\xC3\xA4", "ae"}, {"\xC3\xB6", "oe"}, {"\xC3\xBC", "ue"}, {"\xC3\x84", "Ae"}, {"\xC3\x96", "Oe"}, {"\xC3\x9C", "Ue"}, {"\xC3\x9F", "ss"},
      {"\xE2\x80\x93", "-"}, {"\xE2\x80\x94", "-"}, {"\xE2\x86\x92", "->"}, {"\xE2\x80\x9E", "\""}, {"\xE2\x80\x9C", "\""}, {"\xE2\x80\x9D", "\""}, {"\xE2\x80\x99", "'"}, {"\xC2\xA0", " "}};
  std::string o;
  for (size_t i = 0; i < s.size();) {
    const u8 c = (u8)s[i];
    if (c < 128) {
      o += c < 32 ? ' ' : (char)c;
      i++;
      continue;
    }
    Bool hit = false;
    for (const auto& t : T) {
      const size_t n = std::string(t.u).size();
      if (s.compare(i, n, t.u) == 0) {
        o += t.a;
        i += n;
        hit = true;
        break;
      }
    }
    if (!hit) {
      o += '?';
      for (i++; i < s.size() && ((u8)s[i] & 0xC0) == 0x80; i++) {
      }
    }
  }
  return o;
}
static Bool Int(const std::string& s, i32& n) {
  char* e = nullptr;
  if (s.empty()) {
    return false;
  }
  const long v = std::strtol(s.c_str(), &e, 10);
  n = (i32)v;
  return *e == 0 && v > -1000000 && v < 10000000;
}
static Bool Two(const std::string& s, i32& a, i32& b) {
  const size_t k = s.find(',');
  return k != std::string::npos && Int(Trim(s.substr(0, k)), a) && Int(Trim(s.substr(k + 1)), b);
}

std::string ReadAll(const std::string& path) {
  std::string all;
  rt::File f;
  if (rt::ioresult() != 0) {
    ;
  }
  const u8 fm = rt::filemode;
  rt::filemode = 0;
  rt::assign(f, rt::SV(path.data(), (i32)path.size()));
  rt::reset(f, 1);
  rt::filemode = fm;
  if (rt::ioresult() != 0) {
    return all;
  }
  const i64 n = rt::filesize(f);
  if (n > 0 && n < 4000000) {
    all.resize((size_t)n);
    rt::blockread(f, all.data(), (i32)n);
  }
  rt::close(f);
  if (rt::ioresult() != 0) {
    all.clear();
  }
  return all;
}

// the lines between [VPA64KI] and the end of the code block
static std::vector<std::string> Block(const std::string& path) {
  std::vector<std::string> v;
  const std::string all = ReadAll(path);
  Bool in = false;
  for (size_t i = 0; i < all.size();) {
    size_t e = all.find('\n', i);
    e = e == std::string::npos ? all.size() : e;
    const std::string l = Trim(all.substr(i, e - i));
    i = e + 1;
    if (!in) {
      in = l == "[VPA64KI]";
    } else if (l.compare(0, 3, "```") == 0) {
      break;
    } else if (!l.empty()) {
      v.push_back(l);
    }
  }
  return v;
}

static void Read(const std::vector<std::string>& b, std::vector<Item>& items, i32& turn, i32& player) {
  Item* it = nullptr;
  Bool drop = false;
  turn = player = -1;
  for (const std::string& l : b) {
    if (l[0] == ';') {
      continue;
    }
    if (l[0] == '[') {
      items.push_back(Item());
      it = &items.back();
      drop = false;
      continue;
    }
    const size_t q = l.find('=');
    if (q == std::string::npos) {
      continue;
    }
    const std::string key = Low(Trim(l.substr(0, q)));
    std::string val = Trim(l.substr(q + 1)), old;
    if (it == nullptr) {
      if (key == "zug" || key == "turn") {
        Int(val, turn);
      } else if (key == "spieler" || key == "player") {
        Int(val, player);
      }
      continue;
    }
    if (key == "objekt" || key == "object") {
      const size_t k = val.find(' ');
      const std::string w = Low(val.substr(0, k));
      i32 n = 0;
      if (k != std::string::npos && Int(Trim(val.substr(k)), n) && n >= 1) {
        it->kind = (w == "schiff" || w == "ship") && n <= uVPAData::NUM_SHIPS ? 1 : w == "planet" && n <= uVPAData::NUM_PLANETS ? 2 : 0;
        it->id = (i16)n;
      }
    } else if (key == "art" || key == "type") {
      it->task = Low(val) == "aufgabe" || Low(val) == "task";
    } else if (key == "marker") {
      it->mark = Plain(val);
    } else if (key == "notiz" || key == "note") {
      it->note += (it->note.empty() ? "" : " ") + Plain(val);
    } else if (key == "grund" || key == "reason") {
      it->why = Plain(val);
    } else {
      const size_t a = Low(val).rfind("; alt="), o = Low(val).rfind("; old=");
      const size_t k = a != std::string::npos ? a : o;
      if (k != std::string::npos) {
        old = Trim(val.substr(k + 6));
        val = Trim(val.substr(0, k));
      }
      it->orders.push_back({key, val, old});
    }
  }
  items.erase(std::remove_if(items.begin(), items.end(), [](const Item& i) { return i.kind == 0; }), items.end());
  std::stable_sort(items.begin(), items.end(), [](const Item& a, const Item& b) { return a.kind != b.kind ? a.kind < b.kind : a.id < b.id; });
}

static uVPAData::SRec* OwnShip(uVPAData::TurnData* d, i16 id) {
  uVPAData::SRec* s = d->ship[id];
  return s != nullptr && s->owner == uVPAData::v.player && s->when == uVPAData::c.today ? s : nullptr;
}
static uVPAData::PRec* OwnPlanet(uVPAData::TurnData* d, i16 id) {
  uVPAData::PRec* p = d->planet[id];
  return p != nullptr && p->owner == uVPAData::v.player ? p : nullptr;
}

Bool Load() {
  File.clear();
  Items.clear();
  if (uVPAData::c.TEnd == nullptr || uVPAData::c.TEnd->data == nullptr) {
    return false;
  }
  i32 best = -1;
  for (const char* mask : {"*.md", "*.MD"}) {
    uDos::SearchRec r;
    uDos::FindFirst(P(InGame(mask)), uDos::Archive, r);
    while (uDos::v.DosError == 0) {
      const std::string name = Str(rt::sv(r.Name));
      if (r.Time > best && name != File) {
        std::vector<Item> items;
        i32 turn, player;
        const std::vector<std::string> b = Block(InGame(name));
        Read(b, items, turn, player);
        // of another game with the same turn: none of the ships and planets is ours
        const auto own = std::count_if(items.begin(), items.end(), [](const Item& i) {
          return i.kind == 1 ? OwnShip(uVPAData::c.TEnd->data, i.id) != nullptr : OwnPlanet(uVPAData::c.TEnd->data, i.id) != nullptr;
        });
        if (turn == uVPAData::c.today && player == uVPAData::v.player && own * 2 >= (i64)items.size() && !items.empty()) {
          best = r.Time;
          File = name;
          Items = items;
          Print = 2166136261u;
          for (const std::string& l : b) {
            for (char c : l + "\n") {
              Print = (Print ^ (u8)c) * 16777619u;
            }
          }
        }
      }
      uDos::FindNext(r);
    }
    uDos::FindClose(r);
  }
  return !File.empty();
}

// ---------------------------------------------------------------- markers and notes
Bool Marked(const uVPAData::MapMark& m) {
  return (m.mtype == uVPAData::mrkGrave || m.mtype == uVPAData::mrkCactus) && m.text != 0 && (m.yalg & MarkFlag) != 0;
}

static std::string StateName() {
  return InGame("VPA64AI" + Str(rt::sv(uVPAData::v.plstr)) + ".DAT");
}
static Bool State(i32& turn, u32& print, Bool write) {
  rt::File f;
  if (rt::ioresult() != 0) {
    ;
  }
  const std::string fn = StateName();
  u32 b[2] = {(u32)turn, print};
  rt::assign(f, rt::SV(fn.data(), (i32)fn.size()));
  const u8 fm = rt::filemode;
  rt::filemode = write ? 2 : 0;
  if (write) {
    rt::rewrite(f, 1);
  } else {
    rt::reset(f, 1);
  }
  rt::filemode = fm;
  if (rt::ioresult() != 0) {
    return false;
  }
  if (write) {
    rt::blockwrite(f, b, 8);
  } else {
    rt::blockread(f, b, 8);
  }
  const Bool ok = rt::ioresult() == 0;
  rt::close(f);
  if (rt::ioresult() != 0) {
    ;
  }
  turn = (i32)b[0];
  print = b[1];
  return ok;
}

static void SetMarker(const Item& i, i16 x, i16 y) {
  uVPAData::TurnData* d = uVPAData::c.TEnd->data;
  // right below; the next one at the same place left below, right above, left above
  int n = 0;
  for (i16 k = 1; k <= d->nmark; k++) {
    const uVPAData::MapMark& m = (*d->mark)[k];
    n += Marked(m) && m.x == x && m.y == y;
  }
  uVPAData::MapMark a;
  a.mtype = i.task ? uVPAData::mrkCactus : uVPAData::mrkGrave;
  a.color = uptcgraph::Magenta;
  a.x = x;
  a.y = y;
  a.bind = i.kind == 1 ? -i.id : 0;
  a.text = 0;
  const i16 k = uVPAData::CreateMark(a);
  if (k < 1) {
    return;
  }
  rt::PStr<255> t = P(i.mark.substr(0, 19));
  uVPAData::SetMarkText(k, t);
  uVPAData::MapMark& m = (*uVPAData::c.TEnd->data->mark)[k];
  m.xalg = (n & 1) != 0 ? uptcgraph::RightText : uptcgraph::LeftText;
  m.yalg = ((n & 2) != 0 ? uptcgraph::BottomText : uptcgraph::TopText) | MarkFlag;
}

void Place() {
  if (!uVPAData::c.RWMode || uVPAData::c.TEnd == nullptr || uVPAData::c.TEnd->data == nullptr) {
    return;
  }
  i32 turn = 0;
  u32 print = 0;
  const Bool had = State(turn, print, false), have = !File.empty();
  if (had ? turn == uVPAData::c.today && (!have || print == Print) : !have) {
    return;                                                // nothing new
  }
  // those from before go
  uVPAData::TurnData* d = uVPAData::c.TEnd->data;
  for (i16 k = 1; k <= d->nmark; k++) {
    if (Marked((*d->mark)[k])) {
      uVPAData::EraseMark(k);
      uVPAData::c.DataChg = uAuxF::Yes;
    }
  }
  uExtFeat::DropAiNotes();
  if (have) {
    for (size_t a = 0; a < Items.size();) {                // one marker and one note for each object
      size_t b = a;
      Item i = Items[a];
      for (b = a + 1; b < Items.size() && Items[b].kind == i.kind && Items[b].id == i.id; b++) {
        const Item& q = Items[b];
        if (!q.mark.empty() && (i.mark.empty() || (q.task && !i.task))) {
          i.mark = q.mark;
          i.task = q.task;
        }
        i.note += (i.note.empty() || q.note.empty() ? "" : " / ") + q.note;
      }
      a = b;
      const uVPAData::SRec* s = i.kind == 1 ? OwnShip(d, i.id) : nullptr;
      if (i.kind == 1 ? s == nullptr : OwnPlanet(d, i.id) == nullptr) {
        continue;
      }
      if (!i.mark.empty()) {
        SetMarker(i, i.kind == 1 ? s->x : d->xyplan[i.id][1], i.kind == 1 ? s->y : d->xyplan[i.id][2]);
        uVPAData::c.DataChg = uAuxF::Yes;
      }
      const std::string n = !i.note.empty() ? i.note : i.mark;
      if (!n.empty()) {
        uExtFeat::SetAiNote((i16)(i.id | (i.kind == 1 ? uVPAData::LockS : uVPAData::LockP)), n);
      }
    }
  }
  turn = uVPAData::c.today;
  print = have ? Print : 0;
  State(turn, print, true);
}

// ---------------------------------------------------------------- orders
static i16 MissionNo(const std::string& s, i16 ship) {
  i32 n;
  if (Int(s, n)) {
    return n >= 0 && n < 900 ? (i16)n : -1;
  }
  const std::string w = Low(s);
  if (w == "none") {
    return 0;
  }
  for (i16 i = 1; i <= 15; i++) {
    if (i != 9 && Low(Str(rt::sv(uVPAData::c.Missions[i]))) == w) {
      return i;
    }
  }
  const i16 r = uVPAData::c.Race[uVPAData::RealShipOwner(ship)];
  if (r >= 1 && r <= 13 && Low(Str(rt::sv(uVPAData::c.SpecMisn[r]))) == w) {
    return 9;
  }
  for (const uVPAData::MITmisn* m = uVPAData::c.MIT; m != nullptr; m = m->next) {
    if (Low(Trim(Str(rt::sv(m->name)))) == w) {
      return m->mission;
    }
  }
  return -1;
}
std::string MissionText(i16 m, i16 ship) {
  if (m == 0) {
    return "none";
  }
  if (m > 0 && m <= 15) {
    return Str(m == 9 ? rt::sv(uVPAData::c.SpecMisn[uVPAData::c.Race[uVPAData::RealShipOwner(ship)]]) : rt::sv(uVPAData::c.Missions[m]));
  }
  for (const uVPAData::MITmisn* p = uVPAData::c.MIT; p != nullptr; p = p->next) {
    if (p->mission == m) {
      return Trim(Str(rt::sv(p->name)));
    }
  }
  return "Mission " + std::to_string(m);
}
static std::string Code(const uVPAData::fcstr& f) {
  return {(char)f[1], (char)f[2], (char)f[3]};
}
static Bool Is(const std::string& k, std::initializer_list<const char*> l) {
  return std::any_of(l.begin(), l.end(), [&](const char* s) { return k == s; });
}

// one order; err = why not.  Empty text = that is so already
static std::string ShipOrder(uVPAData::SRec& s, const Order& o, i16 id, std::string& err) {
  i32 a = 0, b = 0;
  const std::string& k = o.key;
  const Bool nu900 = s.mission >= 900;
  if (Is(k, {"ziel", "dest", "waypoint"})) {
    if (!Two(o.val, a, b) || a < 1 || b < 1 || a > 9999 || b > 9999) {
      err = "waypoint not understood";
      return "";
    }
    i32 x, y;
    if (Two(o.old, x, y) && (x != s.x + s.wx || y != s.y + s.wy)) {
      err = "course changed since";
      return "";
    }
    if (a == s.x + s.wx && b == s.y + s.wy) {
      return "";
    }
    s.wx = (i16)(a - s.x);
    s.wy = (i16)(b - s.y);
    for (i16 p = 1; p <= uVPAData::NUM_PLANETS; p++) {
      const auto& q = uVPAData::c.TEnd->data->xyplan[p];
      if (q[1] == a && q[2] == b) {
        rt::PStr<20> n;
        rt::sassign(n, rt::sv((*uVPAData::v.PlanName)[p]));
        return "to " + Trim(Str(rt::sv(n)));
      }
    }
    return "to (" + std::to_string(a) + "," + std::to_string(b) + ")";
  }
  if (k == "fcode") {
    if (o.val.size() != 3 || std::any_of(o.val.begin(), o.val.end(), [](char c) { return c < 33 || c > 126; })) {
      err = "FCode not understood";
      return "";
    }
    if (!o.old.empty() && o.old != Code(s.fcode)) {
      err = "FCode changed since";
      return "";
    }
    if (o.val == Code(s.fcode)) {
      return "";
    }
    for (int i = 1; i <= 3; i++) {
      s.fcode[i] = (Char)o.val[i - 1];
    }
    return "FCode " + o.val;
  }
  if (k == "mission" || k == "misn") {
    const size_t c = o.val.find(',');
    const i16 m = MissionNo(Trim(o.val.substr(0, c)), id), cur = s.mission % 900;
    if (m < 0 || (c != std::string::npos && !Int(Trim(o.val.substr(c + 1)), b)) || b < 0 || b > uVPAData::NUM_SHIPS || ((m == 7 || m == 8) && b == 0)) {
      err = "mission not understood";
      return "";
    }
    if (!o.old.empty() && MissionNo(Trim(o.old.substr(0, o.old.find(','))), id) != cur) {
      err = "mission changed since";
      return "";
    }
    if (nu900) {
      err = "unloads MC now";
      return "";
    }
    if (m == cur && (m != 7 || s.tow_ship == b) && (m != 8 || s.intr_ship == b)) {
      return "";
    }
    if (b > 0 && (m == 7 || m == 8 || m == 21) && rt::nn(rt::nn(uVPAData::v.TTurn)->data)->ship[b] != nullptr && uMessages::AssumedShip(*uVPAData::v.TTurn->data->ship[b])) {
      err = "ship " + std::to_string(b) + " is not in sight";
      return "";
    }
    s.mission = m;
    s.tow_ship = m == 7 ? (i16)b : 0;
    s.intr_ship = m == 8 || m > 15 ? (i16)b : 0;
    return MissionText(m, id) + (b > 0 ? " " + std::to_string(b) : "");
  }
  if (!Int(o.val, a) || a < 0) {
    err = o.key + " not understood";
    return "";
  }
  const Bool chk = Int(o.old, b);
  const auto set = [&](i16& f, const char* name, i32 top, Bool diff) -> std::string {
    if (chk && b != f) {
      err = std::string(name) + " changed since";
      return "";
    }
    if (a > top) {
      err = std::string(name) + " " + o.val + ": too much";
      return "";
    }
    const i32 n = a - f;
    f = (i16)a;
    return n == 0 ? "" : diff ? std::string(name) + (n > 0 ? " +" : " ") + std::to_string(n) : std::string(name) + " " + std::to_string(a);
  };
  if (k == "warp") return set(s.warp, "warp", 9, false);
  if (k == "enemy") return set(s.enemy, "enemy", uVPAData::NUM_RACES, false);
  const auto& h = uVPAData::v.Hulls[s.hull >= 1 && s.hull <= uVPAData::NUM_HULLS ? s.hull : 1];
  if (Is(k, {"neutronium", "fuel"})) return set(s.fuel, "Ne", h.fuel, true);
  if (k == "tritanium") return set(s.T, "Tr", h.cargo, true);
  if (k == "duranium") return set(s.D, "Du", h.cargo, true);
  if (k == "molybdenum") return set(s.M, "Mo", h.cargo, true);
  if (k == "supplies") return set(s.Sup, "Sup", h.cargo, true);
  if (k == "clans") return set(s.colonists, "clans", h.cargo, true);
  if (Is(k, {"mc", "megacredits"})) return set(s.credits, "MC", 10000, true);
  if (Is(k, {"torpedoes", "torps", "fighters"})) return set(s.TFnum, s.bays > 0 ? "fighters" : "torps", h.cargo, true);
  err = o.key + " not known";
  return "";
}

static std::string PlanetOrder(uVPAData::PRec& p, uVPAData::BRec* base, const Order& o, std::string& err) {
  i32 a = 0, b = 0;
  const std::string& k = o.key;
  if (k == "fcode") {
    if (o.val.size() != 3) {
      err = "FCode not understood";
      return "";
    }
    if (!o.old.empty() && o.old != Code(p.fcode)) {
      err = "FCode changed since";
      return "";
    }
    if (o.val == Code(p.fcode)) {
      return "";
    }
    for (int i = 1; i <= 3; i++) {
      p.fcode[i] = (Char)o.val[i - 1];
    }
    return "FCode " + o.val;
  }
  if (!Int(o.val, a) || a < 0) {
    err = o.key + " not understood";
    return "";
  }
  const Bool chk = Int(o.old, b);
  const auto set = [&](i16& f, const char* name, i32 top, Bool grow) -> std::string {
    if (chk && b != f) {
      err = std::string(name) + " changed since";
      return "";
    }
    if (a > top) {
      err = std::string(name) + " " + o.val + ": only " + std::to_string(top) + " possible";
      return "";
    }
    if (grow && a <= f) {
      return "";                                           // there are as many already
    }
    const i32 n = a - f;
    f = (i16)a;
    return n == 0 ? "" : grow ? std::string(name) + " +" + std::to_string(n) : std::string(name) + " " + std::to_string(a) + "%";
  };
  if (Is(k, {"mines", "minen"})) return set(p.mines, "mines", uVPAData::MaxPlanetStruct(&p, 200), true);
  if (Is(k, {"factories", "fabriken"})) return set(p.factories, "factories", uVPAData::MaxPlanetStruct(&p, 100), true);
  if (Is(k, {"defense", "defence", "verteidigung"})) return set(p.defense, "defense", uVPAData::MaxPlanetStruct(&p, 50), true);
  if (Is(k, {"nativetax"})) return set(p.Ntax, "native tax", 100, false);
  if (Is(k, {"colonisttax"})) return set(p.Ctax, "colonist tax", 100, false);
  if (k == "starbase") {
    if (base != nullptr || p.build == 1 || a != 1) {
      return "";
    }
    p.build = 1;
    return "build a starbase";
  }
  err = o.key + " not known";
  return "";
}

std::vector<Row> Propose(uVPAData::TurnData* s, uVPAData::TurnData* e) {
  std::vector<Row> v;
  for (size_t a = 0; a < Items.size();) {
    const u8 kind = Items[a].kind;
    const i16 id = Items[a].id;
    std::string txt, bad, why;
    Bool any = false;
    const Bool own = kind == 1 ? OwnShip(s, id) != nullptr : OwnPlanet(s, id) != nullptr;
    for (; a < Items.size() && Items[a].kind == kind && Items[a].id == id; a++) {
      for (const Order& o : Items[a].orders) {
        any = true;
        if (!own) {
          continue;
        }
        std::string err;
        const std::string t = kind == 1 ? ShipOrder(*e->ship[id], o, id, err) : PlanetOrder(*e->planet[id], e->base[id], o, err);
        if (!t.empty()) {
          txt += (txt.empty() ? "" : ", ") + t;
        }
        if (!err.empty()) {
          bad += (bad.empty() ? "" : ", ") + err;
        }
      }
      if (!Items[a].why.empty()) {
        why += (why.empty() ? "" : " ") + Items[a].why;
      }
    }
    if (!any) {
      continue;                                            // only a hint: marker and note
    }
    if (!own) {
      v.push_back({kind, id, false, "not yours (any more)"});
    } else if (!bad.empty()) {                             // all or nothing: half an advice is a wrong one
      if (kind == 1) {
        *e->ship[id] = *s->ship[id];
      } else {
        *e->planet[id] = *s->planet[id];
      }
      v.push_back({kind, id, false, "does not fit: " + bad});
    } else if (txt.empty()) {
      v.push_back({kind, id, false, "is so already"});
    } else {
      v.push_back({kind, id, true, txt + (why.empty() ? "" : " - " + why)});
    }
  }
  return v;
}
}}
