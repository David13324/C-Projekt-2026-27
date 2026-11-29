
#include <stdio.h>



#define zeilen 13
#define spalten 20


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

int main(){

//Lagergrafik
char matrix[zeilen][spalten] = {
    "###################",
    "#...R3............#",
    "#.................#",
    "#.................#",
    "#.................#",
    "#..............R4.#",
    "#.................#",
    "#.................#",
    "#.................#",
    "#.R2..............#",
    "#.........R1......@",
    "#.................#",
    "###################",
 };   
print_lager(matrix);
//______________________________________

//Ausgabe Startpunkt des Lagers finden

int zeile = 0;
int spalte = 0;

finde_start_lager(matrix, &zeile, &spalte);

printf("Zeile %d, Spalte %d", zeile, spalte);




















return 0;
}