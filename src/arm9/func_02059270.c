#include "types.h"
#include "arm9_j.h"
void sub_0207D260(s32 a, u16 b);
void sub_0207D298(s32 a, u16 b);
void func_arm9_02059270(u8 *o) {
    if (*(s32 *)(o + 0xc) < 0x80) {
        sub_0207D260(*(s32 *)(o + 0xc), o[0x28]);
        return;
    }
    sub_0207D298(*(s32 *)(o + 0xc) - 0x80, o[0x28]);
}
