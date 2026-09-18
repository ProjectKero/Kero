#include <dolphin/types.h>

extern u8 lbl_8028CDC0[0x5E0]; /* 0xBC-stride "channel" record array, shared with dsp/BuildDspCommandBuffer.c/game/UnlinkTaskFromChannelList.c */

/* fn_80118284 is still unclaimed (game/sweep/sweep_8010A6E8.c's own
 * extern-sweep comment already confirms its real args are
 * (void *record, void *param) and its real return type is s32/BOOL,
 * not f32) - declared here matching that confirmed shape even though
 * this wrapper's own real callers never read the return value. */
extern s32 fn_80118284(void *record, void *param);

/**
 * @note Address: 0x8011DE88
 * @note Size: 0x34
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap. A thin
 * wrapper forwarding to fn_80118284, resolving `channelIdx` into its
 * own record address in the shared 0xBC-stride lbl_8028CDC0 "channel"
 * array first. Real args/callers already confirmed via
 * game/sweep/sweep_8010A6E8.c's own Thunk_8010A6E8 (a transparent
 * forward to this function) and dsp/fn_8011A770.c's own call sites.
 */
void fn_8011DE88(u8 channelIdx, void *param) {
    fn_80118284(lbl_8028CDC0 + channelIdx * 0xBC, param);
}
