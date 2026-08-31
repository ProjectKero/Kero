#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

void EnableMetroTRKInterrupts(void) {
    EnableEXI2Interrupts();
}
