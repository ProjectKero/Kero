/* Small SDK pieces the game uses that Aurora leaves out. */
#include <dolphin/card.h>
#include <dolphin/gx.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "port.h"

void GXClearGPMetric(void) {}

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

/* Seconds the title screen waits before attract mode (?attract=seconds;
 * bare ?attract means 1). */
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

