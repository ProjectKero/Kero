#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

/**
 * @note Address: 0x8002742C
 * @note Size: 0x38
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Writes a
 * ResolveRelOffsetEntry(dest->ownerPtr, list[-1])+4 result directly into
 * g_levelData's own +0x85F8 field - same "resolve then +4" idiom used by
 * the MaybeForwardResolvedOffsetCallN family still in game/sweep/.
 * `dest`/`list` never read otherwise. Graduated out of the sweep pile -
 * real meaning of the +0x85F8 field unconfirmed.
 */
void MaybeSetLevelDataField0x85F8(ActorEventRecord *dest, s32 *list) {
    extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);

    *(s32 *) ((u8 *) g_levelData + 0x85F8) = ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-1]) + 4;
}
