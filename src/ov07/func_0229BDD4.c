#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x30];
    s32 w30;
    u8 pad1[0x4e - 0x34];
    s16 h4e;
} Obj0229BDD4;

typedef struct {
    u8 pad0[0x28];
    u8 b[4];
} Ent0229BDD4;

extern s32 g_022A4830[];

Obj0229BDD4 *func_02082478(s32);
s32 func_020824B8(s32);
s32 sub_0208118c(s32);
s32 sub_0208119c(void);
void func_0204C8AC(s32, s16, s16);
Ent0229BDD4 *func_02032BA4(s32);
void sub_0206dfe0(s32, u16, s32);

void func_ov07_0229BDD4(s32 a, s32 b, s32 c)
{
    s32 r;
    s32 changed;
    Obj0229BDD4 *o;
    Ent0229BDD4 *e;

    o = func_02082478(g_022A4830[0]);
    r = func_020824B8(c);
    changed = 0;
    sub_0208118c(r);
    sub_0208119c();
    if (a != -1) {
        if (o->h4e != a) {
            changed = 1;
            o->h4e = a;
        }
    }
    if (changed == 1) {
        func_0204C8AC(0x37, 5, 0);
        func_0204C8AC(o->h4e + 0x37, 1, 8);
        e = func_02032BA4(o->w30);
        switch (o->h4e) {
        case 0:
            sub_0206dfe0(0, e->b[0], -1);
            break;
        case 1:
            sub_0206dfe0(0, e->b[1], -1);
            break;
        case 2:
            sub_0206dfe0(0, e->b[2], -1);
            break;
        case 3:
            sub_0206dfe0(0, e->b[3], -1);
            break;
        }
    }
}
