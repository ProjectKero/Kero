#include <dolphin/types.h>

/**
 * @note Address: 0x8011E248
 * @note Size: 0x8
 *
 * Clears lbl_8029C6A4, the DSP command-stream "extra-offset-mode"
 * flag documented in dsp/BuildDspCommandBuffer.c (which reads that
 * same global). No confirmed caller found yet. True 100%. Graduated
 * out of the sweep pile.
 */
void fn_8011E248(void) {
    extern s32 lbl_8029C6A4;
    lbl_8029C6A4 = 0;
}
