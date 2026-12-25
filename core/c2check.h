// The turn checker c2check of PCC2ng, see c2check.cpp (license: licenses/LICENSE-PCC2.txt).
#pragma once
#include <map>
#include <string>
namespace GodPlanet { namespace c2check {
typedef std::map<std::string, std::string> Files;     // name in small letters -> content
enum { Good = 0, Errors = 2, CannotCheck = 3 };       // CannotCheck: a file is missing or the ship list is out of its limits
// files: playerN.rst or genN.dat, shipN.dis, pdataN.dis, bdataN.dis; playerN.trn, xyplanN.dat or xyplan.dat, hullspec.dat, engspec.dat, beamspec.dat, torpspec.dat, truehull.dat
int check(int player, const Files& files, std::string& report);
}}
