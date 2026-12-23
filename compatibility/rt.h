// GodPlanet - Turbo/Free Pascal run time compatibility layer.
// (C) 2026 GodPlanet project. MPL 2.0.
// Behaviour measured against fpc 3.2.2 (-Mtp, Win64): see tests/rt.
#pragma once
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <initializer_list>
#include <new>
#include <type_traits>
#include <string>
typedef int8_t i8; typedef uint8_t u8; typedef int16_t i16; typedef uint16_t u16; typedef int32_t i32; typedef uint32_t u32;
typedef int64_t i64; typedef uint64_t u64; typedef unsigned char Char; typedef bool Bool;
namespace GodPlanet { namespace rt {
struct HaltEx { int code; };
struct Exc {};
[[noreturn]] void halt(int code); [[noreturn]] void runerror(int code);
extern void* exitproc; extern i32 exitcode; extern void* erroraddr; extern u8 filemode; extern u32 randseed; extern i32 inoutres;
[[noreturn]] inline void unported_asm() { runerror(255); }

// ---- strings
struct SV { const char* p; i32 n; char c;
  constexpr SV() : p(""), n(0), c(0) {} constexpr SV(const char* q, i32 k) : p(q), n(k), c(0) {} constexpr explicit SV(char ch) : p(nullptr), n(1), c(ch) {}
  const u8* d() const { return (const u8*)(p ? p : &c); } Char operator[](i64 i) const { return d()[i - 1]; } };
template<size_t N> constexpr SV lit(const char (&s)[N]) { return SV(s, (i32)N - 1); }
inline SV chs(Char c) { return SV((char)c); }
template<int N> struct PStr { u8 len; Char s[N];
  PStr() = default;
  constexpr PStr(const SV& v) : len(0), s{} { i32 n = v.n > N ? N : v.n; len = (u8)n; for (i32 i = 0; i < n; i++) s[i] = (Char)(v.p ? v.p[i] : v.c); }
  operator SV() const { return SV((const char*)s, len); }
  Char& operator[](i64 i) { return ((Char*)this)[i]; } const Char& operator[](i64 i) const { return ((const Char*)this)[i]; } };
typedef PStr<255> S255;
struct AStr { char* r; // -> i64 length, data, 0
  AStr() : r(nullptr) {} AStr(const AStr& o) : r(nullptr) { set(o.data(), o.len()); } AStr(AStr&& o) noexcept : r(o.r) { o.r = nullptr; } AStr(const SV& v) : r(nullptr) { set((const char*)v.d(), v.n); }
  ~AStr() { ::free(r); }
  i64 len() const { return r ? *(i64*)r : 0; } const char* data() const { return r ? r + 8 : ""; }
  void set(const char* p, i64 n) { char* q = nullptr; if (n > 0) { q = (char*)malloc(n + 9); *(i64*)q = n; memcpy(q + 8, p, n); q[n + 8] = 0; } ::free(r); r = q; }
  AStr& operator=(const AStr& o) { if (this != &o) set(o.data(), o.len()); return *this; } AStr& operator=(AStr&& o) noexcept { char* t = r; r = o.r; o.r = t; return *this; } AStr& operator=(const SV& v) { set((const char*)v.d(), v.n); return *this; }
  operator SV() const { return SV(data(), (i32)len()); }
  static Char& nul() { static Char z; z = 0; return z; }
  Char& operator[](i64 i) { return r ? *(Char*)(r + i + 7) : nul(); } const Char& operator[](i64 i) const { return r ? *(const Char*)(r + i + 7) : nul(); } };
inline Char* pchar(const AStr& a) { return (Char*)a.data(); }
template<class T, i64 lo, i64 hi> struct Arr { T d[hi - lo + 1]; T& operator[](i64 i) { return ((T*)(void*)this)[i - lo]; } const T& operator[](i64 i) const { return ((const T*)(const void*)this)[i - lo]; } };
template<int N> inline SV sv(const PStr<N>& s) { return SV((const char*)s.s, s.len > N ? N : s.len); } // a longer length byte (garbage) is cut as fpc does when it copies a parameter
inline SV sv(const AStr& s) { return SV(s.data(), (i32)s.len()); }
inline SV sv(const SV& s) { return s; }
template<i64 lo, i64 hi> inline SV sv(const Arr<Char, lo, hi>& a) { const char* p = (const char*)a.d; i32 n = (i32)(hi - lo + 1); if (lo == 0) { i32 k = 0; while (k < n && p[k]) k++; n = k; } return SV(p, n); }
inline SV pcs(const Char* p) { return SV(p ? (const char*)p : "", p ? (i32)strlen((const char*)p) : 0); }
inline i64 strlen_(const Char* p) { return p ? (i64)strlen((const char*)p) : 0; }
template<int N> inline void sassign(PStr<N>& d, const SV& v) { i32 n = v.n > N ? N : v.n; memmove(d.s, v.d(), n); d.len = (u8)n; }
template<class A> inline void cassign(A& a, const SV& v) { i32 n = v.n > (i32)sizeof(A) ? (i32)sizeof(A) : v.n; memmove(&a, v.d(), n); memset((char*)&a + n, 0, sizeof(A) - n); }
template<class A> inline A tochars(const SV& v) { A a; cassign(a, v); return a; }
S255 catv(std::initializer_list<SV> l); AStr catav(std::initializer_list<SV> l);
inline SV sv_(const SV& v) { return v; } template<int N> inline SV sv_(const PStr<N>& s) { return sv(s); } inline SV sv_(const AStr& s) { return sv(s); }
template<class... A> inline S255 cat(const A&... a) { return catv({sv_(a)...}); }
template<class... A> inline AStr cata(const A&... a) { return catav({sv_(a)...}); }
template<int N> inline u8 length(const PStr<N>& s) { return s.len; } inline i64 length(const SV& s) { return s.n; }
template<int N> inline bool empty(const PStr<N>& s) { return s.len == 0; } inline bool empty(const AStr& s) { return s.len() == 0; }
int cmp(const SV& a, const SV& b);
SV sub_(const SV& s, i64 i, i64 n);
inline S255 copy(const SV& s, i64 i, i64 n) { return S255(sub_(s, i, n)); } template<int N> S255 copy(const PStr<N>& s, i64 i, i64 n) { return S255(sub_(sv(s), i, n)); }
inline AStr copya(const SV& s, i64 i, i64 n) { return AStr(sub_(s, i, n)); }
i32 pos(const SV& a, const SV& b, i64 from = 1);
void del_(u8* s, i64 i, i64 n); void ins_(const SV& a, u8* s, i32 cap, i64 i);
template<int N> inline void del(PStr<N>& s, i64 i, i64 n) { del_((u8*)&s, i, n); } void del(AStr& s, i64 i, i64 n);
template<int N> inline void ins(const SV& a, PStr<N>& s, i64 i) { ins_(a, (u8*)&s, N, i); } void ins(const SV& a, AStr& s, i64 i);
inline Char lowcase(Char c) { return c >= 'A' && c <= 'Z' ? c + 32 : c; } inline Char upcase(Char c) { return c >= 'a' && c <= 'z' ? c - 32 : c; } S255 upcases(const SV& s); S255 lowers(const SV& s);
void setlength(AStr& s, i64 n); template<int N> inline void setlength(PStr<N>& s, i64 n) { s.len = (u8)n; }

// ---- sets
struct Rg { int a, b; };
struct Lit { u8 b[32]; bool has(int i) const { return i >= 0 && i < 256 && (b[i >> 3] >> (i & 7) & 1); } };
template<int B, int Z> struct Set { u8 b[Z]; Set() = default; Set(const Lit& l) { memcpy(b, l.b + B / 8, Z); }
  bool has(int i) const { i -= B; return i >= 0 && i < Z * 8 && (b[i >> 3] >> (i & 7) & 1); } };
inline Lit mkset(std::initializer_list<Rg> l) { Lit r{}; for (auto& x : l) for (int i = x.a; i <= x.b; i++) if (i >= 0 && i < 256) r.b[i >> 3] |= 1 << (i & 7); return r; }
inline Lit wide(const Lit& l) { return l; } template<int B, int Z> inline Lit wide(const Set<B, Z>& s) { Lit r{}; memcpy(r.b + B / 8, s.b, Z); return r; }
template<class A, class B> inline Lit su(const A& a, const B& b) { Lit x = wide(a), y = wide(b); for (int i = 0; i < 32; i++) x.b[i] |= y.b[i]; return x; }
template<class A, class B> inline Lit sd(const A& a, const B& b) { Lit x = wide(a), y = wide(b); for (int i = 0; i < 32; i++) x.b[i] &= ~y.b[i]; return x; }
template<class A, class B> inline Lit si(const A& a, const B& b) { Lit x = wide(a), y = wide(b); for (int i = 0; i < 32; i++) x.b[i] &= y.b[i]; return x; }
template<class A, class B> inline bool seq(const A& a, const B& b) { Lit x = wide(a), y = wide(b); return !memcmp(x.b, y.b, 32); }
template<class A, class B> inline bool sle(const A& a, const B& b) { Lit x = wide(a), y = wide(b); for (int i = 0; i < 32; i++) if (x.b[i] & ~y.b[i]) return false; return true; }
template<int B, int Z> inline void incl(Set<B, Z>& s, int i) { i -= B; if (i >= 0 && i < Z * 8) s.b[i >> 3] |= 1 << (i & 7); }
template<int B, int Z> inline void excl(Set<B, Z>& s, int i) { i -= B; if (i >= 0 && i < Z * 8) s.b[i >> 3] &= ~(1 << (i & 7)); }
inline bool in(i64 x, std::initializer_list<Rg> l) { for (auto& r : l) if (x >= r.a && x <= r.b) return true; return false; }

// ---- memory
// p^ with p = nil: DOS read whatever lies at address 0, the Win64 original stops with "General Protection Fault";
// here such an access goes to an empty dummy block, the program goes on (counted in nilhits, see ORIGINAL_BUGS.md)
extern char nilblock[]; extern int nilhits; void* nilref();
template<class T> inline T* nn(T* p) { return __builtin_expect(p != nullptr, 1) ? p : (T*)nilref(); }
void* alloc_(i64 n); void freemem(void* p);
template<class P> inline void getmem(P& p, i64 n) { p = (P)alloc_(n); }
template<class T> inline void new_(T*& p) { p = (T*)alloc_(sizeof(T)); if constexpr (!std::is_trivially_default_constructible_v<T>) new (p) T; }
template<class T> inline T* newp() { T* p; new_(p); return p; }
template<class T, class F> inline T* newo(F f) { T* p = (T*)alloc_(sizeof(T)); new (p) T; f(p); return p; }
template<class T, class F> inline void delo(T* p, F f) { f(p); freemem((void*)p); }
template<class T, class S> inline T& as(S& x) { return *(T*)(void*)&x; } template<class T, class S> inline const T& as(const S& x) { return *(const T*)(const void*)&x; }
template<class T, class S, class = std::enable_if_t<!std::is_lvalue_reference_v<S>>> inline T as(S&& x) { T r; memcpy((void*)&r, (const void*)&x, sizeof(T)); return r; }
template<class T> inline T& tmp(T&& x) { return x; } template<class T> inline T& tmp(T& x) { return x; }
inline i64 lim(i64 n, i64 z) { return n > z ? z : n; }
inline void move(const void* a, void* b, i64 n) { if (n > 0) memmove(b, a, n); }
inline void fill(void* a, i64 n, int v) { if (n > 0) memset(a, v, n); }
inline void fillw(void* a, i64 n, int v) { for (i64 i = 0; i < n; i++) ((u16*)a)[i] = (u16)v; }
inline i64 cmpbyte(const void* a, const void* b, i64 n) { return n > 0 ? memcmp(a, b, n) : 0; }
template<class T> inline void reinit(T& v) { v.~T(); memset((void*)&v, 0, sizeof(T)); new (&v) T(); }
template<class T> struct Open { T* p; i64 hi; T& operator[](i64 i) const { return p[i]; } Open(T* q, i64 h) : p(q), hi(h) {} Open(std::initializer_list<T> l) : p((T*)l.begin()), hi((i64)l.size() - 1) {} };
template<class T, i64 lo, i64 h> inline Open<T> open(Arr<T, lo, h>& a) { return Open<T>(a.d, h - lo); }
template<class T> struct DynArr { T* p = nullptr; i64 n = 0; DynArr() {} DynArr(const DynArr& o) { *this = o; } ~DynArr() { delete[] p; } DynArr& operator=(const DynArr& o) { if (&o != this) { resize(0); resize(o.n); for (i64 i = 0; i < n; i++) p[i] = o.p[i]; } return *this; }
  i64 size() const { return n; } void resize(i64 k) { T* q = k > 0 ? new T[k]() : nullptr; for (i64 i = 0; i < n && i < k; i++) q[i] = p[i]; delete[] p; p = q; n = k; } T& operator[](i64 i) { return p[i]; } };
template<class T> inline void setlength(DynArr<T>& a, i64 n) { a.resize(n); } template<class T> inline Open<T> open(DynArr<T>& a) { return Open<T>(a.p, a.n - 1); }

// ---- loops: bounds are evaluated once, the variable stays unchanged if the loop is empty
template<class T> struct Up { T& v; i64 hi; bool go; Up(T& x, i64 a, i64 b) : v(x), hi(b), go(a <= b) { if (go) v = (T)a; } void next() { if ((i64)v >= hi) go = false; else v = (T)((i64)v + 1); } };
template<class T> struct Down { T& v; i64 lo; bool go; Down(T& x, i64 a, i64 b) : v(x), lo(b), go(a >= b) { if (go) v = (T)a; } void next() { if ((i64)v <= lo) go = false; else v = (T)((i64)v - 1); } };
template<class T> inline void inc(T& x, i64 n) { if constexpr (std::is_pointer_v<T>) x = (T)((char*)x + n); else x = (T)((i64)x + n); }

// ---- numbers
inline i64 idiv(i64 a, i64 b) { if (!b) runerror(200); return b == -1 ? (i64)(0 - (u64)a) : a / b; }
inline i64 imod(i64 a, i64 b) { if (!b) runerror(200); return b == -1 ? 0 : a % b; }
inline float fdiv(float a, float b) { if (b == 0) runerror(a == 0 ? 207 : 200); return a / b; } inline double fdiv(double a, double b) { if (b == 0) runerror(a == 0 ? 207 : 200); return a / b; }
inline i32 shls(i32 a, i64 n) { return (i32)((u32)a << (n & 31)); } inline i32 shrs(i32 a, i64 n) { return (i32)((u32)a >> (n & 31)); }
inline u32 shlu(u32 a, i64 n) { return a << (n & 31); } inline u32 shru(u32 a, i64 n) { return a >> (n & 31); }
inline i64 shl64(i64 a, i64 n) { return (i64)((u64)a << (n & 63)); } inline i64 shr64(i64 a, i64 n) { return (i64)((u64)a >> (n & 63)); }
inline i32 abs32(i32 a) { return a < 0 ? (i32)(0 - (u32)a) : a; } inline i64 abs64(i64 a) { return a < 0 ? (i64)(0 - (u64)a) : a; }
inline i32 sqr32(i32 a) { return (i32)((u32)a * (u32)a); } inline i64 sqr64(i64 a) { return (i64)((u64)a * (u64)a); }
template<class T> inline T fabs_(T a) { return std::fabs(a); } template<class T> inline T fsqr(T a) { return a * a; }
inline float sqrt_(float a) { if (a < 0) runerror(207); return std::sqrt(a); } inline double sqrt_(double a) { if (a < 0) runerror(207); return std::sqrt(a); }
double sin_(double a); double cos_(double a); double atan_(double a); double exp_(double a);
double ln_(double a); inline double int_(double a) { return std::trunc(a); } inline double frac_(double a) { return a - std::trunc(a); }
inline i64 trunc_(double a) { if (!(a > -9.3e18 && a < 9.3e18)) runerror(207); return (i64)a; } inline i64 round_(double a) { if (!(a > -9.3e18 && a < 9.3e18)) runerror(207); return (i64)std::nearbyint(a); }
inline u16 swap16(u16 a) { return (u16)(a << 8 | a >> 8); }
void randomize(); double random(); i32 random32(i32 l); i64 random64(i64 l);

// ---- text output, Str, Val
struct Fmt { std::string s; };
Fmt fi(i64 v, i64 w = 0, i64 d = 0); Fmt fc(Char c, i64 w = 0); Fmt fb(bool b, i64 w = 0); Fmt fs(const SV& s, i64 w = 0); Fmt fr(double v, i64 w = -999, i64 d = -1); Fmt frs(float v, i64 w = -999, i64 d = -1);
template<int N> inline Fmt fs(const PStr<N>& s, i64 w = 0) { return fs(sv(s), w); } inline Fmt fs(const AStr& s, i64 w = 0) { return fs(sv(s), w); }
template<int N> inline void str(const Fmt& f, PStr<N>& s) { sassign(s, SV(f.s.data(), (i32)f.s.size())); } inline void str(const Fmt& f, AStr& s) { s = SV(f.s.data(), (i32)f.s.size()); }
i64 vali(const SV& s, i64& code, bool uns); double valr(const SV& s, i64& code);
template<class T, class C> inline void val(const SV& s, T& v, C& code) { i64 c; if constexpr (std::is_floating_point_v<T>) v = (T)valr(s, c); else v = (T)vali(s, c, std::is_unsigned_v<T>); code = (C)c; }
template<class T> inline void val(const SV& s, T& v) { i64 c; val(s, v, c); }
AStr format(const SV& f, std::initializer_list<Fmt> a);

// ---- files
struct TextI; struct FileI;
struct Text { TextI* i; }; struct File { FileI* i; }; template<class T> struct TFile : File {};
extern Text Output, Input;
void assign(Text& f, const SV& n); void reset(Text& f); void rewrite(Text& f); void append(Text& f); void close(Text& f); void erase(Text& f); void rename(Text& f, const SV& n); void flush(Text& f); void truncate(Text& f);
bool eof(Text& f); bool eoln(Text& f); bool seekeof(Text& f); inline void settextbuf(Text&, void*) {}
void write(Text& f, std::initializer_list<Fmt> l); void writeln(Text& f, std::initializer_list<Fmt> l); void writeln(Text& f);
S255 rdline(Text& f, i32 cap); std::string rdall(Text& f); std::string rdtok(Text& f); void rdc(Text& f, Char& c); void readln(Text& f);
template<int N> inline void rd(Text& f, PStr<N>& s) { S255 t = rdline(f, N); sassign(s, sv(t)); } inline void rd(Text& f, AStr& s) { std::string t = rdall(f); s = SV(t.data(), (i32)t.size()); }
template<class T, class = std::enable_if_t<std::is_arithmetic_v<T>>> inline void rd(Text& f, T& v) { std::string t = rdtok(f); i64 c; val(SV(t.data(), (i32)t.size()), v, c); if (c && t.size()) inoutres = 106; }
template<i64 a, i64 b> inline void rd(Text& f, Arr<Char, a, b>& s) { std::string t = rdall(f); cassign(s, SV(t.data(), (i32)t.size())); }
void assign(File& f, const SV& n); void reset(File& f, i64 rs = 128); void rewrite(File& f, i64 rs = 128); void close(File& f); void erase(File& f); void rename(File& f, const SV& n);
template<class T> inline void reset(TFile<T>& f) { reset((File&)f, sizeof(T)); } template<class T> inline void rewrite(TFile<T>& f) { rewrite((File&)f, sizeof(T)); }
void seek(File& f, i64 p); i64 filepos(File& f); i64 filesize(File& f); bool eof(File& f); void truncate(File& f);
i64 brw(File& f, void* b, i64 n, bool wr, bool chk);
inline void blockread(File& f, void* b, i64 n) { brw(f, b, n, false, true); } template<class R> inline void blockread(File& f, void* b, i64 n, R& r) { r = (R)brw(f, b, n, false, false); }
inline void blockwrite(File& f, const void* b, i64 n) { brw(f, (void*)b, n, true, true); } template<class R> inline void blockwrite(File& f, const void* b, i64 n, R& r) { r = (R)brw(f, (void*)b, n, true, false); }
template<class T> inline void readt(TFile<T>& f, T& v) { brw(f, &v, 1, false, true); } template<class T> inline void writet(TFile<T>& f, const T& v) { brw(f, (void*)&v, 1, true, true); }
i32 ioresult(); void iochk();
i32 paramcount(); S255 paramstr(i64 i); void chdir(const SV& s); void mkdir(const SV& s); void rmdir(const SV& s); S255 getdir_(); template<int N> inline void getdir(i64, PStr<N>& s) { sassign(s, sv(getdir_())); } inline void getdir(i64, AStr& s) { s = sv(getdir_()); }

// ---- host side (used by gp_core / console programs)
std::string ospath(const SV& s);            // Pascal file name -> native UTF-8 path (own working directory, case-insensitive)
std::string utf8(const SV& s); std::string latin(const std::string& u);
extern std::string cwd, exedir, exename; extern bool filetee;
int runprog(void (*reset)(), void (*run)(), void (*fini)(), const std::string* argv, int argc);   // argv without the program name
extern void (*outhook)(const char* p, size_t n); extern int (*inhook)();   // console
}}
