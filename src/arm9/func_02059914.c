#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0216FD60[];
s32 sub_0205A360(void);

void func_arm9_02059914(u8 v) {
    u8 *p = g_arm9_0216FD60 + sub_0205A360() * 0x220;
    p[1] = v;
    p[6] = 0xff;
}
