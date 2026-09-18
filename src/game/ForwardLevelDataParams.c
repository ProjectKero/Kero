#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/fn_8009888C.h"
#include "game/fn_800988C4.h"
#include "game/fn_800988F8.h"
#include "game/ResolveRelOffsetEntry.h"
#include "game/OpForwardLevelDataParams1.h"
#include "game/OpForwardLevelDataParams2.h"
#include "game/OpForwardLevelDataParams3.h"

/**
 * @note Address: 0x80025E70
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * First of a cohesive trio (see OpForwardLevelDataParams2/1 below,
 * retail-contiguous) forwarding argSlots values plus g_levelData into
 * a helper's own request-block-style call: 2-arg variant, forwards
 * g_levelData plus stack[-2]/stack[-1] to fn_8009888C. Reached only
 * through g_actorEventOpcodeTable.
 */
void OpForwardLevelDataParams3(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = fn_8009888C((s32) g_levelData, stack[-2], stack[-1]);
}

/**
 * @note Address: 0x80025EB0
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Sibling of OpForwardLevelDataParams3 above (retail-contiguous,
 * immediately following it): 0-arg variant, forwards only g_levelData
 * to fn_800988C4.
 */
void OpForwardLevelDataParams2(ActorEventRecord *dest, void *stack) {

    dest->result = fn_800988C4((s32) g_levelData);
}

/**
 * @note Address: 0x80025EE4
 * @note Size: 0x6C
 * @note Match: 100% (fuzzy)
 *
 * Sibling of OpForwardLevelDataParams3/2 above (retail-contiguous,
 * last of the trio): forwards argSlots values plus g_levelData into
 * fn_800988F8. `stack[-4]` is resolved through ResolveRelOffsetEntry
 * against dest->ownerPtr; `stack[-2]`'s float gets scaled by a
 * kPi/kHalfCircleDegrees ratio (angle/scale constants used
 * project-wide).
 */
void OpForwardLevelDataParams1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    extern const f32 kPi;
    extern const f32 kHalfCircleDegrees;

    dest->result = fn_800988F8((s32) g_levelData,
        ResolveRelOffsetEntry((s32) dest->ownerPtr, stack[-4]),
        stack[-3],
        (kPi * *(f32 *) &stack[-2]) / kHalfCircleDegrees,
        *(f32 *) &stack[-1]);
}
