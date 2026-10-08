#ifndef _GAME_FORWARDTOGETSOUNDMODEBYTE
#define _GAME_FORWARDTOGETSOUNDMODEBYTE

#include <dolphin/types.h>

/* GetSoundModeByte through a forwarder. Callers compare the whole register,
 * so it is an s32 here. */
s32 ForwardToGetSoundModeByte(void);

#endif
