#include "dolphin/trk.h"


/**
 * @note Match: 100%
 */
unsigned int TRKTargetContinue(void)
{
	TRKTargetSetStopped(0);
	UnreserveEXI2Port();
	TRKSwapAndGo();
	ReserveEXI2Port();
	return 0;
}
