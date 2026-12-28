# Tips and tricks

Click a topic to jump to it; **Contents** at the top opens the same list.

**Topics:** [General](#general) · [Planets and economy](#planets-and-economy) · [Debris disks](#debris-disks) · [Starbases](#starbases) · [Ships and movement](#ships-and-movement) · [Combat and tactics](#combat-and-tactics) · [Mines and web mines](#mines-and-web-mines) · [Friendly codes](#friendly-codes) · [Hiding and scouting](#hiding-and-scouting) · [Diplomacy](#diplomacy)

**Races:** [Federation](#federation) · [Lizards](#lizards) · [Birds](#birds) · [Fury](#fury) · [Privateers](#privateers) · [Cyborg](#cyborg) · [Crystals](#crystals) · [Empire](#empire) · [Robots](#robots) · [Rebels](#rebels) · [Colonies](#colonies) · [Horwasp](#horwasp)

The tips hold for **THost, PHost and planets.nu**. Only where this is not so a mark says it, for example **(planets.nu only)**. **(Campaign only)** means: planets.nu, a game with Campaign rules, and the race has the advantage.

## General

### Know the order of the turn

Nearly every trick rests on what the host works out first. Roughly in this order:

- Moving cargo, giving ships away with `gsX`, Rob Ship.
- Laying mines, then Mine Sweep. Both happen **before** the ships move, so at the old place.
- Super Refit and ship building.
- Movement: tows first, then the others, Intercept last. After that the chunnel.
- Combat, then Pillage Planet and Rebel Ground Attack.
- The planets come last: mining, taxes, growth.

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

Ships with 200 kt hull mass or more, and also Neutronic Fuel Carrier, Large Deep Space Freighter, Super Transport Freighter and Chameleon Class Freighter are destroyed when they enter. Only the Evil Empire takes everything in, see [Empire](#empire). Tows break at the edge, and with `HYP` you get in but not out.

## Starbases

### Tech 10 from natives: they must be there first

Amphibian, Ghipsoldal, Humanoid and Siliconoid raise a tech level to 10 only when the starbase is **built**. If the natives come later, nothing changes. The other way round: once built, the level stays, even if the natives are gone. So build first, assimilate afterwards.

### Damage costs technology – for good

A damaged starbase loses tech levels. Repairs remove the damage but do not bring the technology back; you have to pay for it again. So a short attack on a starbase that builds is worth it even if it does not fall.

### Cloning in games with ships per planet

*planets.nu only*

If the game has a limit per player (planet limited ships), only your own limit counts for building. For **cloning** the limit of the whole game counts as well: once it is reached, no ship is cloned. Shift+F11 and the build page tell you.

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

## Federation

- **Low number first:** Super Refit goes in the order of ship numbers. The ship that should get the best set of weapons needs the lowest one.
- **Super Refit only with a full set:** the ship gets the best **complete** set of engines, beams and torpedo tubes. The old weapons come off in any case, and a ship that was only partly armed may end up with none. Count before you refit. **(planets.nu only)**
- **Sharing torpedoes:** the first ship also loads the matching torpedoes of the starbase until its hold is full. If several ships should get some, fill the hold of the first with supplies beforehand. **(planets.nu only)**
- **New ships come first:** a starbase builds first and refits afterwards. A new ship can take the parts away from the Super Refit. **(planets.nu only)**
- **Missouri Class Battleship instead of Nova Class Super-Dreadnought before the ship limit:** less than half the minerals per ship. The Nova follows after the limit, when build slots are scarcer than minerals.
- **Against heavy carriers:** Missouri, Missouri, Kittyhawk has proved itself. Simulate the order first and fix it with number codes.
- **Enhanced Recycle:** VPA64 gives the return as measured in real games; it is a little less than on the help page. **(Campaign only)**

## Lizards

- **Hisssss! works before taxes:** it lifts the mood before taxes are taken. You can tax higher in the same turn. Growth itself does not get faster.
- **For friends too:** Hisssss! also works at planets of allies – good for a trade.
- **Not too many ships:** the game settings say how many ships count per planet. **(planets.nu only)**
- **Chameleon Class Freighter:** it only pretends to be another ship class. Name, number and **mass** stay real. Load it so that the mass fits the false class. **(planets.nu only)**

## Birds

- **Only one ship with the target code:** if Super Spy Deluxe should force a code on a planet, give it to one ship. All others carry a code starting with `x`, or they overwrite each other.
- **Check the primary enemy:** Cloak with a primary enemy means fighting. The most common mistake of the Birds.
- **Cloak and Intercept:** use this mission of your own for intercepting, not the ordinary Intercept. Only with it does the ship cloak again after the fight. **(planets.nu only)**
- **Capturing a Super Star Destroyer:** take X-Ray Laser beams and Gamma Bomb torpedoes; both kill crew and do little damage. The Super Star Destroyer must have no fighters left. Simulate it first.

## Fury

*With THost and PHost the race is called The Fascists. In Campaign games with the advantage, Pillage Planet is called Plunder Planet.*

- **Getting rid of Amorphous natives:** drop 1 clan and use Pillage Planet in the same turn. It comes before the Amorphous eat the colonists, and it is one of the few ways to reduce them at all.
- **Pillage Planet hits everybody:** your own planets and those of allies as well; no treaty protects. VPA64 warns you.
- **Sharing the loot:** money and supplies go to your ships in orbit, lowest number first. When the holds are full, supplies become money. Only one ship per planet and turn carries out the mission.
- **Repairs included:** Pillage Planet comes after combat. With the supplies on board the ship repairs itself.
- **Glory Device without fuel:** `pop` works without fuel, and so does `trg` with a primary enemy. With mission KILL!!! it needs fuel. **(planets.nu only)**
- **Supplies against your own bang:** supplies on board the escorts repair the damage before combat.
- **Saber Class Frigate instead of D19b Nefarious Class Destroyer in a pack:** the Saber does only half the damage to your own ships (10 instead of 20 %).
- **Shield Generator:** needs fuel; the engines of the fighting ship count. **(Campaign only)**

## Privateers

- **Two ships for a fat prize:** Rob Ship fails in about 1 % of the cases. For a target that matters plan two ships.
- **Low numbers are worth gold:** Rob Ship goes in the order of ship numbers. With low ones you are ahead of a second Privateer and of those who want to break free.
- **Capturing without moving:** the Tow mission is enough to take a ship over, you need not fly.
- **Towed ships with Gravitonic Accelerators:** their warp counts only once when they try to break free. A target with warp 9 and a far waypoint can escape. **(planets.nu only)**
- **No Rob Ship in a protofield:** if the target is in a protofield of the Horwasp that exists at the start of the turn, your ship is destroyed. VPA64 warns you. **(planets.nu only)**
- **Pleasure Planet on a home world:** lowers the natives by 3 each turn. **(Campaign only)**

## Cyborg

- **New codes for all Firecloud Class Cruisers each turn:** if an old code is left that still points at a target, a fleet that has just arrived jumps on at once.
- **Whoever should stay goes to the warp well:** own ships at the place always jump along. A ship beside the planet, in the warp well, stays.
- **Starbase first, assimilate later:** a single clan of natives is enough for tech 10. Build the starbase before it is gone.
- **Leave room in the hold:** after combat a cube collects fuel and minerals of the beaten ship, but only as far as there is room.
- **Ion storm:** ships are damaged and moved first, then they jump. After the drift they may no longer be at the Firecloud. **(planets.nu only)**
- **Stargate:** best in a nebula. Each Firecloud in the field can move and jump in the same turn. **(Campaign only)**

## Crystals

- **Change your web mines a little each turn:** a few light years more or less, for example with an Opal Class Torpedo Boat. Otherwise the enemy knows the edge and sweeps from outside without danger.
- **Scoop with a low number:** `msc` goes in the order of ship numbers.
- **Mark 7 Photon instead of Mark 4 Photon:** needs fewer minerals per mine.
- **An alliance in one direction is enough:** whether somebody may pass your web mines depends only on what **you** grant him. **(planets.nu only)**
- **As an enemy:** let a small ship with just enough fuel tow the ship with Mine Sweep. If the field drains it, little is lost.
- **As an enemy:** Cloak does not help against web mines; the chance stays 5 % per light year. **(planets.nu only)**

## Empire

- **Imperial Assault:** the Super Star Destroyer needs 10 clans and fuel, and must not be damaged. It can arrive empty and be fuelled next turn by your **own** cloaked ship.
- **No primary enemy for the Super Star Destroyer:** otherwise it fights instead of landing, and with damage there is no Imperial Assault.
- **Fighter Transfer:** reaches 200 ly. A row of starbases carries fighters right across the empire. **(planets.nu only)**
- **Debris disks:** your ships may enter but can hit debris – the faster, the likelier. Warp 5 at most, and take supplies for repairs. **(planets.nu only)**
- **Aggregator Class Interdictor:** enemies fly straight at it to get rid of the field. Two ships that cover each other last longer. **(planets.nu only)**
- **Intercept Interference** now belongs to the Moscow Class Star Escort, no longer to the Super Star Cruiser. **(planets.nu only)**
- **Gorbie Class Battlecarrier on the left or the right?** On the left it does better against carriers and worse against torpedo ships. Press Tab in the combat simulator to try both sides.
- **Compare Dark Sense:** VPA64 shows the difference to the last report of the same planet. 400 kt less fuel: big ships have been fuelled. Minerals jump: a Merlin works there. Minerals and money gone: something was built.

## Robots

- **Cat's Paw Class Destroyer:** known as the workhorse of the Robots.
- **Small fields early:** Robots get four mines where others get one. A few torpedoes already secure a whole planet.
- **Dense Minefields** only pay with more than 22500 mines per field. **(Campaign only)**

## Rebels

- **Rebel Ground Attack on your own planets:** it hits your own planets and those of allies too, no treaty protects. Some make use of it: if all colonists are lost, their mood starts anew at the next landing, that of the natives does not.
- **Falcon Class Escort under the Energy Defense Field:** `EDF` prevents attacks in orbit, and the Falcon can hide under it. The planet needs 20 posts and burns 25 kt fuel each turn. **(Campaign only)**

## Colonies

- **Fighters sweep after the beams:** with Mine Sweep the beams go first, then the fighters take the rest. At planets.nu this works with protofields, too.
- **Iron Lady Class Command Ship:** the ships at the place of a Command Ship move before Lay Mines and Mine Sweep. So both already work at the new place; the preview in VPA64 does the same. Ships that tow, are towed or have Intercept are not included. **(Campaign only)**

## Horwasp

*planets.nu only. Against the Horwasp and with them.*

- **Code 000 against Stingers:** gives you the right side in combat.
- **Rob Ship:** safe only if there is no protofield at the start of the turn.
- **No fuel, no ship:** a Horwasp ship without fuel perishes.
- **Tow rocks instead of shooting at them:** a thrown rock can be pulled away.
- **Web mines stop ships but not pods.** An Aggregator Class Interdictor stops pods.
- **Scratch first:** just 1 clan less lowers the tech from 10 to 9. A small fight beforehand makes the big one easier.
