#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "game/StreamBuffer.h"

extern u8 lbl_8029C870;          /* bitmask of the 4 in-use slots below, see game/GameSystem.c (zeroed there at boot) */
extern u8 lbl_802985C0[0x2180];  /* 4 StreamBuffer slots (0x860 each) - see game/PersistentGameState.c's own raw-byte declaration */

/**
 * @note Address: 0x8012EAE0
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Closes a DVD audio stream slot: calls the real SDK
 * `DVDClose((DVDFileInfo *)slot)`, then clears the slot's own busy bit
 * in `lbl_8029C870` - the slot index is recovered from the pointer
 * difference against `lbl_802985C0`.
 */
void CloseStreamBufferSlot(StreamBuffer *slot) {

    DVDClose((DVDFileInfo *) slot);
    lbl_8029C870 &= ~(1 << (slot - (StreamBuffer *) lbl_802985C0));
}
