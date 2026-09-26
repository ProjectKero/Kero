#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ModelAsset.h"
#include "game/Scene.h"
#include "game/SpawnAttachedGimmickModels.h"
#include "game/fn_800ABFE0.h"


/**
 * @note Address: 0x80007D50
 * @note Size: 0x308
 *
 * Spawns the gimmick model attached to an owner of `kind` (10: g_tanb,
 * 13/14: g_poch, 20: g_tanr in the second slot) at the owner actor's
 * position, then spawns whatever attaches to that one in turn. Returns the
 * first model spawned, or NULL. MWCC inlines the recursion two levels deep.
 */
Actor *SpawnAttachedGimmickModels(GimmickPartOwner *owner, s32 kind) {
    s32 part;
    s32 slot;
    Actor *actor;
    u8 *extra;

    switch (kind) {
    case 13:
    case 14:
        part = 0x16;
        slot = 0;
        break;
    case 10:
        part = 0x14;
        slot = 0;
        break;
    case 20:
        part = 0x15;
        slot = 1;
        break;
    default:
        return NULL;
    }
    actor = owner->parts[slot] = (Actor *) fn_800ABFE0(g_scene, &g_gimmickModels[part].msfPath, g_gimmickModels[part].name);
    if (actor != NULL) {
        *(Vec *) &actor->posX = *(Vec *) &owner->actor->posX;
        actor->flags |= owner->actor->flags;
        actor->flags &= ~0x20000;
        actor->subtype = 0xE;
        extra = actor->extraData;
        *(f32 *) (extra + 0x18) = *(f32 *) ((u8 *) owner->actor->extraData + 0x18);
        *(s16 *) (extra + 0x78) = part;
        *(f32 *) (extra + 0x80) = *(f32 *) ((u8 *) owner->actor->extraData + 0x80);
        SpawnAttachedGimmickModels(owner, part);
        return actor;
    }
    return NULL;
}
