#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/db.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

#define ExceptionHookDestination 0x80000048
#define IsDebuggerPresent 0x80000040

/* real SDK struct/globals, verbatim (projectPiki/pikmin2 include/Dolphin/db.h) */
struct DBInterface {
    u8 filler0[4];
    u32 unk4;
};

static struct DBInterface* __DBInterface;
static int DBVerbose;

static void __DBExceptionDestinationAux(void);
static void __DBExceptionDestination(void);

/* real SDK name/body, verbatim (pikmin2 db.c) */
void DBInit(void) {
    __DBInterface = (void*) IsDebuggerPresent;
    *(u32*) ExceptionHookDestination = (u32) __DBExceptionDestination - OS_BASE_CACHED;
    DBVerbose = 1;
}

static void __DBExceptionDestinationAux(void) {
    u8 dummy[8];
    OSContext* ctx = (void*) (OS_BASE_CACHED + *(u32*) 0xC0);
    OSReport("DBExceptionDestination\n");
    OSDumpContext(ctx);
    PPCHalt();
}

ASM static void __DBExceptionDestination(void)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc
    mfmsr r3
    ori r3, r3, 0x30
    mtmsr r3
    b __DBExceptionDestinationAux
#endif // clang-format on
}

s32 __DBIsExceptionMarked(u8 a) {
    return __DBInterface->unk4 & (1 << a);
}

void DBPrintf(char* format, ...) {
}
