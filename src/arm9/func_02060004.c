#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02060024(void);

void func_arm9_02060004(s32 a, s32 b) {
    u8 *p = (u8 *)func_arm9_02060024();
    if (p != NULL) {
        *(s32 *)(p + 0x28) = b;
        p[0x49] = 1;
    }
}
