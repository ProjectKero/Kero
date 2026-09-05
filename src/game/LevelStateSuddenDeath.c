#include <dolphin/types.h>
#include <string.h>
#include "game/game.h"
#include "game/GameState.h"
#include "game/GameHeap.h"
#include "game/SoundEngineState.h"
#include "game/ConditionalHeapFree2.h"
#include "game/MaybeInitObjectPoolNodes.h"
#include "game/MaybeResetActorManager.h"
#include "game/AllocActor.h"
#include "game/fn_800AD458.h"
#include "game/fn_800CB8D8.h"
#include "game/fn_800BB260.h"
#include "game/fn_800BC7EC.h"
#include "game/fn_800BDC60.h"
#include "game/fn_80134D70.h"
#include "game/SetTaskManagerSlot.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/WorkerThread.h"
#include "game/fn_801400A0.h"

extern u8 lbl_80262520[0xA0]; /* the shared progress-bar widget, see game/LevelState.c's own use */
extern s32 g_actorManager;
extern s32 g_textClearColor;
extern s8 g_frameTimeNeedsReset;
extern f32 kRoundDataField0x3CZero;
extern void *lbl_80167448[]; /* g_levelAssetTable, see game/LevelState.c's own extern comment */
extern u8 lbl_8016E728[0x14]; /* per-player character/costume selection lookup, see this file's own comment */
extern u8 lbl_801677F8[]; /* costume/character record table indexed by lbl_8016E728's own result * 8, real stride/shape unconfirmed */
extern u8 lbl_8016E850[40 * 0x2C]; /* the SAME 40-entry course table game/NewGameSetup.c reads (stride 0x2C) */
extern u8 lbl_8029BD80; /* NewGameSetup.c's own multi-tick counter, -1 = idle */
extern s16 lbl_8029C15C[6]; /* NewGameSetup.c's own pre-shuffled course-table index buffer */
extern u8 lbl_80262718[0x3C0]; /* real backing storage, see game/DolphinRuntimeState.c/game/fn_800AD458.c's own use */
extern s32 lbl_80262AD8[]; /* the shared 640-entry render-slot-handle array */
extern f32 lbl_8014C810[4]; /* a real rect/threshold-pair, same shape as game/LevelState.c's own lbl_80143650 */
extern f32 lbl_8014C820[4]; /* a 2nd real rect, same shape as game/LevelState.c's own lbl_80143660 */
extern f32 lbl_8029E9E0;
extern f32 lbl_8029E9F4; /* 1.0f, matches game/LevelState.c's own lbl_8029C8DC */
extern f32 lbl_8029E9F8; /* matches game/LevelState.c's own lbl_8029C8C8 */
extern f32 lbl_8029C158; /* running elapsed-time accumulator, see game/LevelStateUpdateSuddenDeath.c's own use */

/**
 * @note Address: 0x80098018
 * @note Size: 0x5B4
 *
 * Game state 0x10 (GAME_STATE_SUDDEN_DEATH)'s `init` - a real sibling of
 * game/LevelState.c's MaybeInitLevelState: allocates and zeroes the SAME
 * 0x86B0-byte `g_levelData` blob, copies the same course/mode byte pair
 * out of `g_levelTransitionParams` (`+0x85F0`=course index, `+0x85F1`=
 * mode byte), and sets up the same shared progress-bar widget
 * (`lbl_80262520`) via `fn_801400A0`.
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
 *    `g_levelAssetTable` entry (`lbl_80167448[courseIndex]`) Champion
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
 *    finisherIndex+4]]`, then claims it via `fn_800CC770`/`fn_800CCDE4` if
 *    not already claimed - real per-player setup, not present in
 *    Champion's own init at all.
 *
 * Also allocates a "main actor" via `AllocActor(3, 0, -1)` and a handful
 * of Sudden-Death-only per-level fields (a 0x5DC-tick countdown at
 * `ctx+0x2CC`, an initial gauge value at `ctx+0x8600` from `lbl_8029E9E0`,
 * 2 environment "zone" descriptor copies from `lbl_80262718+0x15C` into
 * `ctx+0x2D0..0x2E4`) and populates a per-scene entity list from
 * `lbl_80262718`'s own `+0x180` array (bounded by its own `+0x54` count)
 * via the shared `fn_800ABFE0`/`AllocRenderSlotFromKey` render-slot
 * allocator - real field offsets confirmed via m2c + disasm cross-check,
 * but several sub-struct layouts (the entity-template record, the
 * per-entity spawn-parameter block) are NOT independently confirmed and
 * are kept as raw offset casts rather than guessed struct types.
 *
 * `fn_80134D70`'s real call here (confirmed via ground-truth disasm, NOT
 * m2c's own guess which dropped an argument) is
 * `fn_80134D70(g_actorManager->0x44, lbl_80262718.0x6A, NULL, ctx->0xF)` -
 * matching the already-confirmed 4-arg header shape
 * (game/fn_80134D70.h). `AllocScaleRecord` (0x800A4AD8) is called with
 * its real confirmed 0 args (NOT the 2 stale bogus args
 * game/LevelState.c's own call site still uses - see that file's own
 * `fn_800A4AD8` extern, which is the SAME address under its pre-rename
 * name and has a latent argument-count bug of its own, out of scope
 * here).
 *
 * NOT YET raw_bytes_match-verified byte-exact (large function, several
 * still-unnamed `fn_` callees, at least one genuinely under-determined
 * stack-local layout in the entity-spawn loop) - real control flow/field
 * offsets/call shapes above are all confirmed via m2c + ground-truth
 * disasm cross-check where explicitly noted, not guessed wholesale.
 */
void MaybeInitLevelStateSuddenDeath(void) {
    extern s32 fn_800063B4(void); /* real 0-arg, s32-returning signature, game/fn_800063B4.c */
    extern void *AllocScaleRecord(void); /* real 0-arg signature, game/ConditionalHeapFree2.c */
    extern void fn_80095334(void); /* still-unclaimed callback target, passed by address only */
    extern void fn_8006D57C(void *ctx);
    extern void fn_80066F10(void *ctx);
    extern void fn_8006E3AC(void);
    extern s32 fn_80050788(void);
    extern s32 fn_800CCDE4(s32 a);
    extern void fn_800CC770(s32 a, s32 b);
    extern void fn_80010238(void *ctx);
    extern void fn_800B1B38(void *entity);
    extern void fn_801420F8(f32 *out, void *a, s32 b);
    extern void *fn_800ABFE0(void *unused, void *b, void *c); /* real signature, game/fn_800ABFE0.c (no shared header) */

    u8 *ctx;
    s32 i;
    s32 rectA[4] __attribute__((aligned(16)));
    s32 rectB[4] __attribute__((aligned(16)));

    MaybeResetActorManager((void *) g_actorManager);
    lbl_8029C158 = kRoundDataField0x3CZero;
    MaybeSetTaskManagerSlot(0, (void *) fn_800B9B10(1));
    ResetFontAtlases();
    fn_800BB260();
    fn_800BC7EC();

    ctx = (u8 *) GameHeapAlloc(0x86B0);
    g_levelData = ctx;
    memset(ctx, 0, 0x86B0);

    ctx[0] = 0;
    ctx[0x85F0] = g_levelTransitionParams[1];
    ctx[0x85F1] = g_levelTransitionParams[0];

    SetDvdReadMode(1);
    fn_800AD458((void *) g_actorManager, &lbl_80167448[(s32) g_levelTransitionParams[1]], 1, (s32) fn_80095334);
    MaybeInitObjectPoolNodes(g_actorManager, ctx + 0x1164, 0);

    {
        /* 2 environment "zone" descriptor copies (3 words each) picked by
         * `ctx+0x2CE`/`ctx+0x2CF` from a 0xC-stride table at
         * `lbl_80262718+0x15C` - real per-word meaning not confirmed. */
        u8 *table = lbl_80262718 + 0x15C;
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
        extern void fn_80008058(void *ctx, s32 playerIndex, void *record);
        u8 *record = g_levelTransitionParams;

        for (i = 0; i < (s32) g_levelTransitionParams[2]; i++) {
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
            fn_800CB8D8(*(s32 *) ((u8 *) g_actorManager + 0x1C), (u8 *) actorObj + 0x38, &adjusted, heightTarget);
            *(f32 *) ((u8 *) actorObj + 0x3C) = adjusted;
        }
    }

    /* Populate this state's own scene-entity list from lbl_80262718's own
     * template array (`+0x180`, 0x18-byte stride, bounded by its own
     * `+0x54` count) via the shared render-slot allocator - real
     * per-entity template/spawn-record field shapes not independently
     * confirmed, kept as raw offset casts. */
    for (i = 0; i < (s32) *(u8 *) (lbl_80262718 + 0x54); i++) {
        u8 *tmpl = lbl_80262718 + 0x180 + i * 0x18;
        u8 kind = tmpl[0];
        void *obj = fn_800ABFE0((void *) g_actorManager, &lbl_801677F8[(kind - 1) * 8],
            (void *) *(s32 *) (lbl_801677F8 + kind * 8 - 4));

        if (obj != NULL) {
            void *sub = *(void **) ((u8 *) obj + 0x74);
            s32 flags;
            u16 field2 = *(u16 *) (tmpl + 2);
            f32 spawn[3];
            f32 out[9];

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
                    lbl_80262AD8[(field2 * 4 & 0x3FFFC) / 4] = (s32) obj;
                }
            }

            *(f32 *) ((u8 *) sub + 0x18) = lbl_8029E9F4;
            *(s16 *) ((u8 *) sub + 0x78) = (s16) tmpl[0];
            fn_801420F8(spawn, sub, *(s32 *) (tmpl + 0x14));

            out[0] = spawn[0];
            /* Remaining fields at obj+0x48..0x64 come from the SAME
             * per-entity template block below +0x14 - real exact word
             * layout not independently confirmed (m2c's own guess treated
             * these as 8 discontiguous incoming stack "parameters", almost
             * certainly a mis-decoded local block rather than real
             * arguments - kept as a direct block copy here instead). */
            memcpy(out + 1, tmpl + 0x18, sizeof(f32) * 8);

            *(f32 *) ((u8 *) obj + 0x44) = out[0];
            memcpy((u8 *) obj + 0x48, out + 1, sizeof(f32) * 8);

            *(f32 *) ((u8 *) obj + 0x38) = *(f32 *) (tmpl + 8);
            *(f32 *) ((u8 *) obj + 0x3C) = *(f32 *) (tmpl + 0xC);
            *(f32 *) ((u8 *) obj + 0x40) = *(f32 *) (tmpl + 0x10);

            fn_800B1B38(obj);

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
    for (i = 0; i < (s32) g_levelTransitionParams[2]; i++) {
        u8 pick = lbl_8016E728[g_levelTransitionParams[4 + i]];
        if (fn_800CCDE4(*(s32 *) (lbl_801677F8 + pick * 8)) == -1) {
            fn_800CC770(i + 4, pick);
        }
    }

    ctx[0x2A0] = (u8) fn_80050788();
    /* fn_80050788's real return type/shape is unconfirmed - kept as a
     * plain call here, matching m2c's own reconstruction; not
     * independently decompiled. */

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
    *(s32 *) (*(u8 **) ((u8 *) g_actorManager + 0xC) + 0x2F0) = 1;
    fn_800BDC60(*(void **) ((u8 *) g_actorManager + 0xC), ctx + 0x18, kRoundDataField0x3CZero,
        lbl_8029E9F4, kRoundDataField0x3CZero);
    *(f32 *) (ctx + 0x8600) = lbl_8029E9E0;
    fn_80066F10(ctx + 0x10000);
    fn_8006E3AC();
    *(void **) (ctx + 0x85F4) = AllocScaleRecord();

    if ((s16) *(u16 *) (lbl_80262718 + 0x6A) != 0) {
        fn_80134D70(*(s32 *) ((u8 *) g_actorManager + 0x44), *(u16 *) (lbl_80262718 + 0x6A), NULL, ctx[0xF]);
    }

    rectA[0] = (s32) lbl_8014C810[0];
    rectA[1] = (s32) lbl_8014C810[1];
    rectA[2] = (s32) lbl_8014C810[2];
    rectA[3] = (s32) lbl_8014C810[3];
    rectB[0] = (s32) lbl_8014C820[0];
    rectB[1] = (s32) lbl_8014C820[1];
    rectB[2] = (s32) lbl_8014C820[2];
    rectB[3] = (s32) lbl_8014C820[3];
    fn_801400A0(lbl_80262520, 1, rectA, rectB,
        (s32) lbl_8014C820[2], (s32) lbl_8014C820[1], (s32) lbl_8014C820[0], rectB,
        lbl_8029E9F4, lbl_8029E9F8);

    lbl_80262520[3] |= 1;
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
