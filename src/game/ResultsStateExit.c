#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameHeap.h"
#include "game/ConditionalHeapFree2.h"
#include "game/MaybeResetActorManager.h"
#include "game/fn_800CC804.h"
#include "game/fn_800BB260.h"
#include "game/fn_800BC7EC.h"
#include "game/fn_800BC618.h"

extern s32 g_actorManager;
extern void *g_currentSaveSlot;
extern void *lbl_8029C0D8; /* results-screen context blob, see game/ResultsState.c */
extern u8 *lbl_8029C040;   /* "who just leveled up an unlock" descriptor, real shape unconfirmed - see this function's own body */

extern s32 fn_8006FA00(void);          /* returns the locally-active player's index into g_levelTransitionParams' rank array */
extern void MaybeSetUnlockFlag(s32 kind);
extern void fn_80026D7C(s32 achievementId);
extern void MaybeConditionalHeapFree(void *ptr); /* game/ConditionalHeapFree.c, no header yet */

/**
 * @note Address: 0x800712F0
 * @note Size: 0x48C
 *
 * Game state 7 (GAME_STATE_RESULTS)'s `exit` - real post-round REWARD/
 * UNLOCK bookkeeping (course-completion counters, sound-test/gallery
 * unlock flags, a persistent points/money total), NOT a per-hole score
 * comparison or win-condition check.
 *
 * First, if `g_currentSaveSlot+0xC9` is set, latches `+0x6F`. Then
 * switches on the exit-reason byte `g_levelTransitionParams[0]`:
 *  - reason 0: bumps a "rounds played" counter at `g_currentSaveSlot+0x43`
 *    (capped at 10, firing achievement 0x28 the round it reaches the cap),
 *    then sets one bit of a 5-bit "course group cleared" field at
 *    `g_currentSaveSlot+0x74` (bit index derived from the course index at
 *    `g_levelTransitionParams[1]` via the SAME "0x1D/0x1C special-case,
 *    else (courseIndex-8)/4" mapping Champion/Sudden Death's own init use
 *    for course-group lookups) - firing achievement 0x2E once all 5 bits
 *    are set.
 *  - reasons 1 and 7 (share one body): if the locally-active player (index
 *    from `fn_8006FA00()`) has a stored rank of 0 (i.e. they placed 1st -
 *    `g_levelTransitionParams[0xA8+playerIdx]`), adds this round's earned-
 *    points delta (`lbl_8029C0D8+0x13E0` - see
 *    `game/ActorEventHandlerCluster_80026A30.c`'s own comment for how that
 *    delta itself is computed) into the persistent points/money total at
 *    `g_currentSaveSlot+0x70`, clamped to 999999. If `lbl_8029C040` is
 *    non-NULL and the exit reason is exactly 1, ORs a per-group unlock bit
 *    into `+0x40`/`+0x44`, bumps a per-item-kind "seen" counter at
 *    `g_currentSaveSlot + ((lbl_8029C040[3]>>3)&3)` (+0x3B bitfield,
 *    +0x3A running count) and a per-kind play counter at
 *    `+0x46 + lbl_8029C040[0]*2`, firing `MaybeSetUnlockFlag(0)` once
 *    `+0x40` reaches 0x1F. Also, ONLY when reason is 1: walks every
 *    finisher in `g_levelTransitionParams` and, for each one whose own
 *    `+4` byte reads 1, sets a bit of a SEPARATE 5-bit field at
 *    `g_currentSaveSlot+0x42` the same course-group way as the reason-0
 *    branch above (firing achievement 1 once all 5 bits are set); then
 *    bumps 2 more capped counters (`+0x88` up to 0x28, firing
 *    achievements 0x2B/0x2C at 0x28/0x14; `+0xF4` up to 10, firing
 *    `MaybeSetUnlockFlag(2)`/`MaybeSetUnlockFlag(5)` at 5/10). If the
 *    active player did NOT place 1st, instead just bumps `+0x86` (capped
 *    at 10, firing achievement 0x2A at the cap) and resets `+0xF4` to 0.
 *  - reason 7 additionally always ORs bit 0x80 into `+0x42`.
 *
 * Reason 7 is the "tutorial preset" exit reason set by game/
 * ActorEventHandlerCluster_8002A358.c's own `OpStartChampionOrStrokePlayPreset`
 * (which always drives Champion/Stroke-Play with course index 29 =
 * `g_levelAssetTable`'s "tutorial%s.db" entry - see that function's own
 * updated comment). `+0x42` bit 0x80 (separate from that same byte's 5
 * "world cleared" bits, set only in the reason-1 branch below) is
 * therefore the real persistent "tutorial completed" save flag; no code
 * found this pass reads it back. `case 29: group = 0` immediately below
 * (and its reason-1-branch twin) is the SAME course-index special case
 * as game/LevelState.c's own `courseIndex == 0x1D` background-asset
 * branch - tutorial rounds are folded into course-group 0 (the "green
 * world" slot) for achievement/unlock bookkeeping purposes, reusing that
 * slot rather than getting a dedicated 6th group bit.
 *
 * Then, unconditionally: ticks 4 ambient sound channels down
 * (`fn_800CC804(7)`..`fn_800CC804(4)`), frees the results screen's own 4
 * per-player `ScaleRecord*` widgets (`lbl_8029C0D8+0x13BC..0x13C8`) and its
 * sound-source handle (`+0x13CC`), tears down the focus-overlay widget if
 * still active (`+0x14`), resets the shared UI/text machinery
 * (`fn_800BB260`/`fn_800BC7EC`), resets the actor manager, frees the DVD
 * asset descriptor at `+0x98` if present, then frees the whole context
 * blob and clears `lbl_8029C0D8`.
 *
 * No per-hole running score field, no "have we played N holes" check, and
 * no comparison of one player's total against another's anywhere in this
 * function - every rank/placement byte it reads (`g_levelTransitionParams`'s
 * own `[0xA8+i]`/`[4+i*0x24]` fields) was already computed before the
 * Results state was ever entered (see `game/LevelStateExit.c`'s own
 * per-player copy-out, which likewise only COPIES a `field0x17` value it
 * never computes itself). This function's own real job is converting an
 * already-known outcome into persistent save-file rewards (currency,
 * achievement/unlock flags) - not determining that outcome.
 *
 * NonMatching, not yet built/diffed against retail. Real struct/field
 * names for `g_currentSaveSlot`/`lbl_8029C0D8`/`lbl_8029C040` beyond the
 * raw offsets cited above are unconfirmed; `fn_8006FA00`/`lbl_8029C040`'s
 * own real shape and 2 called-but-unresolved achievement helpers
 * (`MaybeSetUnlockFlag`/`fn_80026D7C`) are still undecompiled.
 */
void MaybeExitResultsState(void) {
    u8 *snd = (u8 *) g_currentSaveSlot;
    u8 *ctx = (u8 *) lbl_8029C0D8;
    u8 reason = g_levelTransitionParams[0];
    s32 j;

    if (snd[0xC9] != 0) {
        snd[0x6F] = 1;
    }

    switch (reason) {
    case 0: {
        u8 rounds = snd[0x43];
        s32 group;

        if (rounds < 0xA) {
            rounds += 1;
            snd[0x43] = rounds;
            if (rounds >= 0xA) {
                fn_80026D7C(0x28);
            }
        }

        switch ((s32) g_levelTransitionParams[1]) {
        case 28: group = 4; break;
        case 29: group = 0; break;
        default: group = ((s32) g_levelTransitionParams[1] - 8) / 4; break;
        }
        snd[0x74] = (u8) (snd[0x74] | (1 << group));
        if ((snd[0x74] & 0x1F) == 0x1F) {
            fn_80026D7C(0x2E);
        }
        break;
    }
    case 1:
    case 7: {
        s32 playerIdx = fn_8006FA00();

        if (playerIdx >= 0 && g_levelTransitionParams[0xA8 + playerIdx] == 0) {
            s32 total = *(s32 *) (snd + 0x70) + *(s32 *) (ctx + 0x13E0);

            if (total < 0) {
                total = 0;
            } else if (total > 999999) {
                total = 999999;
            }
            *(s32 *) (snd + 0x70) = total;

            if (lbl_8029C040 != NULL && reason == 1) {
                snd[0x40] |= (u8) (1 << ((lbl_8029C040[3] >> 5) & 7));
                *(u16 *) (snd + 0x44) |= (u16) (1 << lbl_8029C040[0]);
                if (lbl_8029C040[0] != 1) {
                    u8 kind = lbl_8029C040[3];
                    u8 *countState = snd + ((kind >> 3) & 3);
                    u8 seenMask = countState[0x3B];
                    u8 bit = 1 << (kind & 7);

                    if (!(seenMask & bit)) {
                        countState[0x3B] = (u8) (seenMask | bit);
                        snd[0x3A] = (u8) (snd[0x3A] + 1);
                    }
                }
                *(u16 *) (snd + 0x46 + lbl_8029C040[0] * 2) += 1;
                if (snd[0x40] == 0x1F) {
                    MaybeSetUnlockFlag(0);
                }
            }

            if (reason == 1) {
                s32 count = g_levelTransitionParams[2];
                u16 rounds88;
                u16 roundsF4;

                for (j = 0; j < count; j++) {
                    if (g_levelTransitionParams[4 + j * 0x24] == 1) {
                        s32 group;

                        switch ((s32) g_levelTransitionParams[1]) {
                        case 28: group = 4; break;
                        case 29: group = 0; break;
                        default: group = ((s32) g_levelTransitionParams[1] - 8) / 4; break;
                        }
                        snd[0x42] = (u8) (snd[0x42] | (1 << group));
                        if ((snd[0x42] & 0x1F) == 0x1F) {
                            fn_80026D7C(1);
                        }
                    }
                }

                rounds88 = *(u16 *) (snd + 0x88);
                if (rounds88 < 0x28) {
                    rounds88 += 1;
                    *(u16 *) (snd + 0x88) = rounds88;
                    if (rounds88 >= 0x28) {
                        fn_80026D7C(0x2B);
                    }
                    if (rounds88 >= 0x14) {
                        fn_80026D7C(0x2C);
                    }
                }

                roundsF4 = *(u16 *) (snd + 0xF4);
                if (roundsF4 < 0xA) {
                    roundsF4 += 1;
                    *(u16 *) (snd + 0xF4) = roundsF4;
                    if (roundsF4 >= 5) {
                        MaybeSetUnlockFlag(2);
                    }
                    if (roundsF4 >= 0xA) {
                        MaybeSetUnlockFlag(5);
                    }
                }
            }
        } else if (reason == 1) {
            u16 rounds86 = *(u16 *) (snd + 0x86);

            if (rounds86 < 0xA) {
                rounds86 += 1;
                *(u16 *) (snd + 0x86) = rounds86;
                if (rounds86 >= 0xA) {
                    fn_80026D7C(0x2A);
                }
            }
            *(u16 *) (snd + 0xF4) = 0;
        }

        if (reason == 7) {
            snd[0x42] |= 0x80;
        }
        break;
    }
    }

    for (j = 0; j < 4; j++) {
        fn_800CC804(7 - j);
    }

    MaybeConditionalHeapFree2(*(void **) (ctx + 0x13BC));
    MaybeConditionalHeapFree2(*(void **) (ctx + 0x13C0));
    MaybeConditionalHeapFree2(*(void **) (ctx + 0x13C4));
    MaybeConditionalHeapFree2(*(void **) (ctx + 0x13C8));
    MaybeConditionalHeapFree(*(void **) (ctx + 0x13CC));

    if (*(u32 *) (ctx + 0x14) != 0) {
        fn_800BC618(*(void **) (ctx + 0x14));
    }

    fn_800BB260();
    fn_800BC7EC();
    MaybeResetActorManager((void *) g_actorManager);

    if (*(void **) (ctx + 0x98) != NULL) {
        GameHeapFree(*(void **) (ctx + 0x98));
        *(void **) (ctx + 0x98) = NULL;
    }

    GameHeapFree(ctx);
    lbl_8029C0D8 = NULL;
}
