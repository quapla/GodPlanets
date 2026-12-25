// GodPlanets - see gp_pics.h. MPL 2.0.
// File: "GPPIC1\0\0", i32 count, then per picture i32 id, u16 w, u16 h, u8 channels (2 = gray+alpha, 4 = RGBA), u8 flags (1 = bow on the right), u16 0, i32 offset.
#include "gp_pics.h"
#include "gp_screen.h"
#include <cmath>
#include <cstring>
#include <map>
#include <vector>
namespace GodPlanet { namespace scr { void putpicture(int x, int y, void* image, int mode, const u32* argb); }
namespace pics {
struct Pic { int w, h, ch, flags, ofs; }; static std::map<int, Pic> L; static std::vector<u8> D; static int state;   // 0 not read, 1 read, 2 missing
bool ready() { return state != 0; }
void load(const u8* d, size_t n) { state = 2; L.clear(); D.assign(d, d + n); if (n < 13 || memcmp(d, "GPPIC1", 7)) return;
  auto w16 = [](size_t o) { return D[o] | D[o + 1] << 8; }; auto w32 = [&](size_t o) { return w16(o) | w16(o + 2) << 16; }; int m = w32(8);
  for (int i = 0; i < m; i++) { size_t o = 12 + 16 * (size_t)i; if (o + 16 > D.size()) break; Pic p{w16(o + 4), w16(o + 6), D[o + 8], D[o + 9], w32(o + 12)}; if (p.w > 0 && p.h > 0 && p.ofs >= 0 && (size_t)p.ofs + (size_t)p.w * p.h * p.ch <= D.size()) L[w32(o)] = p; }
  if (!L.empty()) state = 1; }
// picture number of RESOURCE.PLN for the hulls 1..105 of the standard ship list
static const u8 HP[105] = {9,10,13,14,16,18,6,29,7,20,11,15,17,12,31,32,19,33,11,5,45,46,47,49,50,55,54,58,60,59,57,56,61,66,68,62,63,65,64,67,69,72,73,74,74,76,77,78,47,79,86,84,84,85,87,88,89,90,97,98,99,100,101,102,104,104,103,105,106,107,108,109,110,112,113,114,86,117,118,122,120,119,121,123,124,128,129,131,132,133,134,135,136,137,140,141,142,143,144,146,148,147,149,33,33};
int fight_hull[2], fight_nu[2];
int planet(int pic) { static const u8 P[14] = {1,2,3,4,24,25,26,27,28,39,40,41,42,43}; if (state != 1) return 0; if (pic == 0 && L.count(-200)) return -200; for (int p : P) if (p == pic) return -pic; return -P[(pic & 255) % 14]; }
int find(int nu, int hull, int pic) {
  if (state != 1) return 0; auto has = [](int n) { return L.count(n) > 0; };
  if (has(-pic)) return -pic;                                   // planets, explosion
  if (nu > 0) { if (has(nu)) return nu; int b = nu % 1000; if (nu > 1000 && b > 0 && has(b)) return b; }
  else if (hull >= 1 && hull <= 105 && HP[hull - 1] == pic) return hull;
  for (int i = 0; i < 105; i++) if (HP[i] == pic) return i + 1;
  static const u8 more[][2] = {{8,80},{23,79},{30,9},{34,22},{48,14},{71,71},{80,44},{81,31},{82,64},{92,91},{96,62},{111,71},{125,95},{130,60},{145,91},{75,71}};   // ships of RESOURCE.PLN outside the standard list
  for (auto& m : more) if (m[0] == pic) return m[1];
  return 71; }
struct Hi { std::vector<u32> f, c; int s = 0; }; static std::map<const void*, Hi> K;
// triangle filter, premultiplied; out = w x h of r,g,b,a
static std::vector<float> scaled(const Pic& p, int w, int h, bool flip) {
  auto axis = [](int n, int m) { std::vector<std::vector<std::pair<int, float>>> A(m); double r = (double)n / m, s = std::max(1.0, r); for (int i = 0; i < m; i++) { double c = (i + 0.5) * r - 0.5, sum = 0; for (int j = (int)std::ceil(c - s); j <= (int)std::floor(c + s); j++) { double q = 1 - std::fabs(j - c) / s; if (q > 0 && j >= 0 && j < n) { A[i].push_back({j, (float)q}); sum += q; } } for (auto& a : A[i]) a.second /= sum; } return A; };
  auto X = axis(p.w, w), Y = axis(p.h, h); std::vector<float> t((size_t)w * p.h * 4), o((size_t)w * h * 4); const u8* s = &D[p.ofs];
  for (int y = 0; y < p.h; y++) for (int x = 0; x < w; x++) { float* q = &t[((size_t)y * w + x) * 4]; for (auto& a : X[x]) { const u8* c = s + ((size_t)y * p.w + (flip ? p.w - 1 - a.first : a.first)) * p.ch; float al = c[p.ch - 1] / 255.0f, k = al * a.second; q[0] += c[0] * k; q[1] += (p.ch == 4 ? c[1] : c[0]) * k; q[2] += (p.ch == 4 ? c[2] : c[0]) * k; q[3] += k; } }
  for (int y = 0; y < h; y++) for (auto& a : Y[y]) for (int i = 0; i < w * 4; i++) o[(size_t)y * w * 4 + i] += t[(size_t)a.first * w * 4 + i] * a.second;
  return o; }
static const int G5[5] = {36, 84, 132, 180, 236};
void grays(u8* pal, int base) { for (int i = 0; i < 5; i++) for (int k = 0; k < 3; k++) pal[(base + 1 + i) * 3 + k] = G5[i] / 4; }
static u8 five(float r, float g, float b) { int v = (int)(0.3f * r + 0.59f * g + 0.11f * b), n = 0; for (int i = 1; i < 5; i++) if (std::abs(G5[i] - v) < std::abs(G5[n] - v)) n = i; return n + 1; }
bool draw(int n, Size z, bool faceRight, int base, u8* fb, const void* key) {
  auto it = L.find(n); if (it == L.end()) return false; const Pic& p = it->second; bool ship = n > 0;
  // 400 dots of the source are the largest ships; a power below 1 keeps small ones readable
  double big = std::max(p.w, p.h * 102 / 92), W = 102 * (ship ? std::pow(std::min(big / 400.0, 1.0), z == Fight ? 0.55 : 0.2) : p.w / 400.0); double k = W / big;
  int w = std::max(8, std::min(102, (int)std::lround(p.w * k))), h = std::max(5, std::min(92, (int)std::lround(p.h * k))), S = scr::S, x0 = (104 - w) / 2, y0 = (93 - h) / 2;
  bool flip = ship && z == Fight && faceRight != ((p.flags & 1) != 0); memset(fb, 0, 104 * 104);
  auto a = scaled(p, w, h, flip); for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { float* q = &a[((size_t)y * w + x) * 4]; if (q[3] > 0.35f) fb[(y0 + y) * 104 + x0 + x] = base + five(q[0], q[1], q[2]); }
  Hi& H = K[key]; H.s = S; H.c.clear(); H.f.assign((size_t)104 * 104 * S * S, 0); auto b = S == 1 ? a : scaled(p, w * S, h * S, flip);
  for (int y = 0; y < h * S; y++) for (int x = 0; x < w * S; x++) { float* q = &b[((size_t)y * w * S + x) * 4]; if (q[3] < 0.06f) continue; auto c = [](float v) { return (u32)std::min(255.0f, std::max(0.0f, v + 0.5f)); }; H.f[(size_t)(y0 * S + y) * 104 * S + x0 * S + x] = (u32)(base + five(q[0], q[1], q[2])) << 24 | c(q[0]) << 16 | c(q[1]) << 8 | c(q[2]); }
  return true; }
void crop(const void* key, int x1, int y1, int x2, int y2) { Hi& H = K[key]; int S = H.s, w = x2 - x1 + 1, h = y2 - y1 + 1; H.c.assign((size_t)w * h * S * S, 0); for (int y = 0; y < h * S; y++) for (int x = 0; x < w * S; x++) { int a = x1 * S + x, b = y1 * S + y; if (a >= 0 && b >= 0 && a < 104 * S && b < 104 * S) H.c[(size_t)y * w * S + x] = H.f[(size_t)b * 104 * S + a]; } }
void drop(const void* key) { K.erase(key); }
bool put(int x, int y, const void* key, void* image, int mode) { auto i = K.find(key); if (i == K.end() || i->second.c.empty() || i->second.s != scr::S) return false; i32* h = (i32*)image; if ((size_t)h[0] * h[1] * scr::S * scr::S != i->second.c.size()) return false; scr::putpicture(x, y, image, mode, i->second.c.data()); return true; }
} }
