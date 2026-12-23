// GodPlanet - units Dos and SysUtils. (C) 2026 GodPlanet project. MPL 2.0.
#include "Dos.h"
#include "SysUtils.h"
#include "gp_os.h"
#include <ctime>
#include <vector>
#include <algorithm>
#include <sys/stat.h>
#include <chrono>
#include <thread>
#include <fcntl.h>
#ifdef _WIN32
#include <windows.h>
#include <io.h>
#undef DeleteFile
#undef CreateDirectory
#undef FindFirstFile
#undef GetEnvironmentVariable
#undef GetCurrentDirectory
#else
#include <unistd.h>
#include <dirent.h>
#endif
namespace GodPlanet {
using namespace rt;
#ifdef _WIN32
static std::wstring wd(const std::string& s) { int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0); std::wstring w(n, 0); MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), &w[0], n); return w; }
static std::string nr(const wchar_t* w) { int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, nullptr, 0, 0, 0); std::string s(n, 0); WideCharToMultiByte(CP_UTF8, 0, w, -1, &s[0], n, 0, 0); s.pop_back(); return s; }
bool osstat(const std::string& p, OsStat& o) { struct _stat64 st; std::string q = p; while (q.size() > 3 && (q.back() == '/' || q.back() == '\\')) q.pop_back(); if (_wstat64(wd(q).c_str(), &st)) return false; o.dir = (st.st_mode & _S_IFDIR) != 0; o.size = st.st_size; o.mtime = st.st_mtime; o.ro = !(st.st_mode & _S_IWRITE); return true; }
std::vector<std::string> oslist(const std::string& d) { std::vector<std::string> r; WIN32_FIND_DATAW f; HANDLE h = FindFirstFileW(wd(d + "/*").c_str(), &f); if (h == INVALID_HANDLE_VALUE) return r; do r.push_back(nr(f.cFileName)); while (FindNextFileW(h, &f)); FindClose(h); return r; }
int osopen(const std::string& p, int m) { return _wopen(wd(p).c_str(), (m == 3 ? _O_RDWR | _O_CREAT | _O_TRUNC : m) | _O_BINARY, _S_IREAD | _S_IWRITE); }
static bool osunlink(const std::string& p) { return !_wunlink(wd(p).c_str()); } static bool osrename(const std::string& a, const std::string& b) { return !_wrename(wd(a).c_str(), wd(b).c_str()); }
#define LSEEK _lseeki64
#define RD _read
#define WR _write
#define CL _close
#else
bool osstat(const std::string& p, OsStat& o) { struct stat st; if (::stat(p.c_str(), &st)) return false; o.dir = S_ISDIR(st.st_mode); o.size = st.st_size; o.mtime = st.st_mtime; o.ro = !(st.st_mode & 0200); return true; }
std::vector<std::string> oslist(const std::string& d) { std::vector<std::string> r; if (DIR* h = opendir(d.c_str())) { while (dirent* e = readdir(h)) r.push_back(e->d_name); closedir(h); } std::sort(r.begin(), r.end(), [](auto& a, auto& b) { return strcasecmp(a.c_str(), b.c_str()) < 0; }); return r; }
int osopen(const std::string& p, int m) { return ::open(p.c_str(), m == 3 ? O_RDWR | O_CREAT | O_TRUNC : m, 0644); }
static bool osunlink(const std::string& p) { return !::unlink(p.c_str()); } static bool osrename(const std::string& a, const std::string& b) { OsStat s; return !osstat(b, s) && !::rename(a.c_str(), b.c_str()); }
#define LSEEK ::lseek
#define RD ::read
#define WR ::write
#define CL ::close
#endif
static tm loc(time_t t) { tm r;
#ifdef _WIN32
  localtime_s(&r, &t);
#else
  localtime_r(&t, &r);
#endif
  return r; }
static i32 pack(time_t t) { tm r = loc(t); if (r.tm_year < 80) return 0; return (i32)((u32)(r.tm_year - 80) << 25 | (r.tm_mon + 1) << 21 | r.tm_mday << 16 | r.tm_hour << 11 | r.tm_min << 5 | r.tm_sec / 2); }
static bool wild(const char* m, const char* s) { if (!*m) return !*s; if (*m == '*') { if (!strcmp(m, "*.*") || !m[1]) return true; do if (wild(m + 1, s)) return true; while (*s++); return false; } if (!*s) return m[0] == '.' && m[1] == '*' && !m[2]; return (*m == '?' || tolower((u8)*m) == tolower((u8)*s)) && wild(m + 1, s + 1); }
struct Find { std::string dir, mask; std::vector<std::string> l; size_t i = 0; int attr; };
static Find* ffirst(const SV& p, int attr) { std::string s = utf8(p); for (auto& c : s) if (c == '\\') c = '/'; size_t k = s.rfind('/'); std::string d = k == std::string::npos ? "." : s.substr(0, k + 1), m = k == std::string::npos ? s : s.substr(k + 1); std::string dl = latin(d); Find* f = new Find; f->dir = ospath(SV(dl.data(), (i32)dl.size())); f->mask = m; f->attr = attr; f->l = oslist(f->dir); return f; }
static bool fnext(Find* f, std::string& n, OsStat& st) { while (f && f->i < f->l.size()) { n = f->l[f->i++]; if (!wild(f->mask.c_str(), n.c_str())) continue; if (!osstat(f->dir + "/" + n, st)) continue; if (st.dir && !(f->attr & 16)) continue; n = latin(n); return true; } return false; }
static SV S(const std::string& s) { return SV(s.data(), (i32)s.size()); }
// ---- Dos
namespace uDos { V_ v;
static void step(SearchRec& f) { std::string n; OsStat st; if (!fnext((Find*)f.Handle, n, st)) { v.DosError = 18; return; } v.DosError = 0; f.Attr = (st.dir ? 16 : 32) | (st.ro ? 1 : 0); f.Size = st.size; f.Time = pack(st.mtime); sassign(f.Name, S(n)); }
void FindFirst(const PStr<255>& p, u16 a, SearchRec& f) { f.Handle = ffirst(sv(p), a); step(f); }
void FindNext(SearchRec& f) { step(f); } void FindClose(SearchRec& f) { delete (Find*)f.Handle; f.Handle = nullptr; }
void GetDate(u16& y, u16& m, u16& d, u16& w) { tm t = loc(time(nullptr)); y = t.tm_year + 1900; m = t.tm_mon + 1; d = t.tm_mday; w = t.tm_wday; }
void GetTime(u16& h, u16& m, u16& s, u16& c) { auto n = std::chrono::system_clock::now(); tm t = loc(std::chrono::system_clock::to_time_t(n)); h = t.tm_hour; m = t.tm_min; s = t.tm_sec; c = (u16)(std::chrono::duration_cast<std::chrono::milliseconds>(n.time_since_epoch()).count() % 1000 / 10); }
// f: File or Text, the name comes first in both
void GetFAttr(void* f, u16& a) { std::string n = rt::fname(*(File*)f); OsStat st; if (osstat(n, st)) { a = (st.dir ? 16 : 32) | (st.ro ? 1 : 0); v.DosError = 0; } else { a = 0; v.DosError = 2; } }
void GetFTime(void* f, i32& t) { std::string n = rt::fname(*(File*)f); OsStat st; if (osstat(n, st)) { t = pack(st.mtime); v.DosError = 0; } else { t = 0; v.DosError = 6; } }
void SetFTime(void*, i32) {}
void UnpackTime(i32 p, DateTime& d) { u32 t = (u32)p; d.Sec = (t & 31) * 2; d.Min = t >> 5 & 63; d.Hour = t >> 11 & 31; d.Day = t >> 16 & 31; d.Month = t >> 21 & 15; d.Year = (t >> 25) + 1980; }
void PackTime(DateTime& d, i32& t) { t = (i32)((u32)(d.Year - 1980) << 25 | d.Month << 21 | d.Day << 16 | d.Hour << 11 | d.Min << 5 | d.Sec >> 1); }
PStr<255> FExpand(const PStr<255>& p) { std::string s = latin(ospath(sv(p))); size_t k; while ((k = s.find("/./")) != std::string::npos) s.erase(k, 2); while ((k = s.find("/../")) != std::string::npos && k) { size_t j = s.rfind('/', k - 1); s.erase(j, k + 3 - j); } for (auto& c : s) if (c == '/') c = '\\'; return PStr<255>(S(s)); }
void FSplit(PStr<255> p, PStr<255>& d, PStr<255>& n, PStr<255>& e) { std::string s((char*)p.s, p.len); size_t k = s.find_last_of("/\\:"); std::string a = k == std::string::npos ? "" : s.substr(0, k + 1), b = k == std::string::npos ? s : s.substr(k + 1), c; k = b.rfind('.'); if (k != std::string::npos) c = b.substr(k), b.resize(k); sassign(d, S(a)); sassign(n, S(b)); sassign(e, S(c)); }
PStr<255> FSearch(PStr<255> p, PStr<255>) { OsStat st; return osstat(ospath(sv(p)), st) && !st.dir ? p : PStr<255>(SV("", 0)); }
PStr<255> GetEnv(PStr<255> e) { std::string n((char*)e.s, e.len); const char* q = getenv(n.c_str()); return PStr<255>(q ? SV(q, (i32)strlen(q)) : SV("", 0)); }
void Exec(const PStr<255>&, const PStr<255>&) { v.DosError = 2; } void SwapVectors() {}
void init_() {} void fini_() {} void reset_() { v.DosError = 0; } }
// ---- SysUtils
namespace uSysUtils {
AStr IntToStr(i64 x) { std::string s = std::to_string(x); return AStr(S(s)); }
i32 StrToIntDef(const AStr& s, i32 d) { i64 c; i64 r = vali(sv(s), c, false); return c ? d : (i32)r; } i32 StrToInt(const AStr& s) { i64 c; i64 r = vali(sv(s), c, false); if (c) throw Exc{}; return (i32)r; }
AStr UpperCase(const AStr& s) { AStr r(s); for (i64 i = 1; i <= r.len(); i++) r[i] = upcase(r[i]); return r; } AStr LowerCase(const AStr& s) { AStr r(s); for (i64 i = 1; i <= r.len(); i++) if (r[i] >= 'A' && r[i] <= 'Z') r[i] += 32; return r; }
static AStr trim(const AStr& s, bool l, bool r) { std::string t(s.data(), s.len()); if (r) while (t.size() && (u8)t.back() <= 32) t.pop_back(); size_t i = 0; if (l) while (i < t.size() && (u8)t[i] <= 32) i++; t.erase(0, i); return AStr(S(t)); }
AStr Trim(const AStr& s) { return trim(s, 1, 1); } AStr TrimLeft(const AStr& s) { return trim(s, 1, 0); } AStr TrimRight(const AStr& s) { return trim(s, 0, 1); }
Bool FileExists(const AStr& s) { OsStat st; return s.len() && osstat(ospath(sv(s)), st) && !st.dir; } Bool DirectoryExists(const AStr& s) { OsStat st; return osstat(ospath(sv(s)), st) && st.dir; }
Bool DeleteFile(const AStr& s) { return osunlink(ospath(sv(s))); } Bool RenameFile(const AStr& a, const AStr& b) { return osrename(ospath(sv(a)), ospath(sv(b))); }
Bool CreateDir(const AStr& s) { i32 o = inoutres; inoutres = 0; rt::mkdir(sv(s)); bool r = !inoutres; inoutres = o; return r; }
AStr GetCurrentDir() { return AStr(sv(getdir_())); } Bool SetCurrentDir(const AStr& s) { i32 o = inoutres; inoutres = 0; rt::chdir(sv(s)); bool r = !inoutres; inoutres = o; return r; }
i32 FileAge(const AStr& s) { OsStat st; return osstat(ospath(sv(s)), st) && !st.dir ? pack(st.mtime) : -1; }
static double days(int y, int m, int d) { if (m < 3) y--, m += 12; return 365.0 * y + y / 4 - y / 100 + y / 400 + (153 * (m - 3) + 2) / 5 + d - 1 + 60 - 693594 - 1 + 1 - 0; }
static double tod(int y, int m, int d, double sec) { std::tm a{}; (void)a; return days(y, m, d) + sec / 86400.0; }
double FileDateToDateTime(i32 p) { u32 t = (u32)p; return tod((t >> 25) + 1980, t >> 21 & 15, t >> 16 & 31, (t >> 11 & 31) * 3600.0 + (t >> 5 & 63) * 60 + (t & 31) * 2); }
double Now() { auto n = std::chrono::system_clock::now(); tm t = loc(std::chrono::system_clock::to_time_t(n)); return tod(t.tm_year + 1900, t.tm_mon + 1, t.tm_mday, t.tm_hour * 3600.0 + t.tm_min * 60 + t.tm_sec + (std::chrono::duration_cast<std::chrono::milliseconds>(n.time_since_epoch()).count() % 1000) / 1000.0); }
static i64 cut(const AStr& s, const char* set) { for (i64 i = s.len(); i > 0; i--) if (strchr(set, s[i])) return i; return 0; }
AStr ExtractFilePath(const AStr& s) { return copya(sv(s), 1, cut(s, "/\\:")); } AStr ExtractFileName(const AStr& s) { return copya(sv(s), cut(s, "/\\:") + 1, 1 << 30); }
AStr ExtractFileExt(const AStr& s) { i64 i = cut(s, "./\\:"); return i && s[i] == '.' ? copya(sv(s), i, 1 << 30) : AStr(); } AStr ChangeFileExt(const AStr& s, const AStr& e) { i64 i = cut(s, "./\\:"); return i && s[i] == '.' ? cata(copya(sv(s), 1, i - 1), e) : cata(s, e); }
AStr ExpandFileName(const AStr& s) { return AStr(sv(uDos::FExpand(PStr<255>(sv(s))))); }
AStr IncludeTrailingPathDelimiter(const AStr& s) { i64 n = s.len(); return n && (s[n] == '\\' || s[n] == '/') ? s : cata(s, lit("\\")); } AStr ExcludeTrailingPathDelimiter(const AStr& s) { i64 n = s.len(); return n && (s[n] == '\\' || s[n] == '/') ? copya(sv(s), 1, n - 1) : s; }
AStr GetEnvironmentVariable(const AStr& s) { const char* q = getenv(s.data()); return AStr(q ? SV(q, (i32)strlen(q)) : SV("", 0)); }
u64 GetTickCount64() { return (u64)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
void Sleep(i32 ms) { if (rt::sleephook) rt::sleephook(ms); else std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }
i64 FileOpen(const AStr& s, i32 m) { OsStat st; std::string p = ospath(sv(s)); if (!osstat(p, st) || st.dir) return -1; return osopen(p, m & 3); } i64 FileCreate(const AStr& s) { return osopen(ospath(sv(s)), 3); }
i32 FileRead(i64 h, void* b, i32 n) { return (i32)RD((int)h, b, n); } i32 FileWrite(i64 h, void* b, i32 n) { return (i32)WR((int)h, b, n); } i64 FileSeek(i64 h, i64 o, i32 w) { return LSEEK((int)h, o, w); } void FileClose(i64 h) { CL((int)h); }
i32 FileGetAttr(const AStr& s) { OsStat st; if (!osstat(ospath(sv(s)), st)) return -1; return (st.dir ? 16 : 32) | (st.ro ? 1 : 0); }
static i32 step(TSearchRec& r) { std::string n; OsStat st; if (!fnext((Find*)r.Handle, n, st)) return 18; r.Attr = (st.dir ? 16 : 32) | (st.ro ? 1 : 0); r.Size = st.size; r.Time = pack(st.mtime); r.Name = S(n); return 0; }
i32 FindFirst(const AStr& p, i32 a, TSearchRec& r) { r.Handle = ffirst(sv(p), a); return step(r); } i32 FindNext(TSearchRec& r) { return step(r); } void FindClose(TSearchRec& r) { delete (Find*)r.Handle; r.Handle = nullptr; }
void init_() {} void fini_() {} void reset_() {} }
}
