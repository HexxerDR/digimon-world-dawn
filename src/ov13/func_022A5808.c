#include "types.h"
#include "ov13_m.h"

typedef struct {
    u16 a;
    s32 b;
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
} S22A5808;

s8 sub_0204e95c(s32, s32, s8);
u8 sub_0204f510(S22A5808 *);
void sub_022a5f00(u8 *, s32, s32);

void func_ov13_022A5808(u8 *param_1, s32 param_2, s32 param_3)
{
    S22A5808 s;
    s8 *base;
    s32 idx;
    s32 t;
    u16 fl = *(u16 *)(param_1 + 0xa2);
    if (param_3 == 0) {
        if (fl & 1) {
            return;
        }
        fl = fl | 1;
        idx = 0;
        t = 0;
        *(u16 *)(param_1 + 0xa2) = fl;
    } else {
        if (fl & 2) {
            return;
        }
        fl = fl | 2;
        *(u16 *)(param_1 + 0xa2) = fl;
        idx = 1;
        t = 0;
    }
    base = (s8 *)(param_1 + 0x98);
    base[idx] = sub_0204e95c(0x66, -1, t);
    s.a = 1;
    s.b = (s16)(param_3 * 0xf + 1);
    s.c = 4;
    s.d = base[idx];
    s.e = 0;
    s.f = 0;
    s.g = 0xf;
    s.h = 0x10;
    s.i = s.j = 0;
    s.k = 0xf0;
    s.l = 0;
    s.m = 0xffff;
    s.n = 0;
    (param_1 + idx)[0x92] = sub_0204f510(&s);
    sub_022a5f00(param_1, param_2, param_3);
}
