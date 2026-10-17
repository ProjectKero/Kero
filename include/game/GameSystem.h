#ifndef GAME_GAMESYSTEM_H
#define GAME_GAMESYSTEM_H

#include <dolphin/types.h>
#include <dolphin/pad.h>

/* A stick past this many units either way counts as pressed (menus step the cursor, UpdatePadSlot synthesizes the direction bits). */
#define PAD_STICK_THRESHOLD 0x1E

/* Real Kero-specific combined pad state (raw PADStatus + synthesized D-pad-
 * from-stick bits + button-repeat tracking), size 0x34 confirmed via
 * PadSlotTable's real 0xD0-byte total (0xD0 / 4 = 0x34) and this struct's
 * own field-write pattern in UpdatePadSlot. Field 0 is never written by
 * UpdatePadSlot itself (set once by InitPadSystem/GetPadState) and its
 * exact meaning is unconfirmed. */
typedef struct PadSlot {
    u32 unk_00;         /* 0x00 - unconfirmed, not touched by UpdatePadSlot */
    u32 held;           /* 0x04 - this frame's combined button state (raw 16 real PAD_BUTTON_* bits OR'd with 8 synthesized "stick tilted past threshold" bits) */
    u32 trg;             /* 0x08 - bits newly pressed this frame (held & (prevHeld ^ held)) */
    s8 prevSubstickX;   /* 0x0C */
    s8 prevSubstickY;   /* 0x0D */
    s8 prevStickX;      /* 0x0E */
    s8 prevStickY;      /* 0x0F */
    s16 substickXDelta; /* 0x10 */
    s16 substickYDelta; /* 0x12 */
    s16 stickXDelta;    /* 0x14 */
    s16 stickYDelta;    /* 0x16 */
    u32 rawButton;      /* 0x18 - raw 32-bit read of PADStatus bytes 0-3 (button:u16, stickX:s8, stickY:s8), not sign-extension of any single field */
    u32 rawSubstickX;   /* 0x1C - raw 32-bit read of PADStatus bytes 4-7 (substickX/Y:s8, triggerLeft/Right:u8), name kept from its first field for now */
    union {
        s32 analogWord; /* 0x20 - PADStatus.analogA..err, copied as one word by UpdatePadSlot */
        struct {
            u8 analogA; /* 0x20 */
            u8 analogB; /* 0x21 */
            s8 err;     /* 0x22 - PADStatus.err: PAD_ERR_NO_CONTROLLER when nothing is plugged in */
            u8 pad23;
        };
    };
    u8 repeatEnabled;   /* 0x24 - non-zero enables the button-repeat state machine below; cleared by ClearPadSlotFlags */
    u8 unk_25[1];
    s16 repeatDelay;    /* 0x26 - frames before the first repeat fires */
    s16 repeatInterval; /* 0x28 - frames between subsequent repeats */
    s16 repeatFlags;    /* 0x2A - repeat countdown timer while repeatMask is held; cleared by ClearPadSlotFlags */
    u32 repeatMask;      /* 0x2C - which held bits participate in button-repeat */
    u32 repeatActive;    /* 0x30 - bits currently latched into `trg` by the repeat timer */
} PadSlot;

/* Synthesized "stick/substick tilted past threshold" bits UpdatePadSlot
 * OR's into PadSlot's `held`/`trg` alongside the real 16 hardware
 * PAD_BUTTON_x/PAD_TRIGGER_x bits - confirmed via UpdatePadSlot's own
 * `status->stickX < -0x20` etc checks (GameSystem_2). Not real SDK
 * constants - Kero-specific. */
typedef enum PadSynthDirBits {
    PAD_SYNTH_SUBSTICK_UP = 0x10000,
    PAD_SYNTH_SUBSTICK_DOWN = 0x20000,
    PAD_SYNTH_SUBSTICK_LEFT = 0x40000,
    PAD_SYNTH_SUBSTICK_RIGHT = 0x80000,
    PAD_SYNTH_STICK_UP = 0x100000,
    PAD_SYNTH_STICK_DOWN = 0x200000,
    PAD_SYNTH_STICK_LEFT = 0x400000,
    PAD_SYNTH_STICK_RIGHT = 0x800000
} PadSynthDirBits;

extern PadSlot PadSlotTable[4];

/* The PadSlot most recently returned by GetPadState, cached by the
 * main loop for handlers that need the current pad state. */
extern PadSlot *g_padStatus;

void ClearPadSlotFlags(u32 mask);

int ClearStartupFlag(int);

/* This callback is invoked from INSIDE the DVD async-read wait loop, called
 * with the current DVDCommandBlock status - a real DVD_STATE_* value
 * (dolphin/dvd.h; a plain #define'd s32, no named enum type exists to use instead) - as its
 * argument whenever that status is in the real "still in progress" range
 * (not on the DVD_STATE_END success exit). The default installed
 * callback (main.c's PollForResetOrDiscError) draws disc-error UI for
 * exactly the DVD_STATE_* codes that mean "waiting on the user" -
 * confirmed via DiscErrorMessage's own comment, which
 * independently corroborates this call path. */
typedef void (*DvdStreamStatusCallback)(s32 dvdState);

DvdStreamStatusCallback SetDvdStreamStatusCallback(DvdStreamStatusCallback newCallback);

void ConfigurePadRepeatState(s32 slotMask, s32 repeatMask, s32 repeatDelay, s32 repeatInterval);

void InitPadSystem(int unused);
PadSlot *GetPadState(s32 port);

/* Reads all four pads for one simulated tick: pad 0 is polled again only after the first tick, since
 * the frame already read it into g_padStatus. */
static inline void PollPads(PadSlot *pads[4], s32 tick) {
    if (tick > 0) {
        pads[0] = GetPadState(0);
    } else {
        pads[0] = g_padStatus;
    }
    pads[1] = GetPadState(1);
    pads[2] = GetPadState(2);
    pads[3] = GetPadState(3);
}

void UpdatePadSlot(PADStatus *status, PadSlot *slot);

#endif
