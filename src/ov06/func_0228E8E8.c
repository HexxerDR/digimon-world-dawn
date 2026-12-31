#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; s32 f20; s32 f24; s32 f28; s32 f2c; u8 pad30[0xc]; u32 f3c; } Obj0228E8E8;
extern u8 g_022983b8[];
extern u8 g_02298418[];
extern s32 sub_020cf314(void *, s32, s32, s32);
extern void sub_020cf668(s32, void *);
extern s32 sub_0228ef6c(s32);
extern void sub_0204ef08(s32, s32, s32);

void func_ov06_0228E8E8(Obj0228E8E8 *o, s32 arg)
{
    u32 t;
    s32 m;
    o->f1c = 0;
    o->f20 = sub_020cf314(g_022983b8, 6, arg, 1);
    sub_020cf668(o->f20, g_02298418);
    t = o->f3c & 0xffff0000;
    switch (t) {
    case 0:
        o->f24 = 0;
        break;
    case 0x10000:
        o->f24 = 1;
        break;
    case 0x20000:
        o->f24 = 2;
        break;
    }
    if (o->f24 > 3) {
        o->f24 = 3;
    } else if (o->f24 < 0) {
        o->f24 = 0;
    }
    o->f28 = o->f3c & 0xffff;
    m = sub_0228ef6c(o->f24);
    o->f2c = m;
    if (o->f28 > m) {
        o->f28 = m;
    } else if (o->f28 < 0) {
        o->f28 = 0;
    }
    sub_0204ef08(0, -1, 0xe);
    o->f3c = -1;
}
