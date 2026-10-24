#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <string.h>

#include "game/SceneCamera.h"
#include "game/PlaneOutcode.h"
#include "game/Vec3Math.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/TrigPoly.h"
#include "game/RenderPipelineState.h"
#include "game/RenderPipeline.h"
#include "game/PSMathAsm.h" // IWYU pragma: keep

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

static void BuildPerspectiveMtx44(Mtx44 m, f32 fovY, f32 aspect, f32 n, f32 f);

/**
 * @note Address: 0x8012D4A0
 * @note Size: 0x58
 * @note Match: 100%
 *
 * Sets `view`'s viewport size, its scaled size, its aspect ratio
 * (height / width) and its vertical field of view `fovY`.
 */
void SetSceneViewViewport(f32 fovY, SceneView *view, s32 width, s32 height, s32 scaledWidth, s32 scaledHeight) {
    view->fovY = fovY;
    view->aspect = height / (f32) width;
    view->viewportWidth = width;
    view->viewportHeight = height;
    view->scaledWidth = scaledWidth;
    view->scaledHeight = scaledHeight;
}

/**
 * @note Address: 0x8012D48C
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Sets `view`'s near/far clip distances and its depth range.
 */
void SetSceneViewDepthRange(f32 nearZ, f32 farZ, SceneView *view, u32 zMin, u32 zMax) {
    view->nearZ = nearZ;
    view->farZ = farZ;
    view->zMin = zMin;
    view->zMax = zMax;
}

/**
 * @note Address: 0x8012D2B4
 * @note Size: 0x1D8
 * @note Match: 100%
 *
 * Rebuilds `view`'s projection: the six camera-space frustum planes (the
 * top/bottom pair from half of fovY, the left/right pair from the matching
 * horizontal half-angle, then near and far), the perspective matrix, and
 * the fog range, which is the view's near/far distances.
 *
 * Retail saves f31 and never uses it: BuildPerspectiveMtx44 (inlined here)
 * computes a sine whose only use is a dead assignment, which survives the
 * tree optimizer only with dead-store elimination off. See UpdateModelActor
 * in ActorTrails.c for the mechanism.
 */
#pragma opt_dead_assignments off /* see the comment above */
void UpdateSceneViewProjection(SceneView *view) {
    f32 s;
    f32 c;
    f32 zero;

    SinCosPoly(&s, &c, view->fovY / 2.0f);
    zero = 0.0f;
    view->cameraPlanes[1].normal.x = zero;
    view->cameraPlanes[1].normal.y = -c;
    view->cameraPlanes[1].normal.z = s;
    view->cameraPlanes[1].d = zero;
    view->cameraPlanes[3].normal.x = zero;
    view->cameraPlanes[3].normal.y = c;
    view->cameraPlanes[3].normal.z = s;
    view->cameraPlanes[3].d = zero;

    SinCosPoly(&s, &c, ArcTanPoly(s / (view->aspect * c)));
    view->cameraPlanes[0].normal.x = -c;
    view->cameraPlanes[0].normal.y = zero;
    view->cameraPlanes[0].normal.z = s;
    view->cameraPlanes[0].d = zero;
    view->cameraPlanes[2].normal.x = c;
    view->cameraPlanes[2].normal.y = zero;
    view->cameraPlanes[2].normal.z = s;
    view->cameraPlanes[2].d = zero;
    view->cameraPlanes[4].normal.x = zero;
    view->cameraPlanes[4].normal.y = zero;
    view->cameraPlanes[4].normal.z = 1.0f;
    view->cameraPlanes[4].d = -view->nearZ;
    view->cameraPlanes[5].normal.x = zero;
    view->cameraPlanes[5].normal.y = zero;
    view->cameraPlanes[5].normal.z = -1.0f;
    view->cameraPlanes[5].d = view->farZ;

    BuildPerspectiveMtx44(view->projMtx, view->fovY, view->aspect, view->nearZ, view->farZ);

    SetRenderOption(RENDER_OPTION_FOG_NEAR_Z, *(u32 *) &view->nearZ);
    SetRenderOption(RENDER_OPTION_FOG_FAR_Z, *(u32 *) &view->farZ);
}
#pragma opt_dead_assignments reset

/**
 * @note Address: 0x8012D284
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Resets a 3x3 float block at +0xC..+0x2C to identity (1.0 on the diagonal at
 * +0xC/+0x1C/+0x2C, 0.0 elsewhere) - likely an orientation or basis-matrix
 * reset. 1.0f/0.0f are this file's own separately-pooled 1.0f/0.0f
 * constants (the particle effect presets in game/ParticleEffectPresets.c pool
 * their own copies at another .sdata2 address).
 *
 * Uses the named float constants; bare 1.0f/0.0f literals compile to
 * anonymous pool constants that mismatch the relocation target.
 */
void ResetSceneViewCameraAxes(SceneView *view) {
    view->camera.right.x = 1.0f;
    view->camera.right.y = 0.0f;
    view->camera.right.z = 0.0f;
    view->camera.up.x = 0.0f;
    view->camera.up.y = 1.0f;
    view->camera.up.z = 0.0f;
    view->camera.forward.x = 0.0f;
    view->camera.forward.y = 0.0f;
    view->camera.forward.z = 1.0f;
}

/**
 * @note Address: 0x8012D274
 * @note Size: 0x18
 * @note Match: 100%
 *
 * Stores 3 floats into `out[0]`/`out[1]`/`out[2]` - a plain Vec3
 * write. Confirmed caller is OpSetVecXYZ
 * (ForwardPtrThreeFloats1), which forwards g_scene's
 * own +0xC field as the destination pointer, reached only through
 * g_keroNatives.
 */
void SetVecXYZ(f32 *out, f32 x, f32 y, f32 z) {
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

/**
 * @note Address: 0x8012D1A0
 * @note Size: 0xD4
 * @note Match: 100%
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
 * @note Address: 0x8012D0D8
 * @note Size: 0xC8
 * @note Match: 100%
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
 * @note Address: 0x8012CEC0
 * @note Size: 0x218
 * @note Match: 100%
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

    if (ComputeNormalizedDelta(&forward, eye, target) < 1e-06f) {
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
 * @note Address: 0x8012CE6C
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Computes a point-vs-N-planes "outcode" bitmask: bit `i` (1<<i) is
 * set when `point` is on the reject side (`dot < 0.0f`) of `planes[i]`
 * (`nx*x + ny*y + nz*z + d`, the plane's own `d` folded in via
 * `point`'s implicit homogeneous w=1.0). Real Gekko paired-single dot
 * product, hand-transcribed as an asm island: `point` is loaded as one
 * {x,y} pair plus a single-element {z,1.0} pair, and `planes[i]` as
 * {nx,ny} + {nz,d} pairs, with the implicit 1.0 multiplying against
 * `d` to fold the plane's constant term into the dot product.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 */
s32 ComputePointPlaneOutcode(f32 *point, s32 planeCount, Plane *planes) {
    s32 bit;
    s32 mask = 1 << planeCount;
    s32 outcode = 0;
    Plane *pl = planes;
    register f32 ps_1, ps_2;
    register f32 *pp = point;
    /* FIXME: asm with no C equivalent for non-MWCC builds. */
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
            /* FIXME: asm with no C equivalent for non-MWCC builds. */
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

/* The perspective counterpart of BuildOrthoMtx44, for a vertical field
 * of view `fovY` (radians). */
static void BuildPerspectiveMtx44(Mtx44 m, f32 fovY, f32 aspect, f32 n, f32 f) {
    f32 sinHalfFov;
    f32 cot;
    f32 depthScale;

    sinHalfFov = SinPoly(fovY / 2.0f);
    memset(m, 0, sizeof(Mtx44));
    cot = 1.0f / TanPoly(fovY / 2.0f);
    sinHalfFov = sinHalfFov * cot; /* dead on purpose, see UpdateSceneViewProjection */
    depthScale = n / (n - f);
    m[0][0] = aspect * cot;
    m[1][1] = cot;
    m[2][2] = depthScale;
    m[2][3] = depthScale * f;
    m[3][2] = -1.0f;
}

/**
 * @note Address: 0x8012CD60
 * @note Size: 0x10C
 * @note Match: 99.10% (fuzzy) 6 (objcmp) 6 (rawdiff)
 *
 * The game's own orthographic projection builder (not SDK code: it
 * shares a constant pool with its neighbours, and it clears the matrix
 * with memset first). The z row uses 1 / (n - f) where the SDK negates
 * 1 / (f - n).
 *
 * NonMatching: only the order of the prologue's parameter copies differs
 * (retail saves n and f before t, b, l and r; same registers). Computing
 * invDepth first (or before the memset), declaring it last, or storing the
 * z row first all make it worse. The copies are emitted in parameter order
 * (CodeGen_EnumerateArgumentRegisters) and tie in the first scheduling pass,
 * and our copy block is not rescheduled after allocation; retail's order is
 * what that block would give scheduled after its saves (f31/f30 first).
 * Locals copying n and f, qualifiers and types on the parameters change
 * nothing.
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
