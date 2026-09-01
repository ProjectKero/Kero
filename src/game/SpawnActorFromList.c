#include <dolphin/types.h>

extern s32 fn_800A62EC(s32 a, s32 b, void *c);
extern void *lbl_8029C074;

/**
 * @note Address: 0x80028FBC
 * @note Size: 0x50
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_80028E9C_text.s).
 * Same list-node-back-link convention as MaybeQueueActorSpawnA/B
 * (game/ActorSpawnQueue*.c): `list-8` is the owning node, `node+0x74` is
 * its render-slot sub-struct. Spawns via fn_800A62EC(lbl_8029C074+0x58,
 * list's own field -4, node), stores the result at slot+0, then sets bit
 * 0x4000 (and clears bit 0x200) on a u16 at slot+6. `owner` (r3) is a real
 * argument at the call site but is never read here - confirmed via disasm,
 * `list` (the useful argument) arrives in r4, not r3, exactly like
 * MaybeQueueActorSpawnA/B's own (owner, list) signature.
 */
void MaybeSpawnActorFromList(void *owner, void *list) {
    u8 *node = *(u8 **) ((u8 *) list - 8);
    u8 *slot = *(u8 **) (node + 0x74);

    *(s32 *) slot = fn_800A62EC(*(s32 *) ((u8 *) lbl_8029C074 + 0x58), *(s32 *) ((u8 *) list - 4), node);
    *(u16 *) (slot + 6) = (*(u16 *) (slot + 6) & ~0x0200) | 0x4000;
}
