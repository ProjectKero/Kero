#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/BindLinkedFirstTexture.h"
#include "game/LinkedActorList.h"
#include "game/Message.h"

/**
 * @note Address: 0x80087968
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * A 2-case switch on `g_linkedActorList`'s own +0x2 mode byte (`u8`, not
 * `s8`), binding a texture via BindTextTexture from either its own
 * +0x88 (mode 1) or +0x8A (mode 0) u16 field.
 */
BOOL BindLinkedFirstTexture(Actor *node, void *item) {
    switch (g_linkedActorList.mode) {
    case 1:
        BindTextTexture(g_linkedActorList.firstTex[0]);
        break;
    case 0:
        BindTextTexture(g_linkedActorList.firstTex[1]);
        break;
    }
    return 1;
}
