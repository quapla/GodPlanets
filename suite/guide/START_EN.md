# GodPlanets 1.0.50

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

## New in 1.0.50

- **Races: tips and comparison** (suite, **Help files**): 26 more guides worked in, above all on Federation, Birds, Privateers and Cyborg.
  New are for instance the Falcon as a minesweeper, capturing and cloning a Firecloud, the order of the loot with Rob Ship, and the tug
  that blocks the chunnel. The matrix has more judgements of its own, and where the authors disagree, it says so. New for eight races
  is the section **Tricks, not checked**: ideas with their source that we could not confirm. Now 86 sources.
- **`Alt+R`, planetoids in debris disks (planets.nu):** a rule of their own, for the aim is a mining station. All money and supplies go into
  factories until no more fit. Then as many supplies stay as the clans need so that none of them die, and the rest goes into mines, then into
  15 defense posts. What you set with `K` still holds.
- **Scoreboard (planets.nu):** planetoids do not count as planets, neither for the win condition nor for Fight or Fail. planets.nu has
  already taken them off. In games with debris disks `F10` shows them in a column of their own with the change, e.g. `2(+1)`, and the table
  `N` in brackets, e.g. `59(9)`. For other players it is those you know of: `2+`. The empty column `P.B.P.` is gone there.
- **`Alt+B` (planets.nu):** instead of the AScore the bottom line shows the priority points that the chosen hull brings and costs:
  `PP: kill 10, build 20`. The column beside the hulls is gone there.
- **Mines you have only felt (all hosts):** if a ship reports a way through mines that no field on the map explains, that way is drawn thick
  and red, for ships that were lost there as well. A red broken circle goes with it, e.g. `mines? 9+ ly`: the smallest field that fits all
  reports. The real field can be larger and reach in another direction. The circle stays for two more turns, then with the turn of the
  report (`T5`). `Shift+M` hides it together with the minefields.
- **Way through mines, now for planets.nu too:** the red part of the last way of the chosen ship. VPA64 puts it at the end that fits a known
  field. `Alt+M` counts from the other end.
- **Wormhole (planets.nu):** the host jumps after the arrival. A towed ship with `Enter Wormhole` still showed `NO WORMHOLE ENTRY`; now the
  target of its tower counts. New is `WORMHOLE: NO MISSION`: the ship flies to an entry, is towed there or stands there, but does not have
  the mission. Common Mistakes then lists `S-Worm`, but not for the tower itself.
- **1st start** and **History** (suite, **Help files**): the first page says how to begin and what is new, the last one shows all versions
  back to the beginning.
- **Sources:** Tips and tricks and Friendly codes now name them at the end of the page. At the races nearly all tips marked `[E]` now say
  where they come from.

## New since 1.0.41

- **1.0.49:** Net of the trade stations, new `Shift+J` (planets.nu) · `Alt+B`, priority points · planets.nu, Home Sector · planets.nu, faster upload · Races, a page of their own · Host order, a page of its own · Tips and tricks · Guides in the suite · Mine hits more exact · Tax of a planet
- **1.0.48:** Robbed ships · `Ne+Crgo` exact
- **1.0.47:** `Shift+J`: one plan for all trade stations (planets.nu)
- **1.0.46:** Where to put the trade station? (planets.nu) · Go through the stations like planets (planets.nu) · Clearer hints · Corrected
- **1.0.45:** No tax under 40 (every host) · Common Mistakes (every host) · Hive of the Horwasp (planets.nu)
- **1.0.44:** Error of V1.0.43 corrected (planets.nu) · “Done” (planets.nu)
- **1.0.43:** Net of the trade stations, `Shift+J` (planets.nu) · Hint at the ship (planets.nu) · Send / Receive Megacredits (planets.nu) · New game (planets.nu)
- **1.0.42:** Games without warp wells (every host) · “4 · Mark turn done” (planets.nu) · Edge of the nebulas (planets.nu) · Cobol in a nebula (planets.nu)

The details are in the [History](HISTORY_EN.md).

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
