#include "types.h"

extern u8 data_0225154C[];

s32 func_02228004(void *p, s32 v, s32 n);
s32 func_02227EC4(u16 v);
void func_02228010(void *a, void *b, s32 n);
s32 func_02228D74(void *p, s32 n);
s32 func_02227EDC(s32 v);

s32 func_ov03_02228D98(u8 *a, u8 *out)
{
    u8 *cur;
    s32 n;
    u8 ch;
    u16 nx;

    func_02228004(out, 0, 0x104);
    cur = a;
    while (1) {
        n = func_02227EC4(*(u16 *)(cur + 2));
        if (n <= 0) {
            return -1;
        }
        ch = cur[0];
        switch (ch) {
        case 0:
            func_02228010(out, cur + 6, n);
            break;
        case 1:
            func_02228010(out + 0x80, cur + 6, n);
            break;
        case 2:
            func_02228010(out + 0x100, cur + 6, n);
            break;
        case 3:
        case 4:
            if (func_02227EC4(cur[6]) <= 0) {
                return -2;
            }
            break;
        case 5:
            *(s32 *)(data_0225154C + 0x10) = func_02227EDC(func_02228D74(cur + 6, n));
            break;
        case 6:
            *(s32 *)(data_0225154C + 0x14) = func_02227EDC(func_02228D74(cur + 6, n));
            break;
        default:
            return -1;
        }
        nx = *(u16 *)(cur + 4);
        if (nx == 0) {
            break;
        }
        cur = a + func_02227EC4(nx);
    }
    return 0;
}
