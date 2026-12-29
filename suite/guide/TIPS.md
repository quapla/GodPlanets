# Tips and tricks

Click a topic to jump to it; **Contents** at the top opens the same list.

**Topics:** [General](#general) · [Planets and economy](#planets-and-economy) · [Debris disks](#debris-disks) · [Starbases](#starbases) · [Ships and movement](#ships-and-movement) · [Combat and tactics](#combat-and-tactics) · [Mines and web mines](#mines-and-web-mines) · [Friendly codes](#friendly-codes) · [Hiding and scouting](#hiding-and-scouting) · [Diplomacy](#diplomacy) · [Sources](#sources)

**Races:** tips for each race and the comparison who against whom have their own page: [Races](RACES.md).

The tips hold for **THost, PHost and planets.nu**. Only where this is not so a mark says it, for example **(planets.nu only)**. **(Campaign only)** means: planets.nu, a game with Campaign rules, and the race has the advantage.

## General

### Know the order of the turn

Nearly every trick rests on what the host works out first. The order for planets.nu, THost and PHost, and what follows from it, has its own page: [Host order](HOSTORDER_EN.md).

### Low and high ship numbers

Many things go in the order of ship numbers: Tow, Rob Ship, Lay Mines, Mine Sweep, Super Refit. So an old ship with a low number is often worth more than its technology suggests. Think about what it could do before you scrap it.

### Before you send the turn: Shift+F11

The list of common mistakes finds most of what one overlooks after a long session: ships without fuel, attacks on your own planets, forgotten primary enemies. Whatever does not interest you can be switched off line by line.

## Planets and economy

### The first 15 turns

- Turn 1: tax the home world hard, build a large freighter, move colonists out.
- Second starbase around turn 4 to 7, an early Merlin, three starbases by turn 15.
- On rich planets build mines with money right away, not by way of factories.

### Taxes go in steps

Happiness changes in whole steps only. So two tax rates sometimes have the same effect, around “no change” even three. Always take the highest of them: more money, same trouble. It pays most with few colonists on the planet.

### When “growth+” does not fit

It pays over many turns. It is less good in short games, when you need ships at once, on very hot or cold planets, and above 6.6 million colonists, who then grow only half as fast.

### Tax and move on

A full large freighter lands on a planet with natives, taxes them once down to about 40 and flies on with the money and the colonists.

### Terraformers: how far?

- **Rescue first:** cold planets to 15 degrees, hot ones to 84. Only in between do colonists grow, outside they die out.
- **Then 38 or 62 degrees will do:** there they already grow at 93 % of the speed at 50 degrees.
- **All the way to 50** only where many colonists should live: at 50 degrees there is room for 10 million, at 30 degrees for 8.1 million, at 80 degrees for 5.9 million.
- **Exceptions:** the Rebels do without up to 19 degrees. The Crystals want it hot, best 85 to 100 degrees.
- **Where first?** To planets near home, then to the front, where a starbase needs many clans.

After the forum (commanderkoski, Psydev, Dioxymoronic, Pitard); the numbers are worked out again.

### Where to use Hisssss! and Enlighten

Both pay most where many natives live, best of all with Insectoids (double tax). The government at the start hardly matters. Enlighten exists **at planets.nu only**.

### How many defense posts?

There are steps at which a few more posts pay:

| Posts | What changes |
|---|---|
| 0 | Enough as long as you have at most 15 factories and 20 mines: a Sensor Sweep reports nothing then. |
| 10 | Destroy a PL21 Probe in 100 of 100 fights in the combat simulator, even without a starbase. The 21 that people often name are not needed against it. |
| 16 | No Sensor Sweep reports the industry any more. Each post lowers the chance by about 6.7 %; with 15 a small rest remains. **(planets.nu only)** |
| 20 | Ordinary bioscanners learn neither climate nor natives. |
| 21 | The planet fights with 5 fighters instead of 4. |
| 31 | The Ion Pulse against Super Spy is possible: about 20 % chance, costs 10 posts and decloaks all ships in orbit. If the spy plants a code `mfX`, it always comes. **(planets.nu only)** |

Posts do not hide the industry from a ship in orbit. Dark Sense sees everything anyway.

### Do not tax front planets down to 40

*planets.nu only*

If a planet fights, the happiness of its people drops by 10. A planet with `NUK` or `ATT` taxed down to exactly 40 has riots after the first attack. Leave some room there.

### Few colonists? Leave out the last percent of tax

A small number of clans cannot collect all of the tax. The last percent then annoys the natives without bringing money. Alt-R (“growth”, “growth+”) leaves it out if one percent less makes them happier.

## Debris disks

*planets.nu only*

### Settling planetoids

**Rule of thumb: 60 % clans, 40 % supplies, and as many factories as possible next turn.** A Medium Deep Space Freighter (MDSF) with 200 kt is then just enough for 10 planetoids.

| | Clans | Supplies | MC | Factories on turn 2 | what stays |
|---|---|---|---|---|---|
| per planetoid | 12 | 8 | 21 | 7 | 7 clans, +6 supplies per turn |
| MDSF, shared by 10 | 120 | 80 | 210 | 70 | 10 colonies |
| MDSF, all on one | 120 | 80 | 234 | 78 | 88 clans, +77 supplies per turn |

- **Factories are a must:** without them the colony dies out. Each costs 3 MC and 1 supply, so beam the MC down at once. They take no cargo room.
- **Do not save on factories:** with 10 clans, 8 supplies and only 4 factories, 5 clans and +3 supplies stay. With 7 factories (21 MC) it is 6 clans and +5.
- **Do not spend too early:** in the first turns do not fetch supplies or put them into mines. The store feeds the clans, one for every 4 supplies.
- **Mining Station:** 500 clans live there without supplies. It costs 480 MC, 70 Duranium, 242 Tritanium and 160 Molybdenum.
- **Exceptions:** Fury, Robots, Rebels and Colonies keep 60 clans without supplies above 80 degrees, the Rebels even 90,000 up to 19 degrees.

Worked out by the rules of the planets.nu client. When you beam down to a planetoid, VPA64 shows how many clans stay with how many factories.

### Who may enter?

Ships with 200 kt hull mass or more, and also Neutronic Fuel Carrier, Large Deep Space Freighter, Super Transport Freighter and Chameleon Class Freighter are destroyed when they enter. Only the Evil Empire takes everything in, see [Empire](RACES.md#empire). Tows break at the edge, and with `HYP` you get in but not out.

## Starbases

### Tech 10 from natives: they must be there first

Amphibian, Ghipsoldal, Humanoid and Siliconoid raise a tech level to 10 only when the starbase is **built**. If the natives come later, nothing changes. The other way round: once built, the level stays, even if the natives are gone. So build first, assimilate afterwards.

### Damage costs technology – for good

A damaged starbase loses tech levels. Repairs remove the damage but do not bring the technology back; you have to pay for it again. So a short attack on a starbase that builds is worth it even if it does not fall.

### Cloning in games with ships per planet

*planets.nu only*

If the game has a limit per player (planet limited ships), only your own limit counts for building. For **cloning** the limit of the whole game counts as well: once it is reached, no ship is cloned. Shift+F11 and the build page tell you.

### The build queue: PQ and PPQ

*planets.nu only, games with a common ship limit. Production Queue (PQ) and Planetary Production Queue (PPQ); PPQ has been usual in standard games since 2021.*

**How the host works it out:**

- **Before the limit** each starbase builds its ship without points. A starbase without a build order brings 2 priority points instead.
- **At the limit** a build costs 1 point plus 1 for each started 50 kt of hull mass, 21 at most. `pb1` to `pb9` set the order.
- **PPQ: free places come without points** when the number of ships falls below the limit. At least 10 builds are shared out by the share of planets. So more planets mean more ships.
- **`rb1` to `rb9` (PPQ only)** tell which starbase gets such a free build. Without a code it goes to the heaviest hull.
- **More points:** 1 per recycled ship, 1 per Glory Device, 2 for a destroyed starbase if the planet is yours at the end of the turn.

**How to use it** (forum: commanderkoski, Dioxymoronic, Koshling, McNimble, after an idea of Kjn):

- **Many starbases early, then save points.** This pays as long as a new starbase brings more points until the limit than a ship costs afterwards.
- **Before the limit the big and the useful ships:** carriers, Merlins, freighters cost no points now.
- **At the limit spend at once and attack** instead of hoarding points: then the others have to use theirs up as well, and your neighbour meets new ships. Not everybody finds the attack always right, it depends on the game.
- **Always keep a build order with `rbX` ready.** Without an order your free build goes to somebody else.
- **PPQ: recycle together.** Scrap cheap ships at one blow until the number is below the limit, and build big ships with `rbX` without points. By surprise, so that the others have nothing prepared.
- **Who gains:** races with heavy carriers, because their hulls cost many points. Small, strong ships get along well with points, too.

### At the ship limit: a Merlin for points

When the common ship limit is reached, only players with priority points build. Who destroys a ship in combat gets 1 point for each 100 kt of hull mass or part of it, a build costs 1 point for each 50 kt or part of it. `Alt+B` shows both: on planets.nu at the bottom for the chosen hull (`PP: kill 10, build 20`), with THost beside each hull. `10/19` at the Merlin Class Alchemy Ship means 10 points for the kill, 19 for the build. On planets.nu with the Production Queue a build costs one point more, this is included.

This led to **Merlin queue control** (described by Emork, Planets Magazine 2013): you shoot down your own Merlin as an enemy ship.

- You need a prisoner: a foreign ship without fuel, on tow, with 1 clan of yours aboard.
- Your Merlin is at the same place with `gsX` and the race of the prisoner. Your carrier beside it is set to Kill. Beams and torpedoes easily capture the empty Merlin instead of destroying it.
- During the host run the Merlin changes its owner and is destroyed: 10 points and a free slot. That is enough for three Cobol Class Research Cruisers or two Ill Wind Class Battlecruisers.
- Privateers and Crystals set `nbr` at the tug, else they capture the prisoner themselves.
- Never fly a ship with clans to the prisoner if the enemy can use it, and keep a second one ready.

**Experience from the forum** (planets.flarum.cloud, “Ethicality of Merlin queue control” and “What is your approach to PPQ”):

- **Build the Merlins to be sacrificed before the limit:** StarDrive 1, no beams. Then they cost no points and do not fight back. Privateers give them one beam so that they can rob until then.
- It pays most for races with small, good ships: Privateers, Lizards, Crystals, Birds, Fury. A Crystal player got about five fully equipped Sky Garnets for one Merlin. You can also leave the kill to an ally, then the ally gets the points.
- The newer queue with `rbX` and the setting that `gsX` must match on both sides are meant to weaken the trick. Whether they stop it altogether stayed open there. Try it with one ship before you rely on it.
- **Is it fair?** This is disputed. Some call it a dirty trick against the spirit of the game, others a legal use of the rules as in board and card games. Among friends, agree on it before the game.

It does **not** work where each player has an own limit by planets (planets.nu, Planets Limit Ships, also in the Home Sector). There are no points there, and the line in `Alt+B` is missing. With PHost all depends on the settings of the host, so VPA64 shows nothing there.

### Beware of Force a Surrender

If a foreign starbase has the order “Force a Surrender”, a ship with the same code gives itself up. More about this under [Friendly codes](#friendly-codes).

## Ships and movement

### Do not show where you are going

If your turn ends in open space and the waypoint is further on, the enemy sees where you want to go. Set the waypoint only as far as this turn goes, and the rest next turn.

### Intercept at warp 0

A ship with Intercept and warp 0 stays where it is. Next turn its waypoint shows where the target was last seen. Good for ships that wait anyway.

### Avoid being towed: tow something yourself

Tows go in the order of ship numbers. A ship with a low number that tows something itself – 1 ly is enough – is gone before a ship with a higher number can grab it.

### Avoid being towed: intercept something far away

A ship with two engines and enough fuel breaks free if its waypoint is far enough away. What counts is the waypoint, not the way it really goes. So set Intercept on a ship that is more than 81 ly away and coming towards you, for example one with `HYP`: you break free and hardly move. Against a ship with Gravitonic Accelerators and the same warp this does not help.

### Giving ships away with gsX

- The receiver needs a ship with **at least one clan** on board at the same place. You cannot see whether there is one – so beam one over yourself to be safe. This happens before the ship is given away.
- The ship changes hands before it moves. Primary enemy and Cloak stay set for this turn, the mission is cleared.
- X is the number of the **player**, not of the race. VPA64 shows the name behind the code: `gs7 (name)`. **(planets.nu only)**
- If “Must Match GSx” is switched on, the ship of the receiver must have the same code, upper and lower case included. **(planets.nu only)**

### Cargo for cloaked friends

*planets.nu only*

Cargo beamed to a cloaked foreign ship does not arrive, not even with a Full Alliance. The receiver has to stay uncloaked for a turn. Money with `btm` works anyway.

### Aggregator Class Interdictor

*planets.nu only*

Own ships and allies from Share Intel on move freely, however light they are. Nobody can tow inside the field, not even you. A tow coming from outside breaks at the edge, and the towed ship is left there.

## Combat and tactics

### Who fights first?

Ships with a number as code come first, the smallest in front. Give your best ship the code `001` if it should fight first, or a decoy if the enemy should wear himself out on it.

After that it goes on like this **(planets.nu only)**, the lowest ship number first in each group:

- Ships with mission KILL!!! **and** a primary enemy.
- Ships with KILL!!! only.
- Ships with a primary enemy only.
- All others.

The ship list sorted by “Battle Order” shows exactly this order.

### Priority intercept comes before everything

A ship with a cloaking device, mission Intercept and the race of the target as primary enemy attacks **before** all other fights at that place. An escort does not help the target. If several ships do this, the one with the **highest** number fights first, and codes do not change it **(planets.nu only)**.

Protection for a valuable ship: have it towed without fuel – an empty ship is not attacked. This does not help against the Birds.

### Fighters against heavy ships

*planets.nu and THost only*

From 320 kt combat mass on, fighters no longer kill crew and do only 1 % damage per hit. If you want to capture with carriers, look for lighter targets.

### Cloak with a primary enemy

A cloaked ship with a primary enemy attacks as soon as it meets that race. Often it was simply forgotten.

### A planet with NUK and a towed prize

If you tow a foreign ship without fuel to your planet in order to take it over, the planet must not have `NUK`: it would shoot at it. `ATT` is harmless, it only fires at ships with fuel.

### A single Super Star Destroyer

If one comes at you without escort and without fuel, a cloaked ship often flies with it. It gives it fuel at the target, and the starbase falls without a fight. Mines and a Loki Class Destroyer help.

## Mines and web mines

### Web mines: which alliance protects you?

*planets.nu only*

What counts is the level the **owner of the web mines grants you**, not the level you grant him. How much is needed is set for each game under “Other Rule Options”, separately for two things:

- **Diplomatic web immunity** – your ship hits no web mine while it moves: depending on the game from Safe Passage, from Share Intel, only with a Full Alliance, or never.
- **Diplomatic web drain immunity** – the field drains no fuel: the same level as above, or already from Safe Passage.

Two cases are common:

- **Normal:** only a Full Alliance protects against hits, Safe Passage already protects against the drain. So with Safe Passage alone you can still get stuck.
- **Classic rules:** Safe Passage protects against both.

For normal mines Safe Passage is always enough.

### Mine Sweep: high numbers in front

Sweeping goes in the order of ship numbers. If the low numbers at the edge sweep first, the field shrinks and the high ones no longer reach it. Put high numbers far forward, low ones behind.

### Going round web mines

*planets.nu only*

No mines can lie in star clusters and debris disks. An attack through the gap between them saves a lot of sweeping.

### Small fields keep raiders away

Even 10 torpedoes per planet make raids by Privateers expensive. Whoever lays no fields is visited first.

### A new field next to an old one

*planets.nu only*

The host looks for your field whose **middle** is closest. If your ship is inside that field, it grows. If it is not inside, a new one is made.

This is how you get many small fields instead of one big one: lay a small one beside it first. Whatever you then lay closer to its middle, but outside of it, becomes a field of its own again – even in the middle of the big one. Many small fields cost the enemy more ships for sweeping.

### How dangerous is the field?

*planets.nu only*

VPA64 shows a line **Mines** for your own ship: how many light years of this turn go through foreign fields, and how likely a hit is. When you measure with the space bar, the chance for each warp stands beside it. Normal mines hit on about 1 % of the light years, web mines on 5 %. Against normal mines Cloak hardly helps either: counts from real games show about 1 % for cloaked ships as well.

### Mine Sweep: up to just under 6 light years

*planets.nu only*

Normal mines can be swept from outside, up to just under 6 ly from the edge – a little farther than the 5 ly usually given. For web mines you practically have to be at the edge (under 1 ly). If you want to protect your field, use the same number.

## Friendly codes

All codes with explanations are on a page of their own, **Help files → Friendly Codes**. This part is about what you can do with them. THost is the original `HOST.EXE`, PHost the Portable Host (as of 4.1h).

### A minefield takes the code of a planet

A minefield has no code of its own. What counts is the code of the planet that belongs to the owner of the field and lies closest to its middle. Whoever changes that planet changes the field as well. Ships with exactly this code fly through safely.

### The master code for all fields

*planets.nu only*

A planet with `mf` and any third character gives all your fields this code as well. If several planets have such a code, the one with the **highest number** counts. Keep an eye on it: Birds can plant one on you with Super Spy Deluxe.

### Think of the minefield

*planets.nu and THost only*

The code of the planet also counts for your field nearby. If it says `mkt`, `bum` or `dmp`, the enemy may get through with it.

### Same code: beaming up is allowed

If your ship is at a foreign planet and both have the same code, the Beam Up missions (Gather …) can fetch cargo from there. Upper and lower case must be the same. With PHost, codes with a special effect (e.g. `mkt`) never count as equal.

### Careful: same code at a foreign starbase

If the starbase has the order “Force a Surrender”, a ship with the same code gives itself up – it then belongs to the enemy. So before beaming up, think about whether a starbase could be there.

### Never write `mkt` the same way

*planets.nu and THost only*

Upper and lower case do not matter for special codes, but they do when compared with a foreign code. Whoever always writes `mkt` in lower case is easy to guess: a starbase with “Force a Surrender” and `mkt` can take the ship. Write `MkT` or `mKt`, and vary it.

### Super Spy: a leading X leaves the planet alone

Birds on Super Spy can force their own code on the planet (Super Spy Deluxe). If the code of the **ship** starts with `X` or `x`, they do not; the planet is still spied on.

### Alliance with ffX

*THost only*

`ffX` on a ship offers race X an alliance (1–9, `a` = Rebels, `b` = Colonies). It is valid once the other side has set its code too. One turn is enough: after that the alliance stays until somebody ends it with `eeX`. PHost uses commands like `allies add 5` for alliances, planets.nu the diplomacy screen.

## Hiding and scouting

### Hiding the industry

With enough defense posts no Sensor Sweep reports factories and mines any more. All steps are under [How many defense posts?](#how-many-defense-posts). The owner can always be seen.

### Planets in a nebula

*planets.nu only*

Ordinary bioscanners and Sensor Sweeps do not work on planets in a nebula. Advanced bioscanners (Pawn Class Baseship and Robots) see them anyway.

### An alarm for cloaked ships, 1 MC

Leave 1 MC on an unimportant planet and set `bum`, or 1 MC on a ship and set `btm`. If the money is gone, a foreign ship was there. Allies set it off as well. Change the code again afterwards.

### The military score gives builds away

*planets.nu only*

It counts money plus 5 x minerals. If it jumps on turn 2, your neighbour has built a warship. If it stays the same, it was freighters.

## Diplomacy

### Treaties

Write down the border, the last turn and the notice period, and keep to them. An attack should be over in 10 to 15 turns, or helpers will gather.

### An alliance works in one direction only

*planets.nu and PHost only*

What you grant protects the other player – not you. Always check what the **other** one has granted you. VPA64 shows both directions and can colour allies by itself.

### Who knows whom?

*planets.nu only*

In the player profile **W** shows who has played with whom before. Choose a pair with the arrow keys; **Enter** shows the games they had together, **T** the turns in which both really were there at the same time. People who often play together are more likely to be allies.

## Sources

Thanks to everybody who shared what they know. We summed up and did not copy; mistakes in doing so are ours.

- PlanetsCon LIVE: [talks 2019 to 2026](https://www.planetscon.live/). From there, for example, taxes in steps, the first 15 turns, move through and collect, the 1 MC detector, the main code for all fields and treaties
- Discord of planets.nu, mainly the channels “basic strategy” and “general help”: avoiding tow, cargo to cloaked friends, damage costs tech, front planets, a new field beside an old one
- Help of planets.nu: [Host Order](https://help.planets.nu/host-order), [Minefields](https://help.planets.nu/minefields), [Defense Outposts](https://help.planets.nu/defense-outposts), [Nebulas](https://help.planets.nu/nebulas), [Debris Disks](https://help.planets.nu/debris-disks), [PQ](https://help.planets.nu/queue-pq) and [PPQ](https://help.planets.nu/queue-ppq), [Cloak and Intercept](https://help.planets.nu/cloak-intercept), [Military Score](https://help.planets.nu/military-score)
- Build queue: commanderkoski, Dioxymoronic, Koshling, Psydev, McNimble: [What is your approach to PPQ?](https://planets.flarum.cloud/d/53)
- Merlin Queue Control: Emork: [Confessions of a Queue Controller](https://planetsmagazine.com/2013/05/04/confessions-of-a-queue-controller/), Planets Magazine 2013; commanderkoski, Sibiryak, Pitard, Koshling and others: [Ethicality of Merlin queue control](https://planets.flarum.cloud/d/54)
- Terraformers: commanderkoski, Psydev, Dioxymoronic, Pitard: [How do you use terraformers?](https://planets.flarum.cloud/d/12)
- Who knows whom: idea from the Player Affinity Tool by derblondehans and Whisperer
- Anything not covered there: own research or unknown
