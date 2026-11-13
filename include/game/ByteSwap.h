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

/* Colors are also moved around as packed 0xRRGGBBAA words, and GXColor's
 * fields are ordered so a GXColor reads as that word (on the port, the
 * fields run a, b, g, r in memory). Code that picks a packed word apart
 * byte by byte goes through KERO_COLOR_BYTES(word), which gives its bytes
 * in r, g, b, a order; code that writes them in place indexes the word's
 * bytes with KERO_COLOR_BYTE(i) (0 r, 1 g, 2 b, 3 a). GXColor initializers
 * are written KERO_GXCOLOR(r, g, b, a). */
#ifdef KERO_PORT
#define KERO_COLOR_BYTES(word) ((u8 *) &(u32) { __builtin_bswap32(*(u32 *) &(word)) })
#define KERO_COLOR_BYTE(i) (3 - (i))
#define KERO_GXCOLOR(r, g, b, a) { a, b, g, r }
#else
#define KERO_COLOR_BYTES(word) ((u8 *) &(word))
#define KERO_COLOR_BYTE(i) (i)
#define KERO_GXCOLOR(r, g, b, a) { r, g, b, a }
#endif

#endif
