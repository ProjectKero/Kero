/* Entry point for the Wii build. */
#include <dolphin/types.h>

#include "port.h"
#include "wii.h"
#include "wii_sys.h"

void kero_main(void); /* src/game/main.c's main(), renamed for the port */

int main(int argc, char **argv) {
    WiiSysInit(argc > 0 ? argv[0] : NULL);
    PortLog("screen: %s", WiiVideoWidescreen() ? "16:9" : "4:3");
    WiiOpenDisc();
    PortInitOptions();
    WiiInitFrameRate();
    kero_main();
    return 0;
}
