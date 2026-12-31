#include "types.h"

typedef struct {
    u8 pad0[0x50];
    s16 h50;
    s16 h52;
    u8 pad1[0x5e - 0x54];
    s16 h5e;
} Res022A24E4;

typedef struct {
    u8 pad0[0x63];
    s8 b63;
    s8 b64;
    s16 h66;
    s16 h68;
    s16 h6a;
    u8 pad1[2];
    s16 h6e;
} Obj022A24E4;

extern struct {
    u8 pad0[0x10];
    u16 *p10;
    Obj022A24E4 *p14;
} g_022A4880;
extern s16 g_022A46AC[];

s32 func_020824B8(s32);
s32 sub_0208113c(void);
s32 sub_0208115c(void);
s32 sub_0208118c(void);
s32 sub_0208119c(void);
s32 sub_022a2aa4(s16 *, s32);
u32 sub_02080aac(void);
s32 sub_0208114c(void);
void sub_0207c21c(s32, s32);
void sub_0207c284(s32, s32);
void sub_0229fd44(void);
void sub_0229ffd8(void);
void sub_0202bca4(s32, s32);
void sub_0202bce8(s32, s32);
void sub_0204bfa4(s32);
void sub_022a2f40(Obj022A24E4 *);
void sub_022a3114(Obj022A24E4 *);
void sub_022a3d78(void);
void sub_022a0af8(void);
void sub_022a1034(Obj022A24E4 *);
void sub_022a3300(Obj022A24E4 *);
void sub_022a0a40(Obj022A24E4 *);
void sub_022a0af4(void);
void sub_022a3dec(Obj022A24E4 *);
void sub_022a3d04(void);
void sub_022a3744(Obj022A24E4 *);

void func_ov07_022A24E4(s32 key, s32 b, Res022A24E4 *c)
{
    s32 h;
    s32 changed;
    Obj022A24E4 *o;
    s8 oldCursor;
    u16 oldTop;
    s32 moved;
    s32 idx;
    s32 i;
    s32 found;


    o = g_022A4880.p14;
    h = func_020824B8((s32)c);
    changed = 0;
    if (sub_0208113c() != 0 || sub_0208115c() != 0) {
        sub_0208118c();
        sub_0208119c();
        if (sub_0208115c() != 0) {
            c->h5e = 0;
        }
    }
    if (sub_022a2aa4(g_022A46AC, 2) == 0) {
        if ((sub_02080aac() & 0x20) != 0) {
            key = 0;
        } else if ((sub_02080aac() & 0x10) != 0) {
            key = 1;
        } else if (sub_0208114c() != 0) {
            c->h5e = 1;
        }
    }
    if (c->h5e == 1) {
        return;
    }
    if (key == -1) {
        c->h50 = 0x20;
        c->h52 = 0x20;
    }
    switch (key) {
    case 0:
        c->h50++;
        if (c->h50 < c->h52) {
            break;
        }
        oldCursor = o->b63;
        oldTop = o->h66;
        moved = 1;
        while (1) {
            o->b63--;
            if (o->b63 < 0) {
                o->b63 = 0;
                o->h66--;
                if (o->h66 < 0) {
                    o->h66 = 0;
                    moved = 0;
                }
                if (o->h66 != o->h68) {
                    o->h68 = o->h66;
                }
            }
            idx = o->h66 + o->b63;
            if (g_022A4880.p10[idx] == 0xfffe || g_022A4880.p10[idx] == 0xffff) {
                if (idx <= 0) {
                    sub_0207c21c(0xc, 0x10);
                    o->b63 = oldCursor;
                    o->h66 = oldTop;
                    moved = 0;
                    break;
                }
            } else {
                break;
            }
        }
        if (moved != 0) {
            sub_0207c284(0xc, 0x10);
            sub_0229fd44();
            sub_0229ffd8();
        }
        c->h50 = 0;
        c->h52 -= 8;
        if (c->h52 < 4) {
            c->h52 = 4;
        }
        if (moved != 0) {
            changed = 1;
        }
        break;
    case 1:
        c->h50++;
        if (c->h50 < c->h52) {
            break;
        }
        oldCursor = o->b63;
        oldTop = o->h66;
        moved = 1;
        while (1) {
            o->b63++;
            if (o->b63 > o->b64 - 1) {
                o->b63 = o->b64 - 1;
                o->h66++;
                if (o->h66 > o->h6a) {
                    o->h66 = o->h6a;
                    moved = 0;
                }
                if (o->h66 != o->h68) {
                    o->h68 = o->h66;
                }
            }
            idx = o->h66 + o->b63;
            if (g_022A4880.p10[idx] == 0xfffe || g_022A4880.p10[idx] == 0xffff) {
                if (idx >= o->h6a + o->b64 - 1) {
                    sub_0207c21c(0xd, 0x10);
                    o->b63 = oldCursor;
                    o->h66 = oldTop;
                    moved = 0;
                    break;
                }
            } else {
                break;
            }
        }
        if (moved != 0) {
            sub_0207c284(0xd, 0x10);
            sub_0229fd44();
            sub_0229ffd8();
        }
        c->h50 = 0;
        c->h52 -= 8;
        if (c->h52 < 4) {
            c->h52 = 4;
        }
        if (moved != 0) {
            changed = 1;
        }
        break;
    }

    found = 0;
    for (i = 0; i < o->b63 + o->h66; i++) {
        if (g_022A4880.p10[i] != 0xfffe && g_022A4880.p10[i] != 0xffff) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        sub_0207c21c(0xc, 0x10);
        sub_0202bca4(0, h);
    } else {
        sub_0207c284(0xc, 0x10);
        sub_0202bce8(0, h);
    }
    found = 0;
    for (i = o->b63 + o->h66 + 1; i < o->b64 + o->h6a; i++) {
        if (g_022A4880.p10[i] != 0xfffe && g_022A4880.p10[i] != 0xffff) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        sub_0207c21c(0xd, 0x10);
        sub_0202bca4(1, h);
    } else {
        sub_0207c284(0xd, 0x10);
        sub_0202bce8(1, h);
    }
    if (changed != 1) {
        return;
    }
    sub_0204bfa4(0);
    sub_022a2f40(o);
    sub_022a3114(o);
    sub_022a3d78();
    switch (o->h6e) {
    case 0:
        sub_022a0af8();
        sub_022a1034(o);
        sub_022a3300(o);
        return;
    case 1:
        sub_022a1034(o);
        sub_022a0a40(o);
        sub_022a0af4();
        sub_022a3dec(o);
        sub_022a3d04();
        sub_022a3744(o);
        return;
    case 2:
        sub_022a0af8();
        sub_022a1034(o);
        return;
    }
}

