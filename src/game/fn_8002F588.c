#include <dolphin/types.h>

extern f32 lbl_8029D010;
extern f32 lbl_8029D014;

/**
 * @note Address: 0x8002F588
 * @note Size: 0x38
 *
 * Initializes a record pointed to by arg0's own +0x74 field: clears its
 * +5 byte, sets +8/+0xC f32 fields from 2 shared constants (and +0x14
 * to the same value as +8), sets +6 s16 to 0x2000, and clears +0x28
 * s16/+0x25/+0x24 bytes. Real logic confirmed via ground-truth disasm;
 * struct/field semantics unconfirmed, no caller identified yet (12
 * unclaimed bl sites found project-wide).
 *
 * NonMatching: raw_bytes_match confirms an honest 2/15 gap (a single
 * relocation-position swap, real logic 100% correct) - retail loads
 * lbl_8029D014 into f0 BEFORE storing +0x8's f1 value, while our
 * compile stores +0x8 first, then loads lbl_8029D014. Tried isolating
 * the D014 load into its own local declared right after the +5 byte
 * clear (matching retail's apparent position) - made the scheduling
 * worse (5 diffs), reverted. A pure MWCC instruction-scheduling
 * tie-break, not chased further.
 */
void fn_8002F588(void *arg0) {
    void *record = *(void **)((u8 *)arg0 + 0x74);
    f32 value = lbl_8029D010;

    *((s8 *)record + 5) = 0;
    *(f32 *)((u8 *)record + 8) = value;
    *(f32 *)((u8 *)record + 0xC) = lbl_8029D014;
    *(s16 *)((u8 *)record + 6) = 0x2000;
    *(s16 *)((u8 *)record + 0x28) = 0;
    *((s8 *)record + 0x25) = 0;
    *((s8 *)record + 0x24) = 0;
    *(f32 *)((u8 *)record + 0x14) = value;
}
