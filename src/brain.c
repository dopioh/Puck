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

double best_note(const Brain* b, int posY, int posX) {
    double note_max = b->book[posY][posX][0];

    for (int m = 1; m < NB_MOVE; m++) {
        if (b->book[posY][posX][m] > note_max) {
            note_max = b->book[posY][posX][m];
        }
    }

    return note_max;
}

int best_moves(const Brain* b, int posY, int posX, Move dirs[NB_MOVE]) {
    double note_max = best_note(b, posY, posX);
    int count = 0;

    for (int m = 0; m < NB_MOVE; m++) {
        if (b->book[posY][posX][m] == note_max) {
            dirs[count++] = m;
        }
    }

    return count;
}

Move best_move(Brain* b, Puck* p, int random_exploration) {
    if (random_exploration) {
        double r = (double) rand() / RAND_MAX;
        if (r <= EPSILON) {
            return rand() % NB_MOVE;
        }
    }

    Move dirs[NB_MOVE];
    int count = best_moves(b, p->posY, p->posX, dirs);
    return dirs[rand() % count];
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
