#include <dolphin/types.h>
#include <string.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/GameSettings.h"
#include "game/MaybeGetConfigField0x30.h"

extern char *strcpy(char *dst, const char *src);
extern BOOL g_resetHandled;
extern u8 g_saveDataBuffer[0x418]; /* see include/game/SaveSlotState.h */
extern char kRibbitKingSaveMagic[0xB]; /* "RibbitKing\0" - see game/fn_8009E96C.c's own top comment. */
extern void *lbl_801696EC[6]; /* real .data object, size 0x18 = 6 pointers - a per-language table indexed by
                                * MaybeGetLanguage()'s return value, same convention as the already-confirmed
                                * lbl_80169B4C[6] (game/MaybeUpdateSaveScreenState.c's own extern comment). */
extern u8 lbl_8016F3C0[0x3800]; /* real .data object, size 0x3800 EXACTLY matches this function's own memcpy
                                  * length below - the very start of the big already-claimed sweep_data blob
                                  * game/sweep_data/sweep_data_8016F3C0.c documents (that file's own
                                  * g_saveScreenStateHandlers table lives much further in, at 0x80172BC0, well
                                  * past this 0x3800-byte copy's end at 0x801727C0 - no overlap). Used here
                                  * purely as a bulk byte-array copy source, real record-shape not needed. */

extern s32 MaybeGetLanguage(void); /* real 0-arg signature - see game/MaybeUpdateSaveScreenState.c's own extern
                                     * comment for why (fn_800BA768's own trailing store leaves this callee's
                                     * real dead first arg unused, confirmed via disasm at every call site). */
extern u32 fn_800A1200(void *a, s32 b, void *c, s32 size); /* no shared header exists project-wide for this
                                                             * one yet - same checksum/CRC-shaped call
                                                             * game/fn_8009E96C.c already uses. */
extern void fn_800AEC74(s32 a, void *b, void *c); /* no shared header exists project-wide for this one yet -
                                                    * real role not confirmed, called with a constant 0 and 2
                                                    * pointers into this function's own freshly-initialized
                                                    * state fields. */

/**
 * @note Address: 0x8009E46C
 * @note Size: 0x25C
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler - real caller:
 * MaybeUpdateSaveScreenState (game/MaybeUpdateSaveScreenState.c), entry 11 of its own
 * 15-entry `g_saveScreenStateHandlers` function-pointer dispatch table (indexed by
 * `state->unk0`, called `(state, pad, dt)` - `pad`/`dt` unused here, kept for
 * signature consistency with sibling entries per
 * kero_dispatch_table_signature_consistency).
 *
 * One-time init (guarded by the byte flag at `state->unk2`) looks like a
 * real "build/repair a save record" routine: clears `state->unk6D`, sets
 * `state->unk72` to 0x10, then zeroes a 0x6C-byte buffer at `state->unk4A0`
 * and writes `kRibbitKingSaveMagic` ("RibbitKing\0") into it - the SAME
 * magic string game/fn_8009E96C.c's own scan loop looks for, strongly
 * suggesting this builds a fresh record that scan would later find. Caches
 * `state->unk74` into `state->unk4C0`, zeroes `state->unk4D8`, sets
 * `state->unk4D0` to 0x40, and packs several bitfields into
 * `state->unk4CE`/`unk4D4`/`unk4D6` (exact per-bit meaning unconfirmed -
 * reproduced via retail's own real `rlwinm`+`ori` sequence, transcribed
 * bit-for-bit). Copies `g_gameSettings.language` into `g_saveDataBuffer`'s
 * own `+0x10` byte (further pinning down that struct's own documented-but-
 * not-offset-confirmed "active language" header field - see
 * include/game/SaveSlotState.h's own top comment) and stores a fresh
 * `fn_800A1200(state+0x8C, 0, g_saveDataBuffer+4, 0x414)` checksum into
 * `g_saveDataBuffer`'s own leading s32 field.
 *
 * Then does 3 real bulk copies: `state->unk2DF9E0` gets zeroed and refilled
 * from `lbl_801696EC[MaybeGetLanguage()]` (a per-language 0x40-byte block,
 * same table-of-pointers convention as `lbl_80169B4C`); `state->unk2DFA20`
 * gets a verbatim 0x3800-byte copy of `lbl_8016F3C0` (the start of the big
 * already-claimed sweep_data blob, used here as a flat default-data
 * template, not for its own decoded field shape); and `state->unk2E3220`
 * gets a full 0x418-byte snapshot of the live `g_saveDataBuffer` - which is
 * EXACTLY the same backing memory game/fn_8009E96C.c's own case-0 checksum
 * logic later reads back via its own `state->unk2E3220`/`+4`/`+8`/`+0xC`
 * offsets (0/4/8/0xC into this same snapshot), confirming this handler is
 * the real "write a fresh save-data snapshot into the state blob" half of
 * that later verification. Sets `g_resetHandled = 1` (see
 * game/GameBoot.c/game/MainLoop.c's own real `g_resetHandled` usage), calls
 * `fn_800AEC74(0, state+0x4A0, state+0x2DF9E0)`, and latches `state->unk2`.
 *
 * Every tick: dispatches on `MaybeGetConfigField0x30()`'s result. Result 0
 * clears `state->unk72`, clears `g_resetHandled`, sets `state->unk71` to 1,
 * and returns 0 directly (bypassing the usual `state->unk72`=0xC-on-return-
 * 0xC shape every other case here uses). Result -3 clears `g_resetHandled`,
 * sets `state->unk72` to 1, returns 0xC. Result -1 returns -1 unchanged.
 * Anything else clears `g_resetHandled`, sets `state->unk71` to 2 and
 * `state->unk72` to 0xB, returns 0xC.
 *
 * NonMatching: real logic 100% confirmed - every field write, bitmask
 * (transcribed from retail's own real `rlwinm`+`ori` sequences bit-for-bit,
 * cross-checked against m2c's independently-derived mask arithmetic), call
 * argument, and switch outcome matches ground-truth disasm instruction-for-
 * instruction; no missing/extra logic. m2c's raw guess badly mis-attributed
 * several of the bulk-copy call sites as nested/extra-argument calls (its
 * own `fn_800A1200` guess had 2 bogus trailing pointer args, its `memcpy`
 * calls gained a bogus 4th arg, and it nested the
 * `memset(state+0x2DF9E0, ...)` call as if it were an argument to
 * `MaybeGetLanguage` instead of 2 separate sequential calls) - all
 * re-derived from ground-truth disasm instead of trusting m2c's call-arg
 * shapes here. Remaining gap: `state+0x2DF9E0`/`state+0x4A0` are each
 * computed via the exact same repeated pointer expression at 2-3 separate
 * call sites (matching retail's own real source shape, confirmed via m2c's
 * independent guess using the identical repeated-expression pattern) - but
 * retail's own compile chose to RECOMPUTE each one fresh at every use site
 * (a cheap 2-instruction `addis`+`subi`/`addi`, no extra saved register),
 * while ours caches each into its own extra non-volatile register (r29/r31,
 * widening the frame from -0x10 to -0x20 and adding 2 extra prologue/
 * epilogue saves) - a real MWCC -O4 register-allocation cost-model tie that
 * resisted several source-level rephrasing attempts (explicit local
 * pointer variables, varying cast shapes); not chased further given the
 * size of this cluster.
 */
s32 fn_8009E46C(void *state, PadSlot *pad, f32 dt) {
    s32 result;

    if (*(u8 *) ((u8 *) state + 2) == 0) {
        *(s8 *) ((u8 *) state + 0x6D) = 0;
        *(s16 *) ((u8 *) state + 0x72) = 0x10;
        memset((u8 *) state + 0x4A0, 0, 0x6C);
        strcpy((char *) ((u8 *) state + 0x4A0), kRibbitKingSaveMagic);

        *(s32 *) ((u8 *) state + 0x4C0) = *(s32 *) ((u8 *) state + 0x74);
        *(s32 *) ((u8 *) state + 0x4D8) = 0;
        *(s32 *) ((u8 *) state + 0x4D0) = 0x40;

        *(u8 *) ((u8 *) state + 0x4CE) = (u8) ((*(u8 *) ((u8 *) state + 0x4CE) & 0xFFFFFFFC) | 2);
        *(u16 *) ((u8 *) state + 0x4D4) = (u16) ((*(u16 *) ((u8 *) state + 0x4D4) & 0xFFFFFFFC) | 2);
        *(u16 *) ((u8 *) state + 0x4D4) = (u16) ((*(u16 *) ((u8 *) state + 0x4D4) & 0xFFFFFFF3) | 8);
        *(u16 *) ((u8 *) state + 0x4D4) = (u16) ((*(u16 *) ((u8 *) state + 0x4D4) & 0xFFFFFFCF) | 0x20);
        *(u16 *) ((u8 *) state + 0x4D4) = (u16) ((*(u16 *) ((u8 *) state + 0x4D4) & 0xFFFFFF3F) | 0x80);
        *(u16 *) ((u8 *) state + 0x4D6) = (u16) ((*(u16 *) ((u8 *) state + 0x4D6) & 0xFFFFFFFC) | 2);
        *(u16 *) ((u8 *) state + 0x4D6) = (u16) ((*(u16 *) ((u8 *) state + 0x4D6) & 0xFFFFFFF3) | 8);
        *(u16 *) ((u8 *) state + 0x4D6) = (u16) ((*(u16 *) ((u8 *) state + 0x4D6) & 0xFFFFFFCF) | 0x20);
        *(u16 *) ((u8 *) state + 0x4D6) = (u16) ((*(u16 *) ((u8 *) state + 0x4D6) & 0xFFFFFF3F) | 0x80);
        *(u16 *) ((u8 *) state + 0x4D6) = (u16) (*(u16 *) ((u8 *) state + 0x4D6) & 0xFFFFFCFF);
        *(u8 *) ((u8 *) state + 0x4CE) = (u8) (*(u8 *) ((u8 *) state + 0x4CE) & 0xFFFFFFFB);

        g_saveDataBuffer[0x10] = g_gameSettings.language;
        *(s32 *) g_saveDataBuffer = fn_800A1200((u8 *) state + 0x8C, 0, g_saveDataBuffer + 4, 0x414);

        memset((u8 *) state + 0x2DF9E0, 0, *(s32 *) ((u8 *) state + 0x74));
        memcpy((u8 *) state + 0x2DF9E0, lbl_801696EC[MaybeGetLanguage()], 0x40);
        memcpy((u8 *) state + 0x2DFA20, lbl_8016F3C0, 0x3800);
        memcpy((u8 *) state + 0x2E3220, g_saveDataBuffer, 0x418);

        g_resetHandled = TRUE;
        fn_800AEC74(0, (u8 *) state + 0x4A0, (u8 *) state + 0x2DF9E0);
        *(u8 *) ((u8 *) state + 2) = 1;
    }

    result = MaybeGetConfigField0x30();
    switch (result) {
    case 0:
        *(s16 *) ((u8 *) state + 0x72) = 0;
        g_resetHandled = FALSE;
        *(s8 *) ((u8 *) state + 0x71) = 1;
        return 0;

    case -3:
        g_resetHandled = FALSE;
        *(s16 *) ((u8 *) state + 0x72) = 1;
        return 0xC;

    default:
        g_resetHandled = FALSE;
        *(s8 *) ((u8 *) state + 0x71) = 2;
        *(s16 *) ((u8 *) state + 0x72) = 0xB;
        return 0xC;

    case -1:
        return -1;
    }
}
