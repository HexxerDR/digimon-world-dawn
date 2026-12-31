#include "types.h"

void sub_0204f99c(s32 a);
void sub_0204f384(s32 a);

void func_arm9_020EE344(u8 *p)
{
    if (p[0x31] != 0xff) {
        sub_0204f99c(p[0x31]);
        p[0x31] = 0xff;
    }
    if ((s8)p[0x30] >= 0) {
        sub_0204f384((s8)p[0x30]);
        ((s8 *)p)[0x30] = -1;
    }
}
