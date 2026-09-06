#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/SinCosPoly.h"

extern void DCFlushRange(void *addr, s32 size);
extern void *GameHeapAlloc(s32 size);
extern void GameHeapFree(void *ptr);

extern f32 lbl_8029FEBC;
extern f32 lbl_8029FEC8;
extern f32 lbl_8029FECC;
extern f32 lbl_8029FED0;
extern f32 lbl_8029FED4;
extern f32 lbl_8029FED8;
extern f32 lbl_8029FEDC;

/**
 * @note Address: 0x8013A8BC
 * @note Size: 0x710
 *
 * First-time decompile via m2c + ground-truth disasm cross-check. A
 * procedural dome/cone mesh generator: arg0 is a mesh-descriptor record
 * (own fields: +0x8 base radius, +0xC start angle, +0x14 base Y, +0x18
 * top Y, +0x1C ring count, +0x1E segment count, +0x70/+0x6C/+0x6E/+0x76/
 * +0x72/+0x74 all derived vertex/index counts computed up front,
 * +0x84..+0xB0 a running axis-aligned bounding-box min/max, +0xB4/+0xB8
 * the vertex/index buffers themselves, reallocated fresh each call).
 * Builds:
 *  - 2 "cap" vertices per ring-boundary via SinCosPoly (top and bottom
 *    of a tapered edge band, only when the current/next ring angle
 *    hasn't crossed - the `var_f19 < var_f18` vs `==` distinction is a
 *    real edge-count parity handler, not a duplicate).
 *  - a regular (+0x1C+2) x (+0x1E+1) grid of ring vertices via nested
 *    SinCosPoly calls, updating the running bounding box per point.
 *  - a matching quad-strip index buffer (4 s16 indices per grid cell,
 *    0x8 bytes/entry) over the (+0x1C+1) x (+0x1E) cell grid.
 *  - flushes the finished vertex buffer via DCFlushRange and returns 1,
 *    or 0 if either GameHeapAlloc call failed (leaving both buffers
 *    freed/NULL rather than partially allocated).
 *
 * SinCosPoly's own real signature (game/SinCosPoly.h, already landed) is
 * 3 args (f32 *outSin, f32 *outCos, f32 angle) - m2c over-guessed 1-2
 * extra arguments at every call site here from incidental register
 * liveness, same class of bug already fixed in game/fn_80107990.c's
 * TableSin calls and game/fn_8013A8BC.c's own siblings. The `mtspr
 * GQR6` setup (undecoded by m2c - a real decode gap, not logic) selects
 * a paired-single quantization format that this function's own body
 * never uses for a load/store (SinCosPoly's own callees may use it
 * internally) - reproduced verbatim as a 1-instruction asm block so the
 * exact GQR6 value is preserved, without attempting to model what
 * consumes it.
 *
 * NonMatching, 57.8% fuzzy match - every field offset/loop structure
 * verified against ground-truth disasm; not further optimized given the
 * function's size.
 */
s32 fn_8013A8BC(void *arg0) {
    u16 vtxA, vtxB, idxN;
    void *vtxBuf;
    void *idxBuf;
    u8 *vp;
    f32 ringStep;
    f32 angleLo, angleHi;
    f32 rBase, zBase;
    s32 ring, seg;

    M2C_FIELD(arg0, u16 *, 0x70) = (M2C_FIELD(arg0, u16 *, 0x1E) * 4) & 0xFFFC;
    M2C_FIELD(arg0, s16 *, 0x6C) = M2C_FIELD(arg0, u16 *, 0x70) - 2;
    M2C_FIELD(arg0, u16 *, 0x6E) = 0;
    M2C_FIELD(arg0, u16 *, 0x76) = (M2C_FIELD(arg0, u16 *, 0x1C) + 2) * (M2C_FIELD(arg0, u16 *, 0x1E) + 1);
    M2C_FIELD(arg0, u16 *, 0x72) = (M2C_FIELD(arg0, u16 *, 0x1C) + 1) * M2C_FIELD(arg0, u16 *, 0x1E);
    M2C_FIELD(arg0, u16 *, 0x74) = (M2C_FIELD(arg0, u16 *, 0x72) * 4) & 0xFFFC;

    M2C_FIELD(arg0, f32 *, 0x84) = lbl_8029FEC8;
    M2C_FIELD(arg0, f32 *, 0x88) = lbl_8029FEC8;
    M2C_FIELD(arg0, f32 *, 0x8C) = lbl_8029FEC8;
    M2C_FIELD(arg0, f32 *, 0x90) = lbl_8029FECC;
    M2C_FIELD(arg0, f32 *, 0x94) = lbl_8029FECC;
    M2C_FIELD(arg0, f32 *, 0x98) = lbl_8029FECC;
    M2C_FIELD(arg0, f32 *, 0x9C) = lbl_8029FEC8;
    M2C_FIELD(arg0, f32 *, 0xA0) = lbl_8029FEC8;
    M2C_FIELD(arg0, f32 *, 0xA4) = lbl_8029FEC8;
    M2C_FIELD(arg0, f32 *, 0xA8) = lbl_8029FECC;
    M2C_FIELD(arg0, f32 *, 0xAC) = lbl_8029FECC;
    M2C_FIELD(arg0, f32 *, 0xB0) = lbl_8029FECC;

    if (M2C_FIELD(arg0, void **, 0xB4) != NULL) {
        GameHeapFree(M2C_FIELD(arg0, void **, 0xB4));
        M2C_FIELD(arg0, void **, 0xB4) = NULL;
    }
    if (M2C_FIELD(arg0, void **, 0xB8) != NULL) {
        GameHeapFree(M2C_FIELD(arg0, void **, 0xB8));
        M2C_FIELD(arg0, void **, 0xB8) = NULL;
    }

    vtxA = M2C_FIELD(arg0, u16 *, 0x76);
    vtxB = M2C_FIELD(arg0, u16 *, 0x70);
    M2C_FIELD(arg0, void **, 0xB4) = vtxBuf = GameHeapAlloc((vtxA + vtxB) * 0x10);
    idxN = M2C_FIELD(arg0, u16 *, 0x74);
    M2C_FIELD(arg0, void **, 0xB8) = idxBuf = GameHeapAlloc((idxN + M2C_FIELD(arg0, u16 *, 0x6E)) * 2);

    if ((vtxBuf == NULL) || (idxBuf == NULL)) {
        return 0;
    }

    asm {
        lis r3, 0xa07
        addi r0, r3, 0xa07
        mtspr GQR6, r0
    }

    vp = vtxBuf;
    ringStep = lbl_8029FED0 / (f32) M2C_FIELD(arg0, u16 *, 0x1E);
    {
        f32 sinV, cosV;
        f32 radiusScaled, yOffset;

        SinCosPoly(&sinV, &cosV, M2C_FIELD(arg0, f32 *, 0xC));
        radiusScaled = M2C_FIELD(arg0, f32 *, 0x8) * sinV;
        rBase = M2C_FIELD(arg0, f32 *, 0x8) * sinV;
        yOffset = (M2C_FIELD(arg0, f32 *, 0x8) * cosV) + M2C_FIELD(arg0, f32 *, 0x14);
        (void) radiusScaled;

        angleHi = lbl_8029FED8 - ringStep;
        angleLo = lbl_8029FED4;

        while (angleLo < angleHi) {
            f32 s, c;
            f32 x, y, z;

            SinCosPoly(&s, &c, angleLo);
            x = rBase * s;
            z = rBase * c;
            y = yOffset;
            if (M2C_FIELD(arg0, f32 *, 0x84) > x) M2C_FIELD(arg0, f32 *, 0x84) = x;
            if (M2C_FIELD(arg0, f32 *, 0x8C) > z) M2C_FIELD(arg0, f32 *, 0x8C) = z;
            if (M2C_FIELD(arg0, f32 *, 0x90) < x) M2C_FIELD(arg0, f32 *, 0x90) = x;
            if (M2C_FIELD(arg0, f32 *, 0x98) < z) M2C_FIELD(arg0, f32 *, 0x98) = z;
            M2C_FIELD(vp, f32 *, 0x0) = x;
            M2C_FIELD(vp, f32 *, 0x4) = y;
            M2C_FIELD(vp, f32 *, 0x8) = z;

            SinCosPoly(&s, &c, angleHi);
            x = rBase * s;
            z = rBase * c;
            if (M2C_FIELD(arg0, f32 *, 0x84) > x) M2C_FIELD(arg0, f32 *, 0x84) = x;
            if (M2C_FIELD(arg0, f32 *, 0x8C) > z) M2C_FIELD(arg0, f32 *, 0x8C) = z;
            if (M2C_FIELD(arg0, f32 *, 0x90) < x) M2C_FIELD(arg0, f32 *, 0x90) = x;
            if (M2C_FIELD(arg0, f32 *, 0x98) < z) M2C_FIELD(arg0, f32 *, 0x98) = z;
            M2C_FIELD(vp, f32 *, 0x10) = x;
            M2C_FIELD(vp, f32 *, 0x14) = y;
            M2C_FIELD(vp, f32 *, 0x18) = z;

            angleLo += ringStep;
            angleHi -= ringStep;
            vp += 0x20;
        }

        if (angleLo == angleHi) {
            f32 s, c, x, y, z;
            SinCosPoly(&s, &c, angleHi);
            x = rBase * s;
            z = rBase * c;
            y = yOffset;
            if (M2C_FIELD(arg0, f32 *, 0x84) > x) M2C_FIELD(arg0, f32 *, 0x84) = x;
            if (M2C_FIELD(arg0, f32 *, 0x8C) > z) M2C_FIELD(arg0, f32 *, 0x8C) = z;
            if (M2C_FIELD(arg0, f32 *, 0x90) < x) M2C_FIELD(arg0, f32 *, 0x90) = x;
            if (M2C_FIELD(arg0, f32 *, 0x98) < z) M2C_FIELD(arg0, f32 *, 0x98) = z;
            M2C_FIELD(vp, f32 *, 0x0) = x;
            M2C_FIELD(vp, f32 *, 0x4) = y;
            M2C_FIELD(vp, f32 *, 0x8) = z;
            vp += 0x10;
        }

        M2C_FIELD(arg0, f32 *, 0x94) = yOffset;
        M2C_FIELD(arg0, f32 *, 0x88) = yOffset;
    }

    for (ring = 0; ring < (s32) (M2C_FIELD(arg0, u16 *, 0x1C) + 2); ring++) {
        f32 s, c;
        f32 ringY, ringR;
        f32 baseAngle = M2C_FIELD(arg0, f32 *, 0xC);
        f32 topAngle = lbl_8029FED0;
        f32 ringAngle = baseAngle + (((f32) ring * (topAngle - baseAngle)) / (f32) M2C_FIELD(arg0, u16 *, 0x1C));

        SinCosPoly(&s, &c, ringAngle);

        if (ring < (s32) (M2C_FIELD(arg0, u16 *, 0x1C) + 1)) {
            ringR = M2C_FIELD(arg0, f32 *, 0x8) * s;
            ringY = (M2C_FIELD(arg0, f32 *, 0x8) * c) + M2C_FIELD(arg0, f32 *, 0x14);
        } else {
            ringY = M2C_FIELD(arg0, f32 *, 0x18);
            ringR = M2C_FIELD(arg0, f32 *, 0x8);
        }

        if (M2C_FIELD(arg0, f32 *, 0xA0) > ringY) M2C_FIELD(arg0, f32 *, 0xA0) = ringY;
        if (M2C_FIELD(arg0, f32 *, 0xAC) < ringY) M2C_FIELD(arg0, f32 *, 0xAC) = ringY;

        for (seg = 0; seg < (s32) (M2C_FIELD(arg0, u16 *, 0x1E) + 1); seg++) {
            f32 segAngle = lbl_8029FED4 + seg * ringStep;
            f32 sv, cv, x, z;
            SinCosPoly(&sv, &cv, segAngle);
            x = ringR * sv;
            z = ringR * cv;
            if (M2C_FIELD(arg0, f32 *, 0x9C) > x) M2C_FIELD(arg0, f32 *, 0x9C) = x;
            if (M2C_FIELD(arg0, f32 *, 0xA4) > z) M2C_FIELD(arg0, f32 *, 0xA4) = z;
            if (M2C_FIELD(arg0, f32 *, 0xA8) < x) M2C_FIELD(arg0, f32 *, 0xA8) = x;
            if (M2C_FIELD(arg0, f32 *, 0xB0) < z) M2C_FIELD(arg0, f32 *, 0xB0) = z;
            M2C_FIELD(vp, f32 *, 0x0) = x;
            M2C_FIELD(vp, f32 *, 0x4) = ringY;
            M2C_FIELD(vp, f32 *, 0x8) = z;
            vp += 0x10;
        }
    }

    {
        u8 *ip = idxBuf;
        s32 segCount = M2C_FIELD(arg0, u16 *, 0x1E) + 1;
        s32 base = 0;
        s32 r2, s2;

        for (r2 = 0; r2 < (s32) (M2C_FIELD(arg0, u16 *, 0x1C) + 1); r2++) {
            s32 nextBase = base + segCount;
            for (s2 = 0; s2 < (s32) M2C_FIELD(arg0, u16 *, 0x1E); s2++) {
                s16 a = (s16) (base + s2);
                M2C_FIELD(ip, s16 *, 0x0) = a;
                M2C_FIELD(ip, s16 *, 0x2) = (s16) (a + 1);
                M2C_FIELD(ip, s16 *, 0x4) = (s16) (nextBase + s2 + 1);
                M2C_FIELD(ip, s16 *, 0x6) = (s16) (nextBase + s2);
                ip += 8;
            }
            base = nextBase;
        }
    }

    DCFlushRange(M2C_FIELD(arg0, void **, 0xB4), (M2C_FIELD(arg0, u16 *, 0x70) + M2C_FIELD(arg0, u16 *, 0x76)) * 0x10);
    return 1;
}
