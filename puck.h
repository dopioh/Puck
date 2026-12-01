#ifndef POC_H
#define POC_H

#include "world.h"

typedef struct {
    int posX;
    int posY;
    int score;
    int mort;
    int fini; // cad puck vient de mangé, donc on a fini la simulation
} Puck;

typedef enum {
    HAUT,
    BAS,
    GAUCHE,
    DROITE
} Move;

int puck_step_reward(World* w, int posY, int posX);
int puck_want_move(World* w, Puck* p, Move m);

#endif
