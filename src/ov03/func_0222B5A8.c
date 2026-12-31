#include "types.h"

/* Thumb. Allocates via the function pointer at 0x022524B4 (size = a * b), clears the block when non-NULL. */
extern u32 data_022524B4[];
extern void func_0201A154(void *dst, s32 val, u32 size);

void *func_ov03_0222B5A8(u32 a, u32 b) {
    u32 size = a * b;
    void *p = ((void *(*)(u32))data_022524B4[0])(size);
    if (p != NULL) {
        func_0201A154(p, 0, size);
    }
    return p;
}
