// GodPlanet - graphics layer. (C) 2026 GodPlanet project. MPL 2.0.
// Two pictures are kept: the 640x480 one, drawn by the translated Graph unit of Free Pascal exactly as the original
// (GetPixel, comparisons with the original), and one of S times that size, in which every line, circle and letter is
// drawn again in full resolution. ov holds pictures in full colour (gp_pics): colour index << 24 | RGB, shown as long as the
// dot of hi below has that index; so everything drawn over a picture hides it, and drawn twice with XOR it is back.
#include "ptcgraph.h"
#include "fpgraph/fpgraph.h"
#include "gp_screen.h"
#include <vector>
#include <algorithm>
#include <mutex>
namespace GodPlanet {
using namespace rt; namespace F = ufpgraph;
namespace scr { void pagemoved(int dx);
int S = 1, W = 640, H = 480, LW = 640, PX = 0; bool onpage; i16 MX0 = 496, SMX = 479, SRX = 639, SCX = 240; std::vector<u8> hi; std::vector<u32> ov; u32 serial = 1; std::recursive_mutex mx; bool gopen = false; int lockdepth = 0;
void setscale(int s) { S = s < 1 ? 1 : s > 4 ? 4 : s; W = LW * S; H = 480 * S; hi.assign((size_t)W * H, 0); ov.assign((size_t)W * H, 0); }
// lw dots wide (640 or more, 480 high): the panel on the right has a fixed width, the map gets the rest
void page(bool on, int w = 640);
void setwidth(int lw) { LW = std::min(std::max(lw, 640), 1720) & ~1; setscale(S); if (!gopen) page(false); }
// on = full page: w columns in the middle of the screen (after ClearDevice the old 640), everything outside is cleared; off = map and panel
void page(bool on, int w) { int o = PX; w = std::min(std::max(w, 640), LW); PX = on ? (LW - w) / 2 : 0; SRX = on ? w - 1 : LW - 1; SMX = on ? 479 : LW - PANEL - 1; MX0 = SMX + 17; SCX = (SMX + 1) / 2; onpage = on; if (gopen) F::SetViewPort(PX, 0, PX + SRX, 479, true); pagemoved(o - PX); }
const u8* low() { return (const u8*)&F::v.Screen; } u32 pal(int i) { return F::v.PalRGB[i]; }
u32 rgb(size_t i) { u32 o = ov[i]; return o && o >> 24 == hi[i] ? o & 0xFFFFFF : pal(hi[i] & 15); }
}
using namespace scr;
struct Op { std::lock_guard<std::recursive_mutex> g; Op() : g(mx) {} ~Op() { serial++; } };
struct Vp { int x0, y0, x1, y1, ox, oy; }; // clip rectangle in the large picture, origin in dots
static Vp vp() { F::ViewPortType v; F::GetViewSettings(v); Vp r; r.ox = v.x1; r.oy = v.y1; if (v.Clip) { r.x0 = v.x1 * S; r.y0 = v.y1 * S; r.x1 = (v.x2 + 1) * S; r.y1 = (v.y2 + 1) * S; } else { r.x0 = r.y0 = 0; r.x1 = W; r.y1 = H; } r.x0 = std::max(r.x0, 0); r.y0 = std::max(r.y0, 0); r.x1 = std::min(r.x1, W); r.y1 = std::min(r.y1, H); return r; }
static int wm; static int wmode() { return wm; }
static inline void px(u8& d, u8 c, int m) { switch (m) { case 1: d ^= c; break; case 2: d |= c; break; case 3: d &= c; break; case 4: d = c ^ 15; break; default: d = c; } }
static inline void dot(size_t i, u8 c, int m) { px(hi[i], c, m); if (m == 0 || m == 4) ov[i] = 0; }
static void span(const Vp& v, int xa, int xb, int y, u8 c, int m) { if (y < v.y0 || y >= v.y1) return; xa = std::max(xa, v.x0); xb = std::min(xb, v.x1); u8* p = &hi[(size_t)y * W]; if (m == 0) { if (xb > xa) { memset(p + xa, c, xb - xa); memset(&ov[(size_t)y * W + xa], 0, (size_t)(xb - xa) * 4); } } else for (int x = xa; x < xb; x++) px(p[x], c, m); }
static void rect(const Vp& v, int xa, int ya, int xb, int yb, u8 c, int m) { for (int y = ya; y < yb; y++) span(v, xa, xb, y, c, m); }
static u8 col() { return F::GetColor() & 15; }
static void from_low(int x1, int y1, int x2, int y2) { x1 = std::max(x1, 0); y1 = std::max(y1, 0); x2 = std::min(x2, (LW - 1)); y2 = std::min(y2, 479); const u8* L = low(); for (int y = y1; y <= y2; y++) { u8* d = &hi[(size_t)y * S * W]; for (int x = x1; x <= x2; x++) memset(d + x * S, L[y * LW + x], S); for (int k = 1; k < S; k++) if (x2 >= x1) memcpy(d + k * W + x1 * S, d + x1 * S, (x2 - x1 + 1) * S); if (x2 >= x1) for (int k = 0; k < S; k++) memset(&ov[(size_t)(y * S + k) * W + x1 * S], 0, (size_t)(x2 - x1 + 1) * S * 4); } }
static void hline(int x1, int y1, int x2, int y2) { // absolute = viewport + argument
  Vp v = vp(); F::LineSettingsType ls; F::GetLineSettings(ls); u16 pat = ls.linestyle == 0 ? 0xFFFF : ls.linestyle == 1 ? 0x3333 : ls.linestyle == 2 ? 0x1E3F : ls.linestyle == 3 ? 0x1F1F : ls.pattern; int th = ls.thickness == 3 ? 3 : 1; u8 c = col(); int m = wmode();
  x1 += v.ox; x2 += v.ox; y1 += v.oy; y2 += v.oy; int dx = std::abs(x2 - x1), dy = std::abs(y2 - y1), e = th / 2;
  if (dx == 0 || dy == 0) { int xa = std::min(x1, x2), xb = std::max(x1, x2), ya = std::min(y1, y2), yb = std::max(y1, y2);
    if (pat == 0xFFFF) { if (dx == 0) rect(v, (xa - e) * S, ya * S, (xa + e + 1) * S, (yb + 1) * S, c, m); else rect(v, xa * S, (ya - e) * S, (xb + 1) * S, (ya + e + 1) * S, c, m); }
    else if (dx == 0) { for (int y = ya; y <= yb; y++) if (pat >> (y & 15) & 1) rect(v, (xa - e) * S, y * S, (xa + e + 1) * S, (y + 1) * S, c, m); }
    else for (int x = xa; x <= xb; x++) if (pat >> (x & 15) & 1) rect(v, x * S, (ya - e) * S, (x + 1) * S, (ya + e + 1) * S, c, m);
    return; }
  bool sw = dy > dx; if (sw) { std::swap(x1, y1); std::swap(x2, y2); std::swap(dx, dy); } if (x1 > x2) { std::swap(x1, x2); std::swap(y1, y2); }
  double k = (double)(y2 - y1) / (x2 - x1), t = th * S * 0.5 * std::sqrt(1 + k * k); if (S == 1) t = th * 0.5;
  int lo = sw ? v.y0 : v.x0, hh = sw ? v.y1 : v.x1, a = std::max(x1 * S, lo), b = std::min((x2 + 1) * S, hh);
  for (int h = a; h < b; h++) { if (pat != 0xFFFF && !(pat >> ((h / S) & 15) & 1)) continue; double u = (h + 0.5) / S - 0.5 - x1; u = std::min(std::max(u, 0.0), (double)(x2 - x1)); double yc = (y1 + k * u + 0.5) * S; int ya = (int)std::floor(yc - t + 0.5), yb = (int)std::floor(yc + t + 0.5); if (yb <= ya) yb = ya + 1;
    if (!sw) { for (int y = std::max(ya, v.y0); y < std::min(yb, v.y1); y++) dot((size_t)y * W + h, c, m); } else for (int x = std::max(ya, v.x0); x < std::min(yb, v.x1); x++) dot((size_t)h * W + x, c, m); } }
static void hellipse(int x, int y, int st, int en, double rx, double ry, bool fill) {
  Vp v = vp(); F::LineSettingsType ls; F::GetLineSettings(ls); double t = (ls.thickness == 3 ? 3 : 1) * S * 0.5; u8 c = col(); int m = wmode();
  double cx = (x + v.ox + 0.5) * S, cy = (y + v.oy + 0.5) * S; rx *= S; ry *= S; double ax = rx + t, ay = ry + t, bx = rx - t, by = ry - t; bool full = en - st >= 360 || st == en; if (en < st) en += 360;
  F::FillSettingsType fs; F::GetFillSettings(fs);
  for (int h = std::max((int)std::floor(cy - ay), v.y0); h <= std::min((int)std::ceil(cy + ay), v.y1 - 1); h++) { double dy = h + 0.5 - cy, q = 1 - dy * dy / (ay * ay); if (q <= 0) continue; double ox = ax * std::sqrt(q), ix = -1; if (bx > 0 && by > 0 && std::fabs(dy) < by) ix = bx * std::sqrt(1 - dy * dy / (by * by));
    int a = (int)std::floor(cx - ox + 0.5), d = (int)std::floor(cx + ox + 0.5), b = ix < 0 ? d : (int)std::floor(cx - ix + 0.5), e = ix < 0 ? d : (int)std::floor(cx + ix + 0.5);
    if (full) { span(v, a, b, h, c, m); if (ix >= 0) { if (fill) span(v, b, e, h, fs.color & 15, 0); span(v, e, d, h, c, m); } }
    else for (int s = 0; s < 2; s++) for (int z = std::max(s ? e : a, v.x0); z < std::min(s ? d : b, v.x1); z++) { double an = std::atan2(-dy / ry, (z + 0.5 - cx) / rx) * 57.29577951308232; if (an < 0) an += 360; if ((an >= st && an <= en) || (an + 360 <= en)) dot((size_t)h * W + z, c, m); } } }
// ---- glyphs: the lit dots are collected and enlarged with rounded edges (Scale2x / Scale3x)
static bool collecting; static std::vector<u8> mask; static int mx0, my0, mx1, my1; static u8 mcol; static u8* nullp;
static void mstart() { if (mask.size() != (size_t)LW * 480) mask.assign((size_t)LW * 480, 0); collecting = true; mx0 = LW; my0 = 480; mx1 = my1 = -1; }
static void mdot(int x, int y, u8 c) { Vp v = vp(); x += v.ox; y += v.oy; if (x < 0 || y < 0 || x > (LW - 1) || y > 479 || x * S < v.x0 || y * S < v.y0 || x * S >= v.x1 || y * S >= v.y1) return; mask[y * LW + x] = 1; mcol = c; mx0 = std::min(mx0, x); mx1 = std::max(mx1, x); my0 = std::min(my0, y); my1 = std::max(my1, y); }
static std::vector<u8> up2(const std::vector<u8>& s, int w, int h) { std::vector<u8> d((size_t)w * h * 4); auto g = [&](int x, int y) { return x < 0 || y < 0 || x >= w || y >= h ? 0 : s[y * w + x]; }; for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { u8 p = g(x, y), a = g(x, y - 1), b = g(x + 1, y), c = g(x - 1, y), e = g(x, y + 1), r[4] = {p, p, p, p}; if (c == a && c != e && a != b) r[0] = a; if (a == b && a != c && b != e) r[1] = b; if (e == c && e != b && c != a) r[2] = c; if (b == e && b != a && e != c) r[3] = e; d[(2 * y) * 2 * w + 2 * x] = r[0]; d[(2 * y) * 2 * w + 2 * x + 1] = r[1]; d[(2 * y + 1) * 2 * w + 2 * x] = r[2]; d[(2 * y + 1) * 2 * w + 2 * x + 1] = r[3]; } return d; }
static std::vector<u8> up3(const std::vector<u8>& s, int w, int h) { std::vector<u8> o((size_t)w * h * 9); auto g = [&](int x, int y) { return x < 0 || y < 0 || x >= w || y >= h ? 0 : s[y * w + x]; }; for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { u8 A = g(x - 1, y - 1), B = g(x, y - 1), C = g(x + 1, y - 1), D = g(x - 1, y), E = g(x, y), Fq = g(x + 1, y), G = g(x - 1, y + 1), Hq = g(x, y + 1), I = g(x + 1, y + 1), r[9]; for (auto& q : r) q = E;
      if (B != Hq && D != Fq) { r[0] = D == B ? D : E; r[1] = (D == B && E != C) || (B == Fq && E != A) ? B : E; r[2] = B == Fq ? Fq : E; r[3] = (D == B && E != G) || (D == Hq && E != A) ? D : E; r[5] = (B == Fq && E != I) || (Hq == Fq && E != C) ? Fq : E; r[6] = D == Hq ? D : E; r[7] = (D == Hq && E != I) || (Hq == Fq && E != G) ? Hq : E; r[8] = Hq == Fq ? Fq : E; }
      for (int j = 0; j < 3; j++) for (int i = 0; i < 3; i++) o[(size_t)(3 * y + j) * 3 * w + 3 * x + i] = r[j * 3 + i]; } return o; }
static std::vector<u8> upS(std::vector<u8> s, int w, int h) { if (S == 2) return up2(s, w, h); if (S == 3) return up3(s, w, h); if (S == 4) return up2(up2(s, w, h), 2 * w, 2 * h); return s; }
static void mend() { collecting = false; if (mx1 < 0) return; int x0 = std::max(mx0 - 1, 0), y0 = std::max(my0 - 1, 0), w = std::min(mx1 + 1, (LW - 1)) - x0 + 1, h = std::min(my1 + 1, 479) - y0 + 1; std::vector<u8> s((size_t)w * h); for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { u8& q = mask[(y0 + y) * LW + x0 + x]; s[y * w + x] = q; q = 0; }
  std::vector<u8> d = upS(std::move(s), w, h); Vp v = vp(); for (int y = 0; y < h * S; y++) { int hy = y0 * S + y; if (hy < v.y0 || hy >= v.y1) continue; for (int x = 0; x < w * S; x++) if (d[(size_t)y * w * S + x]) { int hx = x0 * S + x; if (hx >= v.x0 && hx < v.x1) { hi[(size_t)hy * W + hx] = mcol; ov[(size_t)hy * W + hx] = 0; } } } }
static decltype(F::v.PutPixel) oldpp; static decltype(F::v.Line) oldln;
static void hookpp(i16 x, i16 y, u16 c) { oldpp(x, y, c); mdot(x, y, c & 15); }
static void hookln(i16 a, i16 b, i16 c, i16 d) { oldln(a, b, c, d); hline(a, b, c, d); }
namespace uptcgraph {
void InitGraph(i16& d, i16& m, const PStr<255>& p) { Op o; i16 a = 9, b = 2; setscale(S); F::InitGraph(a, b, p); d = a; m = b; oldpp = F::v.PutPixel; oldln = F::v.Line; gopen = true; wm = 0; lockdepth = 0; page(false); }
void CloseGraph() { Op o; F::Closegraph(); gopen = false; lockdepth = 0; }
i16 GraphResult() { return F::GraphResult(); } PStr<255> GraphErrorMsg(i16 e) { return F::GraphErrorMsg(e); } i16 RegisterBGIFont(void* f) { return F::RegisterBGIfont(f); } i16 RegisterBGIDriver(void*) { return 0; }
void GraphDefaults() { F::GraphDefaults(); wm = 0; if (gopen) page(onpage); } void ClearDevice() { Op o; F::ClearDevice(); if (gopen) page(true); from_low(0, 0, (LW - 1), 479); }
void ClearViewPort() { Op o; F::v.ClearViewPort(); F::ViewPortType v; F::GetViewSettings(v); from_low(v.x1, v.y1, v.x2, v.y2); }
void SetViewPort(i16 a, i16 b, i16 c, i16 d, Bool k) { F::SetViewPort(a + PX, b, c + PX, d, k); }
void GetViewSettings(ViewPortType& v) { F::ViewPortType q; F::GetViewSettings(q); v.x1 = q.x1 - PX; v.y1 = q.y1; v.x2 = q.x2 - PX; v.y2 = q.y2; v.Clip = q.Clip; }
void GetFillSettings(FillSettingsType& f) { F::FillSettingsType q; F::GetFillSettings(q); f.Pattern = q.pattern; f.Color = q.color; } void GetLineSettings(LineSettingsType& l) { F::LineSettingsType q; F::GetLineSettings(q); l.LineStyle = q.linestyle; l.Pattern = q.pattern; l.Thickness = q.thickness; }
void GetTextSettings(TextSettingsType& t) { F::TextSettingsType q; F::GetTextSettings(q); t.Font = q.font; t.Direction = q.direction; t.CharSize = q.charsize; t.Horiz = q.horiz; t.Vert = q.vert; }
void SetColor(u16 c) { F::SetColor(c); } u16 GetColor() { return F::GetColor(); } void SetBkColor(u16 c) { F::v.SetBkColor(c); } i16 GetMaxX() { return SRX; } i16 GetMaxY() { return F::GetMaxY(); } i16 GetX() { return F::GetX(); } i16 GetY() { return F::GetY(); } void MoveTo(i16 x, i16 y) { F::MoveTo(x, y); } void MoveRel(i16 x, i16 y) { F::MoveRel(x, y); }
void Line(i16 a, i16 b, i16 c, i16 d) { Op o; F::v.Line(a, b, c, d); hline(a, b, c, d); }
void LineTo(i16 x, i16 y) { Op o; int a = F::GetX(), b = F::GetY(); F::LineTo(x, y); hline(a, b, x, y); } void LineRel(i16 x, i16 y) { Op o; int a = F::GetX(), b = F::GetY(); F::LineRel(x, y); hline(a, b, a + x, b + y); }
void Rectangle(i16 a, i16 b, i16 c, i16 d) { Op o; F::Rectangle(a, b, c, d); hline(a, b, a, d); hline(a, d, c, d); hline(c, d, c, b); hline(c, b, a, b); }
void Bar(i16 a, i16 b, i16 c, i16 d) { Op o; F::Bar(a, b, c, d); Vp v = vp(); int x1 = std::min(a, c) + v.ox, x2 = std::max(a, c) + v.ox, y1 = std::min(b, d) + v.oy, y2 = std::max(b, d) + v.oy; from_low(std::max(x1, v.x0 / S), std::max(y1, v.y0 / S), std::min(x2, v.x1 / S - 1), std::min(y2, v.y1 / S - 1)); }
void Circle(i16 x, i16 y, u16 r) { Op o; F::v.Circle(x, y, r); hellipse(x, y, 0, 360, r, r, false); } void Arc(i16 x, i16 y, u16 a, u16 b, u16 r) { Op o; F::Arc(x, y, a, b, r); hellipse(x, y, a, b, r, r, false); }
void Ellipse(i16 x, i16 y, u16 a, u16 b, u16 rx, u16 ry) { Op o; F::Ellipse(x, y, a, b, rx, ry); hellipse(x, y, a, b, rx, ry, false); } void FillEllipse(i16 x, i16 y, u16 rx, u16 ry) { Op o; F::FillEllipse(x, y, rx, ry); hellipse(x, y, 0, 360, rx, ry, true); }
void FloodFill(i16 x, i16 y, u16 bc) { Op o; F::FloodFill(x, y, bc); Vp v = vp(); F::FillSettingsType fs; F::GetFillSettings(fs); u8 c = fs.color & 15, bo = bc & 15; std::vector<std::pair<int, int>> st{{(x + v.ox) * S + S / 2, (y + v.oy) * S + S / 2}}; std::vector<u8> seen((size_t)W * H); while (!st.empty()) { auto [a, d] = st.back(); st.pop_back(); if (a < v.x0 || d < v.y0 || a >= v.x1 || d >= v.y1) continue; size_t i = (size_t)d * W + a; if (seen[i] || hi[i] == bo) continue; seen[i] = 1; hi[i] = c; ov[i] = 0; st.push_back({a + 1, d}); st.push_back({a - 1, d}); st.push_back({a, d + 1}); st.push_back({a, d - 1}); } }
void PutPixel(i16 x, i16 y, u16 c) { Op o; F::v.PutPixel(x, y, c); if (collecting) { mdot(x, y, c & 15); return; } Vp v = vp(); rect(v, (x + v.ox) * S, (y + v.oy) * S, (x + v.ox + 1) * S, (y + v.oy + 1) * S, c & 15, 0); }
u16 GetPixel(i16 x, i16 y) { return F::v.GetPixel(x, y); }
void SetLineStyle(u16 a, u16 b, u16 c) { F::SetLineStyle(a, b, c); } void SetFillStyle(u16 a, u16 b) { F::SetFillStyle(a, b); } void SetFillPattern(const FillPatternType& p, u16 c) { F::FillPatternType q; memcpy(&q, &p, 8); F::SetFillPattern(q, c); } void SetWriteMode(i16 m) { F::SetWriteMode(m); wm = (m & 127) == 1 || (m & 127) == 3 ? (m & 127) : 0; }
void SetTextStyle(u16 a, u16 b, u16 c) { F::SetTextStyle(a, b, c); } void SetTextJustify(u16 a, u16 b) { F::SetTextJustify(a, b); } void OutText(const PStr<255>& s) { i16 x = F::GetX(), y = F::GetY(); OutTextXY(x, y, s); F::TextSettingsType q; F::GetTextSettings(q); if (q.direction == 0 && q.horiz == 0) F::MoveTo(x + F::TextWidth(s), y); }
void OutTextXY(i16 x, i16 y, const PStr<255>& s) { Op o; F::TextSettingsType q; F::GetTextSettings(q); if (q.font == 0) { mstart(); F::v.PutPixel = hookpp; F::v.OutTextXY(x, y, s); F::v.PutPixel = oldpp; mend(); } else { F::v.Line = hookln; F::v.OutTextXY(x, y, s); F::v.Line = oldln; } }
u16 TextWidth(const PStr<255>& s) { return F::TextWidth(s); } u16 TextHeight(const PStr<255>& s) { return F::TextHeight(s); }
// images: the format of Free Pascal (width, height, reserved, words) followed by the piece of the large picture
static const i32 MAGIC = 0x47504849; static i64 lowsize(i64 w, i64 h) { return 12 + w * h * 2; }
i32 ImageSize(i16 a, i16 b, i16 c, i16 d) { i64 w = std::abs(c - a) + 1, h = std::abs(d - b) + 1; return (i32)(lowsize(w, h) + w * h * S * S * 5); }
void GetImage(i16 a, i16 b, i16 c, i16 d, void* buf) { std::lock_guard<std::recursive_mutex> g(mx); F::v.GetImage(a, b, c, d, buf); i32* h = (i32*)buf; int w = h[0], n = h[1]; h[2] = 0; h[2] = MAGIC; Vp v = vp(); u8* p = (u8*)buf + lowsize(w, n); u8* o = p + (size_t)w * n * S * S; int x = (std::min(a, c) + v.ox) * S, y = (std::min(b, d) + v.oy) * S; for (int j = 0; j < n * S; j++) for (int i = 0; i < w * S; i++) { int q = x + i, r = y + j; bool in = q >= 0 && r >= 0 && q < W && r < H; size_t z = in ? (size_t)r * W + q : 0; *p++ = in ? hi[z] : 0; u32 u = in ? ov[z] : 0; memcpy(o, &u, 4); o += 4; } }
void PutImage(i16 x, i16 y, void* buf, u16 mode) { Op o; F::v.PutImage(x, y, buf, mode); i32* h = (i32*)buf; int w = h[0], n = h[1]; Vp v = vp(); int xx = (x + v.ox) * S, yy = (y + v.oy) * S; std::vector<u8> t; const u8* p; const u8* full = nullptr; if (h[2] == MAGIC) { p = (u8*)buf + lowsize(w, n); full = p + (size_t)w * n * S * S; } else { t.resize((size_t)w * n); for (int i = 0; i < w * n; i++) t[i] = ((u16*)((u8*)buf + 12))[i] & 15; t = upS(std::move(t), w, n); p = t.data(); }
  for (int j = 0; j < n * S; j++) for (int i = 0; i < w * S; i++) { int q = xx + i, r = yy + j; u8 c = p[(size_t)j * w * S + i]; if (q >= v.x0 && q < v.x1 && r >= v.y0 && r < v.y1) { size_t z = (size_t)r * W + q; px(hi[z], c, mode); if (mode == 0) { u32 u = 0; if (full) memcpy(&u, full + 4 * ((size_t)j * w * S + i), 4); ov[z] = u; } } } }
void SetRGBPalette(i16 n, i16 r, i16 g, i16 b) { Op o; F::v.SetRGBPalette(n, r, g, b); } void GetRGBPalette(i16 n, i16& r, i16& g, i16& b) { F::v.GetRGBPalette(n, r, g, b); } void SetPalette(u16 n, i8 c) { Op o; F::SetPalette(n, c); }
void SmoothBegin() { mx.lock(); mstart(); } void SmoothEnd() { Op o; mend(); mx.unlock(); }
void init_() { F::init_(); } void fini_() {} void reset_() { F::reset_(); scr::gopen = false; }
}namespace scr { // a picture of gp_pics: the small picture from image (dots of 16 colours), the large one from argb (0 = nothing; mode 0 clears there, OR leaves it)
void putpicture(int x, int y, void* image, int mode, const u32* argb) { Op o; F::v.PutImage(x, y, image, mode); i32* h = (i32*)image; int w = h[0], n = h[1]; Vp v = vp(); int xx = (x + v.ox) * S, yy = (y + v.oy) * S;
  for (int j = 0; j < n * S; j++) for (int i = 0; i < w * S; i++) { int q = xx + i, r = yy + j; if (q < v.x0 || q >= v.x1 || r < v.y0 || r >= v.y1) continue; u32 c = argb[(size_t)j * w * S + i]; size_t z = (size_t)r * W + q; if (mode == 1) { hi[z] ^= c >> 24; if (c && hi[z] == c >> 24) ov[z] = c; } else if (c || mode == 0) { hi[z] = c >> 24; ov[z] = c; } } }
}
}
