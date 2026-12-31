#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x28];
    s32 h0;
    s32 h1;
    u8 pad1[0x4a - 0x30];
    u16 a;
    u16 b;
    u8 pad2[0x5c - 0x4e];
    s16 c;
} Obj02292078;

void func_0207AC54(s32);
void sub_02292c28(Obj02292078 *);
void sub_0204b934(u8, u16);
void sub_0204b99c(u8, u16);
void sub_0204f208(s32);
void sub_0204f25c(s32);

void func_ov07_02292078(Obj02292078 *o)
{
    func_0207AC54(o->h0);
    func_0207AC54(o->h1);
    sub_02292c28(o);
    sub_0204b934(2, o->a);
    sub_0204b99c(2, o->b);
    o->c = -1;
    sub_0204f208(2);
    sub_0204f25c(2);
}
