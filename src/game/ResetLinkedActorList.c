#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/LinkedActorList.h"
#include "game/Scene.h"
#include "game/ResetLinkedActorList.h"

/**
 * @note Address: 0x80088098
 * @note Size: 0x108
 * @note Match: 100% (fuzzy)
 *
 * Empties g_linkedActorList and sets its four textures from the first
 * primitive of the shapes the four nodes use: `a` and `c` are what
 * BindLinkedFirstTexture binds (firstTex[0] and [1]), `b` and `d` what BindLinkedSecondTexture
 * binds (secondTex[0] and [1]).
 */
void ResetLinkedActorList(Actor *a, Actor *b, Actor *c, Actor *d) {
    ShapeTable *shapes;

    g_linkedActorList.count = 0;
    g_linkedActorList.mode = 0;
    /* Retail clears the 32 slots with straight-line stores (a loop compiles to a guarded, unrolled one). */
    g_linkedActorList.actors[0] = NULL;
    g_linkedActorList.actors[1] = NULL;
    g_linkedActorList.actors[2] = NULL;
    g_linkedActorList.actors[3] = NULL;
    g_linkedActorList.actors[4] = NULL;
    g_linkedActorList.actors[5] = NULL;
    g_linkedActorList.actors[6] = NULL;
    g_linkedActorList.actors[7] = NULL;
    g_linkedActorList.actors[8] = NULL;
    g_linkedActorList.actors[9] = NULL;
    g_linkedActorList.actors[10] = NULL;
    g_linkedActorList.actors[11] = NULL;
    g_linkedActorList.actors[12] = NULL;
    g_linkedActorList.actors[13] = NULL;
    g_linkedActorList.actors[14] = NULL;
    g_linkedActorList.actors[15] = NULL;
    g_linkedActorList.actors[16] = NULL;
    g_linkedActorList.actors[17] = NULL;
    g_linkedActorList.actors[18] = NULL;
    g_linkedActorList.actors[19] = NULL;
    g_linkedActorList.actors[20] = NULL;
    g_linkedActorList.actors[21] = NULL;
    g_linkedActorList.actors[22] = NULL;
    g_linkedActorList.actors[23] = NULL;
    g_linkedActorList.actors[24] = NULL;
    g_linkedActorList.actors[25] = NULL;
    g_linkedActorList.actors[26] = NULL;
    g_linkedActorList.actors[27] = NULL;
    g_linkedActorList.actors[28] = NULL;
    g_linkedActorList.actors[29] = NULL;
    g_linkedActorList.actors[30] = NULL;
    g_linkedActorList.actors[31] = NULL;
    shapes = g_scene->shapeTable;
    g_linkedActorList.firstTex[0] = shapes->entries[a->shapeIndex].shape->firstPrimitive.textureId;
    g_linkedActorList.firstTex[1] = shapes->entries[c->shapeIndex].shape->firstPrimitive.textureId;
    g_linkedActorList.secondTex[0] = shapes->entries[b->shapeIndex].shape->firstPrimitive.textureId;
    g_linkedActorList.secondTex[1] = shapes->entries[d->shapeIndex].shape->firstPrimitive.textureId;
}
