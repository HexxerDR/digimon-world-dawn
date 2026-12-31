#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0213D300[];
extern u8 *sub_02032BA4(s32);

s32 func_arm9_020346C8(s32 a, s32 b)
{
    s32 *p;
    u8 *q;
    u16 v;
    s32 r;
    if (a < 0 || a >= 0x28) {
        return 0xffff;
    }
    if (b < 0 || b >= 4) {
        return 0;
    }
    if ((g_arm9_0213D300[a] & (1 << b)) == 0) {
        return 0xffff;
    }
    p = sub_02032B4C(a);
    if (p == 0) {
        return 0x205;
    }
    q = sub_02032BA4(p[1]);
    if (q == 0) {
        return 0x205;
    }
    v = *(u16 *)(q + 0x30 + b * 2);
    r = 0xffff;
    if (v != 0xffff) {
        r = v;
    }
    return r;
}
