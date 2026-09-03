#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;

/* 8-byte-stride table at g_actorManager->unk4c; reading `+8` off a
 * given index actually lands on the NEXT slot's own first field - same
 * struct-array-subscript trick as GetArrayElementField0xC.c, avoiding
 * the indexed_load_store_plateau codegen. */
typedef struct {
    s32 field0;
    u8 pad[4];
} TableEntry8;

/**
 * @note Address: 0x80028E9C
 * @note Size: 0x44
 *
 * Entry 50 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `inner = ((void*)list[-3])->
 * unk74`. Looks up `g_actorManager->unk4c`'s table by `list[-2]->unk14`
 * and `list[-1]->unk14` (both u16 indices) and stores each looked-up
 * entry's field into `inner->unk10`/`inner->unk14`. True 100%.
 */
void fn_80028E9C(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    TableEntry8 *table = *(TableEntry8 **) ((u8 *) g_actorManager + 0x4c);
    u16 idx1 = *(u16 *) ((u8 *) (void *) args[-2] + 0x14);
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) args[-3] + 0x74);

    *(s32 *) (inner + 0x10) = table[idx1 + 1].field0;

    {
        u16 idx2 = *(u16 *) ((u8 *) (void *) args[-1] + 0x14);

        *(s32 *) (inner + 0x14) = table[idx2 + 1].field0;
    }
}
