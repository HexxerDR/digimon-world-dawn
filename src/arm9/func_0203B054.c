#include "types.h"
#include "arm9_d.h"

extern void sub_0204fe74(u8, s16, s16, s32, s32, s32);
extern void sub_0204ff40(u8);
extern void sub_02051BC4(u8 *);
extern void sub_0201A154(u8 *, s32, s32);
extern u8 g_arm9_0213DC58[];

void func_arm9_0203B054(s16 idx)
{
    u8 *p = g_arm9_0213DC58 + idx * 0x218;

    if ((p[1] & 1) == 0) {
        return;
    }
    sub_0204fe74(p[0], *(s16 *)(p + 2), *(s16 *)(p + 4), 0xd, 4, 0);
    sub_0204ff40(p[0]);
    if (*(s16 *)(p + 0x42) != 0 && *(s16 *)(p + 0x44) != 0) {
        sub_02051BC4(p + 0x30);
        sub_0201A154(p + 0x30, 0, 0x28);
    }
    if (*(s16 *)(p + 0x6a) != 0 && *(s16 *)(p + 0x6c) != 0) {
        sub_02051BC4(p + 0x58);
        sub_0201A154(p + 0x58, 0, 0x28);
    }
    if (*(s16 *)(p + 0x92) != 0 && *(s16 *)(p + 0x94) != 0) {
        sub_02051BC4(p + 0x80);
        sub_0201A154(p + 0x80, 0, 0x28);
    }
    if (*(s16 *)(p + 0xba) != 0 && *(s16 *)(p + 0xbc) != 0) {
        sub_02051BC4(p + 0xa8);
        sub_0201A154(p + 0xa8, 0, 0x28);
    }
    sub_0201A154(p, 0, 0x218);
}
