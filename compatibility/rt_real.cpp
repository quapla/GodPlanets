// GodPlanet - glue to the translated Free Pascal number output (compatibility/fpcreal). MPL 2.0.
#include "fpcreal/fpcreal.h"
namespace GodPlanet { namespace rt {
std::string fpcreal(double d, bool sgl, i64 len, i64 f) { S255 s; static bool once; if (!once) { ufpcreal::reset_(); ufpcreal::init_(); once = true; } ufpcreal::StrReal(len == -999 ? -32767 : (i32)len, (i32)f, d, sgl, s); return std::string((char*)s.s, s.len); }
}}
