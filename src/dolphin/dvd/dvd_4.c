#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>
#include <dolphin/dvd/dvdqueue.h>

#define DI_STATUS 0
#define DI_COVER_STATUS 1

/* Own file rather than combined with dvd.c's AlarmHandler - one Object()
 * spanning both real address ranges created a cyclic link-order dependency
 * with dvd_3.c's auto blob sitting between them (dtk error: "Cyclic
 * dependency encountered while resolving link order"), same class of issue
 * as dvd.c/dvd_2.c's own AlarmHandler/cbForStateMotorStopped split. Real
 * names/addresses/layout confirmed via projectPiki/pikmin2
 * src/Dolphin/dvd/dvd.c (exact SDK build match, see kero_pikmin2_sdk_match
 * memory) cross-referenced field-by-field against
 * config/GKREB2/symbols.txt. */
extern BOOL DVDInitialized;
extern OSBootInfo* bootInfo;
extern DVDDiskID* IDShouldBe;
extern BOOL FirstTimeInBootrom;
extern char* __DVDVersion;
extern OSThreadQueue __DVDThreadQueue;

extern void __fstLoad(void); /* unlanded, referenced by address only */

#define OS_BOOTINFO_MAGIC_JTAG 0xE5207C22
#define OS_BOOTINFO_MAGIC_BOOTROM 0x0D15EA5E

/**
 * @note Address: 0x800D882C
 * @note Size: 0xCC
 *
 * 202/204 bytes true match (raw_bytes_match). bootInfo->boot_code is this
 * project's already-established name for pikmin2's `magic` field (same
 * 0x20 offset in OSBootInfo); it's checked against two distinct magic
 * values (0xE5207C22 "JTAG", 0x0D15EA5E "bootrom" - confirmed against
 * tww's src/dolphin/dvd/dvd.c), not the same constant twice. Depends on
 * __DVDInitWA (unlanded worklist item, real address only). Remaining gap
 * is the "load fst\n" string's pool position, not closable per-function.
 */
void DVDInit(void)
{
    if (DVDInitialized) {
        return;
    }

    OSRegisterVersion(__DVDVersion);
    DVDInitialized = TRUE;
    __DVDFSInit();
    __DVDClearWaitingQueue();
    __DVDInitWA();
    bootInfo = (OSBootInfo*)OSPhysicalToCached(0x0000);
    IDShouldBe = &bootInfo->disk_info;
    __OSSetInterruptHandler(21, __DVDInterruptHandler);
    __OSUnmaskInterrupts(0x400);
    OSInitThreadQueue(&__DVDThreadQueue);
    __DIRegs[DI_STATUS] = 42;
    __DIRegs[DI_COVER_STATUS] = 0;
    if (bootInfo->boot_code == OS_BOOTINFO_MAGIC_JTAG) {
        OSReport("load fst\n");
        __fstLoad();
    } else if (bootInfo->boot_code == OS_BOOTINFO_MAGIC_BOOTROM) {
    } else {
        FirstTimeInBootrom = TRUE;
    }
}
