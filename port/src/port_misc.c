/* Small SDK pieces the game uses that Aurora leaves out. */
#include <dolphin/card.h>
#include <dolphin/gx.h>
#include <emscripten.h>
#include <stdarg.h>
#include <stdio.h>

#include "port.h"

void GXClearGPMetric(void) {}

/* The CARD library's control blocks, which the save code peeks at. */
CARDControl __CARDBlock[2];

void PortLog(const char *fmt, ...) {
    char buf[512];
    va_list args;

    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    emscripten_log(EM_LOG_CONSOLE, "[kero] %s", buf);
}

/* A number from the page URL's query string (?name=value), or `fallback`. */
EM_JS(double, PortQueryNumber, (const char *name, double fallback), {
    const value = new URLSearchParams(location.search).get(UTF8ToString(name));
    if (value === null) {
        return fallback;
    }
    const number = parseFloat(value);
    return isNaN(number) ? 1 : number;
});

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

