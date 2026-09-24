#include <dolphin/types.h>
#include <game/Actor.h>
#include "game/SwitchAnimChannel.h"

/**
 * @note Address: 0x800111F4
 * @note Size: 0xD8
 * @note Match: 96.30% (instrs, ceiling)
 *
 * Dispatches on `kind` (0-6, anything else no-ops) via a 7-entry jump
 * table. Always caches `kind` into `actor->extraData`'s own +0x7A "state
 * byte" (see game/ForwardExtraDataStateByte0x7A.c) and sets bit 0x800 on
 * its own +0 flags word first. Cases 0/1 clear bit 0x40000000 of that
 * same +0 flags word; cases 2-5 instead set the +0x114 halfword to -1
 * (NOT via the combined game/SetActorExtraDataFields0x114And0x7E.c setter -
 * that one also touches the neighboring +0x7E byte, which this function
 * never does). Case 6 is a deliberate no-op (its own jump-table slot
 * points at the shared tail, same as an out-of-range `kind`). Every case
 * with a real body other than 6 ends by calling
 * `SwitchAnimChannel(actor, channelIndex)` with a fixed per-case channel
 * index (0/2/3/4/5/6); case 6 and any out-of-range `kind` skip that call
 * entirely. Real struct/field names beyond `extraData` itself
 * unconfirmed - `kind`'s own semantic meaning (looks like a per-reaction
 * animation-state selector, given the paired extraData+0x7A "state byte"
 * cache) is a plausible reading, not independently confirmed. `actor`
 * is kept as a raw `s32` (matching every real call site project-wide,
 * which all pass a raw pointer value narrowed to `s32`/cast from an
 * `M2C_FIELD`) rather than retyped to `Actor *`, to avoid an unrelated
 * 34-call-site type change.
 *
 * Every instruction is byte-identical (raw disasm cross-check, 0/54 real
 * mismatches) except the jump table's own relocation target name -
 * MWCC always synthesizes its own unnamed local jump-table object for a
 * computed `switch` dispatch (there's no source-level array to attach
 * retail's real `jumptable_80166478` name to), and this table's own
 * bytes physically overlap game/GameStates.c's own already-claimed
 * giant .data range (0x80164600-0x80166658), so carving out this one
 * sub-range to adopt the real name would require a real physical split
 * of that file - not attempted here. `report.json`'s own
 * `fuzzy_match_percent` reads 100% for this function (a known blind
 * spot for pure relocation-naming diffs), hence the `(instrs)` tag
 * above instead.
 */
void SetActorReactionKindAndSwitchAnim(s32 actorRaw, u32 kind) {
    Actor *actor = (Actor *) actorRaw;
    s32 channelIndex = -1;
    void *extraData = actor->extraData;

    *((u8 *) extraData + 0x7A) = (u8) kind;
    *(u32 *) extraData |= 0x800;

    switch (kind) {
    case 0:
        *(u32 *) extraData &= ~0x40000000;
        channelIndex = 0;
        break;
    case 1:
        *(u32 *) extraData &= ~0x40000000;
        channelIndex = 2;
        break;
    case 2:
        *(u16 *) ((u8 *) extraData + 0x114) = -1;
        channelIndex = 3;
        break;
    case 3:
        *(u16 *) ((u8 *) extraData + 0x114) = -1;
        channelIndex = 4;
        break;
    case 4:
        *(u16 *) ((u8 *) extraData + 0x114) = -1;
        channelIndex = 5;
        break;
    case 5:
        *(u16 *) ((u8 *) extraData + 0x114) = -1;
        channelIndex = 6;
        break;
    case 6:
        break;
    }

    if (channelIndex != -1) {
        SwitchAnimChannel(actor, channelIndex);
    }
}
