#ifndef _GAME_MESSAGE
#define _GAME_MESSAGE

#include <dolphin/types.h>

/* Real per-glyph metrics: {u,v} texture-atlas cell origin (already scaled
 * by cell width/height) plus the glyph's own screen-space advance width.
 * Shared by every LayoutText-family function and their DrawGlyphParams
 * consumers - confirmed identical layout in both LayoutText (game/
 * Message.c) and LayoutTextLine (game/DrawText.c). */
typedef struct GlyphMetric {
    s16 unk0;
    s16 unk2;
    s16 advance;
} GlyphMetric;

/* Real shared per-string layout output: font cell size (unk0=width,
 * unk4=height) plus 2 signed scale/flip factors (unk8/unkA) applied to
 * glyph UVs - confirmed identical layout in both LayoutText and
 * LayoutTextLine. */
typedef struct DrawGlyphParams {
    f32 unk0;
    f32 unk4;
    s16 unk8;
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
    u16 measureCellWidth;  /* +0x0: copied into DrawGlyphParams.unk0 as a float, LayoutTextLine's per-string measurement pass */
    u16 measureCellHeight; /* +0x2: copied into DrawGlyphParams.unk4 as a float */
    u8 pad4[0xC - 0x4];    /* +0x4: unconfirmed */
    u8 *glyphTable;        /* +0xC: per-glyph {u,v,advance}-packed lookup table, indexed by (charCode-base)*4, base = 0x20 or 0x40 depending on range */
    u8 pad10[0x1C - 0x10]; /* +0x10: unconfirmed */
    void *textureId;       /* +0x1C: cast to s32 and passed to BindTextTexture by every real reader - real type likely s32/u32, kept void* to match this project's existing extern declarations until independently confirmed */
    u8 pad20[0x28 - 0x20]; /* +0x20: unconfirmed */
    s16 atlasCellWidth;    /* +0x28: also copied into DrawGlyphParams.unk8; used directly to scale each glyph's UV in LayoutTextLine */
    s16 unk2A;             /* +0x2A: copied into DrawGlyphParams.unkA - real meaning (scale? flip?) unconfirmed */
    s16 atlasCellHeight;   /* +0x2C: also used to scale each glyph's UV, NOT copied into DrawGlyphParams (unlike atlasCellWidth) */
    u8 pad2E[0x30 - 0x2E]; /* +0x2E: unconfirmed, fills out the real 0x30-byte size */
} FontAtlasContext;

/* Real shared "decompressed asset directory" header: word0 unread by every
 * confirmed reader so far, unk4/unk8/unkC are byte offsets (from the start
 * of this same struct) that carve the rest of the decompressed buffer into
 * sub-ranges - confirmed by 2 independent real readers of 2 different
 * decompressed buffers: game/Message.c's FlushTextRingSegment1/2 (which
 * read unk4/unk8 and unk8/unkC as a 2-slot ring) and game/
 * MaybeInitTextStringData.c's real initializer (which reads unk4/unk8 and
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

/* Localized disc-error message strings: [language][msgType][line], null =
 * no line at that slot. msgType has a 5th slot (a generic fatal-error
 * message) that PollForResetOrDiscError's switch never reaches. Confirmed
 * via real string contents (Japanese/English/Spanish/French/German/
 * Italian) extracted directly from the retail DOL - see MessageStrings.c. */
extern char* g_sysMessageStringTable[6][5][5];

void* GetFontAtlas(s32 a);
void* SetFontAtlas(s32 a);
void BindTextTexture(s32 texId);
void ResetFontAtlases(void);
void FlushTextRingSegment1(void);
void FlushTextRingSegment2(void);

/* Draws one line of localized text: measures the string against a global
 * font resource (glyph widths/kerning), sets up GX render state, then
 * converts x/y/c to floats and passes them (plus the string, its measured
 * width data, and the trailing -1) to a final render call. x=176 and c=18
 * are constant across all 5 calls per message; y steps by 0x18 (24px) per
 * line - consistent with y being a per-line vertical position, but the
 * exact meaning of c (size? depth? scale?) and the trailing -1 (flags?
 * color? "use default") are unconfirmed guesses, not verified. */
void DrawTextLine(s32 x, s32 y, s32 c, s8* line, s32 colorInt);

/* Real per-glyph-quad GX emission shared by DrawTextLine/DrawTextLineById
 * AND game/MaybeInitTextRenderState.c's own MaybeInitTextRenderState -
 * CONFIRMED cross-TU (not just an internal Message.c helper) via that
 * file's own real disasm, a genuine `static`-should-have-been-global bug
 * fixed alongside it. */
void MaybeDrawGlyphQuads(s32 count, GlyphMetric* glyphs, DrawGlyphParams* params, s32 colorInt, f32 fx, f32 fy, f32 fc);

#endif
