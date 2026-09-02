#include <dolphin/types.h>

typedef void (*DspTaskCallback)(void *arg);

/* dtk auto-splits this into 2 separate 4-byte .sbss objects
 * (lbl_8029C6E4/lbl_8029C6E8) since it can't see the real struct, but
 * retail's own codegen computes &lbl_8029C6E4 once and offsets +4 to
 * reach the callback field, rather than addressing lbl_8029C6E8
 * directly - matching that shape here. */
extern u32 lbl_8029C6E4;

/**
 * @note Address: 0x8011F1C0
 * @note Size: 0x2C
 *
 * A 1-line forwarding wrapper: calls the function pointer stored at
 * `lbl_8029C6E4+4`, passing `arg0` straight through unchanged - `arg0`
 * itself is never read inside this function, only forwarded (real r3
 * is set by the caller, `mr r3, r28`, and never touched here before
 * the `bctrl`, confirmed via disasm of the sole call site at
 * 0x8011E7CC). Real address is close to game/DspCommand.c's own
 * cluster (0x8011EFFC), likely the same audio-task subsystem.
 * TRUE 100% match, confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_8011F1C0_text.s).
 */
void MaybeInvokeDspTaskCallback(void *arg0) {
    (*(DspTaskCallback *) ((u8 *) &lbl_8029C6E4 + 4))(arg0);
}
