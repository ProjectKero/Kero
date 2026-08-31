#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

extern void ReserveEXI2Port(void);
extern void UnreserveEXI2Port(void);
extern void TRKSwapAndGo(void);

DSError TRKTargetContinue(void) {
    TRKTargetSetStopped(0);
    UnreserveEXI2Port();
    TRKSwapAndGo();
    ReserveEXI2Port();
    return DS_NoError;
}
