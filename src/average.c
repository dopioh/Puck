#include <stdio.h>
#include "average.h"

Average init_average(int window_size) {
    Average a = {0};
    a.window_size = window_size;
    return a;
}

static void average_print(const Average* a) {
    double n = a->episodes;
    int first = a->total - a->episodes;
    int last = a->total - 1;
    printf("episodes %6d-%-6d : step = %6.2f - eat = %5.1f%% - dead = %5.1f%%\n", first, last, a->step / n, 100.0 * a->eat / n, 100.0 * a->dead / n);
}

void average_add(Average* a, const Puck* p) {
    a->total++;
    a->episodes++;
    a->step += p->step;

    if (p->has_eaten) {
        a->eat++;
    }
    else if (p->dead) {
        a->dead++;
    }

    if (a->episodes == a->window_size) {
        average_print(a);
        a->episodes = 0;
        a->step = 0;
        a->eat = 0;
        a->dead = 0;
    }
}
