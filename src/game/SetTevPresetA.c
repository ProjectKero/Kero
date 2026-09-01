#include <dolphin/types.h>
#include "game/game.h"
#include "game/MessageChannelParams.h"

extern void MaybeResetTevStage(s32 a);
extern void MaybeSetTevStageParam(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void MaybeFlushChannelState(void);

/**
 * @note Address: 0x800A5084
 * @note Size: 0xC4
 *
 * Same render-state Tev-preset shape as MaybeDrawLanguageSelectMenu's own
 * inline setup (game/LanguageSelectMenuDraw.c) and MaybeInitTevSlotPresets
 * (game/TevSlotPresets.c) - a 3-stage Tev config plus channel 0/2 params,
 * only flushing if `flush` is nonzero. True 100%.
 */
void MaybeSetTevPresetA(s32 flush) {
    MaybeSetRenderOption(0x1B, 1);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
    MaybeSetChannelParams(0, 8, 1);
    MaybeSetChannelParams(2, 8, 1);
    if (flush != 0) {
        MaybeFlushChannelState();
    }
}

/**
 * @note Address: 0x800A5148
 * @note Size: 0xA8
 *
 * Same shape as MaybeSetTevPresetA above, but only 2 Tev stages and
 * channel params (0, 0) instead of (1, 1). True 100%.
 */
void MaybeSetTevPresetB(s32 flush) {
    MaybeSetRenderOption(0x1B, 1);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeSetChannelParams(0, 8, 0);
    MaybeSetChannelParams(2, 8, 0);
    if (flush != 0) {
        MaybeFlushChannelState();
    }
}
