# Lerntagebuch – Lagerroboter

C-Projekt 2026/27 – Algorithmen in C, 1. Semester, Fachhochschule Dornbirn

--------------------------------------------------------------------------------------------------------

## Eintrag 1 – 27.11.2026

### Planung

Lager als Matrix anlegen und mit einer Funktion ausgeben.

### Herausforderungen

- Fehlermeldung bei `int main(){`

### Lösungsansätze

- Zeile neu eingetippt.
- Die Schleife lief bis zur Array-Breite und gab das `'\0'` mit aus. Jetzt läuft sie nur bis `'\0'`.

**Verworfene Ideen:**

- `spalten - 1` als Schleifengrenze: funktioniert nur, wenn alle Zeilen gleich lang sind

### Ergebnisse

- Lager als Matrix mit `#define` für die Größe
- Eingang in der Wand, markiert mit `@`
- Funktion `printlager` gibt das Lager aus

--------------------------------------------------------------------------------------------------------

## Eintrag 2 – 28.11.2026

### Planung

Funktion schreiben, die den Eingang `@` im Lager findet.

### Herausforderungen

- Eine Funktion kann mit `return` nur einen Wert zurückgeben, gebraucht werden aber Zeile und Spalte

### Lösungsansätze

- Zeile und Spalte über zwei Zeiger an `main` zurückgeben
- Fehler: Die Zeiger-Parameter hießen gleich wie die Schleifenzähler `i` und `j`. Umbenannt in `zeile` und `spalte`.

**Verworfene Ideen:**

- `return zeile; return spalte;`: funktioniert nicht, da `return` die Funktion sofort beendet

### Ergebnisse

- Funktion `finde_start_lager` gibt die Position des Eingangs zurück

------------------------------------------------------------------------------------------------------

## Eintrag 3 – 29.11.2026

### Planung

Alle Regale im Lager finden und speichern.

### Herausforderungen

- Mehrere Regale mit Buchstabe, Zeile und Spalte speichern
- Fehler „incompatible pointer type“

### Lösungsansätze

- `struct Regale` und ein Array davon
- Regale werden mit `>= 'A'` und `<= 'Z'` erkannt (ASCII)
- Fehler: `regale` war in `main` noch ein `int`-Array

**Verworfene Ideen:**

- Jedes Zeichen mit allen 26 Buchstaben einzeln vergleichen: zu kompliziert

### Ergebnisse

- Funktion `finde_regale_lager` findet alle Regale

---------------------------------------------------------------------------------------------------

## Eintrag 4 – 04.12.2026

### Planung

Queue für die Breitensuche bauen.

### Herausforderungen

- Ausgabe 0, 1, 2 statt 5, 8, 3

### Lösungsansätze

- Es wurde `start` zurückgegeben statt `queue[start]`

### Ergebnisse

- Queue funktioniert: 5, 8, 3 rein → 5, 8, 3 raus

--------------------------------------------------------------------------------------------------

## Eintrag 5 – 07.12.2026

### Planung

Breitensuche vorbereiten.

### Herausforderungen

- Fehler „undeclared“ beim Aufruf von `bfs`

### Lösungsansätze

- `bfs` erst nach `finde_start_lager` aufrufen

### Ergebnisse

- Abstands-Array: alle `-1`, Eingang `0`
- Queue speichert Zeile und Spalte

-------------------------------------------------------------------------------------------------

## Eintrag 6 – 08.12.2026


### Planung

Gestartet mit dem Code für BFS 

### Herausforderungen

-Die Logik dahinter zu verstehen um umzusetzen.
-Musste mich erst darüber informieren wie der Ablauf und Aufbau erstellt wird.

### Ergebnisse

Das int Array ändert jetzt seine Zahlen auf die jeweiligen Abstände. Also
wie weit es vom eingang entfernt ist.

-----------------------------------------------------------------------------------------------




















