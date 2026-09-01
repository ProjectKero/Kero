#include <dolphin/types.h>

extern void Nop_800CBA50(f32 a);
extern s32 fn_800CBF34(s32 a, s32 b, s32 c, s32 d, f32 e);

/**
 * @note Address: 0x8002B028
 * @note Size: 0x5C
 *
 * Same list-node-back-link convention as MaybeQueueActorSpawnA/B: `owner`
 * (r3, arg0 here) IS used - the spawn result is stored into its own
 * +0x10 field. Spawns via fn_800CBF34 using 5 of `list`'s own fields
 * (-0x18/-0x14/-0xC/-8/-0x10), then calls the confirmed no-op
 * Nop_800CBA50 with another field (-4). 91.3% - the only diff is a pure
 * argument-load scheduling reorder (retail evaluates the float arg before
 * the last 2 int args; reordering the equivalent local-variable
 * computations here had no effect on the generated order) - not resolved.
 */
void MaybeSpawnActorWithColor(void *owner, void *list) {
    s32 result = fn_800CBF34(*(s32 *) ((u8 *) list - 0x18), *(s32 *) ((u8 *) list - 0x14),
                              *(s32 *) ((u8 *) list - 0xC), *(s32 *) ((u8 *) list - 8),
                              *(f32 *) ((u8 *) list - 0x10));

    Nop_800CBA50(*(f32 *) ((u8 *) list - 4));
    *(s32 *) ((u8 *) owner + 0x10) = result;
}
