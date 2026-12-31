#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x12];
    s16 a;
    s16 b;
    u8 pad1[0x28 - 0x16];
} Slot0229364C;

typedef struct {
    u8 pad0[0x1c8];
    Slot0229364C e0;
    Slot0229364C e1;
    Slot0229364C e[6];
} Sub0229364C;

typedef struct {
    u8 pad0[0x24];
    Sub0229364C *p24;
    u8 pad1[0x7e - 0x28];
    u8 b[7];
} Obj0229364C;

void sub_022965e8(void);
void sub_022966c4(void);
void sub_02296774(void);
void sub_02296ee4(Obj0229364C *);
void sub_02297bc0(Obj0229364C *);
void sub_02295e18(Obj0229364C *);
void sub_022963a4(void);
void sub_02296504(void);

void func_ov07_0229364C(Obj0229364C *o)
{
    s32 i;

    sub_022965e8();
    sub_022966c4();
    sub_02296774();
    sub_02296ee4(o);
    sub_02297bc0(o);
    func_022292BC();
    func_021FD070(0);
    func_021FD070(0x40);
    func_021FD194();
    if (o->p24->e0.a != 0 && o->p24->e0.b != 0) {
        func_02051BC4(&o->p24->e0);
        func_0201A154(&o->p24->e0, 0, 0x28);
    }
    if (o->p24->e1.a != 0 && o->p24->e1.b != 0) {
        func_02051BC4(&o->p24->e1);
        func_0201A154(&o->p24->e1, 0, 0x28);
    }
    for (i = 0; i < 6; i++) {
        if (o->p24->e[i].a != 0 && o->p24->e[i].b != 0) {
            func_02051BC4(&o->p24->e[i]);
            func_0201A154(&o->p24->e[i], 0, 0x28);
        }
    }
    sub_0207ac0c();
    sub_0207ac30();
    sub_02295e18(o);
    sub_022963a4();
    sub_02296504();
    if (o->b[0] != 0xff) {
        func_0204F99C(o->b[0]);
        o->b[0] = 0xff;
    }
    if (o->b[1] != 0xff) {
        func_0204F99C(o->b[1]);
        o->b[1] = 0xff;
    }
    if (o->b[2] != 0xff) {
        func_0204F99C(o->b[2]);
        o->b[2] = 0xff;
    }
    if (o->b[3] != 0xff) {
        func_0204F99C(o->b[3]);
        o->b[3] = 0xff;
    }
    if (o->b[4] != 0xff) {
        func_0204F99C(o->b[4]);
        o->b[4] = 0xff;
    }
    if (o->b[5] != 0xff) {
        func_0204F99C(o->b[5]);
        o->b[5] = 0xff;
    }
    if (o->b[6] != 0xff) {
        func_0204F99C(o->b[6]);
        o->b[6] = 0xff;
    }
    sub_02068770();
    sub_020687a0();
}
