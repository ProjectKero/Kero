/* Audio interface for the port. Silent for now: MusyX's DSP mixing has to be
 * replaced with a software voice renderer before there is anything to play. */
#include <dolphin/ai.h>
#include <stdint.h>

static AIDCallback sDmaCallback;
static uintptr_t sDmaStart;

void AIInit(u8 *stack) { (void) stack; }
void AIInitDMA(uintptr_t start_addr, u32 length) {
    (void) length;
    sDmaStart = start_addr;
}
void AIStartDMA(void) {}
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
