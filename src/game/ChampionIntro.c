#include <string.h>

#include "game/LocalizedText.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/TextureCatalog.h"
#include "game/ChampionIntro.h"
#include "game/Font.h"
#include "game/RenderPipeline.h"
#include "game/Quads.h"
#include "game/SaveSlotSelect.h"
#include "game/FrontEnd.h"
#include "game/ChampionLevel.h"
#include "game/CurveKey.h"
#include "game/CurveChannel.h"
#include "game/TextBanner.h"
#include "game/ChampionDraw.h"
#include "doom/z_zone.h"
#include "game/GameHeap.h"
#include "game/LoadLevelThread.h"
#include "game/AmbientSoundChannel.h"
#include "game/Ending.h"
#include "game/TextureCacheFade.h"
#include "dolphin/gx/GXEnum.h"
#include "game/GameSystem.h"
#include "game/LevelTransitionParams.h"
#include "musyx/musyx.h"
#include "game/VertexFormats.h"

TexturedRect g_nameBannerBackRect = { 0, 165, 640, 405, 0, 0, 10240, 16384 };

FloatUvRect g_characterNameplateRects[18] = {
    { 50.0f, 198.0f, 234.0f, 406.0f, { 0x0F80, 0x2D00, 0x1B00, 0x3A00 } },
    { 386.0f, 221.0f, 618.0f, 405.0f, { 0x2800, 0x2D00, 0x3680, 0x3880 } },
    { 386.0f, 221.0f, 618.0f, 405.0f, { 0x2800, 0x2D00, 0x3680, 0x3880 } },
    { 403.0f, 181.0f, 563.0f, 405.0f, { 0x2000, 0x1E00, 0x2A00, 0x2C00 } },
    { 403.0f, 181.0f, 563.0f, 405.0f, { 0x2A00, 0x1E00, 0x3400, 0x2C00 } },
    { 399.0f, 166.0f, 615.0f, 406.0f, { 0x0000, 0x0000, 0x0D80, 0x0F00 } },
    { 399.0f, 166.0f, 615.0f, 406.0f, { 0x0D80, 0x0000, 0x1B00, 0x0F00 } },
    { 353.0f, 165.0f, 641.0f, 405.0f, { 0x1B00, 0x0000, 0x2D00, 0x0F00 } },
    { 353.0f, 165.0f, 641.0f, 405.0f, { 0x2D00, 0x0000, 0x3F00, 0x0F00 } },
    { 396.0f, 268.0f, 572.0f, 404.0f, { 0x3400, 0x1E00, 0x3F00, 0x2680 } },
    { 383.0f, 188.0f, 631.0f, 404.0f, { 0x0000, 0x2D00, 0x0F80, 0x3A80 } },
    { 3.6e+02f, 166.0f, 6.4e+02f, 406.0f, { 0x1F00, 0x0F00, 0x3080, 0x1E00 } },
    { 3.6e+02f, 166.0f, 6.4e+02f, 406.0f, { 0x0000, 0x1E00, 0x1180, 0x2D00 } },
    { 392.0f, 166.0f, 624.0f, 406.0f, { 0x1180, 0x1E00, 0x2000, 0x2D00 } },
    { 392.0f, 166.0f, 624.0f, 406.0f, { 0x3080, 0x0F00, 0x3F00, 0x1E00 } },
    { 3.8e+02f, 167.0f, 628.0f, 407.0f, { 0x0000, 0x0F00, 0x0F80, 0x1E00 } },
    { 3.8e+02f, 167.0f, 628.0f, 407.0f, { 0x0F80, 0x0F00, 0x1F00, 0x1E00 } },
    { 396.0f, 197.0f, 604.0f, 405.0f, { 0x1B00, 0x2D00, 0x2800, 0x3A00 } },
};

FloatUvRect g_resultsBannerBoxRects[2] = {
    { 223.0f, 288.0f, 383.0f, 432.0f, { 0x0000, 0x0000, 0x1400, 0x4000 } },
    { 223.0f, 288.0f, 383.0f, 432.0f, { 0x1400, 0x0000, 0x2800, 0x4000 } },
};

CurveKey g_championBannerCurve_01[6] = {
    { { 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f }, 0, 0, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f }, 20, 0, 0.0f, 0.0f, 0.0f },
    { { 2.0f, 2.0f, 1.0f, 0.0f, 0.0f, 0.0f }, 24, 0, 0.0f, 0.0f, 0.0f },
    { { 0.8f, 0.8f, 1.0f, 0.0f, 0.0f, 0.0f }, 27, 0, 0.0f, 0.0f, 0.0f },
    { { 1.1f, 1.1f, 1.0f, 0.0f, 0.0f, 0.0f }, 30, 0, 0.0f, 0.0f, 0.0f },
    { { 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f }, 33, 0, 0.0f, 0.0f, 0.0f },
};

s16 g_characterNameplateHalfWidths[18][2] = {
    { 104, 36 },
    { 490, 63 },
    { 470, 36 },
    { 446, 36 },
    { 446, 45 },
    { 438, 36 },
    { 438, 45 },
    { 500, 54 },
    { 500, 63 },
    { 488, 27 },
    { 413, 81 },
    { 438, 54 },
    { 438, 63 },
    { 434, 45 },
    { 434, 54 },
    { 464, 45 },
    { 464, 54 },
    { 428, 81 },
};

/* The banner's scale bounce. */
CurveChannel g_championBannerCurve = { 6, 33, g_championBannerCurve_01 };

/* Where DrawChampionLoadingScreen draws the bound texture (the whole texture). */
TexturedRect g_loadingScreenRect = { 64, 176, 576, 304, 0, 0, 16384, 16384 };

/* Draws the intro banner's box, scaled about its centre by the bounce
 * curve until frame 33; nothing while the curve has it at zero size. */
static inline void DrawBouncedBannerBox(ChampionIntroBanner *widget, f32 progress) {
    f32 weights[6];
    FloatUvRect box = g_resultsBannerBoxRects[0];

    if (progress < 33.0f) {
        f32 x0, midY, midX;

        EvaluateCurveChannel(&g_championBannerCurve, 6, weights, progress);
        if (weights[0] < 1e-07f || weights[1] < 1e-07f) {
            return;
        }
        x0 = box.x0;
        midX = 0.5f * (x0 + box.x1);
        midY = 0.5f * (box.y0 + box.y1);
        box.x0 = (weights[0] * (x0 - midX)) + midX;
        box.x1 = (weights[0] * (box.x1 - midX)) + midX;
        box.y0 = (weights[1] * (box.y0 - midY)) + midY;
        box.y1 = (weights[1] * (box.y1 - midY)) + midY;
    }
    BindTexture(widget->textures[2].boundIndex);
    FlushChannelState();
    DrawFloatUvRectQuad(&box, 1.0f);
}

/**
 * @note Address: 0x800A0870
 * @note Size: 0x2D4
 * @note Match: 100%
 *
 * LEVEL_PHASE_COURSE_INTRO, entered when a Champion course starts on its
 * first hole (InitLevelState): plays the course's title card while the
 * level's loader thread runs, then finishes the level load. Its steps
 * (`phaseStep`):
 *
 * - Step 0: resets activePlayer, allocates and zeroes the banner (freeing
 *   introCatalog and going straight to LEVEL_PHASE_FLYOVER on OOM), then
 *   loads images 0-3 of `level->introCatalog` into textures 0, 2, 1 and 3,
 *   starts ambient sound channel 0x10 and advances to step 1.
 * - Steps 1, 2 and 5: each advances one of the banner's timers (slideTime,
 *   bounceTime, namesTime) by dt until it passes its threshold in 30 fps
 *   frames (5, 33 and 33), advancing to step 2, 3 or 6. Step 1 first waits
 *   0.5s.
 * - Step 3: starts the planet's title banner (`GetCoursePlanetIndex() +
 *   TEXT_BANNER_PLANET_TITLE`); step 4 waits for it to finish.
 * - Step 6: waits 1.5s.
 * - Step 7: the same loader-thread wait and teardown as
 *   UpdateChampionLoadingScreen's step 1, plus clearing the banner, then
 *   goes on to LEVEL_PHASE_FLYOVER.
 *
 * DrawChampionCourseIntro draws it.
 */
s32 UpdateChampionCourseIntro(LevelData *level, PadSlot *pad, f32 dt) {
    ChampionIntroBanner *banner = level->introBanner;

    switch (level->phaseStep) {
    case 0: {
        ChampionIntroBanner *created;
        TextureCatalog *catalog;
        u8 *rec;

        level->activePlayer = 0;
        catalog = level->introCatalog;
        rec = (u8 *) catalog;
        GetCoursePlanetIndex();

        level->introBanner = Z_Malloc(sizeof(*level->introBanner));
        created = level->introBanner;
        if (created == NULL) {
            FREE(level->introCatalog);
            return LEVEL_PHASE_FLYOVER;
        }

        memset(created, 0, sizeof(*created));
        FlushTextureCacheEntry(&created->textures[0], TextureCatalogImage(catalog, 0), TextureCatalogImageSize(catalog, 0), 0);
        FlushTextureCacheEntry(&created->textures[2], TextureCatalogImage(catalog, 1), TextureCatalogImageSize(catalog, 1), 0x430);
        FlushTextureCacheEntry(&created->textures[1], TextureCatalogImage(catalog, 2), TextureCatalogImageSize(catalog, 2), 0x430);
        FlushTextureCacheEntry(&created->textures[3], TextureCatalogImage(catalog, 3), TextureCatalogImageSize(catalog, 3), 0x430);

        level->phaseStep = 1;
        SetAmbientSoundChannel(0, 0x10);
        break;
    }

    case 1:
        if (level->phaseTime < 0.5f) {
            level->phaseTime += dt;
        } else {
            banner->slideTime += dt;
            if (30.0f * banner->slideTime >= 5.0f) {
                level->phaseStep = 2;
            }
        }
        break;

    case 2: {
        banner->bounceTime += dt;
        if (30.0f * banner->bounceTime >= 33.0f) {
            level->phaseStep = 3;
        }
        break;
    }

    case 3:
        SetTextBannerAnim(level->banner, GetCoursePlanetIndex() + TEXT_BANNER_PLANET_TITLE, 0);
        level->phaseStep = (level->phaseStep + 1);
        break;

    case 4:
        if (IsTextBannerFinished(level->banner) != 0) {
            level->phaseStep = (level->phaseStep + 1);
        }
        break;

    case 5: {
        banner->namesTime += dt;
        if (30.0f * banner->namesTime >= 33.0f) {
            level->phaseStep = 6;
            level->phaseTime = 0.0f;
        }
        break;
    }

    case 6:
        level->phaseTime += dt;
        if (level->phaseTime >= 1.5f) {
            level->phaseStep = 7;
        }
        break;

    case 7:
        if (IsWorkerThreadRunning(level->workerThread) == 0) {
            DestroyWorkerThread(level);
            FinishChampionLevelLoad(level);
            SetTextBannerAnim(level->banner, 0, 0);
            Z_Free(level->introBanner);
            FREE(level->introCatalog);
            g_frameTimeNeedsReset = 1;
            return LEVEL_PHASE_FLYOVER;
        }
        break;
    }

    return -1;
}

/**
 * @note Address: 0x800A075C
 * @note Size: 0x114
 * @note Match: 100%
 *
 * LEVEL_PHASE_LOADING_SCREEN, entered when the level doesn't start with
 * the course intro (InitLevelState). Step 0 allocates
 * a zeroed ChampionIntroBanner at `level->introBanner` and loads image 0 of
 * `level->introCatalog` (n_intro.cat) into its textures[0] (on a failed allocation it
 * frees the catalogue and goes to LEVEL_PHASE_FLYOVER). Step 1 waits for the level's
 * loader thread, then destroys it, finishes the level load, frees both,
 * asks for a frame-time reset and goes on to LEVEL_PHASE_FLYOVER. Otherwise it returns -1
 * (stay). DrawChampionLoadingScreen draws it.
 */
s32 UpdateChampionLoadingScreen(LevelData *level, PadSlot *pad, f32 dt) {
    ChampionIntroBanner *banner;
    TextureCatalog *catalog;

    switch (level->phaseStep) {
    case 0:
        level->activePlayer = 0;
        catalog = level->introCatalog;
        level->introBanner = Z_Malloc(sizeof(*level->introBanner));
        banner = level->introBanner;

        if (banner == NULL) {
            FREE(level->introCatalog);
            return LEVEL_PHASE_FLYOVER;
        }

        memset(banner, 0, sizeof(*banner));
        {
            s32 offset = catalog->offsets[0];
            FlushTextureCacheEntry(&banner->textures[0], TextureCatalogImage(catalog, 0), catalog->offsets[1] - offset, 0);
        }
        level->phaseStep = 1;
        break;

    case 1:
        if (IsWorkerThreadRunning(level->workerThread) == 0) {
            DestroyWorkerThread(level);
            FinishChampionLevelLoad(level);
            Z_Free(level->introBanner);
            FREE(level->introCatalog);
            g_frameTimeNeedsReset = 1;
            return LEVEL_PHASE_FLYOVER;
        }
        break;
    }
    return -1;
}

/* Draws a player's character name in the intro banner, scaled by the
 * bounce curve's weight about the nameplate's text anchor. */
static inline void DrawIntroCharacterName(s32 id, f32 *weights, f32 *pivot) {
    char **names;

    pivot[0] = g_characterNameplateHalfWidths[id][0] + g_characterNameplateHalfWidths[id][1];
    pivot[1] = 428.0f;
    names = g_characterNameTable[GetLanguage()];
    DrawTextScaledAbout(1.2f * weights[0], g_characterNameplateHalfWidths[id][0], 418.0f, 18.0f,
                        pivot, names[id], -1);
}

/* Draws both players' character names, scaled by the bounce curve. */
static inline void DrawIntroCharacterNames(LevelTransitionParams *params, f32 progress) {
    s32 first = params->players[0].id;
    f32 pivot[2];
    f32 weights[6];

    SetFontAtlas(0);
    BindTextRenderState();
    EvaluateCurveChannel(&g_championBannerCurve, 6, weights, progress);
    DrawIntroCharacterName(first, weights, pivot);
    DrawIntroCharacterName(params->players[1].id, weights, pivot);
}

/**
 * @note Address: 0x800A0318
 * @note Size: 0x444
 * @note Match: 100%
 *
 * Champion state 8's draw (UpdateChampionCourseIntro): the course intro
 * shown while the course loads on its first hole. Nothing is drawn until
 * `level->introBanner` is loaded. Draws the banner's backdrop, then the two
 * players' nameplates, sliding in from the sides over the first 5 frames
 * of `slideTime`; the bouncing banner box once `bounceTime` passes frame
 * 20; the two character names, scaled by the same bounce curve, once
 * `namesTime` passes frame 20; and finally the course's name banner while
 * `level->banner` is active, its quads picked by language and planet.
 *
 * The stack layout (one pivot shared by both names, then the names'
 * weights, the box's weights and the box) is why the helpers are
 * shaped and their locals declared as they are.
 */
void DrawChampionCourseIntro(LevelData *level) {
    ChampionIntroBanner *widget = level->introBanner;
    LevelTransitionParams *params;
    f32 progress;

    if (widget == NULL) {
        return;
    }

    BeginS16TexQuads(widget->textures[0].boundIndex);
    DrawQuad(&g_nameBannerBackRect, 1);

    BindTexture(widget->textures[1].boundIndex);
    SetPosTexVtxFormat();
    FlushChannelState();

    params = &g_levelTransitionParams;
    progress = 30.0f * widget->slideTime;
    {
        s32 first = params->players[0].id;
        s32 second = params->players[1].id;

        if (progress < 5.0f) {
            DrawFloatUvRectQuadOffsetX(&g_characterNameplateRects[first], 1.0f, -225.0f * (1.0f - (progress / 5.0f)));
            DrawFloatUvRectQuadOffsetX(&g_characterNameplateRects[second], 1.0f, 225.0f * (1.0f - (progress / 5.0f)));
        } else {
            DrawFloatUvRectQuad(&g_characterNameplateRects[first], 1.0f);
            DrawFloatUvRectQuad(&g_characterNameplateRects[second], 1.0f);
        }
    }

    progress = 30.0f * widget->bounceTime;
    if (progress > 20.0f) {
        DrawBouncedBannerBox(widget, progress);
    }

    progress = 30.0f * widget->namesTime;
    if (progress > 20.0f) {
        DrawIntroCharacterNames(params, progress);
    }

    if (IsTextBannerActive(level->banner) != 0) {
        s32 planet = GetCoursePlanetIndex();

        DrawTextBanner(level->banner, &widget->textures[3],
                       g_nameBannerUvRects[GetLanguage()][planet], g_nameBannerQuadCounts[GetLanguage()][planet], 1.0f);
    }
}

/**
 * @note Address: 0x800A029C
 * @note Size: 0x7C
 * @note Match: 100%
 *
 * Champion state 9's draw (UpdateChampionLoadingScreen): binds the loading
 * screen's texture (image 0 of n_intro.cat, `level->introBanner`'s
 * textures[0]), sets up 2 Tev stages (attrs 9 and 0xD, both comp-type 3),
 * flushes the channel state, and draws a fixed quad (g_loadingScreenRect)
 * at depth 1.
 */
void DrawChampionLoadingScreen(LevelData *level) {
    ChampionIntroBanner *banner = level->introBanner;

    BeginS16TexQuads(banner->textures[0].boundIndex);
    DrawQuad(&g_loadingScreenRect, 1);
}

/**
 * @note Address: 0x800A0280
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Returns whether the ending has finished (0 when no ending is running).
 */
s32 IsEndingFinished(void) {
    if (g_endingState != NULL) {
        return g_endingState->finished;
    }
    return 0;
}
