
#include <stdio.h>



#define zeilen 13
#define spalten 20
#define MAX_REGALE 26
#define MAX_QUEUE (zeilen * spalten)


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


//Funktion und Struct für die Queue

struct Queue{
    int ende;
    int start;
    int queue[100];
    int q_zeile[MAX_QUEUE];
    int q_spalte[MAX_QUEUE];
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

int queue_einfügen(struct Queue *p, int zeile, int spalte){

 if((*p).ende >= MAX_QUEUE){
    return 0;
 }
    (*p).q_zeile[(*p).ende] = zeile;
    (*p).q_spalte[(*p).ende] = spalte;
    (*p).ende = (*p).ende + 1;
  
  return 1;
}

int queue_herausnehmen(struct Queue *p, int *zeile, int *spalte){
    *zeile = (*p).q_zeile[(*p).start];
    *spalte = (*p).q_spalte[(*p).start];
    (*p).start = (*p).start + 1;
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
 if((s - 1) >= 0 && (matrix[z][s-1] == '.' || matrix[z][s-1] >= 'A' && matrix[z][s-1] <= 'Z') && breitensuche[z][s - 1] == -1){              //links wird überrpüft
    breitensuche[z][s-1] = breitensuche[z][s] + 1;
    if(matrix[z][s-1] == '.'){
        queue_einfügen(&p,z, s-1);
    }
 }

 if((s + 1) < spalten && (matrix[z][s+1] == '.' || matrix[z][s+1] >= 'A' && matrix[z][s+1] <= 'Z') && breitensuche[z][s + 1] == -1){         //rechts wird überrpüft
    breitensuche[z][s + 1] = breitensuche[z][s] + 1;
    if(matrix[z][s+1] == '.'){
        queue_einfügen(&p,z, s + 1);
    }
 }
 
 if((z - 1) >= 0 && (matrix[z - 1][s] == '.' || matrix[z - 1][s] <= 'Z' && matrix[z - 1][s] >= 'A') && breitensuche[z - 1][s] == -1){           //oben wird überrpüft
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

// Lager einlesen mit Textdatei


int lager_einlesen(char matrix[zeilen][spalten], char dateiname[]){
   
     FILE *datei = fopen(dateiname, "r");
     if(datei == NULL){
        printf("Datei: %s nicht gefunden\n", dateiname);
        return 0;
     }

int i = 0;
int j = 0;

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
        matrix[i][j] = array[j];
        j = j + 1;
    }
    matrix[i][j] = '\0';
    i = i + 1;
}

fclose(datei);
return 1;

}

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

int result = finde_regale_lager(matrix, regale);

while(i < result){
    printf("Regal: %c Zeile: %d Spalte: %d\n", regale[i].buchstabe, regale[i].zeile, regale[i].spalte);
    i = i + 1;
}

//Breitensuche erstellen und mit printf ausgeben

int breitensuche[zeilen][spalten];

bfs(matrix,breitensuche, zeile, spalte);

ausgabe_bfs(breitensuche);



return 0;
}


