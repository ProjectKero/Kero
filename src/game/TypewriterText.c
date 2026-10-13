#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <string.h>
#include "game/TypewriterText.h"
#include "game/ParticleTask.h"
#include "game/ParticleTasks.h"
#include "game/TrigPoly.h"
#include "game/GetGlyphTableEntry.h"
#include "game/RenderPipeline.h"
#include "doom/z_zone.h"
#include "game/game.h"
#include "game/GameStates.h"
#include "game/main.h"
#include "game/TevSlotOption.h"
#include "game/MathConstants.h"

/**
 * Appends one glyph per elapsed `charInterval`, stopping at the text's
 * terminator (which sets TYPEWRITER_FINISHED), then seeds the pending
 * glyph past the last one with the box color at alpha 0.
 */
static inline void RevealDueTypewriterGlyphs(TypewriterText *tw, f32 dt) {
    TypewriterGlyph *glyph;
    u32 startAlpha;
    FontAtlasContext *font;

    font = tw->font;
    startAlpha = tw->color.a << 8;

    tw->timer += dt;
    if (tw->timer >= tw->charInterval) {
        do {
            s32 c;
            GlyphTableEntry *entry;

            tw->timer -= tw->charInterval;
            c = (u8) tw->text[tw->textIndex++];
            if (c == 0) {
                tw->flags |= TYPEWRITER_FINISHED;
                return;
            }

            entry = GetGlyphTableEntry(font, c);
            if (entry != NULL) {
                s16 v;
                s16 u;

                glyph = &tw->glyphs[tw->glyphCount++];
                u = entry->u * font->atlasCellWidth;
                v = entry->v * font->atlasCellHeight;
                glyph->u0 = u;
                glyph->v0 = v;
                glyph->u1 = u + entry->advance * font->atlasCellWidth;
                glyph->v1 = v + font->unk2A;
                glyph->advance = entry->advance;
                glyph->color = tw->color;
                glyph->alpha = startAlpha;
            }
        } while (tw->timer >= tw->charInterval);

        glyph[1].color = tw->color;
        glyph[1].alpha = 0;
    }
}

/**
 * @note Address: 0x8008AEE4
 * @note Size: 0x6C
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 2 (rawdiff)
 *
 * Allocates a zeroed box with room for `maxGlyphs` glyphs: white text
 * fading in from alpha 0, one character per 1/30 s, fading at 1.0/s.
 */
TypewriterText *CreateTypewriterText(s32 maxGlyphs) {
    s32 size;
    TypewriterText *tw;

    size = maxGlyphs * 0x14 + 0x30;
    tw = Z_Malloc(size);
    if (tw != NULL) {
        memset(tw, 0, size);
        *(u32 *) &tw->color = 0xFFFFFF00;
        tw->charInterval = (1.0f / 30.0f);
        tw->fadeSpeed = 1.0f;
    }
    return tw;
}

/**
 * @note Address: 0x8008AEBC
 * @note Size: 0x28
 * @note Match: 100%
 */
void DestroyTypewriterText(TypewriterText *tw) {
    if (tw != NULL) {
        Z_Free(tw);
    }
}

/**
 * @note Address: 0x8008AE90
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * Starts revealing `text` from its first character; NULL clears the box.
 */
void SetTypewriterTextString(TypewriterText *tw, const char *text) {
    tw->text = text;
    tw->glyphCount = 0;
    tw->textIndex = 0;
    tw->timer = 0.0f;
    tw->flags = (tw->flags & ~TYPEWRITER_FINISHED) | TYPEWRITER_ACTIVE;
}

/**
 * @note Address: 0x8008AE7C
 * @note Size: 0x14
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 */
void SetTypewriterTextPosition(TypewriterText *tw, f32 x, f32 y) {
    tw->x = x;
    tw->y = y - 2.0f;
}

/**
 * @note Address: 0x8008AE28
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Selects font `fontId` and caches its cell size.
 */
void SetTypewriterTextFont(TypewriterText *tw, s32 fontId) {
    tw->font = GetFontAtlas(fontId);
    tw->cellWidth = tw->font->measureCellWidth;
    tw->cellHeight = tw->font->measureCellHeight;
    tw->unk26 = tw->cellWidth;
}

/**
 * @note Address: 0x8008AE20
 * @note Size: 0x8
 * @note Match: 100%
 */
void SetTypewriterTextUnk26(TypewriterText *tw, u8 value) {
    tw->unk26 = value;
}

/**
 * @note Address: 0x8008AE18
 * @note Size: 0x8
 * @note Match: 100%
 */
void SetTypewriterTextColor(TypewriterText *tw, u32 rgba) {
    *(u32 *) &tw->color = rgba;
}

/**
 * @note Address: 0x8008AE10
 * @note Size: 0x8
 * @note Match: 100%
 */
void SetTypewriterTextCharInterval(TypewriterText *tw, f32 charInterval) {
    tw->charInterval = charInterval;
}

/**
 * @note Address: 0x8008AE08
 * @note Size: 0x8
 * @note Match: 100%
 */
void SetTypewriterTextFadeSpeed(TypewriterText *tw, f32 fadeSpeed) {
    tw->fadeSpeed = fadeSpeed;
}

/**
 * @note Address: 0x8008ADFC
 * @note Size: 0xC
 * @note Match: 100%
 */
BOOL IsTypewriterTextFinished(TypewriterText *tw) {
    return (tw->flags >> 1) & 1;
}

/**
 * @note Address: 0x8008ABF4
 * @note Size: 0x208
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * Advances the reveal by `dt` seconds: every `charInterval` it appends
 * the next character's glyph (its atlas UVs and advance from the font's
 * glyph table) until the text's terminator sets TYPEWRITER_FINISHED.
 * After a batch it seeds the pending glyph past the last one with the
 * box color at alpha 0, the right edge the draw fades toward. Then it
 * raises every glyph's alpha by `fadeSpeed * dt`, capped at full.
 *
 * If a batch adds no glyph (every character missing from the atlas),
 * retail still writes the pending glyph through the uninitialized
 * `glyph` pointer.
 */
void UpdateTypewriterText(TypewriterText *tw, f32 dt) {
    s32 i;

    if (tw->text != NULL && (tw->flags & (TYPEWRITER_ACTIVE | TYPEWRITER_FINISHED)) == TYPEWRITER_ACTIVE) {
        RevealDueTypewriterGlyphs(tw, dt);
    }

    if (tw->glyphCount != 0) {
        TypewriterGlyph *fading = tw->glyphs;

        for (i = 0; i < tw->glyphCount + 1; i++, fading++) {
            if (fading->alpha < 0xFF00) {
                fading->alpha += (u32) (65536.0f * (tw->fadeSpeed * dt));
                if (fading->alpha > 0xFFFF) {
                    fading->alpha = 0xFFFF;
                }
                fading->color.a = fading->alpha >> 8;
            }
        }
    }
}

/**
 * @note Address: 0x8008A920
 * @note Size: 0x2D4
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 5 (rawdiff)
 *
 * Draws every revealed glyph as one quad, left to right from (x, y).
 * Each quad's left edge takes its own glyph's color and its right edge
 * the next glyph's, so a glyph that is still fading in blends into its
 * neighbour.
 */
void DrawTypewriterText(TypewriterText *tw) {
    TypewriterGlyph *glyph;
    f32 x;
    f32 y;
    s32 count;
    s32 i;

    if (tw->glyphCount != 0) {
        BindTextTexture((s32) tw->font->textureId);
        SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 4);
        SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
        SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_APREV, 1);
        SetChannelParams(0, 8, 1);
        SetChannelParams(2, 8, 1);
        ClearVtxDesc(0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        FlushChannelState();

        x = tw->x;
        y = tw->y;
        GXBegin(GX_QUADS, GX_VTXFMT0, tw->glyphCount * 4);
        count = tw->glyphCount;
        glyph = tw->glyphs;
        for (i = 0; i < count; i++) {
            GXPosition3f32(x, y, 1.0f);
            GXColor4u8(glyph->color.r, glyph->color.g, glyph->color.b, glyph->color.a);
            GXTexCoord2s16(glyph->u0, glyph->v0);

            GXPosition3f32(x + glyph->advance, y, 1.0f);
            GXColor4u8(glyph[1].color.r, glyph[1].color.g, glyph[1].color.b, glyph[1].color.a);
            GXTexCoord2s16(glyph->u1, glyph->v0);

            GXPosition3f32(x + glyph->advance, y + tw->cellHeight, 1.0f);
            GXColor4u8(glyph[1].color.r, glyph[1].color.g, glyph[1].color.b, glyph[1].color.a);
            GXTexCoord2s16(glyph->u1, glyph->v1);

            GXPosition3f32(x, y + tw->cellHeight, 1.0f);
            GXColor4u8(glyph->color.r, glyph->color.g, glyph->color.b, glyph->color.a);
            GXTexCoord2s16(glyph->u0, glyph->v1);

            x += glyph->advance;
            glyph++;
        }
        GXEnd();
    }
}

/**
 * @note Address: 0x8008A8B4
 * @note Size: 0x6C
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 2 (rawdiff)
 *
 * Accumulates `dt` times the cosine-eased rate pi/3 * cos(pi/2 * t) into
 * `channel[26]`, where t = channel[0] / channel[1]: the derivative of
 * InterpolateEasedValue's sine ease. Always returns 1. Installed
 * into a task's callback slot by OpSetTaskParticleSpin.
 */
s32 SpinParticleEaseOut(void *owner, f32 *channel, f32 dt) {
    channel[26] += dt * (DEG_TO_RAD(60.0f) * CosPoly((PI_F / 2.0f) * (channel[0] / channel[1])));
    return 1;
}

/**
 * @note Address: 0x8008A840
 * @note Size: 0x74
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * A ParticleTask hook (installed by OpInstallEasedValueInterpolator):
 * t = SinPoly(pi/2 * particle lifetime / age) - retail divides in that
 * order - then sets the particle's size to the task's size + (sizeEnd -
 * size) * t. Always returns 1.
 */
s32 InterpolateEasedValue(void *ctx, f32 *out) {
    f32 start = ((ParticleTask *) ctx)->size;
    f32 eased = SinPoly((PI_F / 2.0f) * (((TaskParticle *) out)->lifetime / ((TaskParticle *) out)->age));
    f32 end = ((ParticleTask *) ctx)->sizeEnd;

    f32 delta = end - start;
    ((TaskParticle *) out)->size = delta * eased + start;
    return 1;
}
