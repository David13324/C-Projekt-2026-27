#ifndef QUEUE_H
#define QUEUE_H
#include "lager.h"


#define MAX_QUEUE (zeilen * spalten)

struct Queue{
    int ende;
    int start;
    int queue[100];
    int q_zeile[MAX_QUEUE];
    int q_spalte[MAX_QUEUE];
};

void queue_init(struct Queue *q);
int queue_leer(struct Queue *q);
int queue_einfügen(struct Queue *q, int zeile, int spalte);
int queue_herausnehmen(struct Queue *q, int *zeile, int *spalte);

#endif