#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <dolphin/mtx.h>
#include <string.h>
#include "game/game.h"
#include "game/GameState.h"
#include "game/GameHeap.h"
#include "game/SaveSlotState.h"
#include "game/ConditionalHeapFree2.h"
#include "game/InitObjectPoolNodes.h"
#include "game/MaybeResetActorManager.h"
#include "game/AllocActor.h"
#include "game/fn_800AD458.h"
#include "game/FindNearestNodeAndStoreResult.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/fn_800BC7EC.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/fn_80134D70.h"
#include "game/BuildRotationMatrices.h"
#include "game/SetTaskManagerSlot.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/WorkerThread.h"
#include "game/SetScreenFadeOverlayThresholds.h"

#include "game/ScreenFadeOverlay.h"
#include "game/ResolvedCourseHandle.h"
extern s32 g_textClearColor;
extern s8 g_frameTimeNeedsReset;
extern f32 kRoundDataField0x3CZero;
extern void *g_stateAssetTable[]; /* g_stateAssetTable, see game/LevelState.c's own extern comment */
extern u8 lbl_8016E728[0x14]; /* per-player character/costume selection lookup, see this file's own comment */
extern u8 lbl_801677F8[]; /* costume/character record table indexed by lbl_8016E728's own result * 8, real stride/shape unconfirmed */
extern u8 lbl_8016E850[40 * 0x2C]; /* the SAME 40-entry course table game/NewGameSetup.c reads (stride 0x2C) */
extern u8 lbl_8029BD80; /* NewGameSetup.c's own multi-tick counter, -1 = idle */
extern s16 lbl_8029C15C[6]; /* NewGameSetup.c's own pre-shuffled course-table index buffer */
extern s32 g_renderSlotHandleTable[]; /* the shared 640-entry render-slot-handle array */
extern f32 kFadeColorBlackOpaqueAttractMode[4]; /* real RGBA color, same value as game/LevelState.c's own kFadeColorBlackOpaque */
extern f32 kFadeColorBlackTransparentAttractMode[4]; /* real RGBA color, same value as game/LevelState.c's own kFadeColorBlackTransparent */
extern f32 lbl_8029E9E0;
extern f32 lbl_8029E9F4; /* 1.0f, matches game/LevelState.c's own lbl_8029C8DC */
extern f32 lbl_8029E9F8; /* matches game/LevelState.c's own lbl_8029C8C8 */
extern f32 lbl_8029C158; /* running elapsed-time accumulator, see game/LevelStateUpdateAttractMode.c's own use */

/**
 * @note Address: 0x80098018
 * @note Size: 0x5B4
 * @note Match: 71.89% (fuzzy)
 *
 * Game state 0x10 (GAME_STATE_ATTRACT_MODE)'s `init` - a real sibling of
 * game/LevelState.c's InitLevelState: allocates and zeroes the SAME
 * 0x86B0-byte `g_levelData` blob, copies the same course/mode byte pair
 * out of `g_levelTransitionParams` (`+0x85F0`=course index, `+0x85F1`=
 * mode byte), and sets up the same shared screen-fade overlay
 * (`g_screenFadeOverlay`) via `SetScreenFadeOverlayThresholds`.
 *
 * 3 confirmed real structural differences from Champion's own init:
 *
 * 1) NO DVD-asset-streaming state machine at all: unlike Champion's init
 *    (which sets `ctx[0]` to 8 or 9 and calls `LoadDvdAssetEntry`/
 *    `SetAsyncDvdRead` to stream a new course archive off the disc), this
 *    function leaves `ctx[0]` at its zeroed value (state 0) and instead
 *    calls the SAME shared "populate the 3D scene from a template list"
 *    helper (`fn_800AD458`) that game/PicwickState.c/game/ShopState.c's
 *    own UI-screen inits already use - passed the SAME per-course
 *    `g_stateAssetTable` entry (`g_stateAssetTable[courseIndex]`) Champion
 *    mode's own DVD-loading table references, but used directly and
 *    synchronously rather than through an async DVD stream + worker
 *    thread. No `LoadDvdAssetEntry`/`SetAsyncDvdRead`/worker-thread-
 *    creation call anywhere in this function.
 *
 * 2) The selected course's index feeds a small fixed background-color
 *    palette instead of an asset-table lookup: `fn_800063B4` (real
 *    confirmed 0-arg signature - reads `g_levelData+0x85F0` itself, the
 *    SAME "0x1D->0, 0x1C->4, else (courseIndex-8)/4" special-case mapping
 *    Champion's own init already uses for `lbl_80167518` indexing) picks
 *    a `g_textClearColor` value from 4 fixed RGBA constants (0x1D8832FF/
 *    0x9F9799FF/0x2F4CB9FF/0x00000000) - i.e. this state is keyed to the
 *    SAME 40-course pool Champion mode uses (not a separate "arena" course
 *    list), just picking a themed background tint instead of streaming a
 *    whole new asset archive.
 *
 * 3) Per-player character/costume claiming: walks each participating
 *    player (bounded by `g_levelTransitionParams[2]`, the same "player
 *    count" field Champion's own init copies) and, for each one, looks up
 *    a costume/character index via `lbl_8016E728[g_levelTransitionParams[
 *    finisherIndex+4]]`, then claims it via `LoadAndPlayAmbientTrackFromDvd`/`fn_800CCDE4` if
 *    not already claimed - real per-player setup, not present in
 *    Champion's own init at all. CONFIRMED 2026-09-10: in this state's
 *    only real caller chain (`StartNewGameSetup`, see game/NewGameSetup.c's
 *    own top comment), `g_levelTransitionParams[4]` was never set by a real
 *    character-select screen - it holds a randomly-seeded "starting hole"
 *    value reused as a costume index instead, explaining the "random-
 *    looking" attract-mode character the user remembers.
 *
 * Also allocates a "main actor" via `AllocActor(3, 0, -1)` and a handful
 * of Attract-Mode-only per-level fields (a 0x5DC-tick countdown at
 * `ctx+0x2CC`, an initial gauge value at `ctx+0x8600` from `lbl_8029E9E0`,
 * 2 environment "zone" descriptor copies from `g_resolvedCourseHandle.zones`
 * into `ctx+0x2D0..0x2E4`) and populates a per-scene entity list from
 * `g_resolvedCourseHandle`'s own `templates` array (bounded by its own
 * `courseCount` field)
 * via the shared `fn_800ABFE0`/`AllocRenderSlotFromKey` render-slot
 * allocator - real field offsets confirmed via m2c + disasm cross-check,
 * but several sub-struct layouts (the entity-template record, the
 * per-entity spawn-parameter block) are NOT independently confirmed and
 * are kept as raw offset casts rather than guessed struct types.
 *
 * `fn_80134D70`'s real call here (confirmed via ground-truth disasm, NOT
 * m2c's own guess which dropped an argument) is
 * `fn_80134D70(g_actorManager->0x44, g_resolvedCourseHandle.hazardSoundSlot, NULL, ctx->0xF)` -
 * matching the already-confirmed 4-arg header shape
 * (game/fn_80134D70.h). `AllocScaleRecord` (0x800A4AD8) is called with
 * its real confirmed 0 args (NOT the 2 stale bogus args
 * game/LevelState.c's own call site still uses - see that file's own
 * `fn_800A4AD8` extern, which is the SAME address under its pre-rename
 * name and has a latent argument-count bug of its own, out of scope
 * here).
 *
 * NOT YET raw_bytes_match-verified byte-exact (large function, several
 * still-unnamed `fn_` callees) - real control flow/field offsets/call
 * shapes above are all confirmed via m2c + ground-truth disasm cross-check
 * where explicitly noted, not guessed wholesale.
 *
 * 4 real bugs found+fixed 2026-09-06 (64.9% -> 71.7% fuzzy), confirmed via
 * ground-truth disasm + relocation cross-check, NOT register tie-breaks:
 * 1) A whole call was MISSING: retail genuinely calls `MaybeCreateFadeTask()`
 *    here (storing its result at `ctx+0x2A4`, right after `ctx+0x2A0`) - the
 *    exact same fade-out-countdown-task registration
 *    game/LevelStateStrokePlay.c's own init does. This CONTRADICTS this
 *    file's own former claim (echoed in LevelStateStrokePlay.c's top
 *    comment) that the call was "not present in Attract Mode's init at
 *    all" - it is present, it was just never transcribed.
 * 2) `ctx+0x2A0 = fn_80050788()` was a truncating byte store (`ctx[0x2A0] =
 *    (u8) ...`) - ground truth shows `stw`, a full 32-bit word store.
 * 3) The entity-spawn loop's rotation-matrix setup had the textually
 *    IDENTICAL bug as game/LevelStateStrokePlay.c's own (see that file's
 *    top comment for the full mechanism): `fn_801420F8` called with a bogus
 *    3-arg m2c guess, then `memcpy`-ing 8 floats out of the per-entity
 *    TEMPLATE record into the spawned object's rotation field instead of
 *    building and copying a real rotation matrix. Fixed identically (a
 *    local `Mtx44 rotMtx`, `fn_801420F8(rotMtx, *(f32*)(tmpl+0x14))`, then a
 *    9-field 3x3 submatrix copy into `obj+0x44`).
 * 4) `g_actorManager` is cached into a local at function entry (matching
 *    retail's own r28 caching, confirmed via disasm - reused at
 *    MaybeResetActorManager/fn_800AD458/InitObjectPoolNodes/
 *    fn_800ABFE0/the 2 `->0xC` field reads; the `->0x44` field read
 *    (fn_80134D70's arg) and the `FindNearestNodeAndStoreResult` call's own 1st arg both
 *    re-read the raw global fresh in retail too, kept as literal
 *    `g_actorManager` reads here).
 *
 * Remaining gap after these 4 fixes is the same class of register-
 * allocation tie-break already documented in game/LevelStateStrokePlay.c's
 * own comment (1 extra callee-saved register, r23-r31 vs retail's r24-r31,
 * and a correspondingly bigger stack frame) - tried reordering the new
 * `actorManager` local's declaration to the very top of the function (the
 * usual first lever per kero_register_tiebreak_playbook), no change in
 * either raw diff count or fuzzy match%, reverted. Not chased further this
 * session given the identical, already-investigated residual in the
 * sibling file.
 */
void MaybeInitLevelStateAttractMode(void) {
/* real 0-arg, s32-returning signature, game/fn_800063B4.c */
/* real 0-arg signature, game/ConditionalHeapFree2.c */
/* real 0-arg signature, game/CreateFadeTask.c */
/* still-unclaimed callback target, passed by address only */
#include "game/fn_800CCDE4.h"
#include "game/AllocScaleRecord.h"
#include "game/MaybeCreateFadeTask.h"
#include "game/fn_800063B4.h"
#include "game/fn_800ABFE0.h"
#include "game/fn_80008058.h"
#include "game/fn_80010238.h"
#include "game/fn_80050788.h"
#include "game/fn_80066F10.h"
#include "game/fn_8006D57C.h"
#include "game/fn_8006E3AC.h"
#include "game/fn_80095334.h"
#include "game/SnapActorToGroundHeight.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
/* real signature, game/fn_800ABFE0.c (no shared header) */

    u8 *ctx;
    s32 i;
    ActorManager *actorManager;
    s32 colorStart[4] __attribute__((aligned(16)));
    s32 colorEnd[4] __attribute__((aligned(16)));

    /* Cache g_actorManager into a local, matching retail's own register
     * allocation: ground-truth disasm shows it read ONCE (into r28) right at
     * function entry and reused across MaybeResetActorManager/fn_800AD458/
     * InitObjectPoolNodes/fn_800ABFE0/the 2 ->0xC field reads below,
     * while the 2 ->0x44 field reads (fn_80134D70's arg) and the
     * FindNearestNodeAndStoreResult call's own 1st arg re-read the raw global fresh - kept as
     * literal g_actorManager reads at those 3 sites, same shape as the
     * confirmed sibling fix in game/LevelStateStrokePlay.c. */
    actorManager = g_actorManager;

    MaybeResetActorManager(actorManager);
    lbl_8029C158 = kRoundDataField0x3CZero;
    MaybeSetTaskManagerSlot(0, (void *) fn_800B9B10(1));
    ResetFontAtlases();
    FreeAllWidgetRecords();
    fn_800BC7EC();

    ctx = (u8 *) GameHeapAlloc(0x86B0);
    g_levelData = ctx;
    memset(ctx, 0, 0x86B0);

    ctx[0] = 0;
    ctx[0x85F0] = g_levelTransitionParams.courseIndex;
    ctx[0x85F1] = g_levelTransitionParams.exitReason;

    SetDvdReadMode(1);
    fn_800AD458(actorManager, &g_stateAssetTable[(s32) g_levelTransitionParams.courseIndex], 1, (s32) fn_80095334);
    InitObjectPoolNodes(actorManager, ctx + 0x1164, 0);

    {
        /* 2 environment "zone" descriptor copies (3 words each) picked by
         * `ctx+0x2CE`/`ctx+0x2CF` from `g_resolvedCourseHandle.zones` - real
         * per-word meaning not confirmed. */
        u8 *table = (u8 *) g_resolvedCourseHandle.zones;
        s32 *zoneA = (s32 *) (table + ctx[0x2CE] * 0xC);
        s32 *zoneB = (s32 *) (table + ctx[0x2CF] * 0xC);

        *(s32 *) (ctx + 0x2D0) = zoneA[0];
        *(s32 *) (ctx + 0x2D4) = zoneA[1];
        *(s32 *) (ctx + 0x2D8) = zoneA[2];
        *(s32 *) (ctx + 0x2DC) = zoneB[0];
        *(s32 *) (ctx + 0x2E0) = zoneB[1];
        *(s32 *) (ctx + 0x2E4) = zoneB[2];
    }

    ctx[0xC] = 0;
    {
        u8 *record = (u8 *) &g_levelTransitionParams;

        for (i = 0; i < (s32) g_levelTransitionParams.playerCount; i++) {
            fn_80008058(ctx, i, record + 4);
            record += 0x24;
            ctx[0xC] = (u8) (ctx[0xC] + 1);
        }
    }

    /* Optional "already-shuffled" round-data feed from NewGameSetup.c's
     * own multi-tick "start a new game" sequence - only live when this
     * level was entered via that exact flow. */
    if ((s8) lbl_8029BD80 >= 0 && (s8) lbl_8029BD80 < 4) {
        u8 *entry = lbl_8016E850 + lbl_8029C15C[(s8) lbl_8029BD80] * 0x2C;
        void *actorObj = *(void **) (ctx + 0x24);

        if (actorObj != NULL) {
            f32 heightTarget = *(f32 *) &entry[8];
            f32 adjusted;

            *(f32 *) ((u8 *) actorObj + 0x38) = *(f32 *) &entry[4];
            *(f32 *) ((u8 *) actorObj + 0x40) = heightTarget;
            *(f32 *) ((u8 *) actorObj + 0x3C) = kRoundDataField0x3CZero;
            FindNearestNodeAndStoreResult((s32) g_actorManager->field0x1C, (u8 *) actorObj + 0x38, &adjusted, heightTarget);
            *(f32 *) ((u8 *) actorObj + 0x3C) = adjusted;
        }
    }

    /* Populate this state's own scene-entity list from
     * g_resolvedCourseHandle's own `templates` array (bounded by its own
     * `courseCount` field) via the shared render-slot allocator - real
     * per-entity template/spawn-record field shapes not independently
     * confirmed, kept as raw offset casts. */
    for (i = 0; i < (s32) g_resolvedCourseHandle.courseCount; i++) {
        u8 *tmpl = (u8 *) &g_resolvedCourseHandle.templates[i];
        u8 kind = tmpl[0];
        void *obj = fn_800ABFE0(actorManager, &lbl_801677F8[(kind - 1) * 8],
            (void *) *(s32 *) (lbl_801677F8 + kind * 8 - 4));

        if (obj != NULL) {
            void *sub = *(void **) ((u8 *) obj + 0x74);
            s32 flags;
            u16 field2 = *(u16 *) (tmpl + 2);
            Mtx44 rotMtx;

            *(u8 *) ((u8 *) obj + 0x17) = tmpl[1];
            flags = *(s32 *) ((u8 *) obj + 0x10) | *(s32 *) (tmpl + 4);
            *(s32 *) ((u8 *) obj + 0x10) = flags;
            *(u16 *) ((u8 *) obj + 0x18) = *(u16 *) (tmpl + 6);
            if ((s16) *(u16 *) ((u8 *) obj + 0x18) >= 0) {
                *(s32 *) ((u8 *) obj + 0x10) |= 0x800000;
            }
            if (field2 != 0) {
                u16 v = *(u16 *) ((u8 *) obj + 0x1A);
                *(u16 *) ((u8 *) obj + 0x1A) = (u16) ((v & ~0xFFC0) | ((field2 << 6) & 0xFFC0));
                if (field2 <= 0x280) {
                    g_renderSlotHandleTable[(field2 * 4 & 0x3FFFC) / 4] = (s32) obj;
                }
            }

            *(f32 *) ((u8 *) sub + 0x18) = lbl_8029E9F4;
            *(s16 *) ((u8 *) sub + 0x78) = (s16) tmpl[0];

            /* BUG FIX (identical to game/LevelStateStrokePlay.c's own fix):
             * this was previously calling fn_801420F8 with a bogus 3-arg m2c
             * guess (`fn_801420F8(spawn, sub, *(s32*)(tmpl+0x14))`) and then
             * memcpy'ing 8 floats straight out of the template record
             * (tmpl+0x18) into obj's own rotation field - reading
             * uninitialized/wrong template bytes instead of a real rotation
             * matrix. fn_801420F8's real, confirmed signature is `void *
             * fn_801420F8(Mtx44 dst, f32 farg0)` (see
             * game/BuildRotationMatrices.h). The real call builds a LOCAL
             * Mtx44 from the per-course carousel angle at tmpl+0x14, then
             * copies its 3x3 upper-left submatrix into obj's own +0x44
             * field - matches the confirmed sibling spawn loop in
             * game/CourseSelectStateInit.c exactly. `sub` is NOT one of
             * fn_801420F8's arguments - the 2 sub-> stores just above are
             * unrelated, separate field writes. */
            fn_801420F8(rotMtx, *(f32 *) (tmpl + 0x14));
            *(f32 *) ((u8 *) obj + 0x44) = rotMtx[0][0];
            *(f32 *) ((u8 *) obj + 0x48) = rotMtx[0][1];
            *(f32 *) ((u8 *) obj + 0x4C) = rotMtx[0][2];
            *(f32 *) ((u8 *) obj + 0x50) = rotMtx[1][0];
            *(f32 *) ((u8 *) obj + 0x54) = rotMtx[1][1];
            *(f32 *) ((u8 *) obj + 0x58) = rotMtx[1][2];
            *(f32 *) ((u8 *) obj + 0x5C) = rotMtx[2][0];
            *(f32 *) ((u8 *) obj + 0x60) = rotMtx[2][1];
            *(f32 *) ((u8 *) obj + 0x64) = rotMtx[2][2];

            *(f32 *) ((u8 *) obj + 0x38) = *(f32 *) (tmpl + 8);
            *(f32 *) ((u8 *) obj + 0x3C) = *(f32 *) (tmpl + 0xC);
            *(f32 *) ((u8 *) obj + 0x40) = *(f32 *) (tmpl + 0x10);

            SnapActorToGroundHeight(obj);

            {
                s32 slotIndex = *(s32 *) (ctx + 0x714);
                *(void **) (ctx + 0x718 + slotIndex * 4) = obj;
                *(s32 *) (ctx + 0x714) = slotIndex + 1;
            }
        }
    }

    fn_80010238(ctx);
    SetSyncDvdRead();

    /* Per-player character/costume claim - see this function's own top
     * comment. */
    for (i = 0; i < (s32) g_levelTransitionParams.playerCount; i++) {
        u8 pick = lbl_8016E728[((u8 *) &g_levelTransitionParams)[4 + i]];
        if (fn_800CCDE4(*(s32 *) (lbl_801677F8 + pick * 8)) == -1) {
            LoadAndPlayAmbientTrackFromDvd(i + 4, pick);
        }
    }

    *(s32 *) (ctx + 0x2A0) = fn_80050788();
    /* fn_80050788's real return type/shape is unconfirmed - kept as a
     * plain call here, matching m2c's own reconstruction; not
     * independently decompiled. */

    /* BUG FIX: this call was previously MISSING entirely - ground-truth
     * disasm confirms retail genuinely calls MaybeCreateFadeTask() here
     * (immediately after ctx+0x2A0, storing into ctx+0x2A4), the exact same
     * fade-out-countdown-task registration game/LevelStateStrokePlay.c's own
     * init already does - contradicts this file's own former top-comment
     * claim that StrokePlay's MaybeCreateFadeTask call was "not present in
     * Attract Mode's init at all". */
    *(void **) (ctx + 0x2A4) = MaybeCreateFadeTask();

    {
        void *actorObj;
        s32 flags;

        actorObj = AllocActor(3, 0, -1);
        *(void **) (ctx + 0x298) = actorObj;
        flags = *(s32 *) ((u8 *) actorObj + 0x10) | 0x20000000 | 0x40;
        *(s32 *) ((u8 *) actorObj + 0x10) = flags;
        *(s32 *) (ctx + 0x29C) = -1;
        ctx[0xD] = 0;
        ctx[0xE] = 0;
        fn_80007C20(ctx, -1, flags, actorObj);
    }

    *(s32 *) (ctx + 0x2CC) = 0x5DC;
    fn_8006D57C(ctx + 0x808);
    *(s32 *) ((u8 *) actorManager->primaryWidget + 0x2F0) = 1;
    SetupVec3AddPairedSingle(actorManager->primaryWidget, ctx + 0x18, kRoundDataField0x3CZero,
        lbl_8029E9F4, kRoundDataField0x3CZero);
    *(f32 *) (ctx + 0x8600) = lbl_8029E9E0;
    fn_80066F10(ctx + 0x10000);
    fn_8006E3AC();
    *(ScaleRecord **) (ctx + 0x85F4) = AllocScaleRecord();

    if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
        fn_80134D70((s32) g_actorManager->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, NULL, ctx[0xF]);
    }

    colorStart[0] = (s32) kFadeColorBlackOpaqueAttractMode[0];
    colorStart[1] = (s32) kFadeColorBlackOpaqueAttractMode[1];
    colorStart[2] = (s32) kFadeColorBlackOpaqueAttractMode[2];
    colorStart[3] = (s32) kFadeColorBlackOpaqueAttractMode[3];
    colorEnd[0] = (s32) kFadeColorBlackTransparentAttractMode[0];
    colorEnd[1] = (s32) kFadeColorBlackTransparentAttractMode[1];
    colorEnd[2] = (s32) kFadeColorBlackTransparentAttractMode[2];
    colorEnd[3] = (s32) kFadeColorBlackTransparentAttractMode[3];
    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, colorStart, colorEnd,
        (s32) kFadeColorBlackTransparentAttractMode[2], (s32) kFadeColorBlackTransparentAttractMode[1], (s32) kFadeColorBlackTransparentAttractMode[0], colorEnd,
        lbl_8029E9F4, lbl_8029E9F8);

    g_screenFadeOverlay.flags |= 1;
    *(s32 *) (ctx + 0x7C) = 0;

    switch ((s32) fn_800063B4()) {
    case 0:
        g_textClearColor = 0x1D8832FF;
        break;
    case 2:
        g_textClearColor = 0x9F9799FF;
        break;
    case 3:
        g_textClearColor = 0x2F4CB9FF;
        break;
    default:
        g_textClearColor = 0;
        break;
    }

    g_frameTimeNeedsReset = 1;
}
