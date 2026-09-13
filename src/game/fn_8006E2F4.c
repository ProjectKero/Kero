#include <dolphin/types.h>
#include "game/fn_8006E2F4.h"
#include "game/PlayUISound.h"

extern u8 lbl_80263DA8[0x10]; /* same shared blob as game/fn_8006DEA4.c/fn_8006E1CC.c/fn_8006E288.c's own externs */

/**
 * @note Address: 0x8006E2F4
 * @note Size: 0x88
 *
 * First-time decompile of a previously fully-unclaimed gap. Real
 * first arg (`a`) is dead - confirmed via disasm (r3 is never read,
 * only clobbered as scratch for materializing `&lbl_80263DA8`).
 *
 * Stores `b` into `lbl_80263DA8`'s own +0x1 byte (a "state" value); if
 * `b` is 0, also copies the +0x4 accumulator (see game/fn_8006E1CC.c's
 * own extern comment) into +0xC. Then plays one of 4 UI sound effects
 * selected by `b` (0=0x13b, 1=0x13a, 2=0x139, 3=0x138); any other
 * value plays nothing.
 *
 * TRUE 100% match (report.json). The `switch`'s own `case` DECLARATION
 * order controls where MWCC physically places each case body,
 * independent of the branch-test order the cases compile to (both are
 * driven by the same small dense 0-3 range, so the branch TREE itself
 * matches regardless of declaration order) - retail's real case bodies
 * are laid out in DESCENDING value order (3,2,1,0), not the ascending
 * or test-order form; declaring them ascending (0,1,2,3) or in
 * branch-test order (2,3,0,1) both compiled to a real, working, but
 * differently-laid-out function (96.5% and 61.4% respectively).
 */
void fn_8006E2F4(s32 a, s32 b) {
    lbl_80263DA8[1] = (u8) b;
    if ((u8) b == 0) {
        *(s32 *) (lbl_80263DA8 + 0xC) = *(s32 *) (lbl_80263DA8 + 4);
    }

    switch (b) {
    case 3:
        MaybePlayUISound(0x138);
        break;
    case 2:
        MaybePlayUISound(0x139);
        break;
    case 1:
        MaybePlayUISound(0x13A);
        break;
    case 0:
        MaybePlayUISound(0x13B);
        break;
    }
}
