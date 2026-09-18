#include <dolphin/types.h>

/**
 * @note Address: 0x80037138
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Walks a linked list starting at `actor->0x74`, whose "next" pointer
 * for each node lives at `node->0x74`, terminated by a NULL at
 * `node->0x1C`, and returns the number of links walked. True 100% -
 * needed an explicit `goto`-based loop-rotation shape (address
 * computation and the pointer load kept in genuinely separate blocks
 * that merge at one shared label) to stop MWCC from fusing the
 * "+0x1C then dereference" into a single indexed load; a plain
 * while/for loop always collapses it to one instruction per site,
 * 2 sites short of retail's 2-instruction-per-site shape. Real
 * struct/field names unconfirmed.
 */
s32 fn_80037138(void *actor) {
    void *cur = *(void **) ((u8 *) actor + 0x74);
    s32 count = 0;
    u8 *ptr = (u8 *) cur + 0x1C;
    void *node;

    goto check;

    for (;;) {
        cur = *(void **) ((u8 *) node + 0x74);
        count++;
        ptr = (u8 *) cur + 0x1C;

    check:
        node = *(void **) ptr;
        if (node == NULL) {
            break;
        }
    }

    return count;
}
