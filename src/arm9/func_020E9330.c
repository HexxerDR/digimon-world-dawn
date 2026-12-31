#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x30];
    u32 w30;
    u8 pad34[0xc];
    s32 w40;
    u8 pad44[0xc];
    s32 w50;
} O020E9330;

extern O020E9330 *sub_020e8f24_r(void);
extern void sub_020cfc44(s32, s32, s32, s32);
extern void sub_020cfd94(s32, s32);
extern void sub_020cfd04(s32, s32);

void func_arm9_020E9330(s32 a)
{
    O020E9330 *o = sub_020e8f24_r();
    if (a == 1) {
        o->w40 = 0;
        sub_020cfc44(o->w50, 3, 1, 1);
        sub_020cfc44(o->w50, 4, 3, 1);
        sub_020cfd94(o->w50, 1);
        sub_020cfd94(o->w50, 2);
    } else if (a == 2) {
        o->w40 = 1;
        sub_020cfc44(o->w50, 3, 0, -1);
        sub_020cfc44(o->w50, 4, 2, -1);
        if ((o->w30 & 2) == 0) {
            sub_020cfd04(o->w50, 1);
        }
        if ((o->w30 & 8) == 0) {
            sub_020cfd04(o->w50, 2);
        }
    }
}
