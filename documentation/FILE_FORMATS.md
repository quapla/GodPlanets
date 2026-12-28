# Dateiformate

Quelle: `orig/src` (Upload) und `orig/c2nu-upload/c2nu` (c2nu.pl 0.4.42, c2connect.pl 0.3.7-vpa64.3). Kurzform der Stellen: Dateiname:Zeile; Pfade am Ende. Offsets sind dezimal und beginnen bei 0.

## Allgemeines

- Alle Zahlen sind Little Endian. `int` = 16 Bit mit Vorzeichen, `long` = 32 Bit. Alle Records sind gepackt (`PACKRECORDS 1`), Aufzählungstypen belegen 1 Byte. Geprüft an einer vom Original geschriebenen Datenbank: MARK-Satz 12 Byte.
- Texte der Spieldateien sind CP437, rechts mit Leerzeichen gefüllt; NUL beendet einen Namen und wird beim Lesen zu Leerzeichen (vpainit.pas:264).
- „Unbekannt" ist in VPA durchgehend -1 ($FFFF).
- Datei- und Nachrichtenzeiger der Spieldateien zählen ab 1.
- Dateisuche: zuerst Spielordner, dann aktueller Ordner, Ordner der EXE, dessen Elternordner (tpcompat.pas:308). Nur `OpenData` und `OpenFile` suchen so weit, `OpenRW` und `OpenW` arbeiten nur im Spielordner (vpadata.pas:1763).
- Alte Namen werden einmalig übernommen: `VPAx` wird zu `VPA64x`, `VPAn.DB` zu `VPA64_n.DB` (tpcompat.pas:72).

## Stammdaten des Spiels

| Datei | Satz | Anzahl | Quelle |
|---|---:|---:|---|
| PLANET.NM | 20 Zeichen | 500 (THost), bis 2047 | vpainit.pas:287 |
| STORM.NM | 20 Zeichen | 50, Datei darf fehlen | vpainit.pas:292 |
| RACE.NM | 11 x 30 lang, 11 x 20 kurz, 11 x 12 Adjektiv | 682 Byte | vpainit.pas:300 |
| XYPLAN.DAT, XYPLANn.DAT | x, y, Besitzer (je int) | 500, bis 2047 | vpainit.pas:484 |
| TRUEHULL.DAT | 11 Völker x 20 Rumpfnummern (int) | 440 Byte | vpadata.pas:1458 |
| HULLSPEC.DAT | 60 Byte | 105 klassisch, bis 255 | vpainit.pas:355 |
| ENGSPEC.DAT | 66 Byte | 9 | vpainit.pas:341 |
| BEAMSPEC.DAT | 36 Byte | 10 | vpainit.pas:315 |
| TORPSPEC.DAT | 38 Byte | 10, bei planets.nu 11 | vpainit.pas:324 |
| DISTTABL.DAT | 168 x 21 Bitfelder | 3528 Byte, nötig bei THost | vpadata.pas:548 |

Das dritte Feld von XYPLAN wird von VPA übersprungen. Koordinaten außerhalb der Karte (Vorgabe 1000..3000) gelten als „kein Planet".

### HULLSPEC.DAT
| Offset | Feld | Typ |
|---:|---|---|
| 0 | Name | 30 x Zeichen CP437 |
| 30 | Bildnummer (RESOURCE.PLN) | integer (16 Bit, mit Vorzeichen) |
| 32 | unbenutzt (VPA legt hier im Speicher die Höchstmasse ab) | integer (16 Bit, mit Vorzeichen) |
| 34 | Tritanium | integer (16 Bit, mit Vorzeichen) |
| 36 | Duranium | integer (16 Bit, mit Vorzeichen) |
| 38 | Molybdän | integer (16 Bit, mit Vorzeichen) |
| 40 | Tankinhalt | integer (16 Bit, mit Vorzeichen) |
| 42 | Mannschaft | integer (16 Bit, mit Vorzeichen) |
| 44 | Triebwerke | integer (16 Bit, mit Vorzeichen) |
| 46 | Masse | integer (16 Bit, mit Vorzeichen) |
| 48 | Technikstufe | integer (16 Bit, mit Vorzeichen) |
| 50 | Frachtraum | integer (16 Bit, mit Vorzeichen) |
| 52 | Jägerhangars | integer (16 Bit, mit Vorzeichen) |
| 54 | Torpedorohre | integer (16 Bit, mit Vorzeichen) |
| 56 | Strahlwaffen | integer (16 Bit, mit Vorzeichen) |
| 58 | Preis MC | integer (16 Bit, mit Vorzeichen) |

Summe: 60 Byte.

### ENGSPEC.DAT
| Offset | Feld | Typ |
|---:|---|---|
| 0 | Name | 20 x Zeichen CP437 |
| 20 | Preis MC | integer (16 Bit, mit Vorzeichen) |
| 22 | Tritanium | integer (16 Bit, mit Vorzeichen) |
| 24 | Duranium | integer (16 Bit, mit Vorzeichen) |
| 26 | Molybdän | integer (16 Bit, mit Vorzeichen) |
| 28 | Technikstufe | integer (16 Bit, mit Vorzeichen) |
| 30 | Verbrauch je Warp 1..9 | 9 x longint (32 Bit) |

Summe: 66 Byte.

### BEAMSPEC.DAT
| Offset | Feld | Typ |
|---:|---|---|
| 0 | Name | 20 x Zeichen CP437 |
| 20 | Preis MC | integer (16 Bit, mit Vorzeichen) |
| 22 | Tritanium | integer (16 Bit, mit Vorzeichen) |
| 24 | Duranium | integer (16 Bit, mit Vorzeichen) |
| 26 | Molybdän | integer (16 Bit, mit Vorzeichen) |
| 28 | Masse | integer (16 Bit, mit Vorzeichen) |
| 30 | Technikstufe | integer (16 Bit, mit Vorzeichen) |
| 32 | Mannschaftswirkung (kill) | integer (16 Bit, mit Vorzeichen) |
| 34 | Zerstörung (expl) | integer (16 Bit, mit Vorzeichen) |

Summe: 36 Byte.

### TORPSPEC.DAT
| Offset | Feld | Typ |
|---:|---|---|
| 0 | Name | 20 x Zeichen CP437 |
| 20 | Preis des Torpedos | integer (16 Bit, mit Vorzeichen) |
| 22 | Preis des Rohrs | integer (16 Bit, mit Vorzeichen) |
| 24 | Tritanium | integer (16 Bit, mit Vorzeichen) |
| 26 | Duranium | integer (16 Bit, mit Vorzeichen) |
| 28 | Molybdän | integer (16 Bit, mit Vorzeichen) |
| 30 | Masse | integer (16 Bit, mit Vorzeichen) |
| 32 | Technikstufe | integer (16 Bit, mit Vorzeichen) |
| 34 | Mannschaftswirkung (kill) | integer (16 Bit, mit Vorzeichen) |
| 36 | Zerstörung (expl) | integer (16 Bit, mit Vorzeichen) |

Summe: 38 Byte.

## PLAYERn.RST

Kopf: 96 Byte (rst_trn.pas:716). Die Zeiger zählen ab 1.

| Offset | Inhalt |
|---:|---|
| 0, 4, 8, 12 | Zeiger auf SHIP, TARGET, PDATA, BDATA |
| 16, 20, 24, 28 | Zeiger auf MDATA, SHIPXY, GEN, VCR |
| 32 | `VER3.5` (6 Zeichen); fehlt sie, gibt es keinen KORE-Teil |
| 38 | Unterversion, 2 Zeichen (`01`) |
| 40, 44, 48 | Zeiger auf KORE, LEECH, SKORE (0 = nicht da) |
| 52 | 11 x long, Reserve |

Abschnitte: SHIP, TARGET, PDATA und BDATA beginnen mit der Satzzahl (int). SHIPXY hat 999 Sätze, wenn bis GEN mindestens 7992 Byte Platz sind, sonst 500 (rst_trn.pas:886). Nach dem Entpacken wird die RST gelöscht, wenn `DeleteRST = On` (rst_trn.pas:1065).

GEN-Teil (144 Byte): Zeitstempel 18, Punkte 88, Volk 2, Kennwort 20, drei Prüfsummen 12, Runde 2, Summe der Zeitstempelbytes 2 (rst_trn.pas:757).

KORE-Teil (nur `VER3.5`): 500 Minenfelder zu 8, 50 Ionenstürme zu 12, 50 Explosionen zu 4 (x, y), RACE.NM mit 682, 100 UFOs zu 78, Kennung 4 Byte. Ist sie `1120`, folgen Anzahl (long) und verschlüsselte Ziele zu 34 Byte (rst_trn.pas:956).

## Entpackte Spielerdateien

Beim Entpacken wird zu SHIP, PDATA und BDATA je eine `.DAT` (veränderlich) und eine `.DIS` (Rundenbeginn) geschrieben. Aufbau: Satzzahl (int), Sätze, 10 Byte Signatur. Die `.DIS` trägt Signatur 1 (Byte 11..20 des Kennwortfelds), die `.DAT` Signatur 2 (Byte k plus k, k = 1..10) (rst_trn.pas:763).

### GENn.DAT (157 Byte)
| Offset | Feld | Typ |
|---:|---|---|
| 0 | Datum MM-TT-JJJJ | 10 x Zeichen CP437 |
| 10 | Zeit hh:mm:ss | 8 x Zeichen CP437 |
| 18 | Punkte: 11 Völker x (Planeten, Kriegsschiffe, Frachter, Basen) | 44 x integer (16 Bit, mit Vorzeichen) |
| 106 | Volk | integer (16 Bit, mit Vorzeichen) |
| 108 | Kennwort Teil 1 | 10 x byte |
| 118 | Kennwort Teil 2, zugleich Signatur 1 | 10 x byte |
| 128 | Füllbyte | byte |
| 129 | Prüfsumme SHIP (.DAT + .DIS) ($81) | longint (32 Bit) |
| 133 | Prüfsumme PDATA | longint (32 Bit) |
| 137 | Prüfsumme BDATA | longint (32 Bit) |
| 141 | 13 = neues Kennwort ($8D) | integer (16 Bit, mit Vorzeichen) |
| 143 | neues Kennwort, jedes Byte + 50 | 10 x byte |
| 153 | Runde ($99) | integer (16 Bit, mit Vorzeichen) |
| 155 | Bytesumme des Zeitstempels | integer (16 Bit, mit Vorzeichen) |

Summe: 157 Byte.

Kennwort: Zeichen k = Teil1[k] - Teil2[11-k] + 32, k = 1..10; `NOPASSWORD` bedeutet keines (vpainit.pas:1490).

### SHIPn.DAT / .DIS (107 Byte je Satz)
| Offset | Feld | Typ |
|---:|---|---|
| 0 | Nummer | integer (16 Bit, mit Vorzeichen) |
| 2 | Besitzer | integer (16 Bit, mit Vorzeichen) |
| 4 | Freundcode | 3 x Zeichen CP437 |
| 7 | Warp | integer (16 Bit, mit Vorzeichen) |
| 9 | Wegpunkt dx, dy (relativ) | 2 x integer (16 Bit, mit Vorzeichen) |
| 13 | Ort x, y | 2 x integer (16 Bit, mit Vorzeichen) |
| 17 | Triebwerk | integer (16 Bit, mit Vorzeichen) |
| 19 | Rumpf | integer (16 Bit, mit Vorzeichen) |
| 21 | Strahlentyp | integer (16 Bit, mit Vorzeichen) |
| 23 | Strahlen | integer (16 Bit, mit Vorzeichen) |
| 25 | Hangars | integer (16 Bit, mit Vorzeichen) |
| 27 | Torpedotyp | integer (16 Bit, mit Vorzeichen) |
| 29 | Torpedos/Jäger | integer (16 Bit, mit Vorzeichen) |
| 31 | Rohre | integer (16 Bit, mit Vorzeichen) |
| 33 | Auftrag | integer (16 Bit, mit Vorzeichen) |
| 35 | Hauptgegner | integer (16 Bit, mit Vorzeichen) |
| 37 | Schleppziel | integer (16 Bit, mit Vorzeichen) |
| 39 | Schaden % | integer (16 Bit, mit Vorzeichen) |
| 41 | Mannschaft | integer (16 Bit, mit Vorzeichen) |
| 43 | Kolonisten (Clans) | integer (16 Bit, mit Vorzeichen) |
| 45 | Name | 20 x Zeichen CP437 |
| 65 | Neutronium | integer (16 Bit, mit Vorzeichen) |
| 67 | Tritanium, Duranium, Molybdän, Vorräte | 4 x integer (16 Bit, mit Vorzeichen) |
| 75 | Abladen: N, T, D, M, Clans, Vorräte, Planet (0 = abwerfen) | 7 x integer (16 Bit, mit Vorzeichen) |
| 89 | Umladen: N, T, D, M, Clans, Vorräte, Schiff | 7 x integer (16 Bit, mit Vorzeichen) |
| 103 | Abfangziel | integer (16 Bit, mit Vorzeichen) |
| 105 | Megacredits | integer (16 Bit, mit Vorzeichen) |

Summe: 107 Byte.

### PDATAn.DAT / .DIS (85 Byte je Satz)
| Offset | Feld | Typ |
|---:|---|---|
| 0 | Besitzer | integer (16 Bit, mit Vorzeichen) |
| 2 | Nummer | integer (16 Bit, mit Vorzeichen) |
| 4 | Freundcode | 3 x Zeichen CP437 |
| 7 | Minen | integer (16 Bit, mit Vorzeichen) |
| 9 | Fabriken | integer (16 Bit, mit Vorzeichen) |
| 11 | Verteidigung | integer (16 Bit, mit Vorzeichen) |
| 13 | Oberfläche N, T, D, M | 4 x longint (32 Bit) |
| 29 | Kolonisten (Clans) | longint (32 Bit) |
| 33 | Vorräte | longint (32 Bit) |
| 37 | Megacredits | longint (32 Bit) |
| 41 | Kern N, T, D, M | 4 x longint (32 Bit) |
| 57 | Dichte N, T, D, M (0..100) | 4 x integer (16 Bit, mit Vorzeichen) |
| 65 | Steuer Kolonisten | integer (16 Bit, mit Vorzeichen) |
| 67 | Steuer Eingeborene | integer (16 Bit, mit Vorzeichen) |
| 69 | Zufriedenheit Kolonisten | integer (16 Bit, mit Vorzeichen) |
| 71 | Zufriedenheit Eingeborene | integer (16 Bit, mit Vorzeichen) |
| 73 | Regierungsform | integer (16 Bit, mit Vorzeichen) |
| 75 | Eingeborene (Clans) | longint (32 Bit) |
| 79 | Art der Eingeborenen | integer (16 Bit, mit Vorzeichen) |
| 81 | Temperatur als 100 - Grad | integer (16 Bit, mit Vorzeichen) |
| 83 | Basis bauen | integer (16 Bit, mit Vorzeichen) |

Summe: 85 Byte.

Achtung: Bei PDATA steht der Besitzer vor der Nummer, bei SHIP und BDATA umgekehrt (`xINum`, vpadata.pas:784).

### BDATAn.DAT / .DIS (156 Byte je Satz)
| Offset | Feld | Typ |
|---:|---|---|
| 0 | Planet | integer (16 Bit, mit Vorzeichen) |
| 2 | Besitzer | integer (16 Bit, mit Vorzeichen) |
| 4 | Verteidigung | integer (16 Bit, mit Vorzeichen) |
| 6 | Schaden | integer (16 Bit, mit Vorzeichen) |
| 8 | Technikstufen Triebwerk, Rumpf, Waffen, Torpedos | 4 x integer (16 Bit, mit Vorzeichen) |
| 16 | Triebwerke im Lager, Typ 1..9 | 9 x integer (16 Bit, mit Vorzeichen) |
| 34 | Rümpfe im Lager, Platz 1..20 aus TRUEHULL | 20 x integer (16 Bit, mit Vorzeichen) |
| 74 | Strahlen im Lager | 10 x integer (16 Bit, mit Vorzeichen) |
| 94 | Rohre im Lager | 10 x integer (16 Bit, mit Vorzeichen) |
| 114 | Torpedos im Lager | 10 x integer (16 Bit, mit Vorzeichen) |
| 134 | Jäger | integer (16 Bit, mit Vorzeichen) |
| 136 | Schiff für Fix/Recycle | integer (16 Bit, mit Vorzeichen) |
| 138 | 1 = Fix, 2 = Recycle | integer (16 Bit, mit Vorzeichen) |
| 140 | Hauptauftrag | integer (16 Bit, mit Vorzeichen) |
| 142 | Bauauftrag: Rumpfplatz, Triebwerk, Strahlentyp, Strahlen, Rohrtyp, Rohre, letztes Feld | 7 x integer (16 Bit, mit Vorzeichen) |

Summe: 156 Byte.

Das letzte Feld heißt in VPA `cBn`, in Randmax „bla" (rnd_type.pas:52); seine Bedeutung ist aus dem Code nicht belegt.

### TARGETn.DAT, TARGETn.EXT (34 Byte je Satz)
| Offset | Feld | Typ |
|---:|---|---|
| 0 | Nummer | integer (16 Bit, mit Vorzeichen) |
| 2 | Besitzer | integer (16 Bit, mit Vorzeichen) |
| 4 | Warp | integer (16 Bit, mit Vorzeichen) |
| 6 | x, y | 2 x integer (16 Bit, mit Vorzeichen) |
| 10 | Rumpf | integer (16 Bit, mit Vorzeichen) |
| 12 | Kurs in Grad | integer (16 Bit, mit Vorzeichen) |
| 14 | Name | 20 x Zeichen CP437 |

Summe: 34 Byte.

Satzzahl davor, 10 Byte Signatur dahinter. In KORE ist der Name verschlüsselt: Zeichen j XOR ($9B - j) (vpainit.pas:916).

### SHIPXYn.DAT
500 oder 999 Sätze zu 8 Byte (x, y, Besitzer, Masse), Schiffsnummer = Satznummer, dann 10 Byte Signatur. VPA verwirft Schiff 501, wenn x kleiner 0 oder mindestens $3030 ist, weil Winplan999 dort in den GEN-Teil gelaufen ist (vpainit.pas:863).

### VCRn.DAT (100 Byte je Satz)
| Offset | Feld | Typ |
|---:|---|---|
| 0 | Startwert | integer (16 Bit, mit Vorzeichen) |
| 2 | int0, Kennung für PHost | integer (16 Bit, mit Vorzeichen) |
| 4 | Planetenbild bzw. Fähigkeiten (Bit 15, PHost) | integer (16 Bit, mit Vorzeichen) |
| 6 | 1 = rechts ein Planet | integer (16 Bit, mit Vorzeichen) |
| 8 | Masse links, rechts | 2 x integer (16 Bit, mit Vorzeichen) |
| 12 | links: Name | 20 x Zeichen CP437 |
| 32 | links: Schaden | integer (16 Bit, mit Vorzeichen) |
| 34 | links: Mannschaft | integer (16 Bit, mit Vorzeichen) |
| 36 | links: Nummer | integer (16 Bit, mit Vorzeichen) |
| 38 | links: Spieler | byte |
| 39 | links: Volk (PHost) | byte |
| 40 | links: Bild | integer (16 Bit, mit Vorzeichen) |
| 42 | links: Strahlentyp | integer (16 Bit, mit Vorzeichen) |
| 44 | links: Strahlen | integer (16 Bit, mit Vorzeichen) |
| 46 | links: Hangars | integer (16 Bit, mit Vorzeichen) |
| 48 | links: Torpedotyp | integer (16 Bit, mit Vorzeichen) |
| 50 | links: Torpedos/Jäger | integer (16 Bit, mit Vorzeichen) |
| 52 | links: Rohre | integer (16 Bit, mit Vorzeichen) |
| 54 | rechts: Name | 20 x Zeichen CP437 |
| 74 | rechts: Schaden | integer (16 Bit, mit Vorzeichen) |
| 76 | rechts: Mannschaft | integer (16 Bit, mit Vorzeichen) |
| 78 | rechts: Nummer | integer (16 Bit, mit Vorzeichen) |
| 80 | rechts: Spieler | byte |
| 81 | rechts: Volk (PHost) | byte |
| 82 | rechts: Bild | integer (16 Bit, mit Vorzeichen) |
| 84 | rechts: Strahlentyp | integer (16 Bit, mit Vorzeichen) |
| 86 | rechts: Strahlen | integer (16 Bit, mit Vorzeichen) |
| 88 | rechts: Hangars | integer (16 Bit, mit Vorzeichen) |
| 90 | rechts: Torpedotyp | integer (16 Bit, mit Vorzeichen) |
| 92 | rechts: Torpedos/Jäger | integer (16 Bit, mit Vorzeichen) |
| 94 | rechts: Rohre | integer (16 Bit, mit Vorzeichen) |
| 96 | Schild links, rechts | 2 x integer (16 Bit, mit Vorzeichen) |

Summe: 100 Byte.

Satzzahl davor, 10 Byte Signatur dahinter (vpadata.pas:790).

### MDATAn.DAT, MESSn.DAT
- MDATA: Anzahl (int); je Nachricht Zeiger (long, ab 1) und Länge (int); dann die Texte.
- MESS: Anzahl; je Nachricht Zeiger (long), Länge, Absender, Empfänger (int, 12 = Host); dann die Texte. Beim Neuanlegen durch die WinPlan-Übernahme beginnen die Texte hinter mindestens 50 Köpfen (messages.pas:1934).
- Codierung: jedes Zeichen + 13. Zeilenende ist CR, also Byte 26; Byte 23 (LF) wird überlesen. Höchstens 840 Byte und 20 Zeilen zu 40 Zeichen (messages.pas:358).
- Kopfzeile `(-pXYYY)`: Art p, Volk X, Nummer YYY dreistellig (msgread.pas:1211).

### MESS35n.DAT (WinPlan)
Anzahl (int), 17 Byte Lücke, ab Offset 19 Sätze: Wort $3100, 12 Zeichen `0`/`1` je Empfänger, Länge (int), Text. VPA schreibt immer die feste Länge 600 und füllt mit $2D (messages.pas:1967). Die neuere der beiden Dateien gewinnt.

### KOREn.DAT

| Offset | Inhalt |
|---:|---|
| 0 | Runde (int), 7 Byte Lücke, ab 9 Signatur 2 (10 Byte), Lücke bis 102 |
| $66 = 102 | 500 Minenfelder: x, y, Radius, Besitzer (12 = Netz) |
| 4102 | 50 Ionenstürme: x, y, Radius, Spannung, Warp, Kurs (je int, nach der Liste von S. Reuther); VPA64 kopiert sie nur und wertet sie nicht aus |
| 4702 | 50 Explosionen: x, y |
| $1326 = 4902 | 100 UFOs zu 78 Byte |
| $319E = 12702 | Kennung `1120` oder anderes, dann 16 Byte Lücke |
| $31B2 = 12722 | nur bei `1120`: Anzahl (long), Ziele zu 34 Byte |
| Ende | Signatur 2 |

UFO-Satz: Farbe (int), Name, Info 1, Info 2 (je 20 Zeichen), x, y, Warp, Kurs, Sichtweite Planet, Sichtweite Schiff, Radius, übergeordnetes Objekt (je int) (vpadata.pas:154). SKOREn.DAT setzt mit UFO 101 fort: 96 Byte Füllung, `yAmsz`, Anzahl (int), Version (int), Sätze zu 78 Byte (rst_trn.pas:994).

### Prüfsummendateien

- `CONTROL.DAT`, `CONTRLn.DAT`: Bytesumme je Satz (long). Schiff 1..500 ab 0, Planet ab 2000, Basis ab 4000; Schiffe über 500 an (1499 + Nummer) x 4 (vpadata.pas:4738). Länge 6003 Byte, mit Schiffen über 500 9998: VPA schreibt am Ende 2 Byte ab 6001 bzw. 9996.
- `FIZZ.BIN` (340 Byte): 11 x (SHIP + 667, PDATA + 1667, BDATA + 1262), 4 Byte 0, ab $88 Registrierung als 2 x 25 long (Zeichen x Platz x 13), Prüfsumme = Summe + 668 (vpainit.pas:1598, vpadata.pas:785).
- GEN-Prüfsummen: Bytesumme der ganzen `.DAT` plus der ganzen `.DIS`, samt Satzzahl und Signatur. Am Testspiel nachgerechnet: 77785 = GEN, 78452 = FIZZ.
- `INIT.TMP`: 11 x int, 1 = Volk entpackt.
- `..\SNOOKER.DAT`: wird nur ergänzt, wenn vorhanden: laufende Nummer, 40 Zeitstempel (rst_trn.pas:1032).

## PLAYERn.TRN

| Offset | Inhalt |
|---:|---|
| 0 | Spieler (int) |
| 2 | Zahl der Befehle N (long) |
| 6 | Zeitstempel (18), 2 Byte |
| 26 | Bytesumme des Zeitstempels (int), 1 Byte |
| 29 | N Zeiger (long, ab 1) |
| danach | Befehle: Code (int), Nummer (int), Daten |
| WinPlan | nur mit REG.KEY: `VER3.500`, Schlüssel und Registrierungstexte (rst_trn.pas, `if RegWP`) |
| Ende - 256 | Prüfsumme (long) = Bytesumme davor + 3 x Zeitstempelsumme + 13; 4 Byte |
| Ende - 248 | 204 Byte aus FIZZ.BIN ab $88 |
| Ende - 44 | 44 Byte: aus einer anderen TRN derselben Runde, sonst Zufall |

An einer TRN des Originals nachgerechnet (Prüfsumme 41306).

Befehle (rst_trn.pas:480 ff.): Schiff 1 Freundcode, 2 Warp, 3 Wegpunkt, 4 Auftrag, 5 Gegner, 6 Schleppziel, 7 Name, 8 Abladen, 9 Umladen, 10 Abfangziel, 11..18 Neutronium, Tritanium, Duranium, Molybdän, Vorräte, Kolonisten, Torpedos/Jäger, MC. Planet 21 Freundcode, 22..24 Minen, Fabriken, Verteidigung, 25..28 Minerale, 29 Kolonisten, 30 Vorräte, 31 MC (25..31 als long), 32/33 Steuern, 34 Basis bauen. Basis 40 Verteidigung, 41..43 Technik Triebwerk, Rumpf, Waffen, 44 Triebwerke (18 Byte), 45 Rümpfe (40), 46 Strahlen, 47 Rohre, 48 Torpedos (je 20), 49 Jäger, 50/51 Fix/Recycle, 52 Auftrag, 53 Bauauftrag (14), 54 Technik Torpedos. 60 Nachricht (Länge, von, an, Text), 61 Kennwort (10 Byte), 62 Datei (PHost).

## UTILn.DAT

Folge von Sätzen: Typ (int), Länge (word), Daten. Aufbau der Typen in utilfmt.pas:27 ff.; gelesen ab msgread.pas:1672. Bei THost legt VPA selbst eine Datei an, gekennzeichnet durch Satz 13 mit dem Spielnamen `Data generated by VPA for THost.` (msgread.pas:143); in Satz 13 stehen Zeitstempel 18, Runde, Spieler, Haupt- und Nebenversion (byte), 8 x long, Name 32, Zeichen.

| Typ | Inhalt | Byte |
|---:|---|---:|
| 0 | Minenfeld: Nr, x, y, Besitzer, Einheiten (l), Netz, FC-Planet, Aktion | 18 |
| 1 | Explosion: x, y, Schiff | 6 |
| 2 | Minentreffer: Schiff, x, y, Schaden | 8 |
| 3 | Dark Sense: Planet, Besitzer, N T D M (l), MC (l), Basis | 26 |
| 4 | Superspion: Planet, Minen, Fabriken, Vert., FC (3), N T D M (l), MC (l), Vorräte (l) | 35 |
| 5 | Erkundung: Planet, Temp., Besitzer, Kolonisten (l), Basis | 12 |
| 6 | Sensor: Planet, Besitzer, Aktivität | 6 |
| 7 | Kampf: 2 Schiffe, Planet?, je 2 Besitzer, Schaden, Torpedos, Jäger, Ausgang, x, y, Startwert | 32 |
| 8 | Meteor: Planet, N T D M (l); 9 gleich | 18 |
| 10 | Ziel wie TARGET | 34 |
| 11 | Basis: Nr, Besitzer | 4 |
| 12 | Planet: Nr, Besitzer, Temp., Art, Regierung, Eingeb. (l), N T D M (l), Kolonisten, Vorräte, MC (l) | 42 |
| 14 | Wurmloch: x, y, Masse, Stabilität, Nr | 10 |
| 15 | Wurmlochreise: Schiff, x, y, neuer, gesamter Schaden, Nr | 12 |
| 16 | Verwertung: Schiff, Basis; 18 gleich mit Planet | 4 |
| 17 | Ionensturm: Nr, x, y, Volt, Kurs, Warp, Radius, Klasse, wächst | 18 |
| 19 | Kapitulation: Schiff, alter Besitzer, Basis, Basisbesitzer | 8 |
| 20 | Schiff gebaut: Schiff, Basis, geklont; 21 und 45 Besitzwechsel | 6 |
| 22 | Allianzen | 44 |
| 23 | Bioscan: Planet, Art, Zahl (l), Temp. | 10 |
| 24 | Glory Device: Schiff, x, y | 6 |
| 25 | dessen Schaden: Schiff, x, y, Schaden, Besitzer | 10 |
| 26 | Entern: Schiff, alt, neu, Enterer | 8 |
| 28 | Bodenkampf: Planet, Besitzer, Angreifer, Ausgang | 8 |
| 29 | Minenexplosion: x1 y1 Nr1 x2 y2 Nr2, Einheiten (l) | 16 |
| 31 | Minen einsammeln: Schiff, Feld, Torpedos, Einheiten, vorher (l) | 14 |
| 32 | Plündern: Planet, Kolonisten, Eingeborene (l) | 10 |
| 33 | Objekt: Nr, x, y, Farbe, Radius, Warp, Kurs, 3 x 20 Zeichen, Code | 76 |
| 35 | Tarnfehler: Schiff, Grund | 4 |
| 36 | Loki: Schiff, x, y, Besitzer | 8 |
| 38 | PAL: alt, Verfall, neu, Summe (l) | 16 |
| 39 | Bauwarteschlange je Eintrag: Basis, Rumpf, Platz, Priorität (l) | 10 |
| 40 | Netz leergesaugt: Schiff | 2 |
| 41 | RGA: Planet, Eingeborene | 4 |
| 42 | Objekt zerstört: Nr, Art | 4 |
| 43 | Minenquoten: 11 Grenzen, 11 Zahlen | 44 |
| 44 | Fehlschlag: Aktion, Schiff, Planet, Grund | 8 |
| 46 | Minenfeld wie 0 | 18 |
| 49 | Schiffswert: Name (50), Kennung, Grenze, dann Paare Nr/Wert; 50 Planeten | 54 |
| 51 | Spielerwert: Name (50), Kennung, Rundengrenze, Punktgrenze (l), 11 x Wert (l) | 102 |
| 53 | Einzelfeld explodiert: x, y, Nr, Einheiten (l) | 10 |
| 55 | Produktion: Schiff, was, wie, Menge | 8 |
| 56 | Reparatur: Schiff, Grund, Reparateur, Schaden, Mannschaft | 10 |
| 57 | Sonderfunktion: Nr, Funktion, Stufenmaske | 6 |

Ohne festen Aufbau: 30 Ende, 34 und 59 Dateien, 37 Fernsteuerung, 47 fehlende Planeten (int je Eintrag), 48 PAL-Übersicht (long), 52 Schiffsfähigkeiten, 54 Feinde (word), 58 zwei Felder zu 2 Byte. Dateinamen aus den Typen 27, 34 und 59 laufen durch `IsSafeTransferName` (msgread.pas:180): höchstens 8.3, keine Pfade, keine ausführbaren und keine Spiel- oder VPA-Dateien.

## VPA64_n.DB

Kopf: `VPA Database` CR LF (14 Zeichen), Versionsbyte (vpadata.pas:393). Danach je Runde ein TURN-Block.

| Offset im TURN-Block | Inhalt |
|---:|---|
| 0 | `TURN` |
| 4 | Länge der Daten ab Offset 116 (long) |
| 8 | Runde (int) |
| 10 | Zeitstempel (18); erstes Byte 0 = keiner |
| 28 | Punkte, 88 Byte wie in GEN |
| 116 | Datenblöcke |

Datenblock: Kennung (4), Länge (long), Anzahl (int), Daten. Beim erneuten Speichern derselben Runde bleiben unbekannte Blöcke sowie VCRS, IMSG und MSGO erhalten und stehen dann vor den neu geschriebenen (vpaexit.pas:84). Reihenfolge beim Schreiben wie in der Tabelle.

| Kennung | Inhalt | Satz in Version 8 |
|---|---|---|
| PBPS | 11 x int Baupunkte | 22, muss erster Block sein, sonst übersieht ihn `ReadTurnList` |
| PLAN | Nummer + PRec | 89 |
| BASE | Nummer + Basis mit 20 Rumpf- und 11 Rohrplätzen | 160 |
| HULX | Planet + Rumpfplätze 21..hm, hm = höchster belegter | 2 + 2 x (hm-20); nur wenn belegt |
| SHIP | Nummer + SRec ohne `ship_id` | 123 |
| MINE | Nummer + Zeitpunkt, x, y, Besitzer, Einheiten (l), Netzbits | 16 |
| IONS | Nummer + x, y, Radius, Volt, Kurs, Warp (b), wächst (b), zwei alte Orte | 22 |
| UFOS | Nummer + Zeitpunkt, 78 Byte wie KORE, zwei alte Orte | 90 |
| WORM | Nummer + Zeitpunkt, x, y, Masse, Stabilität | 12 |
| EPLN | je Planet Zeitpunkt (int), Besitzer (b), Aktivität (b) | 4 x 2047, ohne Nummer |
| NPLN | je Planet Bits NP_* | 1 x 2047 |
| XYPL | je Planet x, y | 4 x 2047 |
| SEXP, PEXP | Erfahrung je Schiff, je Planet (shortint, -1 unbekannt) | 1 x 2047 |
| BLDQ | 0 = letzte bauende Basis, sonst Bauzeichen je Planet | 2 x 2048 |
| REPR | Schiff, Grund, Reparateur, Schaden, Mannschaft | 10 |
| MARK | Markierungen, dahinter Textspeicher | 12 je Markierung |
| IMSG | behaltene Nachrichten: Köpfe zu 6, dann Texte | Zeiger relativ zum Feld Anzahl |
| MSGO | je behaltener Nachricht Objekt und VCR-Nummer | 4 |
| OMSG | eigene Nachrichten: Köpfe zu 10, dann Texte | Zeiger relativ zum Feld Anzahl |
| VCRS | Kämpfe | 100 |
| PASS | Kennwort | 20 |
| NUSC | NuScore und NuBonus (planets.nu) | ein Satz |
| FILE | Längenbyte und Name, dann Dateiinhalt; Anzahl = 1..6 | VPA64CHAT.TXT, .SNT, .SEE, VPA64SECTn.INI, VPA64DIP.INI, VPA64NOTE.INI |
| VERS | Länge 0, Anzahl = 383 | Programmstand |
| PHST | Versionstext von PHost | Länge = Textlänge |

`SCOR` und `REFS` sind als Kennungen erklärt (vpadata.pas:493), geschrieben werden sie in vpaexit.pas nicht.

PRec (87 Byte): `when0`, `when`, `owner`, dann wie PDATA ab Freundcode. SRec in der Datei (121 Byte): `when`, Besitzer, wie SHIP ab Freundcode bis MC, Masse, kleinste, größte Masse, zwei alte Orte (x1 y1 x2 y2). Basis (158 Byte): Besitzer .. Rumpfplatz 20 (72 Byte), Strahlen 10, Rohre 11, Torpedos 11, Jäger, Schiff, Aktion, Auftrag, Bauauftrag 7.

MapMark (12 Byte): Art (b), Farbe (b), x, y, Bindung (positiv Nachricht, negativ Schiff), dann 4 Byte je nach Art: Textzeiger (w) mit Ausrichtung x, y (b); 2 Byte Lücke und Radius (w); dx, dy (vpadata.pas:204).

Versionen: 6 (VPA bis 3.83 und VPA-Linux) wird einmalig umgebaut: EPLN, NPLN, XYPL, PEXP, SEXP und BLDQ werden auf 2047 bzw. 2048 Einträge aufgefüllt, alles andere bleibt; die alte Datei bleibt als `.DB6` oder als unberührte `VPAn.DB` (vpadata.pas:1996). 7 unterscheidet sich von 8 nur im BASE-Satz: 156 statt 160 Byte. Erkannt wird das an der Satzlänge, nicht an der Versionsnummer (vpadata.pas:2459). Das Versionsbyte wird bei jedem Speichern auf 8 gesetzt. Andere Werte führen zum Abbruch.

Geprüft: Datenbank des Originals mit einer Runde; alle Satzlängen von PLAN, BASE, SHIP, MINE, IONS, UFOS, EPLN, NPLN, XYPL, BLDQ, MARK, VCRS stimmen.

## Weitere Binärdateien von VPA

| Datei | Aufbau | Quelle |
|---|---|---|
| VPA64SIMn_RRR.DB | `VPA64SIM`, Version (3), Spieler, Runde, Anzahl, `dirty` (je int); je Simulationsrunde zwei Stände und 1 Byte, ob 2047 Risikowerte folgen | simul.pas:417 |
| ein Stand darin | EPLN, NPLN, XYPL, dann Planeten, Basen (628 Byte je Satz, 255 Rumpfplätze), Schiffe (123 mit `ship_id`), Minen, Stürme, Wurmlöcher, UFOs: jeweils Anzahl, dann Nummer + Satz | simul.pas:317 |
| VPA64SCRn.INI | 297 Byte binär: 25 Byte Ansicht, `lock` (int), 10 Kartenpositionen zu 27 Byte | vpaexit.pas:645 |
| VPA64VCR.INI | 103 Byte binär: 2 x 48 Byte Seiten, Schalter, Strahlentyp, Torpedotyp, Geschwindigkeit, 2 Rumpfvorgaben, Planetenrumpf | vcs.pas:19 |
| VPA64CTLn.INI | 2048 x int: Runde, dann Erledigt-Bits je Nummer | vpaexit.pas:657 |
| VPA64MSG.DAT | Zeitstempel 18, 11 x Nachrichtenzahl, 11 x VCR-Zahl | msgread.pas:2061 |
| VPA64MSGn.DAT | je Nachricht Objekt und VCR (2 x int), dahinter Liste der behaltenen | msgread.pas:2442 |
| VPA64NOTn.DAT | je Runde Kopf 26 Byte, Anzahl, Notizen zu 351 Byte | extfeat.pas:3640 |
| VPA64STAn.DAT | Statistik fremder Völker, ein Satz je Runde | extfeat.pas:1663 |
| VPA64SNMn.DAT, SNBn | echter und verdeckter Schiffsname, je 20 Zeichen | rst_trn.pas:33 |
| VPA64TSKn.DAT | Nummer, Länge (int), Schalter (b), Code; nur mit TASKS | tasks.pas:162 |
| RESOURCE.PLN | 151 Bilder zu 5537 Byte: ab 0 Breite 105 und Höhe 93 (int), ab 4 je Zeile 4 Ebenen zu 14 Byte (vom 14. zählt nur 1 Bildpunkt), 93 Zeilen, Ebene 0 zuerst; ab 5300 fünf Farben zu 3 Werten, je 2 Byte | tcombat.pas:376 |
| *.CHR | BGI-Schrift; LITT_VPA ist einkompiliert | vpainit.pas:1268 |
| *.FNT | 256 x 16 Byte Bitmuster | screen.pas:1731 |

NOT und STA enthalten Zeiger des Programms als Rohdaten: in Win64 je 8 Byte. NOT: Kopf = 2 Zeiger, Runde, Zeiger; Notiz = Zeiger, Objekt, Zeilenzahl (b), 20 x string[16]. STA: 2 Zeiger, Volk, Runde, dann die Felder aus extfeat.pas:101. Die Zeigerwerte sind beim Lesen bedeutungslos, die Breite ist es nicht. Dateien der 16-Bit-Fassung passen deshalb nicht. An einer vom Original geschriebenen NOT-Datei bestätigt: 26 + 2 + 351 = 379 Byte.

RESOURCE.PLN: geprüft an der nachgereichten Datei, SHA256 e47ce31c…, 836087 Byte = 151 x 5537.

## Hilfe und Nachrichtenmuster

- `*.HLP`: `VHLP`, Version 1, Verzeichnis aus Seite (int), Offset (long), Länge (int), Ende -1. Einträge: Art, Farbe (je 1 Byte), x, y (int); `T` + Pascal-String, `C` + Radius, `L`, `F`, `R` + x2, y2, `$$` + Taste, Seite (vhlp.pas:28). Quelltext *.hhh, erste Zeile `VHLP`, übersetzt von vhlpmake. Geprüft: `tools/vhlpmake.py` erzeugt aus den Quellen von GitHub byteweise `VPA64.HLP` und `VPA64_RUS.HLP`.
- `VPA64.MSG`: Text. `Message ART`, `Check zeile[,pos[,text]]`, `Feld zeile,von[,bis]`, `Keep [Marke Farbe]`, `End`; `;` ist Kommentar, `[text]` sucht. Ab 4.1.75 auch `9+`, `[text]+`, `[text]+n`; eine Datei, die diese Formen nutzt, liegt nicht vor (siehe SOURCE_INVENTORY.md). Die Datei muss CR LF haben, sonst wird sie bemängelt (msgread.pas:272, msgread.pas:2197).

## Textdateien von VPA

Schlüssel = Wert, Kommentar mit `;` oder `#`; Groß- und Kleinschreibung egal (config.pas:458).

| Datei | Inhalt | Quelle |
|---|---|---|
| VPA64.INI | [Colors], [Markers], [Interface], [System] | config.pas:585 |
| VPA64ADDON.INI | [Addon], [Starbase+], [Host] mit NU und NU-Schaltern | vpa4.pas:474 |
| VPA64CMn.INI | [Planets], [Base], [Ships], [Setup]: Fehlerprüfungen | vpa4.pas:430 |
| VPA64HELP.INI | [List-Program], [Help1..9] | vpa4.pas:2564 |
| HCONFIG.INI | Hosteinstellungen, ohne Abschnitt | config.pas:795 |
| RACES.INI, VPA64DATn.INI, VPA64CLRn.INI | PLAYERRACE1..11, ACCEPTDATA0..11, RACECOLOR1..11; werden nur angelegt, wenn sie fehlen | config.pas:889 |
| VPA64ALYn.INI | THost: `turn = n`, `Rasse = 10*Befehl dieses Zugs + Stand davor` (1 = ffX/FFX, 3 = eeX) | Config.cpp THostAllies |
| VPA64NAMn.INI | planets.nu: lange Schiffsnamen des laufenden Zugs | NuGame.cpp SetShipName |
| MAP.INI | Kartengröße (500..4000), Umlauf, Erkundungskarte | config.pas:781 |
| PCONFIG.SRC, SHIPLIST.TXT, HULLFUNC.TXT | PHost | config.pas:658, hullfunc.pas:1198 |
| CMDn.TXT | PHost-Befehle, 2 Kopfzeilen: Kommentar, `$time` + Zeitstempel | phostm.pas:400 |
| MISSION.INI, NU-MISSION.INI | Nummer (3 Stellen), Name, `*` Abfang-, `#` Schleppparameter, `/` Völker, `I:` `T:` Namen | config.pas:908 |
| FCODES.TXT, XTRFCODE.TXT | Code, Schalter, Text; bzw. nur Codes | phdiplo.pas:946 |
| VPA64NU.INI | siehe c2nu | nugame.pas:395 |
| VPA64BASEn.INI | [NOW], [OLD]: `planet=rohre,torpedos` Typ 11; [HULLNOW], [HULLOLD]: Rumpfplätze ab 21 | vpadata.pas:1606 |
| VPA64IONn.INI | `schiff = runde,dx,dy`; Schiff + 10000 = alter Wegpunkt der Fluchtpunkte | vpadata.pas:4051 |
| VPA64SECTn.INI | `n=Name`, `hwn=Planet`, `rn=Radius`, `auto=0` | vpa2.pas:1623 |
| VPA64DIP.INI | `Turn=`, `volk=stufe` (-1..4) | scores.pas:655 |
| VPA64WINn.INI | `Turn=`, `Turns=`, `Mine=` | extfeat.pas:5694 |
| VPA64NOTE.INI | `volk=Notiz` | scores.pas:1305 |
| VPA64CHAT.TXT | mit Tab getrennt: Kennung, Runde, Datum, Richtung (I, O, P), Volk, Text | c2nu.pl:2170 |
| VPA64CHAT.OUT / .SNT / .SEE | Runde, Volk, Text / dazu vorn `D` + Zeit / Volk, Kennung | scores.pas:1446 |
| VPA64PLAYERS.INI | [INFO], je Spieler ein Abschnitt | c2nu.pl:5162 |
| VPA64START.LOG, VPA64CON.LOG | Startzeiten, Konsolenausgabe | vpadata.pas:5340, portwin.pas:257 |

## Randmax64 und Randgen64

`randmax.ini` im Spielordner hat drei Teile, getrennt durch Zeilen, die mit `***` beginnen (randmax.pas:246):

1. Geschützte Freundcodes, je Zeile die ersten drei Zeichen; `default` fügt die Standardliste ein.
2. `Nummer Befehle # Bemerkung`; 000 gilt für Planeten ohne eigene Zeile. Beginnt die Bemerkung mit `keep` (früher `fest`), lässt Randgen64 die Zeile stehen (randgen64.pas:641). Randmax kennt nur `#` als Kommentar, Randgen und VPA auch `;`.
3. `code [Wert]`: Schalter wie `not`, `cot`, `nt%`, `mmc`, `unu`, `nus`.

Randmax liest XYPLAN.DAT, RACE-abhängige Schalter aus VPA64NU.INI und VPA64ADDON.INI, ändert PDATA, SHIP und BDATA, legt `.bak` an und berechnet GEN, CONTRLn, CONTROL und FIZZ neu (rand_io.pas:165). Zeigerfeldgrenzen: 2047 Planeten und Schiffe, aber Prüfsummen in CONTROL nur für Planeten und Basen bis 500 und Schiffe bis 999 (rand_io.pas:245). Randgen64 liest nur PDATAn.DAT (85 Byte je Satz) und schreibt `randmax.ini`; die alte wird `randmax.bak` (randgen64.pas:644).

## c2nu.pl und c2connect.pl

- `c2nu.ini`, `c2connect.ini`: `schluessel=wert`, `\n \r \t \\ \"` maskiert; beim Speichern bleibt die alte Datei als `.bak` (c2nu.pl:4803). Sie enthalten Zugangsschlüssel und gehören nicht ins Repository.
- `c2rst.txt`: Antwort von planets.nu als JSON; `c2rst_backup_SPIELER_RUNDE.txt` ist die Sicherung (c2nu.pl:594). `c2trn.txt`: gesendete Befehle.
- Erzeugt werden die klassischen Dateien (GEN, SHIP, PDATA, BDATA, TARGET, MDATA, SHIPXY, KORE, SKORE, UTIL, VCR, CONTROL, Stammdaten). HULLSPEC.DAT hat 255 Sätze. Der GEN-Zeitstempel kommt aus `hoststart` (c2nu.pl:3224).
- `VPA64NU.INI` (`NuIniFormat = 32`, c2nu.pl:2549): GAME, SCORES, BONUSES, RACEADV, ADVINFO, GOAL, RELATIONS, ADVANTAGES, SETTINGS, HULLS, HULLFLAGS, HULLSPECIAL, HULLSPECIALTEXT, TRUEHULL, RACEHULLS, PLAYERS, STARS, NEBULAS, BLACKHOLES, DEBRIS, WORMHOLES, VCRS, BASETYPES, TORPS. Der Aufbau steht jeweils als Kommentar vor dem Abschnitt. 0.4.42 beschränkt RACEHULLS auf die im Spiel baubaren Rümpfe.
- `VPA64CP437.FLG`: ist sie da, schreibt c2nu CP437 (c2nu.pl:5383).

## Suite

`VPA64SUITE.INI` (vpa64suite.pas:346): [Global] mit Perl, C2nu, C2connect, Vpa64, Randmax64, Randgen64, Editor, GamesDir, OldGamesDir, VpaOptions, Count, AutoCheckMinutes, Language, FontSize, HelpViewer, BackupBeforeFetch, BackupKeyFiles; [Game1..n] mit Dir, Title, Host (NU, PCC, sonst Datei), HostId, Player, Randmax, RandmaxOptions, Randgen, RandgenOptions, HostDays, HostTime, NextHost, Status, Inbox, RstFile, Outbox; [Helps] mit Count, Help1.. als `Titel|Pfad`. Geändert werden nur einzelne Zeilen, Kommentare bleiben. Kataloge `help/*.cat`: UTF-8, Aufbau in `ref/VPA64/help/FORMAT.txt`.

## Abgleich mit der Formatliste von Stefan Reuther

Quelle: „VGA Planets File Format List", <https://www.phost.de/~stefan/planets/filefmt.txt.gz>, dazu `appendix.txt.gz` (Beispielcode für Prüfsummen und TARGET), gelesen am 23.12.2026 über eine Textauswertung, nicht Zeile für Zeile. Maßgeblich bleibt der Programmtext von VPA64; die Liste dient als zweite Quelle.

**Übereinstimmend** (Satzlänge und Feldlage): SHIP 107, PDATA 85, BDATA 156, TARGET 34, SHIPXY 8, VCR 100, GEN 157, HULLSPEC 60, ENGSPEC 66, BEAMSPEC 36, TORPSPEC 38, FIZZ 340, CONTROL/CONTRL, KORE bis Offset 12702, RST-Kopf, TRN-Kopf und TRN-Ende, RESOURCE.PLN 5537, UTIL-Sätze 0 bis 58, VPA-Datenbank Version 6 (PLAN 89, SHIP 123, MINE 16, IONS 22, UFOS 90, WORM 12, MARK 12, EPLN 4).

**Ergänzungen aus der Liste**

| Datei | Angabe |
|---|---|
| GENn.DAT | ab 118 (letzte 10 Byte des Kennworts): daraus entsteht Signatur 1. Ab 141: 13 = Kennwort geändert, ab 143 neues Kennwort, jedes Byte + 50 |
| `.DAT` und `.DIS` | `.DAT` endet mit Signatur 2, `.DIS` mit Signatur 1 (je 10 Byte) |
| VCRn.DAT | 28 Bildnummer, 29 Rumpf, 33 Erfahrung (je 1 Byte, ab Beginn des Objekts gezählt) |
| UTIL 40 | ab PHost 3.4d zusätzlich Besitzer und Name (20 Zeichen) |
| UTIL 41 | ab PHost 3.4g/4.0d zusätzlich der Spieler, der die Rebellen schickt |
| UTIL 44 | bei Aktion 10000 zusätzlich Auftrag, Abfangziel, Schleppziel |
| UTIL allgemein | Sätze können länger werden; gelesen wird nach der angegebenen Länge |
| XYPLAN.DAT | 500 Sätze zu 6 Byte; die Summe aller x muss für THost 998681 sein (für Randmax und Randgen wichtig) |
| MESS35n.DAT | nach der Anzahl 17 ungenutzte Byte; je Nachricht Füllbyte, Kennzeichen gültig/gelöscht, 12 Byte Empfänger, Länge (600), Text + 13 |
| RACE.NM | 11 x 30 lange Namen, ab 330 11 x 20 kurze, ab 550 11 x 12 Adjektive |
| TRUEHULL.DAT | 11 x 20 int |
| Host999 | SHIPXY mit 999 Sätzen; CONTROL zusätzlich 499 Prüfsummen ab 8000 |

**Berichtigt:** Ionenstürme in KORE hatten hier die Aufteilung des Speichersatzes von VPA (Kurs, dann Warp und „wachsend" je 1 Byte). In der Datei stehen Warp und Kurs als 2-Byte-Zahlen. Ohne Folge für das Programm: VPA64 liest aus KORE nur Minenfelder, UFOs und Zusatzziele (vpainit.pas:898, 1075).

Nur in der Liste, von GodPlanet nicht benutzt: Hostdateien (`*.HST`), WinPlan-Hilfsdateien (AUTOn, NOTESn, TASKn, GAMESTAT), PCC/PCC2 (`*.CC`), TKF, FLAK, VPMovie.

## Unklar

- Bedeutung des letzten Felds im Bauauftrag (`cBn`).
- LEECHn.DAT: Länge (long) und Daten werden nur durchkopiert (rst_trn.pas:982).
- Sinn der 10-Byte-Signaturen und der 44 Schlussbytes der TRN: der Code schreibt sie, prüft sie aber nicht.

## Pfade

`vpa64/src/vpa`: vpadata, vpainit, vpaexit, vpa2, vpa4, rst_trn, msgread, messages, screen, vcs, simul, tcombat, extfeat, utilext, utilfmt, config, ini, scores, tasks, phdiplo. `vpa64/src/cc`: phostm, hullfunc. `vpa64/src/unit`: nugame, tpcompat, portwin. `vpa64/src/vhlp`: vhlp, vhlpmake. `randmax64/src`: rnd_type, rand_io, randmax. `randgen64`: randgen64. `suite`: vpa64suite. Alles unter `orig/src`; `c2nu.pl` unter `orig/c2nu-upload/c2nu`.
