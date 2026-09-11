#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/GameState.h"
#include "game/SaveSlotState.h"
#include "game/AmbientSoundChannel.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/fn_8013F684.h"
#include "game/fn_8013F718.h"
#include "game/sweep_8013F710.h"
#include "game/StateByte8029C142Cluster.h"

/* MaybeGetEndingStateByte's real return type (u8) is a genuine,
 * unfixable dual-prototype mismatch, same class as game/
 * ActorEventHandlerCluster_8002D488.c's MaybeGetActorSubStateFlagByte -
 * independently re-verified this pass (switching just the return type
 * to u8 here reproduces the documented 91.25% fuzzy match exactly, a
 * real extra zero-extend this call site's own bytes don't have). */
extern s32 MaybeGetEndingStateByte(void);

extern u8 lbl_80262520[0xa0];
extern u8 lbl_802624E0[0x40];
extern f32 lbl_8029CFCC;
extern f32 lbl_8029CFD0;
extern const f32 kActorEventFloatZero; /* 0.0f, see e.g. ActorEventHandlerCluster_8002772C.c */
extern f32 lbl_8029CFD4;
extern u8 lbl_8029C174[1];
extern u8 lbl_8029C141;

/**
 * @note Address: 0x80029FFC
 * @note Size: 0x7C
 *
 * Entry 214 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `list` is unused. Same "GrowState" progress
 * struct shape as GameBoot.c's `MaybeAdvanceGrowState` users
 * (`unk0` = active flag, `unk4`/`unk8` = progress/target floats):
 * if `lbl_80262520` is active, `record->result = (lbl_80262520+4 >=
 * lbl_80262520+8)`; else if `lbl_802624E0` is active, same compare on
 * it; else `record->result = 1`.
 *
 * NonMatching (24/0x7C bytes): logic/values confirmed correct, but
 * retail's true/false-branch merge point for each `>=` compare
 * generates a `b`-then-fallthrough shape our compile doesn't reproduce
 * (tried both a direct boolean assignment and explicit if/else-with-
 * return); not chased further.
 */
void MaybeGetGrowStateProgressComplete(ActorEventRecord *record, void *list) {
    if (lbl_80262520[0] != 0) {
        if (*(f32 *) (lbl_80262520 + 4) >= *(f32 *) (lbl_80262520 + 8)) {
            record->result = 1;
        } else {
            record->result = 0;
        }
        return;
    }
    if (lbl_802624E0[0] != 0) {
        if (*(f32 *) (lbl_802624E0 + 4) >= *(f32 *) (lbl_802624E0 + 8)) {
            record->result = 1;
        } else {
            record->result = 0;
        }
        return;
    }
    record->result = 1;
}

/**
 * @note Address: 0x8002A078
 * @note Size: 0x98
 *
 * Entry 440 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. Clears `lbl_80262520`'s
 * active flag, calls `fn_8013F684(lbl_802624E0, fn_800B9B10(5))`,
 * `fn_8013F718(lbl_802624E0, list[-1], lbl_8029CFCC, lbl_8029CFD0,
 * kActorEventFloatZero, lbl_8029CFD4)`, then `fn_8013F710(lbl_802624E0, 1)`.
 * If `lbl_802624E0`'s active flag came back exactly 1, also sets bit 0
 * of its own `unk3` byte. True 100%.
 */
void MaybeInitSecondGrowState(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    lbl_80262520[0] = 0;
    fn_8013F684(lbl_802624E0, fn_800B9B10(5));
    fn_8013F718(lbl_802624E0, args[-1], lbl_8029CFCC, lbl_8029CFD0, kActorEventFloatZero, lbl_8029CFD4);
    fn_8013F710((s8 *) lbl_802624E0, 1);

    if (lbl_802624E0[0] == 1) {
        lbl_802624E0[3] |= 1;
    }
}

/**
 * @note Address: 0x8002A110
 * @note Size: 0xB4
 *
 * Entry 8 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via a raw
 * table-bytes scan of the retail DOL. Left as an empty stub: disasm
 * shows a dynamically-realigned Vec4-sized stack frame built from 2
 * overlapping `psq_l ..., 0, qr2` DEQUANTIZE loads per output (offsets
 * differing by only 2 bytes, e.g. reading samples at +0x14 and +0x16
 * as one pair, then +0x16 and +0x18 as the next) against a real scale
 * pair at `lbl_8029BFFC`, applied twice (from `list[-3]`/`list[-2]`,
 * each a single word holding 2+ packed 16-bit samples) into 2 Vec4
 * scratch buffers, then `fn_801400A0(list[-4], list[-1]_as_float,
 * scratch1, scratch2)` and a `lbl_80262520`-active-flag byte set.
 * Reads like a packed-rotation/quaternion decompression - real GQR2
 * quantize-load format and exact field semantics not confirmed enough
 * to hand-write correctly; not guessed.
 */
void fn_8002A110(ActorEventRecord *record, void *list) {
}

/**
 * @note Address: 0x8002A1C4
 * @note Size: 0x18
 *
 * Event-forwarder: ORs the 0x40 bit into dest->flags1 and stores
 * list[-1] into dest->field0x18. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardSetActorFlagsAndField0x18(ActorEventRecord *dest, s32 *list) {
    dest->flags1 |= 0x40;
    dest->field0x18 = list[-1];
}

/**
 * @note Address: 0x8002A1DC
 * @note Size: 0x30
 *
 * Event-forwarder: stores the already-named MaybeGetEndingStateByte()'s
 * return value into dest->result. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardEndingStateByte(ActorEventRecord *dest) {
    dest->result = MaybeGetEndingStateByte();
}

/**
 * @note Address: 0x8002A20C
 * @note Size: 0x20
 *
 * Entry 496 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. Stores `list[-1]` (truncated
 * to a byte) into `lbl_8029C174`, sets `g_gameStateFlags`'s
 * pending-transition bit, and requests a transition to
 * `GAME_STATE_ENDING` (18) - the same idiom as
 * HubTransitionAwaitSaveSlotSelectLoad.c's `g_nextGameStateIndex = ...;
 * g_gameStateFlags |= 0x1000;`. True 100%.
 */
void OpRequestEndingTransition(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    lbl_8029C174[0] = (u8) args[-1];
    g_gameStateFlags |= 0x1000;
    g_nextGameStateIndex = GAME_STATE_ENDING;
}

/**
 * @note Address: 0x8002A22C
 * @note Size: 0x64
 *
 * Entry 484 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `key = ARG(s32,1) + 1`. If `key` matches
 * `g_currentSaveSlot`'s own `unk6`/`unk7`/`unk8` byte (a small 3-slot
 * recently-used key cache), `dest->result = 3`; otherwise `dest->result
 * = g_currentSaveSlot[ARG(s32,1)]->unk9` (a byte, indexed by
 * ARG(s32,1) directly off the state base - likely a per-key data table
 * starting right after the 3-slot cache).
 *
 * TRUE 100% (raw_bytes_match 25/25). The old `raw`/`key` register-role
 * swap (raw in retail's r6/key in r4, opposite in ours) was fixed by
 * declaring `key` textually BEFORE `raw` (even though `raw` is computed
 * first and `key` depends on it) - declaration order affects register
 * class assignment here independent of the actual init/use order,
 * same general class as [[kero_and_operand_order_byte_temp]] but for
 * plain register choice rather than a commutative-op operand order.
 */
void OpCheckSoundEngineKeyCache(ActorEventRecord *dest, s32 *list) {
    u8 *state = (u8 *) g_currentSaveSlot;
    s32 key;
    s32 raw = ARG(s32, 1);
    key = raw + 1;

    if (state[6] == key) {
        dest->result = 3;
        return;
    }
    if (state[7] == key) {
        dest->result = 3;
        return;
    }
    if (state[8] == key) {
        dest->result = 3;
        return;
    }
    dest->result = state[raw + 9];
}

/**
 * @note Address: 0x8002A290
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards a hardcoded 0
 * plus 2 argSlots values (real pan/volume inputs, forwarded 2 calls
 * deep to MaybeSetSoundChannelVolume - see game/AmbientSoundChannel.c)
 * to the already-named MaybeSetAmbientSoundChannelVolume, discarding its
 * return value.
 */
void OpForwardZeroTwoValues1(ActorEventRecord *dest, s32 *list) {
    MaybeSetAmbientSoundChannelVolume(0, ARG(s32, 2), ARG(s32, 1));
}

/**
 * @note Address: 0x8002A2C0
 * @note Size: 0x40
 *
 * Event-forwarder shape: if g_currentSaveSlot's own +0xB6 bgmVolume field
 * (include/game/GameSettings.h/SaveSlotState.h) has bit 2 set (bgmVolume
 * is a 0-3 slider, so this fires at levels 2/3), forwards `list[-1]` (the
 * requested channel+1) to MaybeSetAmbientSoundChannel; otherwise forwards
 * 0 (stop). TRUE 100% match, confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_8002A2C0_text.s).
 */
void OpForwardAmbientSoundChannelIfEnabled(void *owner, void *list) {
    s32 channelPlusOne;

    if (((SaveSlotData *) g_currentSaveSlot)->bgmVolume & 2) {
        channelPlusOne = ARG(s32, 1);
    } else {
        channelPlusOne = 0;
    }
    MaybeSetAmbientSoundChannel(0, channelPlusOne);
}

/**
 * @note Address: 0x8002A300
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_80094BF4 instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue4(s32 unused, void *ctx) {
    fn_80094BF4(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002A324
 * @note Size: 0xC
 *
 * A cohesive, retail-contiguous trio operating on the same global byte
 * counter lbl_8029C141, all reached only through g_actorInitValueHandlers
 * and 0-arg (no `list` use): a getter forwarding the counter into
 * dest->result, an incrementer, and a reset-to-0. All 3 confirmed TRUE
 * 100%. Graduated out of the sweep pile as one unit - real meaning of the
 * counter unconfirmed.
 */
void MaybeForwardCounterByte0x141(ActorEventRecord *dest) {
    dest->result = lbl_8029C141;
}

/**
 * @note Address: 0x8002A330
 * @note Size: 0x10
 *
 * Sibling of MaybeForwardCounterByte0x141 above (retail-contiguous,
 * immediately following it): increments lbl_8029C141 by 1. True 100%.
 */
void MaybeIncrementCounterByte0x141(void) {
    lbl_8029C141 += 1;
}

/**
 * @note Address: 0x8002A340
 * @note Size: 0xC
 *
 * Sibling of MaybeForwardCounterByte0x141/MaybeIncrementCounterByte0x141
 * above (retail-contiguous, immediately following them): resets
 * lbl_8029C141 to 0. True 100%.
 */
void MaybeResetCounterByte0x141(void) {
    lbl_8029C141 = 0;
}
