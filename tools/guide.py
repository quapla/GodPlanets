"""suite/guide/LIESMICH.md and README.md: the guide of the VPA64 suite (last version: suite 0.46 / 0.60) for GodPlanets.
Sections that speak of the console suite, Perl and separate programs are replaced; everything else stays word for word."""
import sys,re
H=sys.argv[1]; O=sys.argv[2]
def sec(s,head,new):          # replace from heading `head` up to the next heading of the same or a higher level
    lv=len(head)-len(head.lstrip('#')); i=s.index('\n'+head+'\n')+1; m=re.compile(r'\n(?=#{1,%d} )'%lv).search(s,i+len(head)); j=m.start()+1 if m else len(s)
    return s[:i]+new.strip('\n')+('\n\n' if new.strip() else '')+s[j:]
DE=[('## Ausblick','''## Woher GodPlanets kommt

GodPlanets ist die Fortsetzung von **VPA64** und der **VPA64 Suite** mit der freien Spiele-Engine Godot. Letzte
übernommene Fassung: VPA64 4.1.85. VPA64 bleibt verfügbar; weiterentwickelt wird hier.

---
'''),('## Was ist das?','''## Was ist das?

**GodPlanets** verwaltet deine VGA-Planets-Spiele: Es holt deinen Zug von **planets.nu** (oder PlanetsCentral) auf
den PC, startet das Spielprogramm **VPA** und schickt den fertigen Zug zurück. Alles steckt in einem Programm;
Perl, `c2nu.pl` oder ein eigenes `vpa64.exe` brauchst du nicht. In dieser Anleitung heißt das Spielprogramm weiter
VPA64, der Rest „die Suite“.

---
'''),('## Neu: die Fenster-Suite (Vorschau)',None),
('### Keine Angst vor dem schwarzen Fenster','''### So bedienst du die Suite

Die Suite bedienst du mit der Maus. VPA64 selbst läuft mit Tastatur und Maus wie immer. `Alt+Enter` schaltet
zwischen Fenster und Vollbild um. Was die Programme melden, steht unten im Bericht. Schließt du die Suite, während
VPA64 läuft, bleibt sie offen und sagt Bescheid.
'''),('### 1. Auspacken','''### 1. Auspacken

1. Beide ZIPs (Laufzeit und Programm) in denselben Ordner auspacken, zum Beispiel `C:\\GodPlanets`. Bei einer neuen
   Fassung genügt meist das Programm-ZIP.
2. Windows kann beim ersten Start warnen („Der Computer wurde durch Windows geschützt“), weil das Programm nicht
   signiert ist. Dann „Weitere Informationen“ und „Trotzdem ausführen“ wählen. Meldet ein Virenscanner etwas, frag
   lieber nach, als ihn abzuschalten.
'''),('### 2. Starten und Sprache wählen','''### 2. Starten und Sprache wählen

Doppelklick auf `GodPlanets.exe`. Beim allerersten Start fragt die Suite nach der Sprache; danach erscheint diese
Anleitung. Die Sprache lässt sich später jederzeit umschalten. **Prüfen** zeigt, ob alle Teile gefunden werden.
'''),('### 3. Spiel anlegen','''### 3. Spiel anlegen

**Neues Spiel** fragt:

- **Verzeichnis:** ein kurzer Name für den Ordner des Spiels, z. B. `HS541612`.
- **Host:** planets.nu, PlanetsCentral oder Ergebnisdatei.
- **Spielnummer:** die Nummer deines Spiels. Du findest sie im Webclient in der Adresszeile des Browsers, wenn das
  Spiel offen ist (die lange Zahl, z. B. `541612`), und in deiner Spieleliste.
- **Spielernummer:** dein Platz (Slot) im Spiel, 1 bis 11. Er steht im Webclient bei den Spielern neben deinem Namen.

Gleich danach geht es um den Zugang (Schritt 4).
'''),('### 5. Zug holen','''### 5. Zug holen

**Alles der Reihe nach** holt den Zug, startet VPA64 und lädt danach hoch. Für den ersten Zug lohnt es sich, die
Schritte einzeln zu gehen: **1 · Zug holen**. Die Suite legt vorher eine Sicherung an und meldet, welcher Zug geholt
wurde.
'''),('### 8. Abgeben','''### 8. Abgeben

Zurück in der Suite lädt sie den Zug sofort hoch (**3 · Hochladen** macht es auch einzeln). Er ist damit auf
planets.nu gespeichert, aber noch **nicht fertig gemeldet** – du kannst ihn weiter ändern. Wenn du fertig bist:
**4 · Zug fertig melden** (wie der Knopf im Webclient).

Der Zugprüfer c2check (Spiele mit THost, PHost, PlanetsCentral) gehört noch nicht zu GodPlanets. Liegt
`tools\\c2check.exe` aus PCC2ng im Ordner, benutzt die Suite ihn vor dem Hochladen; sonst lädt sie ungeprüft hoch.
'''),('### 9. Der nächste Zug','''### 9. Der nächste Zug

Lass die Suite einfach offen: Sobald planets.nu den nächsten Zug gerechnet hat, wird das Spiel **grün**, und ein Ton
erklingt. Dann wieder **Alles der Reihe nach**.

---
'''),('## Hilfe bei Problemen','''## Hilfe bei Problemen

- **Das Fenster ist zu klein oder die Schrift zu groß:** `Alt+Enter` für Vollbild, `Strg` + `+`/`-` für die Schrift.
- **Etwas fehlt:** **Prüfen** nennt fehlende Dateien.
- **Anmeldung klappt nicht:** **An-/Ummelden** noch einmal; Benutzername wie auf planets.nu bzw. PlanetsCentral,
  Groß- und Kleinschreibung beachten.
- **Im Webclient etwas geändert:** Zug neu holen, bevor du in VPA64 weiterspielst.
- **Ein Zug ist schiefgegangen:** Im Spielordner unter `ARCH` liegt vor jedem Holen eine ZIP-Sicherung.

---
'''),('### Inhalt des Pakets','''### Inhalt des Pakets

```
GodPlanets.exe            die Laufzeit (Godot), ändert sich selten
GodPlanets.pck            das Programm: Suite, Spielprogramm, planets.nu und PlanetsCentral, Anleitung
libgodplanet….dll         der Rechenkern von VPA
vpa64\\                    Hilfe, Nachrichten, Bilder und Schrift von VPA
vpa64\\FCODES.TXT          Liste der besonderen Friendly Codes (aus PCC2, ersetzbar)
vpa64\\VPA64.INI.vorlage   Vorlage der VPA-Einstellungen
licenses\\                 Lizenzen
```

Eine vorhandene `VPA64SUITE.INI` der VPA64 Suite lässt sich weiter benutzen; Pfade zu Perl, c2nu und VPA64 darin
zählen nicht mehr, weil alles eingebaut ist.
''')]
EN=[('## Outlook','''## Where GodPlanets comes from

GodPlanets continues **VPA64** and the **VPA64 Suite** with the free game engine Godot. Last version taken over:
VPA64 4.1.85. VPA64 stays available; development goes on here.

---
'''),('## What is this?','''## What is this?

**GodPlanets** manages your VGA Planets games: it fetches your turn from **planets.nu** (or PlanetsCentral) to your
PC, starts the game program **VPA** and sends the finished turn back. Everything is in one program; you need no
Perl, no `c2nu.pl` and no separate `vpa64.exe`. This guide still calls the game program VPA64 and the rest “the
suite”.

---
'''),('## New: the window suite (preview)',None),
("### Don't be afraid of the black window",'''### How to use the suite

You use the suite with the mouse. VPA64 itself works with keyboard and mouse as ever. `Alt+Enter` switches between
window and full screen. What the programs report is shown at the bottom. If you close the suite while VPA64 is
running, it stays open and tells you.
'''),('### 1. Unpack','''### 1. Unpack

1. Unpack both ZIPs (runtime and program) into the same folder, for example `C:\\GodPlanets`. For a new version the
   program ZIP is usually enough.
2. Windows may warn at the first start (“Windows protected your PC”) because the program is not signed. Choose “More
   info” and “Run anyway”. If a virus scanner reports something, better ask than switch it off.
'''),('### 2. Start and choose the language','''### 2. Start and choose the language

Double-click `GodPlanets.exe`. At the very first start the suite asks for the language; then this guide appears. You
can switch the language at any time. **Check** shows whether all parts are found.
'''),('### 3. Add a game','''### 3. Add a game

**New game** asks for:

- **Folder:** a short name for the folder of the game, e.g. `HS541612`.
- **Host:** planets.nu, PlanetsCentral or result file.
- **Game number:** the number of your game. In the web client you find it in the address bar of the browser while the
  game is open (the long number, e.g. `541612`), and in your game list.
- **Player number:** your slot in the game, 1 to 11. The web client shows it next to your name.

Right after that comes the access (step 4).
'''),('### 5. Fetch the turn','''### 5. Fetch the turn

**All in a row** fetches the turn, starts VPA64 and uploads afterwards. For the first turn it is worth taking the
steps one by one: **1 · Fetch turn**. The suite makes a backup first and tells which turn it fetched.
'''),('### 8. Submit','''### 8. Submit

Back in the suite, it uploads the turn at once (**3 · Upload** does it on its own as well). The turn is then stored on
planets.nu but **not marked done** yet – you can still change it. When you are finished: **4 · Mark turn done** (like
the button in the web client).

The turn checker c2check (games with THost, PHost, PlanetsCentral) is not part of GodPlanets yet. If
`tools\\c2check.exe` from PCC2ng is in the folder, the suite uses it before uploading; otherwise it uploads unchecked.
'''),('### 9. The next turn','''### 9. The next turn

Just leave the suite open: as soon as planets.nu has run the next turn, the game turns **green** and a sound plays.
Then **All in a row** again.

---
'''),('## Help with problems','''## Help with problems

- **The window is too small or the text too big:** `Alt+Enter` for full screen, `Ctrl` + `+`/`-` for the text.
- **Something is missing:** **Check** names missing files.
- **Login fails:** **Log in / switch account** once more; user name as on planets.nu or PlanetsCentral, mind upper and
  lower case.
- **Changed something in the web client:** fetch the turn again before you go on in VPA64.
- **A turn went wrong:** the game folder has a ZIP backup from before every fetch, under `ARCH`.

---
'''),('### Package contents','''### Package contents

```
GodPlanets.exe            the runtime (Godot), rarely changes
GodPlanets.pck            the program: suite, game program, planets.nu and PlanetsCentral, guide
libgodplanet….dll         the core of VPA
vpa64\\                    help, messages, pictures and font of VPA
vpa64\\FCODES.TXT          list of special friendly codes (from PCC2, replaceable)
vpa64\\VPA64.INI.vorlage   template of the VPA settings
licenses\\                 licences
```

An existing `VPA64SUITE.INI` of the VPA64 Suite still works; paths to Perl, c2nu and VPA64 in it no longer count,
because everything is built in.
''')]
for f,R,de in(('LIESMICH.md',DE,1),('README.md',EN,0)):
    s=open(H+'/'+f,encoding='utf-8').read().replace('\r\n','\n')
    s='# GodPlanets\n'+s[s.index('\n')+1:]
    for h,n in R:
        if n is None:           # window suite: keep the list of buttons, new heading, no comparison with the console suite
            i=s.index('\n'+h)+1; j=s.index('\n- ',i)+1; k=s.index('Noch nicht in der Fenster-Suite' if de else 'Not in the window suite yet',j); e=s.index('---\n',k)
            s=s[:i]+('## Die Suite im Überblick\n\n' if de else '## The suite at a glance\n\n')+s[j:k]+s[e:]
        else: s=sec(s,h,n)
    # one editor and one viewer: no console, no Windows Terminal
    a,b=('Die Spieleliste und die Menüs laufen','Der Editor ändert in der Datei') if de else ('The game list and the menus run','The editor always changes')
    if a in s: i=s.index(a); s=s[:i]+s[s.index(b,i):]
    for x,y in ([('in der Suite `[K]`','in der Suite **Kampfsimulator**'),('| Taste | Wo | Was |','| Knopf | Wo | Was |'),('| `[P]` | Spieleliste |','| **Einstellungen** | links unten |'),('| `[P]` | Spielmenü |','| **Spiel-Einstellungen** | beim Spiel |'),('| `[O]` | Spielmenü |','| **VPA64-Einstellungen** | beim Spiel |'),('| `c2nu.pl maketurn` | Perl |','| `c2nu.pl maketurn` | eingebaut |'),('| `c2connect.pl trn <Spieler>` | Perl |','| `c2connect.pl trn <Spieler>` | eingebaut |'),('später holst du\nsie in der Spieleliste mit `[H]` zurück','später holst du\nsie mit **Anleitung** oder `F1` zurück'),(' Im Windows Terminal\n(Windows 11) macht das Terminal selbst: `F11` Vollbild, `Strg` + `+`/`-` Schrift;\ndie unterste Zeile zeigt immer die passenden Tasten.',''),('neu (`[H]`)','neu'),('jederzeit im Spielmenü mit `[L]`\n**An-/Ummelden** (Fenster-Suite: Knopf **An-/Ummelden**)','jederzeit mit **An-/Ummelden**'),('`V` startet VPA64.','**2 · Spielen und hochladen** startet VPA64.'),('Die Fenster-Suite spart','Die Suite spart'),('`[F]` in der Spieleliste bzw. **Hilfen …** in der Fenster-Suite','**Hilfen …**'),(' (`[T]`)',''),(' (`[+]`)',''),(' (`[E]`)',''),(' (`[-]`)','')] if de else
      [('in the suite `[K]`','in the suite **Combat simulator**'),('| Key | Where | What |','| Button | Where | What |'),('| `[P]` | game list |','| **Settings** | bottom left |'),('| `[P]` | game menu |','| **Game settings** | next to the game |'),('| `[O]` | game menu |','| **VPA64 settings** | next to the game |'),('| `c2nu.pl maketurn` | Perl |','| `c2nu.pl maketurn` | built in |'),('| `c2connect.pl trn <player>` | Perl |','| `c2connect.pl trn <player>` | built in |'),('use `[L]` **Log in / switch account** in\nthe game menu at any time (window suite: the **Log in / switch account**\nbutton)','use **Log in / switch account**\nat any time'),('`[F]` in the game list or **Help files …** in the window suite shows','**Help files …** shows'),('later you\ncan bring it back from the game list with `[H]`','later you\ncan bring it back with **Guide** or `F1`'),(' In Windows Terminal (Windows 11) the\nterminal does this itself: `F11` full screen, `Ctrl` + `+`/`-` text size; the\nbottom line always shows the right keys.',''),('again afterwards (`[H]`)','again afterwards'),('The window suite saves','The suite saves'),(' (`[T]`)',''),(' (`[+]`)',''),(' (`[E]`)',''),(' (`[-]`)','')]):
        if x in s: s=s.replace(x,y)
        else: print(f,'not found:',x[:50].replace('\n',' '))
    for x,y in (('(Datei `LICENSE`)','(`licenses/MPL-2.0.txt`)'),('(file `LICENSE`)','(`licenses/MPL-2.0.txt`)'),(' Einzelheiten: `LICENSES.md`.',' Alle Texte: Ordner `licenses` (Knopf **Lizenzen** unter **Über …**).'),(' Details: `LICENSES.md`.',' All texts: folder `licenses`.'),('`src/vpa64/LICENSE-PCC2.txt`','`licenses/LICENSE-PCC2.txt`'),('`tools/LICENSE-PCC2.txt`','`licenses/LICENSE-PCC2.txt`'),('`c2nu/LICENSE-c2nu.txt`','`licenses/LICENSE-c2nu.txt`')): s=s.replace(x,y)
    s=re.sub(r"\n- (Perl|Randmax64 (und|and) Randgen64)[^\n]*(\n  [^\n]*)*",'',s)
    open(O+'/'+f,'w',encoding='utf-8',newline='\n').write(s)
