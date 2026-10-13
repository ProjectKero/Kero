#include "game/BitArray.h"
#include <dolphin/types.h>
#include "game/TextureCatalog.h"
#include "game/AlignedMtx44.h"
#include <dolphin/gx.h>
#include "game/RenderPipeline.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/DrawQuad.h"
#include "game/Results.h"
#include "game/TextBanner.h"
#include "game/LevelTransitionParams.h"
#include "game/LocalizedText.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/ResultsScreenContext.h"
#include "game/SaveSlotState.h"
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"
#include "game/WidgetRecord.h"
#include "game/WidgetRecords.h"
#include "game/TypewriterText.h"
#include "game/MTRandom.h"
#include "game/RandomAndFloatSplitUtils.h"

#define MAX_SCORE 999999
#include "game/KeroVM.h"
#include "game/GameState.h"
#include "game/NowLoadingState.h"
#include "game/Scene.h"
/**
 * @note Address: 0x8006FFB4
 * @note Size: 0xB4
 * @note Match: 93.70% (fuzzy)
 *
 * `fcmpo cr0,f2,f0; cror eq,gt,eq; bne` is the PPC idiom for `>=`, so
 * `if (temp_f2 >= 2.0f)` reproduces it.
 *
 * Slot 8 (last entry) of the 8-entry function-pointer table `g_resultsPhaseHandlers`
 * (defined below), alongside UpdateResultsLeavePhase/
 * ResultsIdlePhase (game/Results.c, already landed as a real
 * no-op stub)/fn_80070D68/fn_80070978/fn_80070740/fn_80070340/
 * fn_80070068 - a per-state dispatch table, signature here is
 * (void *state, f32 deltaTime): an accumulator at state+0x8 advances by
 * deltaTime each call, and once it reaches >=2.0f a value at state+0x13D8
 * is snapped to state+0x13E0, otherwise state+0x13D8 is linearly
 * interpolated from state+0x13DC to state+0x13E0 by (accumulator*0.5f).
 * state+0x13D8/+0x13DC/+0x13E0 line up with the same offsets game's
 * KeroNatives_80026A30.c already names on g_resultsScreenContext
 * (OpTrySpendResultsMoney), suggesting this advances a
 * displayed-counter tween (e.g. a results-screen point/money tally) - not
 * confirmed the same struct instance though, so left as an opaque pointer.
 *
 * NonMatching, 2/45 instructions. The 0.0f/0.5f constants are referenced by
 * name as `extern const f32`. The remaining 2 diffs: kFloatTwo (0x8029DFE8)
 * regresses surrounding register scheduling when referenced by name (it is
 * used twice in this function, the `>=` compare and the clamp-store), and the
 * compiler-synthesized s32->f64 magic double (@570) is not expressible as a
 * source-level literal (MWCC's int-to-double cast sequence generates it). */
#include <dolphin/types.h>
#include <string.h>
#include "game/FadeState.h"
#include "game/PadTriggerPopup.h"
#include "game/ChampionLevel.h"
#include "game/PlayUISound.h"
#include "game/ResultsPhases.h"
#include "game/SfxEmitters.h"
#include "game/TextLinePair.h"
#include "game/FrontEnd.h"
#include "game/PoolNodeList.h"
#include "game/ReleasePoolNode.h"
#include <dolphin/types.h>
#include "game/AssetTables.h"
#include "game/SetAnimChannelNodeFlag.h"
#include "game/ActorTreeOps.h"
#include "game/DolphinRuntimeState.h"


#include "game/DvdReadMode.h"
#include "game/GameSystem.h"
#include "game/SetupHelpPopupWidget.h"
#include "game/PlanetSelectState.h"
#include "game/PlanetSelect.h"
#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "doom/z_zone.h"
#include "game/StopAmbientTrack.h"
#include "game/SetUnlockFlag.h"
#include "game/KeroNatives.h"
#include "game/SceneViewCameras.h"
#include "game/SceneCamera.h"
#include "game/ResourceSlotTable.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/game.h"
#include "game/main.h"
#include "game/ResolvedCourseHandle.h"
#include "game/Actor.h"
#include "game/RenderSlotExtraData.h"
#include "game/CameraMatrices.h"
#include "game/LoadResultsDemoArchive.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
#include "game/TextureCacheFade.h"

ResultsScreenContext *g_resultsScreenContext;

u8 kResultsPlaceBase[8] = {0, 0, 0, 2, 5};

/* The bonus points of each of the five categories. */
u8 g_resultsBonusPoints[8] = {100, 100, 100, 150, 200};

u8 gap_05_8016C624_data[0x4] = {0};

/* The characters' floor spots: two players start at row 0, three at 2, four
 * at 5 and one at 9. */
ResultsLayoutPoint g_resultsLayoutPoints[10] = {
    { -1.6f, 0.0f },
    { 1.6f, 0.0f },
    { -2.0f, 0.0f },
    { 0.0f, 0.0f },
    { 2.0f, 0.0f },
    { -2.0f, 0.0f },
    { -0.7f, 0.0f },
    { 0.7f, 0.0f },
    { 2.0f, 0.0f },
    { -0.7f, 0.0f },
};

/* Where each place's award banner is anchored (AssignResultsPlaceBanners). */
ResultsPlacePosition g_resultsPlacePositions[9] = {
    { 148.0f, 118.0f },
    { 480.0f, 118.0f },
    { 88.0f, 118.0f },
    { 320.0f, 118.0f },
    { 540.0f, 118.0f },
    { 88.0f, 118.0f },
    { 240.0f, 118.0f },
    { 400.0f, 118.0f },
    { 560.0f, 118.0f },
};

u8 g_resultsCostumes[CHARACTER_COUNT] = {
    0x08, 0x09, 0x13, 0x0A, 0x0A, 0x0B, 0x0B, 0x0E, 0x0E, 0x0C,
    0x0D, 0x10, 0x10, 0x11, 0x11, 0x0F, 0x0F, 0x12, 0x16, 0x17,
};

/* The results screen's phases, indexed by ResultsScreenContext.phase
 * (UpdateResultsState). */
ResultsPhaseHandler g_resultsPhaseHandlers[8] = {
    UpdateResultsLeavePhase,
    ResultsIdlePhase,
    UpdateResultsFadeOutPhase,
    UpdateResultsDigitRevealPhase,
    UpdateResultsDigitRollPhase,
    UpdateResultsTallyPhase,
    UpdateResultsPopupPhase,
    UpdateResultsMoneyCountPhase,
};

s8 g_characterModelParts[CHARACTER_COUNT][3] = {
    { 0, -1, -1 },   /* CHARACTER_SCOOTER */
    { 1, -1, -1 },   /* CHARACTER_PICWICK */
    { 2, -1, -1 },   /* CHARACTER_SLUGGY */
    { 3, -1, -1 },   /* CHARACTER_PAN_PAN_1 */
    { 4, -1, -1 },   /* CHARACTER_PAN_PAN_2 */
    { 5, -1, -1 },   /* CHARACTER_TIPPI_1 */
    { 6, -1, -1 },   /* CHARACTER_TIPPI_2 */
    { 7, -1, -1 },   /* CHARACTER_LUNK_1 */
    { 8, -1, -1 },   /* CHARACTER_LUNK_2 */
    { 9, -1, -1 },   /* CHARACTER_PAPPY */
    { 10, 20, 21 },  /* CHARACTER_PEPE_PAPPY_PAPOO */
    { 11, -1, -1 },  /* CHARACTER_WADDLELOT_1 */
    { 12, -1, -1 },  /* CHARACTER_WADDLELOT_2 */
    { 13, 22, -1 },  /* CHARACTER_SPARKY_WHOOSH_1 */
    { 14, 22, -1 },  /* CHARACTER_SPARKY_WHOOSH_2 */
    { 15, -1, -1 },  /* CHARACTER_KOSMO_1 */
    { 16, -1, -1 },  /* CHARACTER_KOSMO_2 */
    { 17, -1, -1 },  /* CHARACTER_GUMBAH_GOO */
    { 18, -1, -1 },  /* CHARACTER_KING_HIPPITY_HOP */
    { 19, -1, -1 },  /* CHARACTER_CAPTAIN_OINKA */
};

TexturedRect g_resultsAwardRect = { 37, 74, 133, 106, 0, 12288, 12288, 16384 };

TexturedRect g_resultsRects[16] = {
    { 70, 40, 570, 80, 0, 9557, 16000, 11264 },             /* 0: banner */
    { 409, 382, 601, 438, 4096, 11264, 10240, 13653 },      /* 1: money counter */
    { 494, 401, 510, 421, 10240, 11264, 10752, 12117 },     /* 2: money digit */
    { 53, 352, 157, 400, 0, 11264, 3328, 13312 },           /* 3: popup row, highlighted */
    { 53, 352, 157, 400, 0, 13312, 3328, 15360 },           /* 4: popup row */
    { 0, 0, 192, 80, 10240, 12288, 16384, 15701 },          /* 5: TickResultsQuadWidget's quad */
    { 152, 403, 184, 443, 0, 0, 1024, 1706 },               /* 6: tally digits, one player */
    { 31, 403, 63, 443, 0, 0, 1024, 1706 },                 /* 7-8: two players */
    { 433, 403, 465, 443, 0, 0, 1024, 1706 },
    { 0, 403, 32, 443, 0, 0, 1024, 1706 },                  /* 9-11: three players */
    { 248, 403, 280, 443, 0, 0, 1024, 1706 },
    { 476, 403, 508, 443, 0, 0, 1024, 1706 },
    { 7, 403, 39, 443, 0, 0, 1024, 1706 },                  /* 12-15: four players */
    { 149, 403, 181, 443, 0, 0, 1024, 1706 },
    { 339, 403, 371, 443, 0, 0, 1024, 1706 },
    { 505, 403, 537, 443, 0, 0, 1024, 1706 },
};

FloatUvUvCorners g_resultsAwardUvs[6] = {
    { 0, 1706, 5376, 4778 },
    { 5376, 1706, 12288, 4778 },
    { 12288, 1706, 16128, 4778 },
    { 0, 4778, 4800, 7850 },
    { 4800, 4778, 9152, 7850 },
    { 9152, 4778, 13504, 7850 },
};

/* Zero filler that pads this unit's .data to the next 8-byte boundary. */
#pragma explicit_zero_data on

#pragma explicit_zero_data reset

/* Writes the decimal digits of `value`, least significant first, then a 0xFF terminator. */
static inline void WriteScoreDigits(u8 *digits, s32 value) {
    do {
        *digits++ = value % 10;
        value /= 10;
    } while (value > 0);
    *digits = 0xFF;
}

/* Stops the looping tally sound. */
static inline void StopResultsSfxEmitter(ResultsScreenContext *ctx) {
    ReleasePoolNode(ctx->sfxEmitter->poolBackLink, ctx->sfxEmitter);
    ctx->sfxEmitter = NULL;
}

/**
 * @note Address: 0x8007177C
 * @note Size: 0x418
 * @note Match: 99.77% (fuzzy) 17 (objcmp) 17 (rawdiff)
 *
 * Game state 7 (GAME_STATE_RESULTS)'s `init`. Allocates and zeroes a
 * 0x14D8-byte context blob (`g_resultsScreenContext`, see `ResultsStateUpdate`/
 * `ResultsStateExit` for this same global's other confirmed
 * fields), resets the scene/font atlases/UI machinery, and opens
 * this state's typewriter message box (`ctx+0x13CC`, via `CreateTypewriterText`)
 * before synchronously streaming the current course's own asset table
 * (`g_stateAssetTable[g_pendingStageIndex]`, the SAME per-course asset table Champion/
 * Attract Mode/Stroke Play's own `init` functions stream from) via
 * `LoadStateScene`.
 *
 * Then, for each of the course's own scenery/entity templates at
 * `g_resolvedCourseHandle.templates` (bounded by its own `courseCount` field - the SAME
 * template array Attract Mode's/Stroke Play's own `init` spawn entities
 * from), spawns that template's character model actors via
 * `SpawnCharacterActor` and, if the primary part was created, copies that
 * template's own position (`+0x8/+0xC/+0x10`) and a kind byte
 * (`+0x14`, fed through `RotYToMtx44`) into the record's own transform
 * fields - i.e. this builds the results screen's 3D character scene from
 * the course's own scenery data, not a gameplay computation.
 *
 * Picks a slot-layout base index from the player count
 * (`g_levelTransitionParams[2]`: 1 player -> 9, 2 -> 0, 3 -> 2, 4 -> 5)
 * into the 10-entry `g_resultsLayoutPoints` position table, then walks the
 * players in place order (`g_levelTransitionParams.rank`, a character id per
 * place, stopping at the first negative one): spawns that character's actors
 * (`SpawnCharacterActor`) and stands them at the place's layout point. For
 * exit reasons 4 and 5 it also copies the score of the player with that
 * character id into the place's `time`.
 *
 * Loads this state's own message/UI texture entry (`g_awardTexCatPath`) via
 * `LoadDvdAssetEntry`, splits it into 2 message-texture-cache slots
 * (`ctx+0x80`/`ctx+0x8C`) via `FlushTextureCacheEntry`
 * (called here with the confirmed real 4-register shape - see that
 * function's own header comment), then for every player, remaps their
 * character through `g_resultsCostumes` to a voice bank in `g_sfxBanks` and
 * loads it via `LoadAndPlayAmbientTrackFromDvd` unless `FindAmbientTrackChannel` finds
 * it already loaded.
 *
 * Finally allocates the 4 per-player `TextBanner*` widgets
 * (`ctx+0x13BC..0x13C8`, see `FreeTextBanner`'s own
 * `AllocTextBanner`) and configures the shared fade-state struct
 * (`g_fadeState`) for the results screen's own fade-in.
 *
 * No per-hole score accumulation, no "N holes played" check, and no
 * player-vs-player comparison anywhere in this function - every rank/
 * score value it touches (`g_levelTransitionParams[0xA8+i]`,
 * `+4+i*0x24`) is read-only here, already computed by whatever wrote
 * `g_levelTransitionParams` before this state was entered.
 *
 * NonMatching: the course template loop's counter and pointer take each
 * other's saved registers.
 */
void InitResultsState(void) {
    Scene *scene = g_scene;
    CourseTemplateEntry *tmpl;
    s32 layoutBase;
    s32 i;

    g_resultsScreenContext = Z_Malloc(sizeof(*g_resultsScreenContext));
    memset(g_resultsScreenContext, 0, sizeof(ResultsScreenContext));
    g_resultsScreenContext->phase = 0;
    g_resultsScreenContext->flags = 0x10;

    ResetScene(scene);
    ResetFontAtlases();
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();

    g_resultsScreenContext->messageText = CreateTypewriterText(0x100);
    SetDvdReadMode(1);
    LoadStateScene(scene, &g_stateAssetTable[g_pendingStageIndex], TRUE, NULL);

    tmpl = g_resolvedCourseHandle.templates;
    for (i = 0; i < (s32) g_resolvedCourseHandle.courseCount; i++, tmpl++) {
        Actor *rec = SpawnCharacterActor(tmpl->kind);

        if (rec != NULL) {
            AlignedMtx44 rotMtx;

            RotYToMtx44(rotMtx.m, tmpl->yRotation);
            rec->basisRow0.x = rotMtx.m[0][0];
            rec->basisRow0.y = rotMtx.m[0][1];
            rec->basisRow0.z = rotMtx.m[0][2];
            rec->basisRow1.x = rotMtx.m[1][0];
            rec->basisRow1.y = rotMtx.m[1][1];
            rec->basisRow1.z = rotMtx.m[1][2];
            rec->basisRow2.x = rotMtx.m[2][0];
            rec->basisRow2.y = rotMtx.m[2][1];
            rec->basisRow2.z = rotMtx.m[2][2];
            rec->pos.x = tmpl->x;
            rec->pos.y = tmpl->y;
            rec->pos.z = tmpl->z;
        }
    }

    switch ((s32) g_levelTransitionParams.playerCount) {
    case 1: layoutBase = 9; break;
    case 2: layoutBase = 0; break;
    case 3: layoutBase = 2; break;
    case 4: layoutBase = 5; break;
    }

    for (i = 0; i < (s32) g_levelTransitionParams.playerCount; i++) {
        Actor *rec;

        if (g_levelTransitionParams.rank[i] < 0) {
            break;
        }
        rec = SpawnCharacterActor(g_levelTransitionParams.rank[i]);
        if (rec != NULL) {
            rec->pos.x = g_resultsLayoutPoints[layoutBase + i].x;
            rec->pos.z = g_resultsLayoutPoints[layoutBase + i].z;
        }

        if (g_levelTransitionParams.exitReason == 4 || g_levelTransitionParams.exitReason == 5) {
            s32 j;

            for (j = 0; j < (s32) g_levelTransitionParams.playerCount; j++) {
                if (g_levelTransitionParams.rank[i] == g_levelTransitionParams.players[j].id) {
                    g_levelTransitionParams.time[i] = g_levelTransitionParams.players[j].score;
                }
            }
        }
    }

    g_resultsScreenContext->unk03 = g_levelTransitionParams.field3;
    scene->activeView->status = 0;
    SetVec3(&scene->activeView->camera.eye, 0.0f, 1.2f, -4.5f);
    ResetSceneViewCameraAxes(scene->activeView);

    {
        s32 entrySize;
        TextureCatalog *entry = LoadDvdAssetEntry(&g_awardTexCatPath, &entrySize);

        if (entry != NULL) {
            FlushTextureCacheEntry(&g_resultsScreenContext->texCache[0], (u8 *) entry + entry->offsets[0],
                                   entry->offsets[1] - entry->offsets[0], 0x530);
            FlushTextureCacheEntry(&g_resultsScreenContext->texCache[1], (u8 *) entry + entry->offsets[1],
                                   entry->offsets[2] - entry->offsets[1], 0x530);
        }
        g_resultsScreenContext->awardTexBuffer = entry;
    }
    SetSyncDvdRead();

    for (i = 0; i < (s32) g_levelTransitionParams.playerCount; i++) {
        s32 costume = g_resultsCostumes[g_levelTransitionParams.players[i].id];

        if (FindAmbientTrackChannel(g_sfxBanks[costume].id) == -1) {
            LoadAndPlayAmbientTrackFromDvd(i + 4, costume);
        }
    }

    g_resultsScreenContext->banners[0] = AllocTextBanner();
    g_resultsScreenContext->banners[1] = AllocTextBanner();
    g_resultsScreenContext->banners[2] = AllocTextBanner();
    g_resultsScreenContext->banners[3] = AllocTextBanner();

    AttachMessageTextureCacheEntry(&g_fadeState, GetResourceSlot(5));
    InitFadeState(&g_fadeState, 1, 1.5f, 0.01f, 0.0f, 2.5f);
    SetFadeStateEasing(&g_fadeState, 1);
    g_fadeState.flags |= 1;
    g_screenFadeOverlay.kind = SCREEN_FADE_OVERLAY_KIND_INACTIVE;
    g_resultsScreenContext->bestTimePlayer = -1;
    LoadResultsDemoArchive(g_resultsScreenContext);

    g_frameTimeNeedsReset = 1;
}

/**
 * @note Address: 0x800712F0
 * @note Size: 0x48C
 * @note Match: 99.74% (fuzzy) 10 (objcmp) 10 (rawdiff)
 *
 * Game state 7 (GAME_STATE_RESULTS)'s `exit` - real post-round REWARD/
 * UNLOCK bookkeeping (course-completion counters, sound-test/gallery
 * unlock flags, a persistent points/money total), NOT a per-hole score
 * comparison or win-condition check.
 *
 * First, if `g_currentSaveSlot+0xC9` is set, latches `+0x6F`. Then
 * switches on the exit-reason byte `g_levelTransitionParams[0]`:
 *  - reason 0: bumps a "rounds played" counter at `g_currentSaveSlot+0x43`
 *    (capped at 10, firing achievement 0x28 the round it reaches the cap),
 *    then sets one bit of a 5-bit "course group cleared" field at
 *    `g_currentSaveSlot+0x74` (bit index derived from the course index at
 *    `g_levelTransitionParams[1]` via the SAME "0x1D/0x1C special-case,
 *    else (courseIndex-8)/4" mapping Champion/Attract Mode's own init use
 *    for course-group lookups) - firing achievement 0x2E once all 5 bits
 *    are set.
 *  - reasons 1 and 7 (share one body): if the locally-active player (index
 *    from `FindBestTimePlayer()`) has a stored rank of 0 (i.e. they placed 1st -
 *    `g_levelTransitionParams[0xA8+playerIdx]`), adds this round's earned-
 *    points delta (`g_resultsScreenContext+0x13E0` - see
 *    `KeroNatives_80026A30`'s own comment for how that
 *    delta itself is computed) into the persistent points/money total at
 *    `g_currentSaveSlot+0x70`, clamped to 999999. If `g_activeCourse` is
 *    non-NULL and the exit reason is exactly 1, ORs a per-group unlock bit
 *    into `+0x40`/`+0x44`, bumps a per-item-kind "seen" counter at
 *    `g_currentSaveSlot + ((g_activeCourse[3]>>3)&3)` (+0x3B bitfield,
 *    +0x3A running count) and a per-kind play counter at
 *    `+0x46 + g_activeCourse[0]*2`, firing `SetUnlockFlag(0)` once
 *    `+0x40` reaches 0x1F. Also, ONLY when reason is 1: walks the finisher
 *    list in `g_levelTransitionParams` looking for the FIRST one whose own
 *    `+4` byte reads 1, and for that finisher only, sets a bit of a
 *    SEPARATE 5-bit field at `g_currentSaveSlot+0x42` the same course-group
 *    way as the reason-0 branch above (firing achievement 1 once all 5
 *    bits are set) - CONFIRMED retail control flow via direct disasm
 *    (`b`/`bdnz` targets): the moment a match is found it jumps straight
 *    past the loop's own increment/counted-branch to the code after the
 *    loop, i.e. it's a real `break` after the first hit, NOT "for every
 *    finisher whose +4 reads 1" - only ever the first one gets recorded
 *    per call, even though multiple finishers could in principle satisfy
 *    it. Then bumps 2 more capped counters (`+0x88` up to 0x28, firing
 *    achievements 0x2B/0x2C at 0x28/0x14; `+0xF4` up to 10, firing
 *    `SetUnlockFlag(2)`/`SetUnlockFlag(5)` at 5/10). If the
 *    active player did NOT place 1st, instead just bumps `+0x86` (capped
 *    at 10, firing achievement 0x2A at the cap) and resets `+0xF4` to 0.
 *  - reason 7 additionally always ORs bit 0x80 into `+0x42`.
 *
 * Reason 7 is the "tutorial preset" exit reason set by game/
 * KeroNatives_8002A358.c's own `OpStartChampionOrStrokePlayPreset`
 * (which always drives Champion/Stroke-Play with course index 29 =
 * `g_stateAssetTable`'s "tutorial%s.db" entry - see that function's own
 * updated comment). `+0x42` bit 0x80 (separate from that same byte's 5
 * "world cleared" bits, set only in the reason-1 branch below) is
 * therefore the real persistent "tutorial completed" save flag; no code
 * found reads it back. `case 29: group = 0` immediately below
 * (and its reason-1-branch twin) is the SAME course-index special case
 * as LevelState's own `courseIndex == 0x1D` background-asset
 * branch - tutorial rounds are folded into course-group 0 (the "green
 * world" slot) for achievement/unlock bookkeeping purposes, reusing that
 * slot rather than getting a dedicated 6th group bit.
 *
 * Then, unconditionally: ticks 4 ambient sound channels down
 * (`StopAmbientTrack(7)`..`StopAmbientTrack(4)`), frees the results screen's own 4
 * per-player `TextBanner*` widgets (`g_resultsScreenContext+0x13BC..0x13C8`) and its
 * typewriter message box (`+0x13CC`), tears down the focus-overlay widget if
 * still active (`+0x14`), resets the shared UI/text machinery
 * (`FreeAllWidgetRecords`/`ReleaseAllPadTriggerPopupRecords`), resets the scene, frees the DVD
 * asset descriptor at `+0x98` if present, then frees the whole context
 * blob and clears `g_resultsScreenContext`.
 *
 * No per-hole running score field, no "have we played N holes" check, and
 * no comparison of one player's total against another's anywhere in this
 * function - every rank/placement byte it reads (`g_levelTransitionParams`'s
 * own `[0xA8+i]`/`[4+i*0x24]` fields) was already computed before the
 * Results state was ever entered (see `LevelStateExit`'s own
 * per-player copy-out, which likewise only COPIES a `field0x17` value it
 * never computes itself). This function's own real job is converting an
 * already-known outcome into persistent save-file rewards (currency,
 * achievement/unlock flags) - not determining that outcome.
 *
 * NonMatching: the cleared-course bit update gives the save slot, the byte
 * index and the loaded byte different volatile registers than retail's.
 */
void ExitResultsState(void) {
    s32 j;
    u8 *reasonPtr;

    if (g_currentSaveSlot->pendingUnlocks[0] != 0) {
        g_currentSaveSlot->unlocksNotice = 1;
    }

    reasonPtr = &g_levelTransitionParams.exitReason;
    if (*reasonPtr == 0) {
        u8 rounds = g_currentSaveSlot->soloClears;
        s32 group;

        if (rounds < 0xA) {
            rounds += 1;
            g_currentSaveSlot->soloClears = rounds;
            if (rounds >= 0xA) {
                UnlockBottleCap(0x28);
            }
        }

        switch ((s32) g_levelTransitionParams.courseIndex) {
        case 28: group = 4; break;
        case 29: group = 0; break;
        default:
            group = (s32) g_levelTransitionParams.courseIndex;
            group = (group - 8) / 4;
            break;
        }
        g_currentSaveSlot->soloWorldMask = (u8) (g_currentSaveSlot->soloWorldMask | (1 << group));
        if ((g_currentSaveSlot->soloWorldMask & 0x1F) == 0x1F) {
            UnlockBottleCap(0x2E);
        }
    } else if (g_levelTransitionParams.exitReason == 1 || g_levelTransitionParams.exitReason == 7) {
        s32 playerIdx = FindBestTimePlayer();

        /* Retail reads this rank byte as SIGNED (`extsb.`, not an
         * unsigned `cmplwi`) - written here as `(s8) ... == 0` to match,
         * while keeping the SAME if/else-if placement as the original
         * (first-place body first, not-first as a later `else if`) -
         * swapping which branch is the fall-through vs. the away-jump
         * target (tried and reverted) changes which body compiles as the
         * near/far branch and regresses this part of the match. */
        if (playerIdx >= 0 && g_levelTransitionParams.rank[playerIdx] == 0) {
            s32 total = g_currentSaveSlot->money + g_resultsScreenContext->moneyClamped;

            if (total < 0) {
                total = 0;
            } else if (total > 999999) {
                total = 999999;
            }
            g_currentSaveSlot->money = total;

            if (g_activeCourse != NULL && g_levelTransitionParams.exitReason == 1) {
                g_currentSaveSlot->worldMask |= 1 << g_activeCourse->world;
                g_currentSaveSlot->rivalsBeatenMask |= 1 << g_activeCourse->characterId;
                if (g_activeCourse->characterId != 1) {
                    u8 number = g_activeCourse->number;
                    s32 bit = BIT_ARRAY_MASK(number);
                    SaveSlotData *slot = g_currentSaveSlot;
                    u8 cleared = slot->clearedCourses[number >> 3];

                    if (!(cleared & bit)) {
                        slot->clearedCourses[number >> 3] = cleared | bit;
                        g_currentSaveSlot->progress++;
                    }
                }
                g_currentSaveSlot->rivalWins[g_activeCourse->characterId]++;
                if (g_currentSaveSlot->worldMask == 0x1F) {
                    SetUnlockFlag(0);
                }
            }

            if (g_levelTransitionParams.exitReason == 1) {
                /* Retail loads the finisher count straight into `ctr`
                 * and walks a raw incrementing pointer with `bdnz`, and -
                 * confirmed bug/quirk, not a naming gap - jumps
                 * straight past the rest of the finishers (and the
                 * loop's own increment) the moment ONE finisher's own `+4`
                 * byte reads 1, rather than continuing to check the rest:
                 * only the FIRST such finisher's course group is ever
                 * recorded per call. */
                {
                    u8 *rec = (u8 *) &g_levelTransitionParams;
                    s32 n = g_levelTransitionParams.playerCount;

                    for (; n > 0; n--) {
                        if (rec[4] == 1) {
                            s32 group;

                            switch ((s32) g_levelTransitionParams.courseIndex) {
                            case 28: group = 4; break;
                            case 29: group = 0; break;
                            default: group = ((s32) g_levelTransitionParams.courseIndex - 8) / 4; break;
                            }
                            g_currentSaveSlot->championFlags = (u8) (g_currentSaveSlot->championFlags | (1 << group));
                            if ((g_currentSaveSlot->championFlags & 0x1F) == 0x1F) {
                                UnlockBottleCap(1);
                            }
                            break;
                        }
                        rec += 0x24;
                    }
                }

                /* Retail re-reads this field FRESH from memory for
                 * EACH comparison (never keeps the just-incremented value
                 * in a register across the 2 threshold checks) - written
                 * here with no local, matching that. */
                if (g_currentSaveSlot->championWins < 0x28) {
                    g_currentSaveSlot->championWins += 1;
                    if (g_currentSaveSlot->championWins >= 0x28) {
                        UnlockBottleCap(0x2B);
                    }
                    if (g_currentSaveSlot->championWins >= 0x14) {
                        UnlockBottleCap(0x2C);
                    }
                }

                if (g_currentSaveSlot->winStreak < 0xA) {
                    g_currentSaveSlot->winStreak += 1;
                    if (g_currentSaveSlot->winStreak >= 5) {
                        SetUnlockFlag(2);
                    }
                    if (g_currentSaveSlot->winStreak >= 0xA) {
                        SetUnlockFlag(5);
                    }
                }
            }
        } else if (g_levelTransitionParams.exitReason == 1) {
            /* Same "always re-read fresh, never cache a u16 field in a
             * local" pattern confirmed above - retail reloads this
             * field from memory again for the post-increment check too. */
            if (g_currentSaveSlot->championLosses < 0xA) {
                g_currentSaveSlot->championLosses += 1;
                if (g_currentSaveSlot->championLosses >= 0xA) {
                    UnlockBottleCap(0x2A);
                }
            }
            g_currentSaveSlot->winStreak = 0;
        }

        if (g_levelTransitionParams.exitReason == 7) {
            g_currentSaveSlot->championFlags |= 0x80;
        }
    }

    for (j = 0; j < 4; j++) {
        StopAmbientTrack(7 - j);
    }

    FreeTextBanner(g_resultsScreenContext->banners[0]);
    FreeTextBanner(g_resultsScreenContext->banners[1]);
    FreeTextBanner(g_resultsScreenContext->banners[2]);
    FreeTextBanner(g_resultsScreenContext->banners[3]);
    DestroyTypewriterText(g_resultsScreenContext->messageText);

    if (g_resultsScreenContext->popupWidget != NULL) {
        ReleasePadTriggerPopupRecord(g_resultsScreenContext->popupWidget);
    }

    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    ResetScene(g_scene);

    if (g_resultsScreenContext->awardTexBuffer != NULL) {
        Z_Free(g_resultsScreenContext->awardTexBuffer);
        g_resultsScreenContext->awardTexBuffer = NULL;
    }

    Z_Free(g_resultsScreenContext);
    g_resultsScreenContext = NULL;
}

/**
 * @note Address: 0x800710A4
 * @note Size: 0x24C
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 8 (rawdiff)
 *
 * Game state 7 (GAME_STATE_RESULTS)'s `update`. `ctx` is the results
 * screen's own Z_Malloc'd 0x14D8-byte context blob (see
 * ResultsState's own `InitResultsState` for the allocation and
 * most of this struct's other confirmed fields) - held in the file-scope
 * global `g_resultsScreenContext` (already referenced by name, as a raw `void*`, by
 * 10+ other files; e.g.
 * ForwardActorResultFromGameStateResults reads its own `+0x13CC`
 * typewriter message box field).
 *
 * For each of `elapsedFrames` ticks: refreshes this frame's 4 `PadSlot*`
 * pointers at `ctx+0x70..0x7C` (port 0 reuses the already-current-frame
 * `g_padStatus` on the FIRST tick only, exactly the same idiom
 * `UpdateLevelState` uses for `g_levelData+0x2BC`), dispatches to
 * this screen's own current substate handler via `g_resultsPhaseHandlers[ctx[0]]`
 * (passing `ctx`, the port-0 pad, and this state's own delta-time) and, if
 * that handler returns a new state index different from `ctx[0]`, latches
 * `ctx[1]=oldState`/`ctx[0]=newState` and clears `ctx[2]`/`ctx+0x13E4`
 * (an "just changed substate" reset, same shape as every other per-mode
 * dispatch table). Ticks a "focus overlay" widget in/out
 * via `SetupHelpPopupWidget`/`ReleasePadTriggerPopupRecord` gated on `ctx+0x13E4`'s own flag byte,
 * accumulates elapsed time into each of the (up to 4) per-player
 * `TextBanner*` widgets at `ctx+0x13BC..0x13C8` (see
 * `FreeTextBanner`'s own `AllocTextBanner`) while
 * `IsTextBannerActive`/`IsTextBannerFinished` say that widget is both active and not yet
 * finished, then ticks the results screen's typewriter message box
 * (`ctx+0x13CC`) and its port-0 "newly pressed" input handlers
 * (`UpdateActiveWidgetRecords`/`UpdateActivePadTriggerPopupRecords`, passed 0 instead of the real `trg` bits
 * while `ctx+0x13E4` is set - i.e. input is swallowed while the substate
 * transition/overlay flag is active) plus the 2 shared fade structs
 * (`g_screenFadeOverlay`/`g_fadeState`).
 *
 * After the tick loop: resets/re-applies the shared text-window and
 * render-state machinery (`ResetRenderState`/`DrawChampionSceneFrame`/
 * `SetTextRenderState`), a further pair of per-context/per-sound-
 * source ticks (`DrawResultsScreen`/`DrawTypewriterText`), 2 more generic UI ticks
 * (`DrawActiveWidgetRecords`/`DrawActivePadTriggerPopupRecords`), and one-shot "finished" callbacks for the
 * 2 shared fade structs (`DrawScreenFadeOverlay`/`DrawFadeState`) before restoring render
 * state and finishing the frame copy - the SAME closing sequence shape
 * every other top-level state's own `update` uses.
 *
 * No per-player score/hole-count field, no cross-player comparison, and no
 * win-condition check anywhere in this function - it is a pure results-
 * screen UI tick (pad input routed to a substate dispatch table, widget
 * animation, message box housekeeping). Whatever computed each player's
 * displayed rank/score already happened before this state was ever
 * entered (see `ResultsState`'s own `InitResultsState`, which
 * only ever READS the already-populated `g_levelTransitionParams` rank/
 * score fields, never computes them).
 *
 * NonMatching: retail loads the tick length for the popup update before
 * picking the buttons to pass; this compile loads it after.
 */
void UpdateResultsState(s32 elapsedFrames) {
    s32 i;
    ResultsScreenContext *ctx = g_resultsScreenContext;

    for (i = 0; i < elapsedFrames; i++) {
        u8 oldState;
        s32 newState;
        s32 j;
        u32 trg;

        if (i > 0) {
            ctx->pads[0] = UpdatePadSystem(0);
        } else {
            ctx->pads[0] = g_padStatus;
        }
        ctx->pads[1] = UpdatePadSystem(1);
        ctx->pads[2] = UpdatePadSystem(2);
        ctx->pads[3] = UpdatePadSystem(3);

        newState = g_resultsPhaseHandlers[ctx->phase](ctx, ctx->pads[0], (1.0f / 30.0f));
        if (newState >= 0) {
            oldState = ctx->phase;
            if (newState != (s32) oldState) {
                ctx->prevPhase = oldState;
                ctx->phase = (u8) newState;
                ctx->phaseStep = 0;
                ctx->popupActive = FALSE;
            }
        }

        if (ctx->popupActive != 0) {
            if (ctx->popupWidget == NULL) {
                ctx->popupWidget = SetupHelpPopupWidget(5, -1, &ctx->texCache[1]);
            }
        } else if (ctx->popupWidget != NULL) {
            ReleasePadTriggerPopupRecord(ctx->popupWidget);
            ctx->popupWidget = NULL;
        }

        for (j = 0; j < 4; j++) {
            if (IsTextBannerActive(ctx->banners[j]) != 0 && IsTextBannerFinished(ctx->banners[j]) == 0) {
                AdvanceTextBanner(ctx->banners[j], (1.0f / 30.0f));
            }
        }
        TickChampionSceneFrame(g_scene, (1.0f / 30.0f));

        trg = ctx->pads[0]->trg;
        UpdateActiveWidgetRecords(trg, (1.0f / 30.0f));
        UpdateActivePadTriggerPopupRecords(1.0f / 30.0f, ctx->popupActive != 0 ? 0U : ctx->pads[0]->trg);

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, (1.0f / 30.0f));
        }
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, (1.0f / 30.0f));
        }
        UpdateTypewriterText(ctx->messageText, (1.0f / 30.0f));
    }

    ResetRenderState();
    DrawChampionSceneFrame(g_scene);
    SetTextRenderState();
    DrawResultsScreen(ctx);
    DrawTypewriterText(ctx->messageText);
    DrawActiveWidgetRecords();
    DrawActivePadTriggerPopupRecords();

    if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
        DrawScreenFadeOverlay(&g_screenFadeOverlay);
    }
    if (g_fadeState.phase != 0) {
        DrawFadeState(&g_fadeState);
    }

    RestoreRenderState();
    FinishFrameCopy();
}

/**
 * @note Address: 0x80071020
 * @note Size: 0x84
 * @note Match: 100%
 *
 * g_resultsPhaseHandlers[0]: waits for A, then leaves the results screen
 * for the front end (exitReason 2) or the world hub. While an actor event
 * is running (the event records' +0x4D4 word), or when flags bit 0x10 is
 * set (which it clears), the press is ignored for this frame.
 */
s32 UpdateResultsLeavePhase(ResultsScreenContext *ctx, PadSlot *pad, f32 dt) {
    if (g_scene->vm->widgetActive != 0 ||
        (ctx->flags & 0x10) != 0) {
        ctx->flags &= ~0x10;
        return -1;
    }

    if (pad->trg & 0x100) {
        if (g_levelTransitionParams.exitReason == 2) {
            g_gameStateFlags |= 0x1000;
            g_nextGameStateIndex = GAME_STATE_FRONT_END;
        } else {
            g_gameStateFlags |= 0x1000;
            g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
        }
    }

    return -1;
}

/**
 * @note Address: 0x80070E44
 * @note Size: 0x1DC
 * @note Match: 99.52% (fuzzy) 16 (objcmp) 16 (rawdiff)
 *
 * Spawns the model actors for `character` into the next slot of the
 * results context's `characterParts`.
 *
 * `g_characterModelParts[character]` lists up to 3 model ids
 * (negative = stop): most characters are one model, Pepe, Pappy and Papoo
 * (stacked) are three and Sparky & Whoosh two. Each id selects a `g_characterModels`
 * entry, spawned via `SpawnSceneModel`.
 *
 * Model actor `j` goes to `characterParts[characterCount][j]`; the first
 * also registers into `g_actorTable[characterCount]`.
 *
 * Every spawned part gets the same field setup already confirmed by
 * `WorldHubStateInit`'s own sibling spawn call (flags/eventIndex
 * reset, render-slot scale/modelKind/modelScale/height init, position
 * zeroed, rotation basis set to a Y-axis half turn,
 * `SnapActorToGroundHeight` finalize) plus a subtype byte (1 for the first/primary
 * part, 0xf for any secondary part) and an anim-channel flag via
 * `SetAnimChannelNodeFlag` (looked up per part id through
 * `g_characterPartAnims`, skipped when that byte is 0xFF; Pappy and Pepe, Pappy and
 * Papoo additionally always flag channel 6). Secondary parts (`j` > 0) are unlinked from the
 * global pool-node list and re-linked as children of the group's own
 * first part via `UnlinkPoolNode`/`LinkPoolNode`.
 *
 * Finally increments `characterCount` and returns the character's first
 * (primary) model actor.
 *
 * NonMatching: register allocation only. Retail keeps the parts pointer
 * in r30 and the part offset in r29 (swapped here).
 */
void *SpawnCharacterActor(Character character) {
    s8 *partPtr;
    void *scene = g_scene;
    void *rec;
    s32 j;
    s32 partId;

    partPtr = g_characterModelParts[character];

    for (j = 0; j < 3; j++, partPtr++) {
        partId = *partPtr;

        if (partId < 0) {
            break;
        }

        {
            ModelAsset *part = &g_characterModels[partId];
            rec = SpawnSceneModel(scene, &part->msfPath, part->name);

            /* Retail reloads the context pointer and characterCount at each
             * use below, so neither is cached in a local. */
            if (rec != NULL) {
                Actor *a = (Actor *) rec;
                u8 animByte;

                g_resultsScreenContext->characterParts[g_resultsScreenContext->characterCount][j] = rec;

                if (j == 0) {
                    g_actorTable[g_resultsScreenContext->characterCount] = rec;
                }

                animByte = g_characterPartAnims[partId];
                if (animByte != 0xff) {
                    SetAnimChannelNodeFlag((Actor *) rec, animByte, FALSE);
                }

                if (character == CHARACTER_PAPPY || character == CHARACTER_PEPE_PAPPY_PAPOO) {
                    SetAnimChannelNodeFlag((Actor *) rec, 6, FALSE);
                }

                a->subtype = (u8) ((j == 0) ? 1 : 0xf);

                a->flags = 0;
                a->eventIndex = 0;

                /* `a->extraData` is re-read before EACH of these 4 writes
                 * (retail: 4 separate `lwz r4, 0x74(r27)`), not cached. */
                ((RenderSlotExtraData *) a->extraData)->scale = 1.0f;
                ((RenderSlotExtraData *) a->extraData)->modelKind = (u16) character;
                ((RenderSlotExtraData *) a->extraData)->modelScale = 0.5f;
                ((RenderSlotExtraData *) a->extraData)->height = a->extentMax.y - a->extentMin.y;

                a->rot[0].x = -1.0f;
                a->rot[0].y = 0.0f;
                a->rot[0].z = 0.0f;
                a->rot[1].x = 0.0f;
                a->rot[1].y = 1.0f;
                a->rot[1].z = 0.0f;
                a->rot[2].x = 0.0f;
                a->rot[2].y = 0.0f;
                a->rot[2].z = -1.0f;

                a->pos.x = 0.0f;
                a->pos.y = 0.0f;
                a->pos.z = 0.0f;

                SnapActorToGroundHeight(rec);

                if (j > 0) {
                    UnlinkPoolNode(rec);
                    LinkPoolNode(g_resultsScreenContext->characterParts[g_resultsScreenContext->characterCount][0], rec);
                }
            }
        }

    }

    {
        ResultsScreenContext *ctx = g_resultsScreenContext;
        s32 count = ctx->characterCount;
        void *result = ctx->characterParts[ctx->characterCount][0];

        ctx->characterCount = count + 1;
        return result;
    }
}

/**
 * @note Address: 0x80070E3C
 * @note Match: 100%
 *
 * g_resultsPhaseHandlers[1]: stays put.
 */
s32 ResultsIdlePhase(ResultsScreenContext *ctx, PadSlot *pad, f32 dt) {

    return -1;

}

/**
 * @note Address: 0x80070D68
 * @note Size: 0xD4
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 3 (rawdiff)
 *
 * Results phase 2: fades the screen out and leaves the results state: back to
 * the front end after exit reasons 2, 4 and 5, to the world hub otherwise.
 */
s32 UpdateResultsFadeOutPhase(ResultsScreenContext *ctx_, PadSlot *pad, f32 dt) {
    ResultsScreenContext *ctx = (ResultsScreenContext *) ctx_;

    if (ctx->phaseStep == 0) {
        ctx->phaseStep = 1;
        InitFadeState(&g_fadeState, 2, 1.5f, 0.0f, 0.0f, 2.5f);
        SetFadeStateEasing(&g_fadeState, 1);
    }
    if (g_fadeState.elapsed >= g_fadeState.duration) {
        switch (g_levelTransitionParams.exitReason) {
        case 2:
        case 4:
        case 5:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_FRONT_END;
            break;
        default:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
            break;
        }
    }
    return -1;
}

/**
 * @note Address: 0x80070978
 * @note Size: 0x3F0
 * @note Match: 97.26% (fuzzy) 81 (objcmp) 81 (rawdiff)
 *
 * Results phase 3: reveals each player's time one digit column at a time,
 * every half second (0.5f), each column rolling up from blank to its
 * digit. Step 0 clears the digit state, writes every player's time as digits,
 * starts the tally sound and leaves the screen flagged as busy (flags bit 2,
 * not bit 1); bit 1 is set again once the last column is shown, when the
 * sound stops.
 *
 * NonMatching: step 0's digit-writing loop gives its pointers and scratch
 * values different volatile registers than retail's.
 */
s32 UpdateResultsDigitRevealPhase(ResultsScreenContext *ctx, PadSlot *pad, f32 dt) {
    s32 p;

    if (ctx->phaseStep == 0) {
        ctx->flags = (ctx->flags & ~1) | 2;
        ctx->timer = 0.0f;
        ctx->rollColumn = 0;
        memset(ctx->prevBonusDigits, 0xFF, sizeof(ctx->prevBonusDigits));
        memset(ctx->bonusDigits, 0xFF, sizeof(ctx->bonusDigits));
        for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
            s32 d;

            WriteScoreDigits(ctx->bonusDigits[p], g_levelTransitionParams.time[p]);
            ctx->prevBonusDigits[p][0] = ctx->bonusDigits[p][0];
            for (d = 0; d < 6; d++) {
                ctx->tally[p][d].roll = 0.0f;
                ctx->tally[p][d].next = ctx->tally[p][d].cur = 0xFF;
                ctx->tally[p][d].from = ctx->bonusDigits[p][d];
                ctx->tally[p][d].to = ctx->bonusDigits[p][d];
            }
        }
        ctx->sfxEmitter = SpawnSfxEmitterActor(0x18F, ctx->characterParts[0][0], 100.0f);
        ctx->phaseStep += 1;
    }

    ctx->timer += dt;
    if (ctx->timer >= 0.5f) {
        ctx->timer -= 0.5f;
        if (ctx->rollColumn < 6) {
            for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
                ScoreDigit *digit = &ctx->tally[p][ctx->rollColumn];

                digit->roll = 0.0f;
                digit->cur = digit->from;
            }
            ctx->rollColumn += 1;
            for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
                ctx->prevBonusDigits[p][ctx->rollColumn] = ctx->bonusDigits[p][ctx->rollColumn];
            }
            for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
                if (ctx->bonusDigits[p][ctx->rollColumn] != 0xFF) {
                    break;
                }
            }
            if (p >= g_levelTransitionParams.playerCount) {
                ctx->flags |= 1;
            }
        } else {
            ctx->flags |= 1;
        }
    }
    if (ctx->rollColumn < 6) {
        f32 progress = ctx->timer / 0.5f;

        for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
            ScoreDigit *digit = &ctx->tally[p][ctx->rollColumn];

            if (digit->from != 0xFF) {
                f32 sweep = 10.0f * progress;
                s32 whole = (s32) sweep;

                digit->roll = sweep - (f32) whole;
                digit->cur = digit->from + whole;
                if (digit->cur > 9) {
                    digit->cur -= 10;
                }
                digit->next = digit->cur + 1;
                if (digit->next > 9) {
                    digit->next -= 10;
                }
            }
        }
    }
    if (ctx->sfxEmitter != NULL && (ctx->flags & 1)) {
        StopResultsSfxEmitter(ctx);
    }
    return -1;
}

/**
 * @note Address: 0x80070740
 * @note Size: 0x238
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 7 (rawdiff)
 *
 * Results phase 4: rolls each player's score-bonus digits from their old to
 * their new values (the same roll as the tally, with a plain 0-9 wrap), over
 * 1.5f seconds. Step 0 loads the targets and starts the tally sound;
 * the sound stops when the roll finishes.
 */
s32 UpdateResultsDigitRollPhase(ResultsScreenContext *ctx, PadSlot *pad, f32 dt) {
    s32 p;
    f32 progress;

    if (ctx->phaseStep == 0) {
        for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
            s32 d;

            for (d = 0; d < 6; d++) {
                ctx->tally[p][d].roll = 0.0f;
                ctx->tally[p][d].to = ctx->bonusDigits[p][d];
            }
        }
        ctx->sfxEmitter = SpawnSfxEmitterActor(0x18F, ctx->characterParts[0][0], 100.0f);
        ctx->timer = 0.0f;
        ctx->phaseStep += 1;
    }

    ctx->timer += dt;
    if (ctx->timer >= 1.5f) {
        ctx->timer = 1.5f;
    }
    progress = ctx->timer / 1.5f;
    for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
        ScoreDigit *digit = ctx->tally[p];
        s32 d;

        for (d = 0; d < 6; d++, digit++) {
            if (digit->from != digit->to) {
                s32 steps = (s8) digit->to - (s8) digit->from;
                f32 rolled;
                s32 whole;
                s32 cur;

                if (steps < 0) {
                    steps += 10;
                }
                rolled = progress * (f32) steps;
                whole = (s32) rolled;
                digit->roll = rolled - (f32) whole;
                if (whole == 0) {
                    cur = digit->from;
                } else {
                    cur = whole + (s8) digit->from;
                    if (cur > 9) {
                        cur -= 10;
                    }
                }
                digit->cur = cur;
                cur++;
                if (cur > 9) {
                    cur -= 10;
                }
                digit->next = cur;
            }
        }
    }
    if (ctx->sfxEmitter != NULL && ctx->timer >= 1.5f) {
        StopResultsSfxEmitter(ctx);
    }
    return -1;
}

/**
 * @note Address: 0x80070340
 * @note Size: 0x400
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 7 (rawdiff)
 *
 * Results phase 5: the score tally. Step 0 hands every other player's time to
 * the winner (capped at 999999), turns each player's time into the digits to
 * roll to (keeping the old ones to roll from), credits the winner's score
 * record and the money counter, starts the tally sound and moves on. Every
 * frame the digits roll from their old to their new value over 1.5f
 * seconds, a blank target (0xFF) rolling to 0xA first, and the sound stops
 * when they settle.
 */
s32 UpdateResultsTallyPhase(ResultsScreenContext *ctx, PadSlot *pad, f32 dt) {
    s32 p;
    f32 progress;

    if (ctx->phaseStep == 0) {
        s32 winner;

        ctx->timer = 0.0f;
        winner = FindBestTimePlayer();
        for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
            if (p != winner) {
                g_levelTransitionParams.time[winner] += g_levelTransitionParams.time[p];
                g_levelTransitionParams.time[p] = 0;
            }
        }
        if ((u32) g_levelTransitionParams.time[winner] > 999999U) {
            g_levelTransitionParams.time[winner] = 999999;
        }
        for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
            if (g_levelTransitionParams.players[p].id == (s8) g_levelTransitionParams.rank[winner]) {
                g_levelTransitionParams.players[p].score = g_levelTransitionParams.time[winner];
                ctx->moneyCounter = g_levelTransitionParams.players[p].score;
            } else {
                g_levelTransitionParams.players[p].score = 0;
            }
            memcpy(ctx->prevBonusDigits[p], ctx->bonusDigits[p], 6);
            memset(ctx->bonusDigits[p], 0xFF, 6);
            WriteScoreDigits(ctx->bonusDigits[p], g_levelTransitionParams.time[p]);
        }
        ctx->moneyStart = ctx->moneyClamped = ctx->moneyCounter;
        for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
            s32 d;

            for (d = 0; d < 6; d++) {
                ctx->tally[p][d].roll = 0.0f;
                ctx->tally[p][d].to = ctx->bonusDigits[p][d];
                ctx->tally[p][d].from = ctx->prevBonusDigits[p][d];
            }
        }
        PlayUISound(0x189);
        ctx->sfxEmitter = SpawnSfxEmitterActor(0x18F, ctx->characterParts[0][0], 100.0f);
        ctx->phaseStep += 1;
    }

    ctx->timer += dt;
    if (ctx->timer >= 1.5f) {
        ctx->timer = 1.5f;
    }
    progress = ctx->timer / 1.5f;
    for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
        ScoreDigit *digit = ctx->tally[p];
        s32 d;

        for (d = 0; d < 6; d++, digit++) {
            if (digit->from != digit->to) {
                s32 target = (s8) digit->to;
                s32 steps;
                f32 rolled;
                s32 whole;

                if ((s8) digit->to < 0) {
                    target = 0xA;
                }
                steps = target - (s8) digit->from;
                if (steps < 0) {
                    steps += 10;
                }
                rolled = progress * (f32) steps;
                whole = (s32) rolled;
                digit->roll = rolled - (f32) whole;
                {
                    s32 cur = whole + (s8) digit->from;

                    if (target < 0xA) {
                        if (cur > 9) {
                            cur -= 10;
                        }
                        digit->cur = cur;
                        cur += 1;
                        if (cur > 9) {
                            cur -= 10;
                        }
                        digit->next = cur;
                    } else {
                        if (cur > 9) {
                            cur = 0xFF;
                        }
                        digit->cur = cur;
                        cur += 1;
                        if (cur > 9) {
                            cur = 0xFF;
                        }
                        digit->next = cur;
                    }
                }
            }
        }
    }
    if (ctx->sfxEmitter != NULL && ctx->timer >= 1.5f) {
        PlayUISound(0x18B);
        StopResultsSfxEmitter(ctx);
    }
    return -1;
}

/**
 * @note Address: 0x80070068
 * @note Size: 0x2D8
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 5 (rawdiff)
 *
 * Results phase 6: the screen's prompt. Step 0 resets the characters'
 * extras (character 0 gets the draw-flag bits, characters 1, 2 and 5 a reset
 * basis) and moves on; steps 2 and 3 open a two-item popup (one text pair per step
 * parity, in the current language) and clear the winner; steps 4 and 5 time
 * the prompt, swallow the pad while the help popup is up (held bit 0x400),
 * and store the answered item in `winner` before moving to step 6. Once past
 * step 2 with a winner chosen, it flags the screen as finished (flags bit 8).
 */
s32 UpdateResultsPopupPhase(ResultsScreenContext *ctx_, PadSlot *pad, f32 dt) {
    ResultsScreenContext *ctx = (ResultsScreenContext *) ctx_;
    s32 i; /* the loop index below, and where the popup answer lands */

    switch (ctx->phaseStep) {
    case 0:
        ctx->popupActive = 0;
        for (i = 0; i < ctx->characterCount; i++) {
            Actor *part = (Actor *) ctx->characterParts[i][0];

            switch (i) {
            case 0:
                part->flags |= 0x20000000 | 0x40;
                break;
            case 1:
            case 2:
            case 5:
                part->rot[0].x = 1.0f;
                part->rot[0].y = 0.0f;
                part->rot[0].z = 0.0f;
                part->rot[1].x = 0.0f;
                part->rot[1].y = 1.0f;
                part->rot[1].z = 0.0f;
                part->rot[2].x = 0.0f;
                part->rot[2].y = 0.0f;
                part->rot[2].z = 1.0f;
                break;
            }
        }
        ctx->phaseStep += 1;
        break;
    case 1:
        break;
    case 2:
    case 3:
        ctx->popup = AllocPadTriggerPopupRecord();
        if (ctx->popup != NULL) {
            if (!(ctx->phaseStep & 1)) {
                AddPadTriggerPopupItem(ctx->popup, 0, ((TextLinePair *) g_resultsPopupLinesA[GetLanguage()])->line0, 8);
                AddPadTriggerPopupItem(ctx->popup, 1, ((TextLinePair *) g_resultsPopupLinesA[GetLanguage()])->line1, 0);
            } else {
                AddPadTriggerPopupItem(ctx->popup, 0, ((TextLinePair *) g_resultsPopupLinesB[GetLanguage()])->line0, 8);
                AddPadTriggerPopupItem(ctx->popup, 1, ((TextLinePair *) g_resultsPopupLinesB[GetLanguage()])->line1, 0);
            }
            ctx->popup->flags &= ~5;
            ctx->popup->flags |= 0x4000;
            InitPadTriggerPopupRecord(ctx->popup, DrawResultsPromptPopup, 0x10, 0);
            ctx->popup->openness = 1.0f;
        }
        ctx->timer = 0.0f;
        ctx->phaseStep += 2;
        ctx->winner = -2;
        break;
    case 4:
    case 5:
        if (pad->held & 0x400) {
            ctx->popupActive = 1;
        } else {
            ctx->popupActive = 0;
            ctx->timer += dt;
            if (ctx->timer >= 25.132742f) {
                ctx->timer -= 25.132742f;
            }
            if (GetPadTriggerPopupResult(ctx->popup, &i) != 0) {
                ctx->winner = (s16) i;
                ctx->phaseStep = 6;
                ReleasePadTriggerPopupRecord(ctx->popup);
                ctx->popup = NULL;
            }
        }
        break;
    case 6:
        break;
    }
    if (ctx->phaseStep > 2 && ctx->bestTimePlayer >= 0) {
        ctx->flags |= 8;
    }
    return -1;
}

/**
 * @note Address: 0x8006FFB4
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 4 (rawdiff)
 *
 * g_resultsPhaseHandlers[7]: counts moneyCounter up from moneyStart to
 * moneyClamped over two seconds, then holds it there.
 */
s32 UpdateResultsMoneyCountPhase(ResultsScreenContext *ctx, PadSlot *pad, f32 dt) {
    f32 t;
    s32 start;

    if (ctx->phaseStep == 0) {
        ctx->flags |= 8;
        ctx->timer = 0.0f;
        ctx->phaseStep++;
    }
    ctx->timer += dt;
    t = ctx->timer;
    if (t >= 2.0f) {
        ctx->timer = 2.0f;
        ctx->moneyCounter = ctx->moneyClamped;
    } else {
        start = ctx->moneyStart;
        ctx->moneyCounter = start + (s32) (t / 2.0f * (f32) (ctx->moneyClamped - start));
    }
    return -1;
}

/**
 * @note Address: 0x8006FF98
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Shifts g_resultsScreenContext's own +0x0 byte into +0x1 (a 1-deep "previous
 * value" history slot), stores the new value's low byte into +0x0, and
 * resets +0x2 to 0 (a counter/timer, real purpose unconfirmed).
 */
void ShiftAndStoreHistoryByte(s32 value) {
    ResultsScreenContext *ctx = g_resultsScreenContext;

    ctx->prevPhase = ctx->phase;
    ctx->phase = (u8) value;
    ctx->phaseStep = 0;
}

/**
 * @note Address: 0x8006FEE4
 * @note Size: 0xB4
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 4 (rawdiff)
 *
 * Shows `text` in the Results screen's typewriter box, or clears it when
 * `text` is NULL, and sets or clears the context's message-shown flag
 * (bit 2) to match.
 */
void SetResultsMessageText(const char *text) {
    ResultsScreenContext *state = g_resultsScreenContext;

    SetTypewriterTextString(state->messageText, text);
    SetTypewriterTextPosition(state->messageText, 86.0f, 50.0f);
    SetTypewriterTextFont(state->messageText, 0);
    SetTypewriterTextUnk26(state->messageText, 0x12);
    SetTypewriterTextColor(state->messageText, 0xC800);
    SetTypewriterTextCharInterval(state->messageText, 0.05f);
    SetTypewriterTextFadeSpeed(state->messageText, 4.0f);

    if (text != NULL) {
        state->flags |= 4;
    } else {
        state->flags &= ~4;
    }
}

/**
 * @note Address: 0x8006FC38
 * @note Size: 0x2AC
 * @note Match: 100%
 *
 * Sets the four per-player banner records for the results screen. With `show`
 * clear every record goes back to type 0. Otherwise the players are ranked by
 * their time, largest first (ties keep player order), and each player's record
 * takes the type of its place (0xF + place after a level, reasons 1 and 7;
 * 0x11 + place after the others) and is anchored at the place's position, taken
 * from g_resultsPlacePositions (the other reasons start at the row that suits the
 * player count).
 */
void AssignResultsPlaceBanners(s32 show) {
    u8 a;
    u8 b;
    u8 place[4];
    u8 order[4];
    ResultsScreenContext *ctx = g_resultsScreenContext;
    s32 i;
    s32 j;
    s32 n;

    if (show != 0) {
        order[0] = 0;
        order[1] = 1;
        order[2] = 2;
        order[3] = 3;
        for (i = 0; i < g_levelTransitionParams.playerCount; i++) {
            for (j = i + 1; j < g_levelTransitionParams.playerCount; j++) {
                a = order[i];
                b = order[j];
                if ((u32) g_levelTransitionParams.time[a] < (u32) g_levelTransitionParams.time[b]) {
                    order[i] = b;
                    order[j] = a;
                }
            }
        }
        n = g_levelTransitionParams.playerCount;
        for (i = 0; i < n; i++) {
            place[order[i]] = i;
        }
        if (g_levelTransitionParams.exitReason == 1 || g_levelTransitionParams.exitReason == 7) {
            for (i = 0; i < g_levelTransitionParams.playerCount; i++) {
                SetTextBannerAnim(ctx->banners[i], place[i] + TEXT_BANNER_RESULTS_PAIR, 0);
                SetTextBannerAnchor(ctx->banners[i], g_resultsPlacePositions[i].x, g_resultsPlacePositions[i].y);
            }
        } else {
            s32 base = kResultsPlaceBase[g_levelTransitionParams.playerCount];

            for (i = 0; i < g_levelTransitionParams.playerCount; i++) {
                SetTextBannerAnim(ctx->banners[i], place[i] + TEXT_BANNER_RESULTS_PLACE, 0);
                SetTextBannerAnchor(ctx->banners[i], g_resultsPlacePositions[i + base].x, g_resultsPlacePositions[i + base].y);
            }
        }
        return;
    }
    for (i = 0; i < 4; i++) {
        SetTextBannerAnim(ctx->banners[i], TEXT_BANNER_NONE, 0);
    }
}

/**
 * @note Address: 0x8006FB68
 * @note Size: 0xD0
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 2 (rawdiff)
 *
 * Query the results screen's event scripts use: `arg` picks a value out of
 * the results context or the level transition parameters. 0 is the
 * character count minus one; 1 is bit 0 of the flags while in phase 3; 2 and
 * 3 are AwardRandomBonus and FindBestTimePlayer; 4 maps the exit reason (1 -> 1,
 * 7 -> 2, 0 -> 3, else 0); 5 is the winner; 6 is the exit reason itself.
 * Anything else gives 0.
 */
s32 GetResultsValue(s32 arg) {
    ResultsScreenContext *ctx = g_resultsScreenContext;

    switch (arg) {
    case 0:
        return ctx->characterCount - 1;
    case 1:
        if (ctx->phase == 3) {
            return ctx->flags & 1;
        }
        break;
    case 2:
        return AwardRandomBonus();
    case 3:
        return FindBestTimePlayer();
    case 4:
        if (g_levelTransitionParams.exitReason == 1) {
            return 1;
        }
        if (g_levelTransitionParams.exitReason == 7) {
            return 2;
        }
        return g_levelTransitionParams.exitReason == 0 ? 3 : 0;
    case 5:
        return ctx->winner;
    case 6:
        return g_levelTransitionParams.exitReason;
    }
    return 0;
}

/**
 * @note Address: 0x8006FA00
 * @note Size: 0x168
 * @note Match: 98.37% (fuzzy) 26 (objcmp) 26 (rawdiff)
 *
 * Finds the player with the best (largest) time among the level's players,
 * stores it in the results screen (`bestTimePlayer`) and returns it, or returns -1
 * when two players share the best time. Then orders the players by time,
 * best first, and hands their 1-based places to the event scripts through
 * the four step/choice slots at vm+0x14..+0x20.
 *
 * NonMatching: register allocation only - retail keeps the sort's counters
 * in r30/r31 and the best-time scan's count/flag in r0/r9 the other way round.
 */
s32 FindBestTimePlayer(void) {
    KeroVM *records;
    s32 best;
    s32 i;
    s32 tied;
    s32 bestTime;
    s32 count;
    s32 order[4];
    s32 a;
    s32 b;

    tied = 0;
    bestTime = -1;
    best = -1;
    records = g_scene->vm;
    count = g_levelTransitionParams.playerCount;
    for (i = 0; i < count; i++) {
        s32 t = g_levelTransitionParams.time[i];

        if (bestTime < t) {
            bestTime = t;
            best = i;
            tied = 0;
        } else if (bestTime == t) {
            tied = 1;
        }
    }
    if (tied != 0) {
        return -1;
    }
    g_resultsScreenContext->bestTimePlayer = best;
    order[1] = 1;
    order[0] = a = 0;
    order[2] = 2;
    order[3] = 3;
    for (; a < g_levelTransitionParams.playerCount; a++) {
        for (b = a + 1; b < g_levelTransitionParams.playerCount; b++) {
            s32 x = order[a];
            s32 y = order[b];

            if ((u32) g_levelTransitionParams.time[x] < (u32) g_levelTransitionParams.time[y]) {
                order[b] = x;
                order[a] = y;
            }
        }
    }
    records->globals[SCRIPT_GLOBAL_RESULTS_PLACE1] = order[0] + 1;
    records->globals[SCRIPT_GLOBAL_RESULTS_PLACE2] = order[1] + 1;
    records->globals[SCRIPT_GLOBAL_RESULTS_PLACE3] = order[2] + 1;
    records->globals[SCRIPT_GLOBAL_RESULTS_PLACE4] = order[3] + 1;
    return best;
}

/**
 * @note Address: 0x8006F794
 * @note Size: 0x26C
 * @note Match: 91.23% (fuzzy) 56 (objcmp) 56 (rawdiff)
 *
 * Awards a random bonus. Finds the player leading each of the five
 * per-player stats (two floats and three shorts, strictly greater than the
 * previous leader; ties go to the first player), picks a random category
 * that has a leader, and adds that category's bonus points to the leader's
 * score and time, capped at 999999. The leader's new time is written as
 * reversed decimal digits into the results screen's bonusDigits. Returns
 * (leader << 16) + category, or 0 when no category has a leader.
 *
 * NonMatching: the first loop's counters and running bests take different
 * volatile registers than retail's.
 */
s32 AwardRandomBonus(void) {
    s32 leader[5];
    f32 bestA;
    f32 bestB;
    s32 bestC;
    s32 bestD;
    s32 bestE;
    s32 i;
    s32 found;
    s32 j;
    s32 category;
    s32 winner;
    s32 bonus;
    u8 *digit;
    s32 value;

    bestA = bestB = 0.0f;
    bestC = bestD = 0;
    bestE = 0;
    leader[4] = -1;
    leader[3] = -1;
    leader[2] = -1;
    leader[1] = -1;
    leader[0] = -1;
    for (i = found = 0; i < g_levelTransitionParams.playerCount; i++) {
        if (bestA < g_levelTransitionParams.players[i].floatA) {
            bestA = g_levelTransitionParams.players[i].floatA;
            leader[0] = i;
            found |= 1;
        }
        if (bestB < g_levelTransitionParams.players[i].floatB) {
            bestB = g_levelTransitionParams.players[i].floatB;
            leader[1] = i;
            found |= 2;
        }
        if (bestC < g_levelTransitionParams.players[i].shortA) {
            leader[2] = i;
            bestC = g_levelTransitionParams.players[i].shortA;
            found |= 4;
        }
        if (bestD < g_levelTransitionParams.players[i].shortB) {
            leader[3] = i;
            bestD = g_levelTransitionParams.players[i].shortB;
            found |= 8;
        }
        if (bestE < g_levelTransitionParams.players[i].shortC) {
            leader[4] = i;
            bestE = g_levelTransitionParams.players[i].shortC;
            found |= 0x10;
        }
    }
    if (found != 0) {
        for (;;) {
            category = MTRandomSmall() % 5;
            winner = leader[category];
            if (winner < 0) {
                continue;
            }
            for (j = 0; j < g_levelTransitionParams.playerCount; j++) {
                if (g_levelTransitionParams.rank[j] != g_levelTransitionParams.players[winner].id) {
                    continue;
                }
                bonus = g_resultsBonusPoints[category];
                g_levelTransitionParams.players[winner].score += bonus;
                if ((u32) g_levelTransitionParams.players[winner].score > MAX_SCORE) {
                    g_levelTransitionParams.players[winner].score = MAX_SCORE;
                }
                g_levelTransitionParams.time[j] += bonus;
                if ((u32) g_levelTransitionParams.time[j] > MAX_SCORE) {
                    g_levelTransitionParams.time[j] = MAX_SCORE;
                }
                value = g_levelTransitionParams.time[j];
                digit = g_resultsScreenContext->bonusDigits[j];
                do {
                    *digit++ = value % 10;
                    value /= 10;
                } while (value > 0);
                *digit = 0xFF;
                return (j << 16) + category;
            }
        }
    }
    return 0;
}

/**
 * @note Address: 0x8006F76C
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Confirmed caller is OpSetActorResultFromGameStateThunk
 * (SetActorResultFromGameStateThunk), invoked for
 * GAME_STATE_RESULTS. Tail-forwards IsTypewriterTextFinished's return value,
 * passing the field at `g_resultsScreenContext+0x13CC` - genuinely a pointer
 * (IsTypewriterTextFinished dereferences it once more), cast at this one use
 * site rather than given a real struct field, since `g_resultsScreenContext`
 * itself is still an opaque untyped blob accessed via raw offset casts
 * project-wide (10+ files) - a real struct for it is a separate,
 * larger undertaking out of scope here.
 */
s32 IsResultsMessageFinished(void) {
    return IsTypewriterTextFinished(g_resultsScreenContext->messageText);
}

/**
 * @note Address: 0x8006F690
 * @note Size: 0xDC
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * NonMatching: 3 real bugs fixed, 1 residual accepted (needs
 * -use_lmw_stmw on to even get this close - see its Object() entry).
 *
 * Fix 1: `&TickResultsQuadWidget` (a function's address, passed as a callback
 * to SetWidgetRecordTick) must be declared with its real function type; as
 * data MWCC chooses sda21 addressing, but function addresses are always
 * far-addressed (lis/addi).
 * Fix 2: `SetWidgetRecordPivot(ptr, 0.5f, 0.5f)` passes the same global float
 * twice; MWCC loads it once (f1) and copies it to the 2nd arg register (f2)
 * via `fmr`. Materializing 2 locals (f1 = the load, f2 = f1) reproduces it.
 * Fix 3: the cleanup call is `FreeRecordHeapBuffers(void *arg0)`, which takes
 * the pointer being freed; retail keeps the loaded pointer in r3 (shared
 * between the null-check and the call argument), so passing the pointer
 * through keeps the null-check in r3.
 *
 * Residual: retail interleaves the ptr-reload for the `|= 0x400` flags
 * update AROUND the float-constant load/copy in a specific order
 * (reload, lfs, reload again, fmr, THEN the flags read/modify/write)
 * that no source statement ordering reproduces exactly.
 */

/**
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 */
void CreateResultsWidget(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    ResultsScreenContext *resultsScreenContext;
    WidgetRecord *widget2;
    f32 f1, f2;

    resultsScreenContext = g_resultsScreenContext;
    if (resultsScreenContext->widget != NULL) {
        FreeRecordHeapBuffers(resultsScreenContext->widget);
        resultsScreenContext->widget = NULL;
    }
    resultsScreenContext->widget = AllocWidgetRecord(arg0, arg1, arg2, arg3);
    f1 = 0.5f;
    f2 = f1;
    resultsScreenContext->widget->flags |= 0x400;
    SetWidgetRecordPivot(resultsScreenContext->widget, f1, f2);
    SetWidgetRecordTick(resultsScreenContext->widget, TickResultsQuadWidget, 0x10, 0);
    resultsScreenContext->widget->color = 0x80FF;
    widget2 = resultsScreenContext->widget;
    widget2->textOffsetX = 0;
    widget2->textOffsetY = 0xA;
    resultsScreenContext->widget->boxWidth = 0xC0;
    resultsScreenContext->widget->boxHeight = 0x50;
}

/**
 * @note Address: 0x8006F650
 * @note Size: 0x40
 * @note Match: 100%
 *
 * NonMatching, accepted - a 2-instruction r0-vs-r3 register tie-break
 * (raw_bytes_match: 2/16 words differ, both in the initial load+compare of
 * g_resultsScreenContext+0xC - retail picks r3, this compile picks r0 for a
 * value that's otherwise dead after the branch). Tried a separate local
 * variable, differently-typed comparisons, and inlining the field access
 * directly in the `if` - none changed MWCC's register choice. Same plateau
 * shared by the address-contiguous CreateResultsWidget (game/
 * CreateResultsWidget)'s own opening block. If g_resultsScreenContext+0xC
 * holds a record pointer, releases its heap-owned resources via
 * FreeRecordHeapBuffers (FreeRecordHeapBuffers, formerly fn_800BB074,
 * confirmed true 100% - this is its only known caller) and clears that field
 * to NULL.
 */

/**
 * @note Match: 100%
 */
void FreeResultsWidget(void) {
    ResultsScreenContext *resultsScreenContext;

    resultsScreenContext = g_resultsScreenContext;
    if (resultsScreenContext->widget != NULL) {
        FreeRecordHeapBuffers(resultsScreenContext->widget);
        resultsScreenContext->widget = NULL;
    }
}

/**
 * @note Address: 0x8006F5A4
 * @note Size: 0xAC
 * @note Match: 100%
 *
 * A results screen widget's tick (WidgetRecord::tickFn): in mode 3 (draw)
 * sets the record's 0x800 flag and draws the results screen's quad 5 with
 * the first cached text texture.
 *
 * Phase 2 has an explicit empty case: retail's compare tree
 * (`beq case; bge end; b end`) has the leftover `bge` of a lower case
 * label whose body was empty. Which phase it was is inferred, not seen.
 */
s32 TickResultsQuadWidget(void *self, s32 mode, u32 dtBits) {
    WidgetRecord *record = self;

    switch (mode) {
    case 2:
        break;
    case 3:
        record->flags |= 0x800;
        BindTextTexture(g_resultsScreenContext->texCache[0].boundIndex);
        SetRenderOption(0x18, 1);
        ClearVtxDesc(0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();
        DrawQuad(&g_resultsRects[5], 1);
        break;
    }
    return 0;
}

/**
 * @note Address: 0x8006F550
 * @note Size: 0x54
 * @note Match: 100%
 *
 * If the results screen has a widget, moves its typewriter cursor to
 * (`col`, `row`), clears flags bit 0x200 and gives it `text`. Called from
 * OpSetResultsWidgetText
 * (KeroNatives_80025B9C). Retail re-reads `context->widget`
 * for every access.
 */
void SetResultsWidgetText(s32 col, s32 row, char *text) {
    ResultsScreenContext *context = g_resultsScreenContext;

    if (context->widget != NULL) {
        context->widget->col = col;
        context->widget->row = row;
        context->widget->flags &= ~0x200;
        SetWidgetRecordText(context->widget, text);
    }
}

/**
 * @note Address: 0x8006F0D4
 * @note Size: 0x47C
 * @note Match: 94.24% (fuzzy) 96 (objcmp) 96 (rawdiff)
 *
 * Draws the results screen's own pieces, each by its phase and the context's
 * `flags` (bit 2: the banner; bit 8: the money counter and the award; bits 1
 * and 2: the score tally):
 *  - the banner rectangle;
 *  - the money counter, in phases 2, 6 (from its third frame, once there is a
 *    winner) and 7: the save slot's money plus the tally's, at most 999999,
 *    as up to six digits drawn right to left from x 60 in steps of 12;
 *  - in the other phases the score tally, one row per player (the rectangle
 *    row picked by the player count), six digit columns each. A settled digit
 *    is drawn whole; a rolling one is two quads, the digit going out and the
 *    next one coming in, each cut by the roll and slid vertically;
 *  - the award icons of the players' scale records, then (phase 6, flag 8)
 *    the award picture from the second texture.
 *
 * NonMatching: the instructions match; the tally loops' induction variables
 * (column, slide, shift, the two halves) take different callee-saved
 * registers than retail's.
 */
void DrawResultsScreen(ResultsScreenContext *ctx) {
    s32 player;
    s32 i;

    BindTextTexture(ctx->texCache[0].boundIndex);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();
    if (ctx->flags & 4) {
        DrawQuad(&g_resultsRects[0], 1);
    }

    switch (ctx->phase) {
    case 6:
        if (!(ctx->phaseStep > 2 && ctx->bestTimePlayer >= 0)) {
            break;
        }
    case 7:
    case 2:
        if (ctx->flags & 8) {
            s32 money;
            s32 x;

            DrawQuad(&g_resultsRects[1], 1);
            money = g_currentSaveSlot->money + g_resultsScreenContext->moneyCounter;
            if (money > 999999) {
                money = 999999;
            }
            x = 60;
            do {
                DrawQuadOffsetXU(&g_resultsRects[2], 1, x, (s16) ((money % 10 << 18) / 512));
                x -= 12;
                money /= 10;
            } while (money > 0);
        }
        break;
    default:
        if (ctx->flags & 3) {
            s32 rowBase;

            for (player = 0; player < g_levelTransitionParams.playerCount; player++) {
                s32 column;

                switch (g_levelTransitionParams.playerCount) {
                case 1:
                    rowBase = 6;
                    break;
                case 2:
                    rowBase = 7;
                    break;
                case 3:
                    rowBase = 9;
                    break;
                case 4:
                    rowBase = 12;
                    break;
                }
                for (column = 0; column < 6; column++) {
                    ScoreDigit *digit = &ctx->tally[player][column];

                    if (digit->cur != 0xFF || digit->next != 0xFF) {

                        if (0.0f == digit->roll && digit->cur != 0xFF) {
                            DrawQuadOffsetXU(&g_resultsRects[rowBase + player], 1, (4 - column) * 24, (s16) ((digit->cur << 19) / 512));
                        } else {
                            s32 dx = (4 - column) * 24;
                            TexturedRect quad;
                            s32 half;
                            s32 slide;

                            slide = (s32) (-40.0f * digit->roll);
                            quad.x0 = g_resultsRects[rowBase + player].x0 + dx;
                            quad.x1 = g_resultsRects[rowBase + player].x1 + dx;
                            for (half = 0; half < 2; half++) {
                                u8 value = (&digit->cur)[half];

                                if (value != 0xFF) {
                                    s32 du = (value << 19) / 512;

                                    quad.u0 = g_resultsRects[rowBase + player].u0 + du;
                                    quad.u1 = g_resultsRects[rowBase + player].u1 + (s16) du;
                                    if (slide <= 0) {
                                        quad.y0 = g_resultsRects[rowBase + player].y0;
                                        quad.y1 = g_resultsRects[rowBase + player].y1 + slide;
                                        quad.v0 = g_resultsRects[rowBase + player].v0 - (slide << 14) / 384;
                                        quad.v1 = g_resultsRects[rowBase + player].v1;
                                    } else {
                                        quad.y1 = g_resultsRects[rowBase + player].y1;
                                        quad.y0 = g_resultsRects[rowBase + player].y0 + slide;
                                        quad.v0 = g_resultsRects[rowBase + player].v0;
                                        quad.v1 = g_resultsRects[rowBase + player].v1 - (slide << 14) / 384;
                                    }
                                    if (quad.v0 < quad.v1) {
                                        DrawQuad(&quad, 1);
                                    }
                                }
                                slide += 40;
                            }
                        }
                    }
                }
            }
        }
        break;
    }

    for (i = 0; i < 4; i++) {
        if (IsTextBannerActive(ctx->banners[i]) != 0) {
            DrawTextBanner(ctx->banners[i], &ctx->texCache[0], &g_resultsAwardUvs[GetTextBannerAnim(ctx->banners[i]) - 0xF], 1, 1.0f);
        }
    }
    if (ctx->phase == 6 && (ctx->flags & 8)) {
        BindTextTexture(ctx->texCache[1].boundIndex);
        FlushChannelState();
        DrawQuad(&g_resultsAwardRect, 1);
    }
}

/**
 * @note Address: 0x8006EF64
 * @note Size: 0x170
 * @note Match: 94.13% (fuzzy) 14 (objcmp) 14 (rawdiff)
 *
 * The owner hook of the results screen's prompt popup (see
 * UpdateResultsPopupPhase), which takes over the popup's drawing (op 3): one
 * backdrop row per item, the highlighted item's row drawn from the lit
 * rectangle, then the first two items' texts at fixed spots in the lit or plain
 * colour. Ops 1 and 2 (and anything else) do nothing and let the popup carry
 * on; drawing reports itself handled.
 */
s32 DrawResultsPromptPopup(PadTriggerPopupRecord *record, s32 op, s32 arg) {
    switch (op) {
    case 2:
        return 0;
    case 3: {
        s32 y;
        s32 i;

        BindTextTexture(g_resultsScreenContext->texCache[0].boundIndex);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
        ClearVtxDesc(0);
        SetVtxAttr(0, 9, 1, 1, 3, 0);
        SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
        FlushChannelState();
        for (y = i = 0; i < record->itemCount; y += 0x28, i++) {
            if (record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) {
                DrawQuadOffsetY(&g_resultsRects[3], 3, y);
            } else {
                DrawQuadOffsetY(&g_resultsRects[4], 3, y);
            }
        }
        SetFontAtlas(0);
        BindTextTexture(-1);
        DrawTextLineById(0x4C, 0x16C, record->items[0].text, (record->items[0].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) ? 0x78FF : 0x49FF);
        DrawTextLineById(0x51, 0x194, record->items[1].text, (record->items[1].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) ? 0x78FF : 0x49FF);
        return 1;
    }
    default:
        return 0;
    }
}
