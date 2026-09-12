#ifndef _DOLPHIN_DVD
#define _DOLPHIN_DVD

#include <dolphin/types.h>

void DVDInit(void);
long DVDGetCommandBlockStatus(const struct DVDCommandBlock* block);
void DVDReset(void);
s32 DVDGetDriveStatus(void);
void __DVDStoreErrorCode(u32 errCode);
void __DVDFSInit(void);
BOOL __DVDTestAlarm(struct OSAlarm* alarm);
struct DVDDiskID* DVDGetCurrentDiskID(void);
s32 DVDSetAutoInvalidation(s32 newValue);

/* Callback function types (real SDK names/signatures, verified against
 * projectPiki/pikmin2 include/Dolphin/dvd.h - exact SDK build match, see
 * kero_pikmin2_sdk_match memory). */
typedef void (*DVDLowCallback)(u32 intType);
typedef void (*DVDCBCallback)(s32 result, struct DVDCommandBlock* block);
typedef void (*DVDOptionalCommandChecker)(struct DVDCommandBlock* block, DVDLowCallback callback);

BOOL DVDReadAbsAsyncForBS(struct DVDCommandBlock* block, void* addr, s32 length, s32 offset, DVDCBCallback callback);
BOOL DVDCancelStreamAsync(struct DVDCommandBlock* block, DVDCBCallback callback);
BOOL DVDCancelAsync(struct DVDCommandBlock* block, DVDCBCallback callback);

typedef struct DVDDiskID {
    /* 0x00 */ char game_name[4];
    /* 0x04 */ char company[2];
    /* 0x06 */ u8 disk_number;
    /* 0x07 */ u8 game_version;
    /* 0x08 */ u8 is_streaming;
    /* 0x09 */ u8 streaming_buffer_size;
    /* 0x0A */ u8 padding[22];
} DVDDiskID;

typedef struct DVDCommandBlock {
    /* 0x00 */ struct DVDCommandBlock* next;
    /* 0x04 */ struct DVDCommandBlock* prev;
    /* 0x08 */ u32 command;
    /* 0x0C */ s32 state;
    /* 0x10 */ u32 offset;
    /* 0x14 */ u32 length;
    /* 0x18 */ void* buffer;
    /* 0x1C */ u32 current_transfer_size;
    /* 0x20 */ u32 transferred_size;
    /* 0x24 */ DVDDiskID* disk_id;
    /* 0x28 */ DVDCBCallback callback;
    /* 0x2C */ void* user_data;
} DVDCommandBlock;

typedef struct DVDDriveInfo {
    /* 0x00 */ u16 revision_level;
    /* 0x02 */ u16 device_code;
    /* 0x04 */ u32 release_date;
    /* 0x08 */ u8 padding[24];
} DVDDriveInfo;

/* DVD boot-info instructions, block 2 (size 0x20 - real SDK layout, verified
 * against projectPiki/pikmin2 include/Dolphin/dvd.h DVDBB2). */
typedef struct DVDBB2 {
    /* 0x00 */ u32 boot_file_position;
    /* 0x04 */ u32 fst_position;
    /* 0x08 */ u32 fst_length;
    /* 0x0C */ u32 fst_max_length;
    /* 0x10 */ void* fst_address;
    /* 0x14 */ u32 user_position;
    /* 0x18 */ u32 user_length;
    /* 0x1C */ u32 reserved_1C;
} DVDBB2;

/* Low-level DVD command queue buffer descriptor (size 0xC - real SDK layout,
 * used for the low-level read-ahead Prev/Curr tracking in dvdlow.c). */
typedef struct DVDBuffer {
    /* 0x00 */ void* addr;
    /* 0x04 */ u32 length;
    /* 0x08 */ u32 offset;
} DVDBuffer;

BOOL DVDReadDiskID(DVDCommandBlock* block, DVDDiskID* diskID, DVDCBCallback callback);

/* DVD states, matches real SDK (verified against ac-decomp and tww) */
#define DVD_STATE_FATAL_ERROR -1
#define DVD_STATE_END 0
#define DVD_STATE_BUSY 1
#define DVD_STATE_WAITING 2
#define DVD_STATE_COVER_CLOSED 3
#define DVD_STATE_NO_DISK 4
#define DVD_STATE_COVER_OPEN 5
#define DVD_STATE_WRONG_DISK 6
#define DVD_STATE_MOTOR_STOPPED 7
#define DVD_STATE_PAUSING 8
#define DVD_STATE_IGNORED 9
#define DVD_STATE_CANCELED 10
#define DVD_STATE_RETRY 11

/* Remaining real SDK content below, brought in wholesale from pikmin2's
 * byte-identical-SDK dvd.h but not yet used/landed anywhere in Kero - added
 * for completeness per the header-replacement goal, not yet independently
 * confirmed against Kero's own disasm. */

typedef struct DVDFileInfo DVDFileInfo;
typedef void (*DVDCallback)(s32 result, DVDFileInfo* fileInfo);
typedef void (*DVDDoneReadCallback)(s32, DVDFileInfo*);

struct DVDFileInfo {
    DVDCommandBlock cBlock;
    u32 startAddr;
    u32 length;
    DVDCallback callback;
};

typedef struct DVDDir {
    u32 entryNum;
    u32 location;
    u32 next;
} DVDDir;

typedef struct DVDDirEntry {
    u32 entryNum;
    BOOL isDir;
    char* name;
} DVDDirEntry;

typedef struct DVDBB1 {
    u32 appLoaderLength;
    void* appLoaderFunc1;
    void* appLoaderFunc2;
    void* appLoaderFunc3;
} DVDBB1;

BOOL DVDOpen(char* filename, DVDFileInfo* fileInfo);
BOOL DVDFastOpen(s32 entryNum, DVDFileInfo* fileInfo);
s32 DVDReadPrio(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset, s32 prio);
BOOL DVDReadAsyncPrio(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset, DVDCallback callback, s32 prio);
BOOL DVDReadAbsAsyncPrio(DVDCommandBlock* block, void* addr, s32 length, s32 offset, DVDCBCallback callback, s32 prio);
BOOL DVDClose(DVDFileInfo* fileInfo);

void DVDResume(void);
BOOL DVDCheckDisk(void);
void __DVDPrepareResetAsync(DVDCBCallback callback);

s32 DVDCancel(DVDCommandBlock* block);

s32 DVDChangeDisk(DVDCommandBlock* block, DVDDiskID* id);
BOOL DVDChangeDiskAsync(DVDCommandBlock* block, DVDDiskID* id, DVDCBCallback callback);

void* DVDGetFSTLocation(void);

BOOL DVDOpenDir(char* dirName, DVDDir* dir);
BOOL DVDReadDir(DVDDir* dir, DVDDirEntry* dirEntry);
BOOL DVDCloseDir(DVDDir* dir);
BOOL DVDGetCurrentDir(char* path, u32 maxLength);
BOOL DVDChangeDir(char* dirName);
s32 DVDConvertPathToEntrynum(char* path);

BOOL DVDPrepareStreamAsync(DVDFileInfo* fileInfo, u32 length, u32 offset, DVDCallback callback);
BOOL DVDPrepareStreamAbsAsync(DVDCommandBlock* block, u32 length, u32 offset, DVDCBCallback callback);
BOOL DVDStopStreamAtEndAsync(DVDCommandBlock* block, DVDCBCallback callback);

s32 DVDGetTransferredSize(DVDFileInfo* fileInfo);
BOOL DVDCompareDiskID(DVDDiskID* id1, DVDDiskID* id2);
DVDLowCallback DVDLowClearCallback(void);

BOOL DVDCheckDisk(void);

/* unused/inlined in P2 */
void DVDPause(void);
s32 DVDSeekPrio(DVDFileInfo* fileInfo, s32 offset, s32 prio);
BOOL DVDSeekAsyncPrio(DVDFileInfo* fileInfo, s32 offset, DVDCallback callback, s32 prio);
s32 DVDGetFileInfoStatus(DVDFileInfo* fileInfo);
BOOL DVDFastOpenDir(s32 entryNum, DVDDir* dir);
BOOL DVDCancelAllAsync(DVDCBCallback callback);
s32 DVDCancelAll(void);
void DVDDumpWaitingQueue(void);

#define DVDReadAsync(fileInfo, addr, length, offset, callback) DVDReadAsyncPrio((fileInfo), (addr), (length), (offset), (callback), 2)

#define DVD_MIN_TRANSFER_SIZE 32

#define DVD_FILEINFO_READY 0
#define DVD_FILEINFO_BUSY 1

#define DVD_RESULT_GOOD 0
#define DVD_RESULT_FATAL_ERROR -1
#define DVD_RESULT_IGNORED -2
#define DVD_RESULT_CANCELED -3

#define DVD_AIS_SUCCESS 0

#endif
