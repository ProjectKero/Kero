#include <dolphin/types.h>
#include "game/SelectScreenState.h"
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/PlayUISound.h"
#include "game/RequestCourseSelectTransitionOut.h"
#include "game/SetAnimChannelNodeFlag.h"
#include "game/sweep_80043D68.h"
#include "game/ResolveRelOffsetEntry.h"
#include "game/OpForwardActorInitValue3.h"
#include "game/OpIsSelectScreenPhase9.h"
#include "game/OpForwardTwoValues23.h"
#include "game/OpSetLevelDataField0x85F8.h"
#include "game/OpSetSlotByteField0x70.h"

extern void *g_stateAssetTable[];
extern u16 lbl_8029C070;
extern u8 lbl_8016902C[];

/**
 * @note Address: 0x80027300
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Stores whether the active select screen is in phase 9 in dest->result.
 * Reached only through g_actorEventOpcodeTable.
 */
void OpIsSelectScreenPhase9(ActorEventRecord *dest, void *stack) {
    dest->result = (g_selectScreenState.common->phase == 9);
}

/**
 * @note Address: 0x8002731C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to fn_80043D68 (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue3(ActorEventRecord *unused, void *ctx) {
    fn_80043D68(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x80027340
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Entry 136 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: if `g_stateAssetTable[stack[-1]]` is non-NULL,
 * stashes `stack[-1]` into lbl_8029C070, sets g_gameStateFlags' pending-
 * transition bit (0x1000, see include/game/GameState.h), and requests a
 * transition to GAME_STATE_LOGO via g_nextGameStateIndex. Real
 * table/global names unconfirmed.
 */
void OpRequestGameStateTransition(ActorEventRecord *record, void *stack) {
    s32 idx = ((s32 *) stack)[-1];

    if (g_stateAssetTable[idx] != NULL) {
        lbl_8029C070 = (u16) idx;
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        g_nextGameStateIndex = GAME_STATE_LOGO;
    }
}

/**
 * @note Address: 0x80027378
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues23(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    RequestCourseSelectTransitionOut(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x800273A0
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Course select: moves to phase 5 (stack[-2] nonzero) or 6, unless already
 * there, storing stack[-1] in field0x150 and latching the previous phase.
 * Entry 332 of g_actorEventOpcodeTable.
 */
void OpAdvanceStateByteAndStorePayload0x150(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    CourseSelectState *state = g_selectScreenState.courseSelect;
    s32 newPhase = (listI[-2] != 0) ? 5 : 6;

    if (newPhase != state->phase) {
        state->field0x150 = listI[-1];
        state->prevPhase = state->phase;
        state->phase = (u8) newPhase;
        state->phaseEntered = 0;
    }
}

/**
 * @note Address: 0x800273E4
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Same forwarding shape as game/fn_80025D38.c, but the target pointer comes
 * from `g_selectScreenState` treated as a pointer array, at index `stack[-3] + 7`
 * (equivalent to the real disasm's `stack[-3]*4 + 0x1C` byte offset) instead
 * of `stack[-3]` directly: if non-NULL, forwards it plus
 * `stack[-2]`/`stack[-1]` to SetAnimChannelNodeFlag.
 */
void OpForwardTableIndexedPointerAndTwoValues1(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    void **arr = (void **) g_selectScreenState.courseSelect;
    void *a = arr[listI[-3] + 7];

    if (a != NULL) {
        SetAnimChannelNodeFlag(a, listI[-2], listI[-1]);
    }
}

/**
 * @note Address: 0x8002742C
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable. Writes a
 * ResolveRelOffsetEntry(dest->ownerPtr, stack[-1])+4 result directly
 * into g_levelData's own +0x85F8 field - same "resolve then +4" idiom
 * used by the OpForwardResolvedOffsetCallN family. `dest`/`stack`
 * never read otherwise.
 */
void OpSetLevelDataField0x85F8(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    *(s32 *) ((u8 *) g_levelData + 0x85F8) = ResolveRelOffsetEntry((s32) dest->ownerPtr, stack[-1]) + 4;
}

/**
 * @note Address: 0x80027464
 * @note Size: 0x16C
 * @note Match: 100% (fuzzy)
 *
 * Indexes into lbl_8016902C (a large raw table, stride 0xE bytes per
 * `stack[-2]` entry) at `+stack[-1]*2+2` for an s16 value. If non-negative,
 * picks a UI sound id from g_levelData's own +0x77B byte counter (0/1/2/other
 * -> 0x133/0x134/0x135/0x136); otherwise substitutes g_levelData's
 * pending-event-id (+0x29C, unless the +0x4 0x08000000 flag is set, in which
 * case it's -1) - if that equals 0xF, the s16 value from the table is treated
 * as 0 instead; otherwise the sound id becomes 0x169. If a sound id was
 * picked (>=0), plays it. Sets record->result to `(g_levelData->0x77B + 1) *
 * <the s16 value, possibly zeroed above>`. Finally, using `1 << stack[-1]` as
 * a bit mask against the same table entry's own +1/+0 bytes: resets
 * g_levelData->0x77B to 0, or increments it (capped at 3).
 */
void OpUpdateLevelTallySoundAndCounter(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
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
 * @note Match: 100% (fuzzy)
 *
 * Indexes g_levelData's per-player record
 * array (its own `+0xE` byte selects the player, `+0x14` sub-offset)
 * and stores `stack[-1]` into that player's own `+0x70` byte - unless
 * g_levelData's "mode" (its own `+0x29C` field, or -1 if bit
 * 0x08000000 of its `+4` flags is set) is 0xF AND the existing value
 * is already >= stack[-1] (a min-tracking guard specific to that one
 * mode).
 */
void OpSetSlotByteField0x70(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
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
        if (*(u8 *) (slot + 0x70) < stack[-1]) {
            return;
        }
    }
    *(u8 *) (slot + 0x70) = (u8) stack[-1];
}
