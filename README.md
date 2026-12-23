# GodPlanets

**Play your VGA Planets games on your own PC: the classic VGA Planets Assistant (VPA) and a game manager in one
program, for Windows and Linux.** Built with the free game engine [Godot](https://godotengine.org).

Deutsch: [LIESMICH.md](LIESMICH.md) · Download: [Releases](https://github.com/quapla/GodPlanets/releases)

GodPlanets fetches your turn from **planets.nu** or PlanetsCentral, starts VPA for playing and sends the finished turn
back. It also works with result files of THost and PHost. Nothing else has to be installed.

![Suite](documentation/images/suite.png)

| Map and ship screen | Planet manager (Alt-R) |
|---|---|
| ![Map](documentation/images/map.png) | ![Planet manager](documentation/images/mgr.png) |

*The games in the pictures are made up.*

## Getting started

1. Download `GodPlanets-…-Windows.zip` or `GodPlanets-…-Linux.tar.gz` from the
   [releases](https://github.com/quapla/GodPlanets/releases) and unpack it into a folder of its own.
2. Start `GodPlanets.exe` (Linux: `GodPlanets.x86_64`) and choose the language. The guide opens by itself.
3. Click **New game**. For planets.nu you need your user name, password and the number of the game. The password is not
   stored.

For an update, `GodPlanets-…-Windows-Update.zip` is enough: unpack it over the folder.

**Good to know**
- The planet manager is automatic by default: in every new turn it sets taxes, buildings and friendly codes when VPA
  starts. In Alt-R, `A` switches the game to manual and `K` leaves out one planet.
- The program is not signed, so Windows may warn at the first start.
- Version 1.0.0 was compared with VPA64 using made-up games, not with real hosts or servers. Please try it with copies
  of your game folders first.

## Where it comes from

GodPlanets continues [VPA64](https://github.com/quapla/VPA64). The Pascal sources of VPA64 4.1.85 (`original/`) are
translated to C++ statement by statement, and the result is compared with the original picture by picture. c2nu 0.4.45
by Stefan Reuther (with changes) runs as GDScript. Screens, keys and file formats are those of VPA64.

## Known problems

- Alt-B: the line "Tech levels" always shows 1.
- planets.nu: a megacredit transfer set in the browser counts twice if the ship is switched to Tow in VPA.
- planets.nu: the combat simulator does not know the special rules of the Bloodfang Corruptor.
- planets.nu: the Cyborg setting for the highest native tax is not read.
- planets.nu, a race that plays more than once: sensor sweep and distress call messages are assigned to the first
  player of that race.

## Building

See [documentation/BUILD.md](documentation/BUILD.md) (German). The technical documents are in German.

## Authors and licenses

Rewrite (C) 2026 by Steffen Frey (Quapla). VPA (c) 1993-98 Alex V. Ivlev, 2002-23 VPA Team. c2nu, c2connect and the
PHost parts from PCC2: Stefan Reuther & contributors. Fixes from VPA-Linux: Pablo Romano Gómez. Small font: Little
Character by S M Astrid Bin.

Mozilla Public License 2.0, some parts under the licenses of their authors: [LICENSES.md](LICENSES.md). VGA Planets is
by Tim Wisseman and not included.
