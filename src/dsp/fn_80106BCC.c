#include <dolphin/types.h>
#include "dsp/fn_80106BCC.h"

extern u8 lbl_8027D970[0x240]; /* real backing storage: game/PersistentGameState.c's own `u8 lbl_8027D970[0x240]` - a real 9-row x 16-column u32 rate/frequency table (0x240 = 9*0x40), zeroed at load and populated at runtime by a not-yet-found sound-bank loader (lives in .bss, not .data). */

/**
 * @note Address: 0x80106BCC
 * @note Size: 0x34
 *
 * Confirmed via ground-truth disasm. Looks up a u32 rate/frequency value
 * from lbl_8027D970's own 2D table: row = `ctx`'s own `+0x122` byte
 * (clamped to a default of 8 if it reads 0xFF), column = `ctx`'s own
 * `+0x123` byte (unclamped). Sole known caller (game/sweep/
 * sweep_8011D2CC.c's own fn_8011D2DC, itself still undecompiled) uses
 * the result as a reference rate in a pitch-ratio computation - see that
 * file's own top comment for the fuller cluster writeup.
 */
u32 fn_80106BCC(s32 ctx) {
    u8 *base = (u8 *) ctx;
    u32 rawId = base[0x122];
    u32 id = (rawId == 0xFF) ? 8 : rawId;
    u32 note = base[0x123];

    return *(u32 *) (lbl_8027D970 + id * 0x40 + note * 4);
}
