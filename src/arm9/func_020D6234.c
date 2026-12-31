#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 pad20;
    s32 w24;
    s32 w28;
    s32 w2c;
    s32 w30;
} O020D6234;

extern O020D6234 *sub_020d6114(void);

void func_arm9_020D6234(s32 p)
{
    O020D6234 *o = sub_020d6114();
    if (o == 0) return;
    if (p == 1) {
        if (o->w24 == 1) {
            o->w28 = 1;
        }
        if (sub_020d9a54() != 0) {
            o->w24 = 1;
            o->w28 = 1;
            o->w1c = 800;
        }
    }
    if (p == 2 && o->w2c == 1) {
        o->w30 = 1;
    }
}
