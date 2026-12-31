#include "types.h"
#include "arm9_cb.h"

typedef struct O020776A8 {
    u8 pad0[0x20];
    u16 h20;
    u8 pad22[0x1e];
    void (*f40)(struct O020776A8 *);
} O020776A8;

extern void sub_0207772c(O020776A8 *, s32, s32);

void func_arm9_020776A8(void)
{
    O020776A8 *o;
    s32 x;
    s32 y;

    o = (O020776A8 *)sub_0208245c();
    x = -1;
    y = x;
    if (sub_0208113c() != 0) {
        x = (s16)sub_0208118c();
        y = (s16)sub_0208119c();
    }
    switch (o->h20) {
    case 0:
        break;
    case 1:
        return;
    case 2:
        o->h20 = 0;
        break;
    default:
        return;
    }
    if (o->f40 != 0) {
        o->f40(o);
    }
    sub_0207772c(o, x, y);
}
