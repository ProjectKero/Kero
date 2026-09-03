#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x8002C990
 * @note Size: 0xB8
 *
 * Same "channels" family as game/ActorEventHandlerCluster_8002772C.c (see that
 * file's header comment for the shared shape and the documented
 * one-instruction `-1` broadcast-path plateau) and sibling of
 * game/ActorEventHandlerCluster_8002772C.c's bit-set variant, at a different
 * field (`+0x102` instead of `+0x18`), plus one extra guard: returns
 * immediately if `list[-3]` itself (the channel-array's owner) is
 * NULL, checked once up front before the usual per-channel NULL
 * checks. NOT byte-matched, same known gap (missing the 2nd pair's
 * real runtime `addi r3, r3, 8`).
 */
typedef struct {
    void *primary;
    void *secondary;
} ChannelPair;

void OpSetChannelBitField0x102(ActorEventRecord *dest, s32 *list) {
    u8 *base = (u8 *) ARG(s32, 3);
    s32 index;
    void *target;

    if (base == NULL) {
        return;
    }

    index = ARG(s32, 2);

    if (index == -1) {
        ChannelPair *pair0 = (ChannelPair *) (base + 0x68);
        ChannelPair *pair1 = (ChannelPair *) ((u8 *) ARG(s32, 3) + 8 + 0x68);

        target = pair0->primary;
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x102) |= list[-1];
        }
        target = pair0->secondary;
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x102) |= list[-1];
        }
        target = pair1->primary;
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x102) |= list[-1];
        }
        target = pair1->secondary;
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x102) |= list[-1];
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x102) |= list[-1];
        }
    }
}
