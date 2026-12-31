#include "types.h"
#include "ov07_u.h"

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
} Obj0228EBEC;

s32 sub_0203df2c(s32);
void func_020529AC(void);
s32 sub_0204a05c(s32);
void sub_02051330(Obj0228EBEC *);
void sub_02052a0c(Obj0228EBEC *, s32, s32, u16);
void sub_02052474(s16, s16, Obj0228EBEC *);
void func_02051BC4(void *);
void func_020529C4(void);

void func_ov07_0228EBEC(void)
{
    Obj0228EBEC o;
    s32 t;

    t = sub_0203df2c(0x10);
    func_020529AC();
    o.f04 = 0;
    o.f0a = 0x380;
    o.f0c = 2;
    o.f12 = 0x14;
    o.f14 = 4;
    o.f1c = sub_0204a05c(o.f12 * o.f14 * 32);
    o.f20 = sub_0204a05c(o.f12 * o.f14 * 2);
    o.f00 = 1;
    sub_02051330(&o);
    sub_02052a0c(&o, t, 0, 9999);
    sub_02052474(9, 2, &o);
    if (o.f12 != 0 && o.f14 != 0) {
        func_02051BC4(&o);
        __clear(&o, sizeof(o));
    }
    func_020529C4();
}
