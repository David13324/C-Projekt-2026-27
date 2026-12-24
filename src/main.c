
#include <stdio.h>
#include "text.h"
#include "lager.h"
#include "queue.h"
#include "bfs.h"
#include "auftraege.h"
#include "zuweisung.h"



int main(){


//Lagergrafik

char matrix[zeilen][spalten];
if(lager_einlesen(matrix, "../daten/lager.txt") == 0){
    return 1;
}
print_lager(matrix);

//Ausgabe Startpunkt des Lagers finden

int zeile = 0;
int spalte = 0;

finde_start_lager(matrix, &zeile, &spalte);

printf("Zeile %d, Spalte %d\n", zeile, spalte);


// Ausgabe Position der Regale finden

struct Regale regale[MAX_REGALE];
int i = 0;

int anzahl_regale = finde_regale_lager(matrix, regale);

while(i < anzahl_regale){
    printf("Regal: %c Zeile: %d Spalte: %d\n", regale[i].buchstabe, regale[i].zeile, regale[i].spalte);
    i = i + 1;
}

//Breitensuche erstellen und mit printf ausgeben

int breitensuche[zeilen][spalten];

bfs(matrix,breitensuche, zeile, spalte);

ausgabe_bfs(breitensuche);


//Aufträge einlesen

struct Pakete p[MAX_PAKETE];
int anzahl_pakete = auftraege_einlesen("../daten/auftraege.csv", regale,anzahl_regale, p);

int l = 0;

while(l < anzahl_regale){
    regale[l].abstand = breitensuche[regale[l].zeile][regale[l].spalte];
    l = l + 1;
}

greedy_algorithmus(p, regale, anzahl_pakete,anzahl_regale);


ergebniss_schreiben("../ergebnis.txt", p, anzahl_pakete, regale, anzahl_regale);


return 0;
}


