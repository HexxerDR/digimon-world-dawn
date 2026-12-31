#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0216FD60[];
void sub_02051BC4(u8 *p);

void func_arm9_02059724(void) {
    s32 i = 0;
    u8 *p = g_arm9_0216FD60;
    do {
        sub_02051BC4(p + 0x5c);
        i++;
        p += 0x220;
    } while (i < 8);
}
