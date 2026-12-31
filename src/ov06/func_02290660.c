#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x20]; s32 f20; s32 f24; u8 pad28[0x28]; s32 f50; s32 f54; s32 f58; s32 f5c; s32 f60; } S02290660;
extern void sub_02290834(S02290660 *);
extern s16 *sub_020cea84(s32);
extern void sub_020ceab4(s32, s16 *);
extern s32 sub_02060560(u16, s16, s16, u16);
extern void sub_02066dcc(s32, s32);
extern void sub_02066f3c(s32, u16);
extern s32 sub_020ce9c4(s32);
extern s32 sub_020ceb60(s32);
extern s32 sub_0207a944(u16, s16, s16, u16, u16);
extern void sub_0207d260(s32, u16);
extern void sub_0207d320(s32, u16);

void func_ov06_02290660(S02290660 *o, s32 idx)
{
    s16 *p;
    s16 xy[2];
    if (o->f50 == idx) {
        return;
    }
    sub_02290834(o);
    if (idx < 0) {
        return;
    }
    p = sub_020cea84(idx);
    sub_020ceab4(idx, xy);
    if (p[0] != -1) {
        o->f54 = sub_02060560(p[0], xy[0] + 0x78, xy[1] + 0x8c, o->f24 + 2);
        sub_02066dcc(o->f54, 0);
        sub_02066f3c(o->f54, 0x40);
    }
    if (p[1] != -1) {
        o->f58 = sub_02060560(p[1], xy[0] + 0x78, xy[1] + 0x8c, o->f24 + 3);
        sub_02066dcc(o->f58, 0);
        sub_02066f3c(o->f58, 0x3c);
    }
    {
        s32 r = sub_020ce9c4(idx);
        if ((r != 0x2f) & (r != -1)) {
            s32 q = sub_020ceb60(r);
            o->f5c = sub_0207a944(0x25b, 0x80, 0x68, o->f20, 0);
            sub_0207d260(o->f5c, 0);
            sub_0207d320(o->f5c, 1);
            o->f60 = sub_0207a944(q, 0xe0, 0x9a, o->f20 + 1, 0);
            sub_0207d260(o->f60, 0);
            sub_0207d320(o->f60, 0);
        }
    }
    o->f50 = idx;
}
