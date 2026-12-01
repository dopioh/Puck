#ifndef RENDER_H
#define RENDER_H

#include "world.h"
#include "puck.h"

void draw_typecase(TypeCase t);
void draw_world(const World* w, const Puck* p);

#endif
