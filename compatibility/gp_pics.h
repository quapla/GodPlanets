// GodPlanets - pictures of ships, planets and the explosion in full resolution (vpa64/PICTURES.GP, made by tools/pics.py). MPL 2.0.
#pragma once
#include "rt.h"
namespace GodPlanet { namespace pics {
bool ready(); void load(const u8* data, size_t size);          // the contents of PICTURES.GP (size 0: there is none)
enum Size { Frame, Fight };   // Frame: fills the frame of 104 x 93 dots (build screen, fleet list); Fight: small ships look small
// number of the picture for a hull (nu = number of planets.nu, 0 = other host; hull = number in the ship list) and its old picture number, 0 = none
extern int fight_hull[2], fight_nu[2];   // the two sides of the next fight, set by the caller of Combat, 0 = not known
int planet(int pic);                     // a planet of the fight: any number gives one, 0 = starbase
int find(int nu, int hull, int pic);
// draws picture n into fb (104 x 104 dots, colours base+1 .. base+5, 0 = nothing) and keeps it in full resolution for key
bool draw(int n, Size z, bool faceRight, int base, u8* fb, const void* key);
void crop(const void* key, int x1, int y1, int x2, int y2);   // the part of the frame that was put into the bitmap
void drop(const void* key);
bool put(int x, int y, const void* key, void* image, int mode);   // false: key has no such picture
void grays(u8* pal, int base);   // five grays (red, blue, green with 6 bits) at base+1 ..
} }
