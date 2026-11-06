#include <dolphin/types.h>
#include <dolphin/os.h>
#include "__os.h"
#include <dolphin/ai.h>
#include <dolphin/dvd.h>
#include "__dvd.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif


/* SDK value */
#define OS_BOOTROM_ADDR 0x81300000

/* The OS-side "reboot in progress" latch. OS_REBOOT_BOOL is a u8. */
extern u32 OS_RESET_CODE AT_ADDRESS(0x800030F0);
extern u8 OS_REBOOT_BOOL AT_ADDRESS(0x800030E2);

extern BOOL __OSIsGcam; /* Artificial: BOOL here (OS.c declares u32), kept for the signed compare. */

static void* SaveStart = NULL;
static void* SaveEnd   = NULL;
static BOOL Prepared;

/* Apploader header (size 0x20), SDK layout. */
typedef struct ApploaderHeader {
    char date[16];  /* _00 */
    u32 entry;      /* _10 */
    u32 size;       /* _14 */
    u32 rebootSize; /* _18 */
    u32 reserved2;  /* _1C */
} ApploaderHeader;

static ApploaderHeader Header __attribute__((aligned(32)));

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
 */
static void Callback(void)
{
    Prepared = TRUE;
}

/**
 * @note Address: N/A (inlined at every wait-loop call site below; the loop
 * bodies are full duplicated expansions, not real calls)
 * @note Size: 0xD8
 */
void ReadApploader(OSTime time1)
{
    if (!DVDCheckDisk() || OSGetTime() - time1 > OS_TIMER_CLOCK) {
        __OSDoHotReset(0);
    }
}

/**
 * @note Address: N/A
 * @note Size: 0x38
 */
BOOL IsStreamEnabled(void)
{
    if (DVDGetCurrentDiskID()->streaming) {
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
    DVDResume();

    Prepared = FALSE;
    __DVDPrepareResetAsync((DVDCBCallback)Callback);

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
            DVDCancelStreamAsync(&dvdCmd, NULL);
            time1 = OSGetTime();
            while (DVDGetCommandBlockStatus(&dvdCmd)) {
                ReadApploader(time1);
            }

            AISetStreamPlayState(0);
        }
    }

    DVDReadAbsAsyncPrio(&dvdCmd2, Header.date, 32, 0x2440, NULL, 0);

    time1 = OSGetTime();
    while (DVDGetCommandBlockStatus(&dvdCmd2)) {
        ReadApploader(time1);
    }

    offset   = Header.size + 0x20;
    numBytes = OSRoundUp32B(Header.rebootSize);
    DVDReadAbsAsyncPrio(&dvdCmd3, (void*)(OS_BOOTROM_ADDR), numBytes, offset + 0x2440, NULL, 0);

    time1 = OSGetTime();
    while (DVDGetCommandBlockStatus(&dvdCmd3)) {
        ReadApploader(time1);
    }

    ICInvalidateRange((void*)(OS_BOOTROM_ADDR), numBytes);
    OSDisableInterrupts();
    ICFlashInvalidate();
    Run(OS_BOOTROM_ADDR);
}
