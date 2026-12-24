# Lagerroboter

C-Projekt 2026/27 – 1. Semester, Fachhochschule Dornbirn

## Worum geht es?

In meinem Projekt sortiert ein Roboter Pakete in die Regale eines Lagers. Jedes Regal hat eine feste Kategorie (z. B. Elektronik) und nur begrenzt Platz. Der Roboter startet immer am Eingang und soll jedes Paket in das **nächste** Regal mit der richtigen Kategorie bringen, das noch genug Platz hat.

Dafür habe ich zwei Algorithmen kombiniert:

- **Breitensuche (BFS):** berechnet den kürzesten Weg vom Eingang zu jedem Regal
- **Greedy-Zuweisung:** gibt jedem Paket das nächste passende Regal

## Rahmenbedingungen

- nur `stdio.h`, alles andere (Queue, Text vergleichen, Text in Zahl umwandeln) habe ich selbst geschrieben
- Arrays mit fester Größe statt dynamischem Speicher (Lager max. 13 Zeilen × 19 Spalten)
- Ein- und Ausgabe über Textdateien

## Programm starten

Im Terminal:

```
cd src
gcc *.c -o main
.\main.exe
```

Das Programm liest die Dateien aus `daten/` und schreibt das Ergebnis in `ergebnis.txt` im Hauptordner.

## Eingabe

### Lager (`daten/lager.txt`)

| Zeichen | Bedeutung |
|---|---|
| `#` | Wand |
| `.` | Gang |
| `@` | Eingang, hier startet der Roboter |
| `A`–`Z` | Regal |

```
###################
#....D............#
#.................#
#.................#
#.................#
#...............C.#
#.................#
#.................#
#.................#
#..A..............#
#..........B......@
#.................#
###################
```

Der Roboter kann zu einem Regal hinfahren, aber nicht durch ein Regal durch.

### Aufträge (`daten/auftraege.csv`)

Jede Zeile ist entweder ein Regal oder ein Paket, getrennt mit `;`:

```
REGAL;A;Buecher;20
REGAL;B;Elektronik;15
REGAL;C;Werkzeug;25
REGAL;D;Elektronik;30
PAKET;Roman;Buecher;8
PAKET;Monitor;Elektronik;12
PAKET;Kabel;Elektronik;3
PAKET;Laptop;Elektronik;10
PAKET;Hammer;Werkzeug;5
PAKET;Teddybaer;Spielzeug;4
```

## Ausgabe (`ergebnis.txt`)

```
Ergebnis Lagerroboter

Regale:
Regal D: Elektronik, Kapazitaet 30, frei 20, Abstand 22
Regal C: Werkzeug, Kapazitaet 25, frei 20, Abstand 7
Regal A: Buecher, Kapazitaet 20, frei 12, Abstand 16
Regal B: Elektronik, Kapazitaet 15, frei 0, Abstand 7

Pakete:
Name Roman, Kategorie Buecher, Regal A, Groesse 8
Name Monitor, Kategorie Elektronik, Regal B, Groesse 12
Name Kabel, Kategorie Elektronik, Regal B, Groesse 3
Name Laptop, Kategorie Elektronik, Regal D, Groesse 10
Name Hammer, Kategorie Werkzeug, Regal C, Groesse 5
Name Teddybaer, Kategorie Spielzeug, nicht einlagerbar (kein passendes Regal)
```

Am Laptop sieht man gut, wie die Zuweisung funktioniert: B ist näher als D, aber nach Monitor und Kabel schon voll. Deshalb kommt der Laptop nach D.

## Wie das Programm funktioniert

### Breitensuche

Die BFS startet beim Eingang und schaut sich zuerst alle Felder mit Abstand 1 an, dann alle mit Abstand 2 usw. Dafür habe ich eine eigene Queue gebaut. Weil jeder Schritt gleich viel kostet, ist der erste Weg, den die BFS zu einem Feld findet, automatisch der kürzeste. Am Anfang steht in jedem Feld `-1` (noch nicht besucht). Regale bekommen einen Abstand, werden aber nicht in die Queue gelegt, weil man nicht durch sie durchfahren kann. Steht bei einem Regal am Ende noch `-1`, ist es nicht erreichbar.

Ich muss die BFS nur einmal laufen lassen, weil der Roboter für jedes Paket wieder beim Eingang anfängt.

### Greedy-Zuweisung

Für jedes Paket gehe ich alle Regale durch und merke mir das beste. Ein Regal kommt nur in Frage, wenn

1. die Kategorie gleich ist,
2. genug Platz frei ist,
3. es erreichbar ist (Abstand nicht `-1`) und
4. es näher ist als das bisher beste.

Danach bekommt das Paket den Buchstaben des Regals, und die Größe wird vom freien Platz abgezogen. Wird kein Regal gefunden, ist das Paket nicht einlagerbar.

Greedy ist einfach und schnell, findet aber nicht immer die beste Gesamtlösung, weil jedes Paket sofort das nächste Regal nimmt und nicht an die späteren Pakete denkt.

### Ablauf

```mermaid
flowchart TD
    A[Start] --> B[Lager einlesen]
    B --> C{Datei ok und Eingang gefunden?}
    C -- nein --> X[Fehlermeldung, Ende]
    C -- ja --> D[Regale im Lager finden]
    D --> E[BFS vom Eingang]
    E --> F[Abstand in jedes Regal übernehmen]
    F --> G[Aufträge einlesen]
    G --> H[Greedy: jedem Paket ein Regal zuweisen]
    H --> I[Ergebnis in ergebnis.txt schreiben]
    I --> J[Ende]
```

## Fehlerbehandlung

- Lager- oder Auftragsdatei fehlt → Meldung
- kein Eingang `@` im Lager → Meldung, Programm bricht ab
- kaputte Zeile in der CSV (zu viele oder zu wenige Teile) → Meldung, Zeile wird übersprungen
- Regal im Lager, aber nicht in der CSV → bekommt Kategorie leer und 0 Platz, also nie ein Paket
- Paket passt in kein Regal → „nicht einlagerbar“
- zu viele Regale, Pakete oder Queue-Einträge → Grenzen werden geprüft

Zum Testen gibt es `daten/lager_unerreichbar.txt`. Dort ist Regal B eingemauert, deshalb kommen Monitor, Kabel und Laptop alle nach D.

## Projektstruktur

```
├── src/
│   ├── main.c          Programmablauf
│   ├── lager.c/.h      Lager einlesen und ausgeben, Eingang und Regale finden
│   ├── queue.c/.h      Warteschlange für die BFS
│   ├── bfs.c/.h        Breitensuche
│   ├── text.c/.h       Texte vergleichen, kopieren, Text in Zahl
│   ├── auftraege.c/.h  CSV einlesen
│   └── zuweisung.c/.h  Greedy-Zuweisung, Ergebnis schreiben
├── daten/              Lagerpläne und Aufträge
├── docs/               Lerntagebuch und Fahrplan
├── .gitignore
└── README.md
```

## Dokumentation

- [Lerntagebuch](docs/lerntagebuch.md)
- [Fahrplan](docs/fahrplan.md)
