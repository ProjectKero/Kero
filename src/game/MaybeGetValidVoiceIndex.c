#include <dolphin/types.h>

extern s32 fn_8011219C(void); /* still-undecompiled, real role unconfirmed - some kind of
                                * live voice/channel state counter or index, real body not
                                * yet independently decompiled. */

/**
 * @note Address: 0x8010A1D8
 * @note Size: 0x40
 *
 * First-time decompile of a previously fully-unclaimed gap. Real 1-arg
 * signature (s32 voiceIdx) - disagreed with game/fn_80105FEC.c's own
 * local `extern s32 fn_8010A1D8(void);` guess (a real dropped-arg bug,
 * fixed at both of that file's 2 call sites too - ground-truth disasm
 * confirms r3 is still live with the node's own +8 field value at each
 * `bl`, never explicitly reloaded, the same "value stays live across
 * the call, no reload" idiom this project's own game/fn_800AD144.c doc
 * comment already documents for a sibling case). Matches
 * dsp/fn_8011A770.c's own already-correct 1-arg extern.
 *
 * Returns -1 if `fn_8011219C() == -1`, else returns `voiceIdx` unchanged
 * - a validate-or-invalidate passthrough gated on some other still-
 * undecompiled voice/channel counter's own state. Real semantics beyond
 * this confirmed shape are unclear without independently decompiling
 * fn_8011219C.
 *
 * Source note: a plain `fn_8011219C() == -1` compiles to a single
 * `cmpwi`, but retail's real codegen is the 2-instruction
 * `addis r0,r3,1` / `cmplwi r0,0xffff` idiom instead (adding 0x10000
 * then comparing against the 16-bit-immediate-encodable 0xFFFF, which
 * only equals -1's own wrapped value when the addend is exactly -1) -
 * reproduced here by writing the comparison the same way MWCC's own
 * chosen instruction shape implies: `(x + 0x10000) == 0xFFFF`, which is
 * mathematically identical to `x == -1` but happens to match retail's
 * real instruction-selection choice byte-for-byte.
 *
 * TRUE 100%.
 */
s32 MaybeGetValidVoiceIndex(s32 voiceIdx) {
    if ((u32) (fn_8011219C() + 0x10000) == 0xFFFF) {
        return -1;
    }
    return voiceIdx;
}
