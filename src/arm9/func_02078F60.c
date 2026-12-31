#include "types.h"

typedef struct {
    u32 lo : 20;
    u32 f : 10;
    u32 hi : 2;
} Cb02078F60Obj;

Cb02078F60Obj *sub_02033c34(s32);
void sub_0207c078(s32, s8, s32);

void func_arm9_02078F60(s32 a)
{
    Cb02078F60Obj *p;
    s32 n;

    p = sub_02033c34(a);
    n = p->f - 1;
    if (n < 0) {
        n = 0;
    }
    p->f = n;
    sub_0207c078(2, (s8)(n % 10), -1);
    sub_0207c078(1, (s8)((n % 100) / 10), -1);
    sub_0207c078(0, (s8)((n % 1000) / 100), -1);
}