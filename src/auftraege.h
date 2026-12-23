#ifndef AUFTRAEGE_H
#define AUFTRAEGE_H


#define MAX_PAKETE 50
#include "lager.h"

//struct Pakete

struct Pakete{
    char name[30];
    char kategorie[20];
    char regal;
    int groesse;
};

int auftraege_einlesen(char dateiname[], struct Regale r[], int anzahlregale, struct Pakete p[]);

#endif

