#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/SwitchList.h"
#include "game/Scene.h"
#include "game/ResetSwitchList.h"
#include "game/Switch.h"

/**
 * @note Address: 0x80088098
 * @note Size: 0x108
 * @note Match: 100% (fuzzy)
 *
 * Empties g_switchList and sets its four textures from the first
 * primitive of the shapes the four nodes use: `a` and `c` are what
 * BindSwitchFirstTexture binds (firstTex[0] and [1]), `b` and `d` what BindSwitchSecondTexture
 * binds (secondTex[0] and [1]).
 */
void ResetSwitchList(Actor *a, Actor *b, Actor *c, Actor *d) {
    ShapeTable *shapes;

    g_switchList.count = 0;
    g_switchList.mode = 0;
    /* Retail clears the 32 slots with straight-line stores (a loop compiles to a guarded, unrolled one). */
    g_switchList.actors[0] = NULL;
    g_switchList.actors[1] = NULL;
    g_switchList.actors[2] = NULL;
    g_switchList.actors[3] = NULL;
    g_switchList.actors[4] = NULL;
    g_switchList.actors[5] = NULL;
    g_switchList.actors[6] = NULL;
    g_switchList.actors[7] = NULL;
    g_switchList.actors[8] = NULL;
    g_switchList.actors[9] = NULL;
    g_switchList.actors[10] = NULL;
    g_switchList.actors[11] = NULL;
    g_switchList.actors[12] = NULL;
    g_switchList.actors[13] = NULL;
    g_switchList.actors[14] = NULL;
    g_switchList.actors[15] = NULL;
    g_switchList.actors[16] = NULL;
    g_switchList.actors[17] = NULL;
    g_switchList.actors[18] = NULL;
    g_switchList.actors[19] = NULL;
    g_switchList.actors[20] = NULL;
    g_switchList.actors[21] = NULL;
    g_switchList.actors[22] = NULL;
    g_switchList.actors[23] = NULL;
    g_switchList.actors[24] = NULL;
    g_switchList.actors[25] = NULL;
    g_switchList.actors[26] = NULL;
    g_switchList.actors[27] = NULL;
    g_switchList.actors[28] = NULL;
    g_switchList.actors[29] = NULL;
    g_switchList.actors[30] = NULL;
    g_switchList.actors[31] = NULL;
    shapes = g_scene->shapeTable;
    g_switchList.firstTex[0] = shapes->entries[a->shapeIndex].shape->firstPrimitive.textureId;
    g_switchList.firstTex[1] = shapes->entries[c->shapeIndex].shape->firstPrimitive.textureId;
    g_switchList.secondTex[0] = shapes->entries[b->shapeIndex].shape->firstPrimitive.textureId;
    g_switchList.secondTex[1] = shapes->entries[d->shapeIndex].shape->firstPrimitive.textureId;
}
