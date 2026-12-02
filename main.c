#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include "world.h"
#include "render.h"
#include "puck.h"
#include "brain.h"

int main(void) {
    srand(time(NULL));
    World w = init_world();
    Brain b = init_brain();
    int compteur10 = 0, compteur100 = 0 , compteur1000 = 0;

    for (int i = 0; i < 1110; i++) {
        Puck p = puck_spawn(&w);
        while (p.fini == 0 && p.mort == 0) {
            int posY_before_move = p.posY;
            int posX_before_move = p.posX;

            Move dir = best_move(&b, &p);
            int reward = puck_want_move(&w, &p, dir);

            learning(&b, &p, posY_before_move, posX_before_move, dir, reward, p.posY, p.posX);
        }

        if (i > 100) {
            compteur1000+=p.pas;
        }
        else if (i > 10) {
            compteur100+=p.pas;
        }
        else {
            compteur10+=p.pas;
        }
    }


    for (int i = 0; i < 5; i++) {
        Puck p = puck_spawn(&w);
        while (p.fini == 0 && p.mort == 0) {
            Move dir = best_move(&b, &p);
            int reward = puck_want_move(&w, &p, dir);
            draw_world(&w, &p);
            usleep(150000);
        }
    }

    printf("\nmoyenne pas à l'étape 10: %d\nmoyenne de pas à l'étape 100: %d\nmoyenne de pas à l'étape 1000: %d\n", compteur10/10, compteur100/100, compteur1000/1000);

}
