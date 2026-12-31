#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    u8 pad20[0x68 - 0x20];
    u8 b68;
} S20474C4;

extern void sub_0204fbdc(s32);
extern void sub_0204fbf8(s32, s32, s32);
extern void sub_0204fc2c(u8, s32, s32, s32, s32);
extern s32 sub_0204fc64(u8);
extern void sub_0204f384(s32);
extern void sub_0204f99c(s32);
extern void sub_0203ebc4(u8);
extern void func_arm9_020823D8(S20474C4 *);

void func_arm9_020474C4(S20474C4 *o, s8 *a, s8 *b)
{
    sub_0204fbdc(*a);
    switch (o->w1c) {
    case 500:
        sub_0204fbf8(*a, 0, 0x18);
        o->w1c = 10000;
        break;
    case 600:
        sub_0204fbf8(*a, 0, 0);
        o->w1c = o->w1c + 1;
        break;
    case 601:
        sub_0204fc2c(*a, 0, 0x18, 0, 4);
        o->w1c = o->w1c + 1;
        break;
    case 602:
        if (sub_0204fc64(*a) == 0) {
            o->w1c = 10000;
        }
        break;
    case 700:
        sub_0204fbf8(*a, 0, 0x18);
        o->w1c = 10000;
        break;
    case 800:
        sub_0204fbf8(*a, 0, 0x18);
        o->w1c = 10000;
        break;
    case 10000:
        sub_0204f384(*b);
        sub_0204f99c(*a);
        *b = -1;
        *a = -1;
        o->w1c = o->w1c + 1;
        break;
    case 10001:
        sub_0203ebc4(o->b68);
        func_arm9_020823D8(o);
        break;
    }
}
