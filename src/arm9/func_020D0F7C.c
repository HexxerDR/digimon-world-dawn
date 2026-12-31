#include "types.h"
#include "arm9_ha.h"

extern void sub_0207ac54(s32);
extern void sub_0207ad14(s32);

void func_arm9_020D0F7C(s32 p, s32 v)
{
    if (p != 0) {
        sub_0207ac54(v);
        return;
    }
    sub_0207ad14(v);
}
