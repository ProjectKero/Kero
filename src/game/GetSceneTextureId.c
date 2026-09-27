#include <dolphin/types.h>
#include "game/GetSceneTextureId.h"
#include "game/Scene.h"


/**
 * @note Address: 0x8005A3B0
 * @note Size: 0x1C
 * @note Match: 100.00% (fuzzy)
 *
 * Looks up table entry `a+1`'s own texture id (see this file's own top
 * comment for the shared table/field identification, already established by
 * several other landed consumers of the exact same table).
 */
s32 GetSceneTextureId(s32 a) {
    u8 *entry = g_scene->shapeTable->entries[a].shape;

    return *(u16 *) (entry + 0x2e);
}
