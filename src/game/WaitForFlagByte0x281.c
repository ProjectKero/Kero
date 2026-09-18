#include <dolphin/types.h>

extern vu8 lbl_80294AF0[0x284];

/**
 * @note Address: 0x8011E518
 * @note Size: 0x18
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm; struct/field name
 * unconfirmed. Spin-waits on a byte flag inside lbl_80294AF0 (opaque
 * runtime-state blob, also declared in game/PersistentGameState.c) -
 * needs a volatile-qualified extern here or MWCC hoists the load out of
 * the loop (retail re-reads the byte every iteration).
 */
void MaybeWaitForFlagByte0x281(void) {
    while (lbl_80294AF0[0x281]) {}
}
