#include "types.h"

typedef struct {
    u32 pad : 24;
    u32 a : 1;
    u32 b : 1;
    u32 c : 1;
    u32 d : 1;
    u32 e : 1;
} Bits022872A0;

typedef struct {
    u8 pad0[8];
    u16 h8;
    u8 pada[6];
    Bits022872A0 w10;
} Ent022872A0;

typedef struct {
    u8 pad0[6];
    s16 h6;
} Ent54_022872A0;

typedef struct {
    u8 pad0[0x22];
    u16 h22;
    u8 pad24[0x50 - 0x24];
    Ent022872A0 *p50;
    Ent54_022872A0 *p54;
    u8 b58;
    u8 b59;
    s16 h5a;
    u8 b5c;
} Res022872A0;

typedef struct {
    u8 pad0[8];
    s16 h8;
    s16 ha;
} In022872A0;

typedef struct {
    u8 pad0[0x8c];
    s16 h8c[3];
    s16 h92[3];
    s32 w98[3];
} Sel022872A0;

typedef struct {
    u8 pad0[0x1c];
    u16 h1c;
    u8 pad1e[0x38 - 0x1e];
    In022872A0 *p38;
    u8 pad3c[0x74 - 0x3c];
    s32 w74;
    u8 pad78[0x94 - 0x78];
    Sel022872A0 *p94;
    u16 h98;
} G022872A0;

typedef struct {
    u8 pad0[0x3c];
    s32 w3c;
    u8 pad40[4];
    s16 h44;
} Pd022872A0;

extern G022872A0 *g_022A4780;

void sub_02073f5c(s32, s32);
s32 sub_020824b8(Res022872A0 *);
s32 sub_0208118c(void);
s32 sub_0208119c(void);
void sub_0202b7fc(s32, s32);
void sub_02002860(s32, s32, s32, s32, s32);
void sub_02287fc4(u8, u8, u8, u8, u8, u8);
void sub_020742d0(s32 *, u8, s32);
Pd022872A0 *sub_02032ae4(s32);
void sub_02072910(s16, Pd022872A0 *);
void sub_0207c034(s32, s16, s32);
u32 sub_02080abc(void);
s32 sub_0202b828(s32);
s32 sub_02054b04(u16, Pd022872A0 *);
void sub_020677e0(void);
s32 sub_0205f300(u16, s16);
s32 sub_0203d528(s32);
void sub_02073160(s32, s32);
void sub_021fc26c(s16, s32);
void sub_021ff07c(u16);
void sub_0204bfa4(s32);
void sub_02074120(u16, s16, s16);
s32 sub_021ffa6c(void);
void sub_02067588(u16 *, s32, s32, s32, s32);

#define BITS022872A0(o) \
    ((o)->p50->w10.e << 4) | ((o)->p50->w10.d << 3) | ((o)->p50->w10.c << 2) | ((o)->p50->w10.b << 1) | (o)->p50->w10.a

void func_ov07_022872A0(s32 p, s32 unused, Res022872A0 *o)
{
    s32 arr[3];
    G022872A0 *g;
    s32 changed;
    s32 h;
    s32 i;
    s32 t;
    Pd022872A0 *pd;

    g = g_022A4780;
    if (g->h1c == 0x2396) {
        return;
    }
    changed = 0;
    sub_02073f5c(0, 1);
    sub_02073f5c(1, 1);
    sub_02073f5c(2, 1);
    sub_02073f5c(3, 1);
    sub_02073f5c(4, 1);
    sub_02073f5c(5, 1);
    h = sub_020824b8(o);
    sub_0208118c();
    sub_0208119c();
    switch (o->b59) {
    case 0:
        switch (p) {
        case 0:
            if (g->p38->h8 == p) {
                break;
            }
            o->b58 = BITS022872A0(o);
            for (i = 0; i < 2; i++) {
                if (o->b58 & 0x10) {
                    break;
                }
                o->b58 <<= 1;
            }
            if (i == 2) {
                g->p38->ha = g->p38->h8;
                g->p38->h8 = p;
            } else if (i == 1) {
                sub_0202b7fc(1, h);
                g->p38->ha = g->p38->h8;
                g->p38->h8 = 1;
            } else {
                sub_0202b7fc(2, h);
                g->p38->ha = g->p38->h8;
                g->p38->h8 = 2;
            }
            changed = 1;
            break;
        case 1:
            if (g->p38->h8 == p) {
                break;
            }
            o->b58 = BITS022872A0(o);
            for (i = 0; i < 1; i++) {
                if (o->b58 & 0x10) {
                    break;
                }
                o->b58 <<= 1;
            }
            if (i == 1) {
                g->p38->ha = g->p38->h8;
                g->p38->h8 = p;
            } else {
                sub_0202b7fc(2, h);
                g->p38->ha = g->p38->h8;
                g->p38->h8 = 2;
            }
            changed = 1;
            break;
        case 2:
            if (g->p38->h8 == p) {
                break;
            }
            o->b58 = BITS022872A0(o);
            g->p38->ha = g->p38->h8;
            g->p38->h8 = p;
            changed = 1;
            break;
        case 3:
            if (g->p38->h8 == p) {
                break;
            }
            o->b58 = BITS022872A0(o);
            for (i = 0; i < 1; i++) {
                if (o->b58 & 1) {
                    break;
                }
                o->b58 >>= 1;
            }
            if (i == 1) {
                g->p38->ha = g->p38->h8;
                g->p38->h8 = p;
            } else {
                sub_0202b7fc(2, h);
                g->p38->ha = g->p38->h8;
                g->p38->h8 = 2;
            }
            changed = 1;
            break;
        case 4:
            if (g->p38->h8 == p) {
                break;
            }
            o->b58 = BITS022872A0(o);
            for (i = 0; i < 2; i++) {
                if (o->b58 & 1) {
                    break;
                }
                o->b58 >>= 1;
            }
            if (i == 2) {
                g->p38->ha = g->p38->h8;
                g->p38->h8 = p;
            } else if (i == 1) {
                sub_0202b7fc(3, h);
                g->p38->ha = g->p38->h8;
                g->p38->h8 = 3;
            } else {
                sub_0202b7fc(2, h);
                g->p38->ha = g->p38->h8;
                g->p38->h8 = 2;
            }
            changed = 1;
            break;
        case 5:
            if (g->p38->h8 == p) {
                break;
            }
            o->b58 = BITS022872A0(o);
            for (i = 0; i < 1; i++) {
                if (o->b58 & 8) {
                    break;
                }
                o->b58 <<= 1;
            }
            if (i == 1) {
                g->p38->ha = g->p38->h8;
                g->p38->h8 = p;
            } else {
                sub_0202b7fc(6, h);
                g->p38->ha = g->p38->h8;
                g->p38->h8 = 6;
            }
            changed = 1;
            break;
        case 6:
            if (g->p38->h8 == p) {
                break;
            }
            o->b58 = BITS022872A0(o);
            g->p38->ha = g->p38->h8;
            g->p38->h8 = p;
            changed = 1;
            break;
        case 7:
            if (g->p38->h8 == p) {
                break;
            }
            o->b58 = BITS022872A0(o);
            for (i = 0; i < 1; i++) {
                if (o->b58 & 2) {
                    break;
                }
                o->b58 >>= 1;
            }
            if (i == 1) {
                g->p38->ha = g->p38->h8;
                g->p38->h8 = p;
            } else {
                sub_0202b7fc(6, h);
                g->p38->ha = g->p38->h8;
                g->p38->h8 = 6;
            }
            changed = 1;
            break;
        }
        if (changed == 1) {
            sub_02002860(0x4000050, 1, 0x1e, 10, 12);
            if (g->p38->h8 < 5) {
                sub_02287fc4(0, 0, 0, 0, 0, 1);
                sub_02287fc4(o->b58 & 0x10, o->b58 & 8, o->b58 & 4, o->b58 & 2, o->b58 & 1, 0);
                sub_020742d0(g->p94->w98, o->b58, 0);
                sub_02072910(0, sub_02032ae4(g->p94->w98[0]));
                sub_02072910(1, sub_02032ae4(g->p94->w98[1]));
                sub_02072910(2, sub_02032ae4(g->p94->w98[2]));
            } else {
                sub_02287fc4(0, 0, 0, 0, 0, 0);
                sub_02287fc4(o->b58 & 0x10, o->b58 & 8, o->b58 & 4, o->b58 & 2, o->b58 & 1, 1);
                sub_020742d0(g->p94->w98, o->b58, 1);
                sub_02072910(0, sub_02032ae4(g->p94->w98[0]));
                sub_02072910(1, sub_02032ae4(g->p94->w98[1]));
                sub_02072910(2, sub_02032ae4(g->p94->w98[2]));
            }
            sub_0207c034(g->w74, g->p38->h8, -1);
        }
        if ((sub_02080abc() & 1) == 0 && sub_0202b828(h) == 0) {
            return;
        }
        if (o->p54->h6 <= 0) {
            return;
        }
        if (g->p38->h8 < 5) {
            sub_020742d0(g->p94->w98, o->b58, 0);
            for (i = 0; i < 3; i++) {
                arr[i] = 0;
                g->p94->h8c[i] = -1;
                g->p94->h92[i] = -1;
                if (g->p94->w98[i] != 0) {
                    pd = sub_02032ae4(g->p94->w98[i]);
                    g->p94->h8c[i] = pd->w3c;
                    g->p94->h92[i] = pd->h44;
                    arr[i] = sub_02054b04(g->h98, pd);
                }
            }
        } else {
            sub_020742d0(g->p94->w98, o->b58, 1);
            for (i = 0; i < 3; i++) {
                arr[i] = 0;
                g->p94->h8c[i] = -1;
                g->p94->h92[i] = -1;
                if (g->p94->w98[i] != 0) {
                    pd = sub_02032ae4(g->p94->w98[i]);
                    g->p94->h8c[i] = pd->w3c;
                    g->p94->h92[i] = pd->h44;
                    arr[i] = sub_02054b04(g->h98, pd);
                }
            }
        }
        if (arr[0] == 0 && arr[1] == 0 && arr[2] == 0) {
            goto none;
        }
        sub_020677e0();
        o->b5c = 1;
        if (sub_0205f300(g->h98, -1) == 0) {
            o->b5c = 0;
        }
        t = sub_0203d528((s16)g->h98);
        if (o->b5c == 1) {
            sub_02073160(t, o->p54->h6);
        } else {
            sub_02073160(t, 0);
        }
        sub_02287fc4(0, 0, 0, 0, 0, 0);
        sub_02287fc4(0, 0, 0, 0, 0, 1);
        if (g->p38->h8 < 5) {
            sub_021fc26c(g->p38->h8 * 6 - 12, -12);
        } else {
            sub_021fc26c((g->p38->h8 - 5) * 6, -6);
        }
        sub_021ff07c(o->p50->h8 * 2 + 1);
        o->h22 |= 8;
        sub_0204bfa4(1);
        o->h5a = 0;
        o->b59++;
        return;
    none:
        sub_0204bfa4(4);
        return;
    case 1:
        if (g->p38->h8 < 5) {
            for (i = 0; i < 3; i++) {
                if (g->p94->w98[i] != 0) {
                    sub_02072910(i, sub_02032ae4(g->p94->w98[i]));
                    sub_02074120(i, g->p94->h8c[i], g->p94->h92[i]);
                }
            }
        } else {
            for (i = 0; i < 3; i++) {
                if (g->p94->w98[i] != 0) {
                    sub_02072910(i, sub_02032ae4(g->p94->w98[i]));
                    sub_02074120(i + 3, g->p94->h8c[i], g->p94->h92[i]);
                }
            }
        }
        o->b59++;
        return;
    case 2:
        o->h5a++;
        if (o->h5a < 0x3c) {
            return;
        }
        if (sub_021ffa6c() == 0) {
            return;
        }
        o->b59 = 0;
        sub_0202b7fc(g->p38->h8, h);
        sub_02002860(0x4000050, 1, 0x1e, 10, 12);
        if (g->p38->h8 < 5) {
            sub_02287fc4(o->b58 & 0x10, o->b58 & 8, o->b58 & 4, o->b58 & 2, o->b58 & 1, 0);
        } else {
            sub_02287fc4(o->b58 & 0x10, o->b58 & 8, o->b58 & 4, o->b58 & 2, o->b58 & 1, 1);
        }
        if (o->b5c == 0) {
            g->h1c = 0x2396;
            return;
        }
        o->h22 &= ~8;
        sub_02067588(&g->h1c, 0x2396, 2, 0, 0);
        return;
    }
}
