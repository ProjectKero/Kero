#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern u8 lbl_802639C0[0x130];
extern s32 lbl_80262AD8[];
extern f32 kOneThirtieth;

/**
 * @note Address: 0x8002EDF4
 * @note Size: 0x130
 *
 * Two independent, separately-gated blocks writing into the global
 * particle/history buffer lbl_802639C0 (0x130 bytes, .bss):
 *
 * Block 1 (only if list[-3] >= 0): reads a u16 "write" counter from
 * +0xC4, indexing 0xC-byte entries. The current entry (at
 * counter*0xC) gets a packed byte-color word (list[-6],list[-5],
 * list[-4], alpha=0xFF) at +0x7C and a scaled time value
 * (kOneThirtieth * (f32) list[-3]) at +0x80; the PREVIOUS entry
 * (clamp(counter-1, 0)*0xC) gets the raw (pre-increment) counter
 * stored as a u16 at +0x84. The counter at +0xC4 is then incremented.
 *
 * Block 2 (only if list[-1] >= 0): reads a second, independent u16
 * counter from +0x74. lbl_80262AD8[list[-2]-1]'s own +0x14 field (a
 * kind/type id) is written into a u16 array at +0x66 (stride 2,
 * indexed by this counter), and kOneThirtieth * (f32) list[-1] is
 * written into an f32 array at +0xC8 (stride 4, same index). The
 * counter at +0x74 is then incremented.
 *
 * NOT byte-matched: the exact clamp(counter-1,0) computation for
 * block 1's "previous entry" pointer uses a specific addc/subfe
 * carry-mask idiom in retail that this plain ternary does not
 * reproduce instruction-for-instruction; logic is believed correct.
 */
void fn_8002EDF4(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    if (args[-3] >= 0) {
        u16 *counterPtr = (u16 *) (lbl_802639C0 + 0xC4);
        u16 counter = *counterPtr;
        s32 prevIdx = (counter == 0) ? 0 : counter - 1;
        u8 *cur = lbl_802639C0 + counter * 0xC;
        u8 *prev = lbl_802639C0 + prevIdx * 0xC;
        u32 color = ((args[-6] & 0xFF) << 24) | ((args[-5] & 0xFF) << 16) | ((args[-4] & 0xFF) << 8) | 0xFF;

        *(u32 *) (cur + 0x7C) = color;
        *(f32 *) (cur + 0x80) = kOneThirtieth * (f32) args[-3];
        *(u16 *) (prev + 0x84) = counter;
        *counterPtr = counter + 1;
    }

    if (args[-1] >= 0) {
        u16 *counterPtr = (u16 *) (lbl_802639C0 + 0x74);
        u16 counter2 = *counterPtr;
        u8 *ptr = (u8 *) lbl_80262AD8[args[-2] - 1];

        *(u16 *) (lbl_802639C0 + 0x66 + counter2 * 2) = *(u16 *) (ptr + 0x14);
        *(f32 *) (lbl_802639C0 + 0xC8 + counter2 * 4) = kOneThirtieth * (f32) args[-1];
        *counterPtr = counter2 + 1;
    }
}
