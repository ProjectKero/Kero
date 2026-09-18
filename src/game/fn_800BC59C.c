#include <dolphin/types.h>
#include <string.h>

#include "game/GameHeap.h"
#include "game/fn_800BC59C.h"

/**
 * @note Address: 0x800BC59C
 * @note Size: 0x7C
 * @note Match: TBD
 *
 * Installer half of the pad-trigger/popup-record's `+0x2A`/`+0x2C`/`+0x30`
 * fields already established by game/ReleasePadTriggerPopupRecord.c
 * ("destroy" callback + owned-child-pointer teardown) and game/fn_800BC168.c
 * ("validate" callback, called `(*cb)(record, 2, flags)` when `+0x2A` bit
 * 0x8 is set) - all 3 read/write the exact same offsets on the same record
 * pointer, confirmed via disasm cross-check.
 *
 * Stores `callback` at `+0x30` and `a` (raw, as a `u16`) at `+0x2A`
 * unconditionally. If `a` bit 0x2 is set, allocates a fresh `b`-byte
 * zeroed buffer (`GameHeapAlloc`+`memset`) and stores it at `+0x2C`,
 * additionally setting bit 0x1 on `+0x2A` (the "owns this buffer, free it
 * via GameHeapFree on release" flag `ReleasePadTriggerPopupRecord`
 * itself tests) once the allocation actually succeeds. Otherwise, `b` is
 * stored at `+0x2C` directly (a caller-owned/already-allocated pointer,
 * or NULL, passed straight through instead of allocated here) - every
 * currently-known real call site passes `b = 0` and an `a` value with bit
 * 0x2 clear, so the allocation branch is not exercised by any of them.
 *
 * `+0x2C` is deliberately re-read from the struct (rather than kept in a
 * local) between the alloc call and both the NULL-check and the `memset`
 * call, matching retail's own redundant reload there.
 */
void fn_800BC59C(void *node, void *callback, s32 a, s32 b) {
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
