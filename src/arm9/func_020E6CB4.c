#include "types.h"


typedef struct {
    u8 pad0[7];
    u8 flag;
    s32 v8;
} Cb20E6CB4Rec;

typedef struct {
    u8 pad0[0x28];
    Cb20E6CB4Rec *p28;
    u8 *p2c;
    u8 pad30[0x10];
    u8 b40;
} Cb20E6CB4Obj;

void sub_0204fda8(u8, s32, s32, s32, s32, u16);
void sub_0204ff40(u8);
void sub_020e6a4c(s32, s32, s16 *);
void sub_0204b62c(s32, s16, s16);
void sub_02051940(u8, s32, s32, s32, s32, s32, s32, u16, s32);

void func_arm9_020E6CB4(Cb20E6CB4Obj *o, s32 n, s32 k)
{
    u8 *e;
    s32 x;
    s16 pos[2];

    sub_0204fda8(o->b40, -1, -1, -1, -1, 0xffff);
    sub_0204ff40(o->b40);
    if (n < 0) {
        return;
    }
    e = o->p2c + (k << 5);
    sub_020e6a4c(*(s32 *)(e + 0xc), *(s32 *)(e + 4), pos);
    pos[1] = 0x5c;
    pos[0] -= 0x28;
    sub_0204b62c(2, -pos[0], pos[1]);
    sub_02051940(o->b40, 0, 0, 0xc, 2, o->p28[n].v8, 0, o->p28[n].flag == 0 ? 2 : 1, 0x84);
}

