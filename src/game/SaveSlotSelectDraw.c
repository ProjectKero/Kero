#include <dolphin/types.h>
#include <stdio.h>
#include "game/SaveSlotSelectState.h"
#include "game/SaveSlotState.h"
#include "game/GameSettings.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawText.h"
#include "game/TevStageSetters.h"
#include "game/MessageChannelParams.h"
#include "game/GetTextureCacheSlot.h"
#include "game/game.h"
#include "game/SetSlotOption.h"
#include <dolphin/gx.h>
#include "game/DrawFloatUvRectQuad.h"
#include "game/SaveSlotSelectDraw.h"
#include "game/PsVec.h"

extern FontAtlasContext *g_activeFontAtlas;

extern const f32 lbl_8029EAF0; /* 1.0f: an unscaled slot */
extern const f32 lbl_8029EB00; /* the slots' draw depth */
extern const f32 lbl_8029EB04; /* 0.5f */
extern const f32 lbl_8029EB08; /* an unselected slot's scale */
extern const f32 lbl_8029EB0C; /* "Play Time" row's offset below the frame's top */
extern const f32 lbl_8029EB10; /* from a label row down to its value row */
extern const f32 lbl_8029EB14; /* "Money" row's offset below the frame's top */
extern char lbl_8029EB18[4]; /* "%6d" */
extern char lbl_8014C880[9]; /* "%3d:%02d" */

/* DrawSaveSlotBox follows DrawSaveSlotSelectScreen in the binary. */
static void DrawSaveSlotBox(FloatUvRect *frame, FloatUvRect *plate, f32 depth, s32 unused0, BOOL isSelected,
                            SaveSlotData *slot);

/**
 * @note Address: 0x8009AA44
 * @note Size: 0x5B8
 *
 * Draws the save slot select screen: a vertical gradient over the whole
 * screen, the scrolling tiled background, the four slots
 * (DrawSaveSlotBox, the cursor's slot highlighted), the fixed decorations
 * with either the play or the delete prompt set, and, when the cursor's
 * slot is in use, a badge for each rival it has beaten (nonzero rivalWins)
 * from the fourth on, eight to a row.
 *
 * NonMatching: retail addresses the layout through one base pointer shared
 * with the phase handler table at 0x8016EFF0, i.e. both are this screen's
 * own .data; here the layout is a separate object.
 */
void DrawSaveSlotSelectScreen(SaveSlotSelectState *state) {
    u8 gradTop[4];
    u8 gradBottom[4];
    TexturedRect tile;
    s32 phase;
    s32 x;
    s32 y;
    s32 i;

    SetFontAtlas(0);
    *(u32 *) gradBottom = 0x33A5CBFF;
    *(u32 *) gradTop = 0xA1D8E1FF;

    BindTextTexture(-1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 1);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
    SetChannelParams(0, 9, 0, 1);
    SetChannelParams(2, 9, 0, 1);
    SetTexCoordGenCount(0);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    ClearVtxDesc(0);
    SetVtxAttr(0, 9, 1, 1, 3, 0);
    SetVtxAttr(0, 0xB, 1, 1, 5, 0);
    FlushChannelState();

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(0, 0, 1);
    GXColor4u8(gradTop[0], gradTop[1], gradTop[2], gradTop[3]);
    GXPosition3s16(0x280, 0, 1);
    GXColor4u8(gradTop[0], gradTop[1], gradTop[2], gradTop[3]);
    GXPosition3s16(0x280, 0x1E0, 1);
    GXColor4u8(gradBottom[0], gradBottom[1], gradBottom[2], gradBottom[3]);
    GXPosition3s16(0, 0x1E0, 1);
    GXColor4u8(gradBottom[0], gradBottom[1], gradBottom[2], gradBottom[3]);
    GXEnd();

    BindTextTexture(state->textures[0].boundIndex);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    ClearVtxDesc(0);
    SetVtxAttr(0, 9, 1, 1, 3, 0);
    SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
    FlushChannelState();

    phase = state->bgScrollPhase;
    tile = g_saveSlotSelectLayout.bgTile;
    for (y = -(phase % 64); y < 0x1E0; y += 0x40) {
        for (x = phase % 128 - 0x80; x < 0x280; x += 0x80) {
            tile.x0 = x;
            tile.y0 = y;
            tile.x1 = x + 0x80;
            tile.y1 = y + 0x40;
            DrawQuad(&tile, 0x7D0);
        }
    }

    for (i = 0; i < 4; i++) {
        DrawSaveSlotBox(&g_saveSlotSelectLayout.slotBoxes[i][0], &g_saveSlotSelectLayout.slotBoxes[i][1],
                        lbl_8029EB00, 0, state->cursor == i, &g_saveDataBuffer.slots[i]);
    }

    BindTextTexture(state->textures[0].boundIndex);
    ClearVtxDesc(0);
    SetVtxAttr(0, 9, 1, 1, 3, 0);
    SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
    FlushChannelState();

    DrawQuad(&g_saveSlotSelectLayout.decor[11], 0x708);
    DrawQuad(&g_saveSlotSelectLayout.decor[10], 0x4B0);
    DrawQuad(&g_saveSlotSelectLayout.decor[3], 0x708);
    DrawQuad(&g_saveSlotSelectLayout.decor[2], 0x4B0);
    DrawQuad(&g_saveSlotSelectLayout.decor[7], 0x708);
    DrawQuad(&g_saveSlotSelectLayout.decor[6], 0x4B0);
    DrawQuad(&g_saveSlotSelectLayout.decor[17], 0x708);
    DrawQuad(&g_saveSlotSelectLayout.decor[16], 0x4B0);
    if (state->deleteMode == 0) {
        DrawQuad(&g_saveSlotSelectLayout.decor[0], 0x4B0);
        DrawQuad(&g_saveSlotSelectLayout.decor[5], 0x708);
        DrawQuad(&g_saveSlotSelectLayout.decor[4], 0x4B0);
    } else {
        DrawQuad(&g_saveSlotSelectLayout.decor[1], 0x44C);
        DrawQuad(&g_saveSlotSelectLayout.decor[15], 0x708);
        DrawQuad(&g_saveSlotSelectLayout.decor[14], 0x4B0);
    }
    FlushChannelState();

    if (g_saveDataBuffer.slots[state->cursor].kdMagic == 0x4B44) {
        SaveSlotData *slot = &g_saveDataBuffer.slots[state->cursor];
        s32 shown = 0;

        for (i = 0; i < 18; i++) {
            if (i > 2 && slot->rivalWins[i] != 0) {
                DrawQuadOffsetXY(&g_saveSlotSelectLayout.badgeIcons[i], 0x3E8, ((shown << 5) & 0xE0) + 0x3E,
                                 ((shown >> 3) << 5) + 0x173);
                shown++;
            }
        }
    }

    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0);
}

/* The texture cache slot of `font`'s text texture. */
static inline DrawItemList *GetFontTextureSlot(FontAtlasContext *font) {
    return GetTextureCacheSlot(g_renderState.texBindingCache, font->textureId);
}

/* Scales `rect` about `pivot` by `k`. */
static inline void ScaleFloatUvRect(FloatUvRect *rect, f32 *pivot, f32 k) {
    ScalePointAboutPivot(&rect->x0, pivot, k);
    ScalePointAboutPivot(&rect->x1, pivot, k);
}

/* Copies `src` to `dst`, moved by (`x`, `y`). */
static inline void PlaceFloatUvRect(FloatUvRect *dst, FloatUvRect *src, f32 x, f32 y) {
    *dst = *src;
    dst->x0 += x;
    dst->x1 += x;
    dst->y0 += y;
    dst->y1 += y;
}

/**
 * @note Address: 0x8009AFFC
 * @note Size: 0x510
 *
 * Draws one save slot: the shared slot backdrop and `plate`, both placed
 * relative to `frame`, and `frame` itself. The selected slot draws at full
 * size and colour; the others shrink about the frame's centre and are
 * tinted. An occupied slot then shows its localized "Play Time" label
 * with an H:MM readout and its "Money" label with the amount; an empty one
 * shows the localized "NEW" label. `unused0` is never read.
 *
 * NonMatching: register numbering and scheduling only (the pivot's float
 * registers, and the order of two loads before the DrawText calls).
 */
static void DrawSaveSlotBox(FloatUvRect *frame, FloatUvRect *plate, f32 depth, s32 unused0, BOOL isSelected,
                            SaveSlotData *slot) {
    char buf[40];
    FloatUvRect backdrop;
    FloatUvRect scaled;
    FloatUvRect placed;
    f32 pivot[2];
    f32 scale;
    u32 tint;

    pivot[0] = (frame->x0 + frame->x1) * lbl_8029EB04;
    pivot[1] = (frame->y0 + frame->y1) * lbl_8029EB04;
    scale = lbl_8029EAF0;
    if (!isSelected) {
        scale = lbl_8029EB08;
        tint = 0xE6E6FFFF;
    } else {
        tint = 0xFFFFFFFF;
    }

    BindTextTexture(g_saveSlotSelectState->textures[0].boundIndex);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    SetVtxAttr(0, 9, 1, 1, 4, 0);
    SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
    SetVtxAttr(0, 0xB, 1, 1, 5, 0);
    FlushChannelState();

    PlaceFloatUvRect(&backdrop, &g_saveSlotSelectLayout.slotBackdrop, frame->x0, frame->y0);
    if (lbl_8029EAF0 != scale) {
        ScaleFloatUvRect(&backdrop, pivot, scale);
    }
    DrawColoredFloatUvRectQuad(&backdrop, tint, lbl_8029EAF0 + depth);

    if (lbl_8029EAF0 == scale) {
        DrawColoredFloatUvRectQuad(frame, tint, depth);
    } else {
        scaled = *frame;
        ScaleFloatUvRect(&scaled, pivot, scale);
        DrawColoredFloatUvRectQuad(&scaled, tint, depth);
    }

    PlaceFloatUvRect(&placed, plate, frame->x0, frame->y0);
    if (lbl_8029EAF0 != scale) {
        ScaleFloatUvRect(&placed, pivot, scale);
    }
    DrawColoredFloatUvRectQuad(&placed, tint, depth);

    {
        FontAtlasContext *font = g_activeFontAtlas;
        s32 language = g_gameSettings.language;
        f32 labelY;

        GetFontTextureSlot(font)->defaultChanColor.packed = 0xFFFFFFFF;
        SetVtxAttr(0, 9, 1, 1, 4, 0);
        SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
        SetVtxAttr(0, 0xB, 1, 0, 1, 0);
        BindTextTexture(font->textureId);
        SetChannelParams(0, 9, 0, 1);
        SetChannelParams(2, 9, 0, 1);

        if (slot->kdMagic == 0x4B44) {
            u32 minutes = slot->playSeconds / 60;

            labelY = lbl_8029EB0C + frame->y0;
            DrawText(lbl_8016A058[language * 2], 0x7DFFFF, scale, pivot[0], labelY);
            sprintf(buf, lbl_8014C880, minutes / 60, minutes % 60);
            DrawText(buf, 0x7DFFFF, scale, pivot[0], lbl_8029EB10 + labelY);

            labelY = lbl_8029EB14 + frame->y0;
            DrawText(lbl_8016A058[language * 2 + 1], 0x7DFFFF, scale, pivot[0], labelY);
            sprintf(buf, lbl_8029EB18, slot->money);
            DrawText(buf, 0x7DFFFF, scale, pivot[0], lbl_8029EB10 + labelY);
        } else {
            DrawText(lbl_8016A088[language], 0x7DFFFF, scale, pivot[0], lbl_8029EB0C + frame->y0);
        }
    }
}
