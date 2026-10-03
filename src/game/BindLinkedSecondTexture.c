#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/BindLinkedSecondTexture.h"
#include "game/LinkedActorList.h"
#include "game/Message.h"

/**
 * @note Address: 0x80087910
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * A 2-case switch on `g_linkedActorList`'s own +0x2 mode byte (`u8`, not
 * `s8`), binding a texture via BindTextTexture from either its own
 * +0x8C (mode 1) or +0x8E (mode 0) u16 field.
 */
BOOL BindLinkedSecondTexture(Actor *node, void *item) {
    switch (g_linkedActorList.mode) {
    case 1:
        BindTextTexture(g_linkedActorList.secondTex[0]);
        break;
    case 0:
        BindTextTexture(g_linkedActorList.secondTex[1]);
        break;
    }
    return 1;
}
