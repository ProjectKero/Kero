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
