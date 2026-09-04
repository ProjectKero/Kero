#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/os/OSAlloc.h>
#include <dolphin/os/OSArena.h>
#include <dolphin/Runtime/GCN_mem_alloc.h>

/* InitDefaultHeap (pikmin2, Address: N/A) has no real address of its own -
 * it's `inline static` in the reference decomp, fully folded into
 * __sys_free's body here, matching retail's own disasm exactly. */
void __sys_free(void *ptr) {
    void *arenaLo;
    void *arenaHi;

    if (__OSCurrHeap == -1) {
        OSReport("GCN_Mem_Alloc.c : InitDefaultHeap. No Heap Available\n");
        OSReport("Metrowerks CW runtime library initializing default heap\n");

        arenaLo = OSGetArenaLo();
        arenaHi = OSGetArenaHi();

        arenaLo = OSInitAlloc(arenaLo, arenaHi, 1);
        OSSetArenaLo(arenaLo);

        arenaLo = (void *)OSRoundUp32B(arenaLo);
        arenaHi = (void *)OSRoundDown32B(arenaHi);

        OSSetCurrentHeap(OSCreateHeap(arenaLo, arenaHi));
        OSSetArenaLo(arenaLo = arenaHi);
    }
    OSFreeToHeap(__OSCurrHeap, ptr);
}
