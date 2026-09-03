#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <game/ActorEventRecord.h>

extern void AxisAngleToMtx44(Mtx44 dst, f32 *src, f32 angle);
extern void *g_actorManager;

/**
 * @note Address: 0x8002850C
 * @note Size: 0xB0
 *
 * Real logic 100% confirmed via ground-truth disasm. Builds a rotation
 * matrix via AxisAngleToMtx44 from an axis (list[-4..-2], a Vec3) and
 * an angle (list[-1]), then scatters the resulting 3x3 rotation
 * submatrix (skipping the translation row/homogeneous column) into
 * g_actorManager's own +0xC nested struct, flattened row-major into 9
 * consecutive floats at +0xC/+0x10/+0x14, +0x18/+0x1C/+0x20,
 * +0x24/+0x28/+0x2C - real field name/struct not yet identified.
 */
void OpForwardAxisAngleToActorManagerRotation(void *owner, void *list) {
    f32 axis[3];
    Mtx44 mtx __attribute__((aligned(16)));
    u8 *rot = *(u8 **) ((u8 *) g_actorManager + 0xC);

    axis[0] = ARG(f32, 4);
    axis[1] = ARG(f32, 3);
    axis[2] = ARG(f32, 2);
    AxisAngleToMtx44(mtx, axis, ARG(f32, 1));

    *(f32 *) (rot + 0xC) = mtx[0][0];
    *(f32 *) (rot + 0x10) = mtx[1][0];
    *(f32 *) (rot + 0x14) = mtx[2][0];
    *(f32 *) (rot + 0x18) = mtx[0][1];
    *(f32 *) (rot + 0x1C) = mtx[1][1];
    *(f32 *) (rot + 0x20) = mtx[2][1];
    *(f32 *) (rot + 0x24) = mtx[0][2];
    *(f32 *) (rot + 0x28) = mtx[1][2];
    *(f32 *) (rot + 0x2C) = mtx[2][2];
}
