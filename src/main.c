
#include <stdio.h>
#include "text.h"
#include "lager.h"
#include "queue.h"
#include "bfs.h"
#include "auftraege.h"
#include "zuweisung.h"



int main(){

//Queue erstellen

struct Queue first_queue;
queue_init(&first_queue);

queue_einfügen(&first_queue, 1,2);
queue_einfügen(&first_queue, 3,4);
queue_einfügen(&first_queue, 5,6);

int z;
int s;
while(!queue_leer(&first_queue)){
    queue_herausnehmen(&first_queue, &z, &s);
    printf("Zeile %d, Spalte %d\n", z, s);
}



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


//Funktion 2 Texte vergleichen Aufruf Main

char test[] = "Buch";
char test2[] = "Buecher";

int outcome = vergleiche_texte(test, test2);
printf("Der Test vergleich hat ergeben: %d\n", outcome);




//Aufträge einlesen


struct Pakete p[MAX_PAKETE];
int anzahl_pakete = auftraege_einlesen("../daten/auftraege.csv", regale,anzahl_regale, p);

int l = 0;

while(l < anzahl_regale){
    regale[l].abstand = breitensuche[regale[l].zeile][regale[l].spalte];
    l = l + 1;
}


greedy_algorithmus(p, regale, anzahl_pakete,anzahl_regale);


int o = 0;

while(o < anzahl_regale){
    printf("Regal %c: %s, Kapazitaet %d, frei %d\n", regale[o].buchstabe, regale[o].kategorie, regale[o].kapazität, regale[o].frei);
    o = o + 1;
}

int k = 0;
while(k < anzahl_pakete){
    printf("Name %s, Kategorie %s, Regal %c, Groesse %d\n", p[k].name, p[k].kategorie, p[k].regal, p[k].groesse);
    k = k + 1;
}

ergebniss_schreiben("../ergebnis.txt", p, anzahl_pakete, regale, anzahl_regale);





return 0;
}


