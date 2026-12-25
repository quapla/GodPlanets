#pragma once
#include "rt.h"
#include <vector>
#include <mutex>
namespace GodPlanet { namespace scr { extern int S, W, H, LW, PX; extern bool onpage; extern i16 MX0, SMX, SRX, SCX; constexpr int PANEL = 274; void setwidth(int lw); void page(bool on, int w = 640); extern std::vector<u8> hi; extern std::vector<u32> ov; u32 rgb(size_t i); extern u32 serial; extern std::recursive_mutex mx; extern bool gopen; extern int lockdepth; void setscale(int s); const u8* low(); u32 pal(int i); }
namespace host { void begin(); void key(int k); void mouse(int x, int y, int b); void wheel(int d); void mods(int m); void vkey(int vk, bool down); bool warp(int& x, int& y); int tone(); void stop(); void out(const char* p, size_t n); std::string take(); int inkey(); void sleep(double ms); } }
