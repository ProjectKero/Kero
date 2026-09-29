#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AddPlayerSlotFloatDelta.h"
#include "game/GameState.h"
#include "game/IndexedElementArray.h"
#include "game/MTRandom.h"
#include "game/fn_80022108.h"
#include "game/fn_800224DC.h"
#include "game/fn_8003ED64.h"
#include "game/fn_80040FEC.h"

extern const f32 lbl_8029CAD4; /* 0.0f */

/**
 * @note Address: 0x80022108
 * @note Size: 0x164
 * @note Match: 100% (fuzzy)
 *
 * Resets the walker state at `actor->extraData` for a new launch: clears
 * +0x44, sets +0x45 to the byte at +0x25 of the record at +0x118 plus a
 * random bit, keeps the actor's position at +0xEC and the sub-record's
 * position (+0x24) at +0xF8, then puts the actor's position in the
 * sub-record at +0x110 (+0x18), stores `arg2`/`arg3` in its +0x0/+0xC,
 * clears +0x8C, creates its element array (+0x78) on first use, has it
 * reset by fn_80040FEC (and fn_8003ED64 when that succeeds), clears +0x7E,
 * fires event 10 (9 when `flag` is set) on the actor, cancels pending level
 * event 9 and clears bit 0 of g_levelData's flags word (+0x4). Every caller
 * passes 0 for `flag`. Real struct names past the offsets used here are
 * unconfirmed - kept as raw offset casts like game/fn_800224DC.c.
 */
void fn_80022108(Actor *actor, s32 flag, f32 arg2, f32 arg3) {
    u8 *extra = (u8 *) actor->extraData;
    u8 *rec = *(u8 **) (extra + 0x110);

    extra[0x44] = 0;
    extra[0x45] = (u8) (*(u8 *) (*(u8 **) (extra + 0x118) + 0x25) + (MTRandomSmall() & 1));
    *(Vec *) (extra + 0xEC) = actor->pos;
    *(Vec *) (extra + 0xF8) = *(Vec *) (rec + 0x24);
    *(Vec *) (rec + 0x18) = actor->pos;
    *(f32 *) (rec + 0x0) = arg2;
    *(f32 *) (rec + 0xC) = arg3;
    *(f32 *) (rec + 0x8C) = lbl_8029CAD4;
    if (*(void **) (rec + 0x78) == NULL) {
        *(IndexedElementArray **) (rec + 0x78) = CreateIndexedElementArray(0xC, 0x100, 0x40);
    }
    if (fn_80040FEC(rec, rec + 0x54, 0) != 0) {
        fn_8003ED64(rec);
    }
    *(s16 *) (rec + 0x7E) = 0;
    fn_800224DC(actor, ((-flag | flag) >> 31) + 10);
    CancelPendingLevelEventId(9);
    *(u32 *) ((u8 *) g_levelData + 4) &= ~1;
}
