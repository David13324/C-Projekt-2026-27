#ifndef BFS_H
#define BFS_H
#include "lager.h"

void bfs(char matrix[zeilen][spalten], int breitensuche[zeilen][spalten], int eingang_zeile, int eingang_spalte);
void ausgabe_bfs(int breitensuche[zeilen][spalten]);

#endif