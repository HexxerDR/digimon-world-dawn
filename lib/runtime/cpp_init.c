// Metrowerks C++ runtime: running static initializers and destroying global objects.
//
// Public code: fossil-fighters, libs/runtime/src/cpp_init.c. One change: the chain of global objects (02134980) is defined
// here, as in pokediamond's RUNTIME_CPLUS_StaticInitializers.s; the public file has it from outside.

#include "types.h"
#include <MWException.h>

typedef void (*StaticInitializer)(void);

extern StaticInitializer ARM9_CTOR_START[];   // defined by the linker script

DestructorChain *__global_destructor_chain;

void __call_static_initializers(void) {
    StaticInitializer *p;

    for (p = ARM9_CTOR_START; p != NULL && *p != NULL; p++) {
        (*p)();
    }
}

void __destroy_global_chain(void) {
    DestructorChain *gdc;

    while ((gdc = __global_destructor_chain) != NULL) {
        __global_destructor_chain = gdc->next;
        DTORCALL_COMPLETE(gdc->dtor, gdc->object);
    }
}
