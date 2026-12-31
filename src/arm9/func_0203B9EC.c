#include "types.h"

extern u8 g_arm9_0213D91C[];
extern void sub_0204fe74(u8, s16, s16, s32, s32, s32);
extern void sub_0204ff40(u8);
extern void sub_02051BC4(u8 *);
extern void sub_0201A154(u8 *, s32, s32);

void func_arm9_0203B9EC(s16 idx)
{
    u8 *p = g_arm9_0213D91C + idx * 0x114;

    if ((p[1] & 1) == 0) {
        return;
    }
    sub_0204fe74(p[0], *(s16 *)(p + 2), *(s16 *)(p + 4), 10, 4, 0);
    sub_0204ff40(p[0]);
    if (*(s16 *)(p + 0x32) != 0 && *(s16 *)(p + 0x34) != 0) {
        sub_02051BC4(p + 0x20);
        sub_0201A154(p + 0x20, 0, 0x28);
    }
    if (*(s16 *)(p + 0x5a) != 0 && *(s16 *)(p + 0x5c) != 0) {
        sub_02051BC4(p + 0x48);
        sub_0201A154(p + 0x48, 0, 0x28);
    }
    sub_0201A154(p, 0, 0x114);
}
