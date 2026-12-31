#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u16 h0;
    s8 b2;
    s8 b3;
    s32 w4;
    s8 b8;
    s8 b9;
    u8 pada[2];
    s32 wc;
} E2034AF8;

extern E2034AF8 *sub_02034760(s16);
extern s32 sub_0203514c(s8, s32, s32, s32);
extern s32 sub_02082090(s32);

s32 func_arm9_02034AF8(s32 a, s32 b)
{
    u16 vals[64];
    s16 cand[64];
    u32 i;
    s32 n;
    u32 min;
    E2034AF8 *e;
    s32 r;

    for (i = 0; i < 64; i++) {
        vals[i] = 60000;
        e = sub_02034760(i);
        if (sub_0203514c(e->b2, 0, a, b) == 1
            && sub_0203514c(e->b3, e->w4, a, b) == 1
            && sub_0203514c(e->b8, 0, b, a) == 1
            && sub_0203514c(e->b9, e->wc, b, a) == 1) {
            vals[i] = e->h0;
        }
        if (sub_0203514c(e->b2, 0, b, a) == 1
            && sub_0203514c(e->b3, e->w4, b, a) == 1
            && sub_0203514c(e->b8, 0, a, b) == 1
            && sub_0203514c(e->b9, e->wc, a, b) == 1) {
            vals[i] = e->h0;
        }
    }
    min = 60000;
    for (i = 0; i < 64; i++) {
        if (vals[i] < min) {
            min = vals[i];
        }
    }
    n = 0;
    for (i = 0; i < 64; i++) {
        if (min == vals[i]) {
            cand[n] = i;
            n++;
        }
    }
    if (min == 9999 && sub_02082090(10000) < 40) {
        r = 0x2c;
    } else {
        r = sub_02082090(n * 100);
        r = cand[r / 100];
    }
    if (r >= 0 && r < 64) {
        return r;
    }
    return 0;
}
