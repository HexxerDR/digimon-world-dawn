#include "types.h"
#include "ov11_y.h"

extern u8 *g_022A91C0;
extern s16 g_022A9128[];

s32 sub_02073428(s16 *, s32);
void sub_020778c4(s32, s32);
void sub_022a8f34(void);
void sub_022a7b9c(u8 *);

typedef struct { u8 p0[2]; s16 f2; u8 p4[2]; s16 f6; s16 f8; } Sel;
typedef struct { u8 p0[0x7c]; s16 *f7c; } Inner;
typedef struct { u8 p0[0x20]; s32 f20; u8 p24[4]; Inner *f28; u8 p2c[4]; Sel *f30; u8 p34[4]; s32 f38; } Obj;

void func_ov11_022A80E0(s32 a, s32 unused, u8 *ps)
{
    Obj *o;

    o = (Obj *)g_022A91C0;
    if (sub_02073428(g_022A9128, 2) == 0) {
        return;
    }
    if (a == -1) {
        *(s16 *)(ps + 0x50) = 0x20;
        *(s16 *)(ps + 0x52) = 0x20;
    }
    switch (a) {
    case 0:
        if (o->f30->f2 <= 0) {
            return;
        }
        *(s16 *)(ps + 0x50) = *(s16 *)(ps + 0x50) + 1;
        if (*(s16 *)(ps + 0x50) < *(s16 *)(ps + 0x52)) {
            return;
        }
        o->f30->f2 = o->f30->f2 - 1;
        sub_020778c4(o->f38, o->f30->f2);
        o->f20 = o->f28->f7c[o->f30->f2 + o->f30->f8];
        sub_022a8f34();
        sub_022a7b9c((u8 *)o);
        *(s16 *)(ps + 0x50) = 0;
        *(s16 *)(ps + 0x52) = *(s16 *)(ps + 0x52) - 8;
        if (*(s16 *)(ps + 0x52) < 4) {
            *(s16 *)(ps + 0x52) = 4;
        }
        return;
    case 1:
        if (o->f30->f2 >= o->f30->f6) {
            return;
        }
        *(s16 *)(ps + 0x50) = *(s16 *)(ps + 0x50) + 1;
        if (*(s16 *)(ps + 0x50) < *(s16 *)(ps + 0x52)) {
            return;
        }
        o->f30->f2 = o->f30->f2 + 1;
        sub_020778c4(o->f38, o->f30->f2);
        o->f20 = o->f28->f7c[o->f30->f2 + o->f30->f8];
        sub_022a8f34();
        sub_022a7b9c((u8 *)o);
        *(s16 *)(ps + 0x50) = 0;
        *(s16 *)(ps + 0x52) = *(s16 *)(ps + 0x52) - 8;
        if (*(s16 *)(ps + 0x52) < 4) {
            *(s16 *)(ps + 0x52) = 4;
        }
        return;
    }
}
