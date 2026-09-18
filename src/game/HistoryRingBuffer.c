#include <dolphin/types.h>
#include <string.h>

/**
 * @note Address: 0x800BAE60
 * @note Size: 0xBC
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_800BA818_text.s).
 * Advances a small ring-buffer-like history log inside `ctx`: copies
 * ctx+0x14 into ctx+0x12, recomputes a s16 field (+0x82) as ctx[0x14] *
 * ctx's own s16 at +0x18, then increments an entry counter (+0x13). Once
 * the counter reaches capacity (+0x11), it's clamped back down by 1 and
 * the record array at ctx+0x24 (raw bytes, record size ctx[0x10]) is
 * shifted down by one record via memcpy, with the freed last record
 * zeroed via memset - a classic "drop oldest, shift the rest down" ring
 * buffer advance. Clears flag bit 0x200 on a u16 at +0x20 unconditionally
 * at the end. True 100%.
 */
void AdvanceHistoryRing(void *ctx) {
    u8 *base = (u8 *) ctx;
    u8 itemSize;
    u8 count;
    u8 *records;

    base[0x12] = base[0x14];
    *(s16 *) (base + 0x82) = (s16) (base[0x14] * *(s16 *) (base + 0x18));

    count = base[0x13] + 1;
    base[0x13] = count;
    if (count >= base[0x11]) {
        base[0x13] = base[0x11] - 1;
        itemSize = base[0x10];
        records = *(u8 **) (base + 0x24);
        memcpy(records, records + ((itemSize * 4) & 0x3FC), itemSize * (base[0x11] - 1) * 4);
        count = base[0x10];
        memset(*(u8 **) (base + 0x24) + ((base[0x11] - 1) * count * 4), 0, count * 4);
    }
    *(u16 *) (base + 0x20) &= ~0x0200;
}
