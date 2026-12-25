// GodPlanet - runs the translated VPA without a window and saves pictures.  vpa_script DIR EXEDIR SCALE "vpa args" action...
// actions: key:N  text:S  click:X,Y  rclick:X,Y  move:X,Y  wait:MS  shot:FILE (640x480 ppm)  hshot:FILE (large ppm)  mods:N  quit
#include "gp_screen.h"
#include "gp_os.h"
#include <thread>
#include <atomic>
#include <cstdio>
#include <chrono>
using namespace GodPlanet;
namespace GodPlanet { namespace vpa { void reset_all(); void run_all(); void fini_all(); } }
#ifdef COVER
extern "C" void __gcov_dump();
#endif
static std::atomic<bool> done; static int code;
static void ppm(const char* f, const u8* p, int w, int h) { FILE* o = fopen(f, "wb"); fprintf(o, "P6 %d %d 255\n", w, h); std::string b; for (int i = 0; i < w * h; i++) { u32 c = scr::pal(p[i] & 15); b += (char)(c >> 16); b += (char)(c >> 8); b += (char)c; } fwrite(b.data(), 1, b.size(), o); fclose(o); }
static void hppm(const char* f) { FILE* o = fopen(f, "wb"); fprintf(o, "P6 %d %d 255\n", scr::W, scr::H); std::string b; for (size_t i = 0; i < scr::hi.size(); i++) { u32 c = scr::rgb(i); b += (char)(c >> 16); b += (char)(c >> 8); b += (char)c; } fwrite(b.data(), 1, b.size(), o); fclose(o); }   // large picture
static void ms(int n) { std::this_thread::sleep_for(std::chrono::milliseconds(n)); }
static int quiet() { const char* e = getenv("QUIET"); return e ? atoi(e) : 25; }   // x 10 ms without a change of the picture
static void idle(int n) { static int Q = quiet(); u32 s = scr::serial; int q = 0; for (int i = 0; i < n / 10 && q < Q; i++) { ms(10); if (scr::serial == s) q++; else q = 0, s = scr::serial; } }
int main(int c, char** v) {
  static std::string a[32]; int n = 0; char d[4096]; realpath(v[1], d); rt::cwd = d; realpath(v[2], d); rt::exedir = d; rt::exename = "VPA64.EXE"; scr::setscale(atoi(v[3])); scr::setwidth(getenv("WIDTH") ? atoi(getenv("WIDTH")) : 854); std::string t = v[4]; size_t i = 0; while (i < t.size()) { size_t j = t.find(' ', i); if (j == std::string::npos) j = t.size(); if (j > i) a[n++] = t.substr(i, j - i); i = j + 1; }
  host::begin(); rt::outhook = host::out; rt::inhook = host::inkey; rt::sleephook = host::sleep;
  std::thread th([&] { code = rt::runprog(vpa::reset_all, vpa::run_all, vpa::fini_all, a, n); done = true; });
  for (int k = 0; k < 600 && !scr::gopen && !done; k++) ms(50); idle(6000);
  for (int k = 5; k < c && !done; k++) { std::string s = v[k], q = s.substr(s.find(':') + 1); int x = atoi(q.c_str()), y = q.find(',') == std::string::npos ? 0 : atoi(q.c_str() + q.find(',') + 1);
    if (s.substr(0, 4) == "ckey") { host::vkey(x + 64, true); host::mods(4); host::key(x); ms(150); host::vkey(x + 64, false); host::mods(0); idle(3000); } else if (s[0] == 'k') { host::key(x); idle(3000); } else if (s[0] == 't') { for (char z : q) host::key((u8)z); idle(3000); } else if (s[0] == 'c' || s[0] == 'r') { int b = s[0] == 'c' ? 1 : 2; { int ox, oy; host::warp(ox, oy); } host::mouse(x, y, 0); ms(80); host::mouse(x, y, b); host::mouse(x, y, 0); idle(3000); } else if (s.substr(0, 3) == "mov") { host::mouse(x, y, 0); idle(1000); } else if (s[0] == 'w') ms(x); else if (s[0] == 'm') host::mods(x);
    else if (s[0] == 's') { std::lock_guard<std::recursive_mutex> g(scr::mx); ppm(q.c_str(), scr::low(), scr::LW, 480); } else if (s[0] == 'h') { std::lock_guard<std::recursive_mutex> g(scr::mx); hppm(q.c_str()); } else if (s[0] == 'q') { host::stop(); } }
  for (int k = 0; k < 40 && !done; k++) ms(50); if (!done) { host::stop(); for (int k = 0; k < 200 && !done; k++) ms(50); } std::string o = host::take(); fwrite(o.data(), 1, o.size(), stdout); printf("\n[exit %d%s]\n", code, done ? "" : " HANGING"); fflush(stdout);
#ifdef COVER
  __gcov_dump();
#endif
  _Exit(done ? code : 99); }
