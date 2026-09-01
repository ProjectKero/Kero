#ifndef _DOLPHIN_OS_OSRESETSW
#define _DOLPHIN_OS_OSRESETSW

#include <dolphin/types.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSContext.h>

BOOL OSGetResetButtonState(void);
void __OSResetSWInterruptHandler(__OSInterrupt interrupt, OSContext *context);

#endif
