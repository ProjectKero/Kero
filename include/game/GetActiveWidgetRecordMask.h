#ifndef _GAME_GETACTIVEWIDGETRECORDMASK
#define _GAME_GETACTIVEWIDGETRECORDMASK

#include <dolphin/types.h>

/* Real canonical return type is s32, not u8 - the function's own body
 * always computes/returns a clean value either way, but its one real
 * caller (game/StrokePlayLevelState.c) genuinely needs s32 to avoid an
 * extra byte-mask retail's own compiled bytes don't have (confirmed
 * via rawdiff against obj/) - the widest/only real evidence available. */
s32 GetActiveWidgetRecordMask(void);

#endif
