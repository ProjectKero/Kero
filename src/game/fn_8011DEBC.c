#include <dolphin/types.h>

extern u8 lbl_8028CDC0[0x5E0]; /* 0xBC-stride "channel" record array, shared with dsp/BuildDspCommandBuffer.c/game/UnlinkTaskFromChannelList.c */

/* fn_8011832C is still unclaimed (game/sweep/sweep_8010A6E8.c's own
 * extern-sweep comment already confirms its real args are
 * (void *record, void *param) and its real return type is s32/BOOL,
 * not f32) - declared here matching that confirmed shape even though
 * this wrapper's own real callers never read the return value. */
extern s32 fn_8011832C(void *record, void *param, s32 arg2);

/**
 * @note Address: 0x8011DEBC
 * @note Size: 0x34
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap. A thin
 * wrapper forwarding to fn_8011832C, resolving `channelIdx` into its
 * own record address in the shared 0xBC-stride lbl_8028CDC0 "channel"
 * array first. `arg2` is passed through unread (matching
 * dsp/fn_8011A770.c's own Thunk_8010A708 extern, which already
 * confirms this real 3-arg shape). Real args/callers already
 * confirmed via game/sweep/sweep_8010A6E8.c's own Thunk_8010A708 (a
 * transparent forward to this function) and dsp/fn_8011A770.c's own
 * call sites. `arg2` itself is dead - retail recomputes the record's
 * own byte offset (`channelIdx * 0xBC`) and passes THAT as the real
 * 3rd argument instead, discarding the caller's incoming value.
 */
void fn_8011DEBC(u8 channelIdx, void *param, s32 arg2) {
    s32 offset = channelIdx * 0xBC;
    fn_8011832C(lbl_8028CDC0 + offset, param, offset);
}
