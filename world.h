#ifndef WORLD_H
#define WORLD_H

#define WORLD_X_MAX 30
#define WORLD_Y_MAX 20
#define NB_FEED 20
#define NB_TRAP 4

typedef enum {
    VOID, // 0
    ROCK, // 1
    FEED, // 2
    TRAP, // 3
} TypeCase;

typedef struct {
    TypeCase grid[WORLD_Y_MAX][WORLD_X_MAX];
} World;

World init_world(void);

#endif
