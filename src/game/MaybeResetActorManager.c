#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <game/GameHeap.h>
#include <string.h>
#include "game/RenderEngine.h"
#include "game/SetupActorFogCurveParams.h"
#include "game/SetVec3Fields.h"
#include "game/ActorManager.h"
#include "game/ActorManagerViewportWidgetHelpers.h"
#include "game/fn_800638D4.h"
#include "game/fn_800B9B20.h"
#include "game/fn_8012A53C.h"
#include "game/fn_8012DC34.h"
#include "game/ZeroSubObjectField4.h"
#include "game/fn_80135088.h"
#include "game/fn_80136408.h"
#include "game/fn_8013AFD4.h"
#include "game/ResetRenderSlotLookupTable.h"
#include "game/ReleaseAllPoolNodesInArray.h"
#include "game/ResetIndexedArraySlot.h"

/* Real shared (0,0,0)/(0,1,0) constants, passed by value to fn_8012CEC0 -
 * confirmed via ground-truth disasm (build/GKREB2/asm/game/
 * MaybeResetActorManager.s): retail loads these two named globals and
 * copies them onto the call's stack argument area right before the call,
 * not a locally-materialized zero/up literal. */
extern Vec lbl_8014C9D0;
extern Vec lbl_8014C9DC;


/* Real signatures unconfirmed for most of these - each one's arg count/types
 * are derived directly from this function's own call sites (freshly-loaded
 * registers right before each `bl`, not leftover values from a prior call's
 * return), same convention as every other first-time-decompile file in this
 * project. */
#include "game/ActorInitValueSecondHopTargets.h" /* ForwardToFn800CD028's real
                                         canonical signature is void(void) -
                                         ground-truth disasm confirms this
                                         call site sets up no argument either
                                         (r3 just happens to still hold
                                         actorManager as harmless leftover). */
#include "game/fn_8012CEC0.h"

extern f32 lbl_8029ECE4;
extern f32 lbl_8029ECF0;
extern f32 lbl_8029ECF4;
extern f32 lbl_8029ECF8;
extern f32 lbl_8029ECFC;
extern f32 lbl_8029ED00;

/**
 * @note Address: 0x800AD6DC
 * @note Size: 0x21C
 * @note Match: 66.49% (fuzzy)
 *
 * Called `fn_800AD6DC(g_actorManager)` from every top-level game state's
 * own exit routine (LevelStateExit.c, LevelState.c, PicwickState.c,
 * ShopState.c, ScorecardState.c, BottleCapState.c, EndingState.c,
 * HolePreviewState.c, SoundTestState.c) - a shared "reset the actor
 * manager back to a clean baseline" teardown step, hence the descriptive
 * name (real retail name unconfirmed).
 *
 * No-ops if `actorManager` is NULL. Otherwise:
 * 1. Calls `ForwardToFn800CD028(actorManager)`.
 * 2. Releases `actorManager`'s own +0x24 and +0x20 sub-objects via
 *    `fn_800638D4` (each only if non-NULL), then zeroes both fields.
 * 3. Releases a batch of further owned sub-objects by field, each via its
 *    own dedicated releaser: +0x48 (MaybeReleaseAllPoolNodesInArray),
 *    +0x50/+0x4C/+0x54/+0x58/+0x44/+0x60/+0x64 (fn_8012D744/fn_8012A53C/
 *    fn_8012DC34/ZeroSubObjectField4/fn_80135088/ResetRenderSlotLookupTable/
 *    MaybeResetIndexedArraySlot respectively), then unconditionally
 *    `fn_80136408()`, then +0x40 via `fn_8013AFD4` (only if non-NULL),
 *    then unconditionally `fn_800B9B20()`.
 * 4. Frees +0x68 and +0x6C via `GameHeapFree` (each only if non-NULL,
 *    then nulled - the standard "GameHeapFree(ptr); ptr = 0;" idiom from
 *    include/game/GameHeap.h).
 * 5. Re-initializes an embedded ~0x3A0-byte sub-struct at
 *    `actorManager+0x70`: clears 4 standalone flag/state bytes at +0x360/
 *    +0x700/+0xAA0/+0xE40, re-links `actorManager->0xC` to point at
 *    itself (`actorManager+0x70`) as a self-referencing list head, zeroes
 *    +0x8/+0x28, memsets the whole `actorManager+0x70` sub-struct to 0,
 *    then rebuilds it as a default full-viewport render/UI widget: sizes
 *    it from `GetViewportRect`'s width/height (both raw and scaled
 *    by `lbl_8029ECF4`) via `fn_8012D4A0`, sets a default color
 *    (0x00FFFFFF, i.e. opaque white) via `fn_8012D48C`, resets a Vec3 via
 *    `fn_8012D284`, sets another Vec3 field to
 *    `(lbl_8029ECE4, lbl_8029ECE4, lbl_8029ED00)` via `fn_8012D274`
 *    (the same generic Vec3 setter as game/SetVec3Fields.c), resets a
 *    third sub-field via `SetupActorFogCurveParams`, then calls `fn_8012CEC0` with the
 *    real shared global constants `lbl_8014C9D0` ((0,1,0) "up" Vec) and
 *    `lbl_8014C9DC` (zero Vec), passed by value - confirmed via
 *    ground-truth disasm, not locally-constructed literals - then
 *    `fn_8012D1A0(sub, sub+0x90)` and finally `fn_800BDA6C(sub)`.
 *
 * Real struct field names/types are unconfirmed throughout - every
 * offset is a raw cast, same convention as every other first-time
 * decompile in this project.
 *
 * CORRECTED 2026-09-03: a landing agent's "TRUE 100%" claim was verified
 * false (128 real raw_bytes_match diffs against a freshly-built retail
 * ground-truth object, our size 536 bytes vs retail's real 540). Found
 * and fixed 2 real bugs while re-investigating (closing to 71 diffs, see
 * this file's own git history / configure.py comment for details);
 * remaining gap is a register-choice/instruction-order residual in the
 * memset/reset block, not chased further this pass.
 */
void MaybeResetActorManager(void *actorManager) {
    if (actorManager != NULL) {
        ActorManager *base = (ActorManager *) actorManager;
        void *sub;
        f32 rect[6];

        ForwardToFn800CD028();

        if (base->spawnQueueAHead != NULL) {
            fn_800638D4(base->spawnQueueAHead);
        }
        if (base->spawnQueueBHead != NULL) {
            fn_800638D4(base->spawnQueueBHead);
        }
        base->spawnQueueBHead = NULL;
        base->spawnQueueAHead = NULL;

        MaybeReleaseAllPoolNodesInArray(base->actorPool);
        fn_8012D744((s32 *) base->field0x50);
        fn_8012A53C((s32) base->shapeTable);
        fn_8012DC34((s32) base->field0x54);
        ZeroSubObjectField4((s32) base->spawnRecordTable);
        fn_80135088((s32) base->eventRecords);
        ResetRenderSlotLookupTable(base->renderSlotLookupTable);
        MaybeResetIndexedArraySlot(base->slotDescriptorBlock);
        fn_80136408();

        if (base->trackedObj != NULL) {
            fn_8013AFD4(base->trackedObj);
        }
        fn_800B9B20();

        if (base->field0x68 != NULL) {
            GameHeapFree(base->field0x68);
            base->field0x68 = NULL;
        }
        if (base->field0x6C != NULL) {
            GameHeapFree(base->field0x6C);
            base->field0x6C = NULL;
        }

        *(s8 *) ((u8 *) &base->widgets[0] + 0x2F0) = 0;
        *(s8 *) ((u8 *) &base->widgets[1] + 0x2F0) = 0;
        *(s8 *) ((u8 *) &base->widgets[2] + 0x2F0) = 0;
        *(s8 *) ((u8 *) &base->widgets[3] + 0x2F0) = 0;
        base->primaryWidget = &base->widgets[0];
        base->field0x08 = 0;
        base->field0x28 = 0;

        sub = base->primaryWidget;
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
             * this call site (confirmed via disasm: retail copies
             * lbl_8014C9D0/lbl_8014C9DC onto the call's own stack argument
             * area before the call) - real canonical signature
             * (game/fn_8012CEC0.h) is plain pointers, matching this
             * function's own confirmed prologue (a by-value struct pass
             * compiles to exactly this: caller-side copy + address). */
            Vec vC = lbl_8014C9D0;
            Vec vD = lbl_8014C9DC;

            fn_8012CEC0(sub, sub, &vC, &vD);
        }
        fn_8012D1A0(sub, (u8 *) sub + 0x90);
        fn_800BDA6C(sub);
    }
}
