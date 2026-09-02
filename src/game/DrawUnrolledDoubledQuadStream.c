#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B935C
 * @note Size: 0x144
 *
 * true 100% - not manually unrolled at the source level despite the
 * "Unrolled" name (see game/DrawUnrolledDescendingTriStream.c for the
 * base mechanism): a plain per-record `for` loop, where MWCC's own
 * -O4 auto-unroller doubles the body into the ctr-counted main+
 * remainder loop pair retail has. This record's natural 8-write body
 * is small enough that MWCC's auto-unroller picks a factor of 8
 * instead of 2 unless perturbed: hoisting the last field's address
 * into `tmp` between the two writes of the second-to-last field
 * (found via decomp-permuter) changes the unroller's internal cost
 * count enough to flip its choice to the correct factor of 2 - same
 * mechanism as the GXBegin `& 0xFFFC` mask discovery in
 * game/DrawTripledQuadStream.c, an otherwise-inert perturbation that
 * happens to retarget an internal heuristic. The GXBegin prologue gap
 * other siblings in this cluster had is fixed too by dropping the
 * redundant `& 0xFFFC` mask on `count * 4`. Same 4-field/8-byte record
 * as MaybeDrawQuadrupledQuadStream, each field written 2 times. Real
 * purpose and struct/field names unconfirmed.
 */
void *MaybeDrawUnrolledDoubledQuadStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    u8 *tmp;
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, (u16) (count * 4));
    for (i = 0; i < count; i++) {
        GXWGFifo.u16 = *(u16 *) (data + 0);
        GXWGFifo.u16 = *(u16 *) (data + 0);
        GXWGFifo.u16 = *(u16 *) (data + 2);
        GXWGFifo.u16 = *(u16 *) (data + 2);
        GXWGFifo.u16 = *(u16 *) (data + 4);
        tmp = data + 6;
        GXWGFifo.u16 = *(u16 *) (data + 4);
        GXWGFifo.u16 = *(u16 *) tmp;
        GXWGFifo.u16 = *(u16 *) (data + 6);
        data += 8;
    }
    return data;
}
