#include "types.h"

s32 sub_02008e30(s32, s32, s32);
void func_arm9_0200043C(s32);

void func_arm9_02010050(s32 a, s32 b)
{
    s32 unused;

    if (sub_02008e30(0xe, a, 0) == 0) {
        return;
    }
    do {
        func_arm9_0200043C(b);
    } while (sub_02008e30(0xe, a, 0) != 0);
}
