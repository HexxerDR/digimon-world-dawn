#include "types.h"
#include "ov06_v.h"

typedef struct { u16 a, b, c, d; } Q02289BF8;
typedef struct { u8 a, b, c, d; } T02289BF8;
typedef struct { u8 pad0[4]; T02289BF8 t; Q02289BF8 q; } G02289BF8;
typedef struct { s32 a; s32 b; u16 h; s16 pad; } E02289BF8;
typedef struct { u8 pad0[0x38]; s8 f38; u8 f39; u8 pad3a[2]; s32 f3c; u8 pad40[2]; s16 f42; u8 pad44[4]; E02289BF8 *f48; s32 f4c; } S02289BF8;
extern G02289BF8 g_02297ddc;
extern void sub_0204ff5c(u8, s8, Q02289BF8, s32, s32);
extern void sub_02051a04(u8, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void sub_020cfe24(s32, s32, s32, s32);
extern void sub_020cfc44(s32, s32, s32, s32);

void func_ov06_02289BF8(S02289BF8 *o)
{
    T02289BF8 t;
    s32 i;
    u16 sum;
    s32 top;

    sum = 0;
    t = g_02297ddc.t;
    sub_0204ff5c(o->f39, o->f38, g_02297ddc.q, 0, 0);
    if (o->f48 == 0) {
        return;
    }
    top = o->f42;
    for (i = 0; i < 6 && top + i < o->f4c; i++) {
        if (o->f48[i + top].a == -1) {
            break;
        }
        sub_02051a04(o->f39, t.a, t.b, t.c, t.d, o->f48[i + top].b, sum, 8, 3, 2, 0);
        sum = t.c * t.d + sum;
        switch (o->f48[i + top].h) {
        case 0:
            sub_020cfe24(o->f3c, i + 7, 999, 0);
            break;
        case 1:
            sub_020cfc44(o->f3c, i + 7, 0, 1);
            sub_020cfe24(o->f3c, i + 7, 0x68, 0);
            break;
        case 2:
            sub_020cfc44(o->f3c, i + 7, 1, 1);
            sub_020cfe24(o->f3c, i + 7, 0x68, 0);
            break;
        }
        t.b += t.d;
    }
    for (; i < 6; i++) {
        sub_020cfe24(o->f3c, i + 7, 999, 0);
    }
}


