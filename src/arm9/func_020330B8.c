#include "types.h"
#include "arm9_j.h"

extern void sub_0203315c(s32);

void func_arm9_020330B8(s32 a)
{
    if (a < 0x41) {
        return;
    }
    if (a >= 0x1f5) {
        return;
    }
    func_arm9_0202EA00(a + 0x78f);
    sub_0203315c(a);
}
