#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
    u8 pad24[0x68 - 0x24];
    u8 b68;
    u8 pad69[3];
    u8 pad6c[4];
    s16 h70;
    s16 h72;
    s32 w74;
} S204810C;

extern S204810C *sub_0208245c(void);
extern s32 sub_0204cca4(s32, s32, u16, s16, s16);
extern s32 func_arm9_0204CF78(s32);
extern void sub_0204c1cc(void);
extern void sub_0203ebc4(u8);
extern void func_arm9_020823D8(S204810C *);

void func_arm9_0204810C(void)
{
    S204810C *o = sub_0208245c();

    if (o->w20 != 0) {
        o->w20 = o->w20 - 1;
        return;
    }
    switch (o->w1c) {
    case 500:
        o->w74 = sub_0204cca4(o->h70 << 4, o->h72 << 4, 0, 1, 1);
        o->w1c = 0x4b0;
        break;
    case 600:
        o->w74 = sub_0204cca4(o->h70 << 4, o->h72 << 4, 0x7fff, 1, 1);
        o->w1c = 0x4b0;
        break;
    case 700:
        o->w74 = sub_0204cca4(o->h70 << 4, o->h72 << 4, 0x7fff, 0, 1);
        o->w1c = 0x4b0;
        break;
    case 800:
        o->w74 = sub_0204cca4(o->h70 << 4, o->h72 << 4, 0x7fff, 0, 8);
        o->w1c = 0x4b0;
        break;
    case 0x4b0:
        sub_0204c1cc();
        o->w1c = o->w1c + 1;
    case 0x4b1:
        if (func_arm9_0204CF78(o->w74) != 1) {
            o->w1c = 10000;
        }
        break;
    case 0x514:
        sub_0204c1cc();
        o->w1c = 10000;
        break;
    case 10000:
        sub_0203ebc4(o->b68);
        func_arm9_020823D8(o);
        break;
    }
}
