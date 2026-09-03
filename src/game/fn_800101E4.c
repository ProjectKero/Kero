#include <dolphin/types.h>

extern void GameHeapFree(void *ptr);

/**
 * @note Address: 0x800101E4
 * @note Size: 0x54
 *
 * Frees `obj`'s own `+0x5E4` and `+0x5E8` pointer fields (each only if
 * non-NULL) via GameHeapFree, then clears both to NULL. Real struct name
 * beyond the confirmed offsets is unconfirmed. True 100%.
 */
void fn_800101E4(void *obj) {
    u8 *o = (u8 *) obj;

    if (*(void **) (o + 0x5E4) != NULL) {
        GameHeapFree(*(void **) (o + 0x5E4));
    }
    if (*(void **) (o + 0x5E8) != NULL) {
        GameHeapFree(*(void **) (o + 0x5E8));
    }

    *(void **) (o + 0x5E4) = NULL;
    *(void **) (o + 0x5E8) = NULL;
}
