#include "types.h"

typedef struct Hc5Edge {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
    u16 e;
    u16 f;
    u16 g;
    u16 h;
    s32 cnt1;
    s32 cnt2;
    s32 cnt3;
    s32 s1;
    s32 state;
    u16 j;
} Hc5Edge;

void func_arm9_020808B8(Hc5Edge *s, u16 v)
{
    s->h = s->a;
    s->a = v;
    s->b = (u16)(~s->h & s->a);
    s->c = (u16)(~s->a & s->h);

    if (s->a != s->h) {
        s->cnt1 = 0;
    } else if (s->cnt1 < 0x10) {
        s->cnt1++;
    }
    s->d = (u16)((s->cnt1 >= 0x10) ? s->a : s->b);

    if (s->a != s->h) {
        s->cnt2 = 0;
    } else if (s->cnt1 >= 0x10) {
        if (s->cnt2 < 0x3c) {
            s->cnt2++;
        }
    }
    s->e = (u16)((s->cnt2 >= 0x3c) ? s->a : 0);

    if (s->a != s->h) {
        s->cnt3 = 0;
    } else if (s->cnt1 >= 0x10) {
        s->cnt3++;
    }
    s->f = (u16)((s->cnt3 >= 4) ? s->a : s->b);
    if (s->cnt3 >= 4) {
        s->cnt3 = 0;
    }

    switch (s->state) {
    case 0:
        if (s->b == 0) {
            return;
        }
        s->j = s->b;
        s->s1 = 0;
        s->state = 1;
        break;
    case 1:
        s->s1++;
        if (s->s1 > 0x14) {
            s->s1 = 0;
            s->state = 0;
        } else if (s->j == s->b) {
            s->g = s->j;
            s->s1 = 0;
            s->state = 2;
        }
        break;
    case 2:
        s->g = 0;
        s->s1 = 0;
        s->state = 0;
        break;
    }
}
