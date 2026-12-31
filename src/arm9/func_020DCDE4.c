#include "types.h"
#include "arm9_cb.h"

extern void sub_0209fb64(void *);
typedef struct { u8 x[0xc]; } A020DCDE4;

void func_arm9_020DCDE4(u8 *o, s32 i)
{
    u8 *b;
    u8 *a;
    u8 *p;
    u8 *q;
    s32 n;

    if (i < 0) {
        return;
    }
    if (i >= 16) {
        return;
    }
    sub_0209fb64(((A020DCDE4 *)(o + 0x40)) + i);
    if (i < 15) {
        a = o + 0x40;
        p = a + i * 0xc;
        b = o + 0x100;
        q = b + i * 0x10;
        do {
            n = i + 1;
            sub_020075bc(a + n * 0xc, p, 0xc);
            sub_020075bc(b + n * 0x10, q, 0x10);
            i++;
            p += 0xc;
            q += 0x10;
        } while (i < 15);
    }
    sub_0209fb64(o + 0x40 + i * 0xc);
    sub_02007528(o + 0x100 + i * 0x10, 0, 0x10);
    o[0x200] = 1;
}


