#include <dolphin/types.h>

/**
 * @note Address: 0x800A636C
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * One of ResetScene's own batch of per-field sub-object releasers
 * (see that file's own doc comment) - zeroes its target's own `+4` field. `a`
 * stays the project's established "opaque s32 handle" convention for this
 * whole releaser cluster (see ResetShapeTable.h/TexObjCache.h/ResetActorEventRecords.h, real
 * sibling declarations using the same `s32 a` shape - the cluster's other
 * sibling, game/ResetRenderSlotLookupTable.c, takes a real `void *` instead
 * since its own body needs it as a base pointer for indexed array access, not
 * just a passthrough) rather than `void *`, since the real pointee struct's
 * type is unconfirmed.
 */
void ZeroSubObjectField4(s32 a) {
    *(s32 *) (a + 4) = 0;
}
