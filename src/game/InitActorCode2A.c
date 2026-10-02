#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/InitActorCode2A.h"
#include "game/Actor.h"
#include "game/AllocActor.h"
#include "game/RenderSlotFlags.h"

/**
 * @note Address: 0x80074248
 * @note Size: 0xA4
 *
 * Only caller (game/ActorEventHandlers_8002C040.c) passes an owner Actor
 * from `g_actorTable` and another render-slot actor's position.
 *
 * Allocates a new 3-byte actor (`AllocActor(3, owner, -1)`), sets bit
 * 0x8000000 in the owner's flags word (confirmed via the real
 * `oris`, not `ori` - the constant's upper half), and initializes the new
 * actor's own subtype/extraData via
 * `InitCtxSubtypeAndAllocExtraData(newActor, ACTOR_CODE_29)`. Stamps the fresh
 * extraData: copies `pos`'s 3 floats into `+0x28/+0x2c/
 * +0x30`, zeroes `+0x26` (u16) and `+0x22c` (u8), stores `owner` itself
 * into `+0x34` (an owner back-pointer, same idiom as game/
 * HitActorCode13.c's own `+0x1c`), sets `+0x24` to 6 (initial state) and
 * `+0x39` to 2. Returns the new actor.
 *
 * The per-frame state machine this spawns into (state 6 is its own
 * pre-check gate) is game/InitActorCode2A.c's own sibling `TickActorCode2A`/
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
 * bar as this project's other sibling clusters (game/HitActorCode13.c).
 */
Actor *InitActorCode2A(Actor *owner, const Vec *pos) {
    Actor *newActor = AllocActor(3, (u32) owner, -1);
    u8 *extra;

    owner->flags |= 0x8000000;
    InitCtxSubtypeAndAllocExtraData(newActor, ACTOR_CODE_29);

    extra = (u8 *) newActor->extraData;
    {
        typedef struct { u32 a; u32 b; } U32Pair;

        *(U32Pair *) (extra + 0x28) = *(const U32Pair *) pos;
    }
    *(u32 *) (extra + 0x30) = *(const u32 *) &pos->z;
    *(u16 *) (extra + 0x26) = 0;
    extra[0x22c] = 0;
    *(Actor **) (extra + 0x34) = owner;
    extra[0x24] = 6;
    extra[0x39] = 2;

    return newActor;
}
