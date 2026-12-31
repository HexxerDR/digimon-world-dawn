#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x12];
    s16 h12;
    s16 h14;
} Pos02291ADC;

typedef struct {
    u8 pad0[0x2f];
    u8 b2f;
    u8 b30;
    u8 b31;
    u8 pad1[0x34 - 0x32];
    s32 w34;
} Obj02291ADC;

Pos02291ADC *sub_0204fbdc(u8);
void func_0204FE74(u8, s32, s32, s32, s32, s32);
void func_0204FF40(u8);
void func_0204C8AC(s32, s16, s16);
void func_0202B7B8(s32);

void func_ov07_02291ADC(Obj02291ADC *o)
{
    Pos02291ADC *p;

    p = sub_0204fbdc(o->b2f);
    func_0204FE74(o->b2f, 0, 4, p->h12, (s16)(p->h14 - 4), 0);
    func_0204FF40(o->b2f);
    p = sub_0204fbdc(o->b30);
    func_0204FE74(o->b30, 0, 0, p->h12, p->h14, 0);
    func_0204FF40(o->b30);
    p = sub_0204fbdc(o->b31);
    func_0204FE74(o->b31, 0, 0, p->h12, p->h14, 0);
    func_0204FF40(o->b31);
    func_0204C8AC(0x37, 5, 0);
    func_0202B7B8(o->w34);
}
