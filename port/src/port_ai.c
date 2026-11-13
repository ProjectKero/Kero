/* The audio interface for the port. The DMA side plays the blocks the game
 * hands it (MusyX's mix and the THP player's movie audio) at 32kHz, and the
 * streaming side decodes the disc's DTK music at 48kHz, as the AI hardware
 * does. Both go to Web Audio. The DMA callback runs once per block at the
 * rate the hardware would call it, since MusyX and the THP player pace
 * their mixing from it. */
#include <dolphin/ai.h>
#include <dolphin/os.h>
#include <emscripten.h>
#include <stdint.h>
#include <string.h>

#include "port.h"

#define DSP_RATE 32000
#define STREAM_RATE 48000
/* NTSC retraces per second, as a fraction. */
#define RETRACE_NUM 60000
#define RETRACE_DEN 1001

static AIDCallback sDmaCallback;
static uintptr_t sDmaStart;
static u32 sDmaLength;
static u64 sDmaBytesDue;
static BOOL sDmaRunning;
static u32 sDspRate = AI_SAMPLERATE_32KHZ;

/* Web Audio: frames are gathered into chunks and each chunk is scheduled
 * right after the one before it. The context starts once the page gets a
 * gesture (browsers keep audio off until then); audio made before that is
 * dropped. A chunk that would be scheduled too far ahead (the game running
 * faster than real time) is dropped too. */
EM_JS(void, PortAudioSubmit, (s32 stream, const s16 *frames, s32 count, s32 rate), {
    let audio = Module.keroAudio;
    if (!audio) {
        const ctx = new AudioContext();
        audio = Module.keroAudio = { ctx, next: [0, 0] };
        const resume = () => { if (ctx.state !== 'running') { ctx.resume(); } };
        for (const type of ['pointerdown', 'keydown', 'touchstart']) {
            window.addEventListener(type, resume, { capture: true });
        }
    }
    const ctx = audio.ctx;
    if (globalThis.keroAudioCapture) {
        const copy = new Int16Array(HEAP16.buffer, frames, count * 2).slice();
        globalThis.keroAudioCapture.push([stream, rate, copy]);
    }
    if (ctx.state !== 'running') {
        return;
    }
    const now = ctx.currentTime;
    let start = audio.next[stream];
    if (start < now + 0.03) {
        start = now + 0.06;
    } else if (start > now + 0.4) {
        return;
    }
    const buffer = ctx.createBuffer(2, count, rate);
    const left = buffer.getChannelData(0);
    const right = buffer.getChannelData(1);
    const base = frames >> 1;
    for (let i = 0; i < count; i++) {
        right[i] = HEAP16[base + 2 * i] / 32768;
        left[i] = HEAP16[base + 2 * i + 1] / 32768;
    }
    const source = ctx.createBufferSource();
    source.buffer = buffer;
    source.connect(ctx.destination);
    source.start(start);
    audio.next[stream] = start + count / rate;
});

#define CHUNK_FRAMES 1024

typedef struct AudioChunk {
    s16 frames[CHUNK_FRAMES * 2]; /* right, left */
    s32 count;
} AudioChunk;

static AudioChunk sChunks[2];

/* Queues `count` (right, left) frames on stream 0 (DMA) or 1 (DTK). */
static void QueueFrames(s32 stream, const s16 *frames, s32 count, s32 rate) {
    AudioChunk *chunk = &sChunks[stream];

    while (count > 0) {
        s32 n = CHUNK_FRAMES - chunk->count;

        if (n > count) {
            n = count;
        }
        memcpy(&chunk->frames[chunk->count * 2], frames, (size_t) n * 4);
        chunk->count += n;
        frames += n * 2;
        count -= n;
        if (chunk->count == CHUNK_FRAMES) {
            PortAudioSubmit(stream, chunk->frames, CHUNK_FRAMES, rate);
            chunk->count = 0;
        }
    }
}

void AIInit(u8 *stack) { (void) stack; }
/* The DMA start register holds a physical address: the hardware drops the
 * cached-segment bits, so callers may pass either form. Likewise here. */
void AIInitDMA(uintptr_t start_addr, u32 length) {
    if (start_addr >= OSBaseAddress && start_addr - OSBaseAddress < OSGetPhysicalMemSize()) {
        start_addr -= OSBaseAddress;
    }
    sDmaStart = start_addr;
    sDmaLength = length;
}
void AIStartDMA(void) { sDmaRunning = TRUE; }
void AIStopDMA(void) { sDmaRunning = FALSE; }
u32 AIGetDMAStartAddr(void) { return (u32) sDmaStart; }
u32 AIGetDMALength(void) { return sDmaLength; }
void AISetDSPSampleRate(u32 rate) { sDspRate = rate; }
u32 AIGetDSPSampleRate(void) { return sDspRate; }

AIDCallback AIRegisterDMACallback(AIDCallback callback) {
    AIDCallback prev = sDmaCallback;

    sDmaCallback = callback;
    return prev;
}

/* Disc streaming. The drive decodes nothing itself: it hands the AI 32-byte
 * DTK frames (a header byte per channel, then 28 bytes of left/right
 * nibbles), which the AI decodes and mixes at 48kHz. */
static PortStreamReader sStreamRead;
static void *sStreamFile;
static u32 sStreamStart;
static u32 sStreamEnd;
static u32 sStreamPos;
static BOOL sStreamStopAtEnd;
static BOOL sStreamPlaying;
static u8 sStreamVolLeft;
static u8 sStreamVolRight;
static s32 sStreamHist[2][2];
static u8 sStreamData[0x2000];
static u32 sStreamDataPos;
static u32 sStreamDataLength;
static s16 sStreamFrames[28 * 2];
static s32 sStreamFrameCount;
static s32 sStreamFrameNext;

void PortAiStartStream(PortStreamReader read, void *file, u32 offset, u32 length) {
    sStreamRead = read;
    sStreamFile = file;
    sStreamStart = offset;
    sStreamEnd = offset + length;
    sStreamPos = offset;
    sStreamStopAtEnd = FALSE;
    sStreamDataPos = sStreamDataLength = 0;
    sStreamFrameCount = sStreamFrameNext = 0;
    memset(sStreamHist, 0, sizeof(sStreamHist));
}

void PortAiStopStreamAtEnd(void) { sStreamStopAtEnd = TRUE; }

void PortAiCancelStream(void) { sStreamFile = NULL; }

void AISetStreamPlayState(u32 state) { sStreamPlaying = state != 0; }
u32 AIGetStreamPlayState(void) { return sStreamPlaying; }
void AISetStreamVolLeft(u8 vol) { sStreamVolLeft = vol; }
void AISetStreamVolRight(u8 vol) { sStreamVolRight = vol; }
u8 AIGetStreamVolLeft(void) { return sStreamVolLeft; }
u8 AIGetStreamVolRight(void) { return sStreamVolRight; }

/* One DTK sample: `bits` is the 4-bit code, `header` the channel's
 * filter (high nibble) and shift (low nibble). The history is kept with
 * six fraction bits. */
static s16 DecodeDtkSample(s32 bits, u8 header, s32 *hist) {
    s32 predicted;
    s32 sample;

    switch (header >> 4) {
    case 1:
        predicted = hist[0] * 0x3C;
        break;
    case 2:
        predicted = hist[0] * 0x73 - hist[1] * 0x34;
        break;
    case 3:
        predicted = hist[0] * 0x62 - hist[1] * 0x37;
        break;
    default:
        predicted = 0;
        break;
    }
    predicted = (predicted + 0x20) >> 6;
    if (predicted > 0x1FFFFF) {
        predicted = 0x1FFFFF;
    } else if (predicted < -0x200000) {
        predicted = -0x200000;
    }
    sample = ((((s16) (bits << 12)) >> (header & 0xF)) << 6) + predicted;
    hist[1] = hist[0];
    hist[0] = sample;
    sample >>= 6;
    if (sample > 0x7FFF) {
        sample = 0x7FFF;
    } else if (sample < -0x8000) {
        sample = -0x8000;
    }
    return (s16) sample;
}

/* Decodes the stream's next 32-byte frame into sStreamFrames. FALSE at the
 * end of a stream that does not loop. */
static BOOL NextStreamFrame(void) {
    const u8 *frame;
    s32 i;

    if (sStreamPos >= sStreamEnd) {
        if (sStreamStopAtEnd) {
            sStreamFile = NULL;
            return FALSE;
        }
        sStreamPos = sStreamStart;
    }
    if (sStreamDataPos + 32 > sStreamDataLength) {
        u32 want = sStreamEnd - sStreamPos;
        s32 got;

        if (want > sizeof(sStreamData)) {
            want = sizeof(sStreamData);
        }
        got = sStreamRead(sStreamFile, sStreamData, (s32) want, (s32) sStreamPos);
        if (got < 32) {
            sStreamFile = NULL;
            return FALSE;
        }
        sStreamDataPos = 0;
        sStreamDataLength = (u32) got & ~31u;
    }
    frame = &sStreamData[sStreamDataPos];
    sStreamDataPos += 32;
    sStreamPos += 32;
    for (i = 0; i < 28; i++) {
        s16 left = DecodeDtkSample(frame[4 + i] & 0xF, frame[0], sStreamHist[0]);
        s16 right = DecodeDtkSample(frame[4 + i] >> 4, frame[1], sStreamHist[1]);

        sStreamFrames[i * 2] = (s16) ((right * sStreamVolRight) >> 8);
        sStreamFrames[i * 2 + 1] = (s16) ((left * sStreamVolLeft) >> 8);
    }
    sStreamFrameCount = 28;
    sStreamFrameNext = 0;
    return TRUE;
}

/* Plays `count` 48kHz frames of the disc stream. */
static void PlayStream(s32 count) {
    while (count > 0 && sStreamFile != NULL) {
        s32 n;

        if (sStreamFrameNext == sStreamFrameCount && !NextStreamFrame()) {
            break;
        }
        n = sStreamFrameCount - sStreamFrameNext;
        if (n > count) {
            n = count;
        }
        QueueFrames(1, &sStreamFrames[sStreamFrameNext * 2], n, STREAM_RATE);
        sStreamFrameNext += n;
        count -= n;
    }
}

/* One retrace's worth of audio. Each DMA block that would start playing is
 * played, then the callback that sets up the block after it runs. */
void PortAiRetrace(void) {
    static u64 sStreamFramesDue;

    if (sStreamPlaying && sStreamFile != NULL) {
        sStreamFramesDue += (u64) STREAM_RATE * RETRACE_DEN;
        PlayStream((s32) (sStreamFramesDue / RETRACE_NUM));
        sStreamFramesDue %= RETRACE_NUM;
    }
    if (!sDmaRunning || sDmaLength == 0) {
        return;
    }
    sDmaBytesDue += (u64) (sDspRate == AI_SAMPLERATE_32KHZ ? DSP_RATE : STREAM_RATE) * 4 * RETRACE_DEN;
    while (sDmaBytesDue >= (u64) sDmaLength * RETRACE_NUM) {
        sDmaBytesDue -= (u64) sDmaLength * RETRACE_NUM;
        QueueFrames(0, OSPhysicalToCached(sDmaStart), (s32) (sDmaLength / 4),
                    sDspRate == AI_SAMPLERATE_32KHZ ? DSP_RATE : STREAM_RATE);
        if (sDmaCallback != NULL) {
            sDmaCallback();
        }
    }
}
