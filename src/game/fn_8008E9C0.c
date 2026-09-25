#include <dolphin/types.h>
#include "game/fn_8008E9C0.h"
#include "game/InvokeMarkerCallbackA.h"

extern f32 lbl_8029E818; /* real .sdata2 float constant - the 3rd/extraFloat
                           * arg to PlaySfxAtPositionB, real value/purpose
                           * unconfirmed. */

/**
 * @note Address: 0x8008E9C0
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 *
 * Clears bit 0x8 of `a`'s own extraData substruct's +0x62 flags
 * field, stores `b` into that substruct's own +0x7c float field, then
 * plays sound 0x160 at `a`'s own +0x38 position via PlaySfxAtPositionB
 * (with a fixed extraFloat constant). Was previously unclaimed;
 * confirmed 1 real caller (game/ActorEventHandlerCluster_8002C040.c's
 * OpForwardValueAndFloat1). Real struct/field/sound-id names
 * unconfirmed - kept as raw offsets.
 */
void fn_8008E9C0(s32 a, f32 b) {
    u8 *ctx = (u8 *) a;
    u8 *extraData = *(void **) (ctx + 0x74);

    *(u16 *) (extraData + 0x62) &= ~0x8;
    *(f32 *) (extraData + 0x7c) = b;

    PlaySfxAtPositionB(0x160, ctx + 0x38, lbl_8029E818);
}
