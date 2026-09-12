#include <dolphin/types.h>

extern s32 fn_8011219C(void); /* still-undecompiled, real role unconfirmed - some kind of
                                * live voice/channel state counter or index, real body not
                                * yet independently decompiled. */

/**
 * @note Address: 0x8010A1D8
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Returns -1 if `fn_8011219C() == -1`, else returns `voiceIdx`
 * unchanged - a validate-or-invalidate passthrough gated on some
 * other voice/channel counter's own state. Written as
 * `(fn_8011219C() + 0x10000) == 0xFFFF` rather than the equivalent
 * `== -1` to match retail's real 2-instruction `addis`/`cmplwi`
 * idiom - do not simplify back to a plain `== -1` compare.
 */
s32 MaybeGetValidVoiceIndex(s32 voiceIdx) {
    if ((u32) (fn_8011219C() + 0x10000) == 0xFFFF) {
        return -1;
    }
    return voiceIdx;
}
