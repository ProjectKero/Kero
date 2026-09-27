#include <dolphin/types.h>
#include "game/PadTriggerPopupManager.h"
#include <string.h>
#include "game/AllocPadTriggerPopupRecord.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/GameState.h"

extern const f32 lbl_8029EDE4; /* 0.0f */
extern const f32 lbl_8029EDFC; /* 2.0f */

/**
 * @note Address: 0x800BC6D0
 * @note Size: 0x11C
 * @note Match: 100% (fuzzy)
 *
 * Claims a free popup record and sets its defaults: closed, opening at
 * rate 2, two default colors, and the shared resource slot 0. Returns
 * NULL when the manager doesn't exist yet or every record is in use.
 */
PadTriggerPopupRecord *AllocPadTriggerPopupRecord(void) {
    PadTriggerPopupManager *mgr = g_padTriggerPopupManager;

    if (mgr != NULL) {
        s32 i;

        for (i = 0; i < mgr->count; i++) {
            if (!(mgr->activeMask & (1 << i))) {
                mgr->activeMask |= 1 << i;
                memset(&mgr->records[i], 0, sizeof(PadTriggerPopupRecord));
                mgr->records[i].flags = 0x6001;
                mgr->records[i].colors[0] = 0xC0A0A0FF;
                mgr->records[i].colors[1] = 0x808080FF;
                mgr->records[i].unk18 = -1;
                mgr->records[i].unk1C = -1;
                mgr->records[i].openness = lbl_8029EDE4;
                mgr->records[i].openRate = lbl_8029EDFC;
                if (g_gameStateIndex == GAME_STATE_STROKE_PLAY) {
                    mgr->records[i].unk34 = 0x28;
                } else {
                    mgr->records[i].unk34 = 0x20;
                }
                mgr->records[i].unk36 = 0;
                mgr->records[i].resourceSlot = fn_800B9B10(0);
                return &mgr->records[i];
            }
        }
    }
    return NULL;
}
