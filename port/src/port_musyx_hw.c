/* MusyX's hardware layer for the port. On the console these drive the AI
 * DMA ring and the DSP microcode that decodes and mixes every voice; here
 * they accept everything and produce silence until a software voice
 * renderer replaces the DSP. */
#include "musyx/musyx.h"
#include "musyx/sal.h"
#include "musyx/hardware.h"
#include <dolphin/ai.h>

static u8 sAiBuffer[4][0x280];

/* Stands in for MusyX's AI DMA callback. It is registered like the real one,
 * since the THP player chains to whatever callback it replaces and fails
 * to start without one. */
static void SilentAiCallback(void) {}

bool salInitAi(SND_SOME_CALLBACK callback, u32 unk, u32 *outFreq) {
    (void) callback;
    (void) unk;
    AIRegisterDMACallback(SilentAiCallback);
    *outFreq = 32000;
    return TRUE;
}
bool salStartAi() { return TRUE; }
void *salAiGetDest() { return sAiBuffer[0]; }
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
