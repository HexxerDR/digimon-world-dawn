#include "types.h"
#include "arm9_j.h"

u8 *sub_0204fbdc(u8);
void sub_0207d518(s32);
void sub_0207d4e4(s32);

void func_arm9_0205041C(u8 a, s32 b)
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
        sub_0207d518(v);
    } else {
        sub_0207d4e4(v);
    }
}
