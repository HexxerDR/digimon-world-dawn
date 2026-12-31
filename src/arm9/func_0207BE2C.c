#include "types.h"
#include "arm9_bb.h"

typedef struct {
    s16 h0;
    u8 pad2[2];
    s32 w4[8];
    s32 w24[8];
    u8 pad44[0x20];
    s8 b64[8];
    s8 b6c[8];
    u8 b74[8];
} A207BE2C;

typedef struct {
    s16 h0;
    u8 pad2[2];
    s32 w4;
    s32 w8;
    s32 wc;
    s32 w10;
    s32 w14;
    s8 b18;
} B207BE2C;

typedef struct {
    s16 h0;
    u8 pad2[2];
    s32 w4;
    s32 w8;
    s8 bc;
} C207BE2C;

extern s32 g_arm9_0218EA0C[];
extern s16 sub_0207b10c(s32);
extern s16 sub_0207b13c(s32);
extern s16 sub_0207b124(s32);
extern s32 sub_0207b1f4(s16);
extern A207BE2C *sub_0207b154(s32);
extern s32 sub_0207b26c(s16);
extern B207BE2C *sub_0207b178(s32);
extern s32 sub_0207b2e4(s16);
extern C207BE2C *sub_0207b19c(s32);
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, s32);

static inline void FreeBlk(s32 p)
{
    if (p != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], p);
}

void func_arm9_0207BE2C(s32 a, s32 i)
{
    u16 h1;
    u16 h2;
    u16 h3;
    A207BE2C *p;
    B207BE2C *q;
    C207BE2C *r;
    s32 w;

    h1 = sub_0207b10c(a);
    h2 = sub_0207b13c(a);
    h3 = sub_0207b124(a);
    p = sub_0207b154(sub_0207b1f4(h1));
    q = sub_0207b178(sub_0207b26c(h2));
    r = sub_0207b19c(sub_0207b2e4(h3));
    p->b6c[i] = p->b6c[i] - 1;
    if (p->b6c[i] <= 0) {
        p->b6c[i] = 0;
        if (p->b64[i] == 0 && p->b6c[i] == 0) {
            w = p->w4[i];
            if (w != 0) {
                FreeBlk(w);
                p->w4[i] = 0;
                p->w24[i] = 0;
                p->b74[i] = 0xff;
            }
            p->h0 = -1;
        }
    }
    q->b18 = q->b18 - 1;
    if (q->b18 <= 0) {
        q->b18 = 0;
        w = q->w4;
        if (w != 0) {
            FreeBlk(w);
            q->w4 = 0;
            q->wc = 0;
            w = q->w8;
            FreeBlk(w);
            q->w8 = 0;
            q->w10 = 0;
            w = q->w14;
            FreeBlk(w);
            q->w14 = 0;
        }
        q->h0 = -1;
    }
    r->bc = r->bc - 1;
    if (r->bc > 0) return;
    r->bc = 0;
    w = r->w4;
    if (w != 0) {
        FreeBlk(w);
        r->w4 = 0;
        r->w8 = 0;
    }
    r->h0 = -1;
}
