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

void VIInit(void);
u32 VIGetRetraceCount(void);
void WaitForResetQueue(void);
void VIFlush(void);
void VISetBlack(BOOL black);

#endif
