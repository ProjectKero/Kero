#include <dolphin/types.h>

extern void *fn_800B1E40(void *b, void *c);
extern void fn_8012C2B0(void *ctx, s32 a);

/**
 * @note Address: 0x800ABFE0
 * @note Size: 0x44
 *
 * Forwards its own 2nd/3rd arguments (`b`, `c`) to fn_800B1E40(b, c)
 * (part of the separate 0x800B1E40-0x800B7B3C cluster), and on a
 * non-NULL result calls fn_8012C2B0(result, 0) - the same finishing
 * call used by game/InitRenderSlotFromTemplate.c/SetTargetIdAndFlag.c.
 * Own 1st argument is dead (never read). Real struct/field names
 * unconfirmed; no caller found yet.
 */
void *fn_800ABFE0(void *unused, void *b, void *c) {
    void *result = fn_800B1E40(b, c);

    if (result != NULL) {
        fn_8012C2B0(result, 0);
    }
    return result;
}
