#include "types.h"
typedef struct {
    u8 pad0[0x24];
    s32 w24;
    u8 pad28[4];
    s32 w2c;
    u8 pad30[0xc];
    s8 b3c;
    u8 b3d;
} O020E75A8;
extern void sub_0204f99c(s32);
extern void sub_0204f384(s32);
extern void sub_020cf6bc(s32);
void func_arm9_020E75A8(O020E75A8 *o)
{
    if (o->b3d != 0xff) {
        sub_0204f99c(o->b3d);
        o->b3d = 0xff;
    }
    if (o->b3c >= 0) {
        sub_0204f384(o->b3c);
        o->b3c = -1;
    }
    if (o->w24 >= 0) {
        sub_020cf6bc(o->w24);
        o->w24 = -1;
    }
    if (o->w2c >= 0) {
        sub_020cf6bc(o->w2c);
        o->w2c = -1;
    }
}
