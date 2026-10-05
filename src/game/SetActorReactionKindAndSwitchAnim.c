#include <dolphin/types.h>
#include <game/Actor.h>
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/SetActorReactionKindAndSwitchAnim.h"

/**
 * @note Address: 0x800111F4
 * @note Size: 0xD8
 * @note Match: 100% (fuzzy)
 *
 * Dispatches on `kind` (0-6, anything else no-ops) in a switch. Always caches `kind` into
 * `actor->extraData`'s own +0x7A "state byte" (see
 * game/ForwardExtraDataStateByte0x7A.c) and sets bit 0x800 on its own +0
 * flags word first. Cases 0/1 clear bit 0x40000000 of that same +0
 * flags word; cases 2-5 instead set the +0x114 halfword to -1 (NOT via
 * the combined game/SetActorExtraDataFields0x114And0x7E.c setter - that
 * one also touches the neighboring +0x7E byte, which this function
 * never does). Case 6 is a deliberate no-op. Every case with a real body
 * other than 6 ends by calling `SwitchAnimChannel(actor, channelIndex)`
 * with a fixed per-case channel index (0/2/3/4/5/6); case 6 and any
 * out-of-range `kind` skip that call entirely. Real struct/field names
 * beyond `extraData` itself unconfirmed - `kind`'s own semantic meaning
 * (looks like a per-reaction animation-state selector, given the paired
 * extraData+0x7A "state byte" cache) is a plausible reading, not
 * independently confirmed.
 */
void SetActorReactionKindAndSwitchAnim(Actor *actor, u32 kind) {
    s32 channelIndex = -1;
    RenderSlotExtraData *extraData = actor->extraData;

    extraData->pose = (u8) kind;
    extraData->flags |= 0x800;

    switch (kind) {
    case 0:
        extraData->flags &= ~0x40000000;
        channelIndex = 0;
        break;
    case 1:
        extraData->flags &= ~0x40000000;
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

/* Alignment padding after the .data of the unit before it. */
__declspec(section ".data") u32 gap_05_80166494_data[1] = {
    0x00000000,
};
