#include "zuweisung.h"
#include <stdio.h>
#include "zuweisung.h"
#include "text.h"

// Greedy Algroithmus um die Pakete den Regalen zuzuordnen
void greedy_algorithmus(struct Pakete p[], struct Regale r[], int anzahl_pakete, int anzahl_regale){
    int i = 0;
    int regal = -1;
  
    

    while(i < anzahl_pakete){

        regal = - 1;
        int k = 0;
        while(k < anzahl_regale){
            if(vergleiche_texte(p[i].kategorie, r[k].kategorie) && r[k].frei >= p[i].groesse && r[k].abstand != -1 && (regal == -1 || r[k].abstand < r[regal].abstand)){
                regal = k;
                

            }
            k = k + 1;
        }
        if(regal != -1){
            p[i].regal = r[regal].buchstabe;
            r[regal].frei = r[regal].frei - p[i].groesse;
        }
        i = i + 1;
    }

}



// Ausgabe über Datei ergebniss.txt

void ergebniss_schreiben(char dateiname[], struct Pakete pakete[], int anzahl_pakete, struct Regale regale[], int anzahl_regale ){
    FILE *datei = fopen(dateiname, "w");
    if(datei == NULL){
        printf("Dateifehler: Datei %s konnte nicht erstellt werden\n", dateiname);
        return;
    }

fprintf(datei, "Ergebnis Lagerroboter\n\n");
int i = 0;

fprintf(datei, "Regale:\n\n");

while(i < anzahl_regale){
    fprintf(datei, "Regal %c: %s, Kapazitaet %d, frei %d, Abstand %d\n", regale[i].buchstabe, regale[i].kategorie, regale[i].kapazität, regale[i].frei, regale[i].abstand);
    i = i + 1;
}

fprintf(datei, "\nPakete:\n\n");

int k = 0;
while(k < anzahl_pakete){
    if(pakete[k].regal != '-'){
    fprintf(datei,"Name %s, Kategorie %s, Regal %c, Groeße %d\n", pakete[k].name, pakete[k].kategorie, pakete[k].regal, pakete[k].groesse);
     }else{
        fprintf(datei, "Name: %s, Kategorie %s, nicht einlagerbar.(kein passendes Regal!)\n", pakete[k].name, pakete[k].kategorie);
     }
    k = k + 1;
}


 fclose(datei);

}