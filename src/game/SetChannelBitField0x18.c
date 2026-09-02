#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/* Same "channels" family as game/SetChannelFloatField.c (see that
 * file's header comment for the shared shape and the documented
 * one-instruction `-1` broadcast-path plateau). This pair of siblings
 * are bit-mask variants targeting the `+0x18` u16 field instead of a
 * plain float store. NOT byte-matched, same known gap as
 * game/SetChannelFloatField.c (missing the 2nd pair's real runtime
 * `addi r3, r3, 8` - MWCC folds it into flat immediate offsets here
 * too). */
typedef struct {
    void *primary;
    void *secondary;
} ChannelPair;

/**
 * @note Address: 0x80027C9C
 * @note Size: 0xB0
 *
 * Bit-clear variant: ANDs `~list[-1]` into each selected channel's
 * `+0x18` u16 field (clears the bits set in `list[-1]`).
 */
void MaybeClearChannelBitField0x18(ActorEventRecord *dest, s32 *list) {
    u8 *base = (u8 *) list[-3];
    s32 index = list[-2];
    void *target;

    if (index == -1) {
        ChannelPair *pair0 = (ChannelPair *) (base + 0x68);
        ChannelPair *pair1 = (ChannelPair *) ((u8 *) list[-3] + 8 + 0x68);

        target = pair0->primary;
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) &= ~list[-1];
        }
        target = pair0->secondary;
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) &= ~list[-1];
        }
        target = pair1->primary;
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) &= ~list[-1];
        }
        target = pair1->secondary;
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) &= ~list[-1];
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) &= ~list[-1];
        }
    }
}

/**
 * @note Address: 0x80027D4C
 * @note Size: 0xB0
 *
 * Bit-set variant (sibling of MaybeClearChannelBitField0x18, `or`
 * instead of `andc`): ORs `list[-1]` into each selected channel's
 * `+0x18` u16 field.
 */
void MaybeSetChannelBitField0x18(ActorEventRecord *dest, s32 *list) {
    u8 *base = (u8 *) list[-3];
    s32 index = list[-2];
    void *target;

    if (index == -1) {
        ChannelPair *pair0 = (ChannelPair *) (base + 0x68);
        ChannelPair *pair1 = (ChannelPair *) ((u8 *) list[-3] + 8 + 0x68);

        target = pair0->primary;
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) |= list[-1];
        }
        target = pair0->secondary;
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) |= list[-1];
        }
        target = pair1->primary;
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) |= list[-1];
        }
        target = pair1->secondary;
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) |= list[-1];
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) |= list[-1];
        }
    }
}
