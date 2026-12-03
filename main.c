#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include "world.h"
#include "render.h"
#include "puck.h"
#include "brain.h"
#include "average.h"

int main(void) {
    srand(time(NULL));
    World w = init_world();
    Brain b = init_brain();
    Average a = init_average(100);

    for (int i = 0; i < 1000; i++) {
        Puck p = puck_spawn(&w);
        while (p.has_eaten == 0 && p.dead == 0) {
            int posY_before_move = p.posY;
            int posX_before_move = p.posX;

            Move dir = best_move(&b, &p, 1);
            int reward = puck_want_move(&w, &p, dir);

            learning(&b, &p, posY_before_move, posX_before_move, dir, reward, p.posY, p.posX);
        }
        average_add(&a, &p);
    }

    // for (int i = 0; i < 5; i++) {
    //     Puck p = puck_spawn(&w);
    //     while (p.has_eaten == 0 && p.dead == 0) {
    //         Move dir = best_move(&b, &p, 0);
    //         int reward = puck_want_move(&w, &p, dir);
    //         draw_world(&w, &p);
    //         usleep(150000);
    //     }
    // }

}
