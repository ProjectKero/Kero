/* The Wii build's two halves meet here. The files that give the game its
 * SDK (wii_os.c, wii_vi.c and the rest) see the game's own SDK headers;
 * wii_sys.c sees libogc's. The two sets of headers can't be used together
 * (both declare PADStatus, BOOL and more), so this interface uses only
 * standard C types. */
#ifndef WII_SYS_H
#define WII_SYS_H

#include <stdint.h>

/* --- Startup (wii_sys.c) ------------------------------------------------ */

/* Brings up video, the controllers, the SD card and USB storage. */
void WiiSysInit(const char *argv0);
/* Writes a line to the log file next to the game, and to a USB Gecko or
 * Dolphin's log if there is one. */
void WiiSysLog(const char *line);
/* Shows `message` on screen and waits for the player to leave. */
void WiiSysFatal(const char *message);
/* Leaves the game for the Homebrew Channel (or whatever started it). */
void WiiSysExit(void);
/* The folder the game was started from ("sd:/apps/kero"), or NULL. */
const char *WiiSysAppFolder(void);

/* --- Threads ------------------------------------------------------------ */

typedef uint32_t WiiThread;
typedef uint32_t WiiQueue;

#define WII_THREAD_NONE 0xFFFFFFFFu

/* Priorities are libogc's: 0 is the lowest, 127 the highest. */
int WiiThreadCreate(WiiThread *thread, void *(*entry)(void *), void *arg, void *stackBase, uint32_t stackSize,
                    int priority);
WiiThread WiiThreadSelf(void);
void WiiThreadSuspend(WiiThread thread);
void WiiThreadResume(WiiThread thread);
void WiiThreadSetPriority(WiiThread thread, int priority);
void WiiThreadYield(void);

WiiQueue WiiQueueCreate(void);
/* Blocks the calling thread on `queue` until WiiQueueWakeAll. Safe to call
 * with interrupts off; they stay off for the thread when it wakes. */
void WiiQueueSleep(WiiQueue queue);
void WiiQueueWakeAll(WiiQueue queue);

/* Runs fn(arg) on the interrupt thread: the highest-priority thread, with
 * interrupts off, as soon as the current interrupt returns. The game's
 * interrupt callbacks run there rather than in the interrupt itself, so
 * they can use the FPU as freely as on the GameCube. Safe to call from an
 * interrupt. */
void WiiDefer(void (*fn)(void *), void *arg);

/* --- Time and memory ------------------------------------------------------ */

/* The time base: 60.75MHz on the Wii. */
uint64_t WiiTime(void);

void *WiiArena1Lo(void);
void *WiiArena1Hi(void);
void WiiSetArena1Lo(void *lo);
void WiiSetArena1Hi(void *hi);
void *WiiArena2Lo(void);
void *WiiArena2Hi(void);
void WiiSetArena2Lo(void *lo);

/* --- Interrupts (for the SDK's GX library) -------------------------------- */

/* `id` and `mask` use the SDK's numbering (__OS_INTERRUPT_*). The handler
 * runs in the interrupt itself. */
typedef void (*WiiIrqHandler)(int16_t id, void *context);
WiiIrqHandler WiiSetIrqHandler(int16_t id, WiiIrqHandler handler);
void WiiUnmaskIrqs(uint32_t mask);
void WiiMaskIrqs(uint32_t mask);

/* --- Video ---------------------------------------------------------------- */

/* `mode` is a GXRenderModeObj; the console's own progressive or interlaced
 * setting is applied to it. */
void WiiVideoConfigure(const void *mode);
void WiiVideoSetNextFramebuffer(void *xfb);
void WiiVideoFlush(void);
void WiiVideoSetBlack(int black);
void WiiVideoWaitVSync(void);
uint32_t WiiVideoRetraceCount(void);
uint32_t WiiVideoNextField(void);
/* VI_NTSC, VI_PAL, VI_MPAL or VI_EURGB60, as the SDK numbers them. */
uint32_t WiiVideoTvFormat(void);
/* Whether the console is set to 16:9. */
int WiiVideoWidescreen(void);
int WiiVideoProgressive(void);
/* Called on the interrupt thread after each retrace. */
void WiiVideoSetRetraceCallback(void (*callback)(uint32_t retraceCount));

/* --- Controllers ------------------------------------------------------------ */

/* Reads the four controller ports into `status` (four PADStatus records,
 * as the SDK lays them out). A Wii Remote with a Classic Controller, or on
 * its own held sideways, stands in for a GameCube controller on its port. */
void WiiPadRead(void *status);
void WiiPadReset(uint32_t mask);
void WiiPadMotor(int32_t chan, uint32_t command);
/* Whether the player asked to leave (the Wii Remote's HOME button). */
int WiiHomePressed(void);
int WiiResetPressed(void);
int WiiPowerPressed(void);

/* --- Audio ----------------------------------------------------------------- */

/* The AI's DMA side. `start` is a physical address. The callback runs on the
 * interrupt thread as each block starts playing. */
void WiiAudioInit(void);
void WiiAudioInitDMA(uint32_t start, uint32_t length);
void WiiAudioStartDMA(void);
void WiiAudioStopDMA(void);
uint32_t WiiAudioDMAStart(void);
void WiiAudioSetRate32k(int rate32k);
void WiiAudioSetDMACallback(void (*callback)(void));

/* The DSP. The task record mirrors the SDK's DSPTaskInfo; its callbacks run
 * on the interrupt thread. */
typedef struct WiiDspTask WiiDspTask;
struct WiiDspTask {
    uint32_t state;
    uint32_t priority;
    uint32_t flags;
    void *iramMem;
    uint32_t iramLength;
    uint32_t iramAddr;
    void *dramMem;
    uint32_t dramLength;
    uint32_t dramAddr;
    uint16_t initVector;
    uint16_t resumeVector;
    void (*initCallback)(void *task);
    void (*resumeCallback)(void *task);
    void (*doneCallback)(void *task);
    void (*requestCallback)(void *task);
    /* The SDK task this one stands for, passed to its callbacks. */
    void *owner;
};
void WiiDspInit(void);
void WiiDspAddTask(WiiDspTask *task);
uint32_t WiiDspCheckMailTo(void);
uint32_t WiiDspCheckMailFrom(void);
uint32_t WiiDspReadMailFrom(void);
void WiiDspSendMailTo(uint32_t mail);
uint32_t WiiDspReadCPUToDSPMbox(void);
void WiiDspAssertInt(void);
uint32_t WiiDspDMAStatus(void);
void WiiDspReset(void);
void WiiDspHalt(void);

/* The disc drive: whether a disc can be read, and its first 32 bytes; reads
 * any part of it, returning the count read or -1. */
int WiiDriveOpen(void *id32);
int32_t WiiDriveRead(void *addr, int32_t length, uint32_t offset);

/* The memory card in slot A, through the system's card library. Results
 * are the SDK's CARD_RESULT codes; entries are 64-byte CARDDirs. */
int32_t WiiCardProbe(int32_t *memSize, int32_t *sectorSize);
int32_t WiiCardMount(void);
int32_t WiiCardUnmount(void);
int32_t WiiCardFormat(void);
int32_t WiiCardGetEntry(int32_t fileNo, void *entry);
int32_t WiiCardSetEntry(int32_t fileNo, void *entry);
int32_t WiiCardFreeBlocks(uint32_t *blocks);
int32_t WiiCardCreate(const char *name, uint32_t size, int32_t *fileNo);
int32_t WiiCardDelete(const char *name);
int32_t WiiCardTransfer(const char *name, void *buf, uint32_t length, uint32_t offset, int write);

#endif
