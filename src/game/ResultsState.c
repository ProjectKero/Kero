#include <dolphin/types.h>
#include <string.h>
#include "game/GameState.h"
#include "game/GameHeap.h"
#include "game/ActorManagerViewportWidgetHelpers.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/Message.h"
#include "game/fn_800BDC50.h"
#include "game/fn_8013F684.h"
#include "game/fn_8013F718.h"
#include "game/sweep_8013F710.h"
#include "game/game.h"
#include "game/fn_800AD458.h"
#include "game/fn_800BB260.h"
#include "game/fn_800BC7EC.h"
#include "game/MaybeResetActorManager.h"

extern s32 g_actorManager;
extern s8 g_frameTimeNeedsReset;
extern void *lbl_8029C0D8; /* results-screen context blob, allocated below */

extern void *lbl_80167448[];   /* g_levelAssetTable, see game/LevelState.c's own extern comment */
extern u8 lbl_80262718[0x3C0]; /* the shared "resolved course handle" blob, see game/fn_800AD458.c/game/LevelStateAttractMode.c's own extern comment */
extern struct { f32 a, b; } lbl_8016C3C0[0xA]; /* podium-slot position table, see game/sweep_data/sweep_data_8016A5F8.c */
extern u8 lbl_8016C458[0x14];  /* costume/state remap table, see that same file's own comment */
extern u8 lbl_801677F8[];      /* costume/character record table indexed by lbl_8016C458's own result * 8 */
extern void *lbl_8029BC64;     /* DVD asset table entry for this state's own message/UI texture data */
extern u8 lbl_802624E0[0x40];  /* shared fade widget */
extern u8 lbl_80262520[0xA0];  /* shared progress-bar widget, see game/LevelState.c's own use */
extern u16 lbl_8029C070;       /* course/table-index selector, see game/GameBoot.c's own use */
extern f32 lbl_8029DFC8, lbl_8029E014, lbl_8029E018; /* 3 position/rotation floats, same shape as PicwickState.c/ShopState.c's own fn_800BDC50 callers */
extern f32 lbl_8029E000, lbl_8029E01C, lbl_8029E008; /* fn_8013F718's own rect/duration floats */

extern void *fn_80070E44(u8 rank); /* one of this state's own not-yet-decompiled callees - allocates/looks up a per-rank UI record, real shape unconfirmed */
extern void *AllocScaleRecord(void);
extern s32 fn_8008AEE4(s32 flags);         /* allocates this state's own sound-source handle */
#include "game/fn_800CCDE4.h"
extern void fn_800CC770(s32 a, s32 b);     /* real signature unconfirmed */
extern void fn_8006E930(void *ctx, u8 flag, void *widget); /* real signature unconfirmed */

/* Real signature is the 4-register shape (entry/srcPtr/size/flags) - see
 * game/FlushMessageTextureCacheEntry.h's own comment and
 * game/HubTransitionEntry.c's identical local shadow. */
extern void MaybeFlushMessageTextureCacheEntry(void *entry, void *srcPtr, s32 size, s32 flags);

/**
 * @note Address: 0x8007177C
 * @note Size: 0x418
 *
 * Game state 7 (GAME_STATE_RESULTS)'s `init`. Allocates and zeroes a
 * 0x14D8-byte context blob (`lbl_8029C0D8`, see `game/ResultsStateUpdate.c`/
 * `game/ResultsStateExit.c` for this same global's other confirmed
 * fields), resets the actor manager/font atlases/UI machinery, and opens
 * this state's own sound-source handle (`ctx+0x13CC`, via `fn_8008AEE4`)
 * before synchronously streaming the current course's own asset table
 * (`lbl_80167448[lbl_8029C070]`, the SAME per-course asset table Champion/
 * Attract Mode/Stroke Play's own `init` functions stream from) via
 * `fn_800AD458`.
 *
 * Then, for each of the course's own scenery/entity templates at
 * `lbl_80262718+0x180` (bounded by its own `+0x54` count - the SAME
 * template array Attract Mode's/Stroke Play's own `init` spawn entities
 * from), looks up a per-rank UI record via `fn_80070E44` and, if found,
 * copies that template's own position (`+0x8/+0xC/+0x10`) and a kind byte
 * (`+0x14`, fed through `fn_801420F8`) into the record's own transform
 * fields - i.e. this builds the results screen's own 3D podium/trophy
 * scene from the course's own scenery data, not a gameplay computation.
 *
 * Picks a podium-layout base index from the player count
 * (`g_levelTransitionParams[2]`: 1 player -> 9, 2 -> 0, 3 -> 2, 4 -> 5)
 * into the 10-entry `lbl_8016C3C0` position table, then for each player
 * (bounded by that same count): if their ALREADY-COMPUTED rank byte
 * (`g_levelTransitionParams[0xA8+i]`) is non-negative, looks up that
 * rank's own UI record (`fn_80070E44`) and positions it via the podium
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
 * claiming) and calls `fn_800CC770` if the resulting record lookup
 * (`fn_800CCDE4`) fails - a per-player "make sure this costume's assets
 * are resident" check, not a scoring step.
 *
 * Finally allocates the 4 per-player `ScaleRecord*` widgets
 * (`ctx+0x13BC..0x13C8`, see `game/ConditionalHeapFree2.c`'s own
 * `AllocScaleRecord`) and configures the shared fade widget
 * (`lbl_802624E0`) for the results screen's own fade-in.
 *
 * No per-hole score accumulation, no "N holes played" check, and no
 * player-vs-player comparison anywhere in this function - every rank/
 * score value it touches (`g_levelTransitionParams[0xA8+i]`,
 * `+4+i*0x24`) is read-only here, already computed by whatever wrote
 * `g_levelTransitionParams` before this state was entered.
 *
 * NonMatching, not yet built/diffed against retail. Several call sites
 * (`fn_800BDC50`, `SetDvdReadMode`, `SetSyncDvdRead`, `fn_8013F684`) are
 * called here with fewer arguments than m2c's raw output suggested - the
 * extra values are leftover live registers from immediately-preceding
 * stores/calls (the SAME "real historical prototype mismatch, callee
 * ignores the extra register" class already documented at several other
 * call sites project-wide, e.g. `game/ForwardActorResultFromGameStateResults.c`),
 * not genuine arguments - each of those callees' OWN confirmed-matching
 * signature (cited via its real header) was used instead. `fn_80070E44`/
 * `fn_800CCDE4`/`fn_800CC770`/`fn_8006E930` are still undecompiled; their
 * signatures above are working guesses from this call site only.
 */
void MaybeInitResultsState(void) {
    u8 *ctx;
    void *actorManager = (void *) g_actorManager;
    void *viewport = *(void **) ((u8 *) actorManager + 0xC);
    s32 podiumBase;
    s32 i;

    lbl_8029C0D8 = GameHeapAlloc(0x14D8);
    ctx = (u8 *) lbl_8029C0D8;
    memset(ctx, 0, 0x14D8);
    ctx[0] = 0;
    ctx[4] = 0x10;

    MaybeResetActorManager(actorManager);
    ResetFontAtlases();
    fn_800BB260();
    fn_800BC7EC();

    *(s32 *) (ctx + 0x13CC) = fn_8008AEE4(0x100);
    SetDvdReadMode(1);
    fn_800AD458(actorManager, lbl_80167448[lbl_8029C070], 1, 0);

    for (i = 0; i < (s32) lbl_80262718[0x54]; i++) {
        u8 *tmpl = lbl_80262718 + 0x180 + i * 0x18;
        void *rec = fn_80070E44(tmpl[0]);

        if (rec != NULL) {
            *(f32 *) ((u8 *) rec + 0x44) = *(f32 *) (tmpl + 0x14);
            *(f32 *) ((u8 *) rec + 0x38) = *(f32 *) (tmpl + 8);
            *(f32 *) ((u8 *) rec + 0x3C) = *(f32 *) (tmpl + 0xC);
            *(f32 *) ((u8 *) rec + 0x40) = *(f32 *) (tmpl + 0x10);
        }
    }

    switch ((s32) g_levelTransitionParams[2]) {
    case 1: podiumBase = 9; break;
    case 2: podiumBase = 0; break;
    case 3: podiumBase = 2; break;
    case 4: podiumBase = 5; break;
    default: podiumBase = 0; break;
    }

    for (i = 0; i < (s32) g_levelTransitionParams[2]; i++) {
        s8 rank = (s8) g_levelTransitionParams[0xA8 + i];

        if (rank >= 0) {
            void *rec = fn_80070E44((u8) rank);

            if (rec != NULL) {
                *(f32 *) ((u8 *) rec + 0x38) = lbl_8016C3C0[podiumBase + i].a;
                *(f32 *) ((u8 *) rec + 0x40) = lbl_8016C3C0[podiumBase + i].b;
            }

            if (g_levelTransitionParams[0] == 4 || g_levelTransitionParams[0] == 5) {
                s32 j;

                for (j = 0; j < (s32) g_levelTransitionParams[2]; j++) {
                    if (rank == (s8) g_levelTransitionParams[4 + j * 0x24]) {
                        *(s32 *) (ctx + 0x98 + i * 4) = *(s32 *) (g_levelTransitionParams + 0x10 + j * 0x24);
                    }
                }
            }
        }
    }

    ctx[3] = g_levelTransitionParams[3];
    *(s32 *) ((u8 *) viewport + 0x2F0) = 0;
    fn_800BDC50(viewport, lbl_8029DFC8, lbl_8029E014, lbl_8029E018);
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

    for (i = 0; i < (s32) g_levelTransitionParams[2]; i++) {
        u8 costume = lbl_8016C458[g_levelTransitionParams[4 + i * 0x24]];

        /* Real bug fixed: was passing the raw record address instead of
         * dereferencing it - fn_800CCDE4's real signature takes a plain
         * s32 value (see its own header), matching the SAME
         * `*(s32 *)(lbl_801677F8 + idx * 8)` pattern already used by
         * LevelStateAttractMode.c/LevelStateStrokePlay.c's own identical
         * costume-claim loops against this same table. */
        if (fn_800CCDE4(*(s32 *) (lbl_801677F8 + costume * 8)) == -1) {
            fn_800CC770(i + 4, costume);
        }
    }

    *(void **) (ctx + 0x13BC) = AllocScaleRecord();
    *(void **) (ctx + 0x13C0) = AllocScaleRecord();
    *(void **) (ctx + 0x13C4) = AllocScaleRecord();
    *(void **) (ctx + 0x13C8) = AllocScaleRecord();

    fn_8013F684(lbl_802624E0, fn_800B9B10(5));
    fn_8013F718(lbl_802624E0, 1, lbl_8029E000, lbl_8029E01C, lbl_8029DFC8, lbl_8029E008);
    fn_8013F710((s8 *) lbl_802624E0, 1);
    lbl_80262520[0] = 0;
    lbl_802624E0[3] |= 1;
    *(s32 *) (ctx + 0x13D4) = -1;
    fn_8006E930(ctx, lbl_802624E0[3], lbl_802624E0);

    g_frameTimeNeedsReset = 1;
}
