#ifndef PUCK_H
#define PUCK_H

#include <stdlib.h>
#include "world.h"

typedef struct {
    int posX;
    int posY;
    int pas;
    int score;
    int mort;
    int fini; // cad puck vient de mangé, donc on a fini la simulation
} Puck;

typedef enum {
    HAUT,
    BAS,
    GAUCHE,
    DROITE,
    NB_MOVE
} Move;

Puck puck_spawn(World* w);
int puck_step_reward(World* w, int posY, int posX);
int puck_want_move(World* w, Puck* p, Move m);

#endif
