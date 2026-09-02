#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern f32 lbl_8029CF98;

/* Same "channels" family as game/SetChannelFloatField.c (see that
 * file's header comment for the shared shape and the documented
 * one-instruction `-1` broadcast-path plateau). Sibling of
 * game/SetChannelBitField0x18.c's bit-clear variant, but the mask is
 * a fixed 0x4 (not list[-1]) and it also resets the target's own
 * `+0x48` float to 0.0f. NOT byte-matched, same known gap as
 * game/SetChannelFloatField.c (missing the 2nd pair's real runtime
 * `addi r3, r3, 8` - MWCC folds it into flat immediate offsets here
 * too). */
typedef struct {
    void *primary;
    void *secondary;
} ChannelPair;

/**
 * @note Address: 0x80027BE4
 * @note Size: 0xB8
 */
void MaybeClearChannelFlagAndResetFloat0x48(ActorEventRecord *dest, s32 *list) {
    u8 *base = (u8 *) list[-3];
    s32 index = list[-2];
    f32 zero = lbl_8029CF98;
    void *target;

    if (index == -1) {
        ChannelPair *pair0 = (ChannelPair *) (base + 0x68);
        ChannelPair *pair1 = (ChannelPair *) ((u8 *) list[-3] + 8 + 0x68);

        target = pair0->primary;
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) &= ~4;
            *(f32 *) ((u8 *) target + 0x48) = zero;
        }
        target = pair0->secondary;
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) &= ~4;
            *(f32 *) ((u8 *) target + 0x48) = zero;
        }
        target = pair1->primary;
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) &= ~4;
            *(f32 *) ((u8 *) target + 0x48) = zero;
        }
        target = pair1->secondary;
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) &= ~4;
            *(f32 *) ((u8 *) target + 0x48) = zero;
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) &= ~4;
            *(f32 *) ((u8 *) target + 0x48) = zero;
        }
    }
}
