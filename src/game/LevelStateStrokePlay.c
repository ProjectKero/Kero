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
#include "game/FreeAllWidgetRecords.h"
#include "game/fn_800BC7EC.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/fn_80134D70.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/BuildRotationMatrices.h"
#include "game/SetTaskManagerSlot.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/WorkerThread.h"
#include "game/StopAmbientTrack.h"

extern s32 g_frameTimeNeedsReset;
extern s8 lbl_8029C142; /* StrokePlay's own per-mode state byte, see game/StateByte8029C142Cluster.c's own getter/setter cluster (reached via g_actorEventOpcodeTable) */
extern const f32 kStateFieldC150Zero; /* 0.0f, this mode's own zero constant (parallels Attract Mode's kRoundDataField0x3CZero) */
extern void *g_stateAssetTable[]; /* g_stateAssetTable, see game/LevelState.c's own extern comment */
extern void *lbl_80167778[32]; /* StrokePlay's OWN per-kind entity-template record table (alternating record/data-slot pointer pairs, see game/sweep_data/sweep_data_80167448.c) - a DIFFERENT table than lbl_801677F8 below, confirmed via disasm (this function's entity-spawn loop indexes lbl_80167778, its later per-player costume-claim loop indexes lbl_801677F8 - Attract Mode's own init uses lbl_801677F8 for BOTH) */
extern u8 lbl_8016E4A8[0x14]; /* per-player character/costume selection lookup, see game/LevelStateAttractMode.c's own comment */
extern u8 lbl_801677F8[]; /* costume/character record table indexed by lbl_8016E4A8's own result * 8, same table Attract Mode's init uses for its own per-player costume claim */
#include "game/ScreenFadeOverlay.h"
#include "game/ResolvedCourseHandle.h"
extern s32 g_renderSlotHandleTable[]; /* the shared 640-entry render-slot-handle array */
extern f32 kFadeColorBlackOpaqueStrokePlay[4]; /* real RGBA color, StrokePlay's own copy of game/LevelStateAttractMode.c's own kFadeColorBlackOpaqueAttractMode */
extern f32 kFadeColorBlackTransparentStrokePlay[4]; /* real RGBA color, StrokePlay's own copy of game/LevelStateAttractMode.c's own kFadeColorBlackTransparentAttractMode */
extern f32 lbl_8029E8A0; /* initial gauge value, StrokePlay's own copy of Attract Mode's lbl_8029E9E0 */
extern f32 lbl_8029E8B4; /* 1.0f, this mode's own copy of Attract Mode's lbl_8029E9F4 */
extern f32 lbl_8029E8B8; /* this mode's own copy of Attract Mode's lbl_8029E9F8 */

/**
 * @note Address: 0x800945BC
 * @note Size: 0x514
 * @note Match: 72.45%
 *
 * Game state 0x11 (GAME_STATE_STROKE_PLAY)'s `init` - a near-verbatim
 * sibling of game/LevelStateAttractMode.c's own MaybeInitLevelStateAttractMode
 * (itself a sibling of Champion mode's InitLevelState): allocates and
 * zeroes the same 0x86B0-byte `g_levelData` blob, copies the same
 * course/mode byte pair out of `g_levelTransitionParams` (`+0x85F0`=course
 * index, `+0x85F1`=mode byte), streams the course's asset table
 * synchronously via `fn_800AD458` (no DVD-streaming state machine, exactly
 * like Attract Mode's own init - no `LoadDvdAssetEntry`/`SetAsyncDvdRead`/
 * worker-thread creation anywhere in this function either), and performs the
 * same per-player registration / zone-descriptor copy / entity-template
 * spawn / per-player costume-claim sequence.
 *
 * This state is reached as a genuine, DELIBERATE alternative to Champion
 * mode - NOT an accident of course-index arithmetic the way Attract Mode is.
 * `game/LogoState.c`'s own real `MaybeUpdateLogoState` switches on
 * `lbl_8029C090` (0 = Champion, 1 = Attract Mode, 2 = Stroke Play) to pick
 * `g_nextGameStateIndex`, and `game/ActorEventHandlerCluster_8002A358.c`'s
 * own `fn_8002A3EC` (a real, already-decompiled entry of the
 * `g_actorEventOpcodeTable` 508-entry table) explicitly sets
 * `lbl_8029C090 = (lbl_8029C156 != 0) ? 2 : 0` - i.e. some real, scripted
 * in-game trigger (an actor-event record, not yet traced to a specific
 * NPC/menu) deliberately chooses between starting a Champion run or a
 * Stroke Play run via a single parameter. This is the strongest evidence in
 * the project that GAME_STATE_STROKE_PLAY is a real, intentionally
 * implemented alternate ruleset, not leftover/misassigned content.
 *
 * 6 confirmed real structural differences from Attract Mode's own init
 * (itself already a documented sibling of Champion's, see that file's own
 * top comment for the shared baseline):
 *
 * 1) A UI-rect setup call with NO parallel anywhere else in the project:
 *    `WriteS16RecordFields(g_actorManager->0x44, 0, 0xDD, 0x2B, 0x13, 4)` - this is
 *    `WriteS16RecordFields`'s ONLY call site in the entire retail binary (confirmed
 *    via a whole-.text `bl WriteS16RecordFields` search). `WriteS16RecordFields` itself
 *    (0x80134AC8, size 0x20) writes 4 s16 values into a stride-8 record at
 *    `base + index*8 + 0x4EC` - `g_actorManager->0x44` is the SAME
 *    per-actor-manager sub-struct `fn_80134D70`/`fn_80134C74`'s own dispatch
 *    shape already reads elsewhere (see game/FinishHitReaction.c/
 *    game/MaybeUpdateWobbleSpring.c), allocated via
 *    game/AllocCounted1068ByteArray.c's own 0x530-byte header + N*0x42C
 *    per-actor records - so this writes into a small fixed slot table
 *    inside that sub-struct's OWN header (index 0 of a `+0x4EC` array,
 *    well before the per-actor records start at `+0x530`). Real semantic
 *    meaning of the 4 values (0xDD, 0x2B, 0x13, 4) is unconfirmed (a
 *    plausible small UI rect/threshold), but the STRUCTURAL fact - a
 *    dedicated one-shot setup call unique to this state - is real.
 *
 * 2) Resets ambient sound channels 7 down to 4 (inclusive) at INIT time
 *    (`do { StopAmbientTrack(i); } while (i-- >= 4)`, i starting at 7) -
 *    confirmed via disasm. Attract Mode (and Champion) only run this exact
 *    sweep at EXIT time (see game/LevelStateExitAttractMode.c's own top
 *    comment) - StrokePlay's init runs it a SECOND time, immediately after
 *    copying the course/mode byte pair, before touching DVD state at all.
 *
 * 3) Propagates `g_currentSaveSlot`'s own +0xC8 controllerType field
 *    (include/game/GameSettings.h/SaveSlotState.h) into TWO
 *    `g_levelTransitionParams` byte fields (`+0xE` and `+0x32`) right after
 *    the zone-descriptor copy - not present in Attract Mode's init at all.
 *
 * 4) The entity-template spawn loop indexes a DIFFERENT table
 *    (`lbl_80167778`, this state's own 32-entry alternating
 *    record/data-slot pointer array) than the LATER per-player
 *    costume-claim loop (`lbl_801677F8`, the SAME table Attract Mode's own
 *    init uses for both purposes) - confirmed via disasm (2 separate
 *    `lis`/`addi` base materializations, 0x80 bytes apart). Every other
 *    field-level access shape inside the spawn loop itself (per-entity
 *    `obj->0x17/0x10/0x18/0x1A/0x74/0x38/0x3C/0x40`, the 8-float
 *    `memcpy`-shaped block from `tmpl+0x18`, `g_renderSlotHandleTable` render-slot
 *    registration) is otherwise byte-identical to Attract Mode's own loop.
 *
 * 5) No "already-shuffled round-data" special case: Attract Mode's own init
 *    has an extra block (gated on `lbl_8029BD80`) that feeds a pre-shuffled
 *    `NewGameSetup.c` course-table entry into the newly spawned main actor's
 *    height/pitch fields when this level was entered via the "Start a game"
 *    flow. StrokePlay's init has NO such block anywhere - it goes straight
 *    from the per-player registration loop into the entity-spawn loop.
 *
 * 6) Also zeroes a field at `ctx+0x11C` (real semantic unconfirmed, kept as
 *    a raw offset store), alongside the usual `ctx+0x7C` clear at the very
 *    end - Attract Mode's own init has no equivalent `ctx+0x11C` store.
 *    CORRECTED 2026-09-06: this bullet used to also claim
 *    `MaybeCreateFadeTask()`/`ctx+0x2A4` was StrokePlay-exclusive - it is
 *    NOT; that was a real bug in game/LevelStateAttractMode.c (a whole
 *    missing call, now fixed there too, see that file's own top comment) -
 *    both states genuinely call it.
 *
 * Also confirmed IDENTICAL to Attract Mode's init: the `fn_80134D70`
 * dispatch call shape (`fn_80134D70(g_actorManager->0x44,
 * g_resolvedCourseHandle.hazardSoundSlot, NULL, ctx->0xF)`, gated on that same u16 being
 * non-zero - m2c mis-renders this call by dropping the 2nd argument, the
 * SAME known "wrong call argument" class this project has hit before;
 * ground-truth disasm at 0x80094A0C-0x80094A1C confirms all 4 real
 * arguments), the `MaybeResetActorManager`/`AllocActor(3,0,-1)`/
 * `fn_80007C20`/`fn_8006D57C`/`SetupVec3AddPairedSingle`/`AllocScaleRecord`/
 * `SetScreenFadeOverlayThresholds` tail sequence, and the shared screen-fade overlay
 * (`g_screenFadeOverlay`) setup. One real ORDERING difference from Attract Mode:
 * `MaybeResetActorManager(g_actorManager)` runs AFTER the heap alloc/memset/
 * `ctx[0]=0` here (confirmed via disasm), whereas Attract Mode's own init
 * runs it BEFORE the alloc.
 *
 * Unlike Attract Mode's init, this function never calls `fn_800063B4` or
 * touches `g_textClearColor` at all - no course-based background-color
 * palette switch anywhere in this function (confirmed: no such call
 * anywhere in the disassembly).
 *
 * NOT YET raw_bytes_match-verified byte-exact (large function, several
 * still-unnamed `fn_` callees) - real control flow/field offsets/call shapes
 * above are all confirmed via m2c + ground-truth disasm cross-check where
 * explicitly noted, not guessed.
 *
 * 3 real bugs found+fixed 2026-09-06 (64.5% -> 72.1% fuzzy), confirmed via
 * ground-truth disasm + relocation cross-check, NOT register tie-breaks:
 * 1) `fn_800AD458`'s 4th arg (asset-load completion callback) was the WRONG
 *    function - `fn_80095334` (Attract Mode's own distinct callback,
 *    copy-pasted from that sibling file) instead of the real
 *    `fn_800905C0` (confirmed via the real relocation at this call site's
 *    own `lis`/`addi` pair).
 * 2) `WriteS16RecordFields`'s call was missing a genuine (if dead-in-the-callee) 7th
 *    argument - ground-truth disasm shows `li r9,0` immediately before the
 *    call even though the 0x20-byte callee body never reads r9; the real
 *    signature takes 7 args.
 * 3) The entity-spawn loop's rotation-matrix setup was calling
 *    `fn_801420F8` with a bogus m2c-guessed 3-arg signature
 *    (`(spawn, sub, s32)`) and then `memcpy`-ing 8 floats straight out of
 *    the per-entity TEMPLATE record into the spawned object's own rotation
 *    field - reading uninitialized/wrong template bytes instead of a real
 *    computed rotation, a genuine gameplay-visible spawn-orientation bug.
 *    `fn_801420F8`'s real, project-wide-confirmed signature is `void *
 *    fn_801420F8(Mtx44 dst, f32 farg0)` (a Y-axis rotation-matrix builder,
 *    see game/BuildRotationMatrices.h) - the real call builds a LOCAL Mtx44
 *    from the per-course carousel angle at `tmpl+0x14`, then copies its 3x3
 *    upper-left submatrix into the object's own `+0x44` field, exactly
 *    matching the already-confirmed sibling spawn loop in
 *    game/CourseSelectStateInit.c. `sub` (obj->0x74) is NOT one of
 *    fn_801420F8's arguments at all - the 2 `sub->` stores right before the
 *    call are unrelated, separate field writes.
 *
 * LevelStateAttractMode.c's own entity-spawn loop has the textually
 * IDENTICAL memcpy-based bug (same wrong fn_801420F8 signature/call shape)
 * - fix there too, not just here.
 *
 * Remaining gap after these 3 fixes is a real, chased-but-unresolved
 * register-allocation tie-break: retail caches `g_actorManager` into ONE
 * callee-saved register (r28) for the WHOLE function (reused at
 * MaybeResetActorManager/fn_800AD458/InitObjectPoolNodes/fn_800ABFE0/
 * the 2 `->0xC` field reads), while re-reading the raw global fresh only at
 * the 2 `->0x44` field reads (WriteS16RecordFields/fn_80134D70's args) - reproduced
 * here via a local `actorManager` variable read at the same early point in
 * the function (before `GameHeapAlloc`), used at the same call sites,
 * leaving the 2 `->0x44` reads as raw `g_actorManager` reads. This closed
 * the large majority of the gap, but our compile still uses 1 more
 * callee-saved register than retail (r23-r31 vs r24-r31) and a bigger stack
 * frame (0xe0 vs 0x90) - tried a bounded permuter run (~3500 iterations,
 * `-j 8 --best-only --stop-on-zero`), base score was anomalously high
 * (11240, not the "tens" a clean single-function base.c should show - this
 * function calls ~25 different `fn_` externs, several still-unlanded,
 * matching this project's own documented "heavy extern-to-unlanded-function
 * use inflates the score" caveat) and it plateaued without reaching 0 -
 * not chased further this session, a good candidate for a future longer run
 * or a structural lever (see kero_register_tiebreak_playbook).
 */
void InitLevelStateStrokePlay(void) {
/* real 0-arg signature, game/ConditionalHeapFree2.c */
/* real 0-arg signature, game/CreateFadeTask.c */
/* still-unclaimed callback target, passed by address only - confirmed via ground-truth disasm reloc at +0xe2/+0xee, NOT fn_80095334 (that's Attract Mode's own distinct callback, confirmed separately) */
#include "game/fn_800CCDE4.h"
#include "game/AllocScaleRecord.h"
#include "game/MaybeCreateFadeTask.h"
#include "game/fn_800ABFE0.h"
#include "game/fn_80007C20.h"
#include "game/fn_80008058.h"
#include "game/fn_80010238.h"
#include "game/fn_80050788.h"
#include "game/fn_80066F10.h"
#include "game/fn_8006D57C.h"
#include "game/fn_8006E3AC.h"
#include "game/fn_800905C0.h"
#include "game/SnapActorToGroundHeight.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
#include "game/WriteS16RecordFields.h"
/* real signature, game/fn_800ABFE0.c (no shared header) */

    u8 *ctx;
    s32 i;
    s32 channel;
    ActorManager *actorManager;
    s32 colorStart[4] __attribute__((aligned(16)));
    s32 colorEnd[4] __attribute__((aligned(16)));

    lbl_8029C142 = 0;
    actorManager = g_actorManager;

    ctx = (u8 *) GameHeapAlloc(0x86B0);
    g_levelData = ctx;
    memset(ctx, 0, 0x86B0);
    ctx[0] = 0;

    MaybeResetActorManager(actorManager);
    MaybeSetTaskManagerSlot(0, (void *) fn_800B9B10(1));
    ResetFontAtlases();
    FreeAllWidgetRecords();
    fn_800BC7EC();

    WriteS16RecordFields((void *) g_actorManager->eventRecords, 0, 0xDD, 0x2B, 0x13, 4, 0);

    ctx[0x85F0] = g_levelTransitionParams.courseIndex;
    ctx[0x85F1] = g_levelTransitionParams.exitReason;

    for (channel = 7; channel >= 4; channel--) {
        StopAmbientTrack(channel);
    }

    SetDvdReadMode(1);
    fn_800AD458(actorManager, &g_stateAssetTable[(s32) g_levelTransitionParams.courseIndex], 1, (s32) fn_800905C0);
    InitObjectPoolNodes(actorManager, ctx + 0x1164, 0);

    {
        /* 2 environment "zone" descriptor copies (3 words each) picked by
         * `ctx+0x2CE`/`ctx+0x2CF` from `g_resolvedCourseHandle.zones` -
         * byte-identical shape to Attract Mode's own init. */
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

    {
        u8 controllerType = ((SaveSlotData *) g_currentSaveSlot)->controllerType;
        g_levelTransitionParams.players[0].fieldA = controllerType;
        g_levelTransitionParams.players[1].fieldA = controllerType;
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

    /* Entity-template spawn loop - indexes THIS state's own lbl_80167778
     * table (not lbl_801677F8, see this function's own top comment). Every
     * per-entity field shape below is otherwise identical to Attract Mode's
     * own equivalent loop. */
    for (i = 0; i < (s32) g_resolvedCourseHandle.courseCount; i++) {
        u8 *tmpl = (u8 *) &g_resolvedCourseHandle.templates[i];
        u8 kind = tmpl[0];
        void *obj = fn_800ABFE0(actorManager, (u8 *) lbl_80167778 + (kind - 1) * 8,
            (void *) *(s32 *) ((u8 *) lbl_80167778 + kind * 8 - 4));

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

            *(f32 *) ((u8 *) sub + 0x18) = lbl_8029E8B4;
            *(s16 *) ((u8 *) sub + 0x78) = (s16) tmpl[0];

            /* BUG FIX: this was previously calling fn_801420F8 with the
             * wrong signature/args (`fn_801420F8(spawn, sub, *(s32*)(tmpl+
             * 0x14))`, a bogus 3-arg m2c guess) and then memcpy'ing 8 floats
             * straight out of the template record (tmpl+0x18) into obj's own
             * rotation-matrix field - reading uninitialized/wrong template
             * bytes instead of a real rotation matrix. fn_801420F8's real,
             * confirmed signature is `void *fn_801420F8(Mtx44 dst, f32
             * farg0)` (see game/BuildRotationMatrices.h) - a Y-axis
             * rotation-matrix builder. Ground-truth disasm confirms `sub` is
             * NOT one of its arguments (the 2 sub-> stores just above are
             * unrelated, separate field writes); the real dst is a LOCAL
             * Mtx44 stack buffer, and farg0 is `tmpl+0x14` read as a float
             * (the per-course carousel angle), matching the confirmed sibling
             * spawn loop in game/CourseSelectStateInit.c exactly. The 3x3
             * upper-left submatrix (skipping each row's own 4th column) is
             * then copied into obj's own +0x44 rotation field - real
             * gameplay-visible spawn-rotation bug, not a register tie-break. */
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

    /* Per-player character/costume claim - back to lbl_801677F8, the SAME
     * table Attract Mode's own init uses (see this function's own top
     * comment). */
    for (i = 0; i < (s32) g_levelTransitionParams.playerCount; i++) {
        u8 pick = lbl_8016E4A8[((u8 *) &g_levelTransitionParams)[4 + i]];
        if (fn_800CCDE4(*(s32 *) (lbl_801677F8 + pick * 8)) == -1) {
            LoadAndPlayAmbientTrackFromDvd(i + 4, pick);
        }
    }

    /* BUG FIX: was a truncating `ctx[0x2A0] = (u8) ...` byte store - real
     * disasm shows `stw r3, 0x2a0(r27)`, a full 32-bit word store. */
    *(s32 *) (ctx + 0x2A0) = fn_80050788();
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

    *(s16 *) (ctx + 0x2CC) = 0x5DC;
    fn_8006D57C(ctx + 0x808);
    *(s32 *) ((u8 *) actorManager->primaryWidget + 0x2F0) = 1;
    SetupVec3AddPairedSingle(actorManager->primaryWidget, ctx + 0x18, kStateFieldC150Zero,
        lbl_8029E8B4, kStateFieldC150Zero);
    *(f32 *) (ctx + 0x8600) = lbl_8029E8A0;
    fn_80066F10(ctx + 0x10000);
    fn_8006E3AC();
    *(ScaleRecord **) (ctx + 0x85F4) = AllocScaleRecord();

    if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
        fn_80134D70((s32) g_actorManager->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, NULL, ctx[0xF]);
    }

    colorStart[0] = (s32) kFadeColorBlackOpaqueStrokePlay[0];
    colorStart[1] = (s32) kFadeColorBlackOpaqueStrokePlay[1];
    colorStart[2] = (s32) kFadeColorBlackOpaqueStrokePlay[2];
    colorStart[3] = (s32) kFadeColorBlackOpaqueStrokePlay[3];
    colorEnd[0] = (s32) kFadeColorBlackTransparentStrokePlay[0];
    colorEnd[1] = (s32) kFadeColorBlackTransparentStrokePlay[1];
    colorEnd[2] = (s32) kFadeColorBlackTransparentStrokePlay[2];
    colorEnd[3] = (s32) kFadeColorBlackTransparentStrokePlay[3];
    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, colorStart, colorEnd,
        (s32) kFadeColorBlackTransparentStrokePlay[2], (s32) kFadeColorBlackTransparentStrokePlay[1], (s32) kFadeColorBlackTransparentStrokePlay[0], colorEnd,
        lbl_8029E8B4, lbl_8029E8B8);

    g_screenFadeOverlay.flags |= 1;
    *(s32 *) (ctx + 0x11C) = 0;
    *(s32 *) (ctx + 0x7C) = 0;

    g_frameTimeNeedsReset = 1;
}
