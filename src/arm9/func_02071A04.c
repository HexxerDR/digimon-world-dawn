#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u32 w0;
    s16 h4;
    u8 pad6[4];
    s16 ha;
    s16 hc;
    u8 padE[4];
    s16 h12;
    s16 h14;
    u8 pad16[6];
    s32 w1c;
    s32 w20;
    u8 pad24[4];
} Sub02071A04;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    s16 h6;
    s32 w8;
    u8 padc[2];
    s16 he;
    s16 h10;
    u16 h12;
    u16 h14;
    u8 pad16[2];
    Sub02071A04 s[2];
} Obj02071A04;

extern u8 g_arm9_0217EA10[];
extern Obj02071A04 g_arm9_0217EB0C;
extern s32 sub_0207c338(s32);
extern s16 *sub_0207c2f4(s32);
extern s16 *sub_0204fbdc(u8);
extern void sub_0204fe74(u8, s16, s16, s32, s32, s32);
extern void sub_020529ac(void);
extern void sub_020529c4(void);
extern void sub_02051bc4(Sub02071A04 *);
extern void sub_0201A154(Sub02071A04 *, s32, s32);
extern s32 sub_0203d528(s16);
extern s32 sub_0203d5d0(s16);
extern s16 *sub_0204a05c(u32);
extern void sub_02051330(Sub02071A04 *);
extern s32 sub_02052a0c(Sub02071A04 *, s32, u16, s32);
extern void sub_020525b0(Sub02071A04 *, s32, s32, u8);

void func_arm9_02071A04(void)
{
    Obj02071A04 *o;
    s16 *q;
    s16 *t;
    s32 r;

    o = &g_arm9_0217EB0C;
    if ((g_arm9_0217EA10[0xfd] & 1) == 0) {
        return;
    }
    if (o->b0 == 0xff) {
        if (o->h14 & 1) {
            t = (s16 *)sub_0207c338(o->w8);
        } else {
            t = sub_0207c2f4(o->w8);
        }
        if (t != 0) {
            t[1] = (o->h2 + 1) << 3;
            t[3] = (o->h4 + 1) << 3;
        }
    } else {
        q = sub_0204fbdc(o->b0);
        if (o->h14 & 1) {
            t = (s16 *)sub_0207c338(o->w8);
        } else {
            t = sub_0207c2f4(o->w8);
        }
        if (t != 0) {
            t[1] = (q[7] + (o->h2 + 1)) << 3;
            t[3] = (q[8] + (o->h4 + 1)) << 3;
        }
    }
    if ((o->b1 & 2) == 0) {
        return;
    }
    o->b1 = o->b1 & ~2;
    sub_0204fe74(o->b0, 0, 0, q[9], q[10], 0);
    sub_020529ac();
    if (o->s[0].h12 != 0 && o->s[0].h14 != 0) {
        sub_02051bc4(&o->s[0]);
        sub_0201A154(&o->s[0], 0, 0x28);
    }
    r = sub_0203d528(o->h6);
    if (r != 0) {
        o->s[0].h4 = o->he;
        o->s[0].ha = o->h10 + 1;
        o->s[0].hc = o->h12;
        o->s[0].h12 = 0xb;
        o->s[0].h14 = 2;
        o->s[0].w1c = (s32)sub_0204a05c(0x2c0);
        o->s[0].w20 = (s32)sub_0204a05c(0x2c);
        o->s[0].w0 = o->h14;
        sub_02051330(&o->s[0]);
        sub_02052a0c(&o->s[0], r, 0, 0x270f);
        sub_020525b0(&o->s[0], o->h2 + 3, o->h4 + 1, o->b0);
    }
    if (o->s[1].h12 != 0 && o->s[1].h14 != 0) {
        sub_02051bc4(&o->s[1]);
        sub_0201A154(&o->s[1], 0, 0x28);
    }
    r = sub_0203d5d0(o->h6);
    if (r != 0) {
        o->s[1].h4 = o->he;
        o->s[1].ha = o->h10 + 0x17;
        o->s[1].hc = o->h12;
        o->s[1].h12 = 0xd;
        o->s[1].h14 = 0xa;
        o->s[1].w1c = (s32)sub_0204a05c(0x1040);
        o->s[1].w20 = (s32)sub_0204a05c(0x104);
        o->s[1].w0 = o->h14;
        sub_02051330(&o->s[1]);
        sub_02052a0c(&o->s[1], r, 0, 0x270f);
        sub_020525b0(&o->s[1], o->h2 + 1, o->h4 + 4, o->b0);
    }
    sub_020529c4();
}
