#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern void *fn_8012A4B4(void *base, s32 idx1, s32 idx2);

/**
 * @note Address: 0x800266F8
 * @note Size: 0x8C
 *
 * Entry 451 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: walks the linked list at `list[-1]`'s own
 * +0x8 field (each node's own +0x4 is the next pointer), calling
 * fn_8012A4B4(g_actorManager's own +0x4C field, `list[-2]`'s own +0x14
 * u16, node's own +0x14 u16) for each node (not independently landed -
 * a pool/link-table helper); if the node's own +0x10 bit 0x4 is set, ORs
 * 0x20 into the returned pointer's own +0xC byte. After the loop, ORs
 * 0x20000240 into `list[-1]`'s own +0x10 field (real disasm uses
 * `oris`/`ori` separately - 0x20000000 and 0x240, not one 16-bit
 * constant).
 */
void OpForwardFlagsToChain(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    u8 *arg1 = (u8 *) listI[-2];
    u8 *arg2 = (u8 *) listI[-1];
    u8 *node = *(u8 **) (arg2 + 0x8);

    while (node != NULL) {
        void *ret = fn_8012A4B4(*(void **) ((u8 *) g_actorManager + 0x4C),
                                 *(u16 *) (arg1 + 0x14),
                                 *(u16 *) (node + 0x14));

        if (*(u32 *) (node + 0x10) & 4) {
            *(u8 *) ((u8 *) ret + 0xC) |= 0x20;
        }
        node = *(u8 **) (node + 0x4);
    }
    {
        u32 flags = *(u32 *) (arg2 + 0x10);
        flags |= 0x20000000;
        flags |= 0x240;
        *(u32 *) (arg2 + 0x10) = flags;
    }
}
