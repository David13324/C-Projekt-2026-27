#include "bfs.h"
#include <stdio.h>
#include "queue.h"


//Breitensuche Funktion erstellen

void bfs(char matrix[zeilen][spalten], int breitensuche[zeilen][spalten], int eingang_zeile, int eingang_spalte){
    int i = 0;
    int j = 0;
    while(i < zeilen){

        j = 0;
        while(j < spalten){
            breitensuche[i][j] = -1;
            j = j + 1;
        }
        i = i + 1;
    }
    breitensuche[eingang_zeile][eingang_spalte] = 0;

struct Queue p;
queue_init(&p);
queue_einfügen(&p, eingang_zeile, eingang_spalte);

int z;
int s;
while(!queue_leer(&p)){
 queue_herausnehmen(&p, &z, &s);
 if((s - 1) >= 0 && (matrix[z][s-1] == '.' || matrix[z][s-1] >= 'A' && matrix[z][s-1] <= 'Z') && breitensuche[z][s - 1] == -1){                  //links wird überrpüft
    breitensuche[z][s-1] = breitensuche[z][s] + 1;
    if(matrix[z][s-1] == '.'){
        queue_einfügen(&p,z, s-1);
    }
 }

 if((s + 1) < spalten && (matrix[z][s+1] == '.' || matrix[z][s+1] >= 'A' && matrix[z][s+1] <= 'Z') && breitensuche[z][s + 1] == -1){             //rechts wird überrpüft
    breitensuche[z][s + 1] = breitensuche[z][s] + 1;
    if(matrix[z][s+1] == '.'){
        queue_einfügen(&p,z, s + 1);
    }
 }
 
 if((z - 1) >= 0 && (matrix[z - 1][s] == '.' || matrix[z - 1][s] <= 'Z' && matrix[z - 1][s] >= 'A') && breitensuche[z - 1][s] == -1){             //oben wird überrpüft
    breitensuche[z - 1][s] = breitensuche[z][s] + 1;
    if(matrix[z - 1][s] == '.'){
        queue_einfügen(&p,z - 1, s);
    }
 }

 if((z + 1) < zeilen && (matrix[z + 1][s] == '.' || matrix[z + 1][s] <= 'Z' && matrix[z + 1][s] >= 'A') && breitensuche[z + 1][s] == -1){         //unten wird überrpüft
    breitensuche[z + 1][s] = breitensuche[z][s] + 1;
    if(matrix[z + 1][s] == '.'){
        queue_einfügen(&p,z + 1, s);
    }
}

    }
}


//Breitensuche ausgenben

void ausgabe_bfs(int breitensuche[zeilen][spalten]){
int i = 0;
int j = 0;

while(i < zeilen){

    j = 0;
    while(j < spalten){
        printf("%3d", breitensuche[i][j]);
        j = j + 1;
    }
    i = i + 1;
    printf("\n");
}
}