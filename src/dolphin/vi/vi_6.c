#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>

extern u32 CurrTvMode;

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c) */
u32 VIGetTvFormat(void) {
    u32 fmt;
    int interrupt;

    interrupt = OSDisableInterrupts();

    switch (CurrTvMode) {
    case VI_NTSC:
    case VI_DEBUG:
    case VI_GCA:
        fmt = VI_NTSC;
        break;
    case VI_PAL:
    case VI_DEBUG_PAL:
        fmt = VI_PAL;
        break;
    case VI_EURGB60:
    case VI_MPAL:
        fmt = CurrTvMode;
        break;
    }

    OSRestoreInterrupts(interrupt);
    return fmt;
}
