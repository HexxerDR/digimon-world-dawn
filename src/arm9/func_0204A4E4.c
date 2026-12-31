#include "types.h"
#include "arm9_ca.h"

void func_arm9_0204A4E4(s32 n)
{
    if (n == 0) {
        sub_020027a0();
        return;
    }
    if (n == 1) {
        sub_0200274c();
        return;
    }
    if (n == 2) {
        sub_02002640();
        return;
    }
    if (n != 3) {
        return;
    }
    sub_02002534();
}
