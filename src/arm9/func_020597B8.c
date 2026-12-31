#include "types.h"

typedef struct {
    u8 b0, b1;
    u16 h2;
    u8 b4, b5, b6, b7;
    s32 w8, wc, w10;
    s16 h14, h16;
} S020597B8;

extern void sub_02052ec8(void *);

void func_arm9_020597B8(u8 *p, s32 v) {
    S020597B8 *s = (S020597B8 *)(p + 0x84);
    s->b0 = 0;
    s->b1 = 4;
    s->h2 = 0xffff;
    s->b4 = 1;
    s->b5 = 0;
    s->b6 = v;
    s->w8 = 0;
    s->wc = 0;
    s->w10 = 1;
    s->h14 = 0;
    s->h16 = 0;
    sub_02052ec8(s);
    if (p[0] & 0x80) {
        return;
    }
    s = (S020597B8 *)(p + 0x128);
    s->b0 = 1;
    s->b1 = 4;
    s->h2 = 0xffff;
    s->b4 = 1;
    s->b5 = 0;
    s->b6 = v;
    s->w8 = 0;
    s->wc = 0;
    s->w10 = 1;
    s->h14 = 0;
    s->h16 = 0;
    sub_02052ec8(s);
}
