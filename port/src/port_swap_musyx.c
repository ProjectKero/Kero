/* Converts MusyX sound data (as the MusyX tools write it, big-endian) to
 * native byte order: the project (the groups and their ID lists, effect
 * tables and song pages), the pool (macros, keymaps and layers) and the
 * sample directory. Curves stay as they are: they are byte tables, and the
 * ADSR envelopes stored among them are little-endian on the disc too.
 * Sample data goes to ARAM untouched; the DSP reads it in its own order. */
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#include "musyx/hardware.h"
#include "musyx/seq.h"
#include "musyx/stream.h"
#include "musyx/synthdata.h"

static inline u16 Swap16(u16 v) { return __builtin_bswap16(v); }
static inline u32 Swap32(u32 v) { return __builtin_bswap32(v); }

#define SWAP16(field) ((field) = Swap16(field))
#define SWAP32(field) ((field) = Swap32(field))

/* An ID list: IDs, or ranges (first | 0x8000, last), ending with 0xFFFF. */
static void SwapIdList(u16 *list) {
    for (;; list++) {
        SWAP16(*list);
        if (*list == 0xFFFF) {
            return;
        }
    }
}

/* Song pages (program -> macro), ending with index 0xFF. */
static void SwapPages(PAGE *page) {
    for (; page->index != 0xFF; page++) {
        SWAP16(page->macro);
    }
}

static void SwapMidiSetups(MIDISETUP *setup) {
    for (;; setup++) {
        SWAP16(setup->songId);
        if (setup->songId == 0xFFFF) {
            return;
        }
    }
}

void PortSwapMusyxProject(void *project) {
    u8 *base = project;
    GROUP_DATA *g = project;

    for (;;) {
        SWAP32(g->nextOff);
        if (g->nextOff == 0xFFFFFFFF) {
            return;
        }
        SWAP16(g->id);
        SWAP16(g->type);
        SWAP32(g->macroOff);
        SWAP32(g->sampleOff);
        SWAP32(g->curveOff);
        SWAP32(g->keymapOff);
        SWAP32(g->layerOff);
        SWAP32(g->data.song.normpageOff);
        SWAP32(g->data.song.drumpageOff);
        SWAP32(g->data.song.midiSetupOff);
        SwapIdList((u16 *) (base + g->macroOff));
        SwapIdList((u16 *) (base + g->sampleOff));
        SwapIdList((u16 *) (base + g->curveOff));
        SwapIdList((u16 *) (base + g->keymapOff));
        SwapIdList((u16 *) (base + g->layerOff));
        if (g->type == 1) {
            FX_DATA *fx = (FX_DATA *) (base + g->data.fx.tableOff);
            u16 i;

            SWAP16(fx->num);
            for (i = 0; i < fx->num; i++) {
                SWAP16(fx->fx[i].id);
                SWAP16(fx->fx[i].macro);
            }
        } else {
            SwapPages((PAGE *) (base + g->data.song.normpageOff));
            SwapPages((PAGE *) (base + g->data.song.drumpageOff));
            SwapMidiSetups((MIDISETUP *) (base + g->data.song.midiSetupOff));
        }
        g = (GROUP_DATA *) (base + g->nextOff);
    }
}

typedef void (*PoolEntrySwap)(MEM_DATA *entry, u32 size);

/* Each pool section is a chain of entries, each starting with the offset
 * of the next (from this entry); 0xFFFFFFFF ends it. A pool without a
 * section has 0 for its offset. */
static void SwapPoolSection(u8 *pool, u32 offset, PoolEntrySwap swap) {
    MEM_DATA *m = (MEM_DATA *) (pool + offset);

    if (offset == 0) {
        return;
    }
    for (;;) {
        SWAP32(m->nextOff);
        if (m->nextOff == 0xFFFFFFFF) {
            return;
        }
        SWAP16(m->id);
        if (swap != NULL) {
            swap(m, m->nextOff - offsetof(MEM_DATA, data));
        }
        m = (MEM_DATA *) ((u8 *) m + m->nextOff);
    }
}

/* A macro: 8-byte steps read as two words. */
static void SwapMacro(MEM_DATA *m, u32 size) {
    u32 *w = m->data.cmd[0][0].para;
    u32 i;

    for (i = 0; i < size / 4; i++) {
        SWAP32(w[i]);
    }
}

static void SwapKeymap(MEM_DATA *m, u32 size) {
    u32 i;

    (void) size;
    for (i = 0; i < 128; i++) {
        SWAP16(m->data.map[i].id);
        SWAP16(m->data.map[i].prioOffset);
    }
}

static void SwapLayer(MEM_DATA *m, u32 size) {
    u32 i;

    (void) size;
    SWAP32(m->data.layer.num);
    for (i = 0; i < m->data.layer.num; i++) {
        SWAP16(m->data.layer.entry[i].id);
        SWAP16(m->data.layer.entry[i].prioOffset);
    }
}

void PortSwapMusyxPool(void *pool) {
    POOL_DATA *p = pool;
    u8 *base = pool;

    SWAP32(p->macroOff);
    SWAP32(p->curveOff);
    SWAP32(p->keymapOff);
    SWAP32(p->layerOff);
    SwapPoolSection(base, p->macroOff, SwapMacro);
    SwapPoolSection(base, p->curveOff, NULL);
    SwapPoolSection(base, p->keymapOff, SwapKeymap);
    SwapPoolSection(base, p->layerOff, SwapLayer);
}

static void SwapAdpcmInfo(SNDADPCMinfo *info) {
    u32 i;

    SWAP16(info->numCoef);
    SWAP16(info->loopY0);
    SWAP16(info->loopY1);
    for (i = 0; i < 8; i++) {
        SWAP16(info->coefTab[i][0]);
        SWAP16(info->coefTab[i][1]);
    }
}

/* The sample directory: an entry per sample, ending with ID 0xFFFF. An
 * entry's decoder info (its extraData) lies after the entries, at an
 * offset from the directory's start. */
void PortSwapMusyxSampleDir(void *sdir) {
    SDIR_DATA *s;

    for (s = sdir; (s->id = Swap16(s->id)) != 0xFFFF; s++) {
        u8 compType;

        SWAP16(s->ref_cnt);
        SWAP32(s->offset);
#ifdef KERO_PORT_64BIT
        SWAP32(s->addr);
#else
        s->addr = (void *) (uintptr_t) Swap32((u32) (uintptr_t) s->addr);
#endif
        SWAP32(s->header.info);
        SWAP32(s->header.length);
        SWAP32(s->header.loopOffset);
        SWAP32(s->header.loopLength);
        SWAP32(s->extraData);
        compType = (u8) (s->header.length >> 24);
        if (s->extraData == 0) {
            continue;
        }
        if (compType == 1) {
            DSPADPCMplusInfo *info = (DSPADPCMplusInfo *) ((u8 *) sdir + s->extraData);
            u32 blocks = ((s->header.length & 0xFFFFFF) + 13) / 14;
            u32 i;

            SwapAdpcmInfo((SNDADPCMinfo *) info);
            for (i = 0; i < blocks; i++) {
                SWAP16(info->blk[i].PS);
                SWAP16(info->blk[i].Y0);
                SWAP16(info->blk[i].Y1);
            }
        } else if (compType == 0 || compType == 4 || compType == 5) {
            SwapAdpcmInfo((SNDADPCMinfo *) ((u8 *) sdir + s->extraData));
        }
    }
}

/* A pattern: its header (the offsets of its pitch bend and modulation
 * streams, byte streams that need nothing) and its notes. A note is six
 * bytes (time, key, velocity, length); a controller or program event (key
 * bit 7 set) and a pause (key and velocity 0) are four, with no length.
 * Key and velocity 0xFF end the list. */
static void SwapPattern(SEQ_PATTERN *pattern) {
    NOTE_DATA *note;

    SWAP32(pattern->headerLen);
    SWAP32(pattern->pitchBend);
    SWAP32(pattern->modulation);
    for (note = (NOTE_DATA *) &pattern->noteData;; ) {
        SWAP16(note->time);
        if (note->key == 0xFF && note->velocity == 0xFF) {
            return;
        }
        if ((note->key & 0x80) != 0 || (note->key | note->velocity) == 0) {
            note = (NOTE_DATA *) ((u8 *) note + 4);
        } else {
            SWAP16(note->length);
            note++;
        }
    }
}

/* A song (an arrangement): its header, the tempo track, and 64 tracks of
 * pattern references. The header has a loop point per section only when
 * the song has sections (info bit 31); otherwise it ends after the first,
 * and the track table may follow right there. A track ends at pattern
 * 0xFFFF, or at 0xFFFE, which
 * loops back to the entry whose index is stored in its last two bytes.
 * Tracks may share patterns, so each is converted once. */
void PortSwapMusyxSong(void *song) {
    ARR *arr = song;
    u8 *base = song;
    u32 *tracks;
    u32 *patterns;
    u8 *done;
    u32 maxPattern = 0;
    s32 i;

    SWAP32(arr->tTab);
    SWAP32(arr->pTab);
    SWAP32(arr->tmTab);
    SWAP32(arr->mTrack);
    SWAP32(arr->info);
    SWAP32(arr->loopPoint[0]);
    if (arr->info & 0x80000000) {
        for (i = 1; i < 16; i++) {
            SWAP32(arr->loopPoint[i]);
        }
        SWAP32(arr->tsTab);
    }
    if (arr->mTrack != 0) {
        MTRACK_DATA *tempo = (MTRACK_DATA *) (base + arr->mTrack);

        for (;; tempo++) {
            SWAP32(tempo->time);
            if (tempo->time == 0xFFFFFFFF) {
                break;
            }
            SWAP32(tempo->bpm);
        }
    }
    tracks = (u32 *) (base + arr->tTab);
    for (i = 0; i < 64; i++) {
        TENTRY *entry;

        SWAP32(tracks[i]);
        if (tracks[i] == 0) {
            continue;
        }
        for (entry = (TENTRY *) (base + tracks[i]);; entry++) {
            SWAP32(entry->time);
            SWAP16(entry->pattern);
            if (entry->pattern == 0xFFFF) {
                break;
            }
            if (entry->pattern == 0xFFFE) {
                SWAP16(*(u16 *) &entry->transpose);
                break;
            }
            if (entry->pattern + 1u > maxPattern) {
                maxPattern = entry->pattern + 1u;
            }
        }
    }
    patterns = (u32 *) (base + arr->pTab);
    done = calloc(maxPattern + 1, 1);
    for (i = 0; i < (s32) maxPattern; i++) {
        SWAP32(patterns[i]);
    }
    for (i = 0; i < (s32) maxPattern; i++) {
        if (!done[i]) {
            done[i] = 1;
            SwapPattern((SEQ_PATTERN *) (base + patterns[i]));
        }
    }
    free(done);
}

/* The song pack: a count, the offsets of the songs, then the songs. Two
 * entries may name the same song. */
void PortSwapMusyxSongPack(void *pack) {
    u32 *offsets = pack;
    u32 count = Swap32(offsets[0]);
    u32 i;
    u32 j;


    for (i = 0; i <= count; i++) {
        SWAP32(offsets[i]);
    }
    for (i = 1; i <= count; i++) {
        for (j = 1; j < i && offsets[j] != offsets[i]; j++) {
        }
        if (j == i) {
            PortSwapMusyxSong((u8 *) pack + offsets[i]);
        }
    }
}
