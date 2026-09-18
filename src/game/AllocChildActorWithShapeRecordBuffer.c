#include <dolphin/types.h>
#include "game/AllocActor.h"
#include "game/ActorManager.h"
#include "game/GameHeap.h"
#include "game/Actor.h"
#include "game/ActorType8ExtraData.h"

extern f32 lbl_8029D010;
extern f32 lbl_8029D014;

/* 8-byte-stride table at g_actorManager->shapeTable; reading `+8` off a
 * given index lands on the NEXT slot's own first field - same
 * table[idx+1].field0 idiom as AccumulateSweepAgainstFaceRecordList.c/
 * TestPointWithinScaledRadiusOfAabb.c/fn_800B3C44.c. */
typedef struct {
    s32 field0;
    u8 pad[4];
} TableEntry8;

/**
 * @note Address: 0x8002F628
 * @note Size: 0x2B0
 * @note Match: 70%
 *
 * Allocates a new 8-byte actor via AllocActor(8, ctx, -1) (the same
 * "linked helper actor" shape as game/fn_8002F4D0.c/
 * game/AllocActorWithBytes.c). If `ctx`'s own +0x16 byte reads 0xC,
 * links the new actor into ctx's OWN existing extra-data sub-struct
 * (ctx+0x74) at +0x18 (a child-actor back-pointer), copies ctx's own
 * +0x14 index into it twice (+0/+2), plus a couple of fixed defaults
 * (+4/+0xc/+0x10), and sets bit 0x04000000 in ctx's own +0x10 flags
 * word. Otherwise, redirects ctx's OWN +0x74 extra-data pointer to
 * point 0x10 bytes into the NEW actor's own extra-data instead (ctx
 * "borrows" a slice of the new actor's own sub-struct as its own extra-
 * data from now on), and sets bits 0x84000000 in ctx's +0x10 flags word
 * instead.
 *
 * Either way, then stamps the new actor's own extra-data sub-struct
 * (newActor+0x74) with a fixed batch of fields (a "type 0x12" tag at
 * +4, zeroed +0xc8/+0xcc, a repeated float constant at +0xc4, ctx's own
 * +0x14 index copied to +0x10/+0x12, zeroed +0x1c/+0x20), then re-reads
 * the SAME sub-struct pointer fresh (this project's established
 * re-fetch idiom - never cache a re-read pointer field even when the
 * value can't have changed, see fn_8002F4D0.c's own doc comment) to
 * stamp a second batch of fields (+5/+8/+0xc/+6/+0x28/+0x25/+0x24/+0x14).
 *
 * Looks up g_actorManager's own 8-byte-stride shape table at ctx's own
 * +0x14 index (table[idx+1].field0 - same idiom as
 * AccumulateSweepAgainstFaceRecordList.c/TestPointWithinScaledRadiusOfAabb.c/
 * fn_800B3C44.c) to find a variable-length record list: a +0xE u16
 * count, and a self-relative-offset-chained array of records starting
 * at +0x20 (each record's own +0x20 u32 is the BYTE OFFSET to the next
 * record, added to the record's own address - not a plain fixed
 * stride). Sums every record's own +0x1C u16 field and ORs every
 * record's own +0xC u16 field (masked to just bit 0x2) across the
 * whole list (retail auto-unrolls this as an 8-wide loop; reproduced
 * here as a plain `for`). If the sum is positive, allocates
 * `sum * (24 or 20)` bytes via GameHeapAlloc (24 if the OR'd mask has
 * bit 0x2 set, else 20) and stores the buffer pointer into whichever
 * sub-struct is NOW at ctx's own +0x74 (re-read fresh, so this targets
 * the redirected sub-struct in the "else" branch above) at +0xC, plus
 * the element size at +0x10 if the allocation succeeded. Returns the
 * newly allocated actor pointer.
 *
 * The new actor's own kind-0x12 extra-data sub-struct is now real
 * `ActorType8Kind12Data` field access (`include/game/ActorType8ExtraData.h`,
 * cross-referenced against sibling consumer game/fn_8002F4D0.c). `ctx`'s
 * own extra-data (`ctxExtra`/`dstExtra` in the body below) and the
 * meaning of ctx's own "type 0xC" byte remain unconfirmed - ctx's actual
 * actor type isn't known here, so its own extra-data struct can't be
 * named yet; kept as raw offset casts.
 *
 * Confirmed real single-argument signature via ground-truth disasm of
 * the function's own body: the incoming r4 (a second argument some
 * real callers - game/fn_8008CAB0.c, passing a literal 2 - set up) is
 * NEVER read here - r4 is overwritten (forwarded into AllocActor's own
 * 2nd arg slot as a copy of r3/ctx, not the incoming r4) before any
 * possible use. This is a genuine dead trailing argument some callers
 * happen to pass and others correctly omit, not a dropped-argument bug
 * - cross-checked against all 6 real call sites project-wide via
 * find_bl_callers against the retail DOL
 * (game/ActorEventHandlerCluster_8002C040.c,
 * game/InitActorExtraDataDefaults.c (MaybeInitActorExtraDataDefaults),
 * game/fn_8008CAB0.c, plus 3 more real single-argument call sites at
 * 0x80036fb8/0x80037b6c/0x800425dc/0x8004cf8c/0x8004cf98/0x800592d4/
 * 0x80059454/0x800595d4/0x8005ac4c/0x80060c20/0x80077770/0x8007777c/
 * 0x80077788/0x80077794 - every single one of the 17 total real `bl`
 * sites in the retail DOL sets up only r3).
 */
Actor *AllocChildActorWithShapeRecordBuffer(s32 arg) {
    void *actor = AllocActor(8, arg, -1);
    u8 kind = *(u8 *) ((u8 *) arg + 0x16);
    ActorType8Kind12Data *newExtra = (ActorType8Kind12Data *) *(void **) ((u8 *) actor + 0x74);
    TableEntry8 *table;
    u8 *entry;
    u8 *node;
    u16 count;
    s32 sum;
    s32 orMask;

    if (kind == 0xC) {
        u16 idx = *(u16 *) ((u8 *) arg + 0x14);
        u8 *ctxExtra = *(void **) ((u8 *) arg + 0x74);
        *(void **) (ctxExtra + 0x18) = actor;
        *(u16 *) (ctxExtra + 2) = idx;
        *(u16 *) (ctxExtra + 0) = idx;
        *(f32 *) (ctxExtra + 4) = lbl_8029D010;
        *(s32 *) (ctxExtra + 0xc) = 0;
        *(s32 *) (ctxExtra + 0x10) = 0;
        *(u32 *) ((u8 *) arg + 0x10) |= 0x04000000;
    } else {
        *(void **) ((u8 *) arg + 0x74) = (u8 *) newExtra + 0x10;
        *(u32 *) ((u8 *) arg + 0x10) |= 0x84000000;
    }

    sum = 0;
    orMask = 0;
    newExtra->kind = 0x12;
    newExtra->unkC8 = 0;
    newExtra->unkCC = 0;
    {
        /* Loaded once here and reused for every later same-value store in
         * this straight-line common section (matches retail's own f1
         * register reuse across all 3 of these writes) - distinct from
         * the SEPARATE lbl_8029D010 read inside the `kind == 0xC` branch
         * above, which only executes conditionally. */
        f32 constA = lbl_8029D010;
        u16 idx2;

        newExtra->unkC4 = constA;
        idx2 = *(u16 *) ((u8 *) arg + 0x14);
        newExtra->unk12 = idx2;
        newExtra->unk10 = idx2;
        newExtra->unk1C = 0;
        newExtra->unk20 = 0;

        {
            ActorType8Kind12Data *newExtra2 = (ActorType8Kind12Data *) *(void **) ((u8 *) actor + 0x74);
            newExtra2->unk5 = 0;
            newExtra2->unk8 = constA;
            newExtra2->unkC = lbl_8029D014;
            newExtra2->unk6 = 0x2000;
            newExtra2->unk28 = 0;
            newExtra2->unk25 = 0;
            newExtra2->unk24 = 0;
            newExtra2->unk14 = constA;
        }
    }

    table = (TableEntry8 *) g_actorManager->shapeTable;
    entry = (u8 *) (void *) (s32) table[*(u16 *) ((u8 *) arg + 0x14) + 1].field0;
    count = *(u16 *) (entry + 0xe);
    node = entry + 0x20;

    {
        s32 i;
        for (i = 0; i < (s32) count; i++) {
            orMask |= *(u16 *) (node + 0xc) & 2;
            sum += *(u16 *) (node + 0x1c);
            node += *(u32 *) (node + 0x20);
        }
    }

    if (sum > 0) {
        s32 elemSize = (orMask & 2) ? 0x18 : 0x14;
        void *buf = GameHeapAlloc(sum * elemSize);
        u8 *dstExtra = *(void **) ((u8 *) arg + 0x74);
        *(void **) (dstExtra + 0xc) = buf;
        if (buf != NULL) {
            *(s32 *) (dstExtra + 0x10) = elemSize;
        }
    }

    return (Actor *) actor;
}
