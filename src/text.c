#include "text.h"


//Funktion um Text in ein Struct zu kopieren


void text_kopieren(char ziel[], char quelle[]){
        int i = 0;

        while(quelle[i] != '\0'){
             ziel[i] = quelle[i];
             i = i + 1;
        }
        ziel[i] = '\0';
     }


//Funktion um ASCII Werte in einer Datei umzuwandeln in Dezimalzahlen zum weiterrechnen


int ascii_umwandlung(char ascii[]){
int i = 0;
int dezimal = 0;
while(ascii[i] != '\0'){
    dezimal = dezimal * 10 + (ascii[i] - '0');
    i++;
 }
 return dezimal;
}

//Funktion 2 Texte vergleichen um zu schauen ob Regal und Paket die selbe Kategorie hat


int vergleiche_texte(char a[], char b[]){
    int i = 0;

    while(a[i] != '\0' && b[i] != '\0'){
        if(a[i] != b[i]){
            return 0;
        }
        i = i + 1;
    }
    if(a[i] == '\0' && b[i] == '\0'){
        return 1;
    }
    return 0;
}
