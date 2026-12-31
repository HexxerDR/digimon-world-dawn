#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0205871C[];

u8 *sub_02082320(void *p, s32 n);

void func_arm9_02047DF8(void) {
    u8 *p = sub_02082320(g_arm9_0205871C, 0x118);
    *(s32 *)(p + 0x1C) = 0;
    *(s32 *)(p + 0x20) = 0;
}
