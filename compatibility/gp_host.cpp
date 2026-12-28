// GodPlanet - unit GPHost: queues between the program's thread and the window. (C) 2026 GodPlanet project. MPL 2.0.
#include "GPHost.h"
#include "gp_screen.h"
#include "gp_os.h"
#include <deque>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif
#include <chrono>
#include <thread>
#include <atomic>
namespace GodPlanet {
struct Ev { int x, y, b, w; };
static std::mutex qm; static std::deque<int> keys; static std::deque<Ev> mice; static std::atomic<int> modbits, tonehz, wx{-1}, wy{-1}, stopping; static std::string outbuf;
namespace host {
std::atomic<bool> down[256]; void vkey(int k, bool d) { if (k >= 0 && k < 256) down[k] = d; }
void begin() { std::lock_guard<std::mutex> g(qm); keys.clear(); mice.clear(); outbuf.clear(); modbits = tonehz = stopping = 0; wx = wy = -1; for (auto& q : down) q = false; }
void key(int k) { std::lock_guard<std::mutex> g(qm); if (keys.size() < 256) keys.push_back(k); }
void mouse(int x, int y, int b) { std::lock_guard<std::mutex> g(qm); if (!mice.empty() && mice.back().w == 0 && mice.back().b == b && mice.size() > 1) { mice.back().x = x; mice.back().y = y; } else mice.push_back({x, y, b, 0}); }
void wheel(int d) { std::lock_guard<std::mutex> g(qm); mice.push_back({0, 0, 0, d}); } void mods(int m) { modbits = m; }
bool warp(int& x, int& y) { std::lock_guard<std::mutex> g(qm); x = wx; y = wy; wx = wy = -1; return x >= 0; } int tone() { return tonehz; } void stop() { stopping = 1; }
void out(const char* p, size_t n) { std::lock_guard<std::mutex> g(qm); outbuf.append(p, n); } std::string take() { std::lock_guard<std::mutex> g(qm); std::string s; s.swap(outbuf); return s; }
static void chk() { if (stopping == 1) { stopping = 2; rt::halt(0); } }
#ifdef __EMSCRIPTEN__   // no second thread in the browser: waiting gives the time back to the page
void sleep(double ms) { chk(); emscripten_sleep((unsigned)std::max(0.0, ms)); chk(); }
#else
void sleep(double ms) { auto e = std::chrono::steady_clock::now() + std::chrono::duration<double, std::milli>(ms); do { chk(); auto l = e - std::chrono::steady_clock::now(); if (l <= l.zero()) break; std::this_thread::sleep_for(std::min<std::chrono::duration<double, std::milli>>(l, std::chrono::milliseconds(20))); } while (stopping != 2); }
#endif
int inkey() { // console input: a line is typed with echo
  static std::string line; static size_t at; if (at < line.size()) return (u8)line[at++]; line.clear(); at = 0; for (;;) { int k = uGPHost::HostKey(); if (k < 0) { sleep(5); if (stopping == 2) return -1; continue; } if (k == 13) { out("\r\n", 2); line += '\r'; break; } if (k == 8) { if (line.size()) { line.pop_back(); out("\b \b", 3); } } else if (k >= 32 && k < 256) { char c = (char)k; line += c; out(&c, 1); } } return (u8)line[at++]; }
}
namespace uGPHost { using namespace host;
i32 HostKey() { chk(); if (stopping == 2) return 27; std::lock_guard<std::mutex> g(qm); if (keys.empty()) return -1; int k = keys.front(); keys.pop_front(); return k; }
Bool HostMouse(i32& x, i32& y, i32& b, i32& w) { std::lock_guard<std::mutex> g(qm); if (mice.empty()) return false; Ev e = mice.front(); mice.pop_front(); x = e.x - scr::PX; y = e.y; b = e.b; w = e.w; return true; }
u8 HostMods() { return (u8)modbits; } void HostWarp(i32 x, i32 y) { std::lock_guard<std::mutex> g(qm); wx = x + scr::PX; wy = y; } Bool HostGraph() { return scr::gopen; } void HostPresent() { scr::serial++; }
void HostLock(i32 n) { std::lock_guard<std::recursive_mutex> g(scr::mx); scr::lockdepth += n; } void HostTone(i32 h) { tonehz = h; } void HostSleep(double ms) { host::sleep(ms); }
i64 HostMs() { return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
void init_() {} void fini_() {} void reset_() {} }
}
#ifdef GODPLANET_VPA
#include "VPA2.h"
#include "Mouse.h"
namespace GodPlanet { namespace scr { void pagemoved(int dx) { uMouse::v.MouseX += dx; } } }
// external 'user32' GetAsyncKeyState in vpa2.pas (Ctrl+J / Ctrl+Enter, Ctrl+H / Backspace)
namespace GodPlanet { namespace uVPA2 { i16 SecAsyncKey(i32 vk) { return vk >= 0 && vk < 256 && host::down[vk] ? (i16)0x8000 : 0; } } }
#endif
