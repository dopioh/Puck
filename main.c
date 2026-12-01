#include <stdlib.h>
#include <time.h>
#include "world.h"
#include "render.h"

int main(void) {
    srand(time(NULL));

    World w = init_world();
    draw_world(&w);
}
