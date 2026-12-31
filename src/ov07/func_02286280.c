#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x12];
    s16 h12;
    s16 h14;
} Pos02286280;

typedef struct {
    u8 pad0[0x3c];
    s32 w3c;
    u8 pad1[0x44 - 0x40];
    s32 w44;
    u8 pad2[0x64 - 0x48];
    s32 w64;
    u8 pad3[0x85 - 0x68];
    u8 b85;
    u8 b86;
} Obj02286280;

void func_0207765C(s32);
void func_0207AC54(s32);
void sub_022868e4(Obj02286280 *);
void func_0204C8AC(s32, s16, s16);
Pos02286280 *sub_0204fbdc(u8);
void func_0204FE74(u8, s32, s32, s32, s32, s32);
void func_0204FF40(u8);
void func_0202B404(s32);

void func_ov07_02286280(Obj02286280 *o)
{
    Pos02286280 *p;

    if (o->w3c != -1) {
        func_0207765C(o->w3c);
        o->w3c = -1;
        func_0207AC54(o->w64);
        o->w64 = -1;
        sub_022868e4(o);
    }
    func_0204C8AC(0x31, 6, 0);
    p = sub_0204fbdc(o->b86);
    func_0204FE74(o->b86, 0, 0, p->h12, p->h14, 0);
    func_0204FF40(o->b86);
    func_0204FE74(o->b85, 3, 1, 9, 2, 0);
    func_0204FE74(o->b85, 1, 7, 0xd, 8, 0);
    func_0204FF40(o->b85);
    if (o->w44 != -1) {
        func_0202B404(o->w44);
        o->w44 = -1;
    }
}
