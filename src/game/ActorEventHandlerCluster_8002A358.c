#include <dolphin/types.h>
#include <string.h>
#include <game/ActorEventRecord.h>
#include "game/GameState.h"
#include "game/SaveSlotState.h"
#include "game/NewGameSetup.h"
#include "game/fn_80094AD0.h"
#include "game/StateByte8029C142Cluster.h"
#include "game/InitTargetLockState.h"
#include "game/OpStartChampionOrStrokePlayPreset.h"
#include "game/OpCheckMusicEnabled.h"
#include "game/OpForwardActorInitValue5.h"
#include "game/OpForwardStartNewGameSetup.h"
#include "game/OpForwardStartNewGameSetupWithSeed.h"
#include "game/OpForwardTwoValues34.h"
#include "game/OpForwardUnlockByte0x156.h"
#include "game/OpForwardValueToDestField0x10_20.h"
#include "game/OpForwardValueToDestField0x10_21.h"


/**
 * @note Address: 0x8002A358
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Stores fn_80094AD0(stack[-1])'s return value into dest->result (same
 * "dest+0x10" result-buffer convention as game/GetActorExtraDataField.c).
 * Reached only through g_actorEventOpcodeTable.
 */
void OpForwardValueToDestField0x10_20(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = fn_80094AD0(stack[-1]);
}

/**
 * @note Address: 0x8002A38C
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Stores fn_80094BD0()'s return value into dest->result (0-arg variant
 * of OpForwardValueToDestField0x10_20).
 */
void OpForwardValueToDestField0x10_21(ActorEventRecord *dest, void *stack) {
    /* fn_80094BD0's real return type (u8) is a genuine, unfixable
     * dual-prototype mismatch, same class as game/
     * ActorEventHandlerCluster_8002D488.c's GetActorSubStateFlagByte
     * - independently re-verified this pass (switching just the return
     * type to u8 here reproduces the documented 91.25% fuzzy match
     * exactly, a real extra zero-extend this call site's own bytes
     * don't have). */
    extern s32 fn_80094BD0(void);

    dest->result = fn_80094BD0();
}

/**
 * @note Address: 0x8002A3BC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to fn_80094BD8 (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue5(ActorEventRecord *unused, void *ctx) {
    fn_80094BD8(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002A3E0
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable, 0-arg (no `stack`
 * use). Forwards the global byte lbl_8029C156 into dest->result; it
 * sits address-adjacent to the unlock-flag cluster
 * (game/ApplyUnlockMask.c, game/SetUnlockRecordFlag3.c).
 */
void OpForwardUnlockByte0x156(ActorEventRecord *dest, void *stack) {
    extern u8 lbl_8029C156;

    dest->result = lbl_8029C156;
}

/**
 * @note Address: 0x8002A3EC
 * @note Size: 0x284
 * @note Match: 96.66% (fuzzy)
 *
 * Entry 459 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via a raw
 * table-bytes scan of the retail DOL. `record` is dead. Real logic first
 * decompiled this pass (m2c against the ground-truth disasm, then hand-
 * verified instruction-by-instruction): a "start a Champion/Stroke-Play
 * run via a special preset" initializer that routes THROUGH the
 * Logo-state router (see game/LogoState.c/HubTransition.c): stores
 *
 * CONFIRMED 2026-09-05 (session-crossed with game/LevelState.c's own
 * course-index special-case and game/ResultsStateExit.c's own
 * `case 29: group = 0` course-group mapping): the hardcoded `stateId =
 * 0x1D` (29) below is the SAME 29 that indexes `g_stateAssetTable`
 * (g_stateAssetTable, game/sweep_data/sweep_data_80167448.c) to
 * `"tutorial%s.db"` - the game's one and only tutorial DVD asset. Since
 * this function ALWAYS writes 29 into both `lbl_8029C070` and
 * `g_levelTransitionParams[1]` regardless of the caller's `lbl_8029C156`
 * preset id (0-10 only pick Champion-vs-Stroke-Play and a couple of
 * per-player defaults - the course index itself never varies), THIS is
 * the game's real "start the tutorial" entry point: whatever actor
 * event triggers it (still not traced to a specific NPC/menu - see
 * game/OSInternalStateGap1a.c's own comment) always loads
 * `tutorial%s.db` as the course content through the completely normal
 * Champion/Stroke-Play game-state machine, not a separate tutorial game
 * state. `g_levelTransitionParams[0] = 7` (the exit-reason byte this
 * function also sets) is a dedicated "this was the tutorial preset"
 * marker read back by game/LevelStateExit.c (simplified rank/time
 * output, no finish-order sort) and by game/ResultsStateExit.c (which
 * ORs a dedicated bit 0x80 into `g_currentSaveSlot+0x42` - separate from
 * that byte's 5 "world cleared" bits - the real persistent "tutorial
 * completed" save flag; no code anywhere reads that bit back yet, so
 * whether/how it gates a later skip is unconfirmed). Tutorials are
 * therefore special-cased CONTENT within the normal Champion/Stroke-Play
 * pipeline, not a distinct `g_gameStates` entry - confirmed dead end:
 * `lbl_8029C070` values 1-6 (LogoState.c's own router) are unrelated,
 * this path only ever produces 29. Stores
 * `((s32 *) stack)[-1]` (byte) into `lbl_8029C156`, sets `g_levelTransitionParams`'s
 * own +0x96 flag bit / +0x2 ring-buffer cursor, zeroes its own +0x4..+0x93
 * block via `memset`, then sets `lbl_8029C090 = (lbl_8029C156 != 0) ? 2 :
 * 0` (LogoState.c's own Attract-Mode/Stroke-Play/Champion selector - 2 =
 * Stroke Play). If `lbl_8029C156 <= 10`, dispatches through an 11-entry
 * jump table (`jumptable_80167D18`, 0..10 - the real named data symbol,
 * already claimed/verified in game/sweep_data/sweep_data_80167448.c) that
 * just picks +0x94's value (0 or 1) and a local `flag` (1 for cases 0-7, 0
 * for cases 8-10) - +0x95 is always 2 regardless of case. `flag` is left
 * genuinely uninitialized (a stale caller-saved r31) when
 * `lbl_8029C156 > 10` - a real retail quirk, not an m2c artifact, kept
 * faithfully. The shared tail then inits 2 of `g_levelTransitionParams`'
 * own 0x24-strided per-player sub-records (see game/LevelStateExit.c's own
 * +0..+0x24 array, whose +0x10/+0x18.."+0x24 fields are independently
 * confirmed - this function's own +0x4/+0x6/+0x7/+0x8/+0xC sub-fields are
 * NOT yet cross-confirmed elsewhere): the `!flag` slot gets marked
 * "active" (+4/+6/+7=1, +8=5, +0xC=-1), the `flag` slot gets cleared
 * (+4/+6/+0xC=0). Then sets several more +0..+0x34/+0xA8..+0xAB header
 * fields (`+0x1`=`lbl_8029C070`=0x1D, `+0x0`=7 - matching
 * LevelStateExit.c's own "`g_levelTransitionParams[0] == 7`" exit-reason
 * check), copies `g_currentSaveSlot`'s own +0xC8 byte into 2 places
 * (+0x32/+0xE) and clears its own +0x41 byte, and finally requests the
 * same `g_nextGameStateIndex`/`g_gameStateFlags` transition idiom as
 * OpRequestEndingTransition.c - to `GAME_STATE_LOGO` (1), which reads
 * `lbl_8029C070`/`lbl_8029C090` right back to pick the REAL destination
 * (Stroke Play or Champion, since 0x1D=29 falls in LogoState's
 * `lbl_8029C090`-switch range - see HubTransition.c's own writeup of this
 * exact routing idiom).
 *
 * NonMatching: raw_bytes_match confirms 65/0xA1 real word-level
 * differences (640 compiled vs retail's real 644 bytes, fuzzy 96.66%) -
 * LOGIC is fully correct and every instruction from the memset call
 * through all 11 switch cases is byte-identical to retail (confirmed via
 * `elfutil.py diff --full`), closed via 3 real fixes: (1) a `(u32)`
 * pointer round-trip cast on the first `g_levelTransitionParams+4`
 * computation to stop MWCC from CSE-ing it with the same expression's
 * later, textually-identical reuse in the tail (which was otherwise
 * hoisting it into the PROLOGUE in a 4th callee-saved register, r28 -
 * a real extra-register-spill residual, not present in retail); (2)
 * naming every literal reused 2+ times in the shared tail
 * (`stateId`/`one`/`negOne`/`five`/`zero`) as its own local, declared in
 * the same order retail's disasm shows each value first computed, which
 * closed the 11 switch cases' own `flag`-register mismatch outright;
 * (3) PERMUTER-FOUND 2026-09-05 (`tools/permuter_work/
 * OpStartChampionOrStrokePlayPreset`, ~27,500 iterations, `-j 8
 * --better-only --stop-on-zero`): hoisting the `flag * 0x24` product
 * into its own temp (`unusedProduct`) computed right after `active =
 * base + activeOffset` instead of inline at its original use site, plus
 * an inert `if ((stateId && stateId) && stateId) {}` triple-check
 * (semantically empty, no plausible source basis - a register-scheduling
 * perturbation only, same class as this project's other PERMUTER-FOUND
 * no-op checks) closed 4 more words (69->65). Both are load-bearing for
 * the score - removing either regresses back to 69. The switch's own
 * jump table now resolves to retail's real named `jumptable_80167D18`
 * (fixed 2026-09-24 - see kero_switch_jumptable_ceiling_is_fixable
 * memory; this file's own jump table sits in its own claimed splits.txt
 * sub-range, physically split out of
 * game/sweep_data/sweep_data_80167448.c), closing 2 of the previously-65
 * real diffs (now 63). Remaining gap is a wholesale
 * register-color swap through the entire shared tail (same instruction
 * shape/order throughout, only physical register numbers differ) rooted
 * in retail using a 3rd callee-saved register (r29, for
 * `g_currentSaveSlot`) that this compile's allocator doesn't reach for
 * (frame size stays 0x20 vs retail's 0x10 - one fewer callee-saved
 * register spilled). Exhaustively re-tried via permuter this session:
 * every "better-scored" candidate below 315 (down to the coordinator's
 * own reported best of 265) was manually verified and REJECTED as a
 * false positive - all of them read `g_currentSaveSlot`'s cached local
 * (`saveSlot`) through an uninitialized variable (the real `saveSlot =
 * g_currentSaveSlot;` assignment statement deleted, not just moved) or
 * silently corrupted a shared literal (e.g. reusing the `one` local,
 * meant to stay `1` for the final `g_nextGameStateIndex` store, as a
 * throwaway `0x41`/`0xA8`/etc. offset temp first) - real bugs the
 * text-similarity scorer can't detect, not genuine fixes. 315 (this
 * function's current state) is the best verified-correct score found;
 * not chased further - a real plateau, not a false negative (see
 * kero_permuter_playbook memory for the run-length bar this clears).
 */
void OpStartChampionOrStrokePlayPreset(ActorEventRecord *record, void *stack) {
    extern u8 lbl_8029C156;
    extern u8 lbl_8029C090;
    extern s16 lbl_8029C070; /* shared "pending state param" - see LogoState.c/NewGameSetup.c */
    extern void *g_currentSaveSlot;
    s32 flag;
    u8 soundByte;

    lbl_8029C156 = (u8) ((s32 *) stack)[-1];
    g_levelTransitionParams.flags = 1;
    g_levelTransitionParams.playerCount = 2;
    memset(g_levelTransitionParams.players, 0, sizeof(g_levelTransitionParams.players));

    lbl_8029C090 = (lbl_8029C156 != 0) ? 2 : 0;

    if (lbl_8029C156 <= 10) {
        switch (lbl_8029C156) {
        case 0:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 1:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 2:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 3:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 4:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 1;
            break;
        case 5:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 6:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 7:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 8:
            flag = 0;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 9:
            flag = 0;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 1;
            break;
        case 10:
            flag = 0;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        }
    }

    {
        s32 activeOffset = (flag ^ 1) * 0x24;
        s32 stateId = 0x1D;
        u8 *base = (u8 *) &g_levelTransitionParams;
        s32 one;
        void *saveSlot;
        u8 *p4;
        u8 *p6;
        u8 *pC;
        s32 negOne;
        u8 *active;
        s32 clearOffset;
        s32 five;
        s32 zero;
        long unusedProduct; /* PERMUTER-FOUND, register-tiebreak only, no
                              * plausible source basis - see this function's
                              * own top comment. */

        lbl_8029C070 = (s16) stateId;
        one = 1; /* reused below both as the "active" per-player flag value
                   * and as GAME_STATE_LOGO (1) for g_nextGameStateIndex -
                   * retail keeps this literal live in one register across
                   * the whole tail, confirmed via disasm (same register
                   * reused at both the flag stores and the final
                   * g_nextGameStateIndex store). */
        saveSlot = g_currentSaveSlot;
        p4 = (u8 *) ((u32) base + 4);
        p6 = base + 6;
        p4[activeOffset] = (u8) one;
        pC = base + 0xC;
        negOne = -1;
        if ((stateId && stateId) && stateId) {
            /* PERMUTER-FOUND, semantically-empty perturbation (inert
             * triple-check, no body) - see this function's own top
             * comment. Load-bearing for the register-color match;
             * removing it regresses the tail back to the pre-fix
             * residual. */
        }
        active = base + activeOffset;
        unusedProduct = flag * 0x24;
        p6[activeOffset] = (u8) one;
        clearOffset = unusedProduct;
        pC[activeOffset] = (u8) negOne;
        five = 5;
        active[7] = (u8) one;
        active[8] = (u8) five;
        zero = 0;

        p4[clearOffset] = (u8) zero;
        p6[clearOffset] = (u8) zero;
        pC[clearOffset] = (u8) zero;

        base[0x29] = (u8) zero;
        base[0x5] = (u8) zero;
        base[0x31] = (u8) zero;
        base[0xD] = (u8) zero;
        *(s32 *) (base + 0x34) = zero;
        *(s32 *) (base + 0x10) = zero;
        base[0xAB] = (u8) negOne;
        base[0xAA] = (u8) negOne;
        base[0xA9] = (u8) negOne;
        base[0xA8] = (u8) negOne;
        base[0x1] = (u8) stateId;
        base[0x0] = 7;

        soundByte = *((u8 *) saveSlot + 0xC8);
        base[0x32] = soundByte;
        base[0xE] = soundByte;
        *((u8 *) saveSlot + 0x41) = (u8) zero;

        g_nextGameStateIndex = (s16) one;
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    }
}

/**
 * @note Address: 0x8002A670
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable, 0-arg (no `stack`
 * use). Forwards StartNewGameSetup's return value into dest->result.
 * Sibling of OpForwardStartNewGameSetupWithSeed below
 * (retail-contiguous, immediately following it) - together they look
 * like plain vs. seeded-order variants of starting a new game.
 */
void OpForwardStartNewGameSetup(ActorEventRecord *dest, void *stack) {

    dest->result = StartNewGameSetup();
}

/**
 * @note Address: 0x8002A6A0
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Sibling of OpForwardStartNewGameSetup above (retail-contiguous,
 * immediately preceding it): calls SeedNewGameRandomOrder first, then
 * StartNewGameSetup, storing its return value into dest->result.
 */
void OpForwardStartNewGameSetupWithSeed(ActorEventRecord *dest, void *stack) {

    SeedNewGameRandomOrder();
    dest->result = StartNewGameSetup();
}

/**
 * @note Address: 0x8002A6D4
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
void OpForwardTwoValues34(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    InitTargetLockState((void *) stack[-2], (void *) stack[-1]);
}

/**
 * @note Address: 0x8002A6FC
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable, 0-arg (no `stack`
 * use). Forwards a boolean (g_currentSaveSlot's own +0xB6 bgmVolume
 * field, include/game/GameSettings.h/SaveSlotState.h, tested nonzero
 * rather than compared to a specific level) into dest->result -
 * g_currentSaveSlot is the same already-confirmed struct
 * game/GetSoundEngineField.c/game/ApplyUnlockMask.c operate on (a
 * different field, +0xB6 vs +0x7C).
 */
void OpCheckMusicEnabled(ActorEventRecord *dest, void *stack) {
    dest->result = (((SaveSlotData *) g_currentSaveSlot)->bgmVolume != 0);
}

/* Real 4-byte zero gap right after OpStartChampionOrStrokePlayPreset's own
 * switch-synthesized jumptable_80167D18 - absorbed into this file's own
 * claimed range (instead of the following sweep_data_80167448_2.c) so
 * that split boundary lands on an 8-byte-aligned address (0x80167D48),
 * per configure.py's own top-of-file note on the "Matching unit whose
 * section starts at a non-8-aligned address can't link" constraint. */
u32 gap_05_80167D44_data[1] = {
    0x00000000,
};
