#include <dolphin/types.h>

/**
 * @brief Search table of structs for type 0x2A or 0x1F (0xfc = 252 bytes)
 * 
 * Retail uses mtctr/bctr (counter-register) loop pattern:
 *   - mtctr r0 puts count in CTR
 *   - bc 0x10,lt loops on CTR (never zero from C)
 *   - lhax r0,r4,r0 is an indexed halfword load (PowerPC specific)
 * 
 * Register allocation:
 *   r7 = struct pointer (r3+0x530, advances 0x42C per iteration)
 *   r0 = count (put in CTR via mtctr)
 *   r8 = zero (li r8, 0, reused for all clear stores)
 *   r9 = "found" flag (0 or 1, return value)
 * 
 * Returns: -1 (not found) or 0 (match, struct pointer stored).
 * @note ~27 call sites. NonMatching - mtctr/bctr loop + lhax indexed
 *       load cannot be reproduced in pure C. 24.5% fuzzy match.
 */
s32 fn_80134C74(void *base, void *ptr0, void *ptr4, void *ptr5, void *ptr6) {
    u16 count;
    void *struct_base, *struct_ptr;
    u16 type_hi;
    
    count = *(u16*)((s32)base + 0x52E);
    if (count == 0) return -1;
    
    struct_base = (void*)((s32)base + 0x530);
    
    /* Retail uses mtctr/bctr (counter register loop).
     * MWCC generates a standard for-loop, producing different instructions. */
    for (; count > 0; count--) {
        struct_ptr = struct_base;
        
        /* If struct->0 == 0, skip to next (retail branches around) */
        if (*(s32*)struct_ptr == 0) {
            struct_base = (void*)((s32)struct_ptr + 0x42C);
            continue;
        }
        
        /* Clear struct: 0/4/8/C/10 (s32), 0x14/0x16 (u16)
         * Retail uses `li r8, 0` + r8 for all stores (constant folding) */
        *(s32*)struct_ptr = 0;
        *(s32*)((s32)struct_ptr + 4) = 0;
        *(s32*)((s32)struct_ptr + 8) = 0;
        *(s32*)((s32)struct_ptr + 0xC) = 0;
        *(s32*)((s32)struct_ptr + 0x10) = 0;
        *(u16*)((s32)struct_ptr + 0x14) = 0;
        *(u16*)((s32)struct_ptr + 0x16) = 0;
        
        /* Store: *(s32*)((s32)struct_ptr + 4) = (s32)ptr4; */
        if (ptr4) *(s32*)((s32)struct_ptr + 4) = (s32)ptr4;
        
        /* Store: *(s32*)struct_ptr = (s32)base; */
        *(s32*)struct_ptr = (s32)base;
        
        /* Retail reads type via lhax: load signed halfword indexed by shifted offset.
         * This is the key mismatch - MWCC doesn't generate lhax. */
        type_hi = *(u16*)((s32)struct_ptr + 0x16);
        
        /* Check type == 0x2A or 0x1F (retail checks +0x14 AND +0x16) */
        if (type_hi == 0x2A || type_hi == 0x1F) {
            /* Found match - store pointers into struct */
            *(s32*)((s32)struct_ptr + 0x1C) = (s32)((s32)base + 0x14);
            *(s32*)((s32)struct_ptr + 0x20) = (s32)((s32)base + 0x414);
            *(s32*)((s32)struct_ptr + 0x28) = (s32)base;
            
            /* Store 5 pointer entries (retail increments index 5 times) */
            *(s32*)((s32)struct_ptr + 0x2C) = (s32)ptr5;
            *(s32*)((s32)struct_ptr + 0x30) = (s32)ptr6;
            *(s32*)((s32)struct_ptr + 0x34) = 0;
            *(s32*)((s32)struct_ptr + 0x38) = 0;
            *(s32*)((s32)struct_ptr + 0x3C) = 0;
            
            return 0;
        }
        
        /* Advance to next struct (0x42C bytes per struct) */
        struct_base = (void*)((s32)struct_ptr + 0x42C);
    }
    return -1;
}
