/* Port overlay: Aurora's OSFastCast.h plus the GQR type constants. */
#ifndef KERO_PORT_OSFASTCAST_H
#define KERO_PORT_OSFASTCAST_H
#include_next <dolphin/os/OSFastCast.h>

#ifndef OS_GQR_F32
#define OS_GQR_F32 0x0000
#define OS_GQR_U8  0x0004
#define OS_GQR_U16 0x0005
#define OS_GQR_S8  0x0006
#define OS_GQR_S16 0x0007
#endif
#endif
