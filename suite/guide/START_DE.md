# GodPlanets 1.0.50

**Deine VGA-Planets-Spiele auf dem eigenen PC: VPA64 zum Spielen und die Suite, die Züge holt, prüft und abgibt. Für planets.nu, THost und PHost.**

## Loslegen

1. **Spiel anlegen:** Knopf **Neues Spiel**, für planets.nu oder mit einem Ordner.
2. **Zug holen, spielen, abgeben:** Die Knöpfe sind in dieser Reihenfolge nummeriert.
3. **Mehr dazu:** Schritt für Schritt steht alles in der [Anleitung](LIESMICH.md#dein-erster-zug--schritt-für-schritt), Taste `F1`.

Unter **Hilfen** findest du außerdem [Tipps und Tricks](TIPPS.md), [Rassen](RASSEN.md), [Friendly Codes](CODES_DE.md), [Host Order](HOSTORDER_DE.md) und die ganze [History](HISTORY_DE.md).

## Download

Die neueste Veröffentlichung liegt bei [GitHub](https://github.com/quapla/godplanets/releases/latest).

| Datei | Für |
|---|---|
| `GodPlanets-…-Windows.zip` | Windows 10/11, 64 Bit. Entpacken, `GodPlanets.exe` starten |
| `GodPlanets-…-Windows-Update.zip` | nur, wenn du schon GodPlanets 1.0.x hast: schließen, über den Ordner entpacken |
| `GodPlanets-…-Linux.tar.gz` | Linux, 64 Bit (x86_64). Entpacken, `./GodPlanets.x86_64` starten |
| `GodPlanets-…-Web-POC.zip` | Testfassung für den Browser: `start.bat` (Windows) oder `./start.sh` (Linux, Python 3), oder auf einem Webserver |
| `GodPlanets-…-Android-Test.apk` | Testfassung für Android, 64 Bit |

## Neu in 1.0.50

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

## Neu seit 1.0.41

- **1.0.49:** Netz der Trade Stations neu, `Shift+J` (planets.nu) · `Alt+B`, Prioritätspunkte · planets.nu, Home Sector · planets.nu, Hochladen schneller · Rassen, eigene Seite · Host Order, eigene Seite · Tipps und Tricks · Anleitungen in der Suite · Minentreffer genauer · Steuer am Planeten
- **1.0.48:** Beraubte Schiffe · `Ne+Crgo` genau
- **1.0.47:** `Shift+J`: ein Plan für alle Trade Stations (planets.nu)
- **1.0.46:** Wohin mit der Trade Station? (planets.nu) · Stationen wie Planeten durchgehen (planets.nu) · Klarere Hinweise
- **1.0.45:** Unter 40 keine Steuer (alle Hosts) · Häufige Fehler (alle Hosts) · Hive der Horwasp (planets.nu)
- **1.0.44:** Fehler aus V1.0.43 behoben (planets.nu) · „Fertig“ (planets.nu)
- **1.0.43:** Netz der Trade Stations, `Shift+J` (planets.nu) · Hinweis am Schiff (planets.nu) · Send / Receive Megacredits (planets.nu) · Neues Spiel (planets.nu)
- **1.0.42:** Spiele ohne Warpwells (alle Hosts) · „4 · Zug fertig melden“ (planets.nu) · Rand der Nebel (planets.nu) · Cobol im Nebel (planets.nu)

Genauer steht es in der [History](HISTORY_DE.md).

## Neu in 1.0.41

- **Planetenverwaltung (`Alt+R`):** Steuermethode je Planet, ein Fenster für alles (`K`), Seiten mit Buchstaben (`P N C B o`), eigene Hilfe zu jeder Seite (`F1`).
- **KI-Prüfung (Suite):** gibt deinen Zug als Text an eine KI deiner Wahl und holt die Analyse als Marker, Notizen und Vorschläge zurück. Von selbst wird nichts gesendet.
- **Prüfseite (`Alt+S`):** der Zug gegen den Plan der Simulation und gegen das, was der Host geschickt hat.
- **Simulation (alle Hosts):** Planeten mit Clans einnehmen, mit Ergebnis vorab; Minen räumen.
- **Enttarnt (alle Hosts):** Am Schiff steht `Decloaked by Loki`, wenn ein Tachyonfeld es gefunden hat.
- **Minen:** Alte Felder bei einem Räumer ohne Treibstoff bleiben auf der Karte (alle Hosts); Minen, die an einem anderen Feld explodieren, werden abgezogen (PHost).
- **planets.nu:** Schaden im Ionensturm, Risiko in Minenfeldern, echte Reichweite des Warp-Kreises, mehr Heimatwelten, Kampfreihenfolge wie beim Host.
- **Friendly Codes und Tipps** als Hilfedateien, getrennt nach planets.nu, THost und PHost.
- **Browser-Fassung:** bei planets.nu anmelden, den Zug mit VPA64 spielen und senden. Mit Import und Export für unterwegs, auch für THost und PHost.

## Zur Browser-Fassung

Sie ist nur mit Chrome getestet, Suite und KI-Prüfung fehlen dort. Name und Passwort gehen direkt an planets.nu und werden nicht gespeichert; gib sie nur auf einer Seite ein, der du vertraust. Probiere sie zuerst mit einem Spiel, an dem nichts hängt.

Danke an Pablo (promano, VPA-Linux), At0mix, Kecupo und Stefan Reuther.
