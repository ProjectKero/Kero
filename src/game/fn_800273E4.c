#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *fn_8012C390(void *a, s32 index, s32 flag);
extern u8 *lbl_8029C0A8;

/**
 * @note Address: 0x800273E4
 * @note Size: 0x48
 *
 * Entry 135 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same forwarding
 * shape as game/fn_80025D38.c, but the target pointer comes from
 * `lbl_8029C0A8` treated as a pointer array, at index `list[-3] + 7`
 * (equivalent to the real disasm's `list[-3]*4 + 0x1C` byte offset)
 * instead of `list[-3]` directly: if non-NULL, forwards it plus
 * `list[-2]`/`list[-1]` to fn_8012C390.
 */
void fn_800273E4(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    void **arr = (void **) lbl_8029C0A8;
    void *a = arr[listI[-3] + 7];

    if (a != NULL) {
        fn_8012C390(a, listI[-2], listI[-1]);
    }
}
