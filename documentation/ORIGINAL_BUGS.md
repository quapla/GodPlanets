# Fehler und historisches Verhalten des Originals

**Seit 1.0.0 gilt der Quellstand VPA64 4.1.85.** Dort sind B1–B6, B8, B9, B11–B16, G1–G14, G16–G19, U5 und C9 behoben. Mit 1.0.1 behoben: Techstufen in Alt-B, Tow mit zurückgenommenen MC, Disruption Field, Cyborg-Steuergrenze, Besitzer bei mehrfachen Rassen (siehe CHANGELOG). Die Beschreibungen unten nennen das Verhalten und die Zeilen von 4.1.78.

Stand der Beschreibungen: VPA64 4.1.78, Quellen `orig/src78`. Gesammelt aus dem Lesen des Codes, den Kommentaren der Autoren, `README.txt`, `README-development.txt` und `change.txt`. Die Liste ist nicht vollständig; sie enthält nur, was belegt werden konnte.

| Kategorie | Bedeutung |
|---|---|
| A | Fehler der Godot-Portierung |
| B | Fehler im Original (auch die Nummern G…) |
| C | historisch beabsichtigtes oder nachgebildetes Verhalten |
| D | bewusste Kompatibilität (64-Bit-Zeiger in VPA64NOTn.DAT, Turbo-Pascal-Speicherlayout, Mersenne-Twister von Free Pascal) |
| U | ungeklärt |

Neue Fehler werden hier gesammelt und in GodPlanets behoben; das VPA64-Projekt ist abgeschlossen. Vergleichsgrundlage der Tests ist das unveränderte 4.1.85.

Grundregel: Nichts davon wird still korrigiert. „Übernehmen" heißt, der Port verhält sich gleich. Wo das Original fremden Speicher verändert, ist Gleichheit nicht möglich; dann steht dabei, was der Port tun soll.

## Sicherheit und Datenverlust (zuerst lesen)

| Nr. | Folge | Stand im Port |
|---|---|---|
| G6 | c2nu: Bei „Transfer Schiff zu Schiff" fehlten Ziel, Warp, Mission und Friendly Code im Upload. | **behoben** in c2nu 0.4.43, Port und Perl |
| G9 | c2nu: Kennwort und API-Schlüssel gingen unverschlüsselt über http. | **behoben** in c2nu 0.4.43: https mit Zertifikatsprüfung |
| G4, G13, G14, G17 | Das Original stürzt bei bestimmten Tasten ab, nicht gespeicherte Befehle sind verloren. | G13, G14, G17 behoben, auch als Korrektur für VPA64; G4: Port läuft weiter |

## A – Fehler der Portierung (gefunden und behoben)

| Nr. | Fehler | Behebung |
|---|---|---|
| A1 | Lange Texte bei ungültigem Längenbyte (Empfängerwahl der Nachrichten) wurden nicht auf die Parameterlänge gekürzt. | `rt::sv` kürzt wie Free Pascal; Szene `editor` 11/11 gleich |
| A2 | Sinus, Kosinus, Arkustangens, Exp und Ln kamen aus der C-Bibliothek. Das letzte Bit wich vereinzelt ab; Karte und Kreise konnten um einen Bildpunkt verrutschen. | `compatibility/rt_math.cpp` bildet genmath.inc von Free Pascal nach; 3,2 Mio. Werte bitgleich (`tests/rt/mathf.pas`) |

## B – Fehler im Original

| Nr. | Thema | Verhalten | Stelle | Umgang im Port |
|---|---|---|---|---|
| B1 | Kurvenschalter 9 greift neben das Feld | F6: Taste 9 schaltet `show[9]`, das Feld hat nur 8 Plätze. Es wird Speicher hinter dem Feld verändert. | plansim.pas:1302 | Taste 9 ohne Wirkung lassen und protokollieren; das Überschreiben ist nicht nachbildbar. |
| B2 | Rechner: jede Sondertaste löscht | Alt+C prüft Entf als `chr(0)`. Alle erweiterten Tasten (Pfeile, F-Tasten) haben das Low-Byte 0 und löschen die Rechnung. | vpa4.pas:1891 | Übernehmen. |
| B3 | Rechner: Division durch 0 | `var1 div mynum` ohne Prüfung; `5/` und Enter bricht das Programm mit Laufzeitfehler 200 ab. | vpa4.pas:1874 | Als Laufzeitfehler mit dem normalen Notsichern behandeln, nicht als Absturz des Prozesses. |
| B4 | Vorschau einer neuen Basis springt falsch zurück | Nach der Vorschau steht `force:=mylock and LockP` statt `or`. Das Ergebnis ist 0 oder $0800, nicht der Planet. | building.pas:1538 | Übernehmen. |
| B5 | KORE-Datei bleibt offen | Stammt KOREn.DAT aus einer anderen Runde, springt die Minenschleife mit `Continue` weiter, ohne zu schließen. | vpainit.pas:1078 | Ohne sichtbare Folge; im Port darf geschlossen werden. |
| B6 | Datenbank bleibt bei Fehlern offen | `LoadTurnData` verlässt die Schleifen bei ungültiger Nummer mit `Exit` ohne `Close`. | vpadata.pas:2449 | Übernehmen, Datei im Port schließen. |
| B7 | CONTROL.DAT überlappt ab Planet 501 | Planeten liegen ab 2000, Basen ab 4000, je 4 Byte. Ein Planet über 500 überschreibt die Summen der Basen, eine Basis über 500 liegt im Bereich der Schiffe über 500. | vpadata.pas:4743 | Übernehmen. Randmax lässt Nummern über 500 dagegen aus (rand_io.pas, `computeracecontrol`). |
| B8 | Menü: Taste 0 trifft die elfte Zeile | 1..9 wählen Zeile top..top+8, 0 wählt top+10. Die zehnte Zeile ist über Ziffern nicht erreichbar. | screen.pas:763 | Übernehmen. |
| B9 | Teleport nur bis Planet 499 | Die Bedingung lautet `<500`; Planet 500 und höhere sind ausgenommen. | vpa2.pas:6851 | Übernehmen. |
| B10 | Warpkreise prüfen das falsche Schiff | `DrawWarpShip(ship)` liest `lship`. Im Quelltext selbst mit FIXME vermerkt. | vpa3.pas:3382 | Übernehmen. |
| B11 | Hilfe nennt einen ungültigen Schalter | `/?` nennt `/F` (ohne Vorhersage). Angenommen werden nur /FS, /FI, /FF; `/F` beendet das Programm mit „Invalid parameter". Am Original geprüft (VPA64CON.LOG). | vpainit.pas:99 | Übernehmen. |
| B12 | Meldung nennt 11 statt 12 Völker | Bei einem Argument mit mehr als zwei Zeichen steht „Race = 1..11", sonst „1..12". Am Original geprüft (VPA64CON.LOG). | vpainit.pas:85 | Übernehmen. |
| B13 | Baupunkte alter Runden nach erneutem Speichern | `ReadTurnList` sieht PBPS nur als ersten Block. Wird eine Runde ein zweites Mal gespeichert, stehen die erhaltenen Blöcke VCRS, IMSG und MSGO davor. Die Punkteseite kennt die Werte dann erst, wenn die Runde geladen ist. | vpadata.pas:2211 | Übernehmen (Dateiformat). |
| B14 | Randmax: letzte Zeile ohne `***` | Die Schleifen für Teil 1 und 2 enden bei Dateiende, bevor die zuletzt gelesene Zeile verarbeitet ist. Endet die Datei ohne `***`, geht die letzte Planetenzeile verloren. | randmax.pas:286 | Übernehmen. |
| B15 | Randmax: Warnung bleibt aus | `rm_DumpDefaultIni` benennt randmax.ini erst um und prüft dann, ob es sie gibt. Die Meldung „already exists" kann nur kommen, wenn das Umbenennen scheitert; `chdir(lOldPath)` benutzt dann eine nicht gesetzte Variable. | randmax.pas:386 | Übernehmen. |
| B16 | Zeiger in Dateien | VPA64NOTn.DAT und VPA64STAn.DAT enthalten 8 Byte breite Programmzeiger, obwohl README-development.txt das verbietet. Dateien von VPA bis 3.83a werden falsch gelesen. | extfeat.pas:3667 | Breite 8 beibehalten, Wert beliebig (0), sonst sind Dateien des Originals unlesbar. |

## C – Historisches Verhalten und Grenzen

| Nr. | Thema | Verhalten | Stelle | Umgang im Port |
|---|---|---|---|---|
| C1 | Kampf THost: Strahlen 11 bis 20 | Der Kommentar nennt den Fehler des Host-VCR: bei Schild 100 werden nur 10 Strahlen geladen. VPA bildet ihn nach und führt 20 Rohre statt 10. | tcombat.pas:412 | Bitgenau übernehmen, sonst stimmen die Kämpfe nicht. |
| C2 | Zufall im Kampf | Feste Tabelle mit 119 Werten, Rundung über `Trunc(x + 0.5)`. | tcombat.pas:482 | Übernehmen, auch die Rechengenauigkeit. |
| C3 | Letztes Byte der Änderungsliste | Beim Speichern wird das letzte Byte von `Changed` nicht geprüft; bewusst wie in der DOS-Fassung. | vpaexit.pas:548 | Übernehmen. |
| C4 | Seriennamen entschlüsseln | Beim Zurücksetzen verdeckter Schiffsnamen entscheidet der letzte Treffer im Block, ob geschrieben wird. | rst_trn.pas:114 | Übernehmen. |
| C5 | Linksklick als Enter | Bei gesperrter Maus wirkt jeder Linksklick wie Enter. | mouse.pas:107 | Übernehmen. |
| C6 | Esc macht nichts rückgängig | Bei Steuer, Minen, Kauf und Fracht beendet Esc wie Enter. Das Zurücksetzen ist auskommentiert. | vpa4.pas:226 | Übernehmen. |
| C7 | Reichweitenbild abgeschaltet | `DrawShipRange` verlässt sich sofort: „formulas totally wrong!". | vpa2.pas:1349 | Übernehmen, nicht reparieren. |
| C8 | Grußtexte fehlen | `WriteGreeting` endet sofort, die Tabelle aus greets.asm wurde nicht übernommen. | vpaexit.pas:626 | Übernehmen. |
| C9 | Timer springt um Mitternacht | `Timer` zählt Ticks seit Mitternacht wie das BIOS. Bildschirmschoner und Cursorblinken, die auf `Timer > t0 + n` warten, stehen nach Mitternacht still, bis eine Taste kommt. | tpcompat.pas:183 | Übernehmen. |
| C10 | Kartengröße aus übertragener pconfig.src | Eine per UTIL.DAT gesendete Karte wird erst beim nächsten Start wirksam, weil `MapInit` vorher läuft. Im Quelltext und in change.txt beschrieben. | config.pas:766 | Übernehmen. |
| C11 | Texte ohne CR LF | VPA64.MSG und INI-Dateien im UNIX-Format werden bemängelt. | config.pas:523 | Übernehmen; Laufzeitdateien mit CR LF ausliefern. |
| C12 | Winplan999 und SHIPXY | Schiff 501 wird verworfen, wenn die Koordinate wie ein Datum aussieht. | vpainit.pas:863 | Übernehmen. |
| C13 | Randgen: Pi = 3.14, Ganzzahlen laufen über | Randgen64 bildet die 16- und 32-Bit-Abschneidungen des C++-Programms ausdrücklich nach. | randgen64.pas:48 | Übernehmen, Prozess bleibt eigenständig. |
| C14 | Minenfelder über 500 | Tabelle für 2047, KORE, Meldungen und mehrere Schleifen rechnen mit 500. | README-development.txt:82 | Übernehmen. |
| C15 | Volk 12 unvollständig | Punkte, IArr11-Einstellungen und weitere Tabellen kennen 11 Völker; Startmeldung weist darauf hin. | README-development.txt:106 | Übernehmen. |
| C16 | Simulation rechnet vieles nicht | Nicht berechnet werden Minenräumen, Minentreffer, Tarnen, neue Eingeborene, Meteore, Zufall, feindliche Befehle. | SIMULATION-SPECIFICATION.txt:152 | Übernehmen. |

## U – Ungeklärt

| Nr. | Thema | Verhalten | Stelle | Umgang im Port |
|---|---|---|---|---|
| U1 | lfm-Aktionen in der Vorschau | FIXME im Quelltext: „lfm actions try to get 325-Minerals from planet". Ob das ein sichtbarer Fehler ist, wurde nicht geprüft. | building.pas:2202 | Übernehmen. |
| U2 | Zeile „Quantum" im Bauschirm | Die elfte Zeile liegt auf der Kostenzeile und verdeckt Text. Vom Autor als bekannt geführt. | README.txt:1182 | Im Bild nachstellen; Stelle im Code noch nicht zugeordnet. |
| U3 | Kanonenbootgeschwader kämpft erneut | Vom Autor beobachtet, nicht nachgestellt. | README.txt:1094 | Offen. |
| U4 | Fracht Schiff zu Schiff | Kommentar: „SHIP/SHIP crashes … No Planetinfo". Der betroffene Zweig ist auskommentiert. | vpa3.pas:2421 | Prüfen, ob der Absturz noch erreichbar ist. |
| U5 | Überdrehen bei unbegrenztem Treibstoff | Kommentar „Bug or Feature?" | vpa2.pas:4346 | Übernehmen, unklar. |
| U6 | PHost: Schleppen im Treibstoffmodell | „in PHost 4, it can" | vpadata.pas:3477 | Übernehmen, unklar. |
| U7 | Minenfeldverfall und KORE | Unklar, ob PHost die gleiche Reihenfolge hat. | vpainit.pas:1107 | Übernehmen. |
| U8 | Schleife „should't be on 500" | Kommentar von Quapla; der Code läuft schon bis 2047. Der Kommentar ist vermutlich überholt. | vpadata.pas:2247 | Nichts zu tun. |
| U9 | TRN gegen einen Host | Laut Autor nie gegen einen Host geprüft, besonders nicht im WinPlan-Format. | README.txt:18 | Byteweise mit dem Original vergleichen, mehr ist hier nicht belegbar. |
| U10 | Fremdes Windows | Laut Autor nur unter Wine gelaufen. | README.txt:20 | Offen. |

## Im Original bereits behoben

Diese Fehler der DOS-Fassung sind in 4.1.78 korrigiert und dürfen nicht wieder eingebaut werden:

- STORM.NM fehlte: der alte Code überschrieb den Zeiger (vpainit.pas:298).
- Schiffsnummern außerhalb der Tabelle beschrieben fremden Speicher (vpainit.pas:388, 806).
- „Last built" wurde nur zur Hälfte geladen (Kommentar in `LoadTurnData`, vpadata.pas).
- Umschalt+F11 las leere Ionenstürme (vpa4.pas, Kommentar 4.1.26).
- Sicherung nach Absturz in einem Menü (vpaexit.pas:676).

## Beim Vergleich mit GodPlanet gefundene Fehler des Originals (Kategorie B)

| Nr. | Thema | Verhalten | Stelle | Umgang im Port |
|---|---|---|---|---|
| G1 | F10-Tabelle beim ersten Zug | `sc0` wird ausgewertet, obwohl es ohne Vorzug nie gesetzt wird; je nach Stapelinhalt erscheinen Völker mit lauter Nullen. | scores.pas:300 | **Behoben:** `sc0` wird auf 0 gesetzt. |
| G2 | F6, Verlauf | `FillChar(r,11,…)` in ein Feld mit 8 Plätzen, überschreibt 3 Byte des Stapels. | plansim.pas:954 | **Behoben:** `SizeOf(r)`. |
| G3 | Unbekannter Schlüssel in VPA64.INI | Der Liste `CGExtKeyNames` fehlt das zweite Leerzeichen am Ende, die Suche läuft in fremden Speicher. | extfeat.pas:223 | **Behoben:** Leerzeichen ergänzt. |
| G4 | Nil-Zugriffe | Tasten wie `n`, `+` auf einem Planeten ohne Daten lesen über `nil`. Im Win64-Original „General Protection Fault“ und Programmende. | vpa2.pas (Main), vpa3.pas:3264 | Zugriff geht in einen leeren Ersatzblock, das Programm läuft weiter (rt::nn). |
| G5 | KOREn.DAT | 23 Füllbytes sind zufälliger Speicherinhalt („skip +7 bytes“, „skip +16 bytes“). | rst_trn.pas:915, 954 | Inhalt ebenfalls bedeutungslos, daher nicht bytegleich. |
| G10 | Empfängerwahl der Nachrichten | `CRStr[msgtype]` wird bei Antworten mit 0 gelesen, das Feld beginnt bei 1; angezeigt wird zufällig „Message“ aus dem Speicher davor. | messages.pas:1118 | Gleiches Speicherlayout, gleiche Anzeige. |
| G11 | Planet „next turn“, Zeile Fighters | `tr[12]` wird nie auf 0 gesetzt (Schleife bis 11). Das Original zeigt z. B. „Fighters : -20128“. | building.pas:3501 | **Behoben:** Schleife bis 12. |
| G12 | Schwarze oder gepunktete Linie über der Karte | Wird ein Ionensturm aus einer Nachricht gelesen, bleiben seine früheren Orte dem Zufall überlassen (Stapelinhalt). `DrawPath` zeichnet eine Linie dorthin. | msgread.pas:1104 | **Behoben:** neue Stürme ohne Vorposition, bekannte behalten sie. In vorhandenen Datenbanken verschwinden falsche Orte nach zwei Runden. |
| G13 | Taste `o` auf einem Planeten ohne Daten | Zugriff über nil, Programmende mit EAccessViolation. | vpa3.pas:3319 (OKShip) | **Behoben:** ohne Planetendaten geht `o` zum nächsten eigenen Planeten. |
| G14 | Fremdes Schiff mit unbekanntem Rumpf anklicken | `Hulls[-1]` wird gelesen, EAccessViolation, Programmende. | vpa2.pas:4762 (ShipInfo) | **Behoben:** Abfrage `hull>0`. |
| G15 | WinPlan-Nachrichten | Ob die Anforderung von PCONFIG.SRC in MESS35n.DAT stehen bleibt oder schon in MESSn.DAT übernommen ist, hängt nur an der Dateizeit (2-Sekunden-Raster). Kommt auf beiden Seiten vor. | messages.pas:1912 | gleich |
| G16 | Simulator, Vergleich über alle 119 Startwerte ohne gewählte Schiffe | Ausgewertet werden unbelegte Werte; angezeigt werden zufällige Zahlen für „Captured“. | vcs.pas:1611 | **Behoben** in 4.1.84: nur mit zwei Gegnern. |
| G17 | Tasten `n` und `b` auf einem Planeten ohne Daten | Zugriff über nil, Programmende. | vpa2.pas:6836, 6718 | **Behoben.** |
| G18 | Planet ohne bekannten Besitzer, Spalte „Extr“ | Farbe grün/gelb hängt an einer nie belegten Variable. | vpadata.pas:2821 | **Behoben:** grün; gelb nur, wenn der Kern die Förderung begrenzt. |
| G19 | Schiffsschirm: Transferziel, über das keine Daten vorliegen | `TTurn^.data^.ship[TSh]^.owner` bei nil: EAccessViolation, Programmende (4.1.81, gefunden mit erfundenem Spiel). | vpa2.pas:4953 (ShipInfo) | **Behoben** in 4.1.84. |
| G20 | planets.nu, eigenes Schiff mit unbekanntem Auftrag (−1) | `SayMission` belegt `NU` nur bei Auftrag ≥ 0. Je nach Stapelinhalt wird beim zweiten Ansehen aus −1 der Auftrag 899; danach stehen Feind und Kurslinie da. Gefunden mit erfundenem Spiel, Szene `ship5`. | vpa2.pas (SayMission, 4.1.85) | Im Port bleibt es bei −1. |
| G6 | c2nu: Transfer Schiff zu Schiff | `maketurn` bricht den Schiffsbefehl nach `TransferMolybdenum` ab; Ziel, Warp, Mission und Friendly Code fehlen dann im Upload. | c2nu.pl (maketurn) | **Behoben** in 0.4.43. Vorräte gingen dort als 0 hinaus, ebenfalls behoben; Megacredits (+900) gehen jetzt mit an das Zielschiff statt abgeworfen zu werden. |
| G7 | c2nu: Umlaute in Befehlen | werden als CP437 statt UTF-8 gesendet. | c2nu.pl | Behoben in 0.4.43. |
| G8 | c2nu: Hilfe | nennt `--backups=`, erkannt wird `--backup=`. | c2nu.pl | Behoben in 0.4.43. |
| G9 | c2nu: Übertragung | Kennwort und API-Schlüssel gehen über unverschlüsseltes http. | c2nu.pl | **Behoben** in 0.4.43. Ausweg: `--api=http://…`. |

