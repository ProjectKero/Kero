#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/MaybeEvaluateAnimChannel.h"
#include "game/MaybeGetAnimChannelDuration.h"

/**
 * @note Address: 0x8012C2B0
 * @note Size: 0xE0
 * @note Match: 95.68% (fuzzy)
 *
 * Address-contiguous sibling of game/SeekAnimChannel.c, sharing its exact
 * "switch the anim substruct onto a new channel and evaluate once at
 * time 0" first half verbatim - just without that file's own 2nd
 * evaluate-at-caller-supplied-time step. See SeekAnimChannel.c's own top
 * comment for the full "anim" field legend (shared with
 * game/AdvanceAnimTimerAndEvaluate.c). Real struct/field names and function name
 * unconfirmed; no caller found yet.
 *
 * NonMatching - real logic/control-flow/offsets confirmed via disasm
 * cross-check; residual is the exact same register-tiebreak class
 * already documented on SeekAnimChannel.c (MWCC picks r3 for the local
 * `trackData` pointer here vs retail's r4) - not resolved by any
 * source-level rephrasing tried, see that file's own comment for the
 * full writeup of what was tried.
 */
void SwitchAnimChannel(void *ctx, s32 channelIndex) {
    void *anim;
    void *channelSet;
    void *trackData;

    anim = M2C_FIELD(ctx, void **, 0x74);
    M2C_FIELD(anim, s32 *, 0xBC) = channelIndex;
    M2C_FIELD(anim, s32 *, 0xB8) = 0;
    M2C_FIELD(anim, s32 *, 0) = M2C_FIELD(anim, s32 *, 0) & 0x7FFFFFFF;

    if (channelIndex < 0x8000) {
        M2C_FIELD(anim, void **, 0xD4) = (void *) (M2C_FIELD(anim, s32 *, 0xD0) + 0x10);
    } else {
        M2C_FIELD(anim, void **, 0xD4) = (void *) (M2C_FIELD(anim, s32 *, 0xD0) + 0x30);
    }

    M2C_FIELD(anim, s32 *, 0xC8) = MaybeGetAnimChannelDuration(M2C_FIELD(anim, void **, 0xD4), channelIndex & 0x7FFF);
    M2C_FIELD(M2C_FIELD(anim, void **, 0xD4), s32 *, 0x1C) = -1;
    MaybeEvaluateAnimChannel(M2C_FIELD(anim, void **, 0xD4), M2C_FIELD(anim, s32 *, 0xBC) & 0x7FFF, M2C_FIELD(anim, s32 *, 0xB8));

    channelSet = M2C_FIELD(anim, void **, 0xD4);
    if (M2C_FIELD(channelSet, s16 *, 0) > 0) {
        s32 tx, ty, tz;

        trackData = M2C_FIELD(channelSet, void **, 4);
        tx = M2C_FIELD(trackData, s32 *, 0x40);
        ty = M2C_FIELD(trackData, s32 *, 0x44);
        M2C_FIELD(anim, s32 *, 0x94) = tx;
        M2C_FIELD(anim, s32 *, 0x98) = ty;
        tz = M2C_FIELD(trackData, s32 *, 0x48);
        M2C_FIELD(anim, s32 *, 0x9C) = tz;

        M2C_FIELD(anim, s32 *, 0x88) = M2C_FIELD(anim, s32 *, 0x94);
        M2C_FIELD(anim, s32 *, 0x8C) = M2C_FIELD(anim, s32 *, 0x98);
        M2C_FIELD(anim, s32 *, 0x90) = M2C_FIELD(anim, s32 *, 0x9C);
    }
}
