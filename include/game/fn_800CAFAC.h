#ifndef GAME_FN_800CAFAC
#define GAME_FN_800CAFAC

#include <dolphin/types.h>

typedef struct FoundNodeResult {
    void *found;
    f32 dist;
    u16 kind;
} FoundNodeResult;

/* fn_800CAFAC: real signature confirmed via disasm (self, a 3-float point
 * record, and a caller-owned out-record matching the {found, dist, kind}
 * shape read back below). Still-undecompiled (0x800CAFAC, size 0x448). */
s32 fn_800CAFAC(void *self, void *point, FoundNodeResult *out);

#endif
