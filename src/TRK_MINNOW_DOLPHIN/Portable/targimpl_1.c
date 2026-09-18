#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

/* Instruction-encoding macros - real ac-decomp source (TRK_MINNOW_DOLPHIN/
 * targimpl.c), verbatim; STFD/LFD are this file's own addition to the set
 * dolphin/TRK_MINNOW_DOLPHIN/Portable/targimpl_6.c already established for
 * its own sibling helpers (NOP/BLR/STW/LWZ/MFSPR/MTSPR are identical to
 * that file's copies - real source has all of these in ONE TU; this
 * project splits by dtk address range, so each physical file that needs
 * an always-inlined static helper carries its own copy, same convention
 * as [[kero_ps_math_asm_blocks]]'s shared-macro asm islands). */
#define INSTR_NOP 0x60000000
#define INSTR_BLR 0x4E800020
#define INSTR_STW(rSrc, offset, rDest) (0x90000000 | ((rSrc) << 21) | ((rDest) << 16) | (offset))
#define INSTR_LWZ(rDest, offset, rSrc) (0x80000000 | ((rDest) << 21) | ((rSrc) << 16) | (offset))
#define INSTR_MFSPR(rDest, spr) (0x7C000000 | ((rDest) << 21) | (((spr) & 0xFE0) << 6) | (((spr) & 0x1F) << 16) | 0x2A6)
#define INSTR_MTSPR(spr, rSrc) (0x7C000000 | ((rSrc) << 21) | (((spr) & 0xFE0) << 6) | (((spr) & 0x1F) << 16) | 0x3A6)
#define INSTR_STFD(rSrc, offset, rDest) (0xD8000000 | ((rSrc) << 21) | ((rDest) << 16) | (offset))
#define INSTR_LFD(rDest, offset, rSrc) (0xC8000000 | ((rDest) << 21) | ((rSrc) << 16) | (offset))

/* Real ac-decomp SPR_FPECR (PowerPC_EABI_Support/MetroTRK/ppc_reg.h). */
#define SPR_FPECR 1022

#define DSFetch_u32(_p_) (*(u32 *) (_p_))
#define DSFetch_u64(_p_) (*(u64 *) (_p_))

typedef void (*AsmAccessFunc)(void *value, void *scratch);

/* Same real 0x14-byte shared scratch object as targimpl_6.c's own copy -
 * see that file's own comment for the real name/size mismatch note. */
extern u8 TRKvalue128_temp[0x14];

/* Real ac-decomp source (TRK_MINNOW_DOLPHIN/targimpl.c), verbatim - see
 * targimpl_6.c's own copy of this same function for the full writeup
 * (identical body, duplicated here because this file's own real caller,
 * TRKPPCAccessFPRegister below, is a physically different split range
 * and -O4 fully inlines this static helper into it, same as it does at
 * targimpl_6.c's own call sites - confirmed via this function's own
 * ground-truth disasm: the `bl`s from TRKPPCAccessFPRegister's compiled
 * body all target TRK_flush_cache directly, never a standalone
 * TRKPPCAccessSpecialReg/TRKPPCAccessSPR address). */
static DSError TRKPPCAccessSpecialReg(void *value, u32 *access_func, BOOL read) {
    AsmAccessFunc asm_access;

    access_func[9] = INSTR_BLR;
    asm_access = (AsmAccessFunc) access_func;

    TRK_flush_cache((u32) access_func, sizeof(u32) * 10);
    (*asm_access)(value, TRKvalue128_temp);

    return DS_NoError;
}

/* Real ac-decomp source, verbatim - see targimpl_6.c's own copy for the
 * full writeup; duplicated here for the same reason as
 * TRKPPCAccessSpecialReg above (this file's own real caller below only
 * ever calls it with sprRegisterNum=SPR_FPECR, so -O4 constant-folds the
 * whole accessFunc[0]/[1] computation into the exact literal instruction
 * words confirmed in disasm - 0x7c9efaa6/0x90830000 for the read case,
 * 0x80830000/0x7c9efba6 for the write case). */
static DSError TRKPPCAccessSPR(void *value, u32 sprRegisterNum, BOOL read) {
    u32 accessFunc[10] = {
        INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP,
        INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP
    };

    if (read) {
        accessFunc[0] = INSTR_MFSPR(4, sprRegisterNum);
        accessFunc[1] = (u32) INSTR_STW(4, 0, 3);
    } else {
        accessFunc[0] = (u32) INSTR_LWZ(4, 0, 3);
        accessFunc[1] = INSTR_MTSPR(sprRegisterNum, 4);
    }

    return TRKPPCAccessSpecialReg(value, accessFunc, read);
}

/**
 * @note Address: 0x800F54F4
 * @note Size: 0x21C
 * @note Match: 100.00% (fuzzy)
 *
 * Real Dolphin SDK function (ac-decomp's own TRK_MINNOW_DOLPHIN/targimpl.c
 * TRKPPCAccessFPRegister), ported verbatim - was fn_800F54F4 (own extern
 * declared in targimpl_6.c's TRKTargetAccessFP, real name confirmed by
 * that function's own already-landed disasm). NOT tww's own body (which
 * calls ReadFPSCR/WriteFPSCR for the fpr==0x20 case) - Kero's real
 * ground-truth disasm has no FPU instructions at all in that branch, only
 * `*(u64*)srcDestPtr &= 0xFFFFFFFF;`, matching ac-decomp's real source
 * exactly (a different, simpler SDK revision than tww's for this one
 * function - same "check which reference decomp actually matches" caution
 * as this project's other TRK/MSL ports).
 *
 * fpr<0x20: builds a JIT trampoline via the shared TRKPPCAccessSpecialReg
 * pattern (stfd/lfd targeting the real FP register number, encoded
 * directly into the instruction word since PPC has no indexed-FPR
 * addressing). fpr==0x20: FPSCR access, low 32 bits only. fpr==0x21:
 * FPECR access via TRKPPCAccessSPR(srcDestPtr, SPR_FPECR, read),
 * zero-extended to 64 bits on read.
 */
DSError TRKPPCAccessFPRegister(void *srcDestPtr, u32 fpr, BOOL read) {
    DSError error = DS_NoError;
    u32 instructionData1[10] = {
        INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP,
        INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP
    };

    if (fpr < 0x20) {
        if (read) {
            instructionData1[0] = INSTR_STFD(fpr, 0, 3);
        } else {
            instructionData1[0] = INSTR_LFD(fpr, 0, 3);
        }

        error = TRKPPCAccessSpecialReg(srcDestPtr, instructionData1, read);
    } else if (fpr == 0x20) {
        *(u64 *) srcDestPtr &= 0xFFFFFFFF;
    } else if (fpr == 0x21) {
        if (!read) {
            *(u32 *) srcDestPtr = *((u32 *) srcDestPtr + 1);
        }

        error = TRKPPCAccessSPR(srcDestPtr, SPR_FPECR, read);
        if (read) {
            DSFetch_u64(srcDestPtr) = DSFetch_u32(srcDestPtr) & 0xffffffffLL;
        }
    }

    return error;
}
