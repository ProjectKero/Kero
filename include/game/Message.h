#ifndef _GAME_MESSAGE
#define _GAME_MESSAGE

#include <dolphin/types.h>
#include "game/TexObjCache.h"

/* One 4-byte entry of a font's glyph table (FontAtlasContext.glyphTable):
 * the glyph's atlas cell column/row and its pixel advance width. A widget
 * record's glyph grid holds pointers to these. */
typedef struct GlyphTableEntry {
    u32 u : 12;
    u32 v : 12;
    u32 advance : 8;
} GlyphTableEntry;

/* One laid-out glyph: its texture-atlas origin {u, v} (already scaled by
 * the atlas cell size) and its screen-space advance width. Filled by
 * LayoutText/LayoutTextLine. */
typedef struct GlyphMetric {
    s16 u;
    s16 v;
    s16 advance;
} GlyphMetric;

/* Per-string layout output shared by LayoutText/LayoutTextLine and the
 * glyph-quad emitters: the font's on-screen cell size, the atlas's
 * texture-space width per pixel of advance (`atlasCellWidth`), and the
 * texture-space offset from a glyph's top edge to its bottom edge (`unkA`,
 * copied from FontAtlasContext.unk2A). */
typedef struct DrawGlyphParams {
    f32 cellWidth;
    f32 cellHeight;
    s16 atlasCellWidth;
    s16 unkA;
} DrawGlyphParams;

/* Real font-atlas/text-context descriptor - the real type behind
 * g_activeFontAtlas/g_fontAtlas0/g_fontAtlas1 (game/Message.c). Confirmed
 * size 0x30 (matches both real g_fontAtlas0/g_fontAtlas1 storage globals
 * exactly). Fields confirmed via game/LayoutTextLine.c's own disasm
 * (measureCellWidth/measureCellHeight/glyphTable/atlasCellWidth/unk2A/
 * atlasCellHeight) and game/Message.c's/game/BindTextRenderState.c's
 * (textureId, read by both as `(s32)atlas->textureId` for BindTextTexture).
 * Previously modeled as 3 separate things: a colliding same-named but
 * unrelated `MessageBuffer` struct local to Message.c (only knew
 * textureId), and 2 files' worth of raw offset casts into the same global
 * under 2 different pointer types (`u8*`/`void*`) - consolidated here. */
typedef struct FontAtlasContext {
    u16 measureCellWidth;   /* +0x0: copied into DrawGlyphParams.cellWidth as a float, LayoutTextLine's per-string measurement pass; also ResetFontAtlas's own atlasCellWidth-fixed-point-ratio numerator */
    u16 measureCellHeight;  /* +0x2: copied into DrawGlyphParams.cellHeight as a float; also ResetFontAtlas's own atlasCellHeight numerator */
    u8 unk4;                /* +0x4 */
    u8 cellsPerRow;         /* +0x5: textureWidth / measureCellWidth (InitFontAtlas) */
    u16 sizingMode;         /* +0x6: ResetFontAtlas tests bit 0x80 of this field to pick between measureCellWidth/Height-scaled vs a fixed 1.0-in-2.14-fixed-point default when computing atlasCellWidth/unk2A/atlasCellHeight below - real meaning of the bit beyond that branch unconfirmed */
    s32 imageSize;          /* +0x8: bytes of `image`, as InitFontAtlas was given */
    GlyphTableEntry *glyphTable; /* +0xC: indexed by charCode - base, base = 0x20 or 0x40 depending on range */
    u16 *sjisGlyphs;        /* +0x10: glyph numbers (+0x100, 0 = none) for Shift-JIS 0x8140-0x987F; see LookupGlyphCell */
    u16 *sjisExtGlyphs;     /* +0x14: the same for 0xE040-0xEAAF, numbered on from sjisGlyphs */
    s32 fontTexIndex;       /* +0x18: the font texture's AddTexObjCacheEntry index, -1 if the cache was full */
    s32 textureId;          /* +0x1C: its text-texture binding (AppendTextureCacheEntryIndex); passed to BindTextTexture */
    TexImageDesc *image;    /* +0x20: the font texture, a TexImageDesc followed by its pixels */
    u16 textureWidth;        /* +0x24: ResetFontAtlas's own atlasCellWidth-ratio denominator (measureCellWidth<<14)/textureWidth, or a fixed 0x4000/textureWidth default */
    u16 textureHeight;       /* +0x26: same as textureWidth but for atlasCellHeight/unk2A */
    s16 atlasCellWidth;      /* +0x28: also copied into DrawGlyphParams.atlasCellWidth; used directly to scale each glyph's UV in LayoutTextLine. Computed by ResetFontAtlas (see textureWidth's own comment). */
    s16 unk2A;               /* +0x2A: copied into DrawGlyphParams.unkA - real meaning (scale? flip?) unconfirmed. Computed by ResetFontAtlas (see textureHeight's own comment). */
    s16 atlasCellHeight;     /* +0x2C: also used to scale each glyph's UV, NOT copied into DrawGlyphParams (unlike atlasCellWidth). Computed by ResetFontAtlas (see textureHeight's own comment). */
    u8 pad2E[0x30 - 0x2E];   /* +0x2E: unconfirmed, fills out the real 0x30-byte size */
} FontAtlasContext;

/* The two fonts' glyph tables, indexed from the first printable code. */
extern GlyphTableEntry g_fontGlyphTable0[0xC0];
extern GlyphTableEntry g_fontGlyphTable1[0xC0];

/* Real shared "decompressed asset directory" header: word0 unread by every
 * confirmed reader so far, unk4/unk8/unkC are byte offsets (from the start
 * of this same struct) that carve the rest of the decompressed buffer into
 * sub-ranges - confirmed by 2 independent real readers of 2 different
 * decompressed buffers: game/Message.c's FlushTextRingSegment1/2 (which
 * read unk4/unk8 and unk8/unkC as a 2-slot ring) and game/
 * InitTextStringData.c's real initializer (which reads unk4/unk8 and
 * unk8/unkC to carve the g_fontAtlas0/g_fontAtlas1 glyph pixel data out of
 * the same kind of buffer). Named RingBuffer for the first confirmed use;
 * the underlying format is really just this directory-of-offsets shape,
 * not a true circular ring on its own. */
typedef struct RingBuffer {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
} RingBuffer;

/* Decompressed buffers cached by InitTextStringData: the font atlas glyph
 * data, and the text string data FlushTextRingSegment1/2 read. */
extern RingBuffer *g_fontAtlasData;
extern RingBuffer *g_textStringData;

/* Localized disc-error message strings: [language][msgType][line], null =
 * no line at that slot. msgType has a 5th slot (a generic fatal-error
 * message) that PollForResetOrDiscError's switch never reaches. Confirmed
 * via real string contents (Japanese/English/Spanish/French/German/
 * Italian) extracted directly from the retail DOL - see MessageStrings.c.
 * Wrapped in a struct with a trailing pad word: retail's own object is
 * 0x25C bytes (confirmed via symbols.txt and the immediately-following
 * g_fadingParticleCurves symbol), 4 bytes more than the bare [6][5][5] pointer array
 * (0x258) - the extra word is genuinely part of THIS symbol's own span, not
 * a neighboring object, so it must be represented inside the same C object
 * rather than left as an unexplained gap. */
typedef struct MessageStringTable {
    char* rows[6][5][5];
    u32 pad;
} MessageStringTable;

extern MessageStringTable g_sysMessageStringTable;

FontAtlasContext *GetFontAtlas(s32 a);
FontAtlasContext *SetFontAtlas(s32 a);
void BindTextTexture(s32 texId);
void ResetFontAtlases(void);
void FlushTextRingSegment1(void *entry);
void FlushTextRingSegment2(void *entry);

/* Draws one line of localized text: measures the string against a global
 * font resource (glyph widths/kerning), sets up GX render state, then
 * converts x/y/c to floats and passes them (plus the string, its measured
 * width data, and the trailing -1) to a final render call. x=176 and c=18
 * are constant across all 5 calls per message; y steps by 0x18 (24px) per
 * line - consistent with y being a per-line vertical position, but the
 * exact meaning of c (size? depth? scale?) and the trailing -1 (flags?
 * color? "use default") are unconfirmed guesses, not verified. */
void DrawTextLine(s32 x, s32 y, s32 size, const char *line, s32 colorInt);

/* Draws the message text `textId` selects at (x, y). */
void DrawTextLineById(s32 x, s32 y, void *textId, s32 colorInt);

/* Real per-glyph-quad GX emission shared by DrawTextLine/DrawTextLineById
 * AND game/InitTextRenderState.c's own InitTextRenderState -
 * CONFIRMED cross-TU (not just an internal Message.c helper) via that
 * file's own real disasm, a genuine `static`-should-have-been-global bug
 * fixed alongside it. */
void DrawGlyphQuads(s32 count, GlyphMetric* glyphs, DrawGlyphParams* params, s32 colorInt, f32 fx, f32 fy, f32 fc);

#endif
