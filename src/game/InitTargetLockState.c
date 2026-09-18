#include <dolphin/types.h>
#include "game/RenderSlotFlags.h"

/* Real body: game/GetActorManagerTextureId.c (real signature `s32(s32)`) - this call
 * site's own `s16(u16)` shape is kept local since it's what matches this
 * already-100% function's own codegen; see that file's own header
 * comment for the full explanation. */
extern s16 GetActorManagerTextureId(u16 a);


/**
 * @note Address: 0x8008FDF4
 * @note Size: 0x70
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation, modulo
 * ordering - fn_8003E6B8(ctx, 0x3C) is called before ctx->0x74 is even
 * fetched, matching the real disasm's instruction order). Clears
 * ctx->0x74's +0x1E byte, then sets its +0x1C s16 field from
 * GetActorManagerTextureId(target->0x14) if a target was given, else to -1.
 * Returns ctx unchanged.
 */
void *InitTargetLockState(void *ctx, void *target) {
    void *sub;
    s16 result;

    fn_8003E6B8(ctx, 0x3C);
    sub = *(void **) ((u8 *) ctx + 0x74);
    *(s8 *) ((u8 *) sub + 0x1E) = 0;
    if (target != NULL) {
        result = GetActorManagerTextureId(*(u16 *) ((u8 *) target + 0x14));
    } else {
        result = -1;
    }
    *(s16 *) ((u8 *) sub + 0x1C) = result;
    return ctx;
}
