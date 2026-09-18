#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/ActorManagerViewportWidgetHelpers.h"

/**
 * @note Address: 0x8012D4A0
 * @note Size: 0x58
 * @note Match: 100.00% (fuzzy)
 *
 * Part of the viewport-progress-widget setup tail shared by
 * game/InitActorManager.c and game/MaybeResetActorManager.c - see
 * include/game/ActorManagerViewportWidgetHelpers.h's own doc comment.
 * Stores `e` to +0x164, the aspect ratio `(f32) height / (f32) width`
 * to +0x160, and `width`/`height`/`scaledWidth`/`scaledHeight` verbatim
 * (truncated to s16) to +0x158/+0x15A/+0x15C/+0x15E.
 */
void fn_8012D4A0(void *dest, s32 width, s32 height, s32 scaledWidth, s32 scaledHeight, f32 e) {
    M2C_FIELD(dest, f32 *, 0x164) = e;
    M2C_FIELD(dest, f32 *, 0x160) = (f32) height / (f32) width;
    M2C_FIELD(dest, s16 *, 0x158) = (s16) width;
    M2C_FIELD(dest, s16 *, 0x15A) = (s16) height;
    M2C_FIELD(dest, s16 *, 0x15C) = (s16) scaledWidth;
    M2C_FIELD(dest, s16 *, 0x15E) = (s16) scaledHeight;
}
