# Übergabe an VPA64

Laufende Liste zum Nachziehen in VPA64 (Stand dort: 4.1.85, c2nu 0.4.45, Suite 0.46/0.60). Neueste Fassung oben.
Die C++-Dateien haben Namen, Aufbau und Kommentare der Pascal-Units: `vpa/src/Building.cpp` = `building.pas`.

## V1.0.27

| Nr. | Änderung | Stelle | Für VPA64 |
|---|---|---|---|
| 1.0.27-1 | Minensimulation: Error 207, wenn ein Feld beim Legen ganz explodiert | building.pas `MineSim`, Phase 5 | Fehler |
| 1.0.27-2 | planets.nu: ohne Registrierung nur Tech 6 | vpainit.pas nach `ReadData`: `SWPlan` | Fehler |
| 1.0.27-3 | FIZZ.BIN als Registrierung, nach REG.KEY und PLANETS.EXE | rst_trn.pas `CheckPlanetsRegistration` | sollte |
| 1.0.27-4 | Wegpunkt: zweites Mal genau auf den Planeten, Ebene G | vpa2.pas `SetWayPoint` | sollte |
| 1.0.27-5 | Rechner: Preise in Spalten | vpa4.pas `MyCalc` | sollte |

## V1.0.25

| Nr. | Änderung | Stelle | Für VPA64 |
|---|---|---|---|
| 1.0.25-1 | Drift erst ab 150 MeV, 140 bis 149 wachsend nur als Hinweis | vpadata.pas `IonDragAt`, `IonDrags`, extfeat.pas | Fehler |
| 1.0.25-2 | Alt+I: Linie, Ziel, Warnungen; Räum- und Fluchtpunkte ab Ende der Drift | extfeat.pas, vpa2.pas | sollte |
| 1.0.25-3 | PHost: doppelter Zerfall beim Zeichnen der Minensimulation | building.pas `MineSim` | Fehler |
| 1.0.25-4 | Freundcodes je Host (F12), `con` und `LFM` nicht bei planets.nu | phdiplo.pas, Hilfe | sollte |

## V1.0.24

| Nr. | Änderung | Stelle | Für VPA64 |
|---|---|---|---|
| 1.0.24-1 | Räumreichweite: ganzzahliger Radius, NU unter 5 lj statt bis knapp 6 | building.pas `MineSim`, vpa2.pas | Fehler |
| 1.0.24-2 | Sturm über der Feldmitte je Host | building.pas `MineSim` | Fehler |
| 1.0.24-3 | Plündern: Ladung doppelt, Rundung, tote Eingeborene aus Kolonisten | building.pas 13a, vpadata.pas `CalcMaxPop` | Fehler |
| 1.0.24-4 | `CalcMassMove` ohne Startwert, Sturm mit 0 MeV, RGA PHost +40 | vpadata.pas, msgread.pas, building.pas | Fehler |
| 1.0.24-5 | Warnung Super Refit mit zu kleinem Warp, F12 Freundcodes | NuRules, screen.pas | sollte |

## V1.0.23

| Nr. | Änderung | Stelle | Für VPA64 |
|---|---|---|---|
| 1.0.23-1 | Alt+E zum Räumen für alle Hosts, Reichweiten aus der Hosteinstellung | vpa2.pas `WebAltE`, `FieldRange` | sollte |
| 1.0.23-2 | Eigenes Räumen dieses Zugs verkleinert das Feld vor der Punktwahl | vpa2.pas `CalcOwnSweep`, `SweepSpot`, `StartField`, `FieldPoints` | Fehler |

## V1.0.22

| Nr. | Änderung | Stelle | Für VPA64 |
|---|---|---|---|
| 1.0.22-1 | Sondercodes bei NU in jeder Schreibweise | alle Vergleiche mit fcode | Fehler |
| 1.0.22-2 | `dmp` bei NU ohne Rümpfe, 100 % | building.pas Schritt 9 | Fehler |
| 1.0.22-3 | Torpedonamen auf 6 Zeichen gekürzt | vpainit.pas `LoadPlanetsData` | sollte |
| 1.0.22-4 | Höchstzahl Hisssss, Rest der elften Zeile im Bauschirm | vpadata.pas, building.pas | Fehler |
| 1.0.22-5 | Terraforming nie gerechnet und falsche Richtung (alle Hosts) | building.pas Schritt 12a | Fehler |
| 1.0.22-6 | growth wie Randmax, growth+, Steuerregeln je Planet | manager.pas | sollte |
| 1.0.22-7 | Räumen: Sturm über der Feldmitte | building.pas `MineSim` | Fehler |
| 1.0.22-8 | Chunnel im Stabilisierungsfeld, Hives | vpadata.pas `ChunnelDistOK` | kann |
| 1.0.22-9 | Neue Prüfungen und Campaign-Regeln | neues Modul NuRules.cpp | kann |
| 1.0.22-10 | Wer kennt wen | c2nu.pl, scores.pas | kann |

## V1.0.21

| Nr. | Änderung | Stelle | Für VPA64 |
|---|---|---|---|
| 1.0.21-0 | Störfeld gegen Hypersprung und Chunnel: Warnung am Schiff | vpadata.pas `InterdictInfo` | sollte |
| 1.0.21-1 | Bild des Interdictors | PICTURES.GP | nur Godot |
| 1.0.21-2 | Natives Typ 10 = Botanical, Wachstum mal 2, Höchstzahl mal 1,5 | vpadata.pas `NatRace`, `PlanetIncome`, extfeat.pas | Fehler |
| 1.0.21-3 | Valiant Wind baut Jäger (Auftrag 35) | building.pas vor Schritt 8a | fehlt |
| 1.0.21-4 | Codes fremder Planeten gehen beim Einlesen verloren | msgread.pas `StoreRecGen`, `ReadUtilData` Satz 12 | Fehler |
| 1.0.21-5 | `[INFOTURN]`, `NuIniFormat = 34`, Covert Data Link am Planeten | c2nu.pl, Suite, vpa4.pas `PlanetInfo` | kann |
| 1.0.21-6 | `mi9` bei Hardened Mines melden | vpa4.pas Common Mistakes | kann |

## V1.0.20

| Nr. | Änderung | Stelle | Für VPA64 |
|---|---|---|---|
| 1.0.20-0 | `[NATIVETAX]` in VPA64NU.INI, `NuIniFormat = 33` | c2nu.pl, Suite | sollte |
| 1.0.20-1 | Native-Steuer mit echtem Wert (85, 90 …) statt Stufe mal 20; Lehrschiffe +5 je Zug vor den Steuern | vpadata.pas `PlanetIncome`, extfeat.pas `ExtFeatPlanetIncome`, building.pas Schritt 16, plansim.pas, vpa3.pas | Fehler |
| 1.0.20-2 | Intercept übergeht eigene Schiffe bei ausgeschalteter Ebene S | vpa3.pas `SetMission` | Fehler |
| 1.0.20-3 | Schiffsliste mit ganzen Namen, auch bei einem Schiff | vpa3.pas `SelectShip` | kann |
| 1.0.20-4 | Diplomatie: Umschlag überdeckt „Safe Passage“ | scores.pas `DrawRow` | Fehler |
| 1.0.20-5 | Nachrichten: aktueller Zug und Alter | scores.pas `Chat` | kann |

## V1.0.19

| Nr. | Änderung | Stelle | Für VPA64 |
|---|---|---|---|
| 1.0.19-0 | Vorschau unbewohnter Planeten: unbekannte Vorräte (-1) als 0 rechnen, sonst fehlt 1 an jeder Zahl | building.pas `PretendHostAnywhere` | Fehler |
| 1.0.19-1 | Schwarzer Streifen unten auf der Karte nach Umschalt+F und nach der Frage bei `+` | building.pas `NextLine`, vpa2.pas `SimHint` | kann |

## V1.0.18

| Nr. | Änderung | Stelle | Für VPA64 |
|---|---|---|---|
| 1.0.18-0 | Klonkosten sperren, in der Zugdatei aber liegen lassen | vpadata.pas, Dialoge in vpa3.pas, vpa4.pas `PlanetInfo`, `BaseInfo` | sollte |
| 1.0.18-1 | Sprung an 340 bis 360 LJ erkennen, FC `HYP`, gültiger Warpwell-Punkt | vpa2.pas `SetWayPoint` | sollte |
| 1.0.18-2 | Klonkosten: Preis des Torpedorohrs statt des Torpedos | building.pas Schritt 7, vpa4.pas `S-NoCln` | Fehler |
| 1.0.18-3 | `CheckClone` prüft den Ort des Schiffs nicht | extfeat.pas | Fehler |

## V1.0.17

| Nr. | Änderung | Stelle | Für VPA64 |
|---|---|---|---|
| 1.0.17-0 | Diplomatie: Umschlag bleibt nach dem Lesen (offen = unbeantwortet, grün = beantwortet) | scores.pas `NuDiplomacy`, `DrawRow`, `DrawFoot` | kann |
| 1.0.17-2 | Nachrichten: Zeiten aus VPA64CHAT.TXT sind UTC, die aus VPA64CHAT.SNT Ortszeit; vor dem Sortieren angleichen | scores.pas `Chat.Load` | sollte |

## V1.0.16

Nur Suite, nichts für VPA64.

## V1.0.15

| Nr. | Änderung | Stelle | Für VPA64 |
|---|---|---|---|
| 1.0.15-0 | Störfeld: Halt am mittennächsten Punkt des Kurses, auch beim Hineinfliegen | vpadata.pas `HeldBy`, `InterdictInfo`; simul.pas `ForeignHeld` | sollte |
| 1.0.15-1 | Schleppzug reißt am Feldrand, geschlepptes Schiff bleibt dort | vpadata.pas neben `TowBlockedBy`, simul.pas | sollte |
| 1.0.15-2 | `Alt+E`: Felder von Freunden zählen nicht | vpa2.pas `WebAltE` | sollte |

## V1.0.14

| Nr. | Änderung | Stelle | Für VPA64 |
|---|---|---|---|
| 1.0.14-0 | Interdictor: Tabelle auf `Alt+A`, `Alt+E` wieder für Fluchtpunkte | vpa2.pas `WebAltE`, `InterdictTable` | kann |
| 1.0.14-1 | Warnungen: Wegpunkt bei Auftrag 34, wenig Treibstoff | vpadata.pas `InterdictInfo` | kann |
| 1.0.14-2 | Wegpunkt setzen: Auftrag 34, 0, 1, 5 wird 9 (Rasse 8) oder 5 | vpa2.pas `SetWayPoint`, extfeat.pas Fluchtpunkt | kann |
| 1.0.14-3 | NU-Aufträge direkt in der Auftragsliste | vpa3.pas `ChooseMission` | kann |

## V1.0.13

| Nr. | Änderung | Stelle | Für VPA64 |
|---|---|---|---|
| 1.0.13-0 | Interdictor: Tabelle je Warp und Schiffsliste in der Leiste, Ringe auf der Karte, Warnung `S-IntrOff`; `Alt+E` setzt auch den Auftrag 34 | vpa2.pas, vpadata.pas, vpa4.pas | kann |
| 1.0.13-1 | Mit Auftrag 34, Warp und Treibstoff steht das eigene Schiff: `CalcMove` und `CalcMovement` brechen ab | vpadata.pas | ja |
| 1.0.13-2 | Safe Passage (`NuRel.lto`/`lfrom` ab 2): das Feld hält nicht | vpadata.pas `HeldBy`, simul.pas `ForeignHeld` | ja |
| 1.0.13-3 | Suite: Status „fertig“ entfernen, wenn der Server einen neueren Zug hat | Suite | ja |

## V1.0.12

| Nr. | Änderung | Stelle | Für VPA64 |
|---|---|---|---|
| 1.0.12-1 | Suite: Die Zugprüfung wurde mit `DeleteRST=On` (Voreinstellung) immer übersprungen, weil sie die RST verlangt. Ohne RST mit den `.DIS`-Dateien vergleichen (c2check ohne `-r` prüft DAT gegen DIS) | Suite, CheckTurn | ja |

## V1.0.11

| Nr. | Änderung | Stelle | Für VPA64 |
|---|---|---|---|
| 1.0.11-0 | Simulation: geplante Befehle bei Planet und Schiff anzeigen (Unterschied `ST[k].S` zu `ST[k].E`) | simul.pas, vpa2.pas `ObjList` | kann |
| 1.0.11-1 | Planung verwerfen: `Entf` in der Simulation, `D` bei der Frage nach `+`; leere `VPA64SIM`-Datei stehen lassen | simul.pas, vpa2.pas `SimHint` | kann |

## V1.0.6

| Nr. | Änderung | Stelle | Für VPA64 |
|---|---|---|---|
| 1.0.6-1 | Umladen bei überladenem Schiff: freier Platz ist negativ, dadurch floss Ladung rückwärts und die Menge im Schiff wurde negativ. `if amt=0 then Exit` wird `if amt<=0 then Exit` | vpa3.pas, `MoveCargo` in `Shipment` | ja, Fehler |

## V1.0.4

| Nr. | Änderung | Stelle | Für VPA64 |
|---|---|---|---|
| 1.0.4-0 | Spalten „F'cast“ und „T+1“, Ausrichtung der Doppelpunkte | Leiste | nein, braucht die breite Leiste |
| 1.0.4-2 | c2nu: Abschnitt `[SHIPNAMES]` in VPA64NU.INI, `Schiff = ganzer Name` bei mehr als 20 Zeichen | c2nu.pl, nugame.pas | kann |
| 1.0.4-3 | Vorschau: In `ReCalcPlanet` zuerst Einnahmen und Wachstum, danach `Cstat` und `Nstat` ändern. `ExtFeatPlanetIncome`, `NativeGrowth` und `ColonistGrowth` rechnen die Änderung selbst dazu, sie zählte doppelt. Unruhen bei `Nstat < 40` und `< 0` nur mit `(Nrace>0) and (natives>0)` | extfeat.pas | ja, Fehler |
| 1.0.4-4 | `WriteBaseNeed`: `dM := dM + M` steht in `with lplan^`, trifft deshalb das Feld `Dm` (Dichte) des Planeten. Parameter umbenennen | screen.pas | ja, Fehler, ändert Daten |

## V1.0.3

| Nr. | Änderung | Stelle | Für VPA64 |
|---|---|---|---|
| 1.0.3-0 | Breitbild | alle Schirme, `compatibility/` | nein |
| 1.0.3-1 (B12) | `K`: Fenster für Fabriken, Minen, Verteidigung, Steuern statt nur Hand/automatisch; Automatik rechnet den Rest. `TFile` hinten um `want: array[1..5,1..2047] of integer` länger (0 = automatisch, 1 = wie es ist, n+2 = Zahl n, 1002 = alles); Dateien mit 41172 Bytes bleiben lesbar. VPA64 4.1.85 liest die lange Datei nicht und beginnt mit den Regelvorgaben | manager.pas: `AskWants`, `MgrEdit`, `PlanBuild` (`Fixed`), `PlanOne` (`fixN`, `fixC`), `Import` (`Fixed`); vpa2.pas Taste k; vpa4.pas `PlanetInfo` | ja, wenn dasselbe Spiel mit beiden geöffnet wird |
| 1.0.3-2 | Text „or the next in the queue gets them“ passt in 640 Punkte | scores.pas | ja |

## V1.0.2

| Nr. | Änderung | Stelle | Für VPA64 |
|---|---|---|---|
| 1.0.2-0 (84) | planets.nu: Sturm jeder Stärke enttarnt. `IonDecloak(n,d)`: 1 = Startposition gegen Sturm nach 1 Zug, 2 = Ankunft (CalcMove) gegen Sturm nach 2 Zügen; nicht bei Advanced Cloak oder Ion Shield. Schiffsschirm Zeile 352: `ION DECLOAK`, `DECLOAK, DRAG n ly`, `DECLOAK,aimed n ly`, `DECLOAK,VORTEX n`, `INTO ION: DECLOAK`. Common Mistakes: `S-Decloak:`, `S-IntoIon:` mit Voltage, rot, Schalter S-IonStorm | vpadata.pas nach `IonDragAt`; vpa2.pas (ShipInfo); vpa4.pas; vpa.hhh, vpa_rus.hhh | ja |
| 1.0.2-1 | Neue Bilder in voller Auflösung | `LoadPic`, `FightPic` (TCombat), `PortPutPic` (Screen), `compatibility/gp_pics.*` | nein, hängt an der Bildschirmschicht von GodPlanets |
| 1.0.2-2 | Waffenpunkte gleichmäßig über die Schiffshöhe: `y = 2 + (2*i-1)*(Höhe-4) / (2*Anzahl)` statt `k = (Höhe-4) div Anzahl` | `AnalysePic` (tcombat.pas) | kann, wirkt bei flachen Bildern |
| 1.0.2-3 | Zerstörtes Schiff wird vor der Explosion gelöscht (Bar über x,y,szx,szy) | Ende von `Battle` (tcombat.pas) | kann |

## V1.0.1

Fertige Textersetzungen für die Pascal- und Perl-Quellen stehen im Stand 1.0.1: `tools/vpa64_fixes.py`, `tools/c2nu_fixes.py`, `tools/help.py`.

| Nr. | Änderung | Stelle | Für VPA64 |
|---|---|---|---|
| 1.0.1-1 | Alt-B: „Tech needed“ mit den nötigen Stufen | building.pas, `WriteTechs` | ja |
| 1.0.1-2 | c2nu 0.4.46: zurückgenommene MC und Tow zählen nicht doppelt (`$visible` ohne `&& $m != 6`) | c2nu.pl, maketurn | ja |
| 1.0.1-3 | Disruption Field (Rumpf 2050): Gegner außer Rasse 1 startet entladen, im Simulator 2 Buchten weniger; Abschnitt `[VCRHULLS]` (Nr. = links,rechts) | tcombat.pas, vcs.pas, messages.pas, nugame.pas, c2nu.pl | ja |
| 1.0.1-4 | `cyborgmaxnativetaxrateadjustment`: 0 = 20 %, sonst neue Obergrenze bis 100 | vpainit.pas, `NuCyborgTax` nach `NuLoad` | ja |
| 1.0.1-5 | Mehrfache Rassen: `MsgRType[mt] in ['P','E']` | msgread.pas, `GetRace` | ja |
| 1.0.1-6 | Mine-Info „Safe with FC“, Abschnitt `[MINECODES]` (Feld = Schiff,3 Zeichencodes) | vpa2.pas, nugame.pas, c2nu.pl | ja |
| 1.0.1-7 | Hilfe: Alt-B, Safe with FC; drei überlagerte Zeilen | vpa.hhh, vpa_rus.hhh | ja |
| offen | `SayMission` belegt `NU` nicht bei Auftrag −1; im Port bleibt es bei −1 (G20) | vpa2.pas | ja, `NU` vorbelegen |
