/* Keeps the memory cards: after each call that changes a card, the files
 * under /save (Aurora's user path) are written back to IndexedDB
 * (port/web/save.js). The calls are wrapped with -Wl,--wrap. */
#include <dolphin/card.h>
#include <emscripten.h>

/* Writes /save back to IndexedDB. A save asked for while one is running
 * follows it, so the last change always lands; a save that fails (a file the
 * card code was replacing went away under it) is tried again. */
EM_JS(void, PortSaveCards, (void), {
    const save = (tries) => {
        Module.keroCardSave = 'running';
        FS.syncfs(false, (error) => {
            const again = Module.keroCardSave === 'again';
            Module.keroCardSave = null;
            if (error && tries < 5) {
                setTimeout(() => save(tries + 1), 100);
            } else if (error) {
                console.error('[kero] could not save the memory cards:', error);
            } else if (again) {
                save(0);
            }
        });
    };
    if (Module.keroCardSave) {
        Module.keroCardSave = 'again';
    } else {
        save(0);
    }
});

s32 __real_CARDWrite(const CARDFileInfo *fileInfo, const void *addr, s32 length, s32 offset);
s32 __real_CARDCreate(s32 chan, const char *fileName, u32 size, CARDFileInfo *fileInfo);
s32 __real_CARDFastDelete(s32 chan, s32 fileNo);
s32 __real_CARDRename(s32 chan, const char *oldName, const char *newName);
s32 __real_CARDFormat(s32 chan);
s32 __real_CARDSetStatus(s32 chan, s32 fileNo, CARDStat *stat);

s32 __wrap_CARDWrite(const CARDFileInfo *fileInfo, const void *addr, s32 length, s32 offset) {
    s32 result = __real_CARDWrite(fileInfo, addr, length, offset);

    PortSaveCards();
    return result;
}

s32 __wrap_CARDCreate(s32 chan, const char *fileName, u32 size, CARDFileInfo *fileInfo) {
    s32 result = __real_CARDCreate(chan, fileName, size, fileInfo);

    PortSaveCards();
    return result;
}

s32 __wrap_CARDFastDelete(s32 chan, s32 fileNo) {
    s32 result = __real_CARDFastDelete(chan, fileNo);

    PortSaveCards();
    return result;
}

s32 __wrap_CARDRename(s32 chan, const char *oldName, const char *newName) {
    s32 result = __real_CARDRename(chan, oldName, newName);

    PortSaveCards();
    return result;
}

s32 __wrap_CARDFormat(s32 chan) {
    s32 result = __real_CARDFormat(chan);

    PortSaveCards();
    return result;
}

s32 __wrap_CARDSetStatus(s32 chan, s32 fileNo, CARDStat *stat) {
    s32 result = __real_CARDSetStatus(chan, fileNo, stat);

    PortSaveCards();
    return result;
}
