/* The SDK's memory card library for the Wii build. A GameCube memory card
 * in slot A is used when there is one. Otherwise slot A is a card kept as
 * files in the game's folder on the SD card or USB drive: one .gci file per
 * save, the format GameCube save tools and the desktop build use, so saves
 * copy between them as they are.
 *
 * Only slot A is used: the game saves to no other. */
#include <dirent.h>
#include <dolphin/card.h>
#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

#include "kero_port.h"
#include "port.h"
#include "wii_sys.h"

/* The CARD library's control blocks, which the save code peeks at: it
 * shows a save's progress from xferred. */
CARDControl __CARDBlock[2];

#define SECTOR_SIZE 0x2000
/* The card the folder stands in for: 16Mbit, 251 blocks for saves. */
#define FOLDER_MEM_SIZE 16
#define FOLDER_BLOCKS 251
/* Each card transfer moves this much at most, so xferred moves on. */
#define TRANSFER_STEP SECTOR_SIZE

typedef enum CardSource {
    CARD_SOURCE_NONE,
    CARD_SOURCE_SLOT,   /* the GameCube memory card in slot A */
    CARD_SOURCE_FOLDER, /* .gci files on the SD card or USB drive */
} CardSource;

static CardSource sSource;
static BOOL sMounted;

/* --- The folder ----------------------------------------------------------- */

typedef struct FolderFile {
    BOOL used;
    CARDDir dir;
    char path[256];
} FolderFile;

static FolderFile sFolder[CARD_MAX_FILE];
static char sFolderPath[256];

static void FolderPathFor(const CARDDir *dir, char *path, size_t size) {
    char name[CARD_FILENAME_MAX + 1];
    s32 i;

    /* As the desktop build and Dolphin name them: company-game-name.gci. */
    memcpy(name, dir->fileName, CARD_FILENAME_MAX);
    name[CARD_FILENAME_MAX] = '\0';
    for (i = 0; name[i] != '\0'; i++) {
        if (strchr("\\/:*?\"<>|", name[i]) != NULL) {
            name[i] = '_';
        }
    }
    snprintf(path, size, "%s/%.2s-%.4s-%s.gci", sFolderPath, (const char *) dir->company,
             (const char *) dir->gameName, name);
}

static BOOL FolderWriteDir(FolderFile *file) {
    FILE *out = fopen(file->path, "r+b");
    BOOL ok;

    if (out == NULL) {
        return FALSE;
    }
    ok = fwrite(&file->dir, sizeof(CARDDir), 1, out) == 1;
    return fclose(out) == 0 && ok;
}

static s32 FolderMount(void) {
    const char *app = WiiSysAppFolder();
    DIR *dir;
    struct dirent *entry;
    s32 count = 0;

    if (app == NULL) {
        return CARD_RESULT_NOCARD;
    }
    snprintf(sFolderPath, sizeof(sFolderPath), "%s/saves", app);
    mkdir(sFolderPath, 0777);
    memset(sFolder, 0, sizeof(sFolder));
    dir = opendir(sFolderPath);
    if (dir == NULL) {
        return CARD_RESULT_NOCARD;
    }
    while ((entry = readdir(dir)) != NULL && count < CARD_MAX_FILE) {
        const char *dot = strrchr(entry->d_name, '.');
        FolderFile *file = &sFolder[count];
        FILE *in;

        if (dot == NULL || strcasecmp(dot, ".gci") != 0) {
            continue;
        }
        snprintf(file->path, sizeof(file->path), "%s/%s", sFolderPath, entry->d_name);
        in = fopen(file->path, "rb");
        if (in == NULL) {
            continue;
        }
        if (fread(&file->dir, sizeof(CARDDir), 1, in) == 1 && file->dir.gameName[0] != 0xFF) {
            file->used = TRUE;
            PortLog("card: %s", entry->d_name);
            count++;
        }
        fclose(in);
    }
    closedir(dir);
    return CARD_RESULT_READY;
}

static u32 FolderBlocksUsed(void) {
    u32 used = 0;
    s32 i;

    for (i = 0; i < CARD_MAX_FILE; i++) {
        if (sFolder[i].used) {
            used += sFolder[i].dir.length;
        }
    }
    return used;
}

static s32 FolderCreate(const CARDDir *dir, s32 *fileNo) {
    static const u8 sZero[SECTOR_SIZE];
    FolderFile *file = NULL;
    FILE *out;
    s32 i;

    for (i = 0; i < CARD_MAX_FILE; i++) {
        if (!sFolder[i].used) {
            file = &sFolder[i];
            break;
        }
    }
    if (file == NULL) {
        return CARD_RESULT_NOENT;
    }
    if (FolderBlocksUsed() + dir->length > FOLDER_BLOCKS) {
        return CARD_RESULT_INSSPACE;
    }
    file->dir = *dir;
    FolderPathFor(dir, file->path, sizeof(file->path));
    out = fopen(file->path, "wb");
    if (out == NULL) {
        return CARD_RESULT_IOERROR;
    }
    fwrite(&file->dir, sizeof(CARDDir), 1, out);
    for (i = 0; i < dir->length; i++) {
        fwrite(sZero, 1, sizeof(sZero), out);
    }
    if (fclose(out) != 0) {
        remove(file->path);
        return CARD_RESULT_IOERROR;
    }
    file->used = TRUE;
    *fileNo = (s32) (file - sFolder);
    return CARD_RESULT_READY;
}

static s32 FolderTransfer(s32 fileNo, void *buf, u32 length, u32 offset, BOOL write) {
    FILE *file = fopen(sFolder[fileNo].path, write ? "r+b" : "rb");
    BOOL ok;

    if (file == NULL || fseek(file, (off_t) (sizeof(CARDDir) + offset), SEEK_SET) != 0) {
        if (file != NULL) {
            fclose(file);
        }
        return CARD_RESULT_IOERROR;
    }
    ok = (write ? fwrite(buf, 1, length, file) : fread(buf, 1, length, file)) == length;
    return fclose(file) == 0 && ok ? CARD_RESULT_READY : CARD_RESULT_IOERROR;
}

/* Renames a save's file to match its entry's name, after a rename. */
static s32 FolderUpdate(s32 fileNo) {
    FolderFile *file = &sFolder[fileNo];
    char path[256];

    FolderPathFor(&file->dir, path, sizeof(path));
    if (strcmp(path, file->path) != 0) {
        if (rename(file->path, path) != 0) {
            return CARD_RESULT_IOERROR;
        }
        strcpy(file->path, path);
    }
    return FolderWriteDir(file) ? CARD_RESULT_READY : CARD_RESULT_IOERROR;
}

/* --- Entries, from either source ------------------------------------------ */

static s32 GetEntry(s32 fileNo, CARDDir *dir) {
    if (sSource == CARD_SOURCE_SLOT) {
        return WiiCardGetEntry(fileNo, dir);
    }
    if (sFolder[fileNo].used) {
        *dir = sFolder[fileNo].dir;
    } else {
        memset(dir, 0xFF, sizeof(*dir));
    }
    return CARD_RESULT_READY;
}

static s32 SetEntry(s32 fileNo, CARDDir *dir) {
    if (sSource == CARD_SOURCE_SLOT) {
        return WiiCardSetEntry(fileNo, dir);
    }
    sFolder[fileNo].dir = *dir;
    return FolderUpdate(fileNo);
}

/* Whether this game may use the entry, as the SDK decides it. */
static s32 CheckReadable(const CARDDir *dir) {
    const DVDDiskID *id = DVDGetCurrentDiskID();

    if (dir->gameName[0] == 0xFF) {
        return CARD_RESULT_NOFILE;
    }
    if ((memcmp(dir->gameName, id->gameName, 4) == 0 && memcmp(dir->company, id->company, 2) == 0) ||
        (dir->permission & CARD_ATTR_PUBLIC)) {
        return CARD_RESULT_READY;
    }
    return CARD_RESULT_NOPERM;
}

/* Reads this game's entry `fileNo`. */
static s32 GetReadable(s32 chan, s32 fileNo, CARDDir *dir) {
    s32 result;

    if (chan != 0 || !sMounted) {
        return CARD_RESULT_NOCARD;
    }
    if (fileNo < 0 || fileNo >= CARD_MAX_FILE) {
        return CARD_RESULT_FATAL_ERROR;
    }
    result = GetEntry(fileNo, dir);
    return result < 0 ? result : CheckReadable(dir);
}

/* Finds this game's save called `name`. */
static s32 FindEntry(const char *name, s32 *fileNo, CARDDir *dir) {
    const DVDDiskID *id = DVDGetCurrentDiskID();
    s32 i;

    for (i = 0; i < CARD_MAX_FILE; i++) {
        if (GetEntry(i, dir) >= 0 && dir->gameName[0] != 0xFF && memcmp(dir->gameName, id->gameName, 4) == 0 &&
            memcmp(dir->company, id->company, 2) == 0 &&
            strncmp((const char *) dir->fileName, name, CARD_FILENAME_MAX) == 0) {
            *fileNo = i;
            return CARD_RESULT_READY;
        }
    }
    return CARD_RESULT_NOFILE;
}

static u32 SecondsSince2000(void) { return (u32) (time(NULL) - 946684800); }

/* --- The SDK's calls ------------------------------------------------------ */

void CARDInit(void) {}

s32 CARDProbeEx(s32 chan, s32 *memSize, s32 *sectorSize) {
    s32 result;

    if (chan != 0) {
        return CARD_RESULT_NOCARD;
    }
    result = WiiCardProbe(memSize, sectorSize);
    if (result != CARD_RESULT_NOCARD) {
        if (sSource != CARD_SOURCE_SLOT) {
            sMounted = FALSE;
        }
        sSource = CARD_SOURCE_SLOT;
        return result;
    }
    if (sSource == CARD_SOURCE_SLOT) {
        sMounted = FALSE;
    }
    sSource = CARD_SOURCE_FOLDER;
    if (memSize != NULL) {
        *memSize = FOLDER_MEM_SIZE;
    }
    if (sectorSize != NULL) {
        *sectorSize = SECTOR_SIZE;
    }
    return CARD_RESULT_READY;
}

s32 CARDMount(s32 chan, void *workArea, CARDCallback detachCallback) {
    s32 result;

    (void) workArea;
    (void) detachCallback;
    if (chan != 0) {
        return CARD_RESULT_NOCARD;
    }
    if (sSource == CARD_SOURCE_NONE) {
        CARDProbeEx(chan, NULL, NULL);
    }
    result = sSource == CARD_SOURCE_SLOT ? WiiCardMount() : FolderMount();
    sMounted = result >= 0;
    PortLog("card: mounted %s (%d)", sSource == CARD_SOURCE_SLOT ? "the card in slot A" : "the saves folder",
            (int) result);
    return result;
}

s32 CARDUnmount(s32 chan) {
    if (chan != 0) {
        return CARD_RESULT_NOCARD;
    }
    sMounted = FALSE;
    return sSource == CARD_SOURCE_SLOT ? WiiCardUnmount() : CARD_RESULT_READY;
}

s32 CARDCheck(s32 chan) { return chan != 0 || !sMounted ? CARD_RESULT_NOCARD : CARD_RESULT_READY; }

s32 CARDFormat(s32 chan) {
    s32 i;

    if (chan != 0 || !sMounted) {
        return CARD_RESULT_NOCARD;
    }
    if (sSource == CARD_SOURCE_SLOT) {
        return WiiCardFormat();
    }
    for (i = 0; i < CARD_MAX_FILE; i++) {
        if (sFolder[i].used) {
            remove(sFolder[i].path);
            sFolder[i].used = FALSE;
        }
    }
    return CARD_RESULT_READY;
}

s32 CARDGetSectorSize(s32 chan, u32 *size) {
    if (chan != 0 || !sMounted) {
        return CARD_RESULT_NOCARD;
    }
    *size = SECTOR_SIZE;
    return CARD_RESULT_READY;
}

s32 CARDFreeBlocks(s32 chan, s32 *byteNotUsed, s32 *filesNotUsed) {
    u32 blocks;
    s32 files = 0;
    s32 i;

    if (chan != 0 || !sMounted) {
        return CARD_RESULT_NOCARD;
    }
    if (sSource == CARD_SOURCE_SLOT) {
        s32 result = WiiCardFreeBlocks(&blocks);

        if (result < 0) {
            return result;
        }
    } else {
        blocks = FOLDER_BLOCKS - FolderBlocksUsed();
    }
    for (i = 0; i < CARD_MAX_FILE; i++) {
        CARDDir dir;

        if (GetEntry(i, &dir) >= 0 && dir.gameName[0] == 0xFF) {
            files++;
        }
    }
    if (byteNotUsed != NULL) {
        *byteNotUsed = (s32) (blocks * SECTOR_SIZE);
    }
    if (filesNotUsed != NULL) {
        *filesNotUsed = files;
    }
    return CARD_RESULT_READY;
}

static void FillFileInfo(s32 chan, s32 fileNo, const CARDDir *dir, CARDFileInfo *fileInfo) {
    fileInfo->chan = chan;
    fileInfo->fileNo = fileNo;
    fileInfo->offset = 0;
    fileInfo->length = (s32) dir->length * SECTOR_SIZE;
    fileInfo->iBlock = dir->startBlock;
}

s32 CARDCreate(s32 chan, const char *fileName, u32 size, CARDFileInfo *fileInfo) {
    const DVDDiskID *id = DVDGetCurrentDiskID();
    CARDDir dir;
    s32 fileNo;
    s32 result;

    if (chan != 0 || !sMounted) {
        return CARD_RESULT_NOCARD;
    }
    if (strlen(fileName) > CARD_FILENAME_MAX) {
        return CARD_RESULT_NAMETOOLONG;
    }
    if (size == 0 || size % SECTOR_SIZE != 0) {
        return CARD_RESULT_FATAL_ERROR;
    }
    if (FindEntry(fileName, &fileNo, &dir) >= 0) {
        return CARD_RESULT_EXIST;
    }
    if (sSource == CARD_SOURCE_SLOT) {
        result = WiiCardCreate(fileName, size, &fileNo);
        if (result >= 0) {
            result = WiiCardGetEntry(fileNo, &dir);
        }
    } else {
        memset(&dir, 0xFF, sizeof(dir));
        memcpy(dir.gameName, id->gameName, 4);
        memcpy(dir.company, id->company, 2);
        memset(dir.fileName, 0, sizeof(dir.fileName));
        strncpy((char *) dir.fileName, fileName, CARD_FILENAME_MAX);
        dir.bannerFormat = 0;
        dir.time = SecondsSince2000();
        dir.iconAddr = 0xFFFFFFFF;
        dir.iconFormat = 0;
        dir.iconSpeed = 0;
        dir.permission = 0;
        dir.copyTimes = 0;
        dir.startBlock = 0;
        dir.length = (u16) (size / SECTOR_SIZE);
        dir.commentAddr = 0xFFFFFFFF;
        result = FolderCreate(&dir, &fileNo);
    }
    if (result >= 0) {
        FillFileInfo(chan, fileNo, &dir, fileInfo);
    }
    return result;
}

s32 CARDOpen(s32 chan, const char *fileName, CARDFileInfo *fileInfo) {
    CARDDir dir;
    s32 fileNo;
    s32 result;

    if (chan != 0 || !sMounted) {
        return CARD_RESULT_NOCARD;
    }
    result = FindEntry(fileName, &fileNo, &dir);
    if (result >= 0) {
        FillFileInfo(chan, fileNo, &dir, fileInfo);
    }
    return result;
}

s32 CARDFastOpen(s32 chan, s32 fileNo, CARDFileInfo *fileInfo) {
    CARDDir dir;
    s32 result = GetReadable(chan, fileNo, &dir);

    if (result >= 0) {
        FillFileInfo(chan, fileNo, &dir, fileInfo);
    }
    return result;
}

s32 CARDClose(CARDFileInfo *fileInfo) {
    fileInfo->chan = -1;
    return CARD_RESULT_READY;
}

/* Moves part of an open file a sector at a time, counting the bytes moved
 * in xferred as the GameCube's card library does. */
static s32 Transfer(CARDFileInfo *fileInfo, void *buf, s32 length, s32 offset, BOOL write) {
    CARDControl *card = &__CARDBlock[0];
    CARDDir dir;
    s32 done;
    s32 result;

    if (fileInfo->chan != 0 || !sMounted) {
        return CARD_RESULT_NOCARD;
    }
    if (length < 0 || offset < 0 || offset + length > fileInfo->length) {
        return CARD_RESULT_LIMIT;
    }
    result = GetEntry(fileInfo->fileNo, &dir);
    if (result < 0) {
        return result;
    }
    for (done = 0; done < length; done += TRANSFER_STEP) {
        s32 step = length - done < TRANSFER_STEP ? length - done : TRANSFER_STEP;
        u8 *at = (u8 *) buf + done;

        if (sSource == CARD_SOURCE_SLOT) {
            result = WiiCardTransfer((const char *) dir.fileName, at, (u32) step, (u32) (offset + done), write);
        } else {
            result = FolderTransfer(fileInfo->fileNo, at, (u32) step, (u32) (offset + done), write);
        }
        if (result < 0) {
            return result;
        }
        card->xferred += step;
    }
    if (!write) {
        DCStoreRange(buf, (u32) length);
    }
    return CARD_RESULT_READY;
}

s32 CARDRead(CARDFileInfo *fileInfo, void *buf, s32 length, s32 offset) {
    return Transfer(fileInfo, buf, length, offset, FALSE);
}

s32 CARDWrite(CARDFileInfo *fileInfo, void *buf, s32 length, s32 offset) {
    s32 result = Transfer(fileInfo, buf, length, offset, TRUE);

    if (result >= 0 && sSource == CARD_SOURCE_FOLDER) {
        FolderFile *file = &sFolder[fileInfo->fileNo];

        file->dir.time = SecondsSince2000();
        result = FolderWriteDir(file) ? CARD_RESULT_READY : CARD_RESULT_IOERROR;
    }
    return result;
}

s32 CARDFastDelete(s32 chan, s32 fileNo) {
    CARDDir dir;
    s32 result = GetReadable(chan, fileNo, &dir);

    if (result < 0) {
        return result;
    }
    if (sSource == CARD_SOURCE_SLOT) {
        char name[CARD_FILENAME_MAX + 1];

        memcpy(name, dir.fileName, CARD_FILENAME_MAX);
        name[CARD_FILENAME_MAX] = '\0';
        return WiiCardDelete(name);
    }
    if (remove(sFolder[fileNo].path) != 0) {
        return CARD_RESULT_IOERROR;
    }
    sFolder[fileNo].used = FALSE;
    return CARD_RESULT_READY;
}

s32 CARDRename(s32 chan, const char *oldName, const char *newName) {
    CARDDir dir;
    CARDDir other;
    s32 fileNo;
    s32 otherNo;
    s32 result;

    if (chan != 0 || !sMounted) {
        return CARD_RESULT_NOCARD;
    }
    if (strlen(newName) > CARD_FILENAME_MAX) {
        return CARD_RESULT_NAMETOOLONG;
    }
    if (FindEntry(newName, &otherNo, &other) >= 0) {
        return CARD_RESULT_EXIST;
    }
    result = FindEntry(oldName, &fileNo, &dir);
    if (result < 0) {
        return result;
    }
    memset(dir.fileName, 0, sizeof(dir.fileName));
    strncpy((char *) dir.fileName, newName, CARD_FILENAME_MAX);
    dir.time = SecondsSince2000();
    return SetEntry(fileNo, &dir);
}

/* Where a save's banner, icons and data start, from its entry: the SDK's
 * own reckoning. */
static void UpdateIconOffsets(const CARDDir *dir, CARDStat *stat) {
    u32 offset = dir->iconAddr;
    BOOL iconTlut = FALSE;
    s32 i;

    if (offset == 0xFFFFFFFF) {
        stat->bannerFormat = 0;
        stat->iconFormat = 0;
        stat->iconSpeed = 0;
        offset = 0;
    }
    switch (CARDGetBannerFormat(dir)) {
    case CARD_STAT_BANNER_C8:
        stat->offsetBanner = offset;
        offset += CARD_BANNER_WIDTH * CARD_BANNER_HEIGHT;
        stat->offsetBannerTlut = offset;
        offset += 2 * 256;
        break;
    case CARD_STAT_BANNER_RGB5A3:
        stat->offsetBanner = offset;
        offset += 2 * CARD_BANNER_WIDTH * CARD_BANNER_HEIGHT;
        stat->offsetBannerTlut = 0xFFFFFFFF;
        break;
    default:
        stat->offsetBanner = 0xFFFFFFFF;
        stat->offsetBannerTlut = 0xFFFFFFFF;
        break;
    }
    for (i = 0; i < CARD_ICON_MAX; i++) {
        switch (CARDGetIconFormat(dir, i)) {
        case CARD_STAT_ICON_C8:
            stat->offsetIcon[i] = offset;
            offset += CARD_ICON_WIDTH * CARD_ICON_HEIGHT;
            iconTlut = TRUE;
            break;
        case CARD_STAT_ICON_RGB5A3:
            stat->offsetIcon[i] = offset;
            offset += 2 * CARD_ICON_WIDTH * CARD_ICON_HEIGHT;
            break;
        default:
            stat->offsetIcon[i] = 0xFFFFFFFF;
            break;
        }
    }
    if (iconTlut) {
        stat->offsetIconTlut = offset;
        offset += 2 * 256;
    } else {
        stat->offsetIconTlut = 0xFFFFFFFF;
    }
    stat->offsetData = offset;
}

s32 CARDGetStatus(s32 chan, s32 fileNo, CARDStat *stat) {
    CARDDir dir;
    s32 result = GetReadable(chan, fileNo, &dir);

    if (result < 0) {
        return result;
    }
    memcpy(stat->gameName, dir.gameName, sizeof(stat->gameName));
    memcpy(stat->company, dir.company, sizeof(stat->company));
    stat->length = (u32) dir.length * SECTOR_SIZE;
    memcpy(stat->fileName, dir.fileName, CARD_FILENAME_MAX);
    stat->time = dir.time;
    stat->bannerFormat = dir.bannerFormat;
    stat->iconAddr = dir.iconAddr;
    stat->iconFormat = dir.iconFormat;
    stat->iconSpeed = dir.iconSpeed;
    stat->commentAddr = dir.commentAddr;
    UpdateIconOffsets(&dir, stat);
    return CARD_RESULT_READY;
}

s32 CARDSetStatus(s32 chan, s32 fileNo, CARDStat *stat) {
    CARDDir dir;
    s32 result = GetReadable(chan, fileNo, &dir);

    if (result < 0) {
        return result;
    }
    dir.bannerFormat = stat->bannerFormat;
    dir.iconAddr = stat->iconAddr;
    dir.iconFormat = stat->iconFormat;
    dir.iconSpeed = stat->iconSpeed;
    dir.commentAddr = stat->commentAddr;
    UpdateIconOffsets(&dir, stat);
    if (dir.iconAddr == 0xFFFFFFFF) {
        CARDSetIconSpeed(&dir, 0, CARD_STAT_SPEED_FAST);
    }
    dir.time = SecondsSince2000();
    return SetEntry(fileNo, &dir);
}
