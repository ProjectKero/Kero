#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/MaybeGetAnimChannelDuration.h"
#include "game/MaybeEvaluateAnimChannel.h"
#include "game/MaybeCacheAnimChannelOrigin.h"
#include "game/AdvanceAnimTimerAndEvaluate.h"

/**
 * @note Address: 0x8012BF64
 * @note Size: 0x21C
 * @note Match: 63.35% (fuzzy)
 *
 * `ctx`'s own +0x74 "anim" substruct fields confirmed this pass (all
 * struct/field names below are this pass's own naming, not retail's):
 *   +0x00 s32 flags     - bit 0x80000000 "finished", bit 0x40000000 "no loop"
 *   +0x88/0x8C/0x90 f32  - position snapshot taken only when a channel becomes active
 *   +0x94/0x98/0x9C f32  - last frame's evaluated position (delta baseline)
 *   +0xA0/0xA4/0xA8 f32  - OUTPUT: this frame's position delta
 *   +0xB8 u32            - running timer within the current segment
 *   +0xBC s32            - current channel index (top bit selects bank)
 *   +0xC0 s32            - pending channel index, -1 = none requested
 *   +0xC4 f32            - per-channel time-scale/rate
 *   +0xC8 s32            - cached MaybeGetAnimChannelDuration() result
 *   +0xD0 void*          - channel-bank base (descriptor array, 2 banks 0x20 apart... actually +0x10/+0x30, i.e. one AnimChannelDesc-worth apart)
 *   +0xD4 void*          - active bank's channelSet pointer (`+0xD0+0x10` or `+0xD0+0x30`, selected by whether the raw channel index's 0x8000 bit is set)
 *
 * Flow, confirmed via direct disasm (build/GKREB2/asm/auto_01_8012B5C0_text.s):
 *  1. `anim->0xB8 += (s32) (lbl_8029FD74 * anim->0xC4 * delta)` - timer advance.
 *  2. If the timer now EXCEEDS `anim->0xC8` (current segment duration):
 *     - `flags & 0x40000000` (no-loop): clamp the timer to the duration and
 *       set the "finished" bit (0x80000000); don't touch the active channel.
 *     - else if `anim->0xC0 >= 0` (a channel switch was requested): commit
 *       it as the new `anim->0xBC`, reset the timer to 0, clear "finished",
 *       pick the channel bank, look up+cache the new duration, reset the
 *       new channelSet's own memoization cache (`channelSet->0x1C = -1`),
 *       evaluate it once at time 0, and (if it has real channel data)
 *       snapshot its position into both +0x88.. and +0x94.. Consumes the
 *       pending request (`anim->0xC0 = -1`).
 *     - else (plain loop): `anim->0xB8 -= anim->0xC8` (wrap the timer) and
 *       re-anchor +0x94/+0x98/+0x9C to the CURRENT channel's own loop-start
 *       position via MaybeCacheAnimChannelOrigin.
 *  3. Unconditionally: MaybeEvaluateAnimChannel(channelSet, channelIndex,
 *     timer) - refresh the active channel's blended position.
 *  4. `anim->0xA0/0xA4/0xA8 = trackData.pos - anim->0x94/0x98/0x9C` (real
 *     ps_sub pair+scalar, reproduced here as equivalent plain scalar math -
 *     not proven byte-identical, same convention as
 *     game/ShopMenuGrid.c's own inline blend), then `anim->0x94..` is
 *     updated to the new position for next frame's delta.
 *  5. If `ctx->0x10 & 0x10000000` (the same "mirror" flag bit
 *     game/RenderSlotItems.c's own `SetChannelMtxMirrored` call checks),
 *     the just-computed delta is further scaled by `ctx->0x68/0x6C/0x70`
 *     (a per-`ctx` mirror-scale vector).
 *
 * Return value: confirmed unused by ShopMenuGrid.c's own call site (a
 * bare expression-statement) - real source register is a leftover
 * paired-single value from the position-delta math, not a deliberate
 * return; reproduced loosely as the just-computed delta's X component.
 */
f32 AdvanceAnimTimerAndEvaluate(void *ctx, f32 delta) {
    extern const f32 lbl_8029FD74; /* .sdata2 float constant - shared frame-timing scale, same lbl_8029xxxx family as game/ShopMenuGrid.c's own constants */

    void *anim = M2C_FIELD(ctx, void **, 0x74);
    u32 timer;
    s32 duration;

    M2C_FIELD(anim, u32 *, 0xB8) = M2C_FIELD(anim, u32 *, 0xB8) +
        (u32) (s32) (lbl_8029FD74 * (M2C_FIELD(anim, f32 *, 0xC4) * delta));

    timer = M2C_FIELD(anim, u32 *, 0xB8);
    duration = M2C_FIELD(anim, s32 *, 0xC8);

    if (timer > (u32) duration) {
        if (M2C_FIELD(anim, s32 *, 0) & 0x40000000) {
            M2C_FIELD(anim, u32 *, 0xB8) = (u32) duration;
            M2C_FIELD(anim, s32 *, 0) = M2C_FIELD(anim, s32 *, 0) | 0x80000000;
        } else {
            s32 pending = M2C_FIELD(anim, s32 *, 0xC0);

            if (pending >= 0) {
                void *anim2 = M2C_FIELD(ctx, void **, 0x74); /* re-read fresh, matches retail */
                void *bankBase;
                void *channelSet;

                M2C_FIELD(anim2, s32 *, 0xBC) = pending;
                M2C_FIELD(anim2, u32 *, 0xB8) = 0;
                M2C_FIELD(anim2, s32 *, 0) = M2C_FIELD(anim2, s32 *, 0) & 0x7FFFFFFF;

                bankBase = M2C_FIELD(anim2, void **, 0xD0);
                channelSet = (pending < 0x8000)
                    ? (void *) ((u8 *) bankBase + 0x10)
                    : (void *) ((u8 *) bankBase + 0x30);
                M2C_FIELD(anim2, void **, 0xD4) = channelSet;

                M2C_FIELD(anim2, s32 *, 0xC8) = MaybeGetAnimChannelDuration(channelSet, pending & 0x7FFF);
                M2C_FIELD(channelSet, s32 *, 0x1C) = -1;
                MaybeEvaluateAnimChannel(channelSet, M2C_FIELD(anim2, s32 *, 0xBC) & 0x7FFF, M2C_FIELD(anim2, u32 *, 0xB8));

                channelSet = M2C_FIELD(anim2, void **, 0xD4);
                if ((s16) M2C_FIELD(channelSet, s16 *, 0) > 0) {
                    void *trackData = M2C_FIELD(channelSet, void **, 4);
                    M2C_FIELD(anim2, s32 *, 0x94) = M2C_FIELD(trackData, s32 *, 0x40);
                    M2C_FIELD(anim2, s32 *, 0x98) = M2C_FIELD(trackData, s32 *, 0x44);
                    M2C_FIELD(anim2, s32 *, 0x9C) = M2C_FIELD(trackData, s32 *, 0x48);
                    M2C_FIELD(anim2, s32 *, 0x88) = M2C_FIELD(anim2, s32 *, 0x94);
                    M2C_FIELD(anim2, s32 *, 0x8C) = M2C_FIELD(anim2, s32 *, 0x98);
                    M2C_FIELD(anim2, s32 *, 0x90) = M2C_FIELD(anim2, s32 *, 0x9C);
                }
                M2C_FIELD(anim, s32 *, 0xC0) = -1;
            } else {
                f32 *origin;

                M2C_FIELD(anim, u32 *, 0xB8) = timer - (u32) duration;
                origin = MaybeCacheAnimChannelOrigin(M2C_FIELD(anim, void **, 0xD4), M2C_FIELD(anim, s32 *, 0xBC) & 0x7FFF);
                M2C_FIELD(anim, f32 *, 0x94) = origin[0];
                M2C_FIELD(anim, f32 *, 0x98) = origin[1];
                M2C_FIELD(anim, f32 *, 0x9C) = origin[2];
            }
        }
    }

    {
        void *channelSet = M2C_FIELD(anim, void **, 0xD4);
        void *trackData;
        f32 deltaX, deltaY, deltaZ;

        MaybeEvaluateAnimChannel(channelSet, M2C_FIELD(anim, s32 *, 0xBC) & 0x7FFF, M2C_FIELD(anim, u32 *, 0xB8));

        trackData = M2C_FIELD(channelSet, void **, 4);
        deltaX = M2C_FIELD(trackData, f32 *, 0x40) - M2C_FIELD(anim, f32 *, 0x94);
        deltaY = M2C_FIELD(trackData, f32 *, 0x44) - M2C_FIELD(anim, f32 *, 0x98);
        deltaZ = M2C_FIELD(trackData, f32 *, 0x48) - M2C_FIELD(anim, f32 *, 0x9C);
        M2C_FIELD(anim, f32 *, 0xA0) = deltaX;
        M2C_FIELD(anim, f32 *, 0xA4) = deltaY;
        M2C_FIELD(anim, f32 *, 0xA8) = deltaZ;

        M2C_FIELD(anim, f32 *, 0x94) = M2C_FIELD(trackData, f32 *, 0x40);
        M2C_FIELD(anim, f32 *, 0x98) = M2C_FIELD(trackData, f32 *, 0x44);
        M2C_FIELD(anim, f32 *, 0x9C) = M2C_FIELD(trackData, f32 *, 0x48);

        if (M2C_FIELD(ctx, s32 *, 0x10) & 0x10000000) {
            deltaX *= M2C_FIELD(ctx, f32 *, 0x68);
            deltaY *= M2C_FIELD(ctx, f32 *, 0x6C);
            deltaZ *= M2C_FIELD(ctx, f32 *, 0x70);
            M2C_FIELD(anim, f32 *, 0xA0) = deltaX;
            M2C_FIELD(anim, f32 *, 0xA4) = deltaY;
            M2C_FIELD(anim, f32 *, 0xA8) = deltaZ;
        }

        return deltaX;
    }
}
