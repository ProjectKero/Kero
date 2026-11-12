/* Entry point for the port: start Aurora, then run the game's main() on the
 * main fiber. */
#include <aurora/aurora.h>
#include <aurora/main.h>
#include <stdio.h>
#include <stdlib.h>

#include "port.h"

void kero_main(void); /* src/game/main.c's main(), renamed for the port */
void PortBeginFrame(void);

static void LogCallback(AuroraLogLevel level, const char *module, const char *message, unsigned int len) {
    static const char *const names[] = {"DEBUG", "INFO", "WARNING", "ERROR", "FATAL"};

    (void) len;
    fprintf(level >= LOG_ERROR ? stderr : stdout, "[%s: %s] %s\n", names[level], module, message);
    if (level == LOG_FATAL) {
        fflush(stdout);
        abort();
    }
}

int aurora_main(int argc, char *argv[]) {
    AuroraConfig config = {
        .appName = "Kero",
#ifdef __EMSCRIPTEN__
        /* Where the memory cards go; port/web/save.js keeps it in IndexedDB. */
        .userPath = "/save",
#endif
        .logCallback = LogCallback,
        /* The GameCube's 24MB of main memory and 16MB of ARAM. A 64-bit
         * build's structures are bigger, so it gets more main memory. */
#ifdef KERO_PORT_64BIT
        .mem1Size = 0x8000000,
#else
        .mem1Size = 0x1800000,
#endif
        .mem2Size = 0x1000000,
    };

    /* A software renderer (lavapipe, SwiftShader) is too slow to play on,
     * but fine for tests: allow one when asked (?cpu / KERO_CPU=1). */
    s32 exitCode = PortPlatformArgs(argc, argv);

    if (exitCode >= 0) {
        return exitCode;
    }
    config.allowCpuAdapter = PortQueryNumber("cpu", 0.0) != 0.0;
    aurora_initialize(argc, argv, &config);
    PortInitOptions();
    PortInitThreads();
    PortBeginFrame();
    kero_main();
    aurora_shutdown();
    return 0;
}
