#include <dolphin/types.h>
#include "game/SetFiveFloatGlobalFields.h"

extern f32 lbl_8016BC20[5]; /* real .data object, size 0x14 - initial values (35deg/-20deg/4.5/1.5/3.5) are just this project's own static-init snapshot, overwritten every call */

/**
 * @note Address: 0x80068DA4
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap. Stores the 5
 * float arguments into the real .data global lbl_8016BC20, in a
 * disasm-confirmed non-sequential order: [0]=a, [1]=c, [2]=d, [3]=e,
 * [4]=b. Real per-field meaning unconfirmed - no other consumer of this
 * global found yet.
 */
void SetFiveFloatGlobalFields(f32 a, f32 b, f32 c, f32 d, f32 e) {
    lbl_8016BC20[0] = a;
    lbl_8016BC20[1] = c;
    lbl_8016BC20[2] = d;
    lbl_8016BC20[3] = e;
    lbl_8016BC20[4] = b;
}
