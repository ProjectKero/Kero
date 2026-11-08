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

/* port_input.c: steps the keyboard's stick axes; called every browser frame. */
void PortUpdateKeySticks(void);

/* port_vi.c: lets one frame go by (the browser presents and time passes). */
void PortIdleTick(void);

/* port_dvd.c: completes DVD reads queued as asynchronous. */
void PortRunPendingCallbacks(void);

void PortLog(const char *fmt, ...);
double PortQueryNumber(const char *name, double fallback);
void PortInitOptions(void);
void PortAiRetrace(void);

/* port_widescreen.c: picks this frame's shape. */
void PortUpdateWidescreen(void);

/* port_dsp.c: runs a DSP interrupt raised while interrupts were off. */
void PortDspInterrupt(void);

/* port_ai.c: disc audio streaming, fed by port_dvd.c. */
typedef s32 (*PortStreamReader)(void *file, void *addr, s32 length, s32 offset);
void PortAiStartStream(PortStreamReader read, void *file, u32 offset, u32 length);
void PortAiStopStreamAtEnd(void);
void PortAiCancelStream(void);

#endif
