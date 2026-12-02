#include "brain.h"
#include "puck.h"
#include <stdlib.h>
#include <time.h>

Brain init_brain(void) {
    Brain b = {0};
    return b;
}

double best_note(Brain* b, int posX, int posY) {
    double note_possible[NB_MOVE] = { b->table[posY][posX][HAUT], b->table[posY][posX][BAS], b->table[posY][posX][GAUCHE], b->table[posY][posX][DROITE] };
    double note_max = note_possible[0];

    for (int i = 1; i < NB_MOVE; i++) {
        if (note_possible[i] > note_max) {
            note_max = note_possible[i];
        }
    }

    return note_max;
}

Move best_move(Brain* b, Puck* p) {
    double note_possible[NB_MOVE] = { b->table[p->posY][p->posX][HAUT], b->table[p->posY][p->posX][BAS], b->table[p->posY][p->posX][GAUCHE], b->table[p->posY][p->posX][DROITE] };
    Move move_possible[NB_MOVE];

    int index=0;
    double note_max = best_note(b, p->posX, p->posY);
    for (int i = 0; i < NB_MOVE; i++) {
        if (note_possible[i] == note_max) {
            move_possible[index++] = i;
        }
    }

    return move_possible[rand() % index];
}
