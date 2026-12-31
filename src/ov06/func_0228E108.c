#include "types.h"
#include "ov06_v.h"

typedef struct { s16 x, y, w, h; } Rc0228E108;
typedef struct {
    u8 pad0[0x24]; u32 f24; u8 pad28[0xc]; s16 f34; s16 f36; u8 pad38[4]; s16 f3c; s16 f3e; u8 pad40[8];
    s32 f48; u8 pad4c[4]; s32 arr[8]; s32 f70; s32 f74; s32 f78; s32 f7c;
} S0228E108;
extern void sub_020d1348(Rc0228E108 *, s32, s32);
extern void *sub_0228c790(S0228E108 *, s32);
extern u32 sub_02030c20(void *);
extern void sub_020d1074(s32, s32, u16, u16);
extern void sub_020d1234(s32, s32);
extern void sub_020d1214(s32, s32);

void func_ov06_0228E108(S0228E108 *o)
{
    Rc0228E108 rc;
    s32 sel;
    s32 i;
    s32 b;
    s32 a;
    s32 dx;
    s32 dy;
    a = b = 0;
    dx = o->f34 - o->f3c;
    dy = o->f36 - o->f3e;
    if (o->f48 == 0) {
        return;
    }
    sel = -1;
    for (i = 0; i < o->f70; i++) {
        sub_020d1348(&rc, (o->f24 & 1) == 0, o->arr[i]);
        if (dx >= rc.x && dy >= rc.y && dx < rc.x + rc.w && dy < rc.y + rc.h) {
            sel = i;
            break;
        }
    }
    for (i = 0; i < o->f70; i++) {
        if (sub_02030c20(sub_0228c790(o, i)) & 2) {
            sub_020d1348(&rc, (o->f24 & 1) == 0, o->arr[i]);
            sub_020d1074((o->f24 & 1) == 0, o->f78, rc.x + rc.w, rc.y);
            a = 1;
        }
        if (sub_02030c20(sub_0228c790(o, i)) & 8) {
            sub_020d1348(&rc, (o->f24 & 1) == 0, o->arr[i]);
            sub_020d1074((o->f24 & 1) == 0, o->f7c, rc.x + rc.w, rc.y);
            b = 1;
        }
    }
    if (a == 0) {
        sub_020d1074((o->f24 & 1) == 0, o->f78, 999, 999);
    }
    if (b == 0) {
        sub_020d1074((o->f24 & 1) == 0, o->f7c, 999, 999);
    }
    if (o->f74 == sel) {
        return;
    }
    if (o->f74 != -1 && (sub_02030c20(sub_0228c790(o, o->f74)) & 0x10) == 0) {
        sub_020d1234((o->f24 & 1) == 0, o->arr[o->f74]);
    }
    o->f74 = sel;
    if (o->f74 == -1) {
        return;
    }
    if ((sub_02030c20(sub_0228c790(o, o->f74)) & 0x10) != 0) {
        return;
    }
    sub_020d1214((o->f24 & 1) == 0, o->arr[o->f74]);
}
