#include <dolphin/types.h>
#include "game/LookupAndStoreFieldPair.h"
#include "game/DolphinRuntimeState.h"
#include "game/Actor.h"
#include "game/MysterySpaceExtraData.h"

/**
 * @note Address: 0x8007D334
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Gives the Mystery Space actor `a` gimmick model `b - 1` of the shared
 * g_gimmickModelActors table (MysterySpaceExtraData.model) and stores `b` as
 * its kind. Sole real caller: an opcode forwarder in
 * game/ActorEventHandlerCluster_8002D488.c.
 */
void LookupAndStoreFieldPair(s32 a, s32 b) {
    MysterySpaceExtraData *obj = ((Actor *) a)->extraData;

    obj->model = g_gimmickModelActors[b - 1];
    obj->kind = b;
}
