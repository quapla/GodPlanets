# Tastenmatrix VPA64 4.1.78

Quelle: `orig/src`. Kurzform `vpa2.pas:6543` = `orig/src/vpa64/src/vpa/vpa2.pas:6543`; `mouse.pas`, `keyboard.pas`, `ptccrt.pas` liegen in `orig/src/vpa64/src/unit/`, `vhlp.pas` in `orig/src/vpa64/src/vhlp/`. Jede Zeile nennt die Stelle der Abfrage; die Zeilennummern gelten für den Upload.

## Tastencodes

- Ein Code ist 16 Bit breit: normale Zeichen und Strg+Buchstabe im unteren Byte, erweiterte Tasten als Scancode im oberen Byte ($3B00 = F1) (keyboard.pas:38-64).
- Puffer: 64 Plätze, davon 63 nutzbar; bei vollem Puffer gehen Tasten verloren (keyboard.pas:32-46).
- Umschalttasten: 1 = rechte Umschalt, 2 = linke Umschalt, 4 = Strg, 8 = Alt; gelesen wird der augenblickliche Zustand, nicht der beim Tastendruck (keyboard.pas:107-125).
- Übersetzungsmodus ist `kmGO32` (keyboard.pas, Initialisierung). Strg+Ziffer liefert außer bei 2, 6 und - nichts; Alt+Eingabe des Ziffernblocks ergibt $A600 und schaltet nicht um (ptccrt.pas:180-300).
- Verschiedene Tasten mit gleichem Code: Strg+H = Rücktaste = 8, Strg+I = Tab = 9, Strg+J = Strg+Enter = 10, Strg+M = Enter = 13. `SecCtrlH`/`SecCtrlJ` trennen die ersten und dritten über den Tastenzustand (vpa2.pas:2240, 2251).
- `ForceKey` ist eine vom Programm selbst eingestellte Taste und hat Vorrang vor dem Puffer (vpa2.pas:6529-6532).
- $FB00, $FC00 und $FD00 sind künstliche Codes für Rad vor, Rad zurück und Linksklick (mouse.pas:169, 183).

## Maus

| Aktion | Wirkung | Quelle |
|---|---|---|
| Bewegen | Koordinaten und Vorschau nachführen; nach Klicks 5 Timer-Takte lang ausgesetzt | vpa2.pas:6961 |
| Linksklick auf die Karte | nächstes Objekt wählen (wie Enter) | vpa2.pas:6962 |
| Linksklick mit Strg, oder zweiter Klick binnen 5 Timer-Takten (RW) | Wegpunkt setzen | vpa2.pas:6963 |
| Rechtsklick | wie Leertaste: ohne Auswahl Karte um 50 Pixel verschieben, wenn der Zeiger im äußeren Viertel steht; sonst Entfernungsmodus an/aus; frühestens 2 Takte nach dem letzten Klick | vpa2.pas:6983, 5760 |
| Rechtsklick mit Umschalt | Entfernungsmodus ab Zeigerposition | vpa2.pas:5806 |
| Mittelklick / mit Umschalt / mit Strg | näher / weiter / ganze Karte | vpa2.pas:6986 |
| Rad vor / zurück | näher / weiter; nur während die Karte oder ein Zielwähler wartet; höchstens ein Schritt je 350 ms, weitere verfallen | mouse.pas:160-172, 48 |
| Zeiger am Kartenrand (AutoScroll) | X unter 8 oder über 471, Y unter 14 oder über 465: rollen, sofern die Position nicht vom Programm stammt und die rohe X-Position höchstens 541 ist; Schrittweite nach Zeit, mindestens 20 ms Abstand | vpa2.pas:6953-6958, 6971 |
| Linksklick, während die Maus gesperrt ist (Menüs, Eingaben, Hilfe) | wirkt als Enter | mouse.pas:105-110 |
| Rechts- und Mittelklick bei gesperrter Maus | nichts | mouse.pas:105-110 |
| Linksklick bei `ClickKeys` | Zeiger setzen und Code $FD00 | mouse.pas:173 |

Der Zeigerbereich ist auf 0..479 begrenzt (vpainit.pas:1468). Die Info-Spalte rechts hat keine eigenen Klickflächen; ein Klick dort zählt mit X = 479.

Bekannt, aber nicht belegt: ob die Timer-Takte (rund 18,2 je Sekunde) im Port exakt eingehalten werden, wurde nicht gemessen.

## Hauptkarte (`Main`)

Die Taste kommt aus `ForceKey` oder `ReadKey` (vpa2.pas:6529-6533). Danach läuft für jeden Code zusätzlich `ExtFeatKeyHook` (vpa2.pas:6946). „heute" = angezeigte Runde ist die aktuelle; „RW" = Schreibmodus, also nicht mit `/R` und nicht ohne Spieldateien gestartet.


### Zeiger, Ausschnitt, Runden

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Esc | 27 | Auswahl aufheben, Zeigerposition neu auswerten (`MouseMove`) | vpa2.pas:6543 |
| Pfeil links/rechts/auf/ab | $4B00 $4D00 $4800 $5000 | Zeiger um max(1, ratio2 div ratio1) Pixel. Ist eine Maus da, ein Objekt gewählt und der Entfernungsmodus aus, werden sie vorher in Strg+Pfeil umgesetzt (vpa2.pas:6534-6540) | vpa2.pas:6544 |
| Alt+Pfeile | $9B00 $9D00 $9800 $A000 | Zeiger um 10 Pixel | vpa2.pas:6548 |
| Strg+Auf / Strg+Ab | $8D00 / $9100 | voriges / nächstes Objekt am selben Ort | vpa2.pas:6552 |
| Strg+Links / Strg+Rechts | $7300 / $7400 | voriges / nächstes Objekt derselben Art (Schiff, Planet, Basis, Minenfeld, Ionensturm, Wurmloch, UFO); Art muss eingeblendet sein | vpa2.pas:6554 |
| , / . | 44 / 46 | voriges / nächstes noch nicht erledigtes eigenes Schiff, Planet oder Basis (nur heute) | vpa2.pas:6570 |
| / | 47 | Erledigt-Markierung des eigenen Objekts umschalten (nur heute) | vpa2.pas:6586 |
| Enter | 13 | wie linke Maustaste: nächstes Objekt wählen und Info zeigen | vpa2.pas:6594 |
| Strg+Enter, Strg+J | 10 | planets.nu mit Ebene B und gedrücktem J: Heimatwelt des Sektors wählen; sonst (RW) Wegpunkt setzen | vpa2.pas:6595 |
| ä (CP437) | 132 | Wegpunkt setzen (RW) | vpa2.pas:6597 |
| Leertaste | 32 | wie rechte Maustaste: am Rand verschieben, sonst Entfernungsmodus an/aus; mit Umschalt Entfernungsmodus ab Zeiger | vpa2.pas:6598 |
| ö (CP437) | 148 | wie Leertaste | vpa2.pas:6599 |
| Tab / Umschalt+Tab / Strg+Tab | 9 / $0F00 / $9400 | näher / weiter / ganze Karte | vpa2.pas:6600 |
| Mausrad vor / zurück | $FB00 / $FC00 | näher / weiter, mit Anschlag an den Enden (Tab läuft dagegen um) | vpa2.pas:6601 |
| Alt+1 .. Alt+0 | $7800..$8100 | gespeicherte Kartenposition 1..10 holen, mit Umschalt speichern (vpa2.pas:3651) | vpa2.pas:6605 |
| - | 45 | Vorrunde; in der Simulation einen Schritt zurück | vpa2.pas:6607 |
| + | 43 | Folgerunde; in der Simulation einen Schritt vor; auf der letzten Runde Frage nach der Simulation (nur y/Y startet, jede andere Taste wirkt normal, vpa2.pas:3602-3615) | vpa2.pas:6608 |
| = | 61 | aktuelle Runde; in der Simulation zum Ausgangsstand | vpa2.pas:6611 |
| Strg+- / Strg++ | $8E00 / $9000 | erste / aktuelle Runde der Datenbank | vpa2.pas:6613 |
| Alt+F2 | $6900 | Runde per Nummer wählen | vpa2.pas:6941 |
| 0..9 | 48..57 | im Entfernungsmodus eines Schiffs (heute): Warpfaktor; sonst Eintrag 1..10 der Objektliste (0 = zehnter) | vpa2.pas:6621 |
| Bild auf / Bild ab | $4900 / $5100 | Objektliste um zehn Einträge blättern | vpa2.pas:6625 |
| Pos1 / Ende | $4700 / $4F00 | Basislager bzw. Liste möglicher Rümpfe blättern | vpa2.pas:6637 |
| z | 122 | Karte auf den Zeiger zentrieren | vpa2.pas:6912 |
| Alt+S | $1F00 | verlässt `Main`; vpa.pas öffnet die Vergleichsseite der Simulation | vpa2.pas:6619 |

### Ebenen und Anzeigen

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| S | 83 | eigene Schiffe ein/aus | vpa2.pas:6677 |
| E | 69 | fremde Schiffe ein/aus | vpa2.pas:6653 |
| T | 84 | Spuren ein/aus | vpa2.pas:6678 |
| M | 77 | Minenfelder ein/aus | vpa2.pas:6673 |
| I | 73 | Ionenstürme ein/aus | vpa2.pas:6654 |
| U | 85 | UFOs und Wurmlöcher ein/aus | vpa2.pas:6679 |
| A | 65 | Markierungen ein/aus | vpa2.pas:6647 |
| Alt+A | $1E00 | eigener Interdictor gewählt: Tabelle des Störfelds; sonst nächste Markierungsmaske (wenn Markierungen eingeblendet) | vpa2.pas:6649 |
| P | 80 | Planetennamen ein/aus | vpa2.pas:6674 |
| N | 78 | Eingeborenenanzeige ein/aus | vpa2.pas:6676 |
| G | 71 | Schwerkraftfelder ein/aus | vpa2.pas:6681 |
| W | 87 | Warpkreise: Auswahlmenü | vpa2.pas:6683 |
| Y | 89 | Planeteninfos („Ynfo"): Auswahlmenü | vpa2.pas:6688 |
| X | 88 | Minenfeldexplosionen ein/aus | vpa2.pas:6907 |
| V | 86 | Teleportansicht ein/aus (nur Addon Teleport) | vpa2.pas:6680 |
| K | 75 | Sterne, Nebel, Schwarze Löcher, Trümmerscheiben ein/aus (nur planets.nu) | vpa2.pas:6655 |
| B | 66 | Heimatweltsektoren ein/aus (nur planets.nu) | vpa2.pas:6667 |
| L | 76 | Planetenverbindungen ein/aus | extfeat.pas:5470 |
| Strg+L | 12 | Planetenverbindungen: größte Entfernung eingeben (unter 10 gilt als Warp, extfeat.pas:5573) und zeichnen | extfeat.pas:5471 |
| C | 67 | PHost mit Fernsteuerung und gewähltem Schiff (RW, heute): Fernsteuerung; sonst Uhr ein/aus | vpa2.pas:6744 |
| F | 70 | wie C, sonst Vorhersage ein/aus | vpa2.pas:6753 |
| H | 72 | Anzeige der endgültigen Zufriedenheit umschalten | vpa2.pas:6689 |
| Z | 90 | Sortierung der Schiffsliste weiterschalten (0..3) | vpa2.pas:6692 |
| D | 68 | Planet ohne Basisansicht: Kampfstärke anzeigen umschalten | vpa2.pas:6787 |
| J | 74 | Planet: Höchstbevölkerung → Kolonistenprognose → aus | extfeat.pas:5463 |
| R | 82 | Reichweitenkreise für 1 bis 4 Züge | vpa2.pas:6561 |
| Strg+H | 8 | Kreise für Hypersprung (340 und 360 Lj); auf Ebene B der Sektorkreis. Rücktaste liefert denselben Code, ohne Strg geschieht nichts | vpa2.pas:6817 |
| Strg+E | 5 | Territorien zeichnen | extfeat.pas:5486 |
| Strg+C | 3 | Karte neu zeichnen | extfeat.pas:5474 |
| Strg+S | 19 | Maus und rechtes Feld zurücksetzen, neu zeichnen | vpa2.pas:6875 |
| Strg+V | 22 | Teleportliste | vpa2.pas:6842 |
| Strg+K | 11 | Sektor benennen (planets.nu, Ebene B) | vpa2.pas:6843 |
| Alt+O | $1800 | Vorhersage der Ionenstürme (THost/PHost: 1 und 2 Runden) bzw. Gefahrenfarben (planets.nu) | extfeat.pas:5484 |
| Alt+I | $1700 | Ionensturm: Wegpunkt/Drift | extfeat.pas:5482 |
| Alt+E | $1200 | Fluchtpunkte; liegt der Zeiger in Netz- oder Minenfeld, übernimmt der Räumpunktwähler | extfeat.pas:5483 |
| F9 / Umschalt+F9 / Alt+F9 | $4300 / $5C00 / $7000 | freier Kreis / Minenfeldkreis aus Torpedos / Minenfeldkreis aus Radius | vpa2.pas:6934 |
| Umschalt+F1 / Umschalt+F2 | $5400 / $5500 | Planeten / Schiffe der nächsten Runde (Vorschau) | vpa2.pas:6915 |
| Umschalt+F10 | $5D00 | Minensimulation | vpa2.pas:6939 |
| Umschalt+F11 | $8700 | Häufige Fehler (Common Mistakes) | vpa2.pas:6942 |
| Strg+P | 16 | Übersicht der PB-Codes | vpa2.pas:6858 |
| # | 35 | Qualitätsübersicht für Planeten, Basen, Schiffe (nur heute) | extfeat.pas:5442 |
| Alt+V | $2F00 | Qualitätsübersicht, Teleport (nur heute) | extfeat.pas:5443 |
| Strg+F10 | $6700 | Rohstoffstatistik | extfeat.pas:5479 |
| Strg+F11 | $8900 | Flottenbericht | extfeat.pas:5480 |
| Alt+C | $2E00 | Taschenrechner | vpa2.pas:6857 |
| Alt+B | $3000 | Bauschirm für Schiffe jedes Volks | vpa2.pas:6648 |
| F6 | $4000 | Planetenwirtschaft (Plansim) | vpa2.pas:6926 |
| F7 | $4100 | Planet suchen | vpa2.pas:6927 |
| F8, Umschalt+F7 | $4200 / $5A00 | Schiff suchen (F8 nur, solange TASKS nicht einkompiliert ist) | vpa2.pas:6932 |
| Strg+N | 14 | Notiz zu Planet oder Schiff | extfeat.pas:5475 |
| Strg+A / Strg+D | 1 / 4 | Objekt als erledigt / nicht erledigt markieren (RW, heute) | extfeat.pas:5445 |
| Alt+F1 | $6800 | nur noch Hinweis: Hilfedateien liegen in der Suite (vpa4.pas:2581) | vpa2.pas:6917 |
| Alt+P | $1900 | Kennwort ändern (RW) | vpa2.pas:6856 |
| Strg+Z | 26 | „InWarp"-Schiffe zurücksetzen, mit Rückfrage | vpa2.pas:6913 |

### An vpa.pas weitergereicht

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| F1 | $3B00 | Hilfe zum gewählten Objekt, sonst allgemeine Hilfe | vpa.pas:83 |
| Strg+F1 | $5E00 | Einzelheiten zu Schiff oder Wurmloch | vpa.pas:85 |
| F2 | $3C00 | Speichern | vpa.pas:86 |
| F3 | $3D00 | Nachrichten | vpa.pas:87 |
| Umschalt+F3 | $5600 | Objekt an Mitspieler übermitteln (RW, Objekt gewählt) | vpa.pas:88 |
| F4 | $3E00 | Bericht erzeugen | vpa.pas:89 |
| F5 | $3F00 | Kampfsimulator | vpa.pas:90 |
| F10 | $4400 | Punkteübersicht | vpa.pas:94 |
| Alt+D | $2000 | Diplomatie/Nachrichtenseite (nicht in der Simulation) | vpa.pas:95 |
| Alt+X, Alt+F4 | $2D00 / $6B00 | Beenden mit Speichern; bei gehaltenem Strg Frage „No changes will be saved" (vpaexit.pas:718-727); nicht in der Simulation | vpa.pas:97 |

### Gewählter Planet

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| f / Strg+F | 102 / 6 | Freundcode eingeben (`?` + Enter = Codeliste, vpa3.pas:857). Ist beim Eingabebeginn Strg gehalten, gilt die Änderung für alle eigenen Planeten mit demselben Code (vpa3.pas:844) | vpa2.pas:6796 |
| r / Strg+R | 114 / 18 | zufälliger Freundcode | vpa2.pas:6860 |
| Alt+R | $1300 | Planetenverwaltung (seit 4.1.82) | manager.pas |
| Alt+Q | $1000 | zufällige Codes für alle eigenen Planeten (bis 4.1.81 Alt+R) | vpa2.pas |
| Strg+Q | 17 | gleicher Zufallscode (bis 4.1.81 Strg+R) | vpa2.pas |
| q | 113 | Reichweite 6 Züge (bis 4.1.81 Umschalt+R) | vpa.pas |
| Alt+Umschalt+E | $F000 | Flucht über zwei Züge (seit 4.1.84) | extfeat.pas |
| m / a / d | 109 / 97 / 100 | Minen / Fabriken / Verteidigung bauen (RW); d auch bei fremdem Planeten: Bodenangriff simulieren | vpa2.pas:6827 |
| s | 115 | Vorräte verkaufen | vpa2.pas:6872 |
| t / x | 116 / 120 | Steuer der Eingeborenen / Kolonisten; t bei fremden oder alten Daten: Steuerrechner | vpa2.pas:6876 |
| Strg+T | 20 | Steuerrechner | vpa2.pas:6890 |
| b | 98 | Basisansicht; ohne Basis: bauen bzw. Bau zurücknehmen; in der Basisansicht: Bauschirm (über vpa.pas:81) | vpa2.pas:6709 |
| n | 110 | geplante Basis: Vorschau des Bauschirms | vpa2.pas:6834 |
| c | 99 | eigener Planet: Verteidigung simulieren, fremder: Bodenangriff simulieren; Basis mit Klonauftrag: Klonbau | vpa2.pas:6725 |
| k | 107 | Fabriken, Minen, Verteidigung, Steuern: selbst oder automatisch (seit 1.0.3) | vpa2.pas:6896 |
| Alt+U | $1600 | alle Schiffe am Planeten entladen | vpa2.pas:6897 |
| o / O, ü | 111 / 79, 129 | als erledigt markieren und weiter | vpa2.pas:6837 |
| p | 112 | zurück zur Planetenansicht; dort mit Addon Teleport: Teleportcode wählen | vpa2.pas:6847 |
| Strg+B | 2 | Borgrechner („Borgculator") | extfeat.pas:5473 |
| g | 103 | Entfernungsmodus: Wegpunkt an den Rand des Schwerkraftfelds legen | vpa2.pas:6812 |
| v | 118 | PHost mit GIVE: Planet oder Schiff übergeben | vpa2.pas:6762 |

### Gewählte Basis

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| d | 100 | Basisverteidigung bauen | vpa2.pas:6781 |
| t | 116 | Technikstufen ausbauen | vpa2.pas:6876 |
| y | 121 | Torpedos/Jäger kaufen | vpa2.pas:6909 |
| f / r | 102 / 114 | Schiff reparieren (Fix) / verwerten (Recycle) | vpa2.pas:6796 |
| o | 111 | Hauptauftrag wählen | vpa2.pas:6837 |

### Gewähltes Schiff

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| w | 119 | Warpfaktor (eine Ziffer) | vpa2.pas:6898 |
| m | 109 | Auftrag | vpa2.pas:6827 |
| e | 101 | Hauptgegner | vpa2.pas:6789 |
| f / r | 102 / 114 | Freundcode eingeben / zufällig; f bei fremdem Schiff: Daten vergessen | vpa2.pas:6796 |
| n | 110 | Name; im Entfernungsmodus: nächsten Reiseabschnitt anhängen | vpa2.pas:6834 |
| c | 99 | Fracht mit dem Planeten tauschen; im Entfernungsmodus: Tarnung umschalten | vpa2.pas:6725 |
| t | 116 | Fracht mit einem anderen Schiff tauschen | vpa2.pas:6876 |
| u | 117 | entladen | vpa2.pas:6894 |
| l | 108 | für den Bau laden (Load&Build) | vpa2.pas:6826 |
| y | 121 | Torpedos/Jäger kaufen | vpa2.pas:6909 |
| i | 105 | an der Basis reparieren, sonst (Addon Orbiter) Planetenbewegung | vpa2.pas:6819 |
| b / p | 98 / 112 | zur Basis / zum Planeten an diesem Ort | vpa2.pas:6709 |
| Q | 81 | Schiffsfunktionen anzeigen | vpa2.pas:6859 |
| h | 104 | fremdes Schiff ohne Rumpf: Rumpf eingeben | vpa2.pas:6816 |
| a | 97 | fremdes Schiff ohne Rumpf: alle / nur Rümpfe des Volks | vpa2.pas:6702 |
| s | 115 | Strahlenzahl für die Räumrechnung ändern (RW) | vpa2.pas:6872 |

### Gewähltes Minenfeld

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| t / e | 116 / 101 | Zahl der Strahlen (Minen / Räumung) 1..10 umlaufend | vpa2.pas:6888 |
| a / s | 97 / 115 | Ammo-Wert +1 / -1 (0..99 umlaufend) | vpa2.pas:6702 |
| r / u | 114 / 117 | Zielradius / Zieleinheiten: nötige Torpedos rechnen | vpa2.pas:6860 |

### Gewählte Markierung und Markierung setzen

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Einfg | $5200 | Markierung setzen; Pfeil links/rechts Farbe, auf/ab Art, Enter übernimmt, Esc bricht ab (vpa2.pas:5948-5956) | vpa2.pas:6635 |
| Entf | $5300 | Markierung löschen (nur heute, nicht wenn an Nachricht gebunden) | vpa2.pas:6636 |
| t | 116 | Text (20 Zeichen) | vpa2.pas:6876 |
| a | 97 | Textlage mit Pfeiltasten wählen, Enter/Esc | vpa2.pas:6702 |
| r | 114 | Radius eines Kreises | vpa2.pas:6860 |

## Zielwähler auf der Karte

Während dieser Schleifen meldet ein Linksklick den Code $FD00 (`ClickKeys`, mouse.pas:173-185), und das Rad vergrößert.


### Räumpunkte (`WebChoose`) und Fluchtpunkte (`EscapeShip`)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Links, Auf / Rechts, Ab | $4B00 $4800 / $4D00 $5000 | voriger / nächster Punkt, umlaufend | vpa2.pas:804 |
| Bild auf / Bild ab | $4900 / $5100 | zehn Punkte weiter (nur Räumpunkte) | vpa2.pas:806 |
| Tab, Rad vor / Umschalt+Tab, Rad zurück / Strg+Tab | 9 $FB00 / $0F00 $FC00 / $9400 | näher / weiter / ganze Karte | vpa2.pas:808 |
| Linksklick | $FD00 | nächstliegenden Punkt wählen; zweiter Klick binnen 500 ms oder Klick mit Strg übernimmt (nur Räumpunkte) | vpa2.pas:789 |
| Enter, Strg+Enter | 13, 10 | übernehmen | vpa2.pas:788 |
| Esc | 27 | zurück | vpa2.pas:812 |
| Fluchtpunkte: dieselben Tasten ohne Bild auf/ab | wie oben | Klick wählt nur, Enter/Strg+Enter setzt | extfeat.pas:4458 |

### Störfelder (`InterdictTable`, `Alt+A`)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Links, Auf / Rechts, Ab | $4B00 $4800 / $4D00 $5000 | Warp, mit Anschlag | vpa2.pas:885 |
| Enter / Esc | 13 / 27 | Warp und Auftrag Interdict setzen / zurück | vpa2.pas:888 |

### Heimatwelt des Sektors (`SecChooseHW`)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Auf / Ab | $4800 / $5000 | Zeile, mit Anschlag | vpa2.pas:2446 |
| Bild auf / Bild ab | $4900 / $5100 | zehn Zeilen | vpa2.pas:2448 |
| Linksklick | $FD00 | nächster Planet im Kreis; Doppelklick (500 ms) oder mit Strg: setzen | vpa2.pas:2429 |
| Strg+H | 8 | Kreisradius | vpa2.pas:2420 |
| Enter, Strg+Enter | 13, 10 | setzen | vpa2.pas:2427 |
| Entf | $5300 | Festlegung löschen, zurück zur Schätzung | vpa2.pas:2451 |
| Esc | 27 | zurück | vpa2.pas:2451 |

### Ziel wählen (`MouseGetTarget`, z. B. Linienende)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Pfeile / Alt+Pfeile | $4B00.. / $9B00.. | Zeiger 1 Schritt / 10 Pixel | vpa4.pas:289 |
| Enter | 13 | übernehmen; verlangt der Aufrufer Strg, setzt Enter nur einen Zwischenpunkt | vpa4.pas:297 |
| Linksklick | - | übernehmen, ggf. nur mit gehaltenem Strg | vpa4.pas:306 |
| Rechtsklick, Esc | 27 | Abbruch | vpa4.pas:309 |

## Allgemeine Eingaben


### Menüs (`ChooseMenu`)

Für alle Auswahllisten: Auftrag, Gegner, Basisauftrag, Rumpf, Waffen, Einstellungen, Teleport, Schiffswahl.

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Auf / Ab | $4800 / $5000 | Zeile, mit Anschlag | screen.pas:694 |
| Bild auf / Bild ab | $4900 / $5100 | erst an den Rand des Ausschnitts, dann eine Seite | screen.pas:706 |
| Pos1 / Ende | $4700 / $4F00 | erster / letzter Eintrag | screen.pas:716 |
| Tab, Umschalt+Tab, Strg+Tab | 9 $0F00 $9400 | Karte vergrößern (nur Teleportliste) | screen.pas:722 |
| Leertaste | 32 | Karte auf den Planeten zentrieren (nur Teleportliste) | screen.pas:725 |
| ? | 63 | Zusatzhilfe, falls der Aufrufer sie anbietet | screen.pas:726 |
| F1 | $3B00 | Hilfe, falls angegeben; das Menü wird danach neu aufgebaut | screen.pas:733 |
| a..z | 97..122 | nächster Eintrag mit diesem Anfangsbuchstaben, solange nichts getippt ist | screen.pas:744 |
| 1..9, 0 | 49..57, 48 | 1..9 = Zeile des Ausschnitts; 0 springt auf Zeile top+10, also die elfte | screen.pas:762 |
| Großbuchstaben, Ziffern, Leerzeichen, - . | - | Eintrag nach getipptem Anfang suchen | screen.pas:766 |
| Enter / Esc | 13 / 27 | wählen / abbrechen | screen.pas:787 |

### Eingabefeld (`GetStr`, `GetStrMore`)

Der Tastencode wird auf ein Byte gekürzt; erweiterte Tasten (Pfeile, F-Tasten) ergeben 0 und bewirken nichts. Es gibt keinen beweglichen Cursor.

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Zeichen | 32..175, 224..239 | anhängen; bei `GetStr` löscht das erste Zeichen den angezeigten Vorgabetext | screen.pas:844 |
| Rücktaste, Strg+Rücktaste | 8, 127 | letztes Zeichen löschen | screen.pas:847 |
| Enter | 13 | fertig; einstellige Felder enden sofort nach dem Zeichen | screen.pas:863 |
| Esc | 27 | leeren und abbrechen | screen.pas:864 |

### Zahlenfelder mit Pfeilen

Gleiches Schema in: Minen/Fabriken/Verteidigung, Vorräte, Basisverteidigung, Kauf, Fracht, Zahl der Schiffe, Zielradius, Bodenangriff.

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Links / Rechts | $4B00 / $4D00 | -1 / +1; mit Umschalt bis zum kleinsten / größten Wert | vpa3.pas:1705 |
| Strg+Links / Strg+Rechts | $7300 / $7400 | -10 / +10 | vpa3.pas:1709 |
| Alt+Links / Alt+Rechts | $9B00 / $9D00 | -100 / +100 | vpa3.pas:1711 |
| 0..9 | 48..57 | Zahl eintippen | vpa3.pas:1713 |
| Auf / Ab | $4800 / $5000 | Zeile wechseln (Minen, Fabriken, Verteidigung; umlaufend) | vpa3.pas:1695 |
| F1 | $3B00 | Hilfeseite 5 | vpa3.pas:1722 |
| Enter, Esc | 13, 27 | beide beenden das Feld; die Änderung ist schon gebucht | vpa3.pas:1729 |
| Vorräte verkaufen | wie oben | gleiches Schema | vpa3.pas:1763 |
| Basisverteidigung | wie oben | gleiches Schema | vpa3.pas:1914 |
| Torpedos/Jäger kaufen | wie oben | gleiches Schema | vpa3.pas:2272 |
| Anzahl (\`HowMany\`) | wie oben | gleiches Schema | vpa3.pas:1491 |
| Zielradius Minenfeld | wie oben | gleiches Schema | vpa3.pas:535 |
| Bodenangriff, eigene Verteidigung | wie oben | Umschalt wirkt hier nicht; Auf/Ab wechselt das Feld | vpa4.pas:1773 |

### Fracht (`TransferCargo`)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Auf / Ab | $4800 / $5000 | Zeile, leere Zeilen werden übersprungen | vpa3.pas:2506 |
| Links / Rechts | $4B00 / $4D00 | 1 kt nach links / rechts, mit Umschalt alles | vpa3.pas:2520 |
| Strg+Pfeil / Alt+Pfeil | $7300 $7400 / $9B00 $9D00 | 10 / 100 kt | vpa3.pas:2524 |
| Tab | 9 | Eingabespalte wechseln | vpa3.pas:2528 |
| 0..9 | 48..57 | Menge der Spalte eintippen (unter 20000) | vpa3.pas:2532 |
| F1 / Enter, Esc | $3B00 / 13, 27 | Hilfe / beenden | vpa3.pas:2548 |

### Steuer (`SetTaxes`)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Links / Rechts | $4B00 / $4D00 | -1 / +1 %, mit Umschalt 0 / 100 | vpa4.pas:186 |
| Strg+Links / Strg+Rechts | $7300 / $7400 | -10 / +10 % | vpa4.pas:196 |
| 0..9 | 48..57 | Satz eintippen | vpa4.pas:206 |
| F1 / Enter, Esc | $3B00 / 13, 27 | Hilfe / beenden; Esc stellt den alten Satz nicht wieder her (Zeile 226 auskommentiert) | vpa4.pas:218 |

### Technikstufen

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Auf / Ab | $4800 / $5000 | Bereich | vpa3.pas:2902 |
| Links / Rechts | $4B00 / $4D00 | Stufe -1 / +1 | vpa3.pas:2912 |
| F1 / Enter, Esc | $3B00 / 13, 27 | Hilfe / beenden | vpa3.pas:2914 |

### Taschenrechner (Alt+C)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| 0..9 | 48..57 | Ziffer | vpa4.pas:1841 |
| + - * / | - | Rechenart, nur eine gleichzeitig | vpa4.pas:1858 |
| Enter, = | 13, 61 | rechnen | vpa4.pas:1867 |
| s | 115 | Quadratwurzel | vpa4.pas:1875 |
| Rücktaste | 8 | letzte Ziffer löschen | vpa4.pas:1849 |
| Entf (und jede andere erweiterte Taste) | Low-Byte 0 | alles löschen; siehe ORIGINAL_BUGS | vpa4.pas:1891 |
| Esc | 27 | zurück | vpa4.pas:1901 |

## Bauschirm (Basis `b`, Vorschau `n`, Klon `c`, Alt+B)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Auf / Ab | $4800 / $5000 | Teil in der Spalte, umlaufend | building.pas:1560 |
| Bild auf / Bild ab | $4900 / $5100 | fünf Teile weiter | building.pas:1560 |
| Links / Rechts | $4B00 / $4D00 | Spalte Rumpf, Triebwerk, Strahlen, Torpedos; nicht passende werden übersprungen | building.pas:1572 |
| b / t | 98 / 116 | Zahl der Strahlen / Rohre (Links, Rechts, Enter, Esc; building.pas:825-830) | building.pas:1586 |
| + / - | 43 / 45 | Teil bauen / verkaufen (RW) | building.pas:1590 |
| s | 115 | Schiff in Auftrag geben bzw. Auftrag zurücknehmen; nur wenn die Ausbaukosten (U) eingeblendet sind | building.pas:1615 |
| U | 85 | Ausbaukosten ein/aus | building.pas:1599 |
| n | 110 | Vorschau nächste Runde (nur heute) | building.pas:1600 |
| Q, F | 81, 70 | Rumpffunktionen | building.pas:1605 |
| Buchstabe an einer Fähigkeit | - | Hilfetext der Fähigkeit | building.pas:1610 |
| Alt+B | $3000 | Bauschirm für alle Völker | building.pas:1433 |
| F1 / Esc | $3B00 / 27 | Hilfe / zurück | building.pas:1592 |
| Alt+B-Ansicht, Volkszeile: Links / Rechts | $4B00 / $4D00 | Volk wechseln, umlaufend | building.pas:1446 |
| Alt+B-Ansicht, Volkszeile: Ab, Enter | $5000, 13 | in die Rumpfliste | building.pas:1461 |
| Alt+B-Ansicht, Liste: Auf / Ab / Bild auf / Bild ab | $4800 $5000 $4900 $5100 | -1 / +1 / -5 / +5; Auf am Anfang geht in die Volkszeile | building.pas:1468 |
| Bestätigung (\`ConfirmBuild\`) | y, Y | jede andere Taste heißt nein | building.pas:1168 |
| Völkerliste (\`ChooseOneRace\`) | $4800 $5000 13 27 | Auf/Ab umlaufend, Enter, Esc | building.pas:1729 |

## Nachrichten (F3)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Links / Rechts | $4B00 / $4D00 | vorige / nächste Nachricht, umlaufend; unterdrückte (Killfile) werden übersprungen, mit Umschalt nicht (`NextMsg`, messages.pas:1678) | messages.pas:1751 |
| Auf / Ab | $4800 / $5000 | Gruppe: eingehend, ausgehend, VCR, Hostberichte | messages.pas:1753 |
| Pos1 / Ende | $4700 / $4F00 | erste / letzte | messages.pas:1763 |
| Enter | 13 | je Gruppe wie m (eingehend), e (ausgehend), v (VCR), m (Bericht); Tabelle messages.pas:95 | messages.pas:1748 |
| n, Einfg | 110, $5200 | neue Nachricht (RW, heute) | messages.pas:1766 |
| r / f / l | 114 / 102 / 108 | antworten / weiterleiten / aus Datei laden | messages.pas:1765 |
| e | 101 | ausgehende bearbeiten | messages.pas:1773 |
| d, Entf | 100, $5300 | ausgehende löschen | messages.pas:1780 |
| s | 115 | in Datei schreiben | messages.pas:1795 |
| m | 109 | zum Objekt der Nachricht; ohne Objekt, aber mit Absender: antworten | messages.pas:1800 |
| v | 118 | Kampfaufzeichnung ansehen | messages.pas:1806 |
| k / u | 107 / 117 | Betreff unterdrücken / wieder zeigen (Killfile) | messages.pas:1811 |
| c | 99 | PHost-Befehle (nur PHost) | messages.pas:1787 |
| F1 / Esc | $3B00 / 27 | Hilfe / zurück | messages.pas:1827 |

### Nachrichteneditor

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Pfeile, Pos1, Ende | $4B00 $4D00 $4800 $5000 $4700 $4F00 | Cursor in 40 x 16 Zeichen | messages.pas:781 |
| Bild auf / Bild ab | $4900 / $5100 | erste / letzte Zeile | messages.pas:787 |
| Entf / Rücktaste | $5300 / 8 | Zeichen löschen; Entf am Zeilenende zieht die Folgezeile heran | messages.pas:789 |
| Enter / Strg+Y | 13 / 25 | Zeile teilen / löschen | messages.pas:836 |
| Esc, F2, F10 | 27, $3C00, $4400 | Eingabe beenden, danach Frage (Enter, Esc oder zwei Buchstaben, messages.pas:561) | messages.pas:840 |

### Empfängerwahl und Dateiauswahl

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Auf / Ab | $4800 / $5000 | Zeile, umlaufend, ausgeschiedene Völker werden übersprungen | messages.pas:908 |
| Leertaste | 32 | Empfänger markieren | messages.pas:910 |
| Enter / Esc | 13 / 27 | fertig / abbrechen | messages.pas:917 |
| Textdatei: Pfeile, Enter, Esc | $4B00 $4D00 $4800 $5000 | Ausschnitt verschieben, übernehmen, abbrechen | messages.pas:1077 |

## Punkte (F10)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| n, N | 110, 78 | planets.nu: NU-Tabelle | scores.pas:373 |
| Alt+D | $2000 | planets.nu: Nachrichtenseite | scores.pas:379 |
| - / + (auch _ und =) | 45 / 43 | frühere / spätere Runde; mit Umschalt Vergleichsrunde | scores.pas:380 |
| Strg+- / Strg++ | $8E00 / $9000 | erste / letzte Runde | scores.pas:404 |
| u, U | 117, 85 | PHost-Punktetabellen (UTIL.DAT) | scores.pas:412 |
| F1 / Esc | $3B00 / 27 | Hilfe / zurück | scores.pas:407 |

### NU-Tabelle

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Auf / Ab | $4800 / $5000 | Volk | scores.pas:2179 |
| Enter | 13 | Nachrichtenseite dieses Spielers | scores.pas:2183 |
| a / p | 97 / 112 | Vorteile / Spielerseite | scores.pas:2181 |
| - / + | 45 / 43 | ältere / neuere Runde | scores.pas:2184 |
| F1 / n, Esc | $3B00 / 110, 27 | Hilfe / zurück | scores.pas:2182 |

### Vorteilsliste (`NuAdvList`)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Auf / Ab, Bild auf / Bild ab | $4800 $5000 $4900 $5100 | blättern | scores.pas:642 |
| Links / Rechts / Pos1 | $4B00 $4D00 / $4700 | voriges / nächstes / eigenes Volk | scores.pas:646 |
| F1 / Esc | $3B00 / 27 | Hilfe / zurück | scores.pas:649 |

### Spielerseite (`PProfPage`)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Bild auf / Bild ab | $4900 / $5100 | voriger / nächster Spieler, umlaufend | scores.pas:1026 |
| F1 / Esc | $3B00 / 27 | Hilfe / zurück | scores.pas:1028 |

## Diplomatie (Alt+D)


### planets.nu

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Auf / Ab | $4800 / $5000 | Spieler | scores.pas:1891 |
| Links / Rechts | $4B00 / $4D00 | Beziehungsstufe senken / heben; Allianzbruch nur nach y (scores.pas:1847-1849) | scores.pas:1893 |
| Enter | 13 | Nachrichten mit diesem Spieler | scores.pas:1895 |
| a / p | 97 / 112 | Vorteile / Spielerseite | scores.pas:1896 |
| F10, n | $4400, 110 | NU-Tabelle | scores.pas:1888 |
| F1 / Esc | $3B00 / 27 | Hilfe / zurück | scores.pas:1898 |

### Nachrichtenverlauf

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Bild auf / Bild ab | $4900 / $5100 | eine Nachricht blättern | scores.pas:1812 |
| Enter | 13 | schreiben | scores.pas:1814 |
| n / F10 / F1 / Esc | 110 / $4400 / $3B00 / 27 | Notiz zum Spieler (40 Zeichen) / NU-Tabelle / Hilfe / zurück | scores.pas:1816 |
| Editor: Pfeile, Pos1, Ende, Entf, Rücktaste | $4B00 $4D00 $4800 $5000 $4700 $4F00 $5300 8 | bearbeiten | scores.pas:1748 |
| Editor: Enter, Strg+Enter | 13, 10 | neue Zeile | scores.pas:1756 |
| Editor: Esc | 27 | „Save message?": Enter, y, j = ja; Esc, n = nein | scores.pas:1760 |

### PHost

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Auf / Ab | $4800 / $5000 | Volk | phdiplo.pas:534 |
| Links / Rechts / Pos1 / Ende | $4B00 $4D00 $4700 $4F00 | Spalte 0..6 | phdiplo.pas:536 |
| Leertaste, Enter | 32, 13 | umschalten | phdiplo.pas:540 |
| +, = / - / ~, \` | - | gewähren / entziehen / bedingt (Spalten 1..5) | phdiplo.pas:541 |
| a | 97 | alle Stufen | phdiplo.pas:544 |
| r / d / c | 114 / 100 / 99 | Volk umbenennen / Fernsteuerung-Vorgabe / Befehlsliste | phdiplo.pas:550 |
| F1 / Esc | $3B00 / 27 | Hilfe / zurück | phdiplo.pas:559 |

### THost

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Auf / Ab | $4800 / $5000 | Volk | phdiplo.pas:661 |
| Leertaste, Enter, Rechts / Links | 32 13 $4D00 / $4B00 | nächste / vorige Stufe (nichts, ffX, FFX, eeX) | phdiplo.pas:663 |
| Entf, 0 | $5300, 48 | nichts senden | phdiplo.pas:665 |
| F1 / Esc | $3B00 / 27 | Hilfe / zurück | phdiplo.pas:666 |

### PHost-Befehlsliste, Vorlagen, Codeliste

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Befehle: Auf / Ab | $4800 / $5000 | Zeile | phdiplo.pas:872 |
| Befehle: Einfg, n / t | $5200, 110 / 116 | aus Vorlage / Freitext | phdiplo.pas:874 |
| Befehle: Enter, e / Entf, d | 13, 101 / $5300, 100 | bearbeiten / löschen | phdiplo.pas:881 |
| Befehle: F1 / Esc | $3B00 / 27 | Hilfe / zurück | phdiplo.pas:900 |
| Vorlagen: Auf, Ab, Pos1, Ende, Enter, Esc | $4800 $5000 $4700 $4F00 13 27 | wählen | phdiplo.pas:772 |
| Freundcodes (\`FCPick\`): Auf, Ab, Bild auf, Bild ab, Pos1, Ende | $4800 $5000 $4900 $5100 $4700 $4F00 | Zeile | phdiplo.pas:1223 |
| Freundcodes: Zeichen außer ? | 33..126 | zum Code mit diesem Anfang springen | phdiplo.pas:1229 |
| Freundcodes: Enter / Esc | 13 / 27 | übernehmen / abbrechen | phdiplo.pas:1244 |

## Kampfsimulator (F5)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Auf / Ab | $4800 / $5000 | Zeile 1..12, rechts 0..12, umlaufend; ohne Namen immer Zeile 1 | vcs.pas:1803 |
| Links / Rechts | $4B00 / $4D00 | Seite | vcs.pas:1809 |
| Enter | 13 | Wert eingeben (ModShip / ModPln) | vcs.pas:1811 |
| + / - | 43 / 45 | Wert ändern | vcs.pas:1817 |
| Leertaste | 32 | gewähltes Schiff bzw. (rechts) Planet übernehmen | vcs.pas:1822 |
| Tab | 9 | Seiten tauschen (nur wenn rechts ein Schiff steht) | vcs.pas:1830 |
| f / l / a / o | 102 / 108 / 97 / 111 | Fed-Bonus / Anti-LeftWin / Animation / Ton umschalten | vcs.pas:1836 |
| e | 101 | Triebwerksbonus in % (bis 100) | vcs.pas:1869 |
| s / S | 115 / 83 | simulieren mit Zufallsstart +1 / -1; ohne Animation Serie | vcs.pas:1851 |
| n | 110 | Zahl der Kämpfe je Serie weiterschalten | vcs.pas:1861 |
| w / W | 119 / 87 | ungünstigster Fall links / rechts | vcs.pas:1862 |
| v / r | 118 / 114 | letzten Kampf ansehen / Ergebnis als neue Ausgangswerte | vcs.pas:1868 |
| 1..9 | 49..57 | Geschwindigkeit | vcs.pas:1879 |
| x / X | 120 / 88 | PHost-Erfahrungsstufe +1 / -1 | vcs.pas:1884 |
| F1 / Esc | $3B00 / 27 | Hilfe / zurück; Einstellungen gehen nach VPA64VCR.INI | vcs.pas:1891 |

### Kampfanzeige (THost und PHost)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| 1..9 / - / + | 49..57 / 45 / 43 | Geschwindigkeit setzen / langsamer / schneller | tcombat.pas:1109 |
| Leertaste | 32 | Einzelschritt; jede Taste ein Schritt, Enter oder Esc beendet ihn (tcombat.pas:473); nur THost | tcombat.pas:1112 |
| o | 111 | Ton an/aus | tcombat.pas:1113 |
| Esc | 27 | ohne Anzeige zu Ende rechnen | tcombat.pas:1108 |
| PHost-Anzeige | 27, 49..57, -, +, o | wie oben, ohne Einzelschritt | tcombat.pas:2039 |
| Ende | jede | nach dem Kampf | tcombat.pas:1319 |

## Planetenwirtschaft (F6)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| +, =, Rechts / -, _, Links | $4D00 / $4B00 | eine Runde vor / zurück | plansim.pas:1318 |
| Strg+Rechts / Strg+Links | $7400 / $7300 | zehn Runden | plansim.pas:1333 |
| Tab | 9 | hervorgehobene Kurve wechseln | plansim.pas:1291 |
| 1..9 | 49..57 | Kurve ein/aus; es gibt nur 8, 9 greift daneben (ORIGINAL_BUGS) | plansim.pas:1302 |
| e / r / g | 101 / 114 / 103 | Volk / Eingeborene / Regierungsform | plansim.pas:1408 |
| k / b / z | 107 / 98 / 122 | Plündern / RGA / Hiss | plansim.pas:1383 |
| m / a / d | 109 / 97 / 100 | Minen / Fabriken / Verteidigung | plansim.pas:1418 |
| s / f | 115 / 102 | Vorräte / Megacredits | plansim.pas:1436 |
| p / t / h | 112 / 116 / 104 | Eingeborene: Clans / Steuer / Zufriedenheit | plansim.pas:1448 |
| o / x / y | 111 / 120 / 121 | Kolonisten: Clans / Steuer / Zufriedenheit | plansim.pas:1469 |
| c | 99 | Temperatur | plansim.pas:1487 |
| n / i / u / l | 110 / 105 / 117 / 108 | Neutronium / Tritanium / Duranium / Molybdän | plansim.pas:1493 |
| F1 / Esc | $3B00 / 27 | Hilfe / zurück | plansim.pas:1286 |

## Simulation, Vergleichsseite (Alt+S)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Auf / Ab, Bild auf / Bild ab | $4800 $5000 $4900 $5100 | Zeile | simul.pas:2282 |
| Leertaste | 32 | Zeile zum Übernehmen markieren | simul.pas:2286 |
| a / t | 97 / 116 | alle / markierte Befehle übernehmen, danach Protokoll | simul.pas:2291 |
| Enter | 13 | zum Schiff, Planeten oder Minenfeld | simul.pas:2299 |
| n, Esc / F1 | 110, 27 / $3B00 | zurück / Hilfe | simul.pas:2304 |

## Qualitätsübersicht (#, Alt+V)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Auf / Ab, Bild auf / Bild ab, Pos1 / Ende | $4800 $5000 $4900 $5100 $4700 $4F00 | Zeile; die Karte folgt | extfeat.pas:944 |
| Strg+A / Strg+D / / | 1 / 4 / 47 | erledigt / offen / umschalten | extfeat.pas:986 |
| P / B / S / V | 80 / 66 / 83 / 86 | Filter Planeten / Basen / Schiffe / Teleport | extfeat.pas:999 |
| z | 122 | Karte zentrieren | extfeat.pas:994 |
| Enter | 13 | Objekt wählen; in der Teleportliste den Code ändern | extfeat.pas:1029 |
| F1 / Esc | $3B00 / 27 | Hilfe / zurück | extfeat.pas:1023 |

## Statistik, Borgrechner, Flottenbericht, Notizen, Fehlerliste


### Rohstoffstatistik (Strg+F10)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| - / + | 45 / 43 | Runde | extfeat.pas:1989 |
| c n m a d s f e r u o p b h | - | Wert 01..0E in der Kurve ein/aus | extfeat.pas:2006 |
| C N S F E R U O B H | - | zweite Reihe (Variante $01xx); M, A, D, P sind auskommentiert | extfeat.pas:2021 |
| Strg+E / Strg+R / Strg+U / Strg+O | 5 / 18 / 21 / 15 | dritte Reihe (Variante $02xx) | extfeat.pas:2043 |
| Alt+C | $2E00 | alle Kurven löschen | extfeat.pas:2051 |
| Links / Rechts | $4B00 / $4D00 | voriges / nächstes Volk mit Daten | extfeat.pas:2076 |
| Umschalt+F3 | $5600 | Runde übermitteln | extfeat.pas:2061 |
| Strg+F3 | $6000 | ohne Wirkung, Rumpf auskommentiert | extfeat.pas:2065 |
| F1 / Esc | $3B00 / 27 | Hilfe / zurück | extfeat.pas:2055 |

### Borgrechner (Strg+B)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Auf / Ab | $4800 / $5000 | Runde; Ab hängt am Ende eine Zeile an | extfeat.pas:3420 |
| Entf | $5300 | letzte Zeile löschen | extfeat.pas:3433 |
| Leertaste | 32 | Werte in den Planeten übernehmen | extfeat.pas:3416 |
| o / g | 111 / 103 | Volk / Strategie (Links, Rechts, Enter, Esc) | extfeat.pas:3445 |
| e n h t u m a d s c p x | - | Klima, Eingeborene, deren Zufriedenheit und Steuer, Geld, Minen, Fabriken, Verteidigung, Vorräte, Kolonisten, deren Zufriedenheit und Steuer | extfeat.pas:3439 |
| r | 114 | Datei schreiben | extfeat.pas:3493 |
| Alt+C | $2E00 | Tabelle zurücksetzen | extfeat.pas:3417 |
| F1 / Esc | $3B00 / 27 | Hilfe / zurück | extfeat.pas:3410 |

### Flottenbericht (Strg+F11)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Auf / Ab, Bild auf / Bild ab, Pos1 / Ende | $4800 $5000 $4900 $5100 $4700 $4F00 | blättern | extfeat.pas:5131 |
| Esc | 27 | zurück | extfeat.pas:5145 |

### Notiz (Strg+N)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| - / + | 45 / 43 | Runde | extfeat.pas:4107 |
| e / c | 101 / 99 | bearbeiten / löschen (Rückfrage nach ConfirmNotes) | extfeat.pas:4109 |
| Enter, Esc | 13, 27 | zurück | extfeat.pas:4141 |
| Editor | wie Nachrichteneditor | gleiche Tasten, Ende mit Esc, F2, F10 | extfeat.pas:3937 |

### Häufige Fehler (Umschalt+F11)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Menütasten, Enter | 13 | zum Objekt; „Configure" öffnet die Prüfungen | vpa4.pas:1143 |

### Einstellungsmenü (`ini_showmenu`)

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Enter auf Eintrag | 13 | Ja/Nein umschalten, Zahlen um 1000 bis 5000 umlaufend | ini.pas:225 |
| Enter auf Done / Reload / Save / Edit | 13 | schließen / neu lesen / speichern / `edit.com` starten (auf Win64 nicht vorhanden) | ini.pas:225 |
| Esc | 27 | schließen | ini.pas:225 |

## Start und Konsole

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Unpack (y/n) ? | y, n | neue RST entpacken; ohne `/B` | vpainit.pas:1632 |
| Kennwort: Zeichen, Rücktaste, Enter, Esc | 32..255, 8, 13, 27 | höchstens 10 Zeichen | vpainit.pas:1743 |
| Schiffe außerhalb der Karte | jede Taste, Linksklick | Warnung bestätigen | vpainit.pas:1453 |
| Speichern beim Ende mit Strg | y, n | „No changes will be saved" | vpaexit.pas:726 |
| Alles nach dem Hilfetext | Hotkeys der Hilfeseite | Hilfeseiten verzweigen über `$`-Einträge der HLP-Datei; Esc schließt | vhlp.pas:275 |
| Bildschirmschoner | jede Taste | beendet ihn | scrsaver.pas:264 |

## Fenster und Tastaturschicht

| Taste | Code | Wirkung | Quelle |
|---|---|---|---|
| Alt+Enter, F11 | #0#28, #0#133 | Fenster/Vollbild; wird abgefangen und erreicht VPA nie | keyboard.pas:47 |

## Suite

Das Konsolenmenü liest ganze Zeilen; die Anleitung, der INI-Editor und die Eingabezeile lesen einzelne Tasten. Tastenbedienung gibt es dort nur unter Windows (suitecon.pas).

| Bereich | Taste | Wirkung | Quelle (orig/src/) |
|---|---|---|---|
| Konsolen-Suite, Hauptmenü (Eingabe + Enter) | Nummer; N, D, A, C, S, P, H oder ?, F, L, Q | Spiel wählen; neues Spiel, Spiel löschen, alle prüfen, Einrichtung prüfen, Statistik, INI bearbeiten, Anleitung, Hilfedateien, Sprache, Ende | suite/vpa64suite.pas:2698 |
| Konsolen-Suite, Spielmenü (Eingabe + Enter) | G, H, V, R, U, L, S, B, T, M, K, E, ?, O, I, #, P, Z, Q | alles nacheinander, holen, VPA64 + hochladen, Randmax64, hochladen, anmelden, Serverliste, Sicherung, Zug fertig, Nachrichten, Kampfsimulator, randmax.ini, Anleitung, Einstellungen, Profile, fehlende Züge, Parameter, zurück, Ende | suite/vpa64suite.pas:2451 |
| Konsolen-Suite, Spiel löschen | L, A, D | nur aus der Liste, mit ZIP löschen, ohne Sicherung löschen | suite/vpa64suite.pas:2203 |
| Anleitung (Konsole) | Auf, Ab, Bild auf, Bild ab, Leertaste, Pos1, Ende | blättern; Rad drei Zeilen | suite/suiteview.pas:756 |
| Anleitung (Konsole) | Tab / Umschalt+Tab | nächste / vorige Überschrift | suite/suiteview.pas:759 |
| Anleitung (Konsole) | C, I / F, / / N, F3 / L / Q, Esc | Inhalt / suchen / weitersuchen / Sprache / Ende | suite/suiteview.pas:778 |
| INI-Editor (Konsole) | Auf, Ab, Bild auf, Bild ab, Pos1, Ende, Rad | Eintrag | suite/suiteedit.pas:1477 |
| INI-Editor (Konsole) | Enter, Leertaste / Einfg / Entf | bearbeiten / Zeile einfügen (randmax) / Vorgabe bzw. Zeile löschen | suite/suiteedit.pas:1485 |
| INI-Editor (Konsole) | F1, ? / F2 / S / X / Q, Esc | Hilfe / Datei-Info / speichern / extern bearbeiten / Ende | suite/suiteedit.pas:1483 |
| INI-Editor (Konsole) | + / - | Schriftgröße | suite/suiteedit.pas:1473 |
| Eingabezeile (Konsole) | Links, Rechts, Pos1, Ende, Rücktaste, Entf, Enter, Esc | bearbeiten, übernehmen, abbrechen | suite/suiteedit.pas:1126 |
| Fenster-Suite | Strg++, Strg+-, F1 | Schriftgröße, Anleitung | suite-godot/scripts/main.gd:1470 |
| Fenster-Suite, Anleitung | Strg++, Strg+-, Strg+0, Strg+Rad, Strg+F, F3, Umschalt+F3, Esc | Schrift, suchen, weiter/zurück suchen, schließen | suite-godot/scripts/guide_view.gd:584 |
| Fenster-Suite, Anleitung | Bild auf, Bild ab, Pos1, Ende, Auf, Ab, Leertaste | blättern | suite-godot/scripts/guide_view.gd:625 |
| Fenster-Suite, Einstellungen | Strg+S, Strg++, Strg+-, Strg+0, Strg+Rad, Esc, Entf, F1 | speichern, Schrift, schließen, Vorgabe, Info | suite-godot/scripts/settings_editor.gd:1545 |

## Randgen64, Randmax64, c2nu

Reine Kommandozeilenprogramme ohne Tastenabfrage: in `randgen64.pas` und den Konsolenteilen von Randmax gibt es kein `ReadKey`, `ReadLn` liest nur Dateien. `randmax_gui.pas` ist die Delphi-Oberfläche und wird von `randmax64/build.sh` nicht als Programm gebaut.

## Nicht im Upload aktiv

- Aufgabenprogrammierung (`tasks.pas`, F8): nur mit `TASKS`, das in `switches.inc` nicht gesetzt ist. Tasten in tasks.pas:866-923, 968-978.
- Allianzfenster aus PCC (`EditAlliances`, phostm.pas:1207-1247) mit H und T: wird nirgends aufgerufen; an seine Stelle ist `phdiplo.pas` getreten.
