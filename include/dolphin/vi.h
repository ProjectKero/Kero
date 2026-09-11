#ifndef _DOLPHIN_VI
#define _DOLPHIN_VI

#include <dolphin/types.h>

/* Everything in this file is a verbatim real-SDK match against pikmin2's
 * vi.h (byte-identical SDK build, see kero_pikmin2_sdk_match memory) unless
 * a comment says otherwise. */

#define VI_DISPLAY_PIX_SZ 2

typedef void (*VIRetraceCallback)(u32 retraceCount);
typedef void (*VIPositionCallback)(s16 x, s16 y);

#define VI_NTSC 0
#define VI_PAL 1
#define VI_MPAL 2
#define VI_DEBUG 3
#define VI_DEBUG_PAL 4
#define VI_EURGB60 5
#define VI_GCA 6

/* interlace-type codes: low 2 bits of a VITVMode value, per
 * VI_TVMODE(FMT,INT) below */
#define VI_INTERLACE 0
#define VI_NON_INTERLACE 1
#define VI_PROGRESSIVE 2
#define VI_3D 3

#define VI_TVMODE(FMT, INT) (((FMT) << 2) + (INT))

#define VI_FIELD_ABOVE 1
#define VI_FIELD_BELOW 0

#define VI_MAX_WIDTH_NTSC 720
#define VI_MAX_HEIGHT_NTSC 480
#define VI_MAX_WIDTH_PAL 720
#define VI_MAX_HEIGHT_PAL 574
#define VI_MAX_WIDTH_MPAL 720
#define VI_MAX_HEIGHT_MPAL 480
#define VI_MAX_WIDTH_EURGB60 VI_MAX_WIDTH_NTSC
#define VI_MAX_HEIGHT_EURGB60 VI_MAX_HEIGHT_NTSC

#define VIPadFrameBufferWidth(width) ((u16)(((u16)(width) + 15) & ~15))

typedef enum VITVMode {
    VI_TVMODE_NTSC_INT = VI_TVMODE(VI_NTSC, VI_INTERLACE),
    VI_TVMODE_NTSC_DS = VI_TVMODE(VI_NTSC, VI_NON_INTERLACE),
    VI_TVMODE_NTSC_PROG = VI_TVMODE(VI_NTSC, VI_PROGRESSIVE),
    VI_TVMODE_NTSC_3D = VI_TVMODE(VI_NTSC, VI_3D),
    VI_TVMODE_PAL_INT = VI_TVMODE(VI_PAL, VI_INTERLACE),
    VI_TVMODE_PAL_DS = VI_TVMODE(VI_PAL, VI_NON_INTERLACE),
    VI_TVMODE_MPAL_INT = VI_TVMODE(VI_MPAL, VI_INTERLACE),
    VI_TVMODE_MPAL_DS = VI_TVMODE(VI_MPAL, VI_NON_INTERLACE),
    VI_TVMODE_DEBUG_INT = VI_TVMODE(VI_DEBUG, VI_INTERLACE),
    VI_TVMODE_DEBUG_PAL_INT = VI_TVMODE(VI_DEBUG_PAL, VI_INTERLACE),
    VI_TVMODE_DEBUG_PAL_DS = VI_TVMODE(VI_DEBUG_PAL, VI_NON_INTERLACE),
    VI_TVMODE_EURGB60_INT = VI_TVMODE(VI_EURGB60, VI_INTERLACE),
    VI_TVMODE_EURGB60_DS = VI_TVMODE(VI_EURGB60, VI_NON_INTERLACE),
    VI_TVMODE_GCA_INT = VI_TVMODE(VI_GCA, VI_INTERLACE),
    VI_TVMODE_GCA_DS = VI_TVMODE(VI_GCA, VI_NON_INTERLACE),
    VI_TVMODE_GCA_PROG = VI_TVMODE(VI_GCA, VI_PROGRESSIVE)
} VITVMode;

typedef enum VIXFBMode {
    VI_XFBMODE_SF = 0,
    VI_XFBMODE_DF = 1
} VIXFBMode;

/* EXCEPTION: pikmin2's real vi.h also defines VITimingInfo/VIPositionInfo
 * here, but Kero's own build embeds regs[60]+shdwRegs[60] (0xF0 bytes)
 * inline at the front of VIPositionInfo where pikmin2 keeps them as
 * separate static arrays - a real, confirmed per-game SDK difference (see
 * vi.c's own VIPositionInfo definition). Deliberately NOT pulled in here:
 * doing so would collide with (or silently shadow) the locally-declared,
 * offset-correct versions in vi.c/vi_5.c. */

/* forward declarations only - full definitions live in dolphin/gx/GXTypes.h
 * (which itself includes this header, so it can't be included here without
 * a cycle) and dolphin/gx/GXInit.h. EXCEPTION: VIConfigure's real SDK
 * signature takes the real GXRenderModeObj, but Kero's own build uses the
 * distinct GXRenderModeObjKero (see GXInit.h - its sample_pattern field
 * sits at a real, disasm-confirmed +0x1A, not pikmin2's own header
 * comment's +0x1C). */
struct _GXRenderModeObj;
struct GXRenderModeObjKero;

void VIInit(void);
void VIFlush(void);
void VIWaitForRetrace(void);

void VIConfigure(const struct GXRenderModeObjKero* obj);

VIRetraceCallback VISetPreRetraceCallback(VIRetraceCallback callback);
VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback callback);

void VISetNextFrameBuffer(void* fb);
void* VIGetCurrentFrameBuffer(void);

void __VIGetCurrentPosition(s16* x, s16* y);
void __VIDisplayPositionToXY(u32 hcount, u32 vcount, s16* x, s16* y);

void VISetBlack(BOOL black);

u32 VIGetRetraceCount(void);
u32 VIGetNextField(void);
u32 VIGetCurrentLine(void);
u32 VIGetTvFormat(void);

u32 VIGetDTVStatus(void);

/* NOT stripped (contra the earlier note this comment replaces) - real
 * address 0x800DCFC8, real caller ConfigureVideo (dolphin/os/OSFatal.c).
 * Landed in src/dolphin/vi/vi_5.c (NonMatching, 219 real word diffs - pure
 * -O4 register-allocation tie-break, logic 100% confirmed correct; see
 * that function's own doc comment). */
void VIConfigurePan(u16 panPosX, u16 panPosY, u16 panSizeX, u16 panSizeY);
void* VIGetNextFrameBuffer(void);
void VISetNextRightFrameBuffer(void* fb);
void VISet3D(void); /* unsure on arguments, per pikmin2 vi.h */

#endif
