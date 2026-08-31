#include <dolphin/types.h>
#include <dolphin/exi/EXIBios.h>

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

extern BOOL DBGEXIImm(void *buffer, s32 bytecounter, u32 write);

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
