# Lagerroboter – automatische Einlagerung von Paketen

C-Projekt 2026/27 – Algorithmen in C, 1. Semester, Fachhochschule Dornbirn

## Projektbeschreibung

In einem Lager sollen eingehende Pakete in Regale einsortiert werden. Jedes Regal ist für eine feste Warenkategorie vorgesehen, zum Beispiel Bücher oder Elektronik. Ein Roboter startet am Eingang des Lagers, nimmt jeweils ein Paket auf und bringt es in ein Regal der passenden Kategorie, das noch genügend freien Platz hat. Dabei soll er möglichst kurze Wege zurücklegen.

Geplant ist ein Programm, das einen Lagerplan sowie eine Liste von Regalen und Paketen aus Dateien einliest, für jedes Paket ein passendes Regal und den kürzesten Weg dorthin berechnet und das Ergebnis in eine Datei schreibt.

Das Projekt verbindet zwei klassische algorithmische Problemstellungen:

- **Wegfindung (Routing):** kürzester Weg vom Eingang zu einem Regal in einem Raster mit Wänden
- **Einsortieren (Bin Packing):** Verteilung von Paketen unterschiedlicher Größe auf Regale mit begrenzter Kapazität, unter Berücksichtigung der Warenkategorie

## Ziele

- Lagerplan sowie Regale und Pakete aus Dateien einlesen
- Kürzeste Wege im Lager mit einer Breitensuche berechnen
- Pakete den Regalen der passenden Kategorie zuweisen
- Ergebnis nachvollziehbar in eine Datei schreiben

## Rahmenbedingungen

- Programmiersprache C
- Es wird nur die Standardbibliothek `stdio.h` verwendet. Alle weiteren Hilfsmittel (Warteschlange, Umwandlung von Text in Zahlen, Textvergleich) werden selbst implementiert.
- Statt dynamischer Speicherverwaltung werden Arrays mit fester Maximalgröße verwendet. Beim Einlesen wird geprüft, dass diese Grenzen nicht überschritten werden.
- Ein- und Ausgabe erfolgen über einfache Textdateien.

## Eingabe

### Lagerplan (`daten/lager.txt`)

Das Lager wird als Raster aus Zeichen beschrieben. Dieses Format wurde gewählt, weil man den Plan direkt in einem Texteditor lesen und bearbeiten kann. Jedes Regal belegt genau ein Feld und wird mit einem einzelnen Buchstaben bezeichnet, damit das Programm es leicht erkennen kann.

| Zeichen | Bedeutung |
|---|---|
| `#` | Wand, nicht befahrbar |
| `.` | Gang |
| `@` | Eingang des Lagers, hier startet der Roboter |
| `A`, `B`, `C`, … | Regal |

```
##########
#...A....#
#........@
#....B...#
#........#
#C.......#
##########
```

Der Roboter kann zu einem Regal hinfahren, aber nicht durch ein Regal hindurch.

### Regale und Pakete (`daten/auftraege.csv`)

Jede Zeile beschreibt entweder ein Regal oder ein Paket. Die Werte sind durch Strichpunkte getrennt.

- **Regal:** `REGAL;Buchstabe;Kategorie;Kapazität`
- **Paket:** `PAKET;Bezeichnung;Kategorie;Größe`

```
REGAL;A;Bücher;20
REGAL;B;Elektronik;15
REGAL;C;Elektronik;30
PAKET;Roman;Bücher;8
PAKET;Monitor;Elektronik;12
PAKET;Kabel;Elektronik;3
PAKET;Laptop;Elektronik;10
PAKET;Teddybär;Spielzeug;5
```

Mehrere Regale dürfen dieselbe Kategorie haben. Die Kategorie eines Regals steht fest und ändert sich während des Programms nicht.

## Ausgabe (`ergebnis.txt`)

Für jedes Paket wird ausgegeben, in welches Regal es kommt, wie lang der Weg ist und wie viel Platz im Regal danach noch frei ist. Am Ende steht die gesamte Strecke des Roboters.

```
Roman (Bücher, 8)          -> A  Weg: 6 Felder   Restplatz A: 12
Monitor (Elektronik, 12)   -> B  Weg: 5 Felder   Restplatz B: 3
Kabel (Elektronik, 3)      -> B  Weg: 5 Felder   Restplatz B: 0
Laptop (Elektronik, 10)    -> C  Weg: 11 Felder  Restplatz C: 20
Teddybär (Spielzeug, 5)    -> nicht einlagerbar (kein Regal dieser Kategorie)
Gesamtstrecke: 54 Felder (hin und zurück)
```

Am Laptop sieht man, wie die Zuweisung arbeitet: Regal B ist näher, aber voll, deshalb wird das weiter entfernte Regal C derselben Kategorie gewählt.

Ein Paket ist nicht einlagerbar, wenn es kein erreichbares Regal seiner Kategorie gibt oder alle Regale dieser Kategorie zu voll sind. In der Ausgabe steht dann auch der Grund.

## Lösungsansatz

### 1. Wegfindung mit Breitensuche (BFS)

Vom Eingang aus wird das Lager mit einer Breitensuche durchlaufen. Dabei werden zuerst alle Felder mit Abstand 1 besucht, dann alle mit Abstand 2 usw. Da jeder Schritt gleich viel kostet, findet die Breitensuche so automatisch den kürzesten Weg zu jedem erreichbaren Feld.

- **Warum BFS?** Sie ist einfach umzusetzen und liefert bei gleichen Schrittkosten garantiert den kürzesten Weg. Eine Tiefensuche (DFS) würde zwar einen Weg finden, aber nicht unbedingt den kürzesten.
- **Laufzeit:** Jedes Feld wird höchstens einmal besucht. Die Laufzeit wächst also linear mit der Größe des Lagers (Breite × Höhe).
- **Benötigte Datenstruktur:** eine selbst implementierte Warteschlange (Queue)

Die BFS wird nur einmal vom Eingang aus ausgeführt, da der Roboter für jedes Paket wieder am Eingang beginnt.

### 2. Regalzuweisung (Greedy-Strategie)

Die Pakete werden der Reihe nach bearbeitet. Für jedes Paket werden nur die Regale betrachtet, die

1. dieselbe Kategorie wie das Paket haben,
2. vom Eingang aus erreichbar sind und
3. noch genug freien Platz haben.

Von diesen Regalen wird das nächstgelegene gewählt. Danach wird der freie Platz des Regals verringert. Gibt es kein solches Regal, wird das Paket als nicht einlagerbar markiert.

Diese Vorgehensweise nennt man **Greedy** („gierig“): Für jedes Paket wird sofort die im Moment beste Wahl getroffen, ohne auf spätere Pakete Rücksicht zu nehmen.

- **Warum feste Kategorien?** Gleiche Waren liegen immer an derselben Stelle. Das entspricht realen Lagern und macht das spätere Wiederfinden einfacher.
- **Warum Greedy?** Die Strategie ist schnell und leicht nachvollziehbar.
- **Grenzen:** Ist ein Regal einer Kategorie voll, wird nicht auf ein Regal einer anderen Kategorie ausgewichen, auch wenn dort Platz wäre. Außerdem findet die Greedy-Strategie nicht in jedem Fall die beste Verteilung innerhalb einer Kategorie.

### Ablauf

```mermaid
flowchart TD
    A[Start] --> B[Lagerplan einlesen]
    B --> C[Regale und Pakete einlesen]
    C --> D{Eingabe gültig?}
    D -- nein --> E[Fehlermeldung ausgeben]
    D -- ja --> F[Eingang @ und Regale im Lager finden]
    F --> F2{Eingang gefunden?}
    F2 -- nein --> E
    F2 -- ja --> G[BFS vom Eingang: Abstände zu allen Regalen]
    G --> H[Nächstes Paket nehmen]
    H --> I{Erreichbares Regal mit gleicher Kategorie und genug Platz?}
    I -- ja --> J[Nächstgelegenes davon wählen, Platz verringern]
    I -- nein --> K[Paket als nicht einlagerbar markieren]
    J --> L{Weitere Pakete?}
    K --> L
    L -- ja --> H
    L -- nein --> M[Ergebnis in Datei schreiben]
    M --> N[Ende]
```

## Geplante Datenstrukturen

| Datenstruktur | Zweck | Begründung |
|---|---|---|
| 2D-`char`-Array | Lagerplan | Das Lager ist ein Raster, Zeile und Spalte entsprechen direkt den Array-Indizes. |
| 2D-`int`-Array | Abstand jedes Feldes vom Eingang | Wird bei der BFS befüllt, `-1` bedeutet „noch nicht besucht“. |
| `struct Regal` | Buchstabe, Kategorie, Position, Kapazität, freier Platz, Abstand zum Eingang | Fasst alle Daten eines Regals zusammen. |
| `struct Paket` | Bezeichnung, Kategorie, Größe, zugewiesenes Regal | Fasst alle Daten eines Pakets zusammen. |
| Queue (Array mit Anfangs- und Endindex) | Warteschlange für die BFS | Die BFS muss Felder in der Reihenfolge abarbeiten, in der sie entdeckt wurden. |

Für den Vergleich der Kategorien wird eine eigene Funktion zum Vergleichen zweier Texte geschrieben.

## Geplantes Vorgehen

1. Lager fest im Programm hinterlegen und ausgeben
2. Eingang und Regale im Lager finden
3. Queue implementieren und testen
4. Breitensuche umsetzen
5. Lagerplan aus Datei einlesen
6. Regale und Pakete inklusive Kategorie aus der CSV-Datei einlesen
7. Pakete den Regalen zuweisen (mit Kategorieprüfung)
8. Ergebnis in Datei schreiben
9. Fehlerfälle behandeln und mit verschiedenen Testdateien prüfen

## Projektstruktur

```
├── src/        C-Quellcode
├── daten/      Lagerpläne und Auftragsdateien zum Testen
├── docs/       Lerntagebuch und Fahrplan
├── .gitignore
└── README.md
```

## Abgrenzung

Bewusst nicht Teil des Projekts:

- mehrere Roboter gleichzeitig
- grafische Darstellung oder Animation
- Ausweichen in Regale einer anderen Kategorie


## Mögliche Erweiterungen

- Pakete vor der Zuweisung nach Größe sortieren und die Ergebnisse vergleichen
- Ausweichregal für Pakete, deren Kategorie voll ist
- Zufallsgenerator für Lagerpläne

## Dokumentation

- [Lerntagebuch](docs/lerntagebuch.md)
- [Fahrplan](docs/fahrplan.md)
