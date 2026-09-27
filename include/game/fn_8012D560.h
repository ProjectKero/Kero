#ifndef _GAME_FN_8012D560
#define _GAME_FN_8012D560

#include <dolphin/types.h>

/* Still-undecompiled message-texture-cache registration helper (0x8012D560,
 * size 0xF8), sibling of fn_8012DA44/GetTextureCacheSlot. Its body reads
 * only r3/r4. The r5 values at its call sites are left over from stores
 * into the setup struct just before the call, and fn_8006E440's site leaves
 * r5 unset (tools/audit_call_signatures.py --callee fn_8012D560). */
void *fn_8012D560(void *messageTexCacheBase, void *texSetupCtx);

#endif
