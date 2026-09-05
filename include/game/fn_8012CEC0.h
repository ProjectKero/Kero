#ifndef _GAME_FN_8012CEC0
#define _GAME_FN_8012CEC0

#include <dolphin/types.h>

/* Real signature is genuinely pointer-based for its 3rd/4th args - 2
 * independent real call sites (game/ActorEventHandlerCluster_80028138.c,
 * game/OpSpawnActorFromDirectionVector.c) both pass real pointers there
 * (`(u8*)actor+0x304`/`vec`, `lbl_80166450+0xC`), not by-value structs.
 * game/MaybeResetActorManager.c/game/InitActorManager.c's own call site
 * passes 2 real Vec globals (lbl_8014C9D0/lbl_8014C9DC) BY VALUE instead
 * (confirmed via disasm: retail copies them onto the call's own stack
 * argument area) - a genuine per-call-site ABI divergence, not
 * reconcilable into one shared prototype, so those 2 files keep their own
 * local `Vec c, Vec d` extern rather than this one. */
void fn_8012CEC0(void *a, void *b, void *c, void *d);

#endif
