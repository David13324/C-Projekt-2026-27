Lerntagebuch – Lagerroboter
C-Projekt 2026/27 – Algorithmen in C, 1. Semester, Fachhochschule Dornbirn

----------

Eintrag 1 – 27.11.2026

Planung:
Lager als Matrix anlegen und ausgeben.

Herausforderungen:
- Fehlermeldung bei int main(){

Lösungsansätze:
- Zeile neu eingetippt, dann ging es
- Schleife hat '\0' mit ausgegeben, läuft jetzt nur bis '\0'

Ergebnisse:
- Lager als Matrix, Größe mit #define
- Eingang in der Wand mit @
- printlager gibt das Lager aus

----------

Eintrag 2 – 28.11.2026

Planung:
Eingang @ im Lager finden.

Herausforderungen:
- return gibt nur einen Wert zurück, ich brauch aber Zeile und Spalte

Lösungsansätze:
- Zeile und Spalte über zwei Zeiger zurückgeben
- Fehler: Zeiger hießen gleich wie i und j, umbenannt in zeile und spalte

Verworfene Ideen:
- return zeile; return spalte; geht nicht, Funktion hört beim ersten return auf

Ergebnisse:
- finde_start_lager findet den Eingang

----------

Eintrag 3 – 29.11.2026

Planung:
Alle Regale finden und speichern.

Herausforderungen:
- Buchstabe, Zeile und Spalte für mehrere Regale speichern
- Fehler „incompatible pointer type“

Lösungsansätze:
- struct Regale und Array davon
- Regale erkennen mit >= 'A' und <= 'Z' (ASCII)

Verworfene Ideen:
- Mit allen 26 Buchstaben einzeln vergleichen: zu umständlich

Ergebnisse:
- finde_regale_lager findet alle Regale

----------

Eintrag 4 – 04.12.2026

Planung:
Queue für die Breitensuche bauen.

Lösungsansätze:
- Hab start zurückgegeben statt queue[start]

Ergebnisse:
- Queue funktioniert: getestet mit 3 zufälligen Werten

----------

Eintrag 5 – 07.12.2026

Planung:
Breitensuche vorbereiten.

Lösungsansätze:
- bfs erst nach finde_start_lager aufrufen

Ergebnisse:
- Abstands-Array: überall -1, Eingang 0
- Queue speichert Zeile und Spalte

----------

Eintrag 6 – 08.12.2026

Planung:
Mit dem Code für BFS angefangen.

Herausforderungen:
- Logik dahinter verstehen
- Erst nachlesen, wie BFS abläuft

Ergebnisse:
- Array zeigt jetzt bei jedem Feld den Abstand zum Eingang

----------

Eintrag 7 – 12.12.2026

Planung:
-Lager aus einer Text-Datei einlesen.

Herausforderungen:
-Für den Code zum Einlesen des Lagers brauchte ich Hilfe von der KI, da ich keinen Ansatz hatte, wie ich starten soll.

Ergebnisse:
-Code getestet und liest das lager von der Datei ein und startet im Terminal

---------

Eintrag 8 - 13.12.2026

Planung:
Ascii Code in Ziffern umwandeln sodass mit ihnen weiter gearbeitet werden kann

Herausforderungen:
Ohne Probleme

Ergebnis:
Funktion funktioniert beim Testen wie erwartet.

--------

Eintrag 9 – 14.12.2026

Planung:
Zwei Texte vergleichen.

Herausforderungen:
- Strings kann man nicht mit "==" vergleichen

Ergebnisse:
- vergleiche_texte gibt 1 zurück wenn gleich, sonst 0

----------

Eintrag 10 – 18.12.2026

Planung:
Auftragsdatei anlegen und Zeilen an den ; zerlegen.

Herausforderungen:
- Zähler in der Schleife verwechselt

Ergebnisse:
- auftraege.csv mit Regalen und Paketen
- Jede Zeile wird in 4 Teile zerlegt

----------

Eintrag 11 – 19.12.2026

Planung:
Kategorie und Kapazität aus der CSV in die Regale eintragen.

Herausforderungen:
- text_kopieren stand unter der Funktion, die sie aufruft

Ergebnisse:
- text_kopieren kopiert Text Buchstabe für Buchstabe
- Alle Regale haben Kategorie, Kapazität und freien Platz
----------

Eintrag 12 – 20.12.2026

Planung:
Pakete aus der CSV einlesen und Pakete den Regalen zuweisen.

Herausforderungen:
- Zähler s wurde bei jedem Paket auf 0 gesetzt
- name war im Struct kein Array, regal schon

Ergebnisse:
- Alle 6 Pakete werden richtig eingelesen
- Funktion greedy_algorithmus gibt jedem Paket das nächste passende Regal
----------

Eintrag 13 – 21.12.2026

Planung:
Ergebnis der Zuweisung in eine Datei ergebnis.txt schreiben.

Herausforderungen:

- Pakete ohne Regal wurden nicht in die Datei geschrieben

Ergebnisse:

- ergebnis.txt enthält alle Regale und Pakete, auch nicht einlagerbare

