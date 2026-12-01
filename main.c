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

    for (int i = 0; i < 500000; i++) {
        Puck p = puck_spawn(&w);
        draw_world(&w, &p);
        while (p.fini == 0 && p.mort == 0) {
            usleep(150);
            int dir = best_move(&b, &p);
            puck_want_move(&w, &p, dir);
            draw_world(&w, &p);
        }
    }
}
