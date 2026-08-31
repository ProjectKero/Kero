#include <dolphin/types.h>
#include <dolphin/os.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* real SDK register offsets, verbatim (projectPiki/pikmin2 include/Dolphin/hw_regs.h)
 * - deliberately NOT static, see kero_sweep_cleanup_passes memory (rule 13) */
vu16 __MEMRegs[64] AT_ADDRESS(0xCC004000);
#define MEM_INTRPT_SRC (15)
#define MEM_INTRPT_ADDR_LO (17)
#define MEM_INTRPT_ADDR_HI (18)
#define MEM_INTRPT_FLAG (16)
#define MEM_PROT_TYPE (8)
#define MEM_UNK_FLAG (20)

/* forward declarations, matching real SDK ordering (pikmin2 OSMemory.c) */
static BOOL OnReset_800D3D6C(BOOL final);
static void MEMIntrruptHandler(__OSInterrupt interrupt, OSContext* context);
static void Config24MB(void);
static void Config48MB(void);
static void RealMode(register u32 addr);

static OSResetFunctionInfo ResetFunctionInfo = {
    OnReset_800D3D6C,
    OS_RESET_PRIO_MEM,
};

/* real SDK name/body, verbatim (pikmin2 OSMemory.c) - no confirmed standalone
 * Kero address (pikmin2 marks it Address: N/A too) */
static u32 OSGetPhysicalMemSize(void) {
    return *(u32*) (OSPhysicalToCached(0x28));
}

static u32 OSGetConsoleSimulatedMemSize(void) {
    return *(u32*) (OSPhysicalToCached(0xF0));
}

/* real SDK name is OnReset (verbatim, pikmin2 OSMemory.c) - suffixed with its
 * own address here since OSAlarm.c already has its own unrelated static
 * OnReset (real SDK convention: each subsystem registers a private static
 * OnReset with the same real name) and the linker needs a single unambiguous
 * symbol per name across the whole link, unlike a real per-TU-scoped build */
static BOOL OnReset_800D3D6C(BOOL final) {
    if (final != FALSE) {
        __MEMRegs[MEM_PROT_TYPE] = 0xFF;
        __OSMaskInterrupts(OS_INTERRUPTMASK_MEM_RESET);
    }
    return TRUE;
}

static void MEMIntrruptHandler(__OSInterrupt interrupt, OSContext* context) {
    u32 addr;
    u32 cause;

    cause = __MEMRegs[MEM_INTRPT_SRC];
    addr = (((u32) __MEMRegs[MEM_INTRPT_ADDR_HI] & 0x3ff) << 16) | __MEMRegs[MEM_INTRPT_ADDR_LO];
    __MEMRegs[MEM_INTRPT_FLAG] = 0;

    if (__OSErrorTable[OS_ERROR_MEMORY_PROTECTION]) {
        __OSErrorTable[OS_ERROR_MEMORY_PROTECTION](OS_ERROR_MEMORY_PROTECTION, context, cause, addr);
        return;
    }

    __OSUnhandledException(OS_ERROR_MEMORY_PROTECTION, context, cause, addr);
}

ASM static void Config24MB(void)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    addi    r7,r0,0

    addis   r4,r0,0x00000002@ha
    addi    r4,r4,0x00000002@l
    addis   r3,r0,0x800001ff@ha
    addi    r3,r3,0x800001ff@l

    addis   r6,r0,0x01000002@ha
    addi    r6,r6,0x01000002@l
    addis   r5,r0,0x810000ff@ha
    addi    r5,r5,0x810000ff@l

    isync

    mtspr   dbat0u,r7
    mtspr   dbat0l,r4
    mtspr   dbat0u,r3
    isync

    mtspr   ibat0u,r7
    mtspr   ibat0l,r4
    mtspr   ibat0u,r3
    isync

    mtspr   dbat2u,r7
    mtspr   dbat2l,r6
    mtspr   dbat2u,r5
    isync

    mtspr   ibat2u,r7
    mtspr   ibat2l,r6
    mtspr   ibat2u,r5
    isync

    mfmsr   r3
    ori     r3, r3, 0x30
    mtsrr1  r3

    mflr    r3
    mtsrr0  r3
    rfi
#endif // clang-format on
}

ASM static void Config48MB(void)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    addi    r7,r0,0x0000

    addis   r4,r0,0x00000002@ha
    addi    r4,r4,0x00000002@l
    addis   r3,r0,0x800003ff@ha
    addi    r3,r3,0x800003ff@l

    addis   r6,r0,0x02000002@ha
    addi    r6,r6,0x02000002@l
    addis   r5,r0,0x820001ff@ha
    addi    r5,r5,0x820001ff@l

    isync

    mtspr   dbat0u,r7
    mtspr   dbat0l,r4
    mtspr   dbat0u,r3
    isync

    mtspr   ibat0u,r7
    mtspr   ibat0l,r4
    mtspr   ibat0u,r3
    isync

    mtspr   dbat2u,r7
    mtspr   dbat2l,r6
    mtspr   dbat2u,r5
    isync

    mtspr   ibat2u,r7
    mtspr   ibat2l,r6
    mtspr   ibat2u,r5
    isync

    mfmsr   r3
    ori     r3, r3, 0x30
    mtsrr1  r3

    mflr    r3
    mtsrr0  r3
    rfi
#endif // clang-format on
}

ASM static void RealMode(register u32 addr)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc
    clrlwi r3, r3, 2
    mtsrr0 r3
    mfmsr r3
    rlwinm r3, r3, 0, 28, 25
    mtsrr1 r3
    rfi
#endif // clang-format on
}

void __OSInitMemoryProtection(void) {
    u32 padding[8];
    u32 simulatedSize;
    BOOL enabled;
    simulatedSize = OSGetConsoleSimulatedMemSize();
    enabled = OSDisableInterrupts();

    __MEMRegs[MEM_INTRPT_FLAG] = 0;
    __MEMRegs[MEM_PROT_TYPE] = 0xFF;

    __OSMaskInterrupts(OS_INTERRUPTMASK_MEM_0 | OS_INTERRUPTMASK_MEM_1 | OS_INTERRUPTMASK_MEM_2 | OS_INTERRUPTMASK_MEM_3);
    __OSSetInterruptHandler(__OS_INTERRUPT_MEM_0, MEMIntrruptHandler);
    __OSSetInterruptHandler(__OS_INTERRUPT_MEM_1, MEMIntrruptHandler);
    __OSSetInterruptHandler(__OS_INTERRUPT_MEM_2, MEMIntrruptHandler);
    __OSSetInterruptHandler(__OS_INTERRUPT_MEM_3, MEMIntrruptHandler);
    __OSSetInterruptHandler(__OS_INTERRUPT_MEM_ADDRESS, MEMIntrruptHandler);
    OSRegisterResetFunction(&ResetFunctionInfo);

    if (OSGetConsoleSimulatedMemSize() < OSGetPhysicalMemSize() && OSGetConsoleSimulatedMemSize() == 0x1800000) {
        DCInvalidateRange((void*) 0x81800000, 0x1800000);
        __MEMRegs[MEM_UNK_FLAG] = 2;
    }

    if (simulatedSize <= 0x1800000) {
        RealMode((u32) &Config24MB);
    } else if (simulatedSize <= 0x3000000) {
        RealMode((u32) &Config48MB);
    }

    __OSUnmaskInterrupts(OS_INTERRUPTMASK_MEM_ADDRESS);
    OSRestoreInterrupts(enabled);
}
