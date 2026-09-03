#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern u8 lbl_802639C0[0x130];
extern f32 kOneThirtieth;

/**
 * @note Address: 0x8002EFD0
 * @note Size: 0x80
 *
 * Writes into the global lbl_802639C0 buffer, indexed by a u16 counter
 * at +0x70: lbl_80262AD8[list[-2]-1]'s own +0x14 field is written into
 * a u16 array at +0x40 (stride 2), and kOneThirtieth * (f32) list[-1]
 * is written into an f32 array at +0 (stride 4, plain lbl_802639C0
 * base). Counter at +0x70 is then incremented. Retail re-reads the
 * counter fresh at each use rather than caching its value (matches
 * this file's own structure).
 *
 * NOT byte-matched (21 words, down from 27 once the counter was
 * re-read instead of cached): remaining diffs are -O4 instruction
 * scheduling around the two global-base computations, same residual
 * class as game/fn_8002D880.c.
 */
void fn_8002EFD0(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u16 *counterPtr = (u16 *) (lbl_802639C0 + 0x70);
    u8 *ptr = (u8 *) lbl_80262AD8[args[-2] - 1];

    *(u16 *) (lbl_802639C0 + 0x40 + *counterPtr * 2) = *(u16 *) (ptr + 0x14);
    *(f32 *) (lbl_802639C0 + *counterPtr * 4) = kOneThirtieth * (f32) args[-1];
    *counterPtr = *counterPtr + 1;
}
