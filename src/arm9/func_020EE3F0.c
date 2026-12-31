#include "types.h"

void sub_020502c4(u8, s8);
void sub_0204f99c(s32 a);

void func_arm9_020EE3F0(u8 *p)
{
    s32 i;
    s8 *q;

    for (i = 0; i < 2; i++) {
        q = (s8 *)(p + i);
        if (q[0x34] >= 0) {
            sub_020502c4(p[0x33], q[0x34]);
            q[0x34] = -1;
        }
    }
    if (p[0x33] != 0xff) {
        sub_0204f99c(p[0x33]);
        p[0x33] = 0xff;
    }
}
