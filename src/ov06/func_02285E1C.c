#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; s16 f20; s16 pad22; s16 f24; s16 f26; s32 f28; s32 f2c; u16 f30; u16 f32; u16 f34; s16 f36; s16 f38; } S02285E1C;
typedef struct { u8 pad0[4]; s32 f4; } E02285E1C;
extern S02285E1C *sub_0208245c(void);
extern void sub_02061ca8(u16);
extern s16 sub_02030698(s32);
extern u16 sub_02060560(u16, s16, s16, s32);
extern void sub_02066dcc(u16, s32);
extern void sub_02285f8c(void *);

void func_ov06_02285E1C(void)
{
    S02285E1C *o = sub_0208245c();
    E02285E1C *e;
    if (o->f20 > 0) {
        o->f20 = o->f20 - 1;
        return;
    }
    switch (o->f1c) {
    case 0:
        o->f26 = 0;
        o->f30 = 0xffff;
        o->f32 = 0xffff;
        o->f34 = 0xffff;
        o->f28 = 0;
        o->f36 = 0x78;
        o->f38 = 0x30;
        o->f1c = 300;
        return;
    case 300:
        if (o->f2c != o->f28) {
            o->f26 = 4;
            o->f1c = 500;
        }
        return;
    case 500:
        e = (E02285E1C *)o->f2c;
        if (o->f24 == 0) {
            if (e == 0) {
                if (o->f34 != 0xffff) {
                    sub_02061ca8(o->f34);
                    o->f34 = 0xffff;
                    o->f30 = 0xffff;
                }
            } else {
                u16 v = sub_02030698(e->f4);
                if (o->f30 != v) {
                    if (o->f34 != 0xffff) {
                        sub_02061ca8(o->f34);
                    }
                    o->f34 = sub_02060560(v, o->f36, o->f38, 0x10);
                    sub_02066dcc(o->f34, 0);
                    o->f30 = v;
                }
            }
        }
        o->f28 = o->f2c;
        o->f1c = 300;
        return;
    case 10000:
        sub_02285f8c(o);
        return;
    }
}
