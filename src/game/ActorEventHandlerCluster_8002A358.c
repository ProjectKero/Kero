#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/SoundEngineState.h"
#include "game/NewGameSetup.h"
#include "game/fn_80094AD0.h"

/* fn_80094BD0/fn_80094BD8's real signatures (game/StateByte8029C142Cluster.c)
 * are u8(void)/void(s8) - kept local with this file's own original,
 * looser (s32 return / s32 arg) shapes since matching the real header's
 * narrower types changes these already-matched functions' generated
 * code (register allocation is sensitive to the exact declared types
 * here). */
/* fn_80094BD8's real signature (s8 value) is narrower than this file's
 * own original (s32) shape - kept local since verified: switching
 * MaybeForwardActorInitValue5's call site to the real header type
 * regresses it from 100% to 88.3% fuzzy match (raw_bytes_match
 * confirmed via report.json diff before/after). */
extern void fn_80094BD8(s32 value);
#include "game/InitTargetLockState.h"


/**
 * @note Address: 0x8002A358
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a getter, store its return value
 * into dest->result - same "dest+0x10" result-buffer convention as
 * game/GetActorExtraDataField.c. Reached only through
 * g_actorInitValueHandlers, no direct bl callers. This pair
 * (_20 1-arg, _21 0-arg) is retail-contiguous, graduated together as one
 * unit. True 100%.
 */
void MaybeForwardValueToDestField0x10_20(ActorEventRecord *dest, s32 *list) {

    dest->result = fn_80094AD0(list[-1]);
}

/**
 * @note Address: 0x8002A38C
 * @note Size: 0x30
 *
 * Sibling of MaybeForwardValueToDestField0x10_20 above
 * (retail-contiguous, immediately following it): 0-arg variant, forwards
 * fn_80094BD0's return value instead. True 100%.
 */
void MaybeForwardValueToDestField0x10_21(ActorEventRecord *dest) {
    /* fn_80094BD0's real return type (u8) is narrower than this call
     * site's own original (s32) shape - kept local since verified:
     * switching to the real header type regresses
     * MaybeForwardValueToDestField0x10_21 from 100% to 91.25% fuzzy
     * match (raw_bytes_match confirmed via report.json diff
     * before/after). */
    extern s32 fn_80094BD0(void);

    dest->result = fn_80094BD0();
}

/**
 * @note Address: 0x8002A3BC
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_80094BD8 instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue5(s32 unused, void *ctx) {
    fn_80094BD8(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002A3E0
 * @note Size: 0xC
 *
 * True 100%. Reached only through g_actorInitValueHandlers, 0-arg (no
 * `list` use). Forwards the global byte lbl_8029C156 into dest->result -
 * neighbors the unlock-flag cluster (game/ApplyUnlockMask.c,
 * game/SetUnlockRecordFlag3.c) address-wise, suggesting an
 * unlock-related state byte, but not independently confirmed. Graduated
 * out of the sweep pile.
 */
void MaybeForwardUnlockByte0x156(ActorEventRecord *dest) {
    extern u8 lbl_8029C156;

    dest->result = lbl_8029C156;
}

/**
 * @note Address: 0x8002A3EC
 * @note Size: 0x284
 *
 * Entry 459 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via a raw
 * table-bytes scan of the retail DOL. Left as an empty stub: this is a
 * large (0x284-byte) level-transition state initializer, not a small
 * field setter like its siblings. Disasm shows: stores `list[-1]`
 * (byte) to `lbl_8029C156`, zeroes a 0x90-byte block of
 * `g_levelTransitionParams` via `memset`, computes
 * `lbl_8029C090 = (list[-1] in [1,10]) ? 2 : 0`, then (if `list[-1] <=
 * 10`) dispatches through an 11-entry jump table
 * (`jumptable_80167D18`) where each of the 11 cases just writes 2
 * small constants (`g_levelTransitionParams+0x94/+0x95`) and a local
 * flag - fully mappable (values transcribed by hand from disasm but
 * not yet cross-checked). The shared tail after the switch then does a
 * large double-buffered struct init on
 * `g_levelTransitionParams+(flag?0:1)*0x24` (~25 field writes,
 * including a `g_soundEngineState->0xc8` read) plus the same
 * `g_nextGameStateIndex`/`g_gameStateFlags` transition idiom as
 * OpRequestEndingTransition.c. Real field names/semantics for
 * `g_levelTransitionParams`'s struct are not established anywhere else
 * in the codebase yet - hand-writing ~40 raw-offset stores here without
 * that foundation risks a wrong transcription; not guessed.
 */
void fn_8002A3EC(ActorEventRecord *record, void *list) {
}

/**
 * @note Address: 0x8002A670
 * @note Size: 0x30
 *
 * True 100%. Reached only through g_actorInitValueHandlers, 0-arg (no
 * `list` use). Forwards the already-named StartNewGameSetup's return
 * value into dest->result. Sibling of
 * MaybeForwardStartNewGameSetupWithSeed below (retail-contiguous,
 * immediately following it) - together they look like plain vs.
 * seeded-order variants of starting a new game. Graduated out of the
 * sweep pile as one unit.
 */
void MaybeForwardStartNewGameSetup(ActorEventRecord *dest) {

    dest->result = StartNewGameSetup();
}

/**
 * @note Address: 0x8002A6A0
 * @note Size: 0x34
 *
 * Sibling of MaybeForwardStartNewGameSetup above (retail-contiguous,
 * immediately preceding it): calls the already-named
 * SeedNewGameRandomOrder first, then StartNewGameSetup, storing its
 * return value into dest->result. True 100%.
 */
void MaybeForwardStartNewGameSetupWithSeed(ActorEventRecord *dest) {

    SeedNewGameRandomOrder();
    dest->result = StartNewGameSetup();
}

/**
 * @note Address: 0x8002A6D4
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
void OpForwardTwoValues34(ActorEventRecord *dest, s32 *list) {
    MaybeInitTargetLockState((void *) ARG(s32, 2), (void *) ARG(s32, 1));
}

/**
 * @note Address: 0x8002A6FC
 * @note Size: 0x1C
 *
 * True 100%. Reached only through g_actorInitValueHandlers, 0-arg (no
 * `list` use). Forwards a boolean (g_soundEngineState's own +0xB6 byte
 * non-zero) into dest->result - g_soundEngineState is the same
 * already-confirmed struct game/GetSoundEngineField.c/
 * game/ApplyUnlockMask.c operate on (a different field, +0xB6 vs +0x7C).
 * Graduated out of the sweep pile - real meaning of the +0xB6 flag
 * unconfirmed.
 */
void MaybeForwardUnlockRecordFlagCheck(ActorEventRecord *dest) {
    dest->result = (*((u8 *) g_soundEngineState + 0xB6) != 0);
}
