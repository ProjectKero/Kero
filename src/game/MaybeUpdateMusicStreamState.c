#include <dolphin/types.h>
#include <dolphin/dvd.h>
#include <dolphin/ai.h>
#include "game/MaybeUpdateMusicStreamState.h"

extern u8 g_musicStreamState[0x70]; /* real backing storage: game/DolphinRuntimeState.c's own `u8 g_musicStreamState[0x70]` - this music-stream state machine's own persistent state blob. Real per-field layout only partially confirmed: +0 dispatch case (0-6), +2 rate-select flag, +3/+4 request/cancel flags, +8 filename pointer, +0xc pending retry counter, +0xe/+0x10/+0x12 a ramped current/target/step value triplet (same "ramp toward target" idiom game/MaybeUpdateVsArenaState.c's own tab-highlight fields use, ticked once per call before the dispatch below), +0x14 a DVDFileInfo (the DVDOpen/DVDPrepareStreamAsync/DVDCancelStreamAsync/DVDClose calls below all address it there). */
extern u8 g_songBankState[0x480]; /* real backing storage: game/DolphinRuntimeState.c's own `u8 g_songBankState[0x480]` - same convention as game/SongBankTable.c/game/MaybeAcquireSoundChannel.c's own raw offset-cast access (kept u8[] rather than typed, matching project convention for this global). Only offsets +8/+9 read here - 2 alternate per-rate-mode volume-scale byte constants, real full structure unconfirmed beyond that. */

/* Both still-unclaimed - real bodies not independently decompiled yet,
 * used here only as DVDCallback/DVDCBCallback function pointers
 * (address-contiguous right after this function). */
extern void fn_800CDD08(s32 result, struct DVDCommandBlock *block);
extern void fn_800CDD30(s32 result, DVDFileInfo *info);

/**
 * @note Address: 0x800CDA74
 * @note Size: 0x294
 *
 * Real per-frame music-stream (background audio) state machine, driven
 * by a real jump table (jumptable_80251110) over `g_musicStreamState`'s own
 * dispatch-case byte (+0). Only 1 real caller (0x800CBD20, unconditional,
 * 0-arg).
 *
 * Before dispatching, ramps `g_musicStreamState`'s own +0xe "current" field
 * toward its own +0x10 "target" field by its own +0x12 "step" field
 * (clamping at target, no-op once equal) - ticked unconditionally every
 * call regardless of dispatch case.
 *
 * The 7 dispatch cases (case 0 is a no-op): case 1 calls DVDOpen on the
 * state's own +8 filename pointer/+0x14 DVDFileInfo, and on success
 * clears +3, sets a 0x20 retry counter (+0xc), advances to case 2. Case
 * 2/3 share the same "+4 or +3 set means abort" guard (clearing +4 and
 * advancing to case 6/4 respectively); case 2's real path otherwise
 * calls DVDPrepareStreamAsync (advancing to case 2->2, effectively
 * retrying, only on success) and case 3's real path instead computes a
 * volume from +0xe times a per-rate-mode scale byte (`g_musicStreamState[2]`
 * selects `g_songBankState[8]` vs `[9]`) divided by 32512, applied via
 * AISetStreamVolLeft/Right every call (no case advance - stays in case
 * 3, a continuous per-frame volume tick while streaming). Case 4 only
 * proceeds while +0xc's retry counter is nonzero (advancing to case 5
 * once it hits 0), computing a similar but pending-counter-weighted
 * volume (times +0xc, divided by 0xFE000 = 32512*32) while decrementing
 * +0xc each call. Case 5 calls DVDCancelStreamAsync, advancing to case
 * 5 (unconditional +0=0 first, only overridden to 5 on failure - i.e.
 * stays at 0 while a cancel is genuinely pending). Case 6 finishes the
 * teardown: AISetStreamPlayState(0), DVDClose, advances to case 1
 * (ready to reopen a new stream).
 *
 * NonMatching, 58/175 real instruction diffs (elfutil.py diff_symbol),
 * our compile 12 bytes longer than retail (672 vs 660). 3 real bugs
 * found and fixed during landing: (1) no cached base-address local -
 * every raw `g_musicStreamState[...]` access recompiled its own `lis/addi`
 * instead of reusing one pointer the whole function, unlike retail's
 * real single r31-lifetime shape; fixed via a local `u8 *state`. (2)
 * `current`/`target`/`step` read via a SIGNED 16-bit cast produced an
 * extra `extsh` retail doesn't have - retail's real loads are `lhz`
 * (zero-extend); fixed by reading via `u16*` into wider `s32` locals.
 * (3) the DVDPrepareStreamAsync success check was INVERTED - ground
 * truth advances to case 2 only when the call returns FALSE/0 (an
 * immediate synchronous failure), not on success as first guessed.
 * Remaining gap: case 3/4's `g_musicStreamState[2]` rate-select read and the
 * `g_songBankState[8]`/`[9]` pick still schedule their 2 base-address
 * `lis` pairs in a different relative order than retail (both of
 * retail's `lis`es appear back-to-back before either `lbz`; multiple
 * reorderings tried, none reproduced it exactly) - a scheduling tie-
 * break, not chased further by hand.
 */
void MaybeUpdateMusicStreamState(void) {
    u8 *state = g_musicStreamState;
    s32 current = *(u16 *) &state[0xE];
    s32 target = *(u16 *) &state[0x10];

    if (current < target) {
        s32 step = *(u16 *) &state[0x12];
        current += step;
        if (current > target) {
            current = target;
        }
        *(u16 *) &state[0xE] = current;
    } else if (current > target) {
        s32 step = *(u16 *) &state[0x12];
        current -= step;
        if (current < target) {
            current = target;
        }
        *(u16 *) &state[0xE] = current;
    }

    switch (state[0]) {
    case 0:
        break;

    case 1:
        if (state[3] == 0) {
            break;
        }
        if (!DVDOpen((char *) *(void **) &state[8], (DVDFileInfo *) &state[0x14])) {
            break;
        }
        state[3] = 0;
        *(u16 *) &state[0xC] = 0x20;
        state[0] = 2;
        break;

    case 2:
        if (state[4] != 0 || state[3] != 0) {
            state[4] = 0;
            state[0] = 6;
        } else {
            state[0] = 0;
            if (!DVDPrepareStreamAsync((DVDFileInfo *) &state[0x14], 0, 0, fn_800CDD30)) {
                state[0] = 2;
            }
        }
        break;

    case 3:
        if (state[4] != 0 || state[3] != 0) {
            state[4] = 0;
            state[0] = 4;
        } else {
            s32 cur = *(u16 *) &state[0xE];
            u8 rate = (g_musicStreamState[2] != 0) ? g_songBankState[8] : g_songBankState[9];
            s32 vol = (cur * rate) / 32512;
            AISetStreamVolLeft(vol);
            AISetStreamVolRight(vol);
        }
        break;

    case 4:
        if (*(u16 *) &state[0xC] == 0) {
            state[0] = 5;
        } else {
            s32 cur = *(u16 *) &state[0xE];
            u8 rate = (g_musicStreamState[2] != 0) ? g_songBankState[8] : g_songBankState[9];
            u16 pending = *(u16 *) &state[0xC];
            s32 vol;

            *(u16 *) &state[0xC] = pending - 1;
            vol = (pending * (cur * rate)) / 0xFE000;
            AISetStreamVolLeft(vol);
            AISetStreamVolRight(vol);
        }
        break;

    case 5:
        state[0] = 0;
        if (!DVDCancelStreamAsync((struct DVDCommandBlock *) &state[0x14], fn_800CDD08)) {
            state[0] = 5;
        }
        break;

    case 6:
        AISetStreamPlayState(0);
        DVDClose((DVDFileInfo *) &state[0x14]);
        state[0] = 1;
        break;
    }
}
