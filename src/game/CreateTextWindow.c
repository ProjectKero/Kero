#include <dolphin/types.h>
#include <string.h>

#include "doom/z_zone.h"
#include "game/CreateTextWindow.h"
#include "game/TextWindow.h"

/**
 * @note Address: 0x800CEC48
 * @note Size: 0x8C
 * @note Match: 100%
 *
 * Allocates a zeroed subtitle window with the given line positions and
 * widths, playing subtitle script `msgSet` in `language` (NULL if the
 * allocation fails).
 */
TextWindowState *CreateTextWindow(s32 msgSet, s32 language, s32 line1Y, s32 line1Width, s32 line2Y, s32 line2Width) {
    TextWindowState *window = Z_Malloc(sizeof(TextWindowState));

    if (window != NULL) {
        memset(window, 0, sizeof(TextWindowState));
        window->line1Y = line1Y;
        window->line1Width = line1Width;
        window->line2Y = line2Y;
        window->line2Width = line2Width;
        window->script = g_subtitleScripts.sets[msgSet].langScripts[language - 2];
    }
    return window;
}
