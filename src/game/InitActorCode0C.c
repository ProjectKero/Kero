#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/RenderSlotFlags.h"
#include "game/MTRandomFloat.h"

extern const f32 kThreePointZero; /* 3.0f */
extern const f32 kNegativeOnePointZero; /* -1.0f */
extern const f32 kTenPointZero; /* 10.0f */
extern const f32 kTwoPointZero; /* 2.0f */

/**
 * @note Address: 0x8004C2B4
 * @note Size: 0x140
 * @note Match: 100% (fuzzy)
 *
 * Calls InitCtxSubtypeAndAllocExtraData(arg1, ACTOR_CODE_0C), then initializes arg1's own +0x74 substruct:
 * clears +0x1C, caches arg0/arg2/farg0/farg1 into +0x24/+0x2C/+0x34/+0x38,
 * sets fixed +0x3C/+0x40 constants (3.0f/-1.0f), copies 3 f32 fields from
 * arg0 (+0x38/+0x3C/+0x40 -> +0x44/+0x48/+0x4C), and sets +0x50 to
 * `10.0f*MTRandomFloat+2.0f`. ORs flag bits into both arg0's and arg1's own
 * +0x10 flags words, then selects a fixed ARGB color constant for +0x30 based
 * on arg0's own +0x74 substruct's own +0x78 u16 field (11/12/15, else a
 * default). Returns arg1. Real struct/field names and function name
 * unconfirmed.
 */
void *InitActorCode0C(void *arg0, void *arg1, s32 arg2, f32 farg0, f32 farg1) {
    void *sub;
    void *outer;
    u16 kind;

    outer = *(void **) ((u8 *) arg0 + 0x74);
    InitCtxSubtypeAndAllocExtraData(arg1, ACTOR_CODE_0C);
    sub = *(void **) ((u8 *) arg1 + 0x74);
    *(s8 *) ((u8 *) sub + 0x1C) = 0;
    *(void **) ((u8 *) sub + 0x24) = arg0;
    *(s32 *) ((u8 *) sub + 0x2C) = arg2;
    *(f32 *) ((u8 *) sub + 0x34) = farg0;
    *(f32 *) ((u8 *) sub + 0x38) = farg1;
    *(f32 *) ((u8 *) sub + 0x3C) = kThreePointZero;
    *(f32 *) ((u8 *) sub + 0x40) = kNegativeOnePointZero;
    *(f32 *) ((u8 *) sub + 0x44) = *(f32 *) ((u8 *) arg0 + 0x38);
    *(f32 *) ((u8 *) sub + 0x48) = *(f32 *) ((u8 *) arg0 + 0x3C);
    *(f32 *) ((u8 *) sub + 0x4C) = *(f32 *) ((u8 *) arg0 + 0x40);
    *(f32 *) ((u8 *) sub + 0x50) = kTenPointZero * MTRandomFloat() + kTwoPointZero;
    *(s32 *) ((u8 *) arg0 + 0x10) |= 0x40;
    *(s32 *) ((u8 *) arg1 + 0x10) |= 4;
    kind = *(u16 *) ((u8 *) outer + 0x78);
    switch (kind) {
    case 11:
        *(s32 *) ((u8 *) sub + 0x30) = 0x821432FF;
        break;
    case 12:
        *(s32 *) ((u8 *) sub + 0x30) = 0xC3C6C8FF;
        break;
    case 15:
        *(s32 *) ((u8 *) sub + 0x30) = 0x464646FF;
        break;
    default:
        *(s32 *) ((u8 *) sub + 0x30) = 0x148232FF;
        break;
    }
    return arg1;
}
