// GodPlanet - Turbo/Free Pascal run time compatibility layer. (C) 2026 GodPlanet project. MPL 2.0.
#include "rt.h"
#include <vector>
#include <cstdio>
#include <cerrno>
#include <ctime>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#ifdef _WIN32
#include <windows.h>
#include <io.h>
#include <direct.h>
#else
#include <unistd.h>
#include <dirent.h>
#define O_BINARY 0
#endif
namespace GodPlanet { namespace rt {
void* exitproc; i32 exitcode; void* erroraddr; u8 filemode = 2; u32 randseed; i32 inoutres;
std::string cwd, exedir, exename = "program.exe"; bool filetee;
void (*outhook)(const char*, size_t); int (*inhook)();
static std::vector<std::string> args;
alignas(16) char nilblock[4 << 20]; int nilhits; void* nilref() { nilhits++; memset(nilblock, 0, 65536); return nilblock; }
#ifdef __EMSCRIPTEN__   // Asyncify and C++ exceptions do not go together: the end of the program runs on top, then the page gets the control back for good
void webend(); static void leave() { webend(); }
#define LEAVE leave()
#else
#define LEAVE throw HaltEx{c}
#endif
void halt(int c) { exitcode = c; LEAVE; __builtin_unreachable(); }
void runerror(int c) { exitcode = c; erroraddr = (void*)1; LEAVE; __builtin_unreachable(); }
S255 catv(std::initializer_list<SV> l) { S255 r; int n = 0; for (auto& v : l) { int k = v.n > 255 - n ? 255 - n : v.n; memcpy(r.s + n, v.d(), k); n += k; } r.len = (u8)n; memset(r.s + n, 0, 255 - n); return r; }
AStr catav(std::initializer_list<SV> l) { std::string s; for (auto& v : l) s.append((const char*)v.d(), v.n); return AStr(SV(s.data(), (i32)s.size())); }
int cmp(const SV& a, const SV& b) { int n = a.n < b.n ? a.n : b.n; int c = memcmp(a.d(), b.d(), n); return c ? c : a.n - b.n; }
SV sub_(const SV& s, i64 i, i64 n) { if (n < 0) n = 0; if (i > 1) i--; else i = 0; if (i > s.n) return SV("", 0); if (n > s.n - i) n = s.n - i; if (!s.p) return n ? s : SV("", 0); return SV(s.p + i, (i32)n); }
i32 pos(const SV& a, const SV& b, i64 from) { if (a.n <= 0) return 0; if (from < 1) return 0; const u8 *x = a.d(), *y = b.d(); for (i64 i = from - 1; i + a.n <= b.n; i++) if (y[i] == x[0] && !memcmp(y + i, x, a.n)) return (i32)i + 1; return 0; }
void del_(u8* s, i64 i, i64 n) { if (i <= 0) return; if (i <= s[0] && n > 0) { if (n > s[0] - i) n = s[0] - i + 1; s[0] = (u8)(s[0] - n); if (i <= s[0]) memmove(s + i, s + i + n, s[0] - i + 1); } }
void del(AStr& s, i64 i, i64 n) { std::string t(s.data(), s.len()); if (i < 1 || i > (i64)t.size() || n <= 0) return; t.erase(i - 1, n); s = SV(t.data(), (i32)t.size()); }
void ins_(const SV& a, u8* s, i32 cap, i64 i) { std::string t((char*)s + 1, s[0]); if (i < 1) i = 1; if (i > (i64)t.size() + 1) i = t.size() + 1; t.insert((size_t)i - 1, (const char*)a.d(), a.n); if ((i32)t.size() > cap) t.resize(cap); memcpy(s + 1, t.data(), t.size()); s[0] = (u8)t.size(); }
void ins(const SV& a, AStr& s, i64 i) { std::string t(s.data(), s.len()); if (i < 1) i = 1; if (i > (i64)t.size() + 1) i = t.size() + 1; t.insert((size_t)i - 1, (const char*)a.d(), a.n); s = SV(t.data(), (i32)t.size()); }
S255 upcases(const SV& s) { S255 r(s); for (int i = 0; i < r.len; i++) r.s[i] = upcase(r.s[i]); return r; }
S255 lowers(const SV& s) { S255 r(s); for (int i = 0; i < r.len; i++) if (r.s[i] >= 'A' && r.s[i] <= 'Z') r.s[i] += 32; return r; }
void setlength(AStr& s, i64 n) { std::string t(s.data(), s.len()); t.resize(n < 0 ? 0 : n); s = SV(t.data(), (i32)t.size()); }
// heap: every block is known, so that a finished program gives everything back
struct Blk { Blk *a, *b; i64 magic; i64 n; }; static Blk head{&head, &head, 0, 0};
void* alloc_(i64 n) { if (n < 0) runerror(204); Blk* q = (Blk*)calloc(1, sizeof(Blk) + n + 64); if (!q) runerror(203); q->a = &head; q->b = head.b; head.b->a = q; head.b = q; q->magic = 0x47504C4E; q->n = n; return q + 1; }
void freemem(void* p) { if (!p) return; Blk* q = (Blk*)p - 1; if (q->magic != 0x47504C4E) runerror(204); q->a->b = q->b; q->b->a = q->a; q->magic = 0; ::free(q); }
static void freeall() { while (head.b != &head) freemem(head.b + 1); }
// Mersenne twister as in fpc 3.2.2
static u32 mt[624]; static int mti = 625; static u32 oldseed;
static void mtinit(u32 s) { mt[0] = s; for (int i = 1; i < 624; i++) mt[i] = 1812433253u * (mt[i - 1] ^ (mt[i - 1] >> 30)) + i; mti = 624; }
static u32 mtnext() {
  if (randseed != oldseed || mti > 624) { mtinit(randseed); randseed = ~randseed; oldseed = randseed; }
  if (mti >= 624) { for (int k = 0; k < 624; k++) { u32 y = (mt[k] & 0x80000000u) | (mt[(k + 1) % 624] & 0x7fffffffu); mt[k] = mt[(k + 397) % 624] ^ (y >> 1) ^ ((y & 1) ? 0x9908b0dfu : 0); } mti = 0; }
  u32 y = mt[mti++]; y ^= y >> 11; y ^= (y << 7) & 0x9d2c5680u; y ^= (y << 15) & 0xefc60000u; y ^= y >> 18; return y; }
void randomize() { if (const char* e = getenv("GODPLANET_SEED")) { randseed = (u32)atoi(e); return; } randseed = (u32)time(nullptr) ^ (u32)(clock() * 2654435761u); }
double random() { return mtnext() * (1.0 / 4294967296.0); }
i32 random32(i32 l) { if (l < 0) l++; return (i32)(((i64)mtnext() * l) >> 32); }
i64 random64(i64 l) { u64 a = mtnext(); a |= ((u64)mtnext() << 32) & 0x7fffffffffffffffull; return l ? (i64)a % l : 0; }
// ---- formatting
static Fmt pad(std::string s, i64 w) { if ((i64)s.size() < w) s.insert(0, (size_t)(w - s.size()), ' '); return Fmt{std::move(s)}; }
Fmt fi(i64 v, i64 w, i64) { return pad(std::to_string(v), w); }
Fmt fc(Char c, i64 w) { return pad(std::string(1, (char)c), w); }
Fmt fb(bool b, i64 w) { return pad(b ? "TRUE" : "FALSE", w); }
Fmt fs(const SV& s, i64 w) { return pad(std::string((const char*)s.d(), s.n), w); }
std::string fpcreal(double d, bool sgl, i64 len, i64 f);
static Fmt real(double v, bool sgl, i64 w, i64 d) { return Fmt{fpcreal(v, sgl, w, d)}; }
Fmt fr(double v, i64 w, i64 d) { return real(v, false, w, d); } Fmt frs(float v, i64 w, i64 d) { return real(v, true, w, d); }
i64 vali(const SV& s, i64& code, bool) { const u8* p = s.d(); i32 n = s.n, i = 0; while (i < n && (p[i] == ' ' || p[i] == 9)) i++; bool neg = false; if (i < n && (p[i] == '-' || p[i] == '+')) neg = p[i++] == '-';
  int b = 10; if (i < n) { if (p[i] == '$') b = 16, i++; else if (p[i] == '%') b = 2, i++; else if (p[i] == '&') b = 8, i++; else if (p[i] == 'x' || p[i] == 'X') b = 16, i++; else if (p[i] == '0' && i + 1 < n && (p[i + 1] == 'x' || p[i + 1] == 'X')) b = 16, i += 2; }
  if (i >= n) { code = i + 1; return 0; } u64 v = 0; for (; i < n; i++) { int c = p[i]; if (c == 0) break; int d = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 87 : c >= 'A' && c <= 'F' ? c - 55 : 99; if (d >= b || v > (~0ull - d) / b) { code = i + 1; return 0; } v = v * b + d; } code = 0; return neg ? (i64)(0 - v) : (i64)v; }
double valr(const SV& s, i64& code) { const u8* p = s.d(); i32 n = s.n, i = 0; while (i < n && (p[i] == ' ' || p[i] == 9)) i++; std::string t; if (i < n && (p[i] == '-' || p[i] == '+')) t += p[i++]; bool dg = false; while (i < n && isdigit(p[i])) t += p[i++], dg = true; if (i < n && p[i] == '.') { t += p[i++]; while (i < n && isdigit(p[i])) t += p[i++], dg = true; }
  if (!dg) { code = i + 1; return 0; } if (i < n && (p[i] == 'e' || p[i] == 'E')) { t += p[i++]; if (i < n && (p[i] == '-' || p[i] == '+')) t += p[i++]; if (i >= n || !isdigit(p[i])) { code = i + 1; return 0; } while (i < n && isdigit(p[i])) t += p[i++]; } if (i < n) { code = i + 1; return 0; } code = 0; return strtod(t.c_str(), nullptr); }
AStr format(const SV& f, std::initializer_list<Fmt> a) { std::string o; auto it = a.begin(); const char* p = (const char*)f.d(); for (int i = 0; i < f.n; i++) { if (p[i] != '%') { o += p[i]; continue; } if (p[++i] == '%') { o += '%'; continue; }
    bool l = false; int w = 0, pr = -1; if (p[i] == '-') l = true, i++; while (isdigit((u8)p[i])) w = w * 10 + p[i++] - '0'; if (p[i] == '.') { pr = 0; i++; while (isdigit((u8)p[i])) pr = pr * 10 + p[i++] - '0'; } std::string s = (it++)->s; char c = p[i] | 32;
    if (c == 'd') { bool ng = s[0] == '-'; if (ng) s.erase(0, 1); while ((int)s.size() < pr) s.insert(0, "0"); if (ng) s.insert(0, "-"); } else if (c == 's' && pr >= 0) s.resize(std::min<size_t>(pr, s.size())); while ((int)s.size() < w) l ? s += ' ' : s.insert(0, " "); o += s; } return AStr(SV(o.data(), (i32)o.size())); }
// ---- names
std::string utf8(const SV& s) { std::string o; const u8* p = s.d(); for (int i = 0; i < s.n; i++) if (p[i] < 128) o += (char)p[i]; else { o += (char)(0xC0 | p[i] >> 6); o += (char)(0x80 | (p[i] & 63)); } return o; }
std::string latin(const std::string& u) { std::string o; for (size_t i = 0; i < u.size(); i++) { u8 c = u[i]; if (c < 128) o += (char)c; else if ((c & 0xFC) == 0xC0 && i + 1 < u.size()) { o += (char)((c & 3) << 6 | (u[i + 1] & 63)); i++; } else { o += '?'; while (i + 1 < u.size() && ((u8)u[i + 1] & 0xC0) == 0x80) i++; } } return o; }
#ifdef _WIN32
static std::wstring wd(const std::string& s) { int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0); std::wstring w(n, 0); MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), &w[0], n); return w; }
static bool absp(const std::string& s) { return (s.size() > 1 && s[1] == ':') || (s.size() && s[0] == '/'); }
std::string ospath(const SV& s) { std::string t = utf8(s); for (auto& c : t) if (c == '\\') c = '/'; if (!absp(t)) t = cwd + "/" + t; return t; }
#define OPEN(p, f) _wopen(wd(p).c_str(), (f) | _O_BINARY | _O_NOINHERIT, _S_IREAD | _S_IWRITE)
#define read _read
#define write_ _write
#define lseek64_ _lseeki64
#define UNLINK(p) _wunlink(wd(p).c_str())
#define RENAME(a, b) _wrename(wd(a).c_str(), wd(b).c_str())
#define MKDIR(p) _wmkdir(wd(p).c_str())
#define RMDIR(p) _wrmdir(wd(p).c_str())
#define CLOSE _close
static bool isdir(const std::string& p) { DWORD a = GetFileAttributesW(wd(p).c_str()); return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY); }
static int trunc_fd(int fd, i64 n) { return _chsize_s(fd, n); }
#else
static bool absp(const std::string& s) { return s.size() && s[0] == '/'; }
std::string ospath(const SV& s) {
  std::string t = utf8(s); for (auto& c : t) if (c == '\\') c = '/'; if (!absp(t)) t = cwd + "/" + t; struct stat st; if (!::stat(t.c_str(), &st)) return t;
  std::string cur = ""; size_t i = 0; while (i < t.size()) { while (i < t.size() && t[i] == '/') i++; size_t j = t.find('/', i); if (j == std::string::npos) j = t.size(); if (j == i) break; std::string part = t.substr(i, j - i), nx = cur + "/" + part;
    if (::stat(nx.c_str(), &st)) { if (DIR* d = opendir(cur.empty() ? "/" : cur.c_str())) { std::string best; while (dirent* e = readdir(d)) if (!strcasecmp(e->d_name, part.c_str()) && (best.empty() || best > e->d_name)) best = e->d_name; closedir(d); if (!best.empty()) nx = cur + "/" + best; } } cur = nx; i = j; } return cur; }
#define OPEN(p, f) ::open((p).c_str(), f, 0644)
#define write_ ::write
#define lseek64_ ::lseek
#define UNLINK(p) ::unlink((p).c_str())
#define RENAME(a, b) ::rename((a).c_str(), (b).c_str())
#define MKDIR(p) ::mkdir((p).c_str(), 0755)
#define RMDIR(p) ::rmdir((p).c_str())
#define CLOSE ::close
static bool isdir(const std::string& p) { struct stat st; return !::stat(p.c_str(), &st) && S_ISDIR(st.st_mode); }
static int trunc_fd(int fd, i64 n) { return ::ftruncate(fd, n); }
#endif
static int ioerr() { switch (errno) { case ENOENT: return 2; case ENOTDIR: return 3; case EMFILE: return 4; case EACCES: case EISDIR: case EPERM: case EROFS: return 5; case EEXIST: return 5; case ENOSPC: return 101; case ENOTEMPTY: return 5; default: return 5; } }
// ---- files
struct FileI { std::string name; int fd = -1; i64 rs = 128; };
struct TextI { std::string name; int fd = -1; int mode = 0; std::string b; size_t p = 0; bool con = false; };
static std::vector<FileI*> files; static std::vector<TextI*> texts; Text Output, Input;
static FileI* F(File& f) { if (!f.i) { f.i = new FileI; files.push_back(f.i); } return f.i; }
static TextI* X(Text& f) { if (!f.i) { f.i = new TextI; texts.push_back(f.i); } return f.i; }
std::string fname(File& f) { return F(f)->name; } void (*sleephook)(double);
i32 ioresult() { i32 r = inoutres; inoutres = 0; return r; }
void iochk() { if (inoutres) { int c = inoutres; inoutres = 0; runerror(c); } }
void assign(File& f, const SV& n) { f.i = nullptr; F(f)->name = ospath(n); if (!n.n) f.i->name.clear(); }
static int openm(const std::string& p) { int m = filemode & 3; if (isdir(p)) { errno = EACCES; return -1; } return OPEN(p, m == 0 ? O_RDONLY : m == 1 ? O_WRONLY : O_RDWR); }
void reset(File& f, i64 rs) { if (inoutres) return; FileI* i = F(f); if (i->fd >= 0) CLOSE(i->fd); i->rs = rs ? rs : 128; i->fd = openm(i->name); if (i->fd < 0) inoutres = ioerr(); }
void rewrite(File& f, i64 rs) { if (inoutres) return; FileI* i = F(f); if (i->fd >= 0) CLOSE(i->fd); i->rs = rs ? rs : 128; i->fd = OPEN(i->name, O_RDWR | O_CREAT | O_TRUNC); if (i->fd < 0) inoutres = ioerr() == 2 ? 3 : ioerr(); }
void close(File& f) { if (inoutres) return; FileI* i = F(f); if (i->fd < 0) { inoutres = 103; return; } CLOSE(i->fd); i->fd = -1; }
void erase(File& f) { if (inoutres) return; FileI* i = F(f); if (i->fd >= 0) return; if (UNLINK(i->name)) inoutres = ioerr(); }
static void ren(std::string& a, const SV& n) { std::string b = ospath(n); struct stat st;
#ifndef _WIN32
  if (!::stat(b.c_str(), &st)) { inoutres = 5; return; }
#endif
  (void)st; if (RENAME(a, b)) inoutres = ioerr(); else a = b; }
void rename(File& f, const SV& n) { if (inoutres) return; if (F(f)->fd >= 0) return; ren(F(f)->name, n); }
#define CHK(r) if (inoutres) return r; FileI* i = F(f); if (i->fd < 0) { inoutres = 103; return r; }
void seek(File& f, i64 p) { CHK() if (lseek64_(i->fd, p * i->rs, SEEK_SET) < 0) inoutres = 131; }
i64 filepos(File& f) { CHK(0) return lseek64_(i->fd, 0, SEEK_CUR) / i->rs; }
static i64 fsz(int fd) { i64 a = lseek64_(fd, 0, SEEK_CUR), b = lseek64_(fd, 0, SEEK_END); lseek64_(fd, a, SEEK_SET); return b; }
i64 filesize(File& f) { CHK(0) return fsz(i->fd) / i->rs; }
bool eof(File& f) { CHK(true) return fsz(i->fd) <= lseek64_(i->fd, 0, SEEK_CUR); }
void truncate(File& f) { CHK() if (trunc_fd(i->fd, lseek64_(i->fd, 0, SEEK_CUR))) inoutres = ioerr(); }
i64 brw(File& f, void* b, i64 n, bool wr, bool chk) { CHK(0) if (n <= 0) return 0; i64 k = 0, t = n * i->rs; while (k < t) { i64 r = wr ? write_(i->fd, (char*)b + k, (unsigned)(t - k)) : ::read(i->fd, (char*)b + k, (unsigned)(t - k)); if (r < 0) { inoutres = wr ? 5 : 5; break; } if (r == 0) break; k += r; } k /= i->rs; if (chk && k < n && !inoutres) inoutres = wr ? 101 : 100; return k; }
void assign(Text& f, const SV& n) { f.i = nullptr; TextI* i = X(f); if (!n.n) i->con = true; else i->name = ospath(n); }
static void wflush(TextI* i) { if (i->mode == 2 && i->p < i->b.size()) { if (i->con) { if (outhook) outhook(i->b.data(), i->b.size()); else { fwrite(i->b.data(), 1, i->b.size(), stdout); fflush(stdout); } } else { size_t k = 0; while (k < i->b.size()) { i64 r = write_(i->fd, i->b.data() + k, (unsigned)(i->b.size() - k)); if (r <= 0) { inoutres = 101; break; } k += r; } } i->b.clear(); } }
static void tclose(TextI* i) { wflush(i); if (i->fd >= 0) CLOSE(i->fd); i->fd = -1; i->mode = 0; i->b.clear(); i->p = 0; }
void reset(Text& f) { if (inoutres) return; TextI* i = X(f); if (i->mode) tclose(i); if (i->con) { i->mode = 1; return; } if (isdir(i->name)) { inoutres = 5; return; } i->fd = OPEN(i->name, O_RDONLY); if (i->fd < 0) { inoutres = ioerr(); return; } i->mode = 1; i->p = 0; i->b.clear(); char t[65536]; i64 r; while ((r = ::read(i->fd, t, sizeof t)) > 0) i->b.append(t, r); CLOSE(i->fd); i->fd = -1; }
void rewrite(Text& f) { if (inoutres) return; TextI* i = X(f); if (i->mode) tclose(i); if (!i->con) { i->fd = OPEN(i->name, O_WRONLY | O_CREAT | O_TRUNC); if (i->fd < 0) { inoutres = ioerr() == 2 ? 3 : ioerr(); return; } } i->mode = 2; }
void append(Text& f) { if (inoutres) return; TextI* i = X(f); if (i->mode) tclose(i); if (!i->con) { i->fd = OPEN(i->name, O_WRONLY); if (i->fd < 0) { inoutres = ioerr(); return; } lseek64_(i->fd, 0, SEEK_END); } i->mode = 2; }
void close(Text& f) { if (inoutres) return; TextI* i = X(f); if (!i->mode) { inoutres = 103; return; } if (i->con) { wflush(i); return; } tclose(i); }
void erase(Text& f) { if (inoutres) return; if (X(f)->mode) return; if (UNLINK(f.i->name)) inoutres = ioerr(); }
void rename(Text& f, const SV& n) { if (inoutres) return; if (X(f)->mode) return; ren(f.i->name, n); }
void flush(Text& f) { if (inoutres) return; wflush(X(f)); } void truncate(Text&) {}
static void put(Text& f, const std::string& s) { TextI* i = X(f); if (i->mode != 2) { inoutres = i->mode ? 105 : 103; return; } i->b += s; }
static void wend(Text& f) { TextI* i = f.i; if (i && i->mode == 2 && (i->con || i->b.size() > 32768)) wflush(i); }
void write(Text& f, std::initializer_list<Fmt> l) { if (inoutres) return; for (auto& x : l) put(f, x.s); wend(f); }
void writeln(Text& f, std::initializer_list<Fmt> l) { if (inoutres) return; for (auto& x : l) put(f, x.s); put(f, "\r\n"); wend(f); }
void writeln(Text& f) { writeln(f, {}); }
static int ch(TextI* i, size_t o = 0) { if (i->con) while (i->p + o >= i->b.size()) { int c = inhook ? inhook() : fgetc(stdin); if (c < 0) return -1; i->b += (char)c; } return i->p + o < i->b.size() ? (u8)i->b[i->p + o] : -1; }
#define RCK(r) if (inoutres) return r; TextI* i = X(f); if (i->mode != 1) { inoutres = i->mode ? 104 : 103; return r; }
bool eof(Text& f) { RCK(true) return ch(i) < 0; } bool eoln(Text& f) { RCK(true) int c = ch(i); return c < 0 || c == 13 || c == 10; }
bool seekeof(Text& f) { RCK(true) for (;;) { int c = ch(i); if (c < 0) return true; if (c == 32 || c == 9 || c == 13 || c == 10) i->p++; else return false; } }
std::string rdall(Text& f) { std::string s; RCK(s) for (;;) { int c = ch(i); if (c < 0 || c == 13 || c == 10) break; s += (char)c; i->p++; } return s; }
S255 rdline(Text& f, i32 cap) { std::string s; { auto g = [&]() { RCK() while ((i32)s.size() < cap) { int c = ch(i); if (c < 0 || c == 13 || c == 10) break; s += (char)c; i->p++; } }; g(); } return S255(SV(s.data(), (i32)s.size())); }
std::string rdtok(Text& f) { std::string s; RCK(s) for (;;) { int c = ch(i); if (c < 0) return s; if (c <= 32) i->p++; else break; } for (;;) { int c = ch(i); if (c < 0 || c <= 32) break; s += (char)c; i->p++; } return s; }
void rdc(Text& f, Char& r) { r = 26; RCK() int c = ch(i); if (c >= 0) { r = (Char)c; i->p++; } }
void readln(Text& f) { RCK() for (;;) { int c = ch(i); if (c < 0) return; i->p++; if (c == 10) return; if (c == 13) { if (!i->con && ch(i) == 10) i->p++; return; } } }
i32 paramcount() { return (i32)args.size(); }
S255 paramstr(i64 k) { std::string s = k == 0 ? latin(exedir) + "\\" + exename : k > 0 && k <= (i64)args.size() ? latin(args[k - 1]) : ""; return S255(SV(s.data(), (i32)s.size())); }
void chdir(const SV& s) { if (inoutres) return; std::string p = ospath(s); while (p.size() > 1 && p.back() == '/') p.pop_back(); if (!isdir(p)) { inoutres = 3; return; } cwd = p; }
void mkdir(const SV& s) { if (inoutres) return; if (MKDIR(ospath(s))) inoutres = ioerr() == 2 ? 3 : ioerr(); } void rmdir(const SV& s) { if (inoutres) return; if (RMDIR(ospath(s))) inoutres = ioerr(); }
S255 getdir_() { std::string s = latin(cwd); for (auto& c : s) if (c == '/') c = '\\'; return S255(SV(s.data(), (i32)s.size())); }
#ifdef __EMSCRIPTEN__
static void (*webfini)(); void (*webdone)(int);
void webend() { while (exitproc) { void* p = exitproc; exitproc = nullptr; inoutres = 0; ((void (*)())p)(); }
  if (webfini) { auto f = webfini; webfini = nullptr; inoutres = 0; if (erroraddr) { write(Output, {fs(lit("Runtime error ")), fi(exitcode)}); writeln(Output); } f(); wflush(Output.i); }
  for (auto* i : texts) if (i->mode && !i->con) tclose(i); for (auto* i : files) if (i->fd >= 0) CLOSE(i->fd); webdone(exitcode); }
#endif
int runprog(void (*rs)(), void (*run)(), void (*fini)(), const std::string* av, int ac) {
  args.assign(av, av + ac); exitproc = nullptr; exitcode = 0; erroraddr = nullptr; filemode = 2; randseed = 0; oldseed = 0; mti = 625; inoutres = 0;
  Output.i = Input.i = nullptr; assign(Output, SV("", 0)); rewrite(Output); assign(Input, SV("", 0)); reset(Input); rs();
#ifdef __EMSCRIPTEN__
  webfini = fini; run(); webend(); }
#else
  try { run(); } catch (HaltEx&) {}
  while (exitproc) { void* p = exitproc; exitproc = nullptr; inoutres = 0; try { ((void (*)())p)(); } catch (HaltEx&) {} }
  inoutres = 0; if (erroraddr) { write(Output, {fs(lit("Runtime error ")), fi(exitcode)}); writeln(Output); }
  try { fini(); } catch (HaltEx&) {} wflush(Output.i);
  for (auto* i : texts) { if (i->mode && !i->con) tclose(i); delete i; } for (auto* i : files) { if (i->fd >= 0) CLOSE(i->fd); delete i; } texts.clear(); files.clear(); Output.i = Input.i = nullptr; rs(); freeall(); return exitcode; }
#endif
}}
