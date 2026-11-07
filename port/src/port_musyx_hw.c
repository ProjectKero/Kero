/* MusyX's hardware layer for the port. On the console these drive the AI
 * DMA ring and the DSP microcode that decodes and mixes every voice; here
 * they accept everything and produce silence until a software voice
 * renderer replaces the DSP. */
#include "musyx/musyx.h"
#include "musyx/sal.h"
#include "musyx/hardware.h"
#include <dolphin/ai.h>
#include <dolphin/os.h>
#include <string.h>

/* The AI DMA ring, in main memory like the console's, since the THP player
 * reads it back through the DMA start address. */
static u8 *sAiBuffer;

/* Stands in for MusyX's AI DMA callback. It is registered like the real one,
 * since the THP player chains to whatever callback it replaces and fails
 * to start without one. */
static void SilentAiCallback(void) {}

bool salInitAi(SND_SOME_CALLBACK callback, u32 unk, u32 *outFreq) {
    (void) callback;
    (void) unk;
    if (sAiBuffer == NULL) {
        sAiBuffer = salMalloc(0x280 * 4);
        memset(sAiBuffer, 0, 0x280 * 4);
    }
    AIRegisterDMACallback(SilentAiCallback);
    AIInitDMA(OSCachedToPhysical(sAiBuffer), 0x280);
    *outFreq = 32000;
    return TRUE;
}
bool salStartAi() {
    AIStartDMA();
    return TRUE;
}
void *salAiGetDest() { return sAiBuffer; }
bool salInitDsp(u32 unk) {
    (void) unk;
    return TRUE;
}
void salCtrlDsp(s16 *dest) { (void) dest; }

void hwInitIrq() {}
void hwEnableIrq() {}
void hwDisableIrq() {}
void hwIRQEnterCritical() {}
void hwIRQLeaveCritical() {}
