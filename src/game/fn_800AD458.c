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
 * @note Match: 96.42%
 *
 * Confirmed caller: MaybeInitPicwickState (game/PicwickState.c), passing
 * `(actorManager, g_stateAssetTable + 4, 0, 0)` - so `arg2`/`arg3` are both
 * inert at that call site (the whole `arg2`-gated node-walk block and
 * the `arg3` function-pointer call are skipped there).
 *
 * CORRECTED 2026-09-18: a prior pass of this comment claimed `arg1` was
 * "a genuinely dead parameter never read by this function body at all"
 * because r4 is never touched by any instruction INSIDE this function's
 * own body after the prologue - true, but the wrong scope: `arg1` is
 * still live in r4 at the call to ResolveCourseHandle below, and ground-truth
 * disasm of THAT function (now landed, see game/ResolveCourseHandle.c) confirms
 * it takes `arg1` as its own real 2nd parameter (`tableEntry`, forwarded
 * straight through to LoadDvdAssetEntry) - so `arg1` is genuinely used,
 * just one call away from where the earlier pass was looking. Every real
 * caller of THIS function passes `g_stateAssetTable + N` as `arg1`,
 * confirming it's a DVD asset-table entry pointer, not dead data.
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
 *    CORRECTED (was a real dropped-arg bug, not a stylistic no-op): a
 *    prior pass of this file assumed `b` was genuinely uninitialized
 *    because r4 is never explicitly reloaded between the `>= 0` gate
 *    check and the `bl` (confirmed via disasm), but r4 already holds
 *    exactly this value from the `lha r4, 0x50(r3)` a few instructions
 *    earlier - the subsequent `extsh.` only copies it into r0 to set
 *    the compare flags, r4 itself is left untouched - so retail's real
 *    `b` argument IS g_resolvedCourseHandle's own `field50` field, just
 *    never reloaded because it's still live in the right register (the same
 *    "value stays live across the branch, no reload" idiom this
 *    project's own game/TickChampionActorManagerFrame.c doc comment already documents for
 *    its sibling `owner` check).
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
 * Confirmed via m2c + ground-truth disasm cross-check
 * (build/GKREB2/asm/auto_01_800AC1A8_text.s): several real m2c bugs
 * fixed by hand -
 *   - fn_8012D48C's call here had a spurious 4th pointer argument
 *     (`&lbl_80262718`) m2c inferred from 2 float loads that were
 *     simply still live in f1/f2 going into the call, not real
 *     arguments - real signature is the already-confirmed 5-arg one.
 *   - fn_8013AFCC's 1st argument is `actorManager->0x40` itself (a
 *     pointer, matching its own already-confirmed `s8 *` signature),
 *     not a dereferenced/cast scalar as m2c guessed.
 *   - fn_8013B0A4's call here was missing its real 1st argument
 *     entirely (`actorManager->0x40`, still live in r3 from an earlier
 *     null-check) - m2c's guess started from what should be the 2nd
 *     argument.
 *   - the node-walk's first-time (`owner == NULL`) branch's
 *     fn_800A9E1C call had both arguments wrong (m2c produced
 *     `fn_800A9E1C(node, node->0x10 | 0x80000000)`); ground-truth
 *     disasm shows r3/r4 going into that `bl` are unclobbered since the
 *     new owner object was allocated and the node pointer was cached,
 *     i.e. the exact same `fn_800A9E1C(owner, node)` shape as the
 *     sibling (`owner != NULL`) branch's own already-correct call.
 *
 * UPDATED 2026-09-11: fixed the step-5 dropped-arg bug described above
 * (`b` was previously an uninitialized local, now the real +0x50 field
 * value). CORRECTED a follow-on claim from the same pass that this
 * compiled byte-identical to the pre-fix output and that the "648 vs
 * 644" gap was already-stale/unrelated - re-verified directly by
 * rebuilding the OLD (unusedArg) source through the real project
 * pipeline: it genuinely still compiles to 648 bytes/133 real word
 * diffs, and THIS fix is what closes it to the real 644 bytes/96 word
 * diffs, matching retail's real size exactly. A real, verified
 * improvement, not a no-op - just previously mis-attributed.
 *
 * NonMatching, 96/161 words differing (confirmed via direct retail-DOL
 * byte comparison): every step from the node-walk (7) onward is
 * register-for-register identical (confirmed via full instruction
 * diff after reordering this function's own local declarations to
 * match retail's register numbering) - the entire remaining gap is
 * steps 1-2's own record-copy loop setup. Wrapping the 0x48-byte
 * struct-assignment in the `CopyBlob0x48` static-inline helper above
 * (instead of a direct `M2C_FIELD` assignment at the call site) fixed
 * the original, larger LICM gap: it made MWCC hoist the copy loop's
 * word-pair count (`li r26, 9`) once above the whole 3-record loop and
 * reuse it across all 3 iterations, matching retail's shape and
 * closing 652 -> 648 bytes.
 *
 * What's left is a genuine register-tiebreak residual, not a logic
 * gap: retail's one-time loop setup uses 3 registers - a `base`
 * pointer (r31, computed once, never reused after this point) that
 * gets explicitly `mr`'d into a second, separate `rec` register (r26,
 * the one actually incremented by 0x48 each iteration) - while our
 * compile collapses `base` and `rec` into a single register (r27),
 * since nothing here keeps the original base pointer alive after
 * `rec`'s first assignment, letting MWCC's copy-propagation elide the
 * `mr` retail keeps. An explicit separate `u8 *recBase` local, used
 * only to initialize `rec` once before the loop, was tried by hand and
 * had zero effect (MWCC fully copy-propagated it away again - byte-
 * identical output). A real decomp-permuter run (genetic mode, `-j
 * 16`, ~36 minutes wall time, 748 tied-or-better candidates recorded,
 * 3 separate 240s stalls confirmed with no further improvement) never
 * found a mutation that both touches this record-copy loop and beats
 * the baseline score - every candidate that did touch the loop scored
 * strictly worse (505-645) than the best candidates found overall
 * (420-445, all of which are unrelated micro-rewrites elsewhere in the
 * function with zero effect on real bytes). Confirmed plateau: logic/
 * every field offset/argument is correct via full instruction diff;
 * the remaining gap is purely which register MWCC assigns to an
 * otherwise-dead loop-invariant base pointer.
 */
void fn_800AD458(ActorManager *actorManager, void *arg1, s32 arg2, s32 arg3) {
    extern void fn_8013AFCC(s8 *a, s32 b);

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

    if (actorManager->trackedVec3Obj != NULL) {
        fn_8013B0A4(actorManager->trackedVec3Obj, 6, 8, lbl_8029ED04, lbl_8029ED04, lbl_8029ED08,
                    lbl_8029ED0C, lbl_8029ED10);

        for (i = 0; i < 5 && i < g_resolvedCourseHandle.slotCount; i++) {
            fn_8013A4D4(actorManager->trackedVec3Obj, (s32) actorManager->field0x50, i,
                        g_resolvedCourseHandle.slotIds[i]);
        }
        fn_8013AFCC((s8 *) actorManager->trackedVec3Obj, g_resolvedCourseHandle.slotCount != 0);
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
