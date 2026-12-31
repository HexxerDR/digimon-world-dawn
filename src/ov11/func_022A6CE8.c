#include "types.h"
#include "ov11_y.h"

typedef struct { s32 f0, f4, f8; s32 fc, f10, f14; s32 f18, f1c, f20; s32 f24, f28, f2c; u8 p30[0x30]; s32 f60, f64, f68; s32 f6c, f70, f74; } Sub;
typedef struct { u8 p0[0x28]; Sub *s; } Obj;
s32 *sub_0205adf0(s32);
s32 sub_02081f10(s32 *, s32);
s32 sub_02081e68(s32 *, s32);
s32 sub_02081fb8(s32 *, s32);

void func_ov11_022A6CE8(Obj *obj)
{
    s32 *p;

    p = sub_0205adf0(0x59);
    obj->s->f18 = sub_02081f10(&obj->s->f24, p[0]);
    obj->s->f1c = sub_02081e68(&obj->s->f28, p[1]);
    obj->s->f20 = sub_02081fb8(&obj->s->f2c, p[2]);
    p = sub_0205adf0(0x59);
    obj->s->f0 = sub_02081f10(&obj->s->fc, p[0]);
    obj->s->f4 = sub_02081e68(&obj->s->f10, p[1]);
    obj->s->f8 = sub_02081fb8(&obj->s->f14, p[2]);
    p = sub_0205adf0(0x7d);
    obj->s->f60 = sub_02081f10(&obj->s->f6c, p[0]);
    obj->s->f64 = sub_02081e68(&obj->s->f70, p[1]);
    obj->s->f68 = sub_02081fb8(&obj->s->f74, p[2]);
}
