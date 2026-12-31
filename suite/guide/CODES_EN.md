# Friendly codes

Click a topic to jump to it; **Contents** at the top opens the same list.

**General:** [Rules](#rules) · [Planets](#planets) · [Ships](#ships) · [Laying and collecting mines](#laying-and-collecting-mines) · [Alchemy](#alchemy) · [Starbases](#starbases)

**By host:** [planets.nu](#planetsnu-only) · [PHost](#phost-only) · [THost](#thost-only)

**Races:** [Codes of single races](#codes-of-single-races) · [Race letters](#race-letters)

**Where from:** [Sources](#sources)

What you can do with the codes is under **Help files → Tips and tricks**. In VPA64 `?` opens a list of the codes that are possible at this place while you enter one.

## Rules

- **Upper and lower case:** special codes work in any spelling. But when a code is **compared** with a foreign one, the spelling must be the same.
- **Same code means peace:** two ships, or a ship and a planet, with the same code do not fight each other. Codes that do something themselves are the exception: at planets.nu `ATT`, `NUK`, `MKT`, `NTP` and `LFM`, with PHost all special codes.
- **Numbers set the order in combat:** the smallest number fights first.
- **Base and planet** have the same code.
- **Minefields** have the code of their owner's nearest planet. If he has no planet left, it is `000` at planets.nu.
- **Random codes:** VPA64 never makes up a special code.

## Planets

*THost, PHost, planets.nu*

| Code | What it does |
|---|---|
| `ATT` | Attacks enemy ships in orbit that have fuel. The planet needs at least one defense post. |
| `NUK` | Attacks all enemy ships in orbit, even without fuel. At least one defense post. |
| `bum` | Beams the money of the planet up to the foreign ships in orbit, in equal shares. |

## Ships

*THost, PHost, planets.nu*

| Code | What it does |
|---|---|
| `bdm` | Beams all money down to the planet. |
| `btm` | Gives the money to foreign ships at the same place. |
| `btt` | Gives the torpedoes to foreign ships at the same place with the same tubes. |
| `btf` | Gives the fighters to foreign carriers at the same place. |
| `cln` | Has the ship cloned by the base at this place. Not for Privateers and Crystals. |
| `gs1` … `gs9`, `gsa`, `gsb` | Gives the ship to somebody else. At planets.nu the number of the **player** counts, and the receiver needs a ship with a clan at this place. |
| `HYP` | Jump through hyperspace. Needs a ship with a hyperdrive, 50 kt fuel and at least warp 1. |
| `mkt` | Builds torpedoes from minerals and money on board. |
| `NTP` | Fights without torpedoes and fighters, for capturing for example. |

## Laying and collecting mines

*THost, PHost, planets.nu. The ship needs the mission to lay mines, for `msc` the one to sweep.*

| Code | What it does |
|---|---|
| `md1` … `md9` | Lays 10 to 90 torpedoes as mines. |
| `md0` | Lays 100 torpedoes. |
| `mdh` | Lays half of them. |
| `mdq` | Lays a quarter. |
| `mi1` … `mi9`, `mia`, `mib` | Lays a field in the name of the race given, with all torpedoes. |
| `msc` | Collects your own mines while sweeping and turns them back into torpedoes. |

planets.nu also has `mda` (all torpedoes).

## Alchemy

*For ships like the Merlin.*

| Code | What it does | Holds for |
|---|---|---|
| `alt` | tritanium only | all |
| `ald` | duranium only | all |
| `alm` | molybdenum only | all |
| `NAL` | no alchemy, supplies stay supplies | all |
| `nat` | duranium and molybdenum, no tritanium | PHost; planets.nu only with “Extended Alchemy FCs” |
| `nad` | tritanium and molybdenum, no duranium | PHost; planets.nu only with “Extended Alchemy FCs” |
| `nam` | tritanium and duranium, no molybdenum | PHost; planets.nu only with “Extended Alchemy FCs” |

## Starbases

*THost, PHost, planets.nu*

| Code | What it does |
|---|---|
| `PB1` … `PB9` | Build with priority, paid with build points. `PB1` goes first. |
| `dmp` | Takes parts in storage apart for minerals. Hulls and parts of the current build stay on planets.nu; on THost they go, too, and the build is cancelled. |

## planets.nu only

| Code | For | What it does |
|---|---|---|
| `mda` | ship | Lays all torpedoes as mines. |
| `mf` + one character | planet | Gives all your minefields this code as well. If there are several, the planet with the highest number counts. |
| `rb1` … `rb9` | base | Order of the ordinary builds, without points. Only in games with the build queue PPQ, and if the game allows it. |
| `bd1` … `bd9` | ship | Beams 10 to 90 MC down. Only if the game has “BDx FCs” switched on. |
| `bd0` | ship | as above, 100 MC |
| `bdh` | ship | as above, half |
| `bdq` | ship | as above, a quarter |
| `nat`, `nad`, `nam` | ship | see [Alchemy](#alchemy) |
| `EDF` | planet | Rebels with Energy Defense Field, Campaign only: prevents attacks in orbit. Needs 20 posts and 25 kt fuel each turn. |

`ffX` and `eeX` are not in the list there: alliances are made in the diplomacy screen.

## PHost only

| Code | For | What it does |
|---|---|---|
| `nat`, `nad`, `nam` | ship | see [Alchemy](#alchemy) |
| `WRS` | ship | Looks for wormholes. |
| `WRT` | ship | Travels through a wormhole. |
| `con` | planet | Asks for the settings of the host. THost has it too. |

Alliances are made with commands like `allies add 5`, not with codes.

## THost only

| Code | For | What it does |
|---|---|---|
| `ff1` … `ff9`, `ffa`, `ffb` | ship | Offers the race an alliance or accepts it. |
| `ee1` … `ee9`, `eea`, `eeb` | ship | Ends the alliance. |
| `con` | planet | Asks for the settings of the host. PHost has it too. |
| `noc` | planet | Do not send the settings any more. |
| `LFM` | ship | Builds fighters from minerals in the hold (Robots, Rebels, Colonies). |
| `anc` | ship | VPHost only, Cyborg: assimilates natives on board. |
| `crc` | ship | VPHost only, Robots: builds clans on board. |

## Codes of single races

| Race | Code | What it does |
|---|---|---|
| Birds | `x` + two characters | Super Spy leaves the code of the planet alone. |
| Fury | `pop` | Sets off the Glory Device after movement. |
| Fury | `trg` | Sets off the Glory Device if a cloaked ship is at the same place. |
| Privateers, Crystals | `nbr` | Does not board a towed ship. |
| Robots, Rebels, Colonies | `lfm` | Loads minerals and supplies from the planet and builds fighters. |
| Rebels | `EDF` | Energy field over the planet, planets.nu Campaign only. |
| Cyborg | number of a ship | Firecloud: jumps to that ship. |
| Cyborg | `anc` | VPHost only, see [THost](#thost-only) |
| Robots | `crc` | VPHost only, see [THost](#thost-only) |

## Race letters

In `gsX`, `miX`, `ffX` and `eeX` the X stands for:

| X | Race | Code of a new ship |
|---|---|---|
| 1 | Federation | `AAA` |
| 2 | Lizards | `BBB` |
| 3 | Birds | `CCC` |
| 4 | Fury | `DDD` |
| 5 | Privateers | `EEE` |
| 6 | Cyborg | `FFF` |
| 7 | Crystals | `GGG` |
| 8 | Empire | `HHH` |
| 9 | Robots | `III` |
| a | Rebels | `JJJ` |
| b | Colonies | `KKK` |

At planets.nu the X in `gsX` is the number of the player. In games where races are missing or appear twice this is not the number of the race.

`???` is not a code: PCC writes it when it does not know the real one. Do not use it.

## Sources

- List of the codes: Stefan Reuther and contributors, PCC2 (`fcodes.cc`)
- planets.nu: [Friendly Codes](https://help.planets.nu/friendly-codes)
- PHost: [Friendly Codes](https://www.phost.de/phost4doc/fcodes.html), manual of PHost 4
- THost: Donovan’s VGA Planets: [Friendly Codes](https://www.donovansvgap.com/help/friendlycodes.htm)
