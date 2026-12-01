#ifndef POC_H
#define POC_H

#include "world.h"

typedef struct {
    int posX;
    int posY;
    int score;
    int mort;
    int fini; // cad poc vient de mangé, donc on a fini la simulation
} Poc;

typedef enum {
    HAUT,
    BAS,
    GAUCHE,
    DROITE
} Move;

int poc_step_reward(World* w, int posY, int posX);
int poc_want_move(World* w, Poc* p, Move m);

#endif
