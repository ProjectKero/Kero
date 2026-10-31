#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ShapeSkinning.h"
#include "game/RenderSlotExtraData.h"
#include "game/SetActorReactionKindAndSwitchAnim.h"

/**
 * @note Address: 0x800111F4
 * @note Size: 0xD8
 * @note Match: 100%
 *
 * Sets the actor's pose to `kind` (read back by OpGetActorPose), sets
 * flags bit 0x800, and switches to that pose's animation channel. Poses
 * 0/1 clear flags bit 0x40000000 and use channels 0/2; poses 2-5 clear
 * markerSfx to -1 (without touching the neighbouring byte, unlike
 * SetRenderSlotMarker) and use channels 3-6. Pose 6 and any other value
 * switch no channel.
 */
void SetActorReactionKindAndSwitchAnim(Actor *actor, u32 kind) {
    s32 channelIndex = -1;
    RenderSlotExtraData *extraData = actor->extraData;

    extraData->pose = kind;
    extraData->flags |= RENDER_SLOT_POSE_SET;

    switch (kind) {
    case 0:
        extraData->flags &= ~RENDER_SLOT_ANIM_HOLD;
        channelIndex = 0;
        break;
    case 1:
        extraData->flags &= ~RENDER_SLOT_ANIM_HOLD;
        channelIndex = 2;
        break;
    case 2:
        extraData->markerSfx = -1;
        channelIndex = 3;
        break;
    case 3:
        extraData->markerSfx = -1;
        channelIndex = 4;
        break;
    case 4:
        extraData->markerSfx = -1;
        channelIndex = 5;
        break;
    case 5:
        extraData->markerSfx = -1;
        channelIndex = 6;
        break;
    case 6:
        break;
    }

    if (channelIndex != -1) {
        SwitchAnimChannel(actor, channelIndex);
    }
}
