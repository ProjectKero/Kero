/* Skips sending a vertex format the GPU already has.
 *
 * Before most draws the game clears a vertex format's description and
 * describes it again, so FlushChannelState sends the whole layout (which
 * attributes a vertex has, and each one's size and type) though it is
 * usually the same as last time. Here each format remembers what it sent
 * and the GX state that left behind. While the description and that GX
 * state are both unchanged, sending it again would change nothing. */
#include <string.h>

#include <dolphin/gx.h>

#include "__gx.h"
#include "game/RenderPipelineState.h"

typedef struct SentVtxFormat {
    BOOL valid;
    u16 enableMask;
    VtxAttrRecord attrs[12];
    /* The GX state the sending left: the vertex description (one for all
     * formats) and this format's attribute layout. */
    u32 vcdLo;
    u32 vcdHi;
    u32 vatA;
    u32 vatB;
    u32 vatC;
    GXAttrType nrmType;
    u8 hasNrms;
    u8 hasBiNrms;
} SentVtxFormat;

static SentVtxFormat sSent[8];

/* One attribute's record as a single word, for quick
 * comparing (the library's memcmp goes a byte at a time). */
static inline u32 AttrWord(const VtxAttrRecord *attr) {
    u32 word;

    memcpy(&word, attr, sizeof(word));
    return word;
}

static BOOL SameAttrs(const VtxAttrRecord *a, const VtxAttrRecord *b) {
    s32 i;

    for (i = 0; i < 12; i++) {
        if (AttrWord(&a[i]) != AttrWord(&b[i])) {
            return FALSE;
        }
    }
    return TRUE;
}

BOOL PortVtxFormatLoaded(s32 fmt, const VtxDescRecord *rec) {
    const SentVtxFormat *sent = &sSent[fmt];

    return sent->valid && sent->vcdLo == __GXData->vcdLo && sent->vcdHi == __GXData->vcdHi &&
           sent->vatA == __GXData->vatA[fmt] && sent->vatB == __GXData->vatB[fmt] &&
           sent->vatC == __GXData->vatC[fmt] && sent->nrmType == __GXData->nrmType &&
           sent->hasNrms == __GXData->hasNrms && sent->hasBiNrms == __GXData->hasBiNrms &&
           sent->enableMask == rec->enableMask &&
           SameAttrs(sent->attrs, rec->attrs);
}

void PortVtxFormatSent(s32 fmt, const VtxDescRecord *rec) {
    SentVtxFormat *sent = &sSent[fmt];
    s32 i;

    sent->valid = TRUE;
    sent->enableMask = rec->enableMask;
    for (i = 0; i < 12; i++) {
        sent->attrs[i] = rec->attrs[i];
    }
    sent->vcdLo = __GXData->vcdLo;
    sent->vcdHi = __GXData->vcdHi;
    sent->vatA = __GXData->vatA[fmt];
    sent->vatB = __GXData->vatB[fmt];
    sent->vatC = __GXData->vatC[fmt];
    sent->nrmType = __GXData->nrmType;
    sent->hasNrms = __GXData->hasNrms;
    sent->hasBiNrms = __GXData->hasBiNrms;
}
