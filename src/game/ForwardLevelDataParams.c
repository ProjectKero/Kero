#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

/**
 * @note Address: 0x80025E70
 * @note Size: 0x40
 *
 * True 100%. First of a cohesive trio (see MaybeForwardLevelDataParams2/1
 * below, retail-contiguous) forwarding argSlots values plus g_levelData
 * into a helper's own request-block-style call: 2-arg variant, forwards
 * g_levelData plus list[-2]/list[-1] to fn_8009888C. Reached only through
 * g_actorInitValueHandlers.
 */
void MaybeForwardLevelDataParams3(ActorEventRecord *dest, s32 *list) {
    extern s32 fn_8009888C(s32 a, s32 b, s32 c);

    dest->result = fn_8009888C((s32) g_levelData, list[-2], list[-1]);
}

/**
 * @note Address: 0x80025EB0
 * @note Size: 0x34
 *
 * Sibling of MaybeForwardLevelDataParams3 above (retail-contiguous,
 * immediately following it): 0-arg variant, forwards only g_levelData to
 * fn_800988C4. True 100%.
 */
void MaybeForwardLevelDataParams2(ActorEventRecord *dest) {
    extern s32 fn_800988C4(s32 a);

    dest->result = fn_800988C4((s32) g_levelData);
}

/**
 * @note Address: 0x80025EE4
 * @note Size: 0x6C
 *
 * Sibling of MaybeForwardLevelDataParams3/2 above (retail-contiguous,
 * last of the trio): forwards argSlots values plus g_levelData into
 * fn_800988F8. `list[-4]` is resolved through ResolveRelOffsetEntry
 * against dest->ownerPtr; `list[-2]`'s float gets scaled by a
 * lbl_8029CFAC/lbl_8029CFB0 ratio (angle/scale constants used
 * project-wide). True 100%.
 */
void MaybeForwardLevelDataParams1(ActorEventRecord *dest, s32 *list) {
    extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);
    extern s32 fn_800988F8(s32 a, s32 b, s32 c, f32 d, f32 e);
    extern f32 lbl_8029CFAC;
    extern f32 lbl_8029CFB0;

    dest->result = fn_800988F8((s32) g_levelData,
        ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-4]),
        list[-3],
        (lbl_8029CFAC * *(f32 *) &list[-2]) / lbl_8029CFB0,
        *(f32 *) &list[-1]);
}
