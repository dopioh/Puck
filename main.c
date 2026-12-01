#include <stdio.h>
#include "world.h"
#include "render.h"

int main(void) {
    World w = init_world();
    draw_world(&w);
}
