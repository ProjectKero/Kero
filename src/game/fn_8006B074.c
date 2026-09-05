#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/fn_8006B074.h"
#include "game/RenderPipelineState.h"
#include "game/DrawQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/SetTevPresetA.h"
#include "game/DrawEngineFlush.h"
#include "game/Message.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/fn_8012D7E0.h"

extern void *g_actorManager;
extern TexturedRect lbl_8016BE78; /* real TexturedRect, but also the base of a larger unclaimed data blob this function indexes past with raw offsets - see this file's own comment */
extern u8 lbl_8029BD20[];
extern u8 lbl_8029BD50[];
extern u8 lbl_8029BDF0[];
extern f32 lbl_8029DECC, lbl_8029DEE8;
extern f32 lbl_8029DF10, lbl_8029DF14, lbl_8029DF18, lbl_8029DF1C, lbl_8029DF20, lbl_8029DF24, lbl_8029DF28;

/* Real 7-arg signature, matching game/ShopStateUpdate.c's own local
 * extern comment - not yet given a shared header. */
extern void MaybeForwardSimpleEvent1(s32 eventId, s32 x, s32 y, s32 z, s32 flag, void *data, u32 color);

typedef void (*ThrowMarkerDrawFn)(void *ctx, void *slot, f32 a, f32 b, f32 c);

/**
 * @note Address: 0x8006B074
 * @note Size: 0xBDC
 *
 * Sudden Death's own per-frame "throw marker board" draw helper - called
 * from game/LevelStateUpdateSuddenDeath.c's own MaybeUpdateLevelStateSuddenDeath
 * only while the active player's sub-state is 7 (`ctx[0] == 7`), i.e.
 * while the throw-result caption/animation this file's sibling
 * fn_80069BE0 drives is on screen. Draws:
 *  1. A translucent backdrop quad tinted by `ctx->unk92C`.
 *  2. Up to 8 "recent throw" marker icons (an 8-entry function-pointer
 *     table read from `&lbl_8016BE78+0x420`, called per marker with
 *     `(ctx, ctx+i*0x20+0x828, targetX, targetY, lbl_8029DF10)`) - twice,
 *     with 2 different bound textures (`fn_800B9B10(4)` then
 *     `fn_800B9B10(3)`), presumably a 2-layer icon (background+overlay).
 *  3. Per-throw-slot outcome icons for the active player's own 5-entry
 *     throw-outcome array (`g_levelData + activePlayer*0xA0 + 0x14 +
 *     slot`, the SAME `+0x71` outcome-code array fn_80069BE0 reads/writes
 *     - see that file's own comment) - one small icon per nonzero code,
 *     picked from a `TexturedRect[14]` atlas at `&lbl_8016BE78+0x2E0`
 *     indexed by `code-1`.
 *  4. A second, similar per-slot icon pass for a DIFFERENT 3-entry array
 *     at `+0x73` (this player's own "opponent"/2nd tracked array,
 *     `temp_r24_2` selects an entirely different render-slot-index-scaled
 *     texture via `g_levelData + (temp_r24_2+0xC)*0xC + 0x488` - a small
 *     per-index texture-handle table, real shape unconfirmed).
 *  5. `MaybeForwardSimpleEvent1` calls that draw hole-number/par-style
 *     small overlay glyphs via `SetFontAtlas(0)`, keyed off `ctx->unkA`:
 *     case 1 looks up an item ID (0-16) into `lbl_8029BD20`, the
 *     language-selected copy of the "STOCKED" item {name,desc} table
 *     (see game/sweep_data/sweep_data_8024B138.c's `lbl_80251E28`
 *     family's own comment - same table ShopStateUpdate.c reads for the
 *     Shop screen); case 2 looks up a frog ID (0-14) into `lbl_8029BD50`,
 *     the language-selected copy of the 15-frog "select a frog" roster
 *     (see that same file's `lbl_80252008` family's own comment). Both
 *     draw the looked-up name then description as 2 stacked overlay
 *     captions - CONFIRMED 2026-09 (previously flagged as unconfirmed).
 *  6. A final "shake"-style quad using the same `lbl_8029DF14..DF28`
 *     corner-offset constants as game/LevelStateUpdateSuddenDeath.c's own
 *     caption-quad draw.
 *
 * Real struct shapes of `ctx` (the `g_levelData+0x808` working record)
 * and the various small per-index tables above are NOT independently
 * confirmed - kept as raw offset casts, same convention as
 * game/LevelStateUpdateSuddenDeath.c's own top comment. Confirmed via
 * m2c (build/GKREB2/asm/auto_01_80069BE0_text.s, this function sits
 * right after fn_80069BE0 in the same auto blob); NonMatching, first
 * cut - not chased to byte-exact given the size of the surrounding
 * cluster.
 */
void fn_8006B074(void *ctx) {
    u8 *c = (u8 *) ctx;
    u8 *actor = *(u8 **) ((u8 *) g_actorManager + 0xC);
    f32 boardW = (f32) *(s16 *) (actor + 0x158);
    f32 boardH = (f32) *(s16 *) (actor + 0x15A);
    ThrowMarkerDrawFn *table;
    u8 *player;
    u8 *item;
    s32 i;

    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    MaybeSetSlotOption(0, 1, 2);
    MaybeSetSlotOption(0, 2, 0);
    MaybeSetSlotOption(0, 4, 2);
    MaybeSetSlotOption(0, 5, 0);
    MaybeSetSlotOption(1, 1, 1);
    MaybeSetSlotOption(1, 4, 1);
    MaybeSetChannelParams(0, 0xF, 0, 0, 0, 1);
    MaybeSetChannelParams(2, 0xF, 0, 0, 0, 1);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    MaybeFlushChannelState();
    MaybeSetTexturedBlendState();
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    MaybeSetTevPresetA(1);
    DrawColoredQuad(&lbl_8016BE78, 1, ((u32) (s32) (lbl_8029DEE8 * (lbl_8029DECC * *(f32 *) (c + 0x92C))) & 0xFF) | 0x6400);
    SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    MaybeSetSlotOption(0, 1, 4);
    MaybeSetSlotOption(0, 2, 2);
    MaybeSetSlotOption(0, 3, 0);
    MaybeSetSlotOption(0, 4, 4);
    MaybeSetSlotOption(0, 5, 2);
    MaybeSetSlotOption(0, 6, 0);
    MaybeSetSlotOption(1, 1, 1);
    MaybeSetSlotOption(1, 4, 1);

    if (*(s32 *) ((u8 *) fn_800B9B10(4) + 4) == -1) {
        fn_8012D7E0((void *) fn_800B9B10(4), 1, 0x430);
    }
    Thunk_800A52B0();
    BindTextTexture(*(s32 *) ((u8 *) fn_800B9B10(4) + 8));
    MaybeSetChannelParams(0, 0xF, 0, 0, 0, 1);
    MaybeSetChannelParams(2, 0xF, 0, 0, 0, 1);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    MaybeFlushChannelState();
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
    MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 4, 0);

    table = (ThrowMarkerDrawFn *) ((u8 *) &lbl_8016BE78 + 0x420);
    for (i = 0; i < 8; i++) {
        ThrowMarkerDrawFn f = table[i];
        if (f != NULL) {
            f(ctx, c + i * 0x20 + 0x828, boardW, boardH, lbl_8029DF10);
        }
    }

    if (*(s32 *) ((u8 *) fn_800B9B10(3) + 4) == -1) {
        fn_8012D7E0((void *) fn_800B9B10(3), 1, 0x430);
    }
    Thunk_800A52B0();
    BindTextTexture(*(s32 *) ((u8 *) fn_800B9B10(3) + 8));
    MaybeSetChannelParams(0, 0xF, 0, 0, 0, 1);
    MaybeSetChannelParams(2, 0xF, 0, 0, 0, 1);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    MaybeFlushChannelState();

    for (i = 0; i < 8; i++) {
        ThrowMarkerDrawFn f = table[i];
        if (f != NULL) {
            f(ctx, c + i * 0x20 + 0x828, boardW, boardH, lbl_8029DF10);
        }
    }

    if (*(s32 *) ((u8 *) fn_800B9B10(6) + 4) == -1) {
        fn_8012D7E0((void *) fn_800B9B10(6), 1, 0x430);
    }

    /* Active player's own primary throw-outcome array (+0x71..+0x75). */
    player = (u8 *) g_levelData + (*(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0) + 0x14;
    for (i = 0; i < 5; i++) {
        u8 code = player[i + 0x71];
        if (code != 0) {
            s32 x = (s32) *(f32 *) (c + 0x898) + i * 0x43;
            s32 y = (s32) *(f32 *) (c + 0x888);

            Thunk_800A52B0();
            BindTextTexture(*(s32 *) ((u8 *) fn_800B9B10(6) + 8));
            MaybeSetTevPresetB(1);
            DrawQuadAtCorners((TexturedRect *) ((u8 *) &lbl_8016BE78 + 0x2E0) + (code - 1), 1,
                x + 0x17, y + 0x10, x + 0x47, y + 0x40);
        }
    }

    MaybeSetChannelParams(0, 0xF, 0, 0, 0, 1);
    MaybeSetChannelParams(2, 0xF, 0, 0, 0, 1);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    MaybeFlushChannelState();

    /* A second, differently-indexed throw-outcome-style array (+0x73..). */
    for (i = 5; i < 8; i++) {
        u8 code2 = player[i + 0x73];
        if (code2 != 0) {
            s32 dx = (i - 4) * 0x43;
            u8 *texSlot = (u8 *) g_levelData + ((code2 + 0xC) * 0xC) + 0x488;
            s32 x = (s32) *(f32 *) (c + 0x8A8) + dx;
            s32 y = (s32) *(f32 *) (c + 0x8B8);

            Thunk_800A52B0();
            BindTextTexture(*(s32 *) ((u8 *) g_levelData + 0x4A8));
            Thunk_800A52B0();
            BindTextTexture(*(s32 *) (texSlot + 8));
            MaybeSetTevPresetB(1);
            DrawQuadAtCorners((TexturedRect *) ((u8 *) &lbl_8016BE78 + 0x400), 1, x - 0x31, y + 9, x + 7, y + 0x41);
        }
    }

    switch (*(u8 *) (c + 0xA)) {
    case 1: {
        u8 slot = *(u8 *) (c + 0xC);
        u8 *p2 = (u8 *) g_levelData + (*(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0);
        s32 a = *(u8 *) (p2 + 0x8B) - 1;
        s32 b = *(u8 *) (p2 + slot + 0x85) - 1;
        s32 kind;
        s32 itemId;

        SetFontAtlas(0);
        if (b < 0) {
            kind = 4;
        } else if (b < 3) {
            kind = 0;
        } else if (a < 0) {
            kind = 1;
        } else if (a == (s32) slot) {
            kind = 2;
        } else {
            kind = 3;
        }
        MaybeForwardSimpleEvent1((s32) *(f32 *) (c + 0x8E8) + 0x42, (s32) *(f32 *) (c + 0x8F8) + 0x14,
            0x12, 0x14, 0, *(void **) (lbl_8029BDF0 + kind * 4 + 0x34), 0xFFFF);
        /* item ID (0-16) into the language-selected STOCKED item table. */
        itemId = *(u8 *) (p2 + slot + 0x85) - 1;
        if ((itemId >= 0) && (itemId <= 0x10)) {
            u8 *e = lbl_8029BD20 + itemId * 8;
            MaybeForwardSimpleEvent1((s32) *(f32 *) (c + 0x8E8) + 0x1B, (s32) *(f32 *) (c + 0x8F8) + 0x36,
                0x12, 0x15, 0, *(void **) e, 0xF8588FFF);
            MaybeForwardSimpleEvent1((s32) *(f32 *) (c + 0x8E8) + 0x1B, (s32) *(f32 *) (c + 0x8F8) + 0x4B,
                0x12, 0x15, 1, *(void **) (e + 4), 0xBEA0FF);
        }
        break;
    }
    case 2: {
        u8 slot = *(u8 *) (c + 0xD);
        u8 par1 = *(u8 *) ((u8 *) g_levelData + (*(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0) + 0x90);
        s32 dir = (s32) ~((slot - par1) | (par1 - slot)) >> 0x1F;
        s32 frogId;

        SetFontAtlas(0);
        MaybeForwardSimpleEvent1((s32) *(f32 *) (c + 0x8E8) + 0x42, (s32) *(f32 *) (c + 0x8F8) + 0x14,
            0x12, 0x14, 0, *(void **) (lbl_8029BDF0 + (dir + 6) * 4 + 0x34), 0xFFFF);
        /* frog ID (0-14) into the language-selected 15-frog roster table. */
        frogId = *(u8 *) ((u8 *) g_levelData + (*(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0) + slot + 0x8C) - 1;
        if ((frogId >= 0) && (frogId <= 0xE)) {
            u8 *e = lbl_8029BD50 + frogId * 8;
            MaybeForwardSimpleEvent1((s32) *(f32 *) (c + 0x8E8) + 0x1B, (s32) *(f32 *) (c + 0x8F8) + 0x36,
                0x12, 0x15, 0, *(void **) e, 0xF8588FFF);
            MaybeForwardSimpleEvent1((s32) *(f32 *) (c + 0x8E8) + 0x1B, (s32) *(f32 *) (c + 0x8F8) + 0x4B,
                0x12, 0x15, 2, *(void **) (e + 4), 0xBEA0FF);
        }
        break;
    }
    }

    item = (u8 *) fn_800B9B10(3);
    Thunk_800A52B0();
    BindTextTexture(*(s32 *) (item + 8));
    MaybeSetChannelParams(0, 0xF, 0, 0, 0, 1);
    MaybeSetChannelParams(2, 0xF, 0, 0, 0, 1);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    MaybeFlushChannelState();
    MaybeSetTevPresetB(1);

    {
        f32 fx = *(f32 *) (c + 0x7E8) - lbl_8029DF14;
        f32 fc = *(f32 *) (c + 0x7F8);
        f32 fy = *(f32 *) (c + 0x7D8) - lbl_8029DF18;

        DrawQuadAtCorners((TexturedRect *) ((u8 *) &lbl_8016BE78 + 0x410), 1,
            (s32) -((lbl_8029DF1C * fc) - fy), (s32) -((lbl_8029DF20 * fc) - fx),
            (s32) ((lbl_8029DF24 * fc) + fy), (s32) ((lbl_8029DF28 * fc) + fx));
    }
}
