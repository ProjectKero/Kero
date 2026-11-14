/* Small SDK pieces the game uses that Aurora leaves out. */
#include <dolphin/arq.h>
#include <dolphin/card.h>
#include <dolphin/gx.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game/GameSystem.h"
#include "game/PortHooks.h"
#include "port.h"

void GXClearGPMetric(void) {}

/* Aurora's ARQ copies a request whole, so it has no chunks; this is the
 * SDK's default chunk size, which MusyX rounds its upload chunks up to. */
u32 ARQGetChunkSize(void) { return 0x1000; }

/* The CARD library's control blocks, which the save code peeks at. */
CARDControl __CARDBlock[2];

void PortLog(const char *fmt, ...) {
    char buf[512];
    s32 prefix = snprintf(buf, sizeof(buf), "[kero] ");
    va_list args;

    va_start(args, fmt);
    vsnprintf(buf + prefix, sizeof(buf) - (size_t) prefix, fmt, args);
    va_end(args);
    PortLogLine(buf);
}

void OSReport(const char *msg, ...) {
    char buf[512];
    size_t length;
    va_list args;

    va_start(args, msg);
    vsnprintf(buf, sizeof(buf), msg, args);
    va_end(args);
    length = strlen(buf);
    if (length > 0 && buf[length - 1] == '\n') {
        buf[length - 1] = '\0';
    }
    PortLogLine(buf);
}

/* The game's fatal errors (OSHalt and the like): say where, then stop. */
void OSPanic(const char *file, int line, const char *msg, ...) {
    char buf[512];
    va_list args;

    va_start(args, msg);
    vsnprintf(buf, sizeof(buf), msg, args);
    va_end(args);
    PortLog("PANIC %s:%d: %s", file, line, buf);
    abort();
}

/* Seconds the title screen waits before attract mode (KERO_ATTRACT=seconds;
 * KERO_ATTRACT alone means 1). */
f32 g_portTitleIdleSeconds = 30.0f;

void PortInitOptions(void) {
    g_portTitleIdleSeconds = (f32) PortQueryNumber("attract", 30.0);
}

/* ?nofog turns fog off (a rendering experiment switch). */
void __real_GXSetFog(GXFogType type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color);
void __wrap_GXSetFog(GXFogType type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color) {
    static s32 sNoFog = -1;

    if (sNoFog < 0) {
        sNoFog = PortQueryNumber("nofog", 0.0) != 0.0;
    }
    __real_GXSetFog(sNoFog ? GX_FOG_NONE : type, startz, endz, nearz, farz, color);
}


char *PortWritableText(const char *text) {
    static char *sCopy;
    static size_t sCapacity;
    size_t size = strlen(text) + 1;

    if (size > sCapacity) {
        sCapacity = size > 1024 ? size : 1024;
        sCopy = realloc(sCopy, sCapacity);
    }
    memcpy(sCopy, text, size);
    return sCopy;
}

void PortPickAttractCourses(u16 *order) {
    static s32 sNext;
    s32 i;

    if (PortQueryNumber("attractcycle", 0.0) == 0.0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        order[i] = (u16) ((sNext + i) % 40);
    }
    PortLog("attract courses %d-%d", (int) sNext, (int) (sNext + 3) % 40);
    sNext = (sNext + 4) % 40;
}

BOOL PortSkipIntroMovie(const PadSlot *pad, BOOL intro) {
    const u32 buttons = PAD_BUTTON_START | PAD_BUTTON_A;

    return intro && (pad->held & buttons) == buttons;
}
