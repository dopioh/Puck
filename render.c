#include <stdio.h>
#include "render.h"
#include "world.h"


void draw_typecase(TypeCase t) {
    switch (t) {
        case VOID:
            printf(" ");
            break;
        case ROCK:
            printf("*");
            break;
        case FEED:
            printf("o");
            break;
        case TRAP:
            printf("x");
            break;
    }
}

void draw_world(const World* w) {
    for (int i = 0; i < WORLD_Y_MAX; i++) {
        for (int j = 0; j < WORLD_X_MAX; j++) {
            draw_typecase(w->grid[i][j]);
        }
        printf("\n");
    }
}
