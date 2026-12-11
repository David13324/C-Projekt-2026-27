# Lerntagebuch – Lagerroboter

C-Projekt 2026/27 – Algorithmen in C, 1. Semester, Fachhochschule Dornbirn

--------------------------------------------------------------------------------------------------------

## Eintrag 1 – 27.11.2026

### Planung

Lager als Matrix anlegen und ausgeben.

### Herausforderungen

- Fehlermeldung bei int main(){

### Lösungsansätze

- Zeile neu eingetippt, dann ging es
- Schleife hat '\0' mit ausgegeben, läuft jetzt nur bis '\0'

**Verworfene Ideen:**

- spalten - 1 als Grenze: geht nur bei gleich langen Zeilen

### Ergebnisse

- Lager als Matrix, Größe mit #define
- Eingang in der Wand mit @
- printlager gibt das Lager aus

--------------------------------------------------------------------------------------------------------

## Eintrag 2 – 28.11.2026

### Planung

Eingang @ im Lager finden.

### Herausforderungen

- return gibt nur einen Wert zurück, ich brauch aber Zeile und Spalte

### Lösungsansätze

- Zeile und Spalte über zwei Zeiger zurückgeben
- Fehler: Zeiger hießen gleich wie i und j, umbenannt in zeile und spalte

**Verworfene Ideen:**

- return zeile; return spalte; geht nicht, Funktion hört beim ersten return auf

### Ergebnisse

- finde_start_lager findet den Eingang

------------------------------------------------------------------------------------------------------

## Eintrag 3 – 29.11.2026

### Planung

Alle Regale finden und speichern.

### Herausforderungen

- Buchstabe, Zeile und Spalte für mehrere Regale speichern
- Fehler „incompatible pointer type“

### Lösungsansätze

- struct Regale und Array davon
- Regale erkennen mit >= 'A' und <= 'Z' (ASCII)
- Fehler: regale war in main noch ein int-Array

**Verworfene Ideen:**

- Mit allen 26 Buchstaben einzeln vergleichen: zu umständlich

### Ergebnisse

- finde_regale_lager findet alle Regale

---------------------------------------------------------------------------------------------------

## Eintrag 4 – 04.12.2026

### Planung

Queue für die Breitensuche bauen.

### Herausforderungen

- 5, 8, 3 rein, aber 0, 1, 2 raus

### Lösungsansätze

- Hab start zurückgegeben statt queue[start]

### Ergebnisse

- Queue geht: 5, 8, 3 rein und raus

--------------------------------------------------------------------------------------------------

## Eintrag 5 – 07.12.2026

### Planung

Breitensuche vorbereiten.

### Herausforderungen

- Fehler „undeclared“ bei bfs

### Lösungsansätze

- bfs erst nach finde_start_lager aufrufen

### Ergebnisse

- Abstands-Array: überall -1, Eingang 0
- Queue speichert Zeile und Spalte

-------------------------------------------------------------------------------------------------

## Eintrag 6 – 08.12.2026

### Planung

Mit dem Code für BFS angefangen.

### Herausforderungen

- Logik dahinter verstehen
- Erst nachlesen, wie BFS abläuft

### Ergebnisse

- Array zeigt jetzt bei jedem Feld den Abstand zum Eingang

-----------------------------------------------------------------------------------------------
