// GodPlanet - VPA64 in the browser: the functions of GodPlanetCore for JavaScript.  One module runs one program; there is no second thread:
// where the program waits (host::sleep) it gives the time back to the browser (Asyncify).
// (C) 2026 GodPlanet project. MPL 2.0.
#include "gp_screen.h"
#include "gp_os.h"
#include "gp_version.h"
#include <emscripten.h>
#include <cstring>
#undef W
#undef H
namespace GodPlanet { namespace vpa { void reset_all(); void run_all(); void fini_all(); } }
namespace GodPlanet { namespace rt { extern void (*webdone)(int); } }
namespace G = GodPlanet;
static bool run; static int code; static std::vector<uint32_t> last; static uint32_t seen; static std::string text, args[256];
#define X extern "C" EMSCRIPTEN_KEEPALIVE
// args = one per line
X int gp_start(const char* a, const char* cwd, const char* exe, int width, int scale) {
  int n = 0; for (const char* p = a; *p && n < 256;) { const char* e = strchr(p, '\n'); if (!e) e = p + strlen(p); args[n++] = std::string(p, e - p); p = *e ? e + 1 : e; }
  G::rt::cwd = cwd; G::rt::exedir = exe; G::rt::exename = "VPA64.EXE"; G::scr::setscale(scale); G::scr::setwidth(width); G::host::begin();
  G::rt::outhook = G::host::out; G::rt::inhook = G::host::inkey; G::rt::sleephook = G::host::sleep; run = true;
  G::rt::webdone = [](int c) { code = c; G::scr::gopen = false; run = false; EM_ASM({ throw 'unwind'; }); };   // never comes back
  G::rt::runprog(G::vpa::reset_all, G::vpa::run_all, G::vpa::fini_all, args, n); return code; }
X int gp_running() { return run; } X int gp_code() { return code; } X const char* gp_version() { return GP_VERSION; }
X int gp_graphics() { return G::scr::gopen; } X int gp_w() { return G::scr::W; } X int gp_h() { return G::scr::H; } X int gp_tone() { return G::host::tone(); }
X const char* gp_output() { text = G::host::take(); return text.c_str(); } X int gp_output_len() { return (int)text.size(); }
X void gp_key(int k) { G::host::key(k); } X void gp_vkey(int k, int d) { G::host::vkey(k, d); } X void gp_mods(int m) { G::host::mods(m); } X void gp_mouse(int x, int y, int b) { G::host::mouse(x, y, b); } X void gp_wheel(int d) { G::host::wheel(d); }
X int gp_warp() { int x, y; return G::host::warp(x, y) ? y << 16 | x : -1; } X void gp_stop() { G::host::stop(); }
// a new picture (RGBA) or nullptr
X const uint32_t* gp_frame() { using namespace G::scr; if (!gopen || lockdepth > 0 || serial == seen) return nullptr; seen = serial; const size_t n = hi.size(); last.resize(n); uint32_t p[16];
  auto sw = [](uint32_t c) { return 0xFF000000u | (c & 255) << 16 | (c & 0xFF00) | (c >> 16 & 255); }; for (int i = 0; i < 16; i++) p[i] = sw(pal(i));
  for (size_t i = 0; i < n; i++) { const uint32_t c = ov[i]; last[i] = c && c >> 24 == hi[i] ? sw(c) : p[hi[i] & 15]; } return last.data(); }
