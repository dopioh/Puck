#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include "world.h"
#include "render.h"
#include "poc.h"

int main(void) {
    srand(time(NULL));

    World w = init_world();

    int poc_posX = 0;
    int poc_posY = 0;
    while (w.grid[poc_posY][poc_posX] != VOID) {
        poc_posX = rand() % (WORLD_X_MAX - 2) + 1;
        poc_posY = rand() % (WORLD_Y_MAX - 2) + 1;
    }

    Poc p = { poc_posX, poc_posY, 0, 0, 0 };
    draw_world(&w, &p);
    // episode
    while (p.fini == 0 && p.mort == 0) {
        usleep(150000);
        int dir = rand() % 4;
        poc_want_move(&w, &p, dir);
        draw_world(&w, &p);
    }
}
