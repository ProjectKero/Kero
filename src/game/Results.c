#include <stddef.h>
#include "doom/z_zone.h"
#include "game/Actor.h"
#include "game/ActorPool.h"
#include "game/AnimSkeleton.h"
#include "game/AssetTables.h"
#include "game/GetStreamBufferLimit.h"
#include "game/InflateBuffer.h"
#include "game/ActorTreeOps.h"
#include "game/LevelTransitionParams.h"
#include "game/LoadResultsDemoArchive.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/ModelExtraData.h"
#include "game/ModelKeyTable.h"
#include "game/ResultsScreenContext.h"
#include "game/Results.h"
#include "game/Scene.h"
#include "game/ServiceLargeStreamBuffer.h"
#include "game/StreamBuffer.h"
#include "game/CloseStreamBufferSlot.h"
#include "game/OpenDvdAudioStream.h"
#include "musyx/musyx.h"
#include <dolphin/types.h>
#include "game/Planet.h"
#include "game/BitArray.h"
#include "game/TextureCatalog.h"
#include "game/AlignedMtx44.h"
#include "game/RenderPipeline.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/DrawQuad.h"
#include "game/TextBanner.h"
#include "game/LocalizedText.h"
#include "game/Font.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/SaveSlotState.h"
#include "game/WidgetRecord.h"
#include "game/WidgetRecords.h"
#include "game/TypewriterText.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "dolphin/gx/GXEnum.h"
#include "game/Character.h"
#include "game/WorldHubCourse.h"
#include <string.h>
#include "game/KeroVM.h"
#include "game/GameState.h"
#include "game/FadeState.h"
#include "game/PadTriggerPopup.h"
#include "game/PlayUISound.h"
#include "game/ResultsPhases.h"
#include "game/SfxEmitters.h"
#include "game/TextLinePair.h"
#include "game/FrontEnd.h"
#include "game/PoolNodeList.h"
#include "game/SetAnimChannelNodeFlag.h"
#include "game/DolphinRuntimeState.h"
#include "game/DvdReadMode.h"
#include "game/GameSystem.h"
#include "game/PollPads.h"
#include "game/SetupHelpPopupWidget.h"
#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "game/StopAmbientTrack.h"
#include "game/SetUnlockFlag.h"
#include "game/KeroNatives.h"
#include "game/SceneViewCameras.h"
#include "game/SceneCamera.h"
#include "game/ResourceSlotTable.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/ResolvedCourseHandle.h"
#include "game/CameraMatrices.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
#include "game/TextureCacheFade.h"
#include "game/VertexFormats.h"
#include "game/SfxIds.h"


/* Section `index` of the demo archive, inflated into a new heap buffer: the
 * archive starts with a table of section offsets, and a section is its
 * decompressed size followed by the deflate stream. The decompressed size
 * is stored to `sizeOut` if given. NULL if the allocation or inflate fails. */
static inline void *InflateArchiveSection(u8 *archive, s32 index, s32 *sizeOut) {
    s32 start = ((s32 *) archive)[index];
    s32 length = ((s32 *) archive)[index + 1] - start;
    s32 *section = (s32 *) (archive + start);
    s32 size = *section;
    void *data = Z_Malloc(size);

    if (data != NULL) {
        if (InflateBuffer(data, &size, section + 1, length - 4) != 0) {
            FREE(data);
        }
        if (sizeOut != NULL) {
            *sizeOut = size;
        }
    }
    return data;
}

/* Picks the first part's model when it has one, else the second's, into
 * `actor` and `extra`, and returns that extra data. */
static inline ModelExtraData *PickResultsPart(Actor **actor, ResultsScreenContext *ctx, ModelExtraData **extra) {
    ModelExtraData *partExtra;

    (*actor) = ((ModelExtraData *) ctx->characterParts[1][0]->extraData)->modelKind != 0 ? ctx->characterParts[1][0] : ctx->characterParts[2][0];
    partExtra = (*actor)->extraData;
    (*extra) = partExtra;
    return partExtra;
}
#define MAX_SCORE 999999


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
    ReleaseActor(ctx->sfxEmitter->poolBackLink, ctx->sfxEmitter);
    ctx->sfxEmitter = NULL;
}

/* Award banners play animations 0xF on; their UVs are indexed from 0. */
static inline s32 AwardUvIndex(s32 anim) {
    return anim - 0xF;
}

/* A rolling tally digit: the digit going out and the one coming in, each
 * cut by the roll and slid vertically, at column `column` of `rect`. */
static inline void DrawRollingDigit(ScoreDigit *digit, TexturedRect *rect, s32 column) {
    TexturedRect quad;
    s32 slide;
    s32 half;

    slide = (-40.0f * digit->roll);
    quad.x0 = rect->x0 + (4 - column) * 24;
    quad.x1 = rect->x1 + (4 - column) * 24;
    for (half = 0; half < 2; half++) {
        u8 value = (&digit->cur)[half];

        if (value != 0xFF) {
            quad.u0 = rect->u0 + (s16) (((value * 8) << 16) / 512);
            quad.u1 = rect->u1 + (s16) (((value * 8) << 16) / 512);
            if (slide <= 0) {
                quad.y0 = rect->y0;
                quad.y1 = rect->y1 + slide;
                quad.v0 = rect->v0 - (slide << 14) / 384;
                quad.v1 = rect->v1;
            } else {
                quad.y0 = rect->y0 + slide;
                quad.y1 = rect->y1;
                quad.v0 = rect->v0;
                quad.v1 = rect->v1 - (slide << 14) / 384;
            }
            if (quad.v0 < quad.v1) {
                DrawQuad(&quad, 1);
            }
        }
        slide += 40;
    }
}

/* One backdrop row per popup item, the highlighted item's from the lit
 * rectangle. */
static inline void DrawResultsPromptRows(PadTriggerPopupRecord *record) {
    s32 i;

    for (i = 0; i < record->itemCount; i++) {
        s32 y = i * 0x28;

        if (record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) {
            DrawQuadOffsetY(&g_resultsRects[3], 3, y);
        } else {
            DrawQuadOffsetY(&g_resultsRects[4], 3, y);
        }
    }
}

/**
 * @note Address: 0x8007177C
 * @note Size: 0x418
 * @note Match: 100%
 *
 * Game state 7 (GAME_STATE_RESULTS)'s `init`. Allocates and zeroes the
 * results context (`g_resultsScreenContext`), resets the scene, font
 * atlases and UI, opens the typewriter message box (`messageText`), and
 * loads the course's scene (`g_stateAssetTable[g_pendingStageIndex]`, the
 * same per-course entry Champion, Attract Mode and Stroke Play load).
 *
 * Then spawns each of the course's templates
 * (`g_resolvedCourseHandle.templates`, `courseCount` of them) with
 * `SpawnCharacterActor` and places it at the template's position and Y
 * rotation - the results screen's 3D scenery.
 *
 * Picks a slot-layout base index from the player count
 * (1 player -> 9, 2 -> 0, 3 -> 2, 4 -> 5)
 * into the 10-entry `g_resultsLayoutPoints` position table, then walks the
 * players in place order (`g_levelTransitionParams.rank`, a character id per
 * place, stopping at the first negative one): spawns that character's actors
 * (`SpawnCharacterActor`) and stands them at the place's layout point. For
 * exit reasons 4 and 5 it also copies the score of the player with that
 * character id into the place's `time`.
 *
 * Loads the award texture catalog (`g_awardTexCatPath`) and splits it into
 * the 2 texture-cache slots (`texCache`), then for every player, remaps
 * their character through `g_resultsCostumes` to a voice bank in
 * `g_sfxBanks` and loads it via `LoadAndPlayAmbientTrackFromDvd` unless
 * `FindAmbientTrackChannel` finds it already loaded.
 *
 * Finally allocates the 4 per-player `TextBanner` widgets (`banners`) and
 * sets up `g_fadeState` for the results screen's fade-in.
 *
 * Ranks and scores are only read here; they were computed into
 * `g_levelTransitionParams` before this state was entered.
 */
void InitResultsState(void) {
    Scene *scene;
    s32 layoutBase;
    s32 i;
    CourseTemplateEntry *tmpl;

    scene = g_scene;
    g_resultsScreenContext = Z_Malloc(sizeof(*g_resultsScreenContext));
    memset(g_resultsScreenContext, 0, sizeof(ResultsScreenContext));
    g_resultsScreenContext->phase = RESULTS_PHASE_LEAVE;
    g_resultsScreenContext->flags = RESULTS_FLAG_SKIP_WAIT;

    ResetScene(scene);
    ResetFontAtlases();
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();

    g_resultsScreenContext->messageText = CreateTypewriterText(0x100);
    SetDvdReadMode(1);
    LoadStateScene(scene, &g_stateAssetTable[g_pendingStageIndex], TRUE, NULL);

    tmpl = g_resolvedCourseHandle.templates;
    for (i = 0; i < g_resolvedCourseHandle.courseCount; i++, tmpl++) {
        Actor *rec = SpawnCharacterActor(tmpl->kind);

        if (rec != NULL) {
            AlignedMtx44 rotMtx;

            RotYToMtx44(rotMtx.m, tmpl->yRotation);
            rec->rot[0].x = rotMtx.m[0][0];
            rec->rot[0].y = rotMtx.m[0][1];
            rec->rot[0].z = rotMtx.m[0][2];
            rec->rot[1].x = rotMtx.m[1][0];
            rec->rot[1].y = rotMtx.m[1][1];
            rec->rot[1].z = rotMtx.m[1][2];
            rec->rot[2].x = rotMtx.m[2][0];
            rec->rot[2].y = rotMtx.m[2][1];
            rec->rot[2].z = rotMtx.m[2][2];
            rec->pos.x = tmpl->x;
            rec->pos.y = tmpl->y;
            rec->pos.z = tmpl->z;
        }
    }

    switch (g_levelTransitionParams.playerCount) {
    case 1: layoutBase = 9; break;
    case 2: layoutBase = 0; break;
    case 3: layoutBase = 2; break;
    case 4: layoutBase = 5; break;
    }

    for (i = 0; i < g_levelTransitionParams.playerCount; i++) {
        Actor *rec;

        if (g_levelTransitionParams.rank[i] < 0) {
            break;
        }
        rec = SpawnCharacterActor(g_levelTransitionParams.rank[i]);
        if (rec != NULL) {
            rec->pos.x = g_resultsLayoutPoints[layoutBase + i].x;
            rec->pos.z = g_resultsLayoutPoints[layoutBase + i].z;
        }

        if (g_levelTransitionParams.exitReason == LEVEL_MODE_VS_MATCH_PLAY || g_levelTransitionParams.exitReason == LEVEL_MODE_VS_SUDDEN_DEATH) {
            s32 j;

            for (j = 0; j < g_levelTransitionParams.playerCount; j++) {
                if (g_levelTransitionParams.rank[i] == g_levelTransitionParams.players[j].id) {
                    g_levelTransitionParams.time[i] = g_levelTransitionParams.players[j].score;
                }
            }
        }
    }

    g_resultsScreenContext->demoIndex = g_levelTransitionParams.demoIndex;
    scene->activeView->status = SCENE_VIEW_IDLE;
    SetVec3(&scene->activeView->camera.eye, 0.0f, 1.2f, -4.5f);
    ResetSceneViewCameraAxes(scene->activeView);

    {
        s32 entrySize;
        TextureCatalog *entry = LoadDvdAssetEntry(&g_awardTexCatPath, &entrySize);

        if (entry != NULL) {
            FlushTextureCacheEntry(&g_resultsScreenContext->texCache[0], TextureCatalogImage(entry, 0),
                                   TextureCatalogImageSize(entry, 0), 0x530);
            FlushTextureCacheEntry(&g_resultsScreenContext->texCache[1], TextureCatalogImage(entry, 1),
                                   TextureCatalogImageSize(entry, 1), 0x530);
        }
        g_resultsScreenContext->awardTexBuffer = entry;
    }
    SetSyncDvdRead();

    for (i = 0; i < g_levelTransitionParams.playerCount; i++) {
        s32 costume = g_resultsCostumes[g_levelTransitionParams.players[i].id];

        if (FindAmbientTrackChannel(g_sfxBanks[costume].id) == -1) {
            LoadAndPlayAmbientTrackFromDvd(i + 4, costume);
        }
    }

    g_resultsScreenContext->banners[0] = AllocTextBanner();
    g_resultsScreenContext->banners[1] = AllocTextBanner();
    g_resultsScreenContext->banners[2] = AllocTextBanner();
    g_resultsScreenContext->banners[3] = AllocTextBanner();

    SetFadeWipeTexture(&g_fadeState, GetResourceSlot(5));
    InitFadeState(&g_fadeState, 1, 1.5f, 0.01f, 0.0f, 2.5f);
    SetFadeStateEasing(&g_fadeState, 1);
    g_fadeState.flags |= FADE_STATE_FLAG_STARTED;
    g_screenFadeOverlay.kind = SCREEN_FADE_OVERLAY_KIND_INACTIVE;
    g_resultsScreenContext->bestTimePlayer = -1;
    LoadResultsDemoArchive(g_resultsScreenContext);

    g_frameTimeNeedsReset = 1;
}

/**
 * @note Address: 0x800712F0
 * @note Size: 0x48C
 * @note Match: 100%
 *
 * Game state 7 (GAME_STATE_RESULTS)'s `exit`: turns the round's outcome,
 * already decided before this state was entered, into save-file rewards
 * (money, progress counters, Bottle Caps and unlock flags).
 *
 * First raises unlocksNotice if the save slot has pending unlocks. Then, by
 * exit reason:
 *  - 0: bumps soloClears (up to 10; the 10th unlocks Bottle Cap 0x28) and
 *    sets the course's world in soloWorldMask; all 5 worlds unlock Bottle
 *    Cap 0x2E. Course 28 counts as world 4 and course 29 (the tutorial) as
 *    world 0; any other course is world (courseIndex - COURSE_FIRST) / COURSES_PER_PLANET.
 *  - 1 and 7: if the best-time player (FindBestTimePlayer) placed 1st, adds
 *    the round's moneyClamped into money (kept within 0..999999). For
 *    reason 1 with an active course, also sets the course's world in
 *    worldMask and its rival in rivalsBeatenMask, marks the course cleared
 *    (counting progress) unless the rival is character 1, counts
 *    rivalWins, and calls SetUnlockFlag(CLIP_ALL_WORLDS_WON) once all 5 worlds are set.
 *    Reason 1 then sets the course's world in championFlags for the first
 *    finisher whose +4 byte is 1 (all 5 worlds unlock Bottle Cap 1), and
 *    bumps championWins (up to 40; 20 and 40 unlock Bottle Caps 0x2C and
 *    0x2B) and winStreak (up to 10; 5 and 10 call SetUnlockFlag(CLIP_WIN_STREAK_5)/(5)).
 *    A reason-1 loss instead bumps championLosses (up to 10; the 10th
 *    unlocks Bottle Cap 0x2A) and resets winStreak.
 *  - 7 also sets championFlags bit 0x80. Reason 7 is the tutorial exit
 *    (OpStartChampionOrStrokePlayPreset plays course 29, "tutorial%s.db"),
 *    so this bit records the tutorial as completed; nothing reads it back.
 *
 * Then stops ambient tracks 7..4, frees the 4 banners, the message box and
 * the popup widget, releases all widgets and popups, resets the scene,
 * frees awardTexBuffer and the context, and clears g_resultsScreenContext.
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
                UnlockBottleCap(BOTTLE_CAP_SLUGGY);
            }
        }

        switch (g_levelTransitionParams.courseIndex) {
        case COURSE_SPECIAL: group = PLANET_HYPNOTRON; break;
        case COURSE_TUTORIAL: group = PLANET_RIBBETOPIA; break;
        default:
            group = g_levelTransitionParams.courseIndex;
            group = (group - 8) / 4;
            break;
        }
        g_currentSaveSlot->soloWorldMask = (g_currentSaveSlot->soloWorldMask | (1 << group));
        if ((g_currentSaveSlot->soloWorldMask & 0x1F) == 0x1F) {
            UnlockBottleCap(BOTTLE_CAP_BLASTER_II);
        }
    } else if (g_levelTransitionParams.exitReason == LEVEL_MODE_CHAMPION || g_levelTransitionParams.exitReason == LEVEL_MODE_TUTORIAL) {
        s32 playerIdx = FindBestTimePlayer();

        if (playerIdx >= 0 && g_levelTransitionParams.rank[playerIdx] == 0) {
            s32 total = g_currentSaveSlot->money + g_resultsScreenContext->moneyClamped;

            if (total < 0) {
                total = 0;
            } else if (total > 999999) {
                total = 999999;
            }
            g_currentSaveSlot->money = total;

            if (g_activeCourse != NULL && g_levelTransitionParams.exitReason == LEVEL_MODE_CHAMPION) {
                g_currentSaveSlot->worldMask |= 1 << g_activeCourse->world;
                g_currentSaveSlot->rivalsBeatenMask |= 1 << g_activeCourse->characterId;
                if (g_activeCourse->characterId != 1) {
                    u8 number = g_activeCourse->number;
                    s32 byte = number >> 3;
                    s32 bit = BIT_ARRAY_MASK(number);

                    if (!(g_currentSaveSlot->clearedCourses[byte] & bit)) {
                        g_currentSaveSlot->clearedCourses[byte] |= bit;
                        g_currentSaveSlot->progress++;
                    }
                }
                g_currentSaveSlot->rivalWins[g_activeCourse->characterId]++;
                if (g_currentSaveSlot->worldMask == 0x1F) {
                    SetUnlockFlag(CLIP_ALL_WORLDS_WON);
                }
            }

            if (g_levelTransitionParams.exitReason == LEVEL_MODE_CHAMPION) {
                /* Stops at the first finisher whose +4 byte is 1: only
                 * that finisher's course group is recorded. */
                {
                    u8 *rec = (u8 *) &g_levelTransitionParams;
                    s32 n = g_levelTransitionParams.playerCount;

                    for (; n > 0; n--) {
                        if (rec[4] == 1) {
                            s32 group;

                            switch (g_levelTransitionParams.courseIndex) {
                            case COURSE_SPECIAL: group = PLANET_HYPNOTRON; break;
                            case COURSE_TUTORIAL: group = PLANET_RIBBETOPIA; break;
                            default: group = (g_levelTransitionParams.courseIndex - COURSE_FIRST) / COURSES_PER_PLANET; break;
                            }
                            g_currentSaveSlot->championFlags = (g_currentSaveSlot->championFlags | (1 << group));
                            if ((g_currentSaveSlot->championFlags & CHAMPION_FLAGS_WORLDS) == CHAMPION_FLAGS_WORLDS) {
                                UnlockBottleCap(BOTTLE_CAP_PICWICK);
                            }
                            break;
                        }
                        rec += 0x24;
                    }
                }

                if (g_currentSaveSlot->championWins < 0x28) {
                    g_currentSaveSlot->championWins += 1;
                    if (g_currentSaveSlot->championWins >= 0x28) {
                        UnlockBottleCap(BOTTLE_CAP_CAPTAIN_OINKA);
                    }
                    if (g_currentSaveSlot->championWins >= 0x14) {
                        UnlockBottleCap(BOTTLE_CAP_SNORK);
                    }
                }

                if (g_currentSaveSlot->winStreak < 0xA) {
                    g_currentSaveSlot->winStreak += 1;
                    if (g_currentSaveSlot->winStreak >= 5) {
                        SetUnlockFlag(CLIP_WIN_STREAK_5);
                    }
                    if (g_currentSaveSlot->winStreak >= 0xA) {
                        SetUnlockFlag(CLIP_WIN_STREAK_10);
                    }
                }
            }
        } else if (g_levelTransitionParams.exitReason == LEVEL_MODE_CHAMPION) {
            if (g_currentSaveSlot->championLosses < 0xA) {
                g_currentSaveSlot->championLosses += 1;
                if (g_currentSaveSlot->championLosses >= 0xA) {
                    UnlockBottleCap(BOTTLE_CAP_CHAMBERLAINS);
                }
            }
            g_currentSaveSlot->winStreak = 0;
        }

        if (g_levelTransitionParams.exitReason == LEVEL_MODE_TUTORIAL) {
            g_currentSaveSlot->championFlags |= CHAMPION_FLAG_TUTORIAL_DONE;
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

    FREE_IF_USED(g_resultsScreenContext->awardTexBuffer);

    FREE(g_resultsScreenContext);
}

/**
 * @note Address: 0x800710A4
 * @note Size: 0x24C
 * @note Match: 100%
 *
 * Game state 7 (GAME_STATE_RESULTS)'s `update`, on the context
 * InitResultsState allocated (`g_resultsScreenContext`).
 *
 * For each of `elapsedFrames` ticks: polls the 4 pads, runs the current
 * phase handler (`g_resultsPhaseHandlers[ctx->phase]`) with the port-0 pad
 * and a 1/30 s tick and, if it returns a different phase, switches to it
 * (remembering prevPhase, resetting phaseStep and closing the help popup).
 * Opens or releases the help popup to follow popupActive, advances each
 * active, unfinished banner, ticks the scene, the widgets and the popups
 * (the popups get no input while the help popup is up), the two fades and
 * the message box.
 *
 * Then draws the frame: the scene, the results screen, the message box,
 * the widgets and popups, and the active fades.
 */
void UpdateResultsState(s32 elapsedFrames) {
    s32 i;
    ResultsScreenContext *ctx = g_resultsScreenContext;

    for (i = 0; i < elapsedFrames; i++) {
        u8 oldState;
        s32 newState;
        s32 j;
        u32 trg;

        PollPads(ctx->pads, i);

        newState = g_resultsPhaseHandlers[ctx->phase](ctx, ctx->pads[0], (1.0f / 30.0f));
        if (newState >= 0) {
            oldState = ctx->phase;
            if (newState != oldState) {
                ctx->prevPhase = oldState;
                ctx->phase = newState;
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
    SetScreenRenderState();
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
        (ctx->flags & RESULTS_FLAG_SKIP_WAIT) != 0) {
        ctx->flags &= ~RESULTS_FLAG_SKIP_WAIT;
        return -1;
    }

    if (pad->trg & PAD_BUTTON_A) {
        if (g_levelTransitionParams.exitReason == LEVEL_MODE_VS_STROKE_PLAY) {
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_FRONT_END;
        } else {
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
        }
    }

    return -1;
}

/**
 * @note Address: 0x80070E44
 * @note Size: 0x1DC
 * @note Match: 100%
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
 * Every spawned part gets the same field setup as
 * `WorldHubStateInit`'s own sibling spawn call (flags/eventIndex
 * reset, render-slot scale/modelKind/modelScale/height init, position
 * zeroed, rotation basis set to a Y-axis half turn,
 * `SnapActorToGroundHeight` finalize) plus a subtype byte (1 for the first/primary
 * part, 0xf for any secondary part) and an anim-channel flag via
 * `SetAnimChannelNodeFlag` (looked up per part id through
 * `g_characterPartAnims`, skipped when that byte is 0xFF; Pappy and Pepe, Pappy and
 * Papoo additionally always flag channel 6). Secondary parts (`j` > 0) are unlinked from the
 * global pool-node list and re-linked as children of the group's own
 * first part via `UnpoolActor`/`PoolActor`.
 *
 * Finally increments `characterCount` and returns the character's first
 * (primary) model actor.
 */
Actor *SpawnCharacterActor(Character character) {
    void *scene = g_scene;
    Actor *rec;
    s32 j;
    s32 partId;

    for (j = 0; j < 3; j++) {
        partId = g_characterModelParts[character][j];

        if (partId < 0) {
            break;
        }

        {
            ModelAsset *part = &g_characterModels[partId];
            rec = SpawnSceneModel(scene, &part->msfPath, part->name);

            if (rec != NULL) {
                u8 animByte;

                g_resultsScreenContext->characterParts[g_resultsScreenContext->characterCount][j] = rec;

                if (j == 0) {
                    g_actorTable[g_resultsScreenContext->characterCount] = rec;
                }

                animByte = g_characterPartAnims[partId];
                if (animByte != 0xff) {
                    SetAnimChannelNodeFlag(rec, animByte, FALSE);
                }

                if (character == CHARACTER_PAPPY || character == CHARACTER_PEPE_PAPPY_PAPOO) {
                    SetAnimChannelNodeFlag(rec, 6, FALSE);
                }

                rec->subtype = ((j == 0) ? 1 : 0xf);

                rec->flags = 0;
                rec->eventIndex = 0;

                ((ModelExtraData *) rec->extraData)->scale = 1.0f;
                ((ModelExtraData *) rec->extraData)->modelKind = character;
                ((ModelExtraData *) rec->extraData)->modelScale = 0.5f;
                ((ModelExtraData *) rec->extraData)->height = rec->extentMax.y - rec->extentMin.y;

                rec->rot[0].x = -1.0f;
                rec->rot[0].y = 0.0f;
                rec->rot[0].z = 0.0f;
                rec->rot[1].x = 0.0f;
                rec->rot[1].y = 1.0f;
                rec->rot[1].z = 0.0f;
                rec->rot[2].x = 0.0f;
                rec->rot[2].y = 0.0f;
                rec->rot[2].z = -1.0f;

                rec->pos.x = 0.0f;
                rec->pos.y = 0.0f;
                rec->pos.z = 0.0f;

                SnapActorToGroundHeight(rec);

                if (j > 0) {
                    UnpoolActor(rec);
                    PoolActor(g_resultsScreenContext->characterParts[g_resultsScreenContext->characterCount][0], rec);
                }
            }
        }

    }

    {
        ResultsScreenContext *ctx = g_resultsScreenContext;
        Actor *result = ctx->characterParts[ctx->characterCount][0];

        ctx->characterCount++;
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
 * @note Match: 100%
 *
 * Results phase 2: fades the screen out and leaves the results state: back to
 * the front end after exit reasons 2, 4 and 5, to the world hub otherwise.
 */
s32 UpdateResultsFadeOutPhase(ResultsScreenContext *ctx, PadSlot *pad, f32 dt) {

    if (ctx->phaseStep == 0) {
        ctx->phaseStep = 1;
        InitFadeState(&g_fadeState, 2, 1.5f, 0.0f, 0.0f, 2.5f);
        SetFadeStateEasing(&g_fadeState, 1);
    }
    if (g_fadeState.elapsed >= g_fadeState.duration) {
        switch (g_levelTransitionParams.exitReason) {
        case LEVEL_MODE_VS_STROKE_PLAY:
        case LEVEL_MODE_VS_MATCH_PLAY:
        case LEVEL_MODE_VS_SUDDEN_DEATH:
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
 * @note Match: 100%
 *
 * Results phase 3: reveals each player's time one digit column at a time,
 * every half second (0.5f), each column rolling up from blank to its
 * digit. Step 0 clears the digit state, writes every player's time as digits,
 * starts the tally sound and leaves the screen flagged as busy (flags bit 2,
 * not bit 1); bit 1 is set again once the last column is shown, when the
 * sound stops.
 */
s32 UpdateResultsDigitRevealPhase(ResultsScreenContext *ctx, PadSlot *pad, f32 dt) {
    s32 p;
    u8 *digits;
    s32 whole;

    if (ctx->phaseStep == 0) {
        ctx->flags = (ctx->flags & ~RESULTS_FLAG_ROLL_DONE) | RESULTS_FLAG_ROLLING;
        ctx->timer = 0.0f;
        ctx->rollColumn = 0;
        memset(ctx->prevBonusDigits, 0xFF, sizeof(ctx->prevBonusDigits));
        memset(ctx->bonusDigits, 0xFF, sizeof(ctx->bonusDigits));
        for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
            s32 d;

            WriteScoreDigits(ctx->bonusDigits[p], g_levelTransitionParams.time[p]);
            digits = ctx->bonusDigits[p];
            ctx->prevBonusDigits[p][0] = digits[0];
            for (d = 0; d < 6; d++) {
                ctx->tally[p][d].roll = 0.0f;
                ctx->tally[p][d].next = ctx->tally[p][d].cur = 0xFF;
                ctx->tally[p][d].from = digits[d];
                ctx->tally[p][d].to = digits[d];
            }
        }
        ctx->sfxEmitter = SpawnSfxEmitterActor(SFX_TALLY_ROLL, ctx->characterParts[0][0], 100.0f);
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
                ctx->flags |= RESULTS_FLAG_ROLL_DONE;
            }
        } else {
            ctx->flags |= RESULTS_FLAG_ROLL_DONE;
        }
    }
    if (ctx->rollColumn < 6) {
        f32 progress = ctx->timer / 0.5f;

        for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
            ScoreDigit *digit = &ctx->tally[p][ctx->rollColumn];

            if (digit->from != 0xFF) {
                f32 sweep = 10.0f * progress;

                whole = sweep;
                digit->roll = sweep - whole;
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
    if (ctx->sfxEmitter != NULL && (ctx->flags & RESULTS_FLAG_ROLL_DONE)) {
        StopResultsSfxEmitter(ctx);
    }
    return -1;
}

/**
 * @note Address: 0x80070740
 * @note Size: 0x238
 * @note Match: 100%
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
        ctx->sfxEmitter = SpawnSfxEmitterActor(SFX_TALLY_ROLL, ctx->characterParts[0][0], 100.0f);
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
                rolled = progress * steps;
                whole = rolled;
                digit->roll = rolled - whole;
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
 * @note Match: 100%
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
        if (g_levelTransitionParams.time[winner] > 999999U) {
            g_levelTransitionParams.time[winner] = 999999;
        }
        for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
            if (g_levelTransitionParams.players[p].id == g_levelTransitionParams.rank[winner]) {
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
        PlayUISound(SFX_TALLY_START);
        ctx->sfxEmitter = SpawnSfxEmitterActor(SFX_TALLY_ROLL, ctx->characterParts[0][0], 100.0f);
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
                rolled = progress * steps;
                whole = rolled;
                digit->roll = rolled - whole;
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
        PlayUISound(SFX_TALLY_END);
        StopResultsSfxEmitter(ctx);
    }
    return -1;
}

/**
 * @note Address: 0x80070068
 * @note Size: 0x2D8
 * @note Match: 100%
 *
 * Results phase 6: the screen's prompt. Step 0 resets the characters'
 * extras (character 0 gets the draw-flag bits, characters 1, 2 and 5 a reset
 * basis) and moves on; steps 2 and 3 open a two-item popup (one text pair per step
 * parity, in the current language) and clear the winner; steps 4 and 5 time
 * the prompt, swallow the pad while the help popup is up (held bit 0x400),
 * and store the answered item in `winner` before moving to step 6. Once past
 * step 2 with a winner chosen, it flags the screen as finished (flags bit 8).
 */
s32 UpdateResultsPopupPhase(ResultsScreenContext *ctx, PadSlot *pad, f32 dt) {
    s32 i; /* the loop index below, and where the popup answer lands */

    switch (ctx->phaseStep) {
    case 0:
        ctx->popupActive = 0;
        for (i = 0; i < ctx->characterCount; i++) {
            Actor *part = ctx->characterParts[i][0];

            switch (i) {
            case 0:
                part->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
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
            ctx->popup->flags |= PAD_TRIGGER_POPUP_CLOSE_WHEN_ANSWERED;
            InitPadTriggerPopupRecord(ctx->popup, DrawResultsPromptPopup, PAD_TRIGGER_POPUP_CALL_DRAW, 0);
            ctx->popup->openness = 1.0f;
        }
        ctx->timer = 0.0f;
        ctx->phaseStep += 2;
        ctx->winner = -2;
        break;
    case 4:
    case 5:
        if (pad->held & PAD_BUTTON_X) {
            ctx->popupActive = 1;
        } else {
            ctx->popupActive = 0;
            ctx->timer += dt;
            if (ctx->timer >= 25.132742f) {
                ctx->timer -= 25.132742f;
            }
            if (GetPadTriggerPopupResult(ctx->popup, &i) != 0) {
                ctx->winner = i;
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
        ctx->flags |= RESULTS_FLAG_BEST_TIME;
    }
    return -1;
}

/**
 * @note Address: 0x8006FFB4
 * @note Size: 0xB4
 * @note Match: 100%
 *
 * g_resultsPhaseHandlers[7]: counts moneyCounter up from moneyStart to
 * moneyClamped over two seconds, then holds it there.
 */
s32 UpdateResultsMoneyCountPhase(ResultsScreenContext *ctx, PadSlot *pad, f32 dt) {
    f32 t;
    s32 start;

    if (ctx->phaseStep == 0) {
        ctx->flags |= RESULTS_FLAG_BEST_TIME;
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
        ctx->moneyCounter = start + (s32) (t / 2.0f * (ctx->moneyClamped - start));
    }
    return -1;
}

/**
 * @note Address: 0x8006FF98
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Switches the results screen to phase `value`, remembering the old one
 * in prevPhase and resetting phaseStep.
 */
void SetResultsPhase(s32 value) {
    ResultsScreenContext *ctx = g_resultsScreenContext;

    ctx->prevPhase = ctx->phase;
    ctx->phase = value;
    ctx->phaseStep = 0;
}

/**
 * @note Address: 0x8006FEE4
 * @note Size: 0xB4
 * @note Match: 100%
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
    SetTypewriterTextCharSpacing(state->messageText, 0x12);
    SetTypewriterTextColor(state->messageText, 0xC800);
    SetTypewriterTextCharInterval(state->messageText, 0.05f);
    SetTypewriterTextFadeSpeed(state->messageText, 4.0f);

    if (text != NULL) {
        state->flags |= RESULTS_FLAG_MESSAGE_SHOWN;
    } else {
        state->flags &= ~RESULTS_FLAG_MESSAGE_SHOWN;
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
                if (g_levelTransitionParams.time[a] < (u32) g_levelTransitionParams.time[b]) {
                    order[i] = b;
                    order[j] = a;
                }
            }
        }
        n = g_levelTransitionParams.playerCount;
        for (i = 0; i < n; i++) {
            place[order[i]] = i;
        }
        if (g_levelTransitionParams.exitReason == LEVEL_MODE_CHAMPION || g_levelTransitionParams.exitReason == LEVEL_MODE_TUTORIAL) {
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
 * @note Match: 100%
 *
 * Query the results screen's event scripts use: `kind` picks a value out of
 * the results context or the level transition parameters. 0 is the
 * character count minus one; 1 is bit 0 of the flags while in phase 3; 2 and
 * 3 are AwardRandomBonus and FindBestTimePlayer; 4 maps the exit reason (1 -> 1,
 * 7 -> 2, 0 -> 3, else 0); 5 is the winner; 6 is the exit reason itself.
 * Anything else gives 0.
 */
s32 GetResultsValue(s32 kind) {
    ResultsScreenContext *ctx = g_resultsScreenContext;

    switch (kind) {
    case 0:
        return ctx->characterCount - 1;
    case 1:
        if (ctx->phase == RESULTS_PHASE_DIGIT_REVEAL) {
            return ctx->flags & RESULTS_FLAG_ROLL_DONE;
        }
        break;
    case 2:
        return AwardRandomBonus();
    case 3:
        return FindBestTimePlayer();
    case 4:
        if (g_levelTransitionParams.exitReason == LEVEL_MODE_CHAMPION) {
            return 1;
        }
        if (g_levelTransitionParams.exitReason == LEVEL_MODE_TUTORIAL) {
            return 2;
        }
        return g_levelTransitionParams.exitReason == LEVEL_MODE_SOLO ? 3 : 0;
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
 * @note Match: 100%
 *
 * Finds the player with the best (largest) time among the level's players,
 * stores it in the results screen (`bestTimePlayer`) and returns it, or returns -1
 * when two players share the best time. Then orders the players by time,
 * best first, and hands their 1-based places to the event scripts through
 * the four step/choice slots at vm+0x14..+0x20.
 *
 * `firstPlace` is load-bearing: `order[0] = 0` and `for (a = 0; ...)`
 * spelled plainly cost 60 words.
 */
s32 FindBestTimePlayer(void) {
    s32 t;
    s32 y;
    KeroVM *records;
    s32 best;
    s32 i;
    s32 firstPlace;
    s32 bestTime;
    s32 tied;
    s32 count;
    s32 order[4];
    s32 x;
    s32 b;
    s32 a;

    tied = 0;
    bestTime = -1;
    best = -1;
    records = g_scene->vm;
    count = g_levelTransitionParams.playerCount;
    for (i = 0; i < count; i++) {
        t = g_levelTransitionParams.time[i];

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
    firstPlace = (a = 0);
    order[1] = 1;
    order[0] = firstPlace;
    order[2] = 2;
    order[3] = 3;
    for (; a < g_levelTransitionParams.playerCount; a++) {
        for (b = a + 1; b < g_levelTransitionParams.playerCount; b++) {
            x = order[a];
            y = order[b];

            if (g_levelTransitionParams.time[x] < (u32) g_levelTransitionParams.time[y]) {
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
 * @note Match: 100%
 *
 * Awards a random bonus. Finds the player leading each of the five
 * per-player stats (two floats and three shorts, strictly greater than the
 * previous leader; ties go to the first player), picks a random category
 * that has a leader, and adds that category's bonus points to the leader's
 * score and time, capped at 999999. The leader's new time is written as
 * reversed decimal digits into the results screen's bonusDigits. Returns
 * (leader << 16) + category, or 0 when no category has a leader.
 */
s32 AwardRandomBonus(void) {
    s32 leader[5];
    struct {
        s32 a;
        s32 b;
    } bestShort;
    f32 bestA;
    f32 bestB;
    u8 count;
    s32 i;
    s32 found;
    s32 bestShortC;
    s32 j;
    s32 category;
    s32 winner;
    u8 *digit;
    s32 value;
    u16 shortA;
    u16 shortB;
    u16 shortC;

    bestA = bestB = 0.0f;
    bestShort.b = 0;
    bestShort.a = 0;
    bestShortC = 0;
    leader[4] = -1;
    leader[3] = -1;
    leader[2] = -1;
    leader[1] = -1;
    leader[0] = -1;
    count = g_levelTransitionParams.playerCount;
    for (i = found = 0; i < count; i++) {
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
        shortA = g_levelTransitionParams.players[i].shortA;
        if (bestShort.a < shortA) {
            leader[2] = i;
            bestShort.a = shortA;
            found |= 4;
        }
        shortB = g_levelTransitionParams.players[i].shortB;
        if (bestShort.b < shortB) {
            leader[3] = i;
            bestShort.b = shortB;
            found |= 8;
        }
        shortC = g_levelTransitionParams.players[i].shortC;
        if (bestShortC < shortC) {
            leader[4] = i;
            bestShortC = shortC;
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
                g_levelTransitionParams.players[winner].score += g_resultsBonusPoints[category];
                if (g_levelTransitionParams.players[winner].score > MAX_SCORE) {
                    g_levelTransitionParams.players[winner].score = MAX_SCORE;
                }
                g_levelTransitionParams.time[j] += g_resultsBonusPoints[category];
                if ((u32) g_levelTransitionParams.time[j] > MAX_SCORE) {
                    g_levelTransitionParams.time[j] = MAX_SCORE;
                }
                value = g_levelTransitionParams.time[j];
                digit = g_resultsScreenContext->bonusDigits[j];
                WriteScoreDigits(digit, value);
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
 * Whether the results screen's typewriter message (`messageText`) has
 * finished. Called by OpIsScreenMessageFinished
 * (SetActorResultFromGameStateThunk) for GAME_STATE_RESULTS.
 */
s32 IsResultsMessageFinished(void) {
    return IsTypewriterTextFinished(g_resultsScreenContext->messageText);
}

/**
 * @note Address: 0x8006F690
 * @note Size: 0xDC
 * @note Match: 100%
 *
 * Replaces the results screen's widget with a new `cols` x `rows` one at
 * (`x`, `y`): flag 0x400, a centred pivot, TickResultsQuadWidget as its
 * tick, color 0x80FF, text origin (0, 10) and a 192x80 box.
 */
void CreateResultsWidget(s32 x, s32 y, s32 cols, s32 rows) {
    ResultsScreenContext *resultsScreenContext;
    WidgetRecord *widget2;
    f32 f1, f2;

    resultsScreenContext = g_resultsScreenContext;
    if (resultsScreenContext->widget != NULL) {
        FreeRecordHeapBuffers(resultsScreenContext->widget);
        resultsScreenContext->widget = NULL;
    }
    resultsScreenContext->widget = AllocWidgetRecord(x, y, cols, rows);
    f1 = 0.5f;
    f2 = f1;
    resultsScreenContext->widget->flags |= WIDGET_FLAG_REVEAL_ALL;
    SetWidgetRecordPivot(resultsScreenContext->widget, f1, f2);
    SetWidgetRecordTick(resultsScreenContext->widget, TickResultsQuadWidget, WIDGET_TICK_DRAW, 0);
    resultsScreenContext->widget->color = 0x80FF;
    widget2 = resultsScreenContext->widget;
    SetWidgetTextOrigin(widget2, 0, 0xA);
    resultsScreenContext->widget->boxWidth = 0xC0;
    resultsScreenContext->widget->boxHeight = 0x50;
}

/**
 * @note Address: 0x8006F650
 * @note Size: 0x40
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
 * the first cached texture.
 */
s32 TickResultsQuadWidget(void *self, s32 mode, u32 dtBits) {
    WidgetRecord *record = self;

    switch (mode) {
    case 2:
        break;
    case 3:
        record->flags |= WIDGET_FLAG_NO_BOX;
        BindTexture(g_resultsScreenContext->texCache[0].boundIndex);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
        SetPosS16TexVtxFormat();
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
 * OpSetResultsWidgetText.
 */
void SetResultsWidgetText(s32 col, s32 row, char *text) {
    ResultsScreenContext *context = g_resultsScreenContext;

    if (context->widget != NULL) {
        context->widget->col = col;
        context->widget->row = row;
        context->widget->flags &= ~WIDGET_FLAG_NEW_LINE;
        SetWidgetRecordText(context->widget, text);
    }
}

/**
 * @note Address: 0x8006F0D4
 * @note Size: 0x47C
 * @note Match: 100%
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
 */
void DrawResultsScreen(ResultsScreenContext *ctx) {
    s32 player;
    s32 column;
    s32 rowBase;
    ScoreDigit *digit;
    s32 i;

    BindTexture(ctx->texCache[0].boundIndex);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    SetPosS16TexVtxFormat();
    FlushChannelState();
    if (ctx->flags & RESULTS_FLAG_MESSAGE_SHOWN) {
        DrawQuad(&g_resultsRects[0], 1);
    }

    switch (ctx->phase) {
    case RESULTS_PHASE_POPUP:
        if (!(ctx->phaseStep > 2 && ctx->bestTimePlayer >= 0)) {
            break;
        }
    case RESULTS_PHASE_MONEY_COUNT:
    case RESULTS_PHASE_FADE_OUT:
        if (ctx->flags & RESULTS_FLAG_BEST_TIME) {
            struct { int money; int x; } counter;

            DrawQuad(&g_resultsRects[1], 1);
            counter.money = g_currentSaveSlot->money + g_resultsScreenContext->moneyCounter;
            if (counter.money > 999999) {
                counter.money = 999999;
            }
            counter.x = 60;
            do {
                DrawQuadOffsetXU(&g_resultsRects[2], 1, counter.x, (s16) ((counter.money % 10 << 18) / 512));
                counter.x -= 12;
                counter.money /= 10;
            } while (counter.money > 0);
        }
        break;
    default:
        if (ctx->flags & (RESULTS_FLAG_ROLLING | RESULTS_FLAG_ROLL_DONE)) {

            for (player = 0; player < g_levelTransitionParams.playerCount; player++) {
                s32 rectIndex;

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
                rectIndex = rowBase + player;
                for (column = 0; column < 6; column++) {
                    digit = &ctx->tally[player][column];

                    if (digit->cur != 0xFF || digit->next != 0xFF) {

                        if (0.0f == digit->roll && digit->cur != 0xFF) {
                            DrawQuadOffsetXU(&g_resultsRects[rectIndex], 1, (4 - column) * 24, (s16) (((digit->cur * 8) << 16) / 512));
                        } else {
                            DrawRollingDigit(digit, &g_resultsRects[rectIndex], column);
                        }
                    }
                }
            }
        }
        break;
    }

    for (i = 0; i < 4; i++) {
        if (IsTextBannerActive(ctx->banners[i]) != 0) {
            DrawTextBanner(ctx->banners[i], &ctx->texCache[0], &g_resultsAwardUvs[AwardUvIndex(GetTextBannerAnim(ctx->banners[i]))], 1, 1.0f);
        }
    }
    if (ctx->phase == RESULTS_PHASE_POPUP && (ctx->flags & RESULTS_FLAG_BEST_TIME)) {
        BindTexture(ctx->texCache[1].boundIndex);
        FlushChannelState();
        DrawQuad(&g_resultsAwardRect, 1);
    }
}

/**
 * @note Address: 0x8006EF64
 * @note Size: 0x170
 * @note Match: 100%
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
    case 3:
        BindTexture(g_resultsScreenContext->texCache[0].boundIndex);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
        ClearVtxDesc(0);
        SetVtxAttr(0, 9, 1, 1, 3, 0);
        SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
        FlushChannelState();
        DrawResultsPromptRows(record);
        SetFontAtlas(0);
        BindTexture(NO_TEXTURE);
        DrawTextLineById(0x4C, 0x16C, record->items[0].text, (record->items[0].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) ? 0x78FF : 0x49FF);
        DrawTextLineById(0x51, 0x194, record->items[1].text, (record->items[1].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) ? 0x78FF : 0x49FF);
        return 1;
    default:
        return 0;
    }
}

/**
 * @note Address: 0x8006E930
 * @note Size: 0x634
 * @note Match: 100%
 *
 * Loads the demo archive ("demoN.cat", N the stage) the results screen
 * shows, whole into one heap buffer through a free stream slot. When the
 * level ended with exit reason 1 it rebuilds the animation skeletons of
 * the results characters' models from the archive's sections 1, 2, 7 and 8
 * (the second character's from 7 and 8, when its model part table row
 * says it has them) and spawns the "item" prop model from sections 3-4
 * into `characterParts[5]`. Every exit reason then spawns the "box" prop
 * from sections 5-6 into `characterParts[6]`. Marks the screen's assets
 * loaded (`demoLoadState` = 2).
 *
 * Each model's second skeleton is built from its section into its
 * link's skeletons[1].
 */
s32 LoadResultsDemoArchive(ResultsScreenContext *ctx) {
    StreamBuffer *slot = OpenDvdAudioStream(&g_demoCatPaths[ctx->demoIndex], "rb");

    if (slot != NULL) {
        s32 size = GetStreamBufferLimit(slot);
        u8 *archive = Z_Malloc(size);

        if (archive != NULL) {
            ServiceLargeStreamBuffer(archive, size, 1, slot);
        }
        CloseStreamBufferSlot(slot);
        if (archive != NULL) {
            if (g_levelTransitionParams.exitReason == LEVEL_MODE_CHAMPION) {
                Actor *actor;
                ModelExtraData *extra;
                ParsedBlobHeader *link;
                void *data = InflateArchiveSection(archive, 1, NULL);

                if (data != NULL) {
                    extra = ((ModelExtraData *) ctx->characterParts[1][0]->extraData)->modelKind == 0 ? ctx->characterParts[1][0]->extraData : ctx->characterParts[2][0]->extraData;
                    link = extra->link;
                    link->skeletonData[1] = BuildAnimSkeleton(&link->skeletons[1], data);
                }
                data = InflateArchiveSection(archive, 2, NULL);
                if (data != NULL) {
                    link = PickResultsPart(&actor, ctx, &extra)->link;
                    link->skeletonData[1] = BuildAnimSkeleton(&link->skeletons[1], data);
                    if (g_characterModelParts[extra->modelKind][1] >= 0) {
                        data = InflateArchiveSection(archive, 7, NULL);
                        if (data != NULL) {
                            actor = ((ModelExtraData *) ctx->characterParts[1][0]->extraData)->modelKind != 0 ? ctx->characterParts[1][1] : ctx->characterParts[2][1];
                            extra = actor->extraData;
                            link = ((ModelExtraData *) actor->extraData)->link;
                            link->skeletonData[1] = BuildAnimSkeleton(&link->skeletons[1], data);
                        }
                    }
                    if (g_characterModelParts[extra->modelKind][2] >= 0) {
                        data = InflateArchiveSection(archive, 8, NULL);
                        if (data != NULL) {
                            actor = ((ModelExtraData *) ctx->characterParts[1][0]->extraData)->modelKind != 0 ? ctx->characterParts[1][2] : ctx->characterParts[2][2];
                            link = ((ModelExtraData *) actor->extraData)->link;
                            link->skeletonData[1] = BuildAnimSkeleton(&link->skeletons[1], data);
                        }
                    }
                }
                {
                    void *data = InflateArchiveSection(archive, 3, &size);

                    if (data != NULL) {
                        Actor *actor = AllocActorSlot(g_scene->actorPool);

                        if (actor != NULL) {
                            Scene *scene = g_scene;
                            ParsedBlobHeader *link = InsertModelKeyRecordFast(scene->modelKeyTable, "item", data, size, &actor->extentMin, &actor->extentMax);

                            Z_Free(data);
                            data = InflateArchiveSection(archive, 4, &size);
                            if (data != NULL) {
                                AnimSkeleton *rec = InsertModelKeyRecordSlow(scene->modelKeyTable, "item", data, size, link->skeletonData);

                                link->skeletons[0] = *rec;
                                Z_Free(data);
                            }
                            InitActorFromTemplate(actor, link);
                            actor->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
                            actor->subtype = 6;
                        } else {
                            Z_Free(data);
                        }
                        ctx->characterParts[5][0] = actor;
                    }
                }
            }
            {
                void *data = InflateArchiveSection(archive, 5, &size);

                if (data != NULL) {
                    Actor *actor = AllocActorSlot(g_scene->actorPool);

                    if (actor != NULL) {
                        Scene *scene = g_scene;
                        ParsedBlobHeader *link = InsertModelKeyRecordFast(scene->modelKeyTable, "box", data, size, &actor->extentMin, &actor->extentMax);

                        Z_Free(data);
                        data = InflateArchiveSection(archive, 6, &size);
                        if (data != NULL) {
                            AnimSkeleton *rec = InsertModelKeyRecordSlow(scene->modelKeyTable, "box", data, size, link->skeletonData);

                            link->skeletons[0] = *rec;
                            Z_Free(data);
                        }
                        InitActorFromTemplate(actor, link);
                        actor->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
                        actor->subtype = 6;
                    } else {
                        Z_Free(data);
                    }
                    ctx->characterParts[6][0] = actor;
                }
            }
            Z_Free(archive);
        }
    }
    ctx->demoLoadState = 2;
    return 0;
}
