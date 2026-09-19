#ifndef GAME_FN_80119718
#define GAME_FN_80119718

#include <dolphin/types.h>

/* Real widest signature - 2 trailing stack-passed params (`commandList`/
 * `unk46`) beyond what either existing caller in game/DebugMarkerEventUtils.c
 * passes; both of those callers already declare their own narrower local
 * externs (a real, established K&R-mismatch pattern in this project - see
 * that file's own comments) rather than use this header. */
s32 fn_80119718(s32 a0, void *pos, void *copy, s32 a3, u16 flags16, u32 taggedFlags16, u8 flags8, s32 a7, s32 a8, s32 a9, s32 a10, f32 extraFloat, f32 a11, void *commandList, u8 unk46);

#endif
