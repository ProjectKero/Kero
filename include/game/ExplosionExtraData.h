#ifndef GAME_EXPLOSIONEXTRADATA_H
#define GAME_EXPLOSIONEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <dolphin/gx.h>
#include "game/AnimBlendState.h"

struct Actor;

/* The template InitExplosion copies into the actor's extra data (0x30 bytes). */
typedef struct ExplosionTemplate {
    s32 unk0;
    f32 v[6];        /* 0x04: copied to extraData.v */
    s32 unk1C;       /* 0x1C: narrowed to extraData.unk4C */
    s32 words[4];    /* 0x20: copied to extraData.words[1], [2], [3] and [0] */
} ExplosionTemplate;

/* An explosion (code 0x33): a fireball that grows from v[0] to v[1] times
 * its scale, then fades its colour and alpha through three timed states;
 * the linked actor (LinkAlphaFollower, a smoke shell) fades with it. The
 * Meteor Crater's Super-Whack sets one off at the meteor (space2). */
typedef struct ExplosionExtraData {
    AnimBlendState anim;
    f32 unk1C;             /* 0x1C: seconds in the current state */
    f32 jitterTime;        /* 0x20: seconds, drives the texture scroll */
    u8 unk24;              /* 0x24: state */
    u8 pad25;
    u8 scrollTicks;        /* 0x26 */
    u8 unused27;           /* 0x27: write-only: TickExplosion clears it every frame and nothing
                            * in retail sets or reads it */
    f32 alpha;             /* 0x28: 0 to 1, read by PreDrawExplosion */
    struct Actor *owner;   /* 0x2C */
    u8 pad30[4];
    f32 v[6];              /* 0x34: [0] and [1] the scale before and after the first state, [2] to [4] the three states' lengths */
    s16 unk4C;             /* 0x4C */
    u8 pad4E[2];
    s32 words[4];          /* 0x50: packed colours; [1] to [3] are faded between by the states */
    Mtx44 mtx;             /* 0x60: the texture scroll matrix (channel 6), identity but for the scroll in m[2][1] */
    s32 texture;           /* 0xA0: texture id of the actor's shape */
    s32 textures[2];       /* 0xA4: the two textures `flip` picks between */
    s32 flip;              /* 0xAC: which of the two textures at 0xA4 is bound */
    Vec home;              /* 0xB0: where it was placed */
    GXColor color;         /* 0xBC: the faded colour */
    struct Actor *linked;  /* 0xC0: the actor that follows its alpha (LinkAlphaFollower) */
    f32 unkC4;             /* 0xC4 */
    f32 unkC8;             /* 0xC8: set on the linked node's scale */
    f32 unkCC;             /* 0xCC */
    s32 unkD0;             /* 0xD0: texture id of the linked node's shape */
    u8 padD4[0xC];
} ExplosionExtraData;

#endif
