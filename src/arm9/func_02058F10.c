#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_02058E64(void);

void func_arm9_02058F10(void) {
    u32 *p = (u32 *)func_arm9_02058E64();
    if (p != 0) {
        u32 v = *p;
        v = v | 0x80000;
        *p = v;
        if ((v & 0x40000) != 0) {
            v = v & ~0x40000;
            *p = v;
        }
    }
}
