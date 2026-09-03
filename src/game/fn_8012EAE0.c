#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>

/* Same struct game/fn_8012E88C.c's own StreamBuffer - see that file's
 * own comment for field-role confirmation. Kept as a separate local
 * definition here too, same reasoning as game/fn_8012E70C.c. */
typedef struct StreamBuffer {
    DVDCommandBlock block; /* 0x00 */
    u8 unk_30[4];
    u32 limit;         /* 0x34 */
    u8 unk_38[8];
    u32 writePos;       /* 0x40 */
    u8 *cachedReadPtr;   /* 0x44 */
    u16 cachedAvail;      /* 0x48 */
    u16 flag;              /* 0x4A */
    u8 unk_4C[0x14];
    u8 data[0x800];         /* 0x60 */
} StreamBuffer; /* size 0x860 */

extern u8 lbl_8029C870;          /* bitmask of the 4 in-use slots below, see game/GameSystem.c (zeroed there at boot) */
extern u8 lbl_802985C0[0x2180];  /* 4 StreamBuffer slots (0x860 each) - see game/PersistentGameState.c's own raw-byte declaration */

/**
 * @note Address: 0x8012EAE0
 * @note Size: 0x64
 *
 * Closes a DVD audio stream slot opened by game/fn_8012E70C.c or
 * game/fn_8012EBD4.c: calls the still-undecompiled `fn_800D8298(slot)`
 * (same real cleanup/close call those 2 functions also make on every
 * exit path), then clears the slot's own busy bit in `lbl_8029C870` -
 * the slot index is recovered from the pointer difference against
 * `lbl_802985C0` (plain pointer-array-element arithmetic in C; retail's
 * own reciprocal-multiply-by-0x860 sequence falls straight out of that,
 * no manual derivation needed - same idiom already confirmed in
 * game/fn_8012E70C.c).
 *
 * TRUE 100% (elfutil.py rawdiff: IDENTICAL, same recovery method as
 * game/fn_8012E70C.c). No confirmed caller yet.
 */
void fn_8012EAE0(StreamBuffer *slot) {
    extern void fn_800D8298(StreamBuffer *slot);

    fn_800D8298(slot);
    lbl_8029C870 &= ~(1 << (slot - (StreamBuffer *) lbl_802985C0));
}
