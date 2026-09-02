#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_800A62EC(s32 a, s32 b, void *c);
extern void *g_actorManager;

/**
 * @note Address: 0x80028FBC
 * @note Size: 0x50
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_80028E9C_text.s).
 * Reached through g_actorInitValueHandlers (see game/ActorEventRecord.h),
 * same "list[-2] is a node pointer" convention as MaybeQueueActorSpawnA/B
 * (game/ActorSpawnQueue.c): `node+0x74` is its render-slot/extra-data
 * sub-struct (the SAME ctx+0x74 field AllocExtraBuffer.c manages -
 * genuinely polymorphic across actor types, not modeled as one shared
 * struct here, see AllocExtraBuffer.c/RenderSlotLink.c's own comments).
 * Spawns via fn_800A62EC(g_actorManager+0x58, list[-1], node), stores the
 * result at slot+0, then sets bit 0x4000 (and clears bit 0x200) on a u16
 * at slot+6. `dest` (r3) is a real argument at the call site but is never
 * read here - confirmed via disasm, `list` (the useful argument) arrives
 * in r4, not r3, exactly like MaybeQueueActorSpawnA/B's own (dest, list)
 * signature.
 */
void MaybeSpawnActorFromList(ActorEventRecord *dest, s32 *list) {
    u8 *node = (u8 *) list[-2];
    u8 *slot = *(u8 **) (node + 0x74);

    *(s32 *) slot = fn_800A62EC(*(s32 *) ((u8 *) g_actorManager + 0x58), list[-1], node);
    *(u16 *) (slot + 6) = (*(u16 *) (slot + 6) & ~0x0200) | 0x4000;
}
