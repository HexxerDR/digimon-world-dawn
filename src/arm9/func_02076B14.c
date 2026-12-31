#include "types.h"
#include "arm9_d.h"

typedef struct {
    u32 f0;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    u32 w18;
    s32 w1c;
    s32 w20;
    u32 w24;
} Q02076B14;

typedef struct {
    u8 pad[0x3e];
    s16 h3e;
    u8 pad2[4];
    s32 f44;
    s32 f48;
    s32 f4c;
} O02076B14;

extern void sub_02076a5c(s32 *, s32 *, s32 *);
extern void sub_020529ac(void);
extern u8 *sub_0204a05c(u32);
extern u16 *sub_0203d86c(u32, u32, u8 *, s32);
extern s32 sub_0203DB84(s16, u8 *);
extern s32 sub_0203df2c(s32);
extern s32 sub_0203c5e8(s32);
extern void sub_02051330(void *);
extern s32 sub_02052a0c(void *, s32, u16, s32);
extern void sub_02052474(s32, s32, void *);
extern void sub_02051BC4(void *);
extern void sub_020529c4(void);


void func_arm9_02076B14(O02076B14 *o)
{
    s32 a;
    s32 b;
    s32 c;
    Q02076B14 qa;
    u8 *t;
    s32 v;

    sub_02076a5c(&a, &b, &c);
    if (o->f44 == a && o->f48 == b && o->f4c == c) {
        return;
    }
    o->f44 = a;
    o->f48 = b;
    o->f4c = c;
    sub_020529ac();
    t = sub_0204a05c(8);
    sub_0203d86c(a, 3, t, 0);
    sub_0203DB84(0, t);
    t = sub_0204a05c(6);
    sub_0203d86c(b, 2, t, 1);
    sub_0203DB84(1, t);
    t = sub_0204a05c(6);
    sub_0203d86c(c, 2, t, 1);
    sub_0203DB84(2, t);
    v = sub_0203c5e8(sub_0203df2c(0x4c));
    qa.h4 = 2;
    qa.ha = o->h3e;
    qa.hc = 2;
    qa.h12 = 9;
    qa.h14 = 2;
    qa.w1c = -1;
    qa.w20 = -1;
    qa.f0 = 2;
    sub_02051330(&qa);
    sub_02052a0c(&qa, v, 0, 0x270f);
    sub_02052474(0x15, 0xe, &qa);
    if (qa.h12 != 0 && qa.h14 != 0) {
        sub_02051BC4(&qa);
        __clear(&qa, 0x28);
    }
    sub_020529c4();
}

