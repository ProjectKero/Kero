#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>
#include "m2c_macros.h"

void EnableMetroTRKInterrupts(void) {
    EnableEXI2Interrupts();
}
