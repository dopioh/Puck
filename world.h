#ifndef WORLD_H
#define WORLD_H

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

World init_world(void);

#endif
