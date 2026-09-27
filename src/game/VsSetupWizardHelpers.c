#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "game/GameSystem.h"
#include "game/MTRandom.h"
#include "game/fn_800810F0.h"
#include "game/fn_800811C8.h"
#include "game/fn_80081290.h"

/* The Vs setup wizard's leading fields; the rest of the wizard is still
 * accessed by offset in game/MaybeUpdateVsSetupWizard.c. */
typedef struct VsSetupWizardPads {
    PadSlot *pads[4];   /* 0x00 */
    s32 stickXAccum[4]; /* 0x10 */
    s32 stickYAccum[4]; /* 0x20 */
    u8 unk30[0xC];      /* 0x30 */
    u8 playerOrder[4];  /* 0x3C */
} VsSetupWizardPads;

/**
 * @note Address: 0x800810F0
 * @note Size: 0xD8
 * @note Match: 84.44% (fuzzy)
 *
 * Builds the Vs setup wizard's player order at `wizard+0x3C`: the index of
 * every pad slot (`wizard+0`, 4 PadSlot pointers) with a controller
 * plugged in (its raw PADStatus copy's `err`, at PadSlot+0x22, isn't
 * PAD_ERR_NO_CONTROLLER), then 4 for each unused entry.
 */
void fn_800810F0(void *wizard) {
    VsSetupWizardPads *w = (VsSetupWizardPads *) wizard;
    s32 count = 0;
    s8 i;

    for (i = 0; i < 4; i++) {
        if (w != NULL && *(s8 *) ((u8 *) w->pads[i] + 0x22) != PAD_ERR_NO_CONTROLLER) {
            w->playerOrder[count++] = i;
        }
    }
    for (; count < 4; count++) {
        w->playerOrder[count] = 4;
    }
}

/**
 * @note Address: 0x800811C8
 * @note Size: 0xC8
 * @note Match: 100.00% (fuzzy)
 *
 * Fills a 5-byte pick list at `param+3`: 1, 2, 3, then two distinct random
 * values from 4-17, never 15.
 */
void fn_800811C8(void *param) {
    u8 *p = (u8 *) param;
    s32 first;
    s32 second;

    do {
        first = MTRandom() % 14 + 4;
    } while (first == 15);
    do {
        do {
            second = MTRandom() % 14 + 4;
        } while (second == 15);
    } while (second == first);

    p[3] = 1;
    p[4] = 2;
    p[5] = 3;
    p[6] = first;
    p[7] = second;
}

/**
 * @note Address: 0x80081290
 * @note Size: 0x184
 * @note Match: 89.54% (fuzzy)
 *
 * Turns pad `slot`'s stick tilt into phantom d-pad bits (1 left, 2 right,
 * 4 down, 8 up), the same accumulate-past-a-threshold idiom as the hole
 * preview and Vs arena screens: per-slot X/Y accumulators at
 * `wizard+0x10`/`wizard+0x20` fire once when the stick first leaves the
 * dead zone and again every 200 units past +/-500.
 */
s32 fn_80081290(void *wizard, s32 slot) {
    VsSetupWizardPads *w = (VsSetupWizardPads *) wizard;
    PadSlot *pad = w->pads[slot];
    s32 input = 0;
    s8 stickX;
    s8 stickY;

    if (w == NULL) {
        return 0;
    }

    stickX = pad->prevStickX;
    if (stickX < -0x1E) {
        if (w->stickXAccum[slot] == 0) {
            input |= 1;
        }
        w->stickXAccum[slot] = stickX + w->stickXAccum[slot] + 0x1E;
    } else if (stickX > 0x1E) {
        if (w->stickXAccum[slot] == 0) {
            input |= 2;
        }
        w->stickXAccum[slot] = (stickX + w->stickXAccum[slot]) - 0x1E;
    } else {
        w->stickXAccum[slot] = 0;
    }

    stickY = pad->prevStickY;
    if (stickY < -0x1E) {
        if (w->stickYAccum[slot] == 0) {
            input |= 4;
        }
        w->stickYAccum[slot] = stickY + w->stickYAccum[slot] + 0x1E;
    } else if (stickY > 0x1E) {
        if (w->stickYAccum[slot] == 0) {
            input |= 8;
        }
        w->stickYAccum[slot] = (stickY + w->stickYAccum[slot]) - 0x1E;
    } else {
        w->stickYAccum[slot] = 0;
    }

    if (w->stickXAccum[slot] < -500) {
        input |= 1;
        w->stickXAccum[slot] += 200;
    } else if (w->stickXAccum[slot] > 500) {
        input |= 2;
        w->stickXAccum[slot] -= 200;
    }

    if (w->stickYAccum[slot] < -500) {
        input |= 4;
        w->stickYAccum[slot] += 200;
    } else if (w->stickYAccum[slot] > 500) {
        input |= 8;
        w->stickYAccum[slot] -= 200;
    }

    return input;
}
