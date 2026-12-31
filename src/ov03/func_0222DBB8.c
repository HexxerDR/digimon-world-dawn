#include "types.h"

s32 func_0222DEDC(void *p, s32 *a, s32 *b);
void func_0222CD5C(void *p, s32 r, s32 b, s32 c, s32 d);
void func_0201A0E8(void *p, s32 r, s32 b);

s32 func_ov03_0222DBB8(void *p0, s32 p1, void *p2, s32 p3)
{
    s32 a;
    s32 b;
    s32 ret;

    ret = func_0222DEDC(p0, &a, &b);
    if (ret == 0) {
        return 0;
    }
    if (a != p1) {
        return 0;
    }
    if (p3 != 0) {
        func_0222CD5C(p2, ret, b, p3, 0x10);
        b -= 8;
    } else {
        func_0201A0E8(p2, ret, b);
    }
    return b;
}
