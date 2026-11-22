/* Sound for the Wii build: the SDK's AI, AR, ARQ and DSP libraries, and the
 * game's music.
 *
 * MusyX runs as it does on the GameCube, its own microcode on the DSP. The
 * Wii has no ARAM: the DSP reads the sample banks out of main memory, so
 * "ARAM" is a block of MEM2, and ARAM addresses are its physical addresses.
 *
 * The GameCube streams the music from the disc through the AI, which the
 * Wii can't do for a game started from the Homebrew Channel. A thread reads
 * the music file out of the disc image ahead of time and decodes it
 * (port_dtk.c), and each block of the DSP's output gets the music mixed in
 * as it is queued to play. */
#include <dolphin/ai.h>
#include <dolphin/ar.h>
#include <dolphin/arq.h>
#include <dolphin/dsp.h>
#include <dolphin/os.h>
#include <dolphin/os/OSThread.h>
#include <malloc.h>
#include <string.h>

#include "port.h"
#include "wii.h"
#include "wii_sys.h"

/* --- AI ------------------------------------------------------------------- */

static AIDCallback sDmaCallback;
static u32 sDspRate = AI_SAMPLERATE_32KHZ;
static u32 sDmaStart;
static u32 sDmaLength;

static void MixMusic(s16 *block, u32 frames);

void AIInit(u8 *stack) {
    (void) stack;
    WiiAudioInit();
    WiiAudioSetRate32k(TRUE);
}

/* What the AI plays: a copy of each block the game queued, with the music
 * mixed in. The music never goes into the game's own blocks, so a block the
 * DSP didn't get round to redrawing can't carry it into the next lap. */
#define OUT_BLOCKS 4
#define OUT_BLOCK_SIZE 0x280

static s16 sOutBlocks[OUT_BLOCKS][OUT_BLOCK_SIZE / sizeof(s16)] ATTRIBUTE_ALIGN(32);
static u32 sOutIndex;
static BOOL sInDmaCallback;

/* Copies the block last queued, mixes the music in and hands it to the AI.
 * The block is the one after the block playing now, finished by then. */
static void QueueBlock(void) {
    s16 *block = OSPhysicalToCached(sDmaStart);
    s16 *out;

    if (sDspRate != AI_SAMPLERATE_32KHZ || sDmaLength > OUT_BLOCK_SIZE) {
        WiiAudioInitDMA(sDmaStart, sDmaLength);
        return;
    }
    out = sOutBlocks[sOutIndex];
    sOutIndex = (sOutIndex + 1) % OUT_BLOCKS;
    DCInvalidateRange(block, sDmaLength);
    memcpy(out, block, sDmaLength);
    MixMusic(out, sDmaLength / 4);
    DCFlushRange(out, sDmaLength);
    WiiAudioInitDMA(OSCachedToPhysical(out), sDmaLength);
}

/* The block queued from inside the game's callback goes to the AI at once:
 * the callback goes on to run the whole synth, and a block handed over only
 * after that can miss its slot, so the AI plays the last block again.
 * While a movie plays, its player's callback runs the game's, then queues a
 * block of its own with the game's sound mixed into it, and only fills it
 * after queueing it. Only that last block is the real one, so while
 * callbacks queue two, the block goes to the AI once the callback is done,
 * as the last block written to the registers would on the GameCube. */
static u32 sQueuedInCallback;
static BOOL sTwoPerCallback;

static void DmaCallback(void) {
    sInDmaCallback = TRUE;
    sQueuedInCallback = 0;
    if (sDmaCallback != NULL) {
        sDmaCallback();
    }
    sInDmaCallback = FALSE;
    if (sQueuedInCallback > 1 || (sTwoPerCallback && sQueuedInCallback == 1)) {
        QueueBlock();
    }
    sTwoPerCallback = sQueuedInCallback > 1;
}

AIDCallback AIRegisterDMACallback(AIDCallback callback) {
    BOOL enabled = OSDisableInterrupts();
    AIDCallback previous = sDmaCallback;

    sDmaCallback = callback;
    WiiAudioSetDMACallback(DmaCallback);
    OSRestoreInterrupts(enabled);
    return previous;
}

/* Takes the address as the AI does: physical, whatever was given. */
void AIInitDMA(u32 start_addr, u32 length) {
    sDmaStart = start_addr & 0x3FFFFFFF;
    sDmaLength = length;
    if (!sInDmaCallback || (sQueuedInCallback++ == 0 && !sTwoPerCallback)) {
        QueueBlock();
    }
}

void AIStartDMA(void) { WiiAudioStartDMA(); }
void AIStopDMA(void) { WiiAudioStopDMA(); }
u32 AIGetDMAStartAddr(void) { return sDmaStart; }
u32 AIGetDMALength(void) { return sDmaLength; }

void AISetDSPSampleRate(u32 rate) {
    sDspRate = rate;
    WiiAudioSetRate32k(rate == AI_SAMPLERATE_32KHZ);
}

u32 AIGetDSPSampleRate(void) { return sDspRate; }

/* --- The music --------------------------------------------------------------- */

/* Decoded music, (left, right) at 48kHz: well over a second, so music
 * read from the drive keeps playing while the game's own reads move the
 * drive's head away. */
#define MUSIC_RING_FRAMES 65536

/* In MEM2, as only the CPU touches it; MEM1 is the game's. */
static s16 (*sMusicRing)[2];
/* Frames written and read, counted from the start: the ring holds
 * sMusicWritten - sMusicRead of them. */
static volatile u32 sMusicWritten;
static volatile u32 sMusicRead;
/* Where in the current 48kHz frame the 32kHz output is, in halves: each
 * output frame steps one and a half input frames. */
static u32 sMusicHalf;

static BOOL sMusicPlaying;
static u8 sMusicVolLeft;
static u8 sMusicVolRight;

/* What the decoder thread is streaming. A new stream bumps the generation,
 * so the decoder drops whatever it was in the middle of. */
static volatile u32 sStreamGeneration;
static volatile BOOL sStreamActive;
static volatile BOOL sStreamStopAtEnd;
static u32 sStreamStart;
static u32 sStreamEnd;

static OSThread sMusicThread;
static u8 sMusicStack[0x4000] ATTRIBUTE_ALIGN(32);
static OSThreadQueue sMusicWaiters;

void AISetStreamPlayState(u32 state) { sMusicPlaying = state != 0; }
u32 AIGetStreamPlayState(void) { return sMusicPlaying; }
void AISetStreamVolLeft(u8 vol) { sMusicVolLeft = vol; }
void AISetStreamVolRight(u8 vol) { sMusicVolRight = vol; }
u8 AIGetStreamVolLeft(void) { return sMusicVolLeft; }
u8 AIGetStreamVolRight(void) { return sMusicVolRight; }

static inline s16 Clamp16(s32 value) { return value > 0x7FFF ? 0x7FFF : value < -0x8000 ? -0x8000 : (s16) value; }

/* Adds `frames` of music at 32kHz to a block of (right, left) frames. */
static void MixMusic(s16 *block, u32 frames) {
    u32 i;

    if (!sMusicPlaying) {
        return;
    }
    for (i = 0; i < frames; i++) {
        u32 at = sMusicRead;
        s32 left;
        s32 right;

        /* The ring has run dry (the music is starting, or ended). */
        if (sMusicWritten - at < 2) {
            break;
        }
        if (sMusicHalf == 0) {
            left = sMusicRing[at % MUSIC_RING_FRAMES][0];
            right = sMusicRing[at % MUSIC_RING_FRAMES][1];
        } else {
            left = (sMusicRing[at % MUSIC_RING_FRAMES][0] + sMusicRing[(at + 1) % MUSIC_RING_FRAMES][0]) >> 1;
            right = (sMusicRing[at % MUSIC_RING_FRAMES][1] + sMusicRing[(at + 1) % MUSIC_RING_FRAMES][1]) >> 1;
        }
        sMusicHalf += 3;
        sMusicRead = at + (sMusicHalf >> 1);
        sMusicHalf &= 1;
        block[i * 2] = Clamp16(block[i * 2] + ((right * sMusicVolRight) >> 8));
        block[i * 2 + 1] = Clamp16(block[i * 2 + 1] + ((left * sMusicVolLeft) >> 8));
    }
    OSWakeupThread(&sMusicWaiters);
}

/* Reads and decodes the music ahead of the AI, a chunk at a time. */
static void *MusicMain(void *arg) {
    static u8 sChunk[0x2000] ATTRIBUTE_ALIGN(32);
    s32 hist[2][2];
    u32 generation = 0;
    u32 pos = 0;

    (void) arg;
    for (;;) {
        BOOL enabled = OSDisableInterrupts();
        s32 got;
        s32 i;
        u32 want;

        while (!sStreamActive || (generation == sStreamGeneration &&
                                  sMusicWritten - sMusicRead > MUSIC_RING_FRAMES - (sizeof(sChunk) / 32) * 28)) {
            OSSleepThread(&sMusicWaiters);
        }
        if (generation != sStreamGeneration) {
            generation = sStreamGeneration;
            pos = sStreamStart;
            memset(hist, 0, sizeof(hist));
        }
        OSRestoreInterrupts(enabled);

        if (pos >= sStreamEnd) {
            if (sStreamStopAtEnd) {
                sStreamActive = FALSE;
                continue;
            }
            pos = sStreamStart;
        }
        want = sStreamEnd - pos;
        if (want > sizeof(sChunk)) {
            want = sizeof(sChunk);
        }
        got = WiiReadMusic(sChunk, (s32) want, pos) & ~31;
        if (got <= 0) {
            sStreamActive = FALSE;
            continue;
        }
        pos += (u32) got;
        enabled = OSDisableInterrupts();
        if (generation == sStreamGeneration) {
            for (i = 0; i < got; i += 32) {
                s16 decoded[28][2];
                s32 j;

                PortDecodeDtkFrame(&sChunk[i], hist, decoded);
                for (j = 0; j < 28; j++) {
                    sMusicRing[(sMusicWritten + j) % MUSIC_RING_FRAMES][0] = decoded[j][0];
                    sMusicRing[(sMusicWritten + j) % MUSIC_RING_FRAMES][1] = decoded[j][1];
                }
                sMusicWritten += 28;
            }
        }
        OSRestoreInterrupts(enabled);
    }
    return NULL;
}

void WiiMusicStart(u32 discOffset, u32 length) {
    static BOOL sStarted;
    BOOL enabled;

    if (!sStarted) {
        u8 *lo = (u8 *) (((u32) WiiArena2Lo() + 31) & ~31u);

        sStarted = TRUE;
        sMusicRing = (s16 (*)[2]) lo;
        WiiSetArena2Lo(lo + MUSIC_RING_FRAMES * sizeof(sMusicRing[0]));
        OSInitThreadQueue(&sMusicWaiters);
        OSCreateThread(&sMusicThread, MusicMain, NULL, sMusicStack + sizeof(sMusicStack), sizeof(sMusicStack), 2,
                       OS_THREAD_ATTR_DETACH);
        OSResumeThread(&sMusicThread);
    }
    enabled = OSDisableInterrupts();
    sStreamStart = discOffset;
    sStreamEnd = discOffset + length;
    sStreamStopAtEnd = FALSE;
    sStreamGeneration++;
    sStreamActive = TRUE;
    sMusicRead = sMusicWritten;
    sMusicHalf = 0;
    OSWakeupThread(&sMusicWaiters);
    OSRestoreInterrupts(enabled);
}

void WiiMusicStopAtEnd(void) { sStreamStopAtEnd = TRUE; }

void WiiMusicCancel(void) {
    BOOL enabled = OSDisableInterrupts();

    sStreamActive = FALSE;
    sStreamGeneration++;
    sMusicRead = sMusicWritten;
    OSRestoreInterrupts(enabled);
}

/* --- ARAM ------------------------------------------------------------------- */

#define ARAM_SIZE 0x1000000

static u8 *sAram;

/* The physical address of the stand-in ARAM. */
static u32 AramBase(void) { return OSCachedToPhysical(sAram); }

u32 ARInit(u32 *stack_index_addr, u32 num_entries) {
    (void) stack_index_addr;
    (void) num_entries;
    if (sAram == NULL) {
        sAram = memalign(32, ARAM_SIZE);
    }
    return AramBase();
}

u32 ARGetBaseAddress(void) { return AramBase(); }

/* MusyX treats ARAM's size as the address past its end, as it is on the
 * GameCube, where ARAM starts at 0. */
u32 ARGetSize(void) { return AramBase() + ARAM_SIZE; }

/* A main memory address, given either way: physical or cached. */
static void *MainMemory(u32 addr) { return addr >= 0x80000000 ? (void *) addr : OSPhysicalToCached(addr); }

void ARQInit(void) {}

u32 ARQGetChunkSize(void) { return 0x1000; }

/* Copies at once. The DSP reads ARAM from main memory, so the copy is
 * flushed out of the CPU's cache. */
void ARQPostRequest(ARQRequest *request, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length,
                    ARQCallback callback) {
    void *from;
    void *to;

    (void) owner;
    (void) priority;
    if (type == ARQ_TYPE_MRAM_TO_ARAM) {
        from = MainMemory(source);
        to = OSPhysicalToCached(dest);
    } else {
        from = OSPhysicalToCached(source);
        to = MainMemory(dest);
    }
    DCInvalidateRange(from, length);
    memcpy(to, from, length);
    DCFlushRange(to, length);
    if (callback != NULL) {
        callback((u32) request);
    }
}

/* --- DSP ---------------------------------------------------------------------- */

typedef struct DspTaskLink {
    DSPTaskInfo *task;
    WiiDspTask wii;
} DspTaskLink;

static DspTaskLink sDspTasks[4];

void DSPInit(void) { WiiDspInit(); }
BOOL DSPCheckInit(void) { return TRUE; }

DSPTaskInfo *DSPAddTask(DSPTaskInfo *task) {
    DspTaskLink *link = NULL;
    u32 i;

    for (i = 0; i < sizeof(sDspTasks) / sizeof(sDspTasks[0]); i++) {
        if (sDspTasks[i].task == NULL || sDspTasks[i].task == task) {
            link = &sDspTasks[i];
            break;
        }
    }
    if (link == NULL) {
        OSPanic(__FILE__, __LINE__, "Too many DSP tasks");
    }
    link->task = task;
    link->wii.priority = task->priority;
    link->wii.flags = task->flags;
    link->wii.iramMem = task->iram_mmem_addr;
    link->wii.iramLength = task->iram_length;
    link->wii.iramAddr = task->iram_addr;
    link->wii.dramMem = task->dram_mmem_addr;
    link->wii.dramLength = task->dram_length;
    link->wii.dramAddr = task->dram_addr;
    link->wii.initVector = task->dsp_init_vector;
    link->wii.resumeVector = task->dsp_resume_vector;
    link->wii.initCallback = task->init_cb;
    link->wii.resumeCallback = task->res_cb;
    link->wii.doneCallback = task->done_cb;
    link->wii.requestCallback = task->req_cb;
    link->wii.owner = task;
    WiiDspAddTask(&link->wii);
    return task;
}

DSPTaskInfo *DSPCancelTask(DSPTaskInfo *task) { return task; }

u32 DSPCheckMailToDSP(void) { return WiiDspCheckMailTo(); }
u32 DSPCheckMailFromDSP(void) { return WiiDspCheckMailFrom(); }
u32 DSPReadMailFromDSP(void) { return WiiDspReadMailFrom(); }
u32 DSPReadCPUToDSPMbox(void) { return WiiDspReadCPUToDSPMbox(); }
void DSPSendMailToDSP(u32 mail) { WiiDspSendMailTo(mail); }
void DSPAssertInt(void) { WiiDspAssertInt(); }
u32 DSPGetDMAStatus(void) { return WiiDspDMAStatus(); }
void DSPReset(void) { WiiDspReset(); }
void DSPHalt(void) { WiiDspHalt(); }
