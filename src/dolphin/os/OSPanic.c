#include <dolphin/types.h>
#include <dolphin/os.h>
#include <stdarg.h>
#include <stdio.h>

/* This file's own `" in \"%s\" on line %d.\n"` assert-format string is
   confirmed, byte-for-byte, at retail address 0x80257BB0-0x80257BC6 (0x16
   bytes) - immediately after OSContext.c's own .data claim and immediately
   before a real, separate, dtk-inferred OSError.c symbol
   (__OSUnhandledException's own backtrace/exception strings). NOT claimed
   here via splits.txt: 0x80257BC6 is not 8-byte aligned, and dtk's split
   step hard-fails ("Invalid alignment for split") on any NEW split
   boundary at a non-8-aligned address, whether that boundary is this
   file's own claim end or OSError.c's claim start - unlike a handful of
   pre-existing/grandfathered misaligned boundaries elsewhere in this
   project that only warn. Left as part of one small (0x320-byte)
   auto-generated blob spanning 0x80257BB0-0x80257ED0 (this string +
   OSError.c's own content) rather than force a claim that breaks the
   build - a real, confirmed piece of real SDK data with a real owner,
   just not yet expressible as a clean splits.txt boundary. */
void OSPanic(char* file, int line, char* msg, ...)
{
    va_list marker;
    u32 i;
    u32* p;

    OSDisableInterrupts();
    va_start(marker, msg);
    vprintf(msg, marker);
    OSReport(" in \"%s\" on line %d.\n", file, line);

    OSReport("\nAddress:      Back Chain    LR Save\n");
    for (i = 0, p = (u32*) OSGetStackPointer(); p && (u32) p != 0xffffffff && i++ < 16; p = (u32*) *p) {
        OSReport("0x%08x:   0x%08x    0x%08x\n", p, p[0], p[1]);
    }

    PPCHalt();
}
