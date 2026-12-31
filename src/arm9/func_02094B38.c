#include "types.h"

extern s32 sub_02083C74(void);
extern s32 sub_02094974(u8 *p);
extern s32 sub_02094958(u8 *p);
extern void sub_0208403C(u8 *a, u8 *b, s32 c);
extern unsigned long long sub_02006490(void);

s32 func_arm9_02094B38(u8 *p) {
    u8 *r5;
    s32 s;
    s32 q;
    u8 v;
    s32 t;
    s32 r4;
    unsigned long long w;
    s = sub_02083C74();
    r5 = p + 0x470 + p[0xd13] * 0xc0;
    if (s == 3) {
        r4 = sub_02094974(p);
        p[0xd15] = p[0xd15] + 1;
        v = p[0xd15];
        if (v > 3) {
            p[0xd15] = 0;
            *(u8 *)(p + p[0xd13] * 4 + 0x444) = 1;
            return 9;
        }
        if (v == 1) {
            goto e8;
        }
        t = p[0xd14];
        if (t == 1) {
            p[0xd0b] = (u8)(p[0xd0b] & ~0xc);
            goto e8;
        }
        if (t == 2) {
            p[0xd15] = 0;
            *(u8 *)(p + p[0xd13] * 4 + 0x444) = 3;
            return 9;
        }
        if (t == 3) {
            p[0xd15] = 0;
            *(u8 *)(p + p[0xd13] * 4 + 0x444) = 4;
            return 9;
        }
        if (v == 3) {
            p[0xd0b] = (u8)(p[0xd0b] & ~0xc);
        }
    e8:
        q = sub_02094958(p);
        sub_0208403C(r5, p + 0xcb8, r4 | q);
        goto ret8;
    }
    if (s != 9) {
        goto ret8;
    }
    p[0xd15] = 0;
    {
        w = sub_02006490();
        *(u32 *)(p + 0xcb0) = (u32)w;
        *(u32 *)(p + 0xcb4) = (u32)(w >> 32);
        return 10;
    }
    ret8:
    return 8;
}

