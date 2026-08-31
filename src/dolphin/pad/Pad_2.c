#include <dolphin/types.h>
#include <dolphin/os.h>

/* real SDK global, verbatim (projectPiki/pikmin2 include/Dolphin/os.h) - a
 * fixed OS-reserved low-memory byte, safe to pin (not compiler-allocated
 * bss, so no sda21 addressing to break - see kero_sweep_cleanup_passes
 * memory rule 17) */
extern u8 GameChoice AT_ADDRESS(0x800030E3);

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/pad/Pad.c) -
 * isolated single-function file since the rest of Pad.c isn't gap-analyzed
 * yet (real file spans a much larger address range not yet claimed) */
BOOL __PADDisableRecalibration(BOOL disable) {
    BOOL enabled;
    BOOL prev;

    enabled = OSDisableInterrupts();
    prev = (GameChoice & 0x40) ? TRUE : FALSE;
    GameChoice &= ~0x40;
    if (disable) {
        GameChoice |= 0x40;
    }
    OSRestoreInterrupts(enabled);
    return prev;
}
