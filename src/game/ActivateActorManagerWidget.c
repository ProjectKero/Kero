#include <dolphin/types.h>
#include "game/ActivateActorManagerWidget.h"
#include "game/ActorInitValueSecondHopTargets.h"
#include "game/ActorManager.h"

/**
 * @note Address: 0x800ABF8C
 * @note Size: 0x54
 * @note Match: 100.00% (fuzzy)
 *
 * Resets ActorManager widget slot `index` (the 0x3A0-byte widgets[] array
 * at +0x70): sets the widget's +0x2F2 u16 to 0xFFFF, calls
 * ForwardToFn800CD028 (removes the active song-bank sound listener), then
 * points `primaryWidget` (+0xC) at that widget and returns it.
 */
void *ActivateActorManagerWidget(void *pool, s32 index) {
    ActorManager *am = (ActorManager *) pool;

    am->widgets[index].field0x2F2 = 0xFFFF;
    ForwardToFn800CD028();
    return am->primaryWidget = &am->widgets[index];
}
