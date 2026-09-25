#include <dolphin/types.h>
#include "game/fn_80047A00.h"

extern void fn_80047A30(void); /* still fully unclaimed, real 0-arg call
                                 * confirmed via disasm (no register setup
                                 * before the bl). */

/**
 * @note Address: 0x80047A00
 * @note Size: 0x30
 * @note Match: 85.42% (fuzzy)
 *
 * NonMatching: retail's own codegen has a redundant extra unconditional
 * branch around the `bl` (beq-to-call, then an unconditional branch to
 * skip, rather than a fused inverted-branch-around) that a plain `if`
 * doesn't reproduce (-O4 collapses the redundant jump as dead code) -
 * tried an equivalent if/else and an explicit goto-based restructuring,
 * both compiled the same shorter/logically-identical way. 4-byte size
 * residual, logic 100% confirmed correct - accepted as an honest
 * codegen tiebreak.
 *
 * If `b`'s own +0x7a byte is 0, calls fn_80047A30() (still fully
 * unclaimed). `a` is unused (dead first param, matches retail's own
 * body which never touches r3). Was previously unclaimed; sole real
 * caller at 0x80022c4c, itself still fully unclaimed.
 */
void fn_80047A00(s32 a, void *b) {
    if (*(u8 *) ((u8 *) b + 0x7a) == 0) {
        fn_80047A30();
    }
}
