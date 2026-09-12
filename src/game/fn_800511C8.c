#include <dolphin/types.h>
#include "game/fn_8005A3B0.h"

extern s32 lbl_80262AD8[]; /* the shared 640-entry render-slot-handle array, see game/LevelStateUpdate.c's own extern comment */

/* fn_80069974's own real signature unconfirmed beyond this call site's
 * disasm - 2nd arg is always the literal 0x15 (an actor-type constant?)
 * here, return value's own +0x74 field is treated as a real actor's
 * extra-data sub-object (same pattern as many already-landed actor
 * helpers). */
extern void *fn_80069974(void *arg0, s32 arg1);

/**
 * @note Address: 0x800511C8
 * @note Size: 0x98
 *
 * First-time decompile of a previously fully-unclaimed gap. A 4-target
 * variant of the already-landed game/InitTargetLockState.c's own
 * single-target `fn_8005A3B0(target->0x14)` pattern: for each of 4
 * render-slot indices in `renderSlotIndices[]` (1-based indices into
 * `lbl_80262AD8`), computes `fn_8005A3B0(target->0x14)` and stores the
 * result into `ctx->0x74`'s own +0x2C/+0x2E/+0x30/+0x32 s16 fields.
 * Then sets that same sub-object's own +0x24 field to `arg1` (a real
 * pointer, not a scalar - it's also `fn_80069974`'s own first
 * argument), and calls the still-undecompiled `fn_80069974(arg1,
 * 0x15)` - if it returns non-NULL, links the result's own `+0x74`
 * sub-object's own +0x10 field to point at the 4-slot array just
 * filled in (a "register observer" pattern). Real struct/field names
 * and function name unconfirmed; no caller found yet.
 */
void fn_800511C8(void *ctx, void *arg1, s32 *renderSlotIndices) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);
    u8 *base = (u8 *) sub + 0x1C;
    s32 i = 0;
    s32 *idx = renderSlotIndices;
    void *found;

    for (; i < 4; i++, idx++) {
        void *target = (void *) lbl_80262AD8[*idx - 1];
        *(s16 *) (base + 0x10 + i * 2) = fn_8005A3B0(*(u16 *) ((u8 *) target + 0x14));
    }

    *(void **) (base + 8) = arg1;
    found = fn_80069974(arg1, 0x15);
    if (found != NULL) {
        *(void **) ((u8 *) *(void **) ((u8 *) found + 0x74) + 0x10) = base + 0x10;
    }
}
