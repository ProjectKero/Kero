#include <dolphin/types.h>
#include "game/fn_8007CB70.h"
#include "game/Actor.h"

extern const f32 lbl_8029E378; /* real .sdata2 float constant, real value/purpose
                           * unconfirmed. */

/**
 * @note Address: 0x8007CB70
 * @note Size: 0x80
 * @note Match: 98.00% (fuzzy)
 *
 * NonMatching: MWCC's own -O4 scheduler reorders several of the
 * independent 2-ahead paired loads regardless of C source order (after
 * closing 28->16 mismatches by matching retail's own eager-constant-
 * load and 2-ahead load/store pairing shape) - 16/32-instruction
 * residual, accepted as an honest tiebreak.
 *
 * If `value` (an `Actor*`) is NULL, does nothing. Otherwise restores
 * the actor's own rotation matrix (+0x44..+0x64, `Actor.rot`) and
 * position (+0x38..+0x40, `Actor.posX/Y/Z`) from a 12-word cached
 * snapshot stored in its own extraData substruct at +0x28..+0x54 (the
 * rotation matrix's own 9 words first, then the 3 position words),
 * then resets the substruct's own +0x24 float to `lbl_8029E378` and
 * clears its own +0x20 byte. Was previously unclaimed; sole real
 * caller (game/ActorEventHandlerCluster_8002D488.c) already used the
 * pre-existing header's real signature. Real struct/field names past
 * the confirmed Actor fields unconfirmed - kept as raw offsets.
 */
void fn_8007CB70(s32 value) {
    Actor *actor = (Actor *) value;

    if (actor != NULL) {
        u8 *sub = (u8 *) actor->extraData;
        f32 constVal = lbl_8029E378;
        s32 w0, w1;

        w0 = *(s32 *) (sub + 0x28);
        w1 = *(s32 *) (sub + 0x2c);
        *(s32 *) ((u8 *) actor + 0x44) = w0;
        *(s32 *) ((u8 *) actor + 0x48) = w1;

        w1 = *(s32 *) (sub + 0x30);
        *(s32 *) ((u8 *) actor + 0x4c) = w1;

        w0 = *(s32 *) (sub + 0x34);
        w1 = *(s32 *) (sub + 0x38);
        *(s32 *) ((u8 *) actor + 0x50) = w0;
        *(s32 *) ((u8 *) actor + 0x54) = w1;

        w1 = *(s32 *) (sub + 0x3c);
        *(s32 *) ((u8 *) actor + 0x58) = w1;

        w0 = *(s32 *) (sub + 0x40);
        w1 = *(s32 *) (sub + 0x44);
        *(s32 *) ((u8 *) actor + 0x5c) = w0;
        *(s32 *) ((u8 *) actor + 0x60) = w1;

        w1 = *(s32 *) (sub + 0x48);
        *(s32 *) ((u8 *) actor + 0x64) = w1;

        w0 = *(s32 *) (sub + 0x4c);
        w1 = *(s32 *) (sub + 0x50);
        *(s32 *) ((u8 *) actor + 0x38) = w0;
        *(s32 *) ((u8 *) actor + 0x3c) = w1;

        w1 = *(s32 *) (sub + 0x54);
        *(s32 *) ((u8 *) actor + 0x40) = w1;

        *(f32 *) (sub + 0x24) = constVal;
        sub[0x20] = 0;
    }
}
