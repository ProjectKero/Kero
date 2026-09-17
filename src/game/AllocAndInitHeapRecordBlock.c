#include <dolphin/types.h>
#include <string.h>
#include "game/AllocAndInitHeapRecordBlock.h"
#include "game/GameHeap.h"

/**
 * @note Address: 0x8008AEE4
 * @note Size: 0x6C
 *
 * First-time decompile via tools/m2c_sweep.py. Allocates and zeroes a
 * `arg0 * 0x14 + 0x30`-byte block, then sets 3 header-ish fields: +0x10 to
 * -0x100, +0x14 to 0.033333335f (1/30, a frame-time-at-30fps constant seen
 * elsewhere in this project), +0x18 to 1.0f. Real fix over m2c's raw guess:
 * memset's dropped 1st argument (m2c wrongly emitted memset(0, size) -
 * real retail reuses GameHeapAlloc's still-live return value in r3
 * directly, i.e. memset(p, 0, size), same missing-argument-reuse class as
 * dolphin/ai/ai_800E1AF0.c's own fn_800DFFBC gap).
 *
 * NonMatching, 2 relocation-name-only diffs remain (our 2 float literals
 * pool into anonymous constants; retail's real compile references them via
 * the already-named-but-unclaimed lbl_8029E6FC/lbl_8029E6E0 globals
 * instead - same accepted "anonymous-pooled-float-literal" class as
 * MSL/ansi_fp.c/k_cos.c elsewhere in this project). Referencing those
 * globals directly by name instead of as literals was tried and made
 * things worse (shifts to a 4-diff FP load/store scheduling gap instead),
 * so the plain literals are kept. Struct/field names unconfirmed.
 */
void *AllocAndInitHeapRecordBlock(s32 arg0) {
    s32 size;
    void *p;

    size = (arg0 * 0x14) + 0x30;
    p = GameHeapAlloc(size);
    if (p != NULL) {
        memset(p, 0, size);
        *(s32 *) ((u8 *) p + 0x10) = -0x100;
        *(f32 *) ((u8 *) p + 0x14) = 0.033333335f;
        *(f32 *) ((u8 *) p + 0x18) = 1.0f;
    }
    return p;
}
