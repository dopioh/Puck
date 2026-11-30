#include <stdio.h>
#include <stdlib.h>

#define WORLD_X_MAX 500
#define WORLD_Y_MAX 300
#define NB_FEED 4
#define NB_TRAP 2

typedef enum {
    VOID, // pour le compilateur VOID vaut 0
    ROCK, // 1
    FEED, // 2
    TRAP, // 3
    NB_ELEMENT // compteur de tout les champs de l'enum (sauf lui)
} TypeCase;

typedef struct {
    TypeCase grid[WORLD_Y_MAX][WORLD_X_MAX];
} World;

World init_world() {
    World w = {VOID}; // init de toutes les cases a VOID (0)

    // init bordures, feed, trap
    for (int j = 0; j < WORLD_Y_MAX; j++) {
        for (int i = 0; i < WORLD_X_MAX; i++) {
            if (i == 0 || j == 0) {
                w.grid[i][j] = ROCK;
            }
        }
    }

    // spawn feed
    int nb_feed_spawn = 0;
    while (nb_feed_spawn < NB_FEED) {
        int x = rand() % WORLD_X_MAX + 1;
        int y = rand() % WORLD_Y_MAX + 1;

        if (w.grid[x][y] != FEED || w.grid[x][y] != TRAP ||w.grid[x][y] != ROCK) {
            w.grid[x][y] = FEED;
            nb_feed_spawn++;
        }
    }

    //spawn trap
    int nb_trap_spawn = 0;
    while (nb_feed_spawn < NB_TRAP) {
        int x = rand() % WORLD_X_MAX + 1;
        int y = rand() % WORLD_Y_MAX + 1;

        if (w.grid[x][y] != FEED || w.grid[x][y] != TRAP ||w.grid[x][y] != ROCK) {
            w.grid[x][y] = FEED;
            nb_feed_spawn++;
        }
    }
    return w;
}
