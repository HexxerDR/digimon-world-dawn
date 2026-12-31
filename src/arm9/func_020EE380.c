#include "types.h"

void sub_02061ca8(s32);
void sub_020502c4(u8, s8);
void sub_0204f99c(s32 a);

void func_arm9_020EE380(u8 *p)
{
    s32 i;
    s8 *q;

    if (*(s32 *)(p + 0x24) != -1) {
        sub_02061ca8(*(s32 *)(p + 0x24));
        *(s32 *)(p + 0x24) = -1;
    }
    for (i = 0; i < 6; i++) {
        q = (s8 *)(p + i);
        if (q[0x28] >= 0) {
            sub_020502c4(p[0x32], q[0x28]);
            q[0x28] = -1;
        }
    }
    if (p[0x32] != 0xff) {
        sub_0204f99c(p[0x32]);
        p[0x32] = 0xff;
    }
}
