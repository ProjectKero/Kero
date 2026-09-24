#include <dolphin/types.h>

/**
 * @brief Search table for type 0x2A (0x100 = 256 bytes, ~29 call sites)
 * 
 * Retail uses mtctr/bctr (counter-register) loop pattern.
 * Only checks type == 0x2A (not 0x1F). Reads from r3+0xC instead of r3+0x4.
 * @note 24.5% fuzzy match - NOT chased further (mtctr/bctr loop + lhax indexed
 *       load cannot be reproduced in pure C).
 */
s32 fn_80134D70(void *base, void *ptr4, void *ptr5, void *ptr6) {
    u16 count;
    void *struct_base, *struct_ptr;
    s32 index;
    
    count = *(u16*)((s32)base + 0x52E);
    if (count == 0) return 0;
    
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
        
        /* Store from r3+0xC - indexed load (retail: lwzx r0, r4, r0) */
        index = *(s32*)((s32)base + 0xC);
        *(s32*)((s32)struct_ptr + 4) = *(s32*)((s32)base + index * 4);
        *(s32*)struct_ptr = (s32)base;
        
        /* Read type field (at +0x14) */
        if (*(u16*)((s32)struct_ptr + 0x14) == 0x2A) {
            /* Found match - store pointers into struct */
            *(s32*)((s32)struct_ptr + 0x1C) = (s32)((s32)base + 0x14);
            *(s32*)((s32)struct_ptr + 0x20) = (s32)((s32)base + 0x414);
            *(s32*)((s32)struct_ptr + 0x28) = (s32)base;
            
            /* Store pointer entries */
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
    return 0;
}
