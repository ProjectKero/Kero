#ifndef _GAME_FN_8012D560
#define _GAME_FN_8012D560

#include <dolphin/types.h>

/* Canonical signature for the still-undecompiled message-texture-cache
 * registration helper (0x8012D560, size 0xF8) - sibling of
 * fn_8012DA44/GetTextureCacheSlot's own cluster. 3-arg form picked per the
 * canonical-signature rule from the WIDEST real caller evidence:
 * ResetFontAtlas's own call site (0x80137CFC) deliberately loads r5 from
 * its atlas's fontTexHandle field immediately before the bl with no other
 * use, while fn_8013A4D4's and fn_8012D7E0's sites carry stale r5 values
 * (1 and -1 respectively, both set for unrelated stores). The 3rd arg is
 * a handle-ish value at every site, hence void*. Replaces the two narrower
 * 2-arg local externs that used to sit in game/ResetFontAtlas.c and
 * game/fn_8013A4D4.c. */
void *fn_8012D560(void *messageTexCacheBase, void *texSetupCtx, void *arg3);

#endif
