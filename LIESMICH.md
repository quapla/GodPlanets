# GodPlanets

**Spiele deine VGA-Planets-Partien auf dem eigenen PC: der klassische VGA Planets Assistant (VPA) und die
Spieleverwaltung in einem Programm, für Windows und Linux.** Gebaut mit der freien Spiele-Engine
[Godot](https://godotengine.org).

English: [README.md](README.md) · Download: [Releases](https://github.com/quapla/GodPlanets/releases)

GodPlanets holt deinen Zug von **planets.nu** oder PlanetsCentral, startet VPA zum Spielen und schickt den fertigen Zug
zurück. Es arbeitet auch mit Ergebnisdateien von THost und PHost. Sonst muss nichts installiert werden.

![Suite](documentation/images/suite.png)

| Karte und Schiffsschirm | Planetenverwaltung (Alt-R) |
|---|---|
| ![Karte](documentation/images/map.png) | ![Planetenverwaltung](documentation/images/mgr.png) |

*Die Spiele auf den Bildern sind erfunden.*

## Loslegen

1. `GodPlanets-…-Windows.zip` oder `GodPlanets-…-Linux.tar.gz` bei den
   [Releases](https://github.com/quapla/GodPlanets/releases) herunterladen und in einen eigenen Ordner entpacken.
2. `GodPlanets.exe` starten (Linux: `GodPlanets.x86_64`) und die Sprache wählen. Die Anleitung öffnet sich von selbst.
3. **Neues Spiel** anklicken. Für planets.nu brauchst du Benutzername, Passwort und die Nummer des Spiels. Das Passwort
   wird nicht gespeichert.

Für ein Update GodPlanets schließen und `GodPlanets-…-Windows-Update.zip` über den Ordner entpacken.

Für Android gibt es eine Testfassung (Machbarkeitsnachweis): `GodPlanets-…-Android-Test.apk`. Eine weitere läuft im
Browser: `GodPlanets-…-Web-POC.zip`.

**Gut zu wissen**
- Die Planetenverwaltung arbeitet von Haus aus automatisch: In jedem neuen Zug stellt sie beim Start von VPA Steuern,
  Gebäude und Friendly Codes ein. In Alt-R schaltet `A` das Spiel auf manuell, `K` nimmt einen Planeten aus.
- Das Programm ist nicht signiert, Windows kann beim ersten Start warnen.
- Es läuft in echten planets.nu-Spielen. THost und PHost sind nur mit erfundenen Spielen geprüft. Bitte zuerst mit
  Kopien der Spielordner testen.

## Woher es kommt

GodPlanets setzt [VPA64](https://github.com/quapla/VPA64) fort. Fassung 4.1.85 wurde von
Pascal nach C++ übersetzt und mit dem Original verglichen; seit V1.0.2 geht es hier im C++-Code weiter. c2nu von
Stefan Reuther (mit Änderungen) läuft als GDScript. Bildschirme, Tasten und Dateiformate sind die von VPA64.

---

Die ganze Anleitung folgt hier; sie steckt auch im Programm (Knopf **Anleitung** oder `F1`).

<!-- guide -->

## Was ist das?

**GodPlanets** verwaltet deine VGA-Planets-Spiele: Es holt deinen Zug von **planets.nu** oder PlanetsCentral auf den
PC, startet **VPA** zum Spielen und schickt den fertigen Zug zurück. Es arbeitet auch mit Ergebnisdateien von THost und
PHost. Alles steckt in einem Programm, Perl und `c2nu.pl` brauchst du nicht.

| Teil | Wozu |
|---|---|
| **die Suite** | die Verwaltung: Spieleliste, Holen, Hochladen, Fertigmelden, Einstellungen |
| **VPA** | das eigentliche Spielprogramm: Karte, Schiffe, Planeten |

In Dateinamen und auf einigen Knöpfen steht noch „VPA64“; gemeint ist dasselbe.

---

## Die Suite im Überblick

- Links stehen deine Spiele (mit deiner Rasse, z. B. „(FED)“), ein Klick wählt eines. Neue Züge und Nachrichten
  erscheinen dort von selbst.
- Rechts die vier Schritte als Knöpfe: **1 · Zug holen**, **2 · Spielen und
  hochladen**, **3 · Hochladen**, **4 · Zug fertig melden** – oder **Alles der Reihe nach**.
  Ein Balken zeigt, dass gearbeitet wird; darunter steht, was die Programme
  melden.
- **Neues Spiel** fragt gleich nach dem Zugang: entweder Benutzername und
  Passwort (das Passwort ist nicht zu sehen und wird nicht gespeichert) oder
  „Zugang aus … übernehmen“ – alle planets.nu-Spiele desselben Kontos haben
  denselben Zugang.
- **An-/Ummelden** (bei planets.nu- und PlanetsCentral-Spielen immer da)
  meldet ein Spiel jederzeit neu an oder wechselt das Konto: Benutzername und
  Passwort, bei planets.nu auch „Zugang aus … übernehmen“. Klappt die
  Anmeldung nicht, bleibt der alte Zugang.
- **Hilfen …** (links unten) öffnet deine Sammlung von Hilfedateien – siehe
  „Hilfen“ unter Einstellungen.
- **Exportieren** macht aus dem gewählten Spiel eine einzige ZIP-Datei: Spielordner mit der Datenbank von VPA und die
  Angaben der Liste. So lässt sich ein Spiel an einen Ersatzspieler geben oder auf einen anderen Rechner mitnehmen.
  **Importieren** legt daraus das Spiel an; gibt es den Ordner schon, kommt ein zweiter dazu. Nicht dabei sind
  Anmeldung, Zugangsschlüssel, Sicherungen und die Registrierung. Die Registrierung geht nur mit, wenn du das Kästchen
  dafür setzt – nur für dich selbst. planets.nu und PlanetsCentral: offene Befehle vorher hochladen, am anderen
  Rechner anmelden und den Zug holen.
- **Aus der Liste nehmen** fragt: **Archivieren** (ZIP nach `old games` im
  Spieleordner bzw. nach `OldGamesDir`, dann wird der Spielordner gelöscht),
  **Löschen** (ohne Sicherung, mit zweiter Rückfrage), **Nur aus der Liste**
  oder **Abbrechen**.
- Weitere Knöpfe beim Spiel: **Nachrichten lesen**, **Sicherung jetzt**, **Fehlende Züge nachholen** und
  **Spielerprofile holen** (planets.nu), **Ordner öffnen**. Links unten: **Statistik** (mit wem du schon gespielt
  hast) und **Prüfen**.
- **Einstellungen**, **Spiel-Einstellungen** und
  **VPA64-Einstellungen** öffnen den Einstellungs-Editor mit Hilfe zu jedem
  Wert, **Anleitung** (oder `F1`) diese Anleitung.
- `Strg` + `+`/`-` (oder `Strg` + Mausrad) macht alles größer oder kleiner.

Die Suite spart Strom: Sie hält weder den PC noch den Bildschirm wach,
zeichnet nur neu, wenn sich etwas ändert, und weckt den PC nicht auf. Im
Ruhezustand fragt sie keine Server; danach holt sie die fällige Abfrage sofort
nach.

### Farben und Umschläge in der Spieleliste

| Farbe | Bedeutung |
|---|---|
| weiß | ein neuer Zug liegt zum Abholen bereit |
| graublau | geholt, noch nicht gespielt |
| gelb | gespielt, aber noch nicht abgegeben |
| rot | noch nicht abgegeben, und der Host läuft in höchstens 2 Stunden |
| grün | gespielt und abgegeben |
| grau | das Spiel ist beendet |

Bei planets.nu gilt ein Zug erst als abgegeben, wenn er **fertig gemeldet** ist.

Der **Umschlag** blinkt bei einer neuen Nachricht, ist offen, wenn du sie gelesen, aber noch nicht beantwortet hast, und
grün mit Pfeil, wenn du geantwortet hast. Es zählt je Mitspieler seine letzte private Nachricht; Meldungen an alle und
des Hosts brauchen keine Antwort. Spielen zählt als gelesen, weil VPA die Nachrichten zeigt.

---

## Von planets.nu zu VPA: was sich ändert

Wenn du bisher nur im Browser oder auf dem Handy gespielt hast, ist vieles neu.
Keine Sorge – du kannst nichts kaputt machen, und alles Wichtige steht hier.

### Dein Spiel bleibt auf planets.nu

- Das Spiel selbst läuft weiter auf planets.nu. Die Suite **holt** nur deinen
  aktuellen Zug auf den PC, du spielst ihn in VPA, und die Suite **lädt** ihn
  wieder hoch. Für die anderen Spieler ändert sich nichts.
- Du kannst jederzeit zwischen Webclient und VPA wechseln. **Aber:** Beim
  Hochladen schickt die Suite deinen Zug, wie er in VPA steht. Hast du nach
  dem Holen noch im Webclient oder auf dem Handy etwas geändert, kann das
  dabei verloren gehen.
  Darum: Wer im Browser etwas ändert, holt den Zug danach neu.
- Nachrichten kannst du weiterhin auch auf dem Handy lesen und schreiben. Die
  Suite zeigt neue Nachrichten deiner Mitspieler sogar direkt in der Liste an.

### Was du brauchst

- Einen **PC oder Laptop mit Tastatur**: Windows 10 oder 11, oder Linux (64 Bit, x86). VPA wird mit der Tastatur
  bedient, die Maus hilft auf der Karte.
- Für **Android** (Handy oder Tablet, 64 Bit) gibt es eine **Testfassung**, einen Machbarkeitsnachweis: VPA ist für
  Tastatur und großen Bildschirm gemacht. Siehe [Android](#android-testfassung).
- **Im Browser** gibt es ebenfalls eine **Testfassung**, für einen Zug von unterwegs. Siehe [Browser](#browser-testfassung).
- Für **iPhone, iPad, Mac und Steam** gibt es noch keine Fassung; bei Nachfrage ist das möglich.
- Dein **Benutzername und Passwort von planets.nu**, und die **Nummer** des
  Spiels.

### So bedienst du die Suite

Die Suite bedienst du mit der Maus. VPA selbst läuft mit Tastatur und Maus wie immer. `Alt+Enter` schaltet
zwischen Fenster und Vollbild um. Was die Programme melden, steht unten im Bericht. Schließt du die Suite, während
VPA läuft, bleibt sie offen und sagt Bescheid.

### Webclient und VPA im Vergleich

| Im Webclient | In VPA |
|---|---|
| Planet anklicken | anklicken, oder `F7`, Nummer, Enter |
| Schiff anklicken | anklicken, oder `F8`, Nummer, Enter |
| Ziel auf der Karte anklicken | `Leertaste`, mit der Maus zum Ziel, `Strg+Enter` oder Maus-Doppelklick; Planet: Rand des Schwerkraftbereichs, noch einmal: genau der Planet |
| Warp-Regler | `w` |
| Mission wählen | `m` (beim Schiff) |
| Primärfeind | `e` |
| Fracht zwischen zwei Schiffen | `t` (beim Schiff) |
| Ladung auf den Planeten abladen | `u` alles, `c` Auswahl (beim Schiff) |
| Steuern einstellen | `t` (beim Planeten), `Strg+T` rechnet vor |
| Fabriken, Minen, Abwehr bauen | `a`, `m`, `d` (beim Planeten) |
| Friendly Code | `f` (Schiff oder Planet) |
| Sternenbasis öffnen, Schiff bauen | `b`, dann noch einmal `b` |
| Befehl der Sternenbasis | `o` (`?` erklärt jeden Befehl) |
| Nachrichten | `F3`; Diplomatie und Chat: `Alt+D` |
| Punktestand | `F10` |
| Speichern | `F2`; `Alt+X` beendet VPA und speichert |
| Hilfe | `F1` |
| Fenster / Vollbild | `F11` oder `Alt+Enter` |
| Zoomen | `Tab` / `Umschalt+Tab`, oder das Mausrad |

### Was VPA zusätzlich kann

- **Vorhersage:** VPA rechnet vor, wo deine Schiffe nach dem Zug stehen,
  wie viel Treibstoff sie brauchen und was deine Planeten produzieren.
- **In die Zukunft planen:** `+` im echten Zug fragt jedes Mal, ob der nächste Zug
  probeweise durchgespielt werden soll (Simulation, `Y`); darin geht `+` einen Zug weiter, `-` zurück, `=` wieder zum
  echten Zug. Nichts davon wird gesendet.
- **Minen räumen (alle Hosts):** Schiff wählen, mit der Leertaste die
  Entfernungslinie ziehen, den Mauszeiger in ein fremdes Netz stellen und
  `Alt+E` drücken: VPA zeigt die Punkte am Rand, von denen aus das Schiff
  räumt, ohne getroffen zu werden – so, wie das Netz bei seiner Ankunft sein
  wird. In einem normalen Minenfeld zeigt `Alt+E` den gefahrlosen Räumring
  hellblau. Was deine Schiffe in diesem Zug schon räumen, ist abgezogen; der weiß gestrichelte Kreis ist das Feld danach.
- **Häufige Fehler:** `Umschalt+F11` listet vergessene Dinge auf – Schiffe
  ohne Ziel, leere Frachter, Planeten ohne Steuern.
- **Planetenverwaltung:** `Alt+R` in VPA plant Steuern, Gebäude und Friendly
  Codes aller Planeten nach deinen Regeln und sagt, warum.
  Als Automatik läuft das in jedem neuen Zug beim Start.
- **Kampfsimulator:** `F5` in VPA; in der Suite **Kampfsimulator**, wenn Kecupos Planets
  VCR Sim (Windows) im Ordner von GodPlanets liegt. Bei PHost-Spielen rechnet `F5` mit den PHost-Regeln
  und `pconfig.src`: Planeten mit Schaden, Torpedorohren und Basistorpedos,
  Lizard bis 150 % Schaden, Fed-Bonus, ExtraFighterBays und Triebwerks-
  Schildbonus je Spieler; `X` setzt die Erfahrungsstufe (PHost 4).
- **Friendly Codes:** `?` und Enter bei `f` zeigt die Liste der besonderen
  Codes (aus PCC2, Datei `vpa64\FCODES.TXT`); zufällige Codes (`R`, `Strg+Q`)
  sind nie besonders.
- **Auch für THost und PHost:** `Alt+D` zeigt dort die Bündnisse wie bei
  planets.nu (PHost: Bündnis, Schiffe, Planeten, Minenfelder, Kampf, Sicht,
  bedingte Angebote, Feinde – Änderungen gehen als PHost-Befehle mit dem Zug;
  THost: ffX/FFX/eeX über dein erstes Schiff). `C` in `F3` oder `Alt+D`
  verwaltet die PHost-Befehlsnachrichten mit Vorlagen. PHost-Daten aus
  `UTIL.DAT` erscheinen auf der Karte (Explosionen, Minentreffer mit `X`,
  Wurmlöcher, Ufos), im Punktestand (`U`: Baupunkte/PAL, Minenfeldquote) und
  bei Schiffen und Planeten (Erfahrung, Stufe, „nächste Stufe in etwa N
  Zügen“); `Strg+F1` erklärt ein Wurmloch oder die Erfahrungsstufen.
- **Alle Spiele auf einen Blick:** Die Spieleliste meldet neue Züge und
  Nachrichten von selbst, mit Ton.
- **Sicherungen:** Vor jedem Holen packt die Suite das Spiel als ZIP weg.

---

## Dein erster Zug – Schritt für Schritt

### 1. Auspacken

**Windows:** `GodPlanets-…-Windows.zip` in einen eigenen Ordner auspacken. Windows kann beim ersten Start warnen („Der
Computer wurde durch Windows geschützt“), weil das Programm nicht signiert ist. Dann „Weitere Informationen“ und
„Trotzdem ausführen“ wählen. Meldet ein Virenscanner etwas, frag lieber nach, als ihn abzuschalten.

**Linux:** `GodPlanets-…-Linux.tar.gz` in einen eigenen Ordner auspacken.

#### Android (Testfassung)

`GodPlanets-…-Android-Test.apk` auf dem Gerät herunterladen, öffnen und die Installation aus dieser Quelle erlauben. Im
Play Store gibt es sie nicht. Eine Tastatur zum Anschließen hilft sehr.

- **Tippen** = Klick, **Halten** = rechte Maustaste, **zwei Finger** = Mausrad, **drei Finger** = Bildschirmtastatur.
- Die **Zurück-Geste** ist `Esc`. Das rote **X** oben links speichert und verlässt VPA (`Alt+X`).
- Mit dem Zugriff auf alle Dateien liegen deine Spiele im Ordner `GodPlanets` neben `Download`.
- **Exportieren** und **Importieren** bringen ein Spiel vom PC aufs Handy und zurück. Spiele es immer nur auf einem Gerät.

#### Browser (Testfassung)

`GodPlanets-…-Web-POC.zip` entpacken und `start.bat` (Windows) oder `./start.sh` (Linux, braucht Python 3) starten. Der
Browser öffnet `http://localhost:8070/`. Der Ordner kann auch auf einem Webserver mit https liegen. Der Ablauf steht in
seiner `LIESMICH.txt`. Gib dein Passwort von planets.nu nur auf einer Seite ein, der du vertraust.

**Neue Fassung:** GodPlanets ganz schließen und unter Windows `GodPlanets-…-Windows-Update.zip` über den Ordner
auspacken, unter Linux wieder die `tar.gz`. Das Update enthält nur, was sich seit der vorigen Veröffentlichung geändert
hat; hast du eine ausgelassen, nimm die große ZIP. Spiele und Einstellungen bleiben erhalten. Hast du `vpa64/FCODES.TXT`
selbst geändert, hebe sie vorher auf, sie wird ersetzt.

**Schon Spiele von VPA64?** Arbeite zuerst mit einer Kopie der Spielordner. GodPlanets benutzt dieselben Dateien und
auch eine vorhandene `VPA64SUITE.INI`.

### 2. Starten und Sprache wählen

`GodPlanets.exe` starten, unter Linux `GodPlanets.x86_64`. Beim allerersten Start fragt die Suite nach der Sprache;
danach erscheint diese Anleitung. Die Sprache lässt sich später jederzeit umschalten. **Prüfen** zeigt, ob alle Teile
gefunden werden.

### 3. Spiel anlegen

**Neues Spiel** fragt:

- **Verzeichnis:** ein kurzer Name für den Ordner des Spiels, z. B. `HS541612`.
- **Host:** planets.nu, PlanetsCentral oder Ergebnisdatei.
- **Spielnummer:** die Nummer deines Spiels. Du findest sie im Webclient in der Adresszeile des Browsers, wenn das
  Spiel offen ist (die lange Zahl, z. B. `541612`), und in deiner Spieleliste.
- **Spielernummer:** nur bei PlanetsCentral und Ergebnisdateien: dein Platz (Slot) im Spiel, 1 bis 11. planets.nu liefert
  sie mit dem ersten geholten Zug.

Gleich danach geht es um den Zugang (Schritt 4).

### 4. Anmelden (einmal pro Spiel)

Hast du schon ein anderes planets.nu-Spiel in der Liste, bietet die Suite an,
dessen Zugang zu übernehmen – auswählen, fertig. Sonst fragt sie gleich
nach Benutzername und Passwort von planets.nu (bzw. PlanetsCentral). Das
Passwort ist beim Tippen nicht zu sehen und wird nicht gespeichert. Die Suite
merkt sich danach nur einen Zugangsschlüssel im Spielordner (`c2nu.ini` bzw.
`c2connect.ini`) – diese Datei gibst du nie weiter.

Neu anmelden oder das Konto wechseln geht jederzeit mit **An-/Ummelden**. Bei planets.nu kann
man dort auch den Zugang eines anderen Spiels übernehmen. Schlägt die
Anmeldung fehl, bleibt der alte Zugang erhalten.

### 5. Zug holen

**Alles der Reihe nach** holt den Zug, startet VPA und lädt danach hoch. Für den ersten Zug lohnt es sich, die
Schritte einzeln zu gehen: **1 · Zug holen**. Die Suite legt vorher eine Sicherung an und meldet, welcher Zug geholt
wurde.

### 6. Planeten

Steuern, Gebäude und Friendly Codes stellt VPA in jedem neuen Zug beim Start selbst ein. `Alt+R` zeigt, was
eingestellt wurde und warum, und enthält die Regeln. `K` öffnet dort und am Planeten dasselbe Fenster: Gebäude,
Steuern und Steuermethode dieses Planeten, oder ihn ganz in deine Hand nehmen. `A` schaltet das ganze Spiel auf manuell. Alles lässt sich danach von
Hand ändern.

In `Alt+R` geht `Enter` zum gewählten Planeten auf der Karte, `Alt+R` bringt dich an dieselbe Stelle zurück. `S` speichert und
übernimmt alle grünen Häkchen, `Esc` verlässt die Seite. `P`, `N`, `C`, `B` und `o` wechseln
zwischen Planeten und den Regeln für Natives, Kolonisten, Gebäude und Codes.

Die Spalte **Way** nennt für jeden Planeten, wie er besteuert wird, ebenso der Planetenschirm hinter `Natives`:

| Anzeige | Bedeutung |
|---|---|
| `growth+` | Keine Steuer, bis die Zufriedenheit 100 erreichen würde, dann einmal hoch. Dazwischen wachsen die Natives voll. |
| `growth` | Wie `growth+`, wartet aber, bis 100 erreicht ist. |
| `max MC` | Das meiste Geld über die nächsten Züge, möglichst in jedem Zug eine Steuer. |
| `MC now` | Möglichst viel sofort. |

Weiß oder grau heißt automatisch: Es gilt der Weg aus den Regeln, normalerweise `growth+`. Fehlen dort Clans, um die Steuer
einzutreiben, bleibt es dabei, und der Kasten sagt, wie viele du schicken solltest, zum Beispiel `send 3208 clans more`. `max MC`
nimmt VPA nur, wo sich das Wachsen nicht lohnt: in Wüste und Arktis, wenn dort zu wenige Clans leben können, bei einer Regierung
unter 80 %, bei weniger als 1000K Natives, oder wenn sie nicht mehr wachsen. Der Grund steht im Kasten, die Grenzen stellst du auf
Seite `N` ein. Mit `K` stellst du den Weg für einen Planeten fest ein. Er steht dann gelb da und bleibt, bis du ihn dort wieder auf
`automatic` stellst. `Tab` wechselt zwischen Natives und Kolonisten.

### 7. Spielen

**2 · Spielen und hochladen** startet VPA. Am Anfang siehst du die Karte. Die wichtigsten Tasten stehen
oben in der Vergleichstabelle; `F1` zeigt in jedem Bildschirm die Hilfe.

Ein guter erster Zug:

1. Allen Schiffen Befehle erteilen: Mission (`m`), Warp (`w`) und Ziel festlegen
   (`Leertaste` → Ziel per Maus oder Tastatur wählen → `Strg+Enter` oder
   Doppelklick). Nächstes Schiff mit Pfeiltaste oder `ü` für „als erledigt
   markieren“ → wie oben.
2. Alle Planeten durchgehen: Steuern (`t`, `n`) und Strukturen (`a`, `m`, `d`)
   verändern, weiter wie bei den Schiffen.
3. Auf Planeten mit Basis können mit `b` der Basis Befehle (`o`, `f`, `d`) oder mit
   `b` Bauaufträge erteilt werden. Dazu mit den Pfeiltasten ein Schiff
   konfigurieren und bauen (`s`).
4. Häufige Fehler werden mit `Umschalt+F11` angezeigt.
5. Nachrichten werden mit `F3` oder im Diplomatiezentrum `Alt+D` gelesen und
   geschrieben.
6. `Alt+X` – VPA beenden, der Zug wird gespeichert.
7. Tipp: Alle wählbaren Tasten werden hell dargestellt. Der Kontext ergibt sich
   meist von selbst, weitere Infos zum jeweiligen Schirm mit der `F1`-Hilfe.

### 8. Abgeben

Zurück in der Suite lädt sie den Zug sofort hoch (**3 · Hochladen** macht es auch einzeln). Er ist damit auf
planets.nu gespeichert, aber noch **nicht fertig gemeldet** – du kannst ihn weiter ändern. Wenn du fertig bist:
**4 · Zug fertig melden** (wie der Knopf im Webclient).

Bei Spielen mit THost, PHost und PlanetsCentral prüft die Suite den Zug vorher mit dem eingebauten Zugprüfer c2check
von Stefan Reuther. Findet er Fehler, fragt sie, ob trotzdem hochgeladen werden soll. Der Bericht steht auch in
`check.log` im Spielordner. Der Prüfer rechnet mit den üblichen Baukosten und Grenzen; weicht ein PHost-Spiel davon ab
(z. B. teurere Basis, mehr als 60 Jäger), kann er etwas melden, das der Host erlaubt.

### 9. Der nächste Zug

Lass die Suite einfach offen: Sobald planets.nu den nächsten Zug gerechnet hat, wird das Spiel **weiß** und zeigt „NEU“,
und ein Ton erklingt. Dann wieder **Alles der Reihe nach**.

---

## Einstellungen

Alle Einstellungen änderst du in der Suite, ohne Texteditor:

| Knopf | Wo | Was |
|---|---|---|
| **Einstellungen** | links unten | Einstellungen der Suite (Ordner, Programme, Vollbild, Sprache) |
| **Spiel-Einstellungen** | beim Spiel | die Angaben dieses Spiels |
| **VPA64-Einstellungen** | beim Spiel | VPA: Farben, Bedienung, Zusätze, Liste der häufigen Fehler |

Im Editor wählst du mit ↑↓ eine Einstellung; daneben oder darunter steht, was
sie bewirkt und was sich im Spiel ändert. `Enter` ändert den Wert (Ein/Aus
schaltet direkt um, bei Auswahlen erscheint eine Liste), `Entf` setzt die
Vorgabe, `F1` zeigt die ganze Hilfe, `F2` erklärt die Datei, `S` speichert,
`Esc` beendet (mit Rückfrage, wenn etwas geändert ist). `X` öffnet die Datei im
normalen Texteditor. `+` und `-` vergrößern oder verkleinern die Schrift.

Der Editor ändert in der Datei immer nur den einen Wert; deine eigenen
Bemerkungen bleiben stehen. Vor dem ersten Speichern legt er eine Kopie der
alten Datei an (`….suite-bak`).

`VPA64CM<Spieler>.INI` und `VPA64ADDON.INI` gibt es erst, wenn sie gespeichert
wurden – VPA schreibt sie nur beim Speichern in Umschalt-F11 / Configure
(`VPA64ADDON.INI` bei planets.nu auch die Suite beim Holen). Fehlt eine, zeigt
der Editor die Vorgaben von VPA (Liste der häufigen Fehler: alle Prüfungen an,
Zusätze: alle aus) und legt die Datei beim Speichern genau so an, wie VPA sie
schreibt. `VPA64.INI` legt VPA nie selbst an; fehlt sie, gelten die Vorgaben,
und der Editor legt sie mit den geänderten Einträgen an.

### Hilfen (früher Alt-F1 in VPA)

**Hilfen …** zeigt deine
Sammlung von Hilfedateien und Webseiten; eine Nummer bzw. ein Klick öffnet sie.
Oben stehen fest **Tipps und Tricks**, **Rassen: Tipps und Vergleich**, **Friendly Codes** und **Host Order**. **Hilfe hinzufügen** und
**Hilfen bearbeiten** fragen zwei Felder ab: 1. Name, 2. Ziel – eine
Datei oder eine Internetadresse. Gelöscht wird mit **×**.
In `VPA64SUITE.INI` sieht das so aus:

```
[Helps]
Defaults=1
Count=2
Help1=Friendly-Codes|https://www.donovansvgap.com/help/friendlycodes.htm
Help2=Regeln|D:\VGAP\Hilfe\regeln.htm
```

Pfade gelten relativ zum Ordner der Suite. Internetadressen öffnen sich im
Browser, Dateien mit dem Windows-Standardprogramm oder mit `HelpViewer=` im
Abschnitt `[Global]`. `Defaults=1` setzt die Suite, sobald du die Liste änderst;
dann gilt sie genau so. Ohne diese Zeile zeigt die Suite ihre sechs Vorgaben und
deine eigenen Einträge (auch die aus `VPA64HELP.INI` bzw. `VPAHELP.INI`).

`.md` und `.txt` zeigt die Suite selbst an, mit Inhalt, Suche und Sprungmarken. Der Haken **intern** beim Eintrag
schaltet das ab, in der Datei steht dann `|extern` am Ende der Zeile. Im Menü heißt ein Eintrag ohne Zeichen „in der
Suite“, **(extern)** „in einem anderen Programm“ und **(Web)** „im Browser“.

### KI-Prüfung in der Suite

Der Knopf **KI-Prüfung** beim Spiel macht aus dem gespeicherten Zug einen Text für eine KI: die Zugdaten, wie VPA64 sie
rechnet, die Regeln deines Spiels, eine Anweisung und die passenden Tipps. Die Suite schickt nichts selbst ab.

1. **Text kopieren**, im Chat der KI einfügen und abschicken. Mit **KI gleich im Browser öffnen** geht auch die Seite auf.
2. Die ganze Antwort kopieren oder als `.md` herunterladen. Das Fenster offen lassen: Nach dem Klick achtet die Suite auf die
   Zwischenablage, den Download-Ordner und den Ordner, aus dem du zuletzt eine Antwort geholt hast.
3. VPA64 probiert die Vorschläge an einer Kopie. Was nicht geht, wird gezeigt: **Korrektur kopieren** gibt der KI die Fehler
   zurück, **Trotzdem übernehmen** nimmt die Antwort, wie sie ist.
4. Die Antwort kommt als `KI_<Spieler>_<Zug>.md` ins Spiel. Die eingelesene Datei im Download-Ordner legt
   die Suite danach in den Papierkorb. Ist es angekreuzt, startet dann VPA64, wie mit **Spielen und hochladen**. Sonst öffnet
   sich der Bericht.

Der Text enthält keine Nachrichten und keine Namen von Mitspielern. **Zugdaten ansehen** zeigt, was mitgeht. Er liegt auch im
Ordner `KI` der Suite, nie im Ordner eines Spiels. Ob eine KI in deinem Spiel erlaubt ist, entscheidet der Host. Eine eigene
Anweisung legst du als `KI-WISSEN.md` in den Hauptordner, sie ersetzt dann die mitgelieferte.

### Zuganalyse einer KI in VPA64

VPA64 liest eine Analyse des laufenden Zugs, wenn eine Datei `*.md` mit dem Block `[VPA64KI]` im Ordner des Spiels liegt.
Den Text darüber kannst du frei gestalten und in der Suite lesen. VPA64 macht daraus dreierlei:

- **Marker** auf der Karte: Kreuz für Informationen, das Zeichen ähnlich Bluetooth für Aufgaben, mit kurzem Text rechts unten.
- **Notiz** am Schiff oder Planeten (`Strg+N`), unter der Zeile `AI`. Deine eigenen Zeilen darüber bleiben stehen.
- **Vorschläge** in `Alt+S`: ansehen, mit der Leertaste ankreuzen, mit `T` übernehmen. Von selbst ändert VPA64 nichts.

Eine neue Analyse ersetzt die alten Marker und Notizen der KI, eigene bleiben immer unverändert. Im nächsten Zug sind sie
weg, mit `-` siehst du sie im alten Zug. Änderst du einen Marker der KI, gehört er dir.

```
[VPA64KI]
Format=1
Zug=16
Spieler=5

[1]
Objekt=Schiff 12
Art=Aufgabe
Marker=zu wenig Fuel
Notiz=Reicht nicht bis zum Ziel. Vorher tanken.
Neutronium=100 ; alt=20
Warp=8 ; alt=9
Grund=kommt sonst nicht an
```

- `Objekt`: `Schiff` oder `Planet` mit Nummer. `Art`: `Aufgabe` oder `Information`. `Marker`: bis 19 Zeichen.
- Schiff: `Ziel=x,y`, `Warp`, `Mission` (Nummer oder Name, bei Tow und Intercept `7,25`), `Enemy`, `FCode`, `Neutronium`,
  `Tritanium`, `Duranium`, `Molybdenum`, `Supplies`, `Clans`, `MC`, `Torpedoes`, `Fighters`. Bei Ladung ist es die Menge
  danach an Bord.
- Planet: `FCode`, `Mines`, `Factories`, `Defense` (Anzahl danach), `NativeTax`, `ColonistTax`, `Starbase=1`.
- `alt` ist der Wert, von dem die KI ausging. Stimmt er nicht mehr, lehnt VPA64 den Vorschlag ab.

---

## Hilfe bei Problemen

- **Das Fenster ist zu klein oder die Schrift zu groß:** `Alt+Enter` für Vollbild, `Strg` + `+`/`-` für die Schrift.
- **Etwas fehlt:** **Prüfen** nennt fehlende Dateien.
- **Anmeldung klappt nicht:** **An-/Ummelden** noch einmal; Benutzername wie auf planets.nu bzw. PlanetsCentral,
  Groß- und Kleinschreibung beachten.
- **Im Webclient etwas geändert:** Zug neu holen, bevor du in VPA weiterspielst.
- **Ein Zug ist schiefgegangen:** Im Spielordner unter `ARCH` liegt von jedem Holen eine ZIP-Sicherung.
- **Alte Züge fehlen:** **Fehlende Züge nachholen** holt bei planets.nu Züge, die gerechnet, aber nie geholt wurden.
- **Fehler gefunden?** Bitte melden: <https://github.com/quapla/GodPlanets/issues>

---

## Für Fortgeschrittene

### Inhalt des Pakets

```
GodPlanets.exe            die Laufzeit (Godot), ändert sich selten; Linux: GodPlanets.x86_64
GodPlanets.pck            das Programm: Suite, planets.nu und PlanetsCentral, Anleitung
libgodplanet….dll         VPA selbst und der Zugprüfer c2check; Linux: libgodplanet….so
vpa64\                    Hilfe, Nachrichten, Bilder und Schrift von VPA
vpa64\FCODES.TXT          Liste der besonderen Friendly Codes (aus PCC2, ersetzbar)
vpa64\VPA64.INI.vorlage   Vorlage der VPA-Einstellungen
licenses\                 Lizenzen
LIESMICH.txt, README.txt  Kurzfassung, deutsch und englisch
```

Eine vorhandene `VPA64SUITE.INI` der VPA64 Suite lässt sich weiter benutzen; Pfade zu Perl, c2nu und VPA darin
zählen nicht mehr, weil alles eingebaut ist.

### Andere Server

| Host | Holen | Hochladen |
|---|---|---|
| planets.nu (`NU`) | mit der Spielnummer | eingebaut (c2nu) |
| PlanetsCentral (`PCC`) | mit dem Pfad des Spiels | eingebaut (c2connect) |
| Ergebnisdatei (`FILE`) | RST aus einem Eingangsordner | TRN in einen Ausgangsordner |

Bei PlanetsCentral ist die „Spielnummer“ der Pfad des Spiels auf dem Server,
z. B. `u/quapla/northstar20` (so zeigt ihn „Spieleliste vom Server“). Steht dort
nur die Nummer oder der Name, sucht die Suite den Pfad beim ersten Holen selbst
und speichert ihn. Bei Ergebnisdateien ist `Up-Down` im Hauptordner der
voreingestellte Ein- und Ausgangsordner; er wird bei Bedarf angelegt.


### Wo VPA Dateien sucht

Gemeinsame Dateien (`PLANET.NM`, `RACE.NM`, `STORM.NM`, `BEAMSPEC.DAT`,
`TORPSPEC.DAT`, `ENGSPEC.DAT`, `HULLSPEC.DAT`, `TRUEHULL.DAT`, `PICTURES.GP`)
sucht VPA in dieser Reihenfolge: Spielverzeichnis, aktuelles
Verzeichnis, `vpa64\`, Hauptordner der Suite. Was in `vpa64\` und im Hauptordner liegt,
gilt für alle Spiele, die keine eigenen haben. GodPlanets bringt diese Dateien nicht mit:
Sie entstehen beim Auspacken der RST oder durch c2nu, oder sie kommen aus deinem
VGA-Planets-Ordner.
Spielt der Host mit eigener Karte oder Schiffsliste, gehören dessen Dateien ins
Spielverzeichnis. Bei planets.nu
kommen die Dateien bei jedem Holen von selbst ins Spielverzeichnis.

### DOS Planets und WinPlan registrieren

Das gilt nur für Spiele mit THost und PHost, planets.nu braucht es nicht. Die Originalprogramme von Tim Wisseman, DOS
Planets (`PLANETS.EXE`, V3.0) und WinPlan (V3.5), sind Shareware und in GodPlanets nicht enthalten. Ohne Registrierung
sind unter anderem die Techstufen über 6 gesperrt.

**Registrieren bei Tim Wisseman:** Im [Forum von PlanetsCentral](https://planetscentral.com/talk/thread.cgi/686-Got-DOSplan-registered)
berichtet ein Spieler (8. Februar 2023), dass er 15 US-Dollar für DOS Planets per PayPal an Tim geschickt hat, Adresse
`cocomax@aol.com`, und seine registrierte Fassung innerhalb einer Woche bekam. WinPlan kostet nach seiner Erinnerung
20 US-Dollar. Frag am besten vorher per Mail nach, ob das noch gilt.

GodPlanets erkennt die Registrierung an diesen Dateien, in dieser Reihenfolge: `REG.KEY` (WinPlan), registrierte
`PLANETS.EXE` (DOS Planets), `fizz.bin`. Die ersten beiden liegen im Spielordner, in `vpa64` oder für alle Spiele im
Hauptordner der Suite, die `fizz.bin` immer im Spielordner.

**Schlüssel von PlanetsCentral:** Wer dort ein Konto hat, kann sich kostenlos einen eigenen Schlüssel (`fizz.bin`)
erstellen lassen und im Dateibereich unter [My Keys](https://planetscentral.com/key.cgi) herunterladen. Er ist für PCC2
Web und viele Zusatzprogramme gedacht, ersetzt die Originalprogramme nicht und darf nicht weitergegeben werden. Lege ihn als `fizz.bin`
in den Spielordner; er gilt, wenn weder `REG.KEY` noch eine registrierte `PLANETS.EXE` gefunden wird.

### Vorlagen und Sicherungen

Beim ersten Start legt die Suite `VPA64SUITE.INI` aus einer eingebauten Vorlage an, mit einer Bemerkung zu jeder Zeile.
Danach ändert sie darin nur einzelne Werte (Status, Count, neue Spiele, die Sprache); alle anderen Zeilen und eigene
Bemerkungen bleiben unverändert.

Die ZIP-Sicherungen in `<Spiel>\ARCH` sind vollständig, also mit `c2nu.ini` bzw.
`c2connect.ini` (Zugangsdaten). Sie sind für den eigenen Rechner gedacht; mit
`BackupKeyFiles=0` bleiben diese Dateien draußen.

---

## Was neu ist

### GodPlanets V1.0.50

- **Rassen: Tipps und Vergleich** (Suite, **Hilfen**): 26 weitere Anleitungen ausgewertet, vor allem zu Federation, Birds, Privateers und
  Cyborg. Neu sind zum Beispiel der Falcon als Minenräumer, eine Firecloud kapern und klonen, die Reihenfolge der Beute bei Rob Ship und
  der Schlepper, der den Chunnel sperrt. Die Matrix hat mehr eigene Einschätzungen, und wo sich die Autoren widersprechen, steht es dabei.
  Neu ist bei acht Rassen der Abschnitt **Tricks, ungeprüft**: Ideen mit Quelle, die wir nicht bestätigen konnten. Jetzt 86 Quellen.
- **`Alt+R`, Planetoiden in Debris Disks (planets.nu):** eigene Regel, denn das Ziel ist eine Mining Station. Alles Geld und alle Supplies
  gehen in Fabriken, bis keine mehr geht. Dann bleiben so viele Supplies liegen, dass keine Clans sterben, und der Rest geht in Minen, danach
  in 15 Verteidigungsposten. Was du mit `K` festlegst, gilt weiter.
- **Scoreboard (planets.nu):** Planetoiden zählen nicht als Planeten, auch nicht für die Siegbedingung und bei Fight or Fail. planets.nu hat
  sie schon abgezogen. In Spielen mit Debris Disks zeigt `F10` sie in einer eigenen Spalte mit der Änderung, z. B. `2(+1)`, und die Tabelle
  `N` in Klammern, z. B. `59(9)`. Bei anderen Spielern sind es die, die du kennst: `2+`. Die leere Spalte `P.B.P.` ist dort weg.
- **`Alt+B` (planets.nu):** Unten steht statt des AScore, was der gewählte Rumpf an Prioritätspunkten bringt und kostet:
  `PP: kill 10, build 20`. Die Spalte neben den Rümpfen ist dort weg.
- **Minen, die man nur gespürt hat (alle Hosts):** Meldet ein Schiff eine Strecke durch Minen und kein Feld auf der Karte erklärt sie, ist
  die Strecke dick und rot eingezeichnet, auch bei Schiffen, die dabei zerstört wurden. Dazu kommt ein rot gestrichelter Kreis, z. B.
  `mines? 9+ ly`: das kleinste Feld, das zu allen Meldungen passt. Das echte Feld kann größer sein und in eine andere Richtung reichen.
  Der Kreis bleibt noch zwei Züge stehen, dann mit dem Zug der Meldung (`T5`). `Shift+M` blendet ihn mit den Minenfeldern aus.
- **Strecke durch Minen, jetzt auch planets.nu:** Der rote Teil des letzten Wegs am gewählten Schiff. VPA64 legt ihn an das Ende, das zu
  einem bekannten Feld passt. `Alt+M` zählt vom anderen Ende.
- **Wormhole (planets.nu):** Der Host springt nach der Ankunft. Ein Schiff im Schlepp mit `Enter Wormhole` zeigte trotzdem
  `NO WORMHOLE ENTRY`; jetzt zählt das Ziel des Schleppers. Neu ist `WORMHOLE: NO MISSION`: Das Schiff fliegt zu einem Eingang, wird dorthin
  geschleppt oder steht dort, hat aber die Mission nicht. In Common Mistakes steht dann `S-Worm`, beim Schlepper selbst nicht.
- **1st start** und **History** (Suite, **Hilfen**): die erste Seite sagt, wie es losgeht und was neu ist, die letzte zeigt alle Versionen bis
  zum Anfang.
- **Quellen:** Tipps und Tricks und Friendly Codes nennen sie jetzt am Ende der Seite. Bei den Rassen haben fast alle Tipps, die mit
  `[E]` markiert waren, jetzt ihre Quelle.

### GodPlanets V1.0.49

- **Netz der Trade Stations neu, `Shift+J` (planets.nu):** Kein automatischer Plan mehr. Du schiebst die Kreise selbst und siehst, ob
  dein Netz aufgeht.
  - Durchgezogener Kreis mit 100 Lj: Hier ist die Station jetzt, auch am Schlepper oder am Planeten. Gepunktet: das Ziel ihres
    Schleppers.
  - Berühren sich zwei Kreise (höchstens 199,9 Lj Abstand), verschmelzen sie zu einer Fläche: Die Stationen erreichen sich.
  - Grün: Die Fläche hat eine Galactic Trade Station. Orange: Sie hat keine, oder die Station arbeitet nicht (am Schlepper, am Planeten,
    Warp nicht 0, beschädigt). Eine Station, die nicht arbeitet, verbindet nichts. Ziele verbinden sich mit anderen Zielen und mit Stationen,
    die stehen bleiben und arbeiten, nicht mit einem Platz, den eine Station verlässt.
  - **`j`** wählt die erste Station, bei Station oder Schlepper verschiebt es den Kreis: Pfeile 1 Lj, mit Shift 10 Lj, `Enter` gibt dem
    Schlepper das Ziel und Warp 3, `Esc` lässt alles, wie es war.
  - Dabei stehen rechts Weg, Züge und Fuel bei Warp 3, die Basen im Kreis (`new`: hat noch kein anderer Kreis) und was zum Anschluss
    fehlt.
  - **`R`** beim Verschieben schlägt den besten Platz für diese eine Station vor, höchstens 8 Züge entfernt. Sonst rechnet VPA64 kein
    Ziel mehr neu.
  - **Geld:** Die Übersicht zeigt je Station die MC auf den Planeten ihrer Basen (`$`). `GTS gets` ist die Summe für die Galactic
    Trade Station: `this turn` mit den Basen, die jetzt verbunden sind und `Send Megacredits` haben, `possible` mit allen Basen des
    Netzes, wenn die Ziele erreicht sind und alle senden. Je volle 10000 MC werden 1 Gigacredit (GC), der Rest bleibt an Bord.
    Grenze pro Zug: 1 GC je 100 Millionen Kolonisten, die deine Planeten tragen können (Zahl von planets.nu). Der FCode der GTS ist der Prozentsatz: `100`
    tauscht alles.
  - **Pfeile:** Graue Linien zeigen, welche Basis über welche Station im Netz hängt. Gelbe Pfeile zeigen, wohin das Geld in diesem Zug
    geht und wie viel (`183k` = 183000 MC). Empfangen mehrere, wird gleich geteilt.
  - **Linie zur Basis:** Grün mit `$183235 sent #6`: Basis 6 sendet. Rot mit `no send`: Ihr fehlt `Send Megacredits`; `no way`: Niemand
    empfängt; `TS off`: Ihre Station arbeitet nicht. Grau: Es ist kein Geld da, oder die Basis empfängt.
  - **Fehler in Rot:** was das Geld aufhält, mit Betrag. `GTS no receive`: Die GTS steht nicht auf `Receive Money` oder arbeitet nicht.
    `TS off`: Station am Schlepper (auch wenn er steht), am Planeten, nicht auf Warp 0 oder beschädigt. `BASE no way`: Die Basis
    sendet, erreicht aber keinen Empfänger. `BASE no send`: Die Basis ist verbunden, sendet aber nicht. `TS no send`: MC an Bord,
    aber nicht `Send Money`. `TS receives`: Eine TS mit `Receive Money` zweigt einen Anteil ab. Zum Weiterleiten braucht eine TS keine
    Mission.
  - `Alt+J` gibt es nicht mehr.
- **`Alt+B`, Prioritätspunkte:** Neben jedem Rumpf steht klein `kill/build`: Punkte für den, der ihn zerstört, und Kosten für einen Bau
  am Schiffslimit. Nicht bei PHost und nicht, wo jeder Spieler sein eigenes Schiffslimit hat. In den Tipps steht, was die Merlin Queue
  Control ist.
- **planets.nu, Home Sector:** Die Suite zeigt statt des nächsten Hostlaufs die freien Züge und den Countdown, z. B.
  `0/8 Züge, +1 in 48 min`. Kommt ein Zug dazu, steht es im Protokoll. Läuft der Host nicht, weil kein Zug frei ist, bleibt der Status
  auf „gespielt“ und wird nicht grün „fertig“.
- **planets.nu, Hochladen schneller:** Alle geänderten Befehle gehen in einem Block, wie bis V1.0.27. Antwortet der Server 45 Sekunden
  nicht oder lehnt er ab, gehen sie von selbst in kleinen Paketen.
- **Rassen, eigene Seite** (Suite, **Hilfen**): Tipps zu allen zwölf Rassen, je Rasse Do und Don’t gegen die anderen, dazu eine
  Matrix, wer gegen wen gut steht. Eigene Erkenntnisse und Beiträge erfahrener Spieler, die Quellen stehen am Ende.
- **Host Order, eigene Seite** (Suite, **Hilfen**): was der Host wann rechnet, für planets.nu, THost und PHost, mit kurzen Erklärungen,
  den Folgen für deinen Zug und den Unterschieden zwischen den Hosts.
- **Tipps und Tricks:** neu sind Terraformer (wie weit heizen oder kühlen) und die Bauliste mit Prioritätspunkten
  (PQ und PPQ).
- **Anleitungen in der Suite:** Fetter Text mit einem Code darin zeigte die Sternchen, und breite Tabellen waren rechts abgeschnitten.
- **Minentreffer genauer:** `Mine hit` und `Web hit` am fremden Schiff und die Warnung in der Zeile `Mines` rechnen den Schaden bei
  THost und planets.nu wie der Host. Bisher wich er um 1 % ab, und über 100 % stand dort nur 100.
- **Steuer am Planeten:** Nach der Eingabe verschwand die Zeile `Taxes` manchmal, bis das Fenster neu gezeichnet wurde. Behoben für
  Natives und Colonists.

### GodPlanets V1.0.48

- **Beraubte Schiffe:** Hat ein eigenes Schiff in diesem Zug ein fremdes beraubt, steht es an dem fremden Schiff.
  - `ROBBED 148 kt: NO FUEL LEFT` (grün): Dein Räuber hatte noch Platz im Tank, also ist das Opfer leer. `Tow it: you capture it`
    erscheint, wenn dein Volk mit Tow Capture kapern kann.
  - `ROBBED 285 kt, fuel left?` (gelb): Der Tank des Räubers war voll, das Opfer kann noch Fuel haben.
  - `Aboard: 36 Mark 7, 36 kt`: Ist die Bewaffnung bekannt und Fuel und Laderaum sind leer, kann der Rest nur Torpedos oder Fighter
    sein, denn die lassen sich nicht rauben.
- **`Ne+Crgo` genau:** Bei bekannter Bewaffnung steht dort eine Zahl statt eines Bereichs. Beams und Rohre sind abgezogen.

Alle früheren Versionen: [suite/guide/LIESMICH.md](suite/guide/LIESMICH.md)

---

## Autoren

- **Rewrite (C) 2026 by Steffen Frey (Quapla)** – VPA64, VPA64
  Suite, Erweiterung für planets.nu. Steffen Frey (Quapla) betreut und
  entwickelt VPA seit [VPA 3.64 beta1](https://sourceforge.net/projects/vpa/files/VPA/VPA%203.64%20beta1/) vom 20.03.2011.
- VPA: (c) 1993-98 Alex V. Ivlev, 2002-23 VPA Team.
- Randmax: Steffen Pietsch und Thomas Voigt; V3.4 für planets.nu: Quapla.
- Randgen: Thomas Voigt, V1.4.11 Hantig Dacian.
- Die Planetenverwaltung folgt der Idee von Randmax und Randgen, ohne deren Code; einzelne Regeln nach Economy
  Management von Leonce (MIT).
- „Wer kennt wen“: Idee aus dem Player Affinity Tool von derblondehans und Whisperer.
- Bilder der Schiffe, Planeten und Basis: Planets VCR Sim von Kecupo, mit seiner Erlaubnis; Farben der Planeten angepasst.
- Kleine Schrift: Little Character, (c) 2025 S M Astrid Bin, SIL OFL 1.1.
- c2nu.pl, c2connect.pl: Stefan Reuther.
- PHost-Kampf, c2check und die weiteren PHost-Teile (PCC2/PCC2ng): Stefan
  Reuther & Mitwirkende; VPA-Linux: Pablo Romano Gómez.

## Lizenzen

Das Paket steht unter der **Mozilla Public License 2.0** (`licenses/MPL-2.0.txt`);
einige Teile behalten die Lizenz ihrer Autoren. Alle Texte: Ordner `licenses` (Knopf **Lizenzen** unter **Über …**).

- VPA64, VPA64 Suite: MPL 2.0. VPA 3.83a stand unter der MPL 1.1,
  die die Nutzung unter einer späteren Fassung erlaubt.
- PHost-Kampf in VPA64 (`pvcralg.pas`): PCC II License Terms (BSD-artig),
  (c) Stefan Reuther & Mitwirkende, aus PCC2ng über VPA-Linux
  (`licenses/LICENSE-PCC2.txt`).
- Aus PCC2/PCC2ng abgeleitete Teile von VPA64 4.1.73 (Liste der Friendly
  Codes `FCODES.TXT`, Diplomatie, Zugsignatur, `UTIL.DAT`-Sätze, PHost-Regeln
  für Simulator, Bewegung und Chunnel): ebenfalls PCC II License Terms.
- Zugprüfer c2check: PCC II License Terms, (c) Stefan Reuther & Mitwirkende, aus PCC2ng, für GodPlanets angepasst
  (`licenses/LICENSE-PCC2.txt`).
- Übernahmen aus VPA-Linux (Fehlerkorrekturen, Ionensturm-Regeln,
  Reparaturberichte, kyrillische Hilfeschrift): (c) 2026 Pablo Romano Gómez,
  MPL 2.0; jede Stelle ist im Quellcode mit dem Commit gekennzeichnet.
- c2nu.pl, c2connect.pl: MIT-Lizenz, (c) Stefan Reuther (`licenses/LICENSE-c2nu.txt`).

<!-- /guide -->

---

## Bekannte Fehler

Zurzeit sind keine offenen Fehler bekannt. Was dir auffällt, bitte unter [Issues](https://github.com/quapla/GodPlanets/issues) melden.

## Bauen

Siehe [documentation/BUILD.md](documentation/BUILD.md).

Lizenzen aller Teile: [LICENSES.md](LICENSES.md). VGA Planets ist von Tim Wisseman und nicht enthalten.
