#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x24];
    s32 w24;
    u8 pad28[4];
    s32 w2c;
} O_020D4AD0;

extern void sub_020cfc44(s32, s32, s32, s32);
extern void sub_020cfd94(s32, s32);
extern void sub_020cfd04(s32, s32);

void func_arm9_020D4AD0(s32 k)
{
    O_020D4AD0 *o = (O_020D4AD0 *)func_arm9_020D49C8();
    if (k == 1) {
        o->w24 = 0;
        sub_020cfc44(o->w2c, 3, 1, 1);
        sub_020cfc44(o->w2c, 4, 3, 1);
        sub_020cfd94(o->w2c, 1);
        sub_020cfd94(o->w2c, 2);
    } else if (k == 2) {
        o->w24 = 1;
        sub_020cfc44(o->w2c, 3, 0, -1);
        sub_020cfc44(o->w2c, 4, 2, -1);
        sub_020cfd04(o->w2c, 1);
        sub_020cfd04(o->w2c, 2);
    }
}
