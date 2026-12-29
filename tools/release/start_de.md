# GodPlanets {VERSION}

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

{NEWS}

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
