#ifndef BRAIN_H
#define BRAIN_H
#include "world.h"
#include "puck.h"


typedef struct {
    double table[WORLD_Y_MAX][WORLD_X_MAX][NB_MOVE];
} Brain;

Brain init_brain(void);
Move best_move(Brain* b, Puck* p);
void learning(Brain* b, Puck* p, int oldposY, int oldposX, Move m, int reward, int newposY, int newposX);

#endif
