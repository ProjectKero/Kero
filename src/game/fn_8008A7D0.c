#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/AllocActorSlot.h"

extern s32 g_actorManager;

/**
 * @note Address: 0x8008A7D0
 * @note Size: 0x70
 * @note Match: 100%
 *
 * A lazy get-or-create accessor: if `g_levelData->0x2A8`'s `idx`'th
 * slot is NULL, allocates a new actor slot from `g_actorManager->0x48`'s
 * pool, stores it into that slot, sets the new actor's own +0x16 kind
 * byte to 5, and zeroes its own +0x68/+0x6C/+0x70/+0x74 fields. Either
 * way, returns the (now valid) slot value. No caller found yet; real
 * struct/field/function names unconfirmed.
 */

/* Permuter-found register-allocation perturbation, needed to keep the
 * function below byte-exact - not confirmed to reflect retail's real
 * source shape. */
static inline u8 *PermIdentity(u8 *arg0) {
    return arg0;
}

void *fn_8008A7D0(s32 idx) {
    void *actor = *(void **) (PermIdentity((u8 *) g_levelData + idx * 4) + 0x2A8);
    u8 *base;

    if (actor == NULL) {
        actor = AllocActorSlot(*(void **) ((u8 *) g_actorManager + 0x48));
        base = (u8 *) g_levelData + idx * 4;
        *(void **) (base + 0x2A8) = actor;
        base = (u8 *) actor;
        *(u8 *) (base + 0x16) = 5;
        *(s32 *) (base + 0x74) = 0;
        *(s32 *) (base + 0x70) = 0;
        *(s32 *) ((u8 *) actor + 0x6C) = 0;
        *(s32 *) (base + 0x68) = 0;
    }
    return actor;
}
