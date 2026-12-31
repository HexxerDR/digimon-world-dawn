#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[8];
    s16 idx;
} Sel02291BA4;

typedef struct {
    u8 pad0[0x22];
    u16 h22[4];
    u8 pad1[0x2c - 0x2a];
    s32 w2c[4];
} Tab02291BA4;

typedef struct {
    u8 pad0[0x1c];
    u8 *p1c;
    Sel02291BA4 *sel;
    Tab02291BA4 *tab;
    s16 h28;
    u8 pad2[0x31 - 0x2a];
    u8 b31;
    u8 pad3[0x34 - 0x32];
    s32 w34;
} Obj02291BA4;

void sub_0206dfe0(s32, u16, s32);
void sub_0206e500(s32, void *);
void sub_02291fd0(u8 *, s16, u8, s32, s32, s32, s32, s32);
void func_0204C8AC(s32, s16, s16);
void func_0202B7D4(s32);

void func_ov07_02291BA4(Obj02291BA4 *o)
{
    s16 i = o->sel->idx;
    if (i < 4) {
        sub_0206dfe0(0, o->tab->h22[i], o->tab->w2c[i]);
    } else {
        sub_0206dfe0(0, o->h28, -1);
    }
    sub_0206e500(0, o->tab);
    sub_02291fd0(o->p1c + 0x3c, o->h28, o->b31, 2, 1, 0x25c, 2, 0);
    func_0204C8AC(o->sel->idx + 0x37, 1, 8);
    func_0202B7D4(o->w34);
}
