#ifndef _GAME_ACTOR
#define _GAME_ACTOR

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/**
 * Real fixed-size actor slot (0x80 bytes, confirmed ground truth via
 * game/AllocActorSlot.c's own `memset(s, 0, 0x80)` and its `<<7`
 * pool-stride bump-allocation math). Every actor comes from one shared
 * fixed-size pool (`g_scene->actorPool`) - this struct is the
 * common part every actor type shares; per-type polymorphic data lives
 * behind the `extraData` pointer instead (see game/ActorTree.c's own
 * per-type `extraSize` dispatch - 0 for most types, a fixed 0x120 for
 * type 8, a dynamic 0x84 for type 13 via GetActorType13ExtraDataSize.c -
 * confirming extraData is a genuinely per-type-sized, not fixed-layout,
 * allocation, not a struct field this header can enumerate). Several
 * offsets below (unk08/unk18/vecA/vecB) are real - repeatedly
 * read/written the same way across independent files - but their
 * semantic meaning isn't independently confirmed yet; the `pad`
 * ranges have no confirmed accessor found yet at all. `poolBackLink`
 * (+0x0C) and `freeListNext` (+0x1C) are two DIFFERENT fields, not one
 * dual-purpose one - AllocActorSlot.c reads/writes them at disjoint
 * offsets, so a freed slot's list linkage never overlaps the allocated
 * back-link. IMPORTANT: converting a raw offset-cast call site to real
 * struct-field access is not always codegen-neutral even when the
 * field identity is 100% correct - always verify each conversion with
 * a fresh rawdiff. If it regresses, don't just give up and revert to
 * raw casts - dig into the actual instruction diff first
 * (`elfutil.py diff ... --full`) to find the real cause; it is
 * sometimes fixable. Confirmed real case: game/SetSlotVec3Field.c's
 * SpawnLinkedChildActor regressed from TRUE 100% to 47 real diffs
 * when first converted via an added `Actor *parent = (Actor *) arg;`
 * local - the instruction diff showed retail keeping `parent` in r30/
 * `child` in r31 while the extra-local version swapped them. Declaring
 * the PARAMETER ITSELF as `Actor *` (not an internal cast-local)
 * reproduced retail's exact register assignment - TRUE 100%, no revert
 * needed. When a struct-typed local vs. a struct-typed PARAMETER
 * produces different codegen, prefer retyping the parameter directly.
 * When retyping a function to take `Actor *` directly, update every
 * call site to cast its argument to `(Actor *)` explicitly - never rely
 * on an implicit `void *` -> `Actor *` conversion (whether via a bare
 * `(void *)` cast or no cast at all).
 */
typedef struct Actor {
    void *next;         /* 0x00 - singly-linked actor-list next pointer (a different list than the pool free-list at +0xC) */
    u8 pad04[4];         /* 0x04 */
    s32 unk08;             /* 0x08 - forwarded as an opaque VM result word at its one confirmed read site (game/ActorEventHandlerCluster_800295B8.c's OpForwardExtraDataField0x8) - that site does no arithmetic/comparison on it, so it does NOT rule out a pointer interpretation; real type still open, see BindTextureFromNestedActorExtraDataField0x32_1's own actor+8 dereference */
    void *poolBackLink;      /* 0x0C - owning pool back-link, set to `pool` on alloc (AllocActorSlot.c) - NOT the free-list link, see freeListNext at +0x1C */
    u32 flags;                /* 0x10 - flags word, OR/AND-masked project-wide */
    u16 param2;                /* 0x14 - AllocActor's own `param2` argument, stored verbatim */
    u8 type;                    /* 0x16 - actor type (3-13), set by AllocActor */
    u8 subtype;                  /* 0x17 - 0xFF sentinel default (AllocActorSlot), cleared/overwritten per-type by AllocActor/CourseSelectStateInit */
    s16 unk18;                    /* 0x18 - template-derived signed value; >=0 sets flag bit 0x00800000 */
    union {
        u16 renderSlotBits;         /* 0x1A - bits 6-13 pack a render-slot index (`& ~0x3fc0` / `(slot<<6) & 0x3fc0`) */
        struct {
            u8 unk1A;
            u8 unk1B_hi : 2;
            u8 unk1B_lo : 6;        /* 0x1B low six bits - cleared on a copy (fn_8004E184) */
        };
    };
    void *freeListNext;              /* 0x1C - while freed, links to the next free slot (pool's own +0xC head walks this chain); meaning while allocated unconfirmed */
    Vec vecA;                         /* 0x20 - real Vec3 (confirmed via game/AllocRenderSlotFromKey.c's own 3-word block store); also independently read pairwise as unk24/unk30 (`unk30 - unk24`) to feed a per-type extraData field elsewhere - semantic meaning/name still unconfirmed */
    Vec vecB;                         /* 0x2C - real Vec3, same confirmation source as vecA above; semantic meaning still unconfirmed */
    Vec pos;                               /* 0x38 - world-space position Vec3 */
    Vec rot[3];                              /* 0x44..0x64 - rotation basis rows; rot[2] is the facing direction walkers move along, rot[0] = rot[1] x rot[2]; AllocActorSlot defaults it to identity */
    Vec scale;                                 /* 0x68 - scale, AllocActorSlot defaults to (1,1,1), AllocActor overrides for types 5/6 */
    void *extraData;                             /* 0x74 - per-type-sized polymorphic sub-object, see the struct-level comment above */
    void *callback;                                /* 0x78 - per-actor callback function pointer */
    u8 pad7c[4];                                    /* 0x7C - real total size is 0x80, no confirmed accessor for this tail yet */
} Actor;

#endif
