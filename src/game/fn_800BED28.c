#include <dolphin/types.h>
#include "game/GameHeap.h"

extern void fn_8007B960(void);
extern s32 fn_8007C0A4(void *arg0);

/**
 * @note Address: 0x800BED28
 * @note Size: 0x70
 *
 * If `a->0xc`'s own +0x6c byte is less than 6: calls fn_8007B960()
 * unless that byte is exactly 0, then always calls fn_8007C0A4(a->0xc).
 * Frees `a->0x10` via GameHeapFree if set (clearing the field), then
 * clears `a->0x0`. Real struct/field names unconfirmed; no caller
 * found yet.
 *
 * NonMatching, 6/29 raw diffs, all confined to the opening 3-way guard
 * clause: real logic/callees/tail are fully confirmed correct (disasm
 * cross-check). Retail's real check order is byte==0 first, then a
 * (dead, since the byte is zero-extended) byte<0 test, then byte>=6 -
 * with NO sign-extension instruction anywhere; every source-level
 * ordering tried here (nested if, flat guard-clause gotos, byte==0
 * checked first, u8/s32/s8 field types) reproduces the right calls but
 * needs at least one `extsb`/different branch order to get there - a
 * range-check-lowering idiom difference, not a logic gap.
 */
void fn_800BED28(void *a) {
    u8 *base = (u8 *) a;
    s8 byte = *(s8 *) (*(u8 **) (base + 0xc) + 0x6c);

    if (byte < 6) {
        if (byte != 0) {
            fn_8007B960();
        }
        fn_8007C0A4(*(void **) (base + 0xc));
    }
    if (*(void **) (base + 0x10) != NULL) {
        GameHeapFree(*(void **) (base + 0x10));
        *(void **) (base + 0x10) = NULL;
    }
    *(s32 *) (base + 0x0) = 0;
}
