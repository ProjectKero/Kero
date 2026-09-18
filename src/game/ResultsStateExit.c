#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/GameState.h"
#include "game/GameHeap.h"
#include "game/ConditionalHeapFree2.h"
#include "game/ScaleRecord.h"
#include "game/MaybeResetActorManager.h"
#include "game/StopAmbientTrack.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/fn_800BC7EC.h"
#include "game/ReleasePadTriggerPopupRecord.h"
#include "game/MaybeSetUnlockFlag.h"
#include "game/fn_80026D7C.h"
#include "game/ConditionalHeapFree.h"
#include "game/fn_8006FA00.h"

extern void *g_currentSaveSlot;
extern void *lbl_8029C0D8; /* results-screen context blob, see game/ResultsState.c */
extern u8 *lbl_8029C040;   /* "who just leveled up an unlock" descriptor, real shape unconfirmed - see this function's own body */

/* returns the locally-active player's index into g_levelTransitionParams' rank array */
/* game/ConditionalHeapFree.c, no header yet */

/* Retail's own disasm reloads BOTH g_currentSaveSlot and lbl_8029C0D8 fresh
 * (a full re-derivation via their real SDA-relative symbol, never a stack
 * reload) at nearly every single use throughout this function - it never
 * caches either pointer into a local. These macros exist only so each call
 * site can stay readable while still expanding to the exact same repeated
 * expression retail's own compiler saw (see kero_dont_cache_pointer_fields
 * memory) - caching either one into a real local regresses the match. */
#define SAVE ((u8 *) g_currentSaveSlot)
#define CTX  ((u8 *) lbl_8029C0D8)

/**
 * @note Address: 0x800712F0
 * @note Size: 0x48C
 * @note Match: 99.88%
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
 *    else (courseIndex-8)/4" mapping Champion/Attract Mode's own init use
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
 *    `+0x40` reaches 0x1F. Also, ONLY when reason is 1: walks the finisher
 *    list in `g_levelTransitionParams` looking for the FIRST one whose own
 *    `+4` byte reads 1, and for that finisher only, sets a bit of a
 *    SEPARATE 5-bit field at `g_currentSaveSlot+0x42` the same course-group
 *    way as the reason-0 branch above (firing achievement 1 once all 5
 *    bits are set) - CONFIRMED real retail control flow via direct disasm
 *    (`b`/`bdnz` targets): the moment a match is found it jumps straight
 *    past the loop's own increment/counted-branch to the code after the
 *    loop, i.e. it's a real `break` after the first hit, NOT "for every
 *    finisher whose +4 reads 1" - only ever the first one gets recorded
 *    per call, even though multiple finishers could in principle satisfy
 *    it. Then bumps 2 more capped counters (`+0x88` up to 0x28, firing
 *    achievements 0x2B/0x2C at 0x28/0x14; `+0xF4` up to 10, firing
 *    `MaybeSetUnlockFlag(2)`/`MaybeSetUnlockFlag(5)` at 5/10). If the
 *    active player did NOT place 1st, instead just bumps `+0x86` (capped
 *    at 10, firing achievement 0x2A at the cap) and resets `+0xF4` to 0.
 *  - reason 7 additionally always ORs bit 0x80 into `+0x42`.
 *
 * Reason 7 is the "tutorial preset" exit reason set by game/
 * ActorEventHandlerCluster_8002A358.c's own `OpStartChampionOrStrokePlayPreset`
 * (which always drives Champion/Stroke-Play with course index 29 =
 * `g_stateAssetTable`'s "tutorial%s.db" entry - see that function's own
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
 * (`StopAmbientTrack(7)`..`StopAmbientTrack(4)`), frees the results screen's own 4
 * per-player `ScaleRecord*` widgets (`lbl_8029C0D8+0x13BC..0x13C8`) and its
 * sound-source handle (`+0x13CC`), tears down the focus-overlay widget if
 * still active (`+0x14`), resets the shared UI/text machinery
 * (`FreeAllWidgetRecords`/`fn_800BC7EC`), resets the actor manager, frees the DVD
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
 * NonMatching, 99.88% fuzzy (up from an un-diffed first pass at 67.4%, then
 * 99.73%; object size byte-EXACT at 0x48C/1164). Real disasm confirmed this
 * function never caches `g_currentSaveSlot`/`lbl_8029C0D8` into a local at
 * all - every single field access re-derives the pointer fresh from its
 * real SDA symbol (see the `SAVE`/`CTX` macros above); it also never caches
 * `g_levelTransitionParams[0]` (the exit reason byte), re-reading it fresh
 * at every comparison throughout the function, and the same "always
 * re-read, never cache" rule applies to the `u16` counter fields at
 * `+0x86`/`+0x88`/`+0xF4` (re-read from memory for a 2nd threshold check
 * right after being incremented, rather than reusing the just-computed
 * value) - all fixed to match. Also fixed: the reason 0/1/7 dispatch was
 * written as a `switch`, which compiles to a range-check branch chain
 * retail doesn't have - retail's real shape is a plain `if/else if` (see
 * body); the "did we place 1st" rank-byte check needs a SIGNED comparison
 * (`(s8) ... == 0`, matching retail's `extsb.`) instead of an unsigned one;
 * and the reason-1 finisher-scan loop has the real `break`-after-first-hit
 * quirk described above. A decomp-permuter pass (2026-09-06) closed part
 * of the former 16-byte `+0x3B` bitmask-block register-tie-break: the
 * exit-reason check now goes through a real `reasonPtr` local (matches
 * retail computing the SDA address once into a register before the byte
 * load), the `kind & 7` mask inside the "seen" bitmask block now reads
 * from a `kindMaskBits` local materialized right after the `+0x40` OR
 * (matches retail keeping the constant 7 live in a register across that
 * span) with the `bit` computation itself moved earlier (no data
 * dependency on `countState`/`seenMask`, safe reorder), and the final
 * `lbl_8029C0D8+0x14` non-NULL check dropped its explicit `!= 0` (retail
 * uses the raw truthiness test). A 2nd decomp-permuter pass (2026-09-10,
 * ~86k iterations across 2 focused runs, -j 8, genetic) closed the
 * reason-0 "rounds played" counter's register tie-break: masking the
 * `+0x43` byte load with an explicit `& 0xFF` and splitting the course-
 * group `switch` default case's `(courseIndex - 8) / 4` into 2 statements
 * (raw index first, then the divide) both turned out to matter for which
 * register retail keeps the save-slot pointer vs. the loaded byte in
 * across that block - no logic change, pure codegen-shape match. The
 * SAME 2nd pass found no further improvement on the remaining `+0x3B`
 * "seen" bitmask block gap (5 raw byte differences at +0x1B0..+0x1C0,
 * confirmed via rawdiff) after ~32.7k more iterations stalled with no new
 * candidate for 480s - residual confirmed still open, not chased further.
 *
 * Real struct/field names for `g_currentSaveSlot`/`lbl_8029C0D8`/
 * `lbl_8029C040` beyond the raw offsets cited above are unconfirmed;
 * `fn_8006FA00`/`lbl_8029C040`'s own real shape and 2 called-but-unresolved
 * achievement helpers (`MaybeSetUnlockFlag`/`fn_80026D7C`) are still
 * undecompiled.
 */
void MaybeExitResultsState(void) {
    s32 j;
    u8 *reasonPtr;

    if (SAVE[0xC9] != 0) {
        SAVE[0x6F] = 1;
    }

    reasonPtr = &g_levelTransitionParams.exitReason;
    if (*reasonPtr == 0) {
        u8 rounds = SAVE[0x43] & 0xFF;
        s32 group;

        if (rounds < 0xA) {
            rounds += 1;
            SAVE[0x43] = rounds;
            if (rounds >= 0xA) {
                fn_80026D7C(0x28);
            }
        }

        switch ((s32) g_levelTransitionParams.courseIndex) {
        case 28: group = 4; break;
        case 29: group = 0; break;
        default:
            group = (s32) g_levelTransitionParams.courseIndex;
            group = (group - 8) / 4;
            break;
        }
        SAVE[0x74] = (u8) (SAVE[0x74] | (1 << group));
        if ((SAVE[0x74] & 0x1F) == 0x1F) {
            fn_80026D7C(0x2E);
        }
    } else if (g_levelTransitionParams.exitReason == 1 || g_levelTransitionParams.exitReason == 7) {
        s32 playerIdx = fn_8006FA00();

        /* Real disasm reads this rank byte as SIGNED (`extsb.`, not an
         * unsigned `cmplwi`) - written here as `(s8) ... == 0` to match,
         * while keeping the SAME if/else-if placement as the original
         * (first-place body first, not-first as a later `else if`) -
         * swapping which branch is the fall-through vs. the away-jump
         * target (tried and reverted) changes which body compiles as the
         * near/far branch and regresses this part of the match. */
        if (playerIdx >= 0 && (s8) g_levelTransitionParams.rank[playerIdx] == 0) {
            s32 total = *(s32 *) (SAVE + 0x70) + *(s32 *) (CTX + 0x13E0);

            if (total < 0) {
                total = 0;
            } else if (total > 999999) {
                total = 999999;
            }
            *(s32 *) (SAVE + 0x70) = total;

            if (lbl_8029C040 != NULL && g_levelTransitionParams.exitReason == 1) {
                s32 kindMaskBits;

                SAVE[0x40] = (u8) (SAVE[0x40] | (1 << ((lbl_8029C040[3] >> 5) & 7)));
                kindMaskBits = 7;
                *(u16 *) (SAVE + 0x44) = (u16) (*(u16 *) (SAVE + 0x44) | (1 << lbl_8029C040[0]));
                if (lbl_8029C040[0] != 1) {
                    u8 kind = lbl_8029C040[3];
                    s32 bit = 1 << (kind & kindMaskBits);
                    u8 *countState = SAVE + ((kind >> 3) & 3);
                    u8 seenMask = countState[0x3B];

                    if (!(seenMask & bit)) {
                        countState[0x3B] = (u8) (seenMask | bit);
                        SAVE[0x3A] = (u8) (SAVE[0x3A] + 1);
                    }
                }
                ((u16 *) (SAVE + 0x46))[lbl_8029C040[0]] += 1;
                if (SAVE[0x40] == 0x1F) {
                    MaybeSetUnlockFlag(0);
                }
            }

            if (g_levelTransitionParams.exitReason == 1) {
                /* Real disasm loads the finisher count straight into `ctr`
                 * and walks a raw incrementing pointer with `bdnz`, and -
                 * confirmed real bug/quirk, not a naming gap - jumps
                 * straight past the rest of the finishers (and the
                 * loop's own increment) the moment ONE finisher's own `+4`
                 * byte reads 1, rather than continuing to check the rest:
                 * only the FIRST such finisher's course group is ever
                 * recorded per call. */
                {
                    u8 *rec = (u8 *) &g_levelTransitionParams;
                    s32 n = g_levelTransitionParams.playerCount;

                    for (; n > 0; n--) {
                        if (rec[4] == 1) {
                            s32 group;

                            switch ((s32) g_levelTransitionParams.courseIndex) {
                            case 28: group = 4; break;
                            case 29: group = 0; break;
                            default: group = ((s32) g_levelTransitionParams.courseIndex - 8) / 4; break;
                            }
                            SAVE[0x42] = (u8) (SAVE[0x42] | (1 << group));
                            if ((SAVE[0x42] & 0x1F) == 0x1F) {
                                fn_80026D7C(1);
                            }
                            break;
                        }
                        rec += 0x24;
                    }
                }

                /* Real disasm re-reads this field FRESH from memory for
                 * EACH comparison (never keeps the just-incremented value
                 * in a register across the 2 threshold checks) - written
                 * here with no local, matching that. */
                if (*(u16 *) (SAVE + 0x88) < 0x28) {
                    *(u16 *) (SAVE + 0x88) += 1;
                    if (*(u16 *) (SAVE + 0x88) >= 0x28) {
                        fn_80026D7C(0x2B);
                    }
                    if (*(u16 *) (SAVE + 0x88) >= 0x14) {
                        fn_80026D7C(0x2C);
                    }
                }

                if (*(u16 *) (SAVE + 0xF4) < 0xA) {
                    *(u16 *) (SAVE + 0xF4) += 1;
                    if (*(u16 *) (SAVE + 0xF4) >= 5) {
                        MaybeSetUnlockFlag(2);
                    }
                    if (*(u16 *) (SAVE + 0xF4) >= 0xA) {
                        MaybeSetUnlockFlag(5);
                    }
                }
            }
        } else if (g_levelTransitionParams.exitReason == 1) {
            /* Same "always re-read fresh, never cache a u16 field in a
             * local" pattern confirmed above - real disasm reloads this
             * field from memory again for the post-increment check too. */
            if (*(u16 *) (SAVE + 0x86) < 0xA) {
                *(u16 *) (SAVE + 0x86) += 1;
                if (*(u16 *) (SAVE + 0x86) >= 0xA) {
                    fn_80026D7C(0x2A);
                }
            }
            *(u16 *) (SAVE + 0xF4) = 0;
        }

        if (g_levelTransitionParams.exitReason == 7) {
            SAVE[0x42] |= 0x80;
        }
    }

    for (j = 0; j < 4; j++) {
        StopAmbientTrack(7 - j);
    }

    MaybeConditionalHeapFree2(*(ScaleRecord **) (CTX + 0x13BC));
    MaybeConditionalHeapFree2(*(ScaleRecord **) (CTX + 0x13C0));
    MaybeConditionalHeapFree2(*(ScaleRecord **) (CTX + 0x13C4));
    MaybeConditionalHeapFree2(*(ScaleRecord **) (CTX + 0x13C8));
    ConditionalHeapFree(*(void **) (CTX + 0x13CC));

    if (*(u32 *) (CTX + 0x14)) {
        ReleasePadTriggerPopupRecord(*(void **) (CTX + 0x14));
    }

    FreeAllWidgetRecords();
    fn_800BC7EC();
    MaybeResetActorManager(g_actorManager);

    if (*(void **) (CTX + 0x98) != NULL) {
        GameHeapFree(*(void **) (CTX + 0x98));
        *(void **) (CTX + 0x98) = NULL;
    }

    GameHeapFree(CTX);
    lbl_8029C0D8 = NULL;
}
