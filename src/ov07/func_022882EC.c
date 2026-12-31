#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x12];
    s16 h12;
    s16 h14;
} Pos022882EC;

typedef struct {
    u8 pad0[0x3c];
    s32 w3c;
    u8 pad1[0x54 - 0x40];
    s32 w54;
    u8 pad2[0x64 - 0x58];
    s32 w64;
    u8 pad3[0x85 - 0x68];
    u8 b85;
    u8 b86;
} Obj022882EC;

void func_0207765C(s32);
void func_0207AC54(s32);
void sub_02288910(Obj022882EC *);
void func_0204C8AC(s32, s16, s16);
Pos022882EC *sub_0204fbdc(u8);
void func_0204FE74(u8, s32, s32, s32, s32, s32);
void func_0204FF40(u8);
void func_0202B404(s32);

void func_ov07_022882EC(Obj022882EC *o)
{
    Pos022882EC *p;

    if (o->w3c != -1) {
        func_0207765C(o->w3c);
        o->w3c = -1;
        func_0207AC54(o->w64);
        o->w64 = -1;
        sub_02288910(o);
    }
    func_0204C8AC(0x31, 6, 0);
    p = sub_0204fbdc(o->b86);
    func_0204FE74(o->b86, 0, 0, p->h12, p->h14, 0);
    func_0204FF40(o->b86);
    p = sub_0204fbdc(o->b85);
    func_0204FE74(o->b85, 0, 0, p->h12, p->h14, 0);
    func_0204FF40(o->b85);
    if (o->w54 != -1) {
        func_0202B404(o->w54);
        o->w54 = -1;
    }
}
