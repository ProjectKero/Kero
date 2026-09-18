#include <dolphin/types.h>
#include <string.h>

#include "game/GameHeap.h"
#include "game/InitPadTriggerPopupRecord.h"


/* Shared manager blob pointer - see game/OSInternalStateGap1a.c's own
 * comment. A 4-byte header (active-slot bitmask byte at +1) followed by
 * up to 8 fixed-stride (0x104-byte) records; `handle` here points at one
 * such record (the same pointer game/fn_800BC168.c calls `record` and
 * game/AccessBitfieldFlagRecord.c's own arg0 - all 3 read/write the exact same
 * +0x28/+0x2A/+0x30/+0x38 fields at the same offsets). */
extern void *lbl_8029C190;

/**
 * @note Address: 0x800BC59C
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Installs the `+0x2A`/`+0x2C`/`+0x30` fields of a pad-trigger/popup
 * record (see ReleasePadTriggerPopupRecord below for the teardown
 * counterpart and game/fn_800BC168.c for the per-frame update). Stores
 * `callback` at `+0x30` and `a` (as a `u16`) at `+0x2A` unconditionally.
 * If `a` bit 0x2 is set, allocates a fresh `b`-byte zeroed buffer and
 * stores it at `+0x2C`, additionally setting bit 0x1 on `+0x2A` (the
 * "owns this buffer" flag `ReleasePadTriggerPopupRecord` tests) once the
 * allocation succeeds. Otherwise `b` is stored at `+0x2C` directly (a
 * caller-owned pointer, or NULL, passed straight through).
 */
void InitPadTriggerPopupRecord(void *node, void *callback, s32 a, s32 b) {
    u8 *w = (u8 *) node;

    *(void **) (w + 0x30) = callback;
    *(u16 *) (w + 0x2A) = (u16) a;

    if (a & 2) {
        *(void **) (w + 0x2C) = GameHeapAlloc(b);
        if (*(void **) (w + 0x2C) != NULL) {
            memset(*(void **) (w + 0x2C), 0, b);
            *(u16 *) (w + 0x2A) |= 1;
        }
    } else {
        *(void **) (w + 0x2C) = (void *) b;
    }
}

/**
 * @note Address: 0x800BC618
 * @note Size: 0xB8
 * @note Match: 100% (fuzzy)
 *
 * Releases a pad-trigger/popup-handle record (see game/fn_800BC168.c's own
 * top comment for the shared record layout) - real signature/purpose
 * confirmed via ~20 real call sites project-wide (helpOverlayHandle/
 * activePopupWidget-style callers).
 *
 * Does nothing if flag bit 0x2 of +0x28 is set (already released/pending -
 * confirmed via direct disasm: the guard branch is `bne`/"branch if NOT
 * equal", i.e. it skips everything when the bit IS set, not when clear).
 * Otherwise, computes this record's own slot index via
 * `(handle - (managerBase + 4)) / 0x104` (a real MWCC magic-number signed
 * divide by the record stride) and
 * clears that bit in the shared manager's active-slot bitmask byte at
 * +1, deactivating the slot. If +0x2C (a nested child pointer) is
 * non-NULL: optionally invokes a "destroy"-style virtual callback from
 * +0x30 (called as `(*cb)(handle, 1, 0)`, gated on flag bit 0x4 of +0x2A),
 * optionally frees the child pointer via GameHeapFree (gated on flag bit
 * 0x1 of +0x2A), then always clears +0x2A and +0x2C back to 0.
 */
void ReleasePadTriggerPopupRecord(void *handle) {
    u8 *h = (u8 *) handle;

    if (!(*(u16 *) (h + 0x28) & 2)) {
        u8 *base = (u8 *) lbl_8029C190;
        s32 index = (s32) (h - (base + 4)) / 0x104;

        *(base + 1) &= ~(1 << index);

        if (*(void **) (h + 0x2C) != NULL) {
            if (*(u16 *) (h + 0x2A) & 4) {
                (*(s32 (**)(void *, s32, s32)) (h + 0x30))(handle, 1, 0);
            }
            if (*(u16 *) (h + 0x2A) & 1) {
                GameHeapFree(*(void **) (h + 0x2C));
            }
            *(u16 *) (h + 0x2A) = 0;
            *(void **) (h + 0x2C) = NULL;
        }
    }
}
