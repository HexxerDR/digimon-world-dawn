#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1C;
    s32 w20;
    s32 w24;
    s32 w28;
    u16 h2C;
    u16 h2E;
    s16 h30;
    s16 h32;
    s16 h34;
    u8 b36;
    u8 pad37;
    u8 a38[8];
    u16 h40;
    u8 pad42[8];
    s16 h4A;
    s16 h4C;
    u16 h4E;
    u16 h50;
    u8 pad52[2];
    s32 w54;
    u8 pad58[8];
    s32 w60;
    s32 w64;
} Obj0203C254;

typedef struct {
    u8 pad0[0xe];
    s16 h0E;
    s16 h10;
} Pal0203C254;

extern Obj0203C254 *sub_0208245c(void);
extern Pal0203C254 *sub_0204fbdc(u8);
extern s32 func_arm9_0202EAFC(s16);
extern s32 sub_02052a0c(u8 *, s32, u16, s32);
extern void sub_02052518(u8 *, s16, s16, u8);
extern void sub_020525b0(u8 *, s16, s16, u8);
extern s32 sub_0202e4f8(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 sub_0202e4a0(s32, s32, s32, s32, s32, s32, s32, s32);
extern void sub_0204bfa4(s32);
extern void sub_0207ad14(s32);
extern void sub_0207ac54(s32);
extern void sub_02051654(s32, u16, s32);
extern s32 sub_020824b8(void *);
extern void sub_0203d234(s32);

void func_arm9_0203C254(void)
{
    Obj0203C254 *o;
    Pal0203C254 *p;
    s32 r;

    o = sub_0208245c();
    p = sub_0204fbdc(o->b36);
    if (o->w28 > 0) {
        o->w28 = o->w28 - 1;
        return;
    }
    if (func_arm9_0202EAFC(0xc2a) != 0) {
        if (func_arm9_0202EAFC(0xc27) != 0) {
            o->w1C = 0x2710;
        }
    }
    switch (o->w1C) {
    case 0:
        if ((o->h2C & 0x10) != 0) {
            o->w20 = 0;
        }
        o->w20 = o->w20 - 1;
        if (o->w20 > 1) {
            return;
        }
        o->w20 = o->w24;
        o->h2E = sub_02052a0c(o->a38, o->w64, o->h2E & 0xfff, o->h30);
        if ((o->h2C & 2) != 0) {
            sub_02052518(o->a38, o->h32, o->h34, o->b36);
        } else {
            sub_020525b0(o->a38, o->h32, o->h34, o->b36);
        }
        if ((o->h2E & 0xc000) != 0) {
            o->w1C = 0x1f4;
        }
        if (o->h2E == 0) {
            o->w1C = 0x2710;
        }
        if (o->w1C == 0) {
            return;
        }
        if ((o->h2C & 4) == 0) {
            return;
        }
        o->w28 = 0x46;
        if (o->w1C == 0x1f4) {
            o->w1C = 0x258;
        }
        return;
    case 0x1f4:
        if ((o->h2C & 1) != 0) {
            r = sub_0202e4f8(0x15a, (o->h4A + (p->h0E + o->h32)) << 3, (o->h4C + (p->h10 + o->h34) - 1) << 3, 0xf, 0, 1, 0, 0);
        } else {
            r = sub_0202e4a0(0x15a, (o->h4A + (p->h0E + o->h32)) << 3, (o->h4C + (p->h10 + o->h34) - 1) << 3, 0xf, 0, 1, 0, 0);
        }
        o->w60 = r;
        o->w1C = o->w1C + 1;
        return;
    case 0x1f5:
        if ((o->h2C & 8) == 0) {
            return;
        }
        sub_0204bfa4(1);
        if ((o->h2C & 1) != 0) {
            sub_0207ad14(o->w60);
        } else {
            sub_0207ac54(o->w60);
        }
        o->w60 = 0xffff;
    case 0x258:
        sub_02051654(o->w54, o->h40, (s16)(o->h4A * o->h4C));
        o->h4E = 0;
        o->h50 = 0;
        if ((o->h2E & 0x4000) != 0) {
            o->w1C = 0x2710;
        } else {
            o->w1C = 0;
        }
        return;
    case 0x2710:
        sub_0203d234(sub_020824b8(o));
        return;
    }
}

