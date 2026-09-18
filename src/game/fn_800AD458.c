#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <string.h>
#include "m2c_macros.h"
#include "dolphin/gx/GXMisc.h"
#include "dolphin/gx/GXTexture.h"
#include "game/AllocNextZeroedTableEntry.h"
#include "game/fn_80134D70.h"
#include "game/SetupActorFogCurveParams.h"
#include "game/fn_800AD458.h"
#include "game/fn_8013AFCC.h"
#include "game/ActorManagerViewportWidgetHelpers.h"
#include "game/PoolNodeList.h"
#include "game/AllocAndInitAabbObject.h"
#include "game/fn_800B2058.h"
#include "game/ResolveCourseHandle.h"
#include "game/fn_800A9A04.h"
#include "game/fn_800A9E1C.h"
#include "game/fn_800AD1C4.h"
#include "game/fn_8013A4D4.h"
#include "game/fn_8013B0A4.h"
#include "game/ResolvedCourseHandle.h"

extern f32 lbl_8029ED04;
extern f32 lbl_8029ED08;
extern f32 lbl_8029ED0C;
extern f32 lbl_8029ED10;

/* Real 0x48-byte struct-assignment idiom, not a memcpy() call - MWCC
 * compiles a plain struct copy of this size to a real ctr/lwz-lwzu/
 * stw-stwu paired-word loop, matching retail exactly; an explicit
 * memcpy() call compiles to a real `bl memcpy` instead, which also
 * forces the destination pointer into a needlessly-preserved register
 * across the call (retail keeps it live in r3 the whole time since
 * there's no real call in between). */
typedef struct {
    u8 raw[0x48];
} Blob0x48;

static inline void CopyBlob0x48(void *dst, void *src) {
    M2C_FIELD(dst, Blob0x48 *, 0) = M2C_FIELD(src, Blob0x48 *, 0);
}

/**
 * @note Address: 0x800AD458
 * @note Size: 0x284
 * @note Match: 95.77% (fuzzy)
 *
 * Confirmed caller: MaybeInitPicwickState (game/PicwickState.c), passing
 * `(actorManager, g_stateAssetTable + 4, 0, 0)` - so `arg2`/`arg3` are both
 * inert at that call site (the whole `arg2`-gated node-walk block and
 * the `arg3` function-pointer call are skipped there). `arg1` is never
 * read directly in this function's own body, but stays live in r4 into
 * the call to ResolveCourseHandle below, which takes it as its own real
 * `tableEntry` parameter (game/ResolveCourseHandle.c, forwarded to
 * LoadDvdAssetEntry) - genuinely used, not dead. Every real caller
 * passes `g_stateAssetTable + N` as `arg1`.
 *
 * Real logic, in order:
 * 1) Zeroes actorManager's own +0x14/+0x18/+0x20/+0x24 fields and calls
 *    ResolveCourseHandle(actorManager, arg1) (now landed - see game/ResolveCourseHandle.c;
 *    the real per-course/state "resolve the raw DVD blob into
 *    g_resolvedCourseHandle, then build every actorManager-side table
 *    derived from it" step).
 * 2) For each of g_resolvedCourseHandle's first 3 `themeRecords` entries
 *    (0x48-byte stride) whose own `active` flag is set: resolves an object
 *    via AllocNextZeroedTableEntry(actorManager->0x58), and if found, copies the WHOLE
 *    0x48-byte entry (active flag included) into it and ORs 0x8000 into
 *    the copied object's own +0x44 field.
 * 3) Copies g_resolvedCourseHandle's own `field6C` field into
 *    actorManager->0x8.
 * 4) If actorManager->0x40 (used throughout this function as an opaque
 *    pointer/handle, not a plain bool, despite the non-null checks) is
 *    set: calls fn_8013B0A4 with that handle, 2 ints, and 5 shared
 *    float constants: then, for up to 5 slots (bounded by
 *    g_resolvedCourseHandle's own `slotCount` field), calls fn_8013A4D4
 *    per-slot with a u16 pulled from g_resolvedCourseHandle's own
 *    `slotIds` array; finally calls fn_8013AFCC with that same handle and
 *    a bool derived from whether `slotCount` was itself non-zero.
 * 5) If g_resolvedCourseHandle's own `field50` signed halfword is >= 0:
 *    calls the already-landed fn_80134D70 (game/fn_80134D70.h) with
 *    actorManager->0x44 as `a` and that SAME `field50` halfword as `b` -
 *    never explicitly reloaded between the `>= 0` gate check and the
 *    `bl` since it's still live in the right register (the same "value
 *    stays live across the branch, no reload" idiom this project's own
 *    game/TickChampionActorManagerFrame.c doc comment documents for its
 *    sibling `owner` check).
 * 6) If `arg3` is non-zero, calls it as a bare function pointer.
 * 7) If `arg2` is non-zero: walks a singly-linked node list rooted at
 *    `actorManager->0x10`'s own +0x8 field (next pointer at each node's
 *    own +0x4), and for every node whose own +0x16 state byte == 3 and
 *    whose own +0x10 flags word does NOT have bit 0x20000000 set:
 *    allocates (once per call, lazily) a shared "owner" object via the
 *    already-landed AllocAndInitAabbObject, attaches it to the node's own +0x74
 *    field, stamps its own +0x2D8 field with actorManager->0x4C, ORs
 *    0x80000000 into the node's own +0x10 flags and sets its own +0x16
 *    state to 7, then calls fn_800A9E1C(owner, node) - on subsequent
 *    matching nodes (owner already allocated), instead calls
 *    fn_800A9E1C(owner, node) followed by
 *    MaybeReleasePoolNode(actorManager->0x48, node) (real minimal
 *    signature, game/ReleasePoolNode.c). After the walk, calls
 *    fn_800A9A04(owner) if one was ever allocated, and stores it (or
 *    NULL) into actorManager->0x1C. If `arg2` is 0, actorManager->0x1C
 *    is simply cleared instead.
 * 8) If actorManager->0x10 is non-NULL, calls the still-undecompiled
 *    fn_800AD1C4(actorManager).
 * 9) Calls fn_800B2058(actorManager->0x48), then the already-landed
 *    fn_8012D48C (real 5-arg signature, game/sweep/sweep_8012D48C.c)
 *    with (actorManager->0xC, 0, 0xFFFFFF, g_resolvedCourseHandle's own
 *    `field148`/`field14C` floats), then SetupActorFogCurveParams(actorManager->0xC) (game/
 *    SetupActorFogCurveParams.c) again - the SAME "player" sub-object
 *    MaybeInitPicwickState's own caller re-runs SetupActorFogCurveParams on right
 *    after this function returns.
 * 10) Finishes with GXInvalidateVtxCache/GXInvalidateTexAll.
 *
 * NonMatching, 42/164 instruction mismatches (652 vs retail's 644
 * bytes). Two independent, unrelated gaps:
 *
 * 1) Steps 1-2's record-copy loop setup: retail's one-time setup uses 3
 *    registers - a `base` pointer (r31, computed once, never reused
 *    after this point) explicitly `mr`'d into a second, separate `rec`
 *    register (r26, the one actually incremented by 0x48 each
 *    iteration) - while our compile collapses `base` and `rec` into a
 *    single register, since nothing here keeps the original base
 *    pointer alive after `rec`'s first assignment, letting MWCC's
 *    copy-propagation elide the `mr` retail keeps. A separate
 *    `u8 *recBase` local used only to initialize `rec` once, and a
 *    genetic decomp-permuter run, both tried with zero effect. Every
 *    field offset/argument confirmed correct via full instruction diff;
 *    the gap is purely which register MWCC assigns to an otherwise-dead
 *    loop-invariant base pointer.
 *
 * 2) Step 4's fn_8013AFCC call: its real callee storage is s8
 *    (game/fn_8013AFCC.h, confirmed byte-exact), but this call site's
 *    2nd arg is a bare `!=` comparison result - with the real s8
 *    prototype in scope, MWCC inserts a real narrowing op at the call
 *    boundary that retail's own compile doesn't have (confirmed: no
 *    portable C rewrite at this call site removes it, since the
 *    narrowing is forced by the real parameter type, not by how the
 *    argument expression is written). Declaring a competing local
 *    extern with a wider type here would hide the real callee signature
 *    and was rejected - the header stays honest, this stays open.
 */
void fn_800AD458(ActorManager *actorManager, void *arg1, s32 arg2, s32 arg3) {
    s32 i;
    u8 *rec;
    void *nextNode;
    void *node;
    void *owner;

    actorManager->spawnQueueAHead = NULL;
    actorManager->spawnQueueBHead = NULL;
    actorManager->field0x18 = NULL;
    actorManager->field0x14 = 0;
    ResolveCourseHandle(actorManager, arg1);

    for (i = 0; i < 3; i++) {
        rec = (u8 *) &g_resolvedCourseHandle.themeRecords[i];

        if (M2C_FIELD(rec, u32 *, 0) != 0) {
            void *obj = AllocNextZeroedTableEntry((s32) actorManager->spawnRecordTable);

            if (obj != NULL) {
                CopyBlob0x48(obj, rec);
                M2C_FIELD(obj, u32 *, 0x44) |= 0x8000;
            }
        }
    }
    actorManager->field0x08 = g_resolvedCourseHandle.field6C;

    if (actorManager->trackedObj != NULL) {
        fn_8013B0A4(actorManager->trackedObj, 6, 8, lbl_8029ED04, lbl_8029ED04, lbl_8029ED08,
                    lbl_8029ED0C, lbl_8029ED10);

        for (i = 0; i < 5 && i < g_resolvedCourseHandle.slotCount; i++) {
            fn_8013A4D4(actorManager->trackedObj, (s32) actorManager->field0x50, i,
                        g_resolvedCourseHandle.slotIds[i]);
        }
        fn_8013AFCC(actorManager->trackedObj, g_resolvedCourseHandle.slotCount != 0);
    }

    if (g_resolvedCourseHandle.field50 >= 0) {
        fn_80134D70((s32) actorManager->eventRecords, g_resolvedCourseHandle.field50, NULL, 0);
    }

    if (arg3 != 0) {
        ((void (*)(void)) arg3)();
    }

    if (arg2 != 0) {
        owner = NULL;
        node = M2C_FIELD(actorManager->poolNodeListHead, void **, 8);

        while (node != NULL) {
            nextNode = M2C_FIELD(node, void **, 4);

            if (M2C_FIELD(node, u8 *, 0x16) == 3 && !(M2C_FIELD(node, u32 *, 0x10) & 0x20000000)) {
                if (owner == NULL) {
                    owner = AllocAndInitAabbObject();
                    M2C_FIELD(node, void **, 0x74) = owner;
                    M2C_FIELD(owner, s32 *, 0x2D8) = (s32) actorManager->shapeTable;
                    M2C_FIELD(node, u32 *, 0x10) |= 0x80000000;
                    M2C_FIELD(node, u8 *, 0x16) = 7;
                    fn_800A9E1C(owner, node);
                } else {
                    fn_800A9E1C(owner, node);
                    MaybeReleasePoolNode((s32) actorManager->actorPool, node);
                }
            }
            node = nextNode;
        }
        if (owner != NULL) {
            fn_800A9A04(owner);
        }
        actorManager->field0x1C = owner;
    } else {
        actorManager->field0x1C = NULL;
    }

    if (actorManager->poolNodeListHead != NULL) {
        fn_800AD1C4(actorManager);
    }
    fn_800B2058(actorManager->actorPool);
    fn_8012D48C(actorManager->primaryWidget, 0, 0xFFFFFF, g_resolvedCourseHandle.field148,
                g_resolvedCourseHandle.field14C);
    SetupActorFogCurveParams(actorManager->primaryWidget);
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
}
