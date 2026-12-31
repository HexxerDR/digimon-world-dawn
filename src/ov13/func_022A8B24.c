#include "types.h"
#include "ov13_m.h"

typedef struct {
    u16 a;
    s32 b;
    u32 c;
    u8 d;
    s32 e;
    u32 f;
    u32 g;
    u32 h;
    u16 i;
    u16 j;
    u16 k;
    u16 l;
    u16 m;
    u32 n;
} S22A590C;

s8 sub_0204e8d4(s32, s32, s8);
u8 sub_0204f510(S22A590C *);
void sub_022a905c(u8 *, s32);

void func_ov13_022A8B24(u8 *param_1, s32 param_2)
{
    S22A590C s;
    s8 *base;
    s32 idx;
    s32 t;
    u16 fl = *(u16 *)(param_1 + 0xa2);
    if (param_2 == 0) {
        if (fl & 4) {
            return;
        }
        fl = fl | 4;
        *(u16 *)(param_1 + 0xa2) = fl;
        idx = 2;
        t = 0;
    } else {
        if (fl & 8) {
            return;
        }
        fl = fl | 8;
        *(u16 *)(param_1 + 0xa2) = fl;
        idx = 3;
        t = 0;
    }
    base = (s8 *)(param_1 + 0x98);
    base[idx] = sub_0204e8d4(0x68, -1, t);
    s.a = 0;
    s.b = (s16)(param_2 * 0xf + 1);
    s.c = 5;
    s.d = base[idx];
    s.e = (s16)(param_2 * 0xf + 1);
    s.f = 0x12;
    s.g = param_2 * 2 + 0xe;
    s.h = param_2 * 2 + 0xc;
    s.i = s.j = 0;
    if (param_2 == 0) {
        s.k = 0xffff;
        s.l = 0x150;
    } else {
        s.k = 0x10a;
        s.l = 0;
    }
    s.m = 0xffff;
    s.n = 0;
    (param_1 + idx)[0x92] = sub_0204f510(&s);
    sub_022a905c(param_1, param_2);
}
