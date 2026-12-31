#include "types.h"
#include "arm9_j.h"

extern u16 g_arm9_02134A58[];

void func_arm9_0202A7A0(void) {
    s32 i = 0;
    u16 *p = g_arm9_02134A58;
    do {
        i = i + 1;
        *p = 0;
        p += 6;
    } while (i < 0x20);
}
