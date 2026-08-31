#include <dolphin/types.h>
#include <dolphin/os.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

#define ATTRIBUTE_ALIGN(num) __attribute__((aligned(num)))

/* real SDK value, verbatim (pikmin2 include/Dolphin/OS/OSBootInfo.h) */
#define OS_BOOTROM_ADDR 0x81300000

/* Boot-region markers the IPL reads to preserve the save-state window across
 * a reboot, and the OS-side "reboot in progress" latch - real SDK addresses,
 * verbatim (projectPiki/pikmin2 src/Dolphin/os/OSReboot.c). OS_REBOOT_BOOL is
 * a real u8 (confirmed via disasm - stb at 0x800d43fc, not a guess). */
extern u32 BOOT_REGION_START AT_ADDRESS(0x812FDFF0);
extern u32 BOOT_REGION_END AT_ADDRESS(0x812FDFEC);
extern u32 OS_RESET_CODE AT_ADDRESS(0x800030F0);
extern u8 OS_REBOOT_BOOL AT_ADDRESS(0x800030E2);

/* Real SDK dependencies confirmed (real names + addresses cross-referenced
 * against pikmin2's literal source, via disasm of this function's own call
 * sites) but not independently landed yet - each lives inside dvd.c's
 * internal state machine cluster (DVDResume calls the static stateReady(),
 * DVDCancelStreamAsync/DVDCheckDisk/__DVDPrepareResetAsync are similarly
 * coupled) or has real branching logic of its own (AISetStreamPlayState) -
 * out of scope for landing __OSReboot itself, see kero_pikmin2_port_worklist
 * memory for the tracked worklist entries. Referenced by their current
 * symbols.txt fn_800Dxxxx placeholder names (not the real names in the
 * comments) since this file links from src/ - a real-name extern here
 * without a matching symbols.txt rename fails link ("undefined: ..."),
 * confirmed the hard way. */
extern void fn_800DAAEC(void); /* DVDResume, 0x50 */
extern BOOL fn_800DA414(DVDCommandBlock* block, void* addr, s32 length, s32 offset, DVDCBCallback callback, s32 prio); /* DVDReadAbsAsyncPrio, 0xDC */
extern BOOL fn_800DA758(DVDCommandBlock* block, DVDCBCallback callback); /* DVDCancelStreamAsync, 0xBC */
extern BOOL fn_800DAE90(void); /* DVDCheckDisk, 0xF8 */
extern void fn_800DAF88(DVDCBCallback callback); /* __DVDPrepareResetAsync, 0x11C */
extern void fn_800DF790(u32 playState); /* AISetStreamPlayState, 0xD8 */

/* Landed this pass as tiny dependencies (their own files, see
 * dolphin/ai/ai_800DFA50.c / ai_800DFA7C.c / game/sweep/sweep_800DAE88.c). */
extern void AISetStreamVolLeft(u8 volume);
extern void AISetStreamVolRight(u8 volume);
extern DVDDiskID* DVDGetCurrentDiskID(void);

/* Already-landed real SDK functions with no shared-header prototype yet
 * (each only declared locally by its own defining file so far). */
extern s32 DVDSetAutoInvalidation(s32 newValue); /* game/sweep/sweep_800DAADC.c */
extern BOOL __OSIsGcam; /* pikmin2's real type (include/Dolphin/OS/OSReset.h); OS.c's own local extern for this same global uses u32 instead, but that produces the wrong (signed) cmpwi here vs real's cmplwi - confirmed via rebuild+diff, not guessed */

static void* SaveStart = NULL;
static void* SaveEnd   = NULL;
static BOOL Prepared;

/* Struct for Apploader header (size 0x20), real SDK layout, verbatim
 * (pikmin2 src/Dolphin/os/OSReboot.c). */
typedef struct ApploaderHeader {
    char date[16];  /* _00 */
    u32 entry;      /* _10 */
    u32 size;       /* _14 */
    u32 rebootSize; /* _18 */
    u32 reserved2;  /* _1C */
} ApploaderHeader;

static ApploaderHeader Header ATTRIBUTE_ALIGN(32);

/**
 * @note Address: 0x800D43A4
 * @note Size: 0x10
 */
ASM static void Run(register u32 addr)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    sync
    isync
    mtlr addr
    blr
#endif // clang-format on
}

/**
 * @note Address: 0x800D43B4
 * @note Size: 0xC
 *
 * Real pikmin2 name is just "Callback" - renamed RebootCallback here since
 * "Callback" already names an unrelated existing global (an sbss BOOL at
 * 0x8029C2B0) elsewhere in this project (same class of collision as
 * DVDLastState, see kero_pikmin2_sdk_match memory).
 */
static void RebootCallback(void)
{
    Prepared = TRUE;
}

/**
 * @note Address: N/A (inlined at every wait-loop call site below - matches
 * pikmin2's own "Address: N/A" annotation for this function; confirmed via
 * disasm, the loop bodies are full duplicated expansions, not real calls)
 * @note Size: 0xD8
 */
void ReadApploader(OSTime time1)
{
    if (!fn_800DAE90() || OSGetTime() - time1 > OS_TIMER_CLOCK) {
        __OSDoHotReset(0);
    }
}

/**
 * @note Address: N/A (inlined at its single call site below - matches
 * pikmin2's own "Address: N/A" annotation; confirmed via disasm, the
 * DVDGetCurrentDiskID()->is_streaming check is inlined directly)
 * @note Size: 0x38
 */
BOOL IsStreamEnabled(void)
{
    if (DVDGetCurrentDiskID()->is_streaming) {
        return TRUE;
    }
    return FALSE;
}

/**
 * @note Address: 0x800D43C0
 * @note Size: 0x330
 */
void __OSReboot(u32 resetCode, u32 bootDol)
{
    OSContext exceptionContext;
    OSTime time1;
    DVDCommandBlock dvdCmd;
    DVDCommandBlock dvdCmd2;
    DVDCommandBlock dvdCmd3;
    u32 numBytes;
    u32 offset;
    OSDisableInterrupts();
    OS_RESET_CODE     = resetCode;
    OS_REBOOT_BOOL    = TRUE;
    BOOT_REGION_START = (u32)SaveStart;
    BOOT_REGION_END   = (u32)SaveEnd;
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    DVDInit();
    DVDSetAutoInvalidation(TRUE);
    fn_800DAAEC();

    Prepared = FALSE;
    fn_800DAF88((DVDCBCallback)RebootCallback);

    __OSMaskInterrupts(0xffffffe0);
    __OSUnmaskInterrupts(0x400);
    OSEnableInterrupts();

    time1 = OSGetTime();
    while (Prepared != TRUE) {
        ReadApploader(time1);
    };

    if (!__OSIsGcam) {
        if (IsStreamEnabled()) {
            AISetStreamVolLeft(0);
            AISetStreamVolRight(0);
            fn_800DA758(&dvdCmd, NULL);
            time1 = OSGetTime();
            while (DVDGetCommandBlockStatus(&dvdCmd)) {
                ReadApploader(time1);
            }

            fn_800DF790(0);
        }
    }

    fn_800DA414(&dvdCmd2, Header.date, 32, 0x2440, NULL, 0);

    time1 = OSGetTime();
    while (DVDGetCommandBlockStatus(&dvdCmd2)) {
        ReadApploader(time1);
    }

    offset   = Header.size + 0x20;
    numBytes = OSRoundUp32B(Header.rebootSize);
    fn_800DA414(&dvdCmd3, (void*)(OS_BOOTROM_ADDR), numBytes, offset + 0x2440, NULL, 0);

    time1 = OSGetTime();
    while (DVDGetCommandBlockStatus(&dvdCmd3)) {
        ReadApploader(time1);
    }

    ICInvalidateRange((void*)(OS_BOOTROM_ADDR), numBytes);
    OSDisableInterrupts();
    ICFlashInvalidate();
    Run(OS_BOOTROM_ADDR);
}
