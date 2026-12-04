
#include <stdio.h>



#define zeilen 13
#define spalten 20
#define MAX_REGALE 26
#define MAX_QUEUE 100


//Funktion und Struct für die Queue

struct Queue{
    int ende;
    int start;
    int queue[100];
};
void queue_init(struct Queue *q){
    (*q).start = 0;
    (*q).ende = 0;
}
int queue_leer(struct Queue *p){
    if((*p).start == (*p).ende){
        return 1;
    }else{
        return 0;
    }
}

int queue_einfügen(struct Queue *p, int wert){

 if((*p).ende >= MAX_QUEUE){
    return 0;
 }
    (*p).queue[(*p).ende] = wert;
    (*p).ende = (*p).ende + 1;
  
  return 1;
}

int queue_herausnehmen(struct Queue *p){
    int temp;
    temp = p->queue[p->start];
    (*p).start = (*p).start + 1;
    return temp;
}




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


//Queue erstellen

struct Queue first_queue;
queue_init(&first_queue);

queue_einfügen(&first_queue, 5);
queue_einfügen(&first_queue, 8);
queue_einfügen(&first_queue, 3);

while(!queue_leer(&first_queue)){
    printf("%d\n", queue_herausnehmen(&first_queue));
}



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