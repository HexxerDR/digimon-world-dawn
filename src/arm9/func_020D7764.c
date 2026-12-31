#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2c;
} O020D7764;

extern O020D7764 *sub_020d7690(void);

void func_arm9_020D7764(s32 p)
{
    O020D7764 *o = sub_020d7690();
    if (o == 0) return;
    if (p == 1) {
        if (o->w20 == 1) {
            o->w24 = 1;
        }
        if (sub_020d9a54() != 0) {
            o->w20 = 1;
            o->w24 = 1;
            o->w1c = 0x4b0;
        }
    }
    if (p == 2 && o->w28 == 1) {
        o->w2c = 1;
    }
}
