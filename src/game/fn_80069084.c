#include <dolphin/types.h>
#include "game/fn_80069084.h"

extern void *g_levelData;
extern const f32 lbl_8029DE60; /* real .sdata2 float constant, real value/purpose
                           * unconfirmed. */

/**
 * @note Address: 0x80069084
 * @note Size: 0x3C
 * @note Match: 83.20% (fuzzy)
 *
 * NonMatching: pure register-allocation tiebreak (retail keeps the
 * sub-object base in r5 vs this compiling it into r4) - 8/16-
 * instruction residual, accepted as an honest tiebreak.
 *
 * If `g_levelData->0x2A4` (a sibling "maybe absent" pointer of the
 * already-confirmed `g_levelData->0x2A0`/`0x2A8` family - see game/
 * fn_8004F678.c's own doc comment) is NULL, returns 0. Otherwise, into
 * that pointer's own +0x68 sub-object: copies `a`'s own +0/+4/+8
 * fields (a Vec3-style triple) into the sub-object's own +0x88/+0x8c/
 * +0x90 fields, stores a pooled float constant into its own +0x44
 * field, and returns 0. Was previously unclaimed; sole real caller at
 * 0x80010948, itself still fully unclaimed. Real struct/field names
 * beyond the confirmed g_levelData->0x2A4 outer offset unconfirmed -
 * kept as raw offsets.
 */
s32 fn_80069084(void *a) {
    u8 *outer = *(void **) ((u8 *) g_levelData + 0x2A4);

    if (outer != NULL) {
        u8 *sub = *(void **) (outer + 0x68);
        u8 *aB = (u8 *) a;
        s32 v0 = *(s32 *) (aB + 0);
        s32 v1 = *(s32 *) (aB + 4);
        s32 v2 = *(s32 *) (aB + 8);
        f32 constVal = lbl_8029DE60;

        *(s32 *) (sub + 0x88) = v0;
        *(s32 *) (sub + 0x8c) = v1;
        *(s32 *) (sub + 0x90) = v2;
        *(f32 *) (sub + 0x44) = constVal;
    }

    return 0;
}
