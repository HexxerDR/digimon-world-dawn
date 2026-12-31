#include "types.h"
#include "arm9_ha.h"

void sub_0207d390(s32);
void sub_0207d400(s32);

void func_arm9_020D10E8(s32 a, s32 b)
{
    if (a != 0) {
        sub_0207d390(b);
        return;
    }
    sub_0207d400(b);
}
