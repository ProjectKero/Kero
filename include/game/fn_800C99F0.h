#ifndef GAME_FN_800C99F0
#define GAME_FN_800C99F0

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/*
 * A per-node "plane/triangle-or-quad" record - real shape confirmed via
 * ground-truth disasm of fn_800C99F0's own 2 search loops (each walks an
 * array of these, stride 0x20). `vtxIndex[0..3]` index into the ctx's own
 * vertex table (fn_800C99F0's own `ctx+0x2d4`, entries 0x24 bytes apart -
 * only each entry's own leading 3 floats, a position, are read here).
 * `vtxIndex[3]` is only read by the SECOND array's search loop (disasm at
 * 0x800C9CE0-0x800C9EC0): it's computed into a 4th vertex address exactly
 * like `vtxIndex[0..2]` (same `*0x24` scale, same vertex-table base) and
 * fed into a real 4-edge point-in-quad test - the first array's records
 * are tested as triangles (TestPointInTriangle, `vtxIndex[0..2]` only),
 * the second array's as quads (TestPointInQuad, all 4). `normal`/`d` form
 * a plane equation; this is also the exact 4-float range (`+0x10..+0x1c`)
 * game/fn_800C98EC.c's own already-landed doc comment calls "a position or
 * plane record" when caching a winning fn_800C99F0 result - now confirmed
 * to really be the plane, not a position.
 */
typedef struct GroundProbePlaneRecord {
    /* +0x00 */ u8 vtxIndex[4]; /* [0..2] used by the first array's
                                  * triangle test; all 4 used by the second
                                  * array's quad test */
    /* +0x04 */ u16 kind; /* real field - confirmed via game/FindLeafGroundHeight.c's
                            * own disasm (0x800CB50C/0x800CB6FC): read as a
                            * plain u16 and copied verbatim into the caller's
                            * `FoundNodeResult.kind` on a match. Not read by
                            * fn_800C99F0 itself. */
    /* +0x06 */ u16 quadFallbackFlags; /* real field - confirmed via
                            * game/fn_800CA310.c's own disasm
                            * (0x800CA8E0): bit 0 gates whether the SECOND
                            * (quad) array's own search, after its normal
                            * 4-edge quad test against the record's own
                            * (averaged, non-planar-safe) `normal` fails,
                            * retries against 2 ad-hoc sub-triangles
                            * (v1,v2,v3 then v0,v1,v3 - same diagonal split
                            * as game/FindLeafGroundHeight.c's own
                            * GROUND_PROBE_QUAD_HEIGHT, but tried
                            * sequentially here rather than chosen by a
                            * single cross-product sign test). Only ever
                            * read by the quad array's own search (fn_800CA310,
                            * not yet independently landed), never by
                            * fn_800C99F0/FindLeafGroundHeight. Bits 1-15 unconfirmed. */
    /* +0x08 */ u8 unk08[8]; /* unconfirmed */
    /* +0x10 */ Vec normal;
    /* +0x1C */ f32 d;
} GroundProbePlaneRecord; /* stride 0x20 */

/*
 * fn_800C99F0: real signature confirmed via disasm. `ctx` is the same
 * "candidate" node game/fn_800C98EC.c's own list walk passes through
 * unchanged (its own `node`, next-linked via `+0x40` - see that file's
 * own doc comment) - here read as a container of 2 separate
 * GroundProbePlaneRecord arrays (`+0x4c`/count `+0x48`, and `+0x50`/count
 * `+0x4a`) plus the vertex table (`+0x2d4`) their `vtxIndex` fields
 * reference. `point` is a plain 3-float query position. `outDist` is
 * BOTH an input (the caller's current running-best magnitude, read once
 * up front) and an output (overwritten with the new winning record's
 * plane distance on success, left untouched on failure) - matching
 * game/fn_800C98EC.c's own call site, which pre-seeds it with its own
 * `best` local before each call.
 */
void *fn_800C99F0(void *ctx, Vec *point, f32 *outDist);

#endif
