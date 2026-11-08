#ifndef _GAME_FONT
#define _GAME_FONT

#include <dolphin/types.h>
#include "game/GameSettings.h" // IWYU pragma: keep
#include "game/TexBindingCache.h"
#include "game/TextureCacheEntry.h"

/* FontAtlasContext.sizingMode */
#define FONT_SIZING_FIXED_CELL_WIDTH 0x80 /* atlasCellWidth is 1.0 over the texture width, not measureCellWidth scaled */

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
 * texture-space offset from a glyph's top edge to its bottom edge
 * (`atlasRowHeight`, copied from FontAtlasContext). */
typedef struct DrawGlyphParams {
    f32 cellWidth;
    f32 cellHeight;
    s16 atlasCellWidth;
    s16 atlasRowHeight;
} DrawGlyphParams;

/* A font atlas and its text context (0x30 bytes): the type of
 * g_activeFontAtlas/g_fontAtlas0/g_fontAtlas1 (game/Font.c). Read by
 * game/FontAtlas.c's layout code and by BindTextRenderState. */
typedef struct FontAtlasContext {
    u16 measureCellWidth;   /* +0x0: copied into DrawGlyphParams.cellWidth as a float, LayoutTextLine's per-string measurement pass; also ResetFontAtlas's own atlasCellWidth-fixed-point-ratio numerator */
    u16 measureCellHeight;  /* +0x2: copied into DrawGlyphParams.cellHeight as a float; also ResetFontAtlas's own atlasCellHeight numerator */
    u8 pad04;                /* +0x4 */
    u8 cellsPerRow;         /* +0x5: textureWidth / measureCellWidth (InitFontAtlas) */
    u16 sizingMode;         /* +0x6: ResetFontAtlas tests bit 0x80 of this field to pick between measureCellWidth/Height-scaled vs a fixed 1.0-in-2.14-fixed-point default when computing atlasCellWidth/atlasRowHeight/atlasCellHeight below - real meaning of the bit beyond that branch unconfirmed */
    s32 imageSize;          /* +0x8: bytes of `image`, as InitFontAtlas was given */
    union {
        GlyphTableEntry *cells; /* sizing mode 0x80: each code's atlas cell and advance */
        u16 *glyphNumbers;      /* otherwise: each code's glyph number (+0x100, 0 = none), like sjisGlyphs */
    } glyphTable;               /* +0xC: indexed by charCode - base, base = 0x20 or 0x40 depending on range */
    u16 *sjisGlyphs;        /* +0x10: glyph numbers (+0x100, 0 = none) for Shift-JIS 0x8140-0x987F; see LookupGlyphCell */
    u16 *sjisExtGlyphs;     /* +0x14: the same for 0xE040-0xEAAF, numbered on from sjisGlyphs */
    s32 fontTexIndex;       /* +0x18: the font texture's AddTexObjCacheEntry index, -1 if the cache was full */
    s32 textureId;          /* +0x1C: its text-texture binding (AppendTextureCacheEntryIndex); passed to BindTexture */
    TexImageDesc *image;    /* +0x20: the font texture, a TexImageDesc followed by its pixels */
    u16 textureWidth;        /* +0x24: ResetFontAtlas's own atlasCellWidth-ratio denominator (measureCellWidth<<14)/textureWidth, or a fixed 0x4000/textureWidth default */
    u16 textureHeight;       /* +0x26: same as textureWidth but for atlasCellHeight/atlasRowHeight */
    s16 atlasCellWidth;      /* +0x28: also copied into DrawGlyphParams.atlasCellWidth; used directly to scale each glyph's UV in LayoutTextLine. Computed by ResetFontAtlas (see textureWidth's own comment). */
    s16 atlasRowHeight;      /* +0x2A: the texture-space height of one glyph cell row, (measureCellHeight << 14) / textureHeight; the step between atlas rows (LookupGlyphCell) and the v span of a glyph quad. Copied into DrawGlyphParams. */
    s16 atlasCellHeight;     /* +0x2C: also used to scale each glyph's UV, NOT copied into DrawGlyphParams (unlike atlasCellWidth). Computed by ResetFontAtlas (see textureHeight's own comment). */
} FontAtlasContext;

/* The two fonts' glyph tables, indexed from the first printable code. */
extern GlyphTableEntry g_fontGlyphTable0[0xC0];

extern GlyphTableEntry g_fontGlyphTable1[0xC0];

/* The header of a decompressed buffer holding two texture images back to
 * back: pad00 is not read; the offsets are byte offsets from the start of
 * this struct to the first image, the second image and the end of the
 * buffer. g_fontAtlasData holds the two font atlases' pixels (read by
 * InitFontAndBootImages), and g_bootImages the boot language menu and
 * license logo textures (LoadLanguageMenuImage / LoadLicenseScreenImage). */
typedef struct TexturePair {
    u32 pad00;
    u32 firstOffset;
    u32 secondOffset;
    u32 endOffset;
} TexturePair;

/* The first / second image of `pair` and their sizes in bytes. */
static inline void *TexturePairFirst(TexturePair *pair) {
    return (u8 *) pair + pair->firstOffset;
}

static inline s32 TexturePairFirstSize(TexturePair *pair) {
    return pair->secondOffset - pair->firstOffset;
}

static inline void *TexturePairSecond(TexturePair *pair) {
    return (u8 *) pair + pair->secondOffset;
}

static inline s32 TexturePairSecondSize(TexturePair *pair) {
    return pair->endOffset - pair->secondOffset;
}

/* Decompressed buffers cached by InitFontAndBootImages: the font atlas glyph
 * data, and the boot language menu and license logo textures. */
extern TexturePair *g_fontAtlasData;

/* The two font atlas contexts; the storage is in game/DolphinRuntimeState.c. */
extern FontAtlasContext g_fontAtlas0;
extern FontAtlasContext g_fontAtlas1;

extern TexturePair *g_bootImages;

/* Localized disc-error message strings: [language][msgType][line], null =
 * no line at that slot. msgType has a 5th slot (a generic fatal-error
 * message) that PollForResetOrDiscError's switch never reaches. Languages
 * are Japanese, English, Spanish, French, German, Italian (see
 * game/LocalizedText.c). The table is 0x25C bytes: the [6][5][5] pointer array
 * plus a trailing pad word. */
typedef struct MessageStringTable {
    char* rows[6][5][5];
    u32 pad;
} MessageStringTable;

extern MessageStringTable g_sysMessageStringTable;
#define SYSMESSAGELINE(type, i) (g_sysMessageStringTable.rows[GetLanguage()][type][i])

FontAtlasContext *GetFontAtlas(s32 atlas);

FontAtlasContext *SetFontAtlas(s32 atlas);

void ResetFontAtlases(void);

void LoadLanguageMenuImage(TextureCacheEntry *entry);

void LoadLicenseScreenImage(TextureCacheEntry *entry);

/* Draws one line of localized text: measures the string against a global
 * font resource (glyph widths/kerning), sets up GX render state, then
 * converts x/y/size to floats and passes them (plus the string, its
 * measured width data, and `colorInt`) to a final render call. y is the
 * line's vertical position; message boxes step it by 24px per line. The
 * exact meaning of `size` (size? depth? scale?) and of a `colorInt` of -1
 * (flags? "use default"?) is unknown. */
void DrawTextLine(s32 x, s32 y, s32 size, const char *line, s32 colorInt);

/* Draws the message text `textId` selects at (x, y). */
void DrawTextLineById(s32 x, s32 y, char *textId, s32 colorInt);

/* Sends one quad per laid-out glyph to GX. Shared by DrawTextLine/
 * DrawTextLineById and game/TextWindow.c's DrawTextWindow. */
void DrawGlyphQuads(s32 count, GlyphMetric* glyphs, DrawGlyphParams* params, s32 colorInt, f32 fx, f32 fy, f32 fc);

#endif
