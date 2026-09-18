#include <dolphin/types.h>
#include <string.h>

#include "game/GameHeap.h"
#include "game/InitPadTriggerPopupRecord.h"

/**
 * @note Address: 0x800BC59C
 * @note Size: 0x7C
 * @note Match: 100%
 *
 * Installs the `+0x2A`/`+0x2C`/`+0x30` fields of a pad-trigger/popup
 * record (see game/ReleasePadTriggerPopupRecord.c for the teardown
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
