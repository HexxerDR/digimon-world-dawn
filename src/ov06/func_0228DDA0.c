#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; u8 pad20[4]; u32 flags; u8 pad28[0x20]; s32 f48; s32 *arr; s32 h[8]; s32 cnt; s32 f74; s32 f78; s32 f7c; } O0228DDA0;
extern s32 sub_020ccfec(s32);
extern s32 sub_02082090(u16);
extern s32 sub_020d2d58(s32, s32);
extern void sub_020cd004(s32, s32, s16 *);
extern s32 sub_020d1108(s32, u16, s16, s16, u16);
extern void sub_020d115c(s32, s32, s32);
extern void func_ov06_0228C790(O0228DDA0 *, s32);
extern u32 sub_02030c20(void);
extern void sub_020d11e8(s32, s32, s32, s32);
extern s32 sub_020d0f38(s32, u16, s32, s32, u16, s32);
extern void sub_020d0f9c(s32, s32, s16, s16);
extern void sub_020d10a0(s32, s32, s32);
extern void sub_020d10c4(s32, s32, s32);

void func_ov06_0228DDA0(O0228DDA0 *o, s32 mode)
{
    u32 t[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    s16 xy[2];
    u16 i;
    s32 n;
    s32 a;
    s32 b;
    u32 tmp;
    u16 k;
    i = 0;
    do {
        o->h[i] = -1;
        i = i + 1;
    } while (i < 8);
    n = sub_020ccfec(o->f1c);
    o->cnt = 0;
    for (i = 0; i < n && o->arr[i] != 0; i = i + 1) {
        o->cnt++;
    }
    i = 0;
    if (o->cnt > 0) {
        do {
            t[i] = i;
            i = i + 1;
        } while (i < o->cnt);
    }
    if (mode == 1) {
        k = 0;
        do {
            a = sub_02082090(o->cnt * 10) / 10;
            b = sub_02082090(o->cnt * 10) / 10;
            k = k + 1;
            tmp = t[a];
            t[a] = t[b];
            t[b] = tmp;
        } while (k < 16);
    }
    i = 0;
    if (o->cnt > 0) {
        do {
            s32 v = sub_020d2d58(o->f48, o->arr[i]);
            sub_020cd004(o->f1c, t[i], xy);
            o->h[i] = sub_020d1108((o->flags & 1) == 0, v, xy[0], xy[1], i + 2);
            sub_020d115c((o->flags & 1) == 0, o->h[i], 0x100);
            func_ov06_0228C790(o, i);
            if ((sub_02030c20() & 0x10) == 0) {
                sub_020d11e8((o->flags & 1) == 0, o->h[i], 0x40, 0x30);
            }
            i = i + 1;
        } while (i < o->cnt);
    }
    o->f74 = -1;
    o->f78 = sub_020d0f38((o->flags & 1) == 0, 0xEC, 999, 999, 2, 0);
    sub_020d0f9c((o->flags & 1) == 0, o->f78, 0, -1);
    sub_020d10a0((o->flags & 1) == 0, o->f78, 2);
    sub_020d10c4((o->flags & 1) == 0, o->f78, 3);
    o->f7c = sub_020d0f38((o->flags & 1) == 0, 0xEC, 999, 999, 2, 0);
    sub_020d0f9c((o->flags & 1) == 0, o->f7c, 1, -1);
    sub_020d10a0((o->flags & 1) == 0, o->f7c, 2);
    sub_020d10c4((o->flags & 1) == 0, o->f7c, 3);
}
