#include <dolphin/types.h>
#include "game/ToggleRecordFlagAndTeardown.h"
#include "game/EventMessageWidget.h"

/**
 * @note Address: 0x80134AE8
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Closes the event records' message widget in `slot`, if one is open.
 */
void CloseEventMessageWidget(ActorEventRecordManager *owner, s32 slot) {
    WidgetRecord *widget = owner->widgets[slot];

    if (widget != NULL) {
        ToggleRecordFlagAndTeardown(widget);
        owner->widgets[slot] = NULL;
    }
}

#include "game/AllocWidgetRecord.h"

/**
 * @note Address: 0x80134B2C
 * @note Size: 0x98
 * @note Match: 100.00% (fuzzy)
 *
 * Opens the event records' message widget in `slot` if it isn't open
 * (in the current widgetRect, telling onWidgetOpen), marks a widget
 * active, and returns it. The two message ops at 0x80135220 and
 * 0x80135394 carry the same block inline for slot 0.
 */
WidgetRecord *OpenEventMessageWidget(ActorEventRecordManager *owner, s32 slot) {
    if (owner->widgets[slot] == NULL) {
        EventWidgetRect *rect = &owner->widgetRects[owner->widgetRectIndex];
        WidgetRecord *widget = AllocWidgetRecord(rect->x, rect->y, rect->cols, rect->rows);

        owner->widgets[slot] = widget;
        if (widget != NULL && owner->onWidgetOpen != NULL) {
            owner->onWidgetOpen(owner->widgets[slot]);
        }
    }

    owner->widgetActive = 1;
    return owner->widgets[slot];
}
