#include <dolphin/types.h>
#include <dolphin/exi/EXIBios.h>
#include "OdemuExi2/DebuggerDriver.h"

#define IS_TRUE(x) ((x) != FALSE)
#define IS_FALSE(x) !IS_TRUE(x)

/* DBGEXISelect/DBGEXIDeselect/DBGEXISync (pikmin2, all Address: N/A) have no
 * real address of their own - retail's -O4/-inline auto fully inlines all
 * three, confirmed via disasm before writing. DBGEXIImm has a real address,
 * but it's NOT contiguous with this function - defined in
 * DebuggerDriver_4.c, referenced here by address only via this extern. */
static u32 DBGEXISelect(u32 v) {
    u32 regs = __EXIRegs[10];
    regs &= 0x405;
    regs |= 0x80 | (v << 4);
    __EXIRegs[10] = regs;
    return TRUE;
}

static BOOL DBGEXIDeselect(void) {
    __EXIRegs[10] &= 0x405;
    return TRUE;
}

static BOOL DBGEXISync(void) {
    while (__EXIRegs[13] & 1)
        ;
    return TRUE;
}


/* _DBGReadStatus (pikmin2, Address: 0x800D0240, inline static): real Kero
 * disasm confirms it has its own standalone body here too (the dont_inline
 * wrapper DBGReadStatus around it gets folded away entirely by callers). */
BOOL _DBGReadStatus(u32 *p1) {
    BOOL total = FALSE;
    u32 v;

    DBGEXISelect(4);

    v = 1 << 30;
    total |= IS_FALSE(DBGEXIImm(&v, 2, 1));
    total |= IS_FALSE(DBGEXISync());

    total |= IS_FALSE(DBGEXIImm(p1, 4, 0));
    total |= IS_FALSE(DBGEXISync());

    total |= IS_FALSE(DBGEXIDeselect());

    return IS_FALSE(total);
}

/**
 * @note Address: 0x800FEF74
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * Real identity of DBGWrite confirmed: pikmin2's own static DBGWrite
 * (exact 0xDC-byte size match, same count-header computation via
 * `(count & 0x1fffc) << 8 | 0xa0000000` and per-4-byte-chunk
 * DBGEXIImm+DBGEXISync loop). Fills the previously-unclaimed gap right
 * after this file's own original end. See DebuggerDriver.h's own
 * comment (already suspected this identity by layout/call-shape before
 * being independently confirmed here).
 */
BOOL DBGWrite(u32 count, void *buffer, s32 param3) {
    BOOL total = FALSE;
    u32 *buf_p = (u32 *) buffer;
    u32 v1;
    u32 v;

    DBGEXISelect(4);

    v1 = (count & 0x1fffc) << 8 | 0xa0000000;
    total |= IS_FALSE(DBGEXIImm(&v1, sizeof(v1), 1));
    total |= IS_FALSE(DBGEXISync());

    while (param3 != 0) {
        v = *buf_p++;

        total |= IS_FALSE(DBGEXIImm(&v, sizeof(v), 1));
        total |= IS_FALSE(DBGEXISync());

        param3 -= 4;
        if (param3 < 0) {
            param3 = 0;
        }
    }

    total |= IS_FALSE(DBGEXIDeselect());
    return IS_FALSE(total);
}
