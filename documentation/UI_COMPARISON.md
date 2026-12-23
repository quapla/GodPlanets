# Oberfläche: Original und GodPlanet

Verfahren: `tests/scenes.py` gibt dem Original (Wine) und dem Port dieselben Tasten und Klicks und vergleicht die 640×480-Bilder Punkt für Punkt.
Ergebnisse je Szene: TEST_RESULTS.md.

| Bereich | Umsetzung |
|---|---|
| Aufbau, Farben, Schriften | Zeichenbefehle des Originals laufen unverändert durch die übersetzte Free-Pascal-Graph-Unit |
| Auflösung | Zweites Bild mit 1- bis 4-facher Auflösung (bis 2560×1920): Linien und Kreise werden neu berechnet, Buchstaben geglättet vergrößert, gefüllte Flächen exakt übernommen |
| Schiffsbilder | aus RESOURCE.PLN, Kanten geglättet |
| Seitenverhältnis | 4:3; `/FF` streckt auf den ganzen Bildschirm |
| Fenster | frei skalierbar, Alt+Enter und F11 = Vollbild, `/W /FS /FI /FF` wie im Original |

Bekannte Unterschiede: blinkende Pfeile und Textmarken stehen beim Fotografieren in einer anderen Phase (8 bis 30 Punkte); F10 beim ersten Zug (ORIGINAL_BUGS G1).
