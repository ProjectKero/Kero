#include <dolphin/types.h>
#include "game/fn_80074248.h"
#include "game/Actor.h"
#include "game/AllocActor.h"
#include "game/RenderSlotFlags.h"

/**
 * @note Address: 0x80074248
 * @note Size: 0xA4
 *
 * Only caller (game/ActorEventHandlers_8002C040.c) passes `a` = an owner
 * Actor pointer (cast to `s32`, from `g_renderSlotHandleTable`) and `b` =
 * a position pointer (another render-slot actor's own `+0x38`, i.e. its
 * position) - both kept `s32` per the header's already-established
 * signature (the return value is likewise never dereferenced by the
 * caller, only stored into a record field).
 *
 * Allocates a new 3-byte actor (`AllocActor(3, a, -1)`), sets bit
 * 0x8000000 in `a`'s own `+0x10` flags word (confirmed via the real
 * `oris`, not `ori` - the constant's upper half), and initializes the new
 * actor's own subtype/extraData via
 * `InitCtxSubtypeAndAllocExtraData(newActor, 0x29)`. Stamps the fresh
 * extraData: copies `b`'s own 3 floats (a position) into `+0x28/+0x2c/
 * +0x30`, zeroes `+0x26` (u16) and `+0x22c` (u8), stores `a` itself
 * into `+0x34` (an owner back-pointer, same idiom as game/
 * fn_80052F14.c's own `+0x1c`), sets `+0x24` to 6 (initial state) and
 * `+0x39` to 2. Returns the new actor.
 *
 * The per-frame state machine this spawns into (state 6 is its own
 * pre-check gate) is game/fn_80074248.c's own sibling `fn_800742EC`/
 * `fn_80074548` pair (0x80074248's own address-contiguous neighbors,
 * 0x800742EC-0x800747FC) - NOT landed this pass: both reference 2
 * `.bss`-allocated runtime record arrays (`lbl_80263DEC`/
 * `lbl_80263DC8`, sizes 0x2C/0x24) whose producer (whatever fills
 * them) and exact per-entry layout are not yet identified, making a
 * confident transcription of their own 2 search loops premature.
 *
 * TRUE 100% Matching. The `+0x28/+0x2c` word pair copy needed a real
 * 8-byte struct-typed block move (retail loads both source words
 * before storing either, not interleaved) to reproduce exactly - same
 * lever as this project's own "load-both-then-store-both" struct-copy
 * idiom. Real struct/field names beyond the confirmed `Actor.flags`/
 * `Actor.extraData` fields are unconfirmed - kept as raw offsets, same
 * bar as this project's other sibling clusters (game/fn_80052F14.c).
 */
s32 fn_80074248(s32 a, s32 b) {
    Actor *newActor = AllocActor(3, (u32) a, -1);
    u8 *extra;

    *(u32 *) ((u8 *) a + 0x10) |= 0x8000000;
    InitCtxSubtypeAndAllocExtraData(newActor, 0x29);

    extra = (u8 *) newActor->extraData;
    {
        typedef struct { u32 a; u32 b; } U32Pair;

        *(U32Pair *) (extra + 0x28) = *(U32Pair *) ((u8 *) b + 0x0);
    }
    *(u32 *) (extra + 0x30) = *(u32 *) ((u8 *) b + 0x8);
    *(u16 *) (extra + 0x26) = 0;
    extra[0x22c] = 0;
    *(s32 *) (extra + 0x34) = a;
    extra[0x24] = 6;
    extra[0x39] = 2;

    return (s32) newActor;
}
