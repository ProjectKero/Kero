/* Shared declarations for the Wii build's SDK files (port/wii/src). */
#ifndef WII_H
#define WII_H

#include <dolphin/types.h>

/* wii_vi.c: reads the fps and resolution options. */
void WiiInitFrameRate(void);

/* wii_misc.c: draws frames into the left `scale` of the EFB's width, into
 * frame buffers that much narrower, which the VI stretches back out. Called
 * between ticks. WiiRenderFrameWidth is the frame buffers' width now. */
void WiiSetRenderWidthScale(f32 scale);
u16 WiiRenderFrameWidth(void);

/* wii_dvd.c: finds the player's disc image in the app's folder and opens it.
 * Shows an error and exits if there is none. */
void WiiOpenDisc(void);

/* wii_audio.c: the disc's music stream, decoded on a thread of its own and
 * mixed into each block of the DSP's output as it is queued. */
void WiiMusicStart(u32 discOffset, u32 length);
void WiiMusicStopAtEnd(void);
void WiiMusicCancel(void);

/* wii_dvd.c: reads part of the disc image for the music stream. */
s32 WiiReadMusic(void *addr, s32 length, u32 discOffset);

#endif
