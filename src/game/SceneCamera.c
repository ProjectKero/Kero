#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <string.h>
#include "game/BuildOrthoMtx44.h"
#include "game/PlaneOutcode.h"
#include "game/PSMathAsm.h"
#include "game/SharedConstants.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"
#include "m2c_macros.h"
#include "game/SinCosPoly.h"
#include "game/SinPoly.h"
#include "game/RenderPipelineState.h"
#include "game/ArcTanPoly.h"
#include "game/TanPoly.h"


/**
 * @note Address: 0x8012CD60
 * @note Size: 0x10C
 * @note Match: 99.10% (fuzzy)
 *
 * The game's own orthographic projection builder (not SDK code: it
 * shares a constant pool with its neighbours, and it clears the matrix
 * with memset first). The z row uses 1 / (n - f) where the SDK negates
 * 1 / (f - n).
 */
void BuildOrthoMtx44(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f) {
    f32 invDepth;
    f32 invWidth;
    f32 invHeight;

    memset(m, 0, sizeof(Mtx44));
    invWidth = 1.0f / (r - l);
    invHeight = 1.0f / (t - b);
    invDepth = 1.0f / (n - f);
    m[0][0] = 2.0f * invWidth;
    m[0][3] = invWidth * -(r + l);
    m[1][1] = 2.0f * invHeight;
    m[1][3] = invHeight * -(t + b);
    m[2][2] = invDepth;
    m[2][3] = invDepth * f;
    m[3][3] = 1.0f;
}

/* The perspective counterpart of BuildOrthoMtx44, for a vertical field
 * of view `fovY` (radians). */
static void BuildPerspectiveMtx44(Mtx44 m, f32 fovY, f32 aspect, f32 n, f32 f) {
    f32 halfFov = fovY * 0.5f;
    f32 cot;
    f32 depthScale;

    SinPoly(halfFov);
    memset(m, 0, sizeof(Mtx44));
    cot = 1.0f / TanPoly(halfFov);
    depthScale = n / (n - f);
    m[0][0] = aspect * cot;
    m[1][1] = cot;
    m[2][2] = depthScale;
    m[2][3] = depthScale * f;
    m[3][2] = -1.0f;
}

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif


/**
 * @note Address: 0x8012CE6C
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Computes a point-vs-N-planes "outcode" bitmask: bit `i` (1<<i) is
 * set when `point` is on the reject side (`dot < 0.0f`) of `planes[i]`
 * (`nx*x + ny*y + nz*z + d`, the plane's own `d` folded in via
 * `point`'s implicit homogeneous w=1.0). Real Gekko paired-single dot
 * product, hand-transcribed as an asm island: `point` is loaded as one
 * {x,y} pair plus a single-element {z,1.0} pair, and `planes[i]` as
 * {nx,ny} + {nz,d} pairs, with the implicit 1.0 multiplying against
 * `d` to fold the plane's constant term into the dot product.
 */
s32 ComputePointPlaneOutcode(f32 *point, s32 planeCount, Plane *planes) {
    s32 bit;
    s32 mask = 1 << planeCount;
    s32 outcode = 0;
    Plane *pl = planes;
    register f32 ps_1, ps_2;
    register f32 *pp = point;
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l    ps_1, 0(pp), 0, 0
        psq_l    ps_2, 8(pp), 1, 0
    }
#endif // clang-format on

    for (bit = 1; bit < mask; bit <<= 1, pl++) {
        f32 dot;
        {
            register f32 ps_0, ps_3, ps_4;
            register Plane *ppl = pl;
#ifdef __MWERKS__ // clang-format off
            ASM {
                psq_l    ps_3, 0(ppl), 0, 0
                psq_l    ps_4, 8(ppl), 0, 0
                ps_mul   ps_3, ps_3, ps_1
                PS_DOT_MADD_SUM0(ps_3, ps_3, ps_3, ps_4, ps_2)
            }
#endif // clang-format on
            dot = ps_3;
        }
        if (dot < 0.0f) {
            outcode |= bit;
        }
    }
    return outcode;
}


/**
 * @note Address: 0x8012CEC0
 * @note Size: 0x218
 * @note Match: 100.00% (fuzzy)
 *
 * Points `camera` from `eye` at `target`: forward is the direction between
 * them, up is `up` with its forward component removed, and right is
 * up x forward. If `up` is (nearly) parallel to forward, the world Y axis
 * and then the Z axis stand in for it (both projected with forward's Y
 * component, as retail does). Returns FALSE without touching the camera if
 * `eye` and `target` coincide or no usable up vector is found. The eye
 * position itself is left for the caller.
 */
BOOL SetSceneCameraLookAt(SceneCamera *camera, Vec *eye, Vec *target, Vec *up) {
    Vec forward;
    Vec side;
    Vec axis;
    f32 length;
    f32 dot;

    if (ComputeNormalizedDelta(&forward.x, &eye->x, &target->x) < 1e-06f) {
        return FALSE;
    }
    dot = DotVec(up, &forward);
    ScaleAddVec(&side, &forward, -dot, up);
    if (1e-06f > (length = ComputeDistance3D(&side.x))) {
        axis.x = 0.0f;
        axis.y = 1.0f;
        axis.z = 0.0f;
        ScaleAddVec(&side, &forward, -forward.y, &axis);
        if (1e-06f > (length = ComputeDistance3D(&side.x))) {
            axis.x = 0.0f;
            axis.y = 0.0f;
            axis.z = 1.0f;
            ScaleAddVec(&side, &forward, -forward.y, &axis);
            if (1e-06f > (length = ComputeDistance3D(&side.x))) {
                return FALSE;
            }
        }
    }
    ScaleVec(&camera->up, &side, 1.0f / length);
    CrossVec(&camera->up, &forward, &camera->right);
    camera->forward.x = forward.x;
    camera->forward.y = forward.y;
    camera->forward.z = forward.z;
    return TRUE;
}

/**
 * @note Address: 0x8012D0D8
 * @note Size: 0xC8
 *
 * Rotates the view's camera-space clip planes into world space (offset
 * by the eye) and clears its focus.
 */
void UpdateSceneViewPlanes(SceneView *view) {
    Plane *src = view->cameraPlanes;
    Plane *dst = view->planes;
    s32 i;

    view->focusActive = 0;
    for (i = 0; i < 6; i++) {
        dst->normal.x = src->normal.x * view->camera.right.x + src->normal.y * view->camera.up.x +
                        src->normal.z * view->camera.forward.x;
        dst->normal.y = src->normal.x * view->camera.right.y + src->normal.y * view->camera.up.y +
                        src->normal.z * view->camera.forward.y;
        dst->normal.z = src->normal.x * view->camera.right.z + src->normal.y * view->camera.up.z +
                        src->normal.z * view->camera.forward.z;
        dst->d = src->d - DotVec(&dst->normal, &view->camera.eye);
        src++;
        dst++;
    }
}

/**
 * @note Address: 0x8012D1A0
 * @note Size: 0xD4
 *
 * Writes the camera's view matrix (world to camera space, columns right,
 * up and forward) into `out` and returns it.
 */
MtxPtr BuildCameraViewMtx(SceneCamera *camera, Mtx44 out) {
    out[0][0] = camera->right.x;
    out[0][1] = camera->up.x;
    out[0][2] = camera->forward.x;
    out[0][3] = 0.0f;
    out[1][0] = camera->right.y;
    out[1][1] = camera->up.y;
    out[1][2] = camera->forward.y;
    out[1][3] = 0.0f;
    out[2][0] = camera->right.z;
    out[2][1] = camera->up.z;
    out[2][2] = camera->forward.z;
    out[2][3] = 0.0f;
    out[3][0] = -DotVec(&camera->eye, &camera->right);
    out[3][1] = -DotVec(&camera->eye, &camera->up);
    out[3][2] = -DotVec(&camera->eye, &camera->forward);
    out[3][3] = 1.0f;
    return out;
}

/**
 * @note Address: 0x8012D274
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Stores 3 floats into `arg0[0]`/`arg0[1]`/`arg0[2]` - a plain Vec3
 * write. Confirmed caller is OpForwardPtrThreeFloats1
 * (game/ForwardPtrThreeFloats1.c), which forwards g_scene's
 * own +0xC field as the destination pointer, reached only through
 * g_actorEventOpcodeTable.
 */
void fn_8012D274(f32 *arg0, f32 x, f32 y, f32 z) {
    arg0[0] = x;
    arg0[1] = y;
    arg0[2] = z;
}


/**
 * @note Address: 0x8012D284
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Resets a 3x3 float block at +0xC..+0x2C to identity (1.0 on the diagonal at
 * +0xC/+0x1C/+0x2C, 0.0 elsewhere) - likely an orientation or basis-matrix
 * reset. 1.0f/0.0f are this file's own separately-pooled
 * 1.0f/0.0f constants (a different.sdata2 address than game/fn_80088680.c's
 * kPresetField3COne/kPresetField40Zero, which hold the same values but were
 * pooled by a different original translation unit).
 *
 * Found via m2c_sweep automated scan; the only fix needed was referencing the
 * real named float constants instead of m2c's bare 1.0f/0.0f literals (which
 * compile to anonymous, differently-pooled constants and mismatch the
 * relocation target).
 */
void fn_8012D284(void *arg0) {
    u8 *base = (u8 *) arg0;

    *(f32 *) (base + 0xc) = 1.0f;
    *(f32 *) (base + 0x10) = 0.0f;
    *(f32 *) (base + 0x14) = 0.0f;
    *(f32 *) (base + 0x18) = 0.0f;
    *(f32 *) (base + 0x1c) = 1.0f;
    *(f32 *) (base + 0x20) = 0.0f;
    *(f32 *) (base + 0x24) = 0.0f;
    *(f32 *) (base + 0x28) = 0.0f;
    *(f32 *) (base + 0x2c) = 1.0f;
}

/**
 * @note Address: 0x8012D2B4
 * @note Size: 0x1D8
 * @note Match: 91.77% (fuzzy)
 *
 * Confirmed caller: InitPicwickState (game/PicwickState.c), which
 * passes its own scene's `+0xC` sub-object (`player`) as `actor`
 * right after setting several of that object's own fields (+0xC..+0x2C)
 * itself - so this is very likely a per-actor fog/curve-parameter setup
 * routine that runs once at init, given the SetRenderOption(FOG_NEAR_Z/
 * FOG_FAR_Z) calls at the end (both driven straight from `actor`'s own
 * +0x168/+0x16C fields). Derives a sin/cos pair twice via SinCosPoly
 * (once from `actor+0x164` scaled by a shared constant, once from an
 * angle re-derived from the first pair and `actor+0x160`) to fan out
 * into 2 runs of "far"/"near" float quads at +0x190../+0x1D8 (probably a
 * camera/fog cone's basis vectors, exact meaning unconfirmed), zeroes a
 * 0x40-byte block at +0x270, then fills 5 more floats at +0x270/+0x284/
 * +0x298/+0x29C/+0x2A8 from `actor`'s own +0x160/+0x168/+0x16C fields
 * via TanPoly (unconfirmed helper, likely another trig/curve
 * function given the surrounding shape) and the already-landed
 * SinPoly. Real struct/field names beyond
 * "fog near/far Z" are unconfirmed.
 *
 * Confirmed via m2c + ground-truth disasm cross-check
 * (build/GKREB2/asm/auto_01_8012D284_text.s): SinPoly takes one
 * argument - m2c had over-guessed 4, picking up float registers still
 * live from earlier stores.
 *
 * ArcTanPoly's real 2nd parameter is fake (see game/ArcTanPoly.c's own
 * doc comment) - the real source here is `angle = ArcTanPoly(angle);`,
 * whose return value (still live in f1) feeds the following
 * `SinCosPoly(&sinVal, &cosVal, angle)` call directly, matching
 * retail's own register reuse exactly instead of the previous fake-
 * 2nd-argument call plus a stale pre-call `angle` reload.
 */
void SetupActorFogCurveParams(void *actor) {
/* real return type/usage unconfirmed - this call's own result is unused */
/* still auto-blob passthrough, not independently landed */


    f32 sinVal;
    f32 cosVal;
    f32 angle;
    f32 negNearZ;
    f32 k90;

    k90 = 0.0f;

    SinCosPoly(&sinVal, &cosVal, M2C_FIELD(actor, f32 *, 0x164) * 0.5f);
    M2C_FIELD(actor, f32 *, 0x190) = k90;
    M2C_FIELD(actor, f32 *, 0x194) = -cosVal;
    M2C_FIELD(actor, f32 *, 0x198) = sinVal;
    M2C_FIELD(actor, f32 *, 0x19C) = k90;
    M2C_FIELD(actor, f32 *, 0x1B0) = k90;
    M2C_FIELD(actor, f32 *, 0x1B4) = cosVal;
    M2C_FIELD(actor, f32 *, 0x1B8) = sinVal;
    M2C_FIELD(actor, f32 *, 0x1BC) = k90;

    angle = sinVal / (M2C_FIELD(actor, f32 *, 0x160) * cosVal);
    angle = ArcTanPoly(angle);

    SinCosPoly(&sinVal, &cosVal, angle);
    M2C_FIELD(actor, f32 *, 0x180) = -cosVal;
    M2C_FIELD(actor, f32 *, 0x184) = k90;
    M2C_FIELD(actor, f32 *, 0x188) = sinVal;
    M2C_FIELD(actor, f32 *, 0x18C) = k90;
    M2C_FIELD(actor, f32 *, 0x1A0) = cosVal;
    M2C_FIELD(actor, f32 *, 0x1A4) = k90;
    M2C_FIELD(actor, f32 *, 0x1A8) = sinVal;
    M2C_FIELD(actor, f32 *, 0x1AC) = k90;
    M2C_FIELD(actor, f32 *, 0x1C0) = k90;
    M2C_FIELD(actor, f32 *, 0x1C4) = k90;
    M2C_FIELD(actor, f32 *, 0x1C8) = 1.0f;

    negNearZ = -M2C_FIELD(actor, f32 *, 0x168);
    M2C_FIELD(actor, f32 *, 0x1CC) = negNearZ;
    M2C_FIELD(actor, f32 *, 0x1D0) = k90;
    M2C_FIELD(actor, f32 *, 0x1D4) = k90;
    M2C_FIELD(actor, f32 *, 0x1D8) = -1.0f;
    M2C_FIELD(actor, f32 *, 0x1DC) = M2C_FIELD(actor, f32 *, 0x16C);

    BuildPerspectiveMtx44((f32 (*)[4]) ((u8 *) actor + 0x270), M2C_FIELD(actor, f32 *, 0x164),
                          M2C_FIELD(actor, f32 *, 0x160), M2C_FIELD(actor, f32 *, 0x168),
                          M2C_FIELD(actor, f32 *, 0x16C));

    SetRenderOption(RENDER_OPTION_FOG_NEAR_Z, M2C_FIELD(actor, u32 *, 0x168));
    SetRenderOption(RENDER_OPTION_FOG_FAR_Z, M2C_FIELD(actor, u32 *, 0x16C));
}
