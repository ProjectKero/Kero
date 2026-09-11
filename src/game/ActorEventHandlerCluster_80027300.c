#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/PlayUISound.h"
#include "game/fn_80045D9C.h"
#include "game/fn_8012C390.h"
#include "game/sweep_80043D68.h"
#include "game/ResolveRelOffsetEntry.h"

extern u8 *lbl_8029C0A8;
extern void *g_levelAssetTable[];
extern u16 lbl_8029C070;
extern u8 lbl_8016902C[];

/**
 * @note Address: 0x80027300
 * @note Size: 0x1C
 *
 * Event-forwarder into dest->result: true if the message-channel state
 * byte at *lbl_8029C0A8 equals 9, matching the same global read/written
 * by game/ActorEventHandlerCluster_80026F00.c's MaybeForwardMessageChannelByte/
 * MaybeShiftMessageChannelHistory siblings. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardMessageChannelIsNine(ActorEventRecord *dest) {
    dest->result = (*lbl_8029C0A8 == 9);
}

/**
 * @note Address: 0x8002731C
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_80043D68 instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue3(s32 unused, void *ctx) {
    fn_80043D68(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x80027340
 * @note Size: 0x38
 *
 * Entry 136 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: if `g_levelAssetTable[list[-1]]` is non-NULL,
 * stashes `list[-1]` into lbl_8029C070, sets g_gameStateFlags' pending-
 * transition bit (0x1000, see include/game/GameState.h), and requests a
 * transition to GAME_STATE_LOGO via g_nextGameStateIndex. Real
 * table/global names unconfirmed.
 */
void OpRequestGameStateTransition(ActorEventRecord *record, void *list) {
    s32 idx = ARG(s32, 1);

    if (g_levelAssetTable[idx] != NULL) {
        lbl_8029C070 = (u16) idx;
        g_gameStateFlags |= 0x1000;
        g_nextGameStateIndex = GAME_STATE_LOGO;
    }
}

/**
 * @note Address: 0x80027378
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table) - `list` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues23(ActorEventRecord *dest, s32 *list) {
    fn_80045D9C(ARG(s32, 2), ARG(s32, 1));
}

/**
 * @note Address: 0x800273A0
 * @note Size: 0x44
 *
 * Entry 332 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: computes a new state (5 if `list[-2]` is
 * non-zero, else 6); if that differs from lbl_8029C0A8's own +0x0 byte,
 * stores `list[-1]` into its own +0x150 field, shifts the old state
 * byte into its own +0x1, writes the new state into +0x0, and clears
 * its own +0x2 byte. Real struct/field names unconfirmed.
 */
void OpAdvanceStateByteAndStorePayload0x150(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    u8 *obj = lbl_8029C0A8;
    s32 newState = (listI[-2] != 0) ? 5 : 6;

    if (newState != obj[0]) {
        *(s32 *) (obj + 0x150) = listI[-1];
        obj[1] = obj[0];
        obj[0] = (u8) newState;
        obj[2] = 0;
    }
}

/**
 * @note Address: 0x800273E4
 * @note Size: 0x48
 *
 * Entry 135 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same forwarding
 * shape as game/fn_80025D38.c, but the target pointer comes from
 * `lbl_8029C0A8` treated as a pointer array, at index `list[-3] + 7`
 * (equivalent to the real disasm's `list[-3]*4 + 0x1C` byte offset)
 * instead of `list[-3]` directly: if non-NULL, forwards it plus
 * `list[-2]`/`list[-1]` to fn_8012C390.
 */
void MaybeForwardTableIndexedPointerAndTwoValues1(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    void **arr = (void **) lbl_8029C0A8;
    void *a = arr[listI[-3] + 7];

    if (a != NULL) {
        fn_8012C390(a, listI[-2], listI[-1]);
    }
}

/**
 * @note Address: 0x8002742C
 * @note Size: 0x38
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Writes a
 * ResolveRelOffsetEntry(dest->ownerPtr, list[-1])+4 result directly into
 * g_levelData's own +0x85F8 field - same "resolve then +4" idiom used by
 * the MaybeForwardResolvedOffsetCallN family still in game/sweep/.
 * `dest`/`list` never read otherwise. Graduated out of the sweep pile -
 * real meaning of the +0x85F8 field unconfirmed.
 */
void MaybeSetLevelDataField0x85F8(ActorEventRecord *dest, s32 *list) {

    *(s32 *) ((u8 *) g_levelData + 0x85F8) = ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-1]) + 4;
}

/**
 * @note Address: 0x80027464
 * @note Size: 0x16C
 *
 * Entry 270 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. Indexes into lbl_8016902C (a large raw table,
 * stride 0xE bytes per `list[-2]` entry) at `+list[-1]*2+2` for an s16
 * value. If non-negative, picks a UI sound id from g_levelData's own
 * +0x77B byte counter (0/1/2/other -> 0x133/0x134/0x135/0x136);
 * otherwise substitutes g_levelData's pending-event-id (+0x29C, unless
 * the +0x4 0x08000000 flag is set, in which case it's -1) - if that
 * equals 0xF, the s16 value from the table is treated as 0 instead;
 * otherwise the sound id becomes 0x169. If a sound id was picked (>=0),
 * plays it. Sets record->result to `(g_levelData->0x77B + 1) *
 * <the s16 value, possibly zeroed above>`. Finally, using
 * `1 << list[-1]` as a bit mask against the same table entry's own
 * +1/+0 bytes: resets g_levelData->0x77B to 0, or increments it
 * (capped at 3).
 */
void MaybeUpdateLevelTallySoundAndCounter(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    u8 *entry = lbl_8016902C + listI[-2] * 0xE;
    s16 *row = (s16 *) entry;
    s32 level = row[listI[-1] + 1];
    s32 soundId = -1;

    if (level >= 0) {
        switch (*(u8 *) ((u8 *) g_levelData + 0x77B)) {
        case 0:
            soundId = 0x133;
            break;
        case 1:
            soundId = 0x134;
            break;
        case 2:
            soundId = 0x135;
            break;
        default:
            soundId = 0x136;
            break;
        }
    } else {
        s32 pendingId = (*(u32 *) ((u8 *) g_levelData + 0x4) & 0x08000000) ? -1 : *(s32 *) ((u8 *) g_levelData + 0x29C);

        if (pendingId == 0xF) {
            level = 0;
        } else {
            soundId = 0x169;
        }
    }

    if (soundId >= 0) {
        MaybePlayUISound(soundId);
    }
    {
        s32 counter = *(u8 *) ((u8 *) g_levelData + 0x77B);

        record->result = (counter + 1) * level;
    }

    if (entry[1] & (1 << listI[-1])) {
        *(u8 *) ((u8 *) g_levelData + 0x77B) = 0;
        return;
    }
    if (entry[0] & (1 << listI[-1])) {
        *(u8 *) ((u8 *) g_levelData + 0x77B) += 1;
        if (*(u8 *) ((u8 *) g_levelData + 0x77B) > 3) {
            *(u8 *) ((u8 *) g_levelData + 0x77B) = 3;
        }
    }
}

/**
 * @note Address: 0x800275D0
 * @note Size: 0x50
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. Indexes g_levelData's per-player record
 * array (its own `+0xE` byte selects the player, `+0x14` sub-offset)
 * and stores `list[-1]` into that player's own `+0x70` byte - unless
 * g_levelData's "mode" (its own `+0x29C` field, or -1 if bit
 * 0x08000000 of its `+4` flags is set) is 0xF AND the existing value
 * is already >= list[-1] (a min-tracking guard specific to that one
 * mode).
 */
void OpSetSlotByteField0x70(ActorEventRecord *dest, s32 *list) {
    PlayerRecord *records = (PlayerRecord *) g_levelData;
    u8 idx = *(u8 *) ((u8 *) g_levelData + 0xE);
    u32 flags = *(u32 *) ((u8 *) g_levelData + 4);
    u8 *slot = (u8 *) &records[idx] + 0x14;
    s32 mode;

    if (flags & 0x08000000) {
        mode = -1;
    } else {
        mode = *(s32 *) ((u8 *) g_levelData + 0x29C);
    }

    if (mode == 0xF) {
        if (*(u8 *) (slot + 0x70) < ARG(s32, 1)) {
            return;
        }
    }
    *(u8 *) (slot + 0x70) = (u8) list[-1];
}
