#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/RenderSlotFlags.h"
#include "game/AllocExtraBuffer.h"
#include "game/MeshBurstGroupsSize.h"
#include "game/InitActorExtraDataForCode1F.h"

/**
 * @note Address: 0x8003E6B8
 * @note Size: 0x244
 * @note Match: 100% (fuzzy)
 *
 * Shared "set up ctx's type/subtype fields and allocate its +0x74 extra
 * data buffer by code" dispatcher - ~31 real call sites project-wide,
 * spanning both real `Actor*` contexts (game/InitActorCode1E.c,
 * game/InitActorCollisionShapeAndLevelExitCallback.c,
 * game/SpawnMeshParticleBurstActor.c, ...) and render-slot contexts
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
 * `size != 0`, calls `AllocExtraBuffer(ctx, size, 0)`; if that succeeds,
 * a SECOND `switch(code)` with just `case ACTOR_CODE_1F: case ACTOR_CODE_42:` also calls
 * `InitActorExtraDataForCode1F(ctx)`.
 */
void InitCtxSubtypeAndAllocExtraData(Actor *ctx, s32 code) {
    u8 *base = (u8 *) ctx;
    u32 size;

    ctx->treeState = 0xC;
    ctx->subtype = (u8) code;

    switch ((u32) code) {
    case ACTOR_CODE_FF:
        size = 0x0;
        break;
    case ACTOR_CODE_01:
        size = MeshBurstGroupsSize(ctx) + 0x34;
        break;
    case ACTOR_CODE_SPIDERWEB_TRAMPOLINE:
        size = 0x58;
        break;
    case ACTOR_CODE_03:
        size = 0x44;
        break;
    case ACTOR_CODE_04:
        size = 0xC0;
        break;
    case ACTOR_CODE_AIM_CURVE:
        size = 0x60;
        break;
    case ACTOR_CODE_06:
        size = 0xAC;
        break;
    case ACTOR_CODE_07:
        size = 0x64;
        break;
    case ACTOR_CODE_08:
        size = 0x50;
        break;
    case ACTOR_CODE_09:
        size = 0x30;
        break;
    case ACTOR_CODE_0A:
        size = 0x38;
        break;
    case ACTOR_CODE_0B:
        size = 0x2C;
        break;
    case ACTOR_CODE_0C:
        size = 0x5C;
        break;
    case ACTOR_CODE_0D:
        size = 0x250;
        break;
    case ACTOR_CODE_0F:
        size = 0xBC;
        break;
    case ACTOR_CODE_11:
        size = 0x98;
        break;
    case ACTOR_CODE_16:
        size = 0x0;
        break;
    case ACTOR_CODE_13:
        size = 0x58;
        break;
    case ACTOR_CODE_17:
        size = 0x0;
        break;
    case ACTOR_CODE_LILY_PAD:
        size = 0x78;
        break;
    case ACTOR_CODE_18:
        size = 0x58;
        break;
    case ACTOR_CODE_BLIZZARD_MONSTER:
        size = 0x118;
        break;
    case ACTOR_CODE_1D:
        size = 0x44;
        break;
    case ACTOR_CODE_1E:
        size = 0x58;
        break;
    case ACTOR_CODE_1F:
    case ACTOR_CODE_42:
        size = 0x4C;
        break;
    case ACTOR_CODE_20:
        size = 0x7C;
        break;
    case ACTOR_CODE_21:
        size = 0xC0;
        break;
    case ACTOR_CODE_22:
        size = 0xE0;
        break;
    case ACTOR_CODE_23:
        size = 0x0;
        break;
    case ACTOR_CODE_24:
        size = 0x28;
        break;
    case ACTOR_CODE_26:
        size = 0x60;
        break;
    case ACTOR_CODE_29:
        size = 0x258;
        break;
    case ACTOR_CODE_2A:
        size = 0x2C;
        break;
    case ACTOR_CODE_28:
        size = 0x78;
        break;
    case ACTOR_CODE_2C:
        size = 0x20;
        break;
    case ACTOR_CODE_3D:
        size = 0x3C;
        break;
    case ACTOR_CODE_2E:
        size = 0x60;
        break;
    case ACTOR_CODE_2F:
        size = 0x20;
        break;
    case ACTOR_CODE_2D:
        size = 0x4C;
        break;
    case ACTOR_CODE_33:
        size = 0xE0;
        break;
    case ACTOR_CODE_3F:
        size = 0x20;
        break;
    case ACTOR_CODE_31:
        size = 0x50;
        break;
    case ACTOR_CODE_32:
        size = 0x58;
        break;
    case ACTOR_CODE_35:
        size = 0x28;
        break;
    case ACTOR_CODE_36:
        size = 0x0;
        break;
    case ACTOR_CODE_37:
        size = 0x38;
        break;
    case ACTOR_CODE_38:
        size = 0x1D24;
        break;
    case ACTOR_CODE_39:
        size = 0x90;
        break;
    case ACTOR_CODE_3A:
        size = 0xB4;
        break;
    case ACTOR_CODE_3B:
        size = 0x90;
        break;
    case ACTOR_CODE_3C:
        size = 0x24;
        break;
    case ACTOR_CODE_40:
        size = 0x88;
        break;
    case ACTOR_CODE_41:
        size = 0x30;
        break;
    default:
        break;
    }

    if (size != 0) {
        if (AllocExtraBuffer(ctx, size, 0) != NULL) {
            switch (code) {
            case ACTOR_CODE_1F:
            case ACTOR_CODE_42:
                InitActorExtraDataForCode1F((Actor *) ctx);
                break;
            }
        }
    }
}
