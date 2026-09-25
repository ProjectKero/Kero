#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/RenderEngine.h"
#include "game/SetupActorFogCurveParams.h"
#include "game/SetVec3Fields.h"
#include "game/ActorManager.h"
#include "game/ActorManagerViewportWidgetHelpers.h"
#include "game/AllocCounted1068ByteArray.h"
#include "game/AllocCounted128ByteArray.h"
#include "game/AllocCounted48ByteArray.h"
#include "game/AllocCounted64ByteArray.h"
#include "game/AllocCountedArray.h"
#include "game/AllocCountedWordArray.h"
#include "game/AllocStreamBuffer.h"
#include "game/AllocTaskManager.h"
#include "game/SetMessageChannelField0x1168.h"
#include "game/SetMessageChannelField0x116C.h"
#include "game/SetPoolNodeListHead.h"
#include "game/SetPoolNodeReleaseHook.h"
#include "game/fn_8012C524.h"
#include "game/fn_800AE208.h"
#include "game/PoolNodeReleaseHook.h"
#include "game/fn_8012D754.h"
#include "game/fn_8013B24C.h"

/* This function's own struct/field names are unconfirmed throughout, same
 * convention as game/MaybeResetActorManager.c (the g_actorManager teardown
 * counterpart this function's own alloc/setup pairs with 1:1 - see the
 * field-by-field cross-reference in this function's own comment below). */


/* Real signature confirmed via this function's own call site: `*poolPtr =
 * wordArrayPtr` - links the 0x400-slot/0x80-byte-stride actor pool
 * (allocated as MaybeAllocCounted128ByteArray(0x400) a few lines below,
 * the same object game/AllocActor.c pulls slots from and
 * game/ReleaseAllPoolNodesInArray.c bulk-releases) to a companion 0x200-
 * entry word array by storing the word array's own pointer into the
 * pool's own +0 field - previously undocumented (that field's role was
 * unconfirmed in game/AllocCounted128ByteArray.c's own comment). Already
 * independently landed byte-exact, see game/sweep/sweep_8012C524.c. */

/* Allocates a `count*0xC4+0x14`-byte object: a 0x14-byte header (count at
 * +0, `count*4` at +8, a pointer to a 2nd sub-array at +0x10 computed as
 * `this+count*0x24+0x14`) followed by 2 back-to-back sub-arrays sharing
 * one allocation - a `count`-element, 0x24-byte-stride array right after
 * the header, then a `count`-element, 0xA0-byte-stride array at the
 * pointer stored in +0x10 (0xC4 == 0x24+0xA0, confirmed by the total-size
 * formula). Stored at g_actorManager+0x50 below; its release counterpart
 * (already independently landed, see game/sweep/sweep_8012D744.c) only
 * clears its own +4/+0xC fields back to 0, never frees the backing
 * buffer itself - a reset-in-place, not a teardown. Real struct/field
 * names/purpose of the 2 sub-arrays unconfirmed. */

/* Allocates a `count*4+0x58`-byte object and stamps it with a fixed set
 * of small constant fields (+0/+1/+2 = 2/2/1, +4/+5/+6 = 4/2/3, +8 (s16)
 * = -1, +0xD/+0xE/+0xF = 0/0/1, +0x10/+0x11/+0x12 = 1/1/1, +0x40 = -1,
 * +0x44 = 0x30, +0x46 = 1, +0x47 = 0x85) plus a self-pointer at +0x48
 * and `count` itself at +0x54 - a per-slot descriptor/config block, not
 * a plain counted array. The `+8 == -1` (s16) field matches
 * game/ResetIndexedArraySlot.c's own MaybeResetIndexedArraySlot, which
 * resets that same object's +8 back to -1 and +0x50 to 0, and frees an
 * IndexedElementArray (game/GetIndexedElementPtr.c's struct family) held
 * at its own +0x4C if present - that array isn't allocated here (still
 * NULL from the initial memset until first use), matching
 * MaybeResetIndexedArraySlot's job of being able to reset an
 * already-in-use slot back to this same freshly-allocated baseline.
 * Stored at g_actorManager+0x64 below. Real struct/field names/meaning
 * of the small constants unconfirmed. */

#include "game/fn_8012CEC0.h"

/* Real, confirmed shared (0,0,0)/(0,1,0) constants - see
 * game/MaybeResetActorManager.c's own comment for the ground-truth-disasm
 * confirmation (this function's own fn_8012CEC0 call site is
 * byte-identical to that one, just operating on a freshly allocated
 * `sub` instead of a reset one). */
extern Vec lbl_8014C9D0;
extern Vec lbl_8014C9DC;

extern f32 lbl_8029ECE4;
extern f32 lbl_8029ECF0;
extern f32 lbl_8029ECF4;
extern f32 lbl_8029ECF8;
extern f32 lbl_8029ECFC;
extern f32 lbl_8029ED00;
/* 4 more real f32 globals, only referenced by this function's own
 * fn_8013B24C call - now confirmed via game/fn_8013B24C.c's own body
 * as that function's real c/d/e/f/g default params (TrackedObj's own
 * paramC/D/E/F/G fields, game/TrackedObj.h) - individual values not
 * independently read from the DOL this pass, just declared with the
 * correct type/register-load shape. */
extern f32 lbl_8029ED04;
extern f32 lbl_8029ED0C;
extern f32 lbl_8029ED10;
extern f32 lbl_8029ED14;

/* Real signature/purpose unconfirmed - only ever referenced here by its
 * address (never called), to register as a callback via
 * SetPoolNodeReleaseHook below. */

/**
 * @note Address: 0x800AD8F8
 * @note Size: 0x26C
 * @note Match: 73.19% (fuzzy)
 *
 * The actor manager's own constructor - sole caller is game/MainLoop.c
 * (`g_actorManager = fn_800AD8F8()`), and its every step is the exact
 * allocating counterpart of game/MaybeResetActorManager.c's own
 * releasing steps (confirmed field-by-field, both functions built from
 * the same ground-truth disasm read):
 *
 *   field   alloc (here)                          release (MaybeResetActorManager)
 *   +0x44   MaybeAllocCounted1068ByteArray(4)      fn_80135088
 *   +0x48   MaybeAllocCounted128ByteArray(0x400)   MaybeReleaseAllPoolNodesInArray
 *           (the actor pool itself - AllocActor/AllocActorSlot pull
 *           slots from this exact array, confirmed via its own +0x48
 *           extern in game/AllocActor.c)
 *   +0x4C   MaybeAllocCountedWordArray(0x200)      fn_8012A53C
 *   +0x50   fn_8012D754(0x200)                     fn_8012D744
 *   +0x54   AllocCounted64ByteArray(0x200)    fn_8012DC34
 *   +0x58   MaybeAllocCountedArray(0x40)           ZeroSubObjectField4
 *   +0x5C   AllocStreamBuffer()                (no release counterpart found)
 *   +0x60   MaybeAllocCounted48ByteArray(0x80)     ResetRenderSlotLookupTable
 *   +0x64   fn_800AE208(0x40)                      MaybeResetIndexedArraySlot
 *
 * Also calls MaybeAllocTaskManager(0x50) (result not stored in
 * g_actorManager - it owns its own global state), links the pool array
 * to its companion word array via fn_8012C524(pool, words) (see that
 * extern's own comment - previously-undocumented role of the pool's own
 * +0 field), registers PoolNodeReleaseHook as the shared pool-node release hook
 * and `g_actorManager+0x10` as the shared pool-node list head (the same
 * 2 globals game/PoolNodeList.c/ReleasePoolNode.c read), and forwards
 * the +0x50/+0x54 array pointers into the message-channel globals via
 * MaybeSetMessageChannelField0x1168/116C.
 *
 * Finally builds a default full-viewport render/UI widget sub-struct at
 * `g_actorManager+0x70` (identical call sequence to
 * MaybeResetActorManager's own tail section - see that file's comment
 * for the full breakdown) and copies it verbatim 3 more times, to
 * `+0x410`/`+0x7B0`/`+0xB50` (each 0x3A0 bytes further, filling the
 * whole 0xEF0-byte allocation exactly: 0x70 header + 4*0x3A0 = 0xEF0) -
 * almost certainly one such widget per player slot in this 4-player
 * game (see game/GameSystem.c's own `ClearPadSlotFlags`'s 4-iteration
 * loop for the same "4 of something" shape elsewhere in this project).
 *
 * NonMatching: was 85/174 instructions differing (elfutil.py diff_symbol).
 * Every call/global/field-offset present and in the right order (confirmed
 * via the field-by-field cross-reference above and by matching
 * MaybeResetActorManager's own already-validated tail section
 * instruction-for-instruction). Two named residuals:
 *
 * 1. REGISTER TIE-BREAK (`am`/`sub` swap r30<->r31) - FIXED 2026-09-05.
 *    Declaring `sub` before `am` (zero other changes) flips MWCC's saved-
 *    register assignment to match retail exactly (`am`->r30, `sub`->r31) -
 *    the standard "declaration order controls register assignment"
 *    lever. Closed 85->49/174 instructions, verified via raw_bytes_match
 *    (92->62 raw diffs, all of the register-swap class gone).
 *
 * 2. -O4 INSTRUCTION SCHEDULING (remaining 49/174) - attempted, not closed.
 *    Retail hoists the ENTIRE fn_8012CEC0 Vec-by-value argument setup (load
 *    lbl_8014C9D0/lbl_8014C9DC's 6 words, stage them at r1+0x8..0x1c) to
 *    run immediately after `sub` is computed (right after `*(am+0xC) =
 *    am+0x70`), BEFORE the `memset(sub, 0, 0x3A0)` and
 *    `GetViewportRect(rect)` calls that textually precede it in this
 *    source and in the real fn_8012CEC0 call's own position - a genuine
 *    cross-call global list-scheduling hoist (the staged stack slots don't
 *    alias anything memset/GetViewportRect touch, so the scheduler is
 *    free to move the independent loads/stores earlier, without moving the
 *    actual `bl fn_8012CEC0` call itself). Two classes of attempt, neither
 *    reproduced it:
 *    - Manual: introducing local `Vec` temps (`zero = lbl_8014C9D0; up =
 *      lbl_8014C9DC;`) assigned right after computing `sub` (mirroring the
 *      textual-earlier hint) added a real extra by-value copy instead of
 *      hoisting the existing one - regressed to 97/172 (664 vs retail's
 *      620 bytes). The same temps assigned immediately before the
 *      fn_8012CEC0 call (no textual move) compiled byte-identical to the
 *      bare-global form - confirms MWCC ties this specific load-and-stage
 *      sequence to the call site itself here, not to source position of a
 *      plain assignment statement. (Sibling MaybeResetActorManager.c hit
 *      the same family of issue from the opposite direction: hoisting its
 *      own zero/up locals to function-top made things worse, and
 *      scoping them back down to right-before-use is what fixed THAT
 *      function - scoping later, not earlier, was the right lever there.)
 *    - decomp-permuter (single-function base.c, ~23,700 iterations across
 *      2 runs, 12-20 threads): the only candidates scoring below the 3535
 *      base (2400, 2520, 2975, 3390, 3400, 3405, 3530) all worked by
 *      relocating the actual `fn_8012CEC0(...)` CALL STATEMENT itself
 *      earlier in the function (in the 2400/2520 cases, even before `sub`
 *      is assigned - reading it uninitialized) rather than just the
 *      independent load/stage sequence - a real call-order/UB change the
 *      permuter's difflib-based scorer can't distinguish from a legitimate
 *      reorder (it charges a moved statement a flat "reorder" cost
 *      regardless of what it dragged along), not a real fix. Rejected all
 *      of them - this file's own call order was independently confirmed
 *      correct via ground-truth disasm (see field-by-field table above).
 *    Genuine -O4 cross-call scheduling gap, not a source-shape bug -
 *    left as the accepted residual, same class as
 *    MaybeResetActorManager.c's own un-chased tail-section gap.
 */
ActorManager *InitActorManager(void) {
    void *sub;
    ActorManager *am = (ActorManager *) GameHeapAlloc(0xEF0);
    f32 rect[6];

    if (am != NULL) {
        memset(am, 0, 0xEF0);

        am->actorPool = MaybeAllocCounted128ByteArray(0x400);
        am->shapeTable = (void *) MaybeAllocCountedWordArray(0x200);
        am->field0x50 = fn_8012D754(0x200);
        am->spawnRecordTable = MaybeAllocCountedArray(0x40);
        am->field0x54 = (void *) AllocCounted64ByteArray(0x200);
        am->streamBuffer = AllocStreamBuffer();
        am->eventRecords = (ActorEventRecord *) MaybeAllocCounted1068ByteArray(4);
        am->renderSlotLookupTable = (void *) MaybeAllocCounted48ByteArray(0x80);
        am->slotDescriptorBlock = fn_800AE208(0x40);
        MaybeAllocTaskManager(0x50);

        am->trackedObj = fn_8013B24C(6, 8, lbl_8029ED04, lbl_8029ED04, lbl_8029ED14, lbl_8029ED0C, lbl_8029ED10);

        fn_8012C524((s32 *) am->actorPool, (s32) am->shapeTable);

        SetPoolNodeReleaseHook((s32) PoolNodeReleaseHook);
        SetPoolNodeListHead((s32) &am->poolNodeListHead);
        MaybeSetMessageChannelField0x1168((s32) am->field0x50);
        MaybeSetMessageChannelField0x116C((s32) am->field0x54);

        memset(&am->widgets[0], 0, 0x3A0);
        am->primaryWidget = &am->widgets[0];
        sub = am->primaryWidget;
        memset(sub, 0, 0x3A0);

        GetViewportRect(rect);
        fn_8012D4A0(sub, (s32) rect[2], (s32) rect[3],
            (s32) (rect[2] * lbl_8029ECF4), (s32) (rect[3] * lbl_8029ECF4), lbl_8029ECF0);
        fn_8012D48C(sub, 0, 0x00FFFFFF, lbl_8029ECF8, lbl_8029ECFC);
        fn_8012D284(sub);
        fn_8012D274((f32 *) sub, lbl_8029ECE4, lbl_8029ECE4, lbl_8029ED00);
        SetupActorFogCurveParams(sub);
        {
            /* fn_8012CEC0's 3rd/4th args are genuinely passed BY VALUE at
             * this call site - see game/MaybeResetActorManager.c's own
             * comment. Real canonical signature (game/fn_8012CEC0.h) is
             * plain pointers, matching this function's own confirmed
             * prologue. */
            Vec vC = lbl_8014C9D0;
            Vec vD = lbl_8014C9DC;

            fn_8012CEC0(sub, sub, &vC, &vD);
        }
        fn_8012D1A0(sub, (u8 *) sub + 0x90);
        fn_800BDA6C(sub);

        memcpy(&am->widgets[1], &am->widgets[0], 0x3A0);
        memcpy(&am->widgets[2], &am->widgets[0], 0x3A0);
        memcpy(&am->widgets[3], &am->widgets[0], 0x3A0);
    }

    return am;
}
