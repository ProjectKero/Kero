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

/* Localized disc-error message strings: [language][msgType][line], null =
 * no line at that slot. msgType has a 5th slot (a generic fatal-error
 * message) that PollForResetOrDiscError's switch never reaches. Confirmed
 * via real string contents (Japanese/English/Spanish/French/German/
 * Italian) extracted directly from the retail DOL - see MessageStrings.c. */
extern char* g_sysMessageStringTable[6][5][5];

void* GetTextBuffer(s32 a);
void* SetTextBuffer(s32 a);
void BindTextTexture(s32 texId);
void ResetTextBuffers(void);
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

#endif
