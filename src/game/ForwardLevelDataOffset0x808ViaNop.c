#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

/**
 * @note Address: 0x8002AD0C
 * @note Size: 0x38
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Computes
 * ResolveRelOffsetEntry(dest->ownerPtr, list[-1])+4 (the same "resolve
 * then +4" idiom as game/ActorEventHandlerCluster_80027300.c's MaybeSetLevelDataField0x85F8) and forwards it,
 * along with g_levelData+0x808 and g_levelData itself, to the confirmed
 * no-op Nop_80069BDC (see game/sweep/sweep_80069BDC.c) - the computed
 * arguments are discarded, so this call is observably a no-op in
 * retail too. Kept its existing "Thunk_" name (assigned before this
 * call chain was traced) rather than renaming. Graduated out of the
 * sweep pile.
 */
void Thunk_8002AD0C(ActorEventRecord *dest, s32 *list) {
    extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);
    extern void Nop_80069BDC(s32 a, s32 b, s32 c);

    Nop_80069BDC((s32) g_levelData + 0x808, ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-1]) + 4, (s32) g_levelData);
}
