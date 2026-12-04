#include <stdlib.h>
#include <stdio.h>
#include "render.h"
#include "brain.h"
#include "puck.h"
#include "world.h"


void draw_typecase(TypeCase t) {
    switch (t) {
        case VOID:
            printf("  ");
            break;
        case ROCK:
            printf("* ");
            break;
        case FEED:
            printf("o ");
            break;
        case TRAP:
            printf("x ");
            break;
    }
}

void draw_world(const World* w, const Puck* p) {
    printf("\033[2J\033[H");
    for (int i = 0; i < WORLD_Y_MAX; i++) {
        for (int j = 0; j < WORLD_X_MAX; j++) {
            if (i == p->posY && j == p->posX) {
                printf("N ");
            }
            else {
                draw_typecase(w->grid[i][j]);
            }
        }
        printf("\n");
    }
    printf("%d | %d\n", p->step, p->score);
}

#define COLOR_UNKNOWN 244
static const char* ARROWS[NB_MOVE] = { "↑ ", "↓ ", "← ", "→ " };

static int is_unknown(const Brain* b, int y, int x) {
    Move dirs[NB_MOVE];
    return best_moves(b, y, x, dirs) == NB_MOVE;
}

static void note_range(const World* w, const Brain* b, double* min, double* max) {
    int first = 1;

    for (int y = 0; y < WORLD_Y_MAX; y++) {
        for (int x = 0; x < WORLD_X_MAX; x++) {
            if (w->grid[y][x] != VOID || is_unknown(b, y, x)) {
                continue;
            }
            double note = best_note(b, y, x);
            if (first || note < *min) *min = note;
            if (first || note > *max) *max = note;
            first = 0;
        }
    }

    if (first) {
        *min = 0;
        *max = 0;
    }
}

static int heat_color(double note, double min, double max) {
    double t = 0.5;
    if (max > min) {
        t = (note - min) / (max - min);
    }

    int red   = (int)((1 - t) * 5 + 0.5);
    int green = (int)(t * 5 + 0.5);
    int blue  = 0;

    return 16 + 36 * red + 6 * green + blue;
}

static const char* cell_symbol(const Brain* b, int y, int x) {
    Move dirs[NB_MOVE];
    int count = best_moves(b, y, x, dirs);

    if (count == NB_MOVE) return ". ";
    if (count > 1)        return "? ";
    return ARROWS[dirs[0]];
}

void draw_heatmap(const World* w, const Brain* b) {
    double min, max;
    note_range(w, b, &min, &max);

    for (int y = 0; y < WORLD_Y_MAX; y++) {
        for (int x = 0; x < WORLD_X_MAX; x++) {
            if (w->grid[y][x] != VOID) {
                draw_typecase(w->grid[y][x]);
                continue;
            }

            int color = is_unknown(b, y, x) ? COLOR_UNKNOWN
                                            : heat_color(best_note(b, y, x), min, max);

            printf("\033[48;5;%dm", color);
            printf("\033[30m");
            printf("%s", cell_symbol(b, y, x));
            printf("\033[0m");
        }
        printf("\n");
    }
}
