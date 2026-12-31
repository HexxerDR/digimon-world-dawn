#include "types.h"
#include "arm9_j.h"

s16 sub_020497b0(u8 *, s16);
extern u8 g_arm9_021387C8[];

void func_arm9_02045ED8(u8 *p)
{
    u8 *n;
    s16 v;
    v = sub_020497b0(p, *(s16 *)(*(u8 **)(p + 0x18) + 2));
    if (g_arm9_021387C8[0xa28] >= v) {
        n = *(u8 **)(p + 0x18) + 4;
    } else {
        n = *(u8 **)(p + 0x18);
        n = n + *(u16 *)n * 2;
    }
    *(u8 **)(p + 0x18) = n;
}
