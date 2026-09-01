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

/* real SDK interlace-type codes (low 2 bits of a VITVMode value), verbatim
 * (pikmin2 vi.h `VI_TVMODE(FMT,INT)` construction) */
#define VI_INTERLACE 0
#define VI_NON_INTERLACE 1
#define VI_PROGRESSIVE 2
#define VI_3D 3

void VIInit(void);
u32 VIGetRetraceCount(void);
void VIWaitForRetrace(void);
void VIFlush(void);
void VISetBlack(BOOL black);
u32 VIGetNextField(void);
u32 VIGetCurrentLine(void);
u32 VIGetTvFormat(void);
void VISetNextFrameBuffer(void* fb);
void __VIGetCurrentPosition(s16* x, s16* y);
void __VIDisplayPositionToXY(u32 hcount, u32 vcount, s16* x, s16* y);

#endif
