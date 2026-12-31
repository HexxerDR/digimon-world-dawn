#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x30];
    s32 w30;
    s8 b34;
    u8 b35;
} O020EB830;

extern void sub_020cf6bc(s32);
extern void sub_020604e8(void);
extern void sub_020eb4a0(O020EB830 *);
extern void sub_020eb6c8(void);

void func_arm9_020EB830(O020EB830 *o)
{
    if (o->w30 >= 0) {
        sub_020cf6bc(o->w30);
        o->w30 = -1;
    }
    if (o->b35 != 0xff) {
        sub_0204f99c(o->b35);
        o->b35 = 0xff;
    }
    if (o->b34 >= 0) {
        sub_0204F4A4(o->b34);
        o->b34 = -1;
    }
    sub_020eb4a0(o);
    sub_020604e8();
    sub_020eb6c8();
}
