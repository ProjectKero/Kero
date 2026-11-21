/* Small SDK pieces the game uses that Aurora leaves out. */
#include <dolphin/arq.h>
#include <dolphin/card.h>
#include <dolphin/gx.h>

#include "kero_port.h"

void GXClearGPMetric(void) {}

/* Aurora's ARQ copies a request whole, so it has no chunks; this is the
 * SDK's default chunk size, which MusyX rounds its upload chunks up to. */
u32 ARQGetChunkSize(void) { return 0x1000; }

/* The CARD library's control blocks, which the save code peeks at. */
CARDControl __CARDBlock[2];
