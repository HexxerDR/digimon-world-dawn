#include "types.h"

/* DWC match command sent through the server browser */
typedef struct Hc5Rec { char id[4]; s32 n; u8 a; u8 b; u16 h; s32 w10; s32 w14; } Hc5Rec;
typedef struct Hc5Obj { u8 pad0[0x1a]; u16 h1a; s32 w1c; u8 pad1[0xe4 - 0x20]; s32 we4; u8 pad2[0x200 - 0xe8]; s32 w200; } Hc5Obj;

extern void *__memcpy(void *dst, const void *src, unsigned long n);

void sub_0200748c(s32, s32, s32);
u8 *sub_0209FE30(void);
s32 sub_020c1954(s32, s32, u16);
s32 sub_020ad344(s32, s32, s32, void *, s32);

s32 func_arm9_020A4EF8(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    Hc5Rec rec;
    u8 buf[0x84];
    Hc5Obj *o;
    s32 r;
    s32 i;

    if (d != 0 && e != 0) {
        sub_0200748c(d, (s32)buf, e << 2);
    } else {
        e = 0;
    }
    __memcpy(rec.id, "SBCM", sizeof("SBCM"));
    rec.n = 3;
    rec.a = (u8)a;
    rec.b = (u8)(e << 2);
    o = (Hc5Obj *)sub_0209FE30();
    rec.h = o->h1a;
    o = (Hc5Obj *)sub_0209FE30();
    rec.w10 = o->w1c;
    o = (Hc5Obj *)sub_0209FE30();
    rec.w14 = o->w200;
    for (i = 0; i < 5; i++) {
        o = (Hc5Obj *)sub_0209FE30();
        r = sub_020c1954(b, 0, 0);
        r = sub_020ad344(o->we4, r, c, &rec, rec.b + 0x14);
        if (r == 0) {
            return r;
        }
        if (r != 2) {
            return r;
        }
    }
    return r;
}
