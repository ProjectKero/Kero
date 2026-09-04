#include <dolphin/types.h>

extern f32 lbl_8029D010;
extern f32 lbl_8029D014;

/**
 * @note Address: 0x8002F588
 * @note Size: 0x38
 * @note TRUE 100%
 *
 * Initializes a record pointed to by arg0's own +0x74 field: clears its
 * +5 byte, sets +8/+0xC f32 fields from 2 shared constants (and +0x14
 * to the same value as +8), sets +6 s16 to 0x2000, and clears +0x28
 * s16/+0x25/+0x24 bytes. Real logic confirmed via ground-truth disasm;
 * struct/field semantics unconfirmed, no caller identified yet (12
 * unclaimed bl sites found project-wide). The lbl_8029D014 load needs
 * its own named local (`value2`) declared before `record`/`value`, with
 * the load itself positioned right after the +5 byte clear - matches
 * retail's real instruction order (load lbl_8029D014 before storing
 * +8's value), confirmed via permuter search.
 */
void fn_8002F588(void *arg0) {
    f32 value2;
    void *record = *(void **)((u8 *)arg0 + 0x74);
    f32 value = lbl_8029D010;

    *((s8 *)record + 5) = 0;
    value2 = lbl_8029D014;
    *(f32 *)((u8 *)record + 8) = value;
    *(f32 *)((u8 *)record + 0xC) = value2;
    *(s16 *)((u8 *)record + 6) = 0x2000;
    *(s16 *)((u8 *)record + 0x28) = 0;
    *((s8 *)record + 0x25) = 0;
    *((s8 *)record + 0x24) = 0;
    *(f32 *)((u8 *)record + 0x14) = value;
}
