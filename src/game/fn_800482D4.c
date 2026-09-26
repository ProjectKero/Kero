#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/SwitchAnimChannel.h"
#include "game/fn_800482D4.h"

extern const f32 lbl_8029D424;

/**
 * @note Address: 0x800482D4
 * @note Size: 0xB8
 *
 * Mode 1 flags the actor's anim record (bit 0x800, +0x7A = 1) and plays
 * channel 5. Mode 0 plays channel 0, unless the record is already in
 * mode 1, where it queues channel 8 (+0xC0) instead if a channel other
 * than 0 or 8 is playing. Always resets the +0x74 float. A channel that
 * is already playing isn't restarted.
 */
void fn_800482D4(Actor *actor, s32 mode) {
    s32 channel = -1;
    u8 *anim = actor->extraData;

    switch (mode) {
    case 0:
        if (anim[0x7A] == 1) {
            s32 current = *(s32 *) (anim + 0xBC);

            if (current != 8 && current != 0) {
                *(s32 *) (anim + 0xC0) = 8;
            }
        } else {
            channel = 0;
        }
        break;
    case 1:
        channel = 5;
        *(u32 *) anim |= 0x800;
        anim[0x7A] = mode;
        break;
    }
    *(f32 *) (anim + 0x74) = lbl_8029D424;
    if (channel != -1 && *(s32 *) (anim + 0xBC) != channel) {
        SwitchAnimChannel(actor, channel);
        *(s32 *) (anim + 0xC0) = -1;
    }
}
