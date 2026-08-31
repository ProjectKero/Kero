#ifndef _DOLPHIN_VI
#define _DOLPHIN_VI

#include <dolphin/types.h>

typedef void (*VIRetraceCallback)(u32 retraceCount);
typedef void (*VIPositionCallback)(s16 x, s16 y);

/* real SDK enum, verbatim (projectPiki/pikmin2 include/Dolphin/vi.h - Kero
 * links the exact same VI SDK build, see vi.c) */
typedef enum VIXFBMode {
    VI_XFBMODE_SF = 0,
    VI_XFBMODE_DF = 1
} VIXFBMode;

/* real SDK TV-format codes, verbatim (pikmin2 vi.h) */
#define VI_NTSC 0
#define VI_PAL 1
#define VI_MPAL 2
#define VI_DEBUG 3
#define VI_DEBUG_PAL 4
#define VI_EURGB60 5
#define VI_GCA 6

void VIInit(void);
u32 VIGetRetraceCount(void);
void WaitForResetQueue(void);
void VIFlush(void);
void VISetBlack(BOOL black);
u32 VIGetNextField(void);
u32 VIGetCurrentLine(void);
u32 VIGetTvFormat(void);

#endif
