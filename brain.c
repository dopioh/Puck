#include "brain.h"
#include "puck.h"
#include <stdlib.h>
#include <time.h>

#define GAMMA 0.9
#define ALPHA 0.5
#define EPSILON 0.1

Brain init_brain(void) {
    Brain b = {0};
    return b;
}

double best_note(Brain* b, int posY, int posX) {
    double note_possible[NB_MOVE] = { b->book[posY][posX][HAUT], b->book[posY][posX][BAS], b->book[posY][posX][GAUCHE], b->book[posY][posX][DROITE] };
    double note_max = note_possible[0];

    for (int i = 1; i < NB_MOVE; i++) {
        if (note_possible[i] > note_max) {
            note_max = note_possible[i];
        }
    }

    return note_max;
}

Move best_move(Brain* b, Puck* p, int random) {
    if (random) {
        double r = (double) rand() / RAND_MAX;
        if (r <= EPSILON) {
            return rand() % NB_MOVE;
        }
    }

    double note_possible[NB_MOVE] = { b->book[p->posY][p->posX][HAUT], b->book[p->posY][p->posX][BAS], b->book[p->posY][p->posX][GAUCHE], b->book[p->posY][p->posX][DROITE] };
    Move move_possible[NB_MOVE];

    int index=0;
    double note_max = best_note(b, p->posY, p->posX);
    for (int i = 0; i < NB_MOVE; i++) {
        if (note_possible[i] == note_max) {
            move_possible[index++] = i;
        }
    }

    return move_possible[rand() % index];
}

void learning(Brain* b, Puck* p, int oldposY, int oldposX, Move m, int reward, int newposY, int newposX) {
    double target;
    if (p->has_eaten == 1 || p->dead == 1) {
        target = reward;
    }
    else {
        target = reward + (GAMMA * best_note(b, newposY, newposX));
    }
    b->book[oldposY][oldposX][m] = b->book[oldposY][oldposX][m] + ALPHA * (target - b->book[oldposY][oldposX][m]);
}
