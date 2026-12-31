#include "types.h"
#include "arm9_j.h"

extern u8 *func_arm9_02058E64(void);
extern s32 sub_0207c2f4(void);
extern s32 sub_0207c338(s32);

s32 func_arm9_0205911C(s32 a)
{
    u8 *p;
    s32 v;
    p = func_arm9_02058E64();
    if (p == 0) {
        return 0;
    }
    v = *(s32 *)(p + 0xc);
    if (a < 0x80) {
        return sub_0207c2f4();
    }
    return sub_0207c338(v - 0x80);
}
