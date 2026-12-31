#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    u8 pad20[6];
    s16 h26;
    s16 h28;
    s16 h2a;
    u16 h2c;
    u8 pad2e[0x6c - 0x2e];
    s32 w6c;
    s32 w70;
    s32 w74;
} S2044C9C;

extern S2044C9C *sub_0208245c(void);
extern void sub_0203d43c(void);
extern s32 sub_0204a05c(u32);
extern void sub_0203d390(s32);
extern void sub_0203d424(s32, s32, s32);
extern void sub_0202d068(u16, s32, s32, s32, s32, s32, s32);
extern s32 func_arm9_0202DE1C(void);
extern void func_arm9_020823D8(S2044C9C *);

void func_arm9_02044C9C(void)
{
    S2044C9C *o = sub_0208245c();

    switch (o->w1c) {
    case 0:
        sub_0203d43c();
        if (o->h26 == -1) {
            o->w6c = 0;
        } else {
            o->w6c = sub_0204a05c(0x200);
            sub_0203d390(o->h26 / 100 + 0x22);
            sub_0203d424(o->h26 % 100, o->w6c, 100);
        }
        if (o->h28 == -1) {
            o->w70 = 0;
        } else {
            o->w70 = sub_0204a05c(0x200);
            sub_0203d390(o->h28 / 100 + 0x22);
            sub_0203d424(o->h28 % 100, o->w70, 100);
        }
        if (o->h2a == -1) {
            o->w74 = 0;
        } else {
            o->w74 = sub_0204a05c(0x200);
            sub_0203d390(o->h2a / 100 + 0x22);
            sub_0203d424(o->h2a % 100, o->w74, 100);
        }
        sub_0202d068(o->h2c, o->w6c, o->w70, o->w74, 0xe, 0xf, 0xf);
        o->w1c = 300;
        break;
    case 300:
        if (func_arm9_0202DE1C() != -1) {
            func_arm9_020823D8(o);
        }
        break;
    }
}
