#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/MaybeEvaluateAnimChannel.h"
#include "game/MaybeGetAnimChannelDuration.h"

/**
 * @note Address: 0x8012C180
 * @note Size: 0x130
 * @note Match: 96.33% (fuzzy)
 *
 * Switches `ctx`'s own +0x74 "anim" substruct (see game/AdvanceAnimTimerAndEvaluate.c's own
 * top comment for the full field-name legend) onto a new channel index
 * (`channelIndex`) and evaluates it at two different times in a row:
 *  1. Commits `channelIndex` as the new `anim->0xBC`, resets the segment
 *     timer to 0, clears the "finished" bit (anim->0 bit 0x80000000),
 *     picks the channel bank (anim->0xD0+0x10 or +0x30, selected by
 *     `channelIndex`'s own 0x8000 bit), looks up+caches its duration,
 *     resets the new channelSet's memoization cache (channelSet->0x1C =
 *     -1), and evaluates it at time 0 - identical shape to
 *     game/AdvanceAnimTimerAndEvaluate.c's own "channel switch requested" branch. If the
 *     new channel has real track data (channelSet->0 s16 > 0), snapshots
 *     its position into both anim->0x94.. and anim->0x88.. (no delta is
 *     computed here, unlike AdvanceAnimTimerAndEvaluate.c).
 *  2. Sets the segment timer to `timer` (the caller-supplied initial
 *     time, NOT 0) and re-evaluates the same channel at that time,
 *     refreshing anim->0x94.. again - but does NOT touch anim->0x88..
 *     this second time.
 * Real struct/field names and function name unconfirmed; no caller found
 * yet. NonMatching - real logic/control-flow/field-offsets all confirmed
 * via disasm cross-check (fuzzy_match_percent high), but MWCC's register
 * allocator picks a different physical register for the local `trackData`
 * pointer (r4 in retail, r3 in every source variation tried here) in both
 * of the identical 3-field copy blocks, cascading into a same-length but
 * differently-scheduled load/store sequence; not chased further (an
 * accepted register-tiebreak class, same as several other project
 * functions).
 */
void SeekAnimChannel(void *ctx, s32 channelIndex, s32 timer) {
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

    M2C_FIELD(anim, s32 *, 0xB8) = timer;
    M2C_FIELD(M2C_FIELD(anim, void **, 0xD4), s32 *, 0x1C) = -1;
    MaybeEvaluateAnimChannel(M2C_FIELD(anim, void **, 0xD4), M2C_FIELD(anim, s32 *, 0xBC) & 0x7FFF, M2C_FIELD(anim, s32 *, 0xB8));

    {
        s32 tx, ty, tz;

        trackData = M2C_FIELD(M2C_FIELD(anim, void **, 0xD4), void **, 4);
        tx = M2C_FIELD(trackData, s32 *, 0x40);
        ty = M2C_FIELD(trackData, s32 *, 0x44);
        M2C_FIELD(anim, s32 *, 0x94) = tx;
        M2C_FIELD(anim, s32 *, 0x98) = ty;
        tz = M2C_FIELD(trackData, s32 *, 0x48);
        M2C_FIELD(anim, s32 *, 0x9C) = tz;
    }
}
