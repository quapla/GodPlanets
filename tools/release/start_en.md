# GodPlanets {VERSION}

**Your VGA Planets games on your own PC: VPA64 to play and the suite that fetches, checks and hands in your turns. For planets.nu, THost and PHost.**

## Getting started

1. **Add a game:** button **New game**, for planets.nu or with a folder.
2. **Fetch the turn, play, hand it in:** the buttons are numbered in this order.
3. **More about it:** the [guide](README.md#your-first-turn--step-by-step) shows everything step by step, key `F1`.

Under **Help files** you also find [Tips and tricks](TIPS.md), [Races](RACES.md), [Friendly codes](CODES_EN.md), [Host order](HOSTORDER_EN.md) and the whole [History](HISTORY_EN.md).

## Download

The latest release is on [GitHub](https://github.com/quapla/godplanets/releases/latest).

| File | For |
|---|---|
| `GodPlanets-…-Windows.zip` | Windows 10/11, 64 bit. Unpack, start `GodPlanets.exe` |
| `GodPlanets-…-Windows-Update.zip` | only if you already have GodPlanets 1.0.x: close it, unpack over the folder |
| `GodPlanets-…-Linux.tar.gz` | Linux, 64 bit (x86_64). Unpack, start `./GodPlanets.x86_64` |
| `GodPlanets-…-Web-POC.zip` | test version for the browser: `start.bat` (Windows) or `./start.sh` (Linux, Python 3), or on a web server |
| `GodPlanets-…-Android-Test.apk` | test version for Android, 64 bit |

{NEWS}

## New in 1.0.41

- **Planet manager (`Alt+R`):** way to tax for each planet, one window for all settings of a planet (`K`), pages by letter (`P N C B o`) and a help page for each of them (`F1`).
- **AI check (suite):** gives your turn as text to an AI of your choice and brings its analysis back as markers, notes and proposals. Nothing is sent by itself.
- **Check page (`Alt+S`):** the turn against the plan of the simulation, and against what the host sent.
- **Simulation (every host):** taking planets with clans, with the result in advance; mine sweeping.
- **Decloaked (every host):** the ship shows `Decloaked by Loki` when a tachyon field has found it.
- **Mines:** old fields near a sweeper without fuel stay on the map (every host); mines that explode against another field are subtracted (PHost).
- **planets.nu:** damage in ion storms, risk in mine fields, real reach of the warp circle, more homeworlds found, battle order as the host has it.
- **Friendly codes and tips** as help files, separately for planets.nu, THost and PHost.
- **Browser version:** log in at planets.nu, play the turn with VPA64, send it. With import and export for a turn on the road, for THost and PHost too.

## About the browser version

It is tested with Chrome only. The suite and the AI check are missing there. Name and password go straight to planets.nu and are not stored; enter them only on a page that you trust. Try it first with a game that does not matter.

Thanks to Pablo (promano, VPA-Linux), At0mix, Kecupo and Stefan Reuther.
