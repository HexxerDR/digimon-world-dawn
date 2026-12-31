#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0213E2A8[];

void func_arm9_0203DB5C(void) {
    s32 i = 0;
    u16 *p = (u16 *)g_arm9_0213E2A8;
    do {
        *p = 0xFFFF;
        p = p + 0x15;
        i = i + 1;
    } while (i < 8);
}
