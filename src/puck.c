#include "puck.h"
#include "world.h"

Puck puck_spawn(World* w) {
    int puck_posX = 0;
    int puck_posY = 0;
    while (w->grid[puck_posY][puck_posX] != VOID) {
        puck_posX = rand() % (WORLD_X_MAX - 2) + 1;
        puck_posY = rand() % (WORLD_Y_MAX - 2) + 1;
    }

    Puck p = { puck_posX, puck_posY, 0, 0, 0, 0};
    return p;
}

int puck_step_reward(World* w, int posY, int posX) {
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

int puck_want_move(World* w, Puck* p, Move m) {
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
        default:
            break;
    }

    reward = puck_step_reward(w, wanted_posY, wanted_posX);
    block = w->grid[wanted_posY][wanted_posX];

    if (block != ROCK) {
        p->posX = wanted_posX;
        p->posY = wanted_posY;
    }
    if (block == TRAP) {
        p->dead = 1;
    }
    else if (block == FEED) {
        p->has_eaten = 1;
    }
    p->score+=reward;
    p->step++;
    return reward;
}
