#include "types.h"

typedef struct {
    u8 pad0[0xa];
    s16 ha;
    s16 hc;
    s16 he;
    u8 pad10[0x10];
    s32 w20;
    u32 w24;
    u8 pad28[2];
    s16 h2a;
    s16 h2c;
} O020626D0;

extern void func_022059D4(s32 *);
extern void func_022061BC(s32);

void func_arm9_020626D0(O020626D0 *o)
{
    s32 a[4];
    u32 f;

    a[0] = o->ha;
    a[1] = o->he - o->h2c;
    a[2] = o->h2a;
    a[3] = o->h2c;
    f = o->w24;
    if ((f & 0x100) == 0) return;
    if ((f & 0xf0) == 0x50) {
        func_022061BC(o->w20);
        return;
    }
    if ((f & 0x400) == 0) {
        func_022059D4(a);
    }
}
