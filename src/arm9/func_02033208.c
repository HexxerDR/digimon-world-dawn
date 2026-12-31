#include "types.h"
#include "arm9_j.h"

s32 sub_020330f0(s32);
void func_arm9_0202EA00(s32 a);

void func_arm9_02033208(s32 a)
{
    if (a < 0x41) {
        return;
    }
    if (a >= 0x1f5) {
        return;
    }
    if (sub_020330f0(a) != 0) {
        return;
    }
    func_arm9_0202EA00(a + 0x59b);
}
