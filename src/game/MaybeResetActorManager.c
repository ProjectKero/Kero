#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <game/GameHeap.h>
#include <string.h>
#include "game/RenderEngine.h"
#include "game/fn_8012D2B4.h"
#include "game/SetVec3Fields.h"
#include "game/ActorManagerViewportWidgetHelpers.h"

/* Real shared (0,0,0)/(0,1,0) constants, passed by value to fn_8012CEC0 -
 * confirmed via ground-truth disasm (build/GKREB2/asm/game/
 * MaybeResetActorManager.s): retail loads these two named globals and
 * copies them onto the call's stack argument area right before the call,
 * not a locally-materialized zero/up literal. */
extern Vec lbl_8014C9D0;
extern Vec lbl_8014C9DC;

extern void *g_actorManager;

/* Real signatures unconfirmed for most of these - each one's arg count/types
 * are derived directly from this function's own call sites (freshly-loaded
 * registers right before each `bl`, not leftover values from a prior call's
 * return), same convention as every other first-time-decompile file in this
 * project. */
extern void Thunk_800CBD38(void *a); /* see game/ActorInitValueSecondHopTargets.h
                                         for why this isn't the shared header's
                                         void(void) - documented dead-but-real
                                         parameter case, this file's own comment
                                         above. */
extern void fn_800638D4(void *a);
extern void MaybeReleaseAllPoolNodesInArray(s32 a);
extern void fn_8012D744(s32 a);
extern void fn_8012A53C(s32 a);
extern void fn_8012DC34(s32 a);
extern void fn_800A636C(s32 a);
extern void fn_80135088(s32 a);
extern void fn_8013BA7C(s32 a);
extern void MaybeResetIndexedArraySlot(s32 a);
extern void fn_80136408(void);
extern void fn_8013AFD4(void *a);
extern void fn_800B9B20(void);
/* fn_8012CEC0's 3rd/4th args are genuinely passed BY VALUE at this call
 * site - see the file comment above (lbl_8014C9D0/lbl_8014C9DC copied
 * onto the call's own stack argument area, confirmed via disasm) - a
 * real per-call-site ABI divergence from the shared game/fn_8012CEC0.h
 * header's generic pointer shape (used by other real callers with
 * genuinely different pointer arguments), so kept local. */
extern void fn_8012CEC0(void *a, void *b, Vec c, Vec d);

extern f32 lbl_8029ECE4;
extern f32 lbl_8029ECF0;
extern f32 lbl_8029ECF4;
extern f32 lbl_8029ECF8;
extern f32 lbl_8029ECFC;
extern f32 lbl_8029ED00;

/**
 * @note Address: 0x800AD6DC
 * @note Size: 0x21C
 *
 * Called `fn_800AD6DC(g_actorManager)` from every top-level game state's
 * own exit routine (LevelStateExit.c, LevelState.c, PicwickState.c,
 * ShopState.c, ScorecardState.c, BottleCapState.c, EndingState.c,
 * HolePreviewState.c, SoundTestState.c) - a shared "reset the actor
 * manager back to a clean baseline" teardown step, hence the descriptive
 * name (real retail name unconfirmed).
 *
 * No-ops if `actorManager` is NULL. Otherwise:
 * 1. Calls `Thunk_800CBD38(actorManager)`.
 * 2. Releases `actorManager`'s own +0x24 and +0x20 sub-objects via
 *    `fn_800638D4` (each only if non-NULL), then zeroes both fields.
 * 3. Releases a batch of further owned sub-objects by field, each via its
 *    own dedicated releaser: +0x48 (MaybeReleaseAllPoolNodesInArray),
 *    +0x50/+0x4C/+0x54/+0x58/+0x44/+0x60/+0x64 (fn_8012D744/fn_8012A53C/
 *    fn_8012DC34/fn_800A636C/fn_80135088/fn_8013BA7C/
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
 *    it from `MaybeGetViewportRect`'s width/height (both raw and scaled
 *    by `lbl_8029ECF4`) via `fn_8012D4A0`, sets a default color
 *    (0x00FFFFFF, i.e. opaque white) via `fn_8012D48C`, resets a Vec3 via
 *    `fn_8012D284`, sets another Vec3 field to
 *    `(lbl_8029ECE4, lbl_8029ECE4, lbl_8029ED00)` via `fn_8012D274`
 *    (the same generic Vec3 setter as game/SetVec3Fields.c), resets a
 *    third sub-field via `fn_8012D2B4`, then calls `fn_8012CEC0` with the
 *    real shared global constants `lbl_8014C9D0` ((0,1,0) "up" Vec) and
 *    `lbl_8014C9DC` (zero Vec), passed by value - confirmed via
 *    ground-truth disasm, not locally-constructed literals (CORRECTED: a
 *    direct DOL byte read of the now-landed game/sweep_data/
 *    sweep_data_80143640.c definitions shows lbl_8014C9D0={0,1,0} and
 *    lbl_8014C9DC={0,0,0} - the OPPOSITE of what this comment originally
 *    claimed; the code itself was always correct, only this description
 *    had the two swapped) - then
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
        u8 *base = (u8 *) actorManager;
        void *sub;
        f32 rect[6];

        Thunk_800CBD38(actorManager);

        if (*(void **) (base + 0x24) != NULL) {
            fn_800638D4(*(void **) (base + 0x24));
        }
        if (*(void **) (base + 0x20) != NULL) {
            fn_800638D4(*(void **) (base + 0x20));
        }
        *(void **) (base + 0x20) = NULL;
        *(void **) (base + 0x24) = NULL;

        MaybeReleaseAllPoolNodesInArray(*(s32 *) (base + 0x48));
        fn_8012D744(*(s32 *) (base + 0x50));
        fn_8012A53C(*(s32 *) (base + 0x4C));
        fn_8012DC34(*(s32 *) (base + 0x54));
        fn_800A636C(*(s32 *) (base + 0x58));
        fn_80135088(*(s32 *) (base + 0x44));
        fn_8013BA7C(*(s32 *) (base + 0x60));
        MaybeResetIndexedArraySlot(*(s32 *) (base + 0x64));
        fn_80136408();

        if (*(void **) (base + 0x40) != NULL) {
            fn_8013AFD4(*(void **) (base + 0x40));
        }
        fn_800B9B20();

        if (*(void **) (base + 0x68) != NULL) {
            GameHeapFree(*(void **) (base + 0x68));
            *(void **) (base + 0x68) = NULL;
        }
        if (*(void **) (base + 0x6C) != NULL) {
            GameHeapFree(*(void **) (base + 0x6C));
            *(void **) (base + 0x6C) = NULL;
        }

        *(s8 *) (base + 0x360) = 0;
        *(s8 *) (base + 0x700) = 0;
        *(s8 *) (base + 0xAA0) = 0;
        *(s8 *) (base + 0xE40) = 0;
        *(void **) (base + 0xC) = base + 0x70;
        *(s32 *) (base + 8) = 0;
        *(s32 *) (base + 0x28) = 0;

        sub = *(void **) (base + 0xC);
        memset(sub, 0, 0x3A0);

        MaybeGetViewportRect(rect);
        fn_8012D4A0(sub, (s32) rect[2], (s32) rect[3],
            (s32) (rect[2] * lbl_8029ECF4), (s32) (rect[3] * lbl_8029ECF4), lbl_8029ECF0);
        fn_8012D48C(sub, 0, 0x00FFFFFF, lbl_8029ECF8, lbl_8029ECFC);
        fn_8012D284(sub);
        fn_8012D274((f32 *) sub, lbl_8029ECE4, lbl_8029ECE4, lbl_8029ED00);
        fn_8012D2B4(sub);
        fn_8012CEC0(sub, sub, lbl_8014C9D0, lbl_8014C9DC);
        fn_8012D1A0(sub, (u8 *) sub + 0x90);
        fn_800BDA6C(sub);
    }
}
