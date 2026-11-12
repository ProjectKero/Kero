/* The browser side of the port: what port.h's platform functions do on the
 * page, through Emscripten. */
#include <emscripten.h>
#include <emscripten/fiber.h>
#include <stdlib.h>

#include "../port.h"

double PortNowMs(void) { return emscripten_get_now(); }

void PortSleepUntil(double dueMs) { (void) dueMs; }

void PortLogLine(const char *line) { emscripten_log(EM_LOG_CONSOLE, "%s", line); }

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

/* The length of the disc file at `path`, with its offset in the image stored
 * at `offset`, or -1 if the disc has no such file. */
EM_JS(s32, PortDiscFind, (const char *path, u32 *offset), {
    const entry = Module.keroDisc.files[UTF8ToString(path)];
    if (!entry) {
        return -1;
    }
    HEAPU32[offset >> 2] = entry.offset;
    return entry.length;
});

/* Reads `length` bytes at `offset` in the disc image into `addr`. Returns the
 * count read, or -1. */
EM_ASYNC_JS(s32, PortDiscRead, (void *addr, s32 length, u32 offset), {
    try {
        const data = await Module.keroDisc.file.slice(offset, offset + length).arrayBuffer();
        HEAPU8.set(new Uint8Array(data), addr);
        return data.byteLength;
    } catch (e) {
        return -1;
    }
});

EM_JS(s32, PortAutopressButtons, (void), {
    const want = new URLSearchParams(location.search).get('autopress');
    if (!want) {
        return 0;
    }
    const buttons = { A: 0x100, B: 0x200, X: 0x400, Y: 0x800, START: 0x1000 };
    let mask = 0;
    for (const name of want.toUpperCase().split(',')) {
        mask |= buttons[name] || 0;
    }
    return mask;
});

/* A number from the page URL's query string (?name=value), or `fallback`. */
EM_JS(double, PortQueryNumber, (const char *name, double fallback), {
    const value = new URLSearchParams(location.search).get(UTF8ToString(name));
    if (value === null) {
        return fallback;
    }
    const number = parseFloat(value);
    return isNaN(number) ? 1 : number;
});

#define PORT_C_STACK_SIZE (512 * 1024)
#define PORT_ASYNCIFY_STACK_SIZE (256 * 1024)

struct PortFiber {
    emscripten_fiber_t fiber;
    void *cStack;
    void *asyncifyStack;
};

PortFiber *PortFiberFromCurrent(void) {
    static PortFiber sMain;
    static char sMainAsyncifyStack[PORT_ASYNCIFY_STACK_SIZE];

    emscripten_fiber_init_from_current_context(&sMain.fiber, sMainAsyncifyStack, sizeof(sMainAsyncifyStack));
    return &sMain;
}

void PortFiberReset(PortFiber *fiber, PortFiberEntry entry, void *arg) {
    emscripten_fiber_init(&fiber->fiber, entry, arg, fiber->cStack, PORT_C_STACK_SIZE, fiber->asyncifyStack,
                          PORT_ASYNCIFY_STACK_SIZE);
}

PortFiber *PortFiberCreate(PortFiberEntry entry, void *arg) {
    PortFiber *fiber = calloc(1, sizeof(*fiber));

    /* The wasm ABI keeps the stack pointer 16-byte aligned, and the compiler relies on it (it
     * forms addresses in a frame with OR instead of ADD), so plain malloc's 8 isn't enough. */
    fiber->cStack = aligned_alloc(16, PORT_C_STACK_SIZE);
    fiber->asyncifyStack = malloc(PORT_ASYNCIFY_STACK_SIZE);
    PortFiberReset(fiber, entry, arg);
    return fiber;
}

void PortFiberSwap(PortFiber *from, PortFiber *to) { emscripten_fiber_swap(&from->fiber, &to->fiber); }

/* The page's options come from its URL, and the disc from the page. */
s32 PortPlatformArgs(int argc, char **argv) {
    (void) argc;
    (void) argv;
    return -1;
}
