# GodPlanets

**Play your VGA Planets games on your own PC: the classic VGA Planets Assistant (VPA) and a game manager in one
program, for Windows and Linux.**

German version: `LIESMICH.md` (in the suite: key `L` in this viewer).

The suite shows this guide by itself the first time you start it; later you
can bring it back with **Guide** or `F1`. In the viewer you scroll with
the arrow keys and PgUp/PgDn (or the mouse wheel), `Tab` jumps to the next
section, `C` shows the table of contents, `F` searches, `Esc` closes.
`+` and `-` make the text bigger or smaller – here and in the settings
editor; the suite remembers the size.

---

## Where GodPlanets comes from

GodPlanets continues **VPA64** and the **VPA64 Suite** with the free game engine Godot. Last version taken over:
VPA64 4.1.85. VPA64 is stale, everything new happens here.

---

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

Newest first. From V1.0.0 on GodPlanets has its own versions; below them follows the history of VPA64, 4.1.85 to 4.0.0.

### GodPlanets V1.0.53

- **Reply to all:** if the last message of a player went to all, your answer goes to all too (`Alt+D`, `Enter`, `Enter`).
  On the right it says `To: ALL players`; `Tab` changes between all and only this player. In `F3` the key `R` then asks `Reply to all players?`.
- **New message to all:** `A` in the message window of a player, in `F3` as before `N` and “Universal Message”.
- **With planets.nu** both go as one message to the public board, no longer one by one to every player.
- **General tips:** swapping torpedoes in the field, drifting without fuel, which weapons are worth it, which freighter, in a pair through a
  Web Mine Field, using arctic and desert planets, the build queue on THost, how many beams stop a carrier, shields below 100 %,
  money instead of full torpedo holds, landing despite Rob Ship, a way out in an emergency, ion storms worked out exactly, towing heavy
  ships with an almost empty tank, the build queue on PHost, games with PTScore, who fights on the left or right,
  Fix Tow with a table, and what is different on planets.nu compared to THost. All sources are numbered.
- **Races:** 43 more tips, each with its source.
- **Which host?** Many tips were marked for THost only. Checked against the host order and the help pages of planets.nu and PHost, most
  of them apply there too. A note remains only where the rule differs or could not be confirmed.

### GodPlanets V1.0.52

- **Take over the simulation in the real turn:** if you have simulated something for a ship or planet in the last turn, it now stands in cyan
  below the list on the right: `SIMULATED`, with target, warp, cargo, mission or structures. The planned target of a ship is a cyan line on the
  map. `Alt+Y` takes over this ship or planet only, `Alt+S` still does all. What has been taken over is done; before, taking over twice
  on the page `Alt+S` could load the cargo twice.
- **Hide ship names:** `ShipNames` in the settings of VPA64 (group Interface): `Clear` = no name, `Random` = a random name, or a text of your own
  for all, up to 30 letters at planets.nu. The message of an explosion then tells nothing. This is only for ships that are still called like
  their hull; names given by you stay. Lists show the hull then. `N` and a blank clears a single name. Default: `Own`, nothing is changed.
- **Combat simulator, planets.nu:** `Engine bonus` is always `OFF` there now. VPA64 used the 50 % of THost; planets.nu has no such bonus. Ships
  with expensive engines were far too heavy, and fights often ended in a capture instead of a destroyed ship. In THost games the key `E` stays;
  `Enter` or `Esc` without a number now keeps the value.
- **Red flag for important messages (every host):** if a tachyon field has found your cloaked ship, or Rob Ship has failed, a red flag marks
  the place, on the map and in the list on the right with `decloaked: Loki` or `ROB FAILED: 90`.
- **Intercept and Tow only at ships in sight:** a ship with `?` is only assumed (`ASSUMED HERE, not in sight`). VPA64 no longer takes it as a
  target and says why.
- **Skull for dying colonists** now also in turns that were read before.
- **Races:** the sections with the tricks are now just called "Tricks".
- **Finding homeworlds, `Shift+B` (planets.nu):** the hot homeworld of the Crystals is now recognised. A fitting planet where at least 10,000
  enemy clans were seen counts as a homeworld. In games with 9 or more players the usual distance to a certain homeworld next to it counts, too
  (idea: Gigaschatten).
- **New tips:** factories grow by themselves, jumped or flown, a bend in the course, fewer fighters with `lfm`, a starbase with many fighters;
  among the races one each for the Cyborg and the Lizards. Also: defending a starbase, which mineral runs short, unloading freighters in the
  same host run, letting Rob Ship miss, which torpedoes for mines, what helps against an early attack. And:
  through the ion storm, conquered factories, two races land at once, left or right in combat, Recycle or Colonize, cloning
  twice, empty border planets. 22 more among the races, from the
  first warship of the Federation to towing with the Cobol.
- **1st start:** now also explains your first game, from the first turn to the first fight.

### GodPlanets V1.0.51

- **One “x” per explosion, with text:** the explosion and the fight at one place are one marker now. `Text` says at once what happened, e.g.
  `CYGNUS CLASS DESTROYER #107 (Colonial) destroyed by DIPLOMACY CLASS CRUISER #84`. This goes for all markers made from messages, in old turns
  too; `F3` still opens the whole message. Idea: Stefan Reuther (c2ng).
- **A skull for dying colonists:** red = too hot, blue = too cold, yellow = another reason (e.g. no atmosphere). Until now it looked like an
  explosion. The main thing stands in the text here too, e.g. `Too hot, 90 C: 18 clans died, 2262 left`.
- **VCR with the result first:** `VcrResultFirst = On` in the settings of VPA64 (group Interface) shows the last picture of the fight at once.
  Space plays it, any other key goes back. Without the setting everything stays as before.
- **Planet window tidied up:** `K` now stands at `Supplies`, funds and supplies together in brackets behind `Funds`. The line `MC + Sup` is
  gone. If the column `F'cast` is on (`Shift+F`) and the number is too long, the sum stands in the free line below `Income`.
- **More tips and tricks:** taxing the home world, which planet gets the clans, tricks with the cloak, a chapter on games with victory
  score, three new tricks for the Birds.
- **Supposed minefields only in the turn of the report:** the broken circles of older turns (`mines? 17+ ly T29`) are gone, they looked like
  real fields. None is drawn across a known field any more either, only the red way stays there.
- **Rob Ship at the own ship:** below `Enemy` stands what the robber took in this turn, e.g. `Robbed 155: 230 Ne, 40 cargo` (green). Each
  victim has a line; empty ones, which the host reports with 0 KT, do not count. If it went wrong (1 % of the cases on planets.nu), it
  says `ROB FAILED: took nothing` (red), or `ROB FAILED at one ship` if the robber had success at another one. The foreign ship that was not robbed because of
  that shows `NOT ROBBED: ship 90 failed`.
- **Crash at the start corrected (planets.nu):** in a game with tasks and cutscenes one planet has the number 0. VPA64 broke off at once.
  Now it starts, with turns already fetched too. This one planet is missing in VPA64; its name and place are in the log when the turn is
  fetched.

### GodPlanets V1.0.50

- **Races: tips and comparison** (suite, **Help files**): 26 more guides worked in, above all on Federation, Birds, Privateers and Cyborg.
  New are for instance the Falcon as a minesweeper, capturing and cloning a Firecloud, the order of the loot with Rob Ship, and the tug
  that blocks the chunnel. The matrix has more judgements of its own, and where the authors disagree, it says so. New for eight races
  is the section **Tricks**: ideas with a source. Now 86 sources.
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

### GodPlanets V1.0.47

- **`Shift+J`: one plan for all trade stations (planets.nu).** VPA64 now looks at all stations together: first each one gets its way
  to the Galactic Trade Station, then the money of the bases counts. No tow over 8 turns. Goals you have set stay if they are
  good.
  - Nothing chosen: the right side says which station has to go where and how many turns it takes.
  - A station or a tug chosen: at the lower right are its bases, the next station, the way to the GTS (with the missing ly) and the turns.
  - **`j`** sets the chosen tug as planned, **`Alt+J` all of them at once**.
  - Colours: green works, yellow is the plan, red is missing, grey is your own goal. `+1 TS` in red: a station is missing there.
  - The circles of 100 ly show the area that is covered. The circle of 200 ly is drawn around the chosen station only.
- This overview replaces the places 1 to 3 of V1.0.46.

### GodPlanets V1.0.46

- **Where to put the trade station? (planets.nu):** with `Shift+J` on, choose the station or its tug. VPA64 shows the best places on the
  map (up to three, the yellow one first) and at the lower right the new bases, their MC, the distance to the net and the turns at warp 3.
  **`j` sets the waypoint of the tug**, `j` once more the next place. In the area with green dots the station reaches the
  same bases as at the first place. Goals of other stations count already.
- **Go through the stations like planets (planets.nu):** `j` jumps to the first station, the arrow keys (also `,` and `.`) go on from
  there through the stations only. When you go through the ships they are left out.
- **Clearer hints:** station `OK: 7 bases`, `7 bases, no GTS` or `OFF: at a planet`, `on tow`, `set warp 0`, `damaged`.
  Tug `Goal: 7 bases, OK`, `Goal: 7, no link`, `Goal: on a planet`.
- **Corrected:** with `Shift+J` the ship on the right vanished as soon as the net changed.

### GodPlanets V1.0.45

- **No tax under 40 (every host):** Alt+R never taxes natives or colonists at riot (under 40) any more and proposes no rate
  that leads there. A rate fixed with `K` waits too until the happiness is 40 again. The lowest limit you can set is 40.
  Alt+S sets such taxes to 0 when it takes over a plan.
- **Common Mistakes (every host):** `P-RiotTax` shows own planets that are taxed at riot.
- **Hive of the Horwasp (planets.nu):** its effect on the happiness within 100 ly is now part of every forecast.

### GodPlanets V1.0.44

- **Error of V1.0.43 corrected (planets.nu):** VPA64 did not start (“Neither VPA database nor game data files found”) when your
  slot in the game has another number than your race. The suite corrects wrongly stored numbers itself.
- **“Done” (planets.nu):** in such games your own report counts now and not the one of another player.

### GodPlanets V1.0.43

- **Net of the trade stations, `Shift+J` (planets.nu):** the switch appears as soon as you have a trade station.
  - Dashed green: 100 ly around a station, starbases inside can send and receive money.
  - Dashed cyan: 200 ly, a further station inside is linked. Circles that overlap are one area.
  - Lines join stations that reach each other, and each starbase with its station. Double frame: Galactic Trade Station.
  - Yellow: a station without a way to the Galactic Trade Station. Grey: a station that does not work, or the place it is towed to. Red
    circle: an own starbase without the net.
- **Hint at the ship (planets.nu):** a trade station says e.g. `NET: 7 bases`, `NET: at planet`, `NET: needs warp 0` or
  `NET: no GTS link`. The tug says what holds at its goal (`NET goal: 7 bases`) and warns above warp 3.
- **Send / Receive Megacredits (planets.nu):** the forecast now counts over several linked stations, also in the Home Sector.
- **New game (planets.nu):** the player number is no longer asked, it comes with the first turn you fetch.

### GodPlanets V1.0.42

- **Games without warp wells (every host):** `Shift+G` is off, the `G` at the top grey. A ship that aims just beside a planet
  at more than warp 1 warns in red, e.g. `NO WELL: P56, 2ly`: it is not pulled in. Common Mistakes shows `S-NoWell`.
- **“4 · Mark turn done” (planets.nu):** the button is grey as long as the turn has not been played. A click then warns and
  asks before anything is reported.
- **Edge of the nebulas (planets.nu):** a dashed line on the map shows where a nebula begins and ends. Nebulas that overlap
  are one cloud. `Shift+K` hides it with the other objects of the sky.
- **Cobol in a nebula (planets.nu):** when the move ends in a nebula, the ramscoop collects nothing. The forecast counts it
  that way now.

### GodPlanets V1.0.41

- **In the browser (test version, proof of concept):** a package of its own, `GodPlanets-1.0.41-Web-POC.zip`. Log in at
  planets.nu, choose a game, play it with VPA64, send the turn; with import and export for the road, for THost and PHost too.
  Starts with `start.bat` on Windows and `start.sh` on Linux, or lies on a web server. More in `README.txt` in the package.
- **Decloaked (every host):** when a tachyon field has found your cloaked ship in this turn, the ship shows
  `Decloaked by Loki` in yellow below `Enemy`.
- **Mine sweeper without fuel (every host):** it does not look for mines, so old fields near it stay on the map. VPA64 used
  to delete them because there was no report. Model: Pablo (promano), VPA-Linux.
- **Mines against mines (PHost):** what explodes against another field is taken off the field. Destroyed fields used to
  stay in full size. Model: Pablo (promano), VPA-Linux.

### GodPlanets V1.0.40

- **Alt+R, keys:** `Enter` goes to the planet on the map, `S` saves and applies. What you change at the planet is kept when you
  come back with `Alt+R`.
- **Alt+R, pages by letter:** `P`, `N`, `C`, `B` and `o` instead of 1 to 5, the letter is bright. The digits still work.
- **F1 in Alt+R:** every page has a help page of its own with all keys, all rules and the logic behind them. At the bottom `P`,
  `N`, `C`, `B` and `o` lead to the other pages, `K` to the window of one planet.
- **Back to automatic:** on a planet with `h` the line of keys says `Space automatic`. Then `S`.

### GodPlanets V1.0.39

- **Alt+R, way to tax per planet:** the new column `Way` shows `growth+`, `growth`, `max MC` or `MC now`; at the planet it
  stands behind `Natives`. Gray or white is automatic, yellow was set by you and stays.
- **One window for all, `K`:** in `Alt+R` and at the planet `K` opens the same window with buildings, taxes and way to tax. `G`
  is gone, `T` (more tax rules) is in that window now.
- **growth+** taxes in the turn in which the happiness would reach 100. It used to wait until it would go over it. If clans
  are missing to collect the tax, the box says how many to send.
- **Automatic `max MC`** only where growing does not pay: desert and arctic, government below 80 %, less than 1000K natives, or
  no growth left. Page 2 holds the limits.
- **Display:** after `Alt+R` or `Alt+S` and `Esc` the planet or ship at the right is shown in full again.
- **AI check:** the answer that was read goes from the download folder to the trash once it is in the game.

### GodPlanets V1.0.38

- **AI check (suite, new button):** gives your turn as text to an AI of your choice and takes its analysis, see "AI check in
  the suite". No token is needed, you use the chat of the AI.
- **Taxes and rates (planets.nu):** VPA64 minds which advantages of your race are switched off in the game. Without "200%
  Taxing" the host pays the Federation the single rate only; VPA64 used to show twice as much. The same goes for mining,
  ground combat, free fighters, mine laying and Quantum Torpedos.
- **Start:** a message that fits no rule no longer stops VPA64 with "Bad line number". It happened with a Sensor Sweep at a
  wormhole.

### GodPlanets V1.0.37

- **Check page, `Alt+S`, top:** "execute last simulation T…" lists only planned orders that can be carried out now. The order
  comes first, then in brackets what turned out differently.
- **Check page, bottom (new):** the last turn is simulated with the orders you gave and compared with what the host sent. The
  columns hold only the differences: plus green, minus red, one or two units dark. A planet counts together with your ships
  there, so moving cargo and building do not show. Mine fields, ion storms and foreign ships that left their course follow.
  This also helps to find mistakes of the simulation.
- **Growth of natives:** above 66,000 clans they grow only half as fast. Simulation and preview showed twice as much on
  planets.nu and THost; the new comparison brought it to light.

### GodPlanets V1.0.36

- **Check page, `Alt+S`:** three parts now: differences to the plan of the simulation, proposals of an AI, changes since the
  last turn. Each lists ships, then planets, by number. Lines with `[x]` say what was planned. The page uses the whole width.
- **Check page, new ships:** a ship built in the simulation is matched with the real one. It used to be shown as `lost`.
- **Analysis by an AI:** VPA64 reads it from a file and shows it as markers, notes and proposals, see "Analysis of a turn by
  an AI in VPA64".
- **Simulation, Mine Sweep:** your ships sweep in the simulation too, in the Campaign also starbases with that order. Foreign
  fields decay only once per turn, and `Alt+E` finds them in simulated turns.
- **Map:** layers such as ion storms (`Shift+I`) vanish completely when switched off.
- **Hint at the ship** (e.g. `CLOAK + enemy: fights`): it stands below `Enemy` and is no longer cut off. Without an enemy it
  goes at once.
- **Notes on a wide screen:** the text is inside its frame again.
- **Help files:** your own `.md` and `.txt` files open in the suite, other targets are marked. Links in the guides that lead
  to the browser carry "(Web)".
- **Tips and tricks:** revised. A tip without a mark holds for every host. New: debris disks and planetoids. Corrected: mines
  are laid and swept before the movement.

### GodPlanets V1.0.35

- **Tips and tricks** (suite, **Help files**): in a new order: general, planets, bases, ships, combat, mines, codes,
  scouting, diplomacy and all twelve races. More than 80 tips are new. A menu at the top jumps to each topic.
- **Friendly Codes** (suite, **Help files**): all codes with explanations, separately for all hosts, planets.nu, PHost,
  THost and the races, with the same menu.
- **Mines (planets.nu):** your own ship shows `Mines`: how many light years of this turn go through foreign fields, and how
  likely a hit is, red if it would be deadly. Measuring with the space bar shows the chance for each warp. Cloaked ships
  are counted with 1 % per light year, as measured in real games.
- **Laying and sweeping mines (planets.nu):** the preview enlarges only the field whose middle is closest, otherwise there
  is a new one. Sweeping reaches up to just under 6 light years from the edge. With a Command Ship (Campaign) mines are
  laid and swept at the new place.
- **Giving a ship away (planets.nu):** the name of the player stands behind `gsX`, also in the list with `?`. A hint reminds
  you that the receiver needs a clan on board.
- **Common mistakes, `Shift+F11`:** new are plundering or a ground attack on your own and allied planets, towing an empty
  foreign ship to a planet with `NUK`, robbing in a protofield, cloaking with a primary enemy, and cloning at the ship
  limit of the game. Each can be switched off, most of them stand at the ship as well.
- **Who knows whom** (player profile, `W`): choose a field, `Enter` shows the games of that pair, `T` fetches the turns in
  which both were there at the same time. Those who have left the game are listed too. Fetch the player profiles once more
  for this. Modelled on the Player Affinity Tool by derblondehans and Whisperer.
- **Alt+R:** factories and mines can be built in proportion, for example 2 to 1. The last percent of tax is left out if
  there are too few clans to collect it. Ideas from Economy Management by Leonce.
- **Ship list “Battle Order” (planets.nu):** now follows the rule of the host exactly, with priority intercept and Horwasp.
- **Dark Sense (Empire):** the planet shows the difference to the last report.
- **Glory Device (Fury):** the preview of the planet now counts the explosion, also for defense posts and Amorphous natives.
  It was missing completely.
- **Combat simulator (planets.nu):** one more bay per home world for ships with Emork's Spirit Bonus.
- **Enhanced Recycle (Campaign):** returns build points as players have measured them.
- **Maps that wrap around (planets.nu):** home worlds are found correctly across the edge. If the map is not a square, the
  suite tells you while loading that VPA64 switches the wrapping off.

### GodPlanets V1.0.34

- **Escape points, `Alt+E` (THost, planets.nu):** all in one view, always at warp 9. **Green:** in this turn into the warp
  well of a planet where the interceptor stops short. **Red:** two jumps, now to the point, next turn to the planet; the
  second jump is 81.5 light years at most on planets.nu, its target is shown below. **Yellow:** the others. `NO FUEL`
  warns when there is not enough fuel. `Shift+Alt+E` is gone.
- **Zooming and moving the map** work in `Alt+E` (and with the sweep points) as on the map: wheel at the pointer, right
  button and edge of the map, `Ctrl`+arrows.
- **End of the turn with far waypoints (planets.nu):** was sometimes predicted 1 light year off.
- **Allies and enemies:** the colours of the races are `AUTO` now and follow the alliance. planets.nu: both sides from
  “Safe Passage” on. PHost: both sides “Ship” or “Combat”. THost: from `ffX` until `eeX`. By hand: in the suite, settings
  of VPA, “allies and enemies (colours)”.

### GodPlanets V1.0.33

- **Warp circle, `Shift+W` (planets.nu):** shows the real reach of one turn now, 81.5 instead of 81.9 light years at
  warp 9.
- **`Shift+Y`:** for each selected mineral a full circle shows what is in the core, same colour and scale. The surface is
  dashed as before. “Minerals in Core” switches the core circles off.
- **Planets just taken:** while such a planet has the code it came with, the F of “FCode” is yellow. `R` rolls a new one,
  `F` takes your own.
- **Alt+R:** always rolls the first code of planets just taken, also when it is a number. Planets by hand and special
  codes stay.
- **Alt+R, start values for new games:** happiness at the growth limit 70 instead of 40, first building up to 16 defense
  posts instead of 15.

### GodPlanets V1.0.32

- **Taking a planet in the simulation (every host):** when a ship unloads clans on a free or foreign planet, it is yours
  in the simulated next turn if that works. The ground combat is calculated with race, defense posts and losses.
- **Will it be taken?** The result stands behind “Unload to N”: `new colony`, `TAKEN, 30 left`, `FAILS, need 41`, with
  unknown posts `need 21-86`. “Common Mistakes” warns with `S-NoTake`.
- **Alt+R, taxes:** `growth+` taxes already in the turn in which the happiness would go over 100, `growth` at 100 only.
  When natives or colonists are too unhappy to grow, `max money` is used. Start value for growing natives in new games:
  70 instead of 40.
- **Ship names (planets.nu):** `N` takes up to 30 letters, the whole name goes into the turn file.
- **Damage in ion storms (planets.nu):** behind “ION DRAG” and “INTO ION STORM” stands `dmg 29%`, `no dmg` or `LOST`,
  from voltage, mass, engine, fuel and experience. “Common Mistakes” shows `S-IonDmg` with damage and crew lost.
  Formula: Stefan Reuther; idea: Maberi.
- **Finding homeworlds, `Shift+B` (planets.nu):** finds many more of them. Maps with one homeworld in the centre and maps
  without an edge are handled, too; if they are placed at random, it says so. Idea: Meteor's Homeworlds.
- **Display:** the yellow rest at the lower right after the start picture is gone.

### GodPlanets V1.0.31

- **Rebels:** carriers with tritanium, molybdenum and supplies on board build fighters without an order. Forecast, mass
  and fuel now count it, with every host. With PHost `AllowBuildFighters` counts.
- **Neutron star clusters (planets.nu):** ships and bases at your own colony in the radiation have 150 % shield in the
  combat simulator. The base shows “neutrino -1PP”, the ship “up to 30% farther”. The range itself is not calculated
  yet, planets.nu gives no formula.
- **Way through mines (THost, PHost):** when the host reports how many light years a ship flew through mines, that part of
  its last way is thick and red, also when an ion storm hides the field. `Alt+M` counts from the other end. Idea:
  At0mix, model: Pablo (promano), VPA-Linux.
- **PHost, missions 24 and 32:** the forecast loads from the friendly planet and builds torpedoes (24) or fighters (32).
- **PHost, experience:** chunnels count, training also with the same friendly code of ship and planet.
- **Mine fields under an ion storm (THost, PHost)** are no longer forgotten.
- **Alchemy (THost, PHost):** codes the host does not know count as no code.
- **Reading a turn again (`/M`):** the trail of the ion storms stays.

### GodPlanets V1.0.30

- **Ships that are probably there (planets.nu):** you do not see foreign ships at planets. If one wins a fight there in
  this turn, it now stands in the list with a yellow `?`, with weapons, damage and crew after the last fight, marked
  “ASSUMED HERE”. Ships in sight that fought also get their weapons and state from the fight.
- **Mine fields at a nebula (planets.nu):** they decay three times as fast. The forecast and the simulation now count it,
  the field shows “Nebula: 3x”.
- **Black hole (planets.nu):** mine fields and ion storms nearby show that they may drift towards it. planets.nu does not
  say how far, so nothing is calculated.
- **Campaign games:** with Advanced Cloning a clone goes before the normal build, so `S-NoCln_S` is gone there. Enhanced
  Recycle: the base shows the priority points of the recycled ship. `S-RobFull` warns when robbed fighters find no room.
- **Cut-off text** in the ship list and in the list of the ships of the next turn fixed.
- **Export** takes the shared files (`PLANET.NM`, `HULLSPEC.DAT` ...) along for games with THost and PHost. The
  standard files of V1.0.29 are no longer included: c2nu and unpacking create them.

### GodPlanets V1.0.29

- **Handing over games:** **Export** makes a ZIP file of a game, **Import** creates it again elsewhere. Login and access
  key never go along, the registration only on request.
- **Standard files:** `PLANET.NM`, `RACE.NM`, `STORM.NM`, `XYPLAN.DAT` and the lists of ships and weapons of VGA
  Planets 3 are now included. A game with THost or PHost runs without an old VGA Planets folder. Your own files stay.
- **Login:** “Show the password”, and if it fails a window says why. **Fetch turn** without access opens the login right
  away.

### GodPlanets V1.0.28

- **planets.nu, upload:** only what changed goes to the server, in small packages as in the browser. So far the whole
  turn went in one block, and in a large game the server gave no answer to that any more. If it breaks off,
  **3 · Upload** goes on from there. The program waits up to 2 minutes for each package, and the report names what is
  being sent.
- **Tips and tricks:** 19 new tips on economy, hiding, friendly codes, webs and enemies.

### GodPlanets V1.0.27

- **Mine simulation (`Shift+F10`):** crash with “Error 207” fixed. It came when a minefield explodes completely while it
  is laid and lies in a foreign field, with every host.
- **planets.nu, starbase:** all tech levels can be bought. Without a registered `PLANETS.EXE` or `REG.KEY` it ended at 6
  before.
- **Planet as the destination:** `Ctrl+Enter` and double click put the waypoint at the edge of the warp well again (since
  V1.0.18 it was always the centre). This holds with `G` on or with `AutoUseGravity` in the VPA64 settings. Set to the
  same planet once more, the ship flies exactly to the planet; with warp 1 at once. Waypoints already set stay as they are.
- **THost and PHost, registration:** a valid `fizz.bin` in the game folder counts now and is no longer overwritten.
  `REG.KEY` goes first, then `PLANETS.EXE`.
- **Calculator (`Alt+C`):** the prices of the torpedoes stand in a column.

### GodPlanets V1.0.26

- List of codes (`?` in the code field): the `FCODES.TXT` that comes with the program is now up to date with it. With
  V1.0.25 `mda` and `EDF` were missing there, and `con` and `LFM` still showed for planets.nu.

### GodPlanets V1.0.25

**Ion storm**

- **Drag only from 150 MeV on:** until now a growing storm counted as dragging from 143 MeV on. But it only drags when it
  really reaches 150; ships that had aimed against it then stood in open space. Now only 150 MeV and more is counted and
  warned about. At 140 to 149 MeV and growing it says "ION 147 MeV, may drag" in yellow and `S-MayDrag`.
- **`Alt+I`:** the course line begins where the drag ends, "Dest" and "ETA" show the real target. The warp stays. When the
  ship does not get there, it says "ION AIMED, NO WARP", "NO FUEL" or "2 TURNS" in red. A new waypoint ends the
  compensation. The text at the top is gone.
- **`Alt+E`:** sweep points and escape points count the drag; a point that is set is already compensated.
- For sweeping the place after the drag counts (planets.nu and THost) or the one before it (PHost), in the mine simulation
  as well.

**Other**

- **`F12`:** only shows the friendly codes that the host of the game knows, now for planets.nu, too. On a ship it opens the
  page for ships, on a planet the one for planets; `F12` goes on.
- List of codes (`?` in the code field): `mda` and `EDF` new for planets.nu; `con` and `LFM` no longer show there.
- PHost, mine simulation: the decay was taken off a second time when drawing.
- Suite: finished games are grey in the list.

### GodPlanets V1.0.24

**Sweeping mines, `Alt+E` and the mine simulation (`Shift+F10`)**

- **Range corrected:** V1.0.23 still counted ships that stood just too far away, so `Alt+E` could offer points inside the
  field. Now the rule of the host counts: planets.nu less than 5 ly from the edge (webs less than 1), THost and PHost the
  value from the settings of the game (5 and 0 if not given, with PHost 10 and 5).
- Under each field that is swept, the mine simulation names the units left and the ships in their order, for example
  "1443 units: S12". "storm" means an ion storm over the centre of the field prevents the sweeping.
- Ion storm over a field now by host: with planets.nu and THost it stops the beams, fighters of the Colonies go on
  sweeping. With PHost it only counts with `IonStormsHideMines` and when the storm is larger than the field.
- planets.nu: carriers of the Colonies also sweep without beam weapons in the simulation.

**All hosts**

- **Super Refit and warp:** the refit comes before the move. When the warp set costs turns although the engine is faster
  after the refit, the ship screen says "refit: W9" and the common mistakes `S-RefitWp`.
- **`F12`:** help for the friendly codes of THost and PHost on three pages; `F12` goes to the next one. A first draft after
  VPA-Linux by Pablo Romano Gómez. For planets.nu the list with `?` in the code field stays.
- **Pillage:** the forecast no longer counts money and supplies on board twice and rounds the losses correctly. Dead
  natives were computed from the colonists.
- PHost: a Rebel Ground Attack raises the happiness of the natives by 40 (otherwise 30). Ion storms with 0 MeV are no
  longer read.

### GodPlanets V1.0.23

- **`Alt+E`, sweeping mines:** now works with every host (THost, PHost, planets.nu). The ranges come from the settings of
  the game; with PHost the decay comes before the sweeping, with the others after it.
- **Your own sweeping counts:** ships on Mine Sweep sweep before anything moves. The points now lie round the field that
  is left then. The dashed white circle shows it, and the panel says for example "M3: R68 > R30, swept by S12 S56 (5.4 ly)". Only
  ships that really reach the field count: they sweep in the order of their numbers, and each one makes the field
  smaller, exactly as in the mine simulation. A distance in brackets means the ship is only just in reach: keep a little
  room there. From the second turn on only ships that stay where they are count.
- If the field is gone after this turn, `Alt+E` says so. The red warning "the ship stands in ..." only comes when the ship
  is still in the field after the sweeping.
- With the centre of the field in an ion storm, beams do not sweep it; that is counted, too.

### GodPlanets V1.0.22

**All hosts**

- **Alt+R, taxes:** new way `growth+`, and `growth` now works as in Randmax: 0 % until the happiness would reach 100 next
  turn, then once so high that it falls to 70. `growth+` goes a little deeper, by what it climbs back in one turn, never
  under 40. When nothing grows any more, `max money` follows by itself. `growth+` is the start in new games; running
  games and your rules saved with `D` stay.
- **Alt+R, rules for one planet:** key `T` sets the way to tax, the happiness and the highest tax only for this planet,
  natives and colonists apart. Such planets have a yellow star, `R` resets all. `randmax.ini`: `n40`, `c70`, `t`, `a`,
  `ntn`, `ntc` of a planet are taken over.
- **Calculator (Alt+C):** the price stands behind every torpedo. At planets.nu Quantum is the eleventh line.
- **Terraforming:** the forecast counts the temperature that ships in orbit change (was missing).
- **Build screen:** nothing is left over when you change from tubes to hulls, engines or beams.

**Only planets.nu**

- **Special codes** work in every spelling (`Hyp`, `mKt`, `Dmp`). To avoid a fight codes still have to match exactly.
- **Code `dmp`:** hulls stay in the store, the parts give all of their minerals. Torpedoes only if the game says so.
- **Torpedo names:** whole names in the store ("Heavy Proton+", "Quantum"), elsewhere `LProton`, `HProton`, `Quantum`.
- **Hisssss:** the highest number per planet and "own hulls only" of the game count everywhere.
- **Federation, Super Refit:** a warning at the base and in Common Mistakes when `dmp` or a new ship takes parts that a
  ship still needs, and when a set is not complete.
- **Common Mistakes, new:** more than one `mf?` code, homeworld in danger with riots to follow, intercept beside a Moscow,
  sweeping with a storm over the centre of the field. Explained in the help: `Shift+F11`, then `N`.
- **Sweeping in a storm:** with the centre of the field in the storm beams do not sweep, fighters of the Colonies do.
- **Chunnel:** no lowest distance and a start while moving where the game allows it; hives stay behind if the game says so.
- **Covert Data Link:** turn and chance stand only at codes that your own super spy has brought.
- **Player profile:** key `W` shows which of the players know each other from other games. Fetch the players again in the
  suite first.
- **Neutron star clusters:** notes at the cluster. The longer way is not counted, the formula is not published.

**Only in Campaign games and only with the advantage active**

- **Counted:** more free fighters, pillage times 2.5, Robots grow as at 50 degrees, clans from supplies and minerals, money
  between bases and by Trade Stations, ground combat 5:1, fuel of the Energy Defense Field, Call to Hive, Sunburst, fear,
  20 % less fuel in your own mine field, hidden and dense mine fields, bases lay and sweep mines, ion shield of the bases,
  the same code in a fight takes the shields of the enemy.
- **Warned:** Web Cloak outside the webs, Blink Cloak in the second turn, Stack Ships, Call to Hive, EDF without effect.
- Checked with changed test games only, not with a real Campaign game.

### GodPlanets V1.0.21

All of it planets.nu only:

- **Interdiction field:** if a foreign field lies on the way of a hyperjump and your ship is lighter than the field is
  strong, the ship screen shows `HYP STOPPED? field N` in red. Chunnels that begin or end in a foreign field show
  `NO CHUNNEL? field N`. Where a stopped ship ends up is not known and not calculated.
- **Aggregator Class Interdictor:** a new picture of our own.
- **Botanical natives:** the name is shown, colonists grow twice as fast there and half as many more find room. The rise
  of the government level is not calculated.
- **Valiant Wind, mission "Build Ftrs":** forecast and simulation reckon with up to 3 fighters, and up to 2 more for
  each Red Wind at the same planet, as far as tritanium, molybdenum and cargo room allow.
- **Friendly codes of foreign planets:** known codes are now shown at the planet (they were often missing). With the
  advantage Covert Data Link the turn of the code and its chance to still work stand next to it, such as `T11 70%`.
- **Common mistakes:** `S-NoLayM.` also reports ships that are to lay mines in the name of the Robots if the game has
  "Hardened Mines".

### GodPlanets V1.0.20

- **Educator ships (Enlighten and others, planets.nu only):** planet, ship and map show the real tax value of the
  natives, between two levels of government, too (`G:85%`, `G:90%` …). F'cast and T+1 show the next step. Income,
  forecast, planet manager and simulation reckon with it.
- **Intercept:** the list of ships comes for a single ship, too, `Enter` confirms. Your own ships are found even if
  layer `S` is off.
- **Lists of ships** (intercept, tow, transfer) show whole names.
- **Diplomacy:** the envelope has a column of its own, the names of the players are whole. The page is as wide as it
  needs to be.
- **Messages:** the current turn stands at the top, and every message says how long ago it was.

### GodPlanets V1.0.19

- Unowned planets now show the forecast like your own ones, in the columns F'cast and T+1, including what a ship
  drops there. The old forecast lines on the map are gone.
- `Shift+F` no longer leaves a black strip at the bottom of the map. The ships of the next turn still stand there, but
  only if there are any.

### GodPlanets V1.0.18

- **Cloning:** the minerals and the money of a clone are kept as soon as it is ordered: planet and base show only what is
  left, and no more can be loaded or spent. In the turn file all stays on the planet, as the host takes it itself. With a
  friendly code other than `cln` it is free again.
- **Hyperdrive:** if the target is 340 to 360 light years away, VPA sets the friendly code to `HYP` itself. If the planet
  itself does not fit, it takes the nearest point from which the warp well still pulls the ship in. A target that is no
  jump gives the old code back.
- The ship shows "JUMP (HYP)" with the distance, or why it does not jump: "NO JUMP" (distance, fuel below 50 kt, code).
- Cost of torpedo tubes when cloning corrected in the forecast and the warning `S-NoCln`.
- **Suite:** no more overlay over the games.

### GodPlanets V1.0.17

- **Diplomacy (`Alt+D`):** the envelope stays after reading. Yellow closed = new, yellow **open** = read, but not answered
  yet, green with an arrow = answered, grey open = only to all. Notes of the Diplomatic Council do not count.
- **Suite:** the envelope of a game stays yellow and open as long as a player waits for an answer.
  Before, answered messages often counted as not answered.
- **Messages:** all times are local time. Before, sent ones had local time and received ones UTC, so an answer could stand
  after a message that only came later.

### GodPlanets V1.0.16

- **Suite, planets.nu:** a turn that is uploaded but not marked done is yellow (red from 2 hours before the host run),
  no longer green. A hint names the missing step "4 · Mark turn done".

### GodPlanets V1.0.15

Field of the Interdictor, after the tests of Darian_Sturmfels (PlanetsCon LIVE 2026):

- A lighter ship moves on in the field as long as it comes closer, and stops at the point of its course nearest to the
  centre. This also holds for ships that only fly into it. Simulation and warning now work this way.
- A tow that flies into a field breaks at the edge: the towed ship stays there, the tower goes on ("TOW BREAKS at
  field"). This also holds in own fields.
- `Alt+E` no longer reports ships as held in the fields of friends.

### GodPlanets V1.0.14

- **Suite:** the games have colours (white, yellow, red, green) and an envelope for messages, see the overview of the
  suite.
- **Interdictor, `Alt+A`** instead of `Alt+E`: the table only shows on the key, in two halves (warp 1-5 and 6-9). So
  there is more room below the ship for the foreign ships, also those last seen up to three turns ago ("seen T12").
  `Alt+E` is for the escape points again.
- **Warnings at the Interdictor:** waypoint set, but the field keeps the ship; no fuel; less fuel than one turn at full
  warp burns.
- **Setting a waypoint** switches the Interdictor of the Empire to Dark Sense, of other races to Sensor Sweep, if the
  mission was Interdict, Exploration or Sensor Sweep. Other missions stay.
- **Missions of planets.nu** stand in the mission list itself (`M`), without "NU-Ext.Misn.".

### GodPlanets V1.0.13

- **Aggregator Class Interdictor (planets.nu):** below the ship list you see whether the field is on, in red also what is
  missing. The table gives the radius (ly), the mass limit (kt) and the number of foreign ships held for each warp; the
  warp that is set is highlighted, the best one green. Below it the ships: held, "STOPPED" (its course leads away), the
  warp that would hold it, or too heavy.
- **On the map:** red rings round held ships, yellow ones round ships the field could hold, grey ones round ships that
  are too heavy. A field that is off is dashed yellow.
- **`Alt+E`** shows all ships for each warp; `Enter` now sets the warp and the Interdict mission together.
- **Warning `S-IntrOff`** in `Shift+F11` if the field is off although there are ships in reach. With the field on the ship
  also stays in forecast and simulation. Players with Safe Passage are not held.
- **Suite:** when there is a new turn on planets.nu, the game no longer says "done" but "new turn".

### GodPlanets V1.0.12

- **Turn checker built in:** c2check by Stefan Reuther checks turns for THost, PHost and PlanetsCentral before uploading;
  no separate program is needed. It also works when VPA has deleted the result file after unpacking it (the default) –
  until now the check was skipped then.

### GodPlanets V1.0.11

- **Simulation, "PLANNED":** orders of an earlier plan are given again in every simulation. Below the ships, planet, base
  and ship now show what is planned there, for example "To ship 105: 1507 MC, 70 Du".
- **Drop a plan:** in the simulation `Del` drops all planned orders after a question. If an old plan is kept, the question
  after `+` says so; `D` drops it and starts new. The real orders stay.

### GodPlanets V1.0.10

- **`Shift+F` off:** the double line in front goes together with the column "F'cast".

### GodPlanets V1.0.9

- **Starbase:** the screen is built like planet and ship: aligned colons, on the right "F'cast" and the next turn for
  defense, damage and fighters, and next to them minerals, supplies and money of the planet, now and in the next turn.
- **Storage of the base:** hulls, engines and weapons with their whole names.
- **Future ships at the bottom of the map:** whole names, each in the colour of its race, shortened if there is no room.
- **`Shift+F` at the base** no longer drops the selection.

### GodPlanets V1.0.8

- **`Shift+F` off:** of the two columns only "F'cast" goes away. The next turn (for example T14) always stays, for planets,
  ships and while moving cargo.

### GodPlanets V1.0.7

- **`Shift+F` switches the whole forecast:** "F'cast" and the next turn for planets, ships and while moving cargo, and the
  ships of the next turn at the bottom of the map. Off: no columns, the happiness stands in `{}` again. It is on in new
  games. For a ship under PHost with remote control `Shift+F` sets the remote control; switch the forecast on the map
  before.
- **Distance:** the lines of the table end with the column Fuel.

### GodPlanets V1.0.6

- **Moving cargo:** "F'cast" and the next turn stay and follow every change. They show the side that is underlined, ship or
  planet; `Tab` switches. The name left of the columns says which one it is.
- With an overloaded ship cargo went in the wrong direction; fixed.

### GodPlanets V1.0.5

- **Planet screen:** natives and colonists are shown in clans, without the two zeros at the end. The happiness of the next
  turn stands only in the last column. For foreign planets without this column it stays in `{}`.

### GodPlanets V1.0.4

- **Planet and ship screen:** two new columns on the right. "F'cast" shows what changes until the next turn, the last
  column (orange, for example T14) what is there then. For a planet the cargo of your ships in orbit is counted in, as
  the forecast always did. They follow at once when you change taxes, mines, factories and defense.
- The forecast of layer `F` no longer stands on the star map for planets and ships. The ships of the next turn stay at the
  bottom of the map.
- All colons stand in one column. New for planets: megacredits and supplies together ("MC + Sup").
- The letters of the map layers (`Shift` + letter) stand in one row, in the order of the alphabet.
- **Long names:** names of ships and hulls in full length. Long ship names from planets.nu from the next download on.
- **Better forecast:** the change of the happiness was counted twice, so growth or income was missing although the
  happiness is high enough. Planets without natives wrongly lost mines and factories in the forecast.

### GodPlanets V1.0.3

- **Wide screen:** VPA always fills the whole screen, there is nothing to set. The panel on the right is wider and has the
  same width everywhere, the star map gets the rest. On a 4:3 screen the map is narrower instead. Build screen, scores,
  diplomacy, fights and the other full pages stand in the middle for now.
- **`K` at an own planet and in the planet manager (`Alt+R`):** a box for factories, mines, defense and taxes. Each value is
  automatic, a number of your own, "all" (`M`) or stays as it is (`S`). What you do not set is planned by the automatic
  every turn as before. Your values hold for all turns and stand in yellow beside the `K`. At the planet `Enter` works at
  once. `K` in the box puts the whole planet by hand or back.
- **randmax.ini:** when it is read, lines with "keep" become your own values for factories, mines and defense.

### GodPlanets V1.0.2

- **planets.nu, ion storms uncover:** ships with a cloak mission in a storm, even a weak one, show a red "ION DECLOAK". If
  a ship flies cloaked into a storm it says "INTO ION: DECLOAK" (uncovered in the turn after). In Common Mistakes
  (`Shift+F11`) the lines are "S-Decloak" and "S-IntoIon", with the voltage. Not for ships with an advanced cloak.
- **Settings:** the lines for vpa64.exe, Perl, c2nu, Randmax and Randgen are gone, because everything is built in. They
  do no harm in an existing VPA64SUITE.INI.
- **New pictures:** ships, planets and the starbase come from Planets VCR Sim by Kecupo, with his permission. They are
  shown in full resolution in the build screen, the fleet report, the simulator and in fights.
- **Sizes:** in the build screen and the fleet report every ship nearly fills its frame. In fights and in the simulator
  small ships are smaller than large ones. The ships face each other.
- **planets.nu:** ships above number 105 show their own picture if there is one, others that of their basic model.
- **Fights:** a starbase looks like a starbase. Only the explosion is left of a destroyed ship. Beams spread over the
  whole height of flat ships, too.
- An old `RESOURCE.PLN` in the folder `vpa64` is no longer needed.

### GodPlanets V1.0.1

- **Alt-B** shows under "Tech needed" the tech levels that hull, engine, beams and tubes really need.
- **planets.nu, Tow:** megacredits that were set for a ship in the browser and taken back in VPA64 no longer count twice when
  the ship is then set to Tow.
- **planets.nu, Bloodfang Corruptor:** the enemy (except the Federation) starts the fight with uncharged beams and tubes, in
  the simulator and in replays. In the simulator it also has two fighter bays less.
- **planets.nu, Cyborg:** a changed limit of the native tax is respected.
- **planets.nu, a race that plays more than once:** sensor sweeps, distress calls and surrenders give the planet to the right
  player if he is known already.
- **planets.nu, Mine Info:** "Safe with FC" shows the friendly code of a foreign field when one of your ships was granted
  safe passage with it. From the next fetched turn on.
- **After an update:** if the old core is still in the folder, GodPlanets says so and does not start VPA64 with it.

### GodPlanets V1.0.0

- VPA64 4.1.85 and the suite in one program for Windows and Linux, without Perl and without a separate `vpa64.exe`.

### VPA64 4.1.85 and before

What changed in VPA64 itself, newest first. All details are in
the guide of [VPA64](https://github.com/quapla/VPA64).

### 4.1.85 · c2nu 0.4.45

- **planets.nu, a race that plays more than once** (custom games): the second player of a race was taken for
  the first, so his ships looked like your own and his scores replaced yours. Now every player has a number and a
  name of his own, e.g. "The Feds 2", with the rules of his race. Ships, planets, mines, fights, scores,
  messages, primary enemy and diplomacy keep them apart, also when uploading.
- It needs **c2nu.pl 0.4.45** (included) and works from the next turn fetched. Turns that are already in the
  database stay as they were. Up to 11 players; more cannot be told apart, c2nu says so.

### 4.1.84

- **`Alt-Shift-E`: escape over two turns** (planets.nu). Shows only those escape points from which warp 9
  brings you into the warp well of a planet next turn, while an interceptor beside you cannot reach that well. A
  line leads to the planet. `Enter` sets waypoint and warp 9, `Alt-E` again brings both back.
- **Mass of a foreign ship:** `C` or `N` on its screen sets fuel and cargo in kt (shown yellow). The burn of a
  tow is counted with it. Empty input = as seen. It holds until VPA64 is closed, the database keeps the seen mass.
- **Combat simulator without animation:** if a ship is destroyed or captured in more than 74.9 percent of the
  fights (`S`, `Shift-S`, `W`, `Shift-W`), the explosion or the boarding party is shown at the end. Any key stops it.
  The percentage of captured planets was wrong (0.0) and is right now. `W` without two units does nothing.
- **Planet screen:** only `K` is left of the line of the planet manager, in the column of the `C` above: white =
  automatic, yellow = by hand, gray = whole game manual.
- **Costs of a starbase** are shown only on planets where they differ from the usual ones (debris disks).
- **Fixed:** possible crash when transferring to a ship without data; colour of the mining rate.

### 4.1.83 · suite 0.46 · window suite 0.60

- **Planet manager: automatic mode (default).** Every new turn all planets are set once when VPA64 is
  started: taxes, buildings, codes. `K` (planet screen or `Alt-R`) keeps a planet by hand, it then stays as
  it was last set. `A` in `Alt-R` switches the whole game to manual: nothing is set at the start, `Enter`
  applies the plan. What you change yourself stays in this turn. A turn that was already played with an
  older version is left alone, the automatic mode begins with the next turn (at once: `Alt-R`, `Enter`).
- **Three ways to tax:** money now, max money, growth (never under 70 while they grow). **Start phase:** the
  first 15 turns of every new planet have a way of their own (natives: money now). `G` sets the way for
  one planet.
- **Rules of the races:** tax rate (Federation), highest native tax and assimilation (Cyborg), desert
  advantage (Crystals) are counted and shown on pages 2 and 3. For the Cyborg the plan counts how the natives
  vanish.
- **Buildings:** few factories and mines where natives pay well (from 170 MC for 1 percent), sell supplies above
  a number, defense posts and fighters of the starbases.
- **Map layer `R` (`Shift-R`)** shows only what was changed in this turn, with the values (6>16%, f+m+d
  built): green = by the manager, yellow = by you.
- **Suite 0.46 · window suite 0.60:** the step "Optimise planets" (Randgen64, Randmax64) and the button
  randmax.ini are gone. An existing randmax.ini is read once by VPA64. Old lines in VPA64SUITE.INI do no harm.

### 4.1.82 · suite 0.45 · window suite 0.59

- **Planet manager (`Alt-R`):** taxes, buildings and friendly codes of all your planets in one go, in
  place of Randgen and Randmax. For every planet it tries all taxes over the next turns and takes the plan
  with the most money, by the rules of your host; early in the game money now counts more. The list shows
  now -> planned, the box below says why. `Enter` applies, `Esc` changes nothing, `K` keeps a planet by
  hand. Pages 2 to 5 are the rules. An existing randmax.ini is read once. The rules are kept in
  `VPA64MGR<player>.DB` in the game folder, defaults for new games in `vpa64\VPA64MGR.DEF`.
- **Leave out step 2** ("Optimize planets") in the suite when you use the manager, and switch Randmax
  off in the game settings; both would set the same planets.
- **Map layer `R` (`Shift-R`)**, below the `L`: green circle = tax changed this turn, yellow square = by
  hand, red triangle = happiness under 40.
- **Moved keys:** new random codes on all planets `Alt-Q` (was `Alt-R`), the same random code on planets or
  ships with the same code `Ctrl-Q` (was `Ctrl-R`), 6-turn range of ships `q` (was `Shift-R`; `Shift-Q` is
  taken). `R` alone stays.
- **Simulation (+), towing:** the red lines about tows on the map are gone. The ship screen tells it now:
  a foreign ship whose data you do not know is "assumed to be towed by 14" (also in the real turn); a sure
  tow stays "Being towed by 14". If a tow failed, the towing ship says why in red below its mission, e.g.
  "tow failed: one engine" or "tow of 45 broke: its warp 9".
- **Small font:** the small texts use the free font Little Character by S M Astrid Bin (SIL Open Font
  License 1.1) instead of the old Borland font. Same widths; umlauts and accents are now right. With
  "Font = VPA64RUS.FNT" in VPA64.INI the small font shows Cyrillic letters.
- **Suite 0.45 · window suite 0.59, planets.nu:** a turn that is marked done stays done. Before an upload
  the suite asks the server whether it was done already (also when marked in the browser) and marks it
  again afterwards. The list takes over "done" from the server, too.

### 4.1.81

- **Simulation (+), towing:** a foreign ship in tow now comes along (before, the tow was dropped and the
  ship flew on), its mass counts for the fuel. A tow breaks by the rules of the host (planets.nu, PHost
  with its options, THost); ships with one engine or without fuel do not tow; several towers, chains and
  rings are resolved. A tower that fails moves alone. After the turn the towed ship has warp 0 and no
  waypoint. planets.nu: a tow stops before a debris disk or star cluster. Lines on the map of the
  simulated turn say which tow failed and which was only assumed to hold (foreign ship, data unknown).
  The forecast of the next turn (F'cast, Shift-F1, Shift-F2) uses the same rules.
- **Simulation, planets.nu:** Cloak+Intercept of the Bird Men follows its target like Intercept.
- **Costs of a starbase:** below the minerals a line in small letters shows what a starbase
  costs here (planets.nu: mining station and base in star radiation, too). Green = lies on the
  planet, yellow = with the cargo of your ships in orbit, red = missing. Supplies count as MC.
  While beaming, the line appears at minerals and money and includes what is being beamed.
- **Debris disk (planets.nu):** supplies beamed down together with clans now count. The display
  also gives the supplies eaten next turn, how many clans stay for good and with how many
  factories.
- **Planet names on the map** stand centred above their planets again; since 4.1.1 they were
  shifted to the left. Where planets are close together a name moves below, to the right or
  to the left instead of covering another one.
- **Ground combat line (`GC`)** is no longer cut off; behind it, small, the value with the
  defense posts there are now.
- **Merlin (planets.nu):** experience as in the client, 1 point for each 100 supplies used.
- **`Alt+E` (planets.nu):** fields of players to whom you give Safe Passage are no longer
  offered for sweeping, your ships do not sweep them.
- **Rebels at 15 to 19 degrees:** limit of 90000 clans also in simulation and growth table.
- **Statistics by message** work again between VPA64 and the DOS versions. Between two
  VPA64 both sides need 4.1.81.
- **c2nu.pl 0.4.44:** a tow mission with megacredits for a planet (or jettisoned) set in the web
  client went out with 0 MC; now the MC stay in the order. If the ship gets another transfer
  target in VPA64, they stay on board. The fields of the web client which VPA64 does not know
  (pods, pod target, development level, natives, target of the starbase mission) are now sent,
  too, unchanged from the fetched turn.

### 4.1.80

- **planets.nu, planetoids in debris disks:** no growth is shown any more; the limit is 0
  clans, 500 with a mining station, and the loss per turn is given. Also in the simulation
  and the growth table. Losses by overpopulation follow the planets.nu client everywhere.
- **Diplomacy (`Alt+D`), row of the Crystals:** the colour shows how safe you are from their
  webs: green = safe, yellow = hits, red = hits and drain, white = unknown.
  planets.nu: at “they offer”, PHost: sign in the column Mine. THost reports nothing on this.
- **Crashes fixed:** click on a foreign ship with an unknown hull; keys `n`, `o`, `O`, `p` on
  a planet without data; PHost commands (e.g. an alliance) when saving.
- **Old DOS files** with notes and statistics (`VPANOTn.DAT`, `VPASTAn.DAT`) are read
  correctly, VPA64 hung before. A damaged file is reported and kept as `.BAD`.
- **Calculator (`Alt+C`):** large and negative numbers, a message for division by 0, only
  `Del` clears.
- **Ion storms:** no more stray trail lines on the map.
- **Scores (`F10`):** build points of earlier turns appear also when a turn was saved twice.
- **Unlimited fuel (planets.nu):** looking at a damaged ship no longer changes its warp.
- Several small fixes: cursor and screen saver after midnight, key `0` in menus, fighters in
  “planet next turn”.

### 4.1.79

- **Cancelling a build order:** all parts built for it are sold again and the minerals
  and money are returned. This had not worked since 4.1.65.
- **Merlin, Refinery and Aries (planets.nu):** the Merlin converts in whole lots of
  9 supplies; `alt`/`ald`/`alm`/`NAL` count in upper and lower case; the Refinery
  uses duranium, molybdenum, tritanium in this order; `NAL` also stops the Aries.
- **Too little fuel (planets.nu):** the ship is shown as far as it really gets.
- **Simulation, intercept:** the interceptor moves after its target and flies to where
  the target is then; whole chains at planets.nu (by game setting) and in PHost.
- **Mines (planets.nu):** normal mine fields of a player who grants you Safe Passage or
  more no longer count as an obstacle when choosing a sweep point (`Alt+E`).
- **Friendly codes (`?` + Enter, THost/PHost):** the base codes (`PB1`–`PB9`, `dmp`)
  are now in the list there too.

### 4.1.78

- **planets.nu, `Alt+B`:** Each race shows only the hulls it can build in this game
  (ship list settings of the game; your own race: the list of planets.nu). Before,
  it listed all variants of all games.
- **planets.nu, `F5`:** The hull choice shows only hulls that a race of this game can
  build; ships of the map still with Space. In all games the choice now goes by
  number: with the same beginning of the name the first hull was taken.
- **Fuel (planets.nu):** Super Transport Freighters with the value of the game
  (usually 70%), and all your ships with "Improved Fuel Economy".
- **Game settings (planets.nu):** web warnings know the immunity by diplomacy and
  the Sapphire, webs without a friendly code show none; the simulation knows planet
  immunity (scouts, gunboats) and chained intercept.
- **Friendly codes (`?` + Enter, planets.nu):** `rb1`–`rb9`, `bdX` and `nad`/`nat`/`nam`
  only where the game allows them; `PB1`–`PB9` and `dmp` are now listed too.
- **c2nu.pl 0.4.42:** writes `[RACEHULLS]` by the rules of the game. This works from
  the next fetched turn; at once if you delete `VPA64NU.INI` in the game folder and
  start the game with the suite.

### 4.1.77

- The full hull name in the small font is shown only in the **build screen**;
  the ship screen shows the short name again, as before 4.1.75.
- Burn with cloak fuel shows the sum: `Burn: 44+24=68kt`.

### 4.1.76

- **planets.nu cloak fuel as the planets.nu client:** the movement fuel of
  each turn is computed with the cloak fuel still on board (D7c, 2 TWD, warp
  9, 213.5 ly: 45+24 = 69 kt, was 44+24 = 68). `VPA64.INI` `[Interface]`
  `NuCloakFuelModel = Host` gives the old host order. Which model is right
  shows after the next host run in the fuel left in the ship (in the example
  45 kt with the client model, 46 kt with the host model).
- **Distance mode:** `C` switches the cloak on/off (now also in the help); no
  stray “C” right of the table when the ship does not cloak. Fixed: `C` in
  distance mode from a planet without data crashed.
- **F'cast** (cargo after the next turn): “?” for unknown values of foreign
  ships (was -1/ZERO). PHost/planets.nu: a ship short of fuel no longer ends
  with negative fuel in the forecast.

### 4.1.75

- **planets.nu: up to 255 hull types and 255 hulls per race** (4.1.74: 232
  types, 48 hulls per race) – the list of a race is never cut any more; the
  build screen list scrolls (“Hulls: 41-60 of 60”). Needs c2nu.pl 0.4.41. The
  database stays readable by 4.1.74/4.1.73; do not play a turn with more than
  48 hulls with 4.1.74.
- **Messages:** the rules in `VPA64.MSG` are robust against long planet, ship
  or race names that wrap (new line forms `9+`, `[text]+`, `[text]+1`). A Dark
  Sense report on a planet with a long name no longer gives “Bad string
  position” at the start; Sensor Sweep, Exploration and “colonists massacred”
  are read again with wrapped names.
- **Cloak mission for planets.nu hulls** (e.g. D7c Painmaker): offered by the
  hull functions (`HULLFUNC.TXT` with the planets.nu hull ids).
- **Cloak fuel** counts in Burn/ETA, the fuel warnings and the simulation, shown
  as `Burn: 43+24=67kt` (movement + cloak). planets.nu: fuel uses floor(mass/10)
  as the planets.nu client; no cloak fuel for advanced cloakers.
- **`F11` switches window/full screen** like `Alt+Enter` on every screen; go to
  a saved turn is `Alt+F2`.
- The build screen shows the **full hull name** (small font when it is long;
  4.1.77: build screen only, the ship screen stays as before).
- **c2nu.pl 0.4.41:** `hullspec.dat` with 255 records, hulls of the own race
  up to 255 (`[TRUEHULL]`, storage and build orders of the places 21–255).

### 4.1.74

- **planets.nu: up to 48 hulls per race** (4.1.75: 255; was 20; e.g. campaign games). The
  hull list in the build screen scrolls (“Hulls: 21-40 of 48”; 4.1.75: 255); ships of the
  places 21–48 (4.1.75: 21–255) can be built and hulls stored. Needs c2nu.pl 0.4.40. If
  planets.nu lists more than 48 hulls (4.1.75: 255), c2nu and VPA64 warn at the start, the
  build screen shows “+n” in red and the rest is cut off – build those in the
  planets.nu client.
- **Important:** after using 4.1.74, do not play a planets.nu game with more
  than 20 hulls with an older VPA64 (before 4.1.74). The database stays
  readable, but the older version does not know the places 21–48 (4.1.75: 21–255).
- **Build screen `n`** (resources of the next turn) showed the hull catalogue
  of the race (Alt-B view) instead of the hulls you can build. Fixed: `n`
  shows the buildable hulls, read only.
- **planets.nu: planets above id 500** (e.g. 501–508 on larger maps) are
  drawn, can be clicked and found with `F7` and count everywhere (simulation,
  lists, ship limit). Before, only their connection lines were shown.
- **`+` (simulation) always asks** “Simulate the next turn(s)?”, not only the
  first time.
- **Messages (`Alt+D`, planets.nu):** `Esc` asks “Save message? Y/N” as in
  `F3`; `Y` puts it into the outbox, `N` throws it away. `Ctrl+Enter` no
  longer sends (new line).
- **c2nu.pl 0.4.40:** hulls 21–48 (0.4.41: 21–255; storage and build orders), `[TRUEHULL]`
  in `VPA64NU.INI`, warning for more than 48 hulls
  (0.4.41: 255).

### 4.1.73

- **Diplomacy for PHost and THost:** `Alt+D` also in PHost and THost games.
  PHost: alliance table like planets.nu (ally, ship, planet, minefield,
  combat and vision offers, conditional offers, enemies) from `UTIL.DAT`;
  changes go as PHost commands with the turn. THost: the alliance codes
  ffX/FFX/eeX are sent via your first ship.
- **Message editor and PHost commands:** new list of PHost commands (`C` in
  `F3` and in `Alt+D`) with templates (allies, enemies, remote, give, beamup,
  unload, transfer, show, refit, language, filter, send config …). Outgoing
  THost/PHost messages are no longer padded to 20 lines; for WinPlan the
  editor shows the length (at most 600 characters).
- **Friendly codes:** `?` lists the special codes (list from PCC2,
  `FCODES.TXT`, own codes from `XTRFCODE.TXT` in the game folder); random
  codes are never special; warning for registered-only codes.
- **PHost combat simulator:** planets with damage, tubes and base torpedoes,
  Lizard 150% damage limit, Fed bonus, ExtraFighterBays and engine shield
  bonus per player as PHost; `X` sets the experience level (PHost 4), real
  ships and planets bring their level along.
- **PHost options per player:** `pconfig.src` values such as mine odds,
  decay, sweeping, cloak fuel, maximum income, recycle rate are read for each
  player; battle order follows the PHost/THost rules (negative codes only in
  PHost). A `% PCONFIG` section counts as PHost section;
  `CrystalsPreferDeserts` is read.
- **UTIL.DAT:** explosions and mine hits with `X` on the map, wormholes
  (position, mass, stability, direction), Ufos also from `SKOREn.DAT`,
  minefields after sweeping, planets that do not exist are hidden, PAL,
  minefield quota and host scores (`U` on the score screen). Short records of
  older PHost versions are read correctly; "planet visited" no longer wipes
  other planet data.
- **Experience (PHost 4):** points, level and "next level in about N turns"
  on the ship and planet screen; `Ctrl+F1` explains a wormhole or the
  experience levels of a ship.
- **Security:** files sent through `UTIL.DAT` are checked; paths, programs
  and game or VPA64 files are refused ("util.dat file transfer refused").
- **PHost movement and chunnel:** ships flying west or south no longer end
  1 ly short on a partial move; chunnel by the rules of each host (PHost
  51 kt fuel, THost 100 ly minimum distance, allied chunnels only with a ship
  alliance both ways).
- **WinPlan turns** no longer need `VPH35.DLL`.
- **Start:** a click into the window no longer stops VPA64, no DirectDraw
  scan at start (faster); `VPA64START.LOG` counts from process start.
- **Changed behaviour:** PHost games without `pconfig.src` now use the PHost
  defaults (engine shield bonus 0% instead of 50%, MineSweepRange 10).
- **planets.nu slices (Shift-B):** `Ctrl+J` (was `Ctrl+L`) chooses the
  homeworld of the slice at the pointer, among the planets inside its circle;
  for a slice with an X the circle lies around the expected place. No planet
  inside: "enlarge it with Ctrl+H". `Ctrl+H` sets the circle radius in ly
  (81 = warp 9, 1-3000); the key `C` of 4.1.70 is gone. `Ctrl+L` shows the
  planet connections on layer Shift-B again.

### Suite 0.44 · window suite 0.58

- **New turns:** a question without an answer no longer blocks the window suite, it ends
  after 55 seconds and the other games are asked all the same. Games without an answer are
  named below “last asked at”, the reason is in the log.
- The window suite also asks while VPA64 runs or the guide and settings are open.
- **New icons** for both suites, made from the star chart of VPA64.
- **c2nu.pl 0.4.43:** talks to planets.nu encrypted only (https) and checks the certificate;
  it never falls back to http. Time limits: 15 s for the connection, 30 s without data.
  Without a valid answer the queries end with “ERROR: …” and an exit code that is not 0, the
  existing c2rst.txt stays. Fixed: a transfer from ship to ship made the ship's order
  incomplete, and megacredits for a ship set in the web client went out as jettison. If a
  value is missing, nothing is sent instead of a shortened order. Umlauts, + and % in ship
  names and friendly codes arrive correctly. `--backups=0/1` works like `--backup=0/1`.
- **Randmax64 3.8:** the last line of randmax.ini counts even without a closing `***`.
  `-d` writes randmax.ini into the game folder, leaves an existing one alone and ends.

### Suite 0.43 · window suite 0.57

- **Help files:** new defaults (planets.nu, Donovan's Super Site, friendly codes,
  PHost in English and German, planets.nu host order). The old defaults, which
  no longer worked, are gone; entries you added or changed stay. Editing now has
  two fields: name and target (file or web address).
- **Tips and tricks:** fixed entry in "Help files" with the general friendly code
  rules, each marked with where it holds: THost, PHost or planets.nu.
- **Settings editor of the window suite:** `randmax.ini` stayed empty and the
  explanations were missing for all files – fixed. The button **randmax.ini**
  (console: `[E]`) only appears when the game folder has the file.

### Suite 0.42 · window suite 0.56

- **Turn check before submitting:** for THost, PHost and PlanetsCentral games
  the suite checks the turn with **c2check**, the turn checker of PCC2ng by
  Stefan Reuther (`tools\c2check.exe`), before uploading it. If it finds errors
  the suite asks whether to upload anyway; the details are in the report and in
  `check.log` in the game folder. planets.nu turns are no TRN files and are not
  checked.
- **VPA64 settings, new files:** if `VPA64CM<player>.INI` (list of common
  mistakes) or `VPA64ADDON.INI` is missing, the editor opens it anyway – with
  VPA64's defaults – and creates it on saving the way VPA64 writes it. The wrong
  note "VPA64 creates it on its first start" is gone: VPA64 writes these files
  only when you save in Shift-F11 / Configure, and never writes `VPA64.INI`.
- **Starting VPA64:** the report shows "starting VPA64 …"; if nothing comes
  within 10 s it says that Windows or the virus scanner is probably still
  checking the program (clicking into the window may help). If VPA64 needed
  more than 5 s until its first output, the suite tells the time.
- **Energy saving:** the window suite no longer keeps Windows and the screen
  awake and only works when something changes. After sleep it asks the servers
  at once when the time has come (console suite: within 5 s).

### 4.1.72

- Saved turns also with `Alt+F2` (F11 can switch the window; 4.1.75: F11
  always switches the window).
- `Alt+F1`: the help files are in the suite now (“Help files”).
- `Alt+D`: a new message has at most 15 lines, the older ones stay visible above.
- `Alt+E` (escape points): zoom with Tab/mouse wheel, a click chooses.
- Start screen with “(c) 2026”.

### 4.1.71

- **PHost combat built in:** combat recordings of PHost games play inside
  VPA64, PVCR.EXE is no longer needed. Combat simulator (`F5`), combat
  statistics and the simulation's combat forecast use the PHost rules and
  `pconfig.src` in PHost games.
- **Ion storms in THost and PHost** follow the host rules (speed, heading);
  S-Drag, `Alt+I`, simulation and map check alike; `Alt+O` shows 1 and 2
  turns ahead. planets.nu stays as it was.
- **PHost repair reports** are kept per turn and shown in `F3` as
  “HOST REPORTS”.
- **Databases of VPA-Linux** are taken over at the first start.
- **Russian help** complete and current, with a Cyrillic font; switch on
  with `HelpFile = VPA64_RUS.HLP` in VPA64.INI.
- **Fixes** from VPA-Linux (Super Spy, Space Dock, emergency save, crashes,
  saving INI files, Ctrl-F10 colours), colours of the PHost build queue,
  setting `StickyMouseRange`.

### 4.1.70

- **Slices** (`Shift+B`): every slice has its own homeworld circle, default
  81 ly. The `Ctrl+L` chooser shows “HW Circle: 81 ly”; `C` changes it
  (“Max. Distance”). The planets in this circle are offered.

### 4.1.69

- **End of the game:** when the game is over (planets.nu says so, the win
  condition “all planets” is reached or – with every host – the others have
  neither planets nor ships left), VPA64 shows the final standings at the
  start, with a cup when you won: “VICTORY IS YOURS!”. The suite shows the
  game as “won!” or “finished”.
- **Slices** (`Shift+B`): each race stands at one slice only; races you set
  by hand and your own come first. Freighters hardly count any more. The
  name stands at its circle, the pointer on the name shows the panel with
  the whole hull name.
- **Ctrl+L** (homeworld of a slice): all planets within 400 ly; a click
  chooses, a double click or `Ctrl+Enter` sets. The “Max. Distance”
  question no longer follows.
- **Combat recordings:** the jump goes to your own ship, no longer into
  empty space.

### 4.1.68

- **Super refit** (Fed): Quantum torpedoes (planets.nu) are recognised;
  before, the next best tubes (e.g. Mark 1) were shown.

### 4.1.67

- **Fixed:** crash at start with “Read past end of file” (error 217) when a
  new turn was not in the database yet.
- **Simulation:** in games without supplies the supplies produced are kept
  as MC; nothing is offered for loading any more.
- **Common Mistakes** (`Shift+F11`, Configure): every check can be switched
  off, new S-Seen, S-HypWell, S-Interd and P-Sweep; S-IonStorm now really
  switches the S-Drag group.
- **Start screen:** all texts centred, the whole version number underlined,
  with “64-bit rewrite 2026 by Steffen Frey”.

### 4.1.66

- **Start:** VPA64 starts with the normal screen again. On the right a line
  "Sim plan: Alt-S" or "Changes: Alt-S" tells you whether `Alt+S` shows the
  plan of the last simulation or the changes since the turn before. The page
  no longer opens by itself.
- **NU table** (`F10`, `N`): `+` and `-` go through the turns (from now on
  each turn is stored in the database). `Enter` opens the mail page
  (`Alt+D`) of that player, `P` the player page. From `Alt+D`, `F10` or `N`
  go back to the NU table (on the mail page `F10`).
- **Own messages** (`Alt+D`) show date and time when known (sent messages
  with the time they were sent).
- **Homeworld slices** (`Shift+B`): with the pointer in a homeworld circle the
  panel on the right shows the slice, the race (own name, map marker, first
  ship seen or seen most), the homeworld (guessed or set) and the keys.
  `Ctrl+K`: type the name in the panel. `Ctrl+L`: choose the homeworld from
  the planets by their distance (`Enter` sets, `Del` goes back to the guess).
  The race of a slice is now also guessed from the foreign ships seen
  (earliest turn, nearest) and shown like "Lizards? T7 LCC".
- **Database:** the game history is kept in the database – the NU scores of
  each turn and the working files of the turn (messages of the players,
  slice names and homeworlds, diplomacy, notes). Given only the database in
  an empty folder, VPA64 restores these files.
- Player page: the date of the profiles stands at the top under the line.
- Title lines of the screens: the line under the title goes to the right
  edge.
- What VPA64 writes into its own window also goes into `VPA64CON.LOG` (the
  window suite shows it while VPA64 runs).

### 4.1.65

- Build yard: `-` no longer sells parts the build order of the base needs.
- Combat recording (VCR): the jump goes to the right object.
- Score page: with "all planets" it says how many are still missing.
- Map: the sweep points of webs only appear in the `Alt+E` selection.

### 4.1.64

- Check page (`Alt+S`): first plan against real turn, then the changes since
  the turn before (ships, planets, minefields), also without a simulation.
  `Enter` jumps to the object, `T` takes over the marked orders.
- Combat simulator without animation: `S` calculates 1 to 10000 fights and
  shows averages.
- Build screen: a hint when the ship limit is reached.

### 4.1.63

- **Important:** since 4.1.61 the mission number of every changed ship ended
  up in its molybdenum; planets.nu rejected such turns ("Mol value does not
  match"). Fixed – fetch affected turns again.
- `Alt+E` in a minefield: points also when the ship itself is in a field or
  its way leads through one (warning only); the points of all fields at the
  pointer; `Ctrl+Enter` or double click sets.
- Help (`F1`) correct again; the ship list symbols on their own page.

### 4.1.62

- Aggregator Class Interdictor: `Alt+E` shows radius, mass limit and how
  many foreign ships the field would hold for each warp; held foreign ships
  marked red; an own ship in a foreign field is warned.
- Simulation: the field holds ships there too. `+` only starts it with `y`,
  any other key cancels.
- No more black window while VPA64 is calculating; at startup the bottom
  line shows what is going on.

### 4.1.61

- `Alt+E`: points whose course leads through another foreign field stay
  selectable, with a warning and a forecast (swept away, shrunk or still in
  the way).
- Simulation: `+` in the real turn asks before starting; `Alt+S` shows the
  evaluation again.

### 4.1.60

- Hyperjump ship: the warp well points turn light blue as soon as the ship
  is selected.

### 4.1.59

- Large webs: red sweep points up to 1 ly inside the web when there is none
  outside.
- `Alt+E` also works as a selection for normal minefields; the info panel
  only says what goes wrong.

### 4.1.58

- Sweep points follow the order of the planets.nu host (decay and hits
  handled correctly); points whose course leads through a foreign field are
  dropped; light cyan = two fields at once; the details are on the right in
  the info panel.

### 4.1.57

- `Alt+E` follows the mouse pointer: in a foreign web the selection of sweep
  points, in a foreign minefield the safe sweep ring, otherwise the escape
  points. `Alt+W` is gone.

### 4.1.56

- Super Refit: the preview leaves out parts that a new ship built at the
  same base at the same time uses up.
- Combat simulator: the result is there at once, `V` shows the fight as a
  film.

### 4.1.55

- Web sweep points are checked against the web at the ship's arrival (it
  shrinks until then).
- The simulation no longer starts by accident with `+`.

### 4.1.54

- The mouse wheel zooms the map, like `Tab`/`Shift+Tab`.

### 4.1.52 – 4.1.53

- Build screen: every special ability of the hull has a letter that opens a
  short help, for planets.nu with the planets.nu text (4.1.52); the letters
  are green like the other keys (4.1.53).

### 4.1.51

- Simulation more exact: starbase orders after movement (refuel, load
  torpedoes, repair, force a surrender), towing over several turns, fuel
  use.

### 4.1.50

- Starbase orders: `?` in the order list explains each order.
- Simulation corrected: cargo, colonizing, starbase orders and more.

### 4.1.49

- Diplomacy (`Alt+D`): a yellow envelope shows new messages of a player.

### 4.1.48

- **Future simulation:** `+` calculates the next turn ahead with your orders
  (T+1, T+2 …), `-` goes back, `=` to the real turn. Fights are estimated.
  None of it is sent.
- Comparison (`Alt+S`): the real turn against the plan; planned orders can
  be taken over.

### 4.1.47

- Umlauts in player messages are shown correctly.
- Chat (`Alt+D`): write several lines; `Ctrl+Enter` puts the message into the
  outbox.
- Hyperjump: the points from which a jump is pulled to the planet are light
  blue.

### 4.1.46

- Escape points (`Alt+E`) as a selection on the map: arrows choose, `Enter`
  sets.
- Hyperjump (planets.nu): warning when the jump ends exactly 3 ly next to a
  planet and is not pulled to it.
- Cargo dialog: the development of the colonists is shown again.

### 4.1.43 – 4.1.45

- Who sees whom by the planets.nu rules, with nebulae and cloaking (4.1.43).
- `Shift+B`: sensor sweep light red, sweep circle only with the mission
  Sensor Sweep (4.1.44); actual and possible sweep edges of your own ships
  (4.1.45).

### 4.1.42

- `Alt+D`: what you write becomes a normal outgoing message (`F3`).
- Player page: "Played with you" in fixed columns.
- `Shift+B`: what the enemies see (scan and sensor sweep) and what you see;
  `Ctrl+K` names a homeworld slice.
- `Shift+F11`: new entries S-Seen (own ship in sight of an enemy) and
  P-Sweep (own planet may be noticed).

### 4.1.41

- `Alt+D`: who has played with you before is shown in white; the player page
  shows your common games.
- `Shift+B`: the slices get races (from map markers or the planets seen
  there).

### 4.1.40

- New map layer `Shift+B` (planets.nu): homeworld slices for "homeworlds in a
  circle" – an estimate for the start and for border talks.

### 4.1.38 – 4.1.39

- Diplomacy: your own line stays empty on the right (4.1.38).
- `F10` and `Alt+D` switch directly into each other (4.1.39).

### 4.1.37

- planets.nu: messages from the outbox (`F3`) are really sent with the upload
  (before, they never arrived).
- Your own sent messages stay visible in all turns.

### 4.1.36

- Score screen (`F10`): countdown of the win condition.

### 4.1.35

- Diplomacy: you have a line of your own (public and own messages).
- Messages appear only once, sorted by time.

### 4.1.34

- Player profiles: `Alt+D` shows a rating of each fellow player (1–5 stars),
  `P` the player page.

### 4.1.31 – 4.1.33

- View the ships of all races with `Alt+B` (before `Shift+B`), sorted by tech
  level; for planets.nu all hulls a race may build.
- The hull line in the build screen also says "Cloak".

### 4.1.30

- `Ctrl+O`, `Ctrl+U` and `Ctrl+W` no longer exist in VPA64; you change these
  settings in the suite with `[O]`.
- Build screen (planets.nu): the special abilities of the hull in blue.
- Planet window: the income is yellow when the planet already pays the
  maximum (5000 MC).
- Help extended; screen saver after 5 minutes.

### 4.1.29

- Aggregator Class Interdictor (planets.nu): field on the map, warnings at
  the ship and in `Shift+F11`.
- Hardened mines of the Robots are respected when sweeping with fighters.
- Escape points (`Alt+E`): escape a pursuer at the same place and break a
  tow.
- New help page "Ship warnings".

### 4.1.28

- Display errors in the planet, cargo and ship panels fixed.

### 4.1.27

- Ion storm drift is calculated ahead; `Alt+I` moves the waypoint against the
  drift; warnings at the ship and in `Shift+F11`.

### 4.1.26

- Crash of `Shift+F11` in planets.nu games with ion storms fixed.

### 4.1.25

- VPA64 finds its files even when the suite is in a deep folder; if a file
  is missing, it names the folders it searched.
- `RESOURCE.PLN` (ship and planet pictures) is included.

### 4.1.24

- Score screen: hint to the key `N`; own help pages for the NU table,
  diplomacy, messages and advantages.

### 4.1.23

- NU table: score, victory bonuses and the current goal; `A` shows the
  advantages of each race.

### 4.1.22

- New NU score table (`F10`, `N`).
- `Alt+D`, `Enter` on a player: all messages with him; write messages and
  your own notes on each player.

### 4.1.21

- New diplomacy screen (`Alt+D`, planets.nu): view and offer relations.

### 4.1.20

- Score screen (planets.nu): Fight or Fail and the state of the win
  condition.

### 4.1.19

- Combat (planets.nu): gunboat squadrons fight on until the last one falls;
  shield generators in the simulator.

### 4.1.16 – 4.1.18

- Randmax line at the planet: shows the line of `randmax.ini` (4.1.16, "R+"
  from 4.1.17); with `K` you change it and keep it ("keep") or give it back
  to the automatic (4.1.18).

### 4.1.15

- Combat (planets.nu): the host's combat values; recorded fights run with
  exactly the planets.nu values. Simulator: Fascists, squadrons and more
  planets.nu rules.

### 4.1.14

- planets.nu: radiation of star clusters, radiation-shielded starbases, real
  wormholes on the map and warnings for the mission "Enter Wormhole".

### 4.1.10 – 4.1.13

- Debris disks can be clicked (4.1.10 to 4.1.13).
- Black hole: allowed warp per distance in the info panel (4.1.10).
- Quantum line in the build screen only when buildable (4.1.11); rules for
  amorphous natives and crystals (4.1.11).
- Smaller display errors fixed (4.1.12, 4.1.13).

### 4.1.9

- Planet forecast by the planets.nu rules (natives in nebulae,
  overpopulation, planetoids).

### 4.1.8

- Yellow line at the mouse pointer: radiation, visibility in nebulae, black
  hole rings.

### 4.1.7

- Black holes: warnings for hyperjump, chunnel, every turn on the way and
  mine laying.

### 4.1.5 – 4.1.6

- The map no longer keeps scrolling over the info panel at the right edge;
  `Shift`, `Ctrl` and `Alt` are recognized reliably (4.1.5).
- The circle of a clicked nebula disappears again (4.1.6).

### 4.1.4

- planets.nu: planetoids have no warp well.

### 4.1.3

- Combat simulator matched to the planets.nu client (torpedo hits, frigates,
  carrier bonus, web immunity).

### 4.1.1 – 4.1.2

- Star map of planets.nu with `Shift+K`: star clusters, nebulae, black holes,
  debris disks; warnings at the ship; new entries in `Shift+F11`; rules for
  planetoids.

### 4.1.0

- planets.nu: Quantum torpedoes and tubes in the starbase storage.
- The database has version 8. Going back to VPA64 4.0.x is no longer
  possible afterwards – back it up first.

### 4.0.29

- planets.nu: 11 torpedo types on ships; combat simulator with the rules of
  standard games; hiss only on own hulls; web immunity of the Crystals.

### 4.0.28

- planets.nu: sweep web minefields without being hit (points on the map, a
  line at the ship).

### 4.0.26 – 4.0.27

- Preview "Beam'd" for all races, also when unloading megacredits.
- Cargo panel correct; the numeric keypad works.

### 4.0.22 – 4.0.25

- Own program icon (4.0.22, redrawn in 4.0.25); version numbers with a dot
  instead of "a" (4.0.25).
- Umlaut keys and `AltGr` characters work (4.0.24).
- Preview in the ship panel correct right on selection (4.0.23).

### 4.0.20 – 4.0.21

- planets.nu: host settings come directly from the game data (4.0.20).
- No more delayed keys after quitting (4.0.21).

### 4.0.19

- Minefields not seen this turn appear aged (estimated).

### 4.0.17 – 4.0.18

- Start line: "Rewrite (C) 2026 by Steffen Frey (Quapla)" (4.0.17).
- Switch `/FF`: full screen across the whole screen (4.0.18).

### 4.0.16

- Shared files are searched in four places (see "Where VPA64 looks for
  files" above).

### 4.0.13 – 4.0.15

- Full screen with `/FS` or `/FI`, `Alt+Enter` switches at any time (4.0.13,
  4.0.15).
- Faster combat animation, sound through the sound card, planets.nu combat
  rules (4.0.13).
- The map scrolls more smoothly (4.0.14); held arrow keys no longer lose the
  selected object (4.0.15).

### 4.0.11 – 4.0.12

- planets.nu: special missions and starbase orders with names; only what the
  planets.nu client would offer is offered.

### 4.0.8 – 4.0.10

- Ship pictures in the build screen and in the combat recording (4.0.10).
- Converting old databases no longer aborts (4.0.9).
- planets.nu: enter special missions and starbase orders by number (4.0.8).
- The map no longer scrolls unintentionally (4.0.8, 4.0.10).

### 4.0.6 – 4.0.7

- Two crashes in the cargo window fixed (4.0.6).
- Large window: VPA64 starts as large as fits on the screen; `/W` for the
  small window (4.0.7).

### 4.0.5

- All files are now called `VPA64…`; the files of the old VPA are taken over
  once and never changed, so the two no longer get in each other's way.

### 4.0.2 – 4.0.4

- Twelve races with the Horwasp, also selectable as primary enemy (4.0.2,
  4.0.4).
- Planets up to 2047, 232 hull types, new database format with a one-time
  conversion (4.0.3).

### 4.0.1

- Ship numbers up to 2047 instead of 999.

### 4.0.0 (first 64-bit port)

- VPA64 is the 64-bit Windows version of VGA Planets Assistant 3.x.
- Runs on current 64-bit Windows, without a DOS emulator.
- Same game files and database format as before.
- Its own window instead of a DOS screen.
- More ships (see 4.0.1).
- Rewrite (C) 2026 by Steffen Frey (Quapla).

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
