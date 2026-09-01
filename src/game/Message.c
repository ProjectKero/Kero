#include <dolphin/types.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/Message.h"
#include "game/MessageChannelParams.h"

typedef struct MessageBuffer {
    u8 pad[0x1C];
    void* unk1C;
} MessageBuffer;

extern f32 lbl_8029F3E0;
extern MessageBuffer* lbl_8029C890;
extern u8 lbl_802626B8[0x30];
extern u8 lbl_802626E8[0x30];
extern void* lbl_8029C1BC;

extern s32 LayoutText(void* a, GlyphMetric* glyphs, DrawGlyphParams* outParams);
extern void MaybeResetTevStage(s32 a);
extern void MaybeSetTevStageParam(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void MaybeFlushChannelState(void);
extern void ResetTextBuffer(void* a);
extern void fn_800B98D8(void* dst, s32 size, s32 c);

static void MaybeDrawGlyphQuads(s32 count, GlyphMetric* glyphs, DrawGlyphParams* params, s32 colorInt, f32 fx, f32 fy, f32 fc) {
    union {
        s32 i;
        u8 b[4];
    } color;
    u8 r, g, b, a;
    f32 curX;
    s32 i;

    MaybeFlushChannelState();
    GXBegin(GX_QUADS, GX_VTXFMT0, (count * 4) & 0xFFFC);

    color.i = colorInt;
    r = color.b[0];
    g = color.b[1];
    b = color.b[2];
    a = color.b[3];

    curX = fx;
    for (i = 0; i < count; i++, glyphs++) {
        f32 nextX = curX + (f32) glyphs->advance;

        GXPosition3f32(curX, fy, lbl_8029F3E0);
        GXColor4u8(r, g, b, a);
        GXTexCoord2s16(glyphs->unk0, glyphs->unk2);

        GXPosition3f32(nextX, fy, lbl_8029F3E0);
        GXColor4u8(r, g, b, a);
        GXTexCoord2s16(glyphs->unk0 + glyphs->advance * params->unk8, glyphs->unk2);

        GXPosition3f32(nextX, fy + params->unk4, lbl_8029F3E0);
        GXColor4u8(r, g, b, a);
        GXTexCoord2s16(glyphs->unk0 + glyphs->advance * params->unk8, glyphs->unk2 + params->unkA);

        GXPosition3f32(curX, fy + params->unk4, lbl_8029F3E0);
        GXColor4u8(r, g, b, a);
        GXTexCoord2s16(glyphs->unk0, glyphs->unk2 + params->unkA);

        curX = nextX;
    }
}

void DrawTextLine(s32 x, s32 y, s32 c, s8* line, s32 colorInt) {
    GlyphMetric glyphs[256];
    DrawGlyphParams params;
    s32 count;

    count = LayoutText(line, glyphs, &params);
    if (count > 0) {
        BindTextTexture((s32) lbl_8029C890->unk1C);
        MaybeSetChannelParams(0, 8, 1);
        MaybeSetChannelParams(2, 8, 1);
        MaybeResetTevStage(0);
        MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
        MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
        MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
        MaybeDrawGlyphQuads(count, glyphs, &params, colorInt, (f32) x, (f32) y, (f32) c);
    }
}

void DrawTextLineById(s32 x, s32 y, void* textId, s32 colorInt) {
    GlyphMetric glyphs[256];
    DrawGlyphParams params;
    s32 count;

    count = LayoutText(textId, glyphs, &params);
    if (count > 0) {
        BindTextTexture((s32) lbl_8029C890->unk1C);
        MaybeSetChannelParams(0, 8, 1);
        MaybeSetChannelParams(2, 8, 1);
        MaybeResetTevStage(0);
        MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
        MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
        MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
        MaybeDrawGlyphQuads(count, glyphs, &params, colorInt, (f32) x, (f32) y, params.unk0);
    }
}

void* GetTextBuffer(s32 a) {
    switch (a) {
    case 0:
        return lbl_802626E8;
    case 1:
        return lbl_802626B8;
    default:
        return NULL;
    }
}

void* SetTextBuffer(s32 a) {
    switch (a) {
    case 0:
        return lbl_8029C890 = (MessageBuffer*) lbl_802626E8;
    case 1:
        return lbl_8029C890 = (MessageBuffer*) lbl_802626B8;
    }
    return 0;
}

void ResetTextBuffers(void) {
    ResetTextBuffer(lbl_802626E8);
    ResetTextBuffer(lbl_802626B8);
}

typedef struct RingBuffer {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
} RingBuffer;

void FlushTextRingSegment2(void) {
    RingBuffer* buf = (RingBuffer*) lbl_8029C1BC;
    s32 start = buf->unk8;
    fn_800B98D8((u8*) buf + start, buf->unkC - start, 0);
}

void FlushTextRingSegment1(void) {
    RingBuffer* buf = (RingBuffer*) lbl_8029C1BC;
    s32 start = buf->unk4;
    fn_800B98D8((u8*) buf + start, buf->unk8 - start, 0);
}
