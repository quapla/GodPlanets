# Tips and tricks

## Friendly codes: general rules

THost is the original `HOST.EXE`, PHost the Portable Host (as of 4.1h).

### A minefield takes the code of a planet

A minefield has no code of its own. What counts is the code of the planet that belongs to the owner of the field and lies closest to its middle. Whoever changes that planet changes the field as well. Ships with exactly this code fly through safely.

*Holds for: THost, PHost, planets.nu*

### Same code: beaming up is allowed

If your ship is at a foreign planet and both have the same code, the beam up missions (Gather …) can fetch cargo from there. Upper and lower case must be the same.

*Holds for: THost, PHost, planets.nu*

- **PHost:** codes with a special effect (e.g. `mkt`) never count as equal.

### Careful: same code at a foreign starbase

If the base has the order “Force a Surrender”, a ship with the same code gives itself up – it then belongs to the enemy. So before beaming up, think about whether a base could be there.

*Holds for: THost, PHost, planets.nu*

### Super Spy: a leading X leaves the planet alone

Bird ships on Super Spy can force their own code on the planet (Super Spy Deluxe). If the code of the **ship** starts with `X` or `x`, they do not; the planet is still spied on.

*Holds for: THost, PHost, planets.nu*

### Alliance with ffX

`ffX` on a ship offers race X an alliance (1–9, `a` = Rebels, `b` = Colonies). It is valid once the other side has set its code too. One turn is enough: after that the alliance stays until somebody ends it with `eeX`.

*Holds for: THost*

- **PHost:** does not know `ffX`; alliances are made there with commands like `allies add 5`.
- **planets.nu:** does not have `ffX` in its list of friendly codes.

## Web mines at planets.nu: which alliance protects you?

What counts is the level the **owner of the web grants you**, not the level you grant him. How much is needed is set for each game under “Other Rule Options”, separately for two things:

- **Diplomatic web immunity** – your ship hits no web while it moves: depending on the game from Safe Passage, from Share Intel, only with a Full Alliance, or never.
- **Diplomatic web drain immunity** – the web drains no fuel: the same level as above, or already from Safe Passage.

Two cases are common:

- **Normal:** only a Full Alliance protects against hits, Safe Passage already protects against the drain. So with Safe Passage alone you can still get stuck in the web.
- **Classic rules:** Safe Passage protects against both.

For normal mines Safe Passage is always enough.

*Holds for: planets.nu*

## Economy

*This section and the ones below come mostly from talks by experienced players (PlanetsCon 2019 to 2026). They are for planets.nu.*

### Taxes go in steps

Happiness changes in whole steps only. So two tax rates sometimes have the same effect, around “no change” even three. Always take the highest of them: more money, same trouble. It pays most with few colonists on the planet.

### When “growth+” does not fit

It pays over many turns. It is less good in short games, when you need ships at once, on very hot or cold planets, and above 6.6 million colonists, who then grow only half as fast.

### Tax and move on

A full large freighter lands on a planet with natives, taxes them once down to about 40 and flies on with the money and the colonists.

### Where to Hiss and Enlighten

Both pay most where many natives live, best of all with Insectoids (double tax). The government at the start hardly matters.

### The first 15 turns

- Turn 1: tax the home world hard, build a large freighter, move colonists out.
- Second base around turn 4 to 7, an early Merlin, three bases by turn 15.
- On rich planets build mines with money right away, not by way of factories.

## Hiding and scouting

### 16 defense posts hide the industry

From 16 factories or 21 mines on, a sensor sweep can report the industry. With 16 defense posts the chance is zero. The owner can still be seen, and Dark Sense sees everything anyway.

### Do not show where you are going

If your turn ends in open space and the waypoint is further on, the enemy sees where you want to go. Set the waypoint only as far as this turn goes, and the rest next turn.

### Intercept at warp 0

A ship with Intercept and warp 0 stays where it is. Next turn its waypoint shows where the target was last seen. Good for ships that wait anyway.

### A cloaker alarm for 1 MC

Leave 1 MC on an unimportant planet and set `bum`, or 1 MC on a ship and set `btm`. If the money is gone, a foreign ship was there. Allies set it off as well. Change the code again afterwards.

## Friendly codes against planets.nu players

### Never write `mkt` the same way

Upper and lower case do not matter for special codes, but they do when compared with a foreign code. Whoever always writes `mkt` in lower case is easy to guess: a base with “Force a Surrender” and `mkt` can take the ship. Write `MkT` or `mKt`, and vary it.

### Think of the minefield

The code of the planet also counts for your field nearby. If it says `mkt`, `bum` or `dmp`, the enemy may get through with it.

### The master code for all fields

A planet with `mf` and any third character gives all your fields this code as well. If several planets have such a code, the one with the **highest number** counts. Keep an eye on it: Birds can plant one on you with Super Spy Deluxe.

## Fighting and moving

### Sweeping webs: high numbers in front

Sweeping goes in the order of ship numbers. If the low numbers at the edge sweep first, the field shrinks and the high ones no longer reach it. Put high numbers far forward, low ones behind.

### Going round webs

No web can lie in star clusters and debris disks. An attack through the gap between them saves a lot of sweeping.

### Small fields keep raiders away

Even 10 torpedoes per planet make raids by Privateers expensive. Whoever lays no fields is visited first.

### A single Super Star Destroyer

If one comes at you without escort and without fuel, a cloaker often flies with it. It gives it fuel at the target, and the base falls without a fight. Mines and a Loki help.

### Interdictor

Own ships and allies from Share Intel on move freely, however light they are. Nobody can tow inside the field, not even you. A tow coming from outside breaks at the edge, and the towed ship is left there.

## Judging your enemies

### The military score gives builds away

It counts money plus 5 x minerals. If it jumps on turn 2, your neighbour has built a warship. If it stays the same, it was freighters.

### Treaties

Write down the border, the last turn and the notice period, and keep to them. An attack should be over in 10 to 15 turns, or helpers will gather.
