#include <dolphin/types.h>
#include <string.h>
#include "game/AllocPadTriggerPopupRecord.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/GameState.h"

/* Shared manager blob pointer - see game/OSInternalStateGap1a.c's own
 * comment. A 4-byte header (record count byte at +0, active-slot bitmask
 * byte at +1) followed by up to 8 fixed-stride (0x104-byte) records - see
 * game/fn_800BC168.c's own top comment for the full record layout and
 * game/PadTriggerPopupRecord.c/game/ReleaseAllPadTriggerPopupRecords.c
 * for the other functions sharing this same manager. */
extern void *lbl_8029C190;

/* Real .sdata2 float constants - referenced by name instead of as C
 * float literals so MWCC emits the SAME existing @sda2-relative loads
 * retail uses. Values confirmed via direct retail DOL float read - the
 * SAME globals game/fn_800BC168.c's own "openness" grow/shrink-clamp
 * logic uses at its own record+0x20/+0x24 (matching this function's own
 * `cursor`+0x24/+0x28, since `cursor` here is 4 bytes BEHIND the real
 * record/"handle" pointer every other function in this cluster uses -
 * see this function's own top comment). */
extern f32 lbl_8029EDE4; /* 0.0f */
extern f32 lbl_8029EDFC; /* 2.0f */

/**
 * @note Address: 0x800BC6D0
 * @note Size: 0x11C
 * @note Match: 67.31% (fuzzy)
 *
 * Real signature `void *AllocPadTriggerPopupRecord(void)` - genuinely 0-argument (every
 * real call site project-wide either already called it correctly or
 * passed 1-3 unused leftover-register arguments, a classic m2c artifact
 * fixed at 2 real call sites this pass). Allocates a free slot from the
 * shared pad-trigger/popup-handle manager at `lbl_8029C190` (same
 * manager as game/PadTriggerPopupRecord.c/
 * game/ReleaseAllPadTriggerPopupRecords.c) - returns NULL if the
 * manager itself hasn't been allocated yet, or if every one of its
 * slots (up to `manager[0]` many, bitmask at `manager[1]`) is already
 * active.
 *
 * On finding a free slot: marks it active in the manager's own bitmask,
 * zeroes the whole 0x104-byte record (starting at `cursor+4`, the real
 * "handle"/record pointer every other function in this cluster uses -
 * `cursor` itself, 4 bytes earlier, is what THIS function's own field
 * writes below are relative to, confirmed via ground-truth disasm) via
 * `memset`, then initializes several fields matching
 * game/PadTriggerPopupRecord.c's own already-confirmed record layout
 * one-for-one: `record+0x28` (i.e. `cursor+0x2C`, the same u16 flags
 * field `InitPadTriggerPopupRecord`/`ReleasePadTriggerPopupRecord`
 * already document) = 0x6001; `record+0x10`/`+0x14` (u32, packed RGBA
 * bytes) = 0xC0A0A0FF / 0x808080FF; `record+0x18`/`+0x1C` (s32) = -1;
 * `record+0x20`/`+0x24` (f32) = 0.0f/2.0f (the same globals
 * game/fn_800BC168.c's own "openness" grow/shrink-clamp logic uses at
 * those exact same record-relative offsets - real independent
 * confirmation, not a guess); `record+0x34` (u16) = 0x28 if
 * `g_gameStateIndex == GAME_STATE_STROKE_PLAY (17)`, else 0x20;
 * `record+0x36` (u16) = 0; `record+0x40` (void*) =
 * `fn_800B9B10(0)` (the shared resource-slot table's own slot-0
 * address). Returns the new record's own address (`cursor+4`).
 *
 * NonMatching, first pass - real logic/every field offset/constant/
 * branch condition cross-checked directly against ground-truth disasm
 * (including the genuine `cursor`-vs-`record` 4-byte offset distinction
 * above, caught via a fresh disasm re-read after an initial wrong
 * `record`-relative guess regressed 56 real diffs to near-total
 * mismatch). Remaining residual is register allocation (retail keeps
 * `cursor` live across the whole init block in one register; this
 * compile re-derives it at each of the 3 points retail also re-derives
 * it, but into a different physical register each time) - not chased
 * further given the size.
 */
void *AllocPadTriggerPopupRecord(void) {
    u8 *manager = (u8 *) lbl_8029C190;
    void *result;

    if (manager != NULL && manager[0] > 0) {
        s32 count = manager[0];
        s32 i;

        result = NULL;
        for (i = 0; i < count; i++) {
            if (!(manager[1] & (1 << i))) {
                u8 *cursor = manager + i * 0x104;

                manager[1] |= (1 << i);
                memset(cursor + 4, 0, 0x104);

                *(u16 *) (cursor + 0x2C) = 0x6001;
                *(u32 *) (cursor + 0x14) = 0xC0A0A0FF;
                *(u32 *) (cursor + 0x18) = 0x808080FF;
                *(s32 *) (cursor + 0x1C) = -1;
                *(s32 *) (cursor + 0x20) = -1;
                *(f32 *) (cursor + 0x24) = lbl_8029EDE4;
                *(f32 *) (cursor + 0x28) = lbl_8029EDFC;
                if (g_gameStateIndex == GAME_STATE_STROKE_PLAY) {
                    *(u16 *) (cursor + 0x38) = 0x28;
                } else {
                    *(u16 *) (cursor + 0x38) = 0x20;
                }
                *(u16 *) (cursor + 0x3A) = 0;
                *(void **) (cursor + 0x44) = (void *) fn_800B9B10(0);

                result = cursor + 4;
                break;
            }
        }
    } else {
        result = NULL;
    }

    return result;
}
