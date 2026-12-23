#include "queue.h"

//Funktionen für die Queue 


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

