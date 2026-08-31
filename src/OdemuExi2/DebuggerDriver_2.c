#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/exi/EXIBios.h>

typedef void (*MTRCallbackType)(int);

static MTRCallbackType MTRCallback;
static u8 *pEXIInputFlag;
static u8 EXIInputFlag;

/* DBGEXIInit (pikmin2, Address: N/A) has no real address of its own -
 * retail's -O4/-inline auto fully inlines it here, matching the InitMetroTRK
 * pattern elsewhere in this project. */
static void DBGEXIInit(void) {
    __OSMaskInterrupts(0x18000);
    __EXIRegs[10] = 0;
}

void DBInitComm(u8 **a, MTRCallbackType b) {
    BOOL interrupts = OSDisableInterrupts();

    pEXIInputFlag = (u8 *)EXIInputFlag;
    pEXIInputFlag = &EXIInputFlag;

    *a = pEXIInputFlag;

    MTRCallback = b;

    DBGEXIInit();

    OSRestoreInterrupts(interrupts);
}
