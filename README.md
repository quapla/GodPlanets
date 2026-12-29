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

For an update, close GodPlanets, then unpack `GodPlanets-…-Windows-Update.zip` over the folder.

For Android there is a test version (proof of concept): `GodPlanets-…-Android-Test.apk`. Another one runs in the browser:
`GodPlanets-…-Web-POC.zip`.

**Good to know**
- The planet manager is automatic by default: in every new turn it sets taxes, buildings and friendly codes when VPA
  starts. In Alt-R, `A` switches the game to manual and `K` leaves out one planet.
- The program is not signed, so Windows may warn at the first start.
- It has been used in real planets.nu games. THost and PHost were only tested with made-up games. Please try it with
  copies of your game folders first.

## Where it comes from

GodPlanets continues [VPA64](https://github.com/quapla/VPA64). Its version 4.1.85 was translated from Pascal
to C++ and compared with the original; since V1.0.2 development goes on here in the C++ code. c2nu
by Stefan Reuther (with changes) runs as GDScript. Screens, keys and file formats are those of VPA64.

---

The whole guide follows here; it is also in the program (button **Guide** or `F1`).

<!-- guide -->

## What is this?

**GodPlanets** manages your VGA Planets games: it fetches your turn from **planets.nu** or PlanetsCentral to your PC,
starts **VPA** for playing and sends the finished turn back. It also works with result files of THost and PHost.
Everything is in one program, you need no Perl and no `c2nu.pl`.

| Part | What for |
|---|---|
| **the suite** | the manager: game list, fetching, uploading, marking done, settings |
| **VPA** | the actual game program: map, ships, planets |

File names and some buttons still say “VPA64”; it is the same thing.

---

## The suite at a glance

- Your games are on the left (with your race, e.g. “(FED)”); a click selects one. New turns and messages
  show up there by themselves.
- On the right, the four steps as buttons: **1 · Fetch turn**, **2 · Play and
  upload**, **3 · Upload**, **4 · Mark turn done** – or **All in a row**. A bar shows
  that work is going on; below it you see what the programs report.
- **New game** asks for the access right away: either user name and
  password (the password is not shown and not stored) or “access of …” –
  all planets.nu games of the same account share the same access.
- **Log in / switch account** (always there for planets.nu and PlanetsCentral
  games) logs a game in again or switches the account at any time: user name
  and password, for planets.nu also “access of …”. If the login fails, the
  old access stays.
- **Help files …** (bottom left) opens your collection of help files – see
  “Help files” under Settings.
- **Export** makes one ZIP file of the selected game: the game folder with the database of VPA and the entries of the
  list. With it you hand a game over to a replacement player or take it to another computer. **Import** creates the game
  from it; if the folder is there already, a second one is added. Login, access key, backups and the registration are
  not included. The registration goes along only if you tick the box for it – only for yourself. planets.nu and
  PlanetsCentral: upload open orders first, then log in and fetch the turn on the other computer.
- **Remove from list** asks: **Archive** (a ZIP to `old games` in the games
  folder or to `OldGamesDir`, then the game folder is deleted), **Delete**
  (without a backup, asked twice), **Only off the list** or **Cancel**.
- More buttons of a game: **Read messages**, **Backup now**, **Catch up on missing turns** and **Fetch player
  profiles** (planets.nu), **Open folder**. Bottom left: **Statistics** (who you have played with before) and **Check**.
- **Settings**, **Game settings** and **VPA64 settings**
  open the settings editor with help for every value, **Guide** (or `F1`)
  this guide.
- `Ctrl` + `+`/`-` (or `Ctrl` + mouse wheel) makes everything bigger or
  smaller.

The suite saves energy: it keeps neither the PC nor the screen awake,
only redraws when something changes and never wakes the PC. While the PC sleeps
it asks no server; afterwards it makes the due check at once.

### Colours and envelopes in the game list

| Colour | Meaning |
|---|---|
| white | a new turn is ready to be fetched |
| grey-blue | fetched, not played yet |
| yellow | played, but not sent yet |
| red | not sent yet, and the host runs within 2 hours |
| green | played and sent |
| grey | the game is finished |

On planets.nu a turn counts as sent only when it is **marked done**.

The **envelope** blinks for a new message, is open when you have read but not answered it, and green with an arrow when
you have answered. The last private message of each player counts; messages to all and of the host need no answer.
Playing counts as reading, as VPA shows the messages.

---

## From planets.nu to VPA: what changes

If you have only played in the browser or on your phone so far, a lot is new.
Don't worry – you can't break anything, and everything important is here.

### Your game stays on planets.nu

- The game itself keeps running on planets.nu. The suite only **fetches** your
  current turn to your PC, you play it in VPA, and the suite **uploads** it
  again. Nothing changes for the other players.
- You can switch between the web client and VPA at any time. **But:** When
  uploading, the suite sends your turn as it stands in VPA. If you changed
  something in the web client or on your phone after fetching, that can get
  lost.
  So: if you change something in the browser, fetch the turn again afterwards.
- You can still read and write messages on your phone. The suite even shows
  new messages from your fellow players right in the list.

### What you need

- A **PC or laptop with a keyboard**: Windows 10 or 11, or Linux (64 bit, x86). VPA is operated with the keyboard; the
  mouse helps on the map.
- For **Android** (phone or tablet, 64 bit) there is a **test version**, a proof of concept: VPA is made for a keyboard
  and a big screen. See [Android](#android-test-version).
- **In the browser** there is a **test version** too, for a turn on the road. See [Browser](#browser-test-version).
- There is no version for **iPhone, iPad, Mac and Steam** yet; it is possible if there is demand.
- Your **planets.nu user name and password**, and the **number** of the
  game.

### How to use the suite

You use the suite with the mouse. VPA itself works with keyboard and mouse as ever. `Alt+Enter` switches between
window and full screen. What the programs report is shown at the bottom. If you close the suite while VPA is
running, it stays open and tells you.

### Web client and VPA compared

| In the web client | In VPA |
|---|---|
| Click a planet | click it, or `F7`, number, Enter |
| Click a ship | click it, or `F8`, number, Enter |
| Click the destination on the map | `Space`, move the mouse to the destination, `Ctrl+Enter` or a double click; planet: edge of its warp well, once more: exactly the planet |
| Warp slider | `w` |
| Choose mission | `m` (at the ship) |
| Primary enemy | `e` |
| Cargo between two ships | `t` (at the ship) |
| Unload cargo onto the planet | `u` everything, `c` choose (at the ship) |
| Set taxes | `t` (at the planet), `Ctrl+T` calculates ahead |
| Build factories, mines, defense | `a`, `m`, `d` (at the planet) |
| Friendly code | `f` (ship or planet) |
| Open starbase, build ship | `b`, then `b` again |
| Starbase order | `o` (`?` explains each order) |
| Messages | `F3`; diplomacy and chat: `Alt+D` |
| Score | `F10` |
| Save | `F2`; `Alt+X` quits VPA and saves |
| Help | `F1` |
| Window / full screen | `F11` or `Alt+Enter` |
| Zoom | `Tab` / `Shift+Tab`, or the mouse wheel |

### What VPA can do in addition

- **Prediction:** VPA calculates where your ships will be after the turn,
  how much fuel they need and what your planets produce.
- **Plan into the future:** `+` on the real turn asks every time whether to play through
  the next turn as a trial (simulation, `Y`); in it `+` goes one turn on, `-` back, `=` back to the real
  turn. None of this is sent.
- **Sweeping mines (all hosts):** select the ship, draw the distance line
  with Space, put the mouse pointer into a foreign web and press `Alt+E`:
  VPA shows the points at the edge from which the ship sweeps without being
  hit – as the web will be when the ship arrives. In a normal mine field
  `Alt+E` shows the safe sweep ring in light blue. What your ships already sweep this turn is
  taken off; the dashed white circle is the field after that.
- **Common mistakes:** `Shift+F11` lists forgotten things – ships
  without a destination, empty freighters, planets without taxes.
- **Planet manager:** `Alt-R` in VPA plans taxes, buildings and friendly codes
  of all planets by your rules and says why.
  In automatic mode this happens at the start of every new turn.
- **Combat simulator:** `F5` in VPA; in the suite **Combat simulator**, if Kecupo's Planets
  VCR Sim (Windows) is in the folder of GodPlanets. In PHost games `F5` uses the PHost rules and
  `pconfig.src`: planets with damage, torpedo tubes and base torpedoes,
  Lizards up to 150% damage, Fed bonus, ExtraFighterBays and engine shield
  bonus per player; `X` sets the experience level (PHost 4).
- **Friendly codes:** `?` and Enter at `f` lists the special codes (from
  PCC2, file `vpa64\FCODES.TXT`); random codes (`R`, `Ctrl+Q`) are never
  special.
- **Also for THost and PHost:** there `Alt+D` shows the alliances like on
  planets.nu (PHost: ally, ships, planets, minefields, combat, vision,
  conditional offers, enemies – changes go as PHost commands with the turn;
  THost: ffX/FFX/eeX via your first ship). `C` in `F3` or `Alt+D` manages the
  PHost command messages with templates. PHost data from `UTIL.DAT` shows up
  on the map (explosions, mine hits with `X`, wormholes, Ufos), on the score
  screen (`U`: build points/PAL, minefield quota) and at ships and planets
  (experience, level, "next level in about N turns"); `Ctrl+F1` explains a
  wormhole or the experience levels.
- **All games at a glance:** The game list reports new turns and
  messages by itself, with a sound.
- **Backups:** Before every fetch the suite packs the game away as a ZIP.

---

## Your first turn – step by step

### 1. Unpack

**Windows:** unpack `GodPlanets-…-Windows.zip` into a folder of its own. Windows may warn at the first start (“Windows
protected your PC”) because the program is not signed. Choose “More info” and “Run anyway”. If a virus scanner reports
something, better ask than switch it off.

**Linux:** unpack `GodPlanets-…-Linux.tar.gz` into a folder of its own.

#### Android (test version)

Download `GodPlanets-…-Android-Test.apk` on the device, open it and allow the installation from this source. It is not in
the Play Store. A hardware keyboard helps a lot.

- **Tap** = click, **hold** = right button, **two fingers** = mouse wheel, **three fingers** = keyboard on the screen.
- The **back gesture** is `Esc`. The red **X** in the upper left corner saves and leaves VPA (`Alt+X`).
- With the access to all files your games lie in the folder `GodPlanets` next to `Download`.
- **Export** and **Import** take a game from the PC to the phone and back. Play a game on one device at a time.

#### Browser (test version)

Unpack `GodPlanets-…-Web-POC.zip` and start `start.bat` (Windows) or `./start.sh` (Linux, needs Python 3). The browser opens
`http://localhost:8070/`. The folder can lie on a web server with https as well. How it goes is in its `README.txt`.
Enter your planets.nu password only on a page that you trust.

**New version:** close GodPlanets completely, then unpack `GodPlanets-…-Windows-Update.zip` over the folder; on Linux
take the `tar.gz` again. The update holds only what changed since the release before; if you skipped one, take the big
ZIP. Games and settings are kept. If you changed `vpa64/FCODES.TXT` yourself, save it first, it is replaced.

**Games from VPA64 already?** Work with a copy of the game folders first. GodPlanets uses the same files and also an
existing `VPA64SUITE.INI`.

### 2. Start and choose the language

Start `GodPlanets.exe`, on Linux `GodPlanets.x86_64`. At the very first start the suite asks for the language; then
this guide appears. You can switch the language at any time. **Check** shows whether all parts are found.

### 3. Add a game

**New game** asks for:

- **Folder:** a short name for the folder of the game, e.g. `HS541612`.
- **Host:** planets.nu, PlanetsCentral or result file.
- **Game number:** the number of your game. In the web client you find it in the address bar of the browser while the
  game is open (the long number, e.g. `541612`), and in your game list.
- **Player number:** only for PlanetsCentral and result files: your slot in the game, 1 to 11. planets.nu delivers it with
  the first turn you fetch.

Right after that comes the access (step 4).

### 4. Log in (once per game)

If another planets.nu game is already in the list, the suite offers to take
over its access – choose it, done. Otherwise it asks for your
planets.nu (or PlanetsCentral) user name and password right away. The
password is not shown while typing and is not stored. Afterwards the suite
only keeps an access key in the game folder (`c2nu.ini` or `c2connect.ini`) –
never give this file to anyone.

To log in again or switch the account, use **Log in / switch account**
at any time. For planets.nu you can also take over the access of another game
there. If the login fails, the old access is kept.

### 5. Fetch the turn

**All in a row** fetches the turn, starts VPA and uploads afterwards. For the first turn it is worth taking the
steps one by one: **1 · Fetch turn**. The suite makes a backup first and tells which turn it fetched.

### 6. Planets

VPA itself sets taxes, buildings and friendly codes at the start of every new turn. `Alt-R` shows what was set
and why, and holds the rules. `K` opens the same window there and at the planet: buildings, taxes and way to tax of
this planet, or all of it by hand. `A` switches the whole game to manual. Everything can be changed by hand afterwards.

In `Alt+R` `Enter` goes to the chosen planet on the map, `Alt+R` brings you back to the same place. `S` saves and applies all
green ticks, `Esc` leaves the page. `P`, `N`, `C`, `B` and `o` change
between the planets and the rules for natives, colonists, buildings and codes.

The column **Way** says for each planet how it is taxed, and so does the planet screen behind `Natives`:

| Shown | Meaning |
|---|---|
| `growth+` | No tax until the happiness would reach 100, then a high one once. In between the natives grow at full rate. |
| `growth` | Like `growth+`, but waits until 100 is reached. |
| `max MC` | The most money over the next turns, with a tax in every turn if possible. |
| `MC now` | As much as possible at once. |

White or gray means automatic: the way of the rules, normally `growth+`. If clans are missing there to collect the tax, it stays
so, and the box says how many to send, such as `send 3208 clans more`. VPA takes `max MC` only where growing does not pay: in
desert and arctic if too few clans can live there, under a government below 80 %, with less than 1000K natives, or when they no
longer grow. The box gives the reason, page `N` holds the limits. With `K` you set the way for one planet. It is yellow then and stays until you set it back to `automatic` there. `Tab` changes between natives and colonists.

### 7. Play

**2 · Play and upload** starts VPA. At the beginning you see the map. The most important keys
are in the comparison table above; `F1` shows the help on every screen.

A good first turn:

1. Give orders to all ships: mission (`m`), warp (`w`) and destination (`Space` →
   choose the target with mouse or keyboard → `Ctrl+Enter` or double click). Next
   ship with an arrow key, or `Shift+O` (`ü` on a German keyboard) for “mark as
   done” → as above.
2. Go through all planets: change taxes (`t`, `n`) and structures (`a`, `m`, `d`),
   continue as with the ships.
3. On planets with a base, `b` lets you give orders to the base (`o`, `f`, `d`) or,
   with `b`, build orders. Configure a ship with the arrow keys and build it (`s`).
4. Common mistakes are shown with `Shift+F11`.
5. Read and write messages with `F3` or in the diplomacy centre `Alt+D`.
6. `Alt+X` – quit VPA, the turn is saved.
7. Tip: all keys you can use are shown bright. The context is mostly clear by
   itself; `F1` has more help for each screen.

### 8. Submit

Back in the suite, it uploads the turn at once (**3 · Upload** does it on its own as well). The turn is then stored on
planets.nu but **not marked done** yet – you can still change it. When you are finished: **4 · Mark turn done** (like
the button in the web client).

For games with THost, PHost and PlanetsCentral the suite first checks the turn with the built-in turn checker c2check by
Stefan Reuther. If it finds errors, it asks whether to upload anyway. The report is also in `check.log` in the game
folder. The checker uses the usual costs and limits; if a PHost game differs (e.g. a dearer starbase, more than 60
fighters), it may report something the host allows.

### 9. The next turn

Just leave the suite open: as soon as planets.nu has run the next turn, the game turns **white**, says “NEW”, and a sound plays.
Then **All in a row** again.

---

## Settings

You change all settings in the suite, without a text editor:

| Button | Where | What |
|---|---|---|
| **Settings** | bottom left | settings of the suite (folders, programs, full screen, language) |
| **Game settings** | next to the game | the details of this game |
| **VPA64 settings** | next to the game | VPA: colors, controls, add-ons, list of common mistakes |

In the editor you choose a setting with ↑↓; next to it or below it you see
what it does and what changes in the game. `Enter` changes the value (on/off
toggles directly, for choices a list appears), `Del` restores the
default, `F1` shows the full help, `F2` explains the file, `S` saves,
`Esc` exits (asking first if something was changed). `X` opens the file in a
normal text editor. `+` and `-` make the text bigger or smaller.

The editor always changes only that one value in the file; your own
comments stay in place. Before saving for the first time it makes a copy of the
old file (`….suite-bak`).

`VPA64CM<player>.INI` and `VPA64ADDON.INI` only exist once they were saved –
VPA writes them only when you save in Shift-F11 / Configure (for planets.nu
the suite also writes `VPA64ADDON.INI` when fetching). If one is missing, the
editor shows VPA's defaults (list of common mistakes: all checks on, add-ons:
all off) and creates the file on saving exactly as VPA writes it. VPA never
creates `VPA64.INI` itself; if it is missing the defaults apply, and the editor
creates it with the changed entries.

### Help files (formerly Alt-F1 in VPA)

**Help files …** shows your
collection of help files and web pages; a number or a click opens one.
**Tips and tricks**, **Races: tips and comparison**, **Friendly Codes** and **Host order** are always at the top. **Add a help file** and
**Edit help files** ask for two fields: 1. name, 2. target – a file or a
web address. **×** deletes an entry. In `VPA64SUITE.INI` it looks like this:

```
[Helps]
Defaults=1
Count=2
Help1=Friendly-Codes|https://www.donovansvgap.com/help/friendlycodes.htm
Help2=Rules|D:\VGAP\Help\rules.htm
```

Paths are relative to the suite's folder. Web addresses open in the browser,
files with the Windows default program or with `HelpViewer=` in `[Global]`. The
suite sets `Defaults=1` as soon as you change the list; it then applies exactly
as it stands. Without this line the suite shows its six defaults and your own
entries (including those of `VPA64HELP.INI` or `VPAHELP.INI`).

The suite shows `.md` and `.txt` files itself, with contents, search and jumps. The tick **internal** at the entry turns
that off; the line in the file then ends with `|extern`. In the menu an entry without a mark opens in the suite,
**(external)** in another program and **(web)** in the browser.

### AI check in the suite

The button **AI check** at the game turns the saved turn into a text for an AI: the turn data as VPA64 works them out, the
rules of your game, instructions and the tips that fit. The suite sends nothing by itself.

1. **Copy the text**, paste it into the chat of the AI and send it. With **Open the AI in the browser at once** the site
   opens, too.
2. Copy the whole answer or download it as `.md`. Leave the window open: after the click the suite watches the clipboard, the
   download folder and the folder of your last answer.
3. VPA64 tries the proposals on a copy. What does not work is shown: **Copy a correction** gives the mistakes back to the AI,
   **Take it anyway** takes the answer as it is.
4. The answer goes into the game as `KI_<player>_<turn>.md`. The suite then moves the file it read in the
   download folder to the trash. If ticked, VPA64 starts next, as with **Play and upload**. Otherwise the report opens.

The text holds no messages and no names of players. **Look at the turn data** shows what goes along. It also lies in the folder
`KI` of the suite, never in that of a game. Whether an AI is allowed in your game is up to the host. For instructions of your
own put a `KI-WISSEN.md` into the main folder; it replaces the one supplied.

### Analysis of a turn by an AI in VPA64

VPA64 reads an analysis of the current turn when a file `*.md` with the block `[VPA64KI]` is in the folder of the game. The
text above the block is free; you can read it in the suite. VPA64 makes three things of it:

- **Markers** on the map: a cross for information, the sign that looks like Bluetooth for tasks, with a short text at the
  lower right.
- **A note** at the ship or planet (`Ctrl+N`), below the line `AI`. Your own lines above it stay.
- **Proposals** in `Alt+S`: look, tick them with the space bar, take them over with `T`. VPA64 changes nothing by itself.

A new analysis replaces the old markers and notes of the AI; your own ones are never touched. In the next turn they are
gone; `-` shows them in the old turn. When you change a marker of the AI, it is yours.

```
[VPA64KI]
Format=1
Turn=16
Player=5

[1]
Object=Ship 12
Type=Task
Marker=too little fuel
Note=Does not reach its target. Load fuel first.
Neutronium=100 ; old=20
Warp=8 ; old=9
Reason=does not arrive otherwise
```

- `Object`: `Ship` or `Planet` with its number. `Type`: `Task` or `Information`. `Marker`: up to 19 characters.
- Ship: `Dest=x,y`, `Warp`, `Mission` (number or name, for Tow and Intercept `7,25`), `Enemy`, `FCode`, `Neutronium`,
  `Tritanium`, `Duranium`, `Molybdenum`, `Supplies`, `Clans`, `MC`, `Torpedoes`, `Fighters`. Cargo is the amount on board
  afterwards.
- Planet: `FCode`, `Mines`, `Factories`, `Defense` (number afterwards), `NativeTax`, `ColonistTax`, `Starbase=1`.
- `old` is the value the AI started from. If it is another one now, VPA64 refuses the proposal.

---

## Help with problems

- **The window is too small or the text too big:** `Alt+Enter` for full screen, `Ctrl` + `+`/`-` for the text.
- **Something is missing:** **Check** names missing files.
- **Login fails:** **Log in / switch account** once more; user name as on planets.nu or PlanetsCentral, mind upper and
  lower case.
- **Changed something in the web client:** fetch the turn again before you go on in VPA.
- **A turn went wrong:** the game folder has a ZIP backup from before every fetch, under `ARCH`.
- **Old turns are missing:** **Catch up on missing turns** fetches planets.nu turns that were hosted but never fetched.
- **Found an error?** Please report it: <https://github.com/quapla/GodPlanets/issues>

---

## For advanced users

### Package contents

```
GodPlanets.exe            the runtime (Godot), rarely changes; Linux: GodPlanets.x86_64
GodPlanets.pck            the program: suite, planets.nu and PlanetsCentral, guide
libgodplanet….dll         VPA itself and the turn checker c2check; Linux: libgodplanet….so
vpa64\                    help, messages, pictures and font of VPA
vpa64\FCODES.TXT          list of the special friendly codes (from PCC2, replaceable)
vpa64\VPA64.INI.vorlage   template of the VPA settings
licenses\                 licenses
LIESMICH.txt, README.txt  short version, German and English
```

An existing `VPA64SUITE.INI` of the VPA64 Suite still works; paths to Perl, c2nu and VPA in it no longer count,
because everything is built in.

### Other servers

| Host | Fetch | Upload |
|---|---|---|
| planets.nu (`NU`) | by the game number | built in (c2nu) |
| PlanetsCentral (`PCC`) | by the path of the game | built in (c2connect) |
| Result file (`FILE`) | RST from an inbox folder | TRN into an outbox folder |

With PlanetsCentral the "game number" is the game's path on the server, e.g.
`u/quapla/northstar20` (as "Game list from server" shows it). If only the number
or the name is there, the suite looks the path up at the first fetch and stores
it. For result files, `Up-Down` in the main folder is the default in and out
folder; it is created when needed.


### Where VPA looks for files

VPA looks for shared files (`PLANET.NM`, `RACE.NM`, `STORM.NM`,
`BEAMSPEC.DAT`, `TORPSPEC.DAT`, `ENGSPEC.DAT`, `HULLSPEC.DAT`, `TRUEHULL.DAT`,
`PICTURES.GP`) in this order: game directory, current directory, `vpa64\`,
main folder of the suite. The files of `vpa64\` and the main folder apply to all games
that don't have their own. GodPlanets does not bring them along: unpacking the result file
or c2nu creates them, or they come from the folder of your VGA Planets. If the host uses its own map or ship list, its files belong in the game directory. For planets.nu the files
come into the game directory by themselves on every fetch.

### Registering DOS Planets and WinPlan

This is only about games with THost and PHost; planets.nu does not need it. The original programs by Tim Wisseman, DOS
Planets (`PLANETS.EXE`, V3.0) and WinPlan (V3.5), are shareware and not included in GodPlanets. Without a registration,
tech levels above 6, among other things, are locked.

**Registering with Tim Wisseman:** in the [PlanetsCentral forum](https://planetscentral.com/talk/thread.cgi/686-Got-DOSplan-registered)
a player reports (8 February 2023) that he sent Tim 15 US dollars for DOS Planets by PayPal, address `cocomax@aol.com`,
and had his registered version within a week. As he remembers, WinPlan costs 20 US dollars. Better ask by mail first
whether this still holds.

GodPlanets recognizes the registration by these files, in this order: `REG.KEY` (WinPlan), registered `PLANETS.EXE` (DOS
Planets), `fizz.bin`. The first two may be in the game folder, in `vpa64` or, for all games, in the main folder of the
suite; `fizz.bin` always in the game folder.

**Key from PlanetsCentral:** with an account there you can have a key of your own (`fizz.bin`) made for free and download
it in the file area under [My Keys](https://planetscentral.com/key.cgi). It is meant for PCC2 Web and many add-on
programs, does not replace the original programs and must not be shared. Put it into the game folder as `fizz.bin`; it counts when
neither a `REG.KEY` nor a registered `PLANETS.EXE` is found.

### Templates and backups

At the first start the suite makes `VPA64SUITE.INI` from a built-in template, with a comment on every line. After that it
only changes individual values in it (status, count, new games, the language); all other lines and your own comments stay
unchanged.

The ZIP backups in `<game>\ARCH` are complete, i.e. including `c2nu.ini` or
`c2connect.ini` (access data). They are meant for your own computer; with
`BackupKeyFiles=0` these files are left out.

---

## What is new

### GodPlanets V1.0.50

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

### GodPlanets V1.0.49

- **Net of the trade stations, new `Shift+J` (planets.nu):** no automatic plan any more. You move the circles yourself and see if your
  net works out.
  - Whole circle of 100 ly: here the station is now, also on tow or at a planet. Dots: the goal of its tug.
  - If two circles touch (at most 199.9 ly), they become one area: the stations reach each other.
  - Green: the area has a Galactic Trade Station. Orange: it has none, or the station does not work (on tow, at a planet, warp not 0,
    damaged). A station that does not work links nothing. Goals link with other goals and with stations that stay and
    work, not with a place that a station leaves.
  - **`j`** goes to the first station; at a station or its tug it moves the circle: arrows 1 ly, with Shift 10 ly, `Enter` gives the
    tug the goal and warp 3, `Esc` leaves all as it was.
  - The right side shows the way, turns and fuel at warp 3, the bases in the circle (`new`: no other circle has them) and what is
    missing for the link.
  - **`R`** while moving suggests the best place for this one station, at most 8 turns away. VPA64 calculates no goal again otherwise.
  - **Money:** the overview shows for each station the MC on the planets of its bases (`$`). `GTS gets` is the sum for the Galactic
    Trade Station: `this turn` with the bases that are linked now and have `Send Megacredits`, `possible` with all bases of the net
    when the goals are reached and all of them send. Each full 10000 MC become 1 gigacredit (GC), the rest stays aboard.
    Limit for a turn: 1 GC for each 100 million colonists your planets can carry (the number of planets.nu). The FCode of the GTS is the percentage: `100`
    exchanges all.
  - **Arrows:** grey lines show which base hangs on which station of the net. Yellow arrows show where the money goes in this turn and
    how much (`183k` = 183000 MC). If several receive, it is shared evenly.
  - **Line to the base:** green with `$183235 sent #6`: base 6 sends. Red with `no send`: it has not `Send Megacredits`; `no way`: nobody
    receives; `TS off`: its station does not work. Grey: there is no money, or the base receives.
  - **Faults in red:** what stops the money, with the amount. `GTS no receive`: the GTS has not `Receive Money` or does not work.
    `TS off`: station on tow (also if the tug stands), at a planet, not at warp 0 or damaged. `BASE no way`: the base sends, but
    reaches nobody who receives. `BASE no send`: the base is linked, but does not send. `TS no send`: MC aboard, but not `Send Money`.
    `TS receives`: a TS with `Receive Money` takes a share. To pass money on, a TS needs no mission.
  - `Alt+J` is gone.
- **`Alt+B`, priority points:** beside each hull `kill/build` in small letters: points for the player who destroys it, and the cost of a
  build at the ship limit. Not with PHost and not where each player has an own ship limit. The tips tell what Merlin queue control is.
- **planets.nu, Home Sector:** instead of the next host run the suite shows the free turns and the countdown, such as
  `0/8 turns, +1 in 48 min`. When a turn comes, the log says so. If the host does not run because no turn is free, the status stays
  “played” and does not become a green “done”.
- **planets.nu, faster upload:** all changed orders go in one block, as up to V1.0.27. If the server does not answer for 45 seconds or
  refuses it, they go in small packages without asking.

- **Races, a page of their own** (suite, **Help files**): tips for all twelve races, for each race do and don’t against the others, and
  a matrix who stands well against whom. Our own findings and what experienced players wrote; the sources are at the end.
- **Host order, a page of its own** (suite, **Help files**): what the host works out when, for planets.nu, THost and PHost, with short
  explanations, what follows for your turn and where the hosts differ.
- **Tips and tricks:** new are terraformers (how far to heat or cool) and the build queue with
  priority points (PQ and PPQ).
- **Guides in the suite:** bold text with a code in it showed the asterisks, and wide tables were cut off on the right.
- **Mine hits more exact:** `Mine hit` and `Web hit` at a foreign ship and the warning in the line `Mines` reckon the damage with THost and
  planets.nu as the host does. So far it was off by 1 %, and more than 100 % showed only as 100.
- **Tax of a planet:** after the input the line `Taxes` sometimes was gone until the window was drawn again. Fixed for natives and
  colonists.

### GodPlanets V1.0.48

- **Robbed ships:** if an own ship has robbed a foreign one in this turn, the foreign ship shows it.
  - `ROBBED 148 kt: NO FUEL LEFT` (green): your robber still had room in its tank, so the victim is empty. `Tow it: you capture it`
    is shown if your race can take ships with tow capture.
  - `ROBBED 285 kt, fuel left?` (yellow): the tank of the robber was full, the victim may still have fuel.
  - `Aboard: 36 Mark 7, 36 kt`: if the weapons are known and fuel and hold are empty, the rest can only be torpedoes or fighters,
    because these cannot be robbed.
- **`Ne+Crgo` exact:** with known weapons there is one number instead of a range. Beams and tubes are taken off.

All earlier versions: [suite/guide/README.md](suite/guide/README.md)

---

## Authors

- **Rewrite (C) 2026 by Steffen Frey (Quapla)** – VPA64, VPA64
  Suite, extension for planets.nu. Steffen Frey (Quapla) has maintained and
  developed VPA since [VPA 3.64 beta1](https://sourceforge.net/projects/vpa/files/VPA/VPA%203.64%20beta1/) of 2011-03-20.
- VPA: (c) 1993-98 Alex V. Ivlev, 2002-23 VPA Team.
- Randmax: Steffen Pietsch and Thomas Voigt; V3.4 for planets.nu: Quapla.
- Randgen: Thomas Voigt, V1.4.11 Hantig Dacian.
- The planet manager follows the idea of Randmax and Randgen, without their code; single rules after Economy Management
  by Leonce (MIT).
- “Who knows whom”: idea from the Player Affinity Tool by derblondehans and Whisperer.
- Pictures of ships, planets and the starbase: Planets VCR Sim by Kecupo, with his permission; colours of the planets adapted.
- Small font: Little Character, (c) 2025 S M Astrid Bin, SIL OFL 1.1.
- c2nu.pl, c2connect.pl: Stefan Reuther.
- PHost combat, c2check and the other PHost parts (PCC2/PCC2ng): Stefan Reuther
  & contributors; VPA-Linux: Pablo Romano Gómez.

## Licenses

The package is under the **Mozilla Public License 2.0** (`licenses/MPL-2.0.txt`);
some parts keep their authors' license. All texts: folder `licenses`.

- VPA64, VPA64 Suite: MPL 2.0. VPA 3.83a was under the MPL 1.1,
  which allows use under a later version.
- PHost combat in VPA64 (`pvcralg.pas`): PCC II License Terms (BSD-style),
  (c) Stefan Reuther & contributors, from PCC2ng through VPA-Linux
  (`licenses/LICENSE-PCC2.txt`).
- Parts of VPA64 4.1.73 derived from PCC2/PCC2ng (friendly code list
  `FCODES.TXT`, diplomacy, turn signature, `UTIL.DAT` records, PHost rules for
  simulator, movement and chunnel): also PCC II License Terms.
- Turn checker c2check: PCC II License Terms, (c) Stefan Reuther & contributors, from PCC2ng, adapted for GodPlanets
  (`licenses/LICENSE-PCC2.txt`).
- Taken from VPA-Linux (fixes, ion storm rules, repair reports, Cyrillic help
  font): (c) 2026 Pablo Romano Gómez, MPL 2.0; every place is marked with the
  commit in the source.
- c2nu.pl, c2connect.pl: MIT license, (c) Stefan Reuther (`licenses/LICENSE-c2nu.txt`).

<!-- /guide -->

---

## Known problems

No open errors are known at the moment. Please report what you find under [Issues](https://github.com/quapla/GodPlanets/issues).

## Building

See [documentation/BUILD.md](documentation/BUILD.md) (German). The technical documents are in German.

Licenses of all parts: [LICENSES.md](LICENSES.md). VGA Planets is by Tim Wisseman and not included.
