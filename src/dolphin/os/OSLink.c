#include <dolphin/types.h>

typedef struct OSModuleQueue {
    void *pFirst;
    void *pLast;
} OSModuleQueue;

extern OSModuleQueue __OSModuleInfoList AT_ADDRESS(0x800030C8);
extern const void *__OSStringTable AT_ADDRESS(0x800030D0);

void __OSModuleInit(void) {
    __OSModuleInfoList.pLast = 0;
    __OSModuleInfoList.pFirst = 0;
    __OSStringTable = 0;
}
