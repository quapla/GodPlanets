# Friendly Codes

Zum Springen auf ein Thema klicken; oben öffnet **Inhalt** dasselbe Verzeichnis.

**Allgemein:** [Regeln](#regeln) · [Planeten](#planeten) · [Schiffe](#schiffe) · [Mines legen und sammeln](#mines-legen-und-sammeln) · [Alchemie](#alchemie) · [Starbases](#starbases)

**Je Host:** [planets.nu](#nur-planetsnu) · [PHost](#nur-phost) · [THost](#nur-thost)

**Rassen:** [Codes einzelner Rassen](#codes-einzelner-rassen) · [Rassenzeichen](#rassenzeichen)

**Woher:** [Quellen](#quellen)

Was man mit den Codes anfangen kann, steht unter **Hilfen → Tipps und Tricks**. In VPA64 öffnet `?` bei der Eingabe eines Codes die Auswahl der Codes, die an dieser Stelle möglich sind.

## Regeln

- **Groß und klein:** Sondercodes wirken in jeder Schreibweise. Wird dagegen ein Code mit einem fremden **verglichen**, muss auch die Schreibweise stimmen.
- **Gleicher Code heißt Frieden:** Zwei Schiffe, oder ein Schiff und ein Planet, mit demselben Code kämpfen nicht gegeneinander. Ausgenommen sind Codes, die selbst etwas bewirken: bei planets.nu `ATT`, `NUK`, `MKT`, `NTP` und `LFM`, bei PHost alle Sondercodes.
- **Zahlen bestimmen die Reihenfolge im Kampf:** kleine Zahl kämpft zuerst.
- **Basis und Planet** haben denselben Code.
- **Minenfelder** haben den Code des nächsten Planeten ihres Besitzers. Hat er keinen Planeten mehr, gilt bei planets.nu `000`.
- **Zufallscodes:** VPA64 würfelt nie einen Sondercode.

## Planeten

*THost, PHost, planets.nu*

| Code | Wirkung |
|---|---|
| `ATT` | Greift feindliche Schiffe im Orbit an, die Treibstoff haben. Der Planet braucht mindestens einen Verteidigungsposten. |
| `NUK` | Greift alle feindlichen Schiffe im Orbit an, auch ohne Treibstoff. Mindestens ein Verteidigungsposten. |
| `bum` | Beamt das Geld des Planeten zu den fremden Schiffen im Orbit, gleichmäßig verteilt. |

## Schiffe

*THost, PHost, planets.nu*

| Code | Wirkung |
|---|---|
| `bdm` | Beamt alles Geld auf den Planeten. |
| `btm` | Gibt das Geld an fremde Schiffe am selben Ort. |
| `btt` | Gibt die Torpedos an fremde Schiffe am selben Ort mit denselben Rohren. |
| `btf` | Gibt die Jäger an fremde Träger am selben Ort. |
| `cln` | Lässt das Schiff von der Basis am Ort klonen. Nicht für Privateers und Crystals. |
| `gs1` … `gs9`, `gsa`, `gsb` | Schenkt das Schiff einem anderen. Bei planets.nu zählt die **Spielernummer**, und der Empfänger braucht am Ort ein Schiff mit einem Clan. |
| `HYP` | Sprung durch den Hyperraum. Braucht ein Schiff mit Hyperdrive, 50 kt Treibstoff und Warp ab 1. |
| `mkt` | Baut Torpedos aus Mineral und Geld an Bord. |
| `NTP` | Kämpft ohne Torpedos und Jäger, etwa zum Kapern. |

## Mines legen und sammeln

*THost, PHost, planets.nu. Gebraucht wird der Auftrag Lay Mines oder Lay Web Mines, für `msc` Mine Sweep.*

| Code | Wirkung |
|---|---|
| `md1` … `md9` | Legt 10 bis 90 Torpedos als Mines. |
| `md0` | Legt 100 Torpedos. |
| `mdh` | Legt die Hälfte. |
| `mdq` | Legt ein Viertel. |
| `mi1` … `mi9`, `mia`, `mib` | Legt ein Feld im Namen der angegebenen Rasse, mit allen Torpedos. |
| `msc` | Sammelt eigene Mines ein und macht daraus wieder Torpedos. |

Nur bei planets.nu gibt es zusätzlich `mda` (alle Torpedos).

## Alchemie

*Für Schiffe wie den Merlin.*

| Code | Wirkung | Gilt bei |
|---|---|---|
| `alt` | nur Tritanium | allen |
| `ald` | nur Duranium | allen |
| `alm` | nur Molybdenum | allen |
| `NAL` | keine Alchemie, die Vorräte bleiben Vorräte | allen |
| `nat` | Duranium und Molybdenum, kein Tritanium | PHost; planets.nu nur mit „Extended Alchemy FCs“ |
| `nad` | Tritanium und Molybdenum, kein Duranium | PHost; planets.nu nur mit „Extended Alchemy FCs“ |
| `nam` | Tritanium und Duranium, kein Molybdenum | PHost; planets.nu nur mit „Extended Alchemy FCs“ |

## Starbases

*THost, PHost, planets.nu*

| Code | Wirkung |
|---|---|
| `PB1` … `PB9` | Bau mit Vorrang, bezahlt mit Bauaufträgen. `PB1` kommt zuerst. |
| `dmp` | Zerlegt Teile aus dem Lager zu Mineral. Rümpfe und Teile für den laufenden Bau bleiben bei planets.nu; bei THost gehen auch sie verloren, und der Bau fällt aus. |

## Nur planets.nu

| Code | Für | Wirkung |
|---|---|---|
| `mda` | Schiff | Legt alle Torpedos als Mines. |
| `mf` + ein Zeichen | Planet | Gibt allen eigenen Minenfeldern zusätzlich diesen Code. Bei mehreren zählt der Planet mit der höchsten Nummer. |
| `rb1` … `rb9` | Basis | Reihenfolge der gewöhnlichen Bauten, ohne Punkte. Nur in Spielen mit der Bauschlange PPQ und wenn das Spiel es erlaubt. |
| `bd1` … `bd9` | Schiff | Beamt 10 bis 90 MC hinunter. Nur wenn das Spiel „BDx FCs“ eingeschaltet hat. |
| `bd0` | Schiff | wie oben, 100 MC |
| `bdh` | Schiff | wie oben, die Hälfte |
| `bdq` | Schiff | wie oben, ein Viertel |
| `nat`, `nad`, `nam` | Schiff | siehe [Alchemie](#alchemie) |
| `EDF` | Planet | Rebels mit Energy Defense Field, nur Campaign: verhindert Angriffe im Orbit. Braucht 20 Posten und 25 kt Treibstoff je Zug. |

`ffX` und `eeX` stehen dort nicht in der Liste: Bündnisse schließt man in der Diplomatie.

## Nur PHost

| Code | Für | Wirkung |
|---|---|---|
| `nat`, `nad`, `nam` | Schiff | siehe [Alchemie](#alchemie) |
| `WRS` | Schiff | Sucht Wurmlöcher. |
| `WRT` | Schiff | Fliegt durch ein Wurmloch. |
| `con` | Planet | Fordert die Einstellungen des Hosts an. Gibt es auch bei THost. |

Bündnisse laufen über Befehle wie `allies add 5`, nicht über Codes.

## Nur THost

| Code | Für | Wirkung |
|---|---|---|
| `ff1` … `ff9`, `ffa`, `ffb` | Schiff | Bietet der Rasse ein Bündnis an oder nimmt es an. |
| `ee1` … `ee9`, `eea`, `eeb` | Schiff | Beendet das Bündnis. |
| `con` | Planet | Fordert die Einstellungen des Hosts an. Gibt es auch bei PHost. |
| `noc` | Planet | Die Einstellungen nicht mehr schicken. |
| `LFM` | Schiff | Baut Jäger aus dem Mineral im Laderaum (Robots, Rebels, Colonies). |
| `anc` | Schiff | Nur VPHost, Cyborg: assimiliert Natives an Bord. |
| `crc` | Schiff | Nur VPHost, Robots: baut Clans an Bord. |

## Codes einzelner Rassen

| Rasse | Code | Wirkung |
|---|---|---|
| Birds | `x` + zwei Zeichen | Super Spy lässt den Code des Planeten in Ruhe. |
| Fury | `pop` | Zündet das Glory Device nach der Bewegung. |
| Fury | `trg` | Zündet das Glory Device, wenn ein getarntes Schiff am selben Ort ist. |
| Privateers, Crystals | `nbr` | Entert ein geschlepptes Schiff nicht. |
| Robots, Rebels, Colonies | `lfm` | Lädt Mineral und Vorräte vom Planeten und baut Jäger. |
| Rebels | `EDF` | Energy Defense Field über dem Planeten, nur planets.nu Campaign. |
| Cyborg | Nummer eines Schiffs | Firecloud: springt zu diesem Schiff. |
| Cyborg | `anc` | nur VPHost, siehe [THost](#nur-thost) |
| Robots | `crc` | nur VPHost, siehe [THost](#nur-thost) |

## Rassenzeichen

Bei `gsX`, `miX`, `ffX` und `eeX` steht X für:

| X | Rasse | Code eines neuen Schiffs |
|---|---|---|
| 1 | Federation | `AAA` |
| 2 | Lizards | `BBB` |
| 3 | Birds | `CCC` |
| 4 | Fury | `DDD` |
| 5 | Privateers | `EEE` |
| 6 | Cyborg | `FFF` |
| 7 | Crystals | `GGG` |
| 8 | Empire | `HHH` |
| 9 | Robots | `III` |
| a | Rebels | `JJJ` |
| b | Colonies | `KKK` |

Bei planets.nu ist X in `gsX` die Nummer des Spielers. In Spielen, in denen Rassen fehlen oder doppelt vorkommen, ist das nicht die Nummer der Rasse.

`???` ist kein Code: PCC schreibt ihn, wenn es den wahren nicht kennt. Nicht verwenden.

## Quellen

- Liste der Codes: Stefan Reuther und Mitwirkende, PCC2 (`fcodes.cc`)
- planets.nu: [Friendly Codes](https://help.planets.nu/friendly-codes)
- PHost: [Friendly Codes](https://www.phost.de/phost4doc/fcodes.html), Anleitung zu PHost 4
- THost: Donovan’s VGA Planets: [Friendly Codes](https://www.donovansvgap.com/help/friendlycodes.htm)
