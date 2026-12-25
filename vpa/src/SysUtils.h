// Part of GodPlanets. First version translated from compatibility/pascal/sysutils.pas (VPA64 4.1.85); this file is the source now.
#pragma once
#include "rt.h"
namespace GodPlanet {
namespace uSysUtils {
struct TSearchRec;
constexpr int faAnyFile = 63;
constexpr int faDirectory = 16;
constexpr int fmOpenRead = 0;
constexpr int fmOpenWrite = 1;
constexpr int fmOpenReadWrite = 2;
constexpr int fmShareDenyNone = 64;
using TFileName = rt::AStr;
using TDateTime = double;
struct TSearchRec {
  i32 Time;
  i64 Size;
  i32 Attr;
  rt::AStr Name;
  i32 ExcludeAttr;
  void* Handle;
};
static_assert(sizeof(TSearchRec)==48);
rt::AStr IntToStr(i64 v_);
i32 StrToInt(const rt::AStr& s);
i32 StrToIntDef(const rt::AStr& s, i32 d);
rt::AStr UpperCase(const rt::AStr& s);
rt::AStr LowerCase(const rt::AStr& s);
rt::AStr Trim(const rt::AStr& s);
rt::AStr TrimLeft(const rt::AStr& s);
rt::AStr TrimRight(const rt::AStr& s);
Bool FileExists(const rt::AStr& s);
Bool DirectoryExists(const rt::AStr& s);
Bool DeleteFile(const rt::AStr& s);
Bool RenameFile(const rt::AStr& a, const rt::AStr& b);
Bool CreateDir(const rt::AStr& a);
rt::AStr GetCurrentDir();
Bool SetCurrentDir(const rt::AStr& s);
i32 FileAge(const rt::AStr& s);
double FileDateToDateTime(i32 l);
double Now();
rt::AStr ExtractFilePath(const rt::AStr& s);
rt::AStr ExtractFileName(const rt::AStr& s);
rt::AStr ExtractFileExt(const rt::AStr& s);
rt::AStr ChangeFileExt(const rt::AStr& s, const rt::AStr& e);
rt::AStr ExpandFileName(const rt::AStr& s);
rt::AStr IncludeTrailingPathDelimiter(const rt::AStr& s);
rt::AStr ExcludeTrailingPathDelimiter(const rt::AStr& s);
rt::AStr GetEnvironmentVariable(const rt::AStr& s);
u64 GetTickCount64();
void Sleep(i32 ms);
i64 FileOpen(const rt::AStr& s, i32 m);
i64 FileCreate(const rt::AStr& s);
i32 FileRead(i64 h, void* buf, i32 n);
i32 FileWrite(i64 h, void* buf, i32 n);
i64 FileSeek(i64 h, i64 ofs, i32 org);
void FileClose(i64 h);
i32 FileGetAttr(const rt::AStr& s);
i32 FindFirst(const rt::AStr& p, i32 attr, uSysUtils::TSearchRec& r);
i32 FindNext(uSysUtils::TSearchRec& r);
void FindClose(uSysUtils::TSearchRec& r);
void init_(); void fini_(); void reset_();
}}
