#include <dolphin/types.h>
#include <string.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/MaybeGetConfigField0x30.h"

extern s32 strcmp(const char *a, const char *b);
extern char kRibbitKingSaveMagic[0xB]; /* "RibbitKing\0" - the game's own title, used here as a save-record
                                         * validation magic string (see this file's own top comment). */
extern u8 g_saveDataBuffer[0x418]; /* see include/game/SaveSlotState.h - this function only touches its
                                     * 0x18-byte shared header region (+4/+8/+0xC/+0x13), not the 4 per-slot
                                     * SaveSlotData records that start at +0x18. */

s32 MaybeGetConfigField0x38(void); /* real def src/game/sweep/*.c reference only, no shared header project-wide */
s32 MaybeGetConfigFieldRatio0x34Over0x3C(void); /* real return type is u32 (include/game/GetConfigFields0x38To0x64.h),
                                                  * but THIS call site's own `< 2` comparison needs a signed
                                                  * cmpwi to match retail - same per-call-site divergence
                                                  * src/game/sweep/sweep_8009CCE8.c's own fn_8009CCE8 already
                                                  * documents, kept local instead of using the shared header. */
s32 MaybeGetConfigField0x44(void); /* real def src/game/GetConfigField0x44.c, no shared header project-wide yet */

extern u32 fn_800A1200(void *a, s32 b, void *c, s32 size); /* no shared header exists project-wide for this
                                                             * one yet - called with (state+0x8C, 0,
                                                             * state+0x2E3224, 0x414), its u32 return compared
                                                             * against a stored checksum-like field - likely a
                                                             * CRC/checksum helper, not confirmed further. */
extern void fn_800AEDDC(s32 a, s32 b, void *c); /* no shared header exists project-wide for this one yet -
                                                  * real role not confirmed, always called with a constant 0,
                                                  * a per-record s32 field, and a pointer to state+0x2DF9E0 -
                                                  * same "(0, fieldVal, state+bigOffset)" shape as the sibling
                                                  * calls in src/game/sweep/sweep_8009CCE8.c/sweep_8009CDCC.c
                                                  * (there via fn_800AEFDC/fn_800AF118 instead). */

/**
 * @note Address: 0x8009E96C
 * @note Size: 0x248
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler - real caller:
 * MaybeUpdateSaveScreenState (game/MaybeUpdateSaveScreenState.c), entry 7 of its own
 * 15-entry `g_saveScreenStateHandlers` function-pointer dispatch table (indexed by
 * `state->unk0`, called `(state, pad, dt)` - `pad`/`dt` unused here, kept for
 * signature consistency with sibling entries per
 * kero_dispatch_table_signature_consistency).
 *
 * One-time init (guarded by the byte flag at `state->unk2`): scans up to
 * `state->unk6B` records (stride 0x5B40, base `state`) looking for one whose
 * own `+0x5F64` string equals `kRibbitKingSaveMagic` ("RibbitKing\0") via
 * strcmp; if none match (loop runs out), returns 8 immediately without
 * setting the init flag (so the NEXT tick retries the same scan - the flag
 * is only latched once a match is found). On a match, calls
 * `fn_800AEDDC(0, *(record+0x5F60), state+0x2DF9E0)` using the matched
 * record's own index (recomputed via `index*0x5B40`, not the scan pointer -
 * matches retail's own real codegen) and latches `state->unk2`.
 *
 * Every tick: dispatches on `MaybeGetConfigField0x30()`'s result to pick the
 * next sub-state (`state->unk72`) and a return status code, the same table
 * shape every sibling handler in this cluster uses - EXCEPT case 0, which
 * here does real extra work instead of just falling through: compares
 * `state->unk74` against `MaybeGetConfigField0x44()`, and if they match,
 * runs a checksum check (`fn_800A1200(state+0x8C, 0, state+0x2E3224, 0x414)`
 * against the stored `state->0x2E3220` value) gated behind
 * `MaybeGetConfigField0x38()`/`MaybeGetConfigFieldRatio0x34Over0x3C()`
 * threshold checks, then cross-checks 3 more `state->0x2E32xx` fields
 * against `g_saveDataBuffer`'s own +4/+8/+0xC header fields (return 0xE on
 * mismatch, 8 on match). If `state->unk74` does NOT match
 * `MaybeGetConfigField0x44()`, returns a real branchless
 * `(g_saveDataBuffer[0x13] != 0) ? 8 : 9` (the exact `neg|or,srawi,+9` bit
 * trick retail uses, reproduced verbatim to match its real codegen).
 *
 * The huge `+0x2D49E0`/`+0x2DF9E0`/`+0x2E3220..0x2E322C` offsets from
 * `state` mirror the same "large, still-undecoded shared per-phase config
 * blob" pattern already flagged by src/game/sweep/sweep_8009CDCC.c's own
 * comment and this cluster's own fn_8009EC90.c/fn_8009EBB4.c - real struct
 * not decoded, offsets confirmed via direct disasm only.
 *
 * NonMatching: real logic 100% confirmed (every case's own switch target,
 * field write, and return value cross-checked instruction-for-instruction
 * against ground-truth disasm - no missing/extra logic; the switch's case
 * bodies were even reordered in source to reproduce retail's own real
 * compare-chain block layout exactly, which alone closed the diff from 102
 * down to 12 real word diffs).
 *
 * The matched record's `+0x5F60` field read's `add+lwz` vs `addi+lwzx`
 * register/instruction-selection tie (3 of those 12 diffs) is now CLOSED:
 * computing `rec` via two SEQUENTIAL statements instead of one combined
 * pointer-arithmetic expression - `rec = (u8 *) state; rec = rec +
 * index * 0x5B40;` rather than `rec = (u8 *) state + index * 0x5B40;` -
 * makes MWCC's -O4 pick retail's real `add+lwz` shape (confirmed via a
 * real project rebuild, same technique that also fixed the identical tie
 * in game/fn_8009E0C4.c). Remaining 9/584 real words are a single
 * confirmed pure register-selection tie: a 2-register swap (r0/r4 vs
 * r3/r5) in the g_saveDataBuffer+8/+0xC XOR-then-OR block. Tried multiple
 * XOR/OR operand orderings by hand plus 2 separate decomp-permuter genetic
 * runs (~4,450 combined tie-or-better candidates, ~100 minutes of search,
 * best score never beat 70/0 in either run) - a confirmed plateau, not
 * chased further.
 */
s32 fn_8009E96C(void *state, PadSlot *pad, f32 dt) {
    s32 result;
    u8 *entry;
    s32 index;
    u8 *rec;
    s32 fieldVal;

    if (*(u8 *) ((u8 *) state + 2) == 0) {
        entry = (u8 *) state;
        index = 0;
        while (index < *(u8 *) ((u8 *) state + 0x6B)) {
            if (strcmp((char *) (entry + 0x5F64), kRibbitKingSaveMagic) == 0) {
                break;
            }
            entry += 0x5B40;
            index += 1;
        }

        if (index >= *(u8 *) ((u8 *) state + 0x6B)) {
            return 8;
        }

        rec = (u8 *) state;
        rec = rec + index * 0x5B40;
        fieldVal = *(s32 *) (rec + 0x5F60);
        fn_800AEDDC(0, fieldVal, (u8 *) state + 0x2DF9E0);
        *(u8 *) ((u8 *) state + 2) = 1;
    }

    result = MaybeGetConfigField0x30();
    switch (result) {
    case 0:
        if (*(u32 *) ((u8 *) state + 0x74) == MaybeGetConfigField0x44()) {
            u8 *cfg = (u8 *) state + 0x2E0000;

            if (*(u32 *) (cfg + 0x3220) ==
                fn_800A1200((u8 *) state + 0x8C, 0, cfg + 0x3224, 0x414)) {
                if (MaybeGetConfigField0x38() < 1) {
                    *(s16 *) ((u8 *) state + 0x72) = 6;
                    return 0xC;
                }
                if (MaybeGetConfigFieldRatio0x34Over0x3C() < 2) {
                    *(s16 *) ((u8 *) state + 0x72) = 7;
                    return 0xC;
                }
                if (*(u32 *) (g_saveDataBuffer + 4) != *(u32 *) (cfg + 0x3224) ||
                    ((*(u32 *) (g_saveDataBuffer + 8) ^ *(u32 *) (cfg + 0x3228)) |
                     (*(u32 *) (g_saveDataBuffer + 0xC) ^ *(u32 *) (cfg + 0x322C))) != 0) {
                    return 0xE;
                }
                return 8;
            }
            *(s16 *) ((u8 *) state + 0x72) = 3;
            return 9;
        }
        return ((s32) (-(s32) *(u8 *) (g_saveDataBuffer + 0x13) | *(u8 *) (g_saveDataBuffer + 0x13)) >> 0x1F) + 9;

    case -4:
        return 8;

    case -13:
    case -6:
        return 0xA;

    case -3:
        *(s16 *) ((u8 *) state + 0x72) = 1;
        return 1;

    case -2:
        *(s16 *) ((u8 *) state + 0x72) = 5;
        return 0xC;

    case -5:
    case -128:
        *(s16 *) ((u8 *) state + 0x72) = 4;
        return 0xC;

    default:
        return 1;

    case -1:
        return -1;
    }
}
