#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x12];
    s16 h12;
    s16 h14;
} Pos02299DF4;

typedef struct {
    u8 pad0[0x314];
    s32 w314;
    u8 pad1[0xa6c - 0x318];
    s32 wa6c[6];
} Sub02299DF4;

typedef struct {
    u8 pad0[0x24];
    Sub02299DF4 *sub;
    u8 pad1[0x4c - 0x28];
    s32 w4c;
    u8 pad2[0x68 - 0x50];
    s32 w68;
    u8 pad3[0x78 - 0x6c];
    s32 w78;
    u8 pad4[0x82 - 0x7c];
    u8 b82;
} Obj02299DF4;

void func_0207AC54(s32);
void func_0207765C(s32);
void func_0205FC44(s32);
void func_0202B404(s32);
void func_0204C8AC(s32, s16, s16);
Pos02299DF4 *sub_0204fbdc(u8);
void func_0204FE74(u8, s32, s32, s32, s32, s32);
void func_0204FF40(u8);

void func_ov07_02299DF4(Obj02299DF4 *o)
{
    s32 i;
    Pos02299DF4 *p;

    i = 0;
    do {
        if (o->sub->wa6c[i] != -1) {
            func_0207AC54(o->sub->wa6c[i]);
            o->sub->wa6c[i] = -1;
        }
        i = i + 1;
    } while (i < 6);
    if (o->w4c != -1) {
        func_0207765C(o->w4c);
        o->w4c = -1;
        func_0207AC54(o->sub->w314);
        o->sub->w314 = -1;
    }
    func_0205FC44(o->w68);
    o->w68 = -1;
    if (o->w78 != -1) {
        func_0202B404(o->w78);
        o->w78 = -1;
    }
    func_0204C8AC(0x31, 6, 0);
    p = sub_0204fbdc(o->b82);
    func_0204FE74(o->b82, 0, 0, p->h12, p->h14, 0);
    func_0204FF40(o->b82);
}
