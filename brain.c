#include "brain.h"
#include "puck.h"
#include <stdlib.h>
#include <time.h>

Brain init_brain(void) {
    Brain b = {0};
    return b;
}

Move best_move(Brain* b, Puck* p) {
    double value_list[NB_MOVE] = { b->table[p->posY][p->posX][HAUT], b->table[p->posY][p->posX][BAS], b->table[p->posY][p->posX][GAUCHE], b->table[p->posY][p->posX][DROITE] };
    Move possibe_move[NB_MOVE] = {0};

    double value_max = value_list[0];
    for (int i = 1; i < NB_MOVE; i++) {
        if (value_list[i] > value_max) {
            value_max = value_list[i];
        }
    }

    int index=0;
    for (int i = 0; i < NB_MOVE; i++) {
        if (value_list[i] == value_max) {
            possibe_move[index++] = i;
        }
    }

    return possibe_move[rand() % index];
}
