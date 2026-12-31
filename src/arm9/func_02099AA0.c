#include "types.h"

s32 sub_0201de44(s32 a, void *b);
void func_arm9_02005B98(u8 *p);
void sub_02005b28(u8 *p);
u32 sub_0201db5c(u8 *p);
s32 sub_0201fb80(char *p);
extern s32 data_021297B0[];
extern s32 data_02129968[];
extern s32 data_021297CC[];

s32 func_arm9_02099AA0(u8 *self)
{
    s32 *q;
    s32 base;
    s32 t;
    s32 t2;
    s32 r7;
    s8 ch;
    u8 *p;

    q = (s32 *)(self + 0x1a04);
    base = q[0];
    if (sub_0201de44(base, data_021297B0) == 0) {
        return 0;
    }
    base = sub_0201de44(base, data_021297B0) + 4;
    func_arm9_02005B98(self + 0x1a14);
    *(s32 *)(self + 0x1a30) = q[1] - base;
    sub_02005b28(self + 0x1a14);
    t = sub_0201de44(q[0], data_02129968);
    if (t == 0) {
        return 1;
    }
    t2 = (s32)sub_0201db5c((u8 *)data_02129968);
    r7 = t + t2;
    p = (u8 *)sub_0201de44(r7, data_021297CC);
    ch = *(s8 *)p;
    *p = 0;
    func_arm9_02005B98(self + 0x1a14);
    *(s32 *)(self + 0x1a2c) = sub_0201fb80((char *)r7);
    sub_02005b28(self + 0x1a14);
    *p = ch;
    return 1;
}
