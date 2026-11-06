/* Port overlay: Aurora's OSSerial.h plus the rounding macros Kero's has. */
#ifndef KERO_PORT_OSSERIAL_H
#define KERO_PORT_OSSERIAL_H
#include_next <dolphin/os/OSSerial.h>
#ifndef ROUND
#define ROUND(n, a) (((u32) (n) + (a) - 1) & ~((a) - 1))
#endif
#ifndef TRUNC
#define TRUNC(n, a) (((u32) (n)) & ~((a) - 1))
#endif
#endif
