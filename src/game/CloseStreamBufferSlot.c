#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "game/StreamBuffer.h"

extern u8 lbl_8029C870;          /* bitmask of the 4 in-use slots below, see game/GameSystem.c (zeroed there at boot) */
extern u8 lbl_802985C0[0x2180];  /* 4 StreamBuffer slots (0x860 each) - see game/PersistentGameState.c's own raw-byte declaration */

/**
 * @note Address: 0x8012EAE0
 * @note Size: 0x64
 *
 * Closes a DVD audio stream slot opened by game/fn_8012E70C.c or
 * game/fn_8012EBD4.c: calls the real SDK `DVDClose((DVDFileInfo *)slot)`
 * (was the `fn_800D8298` placeholder - confirmed real identity via
 * dolphin/dvd/dvdfs_3.c; same real cleanup/close call those 2 functions
 * also make on every exit path), then clears the slot's own busy bit in
 * `lbl_8029C870` -
 * the slot index is recovered from the pointer difference against
 * `lbl_802985C0` (plain pointer-array-element arithmetic in C; retail's
 * own reciprocal-multiply-by-0x860 sequence falls straight out of that,
 * no manual derivation needed - same idiom already confirmed in
 * game/fn_8012E70C.c).
 *
 * TRUE 100% (elfutil.py rawdiff: IDENTICAL, same recovery method as
 * game/fn_8012E70C.c). No confirmed caller yet.
 */
void CloseStreamBufferSlot(StreamBuffer *slot) {

    DVDClose((DVDFileInfo *) slot);
    lbl_8029C870 &= ~(1 << (slot - (StreamBuffer *) lbl_802985C0));
}
