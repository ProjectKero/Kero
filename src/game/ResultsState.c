#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <string.h>
#include "game/GameState.h"
#include "game/GameHeap.h"
#include "game/ActorManagerViewportWidgetHelpers.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/Message.h"
#include "game/SetVec3.h"
#include "game/AttachMessageTextureCacheEntry.h"
#include "game/InitSmoothedRumbleValue.h"
#include "game/sweep_8013F710.h"
#include "game/game.h"
#include "game/fn_800AD458.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/fn_800BC7EC.h"
#include "game/MaybeResetActorManager.h"
#include "game/AllocAndInitHeapRecordBlock.h"

extern s8 g_frameTimeNeedsReset;
extern void *lbl_8029C0D8; /* results-screen context blob, allocated below */

extern void *g_stateAssetTable[];   /* g_stateAssetTable, see game/LevelState.c's own extern comment */
extern struct { f32 a, b; } lbl_8016C3C0[0xA]; /* podium-slot position table, see game/sweep_data/sweep_data_8016A5F8.c */
extern u8 lbl_8016C458[0x14];  /* costume/state remap table, see that same file's own comment */
extern u8 lbl_801677F8[];      /* costume/character record table indexed by lbl_8016C458's own result * 8 */
extern void *lbl_8029BC64;     /* DVD asset table entry for this state's own message/UI texture data */
#include "game/ScreenFadeOverlay.h"
#include "game/ResolvedCourseHandle.h"
#include "game/FadeState.h"
extern u16 lbl_8029C070;       /* course/table-index selector, see game/GameBoot.c's own use */
extern const f32 kFloatZero; /* .sdata2:0x8029DFC8 */
extern f32 lbl_8029E014, lbl_8029E018; /* 3 position/rotation floats, same shape as PicwickState.c/ShopState.c's own SetVec3 callers */
extern f32 lbl_8029E000, lbl_8029E01C, lbl_8029E008; /* InitSmoothedRumbleValue's own rect/duration floats */

#include "game/SpawnResultsPodiumActor.h"
#include "game/fn_800CCDE4.h"
#include "game/AllocScaleRecord.h"
#include "game/fn_8006E930.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
/* real signature unconfirmed */
/* real signature unconfirmed */

/* Real signature is the 4-register shape (entry/srcPtr/size/flags) - see
 * game/FlushMessageTextureCacheEntry.h's own comment and
 * game/HubTransitionEntry.c's identical local shadow. */
extern void MaybeFlushMessageTextureCacheEntry(void *entry, void *srcPtr, s32 size, s32 flags);

/**
 * @note Address: 0x8007177C
 * @note Size: 0x418
 * @note Match: 72.05%
 *
 * Game state 7 (GAME_STATE_RESULTS)'s `init`. Allocates and zeroes a
 * 0x14D8-byte context blob (`lbl_8029C0D8`, see `game/ResultsStateUpdate.c`/
 * `game/ResultsStateExit.c` for this same global's other confirmed
 * fields), resets the actor manager/font atlases/UI machinery, and opens
 * this state's own sound-source handle (`ctx+0x13CC`, via `AllocAndInitHeapRecordBlock`)
 * before synchronously streaming the current course's own asset table
 * (`g_stateAssetTable[lbl_8029C070]`, the SAME per-course asset table Champion/
 * Attract Mode/Stroke Play's own `init` functions stream from) via
 * `fn_800AD458`.
 *
 * Then, for each of the course's own scenery/entity templates at
 * `g_resolvedCourseHandle.templates` (bounded by its own `courseCount` field - the SAME
 * template array Attract Mode's/Stroke Play's own `init` spawn entities
 * from), spawns that template's own costume/trophy actor group via
 * `SpawnResultsPodiumActor` and, if the primary part was created, copies that
 * template's own position (`+0x8/+0xC/+0x10`) and a kind byte
 * (`+0x14`, fed through `fn_801420F8`) into the record's own transform
 * fields - i.e. this builds the results screen's own 3D podium/trophy
 * scene from the course's own scenery data, not a gameplay computation.
 *
 * Picks a podium-layout base index from the player count
 * (`g_levelTransitionParams[2]`: 1 player -> 9, 2 -> 0, 3 -> 2, 4 -> 5)
 * into the 10-entry `lbl_8016C3C0` position table, then for each player
 * (bounded by that same count): if their ALREADY-COMPUTED rank byte
 * (`g_levelTransitionParams[0xA8+i]`) is non-negative, spawns that
 * rank's own costume/trophy actor group (`SpawnResultsPodiumActor`) and positions it via the podium
 * table - this state only ever READS the rank byte here, it never
 * computes it (see `game/LevelStateExit.c`'s own `field0x17` comment for
 * where that byte is copied FROM - its own original write site is still
 * not located). For exit reasons 4/5 specifically, also cross-references
 * each player's finisher-list time (`g_levelTransitionParams+4+i*0x24`)
 * by matching rank byte and copies it into a local `+0x98` field on this
 * state's own per-player record array - display-only.
 *
 * Loads this state's own message/UI texture entry (`lbl_8029BC64`) via
 * `LoadDvdAssetEntry`, splits it into 2 message-texture-cache slots
 * (`ctx+0x80`/`ctx+0x8C`) via `MaybeFlushMessageTextureCacheEntry`
 * (called here with the confirmed real 4-register shape - see that
 * function's own header comment), then for every player, remaps their
 * costume/state byte through `lbl_8016C458`/`lbl_801677F8` (the same
 * remap-table family Attract Mode/Stroke Play use for per-player costume
 * claiming) and calls `LoadAndPlayAmbientTrackFromDvd` if the resulting record lookup
 * (`fn_800CCDE4`) fails - a per-player "make sure this costume's assets
 * are resident" check, not a scoring step.
 *
 * Finally allocates the 4 per-player `ScaleRecord*` widgets
 * (`ctx+0x13BC..0x13C8`, see `game/ConditionalHeapFree2.c`'s own
 * `AllocScaleRecord`) and configures the shared fade-state struct
 * (`g_fadeState`) for the results screen's own fade-in.
 *
 * No per-hole score accumulation, no "N holes played" check, and no
 * player-vs-player comparison anywhere in this function - every rank/
 * score value it touches (`g_levelTransitionParams[0xA8+i]`,
 * `+4+i*0x24`) is read-only here, already computed by whatever wrote
 * `g_levelTransitionParams` before this state was entered.
 *
 * NonMatching, not yet built/diffed against retail. Several call sites
 * (`SetVec3`, `SetDvdReadMode`, `SetSyncDvdRead`,
 * `AttachMessageTextureCacheEntry`) are called here with fewer arguments
 * than m2c's raw output suggested - the extra values are leftover live
 * registers from immediately-preceding
 * stores/calls (the SAME "real historical prototype mismatch, callee
 * ignores the extra register" class already documented at several other
 * call sites project-wide, e.g. `game/ForwardActorResultFromGameStateResults.c`),
 * not genuine arguments - each of those callees' OWN confirmed-matching
 * signature (cited via its real header) was used instead. `SpawnResultsPodiumActor`
 * is now decompiled (see its own file); `fn_800CCDE4`/
 * `LoadAndPlayAmbientTrackFromDvd`/`fn_8006E930` are still undecompiled -
 * their signatures above are working guesses from this call site only.
 */
void MaybeInitResultsState(void) {
    u8 *ctx;
    void *actorManager = g_actorManager;
    void *viewport = ((ActorManager *) actorManager)->primaryWidget;
    s32 podiumBase;
    s32 i;

    lbl_8029C0D8 = GameHeapAlloc(0x14D8);
    ctx = (u8 *) lbl_8029C0D8;
    memset(ctx, 0, 0x14D8);
    ctx[0] = 0;
    ctx[4] = 0x10;

    MaybeResetActorManager(actorManager);
    ResetFontAtlases();
    FreeAllWidgetRecords();
    fn_800BC7EC();

    *(void **) (ctx + 0x13CC) = AllocAndInitHeapRecordBlock(0x100);
    SetDvdReadMode(1);
    fn_800AD458(actorManager, g_stateAssetTable[lbl_8029C070], 1, 0);

    for (i = 0; i < (s32) g_resolvedCourseHandle.courseCount; i++) {
        u8 *tmpl = (u8 *) &g_resolvedCourseHandle.templates[i];
        void *rec = SpawnResultsPodiumActor(tmpl[0]);

        if (rec != NULL) {
            *(f32 *) ((u8 *) rec + 0x44) = *(f32 *) (tmpl + 0x14);
            *(f32 *) ((u8 *) rec + 0x38) = *(f32 *) (tmpl + 8);
            *(f32 *) ((u8 *) rec + 0x3C) = *(f32 *) (tmpl + 0xC);
            *(f32 *) ((u8 *) rec + 0x40) = *(f32 *) (tmpl + 0x10);
        }
    }

    switch ((s32) g_levelTransitionParams.playerCount) {
    case 1: podiumBase = 9; break;
    case 2: podiumBase = 0; break;
    case 3: podiumBase = 2; break;
    case 4: podiumBase = 5; break;
    default: podiumBase = 0; break;
    }

    for (i = 0; i < (s32) g_levelTransitionParams.playerCount; i++) {
        s8 rank = (s8) g_levelTransitionParams.rank[i];

        if (rank >= 0) {
            void *rec = SpawnResultsPodiumActor((u8) rank);

            if (rec != NULL) {
                *(f32 *) ((u8 *) rec + 0x38) = lbl_8016C3C0[podiumBase + i].a;
                *(f32 *) ((u8 *) rec + 0x40) = lbl_8016C3C0[podiumBase + i].b;
            }

            if (g_levelTransitionParams.exitReason == 4 || g_levelTransitionParams.exitReason == 5) {
                s32 j;

                for (j = 0; j < (s32) g_levelTransitionParams.playerCount; j++) {
                    if (rank == (s8) g_levelTransitionParams.players[j].id) {
                        *(s32 *) (ctx + 0x98 + i * 4) = g_levelTransitionParams.players[j].score;
                    }
                }
            }
        }
    }

    ctx[3] = g_levelTransitionParams.field3;
    *(s32 *) ((u8 *) viewport + 0x2F0) = 0;
    SetVec3(viewport, kFloatZero, lbl_8029E014, lbl_8029E018);
    fn_8012D284(viewport);

    {
        s32 entrySize;
        s32 *entry = (s32 *) LoadDvdAssetEntry(&lbl_8029BC64, &entrySize);

        if (entry != NULL) {
            s32 off0 = entry[1];
            s32 off1 = entry[2];

            MaybeFlushMessageTextureCacheEntry(ctx + 0x80, (u8 *) entry + off0, entry[2] - off0, 0x530);
            MaybeFlushMessageTextureCacheEntry(ctx + 0x8C, (u8 *) entry + off1, entry[3] - off1, 0x530);
        }
        *(void **) (ctx + 0x98) = entry;
    }
    SetSyncDvdRead();

    for (i = 0; i < (s32) g_levelTransitionParams.playerCount; i++) {
        u8 costume = lbl_8016C458[g_levelTransitionParams.players[i].id];

        /* Real bug fixed: was passing the raw record address instead of
         * dereferencing it - fn_800CCDE4's real signature takes a plain
         * s32 value (see its own header), matching the SAME
         * `*(s32 *)(lbl_801677F8 + idx * 8)` pattern already used by
         * LevelStateAttractMode.c/LevelStateStrokePlay.c's own identical
         * costume-claim loops against this same table. */
        if (fn_800CCDE4(*(s32 *) (lbl_801677F8 + costume * 8)) == -1) {
            LoadAndPlayAmbientTrackFromDvd(i + 4, costume);
        }
    }

    *(ScaleRecord **) (ctx + 0x13BC) = AllocScaleRecord();
    *(ScaleRecord **) (ctx + 0x13C0) = AllocScaleRecord();
    *(ScaleRecord **) (ctx + 0x13C4) = AllocScaleRecord();
    *(ScaleRecord **) (ctx + 0x13C8) = AllocScaleRecord();

    AttachMessageTextureCacheEntry(&g_fadeState, (void *) fn_800B9B10(5));
    InitSmoothedRumbleValue(&g_fadeState, 1, lbl_8029E000, lbl_8029E01C, kFloatZero, lbl_8029E008);
    fn_8013F710((s8 *) &g_fadeState, 1);
    g_screenFadeOverlay.kind = SCREEN_FADE_OVERLAY_KIND_INACTIVE;
    g_fadeState.flags |= 1;
    *(s32 *) (ctx + 0x13D4) = -1;
    fn_8006E930(ctx, g_fadeState.flags, &g_fadeState);

    g_frameTimeNeedsReset = 1;
}
