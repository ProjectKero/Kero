/* Shared declarations for the port's SDK layer (port/src). */
#ifndef KERO_PORT_INTERNAL_H
#define KERO_PORT_INTERNAL_H

#include <dolphin/types.h>

/* port_os.c: the fiber scheduler. */
void PortInitThreads(void);
BOOL PortOnMainThread(void);
void PortBlockOn(const void *obj);
void PortWakeAll(const void *obj);
void PortYield(void);
/* A busy-poll in a background thread: waits for the next frame. */
void PortPollPoint(void);
void PortWakePollers(void);

/* port_input.c: steps the keyboard's stick axes; called every frame. */
void PortUpdateKeySticks(void);

/* port_vi.c: lets one frame go by. */
void PortIdleTick(void);

/* port_interp.c: frames between the game's ticks. RecordTick keeps where
 * the cameras, actors and animations are as a tick starts; Blend moves them
 * `alpha` (SetAlpha) of the way from there to where they are now, for one
 * frame's drawing, and Restore puts them back. Forget drops the record, so
 * the next frame is drawn as it stands. */
void PortInterpRecordTick(void);
void PortInterpForget(void);
void PortInterpSetAlpha(f32 alpha);
void PortInterpBlend(void);
void PortInterpRestore(void);

/* port_dvd.c: completes DVD reads queued as asynchronous. */
void PortRunPendingCallbacks(void);

void PortLog(const char *fmt, ...);
void PortInitOptions(void);
void PortAiRetrace(void);

/* port_widescreen.c: picks this frame's shape. */
void PortUpdateWidescreen(void);
/* Draws every frame into the top `scale` of the frame's height, for a copy
 * that stretches it back out (1, the default, draws the whole height). Set
 * between frames. */
void PortSetRenderHeightScale(f32 scale);

/* The screen underneath port_widescreen.c, as widths relative to 4:3 (1 for
 * 4:3 or narrower). PortScreenWidth is the screen's own shape (the window's,
 * or the TV's). PortFrameWidth sets this frame up to fill the screen and
 * gives the shape it is drawn at. PortPresentWidth shows only the middle
 * `fraction` of the frame's width, with black at the sides. */
f32 PortScreenWidth(void);
f32 PortFrameWidth(void);
void PortPresentWidth(f32 fraction);

/* port_dsp.c: runs a DSP interrupt raised while interrupts were off. */
void PortDspInterrupt(void);

/* port_dtk.c: decodes one 32-byte frame of the disc's streamed music into
 * 28 (left, right) samples. `hist` is each channel's decoder history, zero
 * at the start of a stream. */
void PortDecodeDtkFrame(const u8 *frame, s32 hist[2][2], s16 out[28][2]);

/* port_ai.c: disc audio streaming, fed by port_dvd.c. */
typedef s32 (*PortStreamReader)(void *file, void *addr, s32 length, s32 offset);
void PortAiStartStream(PortStreamReader read, void *file, u32 offset, u32 length);
void PortAiStopStreamAtEnd(void);
void PortAiCancelStream(void);

/* The platform underneath (port/src/native/platform_native.c). */

/* A clock in milliseconds. */
double PortNowMs(void);
/* Waits until PortNowMs() reaches `dueMs` or a little before. */
void PortSleepUntil(double dueMs);
/* Writes one line to the console and to kero.log next to the program. */
void PortLogLine(const char *line);
/* Shows the player an error the game can't go on from. */
void PortShowError(const char *message);
/* A number option (the environment variable KERO_NAME=value), or
 * `fallback`. A bare option means 1. */
double PortQueryNumber(const char *name, double fallback);
/* The buttons the autopress option names (A, B, X, Y, START), as PAD bits. */
s32 PortAutopressButtons(void);
/* Picks a starting window size that fits on the screen, title bar and all,
 * and where to put it. */
void PortChooseWindow(s32 *x, s32 *y, u32 *width, u32 *height);
/* Makes Alt+Enter and F11 switch between a window and fullscreen. */
void PortWatchFullscreenKeys(void);
/* Opens the player's disc image, asking for one if none was given or
 * remembered. Exits if the player gives up. */
void PortOpenDisc(void);
/* The length of the disc file at `path`, with its offset in the image stored
 * at `offset`, or -1 if the disc has no such file. */
s32 PortDiscFind(const char *path, u32 *offset);
/* Reads `length` bytes at `offset` in the disc image into `addr`. Returns the
 * count read, or -1. */
s32 PortDiscRead(void *addr, s32 length, u32 offset);
/* Handles the command line before anything starts. Returns an exit code
 * to stop with, or -1 to go on. */
s32 PortPlatformArgs(int argc, char **argv);
/* Plays `count` (right, left) frames at `rate` on stream 0 (DMA) or 1 (DTK). */
void PortAudioSubmit(s32 stream, const s16 *frames, s32 count, s32 rate);

/* Fibers: each OSThread runs on one (port_os.c). */
typedef struct PortFiber PortFiber;
typedef void (*PortFiberEntry)(void *arg);
/* The fiber for the context that is running now. */
PortFiber *PortFiberFromCurrent(void);
PortFiber *PortFiberCreate(PortFiberEntry entry, void *arg);
/* Starts `fiber` over at its entry; a finished thread's slot is reused. */
void PortFiberReset(PortFiber *fiber, PortFiberEntry entry, void *arg);
void PortFiberSwap(PortFiber *from, PortFiber *to);

#endif
