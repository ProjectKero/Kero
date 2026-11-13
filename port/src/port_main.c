/* Entry point for the port: start Aurora, then run the game's main() on the
 * page's main fiber. */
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
    const AuroraConfig config = {
        .appName = "Kero",
        /* Where the memory cards go; port/web/save.js keeps it in IndexedDB. */
        .userPath = "/save",
        .logCallback = LogCallback,
        /* The GameCube's 24MB of main memory and 16MB of ARAM. */
        .mem1Size = 0x1800000,
        .mem2Size = 0x1000000,
    };

    aurora_initialize(argc, argv, &config);
    PortInitOptions();
    PortInitThreads();
    PortBeginFrame();
    kero_main();
    aurora_shutdown();
    return 0;
}
