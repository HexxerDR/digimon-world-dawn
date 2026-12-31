#include "types.h"
#include "arm9_bb.h"

typedef struct {
    s16 x;
    s16 y;
} XY;

extern s32 sub_02049800(u8 *);
extern void sub_0207ed64(s16 *, s16 *, s32, s32);
extern void sub_0207edac(s16 *, s16 *, s32, s32);
extern s16 *sub_0207c2f4(s32);
extern s16 *sub_0207c338(s32);
extern void sub_0202bdec(s16, XY *, u8 *);
extern void func_arm9_0203EC50(u8 *);

void func_arm9_02044568(u8 *p)
{
    s16 a[2];
    s16 b[2];
    XY v[6];
    u32 fl;
    s16 *t;
    s32 i;

    v[1].x = sub_02049800(p);
    v[1].y = sub_02049800(p);
    v[2].x = sub_02049800(p);
    v[2].y = sub_02049800(p);
    fl = sub_02049800(p);
    if (*(u16 *)(p + 0x20) != 0xffff) {
        sub_0207ed64(a, b, 0, 0);
        t = sub_0207c2f4(*(u16 *)(p + 0x20));
    } else {
        if (*(u16 *)(p + 0x22) == 0xffff) {
            return;
        }
        sub_0207edac(a, b, 0, 0);
        t = sub_0207c338(*(u16 *)(p + 0x22));
    }
    for (i = 0; i < 2; i++) {
        if (v[i].x >= 10000 && v[i].x <= 12000) {
            v[i].x = v[i].x - a[1] - 11000;
        }
        if (v[i].y >= 10000 && v[i].y <= 12000) {
            v[i].y = v[i].y - b[1] - 11000;
        }
    }
    v[0].x = t[1];
    v[0].y = t[3];
    if (fl & 0x100) {
        v[1].x = v[1].x + t[1];
        v[1].y = v[1].y + t[3];
    }
    if (fl & 0x200) {
        v[2].x = v[2].x + t[1];
        v[2].y = v[2].y + t[3];
    }
    sub_0202bdec(fl & 0xff, v, p + 0x24);
    *(u16 *)p = *(u16 *)p | 0xc;
    func_arm9_0203EC50(p);
}
