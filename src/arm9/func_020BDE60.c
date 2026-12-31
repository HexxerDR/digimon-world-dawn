#include "types.h"

extern u8 data_0212CCC8[];
extern u8 data_0212CCD0[];

void sub_02019ad4(void *, void *, s32, s32);
void sub_020c1470(void *);

s32 func_arm9_020BDE60(void *obj, s32 a1, s32 a2, s32 a3, s32 flag, s32 *res)
{
    u8 *o;
    s32 (*fn)(void *, s32, s32, s32, s32);

    *res = 0;
    o = (u8 *)obj;
    if (o == 0) {
        sub_02019ad4(data_0212CCC8, data_0212CCD0, 0, 0x197);
    }
    if (o == 0) {
        return 1;
    }
    if (*(u32 *)(o + 0x30) == 0) {
        return 1;
    }
    if (flag == 0 || a3 == 0) {
        a3 = 0;
        flag = 0;
    }
    (*(u32 *)(o + 0x1c))++;
    fn = (s32 (*)(void *, s32, s32, s32, s32)) * (u32 *)(o + 0x30);
    *res = fn(obj, a1, a2, a3, flag);
    (*(u32 *)(o + 0x1c))--;
    if (*(u32 *)(o + 0x14) != 0 && *(u32 *)(o + 0x1c) == 0) {
        sub_020c1470(obj);
        return 0;
    }
    return 1;
}
