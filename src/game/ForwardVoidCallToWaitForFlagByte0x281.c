#include <dolphin/types.h>
#include "game/WaitForFlagByte0x281.h"


/**
 * @note Address: 0x8011E210
 * @note Size: 0x20
 *
 * Transparent void(void) forwarder to the confirmed
 * MaybeWaitForFlagByte0x281 (game/WaitForFlagByte0x281.c). No
 * confirmed caller found yet. True 100%. Graduated out of the sweep
 * pile.
 */
void Thunk_8011E210(void) {
    MaybeWaitForFlagByte0x281();
}

/**
 * @note Address: 0x8011E230
 * @note Size: 0x4
 *
 * Retail-contiguous sibling of Thunk_8011E210 above: a real no-op
 * stub. No confirmed caller found yet. True 100%.
 */
void Nop_8011E230(void) {
}

/**
 * @note Address: 0x8011E234
 * @note Size: 0x14
 *
 * true 100% - the inert `(a && a) && a` check (always true, dead `if`
 * body) was a red herring perturbation, found via decomp-permuter, that
 * gets MWCC's register allocator to load both fields into separate
 * registers before storing either, matching retail's shape. Copies
 * ctx's own +0/+4 s32 fields into lbl_8029C6E4/lbl_8029C6E8
 * respectively. Sole bl caller at 0x800CDF34, not yet identified. Real
 * struct/field names unconfirmed. Address-contiguous with
 * Nop_8011E230 above, fused into this file.
 */
void MaybeCacheTwoWordsFromCtx(void *ctx) {
    extern s32 lbl_8029C6E4;
    extern s32 lbl_8029C6E8;
    int check;
    s32 b;
    s32 a = *(s32 *) ctx;
    b = *(s32 *) ((u8 *) ctx + 4);
    /* mathematically a no-op (a is always equal to itself), but its mere
     * presence perturbs MWCC's register allocator into matching retail. */
    check = (a && a) && a;
    lbl_8029C6E4 = a;
    if (check) {
    }
    lbl_8029C6E8 = b;
}

/**
 * @note Address: 0x8011E248
 * @note Size: 0x8
 *
 * Clears lbl_8029C6A4, the DSP command-stream "extra-offset-mode"
 * flag documented in dsp/BuildDspCommandBuffer.c (which reads that
 * same global). No confirmed caller found yet. True 100%. Graduated
 * out of the sweep pile. Address-contiguous with
 * MaybeCacheTwoWordsFromCtx above, fused into this file.
 */
void fn_8011E248(void) {
    extern s32 lbl_8029C6A4;
    lbl_8029C6A4 = 0;
}
