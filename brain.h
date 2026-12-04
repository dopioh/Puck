#ifndef BRAIN_H
#define BRAIN_H
#include "world.h"
#include "puck.h"

typedef struct {
    double book[WORLD_Y_MAX][WORLD_X_MAX][NB_MOVE];
} Brain;

Brain init_brain(void);
double best_note(const Brain* b, int posY, int posX);
int best_moves(const Brain* b, int posY, int posX, Move ties[NB_MOVE]);
Move best_move(Brain* b, Puck* p, int random_exploration);
void learning(Brain* b, Puck* p, int oldposY, int oldposX, Move m, int reward, int newposY, int newposX);

#endif
