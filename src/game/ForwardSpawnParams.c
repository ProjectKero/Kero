#include <dolphin/types.h>

extern void fn_800353D8(s32 id, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g);

/**
 * @note Address: 0x8002BE4C
 * @note Size: 0x40
 *
 * Confirmed via ground-truth disasm (matches m2c's translation, with
 * one fix: `ctx` is really the 2nd parameter - retail reads r4, not
 * r3, for every field access, confirming a genuine dead first
 * argument, the same K&R shape seen elsewhere in this project e.g.
 * MaybeForwardActorPoolValue). Forwards 8 fields located immediately
 * BEFORE `ctx` (an s32 at -0x20 followed by 7 floats spanning
 * -0x1C..-4, i.e. the 0x20 bytes right before this pointer) to
 * fn_800353D8 (still auto-blob passthrough, not independently landed).
 * No direct `bl` callers found - likely referenced only through a
 * function-pointer table, same pattern as MaybeForwardActorPoolValue.
 * Real struct/field names unconfirmed - shape (id + 7 floats)
 * suggests a spawn/transform parameter block.
 */
void MaybeForwardSpawnParams(s32 unused, void *ctx) {
    fn_800353D8(*(s32 *) ((u8 *) ctx - 0x20),
                *(f32 *) ((u8 *) ctx - 0x1C),
                *(f32 *) ((u8 *) ctx - 0x18),
                *(f32 *) ((u8 *) ctx - 0x14),
                *(f32 *) ((u8 *) ctx - 0x10),
                *(f32 *) ((u8 *) ctx - 0xC),
                *(f32 *) ((u8 *) ctx - 8),
                *(f32 *) ((u8 *) ctx - 4));
}
