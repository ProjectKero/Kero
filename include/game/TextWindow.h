#ifndef GAME_TEXTWINDOW_H
#define GAME_TEXTWINDOW_H

#include <dolphin/types.h>
#include "game/Font.h"
#include "game/RenderPipeline.h"
#include "game/Movie.h"

/* One timed subtitle of a text window's script: `line1` (and `line2`, or
 * NULL) is shown while the window's elapsed tick count is in
 * [startTick, endTick). A startTick of 9999 ends the script. */
typedef struct TextScrollEntry {
    u16 startTick;
    u16 endTick;
    char *line1;
    char *line2;
} TextScrollEntry;

/* A two-line subtitle window driven by a TextScrollEntry script
 * (CreateTextWindow allocates it; UpdateTextWindowScript lays out the
 * current entry; DrawTextWindow draws it). */
typedef struct TextWindowState {
    FontAtlasContext *atlas;       /* 0x000 - set by SetTextWindowBuffer */
    s32 elapsedTicks;              /* 0x004 - copied from the video player's tick counter each update */
    TextScrollEntry *script;       /* 0x008 - current entry */
    s16 line1Y;                    /* 0x00C */
    s16 line2Y;                    /* 0x00E */
    s16 line1Width;                /* 0x010 - box width line 1 is centered in */
    s16 line2Width;                /* 0x012 */
    s16 line1GlyphCount;           /* 0x014 - 0 until the current entry is laid out */
    s16 line1X;                    /* 0x016 - centering offset */
    GlyphMetric line1Glyphs[64];   /* 0x018 */
    DrawGlyphParams line1Params;   /* 0x198 */
    s16 line2GlyphCount;           /* 0x1A4 */
    s16 line2X;                    /* 0x1A6 */
    GlyphMetric line2Glyphs[64];   /* 0x1A8 */
    DrawGlyphParams line2Params;   /* 0x328 */
} TextWindowState; /* size 0x334 */

/* The subtitle scripts CreateTextWindow plays, by script set and language:
 * g_subtitleScripts[set][language - 1] for languages 1-5 (English, Spanish,
 * French, German, Italian). English is not subtitled, so its slot is NULL.
 * The set is the movie's index in g_moviePaths; movies 0-21 have scripts,
 * 22-31 none. The scripts themselves are in game/TextWindow.c. */
extern void *g_subtitleScripts[32][5];
void InitFontAndBootImages(void);
void DrawTextWindow(TextWindowState *window);
void UpdateTextWindowScript(TextWindowState *window, Movie *movie);

TextWindowState *CreateTextWindow(s32 msgSet, s32 language, s32 line1Y, s32 line1Width, s32 line2Y, s32 line2Width);

struct TextWindowState;

void DestroyTextWindow(struct TextWindowState *ptr);

void SetTextWindowBuffer(TextWindowState *window, s32 fontId);

#endif
