
#include <stdio.h>

#define zeilen 13
#define spalten 20
#define MAX_REGALE 26
#define MAX_QUEUE (zeilen * spalten)
#define MAX_PAKETE 50

//struct Regale
struct Regale{
    char buchstabe;
    int zeile;
    int spalte;
    char kategorie[20];
    int kapazität;
    int frei;
    int abstand;
};

//struct Pakete

struct Pakete{
    char name[30];
    char kategorie[20];
    char regal;
    int groesse;
};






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

//Funktion und Struct für die Queue

struct Queue{
    int ende;
    int start;
    int queue[100];
    int q_zeile[MAX_QUEUE];
    int q_spalte[MAX_QUEUE];
};
void queue_init(struct Queue *q){
    q->start = 0;
    q->ende = 0;
}
int queue_leer(struct Queue *q){
    if(q->start == q->ende){
        return 1;
    }else{
        return 0;
    }
}

int queue_einfügen(struct Queue *q, int zeile, int spalte){

 if(q->ende >= MAX_QUEUE){
    return 0;
 }
    q->q_zeile[q->ende] = zeile;
    q->q_spalte[q->ende] = spalte;
    q->ende = q->ende + 1;
  
  return 1;
}

int queue_herausnehmen(struct Queue *q, int *zeile, int *spalte){
    *zeile = q->q_zeile[q->start];
    *spalte = q->q_spalte[q->start];
    q->start = q->start + 1;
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

//Funktion um Text in ein Struct zu kopieren

     void text_kopieren(char ziel[], char quelle[]){
        int i = 0;

        while(quelle[i] != '\0'){
             ziel[i] = quelle[i];
             i = i + 1;
        }
        ziel[i] = '\0';
     }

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
    fprintf(datei, "Regal %c: %s, Kapazität %d, frei %d\n", regale[i].buchstabe, regale[i].kategorie, regale[i].kapazität, regale[i].frei);
    i = i + 1;
}

fprintf(datei, "\nPakete:\n\n");

int k = 0;
while(k < anzahl_pakete){
    if(pakete[k].regal != '-'){
    fprintf(datei,"Name %s, Kategorie %s, Regal %c, Größe %d\n", pakete[k].name, pakete[k].kategorie, pakete[k].regal, pakete[k].groesse);
     }else{
        fprintf(datei, "\nName: %s, Kategorie %s, nicht einlagerbar.(kein passendes Regal!)\n", pakete[k].name, pakete[k].kategorie);
     }
    k = k + 1;
}


 fclose(datei);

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
    printf("Regal %c: %s, Kapazität %d, frei %d\n", regale[o].buchstabe, regale[o].kategorie, regale[o].kapazität, regale[o].frei);
    o = o + 1;
}

int k = 0;
while(k < anzahl_pakete){
    printf("Name %s, Kategorie %s, Regal %c, Größe %d\n", p[k].name, p[k].kategorie, p[k].regal, p[k].groesse);
    k = k + 1;
}

ergebniss_schreiben("../ergebnis.txt", p, anzahl_pakete, regale, anzahl_regale);





return 0;
}


