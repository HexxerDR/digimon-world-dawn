#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
    u8 pad1[0x2c - 0x24];
    u8 b2c;
    u8 b2d;
    u8 b2e;
    u8 b2f;
    u8 b30;
    u8 b31;
} Obj022904DC;

extern s32 g_0218EA0C;

void sub_020677e0(void);
void func_02291958(Obj022904DC *);
void func_02291AA4(Obj022904DC *);
void func_021FD070(s32);
void func_021FD194(void);
void sub_0207ac0c(void);
void sub_0207ac30(void);
void func_0204F99C(s32);
void func_0229138C(Obj022904DC *);
void func_02291554(void);
void func_020807CC(void);
void func_020C6D28(s32, s32);
void func_02291748(void);
void sub_0203d3dc(void);

void func_ov07_022904DC(Obj022904DC *o)
{
    s32 v;

    sub_020677e0();
    func_02291958(o);
    func_02291AA4(o);
    func_021FD070(0x40);
    func_021FD194();
    sub_0207ac0c();
    sub_0207ac30();
    if (o->b2c != 0xff) {
        func_0204F99C(o->b2c);
        o->b2c = 0xff;
    }
    if (o->b2d != 0xff) {
        func_0204F99C(o->b2d);
        o->b2d = 0xff;
    }
    if (o->b2f != 0xff) {
        func_0204F99C(o->b2f);
        o->b2f = 0xff;
    }
    if (o->b30 != 0xff) {
        func_0204F99C(o->b30);
        o->b30 = 0xff;
    }
    if (o->b31 != 0xff) {
        func_0204F99C(o->b31);
        o->b31 = 0xff;
    }
    func_0229138C(o);
    func_02291554();
    v = o->w1c;
    if (v != 0) {
        func_020807CC();
    }
    func_020C6D28(g_0218EA0C, v);
    v = o->w20;
    if (v != 0) {
        func_020807CC();
    }
    func_020C6D28(g_0218EA0C, v);
    func_02291748();
    sub_0203d3dc();
}
