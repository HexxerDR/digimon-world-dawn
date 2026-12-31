#include "types.h"
#include "arm9_d.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 wc;
    s32 w10;
    s32 w14;
    s16 h18;
    s16 h1a;
    u8 pad1c[8];
    u32 w24;
    u8 b28;
    u8 pad29;
    s16 h2a;
    s16 h2c;
} O02062540;

extern void func_022059D4(s32 *);
extern void func_02204D20(s32 *, s32 *, O02062540 *);
extern void func_0220583C(s32 *);

void func_arm9_02062540(O02062540 *o)
{
    s32 a[4];
    s32 b[4];
    u32 f;

    f = 1;
    if (o->w8 == 0 && o->wc == 0) {
        f = 0;
    }
    o->w8 = o->w0;
    o->wc = o->w4;
    o->w0 = o->w0 + o->w10;
    o->w4 = o->w4 + o->w14;
    if (f != 0) {
        if (o->w0 == o->w8 && o->w4 == o->wc) {
            return;
        }
    }
    if ((o->w24 & 0x100) == 0) {
        return;
    }
    a[0] = o->h18;
    a[1] = o->h1a - o->h2c;
    a[2] = o->h2a;
    a[3] = o->h2c;
    if ((o->w24 & 0x20000) == 0 || o->b28 != 0) {
        if ((o->w24 & 0x400) == 0) {
            func_022059D4(a);
        }
        o->b28 = 0;
    }
    b[0] = *(s16 *)((u8 *)o + 0xa);
    b[1] = *(s16 *)((u8 *)o + 0xe) - o->h2c;
    a[0] = *(s16 *)((u8 *)o + 2);
    a[1] = *(s16 *)((u8 *)o + 6) - o->h2c;
    a[2] = o->h2a;
    a[3] = o->h2c;
    if ((o->w24 & 0x20000) != 0) {
        return;
    }
    func_02204D20(a, b, o);
    if ((o->w24 & 0x400) == 0) {
        func_0220583C(a);
    }
    *(s16 *)((u8 *)o + 2) = a[0];
    *(s16 *)((u8 *)o + 6) = a[1] + o->h2c;
    o->h18 = a[0];
    o->h1a = a[1] + o->h2c;
}
