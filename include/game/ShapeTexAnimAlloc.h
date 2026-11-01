#ifndef GAME_SHAPETEXANIMALLOC_H
#define GAME_SHAPETEXANIMALLOC_H

#include <dolphin/types.h>
#include "game/Actor.h"

struct ShapeTexAnimTemplate;

struct Actor;

void FreeShapeTexAnimNoisyUVs(struct Actor *node);
void AllocShapeTexAnimFromTemplate(struct Actor *node, struct ShapeTexAnimTemplate *tmpl);

#endif
