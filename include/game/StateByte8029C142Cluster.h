#ifndef _GAME_STATEBYTE8029C142CLUSTER
#define _GAME_STATEBYTE8029C142CLUSTER

#include <dolphin/types.h>

extern u8 lbl_8029C142;
extern f32 lbl_8029C14C; /* the power meter value the stop press froze */

s32 fn_80094BD0(void);

/* arg0 is s32-wide here, not s8: the real body (game/
 * StateByte8029C142Cluster.c) only ever STORES this into an 8-bit
 * global (`lbl_8029C142 = arg0`), which truncates identically via
 * `stb` no matter how wide the incoming parameter is declared - see
 * fn_80094BF4's own comment below for the sibling case. */
void fn_80094BD8(s32 arg0);

/* arg0 is s32-wide here, not s8: the real body (game/
 * StateByte8029C142Cluster.c) only ever STORES this into an 8-bit
 * global (`lbl_8029C148 = arg0`), which truncates identically via
 * `stb` no matter how wide the incoming parameter is declared - so
 * widening it lets the real caller (game/
 * ActorEventHandlerCluster_80029FFC.c's OpForwardActorInitValue4,
 * which forwards a raw un-narrowed argSlot word) use this header
 * directly. Verified 100% fuzzy-matched on both this function and its
 * caller after this change. */
void fn_80094BF4(s32 arg0);

#endif
