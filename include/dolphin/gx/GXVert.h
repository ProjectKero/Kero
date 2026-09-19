#ifndef _DOLPHIN_GXVERT
#define _DOLPHIN_GXVERT

#include <dolphin/types.h>

#ifdef __cplusplus
extern "C" {
#endif

#define GXFIFO_ADDR 0xCC008000

typedef union {
    u8 u8;
    u16 u16;
    u32 u32;
    u64 u64;
    s8 s8;
    s16 s16;
    s32 s32;
    s64 s64;
    f32 f32;
    f64 f64;
} PPCWGPipe;

/* real SDK dual-form declaration (pikmin2 Dolphin/GX/GXFifo.h): MWCC's
 * bitfield-address hack (`: addr`) lets it fold GXWGFifo accesses into a
 * fixed-immediate store instead of materializing GXFIFO_ADDR through a
 * cast-pointer dereference - a per-TU codegen difference, not just a
 * linker-visible one. */
#ifdef __MWERKS__
volatile PPCWGPipe GXWGFifo AT_ADDRESS(GXFIFO_ADDR);
#else
#define GXWGFifo (*(volatile PPCWGPipe*)GXFIFO_ADDR)
#endif

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXTexCoord2f32(f32 s, f32 t) {
    GXWGFifo.f32 = s;
    GXWGFifo.f32 = t;
}

static inline void GXPosition3s16(s16 x, s16 y, s16 z) {
    GXWGFifo.s16 = x;
    GXWGFifo.s16 = y;
    GXWGFifo.s16 = z;
}

static inline void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    GXWGFifo.u8 = r;
    GXWGFifo.u8 = g;
    GXWGFifo.u8 = b;
    GXWGFifo.u8 = a;
}

static inline void GXColor3u8(u8 r, u8 g, u8 b) {
    GXWGFifo.u8 = r;
    GXWGFifo.u8 = g;
    GXWGFifo.u8 = b;
}

static inline void GXTexCoord2s16(s16 s, s16 t) {
    GXWGFifo.s16 = s;
    GXWGFifo.s16 = t;
}

/* Indexed forms - real SDK functions confirmed via tww's disassembly-
 * matched GX.h (pikmin2's own GXFifo.h doesn't happen to declare these,
 * but that just means pikmin2's game code never called them - they're
 * part of the real Dolphin SDK, not a tww-specific addition). Each is a
 * single write, byte-identical to a raw GXWGFifo store either way. */
static inline void GXPosition1x8(u8 x) {
    GXWGFifo.u8 = x;
}

static inline void GXPosition1x16(u16 x) {
    GXWGFifo.u16 = x;
}

static inline void GXNormal1x8(u8 x) {
    GXWGFifo.u8 = x;
}

static inline void GXNormal1x16(u16 x) {
    GXWGFifo.u16 = x;
}

static inline void GXColor1x16(u16 x) {
    GXWGFifo.u16 = x;
}

static inline void GXTexCoord1x16(u16 x) {
    GXWGFifo.u16 = x;
}

#ifdef __cplusplus
}
#endif

#endif // _DOLPHIN_GXVERT
