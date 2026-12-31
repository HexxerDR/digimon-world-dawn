#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_02058E64(void);

void func_arm9_02059074(s32 a, u8 b) {
    u32 *p = (u32 *)func_arm9_02058E64();
    *(u8 *)((u8 *)p + 0x29) = b;
    *p |= 0x4000000;
}
