#ifndef _DOLPHIN_GXDATA_H
#define _DOLPHIN_GXDATA_H

#include <dolphin/types.h>

#ifdef __cplusplus
extern "C" {
#endif // ifdef __cplusplus

/* GXData/__GXData/GX_CHECK_FLUSH/the __cpReg/__piReg/__peReg register-access
 * macros all come from dolphin/gx/GXInit.h (Kero's own richly disasm-
 * commented, already field-complete port of this exact struct) rather than
 * being redefined here - having both files define GXData/__GXData would be
 * a straight redefinition error the moment anything includes both. This
 * file now only carries the real content GXInit.h doesn't already have. */
#include <dolphin/gx/GXInit.h>

/////////////// CONTROL ENUMS //////////////
typedef enum _CPStatus {
    GX_FIFO_OVERFLOW = 0x1,
    GX_FIFO_UNDERFLOW = 0x2,
    GP_IS_IDLE_FOR_READING = 0x4,
    GP_IS_IDLE_FOR_COMMANDS = 0x8,
    BP_INTERRUPT = 0x10,
} CPStatus;

typedef enum _CPControl {
    GP_FIFO_READ_ENABLE = 0x1,
    CP_IRQ_ENABLE_MAYBE = 0x2,
    FIFO_OVERFLOW_IRQ_ENABLE_MAYBE = 0x4,
    FIFO_UNDERFLOW_IRQ_ENABLE_MAYBE = 0x8,
    GP_LINK_ENABLE = 0x10,
    BP_ENABLE = 0x20,
} CPControl;

typedef enum _CPClear {
    CLEAR_FIFO_OVERFLOW = 0x1,
    CLEAR_FIFO_UNDERFLOW = 0x2,
} CPClear;

////////////////////////////////////////////

/* __memReg: GXInit.h doesn't declare this one (no confirmed Kero use of the
 * MEM-side register block yet) - real pointer-based extern, same cluster as
 * __cpReg/__piReg/__peReg. */
extern void *__memReg;

#define GX_GET_MEM_REG(offset) (*(volatile u16 *)((volatile u16 *)(__memReg) + (offset)))
#define GX_SET_MEM_REG(offset, val) (*(volatile u16 *)((volatile u16 *)(__memReg) + (offset)) = (val))

/* Useful reading register inlines - real SDK bodies, verbatim (pikmin2's
 * byte-identical-SDK GXData.h). Each does a classic tearing-safe 64-bit
 * split read: re-read the high half until it's stable across a low-half
 * read. Not yet confirmed against any specific Kero disasm site, but
 * GXPerf.c's real GXReadXfRasMetric (still unported) calls GXReadCPReg
 * exactly this way in pikmin2's own source. */
static inline u32 GXReadMEMReg(u32 addrLo, u32 addrHi) {
    u32 hiStart, hiNew, lo;
    hiStart = GX_GET_MEM_REG(addrHi);
    do {
        hiNew = hiStart;
        lo = GX_GET_MEM_REG(addrLo);
        hiStart = GX_GET_MEM_REG(addrHi);
    } while (hiStart != hiNew);

    return ((hiStart << 16) | lo);
}

static inline u32 GXReadCPReg(u32 addrLo, u32 addrHi) {
    u32 hiStart, hiNew, lo;
    hiStart = GX_GET_CP_REG(addrHi);
    do {
        hiNew = hiStart;
        lo = GX_GET_CP_REG(addrLo);
        hiStart = GX_GET_CP_REG(addrHi);
    } while (hiStart != hiNew);

    return ((hiStart << 16) | lo);
}

static inline u32 GXReadPEReg(u32 addrLo, u32 addrHi) {
    u32 hiStart, hiNew, lo;
    hiStart = GX_GET_PE_REG(addrHi);
    do {
        hiNew = hiStart;
        lo = GX_GET_PE_REG(addrLo);
        hiStart = GX_GET_PE_REG(addrHi);
    } while (hiStart != hiNew);

    return ((hiStart << 16) | lo);
}

static inline u32 GXReadPIReg(u32 addrLo, u32 addrHi) {
    u32 hiStart, hiNew, lo;
    hiStart = GX_GET_PI_REG(addrHi);
    do {
        hiNew = hiStart;
        lo = GX_GET_PI_REG(addrLo);
        hiStart = GX_GET_PI_REG(addrHi);
    } while (hiStart != hiNew);

    return ((hiStart << 16) | lo);
}

////////////////////////////////////////////

/////////// OTHER USEFUL DEFINES ///////////
/* do the damn rlwimi thing - real SDK macro, verbatim (pikmin2's GXData.h) */
#define FAST_FLAG_SET(regOrg, newFlag, shift, size)                                                                \
    do {                                                                                                           \
        (regOrg) = (u32)__rlwimi((int)(regOrg), (int)(newFlag), (shift), (32 - (shift) - (size)), (31 - (shift))); \
    } while (0);

////////////////////////////////////////////

#ifdef __cplusplus
};
#endif // ifdef __cplusplus

#endif
