#include <dolphin/types.h>
#include "game/Message.h"
#include "game/DrawEngineFlush.h"
#include "game/MessageChannelParams.h"
#include "game/TevStageSetters.h"
#include "game/RenderPipelineState.h"
#include "game/game.h"
#include "game/DrawWidgetGlyphGrid.h"
#include "game/DrawWidgetGlyphQuad.h"
#include "game/MulVec4InPlace.h"
#include <dolphin/gx.h>
#include "game/DrawWidgetBoxMesh.h"
#include "game/SharedConstants.h"
#include <string.h>
#include <stddef.h>
#include "m2c_macros.h"
#include <stdio.h>
#include "game/PlayUISound.h"
#include "game/ResolveRelOffsetEntry.h"
#include "game/Scene.h"
#include "game/GetGlyphTableEntry.h"
#include "game/GameHeap.h"
#include <game/GameHeap.h>
#include "game/WidgetRecord.h"
#include "game/AllocWidgetRecord.h"
#include "game/ResetResourceSlotToUnloaded.h"
#include <dolphin/mtx.h>
#include "game/GameState.h"
#include "game/Mtx44Identity.h"
#include "game/SetChannelMtx.h"
#include "game/MtxRowConcat.h"
#include "game/TextureCacheEntry.h"
#include "game/DrawActiveWidgetRecords.h"
#include "game/AlignedMtx44.h"
#include "game/UpdateActiveWidgetRecords.h"
#include "game/AdvanceMessageTypewriter.h"
#include "game/HistoryRingBuffer.h"
#include "game/FreeRecordHeapBuffers.h"
#include "game/ToggleRecordFlagAndTeardown.h"
#include "game/StrokePlayHud.h"
#include "game/SetSlotOption.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/ResetResourceRecordManager.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern f32 lbl_8029BFFC[2];           /* {1/255, 1/255}: GQR2 u8 dequantize scale */
extern f32 g_colorQuantizeScale255[2]; /* {255, 255}: GQR2 u8 quantize scale */

/**
 * @note Address: 0x800B9C2C
 * @note Size: 0x37C
 * @note Match: 99.60% (fuzzy)
 *
 * Draws `record`'s glyph grid with font `atlas` (slot 0 of
 * g_widgetGlyphDrawFns; `drawFns` is unused).
 * The text color is `color`, multiplied by `tint` when flags bit 0x80 is
 * set, and is fed to TEV_COLOR2. Glyphs start at (textOffsetX,
 * textOffsetY) and step by the previous glyph's advance (an empty cell
 * reuses the last one seen, measureCellWidth before the first) and by
 * measureCellHeight per row. With flags bit 0x1 each glyph first gets a
 * `shadowColor` copy one pixel down and right.
 *
 * NonMatching: the scratch registers of the glyph's advance/u/v
 * computation differ (r0/r3/r4 assignment).
 */
void DrawWidgetGlyphGrid(WidgetRecord *record, FontAtlasContext *atlas, void *drawFns) {
    GlyphQuadCursor cursor;
    GlyphTableEntry **glyphs = record->glyphs;
    s32 col;
    s32 row;
    u32 color;

    if (record->flags & 0x80) {
        f32 rgba[4];
        u32 packedColor = record->color;
        u32 blendedColor;

        {
            register f32 scale, ba, rg;
            register void *pIn = &packedColor;
            register f32 *pOut = rgba;
            register f32 *pConst;
#ifdef __MWERKS__ // clang-format off
            ASM {
                psq_l  rg, 0(pIn), 0, 2
                psq_l  ba, 2(pIn), 0, 2
                la     pConst, lbl_8029BFFC(r0)
                psq_l  scale, 0(pConst), 0, 0
                ps_mul rg, rg, scale
                ps_mul ba, ba, scale
                psq_st rg, 0(pOut), 0, 0
                psq_st ba, 8(pOut), 0, 0
            }
#endif // clang-format on
        }

        MulVec4InPlace(rgba, record->tint);

        {
            register f32 scale, ba, rg;
            register f32 *pIn = rgba;
            register f32 *pConst = g_colorQuantizeScale255;
            register void *pOut = &blendedColor;
#ifdef __MWERKS__ // clang-format off
            ASM {
                psq_l  rg, 0(pIn), 0, 0
                psq_l  scale, 0(pConst), 0, 0
                psq_l  ba, 8(pIn), 0, 0
                ps_mul rg, rg, scale
                ps_mul ba, ba, scale
                psq_st rg, 0(pOut), 0, 2
                psq_st ba, 2(pOut), 0, 2
            }
#endif // clang-format on
        }
        color = blendedColor;
    } else {
        color = record->color;
    }

    cursor.color = color;
    BindTextTexture(atlas->textureId);
    SetChannelParams(0, 8, 1);
    SetChannelParams(2, 8, 1);
    SetTevOrderChannel(0, 4);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 4);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 3);
    SetSlotOption(1, SLOT_OPTION_REMAP_ALPHA_APREV, 1);
    SetSlotOption(2, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(2, SLOT_OPTION_ALPHA_PRESET, 1);
    SetRenderOption(RENDER_OPTION_TEV_COLOR2, cursor.color);
    SetTevColorIn(1, 0xF, 0, 6, 0xF);
    ClearVtxDesc(0);
    SetVtxAttr(0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    SetVtxAttr(0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    FlushChannelState();

    cursor.y = record->textOffsetY;
    cursor.z = record->z;
    cursor.advance = record->measureCellWidth;
    cursor.rowStep = record->measureCellHeight;
    for (row = 0; row < record->rows; row++) {
        cursor.x = record->textOffsetX;
        for (col = 0; col < record->cols; col++) {
            GlyphTableEntry *glyph = *glyphs++;

            if (glyph != NULL) {
                f32 advance = glyph->advance;
                s16 u;
                s16 v;

                v = glyph->v * atlas->atlasCellHeight;
                u = glyph->u * atlas->atlasCellWidth;
                cursor.color = color;
                cursor.advance = advance;
                if (record->flags & 1) {
                    cursor.color = record->shadowColor;
                    cursor.x += 1.0f;
                    cursor.y += 1.0f;
                    DrawWidgetGlyphQuad(atlas, &cursor, u, v);
                    cursor.color = color;
                    cursor.x -= 1.0f;
                    cursor.y -= 1.0f;
                }
                DrawWidgetGlyphQuad(atlas, &cursor, u, v);
            }
            cursor.x += cursor.advance;
        }
        cursor.y += cursor.rowStep;
    }

    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
}

/**
 * @note Address: 0x800B9FA8
 * @note Size: 0x1BC
 * @note Match: 100% (fuzzy)
 *
 * Emits one glyph quad of DrawWidgetGlyphGrid's grid (twice per cell
 * with the shadow). `duU`, the glyph's texture-space
 * width, is `(s16) (cursor->advance * atlasCellWidth)`; one GX_QUADS quad
 * is then streamed TL/TR/BR/BL with POS3f32 + COLOR4u8 + TEXCOORD2s16 per
 * vertex, re-reading `cursor->color`'s bytes at every GXColor4u8:
 *   - TL: pos=(x,         y,         z), uv=(u,       v)
 *   - TR: pos=(x+advance, y,         z), uv=(u+duU,   v)
 *   - BR: pos=(x+advance, y+rowStep, z), uv=(u+duU,   v+atlas->unk2A)
 *   - BL: pos=(x,         y+rowStep, z), uv=(u,       v+atlas->unk2A)
 * Same shape as game/DrawTextGlyphs.c's DrawGlyphQuadsForAtlas, which
 * reads the same atlas values from a precomputed DrawGlyphParams.
 */
void DrawWidgetGlyphQuad(FontAtlasContext *atlas, GlyphQuadCursor *cursor, s16 u, s16 v) {
    u8 *colorBytes = (u8 *) &cursor->color;
    s16 duU = (s16) (cursor->advance * (f32) atlas->atlasCellWidth);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);

    GXPosition3f32(cursor->x, cursor->y, cursor->z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16(u, v);

    GXPosition3f32(cursor->x + cursor->advance, cursor->y, cursor->z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16((s16) (u + duU), v);

    GXPosition3f32(cursor->x + cursor->advance, cursor->y + cursor->rowStep, cursor->z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16((s16) (u + duU), (s16) (v + atlas->unk2A));

    GXPosition3f32(cursor->x, cursor->y + cursor->rowStep, cursor->z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16(u, (s16) (v + atlas->unk2A));
    GXEnd();
}

/* One `width` x (y1 - y0) quad of the box mesh at `x`, textured from
 * `tile` (`du` x `dv` texels). */
static inline void DrawBoxMeshQuad(f32 x, f32 y0, f32 y1, f32 z, f32 width, const BoxMeshTileUV *tile, s16 du,
                                   s16 dv) {
    s16 v = tile->v;
    s16 u = tile->u;
    f32 x1 = width + x;

    GXPosition3f32(x, y0, z);
    GXTexCoord2s16(u, v);
    GXPosition3f32(x1, y0, z);
    GXTexCoord2s16(u + du, v);
    GXPosition3f32(x1, y1, z);
    GXTexCoord2s16(u + du, v + dv);
    GXPosition3f32(x, y1, z);
    GXTexCoord2s16(u, v + dv);
}

/* One row band of the box mesh: 32-pixel columns, the last one 16 wide
 * when `cols` is odd, using `tile`'s left cell for the first column, its
 * right cell for the last and its middle cell in between. Leaves `tile`
 * past the cells it used. */
#define DRAW_BOX_MESH_ROW(tile, cols, y0, y1, z, dv)                             \
    do {                                                                         \
        f32 x = 0.0f;                                                            \
        s32 col;                                                                 \
                                                                                 \
        for (col = 0; col < (cols); col += 2) {                                  \
            if ((cols) - col == 3) {                                             \
                DrawBoxMeshQuad(x, (y0), (y1), (z), 16.0f, (tile), 0x400, (dv)); \
                x += 16.0f;                                                      \
            } else {                                                             \
                DrawBoxMeshQuad(x, (y0), (y1), (z), 32.0f, (tile), 0x800, (dv)); \
                x += 32.0f;                                                      \
            }                                                                    \
            if (col == 0 || (cols) - col == 4 || (cols) - col == 3) {            \
                (tile)++;                                                        \
            }                                                                    \
        }                                                                        \
    } while (0)

/**
 * @note Address: 0x800BA164
 * @note Size: 0x604
 * @note Match: 97.55% (fuzzy)
 *
 * Draws `record`'s box background as a 9-slice mesh of 32x32 quads
 * covering boxWidth x boxHeight (rounded up to 16-pixel cells, so an odd
 * last column or row is a 16-pixel half quad), at depth `z + 0.1`: a top
 * row band, middle bands, an optional half-height middle band and a
 * bottom band. Called by DrawActiveWidgetRecords with the box texture
 * bound.
 *
 * NonMatching: float register assignment differs (retail keeps y in f0,
 * x in f5 and z in f6).
 */
void DrawWidgetBoxMesh(WidgetRecord *record) {
    s32 cols = (record->boxWidth + 15) / 16;
    s32 rows = (record->boxHeight + 15) / 16;
    const BoxMeshTileUV *tile;
    const BoxMeshTileUV *rowTile;
    f32 z;
    f32 y;
    s32 row;

    ClearVtxDesc(0);
    SetVtxAttr(0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();

    GXBegin(GX_QUADS, GX_VTXFMT0, ((rows + 1) / 2) * ((cols + 1) / 2) * 4);

    y = 0.0f;
    tile = g_widgetBoxMeshTiles;
    z = 0.1f + record->z;
    DRAW_BOX_MESH_ROW(tile, cols, y, y + 32.0f, z, 0x1000);
    y += 32.0f;

    for (row = 2; row < rows - 3; row += 2) {
        rowTile = tile + 1;
        DRAW_BOX_MESH_ROW(rowTile, cols, y, 32.0f + y, z, 0x1000);
        y += 32.0f;
    }

    if (row == rows - 3) {
        rowTile = tile + 1;
        DRAW_BOX_MESH_ROW(rowTile, cols, y, 16.0f + y, z, 0x800);
        y += 16.0f;
    }

    tile += 4;
    DRAW_BOX_MESH_ROW(tile, cols, y, 32.0f + y, z, 0x1000);
    GXEnd();
}

/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */

/* INVESTIGATED, not graduated (2026-09 sweep-depth pass): 11 bl callers
 * (0x80045828/0x80082954/0x8008495c/0x8009b664/0x8009b95c/0x8009bcd4/
 * 0x8009bf98/0x8009c1d8/0x8009c42c/0x8009d4f0/0x8009f438), all still
 * undecompiled, no independently-landed context to borrow. Likely a
 * SIBLING of game/DrawableQuadSetters.c's own cluster (see that file's
 * comment for the full writeup, now graduated - a callback-driven
 * drawable quad object whose draw callback binds a texture via
 * game/MessageTextureCache.c's real BindTextTexture and draws it with
 * DrawQuad): this function zeroes a pixel-sized buffer at +0x24 (memset,
 * size = +0x10 * +0x11 * 4 - i.e. "cell width" * "cell height" * 4
 * bytes/pixel, the same +0x10/+0x11 fields DrawableQuadSetters.c's own
 * fn_800BAF34 uses to compute an aligned row stride) and touches the
 * SAME +0x20 flags halfword that cluster's fn_8006F690 caller also sets
 * a bit in (clears bit 0x200 here vs sets bit 0x400 there - different
 * bits, same field, consistent with 2 different init/reset paths for the
 * same struct type rather than 2 different structs). +0x24 is confirmed
 * to be a POINTER (memset's own target, not inline storage) to a
 * separately-allocated CPU-side pixel buffer sized in whole 4-byte
 * (RGBA8-shaped) pixels - consistent with a small dynamically-rendered
 * texture (e.g. a glyph/text cache tile) rather than a generic geometry
 * buffer, reinforcing DrawableQuadSetters.c's "message/text-cache
 * texture" reading over an earlier, weaker "render-target" guess.
 * Checked against game/GetTextureCacheSlot.h's own message-tex-cache
 * slot layout (base+index*0x24+0x14, a tight 0x24-byte stride) - NOT the
 * same struct, since this function's own field 0x82 access requires a
 * struct considerably larger than 0x24 bytes; a distinct, larger
 * "drawable tile" struct that happens to serve a similar purpose.
 * Not confirmed as literally the same struct/caller chain as
 * DrawableQuadSetters.c's cluster though - fn_800BA768's own 11 callers
 * are a disjoint set from fn_8006F690, and none are decompiled yet. */
void fn_800BA768(void *arg0) {
    memset((void *) M2C_FIELD(arg0, s32 *, 0x24), 0, M2C_FIELD(arg0, u8 *, 0x10) * M2C_FIELD(arg0, u8 *, 0x11) * 4);

    M2C_FIELD(arg0, u8 *, 0x12) = (u8) M2C_FIELD(arg0, u8 *, 0x14);

    M2C_FIELD(arg0, s16 *, 0x82) = (s16) (M2C_FIELD(arg0, u8 *, 0x14) * M2C_FIELD(arg0, s16 *, 0x18));

    M2C_FIELD(arg0, s8 *, 0x13) = 0;

    M2C_FIELD(arg0, u16 *, 0x20) = (u16) (M2C_FIELD(arg0, u16 *, 0x20) & 0xFFFFFDFF);

    M2C_FIELD(arg0, s32 *, 0x34) = 0;

    M2C_FIELD(arg0, s32 *, 0x30) = 0;

    M2C_FIELD(arg0, s16 *, 0x2E) = 0;

    M2C_FIELD(arg0, s16 *, 0x2C) = 0;

}

/* Auto-integrated by tools/m2c_sweep.py: byte-exact match confirmed by
 * objdiff against the retail DOL. Real name/struct layout unconfirmed -
 * treat "fn_"/arg0 as placeholders, not verified beyond the offsets this
 * function itself touches. */
void fn_800BA7E8(void *arg0, u32 arg1, s32 arg2) {
    *(s32 *) ((u8 *) arg0 + 0x28) = arg2;
    if (*(u32 *) ((u8 *) arg0 + 0x30) != 0) {
        *(u32 *) ((u8 *) arg0 + 0x34) = arg1;
        *(s16 *) ((u8 *) arg0 + 0x2E) = 0;
    } else {
        *(u32 *) ((u8 *) arg0 + 0x30) = arg1;
        *(s16 *) ((u8 *) arg0 + 0x2C) = 0;
    }
}

/**
 * @note Address: 0x800BA818
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Writes `value` into whichever of 2 slots (+0x30/+0x34, both u32) is still
 * "empty" (0), and zeroes that slot's own s16 companion field (+0x2C/+0x2E
 * respectively) - a simple "first empty of 2" pending-value store. 19 direct
 * `bl` callers scattered across a wide address range (0x800452C8 onward) - a
 * generic, widely-used utility, not tied to any one subsystem.
 */
void StoreDualSlotValue(void *ctx, u32 value) {
    u32 *slot = (u32 *) ctx;

    if (slot[0xC] != 0) {
        slot[0xD] = value;
        *(s16 *) ((u8 *) ctx + 0x2E) = 0;
        return;
    }
    slot[0xC] = value;
    *(s16 *) ((u8 *) ctx + 0x2C) = 0;
}

/* Starts a new line of `record`'s glyph grid at its indent column,
 * scrolling the grid up a row once the cursor runs off the bottom. */
static inline void StartNewTextLine(WidgetRecord *record) {
    u8 row;

    record->col = record->indentCol;
    record->lineWidth = record->indentCol * record->measureCellWidth;
    row = record->row + 1;
    record->row = row;
    if (row >= record->rows) {
        record->row = record->rows - 1;
        memcpy(record->glyphs, record->glyphs + record->cols, record->cols * (record->rows - 1) * 4);
        memset(record->glyphs + (record->rows - 1) * record->cols, 0, record->cols * 4);
    }
    record->flags &= ~0x200;
}

/* Continues reading `savedText` once the substituted `text` ends. */
static inline BOOL ResumeSavedText(WidgetRecord *record) {
    if (record->savedText != NULL) {
        record->text = record->savedText;
        record->textPos = record->savedTextPos;
        record->savedText = NULL;
        return TRUE;
    }
    return FALSE;
}

/* Reads `str` next, resuming the current text after it. */
static inline void InsertText(WidgetRecord *record, char *str) {
    record->savedTextPos = record->textPos;
    record->savedText = record->text;
    record->textPos = 0;
    record->text = str;
}

/* Control code 0x0F and its sub-code: 0 n stores n in typewriterDelay
 * (which the ending step then reloads from charDelay), 1 waits for
 * `skipWaits`, 2 clears the glyph grid and 3 skips two bytes. Returns
 * TRUE to keep revealing this step, FALSE to end it. */
static inline BOOL RunTextCommand(WidgetRecord *record, u32 skipWaits) {
    switch ((s8) record->text[record->textPos++]) {
    case 0:
        record->typewriterDelay = (s8) record->text[record->textPos++];
        break;
    case 1:
        if (skipWaits != 0) {
            return TRUE;
        }
        record->textPos -= 2;
        break;
    case 2:
        memset(record->glyphs, 0, record->cols * record->rows * 4);
        record->col = record->indentCol;
        record->lineWidth = record->indentCol * record->measureCellWidth;
        record->row = 0;
        record->flags &= ~0x200;
        break;
    case 3:
        record->textPos += 2;
        break;
    }
    return FALSE;
}

/* A %-code after '%': substitutes the next format argument. Returns FALSE
 * for an unknown code. */
static inline BOOL InsertFormatArg(WidgetRecord *record) {
    switch ((s8) record->text[record->textPos++]) {
    case 'd':
        sprintf(record->formatBuf, "%d", record->formatArgs++->i);
        InsertText(record, record->formatBuf);
        return TRUE;
    case 'u':
        sprintf(record->formatBuf, "%u", record->formatArgs++->u);
        InsertText(record, record->formatBuf);
        return TRUE;
    case 'c':
        sprintf(record->formatBuf, "%c", record->formatArgs++->i);
        InsertText(record, record->formatBuf);
        return TRUE;
    case 'f': {
        f32 value = record->formatArgs->f;

        record->formatArgs++;
        sprintf(record->formatBuf, "%.3f", value);
        InsertText(record, record->formatBuf);
        return TRUE;
    }
    case 's':
        InsertText(record, ResolveRelOffsetEntry(g_scene->eventRecords, record->formatArgs++->i));
        return TRUE;
    case 'S':
        InsertText(record, record->formatArgs++->str);
        return TRUE;
    }
    return FALSE;
}

/**
 * @note Address: 0x800BA844
 * @note Size: 0x61C
 * @note Match: 100% (fuzzy)
 *
 * One typewriter step for `record`: reveals up to `charsPerTick`
 * characters of `text` into the glyph grid (UpdateActiveWidgetRecords
 * calls it once `typewriterDelay` runs out). `flags & 0xF70` skips the
 * waits at the end of the text and at control code 0x0F 0x01,
 * `flags & 0x340` passes the 0x0B page-break wait, and `flags & 0x240`
 * (or record flags 0x402) reveals the rest without pacing. `dt` is
 * unused.
 *
 * Text bytes:
 *   - 0x00: end of the text - resumes `savedText` if there is one;
 *     otherwise waits (flags 0x4000) until skipped, then clears `text`;
 *   - 0x0B: waits (flags 0x4000) for the page-break input;
 *   - 0x0D: forces a line break after the next glyph;
 *   - 0x0E: toggles `indentCol` between 0 and the cursor column;
 *   - 0x0F: RunTextCommand;
 *   - '%': InsertFormatArg ("%%" is a literal '%');
 *   - anything else is drawn as a glyph, wrapping at the grid width.
 * Every step that doesn't end waiting reloads `typewriterDelay` from
 * `charDelay`.
 */
void AdvanceMessageTypewriter(WidgetRecord *record, s32 flags, f32 dt) {
    u32 pageBreakInput;
    u32 holdInput;
    u32 revealAll;
    u32 skipWaits;
    s32 count;
    s32 c;
    FontAtlasContext *atlas;

    atlas = SetFontAtlas(record->fontId);
    pageBreakInput = flags & 0x340;
    skipWaits = flags & 0xF70;
    revealAll = flags & 0x240;
    holdInput = flags & 0x200;

    for (count = 0; count < record->charsPerTick; count++) {
        c = (u8) record->text[record->textPos++];

        switch (c) {
        case 0:
            if (ResumeSavedText(record)) {
                continue;
            }
            if (!(record->flags & 0x8000)) {
                if (skipWaits == 0) {
                    record->flags |= 0x4000;
                    record->textPos--;
                    return;
                }
                record->flags &= ~0x4000;
                if (record->col > record->indentCol) {
                    record->flags |= 0x200;
                }
                PlayUISound(0x181);
            }
            record->flags &= ~0x2;
            record->text = NULL;
            return;
        case 0xB:
            record->flags &= ~0x2;
            if (pageBreakInput == 0) {
                record->flags |= 0x4000;
                record->textPos--;
                return;
            }
            record->flags &= ~0x4000;
            if (holdInput != 0) {
                record->flags |= 0x2;
            }
            if (record->col > record->indentCol) {
                record->flags |= 0x200;
            }
            continue;
        case 0xD:
            record->flags |= 0x200;
            break;
        case 0xE:
            if (record->indentCol != 0) {
                record->indentCol = 0;
            } else {
                record->indentCol = record->col;
            }
            continue;
        case 0xF:
            if (RunTextCommand(record, skipWaits)) {
                continue;
            }
            goto done;
        case '%':
            if (record->text[record->textPos] != '%') {
                if (InsertFormatArg(record)) {
                    continue;
                }
                record->textPos--;
            } else {
                record->textPos++;
            }
            break;
        }

        {
            GlyphTableEntry *glyph = GetGlyphTableEntry(atlas, c);

            if (glyph != NULL) {
                GlyphTableEntry **glyphs = record->glyphs;
                u8 col = record->col++;

                glyphs[record->row * record->cols + col] = glyph;
                record->lineWidth += glyph->advance;
            }
        }

        if ((record->flags & 0x200) || record->lineWidth >= record->cols * record->measureCellWidth) {
            StartNewTextLine(record);
            if (!(record->flags & 0x402)) {
                goto done;
            }
        }
        if ((record->flags & 0x402) || revealAll != 0) {
            count = 0;
        }
    }

done:
    record->typewriterDelay = record->charDelay;
}

/**
 * @note Address: 0x800BAE60
 * @note Size: 0xBC
 * @note Match: 100% (fuzzy)
 *
 * Moves `record`'s typewriter cursor to the start of a new line (see
 * StartNewTextLine).
 */
void NewWidgetTextLine(WidgetRecord *record) {
    StartNewTextLine(record);
}

/**
 * @note Address: 0x800BAF1C (4 functions, through 0x800BAFC4)
 * @note Match: 100% (fuzzy)
 *
 * Graduated out of game/sweep/sweep_800BAF1C.c and game/sweep/
 * sweep_800BAF78.c: these 4 setters build up a small callback-driven
 * drawable object ("newObj" below - real struct/type name unconfirmed).
 * Confirmed via full disasm of this cluster's sole traced caller,
 * still-undecompiled fn_8006F690 (0x8006F690, size 0xDC):
 *
 *   fn_8006F690(a,b,c,d):
 *     conditionally releases (fn_800bb074), then always reallocates
 *     (fn_800bb0f4(a,b,c,d)) a "newObj" pointer cached at a persistent
 *     manager singleton's own +0xC field (the manager itself lives at
 *     -0x7b68(r13), a fixed global slot);
 *     newObj->flags(+0x20) |= 0x400;
 *     fn_800BAF1C(newObj, K, K)     // K = one shared f32 sdata2 constant
 *                                   // for BOTH farg0/farg1 - looks like a
 *                                   // default uniform scale of 1.0
 *     fn_800BAF78(newObj, fn_8006F5A4, 0x10, 0)
 *     newObj->0x38 = 0x80FF; newObj->4/6 = 192/80 (both literal, already
 *     16-aligned pixel dimensions); newObj->0x1C/0x1D = 0/0xA (literal,
 *     matches fn_800BAF28's own [0]/[1] shape but inlined here instead of
 *     called through it).
 *
 * fn_800BAF78's arg1 here is fn_8006F5A4 itself - a REAL, still-
 * undecompiled function (0x8006F5A4/0xAC bytes) - stored verbatim into
 * newObj+0x74 and later invoked as a draw callback. Disasm of fn_8006F5A4
 * traces a complete, real draw sequence that pins down what this object
 * actually is: it loads the persistent manager's own +0x88 field as a
 * texture id and calls `BindTextTexture(texId)` (game/
 * MessageTextureCache.c - the project's own real, already-landed message/
 * glyph-texture binder), sets `SetRenderOption(RENDER_OPTION_..=0x18,
 * 1)`, resets tev stage 0 (`ClearVtxDesc(0)`), configures 2 tev
 * stages (`SetVtxAttr(0,9,1,1,3,0)` /
 * `SetVtxAttr(0,0xd,1,1,3,0xe)`), calls
 * `FlushChannelState()`, then `DrawQuad(&literalTexturedRect, 1)`
 * (game/DrawQuad.h's real 2-arg (TexturedRect*, s16 depth) signature,
 * matched exactly by the call's own register setup) against a hardcoded
 * literal rect at 0x8017C4D8. In short: this specific caller configures
 * newObj as a small on-screen textured quad that draws whatever texture
 * id the manager singleton currently has cached - i.e. a generic
 * "drawable panel/quad with a callback" object being set up here to draw
 * a message/text-cache texture (192x80 px), not a render-target/pixel-
 * buffer allocator as an earlier pass's weaker hypothesis suggested.
 *
 * newObj+0x74 is confirmed to be a CALLBACK function pointer here (a real
 * function's address stored and later called through), not a sub-object
 * pointer - a genuine case of this project's generic "+0x74" offset
 * meaning something different on this struct than the task/channel
 * pointer role it plays on many other structs in this codebase.
 *
 * fn_800BAF34's own +0x10/+0x11 ("cell width/height" multiplier bytes)
 * and the aligned stride it computes into +4/+6 are shared with game/
 * sweep/sweep_800BA768.c's fn_800BA768 (same 2 offsets, same roles) -
 * see that file's own comment; fn_800BA768's callers are a disjoint set
 * from fn_8006F690's, so it's not confirmed to be literally the same
 * struct, just very likely a sibling/cousin type using the same layout
 * convention.
 */
void fn_800BAF1C(f32 *arg0, f32 farg0, f32 farg1) {
    arg0[2] = farg0;

    arg0[3] = farg1;
}

void fn_800BAF28(s16 *arg0, s16 arg1, s16 arg2) {
    arg0[0] = arg1;

    arg0[1] = arg2;
}

void fn_800BAF34(void *arg0, s16 arg1, s16 arg2) {
    M2C_FIELD(arg0, s16 *, 0x18) = arg1;

    M2C_FIELD(arg0, s16 *, 0x1A) = arg2;

    M2C_FIELD(arg0, s16 *, 4) = (s16) ((((M2C_FIELD(arg0, u8 *, 0x10) * M2C_FIELD(arg0, s16 *, 0x18)) + 0xF) & 0xFFFFFFF0) + 0x20);

    M2C_FIELD(arg0, s16 *, 6) = (s16) ((((M2C_FIELD(arg0, u8 *, 0x11) * M2C_FIELD(arg0, s16 *, 0x1A)) + 0xF) & 0xFFFFFFF0) + 0x20);
}

void fn_800BAF78(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    *(s32 *) ((u8 *) arg0 + 0x74) = arg1;
    *(s32 *) ((u8 *) arg0 + 0x6C) = arg2;
    if (arg2 & 2) {
        *(s32 *) ((u8 *) arg0 + 0x70) = (s32) GameHeapAlloc(arg3);
    } else {
        *(s32 *) ((u8 *) arg0 + 0x70) = arg3;
    }
}


/* Frees `record`'s buffers and returns its slot to the manager. */
static inline void ReleaseWidgetRecord(WidgetRecord *record) {
    g_widgetRecordManager->activeMask &= ~(1 << record->slotIndex);
    if (record->glyphs != NULL) {
        GameHeapFree(record->glyphs);
        record->glyphs = NULL;
    }
    if (record->buffer2 != NULL) {
        if (record->flags2 & 1) {
            GameHeapFree(record->buffer2);
        }
        record->buffer2 = NULL;
    }
}

/**
 * @note Address: 0x800BAFC4
 * @note Size: 0xB0
 * @note Match: 100.00% (fuzzy)
 *
 * With flags bit 0x20 set, releases the record like
 * FreeRecordHeapBuffers. Otherwise starts its closing animation: sets
 * flags bit 0x1000, resets `phase` to 0 and `rate` to 2.0, and plays UI
 * sound 0x183.
 */
void ToggleRecordFlagAndTeardown(WidgetRecord *record) {
    u16 flags = record->flags;

    if (flags & 0x20) {
        ReleaseWidgetRecord(record);
    } else {
        record->flags = flags | 0x1000;
        record->phase = 0.0f;
        record->rate = 2.0f;
        PlayUISound(0x183);
    }
}

/**
 * @note Address: 0x800BB074
 * @note Size: 0x80
 * @note Match: 100.00% (fuzzy)
 *
 * Releases one record (ReleaseWidgetRecord).
 */
void FreeRecordHeapBuffers(WidgetRecord *record) {
    ReleaseWidgetRecord(record);
}

/* Local extern rather than game/GameHeap.h's own `u32`(=`unsigned long`)-
 * typed prototype - real disasm cross-check (decomp-permuter search)
 * confirms this call site needs the `unsigned int` parameter type to
 * reproduce retail's exact register allocation, an identical-width but
 * distinct-typedef tie-break (see kero_mwcc_typedef_register_alloc
 * memory). */


/**
 * @note Address: 0x800BB0F4
 * @note Size: 0x16C
 * @note Match: 97.36% (fuzzy)
 *
 * NonMatching, 8/92 insns: a pure register-renaming tiebreak around
 * `maskedCols`/`cols2`/`cellCount`/`bufSize` (retail keeps a different
 * subset live across the `GetFontAtlas`/`GameHeapAlloc` calls). Tried
 * moving the `y`-field store earlier (right after `x`, before the
 * `maskedCols`/`cols2` computations) - zero effect on the compiled
 * bytes either way, so not landed (kept the more readable field-order-
 * matching original). Not chased further.
 *
 * Allocates and initializes one "widget"/"record" from the shared
 * widget record manager `g_widgetRecordManager` - the real callee behind every
 * "AllocWidgetRecord-allocated UI widget" reference already documented
 * project-wide (game/CharacterSelectState.c, game/SaveSlotSelectState.c,
 * game/InitSaveScreenState.c, game/UpdateCourseSelectSelection.c,
 * game/UpdateAttractModeDialogPhase.c, game/fn_8006F690.c, and the 2
 * table-driven actor-event callers game/ActorEventHandlerCluster_80135220.c /
 * game/ActorEventLowOpCluster_80135394.c).
 *
 * Claims the first free record in the manager (NULL if all `count` are
 * in use), zeroes it and sets it up as a `cols` x `rows` glyph grid at
 * (`x`, `y`): box size rounded up to 16 pixels from font 0's cell size
 * plus a 0x20 border, a zeroed `cols*rows*8`-byte glyph-pointer buffer
 * (`glyphs`, filled by AdvanceMessageTypewriter), draw depth 1.0, reveal
 * rate 2.0 and default flags 0x2000. Callers overwrite several defaults
 * (e.g. game/CharacterSelectState.c sets textOffsetX/textOffsetY/flags/color).
 *
 * The `if (!maskedCols && !maskedCols) {}` below is a confirmed-necessary but
 * semantically-empty register-allocation perturbation - removing it regresses
 * the match; no real basis for it in retail's own source is claimed.
 */
WidgetRecord *AllocWidgetRecord(s32 x, s32 y, s32 cols, s32 rows) {
    WidgetRecordManager *mgr = g_widgetRecordManager;
    s32 count = mgr->count;
    s32 i;

    for (i = 0; i < count; i++) {
        if (!(mgr->activeMask & (1 << i))) {
            WidgetRecord *record = &mgr->records[i];
            FontAtlasContext *atlas;
            s32 cols2;
            s32 maskedCols;
            s32 cellCount;
            s32 bufSize;
            s32 tmp;

            mgr->activeMask |= (1 << i);
            memset(record, 0, sizeof(WidgetRecord));

            record->x = x;
            maskedCols = (cols & 0x7f) << 1;
            cols2 = cols << 1;
            record->y = y;
            record->cols = maskedCols;
            record->rows = rows;
            if (!maskedCols && !maskedCols) {
                /* empty - see file's own top comment */
            }
            record->fontId = 0;

            atlas = GetFontAtlas(0);
            cellCount = cols * rows;
            record->measureCellWidth = atlas->measureCellWidth;
            record->measureCellHeight = atlas->measureCellHeight;

            bufSize = cellCount << 3;

            tmp = (record->measureCellWidth * cols2 + 0xf) & ~0xf;
            tmp += 0x20;
            record->boxWidth = tmp;

            tmp = (rows * record->measureCellHeight + 0xf) & ~0xf;
            tmp += 0x20;
            record->boxHeight = tmp;

            record->pivotX = 0.0f;
            record->pivotY = 0.0f;
            record->textOffsetY = 0x10;
            record->textOffsetX = 0x10;
            record->slotIndex = i;
            record->z = 1.0f;

            record->glyphs = GameHeapAlloc(bufSize);
            memset(record->glyphs, 0, bufSize);

            record->cellCount = cellCount;
            record->flags = 0x2000;
            record->color = 0xFFFFFFFF;
            record->rate = 2.0f;
            record->charsPerTick = 2;

            return record;
        }
    }

    return NULL;
}

/**
 * @note Address: 0x800BB260
 * @note Size: 0xCC
 * @note Match: 100.00% (fuzzy)
 *
 * Releases every active widget record (as FreeRecordHeapBuffers does
 * for one) and unloads the manager's resource slot, keeping the manager
 * itself for the next state's AllocWidgetRecord calls. Called when
 * entering and leaving most game states.
 */
void FreeAllWidgetRecords(void) {
    WidgetRecordManager *mgr = g_widgetRecordManager;

    if (mgr != NULL) {
        s32 i = 0;

        while (mgr->activeMask != 0) {
            if (mgr->activeMask & (1 << i)) {
                ReleaseWidgetRecord(&mgr->records[i]);
            }
            i++;
        }

        ResetResourceSlotToUnloaded(mgr->resourceSlot);
    }
}


/* Scales `m` by `scale` in x and y about the point (x, y). */
static inline void ScaleMtxAboutPoint(Mtx44 m, f32 scale, f32 x, f32 y) {
    m[0][0] = m[1][1] = scale;
    m[3][0] = -x * m[0][0] + x;
    m[3][1] = -y * m[0][0] + y;
}

/* Draws one widget record (see DrawActiveWidgetRecords). */
static inline void DrawWidgetRecord(WidgetRecord *record, s32 texId) {
    AlignedMtx44 mtx;
    AlignedMtx44 translation;
    u16 recordFlags;

    if (record->glyphs == NULL) {
        return;
    }
    if (record->flags & 4) {
        return;
    }

    Mtx44Identity(mtx.m);
    recordFlags = record->flags;

    if (recordFlags & 0x3000) {
        f32 scale = record->phase;
        f32 pivotX = record->boxWidth * record->pivotX;
        f32 pivotY = record->boxHeight * record->pivotY;

        if (recordFlags & 0x1000) {
            scale = 1.0f - scale;
        }
        if (scale == 0.0f) {
            return;
        }
        ScaleMtxAboutPoint(mtx.m, scale, pivotX, pivotY);
    }

    Mtx44Identity(translation.m);
    translation.m[3][0] = record->x;
    translation.m[3][1] = record->y;
    translation.m[3][2] = record->z;
    fn_801402A8(mtx.m, mtx.m, translation.m);
    SetChannelMtx(0, mtx.m);

    if (record->flags2 & 0x10) {
        if (record->tickFn(record, 3, 0) != 0) {
            return;
        }
    }

    if (!(record->flags & 0x800)) {
        BindTextTexture(texId);
        DrawWidgetBoxMesh(record);
    }
    g_widgetGlyphDrawFns[(record->flags >> 3) & 3](record, SetFontAtlas(record->fontId), g_widgetGlyphDrawFns);
}

/**
 * @note Address: 0x800BB32C
 * @note Size: 0x268
 * @note Match: 98.70% (fuzzy)
 *
 * Draws every active widget record (DrawWidgetRecord); called once per frame after
 * UpdateActiveWidgetRecords by most state update functions. In Stroke
 * Play it calls DrawStrokePlayWidgetRecords instead. Kicks the manager's
 * resource slot load if it isn't loaded yet, then for each active record with a
 * glyph buffer and without flags bit 0x4:
 *   - while opening/closing (flags 0x2000/0x1000), scales it about
 *     (boxWidth * pivotX, boxHeight * pivotY) by `phase` (1 - phase when
 *     closing), skipping it at scale 0;
 *   - translates it to (x, y, z) and loads that as channel matrix 0;
 *   - with flags2 bit 0x10, lets `tickFn(record, 3, 0)` draw it instead
 *     (a nonzero return skips the default draw);
 *   - unless flags bit 0x800 is set, draws the 9-slice box
 *     (DrawWidgetBoxMesh) with the manager's texture;
 *   - draws the glyphs through g_widgetGlyphDrawFns[(flags >> 3) & 3] with font
 *     `fontId`.
 * Resets channel matrix 0 afterwards if any record was active.
 *
 * NonMatching: the glyph-draw call forms the table address after its
 * index rather than before.
 */
void DrawActiveWidgetRecords(void) {
    if (g_gameStateIndex == GAME_STATE_STROKE_PLAY) {
        DrawStrokePlayWidgetRecords();
        return;
    }

    if (g_widgetRecordManager != NULL) {
        WidgetRecordManager *mgr = g_widgetRecordManager;
        AlignedMtx44 identity;
        s32 i;
        s32 activeCount;
        s32 mask = mgr->activeMask;

        if (mgr->resourceSlot->handle == -1) {
            LoadTextureCacheEntry(mgr->resourceSlot, 1, 0x430);
        }

        for (i = 0, activeCount = 0; mask != 0; i++) {
            s32 bit = 1 << i;

            if (mask & bit) {
                mask &= ~bit;
                DrawWidgetRecord(&mgr->records[i], mgr->resourceSlot->boundIndex);
                activeCount++;
            }
        }

        if (activeCount > 0) {
            Mtx44Identity(identity.m);
            SetChannelMtx(0, identity.m);
        }
    }
}

/* Ticks one widget record (see UpdateActiveWidgetRecords). */
static inline void UpdateWidgetRecord(WidgetRecord *record, s32 flags, f32 dt, u32 revealAll) {
    u16 recordFlags;

    if (record->flags2 & 0x8) {
        if (record->tickFn(record, 2, *(u32 *) &dt) != 0) {
            return;
        }
    }

    if (record->glyphs == NULL) {
        return;
    }

    recordFlags = record->flags;

    if (recordFlags & 0x3000) {
        record->phase = 2.0f * (record->rate * dt) + record->phase;

        if (g_gameStateIndex == GAME_STATE_STROKE_PLAY) {
            record->phase = 1.0f;
        }

        if (record->phase >= 1.0f) {
            if (record->flags & 0x1000) {
                ReleaseWidgetRecord(record);
                return;
            }
            record->flags &= ~0x3000;
        }
        record->typewriterDelay = 0;
    } else if (record->typewriterDelay != 0) {
        if (--record->typewriterDelay < 0) {
            record->typewriterDelay = 0;
        }
    } else if (record->text != NULL || record->savedText != NULL) {
        if (!(recordFlags & 0x4000) && revealAll != 0) {
            record->flags |= 0x2;
        }
        AdvanceMessageTypewriter(record, flags, dt);
    }
}

/**
 * @note Address: 0x800BB594
 * @note Size: 0x1F4
 * @note Match: 99.08% (fuzzy)
 *
 * Ticks every active widget record by `dt`:
 *   - with flags2 bit 0x8, `tickFn(record, 2, dt bits)` may take over
 *     (nonzero return skips the rest);
 *   - records without a glyph buffer are skipped;
 *   - while opening/closing (flags 0x2000/0x1000), advances `phase` by
 *     2 * rate * dt (straight to 1.0 in Stroke Play); at 1.0 a closing
 *     record is released, an opening one clears both bits;
 *   - otherwise counts `typewriterDelay` down, and once it's 0 and the
 *     record has text, advances the typewriter (AdvanceMessageTypewriter),
 *     first setting flags bit 0x2 when `flags & 0x240` is set and flags
 *     bit 0x4000 is clear.
 *
 * NonMatching: retail walks the records with a copy of `mgr` (`mr`)
 * instead of `mgr`'s own register.
 */
void UpdateActiveWidgetRecords(s32 flags, f32 dt) {
    WidgetRecordManager *mgr = g_widgetRecordManager;

    if (mgr != NULL) {
        u32 revealAll = flags & 0x240;
        s32 i;
        s32 mask = mgr->activeMask;

        for (i = 0; mask != 0; i++) {
            s32 bit = 1 << i;

            if (mask & bit) {
                mask &= ~bit;
                UpdateWidgetRecord(&mgr->records[i], flags, dt, revealAll);
            }
        }
    }
}

/* Releases every record, then frees the manager itself. */
static inline void FreeWidgetRecordManager(void) {
    WidgetRecordManager *mgr = g_widgetRecordManager;

    if (mgr != NULL) {
        FreeAllWidgetRecords();
        GameHeapFree(mgr);
        g_widgetRecordManager = NULL;
    }
}

/**
 * @note Address: 0x800BB788
 * @note Size: 0x12C
 * @note Match: 100% (fuzzy)
 *
 * Frees the current widget record manager, if any (FreeWidgetRecordManager),
 * then allocates a zeroed manager with room for `count` records, gives it
 * resource slot 0 and installs it as g_widgetRecordManager. Called with 4
 * from GameBoot and FrontEnd.
 */
WidgetRecordManager *ResetResourceRecordManager(s32 count) {
    WidgetRecordManager *result;
    s32 size;

    if (g_widgetRecordManager != NULL) {
        FreeWidgetRecordManager();
    }

    result = GameHeapAlloc(size = count * sizeof(WidgetRecord) + offsetof(WidgetRecordManager, records));
    if (result != NULL) {
        memset(result, 0, size);
        result->count = count;
        result->resourceSlot = fn_800B9B10(0);
        g_widgetRecordManager = result;
    }

    return result;
}
