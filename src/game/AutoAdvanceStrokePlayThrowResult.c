#include <dolphin/types.h>
#include <string.h>
#include "game/GameSystem.h"
#include "game/StateByte8029C142Cluster.h"
#include "game/UpdateSuddenDeathThrowResult.h"
#include "game/AutoAdvanceStrokePlayThrowResult.h"

/**
 * @note Address: 0x80093C88
 * @note Size: 0xD8
 * @note Match: 100% (TRUE)
 *
 * `lbl_8016E4BC[7]`, stroke play's throw result phase. With a pad it just
 * runs UpdateSuddenDeathThrowResult. Without one it runs it on a zeroed pad
 * that the throw kind (`g_strokePlayThrowKind`) presses for it: kind 15 presses
 * 0x100 and 16 presses 0x200, both resetting the kind, kind 14 only resets
 * it, and kind 17 resets it and ends the phase with 1 without running the
 * update.
 */
s32 AutoAdvanceStrokePlayThrowResult(void *ctx, PadSlot *pad, f32 dt) {
    PadSlot fakePad;

    if (pad != NULL) {
        UpdateSuddenDeathThrowResult(ctx, pad, dt);
        goto done;
    }

    memset(&fakePad, 0, sizeof(PadSlot));
    switch (g_strokePlayThrowKind) {
    case 14:
        g_strokePlayThrowKind = 0;
        break;
    case 15:
        fakePad.trg = 0x100;
        g_strokePlayThrowKind = 0;
        break;
    case 16:
        fakePad.trg = 0x200;
        g_strokePlayThrowKind = 0;
        break;
    case 17:
        g_strokePlayThrowKind = 0;
        return 1;
    }
    UpdateSuddenDeathThrowResult(ctx, &fakePad, dt);
done:
    return -1;
}
