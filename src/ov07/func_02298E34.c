#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad1[0x22 - 8];
    u16 h22;
    u16 h24;
    u16 h26;
    u16 h28;
    u8 pad2[0x2c - 0x2a];
    s32 w2c;
    s32 w30;
    s32 w34;
    s32 w38;
} C02298E34;

typedef struct {
    u8 pad[0x1c4];
    C02298E34 *c;
} A02298E34;

typedef struct {
    u8 pad[8];
    s16 h8;
} B02298E34;

typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    u8 pad1[0x24 - 0x1e];
    A02298E34 *a;
    u8 pad2[0x34 - 0x28];
    B02298E34 *b;
} R02298E34;

extern s32 g_022A4828[];

void sub_0206dfe0(s32, u16, s32);
u32 func_02080ABC(void);
s32 sub_020801a8(s32, s32, s32, s32);
void sub_0204bfa4(s32);

void func_ov07_02298E34(s32 a, s32 b, s32 c)
{
    R02298E34 *r;
    s32 ch;
    B02298E34 *t;
    r = (R02298E34 *)func_02082478(g_022A4828[0]);
    func_020824B8(c);
    ch = 0;
    sub_0208118c();
    sub_0208119c();
    if (a != -1) {
        t = r->b;
        if (t->h8 != a) {
            ch = 1;
            t->h8 = a;
        }
    }
    if (ch == 1) {
        func_0204C8AC(0x37, 5, 0);
        func_0204C8AC(r->b->h8 + 0x37, 1, 8);
        switch (r->b->h8) {
        case 0:
            sub_0206dfe0(0, r->a->c->h22, r->a->c->w2c);
            break;
        case 1:
            sub_0206dfe0(0, r->a->c->h24, r->a->c->w30);
            break;
        case 2:
            sub_0206dfe0(0, r->a->c->h26, r->a->c->w34);
            break;
        case 3:
            sub_0206dfe0(0, r->a->c->h28, r->a->c->w38);
            break;
        case 4:
            sub_0206dfe0(0, *((u8 *)func_02032BA4(r->a->c->w4) + 0x2c), -1);
            break;
        }
    }
    if ((func_02080ABC() & 2) == 0 && sub_020801a8(0, 0xa8, 0x38, 0x10) == 0) return;
    sub_0204bfa4(3);
    r->h1c = 0x23fa;
}
