#include "types.h"

extern u8 data_022502A0[];
extern struct { u8 pad[0xc]; s32 flags; } data_0225154C;

s32 func_02227EC4(u16 v);
s32 func_02228C10(void *a, void *b);
s32 func_02228B40(void *a, void *b);
s32 func_02228AFC(void *a, void *b);

s32 func_ov03_022289D8(s32 k, u8 *p, s32 n, u8 *q, u8 *e5)
{
    u8 *cur = p;
    s32 flags = 0;
    u8 *rec;
    u8 *sub;
    u8 *e8;
    s32 size;
    s32 step;
    s32 r;

    if (n <= 0) {
        return -2;
    }
    do {
        rec = cur;
        if (rec[0] == data_022502A0[k]) {
            goto found;
        }
        step = func_02227EC4(*(u16 *)(cur + 2)) + 4;
        cur += step;
        n -= step;
    } while (n > 0);
    return -4;
found:
        {
            cur = rec + 4;
            size = func_02227EC4(*(u16 *)(rec + 2));
            sub = q + k * 0x350;
            e8 = e5 + ((k + 3) << 7);
            do {
                switch (cur[0]) {
                case 3:
                    r = func_02228C10(cur, sub + 8);
                    flags |= 1;
                    break;
                case 4:
                    r = func_02228C10(cur, sub + 0x138);
                    flags |= 2;
                    break;
                case 5:
                    r = func_02228B40(cur, sub + 0x268);
                    flags |= 4;
                    break;
                case 6:
                    r = func_02228B40(cur, sub + 0x2d8);
                    flags |= 8;
                    break;
                case 10:
                    r = func_02228AFC(cur, e8);
                    break;
                default:
                    r = -3;
                    break;
                }
                if (r != 0) {
                    return r;
                }
                step = func_02227EC4(*(u16 *)(cur + 2)) + 4;
                cur += step;
                size -= step;
            } while (size > 0);
            data_0225154C.flags |= flags;
            return 0;
        }
}
