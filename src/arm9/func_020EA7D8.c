#include "types.h"
#include "arm9_aa.h"

typedef struct {
    u16 a, b, c, d;
} Q7D8;

typedef struct {
    u8 pad0[0x18];
    Q7D8 q;
} Tbl7D8;

typedef struct {
    u8 pad0[0x20];
    u8 *w20;
    u8 pad24[0xa];
    u8 b2e;
    u8 pad2f[0x1d];
    s8 b4c;
    u8 pad4d;
    u8 b4e;
    u8 pad4f[0x17];
    u16 h66;
} Obj7D8;

extern Tbl7D8 g_arm9_0211CD34;
extern void sub_0204ff5c(u8, s8, Q7D8, s32, s32);
extern s32 sub_020cd308(u8 *);
extern void sub_02051a04(u8, s32, s16, s32, s16, s32, s32, s32, s32, s32, u16);

void func_arm9_020EA7D8(Obj7D8 *o)
{
    s32 r;

    sub_0204ff5c(o->b4e, o->b4c, g_arm9_0211CD34.q, 0, 0);
    switch (o->h66) {
    case 0:
        r = sub_0203deb4(0x14);
        break;
    case 1:
        r = sub_0203deb4(0x12);
        break;
    case 2:
        r = sub_020cd308(o->w20);
        break;
    case 3:
        r = sub_020cd308(o->w20 + 0x78);
        break;
    case 4:
        r = sub_020cd308(o->w20 + 0xf0);
        break;
    case 5:
        r = sub_020cd308(o->w20 + 0x168);
        break;
    case 6:
        r = sub_0203deb4(0x13);
        break;
    }
    sub_02051a04(o->b4e, 0x12, 1, 9, 2, r, 0, o->b2e, 3, 2, 4);
    sub_0204ff40(o->b4e);
}
