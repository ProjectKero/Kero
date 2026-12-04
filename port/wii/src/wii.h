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

/* wii_course_dl.c: has the GPU run a display list (32-byte aligned,
 * `size` bytes, flushed from the CPU's cache) where the game would have
 * sent the same primitive itself, sending pending state first as GXBegin
 * does. */
void WiiCallDisplayList(const void *list, u32 size);

/* wii_model_dl.c: puts display lists in place of the game's model streams.
 * Called once, before the game starts. */
void WiiInitModelLists(void);

#endif
