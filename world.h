#ifndef WORLD_H
#define WORLD_H

#define WORLD_X_MAX 25
#define WORLD_Y_MAX 10
#define NB_FEED 4
#define NB_TRAP 2

typedef enum {
    VOID, // pour le compilateur VOID vaut 0
    ROCK, // 1
    FEED, // 2
    TRAP, // 3
} TypeCase;

typedef struct {
    TypeCase grid[WORLD_Y_MAX][WORLD_X_MAX];
} World;

World init_world(void);

#endif
