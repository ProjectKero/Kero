/* Audio interface for the port. Nothing is played yet, but the DMA callback
 * runs at the rate the hardware would call it, once per DMA block, since the
 * THP player mixes and paces its video from it. */
#include <dolphin/ai.h>
#include <dolphin/os.h>
#include <stdint.h>

static AIDCallback sDmaCallback;
static uintptr_t sDmaStart;
static u32 sDmaLength;
static u32 sDmaBytesDue;
static BOOL sDmaRunning;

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
u32 AIGetDSPSampleRate(void) { return 1; /* AI_SAMPLERATE_48KHZ */ }

AIDCallback AIRegisterDMACallback(AIDCallback callback) {
    AIDCallback prev = sDmaCallback;

    sDmaCallback = callback;
    return prev;
}

void AISetStreamPlayState(u32 state) { (void) state; }
void AISetStreamVolLeft(u8 vol) { (void) vol; }
void AISetStreamVolRight(u8 vol) { (void) vol; }

/* One retrace's worth of DMA (48kHz 16-bit stereo, 60 retraces a second):
 * one callback per block that would have finished playing. */
void PortAiRetrace(void) {
    if (!sDmaRunning || sDmaLength == 0 || sDmaCallback == NULL) {
        return;
    }
    sDmaBytesDue += 48000 * 4 / 60;
    while (sDmaBytesDue >= sDmaLength) {
        sDmaBytesDue -= sDmaLength;
        sDmaCallback();
    }
}
