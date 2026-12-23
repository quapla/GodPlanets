# Andere Plattformen und Breitbild – Prüfung vom 23.12.2026

## Plattformen

| Umgebung | Befund | Fehlt noch | Aufwand |
|---|---|---|---|
| Linux x86-64, Steam Deck | wird seit 1.0.0 mitgebaut, Weitergabe nur bei einem Release; Suite und VPA `/B` gestartet, alle Bildvergleiche der Tests laufen ohnehin mit dem Linux-Bau | Paket, Test auf echten Rechnern | sehr klein |
| Linux ARM64 (Raspberry Pi 5) | VPA unverändert für ARM64 übersetzt; unter QEMU 12 von 12 Bildern und alle Spieldateien gleich mit x86-64 (`-fsigned-char -ffp-contract=off`) | godot-cpp für ARM64, Paket | klein |
| macOS | Kern ist POSIX und auf ARM64 geprüft | Bau auf einem Mac (Apple-SDK), Signatur und Beglaubigung mit Apple-Entwicklerkonto, sonst Warnung beim Start | mittel |
| Android | Kern auf ARM64 geprüft | NDK (hier nicht erreichbar), Bedienung ohne Tastatur für VPA, Zugriff auf Spielordner | groß |
| iPhone, iPad | seit 1.0.0 ohne Randgen: kein eigener Prozess mehr nötig, Kern auf ARM64 geprüft | Bau auf einem Mac, Apple-Entwicklerkonto, Bedienung ohne Tastatur (wie Android), Rechte an RESOURCE.PLN | groß |
| Browser | keine Prozesse, keine direkten Netzverbindungen für c2nu, Spielordner nur im Browser-Speicher | – | nicht sinnvoll |

## Breitbild

Der VPA-Quelltext zeichnet in feste 640×480 Punkte: links Karte 480×480, rechts Leiste ab x=496 (`MX0`). Die Leiste ist fast überall relativ zu `MX0` programmiert (937 Stellen), der rechte Rand steht als 639/640 da.

Versuch `tools/wide/widen.py` (arbeitet nur auf einer Kopie): 848×480, Karte +128, Leiste +80. 424 Stellen automatisch umgestellt, fehlerfrei übersetzt, Karte, Anklicken, Planetenleiste, Nachrichten, Punkte und Simulator laufen.

Noch zu tun:
- Breite als Schalter (640 oder breit), damit der Bildvergleich mit dem Original weiter möglich ist
- Kopfzeile der Leiste (Schalterbuchstaben ESTMIUAP…) neu setzen
- Vollbildseiten (Punkte, Simulator, Diplomatie, Berichte, VCR) mittig setzen oder verbreitern
- Karte mit Randübergang (MapWrap) und Startansicht für die neue Breite
- gespeicherter Bildschirmstand, Maus und Vergrößerung in der Godot-Oberfläche
- alle Szenen breit durchsehen
- Übergaben aus dem VPA64-Projekt: die Umstellung muss als Regel über neue Quellen laufen, nicht von Hand
