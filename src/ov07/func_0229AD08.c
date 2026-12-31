#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x12];
    s16 h12;
    s16 h14;
    u8 pad1[0x3a - 0x16];
    s16 h3a;
    s16 h3c;
} In0229AD08;

typedef struct {
    u8 pad0[0x34];
    u8 b34;
    u8 b35;
    u8 b36;
    u8 b37;
    u8 b38;
    u8 b39;
    u8 b3a;
    u8 b3b;
    u8 b3c;
    u8 pad1[0x54 - 0x3d];
    In0229AD08 *p54;
} Obj0229AD08;

void func_ov07_0229C7BC(void);
void func_ov07_0229C894(void);
void func_ov07_0229C5F4(void);
void func_ov07_0229CF24(Obj0229AD08 *);
void func_ov07_0229BFCC(Obj0229AD08 *);
void func_ov07_0229C4C4(void);

void func_ov07_0229AD08(Obj0229AD08 *o)
{
    func_ov07_0229C7BC();
    func_ov07_0229C894();
    if (o->p54->h12 != 0 && o->p54->h14 != 0) {
        func_02051BC4(o->p54);
        func_0201A154(o->p54, 0, 0x28);
    }
    if (o->p54->h3a != 0 && o->p54->h3c != 0) {
        func_02051BC4((u8 *)o->p54 + 0x28);
        func_0201A154((u8 *)o->p54 + 0x28, 0, 0x28);
    }
    func_ov07_0229C5F4();
    func_ov07_0229CF24(o);
    sub_0207ac0c();
    sub_0207ac30();
    func_021FD070(0);
    func_021FD070(0x40);
    func_021FD194();
    func_ov07_0229BFCC(o);
    func_ov07_0229C4C4();
    if (o->b34 != 0xff) {
        func_0204F99C(o->b34);
        o->b34 = 0xff;
    }
    if (o->b35 != 0xff) {
        func_0204F99C(o->b35);
        o->b35 = 0xff;
    }
    if (o->b36 != 0xff) {
        func_0204F99C(o->b36);
        o->b36 = 0xff;
    }
    if (o->b37 != 0xff) {
        func_0204F99C(o->b37);
        o->b37 = 0xff;
    }
    if (o->b38 != 0xff) {
        func_0204F99C(o->b38);
        o->b38 = 0xff;
    }
    if (o->b39 != 0xff) {
        func_0204F99C(o->b39);
        o->b39 = 0xff;
    }
    if (o->b3a != 0xff) {
        func_0204F99C(o->b3a);
        o->b3a = 0xff;
    }
    if (o->b3b != 0xff) {
        func_0204F99C(o->b3b);
        o->b3b = 0xff;
    }
    if (o->b3c != 0xff) {
        func_0204F99C(o->b3c);
        o->b3c = 0xff;
    }
    sub_02068770();
    sub_020687a0();
}
