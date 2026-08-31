#include <dolphin/types.h>
#include "m2c_macros.h"

s32 TRKTargetContinue(void) {
    M2C_UNK ReserveEXI2Port();                          /* static */
    M2C_UNK TRKSwapAndGo();                             /* static */
    M2C_UNK TRKTargetSetStopped(M2C_UNK);               /* static */
    M2C_UNK UnreserveEXI2Port();                        /* static */

    TRKTargetSetStopped(0);
    UnreserveEXI2Port();
    TRKSwapAndGo();
    ReserveEXI2Port();
    return 0;
}
