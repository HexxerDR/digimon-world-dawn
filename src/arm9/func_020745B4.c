#include "types.h"
#include "arm9_d.h"

typedef struct { u8 pad[0x108]; s16 v[8]; } Q20745B4;

typedef struct {
    u8 b0;
    u8 pad1[7];
    Q20745B4 *q;
    u8 pad0c[0xa];
    u16 h16;
    u16 h18;
    u8 pad1a[0x196];
    s16 h1b0;
    s16 h1b2;
} O20745B4;

extern u16 g_arm9_02100F14[];
extern void sub_0205014c(u16, s16, s16, u16, s32, s32, s32, s32, u8, s8);

void func_arm9_020745B4(O20745B4 *o)
{
    s32 i;
    s32 sum;
    s32 avg;
    s32 max;
    s32 min;
    s32 v;

    i = 0;
    sum = 0;
    do {
        sum += o->q->v[i];
        i++;
    } while (i < 8);
    o->h1b0 = o->h1b2 = -1;
    avg = sum / 8;
    min = avg;
    max = avg;
    i = 0;
    do {
        v = o->q->v[i];
        if (v > max) {
            o->h1b0 = i;
            v = o->q->v[i];
            max = v;
        }
        if (v < min) {
            o->h1b2 = i;
            min = o->q->v[i];
        }
        i++;
    } while (i < 8);
    if (o->h1b0 != -1) {
        sub_0205014c(g_arm9_02100F14[o->h1b0], 999, 999, o->h16, 0, 0, 0, 0, o->b0, 1);
    }
    if (o->h1b2 != -1) {
        sub_0205014c(g_arm9_02100F14[o->h1b2], 999, 999, o->h18, 0, 0, 0, 0, o->b0, 2);
    }
}
