#pragma once
#include "rt.h"
#include <vector>
namespace GodPlanet { struct OsStat { bool dir; i64 size; i64 mtime; bool ro; }; bool osstat(const std::string& p, OsStat& o); std::vector<std::string> oslist(const std::string& d); int osopen(const std::string& p, int m);
namespace rt { std::string fname(File& f); extern void (*sleephook)(double ms); } }
