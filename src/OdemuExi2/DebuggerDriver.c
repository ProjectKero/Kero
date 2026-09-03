#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/exi/EXIBios.h>

#define IS_TRUE(x) ((x) != FALSE)
#define IS_FALSE(x) !IS_TRUE(x)
#define ROUND_UP(x, align) (((x) + (align) - 1) & (-(align)))

void DBOpen(void) {
    return;
}

void DBClose(void) {
    return;
}

/* Not yet decompiled. Identity confirmed via projectPiki/pikmin2's
 * DebuggerDriver.c (exact SDK build match, see kero_pikmin2_sdk_match
 * memory): this whole cluster of OdemuExi2 functions is byte-for-byte laid
 * out in the same order/sizes as pikmin2's DBClose/DBOpen/DBWrite/DBRead/
 * DBQueryData/DBInitInterrupts/DBInitComm/DBGHandler/MWCallback/
 * DBGReadStatus/DBGWrite/DBGRead/DBGReadMailbox/DBGEXIImm run. fn_800FEF74
 * (size 0xDC) sits at the exact relative offset pikmin2's internal `static
 * BOOL DBGWrite(u32 count, void* buffer, s32 param3)` occupies, and
 * DBWrite's own disasm calls it with (flags, src, ROUND_UP(size,4)) -
 * matching DBGWrite's signature. */
extern BOOL fn_800FEF74(u32 count, void* buffer, s32 param3);

/* DBGEXIImm: real address, landed in DebuggerDriver_4.c (this file isn't
 * contiguous with it, so referenced by extern like DebuggerDriver_3.c does). */
extern BOOL DBGEXIImm(void* buffer, s32 bytecounter, u32 write);

/* Real SDK global, verbatim structure (pikmin2 DebuggerDriver.c:
 * "static u8 SendCount = 0x80;"). Confirmed via disasm: DBWrite increments
 * this byte and tests bit 0 to pick a 0/0x1000 flag, exactly like pikmin2's
 * SendCount. Not claimed/landed here - it stays sourced from the retail
 * .sdata blob (a claim alone doesn't create storage, so deliberately not
 * claiming it since its owning file isn't decompiled yet). symbols.txt's
 * size:0x8 is dtk's gap-inference heuristic, not necessarily this global's
 * real type size, so left untouched. */
extern u8 lbl_8029BF50;

/* DBGEXISelect/DBGEXIDeselect/DBGEXISync (pikmin2, all Address: N/A) have no
 * real address of their own - fully inlined by -inline auto at every call
 * site here, confirmed via disasm before writing (matches the established
 * pattern in DebuggerDriver_3.c/_4.c/_6.c - each TU needing them gets its
 * own inlined copy, same as retail). */
static BOOL DBGEXISelect(u32 chan) {
    u32 regs = __EXIRegs[10];
    regs &= 0x405;
    regs |= 0x80 | (chan << 4);
    __EXIRegs[10] = regs;
    return TRUE;
}

static BOOL DBGEXIDeselect(void) {
    __EXIRegs[10] &= 0x405;
    return TRUE;
}

static BOOL DBGEXISync(void) {
    while (__EXIRegs[13] & 1) {
    }
    return TRUE;
}

/* _DBGReadStatus (pikmin2, Address: 0x800D0240, inline static): own copy,
 * matching DebuggerDriver_3.c's pattern - each TU gets its own inlined
 * instance. */
static BOOL _DBGReadStatus(u32* p1) {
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

/* Real SDK helper, verbatim (pikmin2 DebuggerDriver.c DBGWriteMailbox).
 * Fully inlined into DBWrite's final mailbox-write retry loop below (it has
 * exactly one call site in this file, so -inline auto inlines it even
 * without a size-based heuristic kicking in). */
static BOOL DBGWriteMailbox(u32 p1) {
    u32 cmd = 0xc0000000;
    u32 v;
    u32 base = p1;
    BOOL total = FALSE;

    DBGEXISelect(4);
    v = (base & 0x1fffffff) | (cmd);
    total |= IS_FALSE(DBGEXIImm(&v, sizeof(v), 1));
    total |= IS_FALSE(DBGEXISync());
    total |= IS_FALSE(DBGEXIDeselect());

    return IS_FALSE(total);
}

/**
 * @note Address: 0x800FE9F8
 * @note Size: 0x260
 *
 * NonMatching - real logic 100%, confirmed byte-by-byte against pikmin2's
 * real DBWrite (same Dolphin SDK build, see kero_pikmin2_sdk_match memory)
 * and against Kero's own disasm: the 0x405 CSR-preserve mask, the 0xC0
 * select bits, the 1<<30 status probe, the SendCount(lbl_8029BF50)-derived
 * 0/0x1000 flag, the v|0x1c000 DBGWrite flags, ROUND_UP(size,4), and the
 * ((SendCount<<16 | 0x1f000000 | size) & 0x1FFFFFFF) | 0xC0000000 mailbox
 * payload all match exactly. fn_800FEF74 (DBGWrite) and DBGEXIImm are
 * confirmed by call-site signature shape AND by their sizes/relative
 * offsets exactly matching pikmin2's compiled layout in this same
 * contiguous function cluster.
 *
 * Remaining gap is purely register allocation/rematerialization (confirmed
 * via raw_bytes_match, ~596 our bytes vs 608 real, ~115/170 instructions
 * differ): the real binary computes the EXI channel 2 CSR/CR addresses
 * ONCE and holds them live across the WHOLE function in a persistent
 * register pair (r30/r29 in the target disasm, reused across all four
 * read-status-shaped blocks via a stwu/lwzu compute-and-fold trick, needing
 * 8 non-volatile registers / a 0x78-byte frame), while every C-source
 * variant tried (plain __EXIRegs[]indexing as here, an explicit local
 * `vu32*` cached once and threaded through the helpers as a parameter)
 * instead has MWCC GC/2.6 rematerialize `lis 0xcc00;...,0x6828(...)`
 * addressing fresh at each access (5 registers, _savegpr_27 prologue,
 * 0x40-byte frame) - a real MWCC register-rematerialization heuristic this
 * project's tooling can't currently coax from C source, not a logic bug.
 * Permuter ran 8000+ iterations (~5 min, --stop-on-zero): best score
 * ~14210 vs ~15135 baseline, nowhere near 0 - confirms this is structural,
 * not a small scheduling nit. Left NonMatching, on
 * tools/pikmin2_worklist.txt for a future pass (now that standalone
 * _DBGReadStatus (formerly fn_800FEEC8, see OdemuExi2/DebuggerDriver_3.c)
 * is landed, its compiled shape could be inspected directly for more
 * clues).
 */
BOOL DBWrite(void* src, u32 size) {
    u32 v;
    u32 busyFlag;
    BOOL interrupts = OSDisableInterrupts();

    do {
        _DBGReadStatus(&busyFlag);
    } while (busyFlag & 2);

    lbl_8029BF50++;
    v = ((lbl_8029BF50 & 1) ? 0x1000 : 0);

    while (!fn_800FEF74(v | 0x1c000, src, ROUND_UP(size, 4)))
        ;

    do {
        _DBGReadStatus(&busyFlag);
    } while (busyFlag & 2);

    v = lbl_8029BF50;
    while (!DBGWriteMailbox((0x1f000000) | v << 0x10 | size))
        ;

    do {
        while (!_DBGReadStatus(&busyFlag))
            ;
    } while (busyFlag & 2);

    OSRestoreInterrupts(interrupts);

    return 0;
}

extern u32 SendMailData;
extern s32 RecvDataLeng;
extern u8 EXIInputFlag;
extern BOOL DBGRead(u32 count, u32 *buffer, s32 param3);

BOOL DBRead(u32 *buffer, s32 count) {
    u32 interrupts = OSDisableInterrupts();
    u32 v = SendMailData & 0x10000 ? 0x1000 : 0;

    DBGRead(v + 0x1e000, buffer, ROUND_UP(count, 4));

    RecvDataLeng = 0;
    EXIInputFlag = 0;

    OSRestoreInterrupts(interrupts);

    return 0;
}

