#include "types.h"
#include "arm9_ca.h"

extern u8 *func_arm9_0202E58C(void);
extern s32 sub_020cd5f4(void);
extern u8 *func_arm9_02032AE4(s32);

void func_arm9_0202E678(s32 a, u32 mask)
{
    u8 *base;
    s32 i;
    s32 n;
    base = func_arm9_0202E58C();
    n = sub_020cd5f4();
    i = 0;
    if (n <= 0) return;
    do {
        u8 *p = func_arm9_02032AE4(((s32 *)base)[i + 20]);
        i++;
        *(u32 *)(p + 0x11c) &= ~mask;
    } while (i < n);
}
