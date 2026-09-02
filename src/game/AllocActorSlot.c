#include <dolphin/types.h>
#include <string.h>

extern f32 lbl_8029FD78; /* 1.0f */
extern f32 lbl_8029FD7C; /* 0.0f */

/**
 * @note Address: 0x8012CB5C
 * @note Size: 0xD4
 *
 * The fixed-size actor pool's own raw slot allocator - what
 * game/AllocActor.c's `AllocActor` calls (via lbl_8029C074+0x48) to get
 * a fresh, zeroed 0x80-byte actor slot. `pool` layout: +0x4 = capacity,
 * +0x8 = high-water mark (slots ever bump-allocated), +0xC = free-list
 * head (freed slots relink themselves via their own +0x1C field), slots
 * start at `pool+0x10` with stride 0x80. Tries the free list first;
 * only bump-allocates a brand-new slot (advancing the high-water mark)
 * once the free list is empty, and only up to `capacity`. On success,
 * zeroes the whole slot then sets: a 0xFF sentinel byte at +0x17 (the
 * same byte `AllocActor` later clears to 0 for types 5/6/8 - types that
 * DON'T reach that code leave this raw 0xFF sentinel in place), a
 * default IDENTITY 3x3 matrix at +0x44..+0x64 (diagonal =
 * lbl_8029FD78, confirmed 1.0f by this exact pattern; off-diagonal =
 * lbl_8029FD7C, confirmed 0.0f), a default (1,1,1) scale vector at
 * +0x68/+0x6C/+0x70, and +0xC = `pool` itself (a back-link to the
 * owning pool, distinct from the free-list use of the same offset on a
 * FREED slot - the two uses don't overlap in time). Confirmed via
 * ground-truth disasm (build/GKREB2/asm/auto_01_8012CB5C_text.s). Not
 * yet independently byte-diffed against retail.
 */
void *AllocActorSlot(void *pool) {
    u8 *p = (u8 *) pool;
    void *slot = NULL;
    void *freed = *(void **) (p + 0xC);

    if (freed != NULL) {
        slot = freed;
        *(void **) (p + 0xC) = *(void **) ((u8 *) freed + 0x1C);
    } else {
        s32 highWater = *(s32 *) (p + 8);
        if (highWater < *(s32 *) (p + 4)) {
            *(s32 *) (p + 8) = highWater + 1;
            slot = p + (highWater << 7) + 0x10;
        }
    }

    if (slot != NULL) {
        u8 *s = (u8 *) slot;
        f32 one, zero;

        memset(s, 0, 0x80);
        s[0x17] = 0xFF;
        one = lbl_8029FD78;
        zero = lbl_8029FD7C;
        *(f32 *) (s + 0x68) = one;
        *(f32 *) (s + 0x6C) = one;
        *(f32 *) (s + 0x70) = one;
        *(f32 *) (s + 0x44) = one;
        *(f32 *) (s + 0x48) = zero;
        *(f32 *) (s + 0x4C) = zero;
        *(f32 *) (s + 0x50) = zero;
        *(f32 *) (s + 0x54) = one;
        *(f32 *) (s + 0x58) = zero;
        *(f32 *) (s + 0x5C) = zero;
        *(f32 *) (s + 0x60) = zero;
        *(f32 *) (s + 0x64) = one;
        *(void **) (s + 0xC) = pool;
    }

    return slot;
}
