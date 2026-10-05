#include <dolphin/types.h>
#include "game/CharacterNameTable.h"
#include "game/GameState.h"
#include "game/TextureCatalog.h"
#include "game/ChampionIntro.h"
#include "game/DrawChampionCourseIntro.h"
#include "game/Message.h"
#include "game/DrawQuad.h"
#include "game/DrawEngineFlush.h"
#include "game/BindTextRenderState.h"
#include "game/GetLanguage.h"
#include "game/GetCoursePlanetIndex.h"
#include "game/DrawText.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/CurveKey.h"
#include "game/ScaleRecord.h"
#include "game/DrawScaleRecordBanner.h"
#include "game/GameStates_3.h"
#include "game/MainLoop.h"
#include <string.h>
#include "doom/z_zone.h"
#include "game/WorkerThread.h"
#include "game/FinishChampionLevelLoad.h"
#include "game/AmbientSoundChannel.h"
#include "game/UpdateChampionCourseIntro.h"
#include "game/IsScaleRecordFinished.h"
#include "game/SetScaleRecordType.h"
#include "game/GetEndingStateByte.h"






extern void *g_nameBannerUvRects[30]; /* game/ChampionDraw.c, 5 entries per language x 6 languages */












/* real 0-arg, s32-returning signature, game/GetCoursePlanetIndex.c - return value discarded in case 0's own call, used in case 3's own call */
#include "game/FlushMessageTextureCacheEntry.h"







/* CONFLICT: '0.5f' has differing extern prototypes - in DrawChampionCourseIntro: 'extern f32 20.0f, 33.0f, 1e-07f, 0.5f;' vs in UpdateChampionCourseIntro: 'extern f32 0.5f;'. Resolve by hand (this project's convention: demote both to function-local scope). */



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

/**
 * @note Address: 0x800A0280
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Returns g_endingState's own +1 byte field if non-NULL, else 0.
 */
s32 GetEndingStateByte(void) {
    if (g_endingState != NULL) {
        return *((u8 *) g_endingState + 1);
    }
    return 0;
}

/**
 * @note Address: 0x800A029C
 * @note Size: 0x7C
 * @note Match: 100.00% (fuzzy)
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
 * @note Address: 0x800A0318
 * @note Size: 0x444
 * @note Match: 80.52% (fuzzy)
 *
 * Champion state 8's draw (UpdateChampionCourseIntro): the course intro
 * shown while the course loads on its first hole, built from the planet's
 * *_intro.cat. It draws two animated, per-language scrolling name banners
 * (2 `GetLanguage()` -> `g_characterNameTable[lang][idx]` lookups, each
 * feeding its own `DrawTextScaledAbout`) - presumably the player and the
 * course's rival.
 *
 * No-ops unless `level->introBanner` (its 4 textures and the
 * +0x40/+0x50/+0x60 per-phase progress floats) is non-NULL. Draws 2 quads from `g_nameBannerBackRect` (a shared 2-quad
 * template table) via TWO separate TEV setups, then eases 2 "rank" widget
 * positions (`g_levelTransitionParams[4]`/`[0x28]`, the 1st/2nd place
 * player indices) toward `g_nameBannerBackRect+0x10`'s own per-slot position
 * fields via `DrawFloatUvRectQuadOffsetX`/`DrawFloatUvRectQuad` depending on whether the +0x40
 * phase progress is still ramping. A 2nd phase (+0x50 progress) blends a
 * quad's rect (`g_nameBannerBackRect+0x1C0..0x1D4`) via 2 hermite-eased weights
 * from the still-undecompiled `EvaluateCurveChannel` (see game/HermiteBasis.c's own
 * comment - its sole other caller uses the exact same 4-value Hermite
 * basis internally) before drawing it, or draws it unblended once the
 * ease finishes. A 3rd phase (+0x60 progress) drives the actual 2 scrolling
 * name-banner draws described above, reading a 2-half (whole+fraction)
 * s16 pair from `g_championBannerCurve_01+0x108` (a real separate neighboring .data
 * object, not part of `g_nameBannerBackRect` itself - see this file's own extern
 * comment) per rank index and converting it with a plain int-to-float cast (retail's own
 * "magic double" bit-trick reproduction of the same conversion, same
 * accepted class of gap as game/ShopMenuGrid.c's own documented one - not
 * hand-transcribed). Finally, if `IsScaleRecordActive(*(ScaleRecord**)(ctx+0x85F4))`
 * (a `ScaleRecord`, see game/ScaleRecord.h and game/ResultsStateUpdate.c's
 * own already-confirmed signature) is active, calls the still-undecompiled
 * `DrawScaleRecordBanner` with a per-language byte/pointer pair from
 * `g_nameBannerQuadCounts`/`g_nameBannerUvRects`.
 *
 * Confirmed via m2c + full ground-truth disasm cross-check
 * (build/GKREB2/asm/auto_01_800A0318_text.s). Two real bugs found and
 * fixed versus m2c's own raw output: (1) the FIRST `EvaluateCurveChannel` call site
 * passes a real 4th float argument (`f1`) that m2c missed entirely - it's
 * not freshly loaded, it's the SAME register still holding the +0x50
 * phase-progress value from the comparison 3 instructions earlier (the
 * same "value already in the right register" pattern documented elsewhere
 * in this project, e.g. game/DrawPlayerMarkerBillboard.c); (2) `sp2C` (the 2nd Hermite
 * weight m2c referenced but never assigned) is `EvaluateCurveChannel`'s own 2nd
 * output float, not a separate uninitialized read. NonMatching, large
 * function - real control flow/field offsets/call arg counts confirmed via
 * disasm, not byte-tuned given the size; the magic-double int-to-float
 * idiom is reproduced as a plain cast rather than hand-transcribed asm -
 * confirmed the SAME already-exhausted gap class as game/FloatSplitUtil.c's
 * own documented one (that file's own writeup: hand-transcribing the real
 * union-based bit-trick reproduces the right INSTRUCTIONS but regresses
 * match because of an unreproduced fp_contract fusion sensitivity - not
 * re-attempted here for the same reason).
 *
 * `rank2 = g_levelTransitionParams[0x28]` is read right after the 2
 * initial texture-bind/quad blocks, not at function entry before the
 * `widget == NULL` early-out - matches retail's own disasm (`lbz r25,
 * 0x28(r31)` only appears there, kept live in a callee-saved register
 * from that point on). The bulk of the remaining gap is a bigger
 * structural difference: retail's real stack frame is 0xB0 bytes vs
 * this compile's 0x80, and retail keeps 7 registers live across the
 * switch (r25-r31) vs this compile's 5 - un-diagnosed additional
 * locals/caching retail does that this source doesn't yet reproduce; a
 * genuine candidate for a dedicated future pass, not chased further
 * here given the function's size.
 */
void DrawChampionCourseIntro(LevelData *level) {
    ChampionIntroBanner *widget = level->introBanner;
    f32 progress;
    f32 ratio;
    u8 rank2;
    u8 rank1;
    LevelTransitionParams *params;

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

    /* BUG FIX: retail defers this read to right here (confirmed via
     * disasm: `lbz r25, 0x28(r31)` appears only after the 2 texture-bind/
     * quad blocks above, not at function entry) - kept live in a callee-
     * saved register (r25) for the rest of the function from this point
     * on, not read at the top before the null check. */
    params = &g_levelTransitionParams;
    rank2 = params->players[1].id;

    progress = 30.0f * widget->slideTime;
    if (progress < 5.0f) {
        ratio = 1.0f - (progress / 5.0f);
        DrawFloatUvRectQuadOffsetX(&g_characterNameplateRects[params->players[0].id], 1.0f, -225.0f * ratio);
        DrawFloatUvRectQuadOffsetX(&g_characterNameplateRects[rank2], 1.0f, 225.0f * ratio);
    } else {
        DrawFloatUvRectQuad(&g_characterNameplateRects[params->players[0].id], 1.0f);
        DrawFloatUvRectQuad(&g_characterNameplateRects[rank2], 1.0f);
    }

    progress = 30.0f * widget->bounceTime;
    if (progress > 20.0f) {
        /* A local copy, scaled about its center by the bounce. */
        FloatUvRect box = g_resultsBannerBoxRects[0];
        BOOL skip = FALSE;

        if (progress < 33.0f) {
            f32 weights[2];
            EvaluateCurveChannel(&g_championBannerCurve, 6, weights, progress);
            if (weights[0] < 1e-07f || weights[1] < 1e-07f) {
                /* real early-out: retail skips BindTextTexture/
                 * FlushChannelState/DrawFloatUvRectQuad entirely here, it
                 * does NOT fall through to an "unblended draw" - a real
                 * control-flow bug in the first m2c-derived draft, fixed. */
                skip = TRUE;
            } else {
                f32 x0 = box.x0;
                f32 y0 = box.y0;
                f32 x1 = box.x1;
                f32 y1 = box.y1;
                f32 midX = 0.5f * (x0 + x1);
                f32 midY = 0.5f * (y0 + y1);
                box.x0 = (weights[0] * (x0 - midX)) + midX;
                box.x1 = (weights[0] * (x1 - midX)) + midX;
                box.y0 = (weights[1] * (y0 - midY)) + midY;
                box.y1 = (weights[1] * (y1 - midY)) + midY;
            }
        }
        if (!skip) {
            BindTextTexture(widget->textures[2].boundIndex);
            FlushChannelState();
            DrawFloatUvRectQuad(&box, 1.0f);
        }
    }

    progress = 30.0f * widget->field60;
    if (progress > 20.0f) {
        /* pair[0]/pair[1] is a SEPARATE local 2-float struct (real value,
         * real constant) passed BY POINTER as DrawTextScaledAbout's own 1st arg -
         * NOT the `weights` output of EvaluateCurveChannel (a first-cut bug, fixed;
         * `weights[0]` is only read as a plain scalar into arg5 below). The
         * `aHalf` field is deliberately NOT cached across the
         * GetLanguage() call - retail re-reads it fresh afterward,
         * same "no caching across a call" convention as elsewhere in this
         * project. */
        f32 weights[2];
        f32 pair[2];
        s32 aHalf, bHalf, sum;
        s32 lang;

        rank1 = params->players[0].id;
        SetFontAtlas(0);
        BindTextRenderState();
        EvaluateCurveChannel(&g_championBannerCurve, 6, weights, progress);

        aHalf = g_characterNameplateHalfWidths[rank1][0];
        bHalf = g_characterNameplateHalfWidths[rank1][1];
        sum = bHalf + aHalf;
        pair[0] = (f32) sum;
        pair[1] = 428.0f;
        lang = GetLanguage();
        aHalf = g_characterNameplateHalfWidths[rank1][0];
        DrawTextScaledAbout(pair, (char *) *(s32 *) ((u8 *) g_characterNameTable[lang] + rank1 * 4), -1,
                    1.2f * weights[0], (f32) aHalf, 418.0f, 18.0f);

        aHalf = g_characterNameplateHalfWidths[rank2][0];
        bHalf = g_characterNameplateHalfWidths[rank2][1];
        sum = aHalf + bHalf;
        pair[0] = (f32) sum;
        pair[1] = 428.0f;
        lang = GetLanguage();
        aHalf = g_characterNameplateHalfWidths[rank2][0];
        DrawTextScaledAbout(pair, (char *) *(s32 *) ((u8 *) g_characterNameTable[lang] + rank2 * 4), -1,
                    1.2f * weights[0], (f32) aHalf, 418.0f, 18.0f);
    }

    if (IsScaleRecordActive(level->scaleRecord) != 0) {
        s32 idx = GetCoursePlanetIndex();
        s32 lang1 = GetLanguage();
        /* g_nameBannerQuadCounts is a [6 languages][5-byte row] byte table read as
         * [lang][5-byte row]: GetLanguage returns
         * g_gameSettings.language (0-5), and GetCoursePlanetIndex() is a small column
         * selector (0-4, from g_levelData's byte @+0x85f0). This picks the idx-th
         * byte of the current language's 5-byte row. g_nameBannerQuadCounts is now a clean
         * u8[32] (the [6][5] table + 2 pad bytes); the trailing float-like words
         * live in the separate u32 g_bonusCounterRects table (not read here). */
        u8 byteVal = g_nameBannerQuadCounts[lang1 * 5 + idx];
        s32 lang2 = GetLanguage();
        DrawScaleRecordBanner(level->scaleRecord, &widget->textures[3],
                    g_nameBannerUvRects[lang2 * 5 + idx], byteVal, 1.0f);
    }
}

/* Real 4-arg call shape confirmed via this call site's own disasm - same
 * shadowed-header situation game/FrontEndEntry.c's own top comment
 * already documents for this exact function (the canonical 3-arg header
 * only reflects the callee's own body, which never reads r5; every real
 * caller still passes it). */
#include "game/FlushMessageTextureCacheEntry.h"

/* real 1-arg signature confirmed via this call site - not yet independently decompiled */


/**
 * @note Address: 0x800A075C
 * @note Size: 0x114
 * @note Match: 100.00% (fuzzy)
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

    switch (level->phaseFrames) {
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
        level->phaseFrames = 1;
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

/**
 * @note Address: 0x800A0870
 * @note Size: 0x2D4
 * @note Match: 95.58% (fuzzy)
 *
 * State 8 of g_championStateHandlers, the course intro, entered when a
 * course starts on its first hole (InitLevelState): plays while the
 * level's loader thread runs, then finishes the level load. Dispatched on
 * phaseFrames; `level->introBanner` is read once at entry, as retail does.
 * DrawChampionCourseIntro draws it.
 *
 * - Phase 0: resets activePlayer, allocates and zeroes the banner
 *   (freeing introCatalog and bailing with 0xA on OOM), then loads images
 *   0-3 of `level->introCatalog` into textures 0, 2, 1 and 3, starts
 *   ambient sound channel 0x10 and advances to phase 1.
 * - Phase 1/2/5: each runs one of the banner's timers (slideTime,
 *   bounceTime, field60) as `value = (value + dt) * 30.0f` until it passes
 *   its threshold, advancing to phase 2/3/6. Phase 1 first waits 0.5s.
 * - Phase 3: starts the scale record on type `GetCoursePlanetIndex() +
 *   0x15`; phase 4 waits for it to finish.
 * - Phase 6: waits 1.5s.
 * - Phase 7: the same loader-thread wait and teardown as
 *   UpdateChampionLoadingScreen's phase 1, plus resetting the scale record
 *   to type 0, then returns 0xA.
 *
 * NonMatching: register pressure from this function's size and local
 * count.
 */
s32 UpdateChampionCourseIntro(LevelData *level, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) level;
    ChampionIntroBanner *banner = level->introBanner;

    switch (level->phaseFrames) {
    case 0: {
        ChampionIntroBanner *created;
        TextureCatalog *catalog = level->introCatalog;
        u8 *rec = (u8 *) catalog;

        level->activePlayer = 0;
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

        level->phaseFrames = 1;
        SetAmbientSoundChannel(0, 0x10);
        break;
    }

    case 1:
        if (level->phaseTime < 0.5f) {
            level->phaseTime = level->phaseTime + dt;
        } else {
            banner->slideTime = (banner->slideTime + dt) * 30.0f;
            if (banner->slideTime >= 5.0f) {
                level->phaseFrames = 2;
            }
        }
        break;

    case 2: {
        banner->bounceTime = (banner->bounceTime + dt) * 30.0f;
        if (banner->bounceTime >= 33.0f) {
            level->phaseFrames = 3;
        }
        break;
    }

    case 3:
        SetScaleRecordType(level->scaleRecord, GetCoursePlanetIndex() + 0x15, 0);
        level->phaseFrames = (u8) (level->phaseFrames + 1);
        break;

    case 4:
        if (IsScaleRecordFinished(level->scaleRecord) != 0) {
            level->phaseFrames = (u8) (level->phaseFrames + 1);
        }
        break;

    case 5: {
        banner->field60 = (banner->field60 + dt) * 30.0f;
        if (banner->field60 >= 33.0f) {
            level->phaseFrames = 6;
            level->phaseTime = 0.0f;
        }
        break;
    }

    case 6:
        level->phaseTime = level->phaseTime + dt;
        if (level->phaseTime >= 1.5f) {
            level->phaseFrames = 7;
        }
        break;

    case 7:
        if (IsWorkerThreadRunning(level->workerThread) == 0) {
            DestroyWorkerThread(level);
            FinishChampionLevelLoad(level);
            SetScaleRecordType(level->scaleRecord, 0, 0);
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
