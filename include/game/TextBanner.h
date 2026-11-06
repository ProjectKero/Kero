#ifndef GAME_TEXTBANNER_H
#define GAME_TEXTBANNER_H

#include <dolphin/types.h>
#include "game/CurveKey.h"
#include "game/Quads.h"
#include "game/TextureCacheEntry.h"

/* The banner animations SetTextBannerAnim knows. */
typedef enum TextBannerAnim {
    TEXT_BANNER_NONE = 0,
    TEXT_BANNER_FROG_IN = 1,        /* "FROG-IN!" */
    TEXT_BANNER_FROG_IN_ONE = 2,    /* "FROG-IN-ONE!" */
    TEXT_BANNER_OB = 3,             /* "OB" */
    TEXT_BANNER_GIVE_UP = 4,        /* "GIVE UP" */
    TEXT_BANNER_COURSE_NUMBER = 10, /* + the course's number on its planet, 0-4 */
    TEXT_BANNER_RESULTS_PAIR = 15,  /* + place, after reasons 1 and 7 */
    TEXT_BANNER_RESULTS_PLACE = 17, /* + place, 0-3 */
    TEXT_BANNER_PLANET_TITLE = 21   /* + GetCoursePlanetIndex() */
} TextBannerAnim;

/* A word that animates onto the screen one letter at a time. Each glyph is
 * a set of 5 curve channels: the letter's position, then its 4 corners. */
typedef struct TextBanner {
    f32 elapsed;      /* 0x00: seconds since the animation started */
    f32 posScale;     /* 0x04: scales the glyph positions */
    f32 quadScale;    /* 0x08: scales the glyph corners */
    u8 pad0C[4];
    f32 x;            /* 0x10: anchor */
    f32 y;            /* 0x14 */
    u16 capacity;     /* 0x18: always 25 */
    u16 count;        /* 0x1A */
    u16 anim;         /* 0x1C: TextBannerAnim */
    CurveChannel *glyphs[25]; /* 0x20 */
    u8 pad84[4];
} TextBanner; /* size 0x88 */

void DrawTextBanner(TextBanner *banner, TextureCacheEntry *texture, FloatUvUvCorners *uvRects, s32 quadCount, f32 depth);
s32 IsTextBannerActive(TextBanner *banner);
s32 IsTextBannerFinished(TextBanner *banner);
void EvaluateTextBannerCorners(TextBanner *banner, f32 *out);
void AdvanceTextBanner(TextBanner *banner, f32 dt);
void SetTextBannerAnchor(TextBanner *banner, f32 x, f32 y);
BOOL AddTextBannerGlyph(TextBanner *banner, CurveChannel *glyph);
s32 GetTextBannerAnim(TextBanner *banner);
void SetTextBannerAnim(TextBanner *banner, s32 anim, s32 vs);
void FreeTextBanner(TextBanner *banner);
TextBanner *AllocTextBanner(void);

#endif
