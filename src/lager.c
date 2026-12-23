#include <stdio.h>
#include "lager.h"

// Lager einlesen mit Textdatei


int lager_einlesen(char matrix[zeilen][spalten], char dateiname[]){
   
     FILE *datei = fopen(dateiname, "r");
     if(datei == NULL){
        printf("Datei: %s nicht gefunden\n", dateiname);
        return 0;
     }

int i = 0;
int j = 0;
int ist_eingang = 0;

while(i < zeilen){

    j = 0;
    while(j < spalten){
        matrix[i][j] = '#';
        j = j + 1;
    }
    i = i + 1;
}
i = 0;
j = 0;
char array[100];
while(i < zeilen && fgets(array, 100, datei) != NULL){
   
    j = 0;
    while(j < spalten - 1 && array[j] != '\n' && array[j] != '\r' && array[j] != '\0'){
        if(array[j] == '@'){
            ist_eingang = 1;
        }
        matrix[i][j] = array[j];
        j = j + 1;
    }
    matrix[i][j] = '\0';
    i = i + 1;
}
if(ist_eingang == 0){
    printf("Fehler: Eingang @ ist nicht vorhanden\n");
    return 0;
}

fclose(datei);
return 1;

}



//Funktion Lagererstellung
void print_lager(char matrix[zeilen][spalten]){
    int i = 0;
    int j = 0;
    
    while(i < zeilen){

    j = 0;
    
        while(matrix[i][j] != '\0'){
            printf("%c", matrix[i][j]);
             j = j + 1;

    }
    printf("\n");
    i = i + 1;
}

}


//Funktion Startpunkt des Lagers finden
void finde_start_lager(char matrix[zeilen][spalten], int *zeile, int *spalte){
    int i = 0;
    int j = 0;

    while(i < zeilen){

        j = 0;
        while(matrix[i][j] != '\0'){
            if(matrix[i][j] == '@'){
                *zeile = i;
                *spalte = j;  
                return;
            }
            j = j + 1;
        }
        i = i + 1;
    }
    
}


//Regal finden und Position speichern



int finde_regale_lager(char matrix[zeilen][spalten], struct Regale regale[]){
        int i = 0;
        int j = 0;
        int anzahl = 0;

        while(i < zeilen){

            j = 0;
            while(matrix[i][j] != '\0'){
                if(matrix[i][j] <= 'Z' && matrix[i][j] >= 'A' && anzahl < MAX_REGALE){
                regale[anzahl].buchstabe = matrix[i][j];
                regale[anzahl].zeile = i;
                regale[anzahl].spalte = j;
                
                regale[anzahl].kapazität = 0;
                regale[anzahl].kategorie[0] = '\0';
                regale[anzahl].frei = 0;

                anzahl = anzahl + 1;
                }
                j = j + 1;
            }
            i = i + 1;
        }
        return anzahl;
}