#include "types.h"

s32 func_02227EC4(u16 v);
void func_02228010(void *a, void *b, s32 n);

s32 func_ov03_02228B40(u8 *a, u8 *out)
{
    u8 *p = a + 6;
    s32 n;
    u8 ch;
    u16 nx;

    while (1) {
        n = func_02227EC4(*(u16 *)(p + 2));
        ch = p[0];
        switch (ch) {
        case 0x30:
        case 0x40:
            if ((u32)n > 0x40) {
                return -1;
            }
            break;
        case 0x35:
        case 0x45:
            if ((u32)n > 0x21) {
                return -1;
            }
            break;
        default:
            break;
        }
        switch (ch) {
        case 0x30:
        case 0x40:
            func_02228010(out + 0x30, p + 6, n);
            *(s32 *)(out + 4) = n;
            break;
        case 0x35:
        case 0x45:
            if (n != 0) {
                u8 *q = p + (n - 1);
                if (q[6] != 0) {
                    return -1;
                }
            }
            func_02228010(out + 8, p + 6, n);
            break;
        default:
            return -1;
        }
        nx = *(u16 *)(p + 4);
        if (nx != 0) {
            p = a + 6 + func_02227EC4(nx);
        } else {
            return 0;
        }
    }
}
