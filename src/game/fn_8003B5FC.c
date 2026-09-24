#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/fn_8003B5FC.h"


/* 8-byte-stride table at g_actorManager->unk4c; reading `+8` off a
 * given index actually lands on the NEXT slot's own first field - same
 * struct-array-subscript trick as GetArrayElementField0xC.c, avoiding
 * the indexed_load_store_plateau codegen. */
typedef struct {
    s32 field0;
    u8 pad[4];
} TableEntry8;

/**
 * @note Address: 0x8003B5FC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Looks up `g_actorManager->unk4c`'s table by `record->0x14` (a u16
 * index) and returns the looked-up entry's own +0xE u16 field
 * multiplied by 0x1608. Real struct/field names and the meaning of
 * the 0x1608 scale factor are unconfirmed.
 */
s32 fn_8003B5FC(void *record) {
    TableEntry8 *table = (TableEntry8 *) g_actorManager->shapeTable;
    u16 idx = *(u16 *) ((u8 *) record + 0x14);
    u8 *entry = (u8 *) (void *) (s32) table[idx + 1].field0;

    return *(u16 *) (entry + 0xE) * 0x1608;
}
