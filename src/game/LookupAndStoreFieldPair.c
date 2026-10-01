#include <dolphin/types.h>
#include "game/LookupAndStoreFieldPair.h"
#include "game/DolphinRuntimeState.h"

/**
 * @note Address: 0x8007D334
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Looks up the shared g_gimmickModelActors table at index `b-1` and stores it into
 * `a->0x74`'s own object's +0x24 field, then stores `b` (truncated to a byte)
 * into that same object's own +0x21 field. Real table/field/object shapes
 * otherwise unconfirmed - part of a large "forward 2 values to a 2-arg
 * target" opcode cluster (see this file's sole real caller,
 * game/ActorEventHandlerCluster_8002D488.c) whose targets are mostly not
 * independently landed/verified.
 */
void LookupAndStoreFieldPair(s32 a, s32 b) {
    u8 *obj = *(u8 **) ((u8 *) a + 0x74);

    *(Actor **) (obj + 0x24) = g_gimmickModelActors[b - 1];
    *(u8 *) (obj + 0x21) = (u8) b;
}
