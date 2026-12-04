#ifndef RENDER_H
#define RENDER_H

#include "world.h"
#include "puck.h"
#include "brain.h"

void draw_typecase(TypeCase t);
void draw_world(const World* w, const Puck* p);
void draw_heatmap(const World* w, const Brain* b);

#endif
