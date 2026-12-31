# GodPlanets 1.0.53

**Deine VGA-Planets-Spiele auf dem eigenen PC: VPA64 zum Spielen und die Suite, die Züge holt, prüft und abgibt. Für planets.nu, THost und PHost.**

## Loslegen

1. **Spiel anlegen:** Knopf **Neues Spiel**, für planets.nu oder mit einem Ordner.
2. **Zug holen, spielen, abgeben:** Die Knöpfe sind in dieser Reihenfolge nummeriert.
3. **Mehr dazu:** Schritt für Schritt steht alles in der [Anleitung](LIESMICH.md#dein-erster-zug--schritt-für-schritt), Taste `F1`.

Unter **Hilfen** findest du außerdem [Tipps und Tricks](TIPPS.md), [Rassen](RASSEN.md), [Friendly Codes](CODES_DE.md), [Host Order](HOSTORDER_DE.md) und die ganze [History](HISTORY_DE.md).

## Dein erstes Spiel

Neu bei VGA Planets? Das hier reicht für den Anfang. Mehr steht in [Tipps und Tricks](TIPPS.md) und bei deiner [Rasse](RASSEN.md).

### Zug 1

- **Heimatplanet:** Fabriken und Minen ausbauen, Kolonisten besteuern. Unter 40 darf die Stimmung nie fallen.
- **Technik der Starbase:** Rumpf 6, Triebwerke 10, Torpedos 5. Das kostet zusammen 7.000 MC; Beams bleiben auf 1.
- **Triebwerke:** Nimm am Anfang überall Transwarp Drive. Nur damit fliegst du sparsam mit Warp 9, also 81 Lj im Zug.
- **Erstes Schiff:** ein großer Frachter, der Kolonisten hinausbringt. Wer an der Grenze Streit erwartet, baut zuerst ein Kriegsschiff.

### Aufbauen

- **Nahe Planeten zuerst, und richtig:** Ein Large Deep Space Freighter mit 800 Clans, 400 Supplies und 1.400 MC reicht für zwei Planeten mit je 100 Fabriken und 100 Minen. Kleckern mit 100 Clans und 25 Supplies dauert viele Züge länger.
- **Gut ist ein Planet** mit Natives, die viel Steuern bringen, oder mit einem reichen Mineral, das sich zu mehr als 50 % abbauen lässt.
- **Baue in jedem Zug mit jeder Starbase,** notfalls einen Small Deep Space Freighter. In Spielen mit Production Queue kann es besser sein, Punkte zu sammeln **(nur planets.nu)**.
- **Zweite Starbase vor Zug 10.** Ein Large Deep Space Freighter trägt alles auf einmal: 900 MC, 120 Duranium, 402 Tritanium und 340 Molybdenum.
- **Fünf Züge vorausplanen:** Zuerst fehlt fast immer Duranium.

### Fliegen

- **Von Planet zu Planet:** Im Orbit sieht dich nur, wer dort selbst ein Schiff oder den Planeten hat. Ein kleiner Umweg lohnt sich.
- **Treibstoff:** Ein Schiff ohne Treibstoff kommt nicht mehr weg. Sieh vor dem Abschicken nach, mit `Umschalt+F11`.
- **Supplies mitnehmen:** 5 Supplies reparieren 1 % Schaden.

### Mit anderen reden

- **Such dir einen Verbündeten,** am besten den besseren Spieler unter deinen beiden Nachbarn. Die Rasse ist nicht so wichtig.
- **Teile mit ihm, was du siehst,** aber lass seine Flotte nicht neben deine wichtigsten Planeten.
- **Gegenüber anderen:** Informationen tauschen, nicht verschenken.
- **Punkte täuschen:** Viele Schiffe können viele kleine sein.

### Kämpfen

- **Große Schiffe** kämpfen gegen Schiffe und Starbases, **mittlere** gegen Planeten und Frachter und legen Mines, **kleine** erkunden und stören.
- **Rumpf vor Waffen:** Ein Schlachtschiff mit X-Ray Laser und Mark 4 Photon schlägt meist ein mittleres Schiff mit den besten Waffen.
- **Erst rechnen, dann kämpfen:** `F5` öffnet den Kampfsimulator. Was du nicht gewinnst, dem weiche aus.
- **Angriff:** auf einmal und mit allem, nicht nach und nach. Frachter mit Clans, Supplies und Torpedos fliegen hinterher, von mittleren Schiffen begleitet. Nimm mehr Torpedos und Fighters mit, als du für nötig hältst.
- **Verteidigung:** Aufklären, Minenfelder erneuern, Verteidigungsposten ausbauen, dann Fighters an die Starbase. Ist ein Planet nicht zu halten, nimm MC und Treibstoff mit.
- **Nach einem abgewehrten Angriff zurückschlagen:** Der Gegner hat dann meist weniger, als du denkst.

**Und gib nicht zu früh auf.** Eine verlorene Schlacht ist noch kein verlorenes Spiel.

Nach den [Beginner Tips](https://www.gaming-strategy.com/computer-gaming/vga-planets/beginner-tips/) von gaming-strategy.com (Autor nicht genannt), zusammengefasst und um eigene Angaben ergänzt.

## Download

Die neueste Veröffentlichung liegt bei [GitHub](https://github.com/quapla/godplanets/releases/latest).

| Datei | Für |
|---|---|
| `GodPlanets-…-Windows.zip` | Windows 10/11, 64 Bit. Entpacken, `GodPlanets.exe` starten |
| `GodPlanets-…-Windows-Update.zip` | nur, wenn du schon GodPlanets 1.0.x hast: schließen, über den Ordner entpacken |
| `GodPlanets-…-Linux.tar.gz` | Linux, 64 Bit (x86_64). Entpacken, `./GodPlanets.x86_64` starten |
| `GodPlanets-…-Web-POC.zip` | Testfassung für den Browser: `start.bat` (Windows) oder `./start.sh` (Linux, Python 3), oder auf einem Webserver |
| `GodPlanets-…-Android-Test.apk` | Testfassung für Android, 64 Bit |

## Neu in 1.0.53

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

## Neu seit 1.0.50

- **1.0.52:** Simulation im echten Zug übernehmen · Schiffsnamen verbergen · Kampfsimulator, planets.nu · Rote Fahne für wichtige Meldungen (alle Hosts) · Intercept und Tow nur auf sichtbare Schiffe · Totenkopf für sterbende Kolonisten · Rassen · Heimatwelten finden, `Umschalt+B` (planets.nu) · Neue Tipps · 1st start
- **1.0.51:** Ein „x“ je Explosion, mit Text · Totenkopf für sterbende Kolonisten · VCR gleich mit dem Ergebnis · Planetenfenster aufgeräumt · Tipps und Tricks erweitert · Vermutete Minenfelder nur noch im Zug der Meldung · Rob Ship am eigenen Schiff · Absturz beim Start behoben (planets.nu)

Genauer steht es in der [History](HISTORY_DE.md).

## Neu in 1.0.50

- **Netz der Trade Stations (`Shift+J`, planets.nu):** Kreise schieben und sehen, welche Basen im Netz sind.
- **Rassen und Host Order** als eigene Hilfeseiten, dazu 1st start und History.
- **Minen, die man nur gespürt hat (alle Hosts):** Strecke und vermuteter Kreis auf der Karte.
- **Planetenverwaltung (`Alt+R`):** unter 40 keine Steuer (alle Hosts); eigene Regel für Planetoiden (planets.nu).
- **Scoreboard und `Alt+B` (planets.nu):** Planetoiden in eigener Spalte, Prioritätspunkte je Rumpf.
- **Wormhole (planets.nu):** richtig bei Schiffen im Schlepp, Warnung ohne Mission.
- **Hochladen schneller (planets.nu):** alle Befehle in einem Block.
- **Am fremden Schiff:** beraubte Schiffe, `Ne+Crgo` genau, Minentreffer genauer.

## Zur Browser-Fassung

Sie ist nur mit Chrome getestet, Suite und KI-Prüfung fehlen dort. Name und Passwort gehen direkt an planets.nu und werden nicht gespeichert; gib sie nur auf einer Seite ein, der du vertraust. Probiere sie zuerst mit einem Spiel, an dem nichts hängt.

Danke an Pablo (promano, VPA-Linux), At0mix, Kecupo und Stefan Reuther.
