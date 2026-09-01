#ifndef _DOLPHIN_PAD
#define _DOLPHIN_PAD

#include <dolphin/types.h>
#include <dolphin/si.h>

/* real SDK struct/defines, verbatim (pikmin2 include/Dolphin/pad.h) */
typedef struct PADStatus {
    u16 button;      /* 0x00 */
    s8 stickX;       /* 0x02 */
    s8 stickY;       /* 0x03 */
    s8 substickX;    /* 0x04 */
    s8 substickY;    /* 0x05 */
    u8 triggerLeft;  /* 0x06 */
    u8 triggerRight; /* 0x07 */
    u8 analogA;      /* 0x08 */
    u8 analogB;      /* 0x09 */
    s8 err;          /* 0x0A */
} PADStatus;

#define PAD_SPEC_0 0
#define PAD_SPEC_1 1
#define PAD_SPEC_2 2
#define PAD_SPEC_3 3
#define PAD_SPEC_4 4
#define PAD_SPEC_5 5

#define PAD_CHAN0 0
#define PAD_CHAN1 1
#define PAD_CHAN2 2
#define PAD_CHAN3 3
#define PAD_CHANMAX 4

#define PAD_CHAN0_BIT 0x80000000
#define PAD_CHAN1_BIT 0x40000000
#define PAD_CHAN2_BIT 0x20000000
#define PAD_CHAN3_BIT 0x10000000

BOOL PADInit(void);
BOOL PADReset(u32 mask);
void PADSetSpec(u32 spec);
void PADTypeAndStatusCallback(s32 chan, u32 type); /* real body not yet ported */

extern u32 __PADFixBits;

#endif
