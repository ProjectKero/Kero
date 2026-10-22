#ifndef GAME_ACTORSHAPE_H
#define GAME_ACTORSHAPE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"

/* The shape record of `actor`'s model, from the scene's shape table. */
static inline ShapeRecord *GetActorShape(Actor *actor) {
    return g_scene->shapeTable->entries[actor->shapeIndex].shape;
}

#endif
