#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>
#include "m2c_macros.h"

s32 TRKTerminateNub(void) {
    TRKTerminateSerialHandler();
    return 0;
}
