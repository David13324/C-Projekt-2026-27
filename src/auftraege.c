#include "auftraege.h"
#include <stdio.h>
#include "text.h"

//Funktion: Aufträge einlesen

int auftraege_einlesen(char dateiname[], struct Regale r[], int anzahlregale, struct Pakete p[]){
    FILE *datei = fopen(dateiname, "r");
    if(datei == NULL){
        printf("Datei: %s nicht gefunden\n", dateiname);
        return 0;
     }
     char hilfsarray[100];
     char teile[4][30];
     int i = 0;
     int j = 0;
     int nummer = 0;
     int s = 0;

     
    
     while(fgets(hilfsarray, 100, datei) != NULL){
          

        i = 0;
        j = 0;
        nummer = 0;
        int fehler = 0;
          while(hilfsarray[nummer] != '\0' && hilfsarray[nummer] != '\n' && hilfsarray[nummer] != '\r'){
             if(hilfsarray[nummer] == ';'){
                if(i < 3){
                teile[i][j] = '\0';
                i = i + 1;
                j = 0;
                }else{
                    fehler = 1;
                }

            }else{
                teile[i][j] = hilfsarray[nummer];
                j = j + 1;
            }
            
            
        nummer = nummer + 1;
      
     }

        teile[i][j] = '\0';
        if(i != 3){
            fehler = 1;
        }
        if(fehler == 1){
            printf("Ungültige Zeile: %s\n", hilfsarray);
        }else

        if(vergleiche_texte(teile[0], "REGAL") == 1){
            int k = 0;
            while(k < anzahlregale){
                if(r[k].buchstabe == teile[1][0]){
                    text_kopieren(r[k].kategorie, teile[2]);
                    r[k].kapazität = ascii_umwandlung(teile[3]);
                    r[k].frei = r[k].kapazität;

                }
                k = k + 1;
            }
        }else if(vergleiche_texte(teile[0], "PAKET") == 1){
        
            if(s < MAX_PAKETE){
            text_kopieren(p[s].name, teile[1]);
            text_kopieren(p[s].kategorie, teile[2]);
            p[s].groesse = ascii_umwandlung(teile[3]);
            p[s].regal = '-';

            s = s + 1;

              }
            
        }

     }      
     fclose(datei);
           
    return s;
}