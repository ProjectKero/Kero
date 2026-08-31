#include <dolphin/types.h>
#include "m2c_macros.h"

s32 __DBIsExceptionMarked(u8 arg0) {
    extern void *__DBInterface;

    return M2C_FIELD(__DBInterface, s32 *, 4) & (1 << arg0);
}
