#ifndef _GAME_MESSAGE
#define _GAME_MESSAGE

#include <dolphin/types.h>

/* Localized disc-error message strings: [language][msgType][line], null =
 * no line at that slot. msgType has a 5th slot (a generic fatal-error
 * message) that PollForResetOrDiscError's switch never reaches. Confirmed
 * via real string contents (Japanese/English/Spanish/French/German/
 * Italian) extracted directly from the retail DOL - see MessageStrings.c. */
extern char* g_sysMessageStringTable[6][5][5];

void* MaybeGetMessageBuffer(s32 a);
void* MaybeSetMessageBuffer(s32 a);
void MaybeBindMessageTexture(s32 texId);
void MaybeResetMessageBuffers(void);
void MaybeFlushMessageRingSegment1(void);
void MaybeFlushMessageRingSegment2(void);

/* Draws one line of localized text: measures the string against a global
 * font resource (glyph widths/kerning), sets up GX render state, then
 * converts x/y/c to floats and passes them (plus the string, its measured
 * width data, and the trailing -1) to a final render call. x=176 and c=18
 * are constant across all 5 calls per message; y steps by 0x18 (24px) per
 * line - consistent with y being a per-line vertical position, but the
 * exact meaning of c (size? depth? scale?) and the trailing -1 (flags?
 * color? "use default") are unconfirmed guesses, not verified. */
void DrawMessageLine(s32 x, s32 y, s32 c, s8* line, s32 colorInt);

#endif
