#include "types.h"
#include "arm9_j.h"

u8 *sub_0204fbdc(u8);
void sub_0207ad14(s32);
void sub_0207ac54(s32);

void func_arm9_020502C4(u8 a, s32 b)
{
    u8 *p;
    u8 v;
    p = sub_0204fbdc(a);
    if (p == 0) {
        return;
    }
    v = (p + b)[0x2e];
    if (v == 0xff) {
        return;
    }
    if (*(u16 *)p & 1) {
        sub_0207ad14(v);
    } else {
        sub_0207ac54(v);
    }
}
