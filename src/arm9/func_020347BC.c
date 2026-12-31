#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    s16 h1e;
    s16 h20;
    u8 pad22[2];
    s32 w24;
    s32 w28;
    u16 h2c;
    u16 h2e;
} O020347BC;

extern O020347BC *sub_0208245c(void);
extern s32 sub_0204ef08(s32, s32, s32);
extern void func_arm9_0202EA98(s32);
extern s32 sub_0203e578(s32);
extern void sub_0203ebf8(s32, s32, s16);
extern s32 func_arm9_0202EAFC(s32);
extern s32 sub_0203cc88(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 sub_0202e4f8(s32, s32, s32, s32, s32, s32, s32, s32);
extern void sub_0204bfa4(s32);
extern void sub_0204f25c(s32);
extern void sub_0207ad14(s32);
extern void sub_0203d1c0(s32);
extern void func_arm9_020823D8(u8 *);
extern s16 g_arm9_0211DA50[];

void func_arm9_020347BC(void)
{
    O020347BC *o;
    s16 d[16];
    s32 s;
    s32 i;
    s32 h;
    s16 v;

    o = sub_0208245c();
    if (o->h1e != 0) {
        o->h1e = o->h1e - 1;
        return;
    }
    s = o->h1c;
    switch (s) {
    case 0:
        sub_0204ef08(1, -1, 0x1e);
        o->h1e = 0x15a;
        o->h1c = o->h1c + 1;
        return;
    case 1:
        func_arm9_0202EA98(0xc2e);
        func_arm9_0202EA98(0xc2f);
        sub_0203e578(0xeb);
        v = o->h20;
        d[0] = 0xb;
        d[1] = v % 10;
        d[2] = 10;
        v /= 10;
        d[3] = v % 10;
        v /= 10;
        d[4] = v % 10;
        v /= 10;
        v %= 10;
        d[5] = v;
        for (i = 0; i < 6; i++) {
            h = sub_0203e578(0xea);
            sub_0203ebf8(h, 0, g_arm9_0211DA50[i]);
            sub_0203ebf8(h, 1, 0x90);
            sub_0203ebf8(h, 2, d[i]);
            sub_0203ebf8(h, 3, i * 10);
            sub_0203ebf8(h, 5, 0x222);
        }
        o->h1c = 500;
        return;
    case 500:
        if (func_arm9_0202EAFC(0xc2f) != 0) {
            o->w28 = sub_0203cc88(o->w24, 0x58, 0x80, 6, 0, 0, 1, 0);
            o->h2c = sub_0202e4f8(0x220, 0x48, 0x80, 7, 0, 1, 0, 1);
            o->h2e = sub_0202e4f8(0x21f, 0x100, 0xc0, 8, 0, 1, 0, 1);
            sub_0204bfa4(9);
            o->h1c = o->h1c + 1;
        }
        return;
    case 501:
        if (func_arm9_0202EAFC(0xc2e) != 0) {
            o->h1c = 0x2710;
        }
        return;
    case 10000:
        sub_0204f25c(1);
        sub_0207ad14(o->h2c);
        sub_0207ad14(o->h2e);
        sub_0203d1c0(o->w28);
        func_arm9_020823D8((u8 *)o);
        return;
    }
}
