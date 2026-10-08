#ifndef _GAME_GETSCENETEXTUREID
#define _GAME_GETSCENETEXTUREID

#include <dolphin/types.h>

/* Real signature (confirmed via disasm: retail's own index-shift has no
 * masking beyond a plain `slwi`, and its return has no `extsh` narrowing). */
s32 GetSceneTextureId(s32 index);

#endif
