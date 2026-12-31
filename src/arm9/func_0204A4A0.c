#include "types.h"
#include "arm9_ca.h"

void func_arm9_0204A4A0(s32 n)
{
    if (n == 0) {
        sub_020027c0();
        return;
    }
    if (n == 1) {
        sub_0200276c();
        return;
    }
    if (n == 2) {
        sub_020026c0();
        return;
    }
    if (n != 3) {
        return;
    }
    sub_020025b4();
}
