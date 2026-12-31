#include "types.h"
#include "ov07_oc.h"

typedef struct {
    s32 f00;
    u16 f04;
    u16 f06;
    u16 f08;
    u16 f0a;
    u16 f0c;
    u16 f0e;
    u16 f10;
    s16 f12;
    s16 f14;
    u16 f16;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
} Obj02293420;

typedef struct {
    u8 pad0[0x50];
    s32 w50;
    s32 w54;
    s32 w58;
    s16 h5c;
} Self02293420;

void sub_02033f00(s32 *, s32 *, s32 *);
s32 sub_0204a05c(s32);
u16 *sub_0203d86c(s32, s32, s32, s32);
s32 sub_0203db84(s16, s32);
s32 sub_0203df2c(s32);
s32 sub_0203c5e8(s32);
void sub_02051330(Obj02293420 *);
u16 sub_02052e94(Obj02293420 *, s32);
void sub_02052474(s32, s32, Obj02293420 *);

void func_ov07_02293420(Self02293420 *s)
{
    Obj02293420 o;
    s32 a;
    s32 b;
    s32 c;
    s32 t;
    s32 r;

    if (s->h5c == -1) {
        return;
    }
    sub_02033f00(&a, &b, &c);
    if (s->w50 == a && s->w54 == b && s->w58 == c) {
        return;
    }
    s->w50 = a;
    s->w54 = b;
    s->w58 = c;
    func_020529AC();
    t = sub_0204a05c(8);
    sub_0203d86c(a, 3, t, 0);
    sub_0203db84(0, t);
    t = sub_0204a05c(6);
    sub_0203d86c(b, 2, t, 1);
    sub_0203db84(1, t);
    t = sub_0204a05c(6);
    sub_0203d86c(c, 2, t, 1);
    sub_0203db84(2, t);
    t = sub_0203c5e8(sub_0203df2c(0x4c));
    o.f04 = 2;
    o.f0a = s->h5c;
    o.f12 = 9;
    o.f1c = -1;
    o.f20 = -1;
    o.f00 = 3;
    o.f0c = 2;
    o.f14 = 2;
    sub_02051330(&o);
    sub_02052e94(&o, t);
    sub_02052474(0x15, 0xe, &o);
    if (o.f12 != 0 && o.f14 != 0) {
        func_02051BC4(&o);
        __clear(&o, sizeof(o));
    }
    func_020529C4();
}

