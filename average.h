#ifndef AVERAGE_H
#define AVERAGE_H

#include "puck.h"

typedef struct {
    int total;
    int window_size;
    int episodes;
    long step;
    int eat;
    int dead;
} Average;


Average init_average(int taille);
void average_add(Average* a, const Puck* p);

#endif
