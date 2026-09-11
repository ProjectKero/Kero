#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/si.h>
#include <dolphin/pad.h>

extern u32 AnalogMode;
extern u32 Type[SI_MAX_CHAN];
extern PADStatus Origin[SI_MAX_CHAN];
extern u32 BarrelBits;

/**
 * Direct port of pikmin2's real Dolphin/pad/Pad.c SPEC0_MakeStatus -
 * confirmed via disasm cross-check against pikmin2's own source (exact
 * 0x174-byte size match) before writing. Real per-controller-"spec" status
 * decode used when PADSetSpec() selects PAD_SPEC_0 (see dolphin/pad/Pad_5.c
 * PADSetSpec).
 */
void SPEC0_MakeStatus(s32 chan, PADStatus *status, u32 data[2]) {
    status->button = 0;
    status->button |= ((data[0] >> 16) & 0x0008) ? PAD_BUTTON_A : 0;
    status->button |= ((data[0] >> 16) & 0x0020) ? PAD_BUTTON_B : 0;
    status->button |= ((data[0] >> 16) & 0x0100) ? PAD_BUTTON_X : 0;
    status->button |= ((data[0] >> 16) & 0x0001) ? PAD_BUTTON_Y : 0;
    status->button |= ((data[0] >> 16) & 0x0010) ? PAD_BUTTON_START : 0;
    status->stickX       = (s8)(data[1] >> 16);
    status->stickY       = (s8)(data[1] >> 24);
    status->substickX    = (s8)(data[1]);
    status->substickY    = (s8)(data[1] >> 8);
    status->triggerLeft  = (u8)(data[0] >> 8);
    status->triggerRight = (u8)data[0];
    status->analogA      = 0;
    status->analogB      = 0;
    if (170 <= status->triggerLeft) {
        status->button |= PAD_TRIGGER_L;
    }
    if (170 <= status->triggerRight) {
        status->button |= PAD_TRIGGER_R;
    }
    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;
}

/**
 * Direct port of pikmin2's real Dolphin/pad/Pad.c SPEC1_MakeStatus -
 * confirmed via disasm cross-check against pikmin2's own source (exact
 * 0x174-byte size match) before writing.
 */
void SPEC1_MakeStatus(s32 chan, PADStatus *status, u32 data[2]) {
    status->button = 0;
    status->button |= ((data[0] >> 16) & 0x0080) ? PAD_BUTTON_A : 0;
    status->button |= ((data[0] >> 16) & 0x0100) ? PAD_BUTTON_B : 0;
    status->button |= ((data[0] >> 16) & 0x0020) ? PAD_BUTTON_X : 0;
    status->button |= ((data[0] >> 16) & 0x0010) ? PAD_BUTTON_Y : 0;
    status->button |= ((data[0] >> 16) & 0x0200) ? PAD_BUTTON_START : 0;

    status->stickX    = (s8)(data[1] >> 16);
    status->stickY    = (s8)(data[1] >> 24);
    status->substickX = (s8)(data[1]);
    status->substickY = (s8)(data[1] >> 8);

    status->triggerLeft  = (u8)(data[0] >> 8);
    status->triggerRight = (u8)data[0];

    status->analogA = 0;
    status->analogB = 0;

    if (170 <= status->triggerLeft) {
        status->button |= PAD_TRIGGER_L;
    }
    if (170 <= status->triggerRight) {
        status->button |= PAD_TRIGGER_R;
    }

    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;
}

/* ClampS8/ClampU8 (pikmin2, both Address: N/A) have no real address of
 * their own in pikmin2's own build either - already fully inlined there at
 * every call site despite being used 4x/2x respectively from the same
 * caller (SPEC2_MakeStatus below); same real inlining confirmed via disasm
 * here before writing (no out-of-line bl to either, the clamp logic is
 * repeated inline 6 times in a row). */
static s8 ClampS8(s8 var, s8 org) {
    if (0 < org) {
        s8 min = (s8)(-128 + org);
        if (var < min) {
            var = min;
        }
    } else if (org < 0) {
        s8 max = (s8)(127 + org);
        if (max < var) {
            var = max;
        }
    }
    return var -= org;
}

static u8 ClampU8(u8 var, u8 org) {
    if (var < org) {
        var = org;
    }
    return var -= org;
}

/**
 * Direct port of pikmin2's real Dolphin/pad/Pad.c SPEC2_MakeStatus -
 * confirmed via disasm cross-check against pikmin2's own source (exact
 * 0x470-byte size match, every branch/field/global reference disasm-
 * verified) before writing. Real per-controller-"spec" status decode used
 * when PADSetSpec() selects PAD_SPEC_2/3/4/5 (the default - see
 * dolphin/pad/Pad_5.c PADSetSpec), i.e. the normal GC-controller/WaveBird
 * decode path.
 */
void SPEC2_MakeStatus(s32 chan, PADStatus *status, u32 data[2]) {
    PADStatus *origin;
    u32 type;

    status->button = (u16)((data[0] >> 16) & PAD_ALL);
    status->stickX = (s8)(data[0] >> 8);
    status->stickY = (s8)(data[0]);

    switch (AnalogMode & 0x00000700) {
    case 0x00000000:
    case 0x00000500:
    case 0x00000600:
    case 0x00000700:
        status->substickX    = (s8)(data[1] >> 24);
        status->substickY    = (s8)(data[1] >> 16);
        status->triggerLeft  = (u8)(((data[1] >> 12) & 0x0f) << 4);
        status->triggerRight = (u8)(((data[1] >> 8) & 0x0f) << 4);
        status->analogA      = (u8)(((data[1] >> 4) & 0x0f) << 4);
        status->analogB      = (u8)(((data[1] >> 0) & 0x0f) << 4);
        break;
    case 0x00000100:
        status->substickX    = (s8)(((data[1] >> 28) & 0x0f) << 4);
        status->substickY    = (s8)(((data[1] >> 24) & 0x0f) << 4);
        status->triggerLeft  = (u8)(data[1] >> 16);
        status->triggerRight = (u8)(data[1] >> 8);
        status->analogA      = (u8)(((data[1] >> 4) & 0x0f) << 4);
        status->analogB      = (u8)(((data[1] >> 0) & 0x0f) << 4);
        break;
    case 0x00000200:
        status->substickX    = (s8)(((data[1] >> 28) & 0x0f) << 4);
        status->substickY    = (s8)(((data[1] >> 24) & 0x0f) << 4);
        status->triggerLeft  = (u8)(((data[1] >> 20) & 0x0f) << 4);
        status->triggerRight = (u8)(((data[1] >> 16) & 0x0f) << 4);
        status->analogA      = (u8)(data[1] >> 8);
        status->analogB      = (u8)(data[1] >> 0);
        break;
    case 0x00000300:
        status->substickX    = (s8)(data[1] >> 24);
        status->substickY    = (s8)(data[1] >> 16);
        status->triggerLeft  = (u8)(data[1] >> 8);
        status->triggerRight = (u8)(data[1] >> 0);
        status->analogA      = 0;
        status->analogB      = 0;
        break;
    case 0x00000400:
        status->substickX    = (s8)(data[1] >> 24);
        status->substickY    = (s8)(data[1] >> 16);
        status->triggerLeft  = 0;
        status->triggerRight = 0;
        status->analogA      = (u8)(data[1] >> 8);
        status->analogB      = (u8)(data[1] >> 0);
        break;
    }

    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;

    type = Type[chan];

    if (((Type[chan] & 0xffff0000) == SI_GC_CONTROLLER) && ((status->button & 0x80) ^ 0x80)) {
        BarrelBits |= (PAD_CHAN0_BIT >> chan);
        status->stickX    = 0;
        status->stickY    = 0;
        status->substickX = 0;
        status->substickY = 0;
        return;
    } else {
        BarrelBits &= ~(PAD_CHAN0_BIT >> chan);
    }

    origin               = &Origin[chan];
    status->stickX       = ClampS8(status->stickX, origin->stickX);
    status->stickY       = ClampS8(status->stickY, origin->stickY);
    status->substickX    = ClampS8(status->substickX, origin->substickX);
    status->substickY    = ClampS8(status->substickY, origin->substickY);
    status->triggerLeft  = ClampU8(status->triggerLeft, origin->triggerLeft);
    status->triggerRight = ClampU8(status->triggerRight, origin->triggerRight);
}
