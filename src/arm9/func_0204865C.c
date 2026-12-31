#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
    u8 pad24[0x68 - 0x24];
    u8 b68;
    u8 pad69[3];
    s16 h6c;
    u16 h6e;
    s16 h70;
    s16 h72;
    s32 w74;
} S204865C;

extern S204865C *sub_0208245c(void);
extern s32 sub_0204cd5c(s32, s32, u16, s16, s16);
extern s32 func_arm9_0204CF78(s32);
extern void sub_0204b934(u8, u16);
extern void sub_0203ebc4(u8);
extern void func_arm9_020823D8(S204865C *);

void func_arm9_0204865C(void)
{
    S204865C *o = sub_0208245c();

    if (o->w20 != 0) {
        o->w20 = o->w20 - 1;
        return;
    }
    switch (o->w1c) {
    case 500:
        o->w74 = sub_0204cd5c(o->h70 << 4, o->h72 << 4, 0, 1, 1);
        o->w1c = 0x4b0;
        break;
    case 600:
        o->w74 = sub_0204cd5c(o->h70 << 4, o->h72 << 4, 0x7fff, 1, 1);
        o->w1c = 0x4b0;
        break;
    case 700:
        o->w74 = sub_0204cd5c(o->h70 << 4, o->h72 << 4, 0x7fff, 0, 1);
        o->w1c = 0x4b0;
        break;
    case 800:
        o->w74 = sub_0204cd5c(o->h70 << 4, o->h72 << 4, 0x7fff, 0, 8);
        o->w1c = 0x4b0;
        break;
    case 0x4b0:
        if (func_arm9_0204CF78(o->w74) != 1) {
            o->w1c = 10000;
        }
        break;
    case 0x514:
        o->w1c = 10000;
        break;
    case 10000:
        sub_0204b934(o->h6c, o->h6e);
        sub_0203ebc4(o->b68);
        func_arm9_020823D8(o);
        break;
    }
}
