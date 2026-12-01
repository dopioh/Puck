#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include "world.h"
#include "render.h"
#include "puck.h"

int main(void) {
    srand(time(NULL));

    World w = init_world();

    int puck_posX = 0;
    int puck_posY = 0;
    while (w.grid[puck_posY][puck_posX] != VOID) {
        puck_posX = rand() % (WORLD_X_MAX - 2) + 1;
        puck_posY = rand() % (WORLD_Y_MAX - 2) + 1;
    }

    Puck p = { puck_posX, puck_posY, 0, 0, 0 };
    draw_world(&w, &p);
    // episode
    while (p.fini == 0 && p.mort == 0) {
        usleep(150000);
        int dir = rand() % 4;
        puck_want_move(&w, &p, dir);
        draw_world(&w, &p);
    }
}
