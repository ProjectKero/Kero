#include <dolphin/types.h>
#include "game/fn_8008E9C0.h"
#include "game/InvokeMarkerCallbackA.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 lbl_8029E818; /* real .sdata2 float constant - the 3rd/extraFloat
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

#include "game/fn_8008EA04.h"

/**
 * @note Address: 0x8008EA04
 * @note Size: 0x68
 * @note Match: 99.15% (fuzzy)
 *
 * Blends `a`'s own extraData substruct's own +0x70/+0x78 paired-float
 * fields with `a`'s own +0x38/+0x40 fields, scaled by `c` and added
 * (`entry->0x70 * c + a->0x38`, `entry->0x78 * c + a->0x40`, paired-
 * single throughout), storing the results into `b`'s own extraData
 * substruct's own +0x20/+0x28 fields. Also stores `b` (the raw int
 * value) at `a`'s own extraData `+ idx*4 + 0x20`, and copies a halfword
 * from `b`'s own extraData+0x1c into `a`'s own extraData
 * `+ idx*2 + 0x4c` (idx is a running signed-byte counter at `a`'s own
 * extraData+0x64, incremented at the end). Confirmed via ground-truth
 * disasm. Was previously unclaimed, address-contiguous right after
 * this file's own function; confirmed 1 real caller (game/
 * ActorEventHandlerCluster_8002C040.c's OpForwardParams3_6). Real
 * struct/field names unconfirmed - kept as raw offsets.
 *
 * NonMatching: the scheduler swaps two of the paired-single loads (f2 and f0)
 * in the ASM block whichever order they are written in.
 */
void fn_8008EA04(register s32 a, register s32 b, register f32 c) {
    u8 *aBytes = (u8 *) a;
    u8 *extraData = *(void **) (aBytes + 0x74);
    s8 idx = (s8) extraData[0x64];
    u8 *bExtraData;

    ((s32 *) (extraData + 0x20))[idx] = b;

    bExtraData = *(void **) ((u8 *) b + 0x74);

#ifdef __MWERKS__ // clang-format off
    {
        register u8 *pExtraData = extraData;
        register u8 *pABytes = aBytes;
        register u8 *pBExtraData = bExtraData;
        ASM {
            psq_l      f3, 0x70(pExtraData), 0, 0
            psq_l      f1, 0x38(pABytes), 0, 0
            psq_l      f2, 0x78(pExtraData), 1, 0
            psq_l      f0, 0x40(pABytes), 1, 0
            ps_madds0  f3, f3, c, f1
            ps_madds0  f2, f2, c, f0
            psq_st     f3, 0x20(pBExtraData), 0, 0
            psq_st     f2, 0x28(pBExtraData), 1, 0
        }
    }
#endif // clang-format on

    idx = (s8) extraData[0x64];
    ((s16 *) (extraData + 0x4c))[idx] = *(s16 *) (bExtraData + 0x1c);
    /* deliberately using the same flat-offset expression shape as the
     * +0x20 store above, matching retail's own D-form addressing */

    extraData[0x64] = extraData[0x64] + 1;
}
