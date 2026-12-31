#include "types.h"
#include "ov06_v.h"

typedef struct { s32 h; s32 *arr; s32 pair[8][2]; s32 cnt; } Q0228E484;
typedef struct { u8 pad0[0x1c]; s32 f1c; u8 pad20[4]; u32 f24; u8 pad28[0x58]; Q0228E484 *f80; } S0228E484;
typedef struct { u8 pad0[4]; u16 f4; } E0228E484;
extern s32 sub_020cd044(s32);
extern E0228E484 *sub_020cdda0(s32, s32);
extern s16 *sub_020cea84(s32);
extern void sub_020cd05c(s32, s32, s16 *);
extern s32 sub_020d1108(s32, u16, s16, s16, u16);
extern void sub_020d115c(s32, s32, s32);
extern void sub_020d11a0(s32, s32, s32);

void func_ov06_0228E484(S0228E484 *o)
{
    s32 i;
    s32 n;
    s16 xy[2];
    s16 *p;
    Q0228E484 *q;
    i = 0;
    do {
        o->f80->pair[i][0] = -1;
        o->f80->pair[i][1] = -1;
        i++;
    } while (i < 8);
    n = sub_020cd044(o->f1c);
    o->f80->cnt = 0;
    for (i = 0; i < n && o->f80->arr[i] != 0; i++) {
        o->f80->cnt++;
    }
    q = o->f80;
    i = 0;
    if (q->cnt <= 0) {
        return;
    }
    do {
        s16 v;
        p = sub_020cea84(sub_020cdda0(q->h, q->arr[i])->f4);
        v = p[0];
        if (v != -1) {
            sub_020cd05c(o->f1c, i, xy);
            o->f80->pair[i][0] = sub_020d1108((o->f24 & 1) == 0, v, xy[0], xy[1], i + 10);
            sub_020d115c((o->f24 & 1) == 0, o->f80->pair[i][0], 0x50);
            sub_020d11a0((o->f24 & 1) == 0, o->f80->pair[i][0], 0x40);
        }
        v = p[1];
        if (v != -1) {
            sub_020cd05c(o->f1c, i, xy);
            o->f80->pair[i][1] = sub_020d1108((o->f24 & 1) == 0, v, xy[0], xy[1], i + 10);
            sub_020d11a0((o->f24 & 1) == 0, o->f80->pair[i][1], 0x40);
        }
        i++;
        q = o->f80;
    } while (i < q->cnt);
}
