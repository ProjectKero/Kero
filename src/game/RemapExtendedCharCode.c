#include <dolphin/types.h>

/**
 * @note Address: 0x8011CE30
 * @note Size: 0x70
 * @note Match: 92.86% (26/28 instructions)
 *
 * Remaps a small range of byte codes (0x80-0x88) to specific target byte
 * values, passing anything outside that range through unchanged. Real
 * behavior confirmed via m2c against ground-truth disasm; only caller so
 * far is another not-yet-decompiled function in the same unclaimed
 * cluster (fn_8011AFD4's neighborhood), so the exact semantic purpose of
 * the remap (likely a text/glyph or control-code fixup table, unconfirmed)
 * is not yet known.
 *
 * NonMatching: raw_bytes_match confirms an honest 2/28 instruction gap,
 * not source-fixable. Retail's `switch` jump table is the real, named
 * data symbol `jumptable_8025C170` (still unclaimed); MWCC instead
 * synthesizes its own anonymous local jump table for our `switch`
 * statement (dtk shows it as `@16`), at a different address than
 * retail's real table. Same class of anonymous-vs-named jump-table gap
 * already documented in game/GameBoot.c's own doc comment.
 */
u8 RemapExtendedCharCode(u8 code) {
    switch (code) {
    case 0x80:
        return 0x80;
    case 0x81:
        return 0x82;
    case 0x82:
        return 0xA0;
    case 0x83:
        return 0xA1;
    case 0x84:
        return 0x83;
    case 0x85:
        return 0x84;
    case 0x86:
        return 0xA2;
    case 0x87:
        return 0xA3;
    case 0x88:
        return 0xA4;
    default:
        return code;
    }
}
