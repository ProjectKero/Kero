#ifndef DOLPHIN_OS_OSFATAL
#define DOLPHIN_OS_OSFATAL

#include <dolphin/types.h>
#include <dolphin/os/OSContext.h>
#include "dolphin/gx/GXTypes.h"

/* real SDK name (dolsdk2004's src/os/OSFatal.c), though this build's real
 * parameter order/count differs from that reference: fg/bg are passed by
 * POINTER (not by value like dolsdk2004's `OSFatal(GXColor fg, GXColor bg,
 * const char* msg)`, or tww's real `OSFatal(fg, bg, message)` call site -
 * both canonical-SDK, fg-then-bg, by value), plus a trailing `bgValue`
 * u32 that reloads the same bg color a second time and is never read
 * inside the function body (confirmed via disasm) - kept in the
 * signature to reproduce the real call site byte-for-byte, not modeled
 * as meaningful. Field order confirmed via MaybeRenderErrorScreen's own
 * cross-checked usage against dolsdk2004 (ScreenClear uses fp->bg,
 * ScreenReport/text uses fp->fg) - an earlier investigation pass had
 * these swapped based on pointer-vs-value alone, without that
 * cross-function confirmation. */
void OSFatal(GXColor *fg, GXColor *bg, const char *msg, u32 bgValue);

/* Real backing storage for OSFatal's own static state (dolsdk2004 keeps
 * this as 2 separate statics, `FatalParam`/`FatalContext`; Kero's real
 * object merges them into one contiguous blob, confirmed via disasm).
 * `unk_0xC`/`unk_0x2D8` are real, confirmed-present bytes (OSFatalState's
 * own symbols.txt size is 0x10 larger than OSFatalParam(0x10)+
 * OSContext(0x2C8)=0x2D8 would otherwise need) whose content/purpose
 * isn't independently investigated yet. */
typedef struct OSFatalParam {
    GXColor fg;
    GXColor bg;
    const char *msg;
    u32 unk_0xC;
} OSFatalParam;

typedef struct OSFatalState {
    OSFatalParam param;
    OSContext context;
    u8 unk_0x2D8[0x10];
} OSFatalState;

extern OSFatalState g_osFatalState;

#endif
