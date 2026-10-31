#include <dolphin/types.h>
#include <string.h>
#include <stddef.h>
#include <stdio.h>
#include <dolphin/mtx.h>

#include "game/PsVec.h"
#include "game/Font.h"
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"
#include "game/WidgetRecords.h"
#include "game/GlyphQuadCursor.h"
#include "game/Vec3Math.h"
#include "game/PlayUISound.h"
#include "game/KeroVM.h"
#include "game/Scene.h"
#include "game/GetGlyphTableEntry.h"
#include "doom/z_zone.h"
#include "game/WidgetRecord.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/GameState.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/TexObjCache.h"
#include "game/AlignedMtx44.h"
#include "game/StrokePlayHudDraw.h"
#include "game/TevSlotOption.h"
#include "game/ResourceSlotTable.h"
#include "game/NopCluster_800B9C20.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXVert.h"
#include "game/VertexFormats.h"
#include "game/SfxIds.h"

WidgetRecordManager *g_widgetRecordManager;

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif


WidgetGlyphDrawFn g_widgetGlyphDrawFns[4] = {
    DrawWidgetGlyphGrid,
    DrawWidgetGlyphsMode1,
    DrawWidgetGlyphsMode2,
    DrawWidgetGlyphsMode3,
};

BoxMeshTileUV g_widgetBoxMeshTiles[9] = {
    { 0x0000, 0x0000 }, { 0x0800, 0x0000 }, { 0x1000, 0x0000 },
    { 0x0000, 0x1000 }, { 0x0800, 0x1000 }, { 0x1000, 0x1000 },
    { 0x0000, 0x2000 }, { 0x0800, 0x2000 }, { 0x1000, 0x2000 },
};

/* One row band of the box mesh: 32-pixel columns, the last one 16 wide
 * when `cols` is odd, using `tile`'s left cell for the first column, its
 * right cell for the last and its middle cell in between. Leaves `tile`
 * past the cells it used. The column position is the caller's `x`, reset
 * at the start of each row. */
#define DRAW_BOX_MESH_ROW(tile, cols, y0, y1, z, dv)                             \
    do {                                                                         \
        s32 col;                                                                 \
                                                                                 \
        x = 0.0f;                                                                \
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

/* Empties the record's glyph grid and puts the cursor back at the indent
 * on the first row. */
static inline void ResetWidgetText(WidgetRecord *record) {
    memset(record->glyphs, 0, record->cols * record->rows * 4);
    record->col = record->indentCol;
    record->lineWidth = record->indentCol * record->measureCellWidth;
    record->row = 0;
    record->flags &= ~WIDGET_FLAG_NEW_LINE;
}

/* Control code 0x0F and its sub-code: 0 n stores n in typewriterDelay
 * (which the ending step then reloads from charDelay), 1 waits for
 * `skipWaits`, 2 clears the glyph grid and 3 skips two bytes. Returns
 * TRUE to keep revealing this step, FALSE to end it. */
static inline BOOL RunTextCommand(WidgetRecord *record, u32 skipWaits) {
    switch (record->text[record->textPos++]) {
    case 0:
        record->typewriterDelay = record->text[record->textPos++];
        break;
    case 1:
        if (skipWaits != 0) {
            return TRUE;
        }
        record->textPos -= 2;
        break;
    case 2:
        ResetWidgetText(record);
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
    switch (record->text[record->textPos++]) {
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
        InsertText(record, GetKeroResource(g_scene->vm, record->formatArgs++->i));
        return TRUE;
    case 'S':
        InsertText(record, record->formatArgs++->str);
        return TRUE;
    }
    return FALSE;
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
    if (record->flags & WIDGET_FLAG_HIDDEN) {
        return;
    }

    Mtx44Identity(mtx.m);
    recordFlags = record->flags;

    if (recordFlags & (WIDGET_FLAG_CLOSING | WIDGET_FLAG_OPENING)) {
        f32 scale = record->phase;
        f32 pivotX = record->boxWidth * record->pivotX;
        f32 pivotY = record->boxHeight * record->pivotY;

        if (recordFlags & WIDGET_FLAG_CLOSING) {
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
    ConcatMtx44(mtx.m, mtx.m, translation.m);
    SetChannelMtx(RS_MTX_MODEL, mtx.m);

    if (record->flags2 & WIDGET_TICK_DRAW) {
        if (record->tickFn(record, 3, 0) != 0) {
            return;
        }
    }

    if (!(record->flags & WIDGET_FLAG_NO_BOX)) {
        BindTexture(texId);
        DrawWidgetBoxMesh(record);
    }
    g_widgetGlyphDrawFns[(record->flags >> 3) & 3](record, SetFontAtlas(record->fontId));
}

static void UpdateWidgetRecord(WidgetRecord *record, s32 flags, f32 dt, u32 revealAll);

/* Releases every record, then frees the manager itself. */
static inline void FreeWidgetRecordManager(void) {
    WidgetRecordManager *mgr = g_widgetRecordManager;

    if (mgr != NULL) {
        FreeAllWidgetRecords();
        Z_Free(mgr);
        g_widgetRecordManager = NULL;
    }
}

/**
 * @note Address: 0x800BB788
 * @note Size: 0x12C
 * @note Match: 100%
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

    result = Z_Malloc(size = count * sizeof(WidgetRecord) + offsetof(WidgetRecordManager, records));
    if (result != NULL) {
        memset(result, 0, size);
        result->count = count;
        result->resourceSlot = GetResourceSlot(0);
        g_widgetRecordManager = result;
    }

    return result;
}

/**
 * @note Address: 0x800BB594
 * @note Size: 0x1F4
 * @note Match: 100%
 *
 * Ticks every active widget record by `dt`:
 *   - with WIDGET_TICK_UPDATE, `tickFn(record, 2, dt bits)` may take over
 *     (nonzero return skips the rest);
 *   - records without a glyph buffer are skipped;
 *   - while opening/closing (flags 0x2000/0x1000), advances `phase` by
 *     2 * rate * dt (straight to 1.0 in Stroke Play); at 1.0 a closing
 *     record is released, an opening one clears both bits;
 *   - otherwise counts `typewriterDelay` down, and once it's 0 and the
 *     record has text, advances the typewriter (AdvanceMessageTypewriter),
 *     first setting flags bit 0x2 when `flags & (B | L)` is set and flags
 *     bit 0x4000 is clear.
 */
void UpdateActiveWidgetRecords(s32 flags, f32 dt) {
    WidgetRecordManager *mgr;

    if ((mgr = g_widgetRecordManager) != NULL) {
        u32 revealAll = flags & (PAD_BUTTON_B | PAD_TRIGGER_L);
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

/**
 * @note Address: 0x800BB32C
 * @note Size: 0x268
 * @note Match: 100%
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
 *   - with WIDGET_TICK_DRAW, lets `tickFn(record, 3, 0)` draw it instead
 *     (a nonzero return skips the default draw);
 *   - unless flags bit 0x800 is set, draws the 9-slice box
 *     (DrawWidgetBoxMesh) with the manager's texture;
 *   - draws the glyphs through g_widgetGlyphDrawFns[(flags >> 3) & 3] with font
 *     `fontId`.
 * Resets channel matrix 0 afterwards if any record was active.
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
            LoadTextureCacheEntry(mgr->resourceSlot, 1, DRAW_ITEM_LIST_FLAG_ALPHA_SOURCE | DRAW_ITEM_LIST_FLAG_ALPHA_TEST | DRAW_ITEM_LIST_FLAG_BLEND);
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
            SetChannelMtx(RS_MTX_MODEL, identity.m);
        }
    }
}

/**
 * @note Address: 0x800BB260
 * @note Size: 0xCC
 * @note Match: 100%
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
                FreeRecordHeapBuffers(&mgr->records[i]);
            }
            i++;
        }

        ResetResourceSlotToUnloaded(mgr->resourceSlot);
    }
}

/**
 * @note Address: 0x800BB0F4
 * @note Size: 0x16C
 * @note Match: 100%
 *
 * Allocates and initializes one "widget"/"record" from the shared
 * widget record manager `g_widgetRecordManager`. Callers include
 * PlanetSelectState, SaveSlotSelectState, InitSaveScreenState,
 * UpdateCourseSelectSelection, UpdateAttractModeDialogPhase,
 * CreateResultsWidget, and the 2 table-driven actor-event callers in
 * game/KeroVM.c.
 *
 * Claims the first free record in the manager (NULL if all `count` are
 * in use), zeroes it and sets it up as a `cols` x `rows` glyph grid at
 * (`x`, `y`): box size rounded up to 16 pixels from font 0's cell size
 * plus a 0x20 border, a zeroed `cols*rows*8`-byte glyph-pointer buffer
 * (`glyphs`, filled by AdvanceMessageTypewriter), draw depth 1.0, reveal
 * rate 2.0 and default flags 0x2000. Callers overwrite several defaults
 * (e.g. PlanetSelectState sets textOffsetX/textOffsetY/flags/color).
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
            u32 bufSize;
            s32 tmp;

            mgr->activeMask |= (1 << i);
            memset(record, 0, sizeof(WidgetRecord));

            cols2 = cols << 1;
            record->x = x;
            maskedCols = (cols & 0x7f) << 1;
            record->y = y;
            record->cols = maskedCols;
            record->rows = rows;
            /* Artificial: dead test, kept for register allocation. */
            if (!maskedCols && !maskedCols) {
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

            record->glyphs = Z_Malloc(bufSize);
            memset(record->glyphs, 0, bufSize);

            record->cellCount = cellCount;
            record->flags = WIDGET_FLAG_OPENING;
            record->color = 0xFFFFFFFF;
            record->rate = 2.0f;
            record->charsPerTick = 2;

            return record;
        }
    }

    return NULL;
}

/**
 * @note Address: 0x800BB074
 * @note Size: 0x80
 * @note Match: 100%
 *
 * Frees `record`'s buffers and returns its slot to the manager.
 */
void FreeRecordHeapBuffers(WidgetRecord *record) {
    g_widgetRecordManager->activeMask &= ~(1 << record->slotIndex);
    FREE_IF_USED(record->glyphs);
    if (record->buffer2 != NULL) {
        if (record->flags2 & WIDGET_TICK_OWNS_BUFFER) {
            Z_Free(record->buffer2);
        }
        record->buffer2 = NULL;
    }
}

/**
 * @note Address: 0x800BAFC4
 * @note Size: 0xB0
 * @note Match: 100%
 *
 * With WIDGET_FLAG_CLOSE_AT_ONCE set, releases the record like
 * FreeRecordHeapBuffers. Otherwise starts its closing animation: sets
 * flags bit 0x1000, resets `phase` to 0 and `rate` to 2.0, and plays UI
 * SFX_WIDGET_CLOSE.
 */
void CloseWidgetRecord(WidgetRecord *record) {
    u16 flags = record->flags;

    if (flags & WIDGET_FLAG_CLOSE_AT_ONCE) {
        FreeRecordHeapBuffers(record);
    } else {
        record->flags = flags | WIDGET_FLAG_CLOSING;
        record->phase = 0.0f;
        record->rate = 2.0f;
        PlayUISound(SFX_WIDGET_CLOSE);
    }
}

/**
 * @note Match: 100%
 */
void SetWidgetRecordTick(WidgetRecord *record, s32 (*tickFn)(void *self, s32 mode, u32 dtBits), u32 flags,
                         s32 buffer) {
    record->tickFn = tickFn;
    record->flags2 = flags;
    if (flags & WIDGET_TICK_ALLOC_BUFFER) {
        record->buffer2 = Z_Malloc(buffer);  /* `buffer` is the size to allocate */
    } else {
        record->buffer2 = (void *) buffer;
    }
}

/**
 * @note Match: 100%
 */
void SetWidgetRecordCellSize(WidgetRecord *record, s16 cellWidth, s16 cellHeight) {
    record->measureCellWidth = cellWidth;
    record->measureCellHeight = cellHeight;
    record->boxWidth = ((record->cols * record->measureCellWidth + 0xF) & ~0xF) + 0x20;
    record->boxHeight = ((record->rows * record->measureCellHeight + 0xF) & ~0xF) + 0x20;
}

/**
 * @note Match: 100%
 */
void SetWidgetRecordPosition(WidgetRecord *record, s16 x, s16 y) {
    record->x = x;
    record->y = y;
}

/**
 * @note Address: 0x800BAF1C (4 functions, through 0x800BAFC4)
 * @note Match: 100%
 *
 * These 4 setters configure a widget record. CreateResultsWidget, for
 * example, sets a centred pivot and installs TickResultsQuadWidget as the
 * record's tick (a function pointer at +0x74, later called to draw the
 * record: here a 192x80 textured quad).
 */
void SetWidgetRecordPivot(WidgetRecord *record, f32 pivotX, f32 pivotY) {
    record->pivotX = pivotX;
    record->pivotY = pivotY;
}

/**
 * @note Address: 0x800BAE60
 * @note Size: 0xBC
 * @note Match: 100%
 *
 * Moves `record`'s typewriter cursor to the start of a new line of its
 * glyph grid, at its indent column, scrolling the grid up a row once the
 * cursor runs off the bottom.
 */
void NewWidgetTextLine(WidgetRecord *record) {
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
    record->flags &= ~WIDGET_FLAG_NEW_LINE;
}

/**
 * @note Address: 0x800BA844
 * @note Size: 0x61C
 * @note Match: 100%
 *
 * One typewriter step for `record`: reveals up to `charsPerTick`
 * characters of `text` into the glyph grid (UpdateActiveWidgetRecords
 * calls it once `typewriterDelay` runs out). `flags & (A | B | X | Y | Z | R | L)` skips the
 * waits at the end of the text and at control code 0x0F 0x01,
 * `flags & (A | B | L)` passes the 0x0B page-break wait, and `flags & (B | L)`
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
    pageBreakInput = flags & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_TRIGGER_L);
    skipWaits = flags & (PAD_TRIGGER_Z | PAD_TRIGGER_R | PAD_TRIGGER_L | PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y);
    revealAll = flags & (PAD_BUTTON_B | PAD_TRIGGER_L);
    holdInput = flags & PAD_BUTTON_B;

    for (count = 0; count < record->charsPerTick; count++) {
        c = (u8) record->text[record->textPos++];

        switch (c) {
        case 0:
            if (ResumeSavedText(record)) {
                continue;
            }
            if (!(record->flags & WIDGET_FLAG_NO_WAIT)) {
                if (skipWaits == 0) {
                    record->flags |= WIDGET_FLAG_WAITING;
                    record->textPos--;
                    return;
                }
                record->flags &= ~WIDGET_FLAG_WAITING;
                if (record->col > record->indentCol) {
                    record->flags |= WIDGET_FLAG_NEW_LINE;
                }
                PlayUISound(SFX_MESSAGE_CLOSE);
            }
            record->flags &= ~WIDGET_FLAG_HOLD;
            record->text = NULL;
            return;
        case 0xB:
            record->flags &= ~WIDGET_FLAG_HOLD;
            if (pageBreakInput == 0) {
                record->flags |= WIDGET_FLAG_WAITING;
                record->textPos--;
                return;
            }
            record->flags &= ~WIDGET_FLAG_WAITING;
            if (holdInput != 0) {
                record->flags |= WIDGET_FLAG_HOLD;
            }
            if (record->col > record->indentCol) {
                record->flags |= WIDGET_FLAG_NEW_LINE;
            }
            continue;
        case 0xD:
            record->flags |= WIDGET_FLAG_NEW_LINE;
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

        if ((record->flags & WIDGET_FLAG_NEW_LINE) || record->lineWidth >= record->cols * record->measureCellWidth) {
            NewWidgetTextLine(record);
            if (!(record->flags & (WIDGET_FLAG_REVEAL_ALL | WIDGET_FLAG_HOLD))) {
                break;
            }
        }
        if ((record->flags & (WIDGET_FLAG_REVEAL_ALL | WIDGET_FLAG_HOLD)) || revealAll != 0) {
            count = 0;
        }
    }

done:
    record->typewriterDelay = record->charDelay;
}

/**
 * @note Address: 0x800BA818
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Gives `record` new text to reveal. If it is still revealing text, the new
 * text is queued in `savedText` and follows once the current text ends.
 */
void SetWidgetRecordText(WidgetRecord *record, char *text) {
    if (record->text != NULL) {
        record->savedText = text;
        record->savedTextPos = 0;
        return;
    }
    record->text = text;
    record->textPos = 0;
}

/**
 * @note Address: 0x800BA7E8
 * @note Size: 0x30
 * @note Match: 100%
 *
 * SetWidgetRecordText with the arguments for the text's format codes.
 */
void SetWidgetRecordFormattedText(WidgetRecord *record, char *text, WidgetFormatArg *args) {
    record->formatArgs = args;
    if (record->text != NULL) {
        record->savedText = text;
        record->savedTextPos = 0;
    } else {
        record->text = text;
        record->textPos = 0;
    }
}

/**
 * @note Address: 0x800BA768
 * @note Size: 0x80
 * @note Match: 100%
 *
 * Empties `record`'s text: clears the glyph grid, puts the cursor at the
 * start of the first line and drops the current and queued text.
 */
void ClearWidgetRecordText(WidgetRecord *record) {
    ResetWidgetText(record);
    record->savedText = NULL;
    record->text = NULL;
    record->savedTextPos = 0;
    record->textPos = 0;
}

/* Ticks one widget record (see UpdateActiveWidgetRecords). */
static void UpdateWidgetRecord(WidgetRecord *record, s32 flags, f32 dt, u32 revealAll) {
    u16 recordFlags;

    if (record->flags2 & WIDGET_TICK_UPDATE) {
        if (record->tickFn(record, 2, *(u32 *) &dt) != 0) {
            return;
        }
    }

    if (record->glyphs == NULL) {
        return;
    }

    recordFlags = record->flags;

    if (recordFlags & (WIDGET_FLAG_CLOSING | WIDGET_FLAG_OPENING)) {
        record->phase = 2.0f * (record->rate * dt) + record->phase;

        if (g_gameStateIndex == GAME_STATE_STROKE_PLAY) {
            record->phase = 1.0f;
        }

        if (record->phase >= 1.0f) {
            if (record->flags & WIDGET_FLAG_CLOSING) {
                FreeRecordHeapBuffers(record);
                return;
            }
            record->flags &= ~(WIDGET_FLAG_OPENING | WIDGET_FLAG_CLOSING);
        }
        record->typewriterDelay = 0;
    } else if (record->typewriterDelay != 0) {
        if (--record->typewriterDelay < 0) {
            record->typewriterDelay = 0;
        }
    } else if (record->text != NULL || record->savedText != NULL) {
        if (!(recordFlags & WIDGET_FLAG_WAITING) && revealAll != 0) {
            record->flags |= WIDGET_FLAG_HOLD;
        }
        AdvanceMessageTypewriter(record, flags, dt);
    }
}

/**
 * @note Address: 0x800BA164
 * @note Size: 0x604
 * @note Match: 99.08% (fuzzy) 67 (objcmp) 67 (rawdiff) equivalent
 *
 * Draws `record`'s box background as a 9-slice mesh of 32x32 quads
 * covering boxWidth x boxHeight (rounded up to 16-pixel cells, so an odd
 * last column or row is a 16-pixel half quad), at depth `z + 0.1`: a top
 * row band, middle bands, an optional half-height middle band and a
 * bottom band. Called by DrawActiveWidgetRecords with the box texture
 * bound.
 */
void DrawWidgetBoxMesh(WidgetRecord *record) {
    s32 cols = (record->boxWidth + 15) / 16;
    s32 rows = (record->boxHeight + 15) / 16;
    const BoxMeshTileUV *tile;
    const BoxMeshTileUV *rowTile;
    f32 x;
    f32 z;
    f32 y;
    s32 row;

    SetPosTexVtxFormat();
    FlushChannelState();

    GXBegin(GX_QUADS, GX_VTXFMT0, ((rows + 1) / 2) * ((cols + 1) / 2) * 4);

    z = 0.1f + record->z;
    y = 0.0f;
    tile = g_widgetBoxMeshTiles;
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

/**
 * @note Address: 0x800B9FA8
 * @note Size: 0x1BC
 * @note Match: 100%
 *
 * Draws one glyph quad of DrawWidgetGlyphGrid's grid (twice per cell
 * with the shadow). `duU`, the glyph's texture-space
 * width, is `(cursor->advance * atlasCellWidth)`; one GX_QUADS quad
 * is then streamed TL/TR/BR/BL with POS3f32 + COLOR4u8 + TEXCOORD2s16 per
 * vertex, re-reading `cursor->color`'s bytes at every GXColor4u8:
 *   - TL: pos=(x,         y,         z), uv=(u,       v)
 *   - TR: pos=(x+advance, y,         z), uv=(u+duU,   v)
 *   - BR: pos=(x+advance, y+rowStep, z), uv=(u+duU,   v+atlas->atlasRowHeight)
 *   - BL: pos=(x,         y+rowStep, z), uv=(u,       v+atlas->atlasRowHeight)
 * Same shape as game/PadTriggerPopup.c's DrawGlyphQuadsForAtlas, which
 * reads the same atlas values from a precomputed DrawGlyphParams.
 */
void DrawWidgetGlyphQuad(FontAtlasContext *atlas, GlyphQuadCursor *cursor, s16 u, s16 v) {
    u8 *colorBytes = (u8 *) &cursor->color;
    s16 duU = (cursor->advance * atlas->atlasCellWidth);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);

    GXPosition3f32(cursor->x, cursor->y, cursor->z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16(u, v);

    GXPosition3f32(cursor->x + cursor->advance, cursor->y, cursor->z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16((u + duU), v);

    GXPosition3f32(cursor->x + cursor->advance, cursor->y + cursor->rowStep, cursor->z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16((u + duU), (v + atlas->atlasRowHeight));

    GXPosition3f32(cursor->x, cursor->y + cursor->rowStep, cursor->z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16(u, (v + atlas->atlasRowHeight));
    GXEnd();
}

/**
 * @note Address: 0x800B9C2C
 * @note Size: 0x37C
 * @note Match: 100%
 *
 * Draws `record`'s glyph grid with font `atlas` (slot 0 of
 * g_widgetGlyphDrawFns).
 * The text color is `color`, multiplied by `tint` when flags bit 0x80 is
 * set, and is fed to TEV_COLOR2. Glyphs start at (textOffsetX,
 * textOffsetY) and step by the previous glyph's advance (an empty cell
 * reuses the last one seen, measureCellWidth before the first) and by
 * measureCellHeight per row. With flags bit 0x1 each glyph first gets a
 * `shadowColor` copy one pixel down and right.
 */
void DrawWidgetGlyphGrid(WidgetRecord *record, FontAtlasContext *atlas) {
    GlyphQuadCursor cursor;
    GlyphTableEntry **glyphs = record->glyphs;
    s32 col;
    s32 row;
    u32 color;

    if (record->flags & WIDGET_FLAG_TINTED) {
        f32 rgba[4];
        u32 packedColor = record->color;
        u32 blendedColor;

        UnpackColor4f(rgba, (u8 *) &packedColor, g_colorByteScale);

        MulVec4InPlace(rgba, record->tint);

        QuantizeColor4f((u8 *) &blendedColor, rgba);
        color = blendedColor;
    } else {
        color = record->color;
    }

    cursor.color = color;
    BindTexture(atlas->textureId);
    SetChannelParams(0, CHANNEL_FIELD_MAT_SRC, GX_SRC_VTX);
    SetChannelParams(2, CHANNEL_FIELD_MAT_SRC, GX_SRC_VTX);
    SetTevOrderChannel(0, GX_COLOR0A0);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 4);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 3);
    SetSlotOption(1, SLOT_OPTION_REMAP_ALPHA_APREV, 1);
    SetSlotOption(2, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(2, SLOT_OPTION_ALPHA_PRESET, 1);
    SetRenderOption(RENDER_OPTION_TEV_COLOR2, cursor.color);
    SetTevColorIn(1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_C2, GX_CC_ZERO);
    SetPosTexColorVtxFormat();

    cursor.y = record->textOffsetY;
    cursor.z = record->z;
    cursor.advance = record->measureCellWidth;
    cursor.rowStep = record->measureCellHeight;
    for (row = 0; row < record->rows; row++) {
        cursor.x = record->textOffsetX;
        for (col = 0; col < record->cols; col++) {
            GlyphTableEntry *glyph = *glyphs++;

            if (glyph != NULL) {
                s16 u = glyph->u * atlas->atlasCellWidth;
                s16 v = glyph->v * atlas->atlasCellHeight;
                f32 advance = glyph->advance;

                cursor.color = color;
                cursor.advance = advance;
                if (record->flags & WIDGET_FLAG_SHADOW) {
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
