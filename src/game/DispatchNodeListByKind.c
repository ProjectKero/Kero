#include <dolphin/types.h>
#include "game/DispatchNodeListByKind.h"
#include "game/fn_80051F3C.h"
#include "game/BuildAndFlushRenderSlotChildren.h"
#include "game/fn_80062174.h"
#include "game/QueueActorMarkerNode.h"
#include "game/fn_80128750.h"
#include "game/fn_80128E40.h"
#include "game/fn_80129364.h"
#include "game/fn_80129A10.h"


/**
 * @note Address: 0x800AC024
 * @note Size: 0x184
 * @note Match: 97.94%
 *
 * Walks a singly-linked list of nodes (`b`, next pointer at +0x1c),
 * dispatching each node whose +0x10 flags word doesn't have bit
 * 0x40000000 set on its own +0x16 "kind" byte via a real jump table
 * (jumptable_8024FCB8, confirmed via ground-truth disasm - 10 entries
 * for kind 3..12): kind 3 or 12 share one handler that further
 * branches on +0x17/+0x1b sub-fields to call BuildAndFlushRenderSlotChildren/fn_80062174,
 * falling back to fn_80128E40 or fn_80129A10 depending on +0x10 bit
 * 0x04000000 - any of those 3 calls that return >0 while +0x10 bit
 * 0x20000 is set triggers QueueActorMarkerNode(a->0x64, node). kind 4 calls
 * fn_80129364 (with a bool "is +0x17 == 6" 3rd arg) and applies the
 * same QueueActorMarkerNode follow-up. kind 5 calls fn_80128750; kind 10 calls
 * fn_80051F3C. kinds 6/7/8/9/11 (and anything outside 3..12) do
 * nothing for that node. `a`'s own +0xc/+0x4c/+0x64 fields are read
 * fresh on every use (not cached), matching every other raw-cast
 * struct accessor in this project. Real struct/field names are
 * unconfirmed; 2 direct `bl` callers found - 0x800AD10C is
 * `DrawChampionActorManagerFrame` (real 2-arg call, `(actorManager,
 * *(void**)(actorManager+0x3C))`, guarded by that same field's own
 * non-NULL check); 0x800ACCE8 is inside `fn_800ACA70`, still fully
 * undecompiled.
 *
 * NonMatching: MWCC always names a switch's jump table with its own
 * compiler-internal anonymous `@N` symbol rather than reusing retail's
 * real jumptable_8024FCB8 - there's no way to force that from C source
 * (same accepted, not-further-closable gap class as
 * game/RemapExtendedCharCode.c/MSL/printf_2.c). All logic/operands/
 * callees are otherwise confirmed correct via disasm cross-check.
 */
void DispatchNodeListByKind(void *a, void *b) {
    u8 *node = (u8 *) b;

    do {
        u8 kind;
        s32 flags = *(s32 *) (node + 0x10);

        if (!(flags & 0x40000000)) {
            kind = node[0x16];

            switch (kind) {
            case 3:
            case 12:
                if ((s32) kind == 12) {
                    u8 sub = node[0x17];

                    if (sub == 0x1c) {
                        BuildAndFlushRenderSlotChildren(*(s32 *) ((u8 *) a + 0xc), node, *(s32 *) ((u8 *) a + 0x4c), 0);
                    } else if (sub != 0x1f) {
                        goto block10;
                    } else {
                        u8 masked = node[0x1b] & 0x3f;

                        if (masked != 9) {
                            goto block10;
                        }
                        fn_80062174(*(s32 *) ((u8 *) a + 0xc), node, *(s32 *) ((u8 *) a + 0x4c));
                    }
                } else {
                    s32 result;

block10:
                    if (flags & 0x04000000) {
                        result = fn_80128E40(*(s32 *) ((u8 *) a + 0xc), node, *(s32 *) ((u8 *) a + 0x4c), 0);
                    } else {
                        result = fn_80129A10(*(s32 *) ((u8 *) a + 0xc), node, *(s32 *) ((u8 *) a + 0x4c), 0);
                    }
                    if (result > 0 && (*(s32 *) (node + 0x10) & 0x20000)) {
                        QueueActorMarkerNode(*(s32 *) ((u8 *) a + 0x64), node);
                    }
                }
                break;
            case 4:
                if (fn_80129364(*(s32 *) ((u8 *) a + 0xc), node, node[0x17] == 6) > 0 &&
                    (*(s32 *) (node + 0x10) & 0x20000)) {
                    QueueActorMarkerNode(*(s32 *) ((u8 *) a + 0x64), node);
                }
                break;
            case 5:
                fn_80128750(*(s32 *) ((u8 *) a + 0xc), node, 0);
                break;
            case 10:
                fn_80051F3C(*(s32 *) ((u8 *) a + 0xc), node);
                break;
            }
        }
        node = *(u8 **) (node + 0x1c);
    } while (node != NULL);
}
