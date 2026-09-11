#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXMisc.h>
#include <dolphin/ai.h>
#include <dolphin/hw_regs.h>
#include "dolphin/os/OSFatal.h"

/**
 * @note Address: 0x800D1FE4
 * @note Size: 0xFC
 *
 * Real SDK name/body, verbatim (dolsdk2004's src/os/OSFatal.c
 * ConfigureVideo - not in pikmin2, which never links OSFatal.c at all;
 * see this project's own vi.h comment on VIConfigurePan for the same
 * "not actually stripped" correction). Builds a GXRenderModeObjKero for
 * a given framebuffer size, keyed off VIGetTvFormat()'s raw TV format
 * (and, for NTSC/MPAL, the real __VIRegs[VI_CLOCK_SEL] hardware bit),
 * then calls VIConfigure + VIConfigurePan(0,0,640,480). Real caller: the
 * error-screen renderer (MaybeRenderErrorScreen, still unclaimed).
 */
void ConfigureVideo(u16 xfbW, u16 xfbH) {
    GXRenderModeObjKero mode;

    mode.fbWidth = xfbW;
    mode.efbHeight = 480;
    mode.xfbHeight = xfbH;
    mode.viXOrigin = 40;
    mode.viWidth = 640;
    mode.viHeight = xfbH;

    switch (VIGetTvFormat()) {
    case VI_MPAL:
    case VI_NTSC:
        if (__VIRegs[VI_CLOCK_SEL] & 1) {
            mode.viTVmode = VI_TVMODE_NTSC_PROG;
            mode.viYOrigin = 0;
            mode.xFBmode = VI_XFBMODE_SF;
        } else {
            mode.viTVmode = VI_TVMODE_NTSC_INT;
            mode.viYOrigin = 0;
            mode.xFBmode = VI_XFBMODE_DF;
        }
        break;
    case VI_EURGB60:
        mode.viTVmode = VI_TVMODE_EURGB60_INT;
        mode.viYOrigin = 0;
        mode.xFBmode = VI_XFBMODE_DF;
        break;
    case VI_PAL:
        mode.viTVmode = VI_TVMODE_PAL_INT;
        mode.viYOrigin = 0x2F;
        mode.xFBmode = VI_XFBMODE_DF;
        break;
    }

    VIConfigure(&mode);
    VIConfigurePan(0, 0, 640, 480);
}

extern void MaybeRenderErrorScreen(void); /* 0x800D2234, still unclaimed */

/**
 * @note Address: 0x800D20E0
 * @note Size: 0x154
 *
 * Real SDK name/body - matches dolsdk2004's src/os/OSFatal.c OSFatal in
 * overall shape (disable interrupts/scheduler, clear+set a fatal-only
 * context, stop audio, black the screen, wait a retrace, run reset
 * callbacks with a real 1-second timeout, install the default exception
 * handler, reset the heap arena, then fiber-switch into the actual
 * renderer). The real EXI-lock loop dolsdk2004 keeps HERE turns out to
 * live in MaybeRenderErrorScreen instead in this build (confirmed via
 * that function's own disasm) - not a simplification, just moved.
 * Real parameter shape differs - see dolphin/os/OSFatal.h's own comment.
 * Real caller: dolphin/dvd/dvdFatal.c's `fn_800DB564` (tww's real
 * ShowMessage, still unclaimed itself). TRUE 100% - needed `g_osFatalState`
 * and `bootInfo` materialized into their own locals at function-top
 * (matching dolsdk2004's own early `bootInfo = OSPhysicalToCached(0);`)
 * rather than recomputed inline at each use site, and the fatal context
 * pointer NOT cached into a shared local (each of the 2 calls that need
 * it recomputes `state + 0x10` fresh) - same "don't cache a pointer for
 * cleanliness" class as kero_register_tiebreak_playbook's own entry.
 */
void OSFatal(GXColor *fg, GXColor *bg, const char *msg, u32 bgValue) {
    OSFatalState *state = &g_osFatalState;
    OSBootInfo *bootInfo = (OSBootInfo *) OSPhysicalToCached(0);
    OSTime start;
    u32 count;
    BOOL resetDone;

    OSDisableInterrupts();
    OSDisableScheduler();
    OSClearContext(&state->context);
    OSSetCurrentContext(&state->context);
    __OSStopAudioSystem();
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    VIInit();
    VISetBlack(TRUE);
    VIFlush();
    OSEnableInterrupts();

    count = VIGetRetraceCount();
    while ((s32) (VIGetRetraceCount() - count) < 1) {
    }

    start = OSGetTime();
    do {
        resetDone = __OSCallResetFunctions(FALSE);
    } while (!resetDone && OSGetTime() - start < OSMillisecondsToTicks(1000));

    OSDisableInterrupts();
    __OSCallResetFunctions(TRUE);
    __OSSetExceptionHandler(8, OSDefaultExceptionHandler);
    GXAbortFrame();
    OSSetArenaLo((void *) 0x81200000);
    OSSetArenaHi(bootInfo->fst_location);

    state->param.fg = *fg;
    state->param.bg = *bg;
    state->param.msg = msg;

    OSSwitchFiber((u32) MaybeRenderErrorScreen, (u32) OSGetArenaHi());
}
