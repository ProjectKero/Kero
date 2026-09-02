#include <dolphin/types.h>
#include "game/GameHeap.h"

/**
 * @note Address: 0x800A4AB0
 * @note Size: 0x28
 *
 * Confirmed via ground-truth disasm - byte-for-byte identical shape to
 * MaybeConditionalHeapFree (game/ConditionalHeapFree.c), just at a
 * different address. 7 direct `bl` callers found (0x8000CF84,
 * 0x800716E0, 0x800716EC, 0x800716F8, 0x80071704, 0x80094514,
 * 0x80097F6C), 4 of which are consecutive calls in one not-yet-landed
 * cleanup routine alongside MaybeConditionalHeapFree's own caller at
 * 0x80071710 - likely the same function freeing several different
 * pointers in a row.
 */
void MaybeConditionalHeapFree2(void *ptr) {
    if (ptr != 0) {
        GameHeapFree(ptr);
    }
}
