#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x8002C76C
 * @note Size: 0xC0
 *
 * Same "channels" family as game/ActorEventHandlerCluster_8002772C.c (see that
 * file's header comment for the shared shape and the documented
 * one-instruction `-1` broadcast-path plateau). Conditional-float
 * variant: writes `list[-1]` (as f32, loaded once and reused) into
 * each selected channel's `+0x50` field, but only when `list[-4]`
 * (re-read fresh for every channel, not cached) is non-zero - an
 * extra gate beyond the channel-pointer NULL check. NOT byte-matched,
 * same known gap (missing the 2nd pair's real runtime
 * `addi r3, r3, 8`).
 */
typedef struct {
    void *primary;
    void *secondary;
} ChannelPair;

void OpSetChannelFloatField0x50Conditional(ActorEventRecord *dest, s32 *list) {
    u8 *base = (u8 *) ARG(s32, 3);
    s32 index = ARG(s32, 2);
    f32 value = ARG(f32, 1);
    void *target;

    if (index == -1) {
        ChannelPair *pair0 = (ChannelPair *) (base + 0x68);
        ChannelPair *pair1 = (ChannelPair *) ((u8 *) ARG(s32, 3) + 8 + 0x68);

        target = pair0->primary;
        if (target != NULL) {
            if (ARG(s32, 4) != 0) {
                *(f32 *) ((u8 *) target + 0x50) = value;
            }
        }
        target = pair0->secondary;
        if (target != NULL) {
            if (ARG(s32, 4) != 0) {
                *(f32 *) ((u8 *) target + 0x50) = value;
            }
        }
        target = pair1->primary;
        if (target != NULL) {
            if (ARG(s32, 4) != 0) {
                *(f32 *) ((u8 *) target + 0x50) = value;
            }
        }
        target = pair1->secondary;
        if (target != NULL) {
            if (ARG(s32, 4) != 0) {
                *(f32 *) ((u8 *) target + 0x50) = value;
            }
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            if (ARG(s32, 4) != 0) {
                *(f32 *) ((u8 *) target + 0x50) = value;
            }
        }
    }
}
