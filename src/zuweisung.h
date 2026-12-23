#ifndef ZUWEISUNG_H
#define ZUWEISUNG_H

#include "lager.h"
#include "auftraege.h"

void greedy_algorithmus(struct Pakete p[], struct Regale r[], int anzahl_pakete, int anzahl_regale);
void ergebniss_schreiben(char dateiname[], struct Pakete pakete[], int anzahl_pakete, struct Regale regale[], int anzahl_regale );

#endif

