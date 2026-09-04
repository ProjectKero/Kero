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

#define PAD_MAX_CONTROLLERS 4

#define PAD_BUTTON_LEFT 0x0001
#define PAD_BUTTON_RIGHT 0x0002
#define PAD_BUTTON_DOWN 0x0004
#define PAD_BUTTON_UP 0x0008
#define PAD_TRIGGER_Z 0x0010
#define PAD_TRIGGER_R 0x0020
#define PAD_TRIGGER_L 0x0040
#define PAD_BUTTON_A 0x0100
#define PAD_BUTTON_B 0x0200
#define PAD_BUTTON_X 0x0400
#define PAD_BUTTON_Y 0x0800
#define PAD_BUTTON_MENU 0x1000
#define PAD_BUTTON_START 0x1000

#define PAD_ALL                                                                                                                          \
    (PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT | PAD_BUTTON_DOWN | PAD_BUTTON_UP | PAD_TRIGGER_Z | PAD_TRIGGER_R | PAD_TRIGGER_L | PAD_BUTTON_A \
     | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y | PAD_BUTTON_MENU | 0x2000 | 0x0080)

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

#define PAD_ERR_NONE 0
#define PAD_ERR_NO_CONTROLLER -1
#define PAD_ERR_NOT_READY -2
#define PAD_ERR_TRANSFER -3

#define PAD_MOTOR_STOP 0
#define PAD_MOTOR_RUMBLE 1
#define PAD_MOTOR_STOP_HARD 2

/* PADSetAnalogMode() param */
#define PAD_MODE_0 0
#define PAD_MODE_1 1
#define PAD_MODE_2 2
#define PAD_MODE_3 3
#define PAD_MODE_4 4
#define PAD_MODE_5 5
#define PAD_MODE_6 6
#define PAD_MODE_7 7

#define PADButtonDown(buttonLast, button) ((u16)(((buttonLast) ^ (button)) & (button)))
#define PADButtonUp(buttonLast, button) ((u16)(((buttonLast) ^ (button)) & (buttonLast)))

#define PADStartMotor(chan) PADControlMotor((chan), PAD_MOTOR_RUMBLE)
#define PADStopMotorHard(chan) PADControlMotor((chan), PAD_MOTOR_STOP_HARD)
#define PADStopMotor(chan) PADControlMotor((chan), PAD_MOTOR_STOP)

BOOL PADInit(void);
BOOL PADReset(u32 mask);
u32 PADRead(PADStatus* status);
void PADSetSamplingRate(u32 msec); /* real body not yet ported */
void PADClamp(PADStatus* status);
void PADClampCircle(PADStatus* status); /* real body not yet ported */
void PADControlAllMotors(u32* command); /* real body not yet ported */
void PADControlMotor(s32 chan, u32 command); /* real body not yet ported */
BOOL PADRecalibrate(u32 mask); /* real body not yet ported */
BOOL PADSync(void); /* real body not yet ported */
void PADSetAnalogMode(u32 mode); /* real body not yet ported */
void PADSetSpec(u32 spec);
void PADTypeAndStatusCallback(s32 chan, u32 type); /* real body not yet ported */

typedef void (*PADSamplingCallback)(void);
PADSamplingCallback PADSetSamplingCallback(PADSamplingCallback callback); /* real body not yet ported */

extern u32 __PADFixBits;

void PADOriginUpdateCallback(s32 chan, u32 error, OSContext *context); /* real body not yet ported */
void PADReceiveCheckCallback(s32 chan, u32 type); /* real body not yet ported */
void SPEC0_MakeStatus(s32 chan, PADStatus *status, u32 data[2]); /* real body not yet ported */
void SPEC1_MakeStatus(s32 chan, PADStatus *status, u32 data[2]); /* real body not yet ported */
void SPEC2_MakeStatus(s32 chan, PADStatus *status, u32 data[2]); /* real body not yet ported */

#endif
