#ifndef _DOLPHIN_OS_OSALLOC
#define _DOLPHIN_OS_OSALLOC

#include <dolphin/types.h>

typedef struct OSHeapDescriptor {
    /* 0x0 */ s32 size;
    /* 0x4 */ struct OSHeapCell* free;
    /* 0x8 */ struct OSHeapCell* allocated;
} OSHeapDescriptor;

typedef struct OSHeapCell {
    /* 0x00 */ struct OSHeapCell* prev;
    /* 0x04 */ struct OSHeapCell* next;
    /* 0x08 */ u32 size;
    /* 0x0C */ char field_0x0C[0x20 - 0x0C];
} OSHeapCell;

typedef s32 OSHeapHandle;

typedef void (*OSAllocVisitor)(void* obj, u32 size);

extern volatile s32 __OSCurrHeap;

#define OSRoundUpPtr(x, align) ((void*) ((((u32) (x)) + (align) -1) & (~((align) -1))))
#define OSRoundDownPtr(x, align) ((void*) (((u32) (x)) & (~((align) -1))))
#define OSRoundDown32B(x) (((u32)(x)) & ~(0x1F))
#define OSRoundUp32B(x) ((((u32)(x)) + 0x1F) & ~(0x1F))

void* OSAllocFromHeap(OSHeapHandle handle, u32 size);
void OSFreeToHeap(OSHeapHandle handle, void* ptr);
s32 OSSetCurrentHeap(OSHeapHandle handle);
void* OSInitAlloc(void* lo, void* hi, s32 maxHeaps);
OSHeapHandle OSCreateHeap(void* start, void* end);

/* unused/inlined in P2 */
void* OSAllocFixed(void** rStart, void** rEnd);
void OSDestroyHeap(OSHeapHandle heap);
void OSAddToHeap(OSHeapHandle heap, void* start, void* end);
s32 OSCheckHeap(OSHeapHandle heap);
void OSDumpHeap(OSHeapHandle heap);
u32 OSReferentSize(void* ptr);
void OSVisitAllocated(OSAllocVisitor visitor);

#define OSAlloc(size) OSAllocFromHeap(__OSCurrHeap, (size))
#define OSFree(ptr) OSFreeToHeap(__OSCurrHeap, (ptr))

#endif
