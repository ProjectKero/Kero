#include <dolphin/types.h>
#include "game/GetActorManagerTextureId.h"
#include "game/ActorManager.h"


/* Same 8-byte-stride table at g_actorManager+0x4c documented in
 * game/ActorEventHandlerCluster_80028B24.c's own TableEntry8 comment -
 * `table[a+1].field0` is a real pointer (stored as a plain s32, matching
 * this project's established "opaque s32 handle" convention for this
 * table), and `entry+0x2e` is already confirmed elsewhere (e.g.
 * game/MaybeDrawPicwickFrogsTab.c: `BindTextTexture(*(u16*)(entry+0x2E))`)
 * to be that entry's own texture-id field. */
typedef struct {
    s32 field0;
    u8 pad[4];
} TableEntry8;

/**
 * @note Address: 0x8005A3B0
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap. Looks up
 * table entry `a+1`'s own texture id (see this file's own top comment
 * for the shared table/field identification, already established by
 * several other landed consumers of the exact same table).
 */
s32 GetActorManagerTextureId(s32 a) {
    TableEntry8 *table = (TableEntry8 *) g_actorManager->shapeTable;
    u8 *entry = (u8 *) (void *) (s32) table[a + 1].field0;

    return *(u16 *) (entry + 0x2e);
}
