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
} Q0207676C;

typedef struct {
    u8 pad[0x3a];
    s16 h3a;
    s16 h3c;
} O0207676C;

typedef struct {
    u8 pad0[4];
    u16 h4;
    u8 b6;
} G0207676C;

extern void sub_020529ac(void);
extern s16 *sub_0204a05c(u32);
extern void sub_02051330(void *);
extern s32 sub_02052a0c(void *, void *, u16, s32);
extern void sub_02052474(s32, s32, void *);
extern void sub_02051BC4(void *);
extern u8 *sub_0203de28(u8);
extern void sub_0203DB84(s16, void *);
extern u8 *sub_0203441c(s32);
extern s32 sub_0203df2c(s32);
extern s32 sub_0203c5e8(s32);
extern void sub_020529c4(void);
extern G0207676C g_arm9_02134BF0;
extern u8 g_arm9_02135A00[];

#define QQ ((Q0207676C *)qa)

void func_arm9_0207676C(O0207676C *o)
{
    u32 qa[10];
    u16 *t;
    s32 v;

    sub_020529ac();
    if (g_arm9_02134BF0.h4 != 0xffff) {
        QQ->h4 = 2;
        QQ->ha = o->h3a;
        QQ->hc = 2;
        QQ->h12 = 5;
        QQ->h14 = 2;
        QQ->w1c = (s32)sub_0204a05c(0x140);
        QQ->w20 = (s32)sub_0204a05c(0x14);
        QQ->f0 = 0;
        sub_02051330(qa);
        sub_02052a0c(qa, g_arm9_02135A00, 0, 0x270f);
        sub_02052474(0x17, 7, qa);
        if (QQ->h12 != 0 && QQ->h14 != 0) {
            sub_02051BC4(qa);
            __clear(qa, 0x28);
        }
        sub_0203DB84(0, sub_0203de28(g_arm9_02134BF0.b6));
        sub_0203DB84(1, sub_0203441c(g_arm9_02134BF0.h4));
    } else {
        t = (u16 *)sub_0204a05c(0x12);
        t[0] = t[1] = t[2] = t[3] = t[4] = 0x18;
        t[5] = 0xffff;
        QQ->h4 = 2;
        QQ->ha = o->h3a;
        QQ->hc = 2;
        QQ->h12 = 5;
        QQ->h14 = 2;
        QQ->w1c = (s32)sub_0204a05c(0x140);
        QQ->w20 = (s32)sub_0204a05c(0x14);
        QQ->f0 = 0;
        sub_02051330(qa);
        sub_02052a0c(qa, t, 0, 0x270f);
        sub_02052474(0x17, 7, qa);
        if (QQ->h12 != 0 && QQ->h14 != 0) {
            sub_02051BC4(qa);
            __clear(qa, 0x28);
        }
        t[0] = t[1] = t[2] = t[3] = t[4] = t[5] = t[6] = t[7] = 0x18;
        t[8] = 0xffff;
        sub_0203DB84(0, t);
        sub_0203DB84(1, t);
    }
    v = sub_0203c5e8(sub_0203df2c(0x4b));
    QQ->h4 = 2;
    QQ->ha = o->h3c;
    QQ->hc = 2;
    QQ->h12 = 0x13;
    QQ->h14 = 6;
    QQ->w1c = (s32)sub_0204a05c(0xe40);
    QQ->w20 = (s32)sub_0204a05c(0xe4);
    QQ->f0 = 0;
    sub_02051330(qa);
    sub_02052a0c(qa, (void *)v, 0, 0x270f);
    sub_02052474(10, 10, qa);
    if (QQ->h12 != 0 && QQ->h14 != 0) {
        sub_02051BC4(qa);
        __clear(qa, 0x28);
    }
    sub_020529c4();
}
