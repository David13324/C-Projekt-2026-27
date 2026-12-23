#ifndef LAGER_H
#define LAGER_H

#define zeilen 13
#define spalten 20
#define MAX_REGALE 26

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

int lager_einlesen(char matrix[zeilen][spalten], char dateiname[]);
void print_lager(char matrix[zeilen][spalten]);
void finde_start_lager(char[zeilen][spalten], int *zeile, int *spalte);
int finde_regale_lager(char matrix[zeilen][spalten], struct Regale regale[]);

#endif