#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/FadeSequenceExtraData.h"
#include "game/PoolNodeList.h"
#include "game/Scene.h"
#include "game/fn_800527D4.h"

extern const f32 lbl_8029D960; /* 0.0f */
extern const f32 lbl_8029D978;
extern const f32 lbl_8029D97C;
extern const f32 lbl_8029D980;
extern const f32 lbl_8029D984;
extern const f32 lbl_8029D988;

/**
 * @note Address: 0x800527D4
 * @note Size: 0x210
 * @note Match: 100% (fuzzy)
 *
 * Steps the sequence in `sub` (actor's extraData, kind 1) by `dt`. States 0
 * and 1 ease the actor's scale toward lbl_8029D980 (state 0) or
 * lbl_8029D988 (state 1) and swap to each other when the phase reaches
 * lbl_8029D984; when the timer runs out they go to state 2 instead. State 2
 * counts the phase down, writing it into every entry's fade, and releases
 * the actor when it reaches 0.
 */
void fn_800527D4(void *a, Actor *actor, FadeSequenceExtraData *sub, f32 dt) {
    s32 i;
    f32 scale;
    f32 current;
    f32 step;
    FadeSequenceEntry *entry;
    s32 n;

    sub->timer = sub->timer - dt;
    switch (sub->state) {
    case 0:
        sub->timer = sub->timer - dt;
        if (sub->timer <= lbl_8029D960) {
            sub->state = 2;
            sub->phase = lbl_8029D978;
            return;
        }
        current = actor->scale.x;
        step = lbl_8029D97C * (lbl_8029D980 - current);
        scale = step * dt + current;
        actor->scale.z = scale;
        actor->scale.y = scale;
        actor->scale.x = scale;
        sub->phase = sub->phase + dt;
        if (sub->phase >= lbl_8029D984) {
            sub->state = 1;
            sub->phase = lbl_8029D960;
        }
        break;
    case 1:
        sub->timer = sub->timer - dt;
        if (sub->timer <= lbl_8029D960) {
            sub->state = 2;
            sub->phase = lbl_8029D978;
            return;
        }
        current = actor->scale.x;
        step = lbl_8029D97C * (lbl_8029D988 - current);
        scale = step * dt + current;
        actor->scale.z = scale;
        actor->scale.y = scale;
        actor->scale.x = scale;
        sub->phase = sub->phase + dt;
        if (sub->phase >= lbl_8029D984) {
            sub->state = 0;
            sub->phase = lbl_8029D960;
        }
        break;
    case 2:
        sub->phase = sub->phase - dt;
        if (sub->phase > lbl_8029D960) {
            entry = sub->entries;
            n = sub->count;
            for (i = 0; i < n; i++, entry++) {
                entry->fade = sub->phase;
            }
        } else {
            ReleasePoolNode(g_scene->actorPool, actor);
        }
        break;
    }
}
