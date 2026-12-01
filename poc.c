#include "poc.h"
#include "world.h"
#include <_stdlib.h>

int poc_step_reward(World* w, int posY, int posX) {
    switch (w->grid[posY][posX]) {
        case VOID:
            return -1;
            break;
        case ROCK:
            return -2;
            break;
        case FEED:
            return 5;
            break;
        case TRAP:
            return -5;
    }
}

int poc_want_move(World* w, Poc* p, Move m) {
    int reward = 0;
    int wanted_posX = p->posX;
    int wanted_posY = p->posY;
    TypeCase block;

    switch (m) {
        case HAUT:
            wanted_posY--;
            break;
        case BAS:
            wanted_posY++;
            break;
        case GAUCHE:
            wanted_posX--;
            break;
        case DROITE:
            wanted_posX++;
            break;
    }

    reward = poc_step_reward(w, wanted_posY, wanted_posX);
    block = w->grid[wanted_posY][wanted_posX];

    if (block != ROCK) {
        p->posX = wanted_posX;
        p->posY = wanted_posY;
    }
    if (block == TRAP) {
        p->mort = 1;
    }
    else if (block == FEED) {
        p->fini = 1;
    }
    p->score+=reward;
    return reward;
}
