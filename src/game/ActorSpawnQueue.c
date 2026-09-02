#include <dolphin/types.h>
#include "game/PoolNodeList.h"
#include "game/AllocSpawnRangesFromTemplate.h"
#include "game/ResolveRelOffsetEntry.h"
#include <game/ActorEventRecord.h>

extern void *g_actorManager;

/**
 * @note Address: 0x80028BE0
 * @note Size: 0x80
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8002860C_text.s).
 * Reached through g_actorInitValueHandlers (see game/ActorEventRecord.h) -
 * `dest`/`list` are the real record/argSlots pair, not independent
 * pointers (`list[-2]` is a node pointer, `list[-1]` is the relative
 * offset forwarded to ResolveRelOffsetEntry(dest->ownerPtr, ...), same
 * idiom as the sweep_8002*.c cluster's own `ResolveRelOffsetEntry((s32)
 * dest->ownerPtr, ...)` calls). Pushes `list[-2]`'s node onto the front of
 * g_actorManager's own list at +0x24, after first unlinking it from
 * wherever it currently lives. Sibling of MaybeQueueActorSpawnB just
 * below, identical but for g_actorManager's +0x20 list instead. True 100%.
 */
void MaybeQueueActorSpawnA(ActorEventRecord *dest, s32 *list) {
    u8 *node = (u8 *) list[-2];

    if (node != NULL) {
        MaybeUnlinkPoolNode(node);
        *(void **) (node + 4) = *(void **) ((u8 *) g_actorManager + 0x24);
        *(void **) ((u8 *) g_actorManager + 0x24) = node;
        AllocSpawnRangesFromTemplate(node, (void *) (ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-1]) + 4));
    }
}

/**
 * @note Address: 0x80028C60
 * @note Size: 0x80
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8002860C_text.s).
 * Identical to MaybeQueueActorSpawnA immediately above but pushes onto
 * g_actorManager's +0x20 list instead of +0x24. True 100%.
 */
void MaybeQueueActorSpawnB(ActorEventRecord *dest, s32 *list) {
    u8 *node = (u8 *) list[-2];

    if (node != NULL) {
        MaybeUnlinkPoolNode(node);
        *(void **) (node + 4) = *(void **) ((u8 *) g_actorManager + 0x20);
        *(void **) ((u8 *) g_actorManager + 0x20) = node;
        AllocSpawnRangesFromTemplate(node, (void *) (ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-1]) + 4));
    }
}

/**
 * @note Address: 0x80028CE0
 * @note Size: 0x1C
 *
 * Real logic confirmed via ground-truth disasm. Reached through
 * g_actorInitValueHandlers (see game/ActorEventRecord.h) - `dest` (never
 * read here) and `list` are the real record/argSlots pair, same
 * "actor = list[-1]" convention as game/GetActorExtraDataField.c.
 * Directly installs a new extra-data buffer pointer (`list[-2]`) into
 * actor+0x74 (same field game/AllocExtraBuffer.c manages) and sets
 * actor+0x10's top bit (same 0x80000000 flag AllocExtraBuffer.c
 * documents).
 */
void MaybeForwardActorExtraDataPtrEvent(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];

    *(void **) ((u8 *) actor + 0x74) = (void *) list[-2];
    *(u32 *) ((u8 *) actor + 0x10) |= 0x80000000;
}
