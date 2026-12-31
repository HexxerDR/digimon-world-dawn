#include "types.h"

/* 32-bit fixed-point value whose halves are also written separately (integer part in hi). */
typedef union Split2EC {
    s32 w;
    struct {
        u16 lo;
        s16 hi;
    } h;
} Split2EC;

typedef struct XY2EC {
    s16 x;
    s16 y;
} XY2EC;

typedef struct Unit2EC {
    s8 id;
    u8 b1;
    u8 pad2[6];
    s32 species;
    u8 padC[0xD8 - 0xC];
} Unit2EC;

typedef struct Turn2EC {
    s8 id;
    u8 pad1[7];
} Turn2EC;

typedef struct Bat2EC {
    u8 pad0[0x2C70];
    Unit2EC units[12];      /* 0x2C70 */
    u8 pad3690[0x3878 - 0x3690];
    Turn2EC turns[200];     /* 0x3878 */
    u8 pad3EB8[0x3EC0 - 0x3EB8];
    u8 b3EC0;               /* 0x3EC0 */
    u8 pad3EC1[0x48A1 - 0x3EC1];
    u8 b48A1;
    u8 b48A2;
    u8 b48A3;
    u8 pad48A4[0x686C - 0x48A4];
    s8 t686C;               /* 0x686C */
    u8 pad686D[0x7110 - 0x686D];
    u8 b7110;
    u8 b7111;
} Bat2EC;

typedef struct Obj2EC {
    u8 pad0[0x1D];
    u8 state;               /* 0x1D */
    u8 pad1E[2];
    u8 b20;                 /* 0x20 */
    u8 pad21[0x2A - 0x21];
    u8 b2A;
    u8 b2B;
} Obj2EC;

extern Bat2EC *g_Battle;
extern XY2EC data_022546E8[];
extern XY2EC data_022545A0[];
extern XY2EC data_022545A2[];

extern void sub_0222e15c(s32, Split2EC, Split2EC, u16, u16);
extern void func_02058F78(s32, s32, Split2EC, Split2EC, u16, u16);
extern void func_0205A134(s32, s32, Split2EC, Split2EC, u8, s32);
extern s32 func_0205A1A8(s32);
extern s32 sub_02028d40(s32, s32);
extern void func_021FD258(s32, s32);
extern s32 func_020306DC(s32);
extern void func_021FC7D0(u16, s16, s16, u16, s32, s32, s32, s32, s32);
extern void func_021FD994(s32, s32, s32, s32);
extern void func_021FD8F4(s32, s32, s32);
extern void sub_022291E8(s32, u8 *);
extern void sub_02228F10(u8 *);
extern void sub_0222907C(s32);
extern void func_ov02_0222AC3C(Obj2EC *);

BOOL func_ov02_0223B2EC(Obj2EC *obj) {
    Split2EC a;
    Split2EC b;
    s8 saved[5];
    u8 buf[5];
    Split2EC f3;
    Split2EC d3;
    Split2EC c4;
    Split2EC e3;
    Split2EC c2;
    s32 me;
    s32 i;
    Unit2EC *u;
    s32 k;
    s32 j;
    u8 m;
    u8 n;
    u8 dur;

    me = g_Battle->turns[obj->b20].id;
    switch (obj->state) {
    case 0:
        a.w = 0;
        a.h.hi = -8;
        b.w = 0;
        sub_0222e15c(1, a, b, 0x11, 0x22);
        func_02058F78(1, 0x1D, a, b, 0x10, 0x22);
        g_Battle->t686C = 0x2D;
        obj->state = 1;
        break;
    case 1:
        if (g_Battle->t686C > 0) {
            g_Battle->t686C--;
        } else {
            g_Battle->b48A1 = 1;
            g_Battle->b48A2 = 4;
            g_Battle->b48A3 = 1;
            g_Battle->t686C = 8;
            obj->state = 2;
        }
        break;
    case 2:
        if (g_Battle->t686C > 0) {
            g_Battle->t686C--;
        } else {
            u = &g_Battle->units[6];
            for (i = 6; i <= 11; i++, u++) {
                if (u->id != -1 && u->id == me) {
                    b.h.hi = 3;
                    b.h.lo = 0;
                    c2.w = 0;
                    func_0205A134(0, me, c2, b, 0x10, 0);
                    break;
                }
            }
            obj->state = 3;
        }
        break;
    case 3:
        u = &g_Battle->units[6];
        j = 0;
        for (i = 6; i <= 11; i++, u++) {
            if (u->id != -1) {
                if (u->id == me && func_0205A1A8(me) == 1) {
                    for (k = 0; k < 5; k++) {
                        if (u->b1 & (0x10 >> k)) {
                            m = k;
                            break;
                        }
                    }
                    for (k = 0; k < 5; k++) {
                        if (g_Battle->b3EC0 & (0x10 >> k)) {
                            n = k;
                            break;
                        }
                    }
                    a.h.hi = (n < m) ? -4 : 4;
                    m = m + 5;
                    n = n + 5;
                    a.h.lo = 0;
                    d3.w = 0;
                    k = data_022546E8[n].x - data_022546E8[m].x;
                    if (k < 0) {
                        k = -k;
                    }
                    dur = k / 4;
                    func_0205A134(0, me, a, d3, dur, 0);
                    m = m - 5;
                    n = n - 5;
                    e3.w = 0;
                    f3.w = 0;
                    e3.h.hi = data_022545A0[n].x - data_022545A0[m].x;
                    f3.h.hi = data_022545A2[n].x - data_022545A2[m].x;
                    *(s32 *)&e3 = sub_02028d40(*(s32 *)&e3, dur);
                    *(s32 *)&f3 = sub_02028d40(*(s32 *)&f3, dur);
                    func_02058F78(0, j + 0x90, e3, f3, dur, 0);
                    obj->state = 4;
                    break;
                }
                j = (u8)(j + 1);
            }
        }
        break;
    case 4:
        u = &g_Battle->units[6];
        i = 0;
        for (j = 6; j <= 11; j++, u++) {
            if (u->id != -1) {
                if (u->id == me && func_0205A1A8(me) == 1) {
                    b.h.lo = 0;
                    b.h.hi = -3;
                    c4.w = 0;
                    func_0205A134(0, me, c4, b, 0x10, 0);
                    obj->state = 5;
                    break;
                }
                i = (u8)(i + 1);
            }
        }
        break;
    case 5:
        u = &g_Battle->units[6];
        i = 0;
        for (j = 6; j <= 11; j++, u++) {
            if (u->id != -1) {
                if (u->id == me && func_0205A1A8(me) == 1) {
                    u->b1 = g_Battle->b3EC0;
                    for (k = 0; k < 5; k++) {
                        if (u->b1 & (0x10 >> k)) {
                            m = k;
                            break;
                        }
                    }
                    func_021FD258(i, 0);
                    func_021FC7D0(func_020306DC(u->species), -1, -1, i, i, m, 0, 1, 0);
                    func_021FD994(i, 0, -1, 0);
                    func_021FD8F4(i, 0x10, 0);
                    sub_022291E8(1, buf);
                    sub_02228F10(buf);
                    sub_0222907C(1);
                    for (k = 0; k < 5; k++) {
                        saved[k] = g_Battle->turns[obj->b20 + k].id;
                    }
                    func_ov02_0222AC3C(obj);
                    for (k = 0; k < 5; k++) {
                        if (saved[k] != (&g_Battle->turns[obj->b20])[k].id) {
                            break;
                        }
                    }
                    if (k < 5) {
                        g_Battle->b7110 = 1;
                        g_Battle->b7111 = 0;
                    }
                    obj->state = 6;
                    break;
                }
                i = (u8)(i + 1);
            }
        }
        break;
    case 6:
        if (g_Battle->b7110 == 0) {
            g_Battle->b48A1 = 2;
            g_Battle->b48A2 = 4;
            g_Battle->b48A3 = 7;
            g_Battle->t686C = 7;
            obj->state = 7;
        }
        break;
    case 7:
        if (g_Battle->t686C > 0) {
            g_Battle->t686C--;
        } else {
            obj->b2A = 4;
            obj->state = 8;
        }
        break;
    case 8:
        if (obj->b2B == 7) {
            obj->b2A = 0;
            obj->b2B = 0;
            return TRUE;
        }
        break;
    }
    return FALSE;
}
