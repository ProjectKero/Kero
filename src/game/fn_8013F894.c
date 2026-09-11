#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8013F894.h"

/* 4-entry "vibration waveform" callback table, hard-confirmed against
 * orig/GKREB2's real DOL bytes at 0x80261AE8 (still living in an
 * unclaimed auto .data blob - not independently landed as its own
 * object here, only referenced by address): table[0]=fn_8013FB74,
 * table[1]=fn_8013FAC8, table[2]=fn_8013F9E8, table[3]=fn_8013F924.
 * The waveform-index field (channel +0x4 bits 1-7) is 1-based - index
 * N selects table[N-1] - matching this function's own `idx*4 - 4`
 * byte-offset addressing below (m2c's original guess, later confirmed
 * correct via the DOL read). game/fn_8013F764.c hardcodes index 1
 * (table[0] = fn_8013FB74) as its one fixed startup pattern. */
extern void (*lbl_80261AE8[4])(void *, f32);

/**
 * @note Address: 0x8013F894
 * @note Size: 0x90
 *
 * Per-frame "advance the vibration waveform" driver: for each of the 4
 * channels in `a` (game/fn_8013F764.c's own array), if a waveform is
 * selected (+0x4 bits 1-7 non-zero), calls the matching table entry
 * with `(channel+4, dt)` - the channel struct's OWN +0x4 origin, one
 * word past the "flags" byte the index itself came from (matches
 * ground-truth disasm: `addi r3, r30, 0x4` computed unconditionally
 * before the `beq` test, not the table-lookup pointer `temp_r4` m2c's
 * own first-cut guessed). See lbl_80261AE8's own comment above for the
 * table contents/indexing scheme.
 *
 * TRUE 100% - control flow and every field offset/argument confirmed
 * against ground-truth disasm, rawdiff IDENTICAL.
 */
void fn_8013F894(void *a, f32 dt) {
    void *elem;
    s32 i;
    u32 idx;

    if (a) {
        elem = a;
        i = 0;
        do {
            idx = (M2C_FIELD(elem, u8 *, 4) >> 1U) & 0x7F;
            if (idx != 0) {
                M2C_FIELD((u8 *) lbl_80261AE8 + idx * 4, void (**)(void *, f32), -4)((u8 *) elem + 4, dt);
            }
            i += 1;
            elem = (u8 *) elem + 0x24;
        } while (i < 4);
    }
}
