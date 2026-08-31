#include <dolphin/types.h>
#include <dolphin/os.h>

typedef struct FSTEntry {
    u32 isDirAndStringOff;
    u32 parentOrPosition;
    u32 nextEntryOrLength;
} FSTEntry;

/* real globals, addresses confirmed via disasm - left extern (not defined
 * here), same safe pattern as __piReg/__cpReg elsewhere. */
extern OSBootInfo *BootInfo;
extern FSTEntry *FstStart;
extern char *FstStringStart;
extern u32 MaxEntryNum;

void __DVDFSInit(void) {
    BootInfo = (OSBootInfo *)OSPhysicalToCached(0);
    FstStart = (FSTEntry *)BootInfo->fst_location;

    if (FstStart) {
        MaxEntryNum = FstStart[0].nextEntryOrLength;
        FstStringStart = (char *)&(FstStart[MaxEntryNum]);
    }
}
