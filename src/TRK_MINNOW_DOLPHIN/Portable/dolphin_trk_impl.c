#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* real ac-decomp source (dolphin_trk.c) declares this `static u32
 * lc_base;` (a real file-scope local, not a cross-TU extern) - matches
 * Kero's own symbols.txt (scope:local @0x8026D7F8). Tried claiming its
 * .bss for real here (needed once TRKInitializeTarget uses real far
 * addressing, since far addressing needs an actual linker-visible
 * symbol, unlike the sda21-relative form below which resolves without
 * one) - reproduces the EXACT documented cyclic link-order dependency
 * (dolphin_trk_impl.c -> dolphin_trk.c -> mpc_7xx_603e.c ->
 * auto_06_8026D750_bss -> back to dolphin_trk_impl.c's own .bss claim),
 * confirming the original "left extern, not claimed" decision is a real
 * architectural constraint of this project's link order, not a stale
 * comment - reverted to extern, kept the sda21-relative address (no
 * -sdata0/-sdata2 fix possible without the real symbol claim). Same
 * safe fallback as __piReg/__cpReg elsewhere.
 *
 * RE-CONFIRMED 2026-09-05 with a fresh full-DOL link attempt (adding
 * `extra_cflags=["-sdata 0", "-sdata2 0"]` to this file's Object() while
 * keeping `lc_base` a plain extern, no splits.txt change): mwldeppc
 * fails with `undefined: 'lc_base'` referenced from both
 * TRKInitializeTarget and TRKTargetTranslate - confirming far/ADDR16
 * relocations genuinely need a real defined symbol in some input
 * object's symtab, unlike sda21 (EMB_SDA21) which resolves fine purely
 * from a symbols.txt address hint with no owning object. BUILD-CACHING
 * GOTCHA hit while re-checking this: a `ninja build/GKREB2/main.dol` run
 * immediately after only editing configure.py (no source edit) can
 * silently relink using a STALE already-compiled .o from before the
 * cflags change if ninja doesn't detect the compile command changed,
 * giving a false "link succeeded" result - always force a real recompile
 * of the specific .o (e.g. delete it, or touch the .c file) before
 * trusting a link-success verdict on a cflags-only change. */
extern u32 lc_base;

/* real pikmin2 source is TRK_MINNOW_DOLPHIN/dolphin_trk.c - landed here
 * (not its own file) since its real address (0x800F6A00) is immediately
 * contiguous with TRKInitializeTarget's, and this file already merges a
 * different original source for the same reason (see the note about the
 * TRK_MINNOW_DOLPHIN/Os/dolphin/dolphin_trk.c basename collision). */
extern u8 _db_stack_addr[];
extern u8 gTRKCPUState[0x430];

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
 * disasm.
 *
 * CORRECTED 2026-09-05: an earlier comment on this Object() claimed this
 * function was "true 100%", but raw_bytes_match shows 15 real raw diffs
 * once linked into the full project - it references `lc_base` twice, so
 * it inherits TRKInitializeTarget's own lc_base small-vs-far addressing
 * gap (an isolated single-function check apparently missed this). Same
 * genuine, already-investigated cyclic link-order constraint documented
 * on `lc_base`'s own declaration above - re-confirmed this session (see
 * that comment for a build-caching gotcha hit while re-checking it). */
u32 TRKTargetTranslate(u32 val) {
    if (val >= lc_base && val < lc_base + 0x4000) {
        if (*(u32 *)(gTRKCPUState + 0x238) & 3) {
            return val;
        }
    }

    return (val & 0x3FFFFFFF) | 0x80000000;
}
