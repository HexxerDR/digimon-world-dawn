#include "types.h"
#include "ov13_m.h"

typedef struct {
    u16 a;
    u32 b;
    u32 c;
    u8 d;
    u32 e;
    u32 f;
    u32 g;
    u32 h;
    u16 i;
    u16 j;
    u16 k;
    u16 l;
    u16 m;
    u32 n;
} S22A570C;

s8 sub_0204e95c(s32, s32, s8);
u8 sub_0204f510(S22A570C *);
void sub_0204fe74(u8, s32, s32, s32, s32, s32);
void sub_02051724(u8, s32, s32, s32, s32, s32, s32, s32, s32);

void func_ov13_022A570C(u8 *param_1, s32 p2, s32 p3, s32 p4)
{
    S22A570C s;
    if (!(*(u16 *)(param_1 + 0xa2) & 0x20)) {
        *(u16 *)(param_1 + 0xa2) = *(u16 *)(param_1 + 0xa2) | 0x20;
        ((s8 *)param_1)[0x9d] = sub_0204e95c(0x97, -1, 6);
        s.a = 1;
        s.b = 1;
        s.c = 1;
        s.d = ((s8 *)param_1)[0x9d];
        s.e = 0xe;
        s.f = 0x2d;
        s.g = 0x12;
        s.h = 2;
        s.i = s.j = 0;
        s.k = 0x14;
        s.l = 0;
        s.m = 0xffff;
        s.n = 0;
        param_1[0x97] = sub_0204f510(&s);
        sub_0204fe74(param_1[0x97], -1, -1, -1, -1, 0xffff);
        sub_02051724(param_1[0x97], 1, 0, 9, 2, *(s32 *)(param_1 + 0x5c) + 8, 0, 2, 0x80);
    }
}
