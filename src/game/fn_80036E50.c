#include <dolphin/types.h>
#include "game/fn_80036E50.h"
#include "game/fn_80036DFC.h"

/**
 * @note Address: 0x80036DFC
 * @note Size: 0x54
 * @note Match: 83.57% (fuzzy)
 *
 * NonMatching: register-allocation tiebreak plus a rlwimi-vs-2-
 * instruction bit-merge codegen choice for the +0x1b field (tried an
 * alternate C form, produced a different but still 2-instruction
 * sequence) - 18/22-instruction residual (matching total instruction
 * COUNT), accepted as an honest tiebreak.
 *
 * Sibling of this file's own fn_80036E50, given `a`'s own +0x74
 * substruct (`sub`): zeros `sub->0x84->0x74`'s own +0xc8/+0xcc fields,
 * clears bit 0x40 on `a`'s own +0x10 flags word, sets bit 0x40 on
 * `sub->0x80`'s own +0x10 flags word, sets `sub`'s own +0x1c byte to
 * 0 (not 7 like fn_80036E50), replaces the low 6 bits of `a`'s own
 * +0x1b byte with 2 (keeping its own top 2 bits), and copies `sub`'s
 * own +0x88 halfword into `a`'s own +0x14 field. Was previously
 * unclaimed; no real caller found via static analysis - may be reached
 * via a still-unidentified indirect call. Real signature has a dead
 * leading s32 param, matching fn_80036E50's own shape (confirmed via
 * disasm - the body only ever reads r4, never r3). Real struct/field
 * names unconfirmed - kept as raw offsets.
 */
void fn_80036DFC(s32 unused, void *a) {
    u8 *aB = (u8 *) a;
    u8 *sub = *(void **) (aB + 0x74);
    u8 *inner = *(void **) (sub + 0x84);
    u8 *other = *(void **) (sub + 0x80);

    inner = *(void **) (inner + 0x74);
    *(s32 *) (inner + 0xc8) = 0;
    *(s32 *) (inner + 0xcc) = 0;

    *(s32 *) (aB + 0x10) &= ~0x40;
    *(s32 *) (other + 0x10) |= 0x40;

    sub[0x1c] = 0;
    aB[0x1b] = (u8) ((aB[0x1b] & 0xC0) | 2);
    *(u16 *) (aB + 0x14) = *(u16 *) (sub + 0x88);
}

/**
 * @note Address: 0x80036E50
 * @note Size: 0x48
 * @note Match: 100.00% (fuzzy)
 *
 * Given `a`'s own +0x74 substruct (`sub`): zeros `sub->0x84->0x74`'s
 * own +0xc8/+0xcc fields, clears bit 0x40 on `a`'s own +0x10 flags
 * word, sets bit 0x40 on `sub->0x80`'s own +0x10 flags word, sets
 * `sub`'s own +0x1c byte to 7, and copies `sub`'s own +0x8c halfword
 * into `a`'s own +0x14 field. Was previously unclaimed; no real caller
 * (direct `bl` or function-pointer table) found via static analysis -
 * may be reached via a still-unidentified indirect call. Real
 * signature has a dead leading s32 param (confirmed via disasm - the
 * body only ever reads r4, never r3). Real struct/field names
 * unconfirmed - kept as raw offsets.
 */
void fn_80036E50(s32 unused, void *a) {
    u8 *aB = (u8 *) a;
    u8 *sub = *(void **) (aB + 0x74);
    u8 *inner = *(void **) (sub + 0x84);
    u8 *other = *(void **) (sub + 0x80);

    inner = *(void **) (inner + 0x74);
    *(s32 *) (inner + 0xc8) = 0;
    *(s32 *) (inner + 0xcc) = 0;

    *(s32 *) (aB + 0x10) &= ~0x40;
    *(s32 *) (other + 0x10) |= 0x40;

    sub[0x1c] = 7;
    *(u16 *) (aB + 0x14) = *(u16 *) (sub + 0x8c);
}
