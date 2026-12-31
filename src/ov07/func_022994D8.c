#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[8];
    s16 h8;
} In022994D8;

typedef struct {
    u8 pad0[0x1c4];
    s32 *p1c4;
    u8 pad1[0x33c - 0x1c8];
    s32 w33c;
    u8 pad2[0x350 - 0x340];
    s16 h350;
    u8 pad3[0x354 - 0x352];
    void *w354;
} Q022994D8;

typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    u8 pad1[0x24 - 0x1e];
    Q022994D8 *p24;
    u8 pad2[0x38 - 0x28];
    In022994D8 *p38;
    In022994D8 *p3c;
    In022994D8 *p40;
} Res022994D8;

typedef struct {
    u8 pad0[4];
    u16 h4;
} Ent022994D8;

extern s32 g_022A4828[];

Res022994D8 *func_02082478(s32);
s32 func_020824B8(s32);
s32 sub_0208118c(void);
s32 sub_0208119c(void);
u32 func_02080ABC(void);
s32 sub_0202b828(s32);
s32 sub_020801a8(s32, s32, s32, s32);
void sub_0204bfa4(s32);
void sub_0207c034(s32, s32, s32);
void sub_020677e0(void);
Ent022994D8 *sub_0205f190(s32, s32);
void sub_0205f204(s32, s32);
void sub_02296c3c(Res022994D8 *);
void sub_02296c54(Res022994D8 *);
void sub_0206ebf4(s32, u16);

void func_ov07_022994D8(s32 a, s32 b, s32 c)
{
    s32 q;
    s32 f;
    Ent022994D8 *e;
    Res022994D8 *r;

    r = func_02082478(g_022A4828[0]);
    f = 0;
    q = func_020824B8(c);
    sub_0208118c();
    sub_0208119c();
    if (a != -1) {
        In022994D8 *p = r->p3c;
        if (p->h8 != a) {
            f = 1;
            p->h8 = a;
        }
    }
    if (f == 1) {
        sub_0207c034(r->p24->w33c, r->p3c->h8, -1);
    }
    if ((func_02080ABC() & 1) != 0 || sub_0202b828(q) != 0) {
        switch (r->p3c->h8) {
        case 0:
            sub_0204bfa4(1);
            sub_020677e0();
            r->p24->h350 = r->p38->h8;
            r->p40->h8 = r->p38->h8;
            switch (r->p38->h8) {
            case 0:
                r->p24->w354 = sub_0205f190(*r->p24->p1c4, 0);
                break;
            case 1:
                r->p24->w354 = sub_0205f190(*r->p24->p1c4, 1);
                break;
            case 2:
                r->p24->w354 = sub_0205f190(*r->p24->p1c4, 2);
                break;
            }
            r->h1c = 0x8c5;
            break;
        case 1:
            sub_0204bfa4(1);
            sub_020677e0();
            switch (r->p38->h8) {
            case 0:
                sub_0205f204(*r->p24->p1c4, 0);
                break;
            case 1:
                sub_0205f204(*r->p24->p1c4, 1);
                break;
            case 2:
                sub_0205f204(*r->p24->p1c4, 2);
                break;
            }
            sub_02296c3c(r);
            sub_02296c54(r);
            e = sub_0205f190(*r->p24->p1c4, r->p38->h8);
            if (e != 0) {
                sub_0206ebf4(0, e->h4);
            } else {
                sub_0206ebf4(0, 0xffff);
            }
            r->h1c = 0x1095;
            break;
        case 2:
            sub_0204bfa4(3);
            sub_020677e0();
            r->h1c = 0x1095;
            break;
        }
    } else if ((func_02080ABC() & 2) != 0 || sub_020801a8(0, 0xa8, 0x38, 0x10) != 0) {
        sub_0204bfa4(3);
        r->h1c = 0x1095;
    }
}
