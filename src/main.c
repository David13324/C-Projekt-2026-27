
#include <stdio.h>



#define zeilen 13
#define spalten 20
#define MAX_REGALE 26


//Regal finden und Position speichern

struct Regale{
    char buchstabe;
    int zeile;
    int spalte;
};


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
                regale[anzahl]. spalte = j;
                anzahl = anzahl + 1;
                }
                j = j + 1;
            }
            i = i + 1;
        }
        return anzahl;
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
    "#....D............#",
    "#.................#",
    "#.................#",
    "#.................#",
    "#...............C.#",
    "#.................#",
    "#.................#",
    "#.................#",
    "#..A..............#",
    "#..........B......@",
    "#.................#",
    "###################",
 };   
print_lager(matrix);
//______________________________________

//Ausgabe Startpunkt des Lagers finden

int zeile = 0;
int spalte = 0;

finde_start_lager(matrix, &zeile, &spalte);

printf("Zeile %d, Spalte %d\n", zeile, spalte);


// Ausgabe Position der Regale finden

struct Regale regale[MAX_REGALE];
int i = 0;

int result = finde_regale_lager(matrix, regale);

while(i < result){
    printf("Regal: %c Zeile: %d Spalte: %d\n", regale[i].buchstabe, regale[i].zeile, regale[i].spalte);
    i = i + 1;
}



return 0;
}