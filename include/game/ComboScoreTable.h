#ifndef GAME_COMBOSCORETABLE_H
#define GAME_COMBOSCORETABLE_H

#include <dolphin/types.h>

/* One scoring event. OpUpdateLevelTallySoundAndCounter awards
 * points[variant] times (combo + 1); bit `variant` of breakMask resets the
 * combo, otherwise bit `variant` of comboMask raises it (up to 3). A
 * negative points value marks a penalty. */
typedef struct ComboScoreEntry {
    u8 comboMask;  /* 0x0 */
    u8 breakMask;  /* 0x1 */
    s16 points[6]; /* 0x2 */
} ComboScoreEntry;

extern ComboScoreEntry g_comboScoreTable[48];

#endif
