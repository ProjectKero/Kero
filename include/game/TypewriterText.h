#ifndef GAME_TYPEWRITERTEXT_H
#define GAME_TYPEWRITERTEXT_H

#include <dolphin/types.h>
#include <dolphin/gx/GXStruct.h>
#include "game/Font.h"

#define TYPEWRITER_ACTIVE   1 /* has text to reveal */
#define TYPEWRITER_FINISHED 2 /* reached the text's terminator */

/* One revealed character's quad. The draw colors each quad's right edge
 * from the NEXT glyph's `color`, so the fade-in reads as a gradient. */
typedef struct TypewriterGlyph {
    s16 u0, v0;    /* 0x00 */
    s16 u1, v1;    /* 0x04 */
    GXColor color; /* 0x08 */
    u32 alpha;     /* 0x0C - `color.a` in 8.8 fixed point, ramps up to 0xFFFF */
    u32 advance;   /* 0x10 */
} TypewriterGlyph;

/* A text box that reveals one character every `charInterval` seconds
 * and fades each glyph in at `fadeSpeed`. Used for the Results and Save
 * screens' dialogue lines. */
typedef struct TypewriterText {
    u32 flags;                 /* 0x00 - TYPEWRITER_ACTIVE / TYPEWRITER_FINISHED */
    u8 pad04[4];               /* 0x04 */
    f32 x;                     /* 0x08 */
    f32 y;                     /* 0x0C */
    GXColor color;             /* 0x10 - new glyphs start with this color, alpha fading in */
    f32 charInterval;          /* 0x14 - seconds per revealed character */
    f32 fadeSpeed;             /* 0x18 - glyph alpha units (of 1.0) per second */
    FontAtlasContext *font;    /* 0x1C */
    const char *text;          /* 0x20 */
    u8 cellWidth;              /* 0x24 - the font's measureCellWidth */
    u8 cellHeight;             /* 0x25 - the font's measureCellHeight; quad height */
    u8 charSpacing;            /* 0x26 - probably the spacing between characters: defaults to cellWidth, callers set 0x12 or 0xA; nothing reads it */
    f32 timer;                 /* 0x28 */
    u16 textIndex;             /* 0x2C */
    u16 glyphCount;            /* 0x2E */
    TypewriterGlyph glyphs[1]; /* 0x30 - really CreateTypewriterText's `maxGlyphs` + the pending one */
} TypewriterText;

void DrawTypewriterText(TypewriterText *tw);
void UpdateTypewriterText(TypewriterText *tw, f32 dt);
BOOL IsTypewriterTextFinished(TypewriterText *tw);
void SetTypewriterTextFadeSpeed(TypewriterText *tw, f32 fadeSpeed);
void SetTypewriterTextCharInterval(TypewriterText *tw, f32 charInterval);
void SetTypewriterTextColor(TypewriterText *tw, u32 rgba);
void SetTypewriterTextCharSpacing(TypewriterText *tw, u8 value);
void SetTypewriterTextFont(TypewriterText *tw, s32 fontId);
void SetTypewriterTextPosition(TypewriterText *tw, f32 x, f32 y);
void SetTypewriterTextString(TypewriterText *tw, const char *text);
void DestroyTypewriterText(TypewriterText *tw);
TypewriterText *CreateTypewriterText(s32 maxGlyphs);
struct ParticleEmitter;
struct TaskParticle;
s32 EaseParticleSize(struct ParticleEmitter *emitter, struct TaskParticle *particle, f32 dt);
s32 SpinParticleEaseOut(struct ParticleEmitter *unused, struct TaskParticle *particle, f32 dt);

#endif
