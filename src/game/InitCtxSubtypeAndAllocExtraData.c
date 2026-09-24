#include <dolphin/types.h>
#include "game/RenderSlotFlags.h"
#include "game/AllocExtraBuffer.h"
#include "game/fn_8003B5FC.h"

/* Not yet decompiled elsewhere (real address 0x80062804, size 0xA8). Called
 * only for `code` values 0x1F/0x42 right after this function's own
 * AllocExtraBuffer call succeeds - real 1-argument shape confirmed via
 * this function's own call site (r3 still holds `ctx`, untouched since
 * the preceding `bl`). Looks like a per-code post-allocation init hook. */
extern void fn_80062804(void *ctx);

/**
 * @note Address: 0x8003E6B8
 * @note Size: 0x244
 * @note Match: 98.41% (fuzzy)
 *
 * Shared "set up ctx's type/subtype fields and allocate its +0x74 extra
 * data buffer by code" dispatcher - ~31 real call sites project-wide,
 * spanning both real `Actor*` contexts (game/InitActorExtraDataDefaults.c,
 * game/MaybeInitActorCollisionShapeAndLevelExitCallback.c,
 * game/MaybeSpawnMeshParticleBurstActor.c, ...) and render-slot contexts
 * (game/ConfigureRenderSlotFromCtx.c, game/RenderSlotFlags.c,
 * game/RenderSlotMotion.c) - both families share the same +0x10/+0x16/
 * +0x17/+0x74 field layout this function touches, kept as a raw `void *`
 * to match the header both families already include.
 *
 * Unconditionally sets `ctx`'s own +0x16 byte to the constant 0xC and its
 * +0x17 byte to (u8)`code` - NOTE: this project's `include/game/Actor.h`
 * documents +0x16 as a real `Actor` `type` field "set by AllocActor" (whose
 * own switch explicitly REJECTS type 0xC/12) and +0x17 as `subtype` - this
 * function looks like the actual, separate "type 12" construction path
 * that a prior investigation (see kero_undecompiled_leads memory) never
 * found, though given the render-slot callers it may be a more generic
 * "extra-data-family tag" than a literal Actor type in every context.
 *
 * Then a plain `switch(code)` (real retail case-label ORDER confirmed via
 * each case body's own address, NOT ascending by value - reproduced
 * verbatim here) sets a local `size` for ~53 real codes; every other code
 * value (including several genuinely dead-looking gaps in 0-0xFF, and any
 * code > 0xFF) falls through with NO assignment at all - `size` stays
 * whatever the register already held, which happens to equal `code`
 * itself in this compile, same as retail (a real, faithfully-reproduced
 * accidental-uninitialized-read quirk, not something to "fix"). If
 * `size != 0`, calls `AllocExtraBuffer(ctx, size, 0)`; if that succeeds
 * AND `code` is exactly 0x1F or 0x42 (a real shared case label in
 * retail's own source, not 2 coincidentally-identical separate ones),
 * also calls the still-undecompiled `fn_80062804(ctx)`.
 *
 * NonMatching, 5/146 real instruction diffs (raw_bytes_match) - the
 * `code==0x1F||code==0x42` dispatch right before `fn_80062804` compiles
 * to a real but differently-ordered branch cascade than retail's own
 * (same 2 comparisons/1 call, different combine order) - tried several
 * boolean-expression orderings/nestings (see git history), this one
 * (`(code < 0x42 && code == 0x1F) || code == 0x42`) got closest; not
 * chased further given how small the residual already is.
 */
void InitCtxSubtypeAndAllocExtraData(void *ctx, s32 code) {
    u8 *base = (u8 *) ctx;
    u32 size;

    base[0x16] = 0xC;
    base[0x17] = (u8) code;

    switch ((u32) code) {
    case 0xFF:
        size = 0x0;
        break;
    case 0x1:
        size = fn_8003B5FC(ctx) + 0x34;
        break;
    case 0x2:
        size = 0x58;
        break;
    case 0x3:
        size = 0x44;
        break;
    case 0x4:
        size = 0xC0;
        break;
    case 0x5:
        size = 0x60;
        break;
    case 0x6:
        size = 0xAC;
        break;
    case 0x7:
        size = 0x64;
        break;
    case 0x8:
        size = 0x50;
        break;
    case 0x9:
        size = 0x30;
        break;
    case 0xA:
        size = 0x38;
        break;
    case 0xB:
        size = 0x2C;
        break;
    case 0xC:
        size = 0x5C;
        break;
    case 0xD:
        size = 0x250;
        break;
    case 0xF:
        size = 0xBC;
        break;
    case 0x11:
        size = 0x98;
        break;
    case 0x16:
        size = 0x0;
        break;
    case 0x13:
        size = 0x58;
        break;
    case 0x17:
        size = 0x0;
        break;
    case 0x12:
        size = 0x78;
        break;
    case 0x18:
        size = 0x58;
        break;
    case 0x1C:
        size = 0x118;
        break;
    case 0x1D:
        size = 0x44;
        break;
    case 0x1E:
        size = 0x58;
        break;
    case 0x1F:
    case 0x42:
        size = 0x4C;
        break;
    case 0x20:
        size = 0x7C;
        break;
    case 0x21:
        size = 0xC0;
        break;
    case 0x22:
        size = 0xE0;
        break;
    case 0x23:
        size = 0x0;
        break;
    case 0x24:
        size = 0x28;
        break;
    case 0x26:
        size = 0x60;
        break;
    case 0x29:
        size = 0x258;
        break;
    case 0x2A:
        size = 0x2C;
        break;
    case 0x28:
        size = 0x78;
        break;
    case 0x2C:
        size = 0x20;
        break;
    case 0x3D:
        size = 0x3C;
        break;
    case 0x2E:
        size = 0x60;
        break;
    case 0x2F:
        size = 0x20;
        break;
    case 0x2D:
        size = 0x4C;
        break;
    case 0x33:
        size = 0xE0;
        break;
    case 0x3F:
        size = 0x20;
        break;
    case 0x31:
        size = 0x50;
        break;
    case 0x32:
        size = 0x58;
        break;
    case 0x35:
        size = 0x28;
        break;
    case 0x36:
        size = 0x0;
        break;
    case 0x37:
        size = 0x38;
        break;
    case 0x38:
        size = 0x1D24;
        break;
    case 0x39:
        size = 0x90;
        break;
    case 0x3A:
        size = 0xB4;
        break;
    case 0x3B:
        size = 0x90;
        break;
    case 0x3C:
        size = 0x24;
        break;
    case 0x40:
        size = 0x88;
        break;
    case 0x41:
        size = 0x30;
        break;
    default:
        break;
    }

    if (size != 0) {
        if (AllocExtraBuffer(ctx, size, 0) != NULL) {
            if ((code < 0x42 && code == 0x1F) || code == 0x42) {
                fn_80062804(ctx);
            }
        }
    }
}
