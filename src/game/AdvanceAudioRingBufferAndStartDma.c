#include <dolphin/types.h>
#include <dolphin/ai.h>
#include "dolphin/os/OSUtil.h"
#include "dolphin/os/OSInterrupt.h"
#include "game/AdvanceAudioRingBufferAndStartDma.h"

/* Same 4-slot, 0x280-byte-stride ring buffer game/fn_8011EF10.c's own
 * cursor/base globals already document - this function is the one that
 * actually advances the cursor and kicks off the next slot's AIInitDMA,
 * strongly suggesting it's the real AIInitDMA completion callback for
 * this cluster's own AI-DMA streaming buffer (game/DebugMarker.c/
 * game/AIStartDmaWrapper.c/game/fn_8011EF10.c, immediately adjacent in
 * both address and file layout) - not proven via a real registration
 * call site (that would live in the not-yet-decompiled fn_8011EE28/
 * fn_8011EF40 callback-registration helpers this cluster already leaves
 * as extern placeholders), so kept under its numeric name. */
extern u8 lbl_8029C730;   /* ring-buffer slot cursor, real backing storage confirmed in fn_8011EF10.c */
extern void *lbl_8029C72C; /* ring-buffer base pointer, real backing storage confirmed in fn_8011EF10.c */

extern u32 lbl_8029C71C;  /* last-DMA OSTick, real backing storage confirmed in dsp/GetElapsedTimeUnits.c */
extern u32 lbl_8029C728;  /* "DSP command acknowledged" flag, real backing storage confirmed in dsp/DspCommand.c (cleared right before each command send) */
extern u32 lbl_8029C720;  /* real role unconfirmed - reentrancy guard around the callback below */
extern s32 lbl_8029C724;  /* real role unconfirmed - set when the callback is skipped because lbl_8029C728 wasn't ready */
extern void (*lbl_8029C734)(void); /* real role unconfirmed - a no-argument callback invoked with interrupts briefly re-enabled */

/**
 * @note Address: 0x8011ED0C
 * @note Size: 0xA8
 * @note Match: 95.24% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap, via m2c +
 * ground-truth disasm cross-check. Advances the shared ring-buffer
 * cursor (`lbl_8029C730 = (lbl_8029C730 + 1) % 4`, the same real MOD-4
 * idiom game/fn_8011EF10.c's own doc comment already confirms - not the
 * naive 2-independent-field guess an initial reading might suggest),
 * then starts an AIInitDMA on the new current slot
 * (`OSPhysicalToCached(lbl_8029C72C) + lbl_8029C730*0x280`, length
 * 0x280 - reading the just-stored cursor back from the global, not a
 * kept-around local, matches retail's own register choice here) and
 * records the current OSTick into `lbl_8029C71C` (the same "last DMA
 * tick" dsp/GetElapsedTimeUnits.c's own GetElapsedTimeUnits reads).
 *
 * If `lbl_8029C728` (dsp/DspCommand.c's own "DSP command acknowledged"
 * flag) is set, and a reentrancy guard (`lbl_8029C720`) isn't already
 * held, briefly re-enables interrupts (this function itself very likely
 * runs from the AI DMA interrupt handler, hence needing to explicitly
 * permit a nested interrupt during the callback below) and invokes a
 * no-argument callback pointer (`lbl_8029C734`) before restoring the
 * guard and disabling interrupts again. If the flag *wasn't* set, marks
 * `lbl_8029C724` instead - real consumer of both flags not found yet.
 *
 * Residual (2 instructions): retail stores `lbl_8029C71C = OSGetTick()`
 * before loading `lbl_8029C728` for the `if` check; this compile
 * schedules the `lbl_8029C728` load 1 instruction earlier - a pure MWCC
 * instruction-scheduling choice between 2 back-to-back independent
 * statements (store to one global, load of another), not a logic
 * difference. (The signedness half of this residual - `lbl_8029C728`/
 * `lbl_8029C720` compiling `cmpwi` instead of retail's `cmplwi` - WAS a
 * real bug: both globals are unsigned flags, declared `s32` here; typing
 * them `u32` closed 2 of the original 4 real word diffs with zero other
 * change.)
 */
void AdvanceAudioRingBufferAndStartDma(void) {
    lbl_8029C730 = (lbl_8029C730 + 1) % 4;
    AIInitDMA((u32) OSPhysicalToCached(lbl_8029C72C) + lbl_8029C730 * 0x280, 0x280);
    lbl_8029C71C = OSGetTick();

    if (lbl_8029C728 != 0) {
        if (lbl_8029C720 == 0) {
            lbl_8029C720 = 1;
            OSEnableInterrupts();
            lbl_8029C734();
            OSDisableInterrupts();
            lbl_8029C720 = 0;
        }
    } else {
        lbl_8029C724 = 1;
    }
}
