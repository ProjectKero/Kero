#ifndef GAME_VSARENAICON_H
#define GAME_VSARENAICON_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/Quads.h"
#include "game/RenderPipeline.h"
#include "game/ActorShape.h"

/* The shape record of a table actor: the icon texture the VS arena
 * screens bind before each group of quads (BindTexture of its first
 * primitive's textureId). */
static inline ShapeRecord *GetActorIcon(Actor *actor) {
    return g_scene->shapeTable->entries[actor->shapeIndex].shape;
}

#endif
