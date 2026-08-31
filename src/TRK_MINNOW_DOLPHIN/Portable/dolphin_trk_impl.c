#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* left extern (not claimed via splits.txt) - claiming its .bss range
 * created a real link-order cycle with the interleaved
 * TRK_MINNOW_DOLPHIN/Os/dolphin/dolphin_trk.c / mpc_7xx_603e.c splits;
 * same safe fallback as __piReg/__cpReg elsewhere. */
extern u32 lc_base;

extern u32 __TRK_get_MSR(void);

/* real pikmin2 source is TRK_MINNOW_DOLPHIN/dolphin_trk.c - landed here
 * (not its own file) since its real address (0x800F6A00) is immediately
 * contiguous with TRKInitializeTarget's, and this file already merges a
 * different original source for the same reason (see the note about the
 * TRK_MINNOW_DOLPHIN/Os/dolphin/dolphin_trk.c basename collision). */
extern void TRKSaveExtended1Block(void);
extern int InitMetroTRKCommTable(int hwId);
extern u8 _db_stack_addr[];
extern u8 gTRKCPUState[0x430];
extern DSError TRK_main(void);

ASM void InitMetroTRK(void) {
#ifdef __MWERKS__ // clang-format off
    nofralloc
    addi r1, r1, -4
    stw r3, 0(r1)
    lis r3, gTRKCPUState@h
    ori r3, r3, gTRKCPUState@l
    stmw r0, 0(r3)
    lwz r4, 0(r1)
    addi r1, r1, 4
    stw r1, 4(r3)
    stw r4, 0xc(r3)
    mflr r4
    stw r4, 0x84(r3)
    stw r4, 0x80(r3)
    mfcr r4
    stw r4, 0x88(r3)
    mfmsr r4
    ori r3, r4, 0x8000
    xori r3, r3, 0x8000
    mtmsr r3
    mtsrr1 r4
    bl TRKSaveExtended1Block
    lis r3, gTRKCPUState@h
    ori r3, r3, gTRKCPUState@l
    lmw r0, 0(r3)
    li r0, 0
    mtspr 0x3f2, r0
    mtspr 0x3f5, r0
    lis r1, _db_stack_addr@h
    ori r1, r1, _db_stack_addr@l
    mr r3, r5
    bl InitMetroTRKCommTable
    cmpwi r3, 1
    bne L_1
    lwz r4, 0x84(r3)
    mtlr r4
    lmw r0, 0(r3)
    blr
L_1:
    b TRK_main
#endif // clang-format on
}

DSError TRKInitializeTarget(void) {
    gTRKState.isStopped = TRUE;
    gTRKState.msr = __TRK_get_MSR();
    lc_base = 0xE0000000;
    return DS_NoError;
}

/* real Kero disasm: missing pikmin2's `if (val >= 0x7E000000 && val <=
 * 0x80000000) return val;` branch entirely - a genuine, confirmed
 * structural simplification in this retail build, not an omission. The
 * "[36]" raw-index flag check pikmin2 leaves unnamed (not the real MSR
 * field - see targimpl_6.c) is at gTRKCPUState+0x238, confirmed via
 * disasm. */
u32 TRKTargetTranslate(u32 val) {
    if (val >= lc_base && val < lc_base + 0x4000) {
        if (*(u32 *)(gTRKCPUState + 0x238) & 3) {
            return val;
        }
    }

    return (val & 0x3FFFFFFF) | 0x80000000;
}
