#include "types.h"
#include "arm9_ha.h"

s32 sub_02006b84(void);
void sub_02006b98(s32);

void func_arm9_020DD33C(s32 a, s32 v)
{
    s32 r;
    if (v == 0) {
        return;
    }
    r = sub_02006b84();
    sub_020dbe10(v);
    sub_02006b98(r);
}
