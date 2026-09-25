#include <dolphin/types.h>
#include "game/fn_8004FA08.h"

extern void *g_levelData;
extern f32 lbl_8029D8B4; /* real .sdata2 float constant, real value/purpose
                           * unconfirmed. */
extern f32 lbl_8029D858; /* real .sdata2 float constant - same symbol
                           * game/fn_8004F6A4.c's own sibling sub-object
                           * (a DIFFERENT offset, +0x6c not +0x74) also
                           * stores into one of its own float fields. */

/**
 * @note Address: 0x8004FA08
 * @note Size: 0x58
 * @note Match: 70.45% (fuzzy)
 *
 * If `g_levelData->0x2A0` (the same "maybe absent" pointer game/
 * fn_8004F678.c's own doc comment documents) is NULL, returns 0.
 * Otherwise, into that pointer's own +0x6c sub-object (a sibling of
 * game/fn_8004F6A4.c's own +0x74 sub-object, same outer struct):
 * copies `actor`'s own +0x38/+0x3c/+0x40 position fields into the
 * sub-object's own +0x88/+0x8c/+0x90 fields, stores fixed constants
 * into its own +0x44/+0x48 float fields, clears bit 0x4 of its own
 * +0x18 flags word, and returns 1. Was previously unclaimed; confirmed
 * 1 real caller (game/SwingAndYAxisMovementStates.c). Real struct/
 * field names beyond the confirmed g_levelData->0x2A0 outer offset
 * unconfirmed - kept as raw offsets.
 */
s32 fn_8004FA08(void *actor) {
    u8 *outer = *(void **) ((u8 *) g_levelData + 0x2A0);

    if (outer != NULL) {
        u8 *inner = *(void **) (outer + 0x6c);
        u8 *a = (u8 *) actor;
        f32 constA = lbl_8029D8B4;
        f32 constB = lbl_8029D858;

        *(s32 *) (inner + 0x88) = *(s32 *) (a + 0x38);
        *(s32 *) (inner + 0x8c) = *(s32 *) (a + 0x3c);
        *(s32 *) (inner + 0x90) = *(s32 *) (a + 0x40);
        *(f32 *) (inner + 0x44) = constA;
        *(u16 *) (inner + 0x18) &= ~0x4;
        *(f32 *) (inner + 0x48) = constB;

        return 1;
    }

    return 0;
}
