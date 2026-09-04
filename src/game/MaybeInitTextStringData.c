#include <dolphin/types.h>
#include "game/MaybeInitTextStringData.h"
#include "game/fn_800A112C.h"
#include "game/fn_80137D7C.h"
#include "game/fn_80137D8C.h"
#include "game/Message.h"

/* Real DVD-asset handles: real address+size confirmed via disasm (see this
 * file's own top comment below). */
extern u8 lbl_801733B0[];
extern u8 lbl_8017BC5C[];
extern s32 lbl_8029BDA8;
extern s32 lbl_8029BDAC;

/* Real cached decompressed-buffer handles - storage in
 * game/OSInternalStateGap1a.c, also read by game/Message.c's
 * FlushTextRingSegment1/2 (lbl_8029C1BC only). */
extern void *lbl_8029C1B8;
extern void *lbl_8029C1BC;

/* Real glyph-table spans, already claimed in
 * game/sweep_data/sweep_data_8024B138.c. */
extern u8 lbl_80252260[];
extern u8 lbl_80252560[];

/* Real storage: game/DolphinRuntimeState.c (not exposed via a header - same
 * local-extern convention game/Message.c itself already uses for these). */
extern FontAtlasContext g_fontAtlas1;
extern FontAtlasContext g_fontAtlas0;

/* First-time decompile, real address 0x800CE7A8, size 0xF8. TRUE 100%
 * (raw_bytes_match: IDENTICAL). This is the real boot-time initializer for
 * 2 compressed font/text-atlas assets embedded directly in the DOL's
 * .data/.rodata:
 *
 *   - lbl_801733B0 (game/sweep_data/sweep_data_801733B0.c), size 34988
 *     (lbl_8029BDA8) - decompresses into g_fontAtlas0's and g_fontAtlas1's
 *     real glyph pixel data.
 *   - lbl_8017BC5C (game/sweep_data/sweep_data_8017BC5C.c), size 9656
 *     (lbl_8029BDAC) - decompresses into whatever game/Message.c's
 *     FlushTextRingSegment1/2 stream out via lbl_8029C1BC (a separate,
 *     already-confirmed RingBuffer* consumer - this function is the real
 *     initializer that fills that cached handle in).
 *
 * Both blobs start with the exact same "LZ" + little-endian decompressed
 * size + real zlib stream header already confirmed for other embedded DVD
 * assets in this project (see game/LoadDvdAssetEntry.c / game/
 * InflateBuffer.c) - fn_800A112C (not yet landed) is the real decompressor:
 * it takes a handle+size, decompresses into a freshly-allocated buffer, and
 * writes the real decompressed size to *out; the caller is responsible for
 * freeing the old (compressed) handle afterward (see game/
 * AmbientSoundChannel_2.c's own already-confirmed fn_800A112C call for the
 * same free-old-handle idiom - not needed here since the "old handle" is
 * static DOL storage, never freed).
 *
 * The decompressed buffer itself starts with a small RingBuffer-shaped
 * directory header (word0 unread here, unk4/unk8/unkC are byte offsets
 * from the header's own start carving out 2 sub-ranges) - the exact same
 * header shape game/Message.c's FlushTextRingSegment1/2 already read out
 * of lbl_8029C1BC's buffer, now confirmed shared by both cached handles
 * (see game/Message.h's own RingBuffer comment).
 *
 * This explains why these 2 files' embedded LZ blobs exist - they are NOT
 * related to the separately-tracked "44-byte record family" mystery this
 * project has been chasing all session; these are plain font/text-atlas
 * resources. */
void MaybeInitTextStringData(void) {
    RingBuffer *buf;
    s32 size;

    if (lbl_8029C1B8 == NULL) {
        buf = (RingBuffer *) fn_800A112C((u32) lbl_801733B0, lbl_8029BDA8, &size);
        lbl_8029C1B8 = buf;

        fn_80137D8C(&g_fontAtlas0, (u8 *) buf + buf->unk4, buf->unk8 - buf->unk4, 0xa, 0x18, 0x8f);
        fn_80137D8C(&g_fontAtlas1, (u8 *) buf + buf->unk8, buf->unkC - buf->unk8, 0x14, 0x20, 0x9f);

        fn_80137D7C((s32 *) &g_fontAtlas0, (s32) lbl_80252260, 0, 0);
        fn_80137D7C((s32 *) &g_fontAtlas1, (s32) lbl_80252560, 0, 0);
    }

    if (lbl_8029C1BC == NULL) {
        lbl_8029C1BC = (void *) fn_800A112C((u32) lbl_8017BC5C, lbl_8029BDAC, &size);
    }
}
