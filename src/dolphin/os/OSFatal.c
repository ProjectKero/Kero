#include <dolphin/types.h>
#include <dolphin/vi.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/hw_regs.h>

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
