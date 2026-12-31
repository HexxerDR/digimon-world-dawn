#include "types.h"
#include "arm9_d.h"

typedef struct { u8 pad[0x3c]; s32 w3c; s32 w40; s16 h44; s16 h46; } Src0206A030;

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0xa];
    Src0206A030 *src;
    u8 pad10[0x16];
    u16 h26;
    u8 pad28[0xc];
    s16 h34;
    s16 h36;
    u8 pad38[8];
    u8 b40;
    u8 b41;
    u16 h42;
    u8 b44;
    u8 b45;
    u8 b46;
    u8 pad47;
    s32 w48;
    s32 w4c;
    s32 w50;
    u8 pad54[0x90];
    u8 be4;
    u8 be5;
    u16 he6;
    u8 be8;
    u8 be9;
    u8 bea;
    u8 padeb;
    s32 wec;
    s32 wf0;
    s32 wf4;
    u8 padf8[0x1f8];
    u8 b2f0;
    u8 pad2f1[3];
} E0206A030;

extern E0206A030 g_arm9_0218099C[];
extern void sub_020075bc(void *, void *, s32);
extern u32 func_arm9_02032AE4(u32);
extern s32 sub_02055020(s32, u32, void *);
extern s32 sub_020550e8(s32, u32, void *);
extern s32 sub_020551b0(s32, u32, void *);
extern s32 sub_02055278(s32, u32, void *);
extern void sub_0206b0b0(s32, s32, s32, s32, s16);

void func_arm9_0206A030(s16 idx, Src0206A030 *s)
{
    E0206A030 *e;
    u32 buf[89];
    s16 a;
    s16 b;
    s16 c;
    s16 d;

    e = &g_arm9_0218099C[idx];
    if ((e->b1 & 1) == 0) {
        return;
    }
    e->b1 = e->b1 | 2;
    e->src = s;
    e->b40 = 0;
    e->b41 = e->h34;
    e->h42 = e->h36 + 0x3b;
    e->b44 = e->h26;
    e->b45 = 0;
    e->b46 = 4;
    e->w48 = e->src != 0 ? e->src->w3c : 0;
    e->w4c = 0;
    e->w50 = e->src != 0 ? e->src->w40 : 0;
    e->be4 = 1;
    e->be5 = e->h34;
    e->he6 = e->h36 + 0x3f;
    e->be8 = e->h26;
    e->be9 = 0;
    e->bea = 4;
    e->wec = e->src != 0 ? e->src->h44 : 0;
    e->wf0 = 0;
    e->wf4 = e->src != 0 ? e->src->h46 : 0;
    if (e->b2f0 == 0) {
        return;
    }
    if (e->src != 0) {
        sub_020075bc(e->src, buf, 0x164);
        if (func_arm9_02032AE4(buf[0]) == 0) {
            buf[0] = 0;
        }
    }
    a = e->src != 0 ? sub_02055020(0, buf[0], buf) : 0;
    b = e->src != 0 ? sub_020550e8(0, buf[0], buf) : 0;
    c = e->src != 0 ? sub_020551b0(0, buf[0], buf) : 0;
    d = e->src != 0 ? sub_02055278(0, buf[0], buf) : 0;
    sub_0206b0b0(idx, a, b, c, d);
}
