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

/* true 100% (raw_bytes_match confirmed). Needed include/dolphin/exi/EXIBios.h's
 * `extern vu32 __EXIRegs[16]` to carry AT_ADDRESS (matching the real
 * definition in EXIBios.c) - every other file's __EXIRegs access happened
 * to go through EXIBios.c itself or a locally-shadowing macro, so the
 * header's missing AT_ADDRESS was never caught before this file. */
void DBInitComm(u8 **a, MTRCallbackType b) {
    BOOL interrupts = OSDisableInterrupts();

    pEXIInputFlag = (u8 *)EXIInputFlag;
    pEXIInputFlag = &EXIInputFlag;

    *a = pEXIInputFlag;

    MTRCallback = b;

    DBGEXIInit();

    OSRestoreInterrupts(interrupts);
}
