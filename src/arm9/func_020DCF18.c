#include "types.h"
#include "arm9_d.h"

extern s32 sub_02096f9c(void *);
extern void sub_02007528(void *, s32, s32);
extern void sub_020075bc(u8 *, void *, s32);
extern void sub_020dca24(u8 *, u8 *);
extern s32 sub_02096b30(void *, void *);
extern void sub_020dcde4(u8 *, s32);

void func_arm9_020DCF18(u8 *o)
{
    u8 *base;
    u8 buf[12];
    s32 i;
    s32 k;
    s32 done;
    u8 *p;
    u8 *d;
    u8 *pp;
    u8 *q;
    u8 *s;

    i = 0;
    p = o + 0x40;
    d = o + 0x100;
    do {
        if (sub_02096f9c(p) == 0) {
            sub_02007528(d, 0, 0x10);
        }
        i++;
        p += 0xc;
        d += 0x10;
    } while (i < 0x10);
    done = 0;
    i = 0;
    s = o + 0x100;
    pp = o + 0x40;
    q = o + 0x40;
    base = o + 0x40;
    while (i < 0x10 && !done) {
        if (sub_02096f9c(pp) == 0) {
            for (k = i + 1; k < 0x10; k++) {
                if (sub_02096f9c(pp) == 1) {
                    sub_020075bc(base + k * 0xc, q, 0xc);
                    d = o + 0x100 + k * 0x10;
                    sub_020075bc(d, s, 0x10);
                    sub_02007528(d, 0, 0x10);
                    o[0x200] = 1;
                    k = 0x11;
                }
            }
            if (k == 0x10) {
                done = 1;
            }
        }
        pp += 0xc;
        q += 0xc;
        s += 0x10;
        i++;
    }
    sub_020dca24(o, buf);
    i = 0;
    do {
        if (sub_02096b30(o + 0x40 + i * 0xc, buf) == 1) {
            sub_020dcde4(o, i);
            i = 0x10;
            o[0x200] = 1;
        }
        i++;
    } while (i < 0x10);
}
