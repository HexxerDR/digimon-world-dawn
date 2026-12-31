#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x3c];
    u8 b3c[0x12];
    s16 s4e;
    s16 s50;
} Inner02291958;

typedef struct {
    u8 pad0[0x1c];
    Inner02291958 *i1c;
    u8 pad1[0x31 - 0x20];
    u8 b31;
} Obj02291958;

void func_02069FC8(s32);
void func_02069DC8(s32);
void func_0206E4C0(s32);
void func_0206E484(s32);
void func_0206DFDC(s32);
void func_0206DF24(s32);
void func_02051BC4(void *);
void func_0201A154(void *, s32, s32);
void func_0204FE74(u8, s32, s32, s32, s32, s32);
void func_0204FF40(u8);

void func_ov07_02291958(Obj02291958 *o)
{
    func_02069FC8(0);
    func_02069DC8(0);
    func_0206E4C0(0);
    func_0206E484(0);
    func_0206DFDC(0);
    func_0206DF24(0);
    if (o->i1c->s4e != 0 && o->i1c->s50 != 0) {
        func_02051BC4(&o->i1c->b3c);
        func_0201A154(&o->i1c->b3c, 0, 0x28);
    }
    func_0204FE74(o->b31, 1, 1, 8, 2, 0);
    func_0204FF40(o->b31);
}
