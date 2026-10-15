#include <dolphin/types.h>
#include "game/LocalizedText.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/TextureCatalog.h"
#include "game/ChampionIntro.h"
#include "game/Message.h"
#include "game/RenderPipeline.h"
#include "game/DrawQuad.h"
#include "game/SaveSlotSelect.h"
#include "game/FrontEnd.h"
#include "game/ChampionLevel.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/CurveKey.h"
#include "game/CurveChannel.h"
#include "game/CurveTracks.h"
#include "game/EvaluatePackedCurve.h"
#include "game/GetVecTrackLastFrame.h"
#include "game/TextBanner.h"
#include "game/GameStates_3.h"
#include "game/ChampionDraw.h"
#include <string.h>
#include "doom/z_zone.h"
#include "game/WorkerThread.h"
#include "game/AmbientSoundChannel.h"
#include "game/Ending.h"

#include "game/TextureCacheFade.h"

TexturedRect g_nameBannerBackRect = { 0, 165, 640, 405, 0, 0, 10240, 16384 };

FloatUvRect g_characterNameplateRects[18] = {
    { 50.0f, 198.0f, 234.0f, 406.0f, { { 0x0F80, 0x2D00, 0x1B00, 0x3A00 } } },
    { 386.0f, 221.0f, 618.0f, 405.0f, { { 0x2800, 0x2D00, 0x3680, 0x3880 } } },
    { 386.0f, 221.0f, 618.0f, 405.0f, { { 0x2800, 0x2D00, 0x3680, 0x3880 } } },
    { 403.0f, 181.0f, 563.0f, 405.0f, { { 0x2000, 0x1E00, 0x2A00, 0x2C00 } } },
    { 403.0f, 181.0f, 563.0f, 405.0f, { { 0x2A00, 0x1E00, 0x3400, 0x2C00 } } },
    { 399.0f, 166.0f, 615.0f, 406.0f, { { 0x0000, 0x0000, 0x0D80, 0x0F00 } } },
    { 399.0f, 166.0f, 615.0f, 406.0f, { { 0x0D80, 0x0000, 0x1B00, 0x0F00 } } },
    { 353.0f, 165.0f, 641.0f, 405.0f, { { 0x1B00, 0x0000, 0x2D00, 0x0F00 } } },
    { 353.0f, 165.0f, 641.0f, 405.0f, { { 0x2D00, 0x0000, 0x3F00, 0x0F00 } } },
    { 396.0f, 268.0f, 572.0f, 404.0f, { { 0x3400, 0x1E00, 0x3F00, 0x2680 } } },
    { 383.0f, 188.0f, 631.0f, 404.0f, { { 0x0000, 0x2D00, 0x0F80, 0x3A80 } } },
    { 3.6e+02f, 166.0f, 6.4e+02f, 406.0f, { { 0x1F00, 0x0F00, 0x3080, 0x1E00 } } },
    { 3.6e+02f, 166.0f, 6.4e+02f, 406.0f, { { 0x0000, 0x1E00, 0x1180, 0x2D00 } } },
    { 392.0f, 166.0f, 624.0f, 406.0f, { { 0x1180, 0x1E00, 0x2000, 0x2D00 } } },
    { 392.0f, 166.0f, 624.0f, 406.0f, { { 0x3080, 0x0F00, 0x3F00, 0x1E00 } } },
    { 3.8e+02f, 167.0f, 628.0f, 407.0f, { { 0x0000, 0x0F00, 0x0F80, 0x1E00 } } },
    { 3.8e+02f, 167.0f, 628.0f, 407.0f, { { 0x0F80, 0x0F00, 0x1F00, 0x1E00 } } },
    { 396.0f, 197.0f, 604.0f, 405.0f, { { 0x1B00, 0x2D00, 0x2800, 0x3A00 } } },
};

FloatUvRect g_resultsBannerBoxRects[2] = {
    { 223.0f, 288.0f, 383.0f, 432.0f, { { 0x0000, 0x0000, 0x1400, 0x4000 } } },
    { 223.0f, 288.0f, 383.0f, 432.0f, { { 0x1400, 0x0000, 0x2800, 0x4000 } } },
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
    BindTextTexture(widget->textures[2].boundIndex);
    FlushChannelState();
    DrawFloatUvRectQuad(&box, 1.0f);
}

/**
 * @note Address: 0x800A0870
 * @note Size: 0x2D4
 * @note Match: 100%
 *
 * State 8 of g_championStateHandlers, the course intro, entered when a
 * course starts on its first hole (InitLevelState): plays while the
 * level's loader thread runs, then finishes the level load. Dispatched on
 * phaseStep; `level->introBanner` is read once at entry, as retail does.
 * DrawChampionCourseIntro draws it.
 *
 * - Phase 0: resets activePlayer, allocates and zeroes the banner
 *   (freeing introCatalog and bailing with 0xA on OOM), then loads images
 *   0-3 of `level->introCatalog` into textures 0, 2, 1 and 3, starts
 *   ambient sound channel 0x10 and advances to phase 1.
 * - Phase 1/2/5: each advances one of the banner's timers (slideTime,
 *   bounceTime, field60) by dt until it passes its threshold in 30 fps
 *   frames (5, 33 and 33), advancing to phase 2/3/6. Phase 1 first waits
 *   0.5s.
 * - Phase 3: starts the scale record on type `GetCoursePlanetIndex() +
 *   0x15`; phase 4 waits for it to finish.
 * - Phase 6: waits 1.5s.
 * - Phase 7: the same loader-thread wait and teardown as
 *   UpdateChampionLoadingScreen's phase 1, plus resetting the scale record
 *   to type 0, then returns 0xA.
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
            Z_Free(level->introCatalog);
            level->introCatalog = NULL;
            return 0xA;
        }

        memset(created, 0, sizeof(*created));
        FlushTextureCacheEntry(&created->textures[0], rec + catalog->offsets[0], catalog->offsets[1] - catalog->offsets[0], 0);
        FlushTextureCacheEntry(&created->textures[2], rec + catalog->offsets[1], catalog->offsets[2] - catalog->offsets[1], 0x430);
        FlushTextureCacheEntry(&created->textures[1], rec + catalog->offsets[2], catalog->offsets[3] - catalog->offsets[2], 0x430);
        FlushTextureCacheEntry(&created->textures[3], rec + catalog->offsets[3], catalog->offsets[4] - catalog->offsets[3], 0x430);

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
        level->phaseStep = (u8) (level->phaseStep + 1);
        break;

    case 4:
        if (IsTextBannerFinished(level->banner) != 0) {
            level->phaseStep = (u8) (level->phaseStep + 1);
        }
        break;

    case 5: {
        banner->field60 += dt;
        if (30.0f * banner->field60 >= 33.0f) {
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
            Z_Free(level->introCatalog);
            level->introCatalog = NULL;
            g_frameTimeNeedsReset = 1;
            return 0xA;
        }
        break;
    }

    return -1;
}

/* Real 4-arg call shape confirmed via this call site's own disasm - same
 * shadowed-header situation FrontEndEntry's own top comment
 * already documents for this exact function (the canonical 3-arg header
 * only reflects the callee's own body, which never reads r5; every real
 * caller still passes it). */

/**
 * @note Address: 0x800A075C
 * @note Size: 0x114
 * @note Match: 100%
 *
 * State 9 of g_championStateHandlers, the loading screen, entered when the
 * course doesn't start with its intro (InitLevelState). Phase 0 allocates
 * a zeroed ChampionIntroBanner at `level->introBanner` and loads image 0 of
 * `level->introCatalog` (n_intro.cat) into its textures[0] (on a failed allocation it
 * frees the catalogue and returns 0xA). Phase 1 waits for the level's
 * loader thread, then destroys it, finishes the level load, frees both,
 * asks for a frame-time reset and returns 0xA. Otherwise it returns -1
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
            Z_Free(level->introCatalog);
            level->introCatalog = NULL;
            return 0xA;
        }

        memset(banner, 0, sizeof(*banner));
        {
            s32 offset = catalog->offsets[0];
            FlushTextureCacheEntry(&banner->textures[0], (u8 *) catalog + offset, catalog->offsets[1] - offset, 0);
        }
        level->phaseStep = 1;
        break;

    case 1:
        if (IsWorkerThreadRunning(level->workerThread) == 0) {
            DestroyWorkerThread(level);
            FinishChampionLevelLoad(level);
            Z_Free(level->introBanner);
            Z_Free(level->introCatalog);
            level->introCatalog = NULL;
            g_frameTimeNeedsReset = 1;
            return 0xA;
        }
        break;
    }
    return -1;
}

/* Draws a player's character name in the intro banner, scaled by the
 * bounce curve's weight about the nameplate's text anchor. */
static inline void DrawIntroCharacterName(int id, f32 *weights, f32 *pivot) {
    char **names;

    pivot[0] = g_characterNameplateHalfWidths[id][0] + g_characterNameplateHalfWidths[id][1];
    pivot[1] = 428.0f;
    names = g_characterNameTable[GetLanguage()];
    DrawTextScaledAbout(1.2f * weights[0], g_characterNameplateHalfWidths[id][0], 418.0f, 18.0f,
                        pivot, names[id], -1);
}

/* Draws both players' character names, scaled by the bounce curve. */
static inline void DrawIntroCharacterNames(LevelTransitionParams *params, f32 progress) {
    int first = params->players[0].id;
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
 * `field60` passes frame 20; and finally the course's name banner while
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

    BindTextTexture(widget->textures[0].boundIndex);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();
    DrawQuad(&g_nameBannerBackRect, 1);

    BindTextTexture(widget->textures[1].boundIndex);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();

    params = &g_levelTransitionParams;
    progress = 30.0f * widget->slideTime;
    {
        int first = params->players[0].id;
        int second = params->players[1].id;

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

    progress = 30.0f * widget->field60;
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

    BindTextTexture(banner->textures[0].boundIndex);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();
    DrawQuad(&g_loadingScreenRect, 1);
}

/**
 * @note Address: 0x800A0280
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Returns g_endingState's own +1 byte field if non-NULL, else 0.
 */
s32 GetEndingStateByte(void) {
    if (g_endingState != NULL) {
        return *((u8 *) g_endingState + 1);
    }
    return 0;
}
