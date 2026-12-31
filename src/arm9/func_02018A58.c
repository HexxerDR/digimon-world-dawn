#include "types.h"

s32 sub_02006b84(void);
s32 sub_02003cd0(s32);
s32 sub_02003d70(s32);
void sub_02006b98(s32);
void func_arm9_0200043C(s32);

void func_arm9_02018A58(s32 a, u32 *p)
{
    for (;;) {
        p[1] = sub_02006b84();
        p[0] = sub_02003cd0(0x27fffe8) & 0x40;
        if (p[0] != 0) {
            return;
        }
        if (sub_02003d70(a) == 0) {
            return;
        }
        sub_02006b98(p[1]);
        func_arm9_0200043C(1);
    }
}
