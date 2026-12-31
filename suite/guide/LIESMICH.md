# GodPlanets

**Deine VGA-Planets-Spiele auf dem eigenen PC spielen: der klassische VGA Planets Assistant (VPA) und die
Spieleverwaltung in einem Programm, für Windows und Linux.**

English version: `README.md` (in der Suite: Taste `L` in dieser Anzeige).

Diese Anleitung zeigt die Suite beim ersten Start von selbst; später holst du
sie mit **Anleitung** oder `F1` zurück. In der Anzeige blätterst du mit den
Pfeiltasten und Bild↑/Bild↓ (oder dem Mausrad), `Tab` springt zum nächsten
Abschnitt, `C` zeigt das Inhaltsverzeichnis, `F` sucht, `Esc` schließt.
`+` und `-` machen die Schrift größer oder kleiner – hier und im
Einstellungs-Editor; die Suite merkt sich die Größe.

---

## Woher GodPlanets kommt

GodPlanets ist die Fortsetzung von **VPA64** und der **VPA64 Suite** mit der freien Spiele-Engine Godot. Letzte
übernommene Fassung: VPA64 4.1.85. VPA64 wird nicht mehr weiterentwickelt, alles Neue kommt hier.

---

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

Das Neueste zuerst. Ab V1.0.0 zählt GodPlanets eigene Versionen; darunter folgt die Geschichte von VPA64, 4.1.85 bis
4.0.0.

### GodPlanets V1.0.53

- **Antwort an alle:** Ging die letzte Nachricht eines Spielers an alle, geht auch deine Antwort an alle (`Alt+D`, `Enter`, `Enter`).
  Rechts steht `To: ALL players`; `Tab` wechselt zwischen allen und nur diesem Spieler. In `F3` fragt `R` dann `Reply to all players?`.
- **Neue Nachricht an alle:** `A` im Nachrichtenfenster eines Spielers, in `F3` wie bisher `N` und „Universal Message“.
- **Bei planets.nu** geht beides als eine Nachricht an das Public Board, nicht mehr einzeln an jeden Spieler.
- **Allgemeine Tipps:** Torpedos im Feld umtauschen, Treiben ohne Treibstoff, welche Waffen sich lohnen, welcher Frachter, zu zweit durch ein
  Web Mine Field, Eis- und Wüstenplaneten nutzen, die Bauliste bei THost, wie viele Beams einen Carrier aufhalten, Schilde unter 100 %,
  Geld statt voller Torpedoräume, Landen trotz Rob Ship, Ausweg für den Notfall, Ion Storms genau gerechnet, schwer schleppen mit fast
  leerem Tank, die Bauliste bei PHost, Spiele mit PTScore, wer im Kampf links oder rechts steht, Fix Tow
  mit Tabelle, und was bei planets.nu anders ist als bei THost. Alle Quellen sind nummeriert.
- **Rassen:** 43 weitere Tipps, jeder mit Quelle.
- **Welcher Host?** Viele Tipps waren nur für THost gekennzeichnet. Gegen die Hostreihenfolge und die Hilfen von planets.nu und PHost geprüft,
  gelten die meisten auch dort. Ein Hinweis steht nur noch, wo die Regel anders ist oder nicht belegt werden konnte.

### GodPlanets V1.0.52

- **Simulation im echten Zug übernehmen:** Hast du für ein Schiff oder einen Planeten im letzten Zug etwas simuliert, steht es jetzt in Cyan
  unter der Liste rechts: `SIMULATED`, mit Ziel, Warp, Ladung, Auftrag oder Bauten. Das geplante Ziel eines Schiffs ist auf der Karte
  eine Linie in Cyan. `Alt+Y` übernimmt nur dieses Schiff oder diesen Planeten, `Alt+S` weiterhin alles. Übernommenes gilt als
  erledigt; bisher konnte ein zweites Übernehmen auf der Seite `Alt+S` die Ladung doppelt laden.
- **Schiffsnamen verbergen:** `ShipNames` in den Einstellungen von VPA64 (Gruppe Interface): `Clear` = kein Name, `Random` = Zufallsname,
  oder ein eigener Text für alle, bei planets.nu bis 30 Zeichen. So verrät die Meldung einer Explosion nichts. Das gilt nur für Schiffe,
  die noch wie ihr Rumpf heißen; Namen von dir bleiben. In den Listen steht dann der Rumpf. Mit `N` und einem Leerzeichen löschst
  du einen Namen einzeln. Voreinstellung: `Own`, nichts wird geändert.
- **Kampfsimulator, planets.nu:** `Engine bonus` ist dort jetzt immer `OFF`. Bisher rechnete VPA64 mit den 50 % von THost; planets.nu kennt
  diesen Bonus nicht. Schiffe mit teuren Triebwerken waren dadurch viel zu schwer, und Kämpfe endeten oft mit Kapern statt mit Zerstören.
  In THost-Spielen bleibt die Taste `E`; `Enter` oder `Esc` ohne Zahl lässt den Wert jetzt stehen.
- **Rote Fahne für wichtige Meldungen (alle Hosts):** Hat ein Tachyonfeld dein getarntes Schiff gefunden oder ist Rob Ship fehlgeschlagen,
  steht dort eine rote Fahne, auf der Karte und rechts in der Liste mit `decloaked: Loki` oder `ROB FAILED: 90`.
- **Intercept und Tow nur auf sichtbare Schiffe:** Ein Schiff mit `?` ist nur vermutet (`ASSUMED HERE, not in sight`). VPA64 nimmt es nicht mehr
  als Ziel an und sagt warum.
- **Totenkopf für sterbende Kolonisten** jetzt auch in schon gelesenen Zügen.
- **Rassen:** Die Abschnitte mit den Tricks heißen nur noch „Tricks“.
- **Heimatwelten finden, `Umschalt+B` (planets.nu):** Die heiße Heimatwelt der Crystals wird jetzt erkannt. Wurden auf einem passenden Planeten
  mindestens 10.000 fremde Clans gesehen, gilt er als Heimatwelt. In Spielen ab 9 Spielern zählt auch der übliche Abstand zu einer sicheren
  Heimatwelt nebenan (Idee: Gigaschatten).
- **Neue Tipps:** Fabriken wachsen von allein, gesprungen oder geflogen, Knick im Kurs, `lfm` begrenzen, Starbase mit vielen Fighters; bei den
  Rassen je einer für Cyborg und Lizards. Dazu: Starbase verteidigen, welches Mineral knapp wird, Frachter im selben Hostlauf entladen,
  Rob Ship ins Leere laufen lassen, welche Torpedos für Mines, was bei einem frühen Angriff hilft. Außerdem:
  durch den Ion Storm, eroberte Fabriken, zwei Rassen landen zugleich, links oder rechts im Kampf, Recycle oder Colonize,
  zweimal klonen, leere Grenzplaneten. Bei den Rassen 22 weitere, vom ersten
  Kriegsschiff der Federation bis zum Schleppen mit dem Cobol.
- **1st start:** erklärt jetzt auch dein erstes Spiel, vom ersten Zug bis zum ersten Kampf.

### GodPlanets V1.0.51

- **Ein „x“ je Explosion, mit Text:** Explosion und Kampf an einem Ort sind jetzt ein Marker. Unter `Text` steht gleich, was war, z. B.
  `CYGNUS CLASS DESTROYER #107 (Colonial) destroyed by DIPLOMACY CLASS CRUISER #84`. Das gilt für alle Marker aus Nachrichten, auch in
  alten Zügen; `F3` öffnet weiter die ganze Nachricht. Idee: Stefan Reuther (c2ng).
- **Totenkopf für sterbende Kolonisten:** rot = zu heiß, blau = zu kalt, gelb = anderer Grund (z. B. keine Atmosphäre). Bisher sah das aus wie eine
  Explosion. Auch hier steht das Wichtige im Text, z. B. `Too hot, 90 C: 18 clans died, 2262 left`.
- **VCR gleich mit dem Ergebnis:** `VcrResultFirst = On` in den Einstellungen von VPA64 (Gruppe Interface) zeigt sofort das letzte Bild des
  Kampfes. Die Leertaste spielt ihn ab, jede andere Taste geht zurück. Ohne die Einstellung bleibt alles wie bisher.
- **Planetenfenster aufgeräumt:** `K` steht jetzt bei `Supplies`, die Summe aus Funds und Supplies in Klammern hinter `Funds`. Die Zeile
  `MC + Sup` entfällt. Ist die Spalte `F'cast` an (`Shift+F`) und die Zahl zu lang, steht die Summe in der freien Zeile unter `Income`.
- **Tipps und Tricks erweitert:** Heimatplanet besteuern, welcher Planet die Clans bekommt, Tricks mit Cloak, ein Kapitel über Spiele mit
  Victory Score, drei neue Tricks für die Birds.
- **Vermutete Minenfelder nur noch im Zug der Meldung:** Die gestrichelten Kreise älterer Züge (`mines? 17+ ly T29`) sind weg, sie sahen aus
  wie echte Felder. Auch quer über ein bekanntes Feld wird keiner mehr gezeichnet, dort bleibt nur die rote Strecke.
- **Rob Ship am eigenen Schiff:** Unter `Enemy` steht, was der Räuber in diesem Zug geholt hat, z. B. `Robbed 155: 230 Ne, 40 cargo`
  (grün). Jedes Opfer hat eine Zeile; leere Opfer, die der
  Host mit 0 KT meldet, zählen nicht. Ging es schief (bei planets.nu in 1 % der Fälle), steht dort `ROB FAILED: took nothing` (rot),
  oder `ROB FAILED at one ship`, wenn der Räuber an einem anderen Schiff Erfolg hatte. Am fremden Schiff, das deshalb
  nicht beraubt wurde, steht `NOT ROBBED: ship 90 failed`.
- **Absturz beim Start behoben (planets.nu):** In einem Spiel mit Aufgaben und Zwischenszenen hat ein Planet die Nummer 0. VPA64 brach
  damit sofort ab. Jetzt startet es, auch mit schon geholten Zügen. Dieser eine Planet fehlt in VPA64; Name und Ort stehen beim Holen des
  Zugs im Protokoll.

### GodPlanets V1.0.50

- **Rassen: Tipps und Vergleich** (Suite, **Hilfen**): 26 weitere Anleitungen ausgewertet, vor allem zu Federation, Birds, Privateers und
  Cyborg. Neu sind zum Beispiel der Falcon als Minenräumer, eine Firecloud kapern und klonen, die Reihenfolge der Beute bei Rob Ship und
  der Schlepper, der den Chunnel sperrt. Die Matrix hat mehr eigene Einschätzungen, und wo sich die Autoren widersprechen, steht es dabei.
  Neu ist bei acht Rassen der Abschnitt **Tricks**: Ideen mit Quelle. Jetzt 86 Quellen.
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

### GodPlanets V1.0.47

- **`Shift+J`: ein Plan für alle Trade Stations (planets.nu).** VPA64 rechnet jetzt alle Stationen zusammen: Zuerst bekommt jede
  Anschluss an die Galactic Trade Station, dann zählt das Geld der Basen. Kein Schleppen über 8 Züge. Deine gesetzten Ziele bleiben,
  wenn sie passen.
  - Nichts gewählt: Rechts steht, welche Station wohin muss und wie viele Züge das dauert.
  - Station oder Schlepper gewählt: Rechts unten stehen Basen, nächste Station, Weg zur GTS (mit den fehlenden Lj) und Züge.
  - **`j`** setzt den gewählten Schlepper nach Plan, **`Alt+J` alle auf einmal**.
  - Farben: Grün arbeitet, Gelb ist der Plan, Rot fehlt, Grau ist dein eigenes Ziel. `+1 TS` in Rot: Dort fehlt eine Station.
  - Die Kreise mit 100 Lj zeigen die abgedeckte Fläche. Der Kreis mit 200 Lj erscheint nur um die gewählte Station.
- Diese Übersicht ersetzt die Plätze 1 bis 3 aus V1.0.46.

### GodPlanets V1.0.46

- **Wohin mit der Trade Station? (planets.nu):** Wähle bei `Shift+J` die Station oder ihren Schlepper. VPA64 zeigt auf der Karte die besten
  Plätze (bis zu drei, der gelbe zuerst) und rechts unten die neuen Basen, ihre MC, den Abstand zum Netz und die Züge mit Warp 3.
  **`j` setzt den Wegpunkt des Schleppers**, noch einmal `j` den nächsten Platz. In der grün gepunkteten Fläche erreicht die
  Station dieselben Basen wie am ersten Platz. Ziele anderer Stationen zählen schon mit.
- **Stationen wie Planeten durchgehen (planets.nu):** `j` springt zur ersten Station, die Pfeiltasten (auch `,` und `.`) gehen von
  dort nur durch die Stationen. Beim Durchgehen der Schiffe werden sie übersprungen.
- **Klarere Hinweise:** Station `OK: 7 bases`, `7 bases, no GTS` oder `OFF: at a planet`, `on tow`, `set warp 0`, `damaged`.
  Schlepper `Goal: 7 bases, OK`, `Goal: 7, no link`, `Goal: on a planet`.
- **Behoben:** Bei `Shift+J` verschwand die Schiffsanzeige rechts, sobald sich das Netz änderte.

### GodPlanets V1.0.45

- **Unter 40 keine Steuer (alle Hosts):** Alt+R besteuert Natives und Kolonisten bei Unruhen (unter 40) nie mehr und schlägt
  keinen Satz vor, der unter 40 führt. Auch ein mit `K` fest gesetzter Satz pausiert, bis die Zufriedenheit wieder 40 ist. Die
  kleinste einstellbare Grenze ist 40. Alt+S setzt solche Steuern beim Übernehmen auf 0.
- **Häufige Fehler (alle Hosts):** `P-RiotTax` zeigt eigene Planeten, die trotz Unruhen besteuert werden.
- **Hive der Horwasp (planets.nu):** Sein Einfluss auf die Zufriedenheit im Umkreis von 100 Lj steckt jetzt in jeder Vorschau.

### GodPlanets V1.0.44

- **Fehler aus V1.0.43 behoben (planets.nu):** VPA64 startete nicht („Neither VPA database nor game data files found“), wenn
  dein Platz im Spiel eine andere Nummer hat als deine Rasse. Die Suite stellt falsch gespeicherte Nummern selbst richtig.
- **„Fertig“ (planets.nu):** In solchen Spielen gilt jetzt deine eigene Meldung und nicht die eines Mitspielers.

### GodPlanets V1.0.43

- **Netz der Trade Stations, `Shift+J` (planets.nu):** Der Schalter erscheint, sobald du eine Trade Station hast.
  - Grün gestrichelt: 100 Lj um eine Station, Starbases darin können Geld senden und empfangen.
  - Türkis gestrichelt: 200 Lj, eine weitere Station darin hat Anschluss. Überlappende Kreise sind zusammengefasst.
  - Linien verbinden Stationen, die sich erreichen, und jede Starbase mit ihrer Station. Doppelter Rahmen: Galactic Trade Station.
  - Gelb: Station ohne Weg zur Galactic Trade Station. Grau: Station, die nicht arbeitet, oder das Ziel, zu dem sie geschleppt wird. Roter
    Kreis: eigene Starbase ohne Netz.
- **Hinweis am Schiff (planets.nu):** Eine Trade Station meldet z. B. `NET: 7 bases`, `NET: at planet`, `NET: needs warp 0` oder
  `NET: no GTS link`. Der Schlepper meldet, was am Ziel gilt (`NET goal: 7 bases`), und warnt bei mehr als Warp 3.
- **Send / Receive Megacredits (planets.nu):** Die Vorschau rechnet jetzt über mehrere verbundene Stationen, auch im Home Sector.
- **Neues Spiel (planets.nu):** Die Spielernummer wird nicht mehr abgefragt, sie kommt mit dem ersten geholten Zug.

### GodPlanets V1.0.42

- **Spiele ohne Warpwells (alle Hosts):** `Shift+G` ist aus, das `G` oben grau. Zielt ein Schiff mit mehr als Warp 1 knapp
  neben einen Planeten, warnt es in Rot, z. B. `NO WELL: P56, 2ly`: Es wird nicht hineingezogen. In Common Mistakes steht
  `S-NoWell`.
- **„4 · Zug fertig melden“ (planets.nu):** Der Knopf ist grau, solange der Zug nicht gespielt wurde. Ein Klick warnt dann und
  fragt nach, bevor etwas gemeldet wird.
- **Rand der Nebel (planets.nu):** Eine gestrichelte Linie zeigt auf der Karte, wo ein Nebel anfängt und endet. Überlappende
  Nebel sind zu einer Wolke zusammengefasst. `Shift+K` blendet sie mit den anderen Himmelsobjekten aus.
- **Cobol im Nebel (planets.nu):** Endet der Flug in einem Nebel, sammelt der Ramscoop nichts. Die Vorschau rechnet das jetzt
  so.

### GodPlanets V1.0.41

- **Im Browser (Testfassung, Proof of Concept):** eigenes Paket `GodPlanets-1.0.41-Web-POC.zip`. Bei planets.nu anmelden,
  Spiel wählen, mit VPA64 spielen, Zug senden; mit Import und Export für unterwegs, auch für THost und PHost. Startet unter
  Windows mit `start.bat`, unter Linux mit `start.sh`, oder liegt auf einem Webserver. Näheres in `LIESMICH.txt` im Paket.
- **Enttarnt (alle Hosts):** Hat ein Tachyonfeld dein getarntes Schiff in diesem Zug gefunden, steht am Schiff unter
  `Enemy` in Gelb `Decloaked by Loki`.
- **Minenräumer ohne Treibstoff (alle Hosts):** Er sucht keine Minen. Alte Felder in seiner Nähe bleiben deshalb auf der
  Karte. Bisher löschte VPA64 sie, weil kein Bericht kam. Vorlage: Pablo (promano), VPA-Linux.
- **Minen gegen Minen (PHost):** Was an einem anderen Feld explodiert, wird vom Feld abgezogen. Bisher blieben zerstörte
  Felder in voller Größe stehen. Vorlage: Pablo (promano), VPA-Linux.

### GodPlanets V1.0.40

- **Alt+R, Tasten:** `Enter` geht zum Planeten auf der Karte, `S` speichert und übernimmt. Was du am Planeten änderst, bleibt
  bei der Rückkehr mit `Alt+R` erhalten.
- **Alt+R, Seiten mit Buchstaben:** `P`, `N`, `C`, `B` und `o` statt 1 bis 5, der Buchstabe ist hell. Die Ziffern gehen weiter.
- **F1 in Alt+R:** Jede Seite hat ihre eigene Hilfe mit allen Tasten, allen Regeln und der Logik dahinter. Unten geht es mit
  `P`, `N`, `C`, `B` und `o` zu den anderen Seiten, mit `K` zum Fenster eines Planeten.
- **Zurück auf automatisch:** Auf einem Planeten mit `h` steht in der Tastenzeile `Space automatic`. Danach `S`.

### GodPlanets V1.0.39

- **Alt+R, Steuermethode je Planet:** Die neue Spalte `Way` zeigt `growth+`, `growth`, `max MC` oder `MC now`, am Planeten
  steht es hinter `Natives`. Grau oder weiß ist automatisch, gelb ist von dir festgelegt und bleibt so.
- **Ein Fenster für alles, `K`:** In `Alt+R` und am Planeten öffnet `K` dasselbe Fenster mit Gebäuden, Steuern und
  Steuermethode. `G` entfällt, `T` (weitere Steuerregeln) ist jetzt in diesem Fenster.
- **growth+** besteuert schon in dem Zug, in dem die Zufriedenheit 100 erreichen würde. Bisher wartete es, bis sie darüber
  ginge. Fehlen Clans zum Eintreiben, sagt der Kasten, wie viele du schicken solltest.
- **Automatisch `max MC`** nur, wo Wachsen sich nicht lohnt: Wüste und Arktis, Regierung unter 80 %, unter 1000K Natives oder
  kein Wachstum mehr. Die Grenzen stehen auf Seite 2.
- **Darstellung:** Nach `Alt+R` oder `Alt+S` und `Esc` ist der Planet oder das Schiff rechts wieder ganz zu sehen.
- **KI-Prüfung:** Die eingelesene Antwort kommt aus dem Download-Ordner in den Papierkorb, sobald sie im Spiel liegt.

### GodPlanets V1.0.38

- **KI-Prüfung (Suite, neuer Knopf):** gibt deinen Zug als Text an eine KI deiner Wahl und nimmt ihre Analyse an, siehe
  „KI-Prüfung in der Suite“. Ein Token ist nicht nötig, du nutzt den Chat der KI.
- **Steuern und Raten (planets.nu):** VPA64 beachtet, welche Vorteile deiner Rasse im Spiel abgeschaltet sind. Ohne
  „200% Taxing“ zahlt der Host auch der Federation nur den einfachen Satz; bisher zeigte VPA64 das Doppelte. Ebenso bei
  Mining, Bodenkampf, freien Fighters, Mine Laying und Quantum Torpedos.
- **Start:** Eine Nachricht, die zu keiner Regel passt, hält VPA64 nicht mehr mit „Bad line number“ an. Betroffen war der
  Sensor Sweep an einem Wormhole.

### GodPlanets V1.0.37

- **Prüfseite, `Alt+S`, oben:** „execute last simulation T…“ zeigt nur noch geplante Befehle, die sich jetzt ausführen lassen.
  Der Befehl steht vorn, dahinter in Klammern, was anders kam.
- **Prüfseite, ganz unten (neu):** Der letzte Zug wird mit deinen Befehlen nachgerechnet und mit dem verglichen, was der Host
  geschickt hat. In Spalten stehen nur die Unterschiede, Plus grün, Minus rot, ein oder zwei Einheiten dunkel. Ein Planet zählt
  zusammen mit deinen Schiffen dort, Umladen und Bauen fallen also nicht auf. Dazu kommen Minenfelder, Ionenstürme und
  fremde Schiffe, die von ihrem Kurs abgewichen sind. Das hilft auch, Fehler der Simulation zu finden.
- **Wachstum der Natives:** Über 66.000 Clans wachsen sie nur halb so schnell. Simulation und Vorschau rechneten bei planets.nu
  und THost doppelt so viel; der neue Vergleich hat es gezeigt.

### GodPlanets V1.0.36

- **Prüfseite, `Alt+S`:** neu geordnet in drei Abschnitte: Abweichungen vom Plan der Simulation, Vorschläge einer KI,
  Änderungen seit dem letzten Zug. In jedem stehen erst die Schiffe, dann die Planeten, nach Nummer. Hinter Zeilen mit `[x]`
  steht, was geplant war. Die Seite nutzt die ganze Breite.
- **Prüfseite, Neubau:** Ein in der Simulation gebautes Schiff wird dem echten zugeordnet. Bisher stand es als `lost` da.
- **Zuganalyse einer KI:** VPA64 liest sie aus einer Datei und zeigt sie als Marker, Notizen und Vorschläge, siehe
  „Zuganalyse einer KI in VPA64“.
- **Simulation, Mine Sweep:** Eigene Schiffe räumen jetzt auch in der Simulation, in der Campaign auch Starbases mit diesem
  Auftrag. Fremde Felder zerfallen nur noch einmal je Zug, und `Alt+E` findet sie auch in simulierten Zügen.
- **Karte:** Ebenen wie Ionenstürme (`Umschalt+I`) verschwinden beim Ausschalten ganz.
- **Hinweis am Schiff** (z. B. `CLOAK + enemy: fights`): Er steht unter `Enemy` und wird nicht mehr abgeschnitten. Ohne
  Enemy verschwindet er sofort.
- **Notizen, breites Bild:** Der Text steht wieder im Rahmen.
- **Hilfen:** eigene `.md`- und `.txt`-Dateien öffnen in der Suite, andere Ziele sind gekennzeichnet. Links in Anleitungen, die
  in den Browser führen, tragen „(Web)“.
- **Tipps und Tricks:** neu gefasst. Ohne Zeichen gilt ein Tipp für alle Hosts. Neu sind Debris Disks und Planetoiden.
  Berichtigt: Mines werden vor der Bewegung gelegt und geräumt.

### GodPlanets V1.0.35

- **Tipps und Tricks** (Suite, **Hilfen**): neu geordnet nach allgemein, Planeten, Basen, Schiffen, Kampf, Minen, Codes,
  Aufklären, Diplomatie und allen zwölf Rassen. Über 80 Tipps sind neu. Ein Menü oben springt zum Thema.
- **Friendly Codes** (Suite, **Hilfen**): alle Codes mit Erklärung, getrennt nach allgemein, planets.nu, PHost, THost und
  Rassen, mit demselben Menü.
- **Minen (planets.nu):** Am eigenen Schiff steht `Mines`: wie viele Lichtjahre dieser Zug durch fremde Felder führt und
  wie wahrscheinlich ein Treffer ist, rot, wenn er tödlich wäre. Beim Messen mit der Leertaste steht die Chance je Warp
  daneben. Getarnt gerechnet wird mit 1 % je Lichtjahr, wie in echten Spielen gemessen.
- **Minen legen und räumen (planets.nu):** Die Vorschau vergrößert nur noch das Feld, dessen Mitte am nächsten liegt, sonst
  entsteht ein neues. Räumen reicht bis unter 6 Lichtjahre vom Rand. Mit einem Command Ship (Campaign) wird am neuen Ort
  gelegt und geräumt.
- **Schiff verschenken (planets.nu):** Hinter `gsX` steht der Name des Spielers, auch in der Auswahl mit `?`. Ein Hinweis
  erinnert daran, dass der Empfänger einen Clan an Bord braucht.
- **Häufige Fehler, `Umschalt+F11`:** neu sind Pillage Planet oder Rebel Ground Attack auf eigene und verbündete Planeten, Schleppen
  eines leeren fremden Schiffs zu einem Planeten mit `NUK`, Rob Ship im Protofield, Cloak mit Primary Enemy und Klonen beim
  Schiffslimit des Spiels. Einzeln abschaltbar, die meisten stehen auch am Schiff.
- **Wer kennt wen** (Spielerprofil, `W`): Feld wählen, `Enter` zeigt die gemeinsamen Spiele des Paars, `T` holt die Züge,
  in denen beide zugleich dabei waren. Wer das Spiel verlassen hat, steht jetzt auch dabei. Die Spielerprofile dafür
  einmal neu holen. Vorbild: Player Affinity Tool von derblondehans und Whisperer.
- **Alt+R:** Fabriken und Minen lassen sich im Verhältnis bauen, zum Beispiel 2 zu 1. Das letzte Steuerprozent entfällt,
  wenn zu wenige Clans es eintreiben können. Ideen aus Economy Management von Leonce.
- **Schiffsliste „Battle Order“ (planets.nu):** folgt jetzt genau der Regel des Hosts, auch Priority Intercept und Horwasp.
- **Dark Sense (Empire):** zeigt am Planeten den Unterschied zum letzten Bericht.
- **Glory Device (Fury):** Die Planetenvorschau rechnet die Explosion jetzt mit, auch an Verteidigungsposten und Amorphous.
  Bisher fehlte sie ganz.
- **Kampfsimulator (planets.nu):** ein Hangar mehr je Heimatwelt für Schiffe mit Emork's Spirit Bonus.
- **Enhanced Recycle (Campaign):** Rückgabe der Bauaufträge so, wie Spieler sie gemessen haben.
- **Karten mit Umlauf (planets.nu):** Heimatwelten werden über den Kartenrand richtig gesucht. Ist die Karte nicht
  quadratisch, sagt die Suite beim Laden, dass VPA64 den Umlauf abschaltet.

### GodPlanets V1.0.34

- **Fluchtpunkte, `Alt+E` (THost, planets.nu):** alles in einer Ansicht, immer mit Warp 9. **Grün:** noch in diesem Zug
  in den Warpwell eines Planeten, den der Verfolger knapp nicht erreicht. **Rot:** Doppelsprung, erst zum Punkt, im
  nächsten Zug zum Planeten; der zweite Sprung ist bei planets.nu höchstens 81,5 Lichtjahre weit, sein Ziel steht unten.
  **Gelb:** die übrigen. `NO FUEL` warnt, wenn der Treibstoff nicht reicht. `Umschalt+Alt+E` entfällt.
- **Zoomen und Verschieben** gehen in `Alt+E` (auch bei den Räumpunkten) wie auf der Karte: Mausrad am Zeiger, rechte
  Maustaste und Kartenrand, `Strg`+Pfeile.
- **Zugende bei weiten Wegpunkten (planets.nu):** war manchmal um 1 Lichtjahr falsch vorhergesagt.
- **Verbündete und Gegner:** Die Farben der Rassen stehen jetzt auf `AUTO` und richten sich nach dem Bündnis.
  planets.nu: beide Seiten ab „Safe Passage“. PHost: beide Seiten „Ship“ oder „Combat“. THost: ab `ffX`, bis `eeX`.
  Von Hand geht es in der Suite unter den Einstellungen von VPA, „Verbündete und Gegner (Farben)“.

### GodPlanets V1.0.33

- **Warpkreis, `Shift+W` (planets.nu):** zeigt jetzt die echte Reichweite eines Zuges, bei Warp 9 also 81,5 statt
  81,9 Lichtjahre.
- **`Shift+Y`:** Zu jedem gewählten Mineral zeigt ein durchgezogener Kreis, was im Kern liegt, in derselben Farbe und
  demselben Maßstab. Gestrichelt ist wie bisher die Oberfläche. „Minerals in Core“ schaltet die Kernkreise ab.
- **Neu übernommene Planeten:** Hat der Planet noch den Code, mit dem er kam, ist das F von „FCode“ gelb. `R` würfelt
  einen neuen, `F` nimmt deinen eigenen.
- **Alt+R:** würfelt den ersten Code neu übernommener Planeten immer, auch wenn er nur aus Ziffern besteht. Planeten von
  Hand und besondere Codes bleiben.
- **Alt+R, Vorgaben für neue Spiele:** Zufriedenheit an der Wachstumsgrenze 70 statt 40, erster Ausbau bis 16
  Verteidigungsposten statt 15.

### GodPlanets V1.0.32

- **Planet übernehmen in der Simulation (alle Hosts):** Lädt ein Schiff Clans auf einem fremden oder freien Planeten ab,
  gehört er dir im simulierten nächsten Zug, wenn es gelingt. Gerechnet wird der Bodenkampf mit Rasse,
  Verteidigungsposten und Verlusten.
- **Gelingt die Übernahme?** Hinter „Unload to N“ steht das Ergebnis: `new colony`, `TAKEN, 30 left`, `FAILS, need 41`,
  bei unbekannten Posten `need 21-86`. „Common Mistakes“ warnt mit `S-NoTake`.
- **Alt+R, Steuern:** `growth+` besteuert schon in dem Zug, in dem die Zufriedenheit über 100 ginge, `growth` erst bei
  100. Sind Eingeborene oder Kolonisten zu unzufrieden zum Wachsen, gilt `max money`. Vorgabe für wachsende Eingeborene
  in neuen Spielen: 70 statt 40.
- **Schiffsnamen (planets.nu):** `N` nimmt bis zu 30 Buchstaben, der ganze Name geht in die Zugdatei.
- **Schaden im Ionensturm (planets.nu):** Hinter „ION DRAG“ und „INTO ION STORM“ steht `dmg 29%`, `no dmg` oder `LOST`,
  gerechnet aus Spannung, Masse, Antrieb, Treibstoff und Erfahrung. „Common Mistakes“ zeigt `S-IonDmg` mit Schaden und
  Mannschaftsverlust. Formel: Stefan Reuther; Anregung: Maberi.
- **Heimatwelten finden, `Shift+B` (planets.nu):** erkennt deutlich mehr Heimatwelten. Auch Karten mit einer
  Heimatwelt in der Mitte und Karten ohne Rand werden beachtet; sind sie zufällig verteilt, steht das da. Anregung:
  Meteor's Homeworlds.
- **Darstellung:** Der gelbe Rest unten rechts nach dem Startbild ist weg.

### GodPlanets V1.0.31

- **Rebellen:** Träger mit Tritanium, Molybdän und Vorräten an Bord bauen Jäger auch ohne Auftrag. Vorschau, Masse und
  Treibstoff rechnen das jetzt, bei jedem Host. Bei PHost zählt `AllowBuildFighters`.
- **Neutronen-Sternhaufen (planets.nu):** Schiffe und Basen an der eigenen Kolonie in der Strahlung haben im
  Kampfsimulator 150 % Schild. Die Basis zeigt „neutrino -1PP“, das Schiff „up to 30% farther“. Die Reichweite selbst
  wird noch nicht gerechnet, planets.nu nennt keine Formel.
- **Strecke durch Minen (THost, PHost):** Meldet der Host, wie viele Lichtjahre ein Schiff durch Minen geflogen ist, ist
  dieser Teil seines letzten Wegs dick und rot, auch wenn ein Ionensturm das Feld verdeckt. `Alt+M` zählt vom anderen
  Ende. Idee: At0mix, Vorlage: Pablo (promano), VPA-Linux.
- **PHost, Missionen 24 und 32:** Die Vorschau lädt vom befreundeten Planeten und baut Torpedos (24) oder Jäger (32).
- **PHost, Erfahrung:** Chunnel zählt, Training auch bei gleichem Friendly Code von Schiff und Planet.
- **Minenfelder unter einem Ionensturm (THost, PHost)** werden nicht mehr vergessen.
- **Alchemie (THost, PHost):** Codes, die der Host nicht kennt, rechnen wie ohne Code.
- **Zug neu einlesen (`/M`):** Die Spur der Ionenstürme bleibt.

### GodPlanets V1.0.30

- **Schiffe, die vermutlich da sind (planets.nu):** Fremde Schiffe an Planeten sieht man nicht. Gewinnt eines dort in
  diesem Zug einen Kampf, steht es jetzt mit gelbem `?` in der Liste, mit Waffen, Schaden und Besatzung nach dem letzten
  Kampf und dem Hinweis „ASSUMED HERE“. Sichtbare Schiffe, die gekämpft haben, bekommen Waffen und Zustand ebenfalls
  aus dem Kampf.
- **Minenfelder am Nebel (planets.nu):** Sie zerfallen dreimal so schnell. Vorschau und Simulation rechnen das jetzt,
  am Feld steht „Nebula: 3x“.
- **Schwarzes Loch (planets.nu):** Minenfelder und Ionenstürme in der Nähe zeigen, dass sie dorthin treiben können. Wie
  weit, sagt planets.nu nicht, deshalb wird nichts gerechnet.
- **Campaign-Spiele:** Mit Advanced Cloning geht der Klon vor dem normalen Bau, `S-NoCln_S` entfällt dort. Enhanced
  Recycle: Die Basis zeigt die Prioritätspunkte für das verwertete Schiff. `S-RobFull` warnt, wenn geraubte Jäger keinen
  Platz haben.
- **Abgeschnittene Schrift** in der Schiffsliste und in der Liste der Schiffe des nächsten Zugs behoben.
- **Exportieren** nimmt bei Spielen mit THost und PHost die gemeinsamen Dateien (`PLANET.NM`, `HULLSPEC.DAT` ...) mit.
  Die Stammdaten aus V1.0.29 sind nicht mehr dabei: c2nu und das Auspacken legen sie an.

### GodPlanets V1.0.29

- **Spiele weitergeben:** **Exportieren** macht aus einem Spiel eine ZIP-Datei, **Importieren** legt es woanders wieder
  an. Anmeldung und Zugangsschlüssel gehen nie mit, die Registrierung nur auf Wunsch.
- **Stammdaten:** `PLANET.NM`, `RACE.NM`, `STORM.NM`, `XYPLAN.DAT` und die Listen der Schiffe und Waffen von VGA
  Planets 3 sind jetzt dabei. Ein Spiel mit THost oder PHost läuft damit auch ohne altes VGA-Planets-Verzeichnis.
  Eigene Dateien bleiben.
- **Anmelden:** „Passwort anzeigen“, und wenn es nicht klappt, sagt ein Fenster warum. **Zug holen** ohne Zugang öffnet
  gleich die Anmeldung.

### GodPlanets V1.0.28

- **planets.nu, Hochladen:** Es geht nur noch das Geänderte zum Server, in kleinen Paketen wie im Browser. Bisher ging
  der ganze Zug in einem Block; bei einem großen Spiel antwortete der Server darauf nicht mehr. Bricht es ab, macht
  **3 · Hochladen** dort weiter. Das Programm wartet je Paket bis zu 2 Minuten, und der Bericht nennt, was gerade
  gesendet wird.
- **Tipps und Tricks:** 19 neue Tipps zu Wirtschaft, Verstecken, Friendly Codes, Netzen und Gegnern.

### GodPlanets V1.0.27

- **Minensimulation (`Umschalt+F10`):** Absturz mit „Error 207“ behoben. Er kam, wenn ein Minenfeld beim Legen ganz
  explodiert und in einem fremden Feld liegt, bei allen Hosts.
- **planets.nu, Basis:** Alle Techstufen lassen sich ausbauen. Bisher war ohne registrierte `PLANETS.EXE` oder `REG.KEY`
  bei 6 Schluss.
- **Ziel auf einem Planeten:** `Strg+Enter` und Doppelklick legen den Wegpunkt wieder an den Rand des
  Schwerkraftbereichs (seit V1.0.18 ging es immer in die Mitte). Das gilt, wenn `G` an ist oder `AutoUseGravity` in den
  VPA64-Einstellungen. Noch einmal auf denselben Planeten gesetzt, fliegt das Schiff genau auf den Planeten; mit Warp 1
  gleich. Schon gesetzte Ziele bleiben.
- **THost und PHost, Registrierung:** Eine gültige `fizz.bin` im Spielordner zählt jetzt und wird nicht mehr
  überschrieben. Vorrang haben `REG.KEY`, dann `PLANETS.EXE`.
- **Rechner (`Alt+C`):** Die Preise der Torpedos stehen untereinander.

### GodPlanets V1.0.26

- Codeliste (`?` im Codefeld): Die mitgelieferte `FCODES.TXT` hat jetzt denselben Stand wie das Programm. Mit V1.0.25
  fehlten dort `mda` und `EDF`, und `con` und `LFM` erschienen noch bei planets.nu.

### GodPlanets V1.0.25

**Ionensturm**

- **Drift erst ab 150 MeV:** Bisher zählte ein wachsender Sturm schon ab 143 MeV als ziehend. Er zieht aber nur, wenn er
  150 wirklich erreicht; Schiffe, die dagegen angeflogen sind, standen danach im freien Raum. Jetzt wird nur ab 150 MeV
  gerechnet und gewarnt. Bei 140 bis 149 MeV und wachsend steht gelb „ION 147 MeV, may drag“ und `S-MayDrag`.
- **`Alt+I`:** Die Fluglinie beginnt dort, wo die Drift endet, „Dest“ und „ETA“ zeigen das echte Ziel. Der Warp bleibt.
  Kommt das Schiff nicht an, steht rot „ION AIMED, NO WARP“, „NO FUEL“ oder „2 TURNS“. Ein neuer Wegpunkt hebt den
  Ausgleich auf. Den Text am oberen Rand gibt es nicht mehr.
- **`Alt+E`:** Räumpunkte und Fluchtpunkte rechnen die Drift ein; ein gesetzter Punkt ist schon ausgeglichen.
- Beim Räumen zählt die Lage nach der Drift (planets.nu und THost) oder davor (PHost), auch in der Minensimulation.

**Sonst**

- **`F12`:** zeigt nur noch die Freundcodes, die der Host des Spiels kennt, jetzt auch für planets.nu. Am Schiff öffnet
  sich die Seite für Schiffe, am Planeten die für Planeten; `F12` blättert weiter.
- Codeliste (`?` im Codefeld): `mda` und `EDF` für planets.nu neu; `con` und `LFM` erscheinen dort nicht mehr.
- PHost, Minensimulation: Der Zerfall wurde beim Zeichnen ein zweites Mal abgezogen.
- Suite: beendete Spiele stehen grau in der Liste.

### GodPlanets V1.0.24

**Minen räumen, `Alt+E` und Minensimulation (`Umschalt+F10`)**

- **Reichweite berichtigt:** V1.0.23 ließ Schiffe noch mitrechnen, die knapp zu weit weg standen; `Alt+E` konnte dadurch
  Punkte mitten im Feld anbieten. Jetzt gilt die Regel des Hosts: planets.nu unter 5 Lj vom Rand (Netze unter 1), THost
  und PHost der Wert aus der Einstellung des Spiels (ohne Angabe 5 und 0, bei PHost 10 und 5).
- Die Minensimulation nennt unter jedem Feld, das du oder andere räumen, die übrigen Einheiten und die Schiffe in ihrer
  Reihenfolge, zum Beispiel „1443 units: S12“. „storm“ heißt: Ein Ionensturm über der Feldmitte verhindert das Räumen.
- Ionensturm über dem Feld jetzt nach Host: planets.nu und THost sperren die Strahlen, Jäger der Colonies räumen weiter.
  Bei PHost zählt das nur mit `IonStormsHideMines` und wenn der Sturm größer ist als das Feld.
- planets.nu: Träger der Colonies räumen in der Simulation auch ohne Strahlenwaffen.

**Alle Hosts**

- **Super Refit und Warp:** Der Umbau kommt vor dem Flug. Kostet der eingestellte Warp Züge, obwohl der Antrieb nach dem
  Umbau schneller ist, steht im Schiffsschirm „refit: W9“ und in den häufigen Fehlern `S-RefitWp`.
- **`F12`:** Hilfe zu den Freundcodes von THost und PHost auf drei Seiten; `F12` blättert weiter. Erster Entwurf nach
  VPA-Linux von Pablo Romano Gómez. Für planets.nu bleibt die Liste mit `?` im Codefeld.
- **Plündern:** Die Vorschau zählt Geld und Vorräte, die schon an Bord sind, nicht mehr doppelt, und rundet die Verluste
  richtig. Tote Eingeborene wurden aus den Kolonisten berechnet.
- PHost: Ein Rebel Ground Attack hebt die Zufriedenheit der Eingeborenen um 40 (sonst 30). Ionenstürme mit 0 MeV
  werden nicht mehr eingelesen.

### GodPlanets V1.0.23

- **`Alt+E`, Minen räumen:** geht jetzt bei allen Hosts (THost, PHost, planets.nu). Die Reichweiten kommen aus der
  Einstellung des Spiels, bei PHost zählt der Zerfall vor dem Räumen, bei den anderen danach.
- **Eigenes Räumen zählt mit:** Schiffe mit Auftrag Mine Sweep räumen, bevor sich etwas bewegt. Die Punkte liegen jetzt
  um das Feld, das danach noch da ist. Der weiß gestrichelte Kreis zeigt es, rechts steht zum Beispiel
  „M3: R68 > R30, swept by S12 S56 (5.4 ly)“. Es zählt nur, wer das Feld wirklich erreicht: Die Schiffe räumen nach ihrer Nummer, und
  jedes macht das Feld kleiner, genau wie in der Minensimulation. Eine Entfernung in Klammern heißt: Das Schiff steht
  gerade noch in Reichweite, dort lieber etwas Abstand lassen. Ab dem zweiten Zug zählen nur Schiffe, die stehen bleiben.
- Ist das Feld nach diesem Zug weg, sagt `Alt+E` das. Die rote Warnung „the ship stands in …“ kommt nur noch, wenn das
  Schiff auch nach dem Räumen noch im Feld steht.
- Liegt die Feldmitte in einem Ionensturm, räumen Strahlen dort nicht; auch das ist eingerechnet.

### GodPlanets V1.0.22

**Für alle Hosts**

- **Alt+R, Steuern:** neuer Weg `growth+`, `growth` rechnet jetzt wie Randmax: 0 %, bis die Zufriedenheit im nächsten Zug
  100 erreichen würde, dann einmal so hoch, dass sie auf 70 fällt. `growth+` geht dabei etwas tiefer, so weit, wie sie in
  einem Zug wieder steigt, nie unter 40. Wächst nichts mehr, gilt von selbst `max money`. `growth+` ist die Vorgabe in
  neuen Spielen; laufende Spiele und deine mit `D` gespeicherte Vorgabe bleiben.
- **Alt+R, Regeln je Planet:** Taste `T` öffnet Steuerweg, Zufriedenheit und höchste Steuer nur für diesen Planeten,
  getrennt für Natives und Kolonisten. Solche Planeten haben einen gelben Stern, `R` setzt alles zurück. `randmax.ini`:
  `n40`, `c70`, `t`, `a`, `ntn`, `ntc` je Planet werden übernommen.
- **Rechner (Alt+C):** hinter jedem Torpedo steht der Preis. Bei planets.nu mit Quantum als elfte Zeile.
- **Terraforming:** die Vorschau rechnet die Temperatur, die Schiffe im Orbit ändern (fehlte bisher).
- **Bauschirm:** beim Wechsel von den Rohren zu Rümpfen, Antrieben oder Strahlen bleibt nichts mehr stehen.

**Nur planets.nu**

- **Sondercodes** wirken in jeder Schreibweise (`Hyp`, `mKt`, `Dmp`). Zum Vermeiden von Kampf zählt sie weiter genau.
- **Code `dmp`:** Rümpfe bleiben im Lager, die Teile bringen ihr ganzes Mineral. Torpedos nur, wenn das Spiel es so
  einstellt.
- **Torpedonamen:** ganze Namen im Lager („Heavy Proton+“, „Quantum“), sonst `LProton`, `HProton`, `Quantum`.
- **Hisssss:** die Höchstzahl des Spiels je Planet und „nur eigene Rümpfe“ gelten überall.
- **Federation, Super Refit:** Warnung an der Basis und in Common Mistakes, wenn Teile durch `dmp` oder einen Neubau
  weggehen, die ein Schiff noch braucht, und wenn ein Satz unvollständig ist.
- **Common Mistakes, neu:** mehrere `mf?`-Codes, bedrohte Heimatwelt mit drohenden Aufständen, Abfangen neben einer
  Moscow, Räumen bei Sturm über der Feldmitte. Erklärung: `Umschalt+F11` in der Hilfe, dann `N`.
- **Räumen im Sturm:** liegt die Mitte des Minenfelds im Sturm, räumen Strahlen nicht, Jäger der Colonies schon.
- **Chunnel:** kein Mindestabstand und Start aus der Fahrt, wo das Spiel es erlaubt; Hives bleiben zurück, wenn das Spiel
  sie sperrt.
- **Covert Data Link:** Zug und Chance stehen nur noch bei Codes, die dein eigener Super Spy geholt hat.
- **Spielerauskunft:** Taste `W` zeigt, wer von allen Spielern wen aus früheren Spielen kennt. Dazu die Spieler in der
  Suite neu abrufen.
- **Neutronen-Sternhaufen:** Hinweise am Sternhaufen. Die Reichweite wird nicht gerechnet, die Formel ist nicht
  veröffentlicht.

**Nur in Campaign-Spielen und nur mit aktivem Vorteil**

- **Gerechnet:** zusätzliche freie Jäger, Plündern mal 2,5, Wachstum der Robots wie bei 50 Grad, Klone aus Vorräten und
  Mineral, Geld zwischen Basen und über Trade Stations, Bodenkampf 5:1, Treibstoff für das Energy Defense Field, Ruf zum
  Hive, Sunburst, Furcht, 20 % weniger Treibstoff im eigenen Minenfeld, versteckte und dichte Minenfelder, Basen legen und
  räumen Minen, Ionenschutz der Basen, gleicher Code im Kampf nimmt dem Gegner die Schilde.
- **Gewarnt:** Web Cloak außerhalb der Netze, Blink Cloak im zweiten Zug, Stack Ships, Call to Hive, EDF ohne Wirkung.
- Mit keinem echten Campaign-Spiel geprüft, nur mit umgestellten Testspielen.

### GodPlanets V1.0.21

Alles nur planets.nu:

- **Störfeld (Interdictor):** Steht ein fremdes Störfeld auf dem Weg eines Hypersprungs und ist dein Schiff leichter als
  die Stärke des Felds, zeigt der Schiffsschirm rot `HYP STOPPED? field N`. Chunnel, die in einem fremden Feld beginnen
  oder enden, melden `NO CHUNNEL? field N`. Wo ein gestopptes Schiff landet, ist nicht bekannt und wird nicht gerechnet.
- **Aggregator Class Interdictor:** eigenes, neu gezeichnetes Bild.
- **Botanical (Natives):** Name steht da, Kolonisten wachsen dort doppelt so schnell, die Höchstzahl ist um die Hälfte
  höher. Der Anstieg der Regierungsstufe ist nicht gerechnet.
- **Valiant Wind, Auftrag „Build Ftrs“:** Vorschau und Simulation rechnen bis zu 3 Jäger, dazu bis zu 2 je Red Wind am
  selben Planeten, solange Tritanium, Molybdän und Frachtraum reichen.
- **Freundcodes fremder Planeten:** Bekannte Codes stehen jetzt am Planeten (sie fehlten bisher oft). Hat das Spiel den
  Vorteil Covert Data Link, steht daneben, aus welchem Zug der Code ist und mit welcher Chance er noch gilt, etwa
  `T11 70%`.
- **Common Mistakes:** `S-NoLayM.` meldet auch Schiffe, die im Namen der Robots Minen legen sollen, wenn das Spiel
  „Hardened Mines“ hat.

### GodPlanets V1.0.20

- **Lehrschiffe (z. B. Enlighten, nur planets.nu):** Planet, Schiff und Karte zeigen den echten Steuerwert der Natives,
  auch zwischen zwei Regierungsstufen (`G:85%`, `G:90%` …). F'cast und T+1 zeigen den nächsten Schritt. Einkommen,
  Vorschau, Planetenverwaltung und Simulation rechnen mit diesem Wert.
- **Intercept:** Die Liste der Schiffe erscheint auch bei nur einem Schiff, `Enter` bestätigt. Eigene Schiffe werden
  auch gefunden, wenn die Ebene `S` ausgeschaltet ist.
- **Schiffslisten** (Intercept, Schleppen, Umladen) zeigen ganze Namen.
- **Diplomatie:** Der Umschlag hat eine eigene Spalte, die Spielernamen stehen ganz da. Die Seite ist so breit, wie sie
  es braucht.
- **Nachrichten:** Oben steht der aktuelle Zug, an jeder Nachricht, wie lange sie her ist.

### GodPlanets V1.0.19

- Unbewohnte Planeten zeigen die Vorschau jetzt wie die eigenen in den Spalten F'cast und T+1, auch mit dem, was ein
  Schiff dort ablädt. Die alten Vorschau-Zeilen auf der Karte sind entfernt.
- `Umschalt+F` hinterlässt unten auf der Karte keinen schwarzen Streifen mehr. Die Schiffe der nächsten Runde stehen
  weiter dort, aber nur, wenn welche da sind.

### GodPlanets V1.0.18

- **Klonen:** Minerale und Geld für den Klon sind gesperrt, sobald der Auftrag steht: Planet und Basis zeigen nur noch,
  was übrig bleibt, und mehr lässt sich nicht verladen oder ausgeben. In der Zugdatei bleibt alles liegen, denn der Host
  holt es sich selbst. Mit einem anderen Friendly Code als `cln` ist es wieder frei.
- **Hyperantrieb:** Liegt das Ziel 340 bis 360 Lichtjahre weg, setzt VPA den Friendly Code selbst auf `HYP`. Passt der
  Planet selbst nicht, nimmt es den nächsten Punkt, von dem ihn der Warpwell noch hineinzieht. Ein Ziel, das kein Sprung
  ist, gibt den alten Code zurück.
- Am Schiff steht „JUMP (HYP)“ mit der Entfernung oder warum es nicht springt: „NO JUMP“ (Entfernung, Treibstoff unter
  50 kt, Code).
- Kosten für Torpedorohre beim Klonen in Vorschau und Warnung `S-NoCln` berichtigt.
- **Suite:** Keine Einblendung mehr über den Spielen.

### GodPlanets V1.0.17

- **Diplomatie (`Alt+D`):** Der Umschlag bleibt nach dem Lesen stehen. Gelb geschlossen = neu, gelb **offen** = gelesen,
  aber noch nicht beantwortet, grün mit Pfeil = beantwortet, grau offen = nur an alle. Meldungen des Diplomatic Council
  zählen nicht.
- **Suite:** Der Umschlag eines Spiels bleibt gelb offen, solange noch ein Mitspieler auf Antwort wartet. Bisher galten beantwortete Nachrichten oft als unbeantwortet.
- **Nachrichten:** Alle Zeiten in Ortszeit. Bisher standen gesendete in Ortszeit und empfangene in Weltzeit, dadurch
  konnte eine Antwort hinter einer Nachricht stehen, die erst danach kam.

### GodPlanets V1.0.16

- **Suite, planets.nu:** Ein hochgeladener, aber noch nicht fertig gemeldeter Zug ist gelb (rot ab 2 Stunden vor dem
  Hostlauf), nicht mehr grün. Ein Hinweis nennt den fehlenden Schritt „4 · Zug fertig melden“.

### GodPlanets V1.0.15

Störfeld des Interdictors, nach den Versuchen von Darian_Sturmfels (PlanetsCon LIVE 2026):

- Ein leichteres Schiff fliegt im Feld weiter, solange es näher kommt, und bleibt am mittennächsten Punkt seines Kurses
  stehen. Das gilt auch für Schiffe, die erst hineinfliegen. Simulation und Warnung rechnen jetzt so.
- Ein Schleppzug, der in ein Feld fliegt, reißt am Rand: Das geschleppte Schiff bleibt dort, der Schlepper fliegt weiter
  („TOW BREAKS at field“). Das gilt auch in eigenen Feldern.
- `Alt+E` meldet kein Festhalten mehr in Feldern von Freunden.

### GodPlanets V1.0.14

- **Suite:** Die Spiele haben Farben (weiß, gelb, rot, grün) und einen Umschlag für Nachrichten, siehe
  „Die Suite im Überblick“.
- **Interdictor, `Alt+A`** statt `Alt+E`: Die Tabelle erscheint erst auf Tastendruck, in zwei Hälften (Warp 1–5 und
  6–9). Unter dem Schiff ist damit mehr Platz für die fremden Schiffe, auch für solche, die zuletzt vor bis zu drei
  Zügen gesehen wurden („seen T12“). `Alt+E` ist wieder für die Fluchtpunkte da.
- **Warnungen beim Interdictor:** Wegpunkt gesetzt, aber das Feld hält das Schiff fest; kein Treibstoff; weniger
  Treibstoff, als ein Zug mit vollem Warp braucht.
- **Wegpunkt setzen** schaltet beim Interdictor des Empire auf Dark Sense, bei anderen Rassen auf Sensor Sweep, wenn
  Interdict, Exploration oder Sensor Sweep eingestellt war. Andere Aufträge bleiben.
- **Aufträge von planets.nu** stehen direkt in der Auftragsliste (`M`), ohne „NU-Ext.Misn.“.

### GodPlanets V1.0.13

- **Aggregator Class Interdictor (planets.nu):** Unter der Schiffsliste steht, ob das Feld an ist, in Rot auch, was fehlt.
  Die Tabelle zeigt je Warp den Radius (ly), die Massengrenze (kt) und wie viele fremde Schiffe das Feld hält; der
  eingestellte Warp ist hinterlegt, der günstigste grün. Darunter stehen die Schiffe: gehalten, aufgehalten
  („STOPPED“, sein Kurs führt weg), bei welchem Warp es ginge, oder zu schwer.
- **Auf der Karte:** rote Ringe um gehaltene Schiffe, gelbe um Schiffe, die das Feld halten könnte, graue um zu schwere.
  Ist das Feld aus, ist es gelb gestrichelt.
- **`Alt+E`** zeigt zu jedem Warp alle Schiffe; `Enter` setzt jetzt Warp und Auftrag Interdict zusammen.
- **Warnung `S-IntrOff`** in `Umschalt+F11`, wenn das Feld aus ist, obwohl Schiffe in Reichweite sind. Mit eingeschaltetem
  Feld bleibt das Schiff auch in Vorschau und Simulation stehen. Spieler mit Safe Passage werden nicht gehalten.
- **Suite:** Gibt es auf planets.nu einen neuen Zug, steht beim Spiel nicht mehr „fertig“, sondern „neuer Zug“.

### GodPlanets V1.0.12

- **Zugprüfer eingebaut:** c2check von Stefan Reuther prüft Züge für THost, PHost und PlanetsCentral vor dem Hochladen;
  ein eigenes Programm ist dafür nicht mehr nötig. Er arbeitet auch, wenn VPA die Ergebnisdatei nach dem Auspacken
  gelöscht hat (Voreinstellung) – bisher wurde die Prüfung dann übersprungen.

### GodPlanets V1.0.11

- **Simulation, „PLANNED“:** Befehle aus einer früheren Planung werden bei jeder Simulation wieder ausgeführt. Unter den
  Schiffen steht jetzt bei Planet, Basis und Schiff, was dort geplant ist, zum Beispiel „To ship 105: 1507 MC, 70 Du“.
- **Planung verwerfen:** In der Simulation löscht `Entf` nach Rückfrage alle geplanten Befehle. Ist eine alte Planung
  gespeichert, weist die Frage nach `+` darauf hin; `D` verwirft sie und beginnt neu. Die echten Befehle bleiben.

### GodPlanets V1.0.10

- **`Umschalt+F` aus:** Mit der Spalte „F'cast“ verschwindet auch der Doppelstrich davor.

### GodPlanets V1.0.9

- **Sternenbasis:** Der Schirm ist aufgebaut wie Planet und Schiff: ausgerichtete Doppelpunkte, rechts „F'cast“ und der
  nächste Zug für Verteidigung, Schaden und Jäger. Daneben stehen Mineralien, Vorräte und Geld des Planeten, jetzt und im
  nächsten Zug. Die Werte laufen beim Einstellen von Verteidigung, Auftrag und Tech mit.
- **Lager der Basis:** Rümpfe, Antriebe und Waffen stehen mit ganzem Namen da.
- **Zukünftige Schiffe unten auf der Karte:** ganze Namen, jedes in der Farbe seiner Rasse. Reicht der Platz nicht, werden
  die Namen gekürzt. Auf schmalen Bildschirmen läuft die Zeile nicht mehr in die Leiste.
- **`Umschalt+F` bei der Basis** hebt die Auswahl nicht mehr auf.

### GodPlanets V1.0.8

- **`Umschalt+F` aus:** Von den beiden Spalten verschwindet nur „F'cast“. Der nächste Zug (zum Beispiel T14) bleibt immer
  stehen, bei Planeten, Schiffen und beim Umladen.

### GodPlanets V1.0.7

- **`Umschalt+F` schaltet die ganze Vorschau:** „F'cast“ und der nächste Zug bei Planeten, Schiffen und beim Umladen,
  dazu die Schiffe des nächsten Zuges unten auf der Karte. Aus: Die Spalten fehlen, die Zufriedenheit steht wieder in
  `{}`. In neuen Spielen ist die Vorschau an. Bei einem Schiff unter PHost mit Fernsteuerung schaltet `Umschalt+F` die
  Fernsteuerung, dort die Vorschau vorher auf der Karte umschalten.
- **Entfernung:** Die Striche der Tabelle enden mit der Spalte Fuel.

### GodPlanets V1.0.6

- **Ladung verschieben:** „F'cast“ und der nächste Zug bleiben stehen und rechnen bei jeder Änderung mit. Sie zeigen die
  Seite, die gerade unterstrichen ist, Schiff oder Planet; `Tab` wechselt. Links über den Spalten steht, wer gemeint ist.
- Aus einem überladenen Schiff floss Ladung in die falsche Richtung; behoben.

### GodPlanets V1.0.5

- **Planetenschirm:** Ureinwohner und Kolonisten stehen in Clans, ohne die zwei Nullen am Ende. Die Zufriedenheit im
  nächsten Zug steht nur noch in der letzten Spalte. Bei fremden Planeten ohne diese Spalte bleibt sie in `{}`.

### GodPlanets V1.0.4

- **Planeten- und Schiffsschirm:** zwei neue Spalten rechts. „F'cast“ zeigt, was sich bis zum nächsten Zug ändert, die
  letzte Spalte (orange, zum Beispiel T14) den Stand danach. Beim Planeten zählt die Ladung eigener Schiffe im Orbit
  mit, wie bisher in der Vorschau. Beim Ändern von Steuern, Minen, Fabriken und Verteidigung rechnen sie sofort mit.
- Die Vorschau der Ebene `F` steht für Planeten und Schiffe nicht mehr auf der Sternenkarte. Die Schiffe des nächsten
  Zuges bleiben unten auf der Karte.
- Alle Doppelpunkte stehen untereinander. Neu beim Planeten: Megacredits und Supplies zusammen („MC + Sup“).
- Die Buchstaben der Kartenebenen (`Umschalt` + Buchstabe) stehen alphabetisch in einer Reihe.
- **Lange Namen:** Schiffsnamen und Rumpfnamen in voller Länge. Lange Schiffsnamen von planets.nu ab dem nächsten Holen.
- **Vorschau genauer:** Die Änderung der Zufriedenheit zählte doppelt. Dadurch fehlten Wachstum oder Einnahmen, obwohl
  die Zufriedenheit reicht. Planeten ohne Ureinwohner verloren in der Vorschau zu Unrecht Minen und Fabriken.

### GodPlanets V1.0.3

- **Breitbild:** VPA füllt immer den ganzen Bildschirm, ohne Einstellung. Die Leiste rechts ist breiter und überall gleich
  breit, die Sternenkarte bekommt den Rest. Auf einem 4:3-Bildschirm ist die Karte dafür schmaler. Bauschirm, Punkte,
  Diplomatie, Kampf und die anderen ganzen Seiten stehen vorerst in der Mitte.
- **`K` am eigenen Planeten und in der Planetenverwaltung (`Alt+R`):** ein Fenster für Fabriken, Minen, Verteidigung und
  Steuern. Jeder Wert ist automatisch, eine eigene Zahl, „alles“ (`M`) oder bleibt, wie er ist (`S`). Was du nicht
  selbst setzt, rechnet die Automatik weiter jeden Zug aus. Eigene Werte gelten für alle Züge und stehen gelb neben dem
  `K`. Am Planeten wirkt `Enter` sofort. `K` im Fenster stellt den ganzen Planeten auf Handbetrieb oder zurück.
- **randmax.ini:** Beim Einlesen werden aus Zeilen mit „keep“ eigene Werte für Fabriken, Minen und Verteidigung.

### GodPlanets V1.0.2

- **planets.nu, Ionensturm enttarnt:** Schiffe mit Tarn-Mission in einem Sturm, auch einem schwachen, zeigen rot
  „ION DECLOAK“. Fliegt ein Schiff getarnt in einen Sturm hinein, steht dort „INTO ION: DECLOAK“ (enttarnt im Zug danach).
  In Common Mistakes (`Umschalt+F11`) heißen die Zeilen „S-Decloak“ und „S-IntoIon“, mit Voltage. Schiffe mit Advanced
  Cloak sind ausgenommen.
- **Einstellungen:** Die Zeilen für vpa64.exe, Perl, c2nu, Randmax und Randgen sind weg, weil alles eingebaut ist. In
  einer vorhandenen VPA64SUITE.INI stören sie nicht.
- **Neue Bilder:** Schiffe, Planeten und Sternenbasis kommen aus Planets VCR Sim von Kecupo, mit seiner Erlaubnis.
  Sie erscheinen in voller Auflösung im Bauschirm, in der Flottenliste, im Simulator und im Kampf.
- **Größen:** Im Bauschirm und in der Flottenliste füllt jedes Schiff den Rahmen fast aus. Im Kampf und im Simulator sind
  kleine Schiffe kleiner als große. Die Schiffe sehen sich an.
- **planets.nu:** Schiffe über Nummer 105, die ein eigenes Bild haben, zeigen es; andere das ihres Grundmodells.
- **Kampf:** Eine Basis erscheint als Basis. Von einem zerstörten Schiff bleibt nur die Explosion. Strahlen verteilen
  sich auch bei flachen Schiffen über die ganze Höhe.
- Eine alte `RESOURCE.PLN` im Ordner `vpa64` wird nicht mehr gebraucht.

### GodPlanets V1.0.1

- **Alt-B** zeigt unter „Tech needed“ die Techstufen, die Rumpf, Triebwerk, Strahler und Rohre wirklich brauchen.
- **planets.nu, Tow:** Megacredits, die im Browser für ein Schiff vorgesehen und in VPA64 zurückgenommen wurden, zählen nicht
  mehr doppelt, wenn das Schiff danach auf Tow gestellt wird.
- **planets.nu, Bloodfang Corruptor:** Der Gegner (außer Federation) beginnt den Kampf mit entladenen Strahlern und Rohren,
  im Simulator und beim Abspielen. Im Simulator fehlen ihm zwei Jägerbuchten.
- **planets.nu, Cyborg:** Eine geänderte Obergrenze der Native-Steuer wird beachtet.
- **planets.nu, eine Rasse spielt mehrfach mit:** Sensor Sweep, Distress Call und Übergaben ordnen den Planeten dem
  richtigen Spieler zu, wenn er schon bekannt ist.
- **planets.nu, Mine Info:** „Safe with FC“ zeigt den Friendly Code eines fremden Feldes, wenn ein eigenes Schiff damit freie
  Fahrt gemeldet bekam. Gilt ab dem nächsten geholten Zug.
- **Nach einem Update:** Liegt noch der alte Rechenkern im Ordner, sagt GodPlanets das und startet VPA64 nicht damit.

### GodPlanets V1.0.0

- VPA64 4.1.85 und die Suite in einem Programm für Windows und Linux, ohne Perl und ohne eigenes `vpa64.exe`.

### VPA64 4.1.85 und früher

Was sich in VPA64 selbst geändert hat, das Neueste zuerst. Ausführlich steht
alles in der Anleitung von [VPA64](https://github.com/quapla/VPA64).

### 4.1.85 · c2nu 0.4.45

- **planets.nu, eine Rasse spielt mehrfach mit** (Custom Games): Der zweite Spieler einer Rasse wurde für den
  ersten gehalten, seine Schiffe sahen aus wie eigene und seine Punkte ersetzten deine. Jetzt hat jeder Spieler
  eine eigene Nummer und einen eigenen Namen, z. B. „The Feds 2“, und die Regeln seiner Rasse. Schiffe, Planeten,
  Minen, Kämpfe, Punkte, Nachrichten, Hauptfeind und Diplomatie trennen sie, auch beim Hochladen.
- Dafür ist **c2nu.pl 0.4.45** nötig (liegt bei); es wirkt ab dem nächsten geholten Zug. Züge, die schon in
  der Datenbank stehen, bleiben, wie sie sind. Bis 11 Spieler; weitere lassen sich nicht trennen, c2nu meldet das.

### 4.1.84

- **`Alt+Umschalt+E`: Flucht über zwei Züge** (planets.nu). Zeigt nur die Fluchtpunkte, von denen aus du im
  nächsten Zug mit Warp 9 in den Schwerkraftbereich eines Planeten kommst, ein Verfolger neben dir aber nicht. Eine
  Linie führt zum Planeten. `Enter` setzt Wegpunkt und Warp 9, nochmals `Alt+E` stellt beides zurück.
- **Masse eines fremden Schiffs:** `C` oder `N` auf seinem Schirm setzt Treibstoff und Ladung in kt (gelb
  angezeigt). Der Verbrauch beim Schleppen rechnet damit. Leere Eingabe = wie gesehen. Gilt, bis VPA64 beendet
  wird; die Datenbank behält die gesehene Masse.
- **Kampfsimulator ohne Animation:** Wird ein Schiff in mehr als 74,9 Prozent der Kämpfe zerstört oder gekapert
  (`S`, `Umschalt+S`, `W`, `Umschalt+W`), kommt am Ende die Explosion oder das Enterkommando. Jede Taste bricht ab.
  Der Prozentwert eroberter Planeten war falsch (0,0) und stimmt jetzt. `W` ohne zwei Gegner tut nichts.
- **Planetenschirm:** Von der Zeile der Planetenverwaltung bleibt nur das `K`, in der Spalte des `C` darüber:
  weiß = Automatik, gelb = von Hand, grau = ganzes Spiel manuell.
- **Kosten einer Basis** stehen nur noch bei Planeten, wo sie von den üblichen abweichen (Trümmerscheiben).
- **Behoben:** möglicher Absturz beim Transfer an ein Schiff ohne Daten; Farbe der Förderrate.

### 4.1.83 · Suite 0.46 · Fenster-Suite 0.60

- **Planetenverwaltung: Automatik (Vorgabe).** In jedem neuen Zug werden beim Start von VPA64 alle Planeten
  einmal eingestellt: Steuern, Gebäude, Codes. `K` (Planetenschirm oder `Alt+R`) stellt einen Planeten auf
  „von Hand“, er bleibt dann bei der letzten Einstellung. `A` in `Alt+R` schaltet das ganze Spiel auf
  manuell: beim Start passiert nichts, `Enter` übernimmt den Plan. Was du selbst änderst, bleibt in diesem
  Zug. Ein Zug, der schon mit einer älteren Fassung gespielt wurde, bleibt unberührt; die Automatik beginnt
  mit dem nächsten Zug (sofort: `Alt+R`, `Enter`).
- **Drei Arten zu besteuern:** money now (Geld sofort), max money (am meisten insgesamt), growth (nie unter 70,
  solange sie wachsen). **Startphase:** Die ersten 15 Züge jedes neuen Planeten haben eine eigene Art
  (Natives: money now). `G` legt die Art für einen einzelnen Planeten fest.
- **Regeln der Rassen:** Steuersatz (Federation), höchste Native-Steuer und Assimilation (Cyborg),
  Wüstenvorteil (Crystals) sind eingerechnet und stehen auf Seite 2 und 3. Beim Cyborg rechnet der Plan mit, wie die
  Natives verschwinden.
- **Gebäude:** wenige Fabriken und Minen, wo Natives gut zahlen (ab 170 MC für 1 Prozent), Vorräte über einer
  Zahl verkaufen, Abwehrposten und Jäger der Basen.
- **Kartenebene `R` (`Umschalt+R`)** zeigt nur noch, was in diesem Zug geändert wurde, mit den Werten (6>16%,
  f m d gebaut): grün = Verwaltung, gelb = du.
- **Suite 0.46 · Fenster-Suite 0.60:** Der Schritt „Planeten optimieren“ (Randgen64, Randmax64) und der Knopf
  randmax.ini sind weg. Eine vorhandene randmax.ini liest VPA64 einmal ein. Alte Zeilen in der VPA64SUITE.INI
  schaden nicht.

### 4.1.82 · Suite 0.45 · Fenster-Suite 0.59

- **Planetenverwaltung (`Alt-R`):** Steuern, Gebäude und Friendly Codes aller eigenen Planeten auf einmal,
  anstelle von Randgen und Randmax. Für jeden Planeten werden alle Steuersätze über die nächsten Züge
  durchgerechnet und der Plan mit den meisten MC genommen, nach den Regeln des Hosts; am Anfang zählt Geld
  sofort mehr. Die Liste zeigt jetzt -> geplant, der Kasten darunter sagt, warum. `Enter` übernimmt, `Esc`
  ändert nichts, `K` nimmt einen Planeten aus (von Hand). Seiten 2 bis 5 sind die Regeln. Eine vorhandene
  randmax.ini wird einmal eingelesen. Die Regeln liegen in `VPA64MGR<Spieler>.DB` im Spielordner,
  Vorgaben für neue Spiele in `vpa64\VPA64MGR.DEF`.
- **Schritt 2 der Suite** („Planeten optimieren“) weglassen, wenn du die Verwaltung nutzt, und Randmax in
  den Spiel-Einstellungen ausschalten; beide würden dieselben Planeten einstellen.
- **Kartenebene `R` (`Umschalt+R`)**, unter dem `L`: grüner Kreis = Steuer diesen Zug geändert, gelbes
  Quadrat = von Hand, rotes Dreieck = Zufriedenheit unter 40.
- **Verlegte Tasten:** neue Zufallscodes auf allen Planeten `Alt+Q` (war `Alt+R`), gleicher Zufallscode auf
  Planeten oder Schiffen mit gleichem Code `Strg+Q` (war `Strg+R`), Reichweite der Schiffe für 6 Züge `q`
  (war `Umschalt+R`; `Umschalt+Q` ist belegt). `R` allein bleibt.
- **Simulation (+), Schleppen:** Die roten Zeilen zum Schleppen auf der Karte sind weg. Jetzt steht es beim
  Schiff: Ein fremdes Schiff mit unbekannten Daten ist "assumed to be towed by 14" (angenommen, auch im
  echten Zug); ein sicherer Schlepp bleibt "Being towed by 14". Ist ein Schlepp gescheitert, sagt der
  Schlepper unter seiner Mission in Rot, warum, z. B. "tow failed: one engine" oder "tow of 45 broke: its
  warp 9".
- **Kleine Schrift:** Die kleinen Texte nutzen jetzt die freie Schrift Little Character von S M Astrid Bin
  (SIL Open Font License 1.1) statt der alten Borland-Schrift. Gleiche Breiten; Umlaute und Akzente stimmen
  jetzt. Mit "Font = VPA64RUS.FNT" in VPA64.INI zeigt die kleine Schrift kyrillische Buchstaben.
- **Suite 0.45 · Fenster-Suite 0.59, planets.nu:** Ein fertig gemeldeter Zug bleibt fertig. Vor dem
  Hochladen fragt die Suite den Server, ob er schon fertig gemeldet war (auch im Browser), und meldet ihn
  danach wieder fertig. Auch die Liste übernimmt „fertig“ vom Server.

### 4.1.81

- **Simulation (+), Schleppen:** Ein fremdes Schiff im Schlepp kommt jetzt mit (bisher fiel der Schlepp
  weg und das Schiff flog weiter), seine Masse zählt beim Treibstoff. Ein Schlepp reißt nach den Regeln
  des Hosts (planets.nu, PHost mit seinen Optionen, THost); Schiffe mit einem Triebwerk oder ohne
  Treibstoff schleppen nicht; mehrere Schlepper, Ketten und Ringe werden aufgelöst. Wer nicht schleppen
  kann, fliegt allein. Nach dem Zug hat das geschleppte Schiff Warp 0 und keinen Wegpunkt. planets.nu:
  Ein Schlepp hält vor einem Debris Disk oder Sternhaufen an. Zeilen auf der Karte des simulierten Zugs
  sagen, welcher Schlepp scheitert und welcher nur angenommen ist (fremdes Schiff, Daten unbekannt).
  Die Vorschau auf den nächsten Zug (F'cast, Shift-F1, Shift-F2) nutzt dieselben Regeln.
- **Simulation, planets.nu:** Cloak+Intercept der Bird Men folgt dem Ziel wie Intercept.
- **Kosten der Basis:** Unter den Mineralien steht in kleiner Schrift, was eine Starbase hier
  kostet (planets.nu: auch Mining Station und Basis in Sternstrahlung). Grün = liegt auf
  dem Planeten, gelb = mit der Ladung deiner Schiffe im Orbit, rot = fehlt. Vorräte zählen als MC.
  Beim Beamen erscheint die Zeile bei Mineralien und Geld und rechnet das Gebeamte mit.
- **Debris Disk (planets.nu):** Beim Beamen von Clans zählen die mitgebeamten Vorräte mit.
  Dazu steht, wie viele Vorräte die nächste Runde kostet, wie viele Clans auf Dauer
  bleiben und mit wie vielen Fabriken.
- **Planetennamen auf der Karte** stehen wieder mittig über ihrem Planeten, seit 4.1.1 waren
  sie nach links verschoben. Bei eng stehenden Planeten weicht ein Name nach unten,
  rechts oder links aus, statt einen anderen zu überdecken.
- **Bodenkampf-Zeile (`GC`)** ist nicht mehr abgeschnitten; dahinter klein der Wert mit den
  jetzigen Abwehrposten.
- **Merlin (planets.nu):** Erfahrung wie im Client, 1 Punkt je 100 verbrauchte Vorräte.
- **`Alt+E` (planets.nu):** Felder von Spielern, denen du Safe Passage gibst, werden nicht mehr
  zum Räumen angeboten, deine Schiffe räumen sie nicht.
- **Rebels bei 15 bis 19 Grad:** Obergrenze 90000 Clans auch in Simulation und Wachstumstabelle.
- **Statistik per Nachricht** geht wieder zwischen VPA64 und den DOS-Fassungen. Zwischen
  zwei VPA64 brauchen beide Seiten 4.1.81.
- **c2nu.pl 0.4.44:** Ein im Web-Client gesetzter Schleppauftrag mit Megacredits an einen
  Planeten (oder als Abwurf) ging mit 0 MC hinaus; jetzt bleiben die MC im Befehl. Bekommt das
  Schiff in VPA64 ein anderes Transferziel, bleiben sie an Bord. Gesendet werden jetzt auch die
  Felder des Web-Clients, die VPA64 nicht kennt (Pods, Pod-Ziel, Entwicklungsstufe,
  Eingeborene, Ziel der Basis-Mission), unverändert aus dem geholten Zug.

### 4.1.80

- **planets.nu, Planetoiden in Debris Disks:** kein Wachstum mehr angezeigt; Obergrenze 0
  Clans, mit Mining Station 500, dazu der Verlust je Runde. Auch in Simulation und
  Wachstumstabelle. Der Verlust durch Überbevölkerung folgt überall dem planets.nu-Client.
- **Diplomatie (`Alt+D`), Zeile der Crystals:** Die Farbe zeigt den Schutz vor ihren
  Netzen: grün = sicher, gelb = Treffer, rot = Treffer und Drain, weiß = unbekannt.
  planets.nu: bei „they offer“, PHost: Zeichen in der Spalte Mine. THost meldet dazu nichts.
- **Abstürze behoben:** Klick auf ein fremdes Schiff mit unbekanntem Rumpf; Tasten `n`,
  `o`, `O`, `p` auf einem Planeten ohne Daten; PHost-Befehle (z. B. Bündnis) beim Speichern.
- **Alte DOS-Dateien** mit Notizen und Statistik (`VPANOTn.DAT`, `VPASTAn.DAT`) werden
  richtig gelesen, bisher hing VPA64. Eine beschädigte Datei wird gemeldet und bleibt
  als `.BAD` erhalten.
- **Rechner (`Alt+C`):** große und negative Zahlen, Meldung bei Division durch 0, nur
  `Entf` löscht.
- **Ionenstürme:** keine falschen Spurlinien mehr auf der Karte.
- **Punkte (`F10`):** Baupunkte früherer Züge erscheinen auch nach zweimaligem Speichern.
- **Unbegrenzter Treibstoff (planets.nu):** Das Ansehen eines beschädigten Schiffs ändert
  seinen Warp nicht mehr.
- Mehrere kleine Korrekturen: Cursor und Bildschirmschoner nach Mitternacht, Taste `0`
  in Menüs, Jäger bei „Planet next turn“.

### 4.1.79

- **Bauauftrag abbrechen:** Alle dafür gebauten Teile werden wieder verkauft und die
  Mineralien und das Geld zurückgegeben. Das ging seit 4.1.65 nicht mehr.
- **Merlin, Refinery und Aries (planets.nu):** Der Merlin wandelt in ganzen Losen zu
  9 Vorräten um; `alt`/`ald`/`alm`/`NAL` gelten groß und klein geschrieben; die
  Refinery verbraucht Duranium, Molybdän, Tritanium in dieser Reihenfolge; `NAL`
  hält auch die Aries an.
- **Zu wenig Treibstoff (planets.nu):** Das Schiff wird so weit gezeigt, wie es
  wirklich kommt.
- **Simulation, Abfangen:** Der Abfänger zieht nach seinem Ziel und fliegt dorthin,
  wo es dann steht; ganze Ketten bei planets.nu (je nach Spieleinstellung) und PHost.
- **Minen (planets.nu):** Normale Minenfelder eines Spielers, der dir Safe Passage
  oder mehr gewährt, gelten bei der Wahl des Räumpunkts (`Alt+E`) nicht mehr als Hindernis.
- **Friendly Codes (`?` + Enter, THost/PHost):** Die Codes für Basen (`PB1`–`PB9`,
  `dmp`) stehen jetzt auch dort in der Liste.

### 4.1.78

- **planets.nu, `Alt+B`:** Jede Rasse zeigt nur noch die Hüllen, die sie in diesem
  Spiel bauen kann (Schiffslisten-Einstellungen des Spiels, eigene Rasse: die
  Liste von planets.nu). Bisher standen dort alle Varianten aller Spiele.
- **planets.nu, `F5`:** Die Hüllenauswahl zeigt nur Hüllen, die eine Rasse in diesem
  Spiel bauen kann; Schiffe der Karte weiter mit der Leertaste. Die Auswahl geht
  in allen Spielen nach der Nummer: Bei gleichem Namensanfang kam die erste Hülle.
- **Treibstoff (planets.nu):** Super Transport Freighter mit dem Wert des Spiels
  (üblich 70 %), ebenso alle eigenen Schiffe mit „Improved Fuel Economy“.
- **Spieleinstellungen (planets.nu):** Web-Warnungen kennen die Immunität durch
  Bündnisse und den Sapphire, Netze ohne Friendly Code zeigen keinen; die Simulation
  kennt Planet Immunity (Scouts, Gunboats) und Chained intercept.
- **Friendly Codes (`?` + Enter, planets.nu):** `rb1`–`rb9`, `bdX` und `nad`/`nat`/`nam`
  nur, wenn das Spiel sie erlaubt; `PB1`–`PB9` und `dmp` jetzt auch in der Liste.
- **c2nu.pl 0.4.42:** schreibt `[RACEHULLS]` nach den Regeln des Spiels. Das wirkt
  ab dem nächsten geholten Zug; sofort, wenn man `VPA64NU.INI` im Spielordner
  löscht und das Spiel über die Suite startet.

### 4.1.77

- Den vollen Hüllennamen in kleiner Schrift gibt es nur im **Bauschirm**; der
  Schiffsschirm zeigt wieder den kurzen Namen wie vor 4.1.75.
- Verbrauch mit Tarnung mit Summe: `Burn: 44+24=68kt`.

### 4.1.76

- **planets.nu: Tarnungs-Treibstoff wie im planets.nu-Client:** Der
  Flug-Treibstoff jedes Zuges wird mit dem noch an Bord befindlichen
  Tarnungs-Treibstoff gerechnet (D7c, 2 TWD, Warp 9, 213,5 Lj: 45+24 = 69 kt,
  bisher 44+24 = 68). `VPA64.INI` `[Interface]` `NuCloakFuelModel = Host`
  ergibt die alte Host-Reihenfolge. Welches Modell stimmt, zeigt nach dem
  nächsten Hostlauf der Treibstoff im Schiff (im Beispiel 45 kt beim
  Client-Modell, 46 kt beim Host-Modell).
- **Distanzmodus:** `C` schaltet die Tarnung an/aus (jetzt auch in der Hilfe);
  kein einzelnes „C“ mehr rechts der Tabelle, wenn das Schiff nicht tarnt.
  Behoben: `C` im Distanzmodus von einem Planeten ohne Daten stürzte ab.
- **F'cast** (Ladung nach dem nächsten Zug): „?“ für unbekannte Werte fremder
  Schiffe (bisher -1/ZERO). PHost/planets.nu: Ein Schiff mit zu wenig
  Treibstoff endet in der Vorschau nicht mehr mit negativem Treibstoff.

### 4.1.75

- **planets.nu: bis zu 255 Rumpftypen und 255 Hüllen je Rasse** (4.1.74: 232
  Typen, 48 Hüllen je Rasse) – die Liste einer Rasse wird nie mehr
  abgeschnitten; die Liste im Bauschirm blättert („Hulls: 41-60 of 60“). Nötig
  ist c2nu.pl 0.4.41. Die Datenbank bleibt für 4.1.74/4.1.73 lesbar; einen Zug
  mit mehr als 48 Hüllen nicht mit 4.1.74 spielen.
- **Nachrichten:** Die Regeln in `VPA64.MSG` sind robust gegen lange Planeten-,
  Schiffs- oder Rassennamen, die umbrechen (neue Zeilenformen `9+`, `[Text]+`,
  `[Text]+1`). Ein Dark-Sense-Bericht über einen Planeten mit langem Namen
  bringt beim Start kein „Bad string position“ mehr; Sensor Sweep,
  Exploration und „colonists massacred“ werden mit umbrochenen Namen wieder
  gelesen.
- **Mission Cloak für planets.nu-Hüllen** (z. B. D7c Painmaker): angeboten nach
  den Hüllenfunktionen (`HULLFUNC.TXT` mit den planets.nu-Hüllennummern).
- **Tarnungs-Treibstoff** zählt bei Burn/ETA, den Treibstoffwarnungen und in der
  Simulation mit, angezeigt als `Burn: 43+24=67kt` (Flug + Tarnung). planets.nu:
  Treibstoff mit floor(Masse/10) wie der planets.nu-Client; kein
  Tarnungs-Treibstoff für Advanced Cloaker.
- **`F11` schaltet Fenster/Vollbild** wie `Alt+Enter` in jedem Schirm; zu einem
  gespeicherten Zug geht es mit `Alt+F2`.
- Der Bauschirm zeigt den **vollen Hüllennamen** (kleine Schrift, wenn er lang
  ist; 4.1.77: nur im Bauschirm, der Schiffsschirm bleibt wie bisher).
- **c2nu.pl 0.4.41:** `hullspec.dat` mit 255 Sätzen, Hüllen der eigenen Rasse
  bis 255 (`[TRUEHULL]`, Lager und Bauaufträge der Plätze 21–255).

### 4.1.74

- **planets.nu: bis zu 48 Hüllen je Rasse** (4.1.75: 255; bisher 20; z. B. Kampagnen). Die
  Hüllenliste im Bauschirm blättert („Hulls: 21-40 of 48“; 4.1.75: 255); Schiffe auf den
  Plätzen 21–48 (4.1.75: 21–255) lassen sich bauen und Hüllen lagern. Nötig ist c2nu.pl
  0.4.40. Listet planets.nu mehr als 48 Hüllen (4.1.75: 255), warnen c2nu und VPA64 beim
  Start, der Bauschirm zeigt rot „+n“, der Rest wird abgeschnitten – diese
  Hüllen im planets.nu-Client bauen.
- **Wichtig:** Ein planets.nu-Spiel mit mehr als 20 Hüllen nach 4.1.74 nicht
  mehr mit einer älteren VPA64-Version (vor 4.1.74) spielen. Die Datenbank
  bleibt lesbar, die ältere Version kennt aber die Plätze 21–48 (4.1.75: 21–255) nicht.
- **Bauschirm `n`** (Ressourcen des nächsten Zuges) zeigte den Hüllenkatalog
  der Rasse (Alt-B-Ansicht) statt der baubaren Hüllen. Behoben: `n` zeigt die
  baubaren Hüllen, nur zum Ansehen.
- **planets.nu: Planeten über Nummer 500** (z. B. 501–508 auf größeren
  Karten) werden gezeichnet, lassen sich anklicken und mit `F7` finden und
  zählen überall mit (Simulation, Listen, Schiffslimit). Vorher waren nur
  ihre Verbindungslinien zu sehen.
- **`+` (Simulation) fragt jedes Mal** „Simulate the next turn(s)?“,
  nicht nur beim ersten Mal.
- **Nachrichten (`Alt+D`, planets.nu):** `Esc` fragt „Save message?
  Y/N“ wie in `F3`; `Y` legt sie in den Postausgang, `N` verwirft sie.
  `Strg+Enter` sendet nicht mehr (neue Zeile).
- **c2nu.pl 0.4.40:** Hüllen 21–48 (0.4.41: 21–255; Lager und Bauaufträge), `[TRUEHULL]` in
  `VPA64NU.INI`, Warnung bei mehr als 48 Hüllen
  (0.4.41: 255).

### 4.1.73

- **Diplomatie bei PHost und THost:** `Alt+D` auch für PHost- und THost-Spiele.
  PHost: Bündnistabelle wie bei planets.nu (Bündnis, Angebote für Schiffe,
  Planeten, Minenfelder, Kampf und Sicht, bedingte Angebote, Feinde) aus
  `UTIL.DAT`; Änderungen gehen als PHost-Befehle mit dem Zug. THost: die
  Bündniscodes ffX/FFX/eeX gehen über dein erstes Schiff.
- **Nachrichten-Editor und PHost-Befehle:** neue Liste der PHost-Befehle (`C`
  in `F3` und in `Alt+D`) mit Vorlagen (allies, enemies, remote, give,
  beamup, unload, transfer, show, refit, language, filter, send config …).
  Ausgehende THost-/PHost-Nachrichten werden nicht mehr auf 20 Zeilen
  aufgefüllt; bei WinPlan zeigt der Editor die Länge (höchstens 600 Zeichen).
- **Friendly Codes:** `?` listet die besonderen Codes (Liste aus PCC2,
  `FCODES.TXT`, eigene Codes aus `XTRFCODE.TXT` im Spielordner); zufällige
  Codes sind nie besonders; Warnung bei Codes nur für registrierte Spieler.
- **PHost-Kampfsimulator:** Planeten mit Schaden, Rohren und Basistorpedos,
  Lizard-Schadensgrenze 150 %, Fed-Bonus, ExtraFighterBays und
  Triebwerks-Schildbonus je Spieler wie PHost; `X` setzt die Erfahrungsstufe
  (PHost 4), echte Schiffe und Planeten bringen ihre Stufe mit.
- **PHost-Optionen je Spieler:** `pconfig.src`-Werte wie Minen-Chancen,
  Zerfall, Räumen, Tarn-Treibstoff, Höchsteinkommen, Recycling werden für
  jeden Spieler gelesen; Kampfreihenfolge nach den PHost-/THost-Regeln
  (negative Codes nur bei PHost). Abschnitt `% PCONFIG` gilt als PHost-Teil;
  `CrystalsPreferDeserts` wird gelesen.
- **UTIL.DAT:** Explosionen und Minentreffer mit `X` auf der Karte,
  Wurmlöcher (Lage, Masse, Stabilität, Richtung), Ufos auch aus `SKOREn.DAT`,
  Minenfelder nach dem Räumen, nicht vorhandene Planeten ausgeblendet,
  PAL, Minenfeldquote und Host-Punkte (`U` im Punktestand). Ältere kurze
  Sätze werden richtig gelesen; „Planet besucht“ löscht keine anderen
  Planetendaten mehr.
- **Erfahrung (PHost 4):** Punkte, Stufe und „nächste Stufe in etwa N Zügen“
  bei Schiff und Planet; `Strg+F1` erklärt ein Wurmloch oder die
  Erfahrungsstufen eines Schiffs.
- **Sicherheit:** Dateien, die über `UTIL.DAT` geschickt werden, prüft VPA64;
  Pfade, Programme und Spiel- oder VPA64-Dateien werden abgelehnt („util.dat
  file transfer refused“).
- **PHost-Bewegung und Chunnel:** Schiffe nach Westen oder Süden landen bei
  einer Teilstrecke nicht mehr 1 ly zu kurz; Chunnel nach den Regeln des
  jeweiligen Hosts (PHost 51 kt Treibstoff, THost 100 ly Mindestabstand,
  verbündete Chunnel nur mit beidseitigem Schiffsbündnis).
- **WinPlan-Züge** brauchen `VPH35.DLL` nicht mehr.
- **Start:** Ein Klick ins Fenster hält VPA64 nicht mehr an, keine
  DirectDraw-Suche beim Start (schneller); `VPA64START.LOG` zählt ab dem
  Programmstart.
- **Geändertes Verhalten:** PHost-Spiele ohne `pconfig.src` rechnen jetzt mit
  den PHost-Vorgaben (Triebwerks-Schildbonus 0 % statt 50 %, MineSweepRange
  10).
- **planets.nu-Slices (Shift-B):** `Strg+J` (bisher `Strg+L`) wählt die
  Heimatwelt des Slices unter dem Zeiger, nur unter den Planeten in seinem
  Kreis; bei einem Slice mit X liegt der Kreis um die erwartete Stelle. Ist
  kein Planet drin: „Kreis mit Strg+H vergrößern“. `Strg+H` stellt den
  Kreisradius in Lj ein (81 = Warp 9, 1–3000), die Taste `C` von 4.1.70
  entfällt. `Strg+L` zeigt auf der Ebene Shift-B wieder die Planetenverbindungen.

### Suite 0.44 · Fenster-Suite 0.58

- **Neue Züge:** Eine Abfrage ohne Antwort blockiert die Fenster-Suite nicht mehr, sie
  endet nach 55 Sekunden, die übrigen Spiele kommen trotzdem dran. Spiele ohne Antwort
  stehen unter „zuletzt gefragt um“, der Grund steht im Protokoll.
- Die Fenster-Suite fragt auch, während VPA64 läuft oder Anleitung und Einstellungen offen sind.
- **Neue Icons** für beide Suites, aus der Sternkarte von VPA64.
- **c2nu.pl 0.4.43:** spricht nur noch verschlüsselt (https) mit planets.nu und prüft das
  Zertifikat; es weicht nie auf http aus. Zeitlimits: 15 s für die Verbindung, 30 s ohne Daten.
  Ohne gültige Antwort enden die Abfragen mit „ERROR: …“ und einem Rückgabewert ungleich 0,
  die vorhandene c2rst.txt bleibt. Behoben: Der Transfer von Schiff zu Schiff machte den
  Schiffsbefehl unvollständig, im Web-Client gesetzte Megacredits an ein Schiff gingen als
  Abwurf hinaus. Fehlt ein Wert, wird nichts gesendet statt eines gekürzten Befehls.
  Umlaute, + und % in Schiffsnamen und Friendly Codes kommen richtig an.
  `--backups=0/1` gilt wie `--backup=0/1`.
- **Randmax64 3.8:** Die letzte Zeile von randmax.ini gilt auch ohne abschließendes `***`.
  `-d` schreibt randmax.ini in das Spielverzeichnis, lässt eine vorhandene unberührt und endet.

### Suite 0.43 · Fenster-Suite 0.57

- **Hilfen:** Neue Vorgaben (planets.nu, Donovan's Super Site, Friendly Codes,
  PHost englisch und deutsch, planets.nu Host Order). Die alten Vorgaben, die
  nicht mehr gingen, sind weg; eigene und geänderte Einträge bleiben.
  Bearbeitet wird jetzt mit zwei Feldern: Name und Ziel (Datei oder
  Internetadresse).
- **Tipps und Tricks:** fester Eintrag unter „Hilfen“ mit den allgemeinen Regeln
  zu Friendly Codes, je mit Angabe, ob sie bei THost, PHost oder planets.nu gelten.
- **Einstellungs-Editor der Fenster-Suite:** `randmax.ini` blieb leer, und bei
  allen Dateien fehlten die Erklärungen – behoben. Der Knopf **randmax.ini**
  (Konsole: `[E]`) erscheint nur, wenn die Datei im Spielordner liegt.

### Suite 0.42 · Fenster-Suite 0.56

- **Zugprüfung vor dem Abgeben:** Bei THost-, PHost- und PlanetsCentral-Spielen
  prüft die Suite den Zug vor dem Hochladen mit **c2check**, dem Zugprüfer aus
  PCC2ng von Stefan Reuther (`tools\c2check.exe`). Findet er Fehler, fragt die
  Suite, ob trotzdem hochgeladen werden soll; Einzelheiten stehen im Bericht
  und in `check.log` im Spielordner. planets.nu-Züge sind keine TRN-Dateien und
  werden nicht geprüft.
- **VPA64-Einstellungen, neue Dateien:** Fehlt `VPA64CM<Spieler>.INI` (Liste der
  häufigen Fehler) oder `VPA64ADDON.INI`, öffnet der Editor sie trotzdem – mit
  den Vorgaben von VPA64 – und legt sie beim Speichern so an, wie VPA64 sie
  schreibt. Der falsche Hinweis „VPA64 legt die Datei beim ersten Start an“ ist
  weg: VPA64 schreibt diese Dateien nur, wenn man in Umschalt-F11 / Configure
  speichert, `VPA64.INI` gar nicht.
- **Start von VPA64:** Der Bericht zeigt „VPA64 wird gestartet …“; kommt nach
  10 s noch nichts, steht dort, dass Windows oder der Virenscanner das Programm
  wohl noch prüft (ein Klick ins Fenster kann helfen). Brauchte VPA64 länger als
  5 s bis zur ersten Ausgabe, nennt die Suite die Zeit.
- **Strom sparen:** Die Fenster-Suite hält Windows und den Bildschirm nicht mehr
  wach und rechnet nur, wenn sich etwas ändert. Nach dem Ruhezustand fragt sie
  die Server sofort, wenn die Zeit dafür um ist (Konsole: spätestens nach 5 s).

### 4.1.72

- Gespeicherte Züge auch mit `Alt+F2` (F11 kann das Fenster umschalten;
  4.1.75: F11 schaltet immer das Fenster um).
- `Alt+F1`: Die Hilfedateien stehen jetzt in der Suite („Hilfen“).
- `Alt+D`: neue Nachricht höchstens 15 Zeilen, die alten bleiben darüber sichtbar.
- `Alt+E` (Fluchtpunkte): Zoom mit Tab/Mausrad, Klick wählt.
- Startbildschirm mit „(c) 2026“.

### 4.1.71

- **PHost-Kampf eingebaut:** Kampfaufzeichnungen von PHost-Spielen laufen in
  VPA64 selbst ab, PVCR.EXE ist nicht mehr nötig. Kampfsimulator (`F5`),
  Kampfstatistik und die Kampfprognose der Simulation rechnen bei PHost mit
  den PHost-Regeln und `pconfig.src`.
- **Ionenstürme bei THost und PHost** nach den Host-Regeln (Geschwindigkeit,
  Kurswechsel); S-Drag, `Alt+I`, Simulation und Karte prüfen gleich; `Alt+O`
  zeigt 1 und 2 Züge voraus. planets.nu bleibt wie bisher.
- **PHost-Reparaturberichte** werden je Zug gespeichert und in `F3` als
  „HOST REPORTS“ gezeigt.
- **Datenbanken von VPA-Linux** werden beim ersten Start übernommen.
- **Russische Hilfe** vollständig und aktuell, mit kyrillischer Schrift;
  einschalten mit `HelpFile = VPA64_RUS.HLP` in der VPA64.INI.
- **Fehlerbehebungen** aus VPA-Linux (Super Spy, Space Dock, Notspeichern,
  Abstürze, INI-Speichern, Ctrl-F10-Farben), Farben der
  PHost-Bauwarteschlange, Einstellung `StickyMouseRange`.

### 4.1.70

- **Slices** (`Shift+B`): Jeder Slice hat seinen eigenen Heimatwelt-Kreis,
  Standard 81 ly. In der Auswahl mit `Strg+L` steht „HW Circle: 81 ly“; `C`
  ändert ihn („Max. Distance“). Angeboten werden die Planeten in diesem Kreis.

### 4.1.69

- **Spielende:** Ist das Spiel aus (planets.nu meldet es, die Siegbedingung
  „alle Planeten“ ist erreicht oder – bei jedem Host – die anderen haben
  weder Planeten noch Schiffe mehr), zeigt VPA64 beim Start den Endstand,
  beim Sieg mit Pokal: „VICTORY IS YOURS!“. Die Suite zeigt das Spiel als
  „gewonnen!“ bzw. „beendet“.
- **Slices** (`Shift+B`): Jede Rasse steht nur noch bei einem Slice; von
  Hand vergebene Rassen und die eigene zuerst. Frachter zählen kaum noch.
  Der Name steht an seinem Kreis, der Zeiger auf dem Namen zeigt das Panel
  mit dem vollen Rumpfnamen.
- **Ctrl+L** (Heimatwelt eines Slices): alle Planeten im Umkreis von
  400 ly; Klick wählt, Doppelklick oder `Strg+Enter` setzt. Die Abfrage
  „Max. Distance“ kommt danach nicht mehr.
- **Kampfaufzeichnung:** Der Sprung führt zum eigenen Schiff, nicht mehr
  in den leeren Raum.

### 4.1.68

- **Super Refit** (Fed): Quantum-Torpedos (planets.nu) werden erkannt;
  vorher wurden die nächstbesten Rohre (z. B. Mark 1) angezeigt.

### 4.1.67

- **Behoben:** Absturz beim Start mit „Read past end of file“ (Fehler 217),
  sobald ein neuer Zug noch nicht in der Datenbank stand.
- **Simulation:** In Spielen ohne Supplies werden produzierte Supplies als
  MC geführt; es wird nichts mehr zum Laden angeboten.
- **Common Mistakes** (`Shift+F11`, Configure): Alle Prüfungen lassen sich
  abschalten, neu S-Seen, S-HypWell, S-Interd und P-Sweep; S-IonStorm
  schaltet jetzt wirklich die S-Drag-Gruppe.
- **Startbildschirm:** alle Texte zentriert, die ganze Versionsnummer
  unterstrichen, mit „64-bit rewrite 2026 by Steffen Frey“.

### 4.1.66

- **Start:** VPA64 beginnt wieder mit dem normalen Bildschirm. Rechts steht
  eine Zeile „Sim plan: Alt-S“ oder „Changes: Alt-S“: Sie sagt, ob du mit
  `Alt+S` den Plan der letzten Simulation oder die Änderungen seit dem Zug
  davor ansehen kannst. Die Seite öffnet sich nicht mehr von selbst.
- **NU-Tabelle** (`F10`, `N`): `+` und `-` blättern durch die Züge (jeder Zug
  wird ab jetzt in der Datenbank gespeichert). `Enter` öffnet die
  Nachrichtenseite (`Alt+D`) dieses Spielers, `P` seine Profilseite. Von
  `Alt+D` geht es mit `F10` oder `N` zurück zur NU-Tabelle (auf der
  Nachrichtenseite mit `F10`).
- **Eigene Nachrichten** (`Alt+D`) zeigen Datum und Uhrzeit, wenn bekannt
  (gesendete mit der Zeit des Sendens).
- **Heimatwelt-Scheiben** (`Umschalt+B`): Steht der Zeiger in einem
  Heimatwelt-Kreis, zeigt das Feld rechts die Scheibe, die Rasse (eigener
  Name, Kartenmarker, erstes oder am häufigsten gesehenes Schiff), die
  Heimatwelt (geschätzt oder festgelegt) und die Tasten. `Strg+K`: Namen
  rechts im Feld eintippen. `Strg+L`: die Heimatwelt aus den Planeten nach
  ihrem Abstand wählen (`Enter` setzt, `Entf` zurück zur Schätzung). Die Rasse
  einer Scheibe wird jetzt auch aus gesehenen fremden Schiffen geschätzt
  (frühester Zug, nächstes Schiff) und so gezeigt: „Lizards? T7 LCC“.
- **Datenbank:** Die Spielgeschichte bleibt in der Datenbank – die NU-Punkte
  jedes Zugs und die Arbeitsdateien des Zugs (Nachrichten der Spieler, Namen
  und Heimatwelten der Scheiben, Diplomatie, Notizen). Liegt nur die
  Datenbank in einem leeren Ordner, stellt VPA64 diese Dateien wieder her.
- Spielerseite: Das Datum der Profile steht oben unter dem Strich.
- Titelzeilen der Bildschirme: Der Strich unter dem Titel geht bis zum
  rechten Rand.
- Was VPA64 in sein eigenes Fenster schreibt, steht auch in `VPA64CON.LOG`
  (die Fenster-Suite zeigt es, während VPA64 läuft).

### 4.1.65

- Bauhof: `-` verkauft keine Teile mehr, die der Bauauftrag der Basis braucht.
- Kampfaufzeichnung (VCR): Der Sprung geht zum richtigen Objekt.
- Punkteseite: Bei „alle Planeten“ steht, wie viele noch fehlen.
- Karte: Die Räumpunkte der Netze erscheinen nur noch in der `Alt+E`-Auswahl.

### 4.1.64

- Prüfseite (`Alt+S`): zuerst Plan gegen echten Zug, dann die Änderungen seit
  dem Zug davor (Schiffe, Planeten, Minenfelder), auch ohne Simulation.
  `Enter` springt zum Objekt, `T` übernimmt die markierten Befehle.
- Kampfsimulator ohne Animation: `S` rechnet 1 bis 10000 Kämpfe und zeigt
  Durchschnittswerte.
- Baubildschirm: Hinweis, wenn das Schiffslimit erreicht ist.

### 4.1.63

- **Wichtig:** Seit 4.1.61 landete die Missionsnummer jedes geänderten Schiffs
  in seinem Molybdän; planets.nu lehnte solche Züge ab („Mol value does not
  match“). Behoben – betroffene Züge neu holen.
- `Alt+E` im Minenfeld: Punkte auch, wenn das Schiff selbst in einem Feld
  steht oder der Weg durch eines führt (nur Warnung); die Punkte aller Felder
  am Zeiger; `Strg+Enter` oder Doppelklick setzt.
- Hilfe (`F1`) wieder richtig; die Symbole der Schiffsliste auf eigener Seite.

### 4.1.62

- Aggregator Class Interdictor: `Alt+E` zeigt je Warp Radius, Massengrenze und
  wie viele fremde Schiffe das Feld festhielte; festgehaltene fremde Schiffe
  rot markiert; ein eigenes Schiff im fremden Feld wird gewarnt.
- Simulation: Das Feld hält auch dort Schiffe fest. `+` startet sie nur mit
  `y`, jede andere Taste bricht ab.
- Kein schwarzes Fenster mehr, während VPA64 rechnet; beim Start steht unten,
  was gerade geschieht.

### 4.1.61

- `Alt+E`: Punkte mit Kurs durch ein anderes fremdes Feld bleiben wählbar, mit
  Warnung und Vorhersage (weggeräumt, geschrumpft oder noch im Weg).
- Simulation: `+` im echten Zug fragt vor dem Start; `Alt+S` zeigt wieder die
  Auswertung.

### 4.1.60

- Hyperjump-Schiff: Die Warpbrunnen-Punkte werden sofort hellblau, sobald das
  Schiff gewählt ist.

### 4.1.59

- Große Netze: rote Räumpunkte bis 1 Lj im Netz, wenn es außen keinen gibt.
- `Alt+E` gilt auch für normale Minenfelder als Auswahl; das Infofeld nennt
  nur noch, was schiefgeht.

### 4.1.58

- Räumpunkte nach der Reihenfolge des planets.nu-Hosts (Zerfall und Treffer
  richtig berücksichtigt); Punkte mit Kurs durch ein fremdes Feld fallen weg;
  hellcyan = zwei Felder auf einmal; die Angaben stehen rechts im Infofeld.

### 4.1.57

- `Alt+E` richtet sich nach dem Mauszeiger: in einem fremden Netz die Auswahl
  der Räumpunkte, in einem fremden Minenfeld der gefahrlose Räumring, sonst
  die Fluchtpunkte. `Alt+W` ist entfallen.

### 4.1.56

- Super Refit: Die Vorschau lässt Teile aus, die ein gleichzeitiger Neubau
  an derselben Basis verbraucht.
- Kampfsimulator: Das Ergebnis steht sofort da, `V` zeigt den Kampf als Film.

### 4.1.55

- Netz-Räumpunkte werden gegen das Netz zur Ankunft des Schiffs geprüft (es
  schrumpft bis dahin).
- Die Simulation startet nicht mehr aus Versehen mit `+`.

### 4.1.54

- Das Mausrad zoomt die Karte, wie `Tab`/`Umschalt+Tab`.

### 4.1.52 – 4.1.53

- Bauschirm: Jede Sonderfähigkeit des Rumpfs hat einen Buchstaben, der eine
  kurze Hilfe öffnet, bei planets.nu mit dem Text von planets.nu (4.1.52);
  die Buchstaben sind grün wie die übrigen Tasten (4.1.53).

### 4.1.51

- Simulation genauer: Basisbefehle nach dem Flug (Tanken, Torpedos laden,
  Reparatur, Kapern), Schleppen über mehrere Züge, Treibstoffverbrauch.

### 4.1.50

- Basisbefehle: `?` in der Befehlsliste erklärt jeden Befehl.
- Simulation korrigiert: Fracht, Kolonisieren, Basisbefehle und mehr.

### 4.1.49

- Diplomatie (`Alt+D`): Ein gelber Briefumschlag zeigt neue Nachrichten eines
  Spielers.

### 4.1.48

- **Zukunftssimulation:** `+` rechnet den nächsten Zug mit deinen Befehlen
  voraus (T+1, T+2 …), `-` geht zurück, `=` zum echten Zug. Kämpfe werden
  geschätzt. Nichts davon wird gesendet.
- Abgleich (`Alt+S`): der echte Zug gegen den Plan; geplante Befehle lassen
  sich übernehmen.

### 4.1.47

- Umlaute in Spielernachrichten werden richtig angezeigt.
- Chat (`Alt+D`): mehrzeilig schreiben; `Strg+Enter` legt die Nachricht in den
  Postausgang.
- Hyperjump: Die Punkte, auf die ein Sprung zum Planeten gezogen wird, sind
  hellblau.

### 4.1.46

- Fluchtpunkte (`Alt+E`) als Auswahl auf der Karte: Pfeile wählen, `Enter`
  setzt.
- Hyperjump (planets.nu): Warnung, wenn der Sprung genau 3 Lj neben einem
  Planeten endet und nicht zu ihm gezogen wird.
- Ladedialog: Die Entwicklung der Kolonisten steht wieder da.

### 4.1.43 – 4.1.45

- Wer sieht wen nach den planets.nu-Regeln, mit Nebel und Tarnung (4.1.43).
- `Umschalt+B`: Sensor Sweep hellrot, Sweep-Kreis nur bei Mission Sensor Sweep
  (4.1.44); tatsächliche und mögliche Sweep-Ränder der eigenen Schiffe
  (4.1.45).

### 4.1.42

- `Alt+D`: Was du schreibst, wird eine normale ausgehende Nachricht (`F3`).
- Profilseite: „Played with you“ in festen Spalten.
- `Umschalt+B`: was die Gegner sehen (Scan und Sensor Sweep) und was du siehst;
  `Strg+K` benennt eine Heimatwelt-Scheibe.
- `Umschalt+F11`: neue Einträge S-Seen (eigenes Schiff in Sicht eines
  Gegners) und P-Sweep (eigener Planet kann auffallen).

### 4.1.41

- `Alt+D`: Wer schon mit dir gespielt hat, steht weiß; die Profilseite zeigt
  die gemeinsamen Spiele.
- `Umschalt+B`: Die Scheiben bekommen Rassen (aus Kartenmarkern oder den dort
  gesehenen Planeten).

### 4.1.40

- Neue Kartenebene `Umschalt+B` (planets.nu): Heimatwelt-Scheiben bei
  „Heimatwelten im Kreis“ – eine Schätzung für den Anfang und für
  Grenzverhandlungen.

### 4.1.38 – 4.1.39

- Diplomatie: Die eigene Zeile bleibt rechts leer (4.1.38).
- `F10` und `Alt+D` wechseln direkt ineinander (4.1.39).

### 4.1.37

- planets.nu: Nachrichten aus dem Postausgang (`F3`) werden beim Hochladen
  wirklich verschickt (vorher kamen sie nie an).
- Eigene gesendete Nachrichten bleiben in allen Zügen sichtbar.

### 4.1.36

- Punkteschirm (`F10`): Countdown der Siegbedingung.

### 4.1.35

- Diplomatie: Du hast selbst eine Zeile (öffentliche und eigene Nachrichten).
- Nachrichten erscheinen nur noch einmal, nach der Zeit geordnet.

### 4.1.34

- Spielerprofile: `Alt+D` zeigt eine Einschätzung jedes Mitspielers
  (1–5 Sterne), `P` seine Profilseite.

### 4.1.31 – 4.1.33

- Schiffe aller Rassen ansehen mit `Alt+B` (vorher `Umschalt+B`), nach
  Techstufe sortiert; bei planets.nu alle Rümpfe, die eine Rasse bauen darf.
- Die Rumpfzeile im Baubildschirm nennt auch „Cloak“.

### 4.1.30

- `Strg+O`, `Strg+U` und `Strg+W` gibt es in VPA64 nicht mehr; diese
  Einstellungen änderst du in der Suite mit `[O]`.
- Baubildschirm (planets.nu): die Sonderfähigkeiten des Rumpfs in Blau.
- Planetenfenster: Das Einkommen steht gelb, wenn der Planet schon das
  Höchste zahlt (5000 MC).
- Hilfe ergänzt; Bildschirmschoner nach 5 Minuten.

### 4.1.29

- Aggregator Class Interdictor (planets.nu): Feld auf der Karte, Warnungen am
  Schiff und in `Umschalt+F11`.
- Gehärtete Minen der Robots werden beim Räumen mit Jägern beachtet.
- Fluchtpunkte (`Alt+E`): einem Verfolger am selben Ort entkommen und ein
  Schleppen brechen.
- Neue Hilfeseite „Ship warnings“.

### 4.1.28

- Anzeigefehler in Planeten-, Fracht- und Schiffsanzeige behoben.

### 4.1.27

- Ionensturm-Drift wird vorausberechnet; `Alt+I` verschiebt den Wegpunkt
  gegen die Drift; Warnungen am Schiff und in `Umschalt+F11`.

### 4.1.26

- Absturz von `Umschalt+F11` in planets.nu-Spielen mit Ionenstürmen behoben.

### 4.1.25

- VPA64 findet seine Dateien auch, wenn die Suite in einem tiefen Ordner
  liegt; fehlt eine Datei, nennt es die durchsuchten Ordner.
- `RESOURCE.PLN` (Schiffs- und Planetenbilder) liegt bei.

### 4.1.24

- Punkteschirm: Hinweis auf die Taste `N`; eigene Hilfeseiten für NU-Tabelle,
  Diplomatie, Nachrichten und Vorteile.

### 4.1.23

- NU-Tabelle: Punktzahl, Sieg-Boni und das nächste Ziel; `A` zeigt die
  Vorteile jeder Rasse.

### 4.1.22

- Neue NU-Punktetabelle (`F10`, `N`).
- `Alt+D`, `Enter` auf einem Spieler: alle Nachrichten mit ihm; Nachrichten
  schreiben und eigene Notizen zu jedem Spieler.

### 4.1.21

- Neuer Diplomatieschirm (`Alt+D`, planets.nu): Beziehungen ansehen und
  anbieten.

### 4.1.20

- Punkteschirm (planets.nu): Fight or Fail und der Stand der Siegbedingung.

### 4.1.19

- Kampf (planets.nu): Gunboat-Staffeln kämpfen weiter, bis der letzte fällt;
  Schildgeneratoren im Simulator.

### 4.1.16 – 4.1.18

- Randmax-Zeile am Planeten: zeigt die Zeile der `randmax.ini` (4.1.16, „R+“
  ab 4.1.17); mit `K` änderst du sie und hältst sie fest („keep“) oder gibst
  sie der Automatik zurück (4.1.18).

### 4.1.15

- Kampf (planets.nu): die Kampfwerte des Hosts; aufgezeichnete Kämpfe laufen
  mit genau den Werten von planets.nu. Simulator: Faschisten, Staffeln und
  weitere planets.nu-Regeln.

### 4.1.14

- planets.nu: Strahlung der Sternhaufen, strahlungsgeschützte Basen, echte
  Wurmlöcher auf der Karte und Warnungen zur Mission „Enter Wormhole“.

### 4.1.10 – 4.1.13

- Trümmerscheiben lassen sich anklicken (4.1.10 bis 4.1.13).
- Schwarzes Loch: erlaubter Warp je Abstand im Infofeld (4.1.10).
- Quantum-Zeile im Bauschirm nur, wenn baubar (4.1.11); Regeln für amorphe
  Natives und Kristalle (4.1.11).
- Kleinere Anzeigefehler behoben (4.1.12, 4.1.13).

### 4.1.9

- Planetenvorhersage nach den planets.nu-Regeln (Natives im Nebel,
  Überbevölkerung, Planetoiden).

### 4.1.8

- Gelbe Zeile am Mauszeiger: Strahlung, Sichtweite im Nebel, Ringe des
  Schwarzen Lochs.

### 4.1.7

- Schwarze Löcher: Warnungen für Hyperjump, Chunnel, jeden Zug auf dem Weg
  und Minenlegen.

### 4.1.5 – 4.1.6

- Die Karte rollt am rechten Rand nicht mehr über dem Infofeld weiter;
  `Umschalt`, `Strg` und `Alt` werden sicher erkannt (4.1.5).
- Der Kreis eines angeklickten Nebels verschwindet wieder (4.1.6).

### 4.1.4

- planets.nu: Planetoiden haben keinen Warp-Well.

### 4.1.3

- Kampfsimulator an den planets.nu-Client angeglichen (Torpedotreffer,
  Fregatten, Trägerbonus, Web-Immunität).

### 4.1.1 – 4.1.2

- Sternkarte von planets.nu mit `Umschalt+K`: Sternhaufen, Nebel, Schwarze
  Löcher, Trümmerscheiben; Warnungen am Schiff; neue Einträge in
  `Umschalt+F11`; Regeln für Planetoiden.

### 4.1.0

- planets.nu: Quantum-Torpedos und -Rohre im Lager der Sternenbasis.
- Die Datenbank hat Version 8. Zurück zu VPA64 4.0.x geht es danach nicht
  mehr – vorher sichern.

### 4.0.29

- planets.nu: 11 Torpedoarten auf den Schiffen; Kampfsimulator mit den Regeln
  der Standard-Spiele; Hiss nur auf eigenen Rümpfen; Web-Immunität der
  Kristalle.

### 4.0.28

- planets.nu: Web-Minenfelder räumen, ohne getroffen zu werden (Punkte auf
  der Karte, Zeile am Schiff).

### 4.0.26 – 4.0.27

- Vorschau „Beam'd“ für alle Rassen, auch beim Entladen von Megacredits.
- Ladefeld richtig; die Zehnertastatur geht.

### 4.0.22 – 4.0.25

- Eigenes Programmsymbol (4.0.22, neu gezeichnet 4.0.25); Versionsnummern mit
  Punkt statt „a“ (4.0.25).
- Umlaut-Tasten und `AltGr`-Zeichen gehen (4.0.24).
- Vorschau im Schiffsfeld gleich beim Anwählen richtig (4.0.23).

### 4.0.20 – 4.0.21

- planets.nu: Host-Einstellungen kommen direkt aus den Spieldaten (4.0.20).
- Nach dem Beenden kommen keine verspäteten Tasten mehr an (4.0.21).

### 4.0.19

- Nicht gesehene Minenfelder erscheinen gealtert (geschätzt).

### 4.0.17 – 4.0.18

- Startzeile: „Rewrite (C) 2026 by Steffen Frey (Quapla)“ (4.0.17).
- Schalter `/FF`: Vollbild über den ganzen Bildschirm (4.0.18).

### 4.0.16

- Gemeinsame Dateien werden an vier Stellen gesucht (siehe oben „Wo VPA64
  Dateien sucht“).

### 4.0.13 – 4.0.15

- Vollbild mit `/FS` oder `/FI`, `Alt+Enter` wechselt jederzeit (4.0.13,
  4.0.15).
- Schnellere Kampfanimation, Ton über die Soundkarte, Kampfregeln von
  planets.nu (4.0.13).
- Die Karte rollt ruhiger (4.0.14); gehaltene Pfeiltasten verlieren das
  gewählte Objekt nicht mehr (4.0.15).

### 4.0.11 – 4.0.12

- planets.nu: Sondermissionen und Basisbefehle mit Namen; angeboten wird nur,
  was der planets.nu-Client auch anbietet.

### 4.0.8 – 4.0.10

- Schiffsbilder im Baubildschirm und in der Kampfaufzeichnung (4.0.10).
- Die Umwandlung alter Datenbanken bricht nicht mehr ab (4.0.9).
- planets.nu: Sondermissionen und Basisbefehle als Nummer eingeben (4.0.8).
- Die Karte rollt nicht mehr ungewollt (4.0.8, 4.0.10).

### 4.0.6 – 4.0.7

- Zwei Abstürze im Frachtfenster behoben (4.0.6).
- Großes Fenster: VPA64 startet so groß, wie es auf den Bildschirm passt;
  `/W` für das kleine Fenster (4.0.7).

### 4.0.5

- Alle Dateien heißen jetzt `VPA64…`; die Dateien des alten VPA werden einmal
  übernommen und nie verändert, beide kommen sich nicht in die Quere.

### 4.0.2 – 4.0.4

- Zwölf Rassen mit Horwasp, auch als Primärfeind wählbar (4.0.2, 4.0.4).
- Planeten bis 2047, 232 Rumpftypen, neues Datenbankformat mit einmaliger
  Umwandlung (4.0.3).

### 4.0.1

- Schiffsnummern bis 2047 statt 999.

### 4.0.0 (erster 64-Bit-Port)

- VPA64 ist die 64-Bit-Fassung des VGA Planets Assistant 3.x für Windows.
- Läuft auf aktuellem 64-Bit-Windows, ohne DOS-Emulator.
- Dieselben Spieldateien und dasselbe Datenbankformat wie bisher.
- Eigenes Fenster statt DOS-Bildschirm.
- Mehr Schiffe (siehe 4.0.1).
- Rewrite (C) 2026 by Steffen Frey (Quapla).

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
