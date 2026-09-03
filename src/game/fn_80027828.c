#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);
extern void fn_8003B620(void *a, void *b, void *c, void *d);

/**
 * @note Address: 0x80027828
 * @note Size: 0x64
 *
 * Entry 86 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: forwards `list[-4]`/`list[-3]`/`list[-2]`
 * plus ResolveRelOffsetEntry(record->ownerPtr, list[-1]) + 4 to
 * fn_8003B620 (not independently landed).
 */
void fn_80027828(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    void *a = (void *) listI[-4];
    void *b = (void *) listI[-3];
    s32 resolved = ResolveRelOffsetEntry((s32) record->ownerPtr, listI[-1]);

    fn_8003B620(a, b, (void *) listI[-2], (void *) (resolved + 4));
}
