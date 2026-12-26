# Tipps und Tricks

## Friendly Codes: allgemeine Regeln

THost ist das originale `HOST.EXE`, PHost der Portable Host (Stand 4.1h).

### Das Minenfeld übernimmt den Code eines Planeten

Ein Minenfeld hat keinen eigenen Code. Es gilt der des Planeten, der dem Besitzer des Feldes gehört und am nächsten an der Mitte des Feldes liegt. Wer diesen Planeten umstellt, stellt also auch das Feld um. Schiffe mit genau diesem Code fliegen gefahrlos hindurch.

*Gilt bei: THost, PHost, planets.nu*

### Gleicher Code: Hochbeamen erlaubt

Steht dein Schiff über einem fremden Planeten und haben beide denselben Code, kannst du mit den Beam-up-Aufträgen (Gather …) Ladung von dort holen. Groß- und Kleinschreibung muss stimmen.

*Gilt bei: THost, PHost, planets.nu*

- **PHost:** Codes mit Sonderwirkung (z. B. `mkt`) zählen nie als gleich.

### Vorsicht: Gleicher Code über einer fremden Sternenbasis

Hat die Basis den Auftrag „Force a Surrender“, ergibt sich ihr ein Schiff mit demselben Code – es gehört dann dem Gegner. Vor dem Hochbeamen also überlegen, ob dort eine Basis stehen könnte.

*Gilt bei: THost, PHost, planets.nu*

### Super Spy: X am Anfang lässt den Planeten in Ruhe

Vogelschiffe mit Super Spy können dem Planeten ihren eigenen Code aufzwingen (Super Spy Deluxe). Beginnt der Code des **Schiffes** mit `X` oder `x`, unterbleibt das; ausspioniert wird der Planet trotzdem.

*Gilt bei: THost, PHost, planets.nu*

### Bündnis mit ffX

Mit `ffX` auf einem Schiff bietest du der Rasse X ein Bündnis an (1–9, `a` = Rebellen, `b` = Kolonien). Es gilt, sobald auch die andere Seite den Code gesetzt hat. Ein Zug genügt: Danach bleibt das Bündnis bestehen, bis jemand es mit `eeX` beendet.

*Gilt bei: THost*

- **PHost:** kennt `ffX` nicht; Bündnisse laufen dort über Befehle wie `allies add 5`.
- **planets.nu:** führt `ffX` nicht in seiner Liste der Friendly Codes.

## Netze (Web Mines) bei planets.nu: welches Bündnis schützt?

Es zählt, was der **Besitzer des Netzes dir** gewährt, nicht was du ihm gewährst. Wie viel nötig ist, steht in den Spieleinstellungen unter „Other Rule Options“, getrennt für zwei Dinge:

- **Diplomatic web immunity** – dein Schiff trifft beim Flug kein Netz: je nach Spiel ab Safe Passage, ab Share Intel, nur mit Full Alliance oder gar nicht.
- **Diplomatic web drain immunity** – das Netz saugt keinen Treibstoff ab: dieselbe Stufe wie oben oder schon ab Safe Passage.

Üblich sind zwei Fälle:

- **Normal:** gegen Treffer schützt nur die Full Alliance, gegen das Absaugen schon Safe Passage. Mit Safe Passage allein kannst du also noch im Netz hängen bleiben.
- **Classic Rules:** Safe Passage schützt gegen beides.

Bei normalen Minen genügt immer Safe Passage.

*Gilt bei: planets.nu*

## Wirtschaft

*Dieser und die folgenden Abschnitte stammen vor allem aus Vorträgen erfahrener Spieler (PlanetsCon 2019 bis 2026). Sie gelten für planets.nu.*

### Steuern in Stufen

Die Zufriedenheit ändert sich nur in ganzen Schritten. Deshalb haben manchmal zwei Steuersätze dieselbe Wirkung, rund um „keine Änderung“ auch drei. Nimm immer den höchsten davon: mehr Geld, gleicher Ärger. Das lohnt sich vor allem mit wenigen Kolonisten auf dem Planeten.

### Wann „growth+“ nicht passt

Es lohnt sich über viele Züge. Weniger gut ist es in kurzen Spielen, wenn du sofort Schiffe brauchst, auf sehr heißen oder kalten Planeten und bei über 6,6 Millionen Kolonisten, die dann nur noch halb so schnell wachsen.

### Durchziehen und abkassieren

Ein voller großer Frachter landet auf einem Planeten mit Eingeborenen, besteuert sie einmal bis etwa 40 herunter und fliegt mit Geld und Kolonisten weiter.

### Hiss und Enlighten richtig einsetzen

Beides lohnt sich dort am meisten, wo viele Eingeborene leben, am besten bei Insektoiden (doppelte Steuer). Die Regierung am Anfang ist fast egal.

### Die ersten 15 Züge

- Zug 1: Heimat kräftig besteuern, großen Frachter bauen, Kolonisten hinausbringen.
- Zweite Basis um Zug 4 bis 7, früh einen Merlin, bis Zug 15 drei Basen.
- Minen auf reichen Planeten gleich mit Geld bauen statt über Fabriken.

## Verstecken und Aufklären

### 16 Verteidigungsposten verbergen die Industrie

Ab 16 Fabriken oder 21 Minen kann ein Sensor Sweep die Industrie melden. Mit 16 Verteidigungsposten ist die Chance null. Der Besitzer bleibt sichtbar, und Dark Sense sieht trotzdem alles.

### Das Ziel nicht verraten

Endet dein Zug im freien Raum und der Wegpunkt zeigt weiter, sieht der Gegner, wohin du willst. Setze den Wegpunkt nur bis zum Ende dieses Zuges und den Rest im nächsten.

### Intercept mit Warp 0

Ein Schiff mit Intercept und Warp 0 bleibt stehen. Im nächsten Zug zeigt sein Wegpunkt, wo das Ziel zuletzt gesehen wurde. Gut für Schiffe, die ohnehin warten.

### Tarnschiff-Melder für 1 MC

Lass 1 MC auf einem unwichtigen Planeten und setze `bum`, oder 1 MC auf einem Schiff und setze `btm`. Ist das Geld weg, war ein fremdes Schiff da. Auch Verbündete lösen das aus. Danach den Code wieder ändern.

## Friendly Codes gegen planets.nu-Spieler

### `mkt` nie gleich schreiben

Groß- und Kleinschreibung ist bei Sondercodes egal, beim Vergleich mit einem fremden Code nicht. Wer immer `mkt` klein schreibt, ist leicht zu erraten: Eine Basis mit „Force a Surrender“ und `mkt` kann ihm das Schiff abnehmen. Schreibe `MkT` oder `mKt` und wechsle ab.

### Denk an das Minenfeld

Der Code des Planeten gilt auch für dein Feld in der Nähe. Steht dort `mkt`, `bum` oder `dmp`, kommt der Gegner damit vielleicht durch.

### Der Hauptcode für alle Felder

Ein Planet mit `mf` und einem beliebigen dritten Zeichen gibt allen deinen Feldern zusätzlich diesen Code. Haben mehrere Planeten so einen Code, zählt der mit der **höchsten Nummer**. Behalte ihn im Auge: Vögel können ihn dir mit Super Spy Deluxe unterschieben.

## Kampf und Bewegung

### Netze räumen: hohe Nummern nach vorn

Geräumt wird in der Reihenfolge der Schiffsnummern. Räumen die kleinen Nummern am Rand zuerst, wird das Feld kleiner, und die großen erreichen es nicht mehr. Stelle hohe Nummern weit vorn auf, niedrige hinten.

### Netze umgehen

In Sternhaufen und Trümmerscheiben kann kein Netz liegen. Ein Angriff durch die Lücke dazwischen spart viel Räumen.

### Kleine Felder schrecken ab

Schon 10 Torpedos je Planet machen Überfälle durch Privateers teuer. Wer keine Felder legt, wird zuerst besucht.

### Ein einzelner Super Star Destroyer

Kommt einer ohne Begleitung und ohne Treibstoff auf dich zu, fliegt oft ein Tarnschiff mit. Es gibt ihm am Ziel Treibstoff, und die Basis fällt ohne Kampf. Dagegen helfen Minen und ein Loki.

### Interdictor

Eigene Schiffe und Verbündete ab Share Intel fahren frei, egal wie leicht sie sind. Schleppen kann im Feld niemand, auch du nicht. Ein Schleppzug von außen reißt am Rand, das geschleppte Schiff bleibt dort liegen.

## Gegner einschätzen

### Der Military Score verrät den Bau

Er zählt Geld plus 5 x Mineral. Springt er in Zug 2, hat der Nachbar ein Kriegsschiff gebaut. Bleibt er stehen, waren es Frachter.

### Verträge

Schreibe Grenze, Enddatum und Kündigungsfrist auf und halte dich daran. Wer angreift, sollte in 10 bis 15 Zügen fertig sein, sonst sammeln sich Helfer.
