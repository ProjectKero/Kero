#ifndef GAME_BYTESWAP_H
#define GAME_BYTESWAP_H

/* The game's data files are big-endian and parsed in place.
 * KERO_BYTESWAP(Format, ptr) converts a freshly loaded `Format` buffer to
 * native byte order. On the GameCube there is nothing to do; the port
 * implements PortSwap<Format> in port/src/port_swap.c. */
#ifdef KERO_PORT
#define KERO_BYTESWAP(format, ptr) PortSwap##format(ptr)
#else
#define KERO_BYTESWAP(format, ptr) ((void) 0)
#endif

#endif
