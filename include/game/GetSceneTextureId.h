#ifndef _GAME_GETACTORMANAGERTEXTUREID
#define _GAME_GETACTORMANAGERTEXTUREID

#include <dolphin/types.h>

/* Real signature (confirmed via disasm: retail's own index-shift has no
 * masking beyond a plain `slwi`, and its return has no `extsh` narrowing). */
s32 GetSceneTextureId(s32 index);

#endif
