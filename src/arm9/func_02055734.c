#include "types.h"

extern void sub_0203450c(s32, s16);

typedef struct {
    s32 id;
    u8 pad0[0x76 - 4];
    s16 lvl;
    s32 stat[8];
    s32 pad1;
    s32 exp;
} P;

extern s32 func_arm9_02055810(P *, s16);

s32 func_arm9_02055734(P *p, s32 *add)
{
    s32 i;
    s32 done = 0;
    s16 lvl = p->lvl;
    s32 v;
    s32 total = 0;
    s32 exp = p->exp;

    if (exp == 0) {
        done = 1;
    }
    for (i = 0; i < 8; i++) {
        v = add[i];

        total += v;
        p->stat[i] += v;
        if (p->stat[i] > 99999) {
            p->stat[i] = 99999;
        }
        if (done == 0) {
            for (;;) {
                if (exp <= v) {
                    v -= exp;
                    lvl = lvl + 1;
                    sub_0203450c(p->id, lvl);
                    exp = func_arm9_02055810(p, lvl);
                    if (exp == 0) {
                        done = 1;
                        break;
                    }
                } else {
                    exp -= v;
                    break;
                }
            }
        }
    }
    p->exp = exp;
    return total;
}
