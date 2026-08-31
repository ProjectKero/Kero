#include <dolphin/types.h>
#include <string.h>
#include <dolphin/os/OSCache.h>

/* MaybeClearScratchBuffer: real name/subsystem unconfirmed - zeroes a
 * 0x100-byte buffer through a pointer global (MaybeScratchBufferPtr) and
 * flushes it from cache, the standard GC pattern for a DMA-safe buffer
 * about to be handed to hardware (GX FIFO/DSP/EXI). No other landed code
 * references this pointer yet, so its real owning subsystem isn't known -
 * whatever assigns it a real buffer address is still undecompiled. */
void MaybeClearScratchBuffer(void) {
    extern void *MaybeScratchBufferPtr;

    memset(MaybeScratchBufferPtr, 0, 0x100);

    DCFlushRangeNoSync(MaybeScratchBufferPtr, 0x100U);
}

