# Host order: what happens when

The host works through each turn in a fixed order. If you know it, you know why a trick works or fails. First comes what you make of it, then the order of each host.

**Here:** [What follows from it](#what-follows-from-it) · [Where the hosts differ](#where-the-hosts-differ) · [planets.nu](#planetsnu) · [THost](#thost) · [PHost](#phost) · [Sources](#sources)

The numbers are those of the sources. Related steps are put together. **ID** means: lowest ship number first.

## What follows from it

- **Your own cargo orders first:** what you move on the screen and build on planets holds before anything else happens.
- **Everything with cargo and missions comes before movement:** Rob Ship, dropping clans, Beam Up, laying and sweeping mines work at the **old** place. You must be there one turn before.
- **Mines count before movement:** your sweeper helps the fleet that follows in the same turn. A new field hits enemies in this very turn.
- `mkt` **comes after laying:** you can lay the new torpedoes as mines only next turn.
- **Towing ships fly first, Intercept last.** So an interceptor knows where the target has landed.
- **After movement:** Glory Device, then chunnel, then repair with supplies, then combat. So supplies on board still heal before combat.
- **Ships fight each other first, then planets.** After that Pillage Planet and Rebel Ground Attack.
- **Ships are built twice:** once before movement and once after combat, when places have become free.
- **Taxes come late:** the mood of this turn already decides on taxes and growth of this turn.
- **Super Spy reports at the end**, so from the new place. But Super Spy Deluxe sets the code at the start, at the old place.

## Where the hosts differ

| What | planets.nu | THost | PHost |
|---|---|---|---|
| Giving ships away (`gsX`) | after Rob Ship and drops | after Rob Ship and drops | first of all |
| Sensor Sweep | at the start, old place | at the start, old place | after combat, new place |
| Dark Sense | before movement | before movement | after combat |
| Decay of mines | after sweeping | after sweeping | before laying |
| Mines destroy mines | after sweeping | after sweeping | after laying, before sweeping |
| Super Refit | after ship building | after ship building | before ship building |
| Loki | three times: at the start, after the chunnel, before combat | the same | twice: at the start, after the chunnel |
| Glory Device | twice, also after the last Loki | the same | once, before the chunnel |
| Mines and factories on planets | mines at the very end | mines at the very end | before mood and taxes |
| Assimilation | before growth | before growth | after the second ship building |

With PHost the game master can switch single stages off (`PCONTROL.SRC`).

## planets.nu

**(Campaign)** means: only in games with these rules.

| Step | What happens | Good to know |
|---|---|---|
| 1 | Own orders: cargo, industry, starbases, jettison | |
| 2 | Tow locks | |
| 3–4 | Cloak; Energy Defense Field (Campaign) | |
| 5–6 | Meteor shower, wormholes | |
| 7 | Sensor Sweep and bioscan | from the old place |
| 8–9 | Loki uncovers; cloak can fail | |
| 10–11 | Super Spy Deluxe changes codes, Ion Pulse; the codes of minefields are fixed | |
| 12 | Lady Royale makes MC | |
| 13 | Mission 9 by ID: Rob Ship, Hisssss!, building fighters, Cyborg repairs itself, Dark Sense | |
| 14 | Cargo to foreign planets, ground combat, Imperial Assault | by planet number |
| 15 | Cargo to foreign ships, `gsX`, `bum`, Beam Up | |
| 16 | Alchemy | neutronium and minerals are there before the flight |
| 17–19 | Iron Lady Class Command Ship: its group moves first (Campaign) | |
| 20–22 | Selenite moves fields (Campaign); lay mines, then web mines | ships first, then starbases |
| 23 | Ion storms move, uncover, damage, drag | |
| 24 | Mine Sweep and scoop, decay, mines destroy mines, web mines drain fuel | |
| 25 | Starbases fix or recycle ships | recycling makes room before building |
| 26–28 | Priority builds, first ship building, cloning | |
| 29 | Super Refit | takes what building leaves |
| 30 | Force a Surrender | |
| 31 | Repair, `mkt`, Fighter Transfer | |
| 32 | Towing ships move | |
| 33 | Most ships move, `HYP` too | |
| 34–35 | Tantrum Liner (Campaign); Intercept moves | |
| 36–37 | Radiation in star clusters, wormholes | |
| 38–40 | Glory Device, chunnel, Loki for the second time | |
| 41 | Lorean Class Temporal Lance (Campaign) | |
| 42–45 | Orders of starbases (refuel, unload, load torpedoes), free fighters, `dmp`, repair | unloading and refuelling already at the new place |
| 46–47 | New natives; taking a ship apart (Colonize) | |
| 48–50 | Loki for the third time, Glory Device for the second time, repair | |
| 51–52 | Ship against ship; Cyborg collects debris | cloaked interceptors first |
| 53–54 | Gorbie destroys a planet (Campaign), repair | |
| 55 | Ship against planet and starbase | |
| 56–58 | Codes of minefields anew, terraforming, industry decays | |
| 59–60 | Pillage Planet, Rebel Ground Attack | |
| 61–64 | Mood, supplies, Enlighten (Campaign), taxes | taxes only above 30 |
| 65–66 | Cyborg assimilates, population grows | growth only above 69 |
| 67–70 | Overpopulation, Amorphous eat clans, riots, civil war | |
| 71–73 | Ore Condensing (Campaign), mines produce, transuranium | what is mined serves only the next turn |
| 74–77 | Second ship building, repair, autobuild | in places that combat set free |
| 78–86 | Super Spy and Explore, sight of ships and planets, Dark Detection (Campaign), shared sight, scores, messages, winner | |

## THost

After the list for version 3.22.047.

| Step | What happens | Good to know |
|---|---|---|
| 1–6 | Own orders: cargo, industry, starbases, alliance codes (`ffX`, `eeX`), jettison | |
| 7–9 | Tow locks, check for cheating, cloak | |
| 10–12 | Add-ons (AUXHOST1), meteor shower | |
| 13 | Sensor Sweep and bioscan | from the old place |
| 14–15 | Loki uncovers; cloak can fail | |
| 16–17 | Super Spy Deluxe changes codes; the codes of minefields are fixed | |
| 18 | Lady Royale makes MC | |
| 19–24 | Mission 9 by ID: Rob Ship, Hisssss!, building fighters, Cyborg repairs itself, Dark Sense | |
| 25 | Cargo to planets, ground combat, Imperial Assault | |
| 26–29 | Cargo to foreign ships, `gsX`, `bum`, Beam Up | |
| 30 | Alchemy | |
| 31–32 | Lay mines, then web mines | |
| 33 | Ion storms | |
| 34–38 | Mine Sweep and scoop, decay, mines destroy mines, new codes, web mines drain fuel | |
| 39 | Starbases fix or recycle ships | |
| 40–42 | First ship building, cloning, Super Refit | |
| 43–44 | Force a Surrender, repair, `mkt` | |
| 45–47 | Towing ships move | the Cobol makes fuel after each kind of move |
| 48–50 | Most ships move, `HYP` too | |
| 51–53 | Intercept moves | |
| 54–56 | Glory Device, chunnel, Loki for the second time | |
| 57–60 | Orders of starbases, free fighters, `dmp`, repair | |
| 61–63 | New natives, Colonize, add-ons (AUXBC) | |
| 64–66 | Loki for the third time, Glory Device for the second time, repair | |
| 67–69 | Ship against ship; Cyborg collects debris; repair | |
| 70 | Ship against planet and starbase | |
| 71–73 | Codes of minefields anew, terraforming, industry decays | |
| 74–75 | Pillage Planet, Rebel Ground Attack | |
| 76–78 | Mood, supplies, taxes | taxes only above 30 |
| 79–80 | Cyborg assimilates, population grows | growth only above 69 |
| 81–84 | Overpopulation, Amorphous eat clans, riots, civil war | |
| 85–86 | Mines produce, transuranium | |
| 87–88 | Second ship building, repair | |
| 89–98 | Super Spy and Explore, scores, add-ons (AUXHOST2), messages, saving | |

## PHost

After the manual of PHost 4.1h. Before this PHost reads the turns and carries out cargo and building. The names are those of `PCONTROL.SRC`.

| Step | Stage | What happens |
|---|---|---|
| 1 | TransferOwner | `give` and `gsX`, all at once; the ship becomes visible |
| 2–3 | LargeMeteors, MeteorShowers | meteors |
| 4 | AntiCloak_1 | Loki uncovers, by ID |
| 5 | DeluxeSuperSpy | changing codes |
| 6 | NewNativesAppear | new natives |
| 7–8 | RobMission, GamblingShips | Rob Ship; Lady Royale |
| 9–11 | CargoDump, CargoTransfer, TrimShipCargo | drops, ground combat, cargo to ships |
| 12–13 | CrewExchange, Training | exchanging and training crew |
| 14–16 | BeamTransfers, GatherMission, BeamUpCredits | `btt`, `btf`, `btm`, Beam Up, `bum` |
| 17 | MinefieldDecay | decay, even before laying |
| 18–19 | MineLaying, MinesDestroyMines | laying; hostile fields explode |
| 20–21 | MineSweeping, MinefieldScan | sweeping and reporting |
| 22–23 | WormholeScan (old), WebDraining | web mines drain fuel |
| 24–27 | MoveIonStorms to IonStormReports | ion storms move, act, are born |
| 28 | SpecialMissions_1 | Super Refit, then Hisssss! and self repair |
| 29–31 | BuildFighters, BuildTorpedoes, Alchemy | fighters, `mkt`, alchemy |
| 32–33 | ShipBuildOrders, ShipBuilding_1 | first ship building |
| 34–36 | DumpOldBaseParts, BaseMissions_1 | `dmp`; fix, recycle, Force a Surrender |
| 37–38 | SupplyRepair_1, BoardingParties | repair; Tow Capture |
| 39 | FreeFighters | free fighters |
| 40–41 | TowResolution, Movement | first all by ID, then Intercept; mine hits on the way |
| 42–44 | GloryDevices, Chunneling, AntiCloak_2 | Glory Device, chunnel, Loki for the second time |
| 45–47 | ColonizeMission, SupplyRepair_2, BaseMissions_2 | Colonize, repair, refuel and unload |
| 48–49 | Combat, SupplyRepair_3 | all combat, then repair |
| 50–52 | Terraforming, WormholeScan, SensorSweep | Sensor Sweep from the new place |
| 53 | SpecialMissions_2 | Pillage Planet and Rebel Ground Attack, then Dark Sense |
| 54 | PlanetaryProduction | mines, factories, transuranium |
| 55–58 | PlanetaryHappiness, Taxation, Growth, Losses | mood, taxes, growth, losses |
| 59 | ShipBuilding_2 | second ship building |
| 60 | Assimilation | Cyborg assimilates |
| 61–63 | SuperSpyMission, ShipExploration, Experience | Super Spy, Explore, experience |

## Sources

- planets.nu: [Host Order](https://help.planets.nu/host-order), with a short version there as well
- THost: [Host Order 3.22.047](https://www.vgaplanets.ca/hostorder.txt), after Donovan’s VGA Planets Helppages
- PHost: [PCONTROL](http://www.phost.de/phost4doc/pcontrol.html#quickie), as of PHost 4.1h
