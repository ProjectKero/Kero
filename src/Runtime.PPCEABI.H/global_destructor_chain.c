#include <Runtime.PPCEABI.H/global_destructor_chain.h>

#if defined(__MWERKS__)
#define SECTION_DTORS __declspec(section ".dtors")
#else
#define SECTION_DTORS
#endif

typedef void (*Destructor)(void*, int);
typedef struct DestructorChain {
    struct DestructorChain* next;
    Destructor destructor;
    void* object;
} DestructorChain;
DestructorChain* __global_destructor_chain;

/**
 * @note Match: 100%
 */
void __destroy_global_chain(void)
{
    while (__global_destructor_chain) {
        DestructorChain* cur = __global_destructor_chain;
        __global_destructor_chain = cur->next;
        cur->destructor(cur->object, -1);
    }
}

SECTION_DTORS static void* const __destroy_global_chain_reference =
    __destroy_global_chain;
