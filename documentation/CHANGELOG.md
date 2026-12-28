# Änderungen

## V1.0.34 (26.12.2026)

- S83: `EscAll` (VPAData): grün/rot/gelb, `EscInfo`; zweiter Sprung mit gewöhnlichem Wegpunkt, NU <= 81,5; immer Warp 9. Umschalt+Alt+E entfällt. `ChooserKey` (VPA2): Zoom und Verschieben in Alt-E und `WebChoose`.
- S84 (nur NU): `CalcMovePHOST` rundet erst die lange, dann die kurze Achse (wie `HostMove`); an Flügen aus drei Spielen geprüft.
- S85: AUTO in VPA64CLR<n>.INI, `AutoAllies`, `ClrToAuto`, `THostAllies` (VPA64ALY<n>.INI); Suite: VPA64CLR.INI.cat, `colours_to_auto`.

## V1.0.33 (26.12.2026)

- S82 (nur NU): `DrawWarpCircle` mit warp² + 0,5, gerundet. Flugzeit und Verbindungslinien waren schon richtig. THost, PHost unverändert.
- S80: Kernkreise in `DrawPlanetYnfos`, Schalter `showCore` (in `ScrBuf.showN`, Bit 1 = aus).
- S81: `JustTaken`/`OldCode` (Vergleich mit dem Code aus .DIS), F am Planeten gelb. Alt-R: `CodeStays`, `CodesAll`: erster Code immer, auch „###“. Vorgaben nFull, cFull 70, bD1 16.

## V1.0.32 (26.12.2026)

- Planeten- und Basisschirm löschen bis Zeile 359 (Rest von „10 planets: Alt-R“ nach dem Startbild; Folge von 1.0.30-4).
- S77: Bodenkampf nach dem Abwurf von Clans (`NuRules DropClans`, Building Schritt 4): Posten zählen (je +5 %), Verluste beider Seiten, Gleichstand, Imperial Assault, Basis wechselt. Simulation nimmt auch Planeten ohne Datensatz; unbekannte Clans gelten als nicht zu nehmen, unbekannte Posten mit dem Höchstwert. Anzeige hinter „Unload to N“ (`DropText`), Hinweise S-NoTake und S-Ground?. Alle Hosts. Quellen: help.planets.nu/ground-attack, donovansvgap.com cargodrop.htm.
- S74 (nur NU): `StormOn`/`StormText`: Schutz = Masse + Erfahrung − 20·(10 − Antrieb) − 50 ohne Treibstoff; ab 150 MeV, ungetarnt, ohne Ion Shield. Formel phost.de/~stefan/ion.html. c2nu schreibt `[SHIPEXP]`, nur wenn ein Schiff Erfahrung hat.
- S75 (nur NU): `SecCompute`: bis 81,75 Lj ≥ verycloseplanets, bis 162,75 ≥ Summe, bis otherplanetsminhomeworlddist ≤ Summe (0 = keine Grenze); hwdistribution 1 und 4, sphere, nextplanets. hwdistribution 1/4 und sphere nur mit geänderten Einstellungen geprüft, kein solches Spiel vorhanden.
- S78 (nur NU): N am Schiff nimmt 30 Buchstaben; der ganze Name steht in `VPA64NAM<n>.INI` (nur für den laufenden Zug), c2nu liest ihn für die Zugdatei (`mkt_own_name`).
- S79: Alt-R: growth+ wartet nicht auf die 100, sondern besteuert in dem Zug, der darüber ginge, und geht so weit unter 70, dass der nächste Zug ohne Steuer wieder 70 erreicht (wie bisher, nie unter 40); growth geht erst auf 100. Sind Eingeborene oder Kolonisten zu unzufrieden zum Wachsen (nächster Zug unter 70), gilt max money. Vorgabe „Natives that still grow“ 70 statt 40.

## V1.0.31 (26.12.2026)

- S73: Rebellen bauen Jäger ohne Auftrag (`FightersMade`, Building Schritt 3); alle Hosts (help.planets.nu/adv-build-fighters, c2ng shippredictor.cpp); PHost `AllowBuildFighters`; ohne Vorräte (NUNS) Geld statt Vorräte.
- S13 Schritt 1 (nur NU): `NuInNeutrino`; Kampfsimulator `NeutrinoSide`, Schild 150 %; Hinweise an Basis und Schiff. Reichweite offen.
- S72 (THost, PHost): `MinePassages` liest die Meldung, Datenbankblock `MPAS` wie in VPA-Linux, `MinePath`, Alt+M. Nach VPA-Linux e590072 (Pablo Romano, promano).
- PHost: Missionen 24 und 32 laden vom befreundeten Planeten (`GatherBuild`), Obergrenze ist die Intercept-Zahl; 24 baut Torpedos, 32 nur Jäger. Vorschau von Planet und Schiff, Masse und Treibstoff rechnen damit. Nach VPA-Linux 7890290 (Pablo Romano, promano).
- PHost: Erfahrung je Runde: Chunnel zählt (`StartsChunnel`), Training auch bei gleichem Friendly Code, `EPShipBuild10Fighters` und `EPShipBuild1000TorpUnits` je Spieler. Nach VPA-Linux db5ba22 und phost.de (exp.html).
- THost, PHost: ein vom Ionensturm verdecktes Minenfeld bleibt bekannt (`HiddenByStorm`; PHost: `IonStormsHideMines`). Nach VPA-Linux 60df4f9.
- THost, PHost: `nat/nad/nam` ohne PHost und `ABT/ABD/ABM` ohne Unity rechnen wie ohne Code.
- `/M`: die frühere Position der Ionenstürme bleibt. Nach VPA-Linux 741ee92.
- Reste der kleinen Schrift über der obersten Zeile rechts werden gelöscht.

## V1.0.30 (26.12.2026)

- 1.0.30-0 S66 (nur NU): `uMessages::CombatShips` rechnet nach dem Laden von VPA64NU.INI die Kämpfe des Zugs still nach; fremde Sieger ohne Ziel bekommen einen Satz mit Kennzeichen `tow_ship = ASSUMED`. Ort: Planet des Kampfs, eigenes überlebendes Schiff oder die Meldung mit „ID#n“. Zugdateien bleiben unberührt.
- 1.0.30-1 S62 (nur NU): `DecayMineUnits`/`AgedMineUnits` mit Ort, am Nebel dreifacher Zerfall (help.planets.nu/minefields).
- 1.0.30-2 S63 (nur NU): Hinweis an Feld und Sturm nahe einem schwarzen Loch, ohne Betrag.
- 1.0.30-3 S41 (nur NU, Campaign): Advanced Cloning (52), Enhanced Recycle (74), Rob Fighters (69), Red Wind (89).
- 1.0.30-4 S56: Löschen ab y=360 statt 359, zweite Zeile der Leiste „Schiffe des nächsten Zugs“.
- 1.0.30-5 S70 Android: Knopf „X“ = Alt+X in `ui/vpa_screen.gd`.
- 1.0.30-6 `suite/standard.zip` entfällt; Export nimmt `Suite.SHARED_FILES` mit (außer NU).

## V1.0.29 (26.12.2026)

- 1.0.29-0 Suite: `export_game`, `import_file` (ZIP mit `godplanets-game.json` und `game/`); `transfer_ok` lässt Anmeldung, Austauschdateien von c2nu, `ARCH`, ZIPs, Registrierung und TRN weg. Test `tests/suite/test_transfer.gd`.
- 1.0.29-1 Stammdaten von VGA Planets 3 in `suite/standard.zip` (aus dem Quellpaket von PCC2, share/specs); beim Start nach `vpa64/`, nur was dort und im Hauptordner fehlt.
- 1.0.29-2 Anmelden: Passwort anzeigen, Fenster bei Fehler, Holen ohne Zugang öffnet die Anmeldung; Dialog war zu hoch.
- 1.0.29-3 Android (Testfassung, nicht veröffentlicht): `tools/build/android.sh`, `Suite.mobile()`, sichtbarer Ordner, Berührung, AltGr.

## V1.0.28 (25.12.2026)

- 1.0.28-0 c2nu `maketurn`: nur geänderte Aufträge (`mkt_items`, `mkt_base_texts`: Vergleich mit den aus c2rst.txt im Speicher neu erzeugten Dateien), Pakete bis 15500 Zeichen (`mkt_packages`, wie der Client von planets.nu: Schiff und Lager mit Planet, Planet mit Basis, ein Ort bleibt zusammen). `c2sent.txt` merkt sich je geholtem Zug, was gesendet ist („?“ = ohne Antwort). Wartezeit je Paket 120 s. Anlass: 30 s keine Antwort auf einen Block mit 60 Planeten und 28 Schiffen, auch ohne Änderung.
- 1.0.28-1 Lagerposten verbündeter Basen werden nicht mehr mitgeschickt (unverändert).
- 1.0.28-2 Tipps und Tricks ergänzt.

## V1.0.27 (25.12.2026)

- 1.0.27-0 `MineSim`, Phase 5: Felder mit 0 Einheiten explodieren nicht mehr (wurden -1, Wurzel daraus: Laufzeitfehler 207).
- 1.0.27-1 `SetWayPoint`: `MouseMove` nur ohne gewähltes Objekt (V1.0.18 löschte den Planeten vor `AlignWayPoint`). Ausrichtung mit `AutoUseGravity` oder Ebene G; steht der Wegpunkt schon dort, kommt die Planetenmitte. Warp 1 des Zielmodus zählt.
- 1.0.27-2 `FizzRegistration` (RST_TRN): Registrierung aus FIZZ.BIN, Stellen 136 bis 339, nach REG.KEY und PLANETS.EXE. planets.nu: `SWPlan` aus.
- 1.0.27-3 Rechner: Namen und Preise in Spalten.
- 1.0.27-4 Anleitung überarbeitet, `tools/readme.py` setzt sie in die Startseiten.

## V1.0.26 (25.12.2026)

- 1.0.26-0 `vpa64/FCODES.TXT` an die eingebaute Tabelle angeglichen (Kennzeichen V, N, C; `mda`, `EDF`, `con`, `LFM`). Die Datei hat Vorrang vor der Tabelle.
- 1.0.26-1 Bilder der Startseite neu.

## V1.0.25 (25.12.2026)

- 1.0.25-0 Drift ab 150 MeV (`IonDragAt`, `IonDrags` THost, Alt-I im Entfernungsmodus); `MayDrag` für wachsende Stürme von 140 bis 149. Anlass: ein planets.nu-Zug, in dem ein Sturm unter 150 nicht zog. Wachstum aus 204 planets.nu-Sturmzügen: 0 bis 10 in Zweierschritten, Lage zieht mit altem Kurs und Tempo.
- 1.0.25-1 `DragOf`, `SweepFrom`, `IonAimed`, `IonAimSet`, `IonAimTrouble` (NuRules). VPA64ION: Schiff + 20000 = Wegpunkt beim Ausgleich, + 30000 = Ausgleich vor einem Fluchtpunkt.
- 1.0.25-2 `EscDX`, `EscDY`; Räum- und Fluchtpunkte ab dem Ende der Drift. PHost: Sturm über dem Feld vor seiner Bewegung (Räumen Stufe 20, Stürme 24 und 25).
- 1.0.25-3 PHost-Minensimulation ohne zweiten Zerfall beim Zeichnen.
- 1.0.25-4 Hilfeseiten 40 bis 48 statt 26 bis 28, je Host drei; `ShowHelp` leitet 40 bis 42 auf den Host des Spiels um. Codetabelle: Kennzeichen V (nicht planets.nu), N (nur planets.nu), C (Campaign-Vorteil 42).
- 1.0.25-5 Suite: beendetes Spiel grau.

## V1.0.24 (25.12.2026)

- 1.0.24-0 `BeamsReach` (NuRules): eine Stelle für die Räumreichweite, ganzzahliger Radius. NU unter 5 lj (Netz unter 1), sonst `PlCfg`. Genutzt von `Alt+E`, Minensimulation, `S-SwpStrm`, räumenden Basen. Von einem planets.nu-Zug bestätigt (4720 - 3200, Zerfall, 1443 Einheiten).
- 1.0.24-1 `SweepShut`: Sturm über der Feldmitte je Host; neuer PHost-Schalter `IonStormsHideMines`. Die Lage des Schiffs im Sturm zählt nicht mehr.
- 1.0.24-2 Minensimulation: Zeile mit Einheiten, Räumern und „storm“; NU-Träger ohne Strahlen räumen mit Jägern.
- 1.0.24-3 `RefitEngine`, `RefitWarp` (alle Hosts), Warnung `S-RefitWp`, Hinweis im Schiffsschirm.
- 1.0.24-4 F12: `FCodeHelp`, Hilfeseiten 26 bis 28 aus VPA-Linux 0a5c956 (MPL 2.0).
- 1.0.24-5 Plünder-Vorschau nach VPA-Linux ac813f3: Anteil der Schiffe (`shipMC`, `shipSup`) wird nicht geplündert; 120,9 und 20,9 beim Runden. `CalcMaxPop`: tote Eingeborene aus den Eingeborenen.
- 1.0.24-6 `CalcMassMove` beginnt mit 0; UTIL.DAT Satz 17 mit 0 MeV übersprungen; RGA bei PHost +40.

## V1.0.23 (25.12.2026)

- 1.0.23-0 Alt+E zum Räumen für alle Hosts: NU-Sperre in `WebAltE` und in der Hinweiszeile entfernt. `FieldRange` und `SweepUnits` nehmen `PlCfg` (Reichweite, Menge), `FieldSpared` bei THost/PHost `IsAllied`. Netze mit Räumreichweite 0: eigene Meldung.
- 1.0.23-1 `CalcOwnSweep` füllt `SwF`: je Feld die Einheiten vor dem Räumen (`sweepU`) und bei der Bewegung (`moveU`) für 61 Läufe. Reihenfolge nach Schiffsnummer, Feld schrumpft nach jedem Räumer; NU/THost Räumen dann Zerfall, PHost umgekehrt. Lauf 1 alle Räumer, danach nur stehende ohne das gewählte Schiff. Sturm über der Mitte sperrt Strahlen. Reichweite wie in der Minensimulation (`trunc(Distance - Wurzel)`), Grenzfälle ab 5,0 lj mit Entfernung in Klammern. `SweepSpot`, `ShortInside`, `StartField`, `FieldPoints`, `FieldRunR` und der Rest nach dem ersten Räumen rechnen damit.
- 1.0.23-2 Punkteliste 12000 statt 4000, Sortierung `stable_sort` statt Einfügen. `WebPBlocked` zählt nur noch Punkte, deren Kurs auch nach dem Räumen gesperrt ist.

## V1.0.22 (25.12.2026)

- 1.0.22-0 Neues Modul `NuRules` (vpa/src): Regeln nur für planets.nu. `Adv(n)` = Campaign-Spiel und eigener Vorteil aktiv, `Game()` = Campaign-Spiel. In der Vorschau zählt der Spieler +20 und der Zug +1 (`Me`, `Now`).
- 1.0.22-1 `FCEq`, `FCPre` (VPAData): Sondercodes bei NU ohne Groß/Klein, THost/PHost genau. Gesprungene Schiffe tragen bei NU das Merkzeichen `hy-` (`HypDone`), weil `hyp` dort selbst ein Sprungcode ist.
- 1.0.22-2 `dmp` bei NU: ohne Rümpfe, 100 % Mineral, Torpedos nach `dumppartsdumpstorps`.
- 1.0.22-3 `TorpType.name` 7 Zeichen, ganzer Name in `v.TorpFull`, Ausgabe über `TorpName`.
- 1.0.22-4 Hisssss: `MaxHiss`, `HissCounts`. Bauschirm: Löschen bis Zeile 107.
- 1.0.22-5 Terraforming stand im Zweig „Land and Disassemble“ und rechnete in die falsche Richtung (climate = 100 minus Temperatur). Gilt für alle Hosts.
- 1.0.22-6 Manager: `Wave` für growth/growth+, `TFile.own` (8 Regeln je Planet; alte Dateien mit 41172 und 61642 Byte werden gelesen), `AskTaxRules` (T), Einlesen der Steuerbefehle je Planet aus randmax.ini. Neue Spiele: `MGrowP`.
- 1.0.22-7 Minenrechnung: Sturm über der Feldmitte sperrt bei NU nur Strahlen; die Lage des Schiffs zählt dort nicht mehr.
- 1.0.22-8 Chunnel: `ChunnelStable` (`chunnelstabilizationeverywhere` für Cyborg, Stargate 100 + 50 mal Antrieb lj), `HiveStays`.
- 1.0.22-9 Common Mistakes: `PlanetWarn`, `ShipWarn`, Schalter `NU-Rules`, Hilfeseite 25.
- 1.0.22-10 `[n] Knows =` in VPA64PLAYERS.INI (c2nu_players.gd), Tabelle mit W im Profil.
- 1.0.22-11 Campaign 35, 37 bis 42, 53 bis 56, 71, 72, 75, 76, 78, 80, 81, 84 bis 87, Sunburst, Fear, Web Cloak, Blink Cloak. Annahmen: 76 gilt auch für die Höchstzahl; 71 nimmt Tritanium, Duranium, Molybdän in dieser Folge; 78 nur, wenn der ganze Weg in einem Feld liegt; 86 je Planet abgerundet.
- Quellen: help.planets.nu (friendly-codes, abil-intercept-interference, abil-chunnel-stabilizer, short-format, abil-sunburst-device, abil-fear, abil-web-cloak, abil-blink-cloak, mis-stack-ships, mis-lay-hidden-mines, adv-dense-minefields, adv-starbase-*, adv-energy-defense-field, homeworld-loss-penalty, minefields, neutron-star-clusters).
- Nicht gebaut: Reichweite und Schilde im Neutronen-Halo (keine Formel), Klonen in der Bauliste (52), PP beim Verwerten (74), Jäger rauben (69, 89), Milben.

## V1.0.21 (25.12.2026)

- 1.0.21-0 `SubspaceBy` (VPAData): Hypersprung durch ein fremdes Störfeld oder Chunnel mit Anfang oder Ende darin, rote Zeile am Schiff (`InterdictInfo`). Simulation unverändert, der Halteort ist nicht belegt.
- 1.0.21-1 `tools/ships/123.png` (eigene Zeichnung, `interdictor.c`) ersetzt das Bild 123 in `PICTURES.GP`.
- 1.0.21-2 Natives Typ 10 = Botanical: Kolonisten Wachstum mal 2, Höchstzahl mal 1,5 (`Botanical`; ExtFeat, VPAData).
- 1.0.21-3 Auftrag 35 (`fighterfactoryshipset`) in Building vor den freien Jägern der Basen: Rumpf 30 bis 3, je Rumpf 47 am Ort bis 2 Jäger in den eigenen Laderaum. Annahme: Preis je Jäger wie bei den freien Jägern der Basen.
- 1.0.21-4 Codes fremder Planeten aus PDATA gingen beim Einlesen der Erkundungsdaten verloren (MsgRead, zwei Stellen).
- 1.0.21-5 VPA64NU.INI: Abschnitt `[INFOTURN]` (`NuIniFormat = 34`); `CovertCode` zeigt Zug und Chance bei Vorteil 83 (100 % minus 10 je Zug).
- 1.0.21-6 `S-NoLayM.` bei `mi`-Code der Robots mit `hardenedmines`.

## V1.0.20 (25.12.2026)

- 1.0.20-0 VPA64NU.INI: Abschnitt `[NATIVETAX]` aus `nativetaxvalue` (`NuIniFormat = 33`; die Suite schreibt die Datei aus dem gespeicherten Ergebnis neu).
- 1.0.20-1 `NatPct`, `NatPctNext`, `EducatorsAt` (VPAData): echter Steuerwert statt Regierungsstufe mal 20 in Anzeige, Einkommen, Vorschau, Verwalter, Simulation, Berichten. Lehrschiffe mit Treibstoff nach der Bewegung +5, höchstens 140, vor den Steuern. Passt der Wert nicht zur Stufe, gilt die Stufe.
- 1.0.20-2 Intercept: eigene Schiffe unabhängig von Ebene S, das Schiff selbst nie, Liste immer.
- 1.0.20-3 `SelectShip`: ganze Namen, erstes wählbares Schiff markiert.
- 1.0.20-4 Diplomatie: Spalten nach Inhalt (`Columns`), Seite bis Bildbreite (`scr::page(true, Breite)`).
- 1.0.20-5 Nachrichten: aktueller Zug im Kopf, Alter je Nachricht.

## V1.0.19 (25.12.2026)

- 1.0.19-0 `PlanetNext` auch für unbewohnte Planeten: Unbekanntes zählt als 0 (`KnownAsNone`), angezeigt wird es nur, wenn dort nächste Runde etwas liegt. Textzeilen auf der Karte entfernt.
- 1.0.19-1 `ShowForecast`, `NextLine`: Schiffszeile deckt nur den eigenen Text ab; alte Zeile verschwindet durch Neuzeichnen der Karte (`MapSerial`). Auch die Frage bei `+` hinterlässt keinen Streifen.

## V1.0.18 (25.12.2026)

- 1.0.18-0 Klonen: `CloneKeep` (VPAData) hält Minerale und Geld zurück, solange Anzeige, Fracht, Bau, Käufe, Technik, Verwalter laufen; `SaveAll` gibt vorher alles frei. Vorschau und erster simulierter Zug ziehen die Kosten einmal ab.
- 1.0.18-1 `SetWayPoint`: Sprung an der Entfernung erkannt (`HypTarget`, prüft mit `CalcMove` nach den Regeln des Hosts), Zeile `HypNote` am Schiff.
- 1.0.18-2 Klonkosten der Torpedorohre: `tcost` statt Torpedopreis (Vorschau, `S-NoCln`).
- 1.0.18-3 Liste (`ExtFeat::CheckClone`): nur Schiffe an dieser Basis.
- 1.0.18-4 Suite: Tooltip der Spieleliste entfernt.
- 1.0.18-5 Update-ZIP enthält nur noch geänderte Dateien. Die DLL trägt die Fassung ihrer letzten Änderung (`config/core_version`) und wird sonst nicht mehr ausgeliefert.

## V1.0.17 (25.12.2026)

- 1.0.17-0 Diplomatie: Umschlag je Spieler bleibt stehen (`MailStates`, `MailSign` in Scores.cpp).
- 1.0.17-1 Suite: `_mail_by_player` mit denselben Regeln. Eigene Nachrichten stehen in VPA64CHAT.TXT ohne Empfänger (0); er kommt aus VPA64CHAT.SNT oder der Kopie in den Zugnachrichten. Auch Nachrichten im Postausgang zählen als Antwort.
- 1.0.17-2 Nachrichtenfenster und Suite: Zeiten aus VPA64CHAT.TXT (UTC) werden in Ortszeit umgerechnet, damit die Reihenfolge stimmt.

## V1.0.16 (25.12.2026)

- 1.0.16-0 Suite: Bei planets.nu ist ein Spiel erst mit „fertig“ grün (`Suite.light`); „gespielt“ heißt dort nur hochgeladen. Dazu ein Hinweis im Kopf des Spiels.

## V1.0.15 (25.12.2026)

Quelle: Vortrag von Darian_Sturmfels, PlanetsCon LIVE 2026 (5.12.2026), Feldversuche in Zug 72 des Spiels „New Boston Sector“.

- 1.0.15-0 `InterdictStop`: Halt am mittennächsten Punkt des Kurses, auch beim Hineinfliegen; benutzt von `HeldBy` und `ForeignHeld`. Vorher blieb ein Schiff ganz stehen oder flog durch.
- 1.0.15-1 `TowCutBy`: Schleppzug reißt am Feldrand. Der Verbrauch des Schleppers rechnet dabei ohne die Last bis zum Rand.
- 1.0.15-2 `WebAltE`: Felder von Freunden (`InterdictSpares`) zählen nicht.
- Belegt und schon so gerechnet: Reichweite und Kraft, eigene Schiffe und Verbündete frei, Schleppverbot für alle, getarnte Schiffe werden gehalten. Nicht belegt: Treibstoffverbrauch, HYP und Chunnel fremder Schiffe.

## V1.0.14 (25.12.2026)

- 1.0.14-0 Interdictor: Taste `Alt+A` (`InterdictKey`), Tabelle nur dort und zweigeteilt; Leiste zeigt nur Titel, Warnungen und Schiffe, auch bis zu 3 Züge alte (`InterdictShip.age`).
- 1.0.14-1 Warnungen: Wegpunkt bei eingeschaltetem Feld, kein oder wenig Treibstoff (`InterdictLowFuel`). Ein Verbrauch des Auftrags je Zug ist nirgends beschrieben, nur dass Treibstoff an Bord sein muss.
- 1.0.14-2 `InterdictMoves`: Wegpunkt setzen schaltet auf Dark Sense (Empire) oder Sensor Sweep.
- 1.0.14-3 Aufträge 16 bis 35 von planets.nu stehen in der Hauptliste (`ChooseMission`); welche ein Schiff kann, prüft weiter `NuMissionOK`.
- 1.0.14-4 Nach einem Wechsel von Auftrag oder Warp wird das Feld auf der Karte sofort neu gezeichnet.
- 1.0.14-5 Suite: Farben (`Suite.light`) und Umschläge (`_mail_state`) in der Spieleliste; Test `test_lights.gd`.

## V1.0.13 (25.12.2026)

- 1.0.13-0 Interdictor: `InterdictShips` (VPAData) liefert die Schiffe mit bestem Warp; Anzeige `ShowInterdict` und `InterdictLines`, Ringe `InterdictRings` (VPA2). `Alt+E` setzt Warp und Auftrag. Warnung `S-IntrOff`.
- 1.0.13-1 Mit eingeschaltetem Feld bewegt sich das eigene Schiff nicht (`InterdictStands` in `CalcMove`); vorher flog es in Vorschau und Simulation weiter.
- 1.0.13-2 Safe Passage: Felder halten diese Spieler nicht (`InterdictSpares`).
- 1.0.13-3 Suite: „fertig“ entfällt, sobald planets.nu einen neueren Zug hat (`sync_ready`).
- Offen: Laut Vorstellung des Schiffs werden HYP und Chunnel im Feld aufgehalten; VPA lässt sie durch (`SubspaceMove`, seit 4.1.62).

## V1.0.12 (24.12.2026)

- 1.0.12-0 (D4) Zugprüfer c2check: `core/c2check.cpp`, aus PCC2ng (game/v3/check, turnfile, turnprocessor; BSD) übernommen, ohne die Bibliothek afl. Aufruf: `GodPlanetCore.check_turn`, `main.gd check_turn`. Ein `tools\c2check.exe` wird nicht mehr benutzt.
- 1.0.12-1 Fehlt die RST (VPA löscht sie nach dem Auspacken), vergleicht der Prüfer mit den `.DIS`-Dateien; vorher wurde nicht geprüft.

## V1.0.11 (24.12.2026)

- 1.0.11-0 Simulation: `PlanNote` zeigt unter den Schiffen die geplanten Befehle für Planet, Basis und Schiff (`ShowPlan` in VPA2).
- 1.0.11-1 `DropPlan`: `Entf` in der Simulation oder `D` bei der Frage nach `+` verwirft die Planung. Die Datei `VPA64SIM` bleibt leer bestehen, sonst übernähme der nächste Start die Planung des Vorzugs.

## V1.0.10 (24.12.2026)

- 1.0.10-0 `Umschalt+F` blendet mit F'cast auch den Doppelstrich aus (`NextHead` in VPA4).

## V1.0.9 (24.12.2026)

- 1.0.9-0 (B1c) Sternenbasis: Spalten „F'cast“ und „T+1“ (`WriteBaseNext` in VPA4, `PlanetNext(out, base)` in Building), Planetenvorräte daneben, ganze Namen im Lager. Verteidigung, Auftrag und Tech laufen mit.
- 1.0.9-1 Zukünftige Schiffe unten auf der Karte: `NextLine` in Building misst die Kartenbreite; ganze Namen, sonst 8 Zeichen, sonst kleine Schrift; Farbe des Besitzers.
- 1.0.9-2 `Umschalt+F` behält die Auswahl im Basisschirm.

## V1.0.8 (24.12.2026)

- 1.0.8-0 `Umschalt+F` blendet von den Spalten nur F'cast aus, T+1 bleibt.

## V1.0.7 (24.12.2026)

- 1.0.7-0 `Umschalt+F` (`showF`) schaltet auch die Spalten F'cast und T+1; Planet oder Schiff bleibt dabei gewählt; Vorgabe an. Zeile oben auf der Karte nicht mehr, wenn alles 0 ist.
- 1.0.7-1 Entfernungstabelle: Striche bis `MX0 + 127`.

## V1.0.6 (24.12.2026)

- 1.0.6-0 Umladen: Spalten F'cast und T+1 rechnen mit (`TransferCargo_F::Next`, `WritePlanetCargoNext`); der Planet dort ohne die Ladung, die in den Schiffen bleibt (`NextOwnCargo`).
- 1.0.6-1 `MoveCargo`: bei überladenem Schiff wurde eine negative Menge bewegt.

## V1.0.5 (24.12.2026)

- 1.0.5-0 Planetenschirm: Bevölkerung in Clans, `{}` nur noch ohne die Spalte T+1.

## V1.0.4 (24.12.2026)

- 1.0.4-0 (B1b) Planeten- und Schiffsschirm: Spalten „F'cast“ (Änderung) und „T+1“ (`WriteNext`, `WriteShipNext` in VPA4, `PlanetNext`, `ShipNext` in Building). Leiste 274 statt 256 Punkte. Maße in Screen.h: `PVal`, `P1`, `PChg`, `PLin`. Ebene F schreibt für Planeten und Schiffe nichts mehr auf die Karte.
- 1.0.4-1 Kopf der Leiste: Ebenenbuchstaben alphabetisch in einer Reihe (`WriteShows`).
- 1.0.4-2 Ganze Schiffs- und Rumpfnamen (`FullName`); c2nu schreibt Namen über 20 Zeichen in den Abschnitt `[SHIPNAMES]` der VPA64NU.INI.
- 1.0.4-3 Vorschau (`ReCalcPlanet`): Änderung der Zufriedenheit zählte doppelt; Unruhen der Ureinwohner nur, wenn es welche gibt.
- 1.0.4-4 `WriteBaseNeed` erhöhte die Molybdän-Dichte des Planeten im Speicher, statt den Bedarf zu rechnen (nur Planeten mit besonderem Basispreis).
- 1.0.4-5 Breite: Notizfenster, Notizzeichen und Taste C am Basisschirm standen an festen Spalten.

## V1.0.3 (24.12.2026)

- 1.0.3-0 (B1, Schritt 1) Breitbild: Das Bild ist immer 480 Punkte hoch und so breit wie der Bildschirm (640 bis 1720, `logical_width` in `ui/vpa_screen.gd`, `set_width` im Kern). Leiste fest 256 Punkte, Karte der Rest. Feste Spalten in VPA ersetzt durch `MX0` (Text der Leiste), `SMX` (letzte Kartenspalte), `SRX` (letzte Bildspalte), `SCX` (Kartenmitte). `ClearDevice` = ganze Seite in alter Aufteilung, mittig um `PX` versetzt; `DrawRightScreen` = Karte und Leiste. `HalfPage`: Nachrichten und Ähnliches, bei schmaler Karte als ganze Seite. Gesamtkarte mittig (`WholeMap`). /FI, /FS und /FF sind gleich.
- 1.0.3-1 (B12) `K`: Fenster für Fabriken, Minen, Verteidigung, Steuern (`AskWants`, `MgrEdit`, Manager.cpp), am Planeten und in Alt-R. Die Automatik rechnet nur, was nicht gesetzt ist. `VPA64MGR<Spieler>.DB` um das Feld `want` verlängert (41172 → 61642 Bytes, alte Dateien werden gelesen). Zeilen mit „keep“ aus randmax.ini werden übernommen.
- 1.0.3-2 planets.nu-Tabelle: Hinweis zu den Punkten war rechts abgeschnitten.

## V1.0.2 (24.12.2026)

- 1.0.2-0 planets.nu: Warnung, wenn ein Ionensturm getarnte Schiffe enttarnt (Punkt 84): `IonDecloak` in VPAData, Schiffsschirm, Common Mistakes, Hilfe. Einstellungen ohne Wirkung ausgeblendet (`type: hidden`).
- 1.0.2-1 Bilder in voller Auflösung: `vpa64/PICTURES.GP` (erzeugt von `tools/pics.py`), `compatibility/gp_pics.*`, Vollfarbebene in `gp_graph.cpp`. RESOURCE.PLN wird nicht mehr mitgeliefert, zählt aber noch, wenn PICTURES.GP fehlt.
- 1.0.2-2 `LoadPic` bekommt Rumpf, planets.nu-Nummer und Kampf/Rahmen; `FightPic` für beide Kampfarten.
- 1.0.2-3 Waffenpunkte (`AnalysePic`) gleichmäßig über die Schiffshöhe; zerstörtes Schiff wird vor der Explosion gelöscht.
- 1.0.2-4 Entwicklung direkt in C++: Übersetzer, Pascal-Quellen und Vergleichswerkzeuge entfernt (letzter Stand mit ihnen: 1.0.1).
- 1.0.2-5 Ein Prüfbefehl `tests/check.py`; Starttest `tests/play.py`; c2nu gegen gespeicherte Ergebnisse.
- 1.0.2-6 Version nur noch in `project.godot`; Startbild von VPA zeigt sie.

## 1.0.1 (23.12.2026)

Änderungen gegenüber VPA64 4.1.85 stehen in `tools/vpa64_fixes.py` (VPA) und `tools/c2nu_fixes.py` (c2nu, jetzt 0.4.46), beide auch auf die Originale anwendbar.

- 1.0.1-1 Alt-B: „Tech needed“ zeigt die nötigen Stufen der gewählten Teile.
- 1.0.1-2 c2nu: zurückgenommene Megacredits und Tow zählen nicht mehr doppelt.
- 1.0.1-3 planets.nu, Disruption Field (Rumpf 2050): Gegner außer Federation beginnt entladen, im Simulator zwei Buchten weniger; auch Schiff gegen Schiff und beim Abspielen (neuer Abschnitt `[VCRHULLS]`).
- 1.0.1-4 planets.nu: `cyborgmaxnativetaxrateadjustment` ist die Obergrenze der Native-Steuer (0 = 20 %).
- 1.0.1-5 Mehrfache Rassen: bekannter Besitzer gilt auch bei Sensor Sweep, Distress Call, Surrender.
- 1.0.1-6 Mine Info: Friendly Code aus „granted us safe passage“ (neuer Abschnitt `[MINECODES]`).
- 1.0.1-7 Suite und Direktstart melden eine DLL aus einer anderen Fassung und starten VPA nicht damit.
- 1.0.1-8 `tools/help.py` prüft die Hilfe von VPA (in Tests und Paketbau) und erzeugt sie; drei überlagerte Zeilen behoben.
- Anleitung: Hinweis zur Registrierung des DOS-Originals. RESOURCE.PLN: MPL 1.1 wie VPA.

## 1.0.0 (23.12.2026)

- **Übernommen bis VPA64 4.1.85** (Kennungen: UEBERNAHME_4.1.85.md). Ab jetzt wird in GodPlanets entwickelt.
- planets.nu: Eine Rasse kann mehrfach mitspielen („Birds 2“); c2nu 0.4.45.
- Neu aus VPA64: Planetenverwaltung (Alt-R) mit Automatik zu Zugbeginn, Flucht über zwei Züge (Alt-Umschalt-E), Masse fremder Schiffe eintragen, Schlussbild im Simulator, Schlepp-Hinweise auf dem Schiffsschirm.
- Tasten: Alt-R öffnet die Planetenverwaltung; zufällige Codes jetzt mit Alt-Q, gleicher Code mit Strg-Q, Reichweite mit q.
- Randgen und Randmax sind entfallen; die Planetenverwaltung ersetzt sie. Eine vorhandene randmax.ini wird einmal eingelesen.
- Suite nach Fenster-Suite 0.60: vier Schritte; ein auf planets.nu fertig gemeldeter Zug bleibt fertig. Neu: „Tipps und Tricks“, Anleitung für GodPlanets.
- Die Version steht in Titelzeile, Überschrift und „Über …“.
- Linux wird mitgebaut (Weitergabe nur bei einem Release).

## 0.3.2 (23.12.2026)

- Neuer Name GodPlanets: Fenster, Programmdatei, Pakete. Innere Namen (Bibliothek `libgodplanet`, Namensraum, Projektordner) bleiben.

## 0.3.1 (23.12.2026)

- Behoben: Mit einer aus der VPA64 Suite übernommenen VPA64SUITE.INI (eigener Pfad bei Perl, C2nu, Vpa64 …) suchte die Suite externe Programme und meldete „c2nu ist nicht da“. Die eingebauten Programme gelten jetzt immer; nur `[Global] BuiltIn=0` schaltet sie ab.

## 0.3.0 (23.12.2026)

- **Übernommen bis VPA64 4.1.81** (Liste der Kennungen: UEBERNAHME_4.1.81.md): Schleppen und Abfangen in der Simulation, Kosten der Basis, Beamen mit Vorräten, Debris Disks, Planetennamen, Netzschutz der Crystals, Rechner und viele Fehlerkorrekturen.
- c2nu 0.4.44: Schlepp mit Megacredits, Pod-Felder, Zeitlimits, eindeutige Fehlermeldungen, Umlaute und Sonderzeichen in Namen.
- Randmax64 3.8.
- Fenster-Suite 0.58: Spiele ohne Antwort werden genannt, Abfrage auch während VPA läuft, Hilfen mit Name und Ziel.
- Test berichtigt: Der Randmax-Vergleich lief bis 0.2.1 mit falschen Parametern und verglich nur die Fehlermeldung. Jetzt rechnet Randmax in allen sechs Szenarien; Ergebnis gleich.

## 0.2.1 (23.12.2026)

- Die Fenster-Suite heißt jetzt GodPlanet-Suite. Dateinamen (VPA64SUITE.INI), Copyright- und Lizenzvermerke bleiben.
- Neues eigenes Icon (`tools/icon/mkicon.py`): Planet mit goldenem Ring, 16 bis 256 Pixel.

## 0.2.0 – 23.12.2026

- c2nu 0.4.43: Transfer Schiff zu Schiff vollständig hochgeladen; Verbindung zu planets.nu über https. Gleiche Korrektur für das Perl-Original.
- VPA: Fehler G1, G2, G3, G11, G12, G13, G14, G17, G18 behoben, auch als korrigiertes VPA64.
- VPA64.MSG 4.1.78.
- Kleine Schrift: Little Character statt der Borland-Schrift, mit Umlauten.
- Laufzeit (GodPlanet.exe) und Programm (GodPlanet.pck) getrennt; Updates brauchen nur noch die Programm-ZIP.
- FILE_FORMATS.md mit der Formatliste von Stefan Reuther abgeglichen.

## 0.1.0 (22.12.2026)
- Übersetzer Pascal → C++, Laufzeitschicht, Grafikschicht in 1- bis 4-facher Auflösung
- VPA64 4.1.78, Randmax64 3.7 in der Godot-Erweiterung; Randgen64 2.4 als eigenes GPL-Programm
- c2nu 0.4.42 und c2connect 0.3.7-vpa64.3 in GDScript
- Fenster-Suite 0.56 mit eingebauten Programmen; Statistik, Prüfung und Kampfsimulator-Aufruf ergänzt
- Direktstart `-- vpa …`, Windows-Export
- Behoben: A1 (Textlänge), A2 (Rechenfunktionen bitgenau wie Free Pascal)
