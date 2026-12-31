#include "types.h"
#include "ov07_oc.h"

typedef struct {
    s32 w0;
    s32 w4;
    u8 pad0[0x54 - 8];
    u16 h54[4];
} Lst0229_8A38;

typedef struct {
    u8 pad0[0x1c4];
    Lst0229_8A38 *p1c4;
} Q02298A38;

typedef struct {
    u8 pad0[8];
    s16 h8;
} In02298A38;

typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    u8 pad1[0x24 - 0x1e];
    Q02298A38 *p24;
    u8 pad2[0x30 - 0x28];
    In02298A38 *p30;
    u8 pad3[0x98 - 0x34];
    s32 w98;
    s32 w9c;
} Res02298A38;

typedef struct {
    u8 pad0[0x26];
    s16 h26;
    s16 h28;
} Dst02298A38;

typedef struct {
    u8 pad0[0x2e];
    u16 h2e;
} Ent02298A38;

extern s32 g_022A4828[];

Res02298A38 *func_02082478(s32);
s32 func_020824B8(s32);
s32 sub_0208118c(void);
s32 sub_0208119c(void);
u32 func_02080ABC(void);
u32 sub_02080aac(void);
void sub_0204bfa4(s32);
void sub_0207c37c(s32, s32, s32);
void sub_0206d2d8(s32, Lst0229_8A38 *);
void sub_0206d180(s32);
void func_0204C8AC(s32, s16, s16);
Ent02298A38 *func_02032BA4(s32);
void sub_0206bd38(s32, u16);
s32 sub_022935e4(s32, s32, s32, s32);
void sub_0206d49c(s32, Lst0229_8A38 *);
s32 sub_020801a8(s32, s32, s32, s32);

void func_ov07_02298A38(s32 a, s32 b, Dst02298A38 *c)
{
    s32 q;
    u32 g;
    Res02298A38 *r;
    u32 f;

    r = func_02082478(g_022A4828[0]);
    func_020824B8((s32)c);
    q = 0;
    sub_0208118c();
    sub_0208119c();
    f = func_02080ABC();
    g = sub_02080aac();
    if ((f & 0x400) != 0 && r->w98 == -1 && b < 4 && r->p24->p1c4->h54[b] != 0xffff) {
        sub_0204bfa4(5);
        r->w98 = b;
        sub_0207c37c(r->w9c, 0x20, b * 16 + 0x28);
    }
    if (r->w98 != -1 && (b >= 4 || r->p24->p1c4->h54[b] == 0xffff)) {
        c->h26 = r->w98;
        c->h28 = r->w98;
        return;
    }
    if (r->w98 != -1 && (g & 0x400) == 0) {
        sub_0204bfa4(5);
        r->w98 = -1;
        sub_0207c37c(r->w9c, 999, 999);
    }
    switch (a) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        if (r->p30->h8 != a) {
            r->p30->h8 = a;
            q = 1;
            if (r->w98 != -1) {
                u16 t0 = r->p24->p1c4->h54[r->w98];
                r->p24->p1c4->h54[r->w98] = r->p24->p1c4->h54[a];
                r->p24->p1c4->h54[a] = t0;
                r->w98 = a;
                sub_0206d2d8(0, r->p24->p1c4);
                sub_0206d180(0);
                sub_0207c37c(r->w9c, 0x20, a * 16 + 0x28);
            }
        }
        break;
    }
    if (q == 1) {
        sub_0204bfa4(0);
        func_0204C8AC(0x31, 6, 0);
        func_0204C8AC(r->p30->h8 + 0x31, 1, 8);
        if (r->p30->h8 == 5) {
            sub_0206bd38(0, func_02032BA4(r->p24->p1c4->w4)->h2e);
        } else {
            sub_0206bd38(0, r->p24->p1c4->h54[r->p30->h8]);
        }
    } else if ((func_02080ABC() & 0x800) != 0 || sub_022935e4(0xa0, 0x84, 0x4c, 0x10) != 0) {
        sub_0204bfa4(0xd);
        sub_0206d49c(0, r->p24->p1c4);
    } else if ((func_02080ABC() & 2) != 0 || sub_020801a8(0, 0xa8, 0x38, 0x10) != 0) {
        sub_0204bfa4(3);
        r->w98 = -1;
        r->h1c = 0x23f0;
    }
}
