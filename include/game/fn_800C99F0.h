#ifndef GAME_FN_800C99F0
#define GAME_FN_800C99F0

#include <dolphin/types.h>
#include "dolphin/vec.h"

/*
 * A per-node "plane/triangle" record - real shape confirmed via
 * ground-truth disasm of fn_800C99F0's own 2 search loops (each walks an
 * array of these, stride 0x20). `vtxIndex[0..2]` index into the ctx's own
 * vertex table (fn_800C99F0's own `ctx+0x2d4`, entries 0x24 bytes apart -
 * only each entry's own leading 3 floats, a position, are read here).
 * `normal`/`d` form a plane equation; this is also the exact 4-float
 * range (`+0x10..+0x1c`) game/fn_800C98EC.c's own already-landed doc
 * comment calls "a position or plane record" when caching a winning
 * fn_800C99F0 result - now confirmed to really be the plane, not a
 * position.
 */
typedef struct GroundProbePlaneRecord {
    /* +0x00 */ u8 vtxIndex[3];
    /* +0x03 */ u8 unk03; /* unconfirmed - possible vtxIndex[3]: fn_800C99F0.c's
                            * own doc comment has disasm evidence (not yet a
                            * written C reproduction) that the SECOND array's
                            * point-test reads this byte as a 4th vertex index
                            * and tests 4 edges (quad), vs the first array's
                            * confirmed 3-edge (triangle) test */
    /* +0x04 */ u8 unk04[0xC]; /* unconfirmed */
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
