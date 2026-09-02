#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_80010C58(void *a, void *b);

/**
 * @note Address: 0x8002C2D8
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. If list[-1] is non-zero (an unsigned compare
 * in retail, so the real 1st param is a pointer, not s32), calls
 * fn_80010C58(list[-1], (u8 *) list[-1] + 0x38) - the 2nd argument is
 * an address derived from the 1st, not an independent value.
 */
void MaybeForwardConditionalCall4(ActorEventRecord *dest, s32 *list) {
    void *ctx = (void *) list[-1];

    if (ctx != NULL) {
        fn_80010C58(ctx, (u8 *) ctx + 0x38);
    }
}
