// GodPlanet - command line start of a translated console program. MPL 2.0 (used with Randgen: GPL 2 or later).
#include "rt.h"
#include <vector>
#include <string>
#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#else
#include <unistd.h>
#include <climits>
#endif
#define PASTE_(a) namespace GodPlanet { namespace a { void reset_all(); void run_all(); void fini_all(); } }
#define PASTE(a) PASTE_(a)
PASTE(PROG)
int main(int c, char** v) { using namespace GodPlanet; std::vector<std::string>* dummy = nullptr; (void)dummy; std::string a[256]; int n = 0;
#ifdef _WIN32
  int k; wchar_t** w = CommandLineToArgvW(GetCommandLineW(), &k); auto u = [](const wchar_t* s) { char b[4096]; WideCharToMultiByte(CP_UTF8, 0, s, -1, b, sizeof b, 0, 0); return std::string(b); }; for (int i = 1; i < k && n < 256; i++) a[n++] = u(w[i]); wchar_t b[4096]; GetCurrentDirectoryW(4096, b); rt::cwd = u(b); std::string e = u((GetModuleFileNameW(nullptr, b, 4096), b));
#else
  for (int i = 1; i < c && n < 256; i++) a[n++] = v[i]; char b[PATH_MAX]; rt::cwd = getcwd(b, sizeof b); char* r = realpath("/proc/self/exe", b); std::string e = r ? r : v[0];
#endif
  size_t p = e.find_last_of("/\\"); rt::exedir = e.substr(0, p); rt::exename = e.substr(p + 1); return GodPlanet::rt::runprog(GodPlanet::PROG::reset_all, GodPlanet::PROG::run_all, GodPlanet::PROG::fini_all, a, n); }
